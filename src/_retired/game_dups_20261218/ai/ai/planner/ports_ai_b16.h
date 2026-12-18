// port_ai_1211 lượt 5 (claude3, 11/12/2026): AI cluster ports, batch 16 (bot B / robot config).
// Translated from bsp_vanilla.exe machine code (work/asm5/<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b13.h"

namespace aip {

// 009F8160 BSP_Bot_RevalidateCurrentCommand: thiscall(bot), RET 0. Re-checks the weapon director's current command
// (+4 director, +8 unit) against the resolved target; sets +3Ch (drop command) / +3Dh (revalidated-bad) flags,
// ends a recon command when every recon point is outside the map, and re-picks a recon target.
template <class M> uint32_t bot_revalidate_9f8160(M& m, uint32_t b, const uint32_t*) {
    uint32_t cmd = m.call(0x71BE40, m.u32(b + 4));
    if (!cmd) return 0;
    uint32_t d = m.call(0x71EB60, m.u32(b + 4));
    uint32_t tg = m.call(0x521EA0, d);
    bool atk = cmd == 0xE08F28 || cmd == 0xE08F30 || cmd == 0xE08F20 || cmd == 0xE08F18 || cmd == 0xE08F50 ||
               cmd == 0xE08F48 || cmd == 0xE08F38;
    if (atk) {
        uint8_t any = (uint8_t)m.call(0x7ED790, m.u32(b + 8), {0});
        uint32_t u = m.u32(b + 8);
        bool go = (m.u8(u + 0x369) && m.u8(0xE17BF2)) || any;
        if (!go) {
            uint32_t c = m.u32(u + 0x35C);
            if ((uint8_t)m.call(m.u32(m.u32(c) + 0x18), c, {0x13})) m.w8(b + 0x3D, 1);
            else m.w8(b + 0x3C, 1);
            return 0;
        }
        if (m.u8(b + 0x3D)) return 0;
        if (!tg) { m.w8(b + 0x3D, 1); return 0; }
        uint32_t alt = m.call(0x7B58D0, u);
        uint32_t surf = m.call(0x922DC0, tg);
        if (!(uint8_t)m.call(0x7EE8F0, u, {cmd, tg, surf, alt})) { m.w8(b + 0x3D, 1); return 0; }
        if (cmd != 0xE08F38) return 0;
        if (!(uint8_t)m.call(m.u32(m.u32(tg) + 0x5C), tg, {2})) return 0;
        uint32_t p = m.call(0x523580, tg);
        if (m.call(0x521F10, p ? p + 0x1E4 : 0, {m.u32(m.u32(b + 8) + 0x54)})) return 0;
        m.w8(b + 0x3D, 1);
        return 0;
    }
    if (cmd == 0xE08FA0) {
        if (tg && !m.u8(tg + 0x5E) && !m.u8(tg + 0x5D)) {
            if (!(uint8_t)m.call(0x927C90, m.u32(b + 8), {0})) return 0;
            if (m.u32(m.u32(b + 8) + 0x54) == m.u32(tg + 0x54)) return 0;
        }
        m.w8(b + 0x3C, 1);
        return 0;
    }
    uint32_t k = m.call(m.u32(m.u32(cmd) + 0xC), cmd);
    if (k == 1 || k == 2) {
        if (!tg) { m.w8(b + 0x3D, 1); return 0; }
        uint32_t alt = m.call(0x7B58D0, m.u32(b + 8));
        uint32_t surf = m.call(0x922DC0, tg);
        if (!(uint8_t)m.call(0x7EE8F0, m.u32(b + 8), {cmd, tg, surf, alt})) { m.w8(b + 0x3D, 1); return 0; }
    }
    if (cmd == 0xE08F58) {
        bool end = false;
        uint32_t s = m.call(0x523560, tg);
        if (s) {
            if (m.call(m.u32(m.u32(s) + 0x174), s) == 0xE08F90) {
                if ((int32_t)m.u32(s + 0x3CC) > 0) {
                    uint8_t inside = 0;
                    int32_t i = 0;
                    do {
                        uint32_t c = (uint32_t)i <= 4 ? m.u32(s + 0x3D0 + 4u * (uint32_t)i) : 0;
                        uint32_t pos = m.call(0x427EB0, c);
                        if (!(uint8_t)m.call(0x71C4F0, m.u32(0xE188A8), {pos})) inside = 1;
                        ++i;
                    } while (i < (int32_t)m.u32(s + 0x3CC));
                    end = inside == 0;
                } else {
                    end = true;
                }
            }
        } else {
            uint32_t s2 = m.call(0x71EA00, tg);
            if (s2) {
                uint32_t pos = m.call(0x427EB0, s2);
                if ((uint8_t)m.call(0x71C4F0, m.u32(0xE188A8), {pos})) {
                    uint32_t c = m.u32(s2 + 0x9D4);
                    if (c && m.call(m.u32(m.u32(c) + 0x174), c) == 0xE08F90) end = true;
                }
            }
        }
        if (end) m.call(0x71E430, m.u32(b + 4), {cmd, 1});
    }
    k = m.call(m.u32(m.u32(cmd) + 0xC), cmd);
    if (k == 1 || k == 2) {
        uint32_t es = m.u32(b + 4);
        if (m.u32(es + 0x54) != cmd && !(uint8_t)m.call(0x80DC70, es) &&
            !(uint8_t)m.call(0x9F7FE0, b, {es + 0x18C, x87_pass(m.u32(0xCF29A8))})) {
            m.call(0x71D9E0, m.u32(b + 4), {2});
            m.call(0x9F7810, b + 0x2C, {x87_pass(m.u32(0xCE4C04))});
        }
    }
    if (m.u8(b + 0x3E)) m.w8(b + 0x3D, 1);
    return 0;
}

// 009F65E0 BSP_AutoTarget_BuildPriorityList: stdcall(autotarget, entity) (ECX unused), RET 8. By the entity's kind
// (vt+5Ch IsKind): sets the base weight +10h and pushes the class priority entries {byte enabled, dword class}
// through 9F6520 (local 8-byte entry, bytes 1..3 never written) or PushPriorityEntry 9F65B0(enabled, class).
template <class M> uint32_t at_buildprio_9f65e0(M& m, uint32_t, const uint32_t* a) {
    uint32_t at = a[0], e = a[1];
    auto has = [&](uint32_t k) { return (uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {k}) != 0; };
    uint32_t E = m.local(8);
    auto push = [&](uint8_t f, uint32_t k) { m.w8(E, f); m.w32(E + 4, k); m.call(0x9F6520, at, {E}); };
    if (has(0xE)) {
        m.w32(at + 0x10, m.u32(0xD20278));
        static const uint32_t K[7] = {8, 0xE, 7, 0xB, 0xA, 9, 0xD};
        for (uint32_t k : K) push(1, k);
    } else if (has(7)) {
        m.w32(at + 0x10, m.u32(0xD04698));
        static const uint32_t K[7] = {9, 8, 0xD, 7, 0xA, 0xB, 0xE};
        for (uint32_t k : K) push(1, k);
    } else if (has(0xA)) {
        m.w32(at + 0x10, m.u32(0xCFA424));
        static const uint32_t K[7] = {7, 0xA, 9, 8, 0xD, 0xB, 0xE};
        for (uint32_t k : K) push(1, k);
    } else if (has(0xD)) {
        m.w32(at + 0x10, m.u32(0xD04698));
        static const uint32_t K[7][2] = {{1, 0xD}, {1, 9}, {1, 0xA}, {1, 7}, {0, 8}, {1, 0xB}, {0, 0xE}};
        for (auto& k : K) push((uint8_t)k[0], k[1]);
    } else if (has(8)) {
        m.w32(at + 0x10, m.u32(0xCFA424));
        static const uint32_t K[7][2] = {{1, 9}, {1, 0xB}, {1, 0xD}, {1, 0xA}, {1, 7}, {0, 8}, {0, 0xE}};
        for (auto& k : K) m.call(0x9F65B0, at, {k[0], k[1]});
    } else if (has(0xB) || has(9) || has(0xC)) {
        m.w32(at + 0x10, 0);
    }
    return 0;
}

// 009A5000 BSP_BotTaskDepthCharge_ConstructApproachBlockFromStream: thiscall(block, owner, stream), RET 8 -> EAX = this.
// The 12-byte ArchiveReaderRef opened by BD4FE0 into a stack slot is passed by value to BotState_ConstructBase 9C2B80.
template <class M> uint32_t bot_dcap_ctor_9a5000(M& m, uint32_t s, const uint32_t* a) {
    uint32_t own = a[0], st = a[1];
    m.call(0x9A35D0, s, {m.u32(own + 0x50), st});
    uint32_t R = s + 0xFC;
    m.call(0x411E20, R);
    uint32_t A = m.local(12);
    m.w32(s, 0xD1F71C);
    m.w32(R, 0xD1F718);
    m.call(0xBD4FE0, st, {A, 0, 0xD1F720});
    m.call(0x9C2B80, s + 0x110, {s, m.u32(A), m.u32(A + 4), m.u32(A + 8)});
    m.call(0x9C2980, s + 0x14C, {s, x87_pass(m.u32(0xCE3D08))});
    uint32_t e = s + 0x1E4;
    m.call(0x9C2980, e, {s, x87_pass(m.u32(0xCE3D08))});
    m.w32(e, 0xD1F6FC);
    m.w32(e + 0x98, m.u32(0xD7A260));
    m.w32(e + 0x9C, 0);
    m.call(0x9A36A0, s + 0x284, {s});
    m.w32(s + 0x2AC, s);
    m.w32(s + 0x2B4, 0);
    m.w32(s + 0x2B8, 0);
    m.w32(s + 0x2BC, 0);
    m.w32(s + 0x2B0, 0);
    m.w32(s + 0x2A8, 0xD1F6A0);
    m.w32(s + 0x2D0, s);
    m.w32(s + 0x2D8, 0);
    m.w32(s + 0x2DC, 0);
    m.w32(s + 0x2E0, 0);
    m.w32(s + 0x2D4, 0);
    m.w32(s + 0x2CC, 0xD1F6D8);
    m.w8(s + 0x2E4, 0);
    m.w8(s + 0x2E5, 0);
    m.w32(s + 0x2E8, 0);
    e = s + 0x2EC;
    m.call(0x9C2980, e, {s, x87_pass(m.u32(0xCE3D08))});
    m.w32(e, 0xD1F6FC);
    m.w32(e + 0x98, m.u32(0xD7A260));
    m.w32(e + 0x9C, 0);
    uint32_t c50 = m.u32(0xCE3850);
    m.w32(s + 0x390, s);
    m.w32(s + 0x398, 0);
    m.w32(s + 0x39C, 0);
    m.w32(s + 0x3A0, 0);
    m.w32(s + 0x394, 0);
    m.w32(s + 0x38C, 0xD1F668);
    m.w32(s + 0x3A4, c50);
    m.w32(s + 0x3AC, s);
    m.w32(s + 0x3B4, 0);
    m.w32(s + 0x3B8, 0);
    m.w32(s + 0x3BC, 0);
    m.w32(s + 0x3B0, 0);
    m.w32(s + 0x3A8, 0xD1F684);
    m.w32(s + 0x3C0, 0);
    m.call(0x9A3090, s);
    return s;
}

// 009C2DF0 BSP_BotTaskMoveTo_ConstructApproachBlock: thiscall(block, owner, target), RET 8 -> EAX = this.
template <class M> uint32_t bot_mvap_ctor_9c2df0(M& m, uint32_t s, const uint32_t* a) {
    uint32_t own = a[0], tg = a[1];
    m.call(0x9C1C30, s, {m.u32(own + 0x50), tg});
    uint32_t R = s + 0x70;
    m.call(0x411E20, R);
    uint32_t D = s + 0x84;
    m.w32(s, 0xD20B48);
    m.w32(R, 0xD20B44);
    m.w32(D + 4, s);
    m.w32(D + 0xC, 0);
    m.w32(D + 0x10, 0);
    m.w32(D + 0x14, 0);
    m.w32(D + 8, 0);
    m.w32(D, 0xD20A80);
    uint32_t F = s + 0x9C;
    m.call(0x9C2980, F, {s, x87_pass(m.u32(0xCE3D08))});
    m.call(0x9C25D0, s + 0x134, {s});
    m.call(0x411E70, R, {0xD20998, D});
    m.call(0x411E70, R, {0xD20988, F});
    m.call(0x411E70, R, {0xD20978, s + 0x134});
    return s;
}

// MSVC std::string on the stack {+4 buffer / pointer, +14h size, +18h capacity}: free the heap buffer (cap >= 10h)
template <class M> inline void b16_str_free(M& m, uint32_t L) {
    if (m.u32(L + 0x18) >= 0x10) m.call(0xBF65AC, 0, {m.u32(L + 4)});
}

// 007B7E70 BSP_BotTask_BuildDebugString: cdecl(std::string* out, const std::string* prefix, const char* name), RET 0
// -> EAX = out. out = prefix + name through a local string (AssignSubstring 408120, AppendPtrCount 7B7CC0).
template <class M> uint32_t bot_dbgstring_7b7e70(M& m, uint32_t, const uint32_t* a) {
    uint32_t out = a[0], pre = a[1], name = a[2];
    uint32_t L = m.local(0x1C);
    m.w32(L + 0x18, 0xF);
    m.w32(L + 0x14, 0);
    m.w8(L + 4, 0);
    m.call(0x408120, L, {pre, 0, 0xFFFFFFFFu});
    uint32_t n = 0;
    while (m.u8(name + n)) ++n;
    uint32_t r = m.call(0x7B7CC0, L, {name, n});
    m.w32(out + 0x18, 0xF);
    m.w32(out + 0x14, 0);
    m.w8(out + 4, 0);
    m.call(0x408120, out, {r, 0, 0xFFFFFFFFu});
    b16_str_free(m, L);
    return out;
}

// common part of the task Describe/DebugName functions: out = BuildDebugString(avoid flags, state name)
template <class M> inline void b16_describe(M& m, uint32_t t, uint32_t out, uint32_t reg, uint32_t L) {
    uint32_t s1 = m.call(0x9A1A90, t, {L});
    uint32_t nm = m.call(0x411430, t + reg, {m.u32(t + 0x310)});
    m.call(0x7B7E70, 0, {out, s1, nm});
    b16_str_free(m, L);
}

// 009BDB00 BSP_BotTaskMoveOnPath_DebugName: thiscall(task, std::string* out), RET 4 -> EAX = out.
template <class M> uint32_t mop_debugname_9bdb00(M& m, uint32_t t, const uint32_t* a) {
    b16_describe(m, t, a[0], 0x438, m.local(0x1C));
    return a[0];
}

// 009B3FF0 BSP_BotTaskLand_Describe: thiscall(task, std::string* out), RET 4 -> EAX = out. Adds the land target
// value (+3FCh)->vt+38h() formatted by FormatString256 4B8490 (cdecl, double by value) into a 256-byte buffer.
template <class M> uint32_t bot_land_describe_9b3ff0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t out = a[0];
    uint32_t L = m.local(0x1C);
    b16_describe(m, t, out, 0x4B0, L);
    m.w32(L + 0x18, 0xF);
    m.w32(L + 0x14, 0);
    m.w8(L + 4, 0);
    uint32_t c = m.u32(t + 0x3FC);
    float v = m.callf(m.u32(m.u32(c) + 0x38), c);
    uint64_t d = f2d_bits(a3::fbits(v));             // fstp dword, fld dword, fstp qword
    uint32_t B = m.local(0x100);
    m.call(0x4B8490, B, {B, 0xD20010, (uint32_t)d, (uint32_t)(d >> 32)});
    uint32_t n = 0;
    while (m.u8(B + n)) ++n;
    m.call(0x7B7CC0, out, {B, n});
    return out;
}

