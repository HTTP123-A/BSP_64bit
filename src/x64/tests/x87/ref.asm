; the chip itself under a control word: void x_op(double* r, const double* a, const double* b, const unsigned short* cw)
.code
op macro name, ins
name proc
    sub rsp, 8
    fnstcw word ptr [rsp]
    fldcw word ptr [r9]
    fld qword ptr [rdx]
    fld qword ptr [r8]
    ins st(1), st(0)
    fstp qword ptr [rcx]
    fldcw word ptr [rsp]
    add rsp, 8
    ret
name endp
endm
op x_add, faddp
op x_sub, fsubp
op x_mul, fmulp
op x_div, fdivp
x_sqrt proc
    sub rsp, 8
    fnstcw word ptr [rsp]
    fldcw word ptr [r9]
    fld qword ptr [rdx]
    fsqrt
    fstp qword ptr [rcx]
    fldcw word ptr [rsp]
    add rsp, 8
    ret
x_sqrt endp
end
