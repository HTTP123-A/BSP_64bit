// dp_lift.h - tien ich cho ham dich may (dp_lifted.h, sinh boi tools\fxlift.py) - port_effect_1211.
// Ham lift: template<int PC, class E> CallRet l_<va>(E& e, u32 ecx, u32 edx, u32 esp)
//   esp = dia chi 32-bit cua o "dia chi tra ve"; doi so o [esp+4]..; ham dung bo nho DUOI esp lam stack.
//   Thanh ghi vao khac (eax/ebx/esi/edi/ebp) lay tu e.rin(k). Khi ret: e.ret_esp(esp sau ret) de harness / thunk
//   kiem "ret N" (luat 11/12 03:3x).
// Env can them (ngoai r8..w32/call cua dp_env.h): sr*/sw* (truy cap stack - cung bo nho), r64/r64f/w64/w64f,
//   retslot(addr, ret) (ghi dia chi tra ve vao stack nhu lenh call), trap(addr) (lenh khong dich duoc / int3 / chia 0),
//   callx(...) (ham con doc them eax/ebx/esi/edi), x87crt(target, v) (ham CRT x87 _CIxxx: ST0 -> ST0).
#pragma once
#include "dp_core.h"
#include "dp_x87.h"

namespace dp {

using i64 = int64_t;

struct X {          // thanh ghi XMM (chi dung lane 0 cho lenh *ss)
    u32 u[4];
};

inline bool par8(u8 v) {   // PF: so bit 1 chan
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return (v & 1) == 0;
}

// div r/m32: edx:eax / d -> eax = thuong, edx = du. false = #DE (chia 0 / tran) -> trap.
inline bool div32(u32& eax, u32& edx, u32 d) {
    if (d == 0) return false;
    const u64 n = ((u64)edx << 32) | eax;
    const u64 q = n / d;
    if (q > 0xFFFFFFFFull) return false;
    eax = (u32)q;
    edx = (u32)(n % d);
    return true;
}
inline bool idiv32(u32& eax, u32& edx, u32 d) {
    if (d == 0) return false;
    const i64 n = (i64)(((u64)edx << 32) | eax);
    const i64 dv = (i64)(i32)d;
    if (n == INT64_MIN && dv == -1) return false;
    const i64 q = n / dv;
    if (q > INT32_MAX || q < INT32_MIN) return false;
    eax = (u32)(i32)q;
    edx = (u32)(i32)(n % dv);
    return true;
}

// lam tron theo RC cua control word x87 (bit 10-11): 0 nearest-even, 1 xuong, 2 len, 3 ve 0
inline double rnd_rc(double v, u16 cw) {
    if (v != v || std::isinf(v)) return v;
    switch ((cw >> 10) & 3) {
    case 0: return std::nearbyint(v);       // moi truong C mac dinh: FE_TONEAREST
    case 1: return std::floor(v);
    case 2: return std::ceil(v);
    default: return std::trunc(v);
    }
}
// FISTP dword/qword theo RC; ngoai dai / NaN -> "integer indefinite" (0x80000000 / 0x8000000000000000)
inline i32 fist32rc(double v, u16 cw) {
    const double r = rnd_rc(v, cw);
    if (!(r >= -2147483648.0 && r <= 2147483647.0)) return (i32)0x80000000;
    return (i32)r;
}
inline i64 fist64rc(double v, u16 cw) {
    const double r = rnd_rc(v, cw);
    if (!(r >= -9223372036854775808.0 && r < 9223372036854775808.0)) return INT64_MIN;
    return (i64)r;
}

}  // namespace dp
