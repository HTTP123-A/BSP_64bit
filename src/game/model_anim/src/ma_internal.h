// ma_internal.h - shared helpers for every port file of port_model_anim_1211 (src/ma_model.cpp, src/ma_part_*.cpp).
// A part file: #include "ma_internal.h", define its ports with MA_DEF inside namespace ma, then register them:
//     static const MaEntry kPart[] = { {0x00B73A10, "BSP_MeshObjectPool_AllocateSlot", fn, pop, nargs, MA_EAX}, ... };
//     MA_REGISTER_PART(mesh, kPart);
// ma_table() = the core table of ma_model.cpp followed by every registered part (order of static init).
#pragma once
#include "ma_model.h"
#include <math.h>
#include <string.h>
#include <initializer_list>
#include <utility>
#ifdef _MSC_VER
#include <intrin.h>
#endif

namespace ma {
using u32 = uint32_t;
using u8 = uint8_t;

inline float bf(u32 v) { float f; memcpy(&f, &v, 4); return f; }
inline u32 fb(float f) { u32 v; memcpy(&v, &f, 4); return v; }

// _ftol 0xBF7420: truncation toward zero, 80000000h when out of range / NaN.
inline int32_t ftol(double v) {
    if (!(v > -2147483649.0 && v < 2147483648.0)) return INT32_MIN;
    return static_cast<int32_t>(v);
}
// LIBCRT_fmod 0xBF857A (x87 _CIfmod: fmod(ST1, ST0), exact). y == 0 or x inf -> NaN like the CRT.
inline double crt_fmod(double x, double y) { return fmod(x, y); }

struct X {
    ad::Mem m;
    MaCalls* c;
    template <class T> T& at(u32 a) const { return m.at<T>(a); }
    float& F(u32 a) const { return m.at<float>(a); }
    u32& U(u32 a) const { return m.at<u32>(a); }
    int32_t& I(u32 a) const { return m.at<int32_t>(a); }
    u8& B(u32 a) const { return m.at<u8>(a); }
    u32 vfn(u32 obj, u32 slot) const { return U(U(obj) + slot); }
    u32 call(u32 t, u32 ecx, std::initializer_list<u32> a = {}, u32 edx = 0) const {
        return c->call(c->ctx, t, ecx, edx, a.begin(), static_cast<int>(a.size()), 0, nullptr);
    }
    float callf(u32 t, u32 ecx, std::initializer_list<u32> a = {}, u32 edx = 0) const {
        float r = 0.0f;
        c->call(c->ctx, t, ecx, edx, a.begin(), static_cast<int>(a.size()), 1, &r);
        return r;
    }
};

// Guest address for an exe stack local passed to a child (&local). Game (stack_size 0): the host local itself.
struct Local {
    MaCalls* c;
    u32 saved;
    u32 addr;
    Local(MaCalls* cc, void* host, u32 size) : c(cc), saved(cc ? cc->stack_used : 0) {
        if (cc && cc->stack_size) {
            addr = cc->stack_lo + cc->stack_used;
            cc->stack_used += (size + 15u) & ~15u;
        } else {
            addr = static_cast<u32>(reinterpret_cast<uintptr_t>(host));
        }
    }
    ~Local() { if (c) c->stack_used = saved; }
};

#define MA_DEF(fname) static u32 fname(const ad::Region* r_, int n_, MaCalls* c_, u32 ecx, const u32* a, float* st0)
#define MA_X X x{ad::Mem{r_, n_}, c_}; (void)a; (void)st0; (void)ecx

// ---- part registry (function-local static: safe whatever the static-init order of the part files)
struct PartList { const MaEntry* e[32]; int n[32]; int parts; };
inline PartList& parts() { static PartList p{}; return p; }
struct PartReg {
    PartReg(const MaEntry* e, int n) { PartList& p = parts(); if (p.parts < 32) { p.e[p.parts] = e; p.n[p.parts] = n; ++p.parts; } }
};
#define MA_REGISTER_PART(tag, arr) \
    static ::ma::PartReg g_part_##tag(arr, static_cast<int>(sizeof(arr) / sizeof(arr[0])));

}  // namespace ma
