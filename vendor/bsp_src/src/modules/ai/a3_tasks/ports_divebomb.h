// A3 tasks: dive-bomb task (class kind 8, vtable 00D20E18). Ports written from the exe asm (asm\*.asm), not from
// the Ghidra decompile. Template over the memory adapter M (a3mem.h). ECX = 0 in a call means "garbage ECX"
// (the exe did not set it after the previous call). Session claude2, 08/12/2026.
#pragma once
#include "a3mem.h"

namespace a3 {

// shared: switch the task state the way the inlined pattern does (re-read +310h, exit old via vtable+8,
// store, enter new via vtable+4). Used by several rules.
template <class M> inline void set_state_inline(M& m, uint32_t t, uint32_t ns) {
    uint32_t cur = m.u32(t + 0x310);
    if (ns == cur) return;
    if (cur) m.call(m.u32(m.u32(cur) + 8), cur);
    m.w32(t + 0x310, ns);
    m.call(m.u32(m.u32(ns) + 4), ns);
}

// 009C8790 BSP_BotTaskDiveBomb_TickArm: thiscall(task, float dt), RET 4
template <class M> uint32_t db_arm_9c8790(M& m, uint32_t t, const uint32_t* a) {
    uint32_t dt = a[0];
    uint32_t st = m.u32(t + 0x310);
    m.w32(t + 0x4C4, 0xFF);
    bool diving = st == t + 0x734 || st == t + 0x754 || st == t + 0x778 || st == t + 0x79C;
    m.call(0x9C7A80, t + 0x3F8, {dt, (t & ~0xFFu) | (diving ? 1u : 0u)});   // byte flag over the saved ECX slot
    float hi = m.f32(t + 0x4A4);
    float lo = pc24((double)hi - m.f64(0xD7A220));                           // fsub qword 100.0
    m.call(0x9BDE80, t + 0x4F0, {fbits(lo), x87_pass(fbits(hi)), x87_pass(m.u32(t + 0x4AC))});
    m.call(0x9C83E0, t, {dt});
    uint32_t s = m.u32(t + 0x310);
    m.call(m.u32(m.u32(s) + 0xC), s, {dt});
    int32_t cnt = (int32_t)m.u32(t + 0x424);
    m.w32(t + 0x2E4, m.u32(t + 0x4C4));
    if (cnt <= 0) return 0;
    uint32_t unit = m.u32(t + 0x3FC);
    if (!unit) return 0;
    uint8_t ok = (uint8_t)m.call(m.u32(m.u32(unit + 0x72C) + 0x38), unit + 0x72C);
    if (!ok) return 0;
    s = m.u32(t + 0x310);
    if (s == t + 0x734 || s == t + 0x754 || s == t + 0x7BC || s == t + 0x778 || s == t + 0x79C || s == t + 0x5C4) return 0;
    m.call(0x7BBBA0, m.u32(t + 0x3FC));
    m.w32(t + 0x424, m.u32(t + 0x424) - 1);
    return 0;
}

// 009C83E0 BSP_BotTaskDiveBomb rule: thiscall(task, dt unused), RET 4
template <class M> uint32_t db_rule_9c83e0(M& m, uint32_t t, const uint32_t*) {
    uint32_t st = m.u32(t + 0x310);
    uint8_t att = (uint8_t)m.call(0x9C7910, t, {st});
    if (!att) {
        if (m.u8(t + 0x4C8) != 0 || (m.u32(m.u32(t + 0x404) + 0x370) == 2 && m.u32(t + 0x440) != 0)) {
            m.call(0x9C8310, t);
            return 0;
        }
        uint8_t lead = (uint8_t)m.call(0x7B8AD0, m.u32(t + 0x3FC));
        set_state_inline(m, t, lead ? t + 0x4F0 : t + 0x52C);
        return 0;
    }
    if (m.u8(t + 0x4C8) == 0 && !(m.u32(m.u32(t + 0x404) + 0x370) == 2 && m.u32(t + 0x440) != 0)) {
        uint8_t lead = (uint8_t)m.call(0x7B8AD0, m.u32(t + 0x3FC));
        set_state_inline(m, t, lead ? t + 0x4F0 : t + 0x52C);
        return 0;
    }
    if (m.u32(m.u32(t + 0x404) + 0x370) == 0) {
        m.call(0x9C82D0, t, {t + 0x5C4});
        return 0;
    }
    if (st == t + 0x664) return 0;
    if ((uint8_t)m.call(m.u32(m.u32(t) + 0x1C), t)) {
        m.call(0x9C82D0, t, {t + 0x664});
        return 0;
    }
    uint32_t cur = m.u32(t + 0x310);
    if (cur == t + 0x5C4) { m.call(0x9C8310, t); return 0; }
    if (cur == t + 0x7BC) {
        if (m.u8(t + 0x4C8) == 0) return 0;
        m.call(0x9C82D0, t, {t + 0x778});
        return 0;
    }
    if (cur == t + 0x778) {
        if (m.u8(t + 0x791) == 0) {
            if (m.u8(t + 0x792) == 0) return 0;
            m.call(0x9C82D0, t, {t + 0x704});
            return 0;
        }
        if (m.u8(t + 0x790) == 0) { m.call(0x9C82D0, t, {t + 0x754}); return 0; }
        uint32_t dir = m.u32(t + 0x798);
        if (dir == 0) {
            float x = m.f32(m.u32(t + 0x3FC) + 0xC68);
            if (x > m.f32(0xCE398C)) dir = 1;                      // comiss; jbe (unordered -> not taken branch body)
            else if (m.f32(0xD1FBC0) > x) dir = 0xFFFFFFFFu;
            else {
                float r = m.callf(0xBD2F10, 1, {fbits(0.0f), m.u32(0xD05B54)});
                int32_t n = (int32_t)(int64_t)r;                    // _ftol2 (runs natively in the harness)
                dir = n >= 0x200 ? 1u : 0xFFFFFFFFu;
            }
        }
        m.call(0x9C7800, t + 0x79C, {dir});
        m.call(0x9C82D0, t, {t + 0x79C});
        return 0;
    }
    if (cur == t + 0x79C) {
        if ((uint8_t)m.call(0x9C7EA0, t + 0x79C)) m.call(0x9C82D0, t, {t + 0x734});
        return 0;
    }
    if (cur == t + 0x734) {
        if (m.u8(t + 0x74D) == 0) { m.call(0x9C82D0, t, {t + 0x754}); return 0; }
        if (m.u8(m.u32(t + 0x738) + 0xD1) != 0 && m.u8(t + 0x74C) == 0) return 0;
        m.call(0x9C82D0, t, {t + 0x704});
        return 0;
    }
    if (cur == t + 0x754) {
        if (!(uint8_t)m.call(0x9C7850, t + 0x754) && m.u8(t + 0x76C) == 0) return 0;
        m.call(0x9C82D0, t, {t + 0x704});
        return 0;
    }
    if (cur == t + 0x704) {
        if (!(uint8_t)m.call(0x9C7F00, t + 0x704)) return 0;
        m.call(0x9C82D0, t, {m.u8(t + 0x4C9) ? t + 0x778 : t + 0x664});
        return 0;
    }
    return 0;
}

// shared "+54h" altitude slot: ctl block c = ctl+37Ch; flag/one-shot bytes, value, dirty +31h (= ctl+3ADh)
template <class M> inline void alt_slot(M& m, uint32_t c, uint32_t over, uint32_t probe, uint32_t shot, uint32_t dst, uint32_t val) {
    if (m.u8(c + over) != 0) return;
    if (m.f32(c + probe) < 0.0f && m.u8(c + shot) == 0) {
        m.w8(c + 0x31, 1);
        m.w32(c + dst, x87_pass(val));   // the exe stores the value with fld/fstp: SNaN -> quiet
    }
    m.w8(c + shot, 0);
}

// 009C8920 BSP_BotTaskDiveBomb_UpdateCruiseProfile: thiscall(task), RET; tail jumps to 0099B740
template <class M> uint32_t db_cruise_9c8920(M& m, uint32_t t, const uint32_t*) {
    m.call(0x99B660, t);
    if ((uint8_t)m.call(0x7B8AD0, m.u32(t + 0x3FC))) {
        uint32_t tun = m.call(0x42E740, 0);
        uint32_t c = m.u32(t + 0x404) + 0x37C;
        alt_slot(m, c, 0x11, 4, 0x2D, 0x18, m.u32(tun + 0x4C0));
        uint32_t tun2 = m.call(0x42E740, c);
        uint32_t ctl = m.u32(t + 0x404);
        float r = m.callf(0xBD2F10, 1, {fbits(0.0f), m.u32(0xCE5380)});
        float v = x87_addf(r, m.f32(tun2 + 0x4CC));
        alt_slot(m, ctl + 0x37C, 0x10, 0, 0x2E, 0x1C, fbits(v));
        uint32_t e = m.u32(t + 0x404) + 0x37C;
        alt_slot(m, e, 0x12, 8, 0x2F, 0x20, m.u32(0xCE4C04));
    }
    uint32_t tun3 = m.call(0x42E740, 0);
    float p = x87_mulf(m.f32(tun3 + 0x4C4), m.f32(t + 0x41C));
    float old = m.f32(t + 0x4B0);
    m.wf(t + 0x4B0, old > p ? old : p);
    m.w32(t + 0x4BC, m.u32(0xCFDEB0));
    m.call(0x9C7A80, t + 0x3F8, {fbits(0.0f), 0});
    m.tail(0x99B740, t);
    return 0;
}

// 009C8A90 dive-bomb break-off test (slot +1Ch): thiscall(task) -> al
template <class M> uint32_t db_breakoff_9c8a90(M& m, uint32_t t, const uint32_t*) {
    if (!(uint8_t)m.call(0x99C230, t)) return 0;
    uint32_t tg = m.u32(t + 0x440);
    if (!tg || m.u8(tg + 0x5D)) return 1;
    if (m.u8(m.u32(t + 0x404) + 0x369) != 0 && m.u8(0xE17BF2) != 0) return 0;
    if ((uint8_t)m.call(0x9C7910, t, {m.u32(t + 0x310)}) && m.u8(t + 0x4C9) != 0) return 0;
    uint32_t p = m.call(0x427EB0, m.u32(t + 0x3FC));
    uint32_t out = m.local(12);
    uint32_t q = m.call(m.u32(m.u32(t + 0x3F8)), t + 0x3F8, {out});
    uint32_t d = m.local(12);
    for (int i = 0; i < 3; ++i) m.wf(d + 4 * i, x87_subf(m.f32(q + 4 * i), m.f32(p + 4 * i)));
    uint32_t tun = m.call(0x42E740, 0);
    float len = m.callf(0x42B2F0, d);
    double thr = m.r((double)m.f32(tun + 0x4C8) * m.f32(t + 0x41C));   // stays in ST0 (PC24/PC53)
    return thr > (double)len ? 0 : 1;
}

// 009C8290 dive-bomb step result (slot +50h): thiscall(task) -> eax
template <class M> uint32_t db_step_9c8290(M& m, uint32_t t, const uint32_t*) {
    uint32_t st = m.u32(t + 0x310);
    if ((uint8_t)m.call(0x9C7910, t, {st})) return st != t + 0x734 ? 0u : 2u;
    return 1;
}

}  // namespace a3
