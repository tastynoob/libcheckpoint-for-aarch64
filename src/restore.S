.section .text.restore, "ax"

.macro SYSREG_CASE name, encoding, min_el
    mov w3, #\encoding
    cmp w0, w3
    b.ne 99f
    cmp x2, #\min_el
    b.lt 98f
    msr \name, x1
    isb
    mov w0, #1
    ret
98:
    mov w0, #0
    ret
99:
.endm

.global a64_disable_interrupts
a64_disable_interrupts:
    msr daifset, #0xf
    isb
    ret

.global a64_current_el
a64_current_el:
    mrs x0, CurrentEL
    lsr x0, x0, #2
    ret

.global a64_enable_fpsimd_access
a64_enable_fpsimd_access:
    mrs x0, CurrentEL
    lsr x0, x0, #2
    cmp x0, #1
    b.ne 1f
    mrs x1, cpacr_el1
    orr x1, x1, #(3 << 20)
    msr cpacr_el1, x1
    isb
    ret
1:
    cmp x0, #2
    b.ne 2f
    mrs x1, cptr_el2
    bic x1, x1, #(1 << 10)
    msr cptr_el2, x1
    isb
    ret
2:
    cmp x0, #3
    b.ne 3f
    mrs x1, cptr_el3
    bic x1, x1, #(1 << 10)
    msr cptr_el3, x1
    isb
3:
    ret