// apply part of 9BD6E0: flight profile P = [+404h] + 37Ch; when not locked (+11h), descending (+4 < 0) and not yet
// pending (+2Dh): altitude +18h = tuning value (+ the random climb L), +31h = 1; +2Dh cleared.
template <class M> inline void b16_cruise_set(M& m, uint32_t t, uint32_t off, bool add, uint32_t L) {
    uint32_t tu = m.call(0x42E740, 0);
    uint32_t P = m.u32(t + 0x404) + 0x37C;
    if (m.u8(P + 0x11)) return;
    if (0.0f > m.f32(P + 4) && !m.u8(P + 0x2D)) {
        uint32_t v = add ? fst(xm_add(m, dq(m.u32(tu + off)), a3::bitsf(L))) : x87_pass(m.u32(tu + off));
        m.w32(P + 0x18, v);
        m.w8(P + 0x31, 1);
    }
    m.w8(P + 0x2D, 0);
}
// ucomiss tuning+off, [D7A218]; lahf; test ah, 44h; jnp -> ordered-equal (the ordnance profile is not set)
template <class M> inline bool b16_tun_eq(M& m, uint32_t off) {
    uint32_t tu = m.call(0x42E740, 0);
    return m.f32(tu + off) == m.f32(0xD7A218);
}

