
.section .text
.globl _start

_start:
    la sp, stack_top
    call kernel_main

hang:
    j hang

.section .bss
.align 12
stack:
    .space 16384
stack_top:
