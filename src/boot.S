.section .text.boot, "ax"
.global _start

_start:
    ldr x16, 1f
    br x16

.align 3
1:
    .quad __payload_start

.section .payload, "a"
.balign 8
.incbin PAYLOAD_PATH
