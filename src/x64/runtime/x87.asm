; x87.asm - the transcendental instructions of the chip for translated code (x64 still has them): same bits as the 32-bit game
.code
x87_sin proc
    fld qword ptr [rcx]
    fsin
    fstp qword ptr [rcx]
    ret
x87_sin endp
x87_cos proc
    fld qword ptr [rcx]
    fcos
    fstp qword ptr [rcx]
    ret
x87_cos endp
x87_tan proc
    fld qword ptr [rcx]
    fptan
    fstp st(0)
    fstp qword ptr [rcx]
    ret
x87_tan endp
x87_2xm1 proc
    fld qword ptr [rcx]
    f2xm1
    fstp qword ptr [rcx]
    ret
x87_2xm1 endp
x87_patan proc
    fld qword ptr [rcx]
    fld qword ptr [rdx]
    fpatan
    fstp qword ptr [rcx]
    ret
x87_patan endp
x87_yl2x proc
    fld qword ptr [rcx]
    fld qword ptr [rdx]
    fyl2x
    fstp qword ptr [rcx]
    ret
x87_yl2x endp
end
