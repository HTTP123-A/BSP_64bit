// lane_env.h - Env 1 lan cho guns fast (09/12): chay LAI dung ma khop bit (..\src\guns_*.h, khong sua) tren du lieu
// cua 1 lan SoA. Dung cho (1) duong roi ve (fallback) khi kernel fast nam sat nguong quyet dinh, (2) ban chuan so
// trong harness. Ham con chua port goi qua hook do nguoi dung cap (ngu nghia that, khong phai stub ngau nhien).
#pragma once
#include "../src/guns_aa.h"
#include "../src/guns_fire.h"

namespace guns_fast {
using namespace guns;

struct LaneEnv;
typedef u32 (*lane_hook_fn)(void* user, LaneEnv& e, u32 target, u32 ecx, u32 edx, const u32* a, int n, int kind,
                            double* st0);

struct LaneEnv {
    u8* mem;
    u32 base;
    u32 size;
    u32 next;          // dinh vung bien cuc bo (local)
    u32 lend;
    u32 fault = 0;
    lane_hook_fn hook = nullptr;
    void* user = nullptr;

    u8* at(u32 a, u32 n) {
        if (a < base || (uint64_t)a + n > (uint64_t)base + size) {
            if (!fault) fault = a ? a : 1;
            return nullptr;
        }
        return mem + (a - base);
    }
    u8 r8(u32 a) { u8* p = at(a, 1); return p ? *p : 0; }
    u16 r16(u32 a) { u8* p = at(a, 2); u16 v = 0; if (p) std::memcpy(&v, p, 2); return v; }
    u32 r32(u32 a) { u8* p = at(a, 4); u32 v = 0; if (p) std::memcpy(&v, p, 4); return v; }
    float rf(u32 a) { return fbits(r32(a)); }
    void w8(u32 a, u8 v) { u8* p = at(a, 1); if (p) *p = v; }
    void w16(u32 a, u16 v) { u8* p = at(a, 2); if (p) std::memcpy(p, &v, 2); }
    void w32(u32 a, u32 v) { u8* p = at(a, 4); if (p) std::memcpy(p, &v, 4); }
    void wf(u32 a, float v) { w32(a, bitsf(v)); }
    void wv3(u32 a, float x, float y, float z) { wf(a, x); wf(a + 4, y); wf(a + 8, z); }

    u32 local_mark() { return next; }
    void local_release(u32 m) { next = m; }
    u32 local(u32 n) {
        const u32 a = next;
        next += (n + 15u) & ~15u;
        if (next > lend && !fault) fault = a;
        return a;
    }
    CallRet call(u32 target, u32 ecx, const u32* args, int n, int kind, u32 edx = 0) {
        double st = 0.0;
        const u32 r = hook ? hook(user, *this, target, ecx, edx, args, n, kind, &st) : 0;
        return CallRet{r, st};
    }
};

// Bo nho 1 lan: 32 KB, dia chi 32-bit gia tu 0x00100000. Vung local o 24..32 KB.
struct LaneMem {
    static constexpr u32 kBase = 0x00100000;
    static constexpr u32 kSize = 0x8000;
    alignas(16) u8 buf[kSize];
    LaneEnv env(lane_hook_fn h, void* user) {
        LaneEnv e{buf, kBase, kSize, kBase + 0x6000, kBase + kSize};
        e.hook = h;
        e.user = user;
        return e;
    }
};

// ------------------------------------------------------------------ ngu nghia that cua ham exe nho (doc asm 09/12)
// 0x42B2F0 Vec3Length(thiscall v*): s = (y*y + x*x) + z*z trong thanh ghi (R theo PC) roi FSTP dword;
// s > 1e-10 (qword [0xCE3820]) -> sqrt (_CIsqrt, lam tron dung) -> float; nguoc lai 0.
template <class R>
inline float vec3len_42b2f0(float x, float y, float z) {
    const float s = (float)(((R)y * y + (R)x * x) + (R)z * z);
    return ((double)s > 1e-10) ? (float)std::sqrt((double)s) : 0.0f;
}
inline float vec3len_pc(float x, float y, float z) {
    return pc_mode() == PC53 ? vec3len_42b2f0<double>(x, y, z) : vec3len_42b2f0<float>(x, y, z);
}
// 0x415690 ClampInPlace(fastcall ecx=x*, edx=lo*, [hi*]): lo > x -> lo; x > hi -> hi; con lai x (NaN giu NaN).
inline float clamp_415690(float x, float lo, float hi) {
    if (lo > x) return lo;
    if (x > hi) return hi;
    return x;
}

}  // namespace guns_fast
