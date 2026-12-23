# x87_linux.S - runtime/x87.asm for the Linux boot (System V: the first argument in rdi, the second in rsi): the chip's own transcendental
# instructions for translated code, the same bits as the 32-bit game.
    .text
    .globl x87_sin, x87_cos, x87_tan, x87_2xm1, x87_patan, x87_yl2x
x87_sin:
    fldl (%rdi)
    fsin
    fstpl (%rdi)
    ret
x87_cos:
    fldl (%rdi)
    fcos
    fstpl (%rdi)
    ret
x87_tan:
    fldl (%rdi)
    fptan
    fstp %st(0)
    fstpl (%rdi)
    ret
x87_2xm1:
    fldl (%rdi)
    f2xm1
    fstpl (%rdi)
    ret
x87_patan:
    fldl (%rdi)
    fldl (%rsi)
    fpatan
    fstpl (%rdi)
    ret
x87_yl2x:
    fldl (%rdi)
    fldl (%rsi)
    fyl2x
    fstpl (%rdi)
    ret
    .section .note.GNU-stack,"",@progbits
