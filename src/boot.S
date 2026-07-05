.section .text.boot, "ax"
.global _start
.extern a64_restorer_entry
.extern __gcpt_begin
.extern __payload_start
.extern __payload_end

_start:
    ldr x0, 1f
    ldr x1, 2f
    ldr x2, 3f
    ldr x16, 4f
    mov sp, x16
    bl a64_restorer_entry

    cbz x0, 5f
    br x0
5:
    wfe
    b 5b

.align 3
1:
    .quad __gcpt_begin
2:
    .quad __payload_start
3:
    .quad __payload_end
4:
    .quad __restorer_stack_top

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
