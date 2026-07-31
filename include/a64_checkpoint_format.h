#ifndef A64_CHECKPOINT_FORMAT_H
#define A64_CHECKPOINT_FORMAT_H

#include <stddef.h>
#include <stdint.h>

/*
 * AArch64 CPU performance checkpoint metadata.
 *
 * The format is a single streaming snapshot header placed at
 * gcpt_base + A64_CPT_DEFAULT_HEADER_OFFSET. All offsets in that header are
 * relative to the header address, and the register data follows it as a compact
 * stream. Per-register-block magic/done words are deliberately avoided.
 */

#define A64_CPT_SNAPSHOT_MAGIC UINT64_C(0x0050414e53343641)
#define A64_CPT_SNAPSHOT_VERSION UINT64_C(1)
#define A64_CPT_RESTORER_RESERVED_SIZE UINT64_C(0x100000)
#define A64_CPT_DEFAULT_HEADER_OFFSET A64_CPT_RESTORER_RESERVED_SIZE
#define A64_CPT_STREAM_ABSENT UINT64_C(0)

#define A64_CPT_FLAG_HAS_FPSIMD (UINT64_C(1) << 0)
#define A64_CPT_FLAG_HAS_SVE    (UINT64_C(1) << 1)
#define A64_CPT_FLAG_HAS_SME    (UINT64_C(1) << 2)
#define A64_CPT_FLAG_HAS_MTE    (UINT64_C(1) << 3)
#define A64_CPT_FLAG_HAS_PAUTH  (UINT64_C(1) << 4)

#define A64_CPT_SVE_ZREG_COUNT 32U
#define A64_CPT_SVE_PREG_COUNT 16U
#define A64_CPT_MAX_SVE_VL_BYTES 256U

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

struct a64_cpt_sysreg_state {
    uint64_t sctlr_el1;
    uint64_t tcr_el1;
    uint64_t ttbr0_el1;
    uint64_t ttbr1_el1;
    uint64_t mair_el1;
    uint64_t amair_el1;
    uint64_t vbar_el1;
    uint64_t contextidr_el1;
    uint64_t tpidr_el0;
    uint64_t tpidrro_el0;
    uint64_t tpidr_el1;
    uint64_t cpacr_el1;
    uint64_t esr_el1;
    uint64_t far_el1;
    uint64_t afsr0_el1;
    uint64_t afsr1_el1;
    uint64_t cntp_ctl_el0;
    uint64_t cntp_cval_el0;
    uint64_t cntv_ctl_el0;
    uint64_t cntv_cval_el0;
    uint64_t cntfrq_el0;
    uint64_t cntkctl_el1;

    uint64_t sctlr_el2;
    uint64_t tcr_el2;
    uint64_t ttbr0_el2;
    uint64_t ttbr1_el2;
    uint64_t mair_el2;
    uint64_t amair_el2;
    uint64_t vbar_el2;
    uint64_t tpidr_el2;
    uint64_t hcr_el2;
    uint64_t cptr_el2;
    uint64_t cnthctl_el2;
    uint64_t cntvoff_el2;
    uint64_t vtcr_el2;
    uint64_t vttbr_el2;
    uint64_t esr_el2;
    uint64_t far_el2;
    uint64_t afsr0_el2;
    uint64_t afsr1_el2;

    uint64_t sctlr_el3;
    uint64_t scr_el3;
    uint64_t cptr_el3;
    uint64_t vbar_el3;
    uint64_t tpidr_el3;
    uint64_t esr_el3;
    uint64_t far_el3;
    uint64_t afsr0_el3;
    uint64_t afsr1_el3;
};

struct a64_snapshot_header {
    uint64_t magic_number;
    uint64_t version;
    uint64_t header_size;
    uint64_t total_size;
    uint64_t cpu_num;
    uint64_t core_id;
    uint64_t feature_flags;
    uint64_t current_el;
    uint64_t pc;
    uint64_t pstate;

    uint64_t int_regs_offset;
    uint64_t sp_regs_offset;
    uint64_t elr_spsr_offset;
    uint64_t sysregs_offset;
    uint64_t fpsimd_offset;

    uint64_t sve_zregs_offset;
    uint64_t sve_pregs_offset;
    uint64_t sve_ffr_offset;
    uint64_t sve_vl_bytes;
    uint64_t sve_max_vl_bytes;
    uint64_t sve_zcr_el[4];

    uint64_t pauth_offset;
    uint64_t reserved[7];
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

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(struct a64_cpt_int_regs) == 31 * 8,
               "unexpected AArch64 integer register block size");
_Static_assert(sizeof(struct a64_cpt_fpsimd_regs) == 32 * 16 + 16,
               "unexpected AArch64 FPSIMD register block size");
_Static_assert(sizeof(struct a64_cpt_sysreg_state) == 49 * 8,
               "unexpected AArch64 streaming sysreg block size");
_Static_assert(sizeof(struct a64_snapshot_header) == 256,
               "unexpected AArch64 snapshot header size");
#endif

#endif
