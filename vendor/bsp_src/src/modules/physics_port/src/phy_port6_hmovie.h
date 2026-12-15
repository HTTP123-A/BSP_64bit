// phy_port6_hmovie.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
// 460B80 BSP_EngineMovie_Construct: dat truong self, roi (neu vector tinh E18550 rong) dung 32 MovieActionType qua
// 45D480 (thiscall, 8 NativeString + 6 int THEO GIA TRI, ret 58h) -> 460AD0 push_back -> 45CFC0 huy ban tam.
// Bang du lieu sinh TU DONG tu asm5\00460b80_*.asm (tool kiem chat tung lenh, xem notes_port6_hmovie.md).
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {
namespace p6hmovie {

enum : u32 { StrResize = 0x41DD40, Memcpy = 0xBF7680, StrFromC = 0x41E870, ActCtor = 0x45D480, VecPush = 0x460AD0,
             ActDtor = 0x45CFC0, ActVec = 0xE18550, kActSz = 0x58 };
enum : u8 { I = 0, R = 1, A = 2 };
// Token theo THU TU PUSH cua exe (token dau = doi so cuoi). I: int v; R: chuoi dung bang Resize(n, 1) + memcpy(p, v,
// size + 1) (exe xoa 0 truoc); A: chuoi dung bang 41E870(v) (= ctor tu C string).
struct Tok { u8 k; u32 v; u32 n; };
static const Tok kActs[32][14] = {
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5378,7}, {R,0xCE536C,10}},
    {{I,0x1,0}, {R,0xCE5364,7}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5358,9}, {I,0x1,0}, {R,0xCE5350,7}, {R,0xCE5344,10}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5330,18}, {R,0xCE5328,5}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE5318,14}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE5308,13}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5358,9}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE52FC,9}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE52F0,10}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE52DC,17}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE52C8,17}, {R,0xCE52C0,7}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE52B4,11}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE52AC,6}, {R,0xCE52A4,7}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE5290,16}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5284,8}, {I,0x1,0}, {R,0xCE5278,8}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE5260,20}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5378,7}, {R,0xCE5248,21}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE52F0,10}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE5238,13}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5214,32}, {R,0xCE520C,7}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE51F8,18}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5214,32}, {R,0xCE520C,7}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE51E4,19}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE51D0,19}, {R,0xCE52C0,7}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE51B8,21}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE51B0,7}, {I,0x1,0}, {R,0xCE51A8,7}, {I,0x1,0}, {R,0xCE51A0,6}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE5194,8}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE516C,37}, {R,0xCE5164,6}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE5158,9}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE52F0,10}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE5148,12}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5140,4}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE5138,4}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE5130,5}, {I,0x1,0}, {R,0xCE5128,6}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE511C,9}},
    {{I,0x1,0}, {R,0xCE5364,7}, {I,0x1,0}, {R,0xCE50F4,38}, {R,0xCE50EC,5}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE50E0,10}, {I,0x0,0}, {R,0xCE3A0C,0}, {R,0xCE50D0,15}},
    {{I,0x0,0}, {R,0xCE3A0C,0}, {I,0x1,0}, {R,0xCE50C4,9}, {A,0xCE50B8,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE50AC,0}},
    {{I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE5140,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE50A0,0}},
    {{I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE5090,0}, {A,0xCE5088,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE507C,0}},
    {{I,0x1,0}, {A,0xCE5074,0}, {I,0x1,0}, {A,0xCE5050,0}, {A,0xCE5044,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE5038,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE5028,0}},
    {{I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE5010,0}, {A,0xCE5008,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE4FFC,0}},
    {{I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE4FF4,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE4FE4,0}},
    {{I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE4FDC,0}, {A,0xCE4FD4,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE4FC4,0}},
    {{I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE4FB4,0}, {A,0xCE4FAC,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE4F9C,0}},
    {{I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE4FB4,0}, {A,0xCE4F94,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE4F84,0}},
    {{I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE4F7C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE4F6C,0}},
    {{I,0x0,0}, {A,0xCE3A0C,0}, {I,0x1,0}, {A,0xCE4F60,0}, {A,0xCE4F58,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {I,0x0,0}, {A,0xCE3A0C,0}, {A,0xCE4F4C,0}},
};

}  // namespace p6hmovie

// thiscall, khong tham so stack (ret), eax = self.
template <class E>
u32 engine_movie_construct(E& e, u32 s) {
    using namespace p6hmovie;
    e.w32(s + 0x58, 0);
    e.w32(s + 0x5C, 0);
    e.w32(s + 0x68, 0);
    e.w32(s + 0x6C, 0);
    e.w32(s + 0x70, 0);
    e.w32(s + 4, 0);                                   // movss 0.0f
    for (u32 o = 8; o <= 0x54; o += 4) e.w32(s + o, 0);
    e.wf(s, 15.0f);                                    // [CE5380] = 15
    e.w32(s + 0x60, 0);
    const u32 first = e.r32(ActVec + 4);
    if (first != 0) {
        const i32 d = (i32)(e.r32(ActVec + 8) - first);
        if (d / (i32)kActSz != 0) return s;            // imul 2E8BA2E9h / sar 4 = chia nguyen 88 (cat ve 0)
    }
    for (const auto& act : kActs) {
        const u32 mk = e.local_mark();
        u32 args[22];
        int k = 22;                                    // token dau (push dau) = dword cao nhat
        for (const Tok& t : act) {
            if (t.k == I) {
                args[--k] = t.v;
                continue;
            }
            // NativeString theo gia tri: exe dung tai cho tren vung doi so; port dung o Env.local roi chep 2 dword
            // (+0 size, +4 ptr -> heap pool, khong tu tro -> chep bit an toan; 45D480 huy ban sao, port khong huy goc).
            const u32 S = e.local(8);
            if (t.k == R) {
                e.w32(S, 0);
                e.w32(S + 4, 0);
                call_v(e, StrResize, S, {t.n, 1});
                const u32 p = e.r32(S + 4);
                if (p) call_v(e, Memcpy, 0, {p, t.v, e.r32(S) + 1});
            } else {
                call_i(e, StrFromC, S, {t.v});
            }
            k -= 2;
            args[k] = e.r32(S);
            args[k + 1] = e.r32(S + 4);
        }
        const u32 rec = e.local(kActSz);
        const u32 r = e.call(ActCtor, rec, args, 22, RET_EAX).eax;
        call_v(e, VecPush, ActVec, {r});
        call_v(e, ActDtor, rec, {});
        e.local_release(mk);
    }
    return s;
}

template <class E>
int dispatch6_hmovie(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)a; (void)n; (void)st0;
    switch (fn) {
    case 0x460B80: *eax = engine_movie_construct(e, self); return 0;
    default: return 1;
    }
}

}  // namespace phy