.global a64_restore_fpsimd
a64_restore_fpsimd:
    ldp q0, q1, [x0, #(16 * 0)]
    ldp q2, q3, [x0, #(16 * 2)]
    ldp q4, q5, [x0, #(16 * 4)]
    ldp q6, q7, [x0, #(16 * 6)]
    ldp q8, q9, [x0, #(16 * 8)]
    ldp q10, q11, [x0, #(16 * 10)]
    ldp q12, q13, [x0, #(16 * 12)]
    ldp q14, q15, [x0, #(16 * 14)]
    ldp q16, q17, [x0, #(16 * 16)]
    ldp q18, q19, [x0, #(16 * 18)]
    ldp q20, q21, [x0, #(16 * 20)]
    ldp q22, q23, [x0, #(16 * 22)]
    ldp q24, q25, [x0, #(16 * 24)]
    ldp q26, q27, [x0, #(16 * 26)]
    ldp q28, q29, [x0, #(16 * 28)]
    ldp q30, q31, [x0, #(16 * 30)]
    ldr x1, [x0, #(16 * 32)]
    msr fpsr, x1
    ldr x1, [x0, #(16 * 32 + 8)]
    msr fpcr, x1
    isb
    ret

.global a64_restore_elr_spsr
a64_restore_elr_spsr:
    mrs x3, CurrentEL
    lsr x3, x3, #2
    cmp x3, #1
    b.lt 1f
    ldp x1, x2, [x0, #0]
    msr elr_el1, x1
    msr spsr_el1, x2
    cmp x3, #2
    b.lt 1f
    ldp x1, x2, [x0, #16]
    msr elr_el2, x1
    msr spsr_el2, x2
    cmp x3, #3
    b.lt 1f
    ldp x1, x2, [x0, #32]
    msr elr_el3, x1
    msr spsr_el3, x2
1:
    isb
    ret

.global a64_restore_sysreg
a64_restore_sysreg:
    mrs x2, CurrentEL
    lsr x2, x2, #2

    SYSREG_CASE sctlr_el1,      0xc080, 1
    SYSREG_CASE tcr_el1,        0xc102, 1
    SYSREG_CASE ttbr0_el1,      0xc100, 1
    SYSREG_CASE ttbr1_el1,      0xc101, 1
    SYSREG_CASE mair_el1,       0xc510, 1
    SYSREG_CASE amair_el1,      0xc518, 1
    SYSREG_CASE vbar_el1,       0xc600, 1
    SYSREG_CASE contextidr_el1,  0xc681, 1
    SYSREG_CASE tpidr_el0,      0xde82, 1
    SYSREG_CASE tpidrro_el0,    0xde83, 1
    SYSREG_CASE tpidr_el1,      0xc684, 1
    SYSREG_CASE cpacr_el1,      0xc082, 1
    SYSREG_CASE esr_el1,        0xc290, 1
    SYSREG_CASE far_el1,        0xc300, 1
    SYSREG_CASE afsr0_el1,      0xc288, 1
    SYSREG_CASE afsr1_el1,      0xc289, 1
    SYSREG_CASE cntkctl_el1,    0xc708, 1
    SYSREG_CASE cntp_ctl_el0,   0xdec1, 1
    SYSREG_CASE cntp_cval_el0,  0xdec2, 1
    SYSREG_CASE cntv_ctl_el0,   0xded9, 1
    SYSREG_CASE cntv_cval_el0,  0xdeda, 1

    SYSREG_CASE sctlr_el2,      0xe080, 2
    SYSREG_CASE tcr_el2,        0xe102, 2
    SYSREG_CASE ttbr0_el2,      0xe100, 2
    SYSREG_CASE mair_el2,       0xe510, 2
    SYSREG_CASE amair_el2,      0xe518, 2
    SYSREG_CASE vbar_el2,       0xe600, 2
    SYSREG_CASE tpidr_el2,      0xe682, 2
    SYSREG_CASE hcr_el2,        0xe088, 2
    SYSREG_CASE cptr_el2,       0xe08a, 2
    SYSREG_CASE cnthctl_el2,    0xe708, 2
    SYSREG_CASE cntvoff_el2,    0xe703, 2
    SYSREG_CASE vtcr_el2,       0xe10a, 2
    SYSREG_CASE vttbr_el2,      0xe108, 2
    SYSREG_CASE esr_el2,        0xe290, 2
    SYSREG_CASE far_el2,        0xe300, 2
    SYSREG_CASE afsr0_el2,      0xe288, 2
    SYSREG_CASE afsr1_el2,      0xe289, 2

    SYSREG_CASE sctlr_el3,      0xf080, 3
    SYSREG_CASE scr_el3,        0xf088, 3
    SYSREG_CASE cptr_el3,       0xf08a, 3
    SYSREG_CASE vbar_el3,       0xf600, 3
    SYSREG_CASE tpidr_el3,      0xf682, 3
    SYSREG_CASE esr_el3,        0xf290, 3
    SYSREG_CASE far_el3,        0xf300, 3
    SYSREG_CASE afsr0_el3,      0xf288, 3
    SYSREG_CASE afsr1_el3,      0xf289, 3

    mov w0, #0
    ret

.global a64_restore_gpr_eret
a64_restore_gpr_eret:
    msr daifset, #0xf
    isb

    mov x28, x0
    mrs x8, CurrentEL
    lsr x8, x8, #2

    ldr x9, [x1, #0]
    msr sp_el0, x9

    cmp x8, #1
    b.ne 1f
    ldr x9, [x1, #8]
    mov sp, x9
    msr elr_el1, x2
    msr spsr_el1, x3
    b 4f
1:
    cmp x8, #2
    b.ne 2f
    ldr x9, [x1, #8]
    msr sp_el1, x9
    ldr x9, [x1, #16]
    mov sp, x9
    msr elr_el2, x2
    msr spsr_el2, x3
    b 4f
2:
    cmp x8, #3
    b.ne 3f
    ldr x9, [x1, #8]
    msr sp_el1, x9
    ldr x9, [x1, #16]
    msr sp_el2, x9
    ldr x9, [x1, #24]
    mov sp, x9
    msr elr_el3, x2
    msr spsr_el3, x3
    b 4f
3:
    b 3b

4:
    isb
    ldp x0, x1, [x28, #(8 * 0)]
    ldp x2, x3, [x28, #(8 * 2)]
    ldp x4, x5, [x28, #(8 * 4)]
    ldp x6, x7, [x28, #(8 * 6)]
    ldp x8, x9, [x28, #(8 * 8)]
    ldp x10, x11, [x28, #(8 * 10)]
    ldp x12, x13, [x28, #(8 * 12)]
    ldp x14, x15, [x28, #(8 * 14)]
    ldp x16, x17, [x28, #(8 * 16)]
    ldp x18, x19, [x28, #(8 * 18)]
    ldp x20, x21, [x28, #(8 * 20)]
    ldp x22, x23, [x28, #(8 * 22)]
    ldp x24, x25, [x28, #(8 * 24)]
    ldp x26, x27, [x28, #(8 * 26)]
    ldr x29, [x28, #(8 * 29)]
    ldr x30, [x28, #(8 * 30)]
    ldr x28, [x28, #(8 * 28)]
    eret
