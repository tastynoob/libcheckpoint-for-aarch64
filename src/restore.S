.section .text.restore, "ax"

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

.global a64_cpu_has_sve
a64_cpu_has_sve:
    mrs x0, id_aa64pfr0_el1
    ubfx x0, x0, #32, #4
    cmp x0, #0
    cset x0, ne
    ret

.global a64_cpu_has_pauth
a64_cpu_has_pauth:
    mrs x0, id_aa64isar1_el1
    ubfx x1, x0, #4, #4
    ubfx x2, x0, #8, #4
    orr x1, x1, x2
    ubfx x2, x0, #24, #4
    orr x1, x1, x2
    ubfx x2, x0, #28, #4
    orr x1, x1, x2
    cmp x1, #0
    cset x0, ne
    ret

.global a64_cpu_has_mte
a64_cpu_has_mte:
    mrs x0, id_aa64pfr1_el1
    ubfx x0, x0, #8, #4
    cmp x0, #0
    cset x0, ne
    ret

.global a64_cpu_has_sme
a64_cpu_has_sme:
    mrs x0, id_aa64pfr1_el1
    ubfx x0, x0, #24, #4
    cmp x0, #0
    cset x0, ne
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

.global a64_enable_sve_access
a64_enable_sve_access:
    mrs x0, CurrentEL
    lsr x0, x0, #2
    cmp x0, #1
    b.ne 1f
    mrs x1, cpacr_el1
    orr x1, x1, #(3 << 16)
    orr x1, x1, #(3 << 20)
    msr cpacr_el1, x1
    isb
    ret
1:
    cmp x0, #2
    b.ne 2f
    mrs x1, cptr_el2
    bic x1, x1, #(1 << 10)
    orr x1, x1, #(3 << 16)
    msr cptr_el2, x1
    isb
    ret
2:
    cmp x0, #3
    b.ne 3f
    mrs x1, cptr_el3
    bic x1, x1, #(1 << 10)
    orr x1, x1, #(1 << 8)
    msr cptr_el3, x1
    isb
3:
    ret

.global a64_enable_pauth_access
a64_enable_pauth_access:
    mrs x0, CurrentEL
    lsr x0, x0, #2
    cmp x0, #3
    b.ne 1f
    mrs x1, scr_el3
    orr x1, x1, #(3 << 16)
    msr scr_el3, x1
    isb
1:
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

.global a64_set_sve_restore_vl
a64_set_sve_restore_vl:
    lsr x1, x0, #4
    sub x1, x1, #1
    mrs x2, CurrentEL
    lsr x2, x2, #2
    cmp x2, #1
    b.ne 1f
    msr zcr_el1, x1
    b 4f
1:
    cmp x2, #2
    b.ne 2f
    msr zcr_el2, x1
    b 4f
2:
    cmp x2, #3
    b.ne 3f
    msr zcr_el3, x1
    b 4f
3:
    mov x0, #0
    ret
4:
    isb
    rdvl x0, #1
    ret

.global a64_current_sve_vl
a64_current_sve_vl:
    rdvl x0, #1
    ret

.global a64_restore_sve
a64_restore_sve:
    ptrue p0.b
    ld1b {z0.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z1.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z2.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z3.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z4.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z5.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z6.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z7.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z8.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z9.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z10.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z11.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z12.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z13.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z14.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z15.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z16.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z17.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z18.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z19.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z20.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z21.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z22.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z23.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z24.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z25.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z26.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z27.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z28.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z29.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z30.b}, p0/z, [x0]
    add x0, x0, x3
    ld1b {z31.b}, p0/z, [x0]

    ldr p15, [x2]
    wrffr p15.b

    ldr p0, [x1]
    add x1, x1, x4
    ldr p1, [x1]
    add x1, x1, x4
    ldr p2, [x1]
    add x1, x1, x4
    ldr p3, [x1]
    add x1, x1, x4
    ldr p4, [x1]
    add x1, x1, x4
    ldr p5, [x1]
    add x1, x1, x4
    ldr p6, [x1]
    add x1, x1, x4
    ldr p7, [x1]
    add x1, x1, x4
    ldr p8, [x1]
    add x1, x1, x4
    ldr p9, [x1]
    add x1, x1, x4
    ldr p10, [x1]
    add x1, x1, x4
    ldr p11, [x1]
    add x1, x1, x4
    ldr p12, [x1]
    add x1, x1, x4
    ldr p13, [x1]
    add x1, x1, x4
    ldr p14, [x1]
    add x1, x1, x4
    ldr p15, [x1]
    isb
    ret

.global a64_restore_sve_zcr
a64_restore_sve_zcr:
    mrs x2, CurrentEL
    lsr x2, x2, #2
    cmp x2, #1
    b.lt 1f
    ldr x1, [x0, #8]
    msr zcr_el1, x1
    cmp x2, #2
    b.lt 1f
    ldr x1, [x0, #16]
    msr zcr_el2, x1
    cmp x2, #3
    b.lt 1f
    ldr x1, [x0, #24]
    msr zcr_el3, x1
1:
    isb
    ret

.global a64_restore_pauth
a64_restore_pauth:
    ldr x1, [x0, #0]
    msr S3_0_C2_C1_0, x1
    ldr x1, [x0, #8]
    msr S3_0_C2_C1_1, x1
    ldr x1, [x0, #16]
    msr S3_0_C2_C1_2, x1
    ldr x1, [x0, #24]
    msr S3_0_C2_C1_3, x1
    ldr x1, [x0, #32]
    msr S3_0_C2_C2_0, x1
    ldr x1, [x0, #40]
    msr S3_0_C2_C2_1, x1
    ldr x1, [x0, #48]
    msr S3_0_C2_C2_2, x1
    ldr x1, [x0, #56]
    msr S3_0_C2_C2_3, x1
    ldr x1, [x0, #64]
    msr S3_0_C2_C3_0, x1
    ldr x1, [x0, #72]
    msr S3_0_C2_C3_1, x1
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