// 009BD6E0 BSP_BotTaskMoveOnPath_UpdateCruiseProfile: thiscall(task), RET 0. +428h = Random(0, tuning+364h);
// flight leaders pick the climb by ordnance (torpedo / depth charge / bomb: park or general) else the default.
template <class M> uint32_t bot_mop_cruise_9bd6e0(M& m, uint32_t t, const uint32_t*) {
    uint32_t tu = m.call(0x42E740, t);
    float r = m.callf(0xBD2F10, 1, {0, x87_pass(m.u32(tu + 0x364))});
    m.w32(t + 0x428, qb(r));
    if (!(uint8_t)m.call(0x7B8AD0, m.u32(t + 0x3FC))) return 0;
    tu = m.call(0x42E740, 0);
    uint32_t L = fst(x87_reg(m, (double)q(m.u32(tu + 0x364)) * m.f64(0xCEFF98)));
    if ((uint8_t)m.call(0x7B93F0, m.u32(t + 0x3FC), {0})) {
        if (!b16_tun_eq(m, 0x43C)) { b16_cruise_set(m, t, 0x430, true, L); return 0; }
    } else if ((uint8_t)m.call(0x7B94F0, m.u32(t + 0x3FC), {0})) {
        if (!b16_tun_eq(m, 0x4B4)) { b16_cruise_set(m, t, 0x4A4, true, L); return 0; }
    } else if ((uint8_t)m.call(0x7B9320, m.u32(t + 0x3FC), {0})) {
        if ((uint8_t)m.call(0x47B850, m.u32(t + 0x3FC))) {
            if (!b16_tun_eq(m, 0x454)) { b16_cruise_set(m, t, 0x444, true, L); return 0; }
        } else {
            if (!b16_tun_eq(m, 0x4D4)) { b16_cruise_set(m, t, 0x4C0, true, L); return 0; }
        }
    }
    if ((uint8_t)m.call(0x47B880, m.u32(t + 0x3FC))) b16_cruise_set(m, t, 0x35C, false, 0);
    else b16_cruise_set(m, t, 0x360, false, 0);
    return 0;
}

// 009B9FD0 BSP_BotTaskTightTurn_Save: thiscall(task, stream), RET 4. PullUp save, then
// stream->vt+0Ch(key {0, D20368}, value {3, byte +408h}) by value (bytes 1..3 of the value's 2nd dword: stack).
template <class M> uint32_t tightturn_save_9b9fd0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t s = a[0];
    m.call(0x9B9F20, t, {s});
    uint8_t c = m.u8(t + 0x408);
    m.call(m.u32(m.u32(s) + 0xC), s, {0, 0xD20368, 3, c});
    return 0;
}

// 009CBE90 BSP_BotTaskStrafe_DestructApproachBlock: thiscall(block), RET 0.
template <class M> uint32_t strafe_dtor_ap_9cbe90(M& m, uint32_t t, const uint32_t*) {
    m.call(0x7B45F0, t + 0x2E0);
    m.call(0x7B45F0, t + 0x298);
    m.call(0x7B45F0, t + 0x278);
    m.call(0x7B45F0, t + 0x254);
    m.call(0x6CDD70, t + 0x1BC + 0x18);
    m.call(0x7B45F0, t + 0x1BC);
    m.call(0x6CDD70, t + 0x124 + 0x18);
    m.call(0x7B45F0, t + 0x124);
    m.call(0x7B65E0, t + 0xE8);
    m.call(0x4116D0, t ? t + 0xD4 : 0);
    m.call(0x695870, t + 0x58);
    return 0;
}

