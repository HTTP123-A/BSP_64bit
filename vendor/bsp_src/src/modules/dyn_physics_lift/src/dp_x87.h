#pragma once
#include "dp_env.h"

namespace dp {
// g5_split_dyn_physics_1212 (12/12): x86 asm wrappers are __declspec(noinline). Inlined, MSVC /O2 /Ob2 spent 9 min
// per instantiation on 0xC44780 / 0xC49A30 (thousands of inlined __asm blocks in one function); noinline: 26 s / 12 s.
// Same asm bodies, same semantics; cost = one call per x87 op (the wrappers already do fnstcw/fldcw).
// Keep the ten-byte x87 register between instructions. A qword store is
// the point where a result acquires the smaller binary64 exponent range.
struct Extended;

#if defined(_M_IX86)
__declspec(noinline) inline void dp_ext_load(void* outp, const void* a, const void* b, unsigned cw) {
    unsigned short saved;
    __asm {
        mov ecx, outp
        mov edx, a
        mov eax, b
        fld qword ptr [edx]
        fstp tbyte ptr [ecx]
    }
}
#else
extern "C" void dp_ext_load(void* outp, const void* a, const void* b, unsigned cw);
#endif

#if defined(_M_IX86)
__declspec(noinline) inline void dp_ext_store(void* outp, const void* a, const void* b, unsigned cw) {
    unsigned short saved;
    __asm {
        mov ecx, outp
        mov edx, a
        mov eax, b
        fnstcw saved
        fldcw word ptr cw
        fld tbyte ptr [edx]
        fstp qword ptr [ecx]
        fldcw saved
    }
}
#else
extern "C" void dp_ext_store(void* outp, const void* a, const void* b, unsigned cw);
#endif

#if defined(_M_IX86)
__declspec(noinline) inline void dp_ext_add(void* outp, const void* a, const void* b, unsigned cw) {
    unsigned short saved;
    __asm {
        mov ecx, outp
        mov edx, a
        mov eax, b
        fnstcw saved
        fldcw word ptr cw
        fld tbyte ptr [edx]
        fld tbyte ptr [eax]
        faddp st(1), st(0)
        fstp tbyte ptr [ecx]
        fldcw saved
    }
}
#else
extern "C" void dp_ext_add(void* outp, const void* a, const void* b, unsigned cw);
#endif

#if defined(_M_IX86)
__declspec(noinline) inline void dp_ext_sub(void* outp, const void* a, const void* b, unsigned cw) {
    unsigned short saved;
    __asm {
        mov ecx, outp
        mov edx, a
        mov eax, b
        fnstcw saved
        fldcw word ptr cw
        fld tbyte ptr [edx]
        fld tbyte ptr [eax]
        fsubp st(1), st(0)
        fstp tbyte ptr [ecx]
        fldcw saved
    }
}
#else
extern "C" void dp_ext_sub(void* outp, const void* a, const void* b, unsigned cw);
#endif

#if defined(_M_IX86)
__declspec(noinline) inline void dp_ext_div(void* outp, const void* a, const void* b, unsigned cw) {
    unsigned short saved;
    __asm {
        mov ecx, outp
        mov edx, a
        mov eax, b
        fnstcw saved
        fldcw word ptr cw
        fld tbyte ptr [edx]
        fld tbyte ptr [eax]
        fdivp st(1), st(0)
        fstp tbyte ptr [ecx]
        fldcw saved
    }
}
#else
extern "C" void dp_ext_div(void* outp, const void* a, const void* b, unsigned cw);
#endif

#if defined(_M_IX86)
__declspec(noinline) inline void dp_ext_mul(void* outp, const void* a, const void* b, unsigned cw) {
    unsigned short saved;
    __asm {
        mov ecx, outp
        mov edx, a
        mov eax, b
        fnstcw saved
        fldcw word ptr cw
        fld tbyte ptr [edx]
        fld tbyte ptr [eax]
        fmulp st(1), st(0)
        fstp tbyte ptr [ecx]
        fldcw saved
    }
}
#else
extern "C" void dp_ext_mul(void* outp, const void* a, const void* b, unsigned cw);
#endif

#if defined(_M_IX86)
__declspec(noinline) inline void dp_ext_sqrt(void* outp, const void* a, const void* b, unsigned cw) {
    unsigned short saved;
    __asm {
        mov ecx, outp
        mov edx, a
        mov eax, b
        fnstcw saved
        fldcw word ptr cw
        fld tbyte ptr [edx]
        fsqrt
        fstp tbyte ptr [ecx]
        fldcw saved
    }
}
#else
extern "C" void dp_ext_sqrt(void* outp, const void* a, const void* b, unsigned cw);
#endif

#if defined(_M_IX86)
__declspec(noinline) inline void dp_ext_compare(void* outp, const void* a, const void* b, unsigned cw) {
    unsigned short saved;
    __asm {
        mov ecx, outp
        mov edx, a
        mov eax, b
        fld tbyte ptr [eax]
        fld tbyte ptr [edx]
        fucompp
        fnstsw ax
        mov word ptr [ecx], ax
    }
}
#else
extern "C" void dp_ext_compare(void* outp, const void* a, const void* b, unsigned cw);
#endif

struct Extended {
    unsigned char bytes[10];
    Extended(double value = 0) { dp_ext_load(this, &value, nullptr, 0); }
    operator double() const {
        double result;
        dp_ext_store(&result, this, nullptr, 0x027f);
        return result;
    }
};

inline unsigned short ext_status(const Extended& a, const Extended& b) {
    unsigned short status;
    dp_ext_compare(&status, &a, &b, 0);
    return status & 0x4500;
}
inline bool operator!=(const Extended& a, const Extended& b) { return ext_status(a,b) != 0x4000; }
inline bool operator==(const Extended& a, const Extended& b) { return ext_status(a,b) == 0x4000; }
inline bool operator<(const Extended& a, const Extended& b) { return ext_status(a,b) == 0x0100; }
inline Extended ext_abs(Extended v) { v.bytes[9] &= 0x7f; return v; }
inline Extended operator-(Extended v) { v.bytes[9] ^= 0x80; return v; }

template<int PC> inline Extended ext_add(const Extended& a, const Extended& b) {
    Extended result;
    dp_ext_add(&result, &a, &b, PC == PC24 ? 0x007f : 0x027f);
    return result;
}

template<int PC> inline Extended ext_sub(const Extended& a, const Extended& b) {
    Extended result;
    dp_ext_sub(&result, &a, &b, PC == PC24 ? 0x007f : 0x027f);
    return result;
}

template<int PC> inline Extended ext_mul(const Extended& a, const Extended& b) {
    Extended result;
    dp_ext_mul(&result, &a, &b, PC == PC24 ? 0x007f : 0x027f);
    return result;
}

template<int PC> inline Extended ext_div(const Extended& a, const Extended& b) {
    Extended result;
    dp_ext_div(&result, &a, &b, PC == PC24 ? 0x007f : 0x027f);
    return result;
}

template<int PC> inline Extended ext_sqrt(const Extended& a) {
    Extended result;
    dp_ext_sqrt(&result, &a, nullptr, PC == PC24 ? 0x007f : 0x027f);
    return result;
}

// The CRT tests the exponent of a qword spill at BF7052. Positive inputs
// classified as infinity return the original ST0, even when the spill alone overflowed.
template<int PC> inline Extended ext_crt_sqrt(const Extended& value) {
    if (bitsd(double(value)) == 0x7ff0000000000000ull) return value;
    return ext_sqrt<PC>(value);
}

} // namespace dp
