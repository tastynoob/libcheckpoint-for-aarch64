#ifndef A64_CPT_DEFAULT_VALUES_H
#define A64_CPT_DEFAULT_VALUES_H

#include "a64_checkpoint_format.h"

#define A64_CPT_OFF_MAGIC       UINT64_C(0x0000)
#define A64_CPT_OFF_PC          UINT64_C(0x0008)
#define A64_CPT_OFF_PSTATE      UINT64_C(0x0010)
#define A64_CPT_OFF_CURRENT_EL  UINT64_C(0x0018)
#define A64_CPT_OFF_FEATURES    UINT64_C(0x0020)
#define A64_CPT_OFF_MISC_DONE   UINT64_C(0x0028)

#define A64_CPT_OFF_INT_REG     UINT64_C(0x1000)
#define A64_CPT_OFF_INT_DONE    UINT64_C(0x10f8)
#define A64_CPT_OFF_SP_REG      UINT64_C(0x1100)
#define A64_CPT_OFF_SP_DONE     UINT64_C(0x1120)
#define A64_CPT_OFF_ELR_SPSR    UINT64_C(0x1120)
#define A64_CPT_OFF_ELR_DONE    UINT64_C(0x1150)
#define A64_CPT_OFF_SYSREG      UINT64_C(0x2000)
#define A64_CPT_OFF_SYSREG_DONE UINT64_C(0x4010)
#define A64_CPT_OFF_IDREG       UINT64_C(0x5000)
#define A64_CPT_OFF_IDREG_DONE  UINT64_C(0x5410)
#define A64_CPT_OFF_FLOAT_REG   UINT64_C(0x6000)
#define A64_CPT_OFF_FLOAT_DONE  UINT64_C(0x6210)
#define A64_CPT_OFF_BASE_DONE   A64_CPT_OFF_FLOAT_DONE
#define A64_CPT_OFF_SVE_REG     UINT64_C(0x10000)
#define A64_CPT_OFF_SVE_DONE    UINT64_C(0x30000)
#define A64_CPT_OFF_SME_REG     UINT64_C(0x30000)
#define A64_CPT_OFF_SME_DONE    UINT64_C(0x60000)
#define A64_CPT_OFF_MTE_REG     UINT64_C(0x60000)
#define A64_CPT_OFF_MTE_DONE    UINT64_C(0x70000)
#define A64_CPT_OFF_PAUTH_REG   UINT64_C(0x70000)
#define A64_CPT_OFF_PAUTH_DONE  UINT64_C(0x70050)
#define A64_CPT_OFF_FULL_DONE   A64_CPT_OFF_PAUTH_DONE

static const struct a64_checkpoint_header a64_default_header = {
    .magic_number = A64_CPT_MAGIC_NUMBER,
    .cpt_offset = A64_CPT_DEFAULT_CPT_OFFSET,
    .cpu_num = 1,
    .single_core_size = A64_CPT_SINGLE_CORE_SIZE,
    .version = A64_CPT_VERSION,
};

static const struct a64_single_core_memlayout a64_default_memlayout = {
    .magic_number_cpt_addr = A64_CPT_OFF_MAGIC,
    .pc_cpt_addr = A64_CPT_OFF_PC,
    .pstate_cpt_addr = A64_CPT_OFF_PSTATE,
    .current_el_cpt_addr = A64_CPT_OFF_CURRENT_EL,
    .feature_flags_cpt_addr = A64_CPT_OFF_FEATURES,
    .misc_done = A64_CPT_OFF_MISC_DONE,
    .int_reg_cpt_addr = A64_CPT_OFF_INT_REG,
    .int_reg_done = A64_CPT_OFF_INT_DONE,
    .sp_reg_cpt_addr = A64_CPT_OFF_SP_REG,
    .sp_reg_done = A64_CPT_OFF_SP_DONE,
    .elr_spsr_cpt_addr = A64_CPT_OFF_ELR_SPSR,
    .elr_spsr_done = A64_CPT_OFF_ELR_DONE,
    .sysreg_cpt_addr = A64_CPT_OFF_SYSREG,
    .sysreg_done = A64_CPT_OFF_SYSREG_DONE,
    .idreg_cpt_addr = A64_CPT_OFF_IDREG,
    .idreg_done = A64_CPT_OFF_IDREG_DONE,
    .float_reg_cpt_addr = A64_CPT_OFF_FLOAT_REG,
    .float_reg_done = A64_CPT_OFF_FLOAT_DONE,
    .sve_reg_cpt_addr = A64_CPT_OFF_SVE_REG,
    .sve_reg_done = A64_CPT_OFF_SVE_DONE,
    .sme_reg_cpt_addr = A64_CPT_OFF_SME_REG,
    .sme_reg_done = A64_CPT_OFF_SME_DONE,
    .mte_reg_cpt_addr = A64_CPT_OFF_MTE_REG,
    .mte_reg_done = A64_CPT_OFF_MTE_DONE,
    .pauth_reg_cpt_addr = A64_CPT_OFF_PAUTH_REG,
    .pauth_reg_done = A64_CPT_OFF_PAUTH_DONE,
};

#endif
