# lowstack_linux.S - run_on_stack of clean/lowstack.asm for the Linux boot (System V):
#   u64 run_on_stack(void* base, u64 size, u64 (*fn)(void*), void* arg): fn(arg) on the stack [base, base + size), memory prepared by
#   low_stack() (clean/lowstack.h, Linux part); returns fn's result. Linux keeps no stack bounds in a TEB, so only rsp moves.
#   (home_call is not needed on Linux: a thread that ends the run parks on the stack it is on, quit_linux.cpp.)
    .text
    .globl run_on_stack
run_on_stack:
    push %rbp
    mov %rsp, %rbp                  # frame chain for backtrace / gdb across the switch
    push %rbx
    push %r12
    mov %rsp, %rbx                  # the caller's stack
    lea (%rdi,%rsi), %rax
    and $-16, %rax                  # top of the new stack
    lea -16(%rax), %rsp
    mov %rbx, 0(%rsp)
    mov %rcx, %rdi                  # fn(arg)
    call *%rdx
    mov 0(%rsp), %rsp
    pop %r12
    pop %rbx
    pop %rbp
    ret
    .section .note.GNU-stack,"",@progbits
