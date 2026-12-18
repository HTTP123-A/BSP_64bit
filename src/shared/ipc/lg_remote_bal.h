// lg_remote_bal.h - REMOTE64 P4 ballistics (logic-64, 09/12/2026): bal_core.h's bullet / bomb ticks over any guns-style
// Env (r8/r32/rf/w8/w32/wf/call: RemoteEnv in the worker, HarnessEnv in test\lg_remote_test.cpp, Game32Env would also do).
//   fn 0x101 bullet 0x6E6490: self = rec,  args[0] = step bits, args[1] = world_mode
//   fn 0x102 bomb   0x6E1300: self = rec,  args[0] = step bits, args[1] = world_mode, args[2] = ocean, args[3] = gate130,
//                             args[4] = gate13c. The adapter sends a bomb only when vt[1A0h] / vt[19Ch] is not the torpedo
//                             0x857480 (its steer keeps a real pointer into the record: game side only) and vt[1A4h] is
//                             the stock 0x6E2800 (same precondition as bal_replace.cpp).
// Exe calls: id V|slot resolved here from memory (vtable), FSIN / FCOS / ATAN2 (_CIatan2) / ASIN go to the game side under
// their bal ids (lg_remote_guns.cpp GameHost runs them at the thread's CW). R = F24 (PC24) / double (PC53) from
// guns::pc_mode(). A host call with an out buffer (only vt[1A4h], excluded above) flags RXF_BAD_FN.
#pragma once
#include <cstdint>
#include <cstring>
#include "guns_env.h"
#include "../../modules/ballistic/src/bal_core.h"

namespace lg {

enum : uint32_t { RXB_BULLET = 0x101, RXB_BOMB = 0x102 };
inline bool RxBalKnown(uint32_t fn) { return fn == RXB_BULLET || fn == RXB_BOMB; }
inline const char* RxBalName(uint32_t fn) { return fn == RXB_BULLET ? "bullet" : fn == RXB_BOMB ? "bomb" : "?"; }

template <class E>
struct RxBalMem {
    E* e;
    float rf(uint32_t a) const { return e->rf(a); }
    uint32_t ru(uint32_t a) const { return e->r32(a); }
    int32_t ri(uint32_t a) const { return int32_t(e->r32(a)); }
    uint8_t rb(uint32_t a) const { return e->r8(a); }
    void wf(uint32_t a, float v) const { e->wf(a, v); }
    void wu(uint32_t a, uint32_t v) const { e->w32(a, v); }
    void wb(uint32_t a, uint8_t v) const { e->w8(a, v); }
    void rd(uint32_t a, void* d, uint32_t n) const {
        uint8_t* q = static_cast<uint8_t*>(d);
        uint32_t k = 0;
        for (; k + 4 <= n; k += 4) { const uint32_t v = e->r32(a + k); std::memcpy(q + k, &v, 4); }
        for (; k < n; ++k) q[k] = e->r8(a + k);
    }
    void wr(uint32_t a, const void* s, uint32_t n) const {
        const uint8_t* q = static_cast<const uint8_t*>(s);
        uint32_t k = 0;
        for (; k + 4 <= n; k += 4) { uint32_t v; std::memcpy(&v, q + k, 4); e->w32(a + k, v); }
        for (; k < n; ++k) e->w8(a + k, q[k]);
    }
    // only torpedo_steer_856bb0 takes a raw pointer into the record; the adapter never sends a torpedo -> flagged
    uint8_t* p(uint32_t) const {
        static thread_local uint8_t scratch[256];
        if (flags) *flags |= 4u;   // RXF_BAD_FN
        return scratch;
    }
    uint32_t* flags;
};

template <class E>
struct RxBalCtx {
    E* e;
    uint32_t* flags;
};
template <class E>
uint32_t RxBalCallU(void* ctx, uint32_t id, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t n, const void*,
                    uint32_t, void* out, uint32_t no) {
    RxBalCtx<E>& c = *static_cast<RxBalCtx<E>*>(ctx);
    if (out && no) { if (c.flags) *c.flags |= 4u; std::memset(out, 0, 4 * size_t(no)); }
    const uint32_t target = (id & bal::V) ? c.e->r32(c.e->r32(ecx) + (id & 0x7FFFFFFFu)) : id;
    return c.e->call(target, ecx, args, int(n), guns::RET_EAX, edx).eax;
}
template <class E>
float RxBalCallF(void* ctx, uint32_t id, uint32_t ecx, uint32_t edx, const uint32_t* args, uint32_t n) {
    RxBalCtx<E>& c = *static_cast<RxBalCtx<E>*>(ctx);
    uint32_t target = id;
    if ((id & bal::V) && id != bal::FSIN && id != bal::FCOS) target = c.e->r32(c.e->r32(ecx) + (id & 0x7FFFFFFFu));
    return float(c.e->call(target, ecx, args, int(n), guns::RET_ST0, edx).st0);
}

template <class E>
uint32_t RxRunBal(E& e, uint32_t fn, uint32_t rec, const uint32_t* a, uint32_t* flags) {
    RxBalCtx<E> ctx{&e, flags};
    const BalHost bh{&ctx, &RxBalCallU<E>, &RxBalCallF<E>};
    const bal::Host H{&bh};
    const RxBalMem<E> m{&e, flags};
    float step;
    std::memcpy(&step, &a[0], 4);
    const bool pc53 = guns::pc_mode() == guns::PC53;
    if (fn == RXB_BULLET) {
        if (pc53) bal::bullet_tick_6e6490<double>(m, H, rec, step, int32_t(a[1]));
        else bal::bullet_tick_6e6490<bal::F24>(m, H, rec, step, int32_t(a[1]));
    } else if (fn == RXB_BOMB) {
        if (pc53) bal::bomb_tick_6e1300<double>(m, H, rec, step, int32_t(a[1]), a[2], a[3] != 0, a[4] != 0);
        else bal::bomb_tick_6e1300<bal::F24>(m, H, rec, step, int32_t(a[1]), a[2], a[3] != 0, a[4] != 0);
    } else if (flags) {
        *flags |= 4u;
    }
    return 0;
}

}  // namespace lg
