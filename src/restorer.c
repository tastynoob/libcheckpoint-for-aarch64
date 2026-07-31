#include "a64_checkpoint_format.h"
#include "a64_restorer.h"

#include <stdint.h>

static void log_puts(const char *s)
{
    a64_uart_init();
    a64_uart_puts(s);
}

static void log_hex(uint64_t value)
{
    a64_uart_init();
    a64_uart_put_hex(value);
}

static uint64_t sve_pred_bytes(uint64_t vl_bytes)
{
    return vl_bytes / 8;
}

static int range_ok(uint64_t offset, uint64_t size, uint64_t limit)
{
    return offset <= limit && size <= limit - offset;
}

#define A64_WRITE_SYSREG(name, value)                                      \
    do {                                                                   \
        __asm__ volatile("msr " #name ", %0\n\tisb" : : "r"(value) : "memory"); \
    } while (0)

static int restore_sysreg_state(const struct a64_cpt_sysreg_state *regs)
{
    const uint64_t current_el = a64_current_el();

    if (current_el == 0 || current_el > 3) {
        log_puts("[a64-gcpt] cannot restore sysregs from current EL\n");
        return -1;
    }

    A64_WRITE_SYSREG(sctlr_el1, regs->sctlr_el1);
    A64_WRITE_SYSREG(tcr_el1, regs->tcr_el1);
    A64_WRITE_SYSREG(ttbr0_el1, regs->ttbr0_el1);
    A64_WRITE_SYSREG(ttbr1_el1, regs->ttbr1_el1);
    A64_WRITE_SYSREG(mair_el1, regs->mair_el1);
    A64_WRITE_SYSREG(amair_el1, regs->amair_el1);
    A64_WRITE_SYSREG(vbar_el1, regs->vbar_el1);
    A64_WRITE_SYSREG(contextidr_el1, regs->contextidr_el1);
    A64_WRITE_SYSREG(tpidr_el0, regs->tpidr_el0);
    A64_WRITE_SYSREG(tpidrro_el0, regs->tpidrro_el0);
    A64_WRITE_SYSREG(tpidr_el1, regs->tpidr_el1);
    A64_WRITE_SYSREG(cpacr_el1, regs->cpacr_el1);
    A64_WRITE_SYSREG(esr_el1, regs->esr_el1);
    A64_WRITE_SYSREG(far_el1, regs->far_el1);
    A64_WRITE_SYSREG(afsr0_el1, regs->afsr0_el1);
    A64_WRITE_SYSREG(afsr1_el1, regs->afsr1_el1);
    A64_WRITE_SYSREG(cntp_ctl_el0, regs->cntp_ctl_el0);
    A64_WRITE_SYSREG(cntp_cval_el0, regs->cntp_cval_el0);
    A64_WRITE_SYSREG(cntv_ctl_el0, regs->cntv_ctl_el0);
    A64_WRITE_SYSREG(cntv_cval_el0, regs->cntv_cval_el0);
    A64_WRITE_SYSREG(cntfrq_el0, regs->cntfrq_el0);
    A64_WRITE_SYSREG(cntkctl_el1, regs->cntkctl_el1);

    if (current_el >= 2) {
        A64_WRITE_SYSREG(sctlr_el2, regs->sctlr_el2);
        A64_WRITE_SYSREG(tcr_el2, regs->tcr_el2);
        A64_WRITE_SYSREG(ttbr0_el2, regs->ttbr0_el2);
        A64_WRITE_SYSREG(S3_4_C2_C0_1, regs->ttbr1_el2);
        A64_WRITE_SYSREG(mair_el2, regs->mair_el2);
        A64_WRITE_SYSREG(amair_el2, regs->amair_el2);
        A64_WRITE_SYSREG(vbar_el2, regs->vbar_el2);
        A64_WRITE_SYSREG(tpidr_el2, regs->tpidr_el2);
        A64_WRITE_SYSREG(hcr_el2, regs->hcr_el2);
        A64_WRITE_SYSREG(cptr_el2, regs->cptr_el2);
        A64_WRITE_SYSREG(cnthctl_el2, regs->cnthctl_el2);
        A64_WRITE_SYSREG(cntvoff_el2, regs->cntvoff_el2);
        A64_WRITE_SYSREG(vtcr_el2, regs->vtcr_el2);
        A64_WRITE_SYSREG(vttbr_el2, regs->vttbr_el2);
        A64_WRITE_SYSREG(esr_el2, regs->esr_el2);
        A64_WRITE_SYSREG(far_el2, regs->far_el2);
        A64_WRITE_SYSREG(afsr0_el2, regs->afsr0_el2);
        A64_WRITE_SYSREG(afsr1_el2, regs->afsr1_el2);
    }

    if (current_el >= 3) {
        A64_WRITE_SYSREG(sctlr_el3, regs->sctlr_el3);
        A64_WRITE_SYSREG(scr_el3, regs->scr_el3);
        A64_WRITE_SYSREG(cptr_el3, regs->cptr_el3);
        A64_WRITE_SYSREG(vbar_el3, regs->vbar_el3);
        A64_WRITE_SYSREG(tpidr_el3, regs->tpidr_el3);
        A64_WRITE_SYSREG(esr_el3, regs->esr_el3);
        A64_WRITE_SYSREG(far_el3, regs->far_el3);
        A64_WRITE_SYSREG(afsr0_el3, regs->afsr0_el3);
        A64_WRITE_SYSREG(afsr1_el3, regs->afsr1_el3);
    }

    return 0;
}

static int validate_live_features(uint64_t feature_flags)
{
    if ((feature_flags & A64_CPT_FLAG_HAS_SVE) != 0 &&
        a64_cpu_has_sve() == 0) {
        log_puts("[a64-gcpt] checkpoint requires SVE but CPU lacks SVE\n");
        return -1;
    }

    if ((feature_flags & A64_CPT_FLAG_HAS_PAUTH) != 0 &&
        a64_cpu_has_pauth() == 0) {
        log_puts("[a64-gcpt] checkpoint requires PAuth but CPU lacks PAuth\n");
        return -1;
    }

    if ((feature_flags & A64_CPT_FLAG_HAS_MTE) != 0) {
        if (a64_cpu_has_mte() == 0) {
            log_puts("[a64-gcpt] checkpoint requires MTE but CPU lacks MTE\n");
            return -1;
        }
        log_puts("[a64-gcpt] MTE live restore unsupported\n");
        return -1;
    }

    if ((feature_flags & A64_CPT_FLAG_HAS_SME) != 0) {
        if (a64_cpu_has_sme() == 0) {
            log_puts("[a64-gcpt] checkpoint requires SME but CPU lacks SME\n");
            return -1;
        }
        log_puts("[a64-gcpt] SME live restore unsupported\n");
        return -1;
    }

    return 0;
}

static const void *snapshot_block(uint64_t snapshot_base,
                                  const struct a64_snapshot_header *snapshot,
                                  uint64_t offset, uint64_t size)
{
    if (offset == A64_CPT_STREAM_ABSENT ||
        !range_ok(offset, size, snapshot->total_size)) {
        return (const void *)0;
    }

    return (const void *)(uintptr_t)(snapshot_base + offset);
}

static int restore_snapshot_sve_state(uint64_t snapshot_base,
                                      const struct a64_snapshot_header *snapshot)
{
    const uint64_t vl_bytes = snapshot->sve_vl_bytes;
    const uint64_t pred_bytes = sve_pred_bytes(vl_bytes);
    const void *zregs;
    const void *pregs;
    const void *ffr;
    uint64_t current_el;
    uint64_t zcr_limit;

    if (vl_bytes < 16 || vl_bytes > A64_CPT_MAX_SVE_VL_BYTES ||
        (vl_bytes & 15) != 0) {
        log_puts("[a64-gcpt] bad SVE VL ");
        log_hex(vl_bytes);
        log_puts("\n");
        return -1;
    }
    if (snapshot->sve_max_vl_bytes != 0 &&
        vl_bytes > snapshot->sve_max_vl_bytes) {
        log_puts("[a64-gcpt] SVE VL exceeds saved max VL\n");
        return -1;
    }

    current_el = a64_current_el();
    if (current_el == 0 || current_el > 3) {
        log_puts("[a64-gcpt] cannot restore SVE from current EL\n");
        return -1;
    }
    zcr_limit = ((snapshot->sve_zcr_el[current_el] & 0xf) + 1) * 16;
    if (zcr_limit < vl_bytes) {
        log_puts("[a64-gcpt] saved ZCR cannot represent SVE VL\n");
        return -1;
    }

    zregs = snapshot_block(snapshot_base, snapshot, snapshot->sve_zregs_offset,
                           A64_CPT_SVE_ZREG_COUNT * vl_bytes);
    pregs = snapshot_block(snapshot_base, snapshot, snapshot->sve_pregs_offset,
                           A64_CPT_SVE_PREG_COUNT * pred_bytes);
    ffr = snapshot_block(snapshot_base, snapshot, snapshot->sve_ffr_offset,
                         pred_bytes);
    if (zregs == (const void *)0 || pregs == (const void *)0 ||
        ffr == (const void *)0) {
        log_puts("[a64-gcpt] bad SVE stream ranges\n");
        return -1;
    }

    a64_enable_sve_access();
    if (a64_set_sve_restore_vl(vl_bytes) != vl_bytes) {
        log_puts("[a64-gcpt] host SVE VL mismatch\n");
        return -1;
    }

    a64_restore_sve(zregs, pregs, ffr, vl_bytes, pred_bytes);
    a64_restore_sve_zcr(snapshot->sve_zcr_el);
    return 0;
}

static int restore_snapshot(uint64_t snapshot_base,
                            const struct a64_snapshot_header *snapshot)
{
    const uint64_t feature_flags = snapshot->feature_flags;
    const struct a64_cpt_int_regs *int_regs;
    const struct a64_cpt_sp_regs *sp_regs;
    const struct a64_cpt_elr_spsr_regs *elr_spsr;
    const struct a64_cpt_sysreg_state *sysregs;

    if (snapshot->version != A64_CPT_SNAPSHOT_VERSION ||
        snapshot->header_size < sizeof(*snapshot) ||
        snapshot->total_size < snapshot->header_size ||
        snapshot->cpu_num == 0) {
        log_puts("[a64-gcpt] bad snapshot header\n");
        return -1;
    }

    if (validate_live_features(feature_flags) != 0) {
        return -1;
    }

    int_regs = snapshot_block(snapshot_base, snapshot,
                              snapshot->int_regs_offset, sizeof(*int_regs));
    sp_regs = snapshot_block(snapshot_base, snapshot,
                             snapshot->sp_regs_offset, sizeof(*sp_regs));
    elr_spsr = snapshot_block(snapshot_base, snapshot,
                              snapshot->elr_spsr_offset, sizeof(*elr_spsr));
    sysregs = snapshot_block(snapshot_base, snapshot,
                             snapshot->sysregs_offset, sizeof(*sysregs));
    if (int_regs == (const void *)0 || sp_regs == (const void *)0 ||
        elr_spsr == (const void *)0 || sysregs == (const void *)0) {
        log_puts("[a64-gcpt] missing mandatory snapshot blocks\n");
        return -1;
    }

    a64_restore_elr_spsr(elr_spsr);

    if ((feature_flags & A64_CPT_FLAG_HAS_FPSIMD) != 0) {
        const struct a64_cpt_fpsimd_regs *fpsimd =
            snapshot_block(snapshot_base, snapshot, snapshot->fpsimd_offset,
                           sizeof(*fpsimd));
        if (fpsimd == (const void *)0) {
            log_puts("[a64-gcpt] missing FPSIMD snapshot block\n");
            return -1;
        }
        a64_enable_fpsimd_access();
        a64_restore_fpsimd(fpsimd);
    }
    if ((feature_flags & A64_CPT_FLAG_HAS_SVE) != 0) {
        if (restore_snapshot_sve_state(snapshot_base, snapshot) != 0) {
            return -1;
        }
    }
    if ((feature_flags & A64_CPT_FLAG_HAS_PAUTH) != 0) {
        const struct a64_cpt_pauth_regs *pauth =
            snapshot_block(snapshot_base, snapshot, snapshot->pauth_offset,
                           sizeof(*pauth));
        if (pauth == (const void *)0) {
            log_puts("[a64-gcpt] missing PAuth snapshot block\n");
            return -1;
        }
        a64_enable_pauth_access();
        a64_restore_pauth(pauth);
    }

    if (restore_sysreg_state(sysregs) != 0) {
        return -1;
    }

    a64_restore_gpr_eret(int_regs, sp_regs, snapshot->pc, snapshot->pstate);
    return -1;
}

uint64_t a64_restorer_entry(uint64_t snapshot_base)
{
    const struct a64_snapshot_header *snapshot =
        (const struct a64_snapshot_header *)(uintptr_t)snapshot_base;

    a64_disable_interrupts();
    if (restore_snapshot(snapshot_base, snapshot) != 0) {
        log_puts("[a64-gcpt] snapshot restore failed, halt\n");
    }

    return 0;
}
