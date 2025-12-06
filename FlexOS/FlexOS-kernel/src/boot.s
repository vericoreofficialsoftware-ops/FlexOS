/* src/boot.S - minimal entry that sets up stack and calls kmain */
.global _start
.section .text
_start:
    cli                     /* disable interrupts */
    xor %rbp, %rbp
    mov $stack_top, %rsp    /* set stack */
    call kmain
.hang:
    hlt
    jmp .hang

.section .bss
    .space 16384
    .globl stack_top
stack_top:
