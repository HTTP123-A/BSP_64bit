// mission.h - hard_lift group mission (namespace hl::mission). CHUA THU trong game.
//
// 004DFB70 BSP_Game_LoadMissionScene (thiscall ecx = Game, no stack args, ret 0, return value unused).
// Frame: push ebp; lea ebp,[esp-74h]; sub esp,74h; EH frame (state at [ebp-4]); locals live at [ebp-2Ch .. ebp+70h].
// The port keeps ONE local block of B0h bytes and uses the same EBP-relative offsets as the exe (bp = block + 30h),
// so every local address passed to a child is the exe's (normalised 'LOC' in the harness). The EH state writes
// ([ebp-4]) and the fs:[0] registration have no effect outside the frame and are not reproduced.
// Every child stays in the exe. Strings: NativeString {len, ptr} (8 bytes), freed by
//   SizedStoragePool_GetSingleton() -> ReturnBlock(ptr, len+1, 1).
// Phases (helpers below): p1 reset/participants, p2 loading screen, p3 scene FileBlock, p4 scene read + Lua tables,
// p5 scene contents/interface/recon, p6 localisation table names, p7 tree/avoid zones/input/session,
// p8 stage scripts, p9 language messages, p10 DLC warnings + AI + end.
#pragma once
#include "hl_core.h"
namespace hl {
namespace mission {

constexpr u32 kEmpty = 0xE18B1Cu;      // "" (bss)
constexpr u32 kInvParam = 0xBF6713u;

template <class E> inline CallRet vc(E& e, u32 obj, u32 off, std::initializer_list<u32> a, int kind) {
    return e.call(vfn(e, obj, off), obj, a.begin(), (int)a.size(), kind);
}
template <class E> inline u32 slen(E& e, u32 p) {
    u32 n = 0;
    while (e.r8(p + n)) ++n;
    return n;
}
// GetSingleton() ; ReturnBlock(ptr, len+1, 1)
template <class E> inline void ns_free(E& e, u32 len, u32 ptr) {
    const u32 pool = call_i(e, 0x419CC0, 0, {});
    call_v(e, 0xBD1510, pool, {ptr, len + 1u, 1u});
}
template <class E> inline void ns_resize(E& e, u32 s, u32 n) { call_v(e, 0x41DD40, s, {n, 1u}); }
template <class E> inline void mcpy(E& e, u32 d, u32 s, u32 n) { call_v(e, 0xBF7680, 0, {d, s, n}); }
template <class E> inline void invparam(E& e) { call_v(e, 0xBF6713, 0, {}); }
// s = {0,0}; Resize(s, n); if (s.ptr) memcpy(s.ptr, lit, s.len + 1)
template <class E> inline void ns_lit(E& e, u32 s, u32 lit, u32 n) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    ns_resize(e, s, n);
    const u32 p = e.r32(s + 4);
    if (p) mcpy(e, p, lit, e.r32(s) + 1u);
}
// free S if ptr != 0 (both fields read now)
template <class E> inline void ns_drop(E& e, u32 s) {
    const u32 p = e.r32(s + 4);
    if (p) ns_free(e, e.r32(s), p);
}
template <class E> inline u32 rec_cur(E& e, u32 g) { return e.r32(g + e.r32(g + 0x18EC) * 4u + 0x18CC); }
// mission name source: [this+5FCh] ? +90Ch : (S68 = "" , flags |= bit)
template <class E> inline u32 name_src(E& e, u32 self, u32 bp, u32 bit) {
    const u32 m = e.r32(self + 0x5FC);
    if (m) return m + 0x90C;
    ns_lit(e, bp + 0x68, 0xCE3A0C, 0);
    e.w32(bp + 0x70, e.r32(bp + 0x70) | bit);
    return bp + 0x68;
}

// ---------------------------------------------------------------- p1 004DFB70..004DFDD5
template <class E> void p1(E& e, u32 self, u32 bp) {
    e.w32(bp + 0x70, 0);
    e.w8(self + 0x1EE7, 0);
    u32 snd = e.r32(0xF8BBD8);
    const float lvl = e.rf(snd + 0x6C);
    e.w32(bp + 0x4C, self);
    if (!(lvl == 0.0f)) {                         // ucomiss ; jnp skips only on ordered equal
        e.w32(snd + 0x6C, 0);
        snd = e.r32(0xF8BBD8);
        call_v(e, 0xA7A440, snd, {xcopy(e.r32(snd + 0x4C))});
    }
    call_v(e, 0x4CD0F0, self, {1u, 0u, 1u});
    e.w8(0xF874FD, 0);
    e.w32(0xE08178, 0x3F800000u);
    e.w32(0xE0E35C, 0x3F800000u);
    e.w8(0xE0E2FC, 1);
    e.w8(self + 0x610, 0);
    call_v(e, 0x76DA60, self + 0x1EF0, {});
    if (e.r32(self + 0x1FE4) != 0) {
        u32 h = e.r32(0xE18A64);
        call_v(e, 0x4CEC60, 0xE18A60, {e.r32(h + 4)});
        h = e.r32(0xE18A64); e.w32(h + 4, h);
        h = e.r32(0xE18A64); e.w32(0xE18A68, 0); e.w32(h, h);
        h = e.r32(0xE18A64); e.w32(h + 8, h);
        h = e.r32(0xE18A70);
        call_v(e, 0x4C1FF0, 0xE18A6C, {e.r32(h + 4)});
        h = e.r32(0xE18A70); e.w32(h + 4, h);
        h = e.r32(0xE18A70); e.w32(0xE18A74, 0); e.w32(h, h);
        h = e.r32(0xE18A70); e.w32(h + 8, h);
        e.w8(0xE188BD, 0);
        for (u32 k = 0; k < 8; ++k) {
            const u32 a = self + 0x758 + k * 0x118;
            e.w8(a - 2, 0);
            e.w16(a, 0xFFFD);
            e.w8(a + 8, 0);
        }
        const u32 g = e.r32(0xE188A8);
        const u32 edx = e.r32(rec_cur(e, g) + 0x28);
        const u32 esi = e.r32(e.r32(0xE198AC) + 0x5C) + 0x24;
        const u32 ecx = e.r32(self + 0x60C);
        e.w32(bp + 0x5C, edx);
        const u32 ebx = call_i(e, 0x5D7070, ecx, {});
        const u32 b = e.r32(esi + 4);
        bool bad = b == 0;
        if (!bad) {
            const i32 diff = (i32)(e.r32(esi + 8) - b);
            i32 hi = (i32)(((i64)diff * (i64)(i32)0x79D06A97) >> 32);
            hi >>= 9;
            const u32 cnt = (u32)hi + ((u32)hi >> 31);
            bad = !(ebx < cnt);
        }
        if (bad) invparam(e);
        const u32 ms = ebx * 0x434u + e.r32(esi + 4);
        call_edx(e, 0x626930, ms, e.r32(bp + 0x5C), {}, RET_VOID);
    } else {
        call_v(e, 0x4BB160, self, {});
        u32 ecx = e.r32(0xF88A38);
        if (!ecx) ecx = kEmpty;
        const u32 pa = e.r32(self + 0x6A0) ? self + 0x6A0 : self + 0x68C;
        u32 eax = e.r32(pa + 4);
        if (!eax) eax = kEmpty;
        const u32 r = call_i(e, 0x4BB440, self, {0u, 0u, eax, ecx, 0u, 0u, 0u, 0u, 0u});
        e.w32(self + 0x18CC, r);
        e.w32(r + 0x20, 0);
        e.w32(r + 0x28, e.r32(self + 0x1030));
        e.w32(r + 0x24, e.r32(self + 0x102C));
        e.w32(self + 0x18EC, 0);
        const u32 v = e.r32(e.r32(self + 0x18CC) + 0x28);
        const u32 r4 = e.r32(self + 0x18DC);
        e.w32(r4 + 0x28, v == 0 ? 1u : 0u);
    }
    u32 o = e.r32(0xE198AC);
    if (o) {
        vc(e, o, 0, {1u}, RET_VOID);
        e.w32(0xE198AC, 0);
    }
    o = e.r32(0xE198B4);
    if (o) {
        if (e.r32(self + 0x1FE4) == 0) {
            vc(e, o, 0, {1u}, RET_VOID);
            e.w32(0xE198B4, 0);
        } else {
            call_v(e, 0x6878F0, o, {});
        }
    }
}

// ---------------------------------------------------------------- p2 004DFDD5..004DFEB9
template <class E> void p2(E& e, u32 self, u32 bp) {
    const u32 m = e.r32(self + 0x5D4);
    const u32 lit = m == 10 ? 0xCE7EF0u : (m == 11 ? 0xCE7ED8u : 0xCE7EC4u);
    e.w32(bp + 0x68, 0);
    e.w32(bp + 0x6C, 0);
    ns_resize(e, bp + 0x68, slen(e, lit));
    const u32 p = e.r32(bp + 0x6C);
    if (p) mcpy(e, p, lit, e.r32(bp + 0x68) + 1u);
    call_v(e, 0xBE0A30, bp + 8, {bp + 0x68, 1u});
    ns_drop(e, bp + 0x68);
    call_v(e, 0x57D0C0, 0, {});
    call_v(e, 0x57CB60, 1, {});
    call_v(e, 0xBDCB30, bp + 8, {});
    const u32 s = e.r32(self + 0x7188);
    if (s) {
        const u32 q = e.r32(s + 0x18);
        if (q) ns_free(e, e.r32(s + 0x14), q);
        call_v(e, 0xBF65AC, 0, {s});
        e.w32(self + 0x7188, 0);
    }
}

// ---------------------------------------------------------------- p3 004DFEB9..004E0041
template <class E> void p3(E& e, u32 self, u32 bp) {
    call_v(e, 0x4DC6A0, self, {});
    const u32 fb = call_i(e, 0xBF681B, 0, {0x1Cu});
    e.w32(bp + 0x5C, fb);
    if (!fb) {
        e.w32(bp + 0x5C, 0);
    } else {
        u32 src = e.r32(self + 0x5FC);
        if (src) {
            src += 0x90C;
        } else {
            src = call_i(e, 0x41E870, bp + 0x34, {0xCE3A0Cu});
            e.w32(bp + 0x70, 1);
        }
        const u32 sn = call_edx(e, 0x4CD7F0, bp + 0x50, src, {1u}, RET_EAX).eax;
        e.w32(bp + 0x70, e.r32(bp + 0x70) | 2u);
        e.w32(bp + 0x3C, 0);
        e.w32(bp + 0x40, 0);
        ns_resize(e, bp + 0x3C, 2);
        if (e.r32(bp + 0x40)) mcpy(e, e.r32(bp + 0x40), 0xCE7EC0, e.r32(bp + 0x3C) + 1u);
        e.w32(bp + 0x70, e.r32(bp + 0x70) | 4u);
        const u32 cat = call_i(e, 0x4261A0, bp + 0x3C, {bp + 0x60, sn});
        e.w32(bp + 0x70, e.r32(bp + 0x70) | 8u);
        e.w32(bp + 0x5C, call_i(e, 0xBE0A30, fb, {cat, 1u}));
    }
    static const u32 bits[4] = {8u, 4u, 2u, 1u};
    static const u32 strs[4] = {0x60u, 0x3Cu, 0x50u, 0x34u};
    for (int k = 0; k < 4; ++k) {
        if (e.r32(bp + 0x70) & bits[k]) {
            e.w32(bp + 0x70, e.r32(bp + 0x70) & ~bits[k]);
            ns_drop(e, bp + strs[k]);
        }
    }
}

// ---------------------------------------------------------------- p4 004E0146..004E0356
template <class E> void p4(E& e, u32 self, u32 bp) {
    e.w8(0xE0AF20, 0);
    e.w32(bp + 0x44, 0);
    e.w32(bp + 0x48, 0);
    ns_resize(e, bp + 0x44, 0x1B);
    const u32 ebx = e.r32(bp + 0x48);
    if (ebx) {
        const u32 n = e.r32(bp + 0x44) + 1u;
        mcpy(e, ebx, 0xCE7EA4, n);
        const u32 pool = call_i(e, 0x419CC0, 0, {});
        call_v(e, 0xBD1510, pool, {ebx, n, 1u});
    }
    call_v(e, 0x874640, 0, {0u});
    call_v(e, 0x6AD600, e.r32(self + 0x21D8), {});
    u32 edx = e.r32(self + 0x604);
    if (!edx) edx = kEmpty;
    const u32 m = e.r32(self + 0x5FC);
    u32 ecx = e.r32(m + 0x910);
    if (!ecx) ecx = kEmpty;
    call_v(e, 0x46DF00, e.r32(0xE18680), {ecx, 0u, 0u, m, edx, 0u});
    call_v(e, 0x4DE610, self, {});
    call_v(e, 0x951560, 0xF89A08, {});
    call_v(e, 0x951560, 0xF89A5C, {});
    const u32 L = self + 0x1A0C;
    u32 g = call_i(e, 0xB67980, L, {bp + 0x10});
    const u32 o = call_i(e, 0xB67800, g, {bp - 0x28, 0xCE7494u});
    const u8 nil = (u8)call_i(e, 0xB65FB0, o, {});
    call_v(e, 0xB67700, bp - 0x28, {});
    call_v(e, 0xB67700, bp + 0x10, {});
    if (nil) {
        ns_lit(e, bp + 0x68, 0xCE7494, 9);
        g = call_i(e, 0xB67980, L, {bp + 0x10});
        call_v(e, 0xB67580, g, {bp + 0x68});
        call_v(e, 0xB67700, bp + 0x10, {});
        ns_drop(e, bp + 0x68);
    }
    call_v(e, 0x5E2F00, 0, {});
    ns_lit(e, bp + 0x68, 0xCE74A0, 5);
    g = call_i(e, 0xB67980, L, {bp + 0x10});
    call_v(e, 0xB67350, g, {bp + 0x68});
    call_v(e, 0xB67700, bp + 0x10, {});
    ns_drop(e, bp + 0x68);
}

// ---------------------------------------------------------------- p5 004E0356..004E05BC
template <class E> void p5(E& e, u32 self, u32 bp) {
    call_v(e, 0x4F2800, 0, {});
    const u32 fb = e.r32(bp + 0x5C);
    e.w8(self + 0x193C, 0);
    if (fb) vc(e, fb, 4, {1u}, RET_VOID);
    e.w32(bp + 0x3C, 0);
    e.w32(bp + 0x40, 0);
    for (u32 k = 0; k < 8; ++k) e.w32(self + 0x1910 + 4 * k, 0xFFFFFFFFu);
    if (e.r32(self + 0x1FE4) != 0) {
        e.w32(bp + 0x5C, 8);
        for (u32 k = 0; k < 8; ++k) {
            const u32 s = self + 0x770 + k * 0x118;
            const u32 c = e.r32(s + 0xE8);
            e.w32(self + 0x1910 + 4 * k, c);
            if (c != 0xFFFFFFFFu) call_edx(e, 0x95BA60, c, e.r32(s), {}, RET_VOID);
            e.w32(bp + 0x5C, 7 - k);
        }
    }
    call_v(e, 0x4D4DF0, self, {});
    for (u32 k = 0; k < 8; ++k) {
        const u32 r = e.r32(self + 0x18CC + 4 * k);
        if (r) call_v(e, 0x7FA2D0, r, {});
    }
    const u32 src = e.r32(self + 0x5FC) + 0x980;
    if (bp + 0x3C != src) {
        ns_resize(e, bp + 0x3C, e.r32(src));
        if (e.r32(src) != 0) mcpy(e, e.r32(bp + 0x40), e.r32(src + 4), e.r32(bp + 0x3C));
    }
    if (e.r32(self + 0x1FE4) == 1) call_v(e, 0x4C3840, self, {0u});
    u32 igi = call_i(e, 0xBF681B, 0, {0x108u});
    e.w32(bp + 0x5C, igi);
    igi = igi ? call_i(e, 0x68A990, igi, {}) : 0u;
    e.w32(bp + 0x68, 0);
    e.w32(bp + 0x6C, 0);
    e.w32(0xE198C4, igi);
    ns_resize(e, bp + 0x68, 0xC);
    if (e.r32(bp + 0x6C)) mcpy(e, e.r32(bp + 0x6C), 0xCE7E94, e.r32(bp + 0x68) + 1u);
    call_v(e, 0xBE0A30, bp + 8, {bp + 0x68, 1u});
    ns_drop(e, bp + 0x68);
    call_v(e, 0x4C9680, 0, {});
    const u32 fr = call_i(e, 0x4C1AC0, 0, {});
    call_v(e, 0x518250, fr, {3u, 0u});
    u32 o = e.r32(0xE198C4);
    vc(e, o, 4, {}, RET_VOID);
    o = e.r32(0xE198C4);
    vc(e, o, 8, {}, RET_VOID);
    call_v(e, 0xBDCB30, bp + 8, {});
    const u32 v = e.r32(rec_cur(e, self) + 0x28);
    e.w32(e.r32(0xF8BBCC) + 0x210, v);
    for (u32 k = 0; k < 3; ++k) call_i(e, 0x8053C0, k, {});
    call_v(e, 0x807A50, 0, {});
    const i32 ix = (i32)e.r32(self + 0x18EC);
    if (ix >= 0 && ix <= 7) {
        e.w8(e.r32(self + (u32)ix * 4 + 0x18CC) + 0x19, 0);
        const u32 i2 = e.r32(self + 0x18EC);
        const u32 rc = e.r32(e.r32(self + i2 * 4 + 0x18CC) + 0x28);
        const u32 rr = e.r32(self + i2 * 4 + 0x18CC);
        e.w32(rr + 0x30, call_i(e, 0x8053C0, rc, {}));
        call_v(e, 0x8073C0, e.r32(rec_cur(e, self) + 0x30), {});
        e.w8(self + 0x193C, 0);
        call_v(e, 0x4C3CB0, self, {});
        call_v(e, 0x6485A0, e.r32(e.r32(0xE198C4) + 0x40), {});
    }
}

// ---------------------------------------------------------------- p6 004E05BC..004E0754
template <class E> void p6(E& e, u32 bp) {
    if (e.r32(bp + 0x3C) == 0) return;
    u32 s = e.r32(bp + 0x40);
    if (!s) s = kEmpty;
    e.w32(bp + 0x20, 0xF);
    e.w32(bp + 0x1C, 0);
    e.w8(bp + 0xC, 0);
    call_v(e, 0x408720, bp + 8, {s, slen(e, s)});
    call_edx(e, 0x94EC70, bp + 0x24, bp + 8, {0xCE4BFCu}, RET_VOID);
    if (e.r32(bp + 0x20) >= 0x10) call_v(e, 0xBF65AC, 0, {e.r32(bp + 0xC)});
    u32 esi = e.r32(bp + 0x28);
    u32 eax = e.r32(bp + 0x2C);
    e.w32(bp + 0x20, 0xF);
    e.w32(bp + 0x1C, 0);
    e.w8(bp + 0xC, 0);
    if (esi > eax) {
        invparam(e);
        eax = e.r32(bp + 0x2C);
    }
    u32 edi = esi;
    for (;;) {
        const bool gt = e.r32(bp + 0x28) > eax;
        esi = eax;
        if (gt) {
            invparam(e);
            eax = e.r32(bp + 0x2C);
        }
        if (edi == esi) break;
        if (!(edi < eax)) invparam(e);
        const u32 p = e.r32(edi + 0x18) >= 0x10 ? e.r32(edi + 4) : edi + 4;
        e.w32(bp + 0x68, 0);
        e.w32(bp + 0x6C, 0);
        ns_resize(e, bp + 0x68, slen(e, p));
        if (e.r32(bp + 0x6C)) mcpy(e, e.r32(bp + 0x6C), p, e.r32(bp + 0x68) + 1u);
        call_v(e, 0xAA0D30, e.r32(0xF8BC4C), {bp + 0x68});
        ns_drop(e, bp + 0x68);
        eax = e.r32(bp + 0x2C);
        if (!(edi < eax)) {
            invparam(e);
            eax = e.r32(bp + 0x2C);
        }
        edi += 0x1C;
    }
    call_v(e, 0xAA06D0, e.r32(0xF8BC4C), {0u});
    esi = e.r32(bp + 0x28);
    if (esi) {
        const u32 end = e.r32(bp + 0x2C);
        if (esi != end) {
            u32 p = esi + 0x18;
            do {
                if (e.r32(p) >= 0x10) call_v(e, 0xBF65AC, 0, {e.r32(p - 0x14)});
                e.w32(p, 0xF);
                e.w32(p - 4, 0);
                e.w8(p - 0x14, 0);
                p += 0x1C;
            } while (p - 0x18 != end);
            esi = e.r32(bp + 0x28);
        }
        call_v(e, 0xBF65AC, 0, {esi});
    }
}

// ---------------------------------------------------------------- p7 004E0754..004E085F
template <class E> void p7(E& e, u32 self, u32 bp) {
    e.w32(self + 0x648, 0);
    e.w32(self + 0x64C, 0);
    const u32 t = self + 0x5C8;
    u32 cur = e.r32(e.r32(self + 0x5CC) + 4);
    while (e.r8(cur + 0x15) == 0) {
        call_v(e, 0x4C18D0, t, {e.r32(cur + 8)});
        const u32 nx = e.r32(cur);
        call_v(e, 0xBF65AC, 0, {cur});
        cur = nx;
    }
    u32 h = e.r32(t + 4);
    e.w32(h + 4, h);
    h = e.r32(t + 4);
    e.w32(t + 8, 0);
    e.w32(h, h);
    h = e.r32(t + 4);
    e.w32(h + 8, h);
    const u32 az = call_i(e, 0x4218E0, 0, {});
    call_v(e, 0x424D00, az, {});
    e.w8(e.r32(0xF8BBF4) + 0x64, 1);
    u32 im = call_i(e, 0x4BEC00, 0, {});
    call_v(e, 0xA92C40, im, {0x3D088889u});     // [CE7628h] 1/30
    im = call_i(e, 0x4BEC00, 0, {});
    call_v(e, 0xA92C40, im, {0x3D088889u});
    e.w8(e.r32(0xF8BBF4) + 0x64, 0);
    const u32 mode = e.r32(self + 0x1FE4);
    if (mode != 0) {
        if (mode == 2) {
            call_v(e, 0x75B430, bp + 0xC, {0xCu});
            e.w32(bp + 0x10, 1);
            e.w32(bp + 0xC, 0xCE74C8);
            call_v(e, 0x770AF0, self + 0x1EF0, {bp + 0xC});
        } else {
            const u32 r = rec_cur(e, self);
            e.w8(r + 0xE, 1);
            e.w16(r + 0x10, 0xFFFD);
            e.w8(r + 0x18, 0);
        }
    }
}

// stage script file "<n>_" + short name: DeriveShortName(S44, src) ; S60 = lit ; Concat(S60, S34, sn) ; FileBlock(fb)
// frees S34, S60 (cached ptr/len), S44, S68 when flag `bit` set.
template <class E> void stage_file(E& e, u32 self, u32 bp, u32 bit, u32 lit) {
    const u32 src = name_src(e, self, bp, bit);
    const u32 sn = call_edx(e, 0x4CD7F0, bp + 0x44, src, {1u}, RET_EAX).eax;
    e.w32(bp + 0x60, 0);
    e.w32(bp + 0x64, 0);
    ns_resize(e, bp + 0x60, 2);
    const u32 ebx = e.r32(bp + 0x64);
    const u32 edi = e.r32(bp + 0x60);
    if (ebx) mcpy(e, ebx, lit, edi + 1u);
    const u32 cat = call_i(e, 0x4261A0, bp + 0x60, {bp + 0x34, sn});
    call_v(e, 0xBE0A30, bp + 8, {cat, 1u});
    ns_drop(e, bp + 0x34);
    if (ebx) ns_free(e, edi, ebx);
    ns_drop(e, bp + 0x44);
    if (e.r32(bp + 0x70) & bit) {
        e.w32(bp + 0x70, e.r32(bp + 0x70) & ~bit);
        ns_drop(e, bp + 0x68);
    }
}

// ---------------------------------------------------------------- p8 004E085F..004E0F81
template <class E> void p8(E& e, u32 self, u32 bp) {
    call_v(e, 0x77F5E0, 0, {});
    e.w8(0xE0AF20, 1);
    e.w32(self + 0x5D4, 0xC);
    e.w32(bp + 0x58, 0);
    e.w32(bp + 0x5C, 0);
    u32 ix = e.r32(self + 0x614);
    if (e.r8(self + 0x61C) == 0 && e.r32(self + 0x1FE4) == 0) ix = 8;
    else if (ix == 9) ix = 8;
    const u32 src = e.r32(self + 0x5FC) + ix * 8 + 0x928;
    if (bp + 0x58 != src) {
        ns_resize(e, bp + 0x58, e.r32(src));
        if (e.r32(src) != 0) mcpy(e, e.r32(bp + 0x5C), e.r32(src + 4), e.r32(bp + 0x58));
    }
    call_v(e, 0x4D30F0, self, {});
    if (e.r32(bp + 0x58) != 0) {
        // "3_" file -> MissionScript_RunFile
        {
            const u32 s2 = name_src(e, self, bp, 0x10);
            const u32 sn = call_edx(e, 0x4CD7F0, bp + 0x44, s2, {1u}, RET_EAX).eax;
            e.w32(bp + 0x60, 0);
            e.w32(bp + 0x64, 0);
            ns_resize(e, bp + 0x60, 2);
            const u32 ebx = e.r32(bp + 0x64);
            if (ebx) mcpy(e, ebx, 0xCE7E90, e.r32(bp + 0x60) + 1u);
            const u32 cat = call_i(e, 0x4261A0, bp + 0x60, {bp + 0x34, sn});
            call_v(e, 0xBE0A30, bp + 8, {cat, 1u});
            ns_drop(e, bp + 0x34);
            if (ebx) ns_free(e, e.r32(bp + 0x60), ebx);
            ns_drop(e, bp + 0x44);
            if (e.r32(bp + 0x70) & 0x10) {
                e.w32(bp + 0x70, e.r32(bp + 0x70) & ~0x10u);
                ns_drop(e, bp + 0x68);
            }
            u32 f = e.r32(bp + 0x5C);
            if (!f) f = kEmpty;
            call_v(e, 0x8860B0, e.r32(self + 0x1A08), {f});
            call_v(e, 0xBDCB30, bp + 8, {});
        }
        if (e.r32(self + 0x614) != 9) {
            const u32 g = e.r32(0xE188A8);
            e.w32(g + 0x644, e.r32(g + 0x644) + 1u);
            call_v(e, 0x45F520, self, {0xCE4EDCu, 0u});
            call_v(e, 0x95CA70, 0, {});
            call_v(e, 0x4423A0, 0, {});
            call_v(e, 0x6E9C50, 0, {});
            call_v(e, 0x84EB60, 0, {});
            call_v(e, 0x4B1890, 0, {});
            call_v(e, 0x4AF930, 0, {});
            call_v(e, 0x474200, 0, {});
            call_v(e, 0x476410, 0, {});
            call_v(e, 0x4A7120, 0, {});
            call_v(e, 0x6D74B0, 0, {});
            call_v(e, 0x869D20, 0, {});
            const u32 lm = e.r32(e.r32(self + 0x1A08) + 4);
            if (lm) call_v(e, 0x6B8AD0, lm, {0xCE4DE0u, 0u, 0u, 2u});
            stage_file(e, self, bp, 0x20, 0xCE4EC8);
            call_v(e, 0x45F520, self, {0xCE4EB4u, 0u});
            call_v(e, 0x45F440, self, {0xCE4ECCu, 0u});
            call_v(e, 0xBDCB30, bp + 8, {});
            const u32 g2 = e.r32(0xE188A8);
            e.w32(g2 + 0x644, e.r32(g2 + 0x644) - 1u);
        } else {
            const u32 g = call_i(e, 0xB67980, self + 0x1A0C, {bp - 0x28});
            const u32 o = call_i(e, 0xB67800, g, {bp + 0x10, 0xCE7E7Cu});
            const u8 fn = (u8)call_i(e, 0xB66200, o, {});
            call_v(e, 0xB67700, bp + 0x10, {});
            call_v(e, 0xB67700, bp - 0x28, {});
            if (fn) {
                stage_file(e, self, bp, 0x40, 0xCE7E78);
                call_v(e, 0x45F440, e.r32(bp + 0x4C), {0xCE7E7Cu, 0u});
                call_v(e, 0xBDCB30, bp + 8, {});
            }
        }
    }
    // 004E0E09 "6_" file -> [F8D394h]->vt[E4h]()
    stage_file(e, self, bp, 0x80, 0xCE7E74);
    const u32 o = e.r32(0xF8D394);
    vc(e, o, 0xE4, {}, RET_VOID);
    call_v(e, 0xBDCB30, bp + 8, {});
    const u32 p = e.r32(bp + 0x5C);
    if (p) ns_free(e, e.r32(bp + 0x58), p);
}

// ---------------------------------------------------------------- p9 004E0F81..004E1374
template <class E> void p9_lang(E& e, u32 self, u32 bp) {
    const u32 ln = call_i(e, 0x8D4870, 0xF88980, {});
    e.w32(bp + 0x50, 0);
    e.w32(bp + 0x54, 0);
    ns_resize(e, bp + 0x50, slen(e, ln));
    u32 ebx = e.r32(bp + 0x54);
    if (ebx) mcpy(e, ebx, ln, e.r32(bp + 0x50) + 1u);
    e.w32(bp + 0x28, 0);
    e.w32(bp + 0x2C, 0);
    e.w32(bp + 0x30, 0);
    call_v(e, 0x8D76C0, 0xF88980, {bp + 0x28});
    if (e.r32(bp + 0x2C) != 0) {
        do {
            const u32 el = e.r32(bp + 0x28) + e.r32(bp + 0x2C) * 8 - 8;
            u32 edi = 0;
            ebx = 0;
            e.w32(bp + 0x58, 0);
            e.w32(bp + 0x5C, 0);
            if (bp + 0x58 != el) {
                ns_resize(e, bp + 0x58, e.r32(el));
                const bool nz = e.r32(el) != 0;
                edi = e.r32(bp + 0x58);
                ebx = e.r32(bp + 0x5C);
                if (nz) mcpy(e, ebx, e.r32(el + 4), edi);
            }
            const u32 c = e.r32(bp + 0x2C);
            if (c) {
                const u32 d = e.r32(bp + 0x28);
                const u32 q = e.r32(d + c * 8 - 4);
                if (q) ns_free(e, e.r32(d + c * 8 - 8), q);
                e.w32(bp + 0x2C, e.r32(bp + 0x2C) - 1u);
            }
            bool eq;
            if (e.r32(bp + 0x50) == 0) eq = edi == 0;
            else if (edi == 0) eq = false;
            else eq = call_i(e, 0xBF7FBF, 0, {e.r32(bp + 0x54), ebx}) == 0;
            if (!eq) {
                call_v(e, 0x8D56C0, 0xF88980, {ebx ? ebx : kEmpty});
                const u32 side = e.r32(rec_cur(e, e.r32(bp + 0x4C)) + 0x28) == 0 ? 0xCE7E6Cu : 0xCE7E68u;
                e.w32(bp + 0x60, 0);
                e.w32(bp + 0x64, 0);
                ns_resize(e, bp + 0x60, slen(e, side));
                const u32 b60 = e.r32(bp + 0x64);
                if (b60) mcpy(e, b60, side, e.r32(bp + 0x60) + 1u);
                e.w32(bp + 0x44, 0);
                e.w32(bp + 0x48, 0);
                ns_resize(e, bp + 0x44, 9);
                const u32 p44 = e.r32(bp + 0x48);
                const u32 l44 = e.r32(bp + 0x44);
                if (p44) mcpy(e, p44, 0xCE7E5C, l44 + 1u);
                const u32 c1 = call_i(e, 0x4261A0, bp + 0x44, {bp + 0, bp + 0x58});
                const u32 c2 = call_i(e, 0x4261A0, c1, {bp + 0x34, bp + 0x60});
                call_v(e, 0xBE0A30, bp + 8, {c2, 1u});
                ns_drop(e, bp + 0x34);
                ns_drop(e, bp + 0);
                if (p44) ns_free(e, l44, p44);
                if (b60) ns_free(e, e.r32(bp + 0x60), b60);
                const u32 g = e.r32(bp + 0x4C);
                call_v(e, 0x7065E0, e.r32(g + 0x21DC), {1u});
                call_v(e, 0xBDCB30, bp + 8, {});
                ns_lit(e, bp + 0x68, 0xCE7E48, 0x10);
                call_v(e, 0xBE0A30, bp + 8, {bp + 0x68, 1u});
                ns_drop(e, bp + 0x68);
                call_v(e, 0x7065E0, e.r32(g + 0x21DC), {0u});
                call_v(e, 0xBDCB30, bp + 8, {});
                edi = e.r32(bp + 0x58);
                ebx = e.r32(bp + 0x5C);
            }
            if (ebx) ns_free(e, edi, ebx);
        } while (e.r32(bp + 0x2C) != 0);
        ebx = e.r32(bp + 0x54);
    }
    const u32 hi = e.r32(rec_cur(e, self) + 0x28);
    const u32 ph = call_i(e, 0x4C1E90, 0, {});
    e.w8(hi + ph + 0x14, 1);
    call_v(e, 0x8D56C0, 0xF88980, {ebx ? ebx : kEmpty});
    call_v(e, 0x427110, bp + 0x28, {0u});
    call_v(e, 0xBF6989, 0, {e.r32(bp + 0x28)});
    if (ebx) ns_free(e, e.r32(bp + 0x50), ebx);
}

template <class E> void p9(E& e, u32 self, u32 bp) {
    if (e.r32(self + 0x1FE4) != 2) {
        const u32 lm = e.r32(e.r32(self + 0x1A08) + 4);
        if (lm) call_v(e, 0x6B8AD0, lm, {0xCE4DE0u, 0u, 0u, 2u});
    }
    const u32 ph = call_i(e, 0x4C1E90, 0, {});
    if (e.r32(ph + 8) != 2) return;
    const u32 hi = e.r32(rec_cur(e, self) + 0x28);
    const u32 ph2 = call_i(e, 0x4C1E90, 0, {});
    if (e.r8(hi + ph2 + 0x14) != 0) return;
    p9_lang(e, self, bp);
}

// ---------------------------------------------------------------- p10 004E1374..004E18DA
template <class E> void p10(E& e, u32 self, u32 bp) {
    ns_lit(e, bp + 0x68, 0xCE7E34, 0x12);
    const u8 own = (u8)call_i(e, 0x7F8890, e.r32(0xE188A8) + 0x650, {bp + 0x68});
    ns_drop(e, bp + 0x68);
    u32 edi = call_i(e, 0xBF681B, 0, {0x1Cu});
    e.w32(bp + 0x5C, edi);
    if (own) {
        u32 ebx, esi, eax;
        if (edi) {
            const u32 side = e.r32(rec_cur(e, e.r32(bp + 0x4C)) + 0x28) == 0 ? 0xCE7E6Cu : 0xCE7E68u;
            e.w32(bp + 0x50, 0);
            e.w32(bp + 0x54, 0);
            ns_resize(e, bp + 0x50, slen(e, side));
            if (e.r32(bp + 0x54)) mcpy(e, e.r32(bp + 0x54), side, e.r32(bp + 0x50) + 1u);
            esi = e.r32(bp + 0x70) | 0x100u;
            e.w32(bp + 0x70, esi);
            e.w32(bp + 0x68, 0);
            e.w32(bp + 0x6C, 0);
            ns_resize(e, bp + 0x68, 0x19);
            ebx = e.r32(bp + 0x6C);
            if (ebx) mcpy(e, ebx, 0xCE7E18, e.r32(bp + 0x68) + 1u);
            esi |= 0x200u;
            e.w32(bp + 0x70, esi);
            const u32 cat = call_i(e, 0x4261A0, bp + 0x68, {bp + 0, bp + 0x50});
            esi |= 0x400u;
            e.w32(bp + 0x70, esi);
            eax = call_i(e, 0xBE0A30, edi, {cat, 1u});
        } else {
            ebx = e.r32(bp + 0x6C);
            esi = e.r32(bp + 0x70);
            eax = 0;
        }
        edi = eax;
        if (esi & 0x400u) {
            esi &= ~0x400u;
            e.w32(bp + 0x70, esi);
            ns_drop(e, bp + 0);
        }
        if (esi & 0x200u) {
            esi &= ~0x200u;
            e.w32(bp + 0x70, esi);
            if (ebx) ns_free(e, e.r32(bp + 0x68), ebx);
        }
        if ((esi & 0x100u) && e.r32(bp + 0x54) != 0) ns_free(e, e.r32(bp + 0x50), e.r32(bp + 0x54));
    } else {
        u32 ebx, esi, eax;
        if (edi) {
            const u32 side = e.r32(rec_cur(e, e.r32(bp + 0x4C)) + 0x28) == 0 ? 0xCE7E6Cu : 0xCE7E68u;
            e.w32(bp + 0x68, 0);
            e.w32(bp + 0x6C, 0);
            ns_resize(e, bp + 0x68, slen(e, side));
            if (e.r32(bp + 0x6C)) mcpy(e, e.r32(bp + 0x6C), side, e.r32(bp + 0x68) + 1u);
            ebx = e.r32(bp + 0x70) | 0x800u;
            e.w32(bp + 0x70, ebx);
            const u32 ln = call_i(e, 0x8D4870, 0xF88980, {});
            e.w32(bp + 0x50, 0);
            e.w32(bp + 0x54, 0);
            ns_resize(e, bp + 0x50, slen(e, ln));
            if (e.r32(bp + 0x54)) mcpy(e, e.r32(bp + 0x54), ln, e.r32(bp + 0x50) + 1u);
            ebx |= 0x1000u;
            e.w32(bp + 0x70, ebx);
            e.w32(bp + 0x60, 0);
            e.w32(bp + 0x64, 0);
            ns_resize(e, bp + 0x60, 9);
            esi = e.r32(bp + 0x64);
            if (esi) mcpy(e, esi, 0xCE7E5C, e.r32(bp + 0x60) + 1u);
            ebx |= 0x2000u;
            e.w32(bp + 0x70, ebx);
            const u32 c1 = call_i(e, 0x4261A0, bp + 0x60, {bp + 0x2C, bp + 0x50});
            ebx |= 0x4000u;
            e.w32(bp + 0x70, ebx);
            const u32 c2 = call_i(e, 0x4261A0, c1, {bp - 0x14, bp + 0x68});
            ebx |= 0x8000u;
            e.w32(bp + 0x70, ebx);
            eax = call_i(e, 0xBE0A30, edi, {c2, 1u});
        } else {
            esi = e.r32(bp + 0x64);
            ebx = e.r32(bp + 0x70);
            eax = 0;
        }
        edi = eax;
        if (ebx & 0x8000u) {
            ebx &= ~0x8000u;
            e.w32(bp + 0x70, ebx);
            ns_drop(e, bp - 0x14);
        }
        if (ebx & 0x4000u) {
            ebx &= ~0x4000u;
            e.w32(bp + 0x70, ebx);
            ns_drop(e, bp + 0x2C);
        }
        if (ebx & 0x2000u) {
            ebx &= ~0x2000u;
            e.w32(bp + 0x70, ebx);
            if (esi) ns_free(e, e.r32(bp + 0x60), esi);
        }
        if (ebx & 0x1000u) {
            ebx &= ~0x1000u;
            e.w32(bp + 0x70, ebx);
            if (e.r32(bp + 0x54) != 0) ns_free(e, e.r32(bp + 0x50), e.r32(bp + 0x54));
        }
        if ((ebx & 0x800u) && e.r32(bp + 0x6C) != 0) ns_free(e, e.r32(bp + 0x68), e.r32(bp + 0x6C));
    }
    // 004E17DE
    call_v(e, 0x7065E0, e.r32(self + 0x21DC), {1u});
    if (edi) vc(e, edi, 4, {1u}, RET_VOID);
    if (e.r32(self + 0x1FE4) == 1 || e.r8(self + 0x61C) != 0) {
        for (u32 k = 0; k < 8; ++k) {
            const u32 slot = self + 0x18CC + 4 * k;
            const u32 r = e.r32(slot);
            if (e.r8(r + 8) && e.r8(r + 9) && e.r8(r + 0xA)) {
                call_v(e, 0xA32350, slot, {});
                break;
            }
        }
    }
    const u32 v = e.r32(e.r32(self + 0x5FC) + 0x1098);
    e.w32(e.r32(0xF8A2FC) + 0x48, v);
    e.w32(0xF1B038, 0);
    call_v(e, 0x57C250, 0, {});
    const u32 gm = call_i(e, 0x4C12B0, 0, {});
    call_v(e, 0xAA0E20, gm, {0u});
    call_v(e, 0x4C9CA0, self, {1u});
    const u32 im = call_i(e, 0x4BEC00, 0, {});
    call_v(e, 0xA92C40, im, {0u});
    call_v(e, 0x874640, 0, {0u});
    call_v(e, 0x4CD0F0, self, {1u, 0u, 1u});
    ns_drop(e, bp + 0x3C);
}

// ------------------------------------------------------------------------------------------------ 004DFB70
template <class E> void load_mission_scene_4dfb70(E& e, u32 self) {
    const u32 mk = e.local_mark();
    const u32 bp = e.local(0xB0) + 0x30;   // [ebp-30h .. ebp+80h)
    p1(e, self, bp);
    p2(e, self, bp);
    p3(e, self, bp);
    p4(e, self, bp);
    p5(e, self, bp);
    p6(e, bp);
    p7(e, self, bp);
    p8(e, self, bp);
    p9(e, self, bp);
    p10(e, self, bp);
    e.local_release(mk);
}

}  // namespace mission
}  // namespace hl