// 009FB200 BSP_BotApproachTargetRef_Construct: thiscall(ref, entity), RET 4 -> EAX = this.
template <class M> uint32_t tgtref_ctor_9fb200(M& m, uint32_t s, const uint32_t* a) {
    uint32_t e = a[0];
    m.w32(s + 4, 0);
    m.w32(s + 8, 0);
    m.w32(s + 0xC, 0);
    m.w8(s + 0x10, 0);
    m.w32(s, 0xD21CB4);
    uint32_t tg = 0;
    if (e && (uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {5})) tg = e;
    m.w32(s + 0x44, 0);
    uint32_t c00 = m.u32(0xCE3800), c60 = m.u32(0xCE3860);
    m.w32(s + 0x14, tg);
    m.w32(s + 0x18, 0);
    m.w8(s + 0x41, 1);
    m.w32(s + 0x48, c60);
    m.w32(s + 0x4C, c00);
    m.w32(s + 0x50, c60);
    m.w32(s + 0x28, m.u32(0xF87574));
    uint32_t v28 = x87_pass(m.u32(s + 0x28));
    m.w32(s + 0x2C, m.u32(0xF87578));
    m.w32(s + 0x30, m.u32(0xF8757C));
    m.w32(s + 0x34, v28);
    m.w32(s + 0x38, x87_pass(m.u32(s + 0x2C)));
    m.w32(s + 0x3C, x87_pass(m.u32(s + 0x30)));
    m.w32(s + 0x54, x87_pass(m.u32(s + 0x34)));
    m.w32(s + 0x58, x87_pass(m.u32(s + 0x38)));
    m.w32(s + 0x5C, x87_pass(m.u32(s + 0x3C)));
    float r = m.callf(0xBD2F10, 1, {0, x87_pass(m.u32(0xCE3958))});
    m.w32(s + 0x60, qb(r));
    m.w32(s + 0x64, m.u32(0xD7A260));
    uint32_t one = m.u32(0xD7A24C);
    m.w32(s + 0x68, one);
    m.w32(s + 0x6C, one);
    m.w32(s + 0x70, one);
    if (!e) {
        m.w32(s + 0x28, m.u32(0xF87574));
        uint32_t w = x87_pass(m.u32(s + 0x28));
        m.w32(s + 0x2C, m.u32(0xF87578));
        m.w32(s + 0x30, m.u32(0xF8757C));
        m.w32(s + 0x1C, w);
        m.w32(s + 0x20, x87_pass(m.u32(s + 0x2C)));
        m.w32(s + 0x24, x87_pass(m.u32(s + 0x30)));
        m.w8(s + 0x40, 0);
        return s;
    }
    m.w8(s + 0x40, 1);
    if (m.u8(e + 0xC8) == 0) m.call(0x414DB0, e);
    m.w32(s + 0x1C, x87_pass(m.u32(e + 0xFC)));
    m.w32(s + 0x20, x87_pass(m.u32(e + 0x100)));
    m.w32(s + 0x24, x87_pass(m.u32(e + 0x104)));
    if ((uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {2})) {
        m.call(0x9FB190, s, {e});
        m.call(0x9FADA0, s, {0});
    }
    return s;
}

