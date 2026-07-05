#ifndef A64_CHECKPOINT_FORMAT_H
#define A64_CHECKPOINT_FORMAT_H

#include <stddef.h>
#include <stdint.h>

/*
 * Simple AArch64 checkpoint metadata.
 *
 * This intentionally follows the shape of the RISC-V libcheckpoint metadata:
 * a small top-level header points at one fixed-size per-core checkpoint area.
 * The per-core area then contains fixed offsets for architectural CPU state.
 *
 * This is for CPU performance checkpoints. It describes PE architectural state
 * and memory, not a full device snapshot.
 */

#define A64_CPT_MAGIC_NUMBER UINT64_C(0xdeadbeef)
#define A64_CPT_CORE_MAGIC_NUMBER UINT64_C(0xbeef)
#define A64_CPT_VERSION UINT64_C(0x20260705)
#define A64_CPT_SINGLE_CORE_SIZE UINT64_C(0x100000)
#define A64_CPT_RESTORER_RESERVED_SIZE UINT64_C(0x100000)
#define A64_CPT_DEFAULT_HEADER_OFFSET A64_CPT_RESTORER_RESERVED_SIZE
#define A64_CPT_DEFAULT_CPT_OFFSET UINT64_C(0x0)
#define A64_CPT_METADATA_ALIGN UINT64_C(0x1000)

#define A64_CPT_FLAG_HAS_FPSIMD (UINT64_C(1) << 0)
#define A64_CPT_FLAG_HAS_SVE    (UINT64_C(1) << 1)
#define A64_CPT_FLAG_HAS_SME    (UINT64_C(1) << 2)
#define A64_CPT_FLAG_HAS_MTE    (UINT64_C(1) << 3)
#define A64_CPT_FLAG_HAS_PAUTH  (UINT64_C(1) << 4)

#define A64_CPT_MAX_SYSREG_RECORDS 512U
#define A64_CPT_MAX_IDREG_RECORDS 64U

#define A64_CPT_SYSREG_RECORD_F_RESTORE  (UINT16_C(1) << 0)
#define A64_CPT_SYSREG_RECORD_F_READONLY (UINT16_C(1) << 1)

#define A64_CPT_SYSREG_ENCODING(op0, op1, crn, crm, op2) \
    ((((uint16_t)(op0) & 0x3U) << 14) |                  \
     (((uint16_t)(op1) & 0x7U) << 11) |                  \
     (((uint16_t)(crn) & 0xfU) << 7) |                   \
     (((uint16_t)(crm) & 0xfU) << 3) |                   \
     ((uint16_t)(op2) & 0x7U))

struct a64_checkpoint_header {
    uint64_t magic_number;
    uint64_t cpt_offset;
    uint64_t cpu_num;
    uint64_t single_core_size;
    uint64_t version;
};

struct a64_single_core_memlayout {
    uint64_t magic_number_cpt_addr;
    uint64_t pc_cpt_addr;
    uint64_t pstate_cpt_addr;
    uint64_t current_el_cpt_addr;
    uint64_t feature_flags_cpt_addr;
    uint64_t misc_done;

    uint64_t int_reg_cpt_addr;
    uint64_t int_reg_done;
    uint64_t sp_reg_cpt_addr;
    uint64_t sp_reg_done;
    uint64_t elr_spsr_cpt_addr;
    uint64_t elr_spsr_done;
    uint64_t sysreg_cpt_addr;
    uint64_t sysreg_done;
    uint64_t idreg_cpt_addr;
    uint64_t idreg_done;
    uint64_t float_reg_cpt_addr;
    uint64_t float_reg_done;
    uint64_t sve_reg_cpt_addr;
    uint64_t sve_reg_done;
    uint64_t sme_reg_cpt_addr;
    uint64_t sme_reg_done;
    uint64_t mte_reg_cpt_addr;
    uint64_t mte_reg_done;
    uint64_t pauth_reg_cpt_addr;
    uint64_t pauth_reg_done;
};

struct a64_cpt_int_regs {
    uint64_t x[31];
};

struct a64_cpt_sp_regs {
    uint64_t sp_el0;
    uint64_t sp_el1;
    uint64_t sp_el2;
    uint64_t sp_el3;
};

struct a64_cpt_elr_spsr_regs {
    uint64_t elr_el1;
    uint64_t spsr_el1;
    uint64_t elr_el2;
    uint64_t spsr_el2;
    uint64_t elr_el3;
    uint64_t spsr_el3;
};

struct a64_cpt_fpsimd_regs {
    uint8_t v[32][16];
    uint64_t fpsr;
    uint64_t fpcr;
};

struct a64_cpt_sve_header {
    uint64_t vl_bytes;
    uint64_t zregs_offset;
    uint64_t pregs_offset;
    uint64_t ffr_offset;
    uint64_t total_size;
};

struct a64_cpt_sme_header {
    uint64_t streaming_vl_bytes;
    uint64_t svcr;
    uint64_t za_offset;
    uint64_t za_size;
    uint64_t zt0_offset;
    uint64_t zt0_size;
    uint64_t total_size;
};

struct a64_cpt_sysreg_record {
    uint16_t encoding;
    uint16_t flags;
    uint32_t reserved;
    uint64_t value;
};

struct a64_cpt_sysregs {
    uint64_t count;
    uint64_t reserved;
    struct a64_cpt_sysreg_record records[A64_CPT_MAX_SYSREG_RECORDS];
};

struct a64_cpt_idregs {
    uint64_t count;
    uint64_t reserved;
    struct a64_cpt_sysreg_record records[A64_CPT_MAX_IDREG_RECORDS];
};

struct a64_cpt_pauth_regs {
    uint64_t apiakeylo_el1;
    uint64_t apiakeyhi_el1;
    uint64_t apibkeylo_el1;
    uint64_t apibkeyhi_el1;
    uint64_t apdakeylo_el1;
    uint64_t apdakeyhi_el1;
    uint64_t apdbkeylo_el1;
    uint64_t apdbkeyhi_el1;
    uint64_t apgakeylo_el1;
    uint64_t apgakeyhi_el1;
};

static inline void a64_checkpoint_header_init(struct a64_checkpoint_header *header,
                                              uint64_t cpu_num)
{
    uint64_t metadata_size = sizeof(struct a64_checkpoint_header) +
                             sizeof(struct a64_single_core_memlayout) * cpu_num;

    header->magic_number = A64_CPT_MAGIC_NUMBER;
    header->cpt_offset = (metadata_size + A64_CPT_METADATA_ALIGN - 1U) &
                         ~(A64_CPT_METADATA_ALIGN - 1U);
    header->cpu_num = cpu_num;
    header->single_core_size = A64_CPT_SINGLE_CORE_SIZE;
    header->version = A64_CPT_VERSION;
}

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(struct a64_checkpoint_header) == 40,
               "a64_checkpoint_header must match RISC-V-style header size");
_Static_assert(sizeof(struct a64_single_core_memlayout) == 208,
               "unexpected AArch64 single-core memlayout size");
_Static_assert(sizeof(struct a64_cpt_int_regs) == 31 * 8,
               "unexpected AArch64 integer register block size");
_Static_assert(sizeof(struct a64_cpt_fpsimd_regs) == 32 * 16 + 16,
               "unexpected AArch64 FPSIMD register block size");
_Static_assert(sizeof(struct a64_cpt_sysreg_record) == 16,
               "unexpected AArch64 system-register record size");
#endif

#endif
