.section .text.boot, "ax"
.global _start
.extern a64_restorer_entry
.extern __gcpt_begin
.extern __payload_start

_start:
    ldr x0, 1f
    ldr x1, 2f
    ldr x16, 3f
    add x0, x0, #0x100, lsl #12
    ldr x2, [x0]
    ldr x3, 4f
    cmp x2, x3
    b.eq 5f
    br x1

5:
    mov sp, x16
    bl a64_restorer_entry

6:
    wfe
    b 6b

.align 3
1:
    .quad __gcpt_begin
2:
    .quad __payload_start
3:
    .quad __restorer_stack_top
4:
    .quad 0x0050414e53343641

.section .payload, "a"
.balign 8
.incbin PAYLOAD_PATH

.section .bss.stack, "aw", %nobits
.balign 16
.global __restorer_stack
__restorer_stack:
    .space 16384
.global __restorer_stack_top
__restorer_stack_top:
