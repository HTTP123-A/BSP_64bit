/* review_libm_crt2008 (09/12): the x87 transcendental instructions of the CRT 2008 math code, run on the REAL FPU.
**
** Why: fsin/fcos/fptan/fpatan/f2xm1 are accurate to about 1 ulp of the 64-bit significand but not correctly rounded,
** so a software model that rounds the exact value cannot predict the last bit when it falls next to a double midpoint
** (measured: about 1..4 differences of 1 ulp per million inputs). The game runs these instructions on the player's
** CPU; x86 and x64 processes can run the same instructions, so the port matches the game on that very CPU.
**
** Only the transcendentals (and the fprem1 loop in front of them) are hardware; every other step of the CRT code stays
** in the soft F80 arithmetic of crt2008_f80.h. The control word is saved and restored, the x87 stack is left empty.
** The caller's x87 stack must be empty (it always is in x64 code; x86 calling conventions require it at a call).
**
** MSVC / clang-cl only. x86: inline asm. x64: no inline asm, so a few bytes of machine code in their own read+execute
** section .x87hw (no ml64 step, build lines unchanged). Other targets use the software model.
*/
#ifndef crt2008_x87hw_h
#define crt2008_x87hw_h

#include "crt2008_f80.h"

/* 10-byte x87 extended <-> F80. Values here never reach the extended denormal range (|x| >= 2^-2200). */
typedef struct { unsigned char b[16]; } X87Ext;

static F80 x87hw_load(const X87Ext *x) {
    F80 r;
    uint64_t m;
    uint16_t se;
    int ex;
    memcpy(&m, x->b, 8);
    memcpy(&se, x->b + 8, 2);
    ex = se & 0x7FFF;
    r.s = (uint8_t)(se >> 15);
    r.m = m;
    r.e = 0;
    if (ex == 0x7FFF) r.k = (m << 1) ? F80_NAN : F80_INF;
    else if (!m) r.k = F80_ZERO;
    else { r.k = F80_NUM; r.e = ex - 16383; }
    return r;
}

static X87Ext x87hw_store(F80 a) {               /* finite values only (f2xm1 argument) */
    X87Ext x;
    uint64_t m = a.k == F80_NUM ? a.m : 0;
    uint16_t se = (uint16_t)(((unsigned)a.s << 15) | (a.k == F80_NUM ? (unsigned)(a.e + 16383) : 0u));
    memset(&x, 0, sizeof x);
    memcpy(x.b, &m, 8);
    memcpy(x.b + 8, &se, 2);
    return x;
}

#if defined(_M_X64)

#pragma section(".x87hw", execute, read)
#define X87_CODE __declspec(allocate(".x87hw")) static const unsigned char
/* prologue: save CW in the caller's home space, load CW 0x133F (PC64, nearest, all masked; the dispatcher's) */
#define X87_IN 0xD9, 0x7C, 0x24, 0x08,                   /* fnstcw [rsp+8]            */ \
               0x66, 0xC7, 0x44, 0x24, 0x10, 0x3F, 0x13, /* mov word [rsp+16], 133Fh  */ \
               0xD9, 0x6C, 0x24, 0x10                    /* fldcw [rsp+16]            */
#define X87_OUT 0xD9, 0x6C, 0x24, 0x08,                  /* fldcw [rsp+8]             */ \
                0xC3                                     /* ret                       */

X87_CODE x87code_fpatan[] = {                    /* (const double *y rcx, const double *x rdx, X87Ext *out r8) */
    X87_IN,
    0xDD, 0x01,                                  /* fld qword [rcx] */
    0xDD, 0x02,                                  /* fld qword [rdx] */
    0xD9, 0xF3,                                  /* fpatan          */
    0x41, 0xDB, 0x38,                            /* fstp tbyte [r8] */
    X87_OUT
};
X87_CODE x87code_f2xm1[] = {                     /* (const X87Ext *in rcx, X87Ext *out rdx) */
    X87_IN,
    0xDB, 0x29,                                  /* fld tbyte [rcx]  */
    0xD9, 0xF0,                                  /* f2xm1            */
    0xDB, 0x3A,                                  /* fstp tbyte [rdx] */
    X87_OUT
};
/* the CRT's own sequence (sin 0xBFE64D, cos 0xBFE7AD, tan 0xBFA08D): f; if C2 { fprem1 by the tword r8; f } */
#define X87_TRIG(op) \
    0xDD, 0x01,                                  /* fld qword [rcx]    */ \
    0xD9, op,                                    /* fsin / fcos / fptan */ \
    0xDF, 0xE0,                                  /* fnstsw ax          */ \
    0xF6, 0xC4, 0x04,                            /* test ah, 4 (C2)    */ \
    0x74, 0x12,                                  /* jz done            */ \
    0x41, 0xDB, 0x28,                            /* fld tbyte [r8]     */ \
    0xD9, 0xC9,                                  /* fxch st(1)         */ \
    0xD9, 0xF5,                                  /* L: fprem1          */ \
    0xDF, 0xE0,                                  /* fnstsw ax          */ \
    0xF6, 0xC4, 0x04,                            /* test ah, 4         */ \
    0x75, 0xF7,                                  /* jnz L              */ \
    0xDD, 0xD9,                                  /* fstp st(1)         */ \
    0xD9, op                                     /* fsin / fcos / fptan; done: */
X87_CODE x87code_sin[] = { X87_IN, X87_TRIG(0xFE), 0xDB, 0x3A, X87_OUT };      /* fstp tbyte [rdx] */
X87_CODE x87code_cos[] = { X87_IN, X87_TRIG(0xFF), 0xDB, 0x3A, X87_OUT };
X87_CODE x87code_tan[] = { X87_IN, X87_TRIG(0xF2), 0xDD, 0xD8, 0xDB, 0x3A, X87_OUT };   /* fstp st(0): the 1.0 */

typedef void (*X87Fn3)(const void *, const void *, const void *);
typedef void (*X87Fn2)(const void *, void *);

__declspec(guard(nocf)) static F80 x87hw_fpatan(double y, double x) {
    X87Ext o;
    ((X87Fn3)(uintptr_t)x87code_fpatan)(&y, &x, &o);
    return x87hw_load(&o);
}
__declspec(guard(nocf)) static F80 x87hw_f2xm1(F80 a) {
    X87Ext i = x87hw_store(a), o;
    ((X87Fn2)(uintptr_t)x87code_f2xm1)(&i, &o);
    return x87hw_load(&o);
}
/* kind 0 sin, 1 cos, 2 tan; x finite */
__declspec(guard(nocf)) static F80 x87hw_trig(int kind, double x, const unsigned char *tword_2pi) {
    X87Ext o;
    const unsigned char *code = kind == 0 ? x87code_sin : kind == 1 ? x87code_cos : x87code_tan;
    ((X87Fn3)(uintptr_t)code)(&x, &o, tword_2pi);
    return x87hw_load(&o);
}

#else /* _M_IX86 */

static F80 x87hw_fpatan(double y, double x) {
    X87Ext o;
    unsigned short save, cw = 0x133F;
    __asm {
        fnstcw save
        fldcw cw
        fld qword ptr y
        fld qword ptr x
        fpatan
        fstp tbyte ptr o
        fldcw save
    }
    return x87hw_load(&o);
}
static F80 x87hw_f2xm1(F80 a) {
    X87Ext i = x87hw_store(a), o;
    unsigned short save, cw = 0x133F;
    __asm {
        fnstcw save
        fldcw cw
        fld tbyte ptr i
        f2xm1
        fstp tbyte ptr o
        fldcw save
    }
    return x87hw_load(&o);
}
static F80 x87hw_trig(int kind, double x, const unsigned char *tword_2pi) {
    X87Ext o;
    unsigned short save, cw = 0x133F;
    __asm {
        fnstcw save
        fldcw cw
        mov ecx, tword_2pi
        fld qword ptr x
        cmp kind, 1
        je do_cos
        ja do_tan
        fsin
        fnstsw ax
        test ah, 4
        jz done
        fld tbyte ptr [ecx]
        fxch st(1)
    sin_red:
        fprem1
        fnstsw ax
        test ah, 4
        jnz sin_red
        fstp st(1)
        fsin
        jmp done
    do_cos:
        fcos
        fnstsw ax
        test ah, 4
        jz done
        fld tbyte ptr [ecx]
        fxch st(1)
    cos_red:
        fprem1
        fnstsw ax
        test ah, 4
        jnz cos_red
        fstp st(1)
        fcos
        jmp done
    do_tan:
        fptan
        fnstsw ax
        test ah, 4
        jz tan_pop
        fld tbyte ptr [ecx]
        fxch st(1)
    tan_red:
        fprem1
        fnstsw ax
        test ah, 4
        jnz tan_red
        fstp st(1)
        fptan
    tan_pop:
        fstp st(0)
    done:
        fstp tbyte ptr o
        fldcw save
    }
    return x87hw_load(&o);
}

#endif

#endif
