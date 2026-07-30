#include "a64_checkpoint_format.h"
#include "a64_cpt_default_values.h"
#include "a64_restorer.h"

#include <stdint.h>

static uint64_t load64(uint64_t addr)
{
    return *(volatile const uint64_t *)(uintptr_t)addr;
}

static int is_unsupported_feature(uint64_t feature_flags)
{
    const uint64_t unsupported = A64_CPT_FLAG_HAS_SVE | A64_CPT_FLAG_HAS_SME |
                                 A64_CPT_FLAG_HAS_MTE | A64_CPT_FLAG_HAS_PAUTH;
    return (feature_flags & unsupported) != 0;
}

static int restore_sysregs(uint64_t cpt_base,
                           const struct a64_single_core_memlayout *layout)
{
    const struct a64_cpt_sysregs *sysregs =
        (const struct a64_cpt_sysregs *)(uintptr_t)(cpt_base +
                                                    layout->sysreg_cpt_addr);

    if (sysregs->count > A64_CPT_MAX_SYSREG_RECORDS) {
        a64_uart_puts("[a64-gcpt] bad sysreg count\n");
        return -1;
    }

    for (uint64_t i = 0; i < sysregs->count; i++) {
        const struct a64_cpt_sysreg_record *record = &sysregs->records[i];

        if ((record->flags & A64_CPT_SYSREG_RECORD_F_RESTORE) == 0) {
            continue;
        }

        if (a64_restore_sysreg(record->encoding, record->value) == 0) {
            a64_uart_puts("[a64-gcpt] unsupported sysreg ");
            a64_uart_put_hex(record->encoding);
            a64_uart_puts("\n");
            return -1;
        }
    }

    return 0;
}

static int restore_arch_state(uint64_t cpt_base,
                              const struct a64_single_core_memlayout *layout)
{
    const uint64_t feature_flags = load64(cpt_base + layout->feature_flags_cpt_addr);
    const uint64_t pc = load64(cpt_base + layout->pc_cpt_addr);
    const uint64_t pstate = load64(cpt_base + layout->pstate_cpt_addr);
    const struct a64_cpt_int_regs *int_regs =
        (const struct a64_cpt_int_regs *)(uintptr_t)(cpt_base +
                                                     layout->int_reg_cpt_addr);
    const struct a64_cpt_sp_regs *sp_regs =
        (const struct a64_cpt_sp_regs *)(uintptr_t)(cpt_base +
                                                    layout->sp_reg_cpt_addr);
    const struct a64_cpt_elr_spsr_regs *elr_spsr =
        (const struct a64_cpt_elr_spsr_regs *)(uintptr_t)(
            cpt_base + layout->elr_spsr_cpt_addr);

    if (is_unsupported_feature(feature_flags)) {
        a64_uart_puts("[a64-gcpt] unsupported live extension flags ");
        a64_uart_put_hex(feature_flags);
        a64_uart_puts("\n");
        return -1;
    }

    if (restore_sysregs(cpt_base, layout) != 0) {
        return -1;
    }
    a64_restore_elr_spsr(elr_spsr);

    if ((feature_flags & A64_CPT_FLAG_HAS_FPSIMD) != 0) {
        const struct a64_cpt_fpsimd_regs *fpsimd =
            (const struct a64_cpt_fpsimd_regs *)(uintptr_t)(cpt_base +
                                                            layout->float_reg_cpt_addr);
        a64_enable_fpsimd_access();
        a64_restore_fpsimd(fpsimd);
    }

    a64_uart_puts("[a64-gcpt] restore pc=");
    a64_uart_put_hex(pc);
    a64_uart_puts(" pstate=");
    a64_uart_put_hex(pstate);
    a64_uart_puts("\n");

    a64_restore_gpr_eret(int_regs, sp_regs, pc, pstate);
    return -1;
}

static int read_checkpoint_header(uint64_t gcpt_base,
                                  struct a64_checkpoint_header *header,
                                  const struct a64_single_core_memlayout **layout,
                                  uint64_t *cpt_base)
{
    const uint64_t metadata_base = gcpt_base + A64_CPT_DEFAULT_HEADER_OFFSET;
    const struct a64_checkpoint_header *candidate =
        (const struct a64_checkpoint_header *)(uintptr_t)metadata_base;

    if (candidate->magic_number == A64_CPT_MAGIC_NUMBER) {
        *header = *candidate;
        *layout = (const struct a64_single_core_memlayout *)(uintptr_t)(
            metadata_base + sizeof(*candidate));
        *cpt_base = metadata_base + header->cpt_offset;
        return 1;
    }

    *header = a64_default_header;
    *layout = &a64_default_memlayout;
    *cpt_base = metadata_base + header->cpt_offset;
    return 0;
}

uint64_t a64_restorer_entry(uint64_t gcpt_base, uint64_t payload_start,
                            uint64_t payload_end)
{
    struct a64_checkpoint_header header;
    const struct a64_single_core_memlayout *layout;
    uint64_t cpt_base;
    const int has_header = read_checkpoint_header(gcpt_base, &header, &layout,
                                                  &cpt_base);

    (void)payload_end;

    a64_uart_init();

    a64_uart_puts("[a64-gcpt] restorer start base=");
    a64_uart_put_hex(gcpt_base);
    a64_uart_puts(" el=");
    a64_uart_put_hex(a64_current_el());
    a64_uart_puts("\n");

    if (header.cpu_num == 0 || header.single_core_size == 0) {
        a64_uart_puts("[a64-gcpt] bad checkpoint header\n");
        return payload_start;
    }

    if (load64(cpt_base + layout->magic_number_cpt_addr) !=
        A64_CPT_CORE_MAGIC_NUMBER) {
        a64_uart_puts("[a64-gcpt] no checkpoint, boot payload\n");
        return payload_start;
    }

    a64_uart_puts("[a64-gcpt] checkpoint ");
    a64_uart_puts(has_header != 0 ? "header" : "default");
    a64_uart_puts(" cpt_base=");
    a64_uart_put_hex(cpt_base);
    a64_uart_puts("\n");

    a64_disable_interrupts();
    if (restore_arch_state(cpt_base, layout) != 0) {
        a64_uart_puts("[a64-gcpt] restore failed, boot payload\n");
        return payload_start;
    }

    return 0;
}
