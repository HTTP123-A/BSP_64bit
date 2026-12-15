; lowstack.asm - u64 run_on_stack(void* base, u64 size, u64 (*fn)(void*), void* arg)
; Runs fn(arg) on the stack [base, base + size), memory prepared by low_stack() in lowstack.h; returns its result.
; The 64-bit TEB gets the new StackBase / StackLimit / DeallocationStack, so __chkstk, C++ throw / catch, SEH, RtlCaptureStackBackTrace work inside fn.
; An exception must not leave fn (no unwinding across the two stacks); catch it inside.
.code
run_on_stack PROC FRAME
    push rbp
    .pushreg rbp
    push rbx
    .pushreg rbx
    push rsi
    .pushreg rsi
    push rdi
    .pushreg rdi
    sub rsp, 28h
    .allocstack 28h
    .endprolog
    mov rbx, rsp
    mov rax, gs:[8]
    mov rsi, rax
    mov rax, gs:[10h]
    mov rdi, rax
    mov rax, gs:[1478h]
    mov rbp, rax
    lea rax, [rcx + rdx]
    and rax, -16
    ; save old values at the top of the new stack
    mov gs:[8], rax
    lea r10, [rcx + 11000h]
    mov gs:[10h], r10                     ; lowest page in use; the guard page lies under it (low_stack in lowstack.h)
    mov gs:[1478h], rcx
    lea rsp, [rax - 60h]
    mov [rsp + 20h], rbx
    mov [rsp + 28h], rsi
    mov [rsp + 30h], rdi
    mov [rsp + 38h], rbp
    mov rcx, r9
    call r8
    mov rbx, [rsp + 20h]
    mov rsi, [rsp + 28h]
    mov rdi, [rsp + 30h]
    mov rbp, [rsp + 38h]
    mov gs:[8], rsi
    mov gs:[10h], rdi
    mov gs:[1478h], rbp
    mov rsp, rbx
    add rsp, 28h
    pop rdi
    pop rsi
    pop rbx
    pop rbp
    ret
run_on_stack ENDP
; void home_call(void (*fn)()) - only on a stack entered with run_on_stack, outside every other stack switch: goes back to the stack of Windows, restores the three TEB fields, calls fn there. Never returns
home_call PROC
    mov r11, rcx
    mov rax, gs:[8]
    mov rbx, [rax - 40h]
    mov rsi, [rax - 38h]
    mov rdi, [rax - 30h]
    mov rbp, [rax - 28h]
    mov rsp, rbx
    mov gs:[8], rsi
    mov gs:[10h], rdi
    mov gs:[1478h], rbp
    call r11
    int 3
home_call ENDP
END