// 009AF610 BSP_BotTaskKamikaze_DestructBody: thiscall(task), RET 0.
template <class M> uint32_t kamikaze_dtor_9af610(M& m, uint32_t t, const uint32_t*) {
    m.call(0x9ACE50, t ? t + 0x3F8 : 0);
    m.call(0x7B4030, t);
    return 0;
}

// 009ACE50 BSP_BotTaskKamikaze_DestructApproachBlock: thiscall(block), RET 0.
template <class M> uint32_t kamikaze_dtor_ap_9ace50(M& m, uint32_t t, const uint32_t*) {
    m.call(0x7B45F0, t + 0x280);
    m.call(0x7B45F0, t + 0x25C);
    m.call(0x6CDD70, t + 0x1C4 + 0x18);
    m.call(0x7B45F0, t + 0x1C4);
    m.call(0x6CDD70, t + 0x12C + 0x18);
    m.call(0x7B45F0, t + 0x12C);
    m.call(0x7B65E0, t + 0xF0);
    m.call(0x4116D0, t ? t + 0xDC : 0);
    m.call(0x695870, t + 0x68);
    return 0;
}

// 009A69E0 BSP_BotTask_LoadDepthCharge: (ECX unused), stack (stream, a2), RET 8 -> EAX = new 7BCh-byte DepthCharge
// task constructed from the stream (9A6820) or 0.
template <class M> uint32_t bot_loaddc_9a69e0(M& m, uint32_t, const uint32_t* a) {
    uint32_t p = m.call(0xBF681B, 0, {0x7BC});
    if (!p) return 0;
    return m.call(0x9A6820, p, {a[0], a[1]});
}

// 009B3770 BSP_BotTaskLand_StateRuleParkEdge: thiscall(task), RET 0 -> EAX (state / callee result, as the exe).
// From the park states (+5B8h / +598h) switch to the cruise state picked by 9AFA50 (old->vt+8 exit, new->vt+4 enter,
// tail jump); from other states (not +4C4h / +500h) with +18h set: SwitchState(+64Ch).
template <class M> uint32_t bot_land_parkedge_9b3770(M& m, uint32_t t, const uint32_t*) {
    uint32_t s = m.u32(t + 0x310);
    if (s == t + 0x4C4 || s == t + 0x500) return s;
    if (s != t + 0x5B8 && s != t + 0x598) {
        if (m.u8(s + 0x18) == 0) return s;
        return m.call(0x9B3680, t, {t + 0x64C});
    }
    if (m.u8(s + 0x18) == 0) return s;
    uint32_t n = m.call(0x9AFA50, t);
    uint32_t c = m.u32(t + 0x310);
    if (n == c) return n;
    if (c) m.call(m.u32(m.u32(c) + 8), c);
    m.w32(t + 0x310, n);
    return m.tail(m.u32(m.u32(n) + 4), n);
}

