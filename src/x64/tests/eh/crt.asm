; addresses of the game's own C run time (bsp_hybrid.exe): the test code is linked against them as absolute symbols, so the translated CRT of the exe does the work
.386
.model flat
option casemap:none
ab macro n, v
 public n
 n equ v
endm
ab ___CxxFrameHandler3, 0BF6B43h
ab __CxxThrowException@8, 0BF6885h
ab __except_handler3, 0BFB8F0h
ab __except_handler4, 0C07C90h
ab __SEH_prolog4, 0C07C00h
ab __SEH_epilog4, 0C07C45h
ab ___security_cookie, 0E15590h
ab @__security_check_cookie@4, 0BFE120h
ab __setjmp3, 0C034F4h
ab _longjmp, 0C03570h
ab ___CxxLongjmpUnwind@4, 0BF6BAFh
ab __chkstk, 0BF9410h
ab ??_7type_info@@6B@, 0D693D4h
ab __tls_array, 2Ch
ab __local_unwind2, 0C167C9h
ab __local_unwind4, 0C0DBC4h
ab __seh_longjmp_unwind@4, 0BFB9EEh
ab __seh_longjmp_unwind4@4, 0C0DC9Ah
ab ??_M@YGXPAXIIP6EX0@Z@Z, 0BF7C6Eh
ab ___std_terminate, 0C07A75h
ab __fltused, 9875h
ab __EH_prolog3, 0C03E6Bh
ab __EH_prolog3_catch, 0C03E9Eh
ab __EH_prolog3_GS, 0C03ED4h
ab __EH_prolog3_catch_GS, 0C03F0Ah
ab __EH_epilog3, 0C03F43h
ab __EH_epilog3_GS, 0C03F57h
ab __EH_epilog3_catch_GS, 0C03F66h
.data
 dd 0
end