// 009A8020 BSP_BotStateDogfightAvoidTurn_Enter: thiscall(state), RET 0. Random turn time / direction / pitch.
template <class M> uint32_t dfavoid_enter_9a8020(M& m, uint32_t s, const uint32_t*) {
    uint32_t hi = x87_pass(m.u32(0xCE380C));
    uint32_t P = m.u32(s + 4);
    m.w8(s + 0x24, 0);
    uint32_t lo = x87_pass(m.u32(0xCEE07C));
    uint32_t D = m.u32(P + 0x14);
    float r = m.callf(0xBD2F10, 1, {lo, hi});
    m.w32(s + 0x18, fst(xm_mul(m, (double)q(a3::fbits(r)), m.f32(D + 0x214))));
    m.w32(s + 0x20, 0);
    m.w32(s + 0x1C, 0);
    float r2 = m.callf(0xBD2F10, 1, {x87_pass(m.u32(0xCEE07C)), 0x3F800000u});
    m.w32(s + 0x20, qb(r2));
    uint32_t E = m.u32(m.u32(s + 4) + 4);
    float r3;
    if (m.f32(E + 0xC68) > m.f32(0xD7A218))
        r3 = m.callf(0xBD2F10, 1, {x87_pass(m.u32(0xCE3988)), x87_pass(m.u32(0xCEDD00))});
    else
        r3 = m.callf(0xBD2F10, 1, {x87_pass(m.u32(0xD1F958)), x87_pass(m.u32(0xD1F95C))});
    m.w32(s + 0x1C, qb(r3));
    return 0;
}

// 009DBFE0 create_navigator_robot_config: static, RET 0 -> EAX = new E4h-byte config (name NativeString_Duplicate of
// D2145C, vtable D217DC) also stored in [F8A688], or 0.
template <class M> uint32_t robot_navcfg_9dbfe0(M& m, uint32_t, const uint32_t*) {
    uint32_t p = m.call(0xBF681B, 0, {0xE4});
    if (!p) { m.w32(0xF8A688, 0); return 0; }
    m.w32(p, 0xD17DC0);
    m.w32(p + 8, m.call(0x438E40, 0xD2145C));
    m.w32(p, 0xD217DC);
    m.w32(0xF8A688, p);
    return p;
}

// 00900A30 robot_registry_find: thiscall(map, iterator* out, const char* key), RET 8 -> EAX = out.
// out = {map, node} for lower_bound when the key matches (casefold compare 43A610: ECX = key, EDX = node+0Ch,
// AL != 0 = key < node), else {map, end}.
template <class M> uint32_t robot_regfind_900a30(M& m, uint32_t t, const uint32_t* a) {
    uint32_t out = a[0], key = a[1];
    uint32_t it = m.call(0x8FE420, t, {key});
    if (!t) m.call(0xBF6713, 0);
    uint32_t node = it;
    if (it == m.u32(t + 4) || (uint8_t)m.callr(0x43A610, key, it + 0xC, {})) node = m.u32(t + 4);
    m.w32(out, t);
    m.w32(out + 4, node);
    return out;
}

// 008FCF30 read_ArtillerySubDirectorBot_parameters: thiscall(cfg, LuaObject* table, int idx), RET 8.
// Row cfg + idx*28h: +0Ch..+30h = table[name].GetNumber() for the 10 parameter names.
template <class M> uint32_t asd_readparams_8fcf30(M& m, uint32_t t, const uint32_t* a) {
    static const uint32_t NM[10] = {0xD17FB4, 0xD17FA4, 0xD17F98, 0xD17F88, 0xD17F78,
                                    0xD17F68, 0xD17F5C, 0xD17F44, 0xD17F2C, 0xD17DF8};
    uint32_t lua = a[0];
    uint32_t L1 = m.local(0x14), L2 = m.local(0x14);
    uint32_t s = t + a[1] * 40u;
    for (uint32_t i = 0; i < 10; ++i) {
        uint32_t L = i == 9 ? L2 : L1;
        uint32_t o = m.call(0xB67800, lua, {L, NM[i]});
        float v = m.callf(0xB66270, o);
        m.w32(s + 0xC + 4 * i, qb(v));
        m.call(0xB67700, L);
    }
    return 0;
}

// 009013D0 register_robot_config: custom conv ECX = config, EDX = LuaObject* (robot table), RET 0. a[0] = EDX.
// Reads the config's table (name +8, default D17DCC): +4 = speed (default [D7A248]); six vt+4(obj, slot) loads,
// vt+8() finish, then inserts {key name, config} into the registry map F89994 (insert_unique 901210).
template <class M> uint32_t robot_register_9013d0(M& m, uint32_t c, const uint32_t* a) {
    uint32_t lua = a[0];
    uint32_t LA = m.local(0x14), LB = m.local(0x14), LC = m.local(0x14), K1 = m.local(8), K2 = m.local(12);
    uint32_t nm = m.u32(c + 8);
    if (!nm) nm = 0xD17DCC;
    m.call(0xB67800, lua, {LA, nm});
    m.w32(c + 4, m.u32(0xD7A248));
    m.call(0xB67800, LA, {LB, 0xD183D8});
    if (!(uint8_t)m.call(0xB65FB0, LB)) m.w32(c + 4, qb(m.callf(0xB66270, LB)));
    static const uint32_t K[6][2] = {{0xD183CC, 1}, {0xD183C0, 3}, {0xD183B4, 2}, {0xD183A8, 4}, {0xD183A0, 5}, {0xD18398, 0}};
    for (auto& k : K) {
        uint32_t o = m.call(0xB67800, LA, {LC, k[0]});
        m.call(m.u32(m.u32(c) + 4), c, {o, k[1]});
        m.call(0xB67700, LC);
    }
    m.call(m.u32(m.u32(c) + 8), c);
    nm = m.u32(c + 8);
    if (!nm) nm = 0xD17DCC;
    m.call(0x438F80, K1, {nm});
    m.call(0x438FE0, K2, {K1});
    m.w32(K2 + 8, c);                                   // pair {key (8 bytes), config}
    m.call(0x901210, 0xF89994, {LC, K2});               // result {iterator, bool} reuses the LC slot
    m.call(0x439000, K2);
    m.call(0x439000, K1);
    m.call(0xB67700, LB);
    m.call(0xB67700, LA);
    return 0;
}

// 00901610 load_robot_config: static, RET 0 -> AL = 1. Opens a Lua state, runs the two robot config scripts
// (names CE7CBC, D183F8 copied into NativeStrings), creates the 8 robot configs + the navigator config, registers
// each with the "robots" table (9013D0, EDX = table), then caches 8 configs by name (900AF0) in globals.
template <class M> uint32_t robot_load_901610(M& m, uint32_t, const uint32_t*) {
    // LuaStateOwner = 4C8h bytes (B66BD0 writes +4C4h = ref high-water mark, read/written by the LuaObject registry)
    uint32_t S = m.local(0x4C8), G0 = m.local(0x14), G = m.local(0x14), N1 = m.local(8), N2 = m.local(8);
    m.call(0xB66BD0, S);
    m.call(0xB6A020, S, {0x41});
    static const uint32_t SCR[2] = {0xCE7CBC, 0xD183F8};
    for (int i = 0; i < 2; ++i) {
        uint32_t N = i ? N2 : N1;
        m.w32(N, 0);
        m.w32(N + 4, 0);
        m.call(0x41DD40, N, {0x1D, 1});
        uint32_t d = m.u32(N + 4);
        if (d) m.call(0xBF7680, 0, {d, SCR[i], m.u32(N) + 1});
        m.call(0xB69D40, S, {N, 0});
        d = m.u32(N + 4);
        if (d) {
            uint32_t len1 = m.u32(N) + 1;
            uint32_t pool = m.call(0x419CC0, d);
            m.call(0xBD1510, pool, {d, len1, 1});
        }
    }
    m.call(0xB67980, S, {G0});
    m.call(0xB67800, G0, {G, 0xD183F0});
    static const uint32_t CF[8][3] = {{0xCC, 0xD17D50, 0xD17DEC}, {0xE4, 0xD17D5C, 0xD17E50}, {0x6C, 0xD17D6C, 0xD17EDC},
                                      {0xDBC, 0xD17D44, 0xD17DE0}, {0xFC, 0xD17D78, 0xD17F20}, {0xB4, 0xD17D90, 0xD17FC4},
                                      {0x84, 0xD17DA4, 0xD17FF8}, {0x84, 0xD17DB0, 0xD18038}};
    for (auto& c : CF) {
        uint32_t p = m.call(0xBF681B, 0, {c[0]});
        if (p) {
            m.w32(p, 0xD17DC0);
            m.w32(p + 8, m.call(0x438E40, c[1]));
            m.w32(p, c[2]);
        }
        m.callr(0x9013D0, p, G, {});
    }
    uint32_t nv = m.call(0x9DBFE0, 0);
    m.callr(0x9013D0, nv, G, {});
    static const uint32_t FN[8][2] = {{0xD17D44, 0xF8A30C}, {0xD17D5C, 0xE199A0}, {0xD17D50, 0xE1999C}, {0xD17D6C, 0xE19998},
                                      {0xD17D78, 0xE19994}, {0xD17D90, 0xE19990}, {0xD17DA4, 0xE1998C}, {0xD17DB0, 0xE19988}};
    for (auto& f : FN) m.w32(f[1], m.call(0x900AF0, f[0]));
    m.call(0xB67700, G);
    m.call(0xB67700, G0);
    m.call(0xB669A0, S);
    return 1;
}

}  // namespace aip
