// gw_world2.h - game_world port, luot 2 (port_game_world_1211, claude3, 11/12/2026). CHUA THU trong game.
//
// Same rules as gw_world.h: capstone listings in MOD\agents\claude3\port_game_world_1211\asm, template<class E> over the
// u32-address Env, unported children through the exe address (e.call). x87: ops whose result is only compared or stored
// as float use rnd() = one rounding at the caller's precision (PC24 -> float, PC53 -> double); a float op result goes
// through double at most once (double rounding of +,-,*,/ of float operands is innocuous).
// IAT: EnterCriticalSection [CE2218], LeaveCriticalSection [CE2210], InterlockedDecrement [CE2220] (stdcall, 1 arg)
// are read from the import table and called like the exe does.
#pragma once
#include "gw_world.h"

namespace gw {

constexpr u32 kIatEnterCs = ::game::exe::var::imports::enterCriticalSection;
constexpr u32 kIatLeaveCs = ::game::exe::var::imports::leaveCriticalSection;
constexpr u32 kIatDecrement = ::game::exe::var::imports::interlockedDecrement;
constexpr u32 kNew = ::game::exe::fn::crt::newMemory;          // operator new (cdecl), stays in the exe
constexpr u32 kUnregPair = ::game::exe::fn::entity::watchEnds;    // Observer_UnregisterPair (ECX observed, EDX observer)
constexpr u32 kRegPair = ::game::exe::fn::entity::watch;      // Observer_RegisterPair (ECX observed, EDX observer)

// one x87 rounding at the precision of the calling thread. PC24 keeps the x87 15-bit exponent: round the mantissa to
// 24 bits without clamping to the float range (a float cast would overflow / denormalise earlier than the FPU).
inline double rnd(double v) {
    if (pc_mode() != PC24 || !(v == v) || v == 0.0 || std::isinf(v)) return v;
    if (const double a = std::fabs(v); a >= 0x1p-126 && a < 0x1p127) return static_cast<double>(static_cast<float>(v));   // L 12/12: same 24-bit rounding for every normal float, ~20x cheaper
    int ex = 0;
    const double m = std::frexp(v, &ex);
    return std::ldexp(std::nearbyint(std::ldexp(m, 24)), ex - 24);
}

template <class E>
inline void call_cx_dx(E& e, u32 target, u32 ecx, u32 edx) { e.call(target, ecx, nullptr, 0, RET_VOID, edx); }
template <class E>
inline u32 call_cx_dx_i(E& e, u32 target, u32 ecx, u32 edx) { return e.call(target, ecx, nullptr, 0, RET_EAX, edx).eax; }

// lock of ObserverLockOwner (+4): CRITICAL_SECTION with an extra depth counter at +18h
template <class E>
inline void obs_lock(E& e, u32 L) {
    if (!L) return;
    call_v(e, e.r32(kIatEnterCs), 0, {L});
    e.w32(L + 0x18, e.r32(L + 0x18) + 1u);
}
template <class E>
inline void obs_unlock(E& e, u32 L) {
    if (!L) return;
    e.w32(L + 0x18, e.r32(L + 0x18) - 1u);
    call_v(e, e.r32(kIatLeaveCs), 0, {L});
}

// ================================================================== Node
// 0x59BEF0 NodeHandle_Release (thiscall handle), ret 0: if *h: 0xB6DFA0(*h); *h = 0.
template <class E>
void node_handle_release_59bef0(E& e, u32 s) {
    const u32 n = e.r32(s);
    if (!n) return;
    call_v(e, ::game::exe::fn::effects::endNode, n, {});
    e.w32(s, 0);
}

// 0xB6DFA0 Node_UnlinkAndRelease (thiscall node), ends with a tail jump to node->vt[18h] (no stack args, ret 0 at
// every caller: 0x59BEF0 pushes nothing). Parent (+30h): unlink from the sibling list (+3Ch next, +40h prev), parent
// first child +34h, child count +38h. No parent: scene root list (+A4h) through 0xB72220.
template <class E>
void node_unlink_before_release(E& e, u32 s) {
    const u32 p = e.r32(s + 0x30);
    if (p) {
        const u32 pv = e.r32(s + 0x40);
        e.w32(s + 0x30, 0);
        if (pv) e.w32(pv + 0x3C, e.r32(s + 0x3C));
        const u32 nx = e.r32(s + 0x3C);
        if (nx) e.w32(nx + 0x40, e.r32(s + 0x40));
        const u32 f = e.r32(p + 0x34);
        if (f == s) e.w32(p + 0x34, e.r32(f + 0x3C));
        e.w32(p + 0x38, e.r32(p + 0x38) - 1u);
        e.w32(s + 0x30, 0);
    } else {
        const u32 sc = e.r32(s + 0xA4);
        if (sc) {
            call_v(e, ::game::exe::fn::other::BSP_NodeRootList_Unlink, sc, {s});
            e.w32(s + 0xA4, 0);
        }
    }
}

template <class E>
void node_unlink_release_b6dfa0(E& e, u32 s) {
    node_unlink_before_release(e, s);
    call_v(e, vfn(e, s, 0x18), s, {});
}

// 0xB6F8D0 Node_ScalarDeletingDestructor (thiscall node, flags), ret 4, EAX = node: 0xB6F440 Destroy, then if flags&1
// return the slot to the pool 0x108FF58 (0xB6E490). Prolog 3 bytes before the call: native only.
template <class E>
u32 node_scalar_delete_b6f8d0(E& e, u32 s, u32 flags) {
    call_v(e, ::game::exe::fn::render::endNode, s, {});
    if (flags & 1u) call_v(e, ::game::exe::fn::nativeNodePool::returnRawSlot, ::game::exe::var::scene::nodePool, {s});
    return s;
}

// 0xB6E0D0 Node_GetInverseWorldMatrix (thiscall node), ret 0, EAX = node+60h. Flags +5Ch: bit 8 = cached; bit 2 =
// world matrix valid (else 0xB6DB70). Inverse of +F0h (0xB63B30, ECX out local 40h, EDX matrix, returns the out)
// copied to +60h by 0x4134F0.
template <class E>
u32 node_get_inverse_world_b6e0d0(E& e, u32 s) {
    const u32 f = e.r32(s + 0x5C);
    if (!(f & 8u)) {
        if (!(f & 2u)) call_v(e, ::game::exe::fn::node::refreshWorld, s, {});
        const u32 mk = e.local_mark();
        const u32 tmp = e.local(0x40);
        const u32 m = call_cx_dx_i(e, ::game::exe::fn::cameraInput::inverseOfPose, tmp, s + 0xF0);
        call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x60, {m});
        e.w32(s + 0x5C, e.r32(s + 0x5C) | 8u);
        e.local_release(mk);
    }
    return s + 0x60;
}

// 0xB6E490 NativeNodePool_ReturnRawSlot (thiscall pool, node), ret 4. Under the pool lock (CS +0Ch, depth +24h): block
// = blocks(+28h)[node+174h]; slot index (node - block) / 178h (signed) pushed on the block free stack (u16 [+2F00h +
// 2*count], count u16 +2F40h); lowest block with free slots +34h = min(+34h, block id).
template <class E>
void node_pool_return_b6e490(E& e, u32 s, u32 node) {
    const u32 cs = s + 0x0C;
    call_v(e, e.r32(kIatEnterCs), 0, {cs});
    e.w32(cs + 0x18, e.r32(cs + 0x18) + 1u);
    const u32 b = e.r32(node + 0x174);
    const u32 blk = e.r32(e.r32(s + 0x28) + b * 4u);
    const i32 d = (i32)(node - blk);
    const u16 idx = (u16)(u32)(d / 0x178);
    const u32 cnt = e.r16(blk + 0x2F40);
    e.w16(blk + cnt * 2u + 0x2F00, idx);
    e.w16(blk + 0x2F40, (u16)(e.r16(blk + 0x2F40) + 1u));
    if (b < e.r32(s + 0x34)) e.w32(s + 0x34, b);
    e.w32(cs + 0x18, e.r32(cs + 0x18) - 1u);
    call_v(e, e.r32(kIatLeaveCs), 0, {cs});
}

// 0xB6EE10 Node_RemoveMatchingScene (thiscall node, scene, bool recurse), ret 8. Node scene ref +170h == scene:
// 0xB83EC0(scene; node) light unregister, drop the ref (InterlockedDecrement +4, zero -> vt[0]() with no stack arg).
// recurse (low byte): every child (+34h first, +3Ch next) ->vt[54h](scene, 1).
template <class E>
void node_remove_scene_b6ee10(E& e, u32 s, u32 scene, u32 rec) {
    const u32 c = e.r32(s + 0x170);
    if (c == scene) {
        if (c) call_v(e, ::game::exe::fn::scene::lightLeaves, c, {s});
        const u32 o = e.r32(s + 0x170);
        if (o) {
            e.w32(s + 0x170, 0);
            if (call_i(e, e.r32(kIatDecrement), 0, {o + 4}) == 0) call_v(e, vfn(e, o, 0), o, {});
        }
    }
    if (rec & 0xFFu)
        for (u32 k = e.r32(s + 0x34); k; k = e.r32(k + 0x3C)) call_v(e, vfn(e, k, 0x54), k, {scene, 1u});
}

// 0xB724E0 NativeScene_Construct (thiscall scene, const NativeString* name), ret 4, EAX = scene. 0x925490 base,
// vt D62D48, +0Ch root list = 0, name string +10h (size) / +14h (data) = copy of *name (0x41DD40 resize(size, 1) then
// memcpy when size != 0; skipped when name == &scene+10h), +1Ch/+20h = 0, +18h = 1.0f.
template <class E>
u32 native_scene_construct_b724e0(E& e, u32 s, u32 name) {
    call_v(e, ::game::exe::fn::render::startLinked, s, {});
    const u32 str = s + 0x10;
    e.w32(s, ::game::exe::vtable::DestroySceneTable);
    e.w32(s + 0x0C, 0);
    e.w32(str, 0);
    e.w32(str + 4, 0);
    e.w32(s + 0x1C, 0);
    e.w32(s + 0x20, 0);
    if (str != name) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, str, {e.r32(name), 1u});
        if (e.r32(name)) {
            const u32 n = e.r32(str);
            call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(str + 4), e.r32(name + 4), n});
        }
    }
    e.w32(s + 0x18, 0x3F800000u);
    return s;
}

// ================================================================== Observer
// Observer slot set (thiscall slot, observed), ret 4: 0x483910, 0x656E20 (void) and 0x855FE0 (EAX = slot). Same
// code: if slot+14h != new: unregister the old pair, store, register the new one (ECX observed, EDX slot).
template <class E>
u32 observer_slot_set(E& e, u32 s, u32 o) {
    const u32 c = e.r32(s + 0x14);
    if (c != o) {
        if (c) call_cx_dx(e, kUnregPair, c, s);
        e.w32(s + 0x14, o);
        if (o) call_cx_dx(e, kRegPair, o, s);
    }
    return s;
}

// ObserverRef destructors (thiscall ref), ret 0: 0x47BEC0 (vt CE6430), 0x653400 (vt CF64AC), 0x6E0860 (vt CF9348):
// store the vtable, unregister +14h if set, 0x695870 CallbackOwner_Destroy. The SEH frame only matters on unwind.
template <class E>
void observer_ref_destruct(E& e, u32 s, u32 vt) {
    e.w32(s, vt);
    const u32 c = e.r32(s + 0x14);
    if (c) call_cx_dx(e, kUnregPair, c, s);
    call_v(e, ::game::exe::fn::observer::end, s, {});
}

// Observer copy constructors (thiscall ref, const ref* src), ret 4, EAX = ref: 0x6587C0 (vt CF64AC), 0x7B3FC0 (vt
// CF5C20). +4/+8/+0Ch = 0, byte +10h = 1 (after 0), observed +14h = src+14h, registered when non-zero.
template <class E>
u32 observer_ref_copy(E& e, u32 s, u32 src, u32 vt) {
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    e.w32(s + 0x0C, 0);
    e.w8(s + 0x10, 0);
    e.w32(s, vt);
    const u32 o = e.r32(src + 0x14);
    e.w32(s + 0x14, o);
    e.w8(s + 0x10, 1);
    if (o) call_cx_dx(e, kRegPair, o, s);
    return s;
}

// 0x65AFF0 ObserverRef_OnObservedReleased (thiscall ref, object), ret 4: x = object->vt[4](); if x == ref+14h:
// clear and unregister (ECX x, EDX ref).
template <class E>
void observer_ref_released_65aff0(E& e, u32 s, u32 obj) {
    const u32 x = call_i(e, vfn(e, obj, 4), obj, {});
    if (x != e.r32(s + 0x14)) return;
    e.w32(s + 0x14, 0);
    call_cx_dx(e, kUnregPair, x, s);
}

// 0x6CE430 BufferedCallbackOwner_Destruct (thiscall), ret 0: free(+14h) (0xBF6989, cdecl) then tail 0x695870.
template <class E>
void buffered_cb_owner_destruct_6ce430(E& e, u32 s) {
    const u32 b = e.r32(s + 0x14);
    if (b) call_v(e, ::game::exe::fn::crt::free, 0, {b});
    call_v(e, ::game::exe::fn::observer::end, s, {});
}

// 0x695000 ObserverPair_Destroy (thiscall pair), ret 0: erase the pair from both edge arrays (observed +4, observer
// +8, array at +4 of each; 0x694F60 ECX array EDX pair), then vt[0](1).
template <class E>
void observer_pair_destroy_695000(E& e, u32 s) {
    const u32 a = e.r32(s + 4);
    const u32 b = e.r32(s + 8);
    call_cx_dx(e, ::game::exe::fn::other::BSP_ObserverEdgeArray_Erase, a + 4, s);
    call_cx_dx(e, ::game::exe::fn::other::BSP_ObserverEdgeArray_Erase, b + 4, s);
    call_v(e, vfn(e, s, 0), s, {1u});
}

// 0x694280 ObserverLockOwner_Get (no args), ret 0, EAX = singleton [E198E0]; created once under the manager lock
// (0x415350 manager, lock +10h): new(8) + 0x694200 ctor, registered with 0xBD0C30.
template <class E>
u32 observer_lock_owner_get_694280(E& e) {
    if (e.r32(::game::exe::var::observerLockOwner::at)) return e.r32(::game::exe::var::observerLockOwner::at);
    const u32 L = e.r32(call_i(e, ::game::exe::fn::shared::getSingletons, 0, {}) + 0x10);
    obs_lock(e, L);
    if (!e.r32(::game::exe::var::observerLockOwner::at)) {
        u32 p = call_i(e, kNew, 0, {8u});
        p = p ? call_i(e, ::game::exe::fn::scene::ObserverLockOwner_Construct, p, {}) : 0u;
        e.w32(::game::exe::var::observerLockOwner::at, p);
        const u32 m = call_i(e, ::game::exe::fn::shared::getSingletons, 0, {});
        call_v(e, ::game::exe::fn::scene::endSingleton, m, {e.r32(::game::exe::var::observerLockOwner::at)});
    }
    obs_unlock(e, L);
    return e.r32(::game::exe::var::observerLockOwner::at);
}

// 0x694A60 Observer_RegisterPair (ECX observed, EDX observer), ret 0: under the owner lock, existing pair (0x6949D0)
// -> refcount +0Ch += 1, else 0x694850 ObserverEdge_Create.
template <class E>
void observer_register_pair_694a60(E& e, u32 a, u32 b) {
    const u32 L = e.r32(call_i(e, ::game::exe::fn::shared::lockOfLinks, 0, {}) + 4);
    obs_lock(e, L);
    const u32 p = call_cx_dx_i(e, ::game::exe::fn::other::BSP_Observer_FindPair, a, b);
    if (!p) call_cx_dx(e, ::game::exe::fn::other::BSP_ObserverEdge_Create, a, b);
    else e.w32(p + 0x0C, e.r32(p + 0x0C) + 1u);
    obs_unlock(e, L);
}

// 0x6956A0 Observer_UnregisterPairIfRegistered (ECX, EDX), ret 0: under the owner lock, 0x694AF0 -> 0x6952A0.
template <class E>
void observer_unregister_if_6956a0(E& e, u32 a, u32 b) {
    const u32 L = e.r32(call_i(e, ::game::exe::fn::shared::lockOfLinks, 0, {}) + 4);
    obs_lock(e, L);
    if (call_cx_dx_i(e, ::game::exe::fn::entity::isWatching, a, b) & 0xFFu) call_cx_dx(e, kUnregPair, a, b);
    obs_unlock(e, L);
}

// 0x6626E0 ObserverStringRecord_Assign (thiscall dst, const src*), ret 4, EAX = dst: +4..+0Ch copied, string +10h
// (0x408120 assign substring (src+10h, 0, -1)), +2Ch/+30h, observer slot at +34h (observed +48h) re-pointed.
template <class E>
u32 observer_string_record_assign_6626e0(E& e, u32 s, u32 src) {
    e.w32(s + 4, e.r32(src + 4));
    e.w32(s + 8, e.r32(src + 8));
    e.w32(s + 0x0C, e.r32(src + 0x0C));
    call_v(e, ::game::exe::fn::other::BSP_LegacySboString_AssignSubstring, s + 0x10, {src + 0x10, 0u, 0xFFFFFFFFu});
    e.w32(s + 0x2C, e.r32(src + 0x2C));
    e.w32(s + 0x30, e.r32(src + 0x30));
    observer_slot_set(e, s + 0x34, e.r32(src + 0x48));
    return s;
}

// 0x9FCFD0 LandStateObserverVector_PushBack (thiscall vec {data, size, cap}, const elem*), ret 4. Full: reserve
// max(2*cap, 1) (0x7B4400); slot data + 18h*size: 0x7B3FC0 copy then vt CF5C94; size += 1.
template <class E>
void landstate_vec_push_9fcfd0(E& e, u32 s, u32 el) {
    const u32 cap = e.r32(s + 8);
    if (e.r32(s + 4) == cap) {
        u32 n = cap + cap;
        if ((i32)n <= 1) n = 1;
        call_v(e, ::game::exe::fn::other::BSP_LandStateObserverVector_Reserve, s, {n});
    }
    const u32 p = e.r32(s) + e.r32(s + 4) * 0x18u;
    if (p) {
        call_v(e, ::game::exe::fn::other::BSP_LandStateObserverElement_Copy, p, {el});
        e.w32(p, ::game::exe::var::rdata::rdata_CF5C94);
    }
    e.w32(s + 4, e.r32(s + 4) + 1u);
}

// ================================================================== world / game helpers
// 0x903F30 World_UnlinkFromUpdateChain (thiscall chain {first, last, count}, node), ret 4. Node +34h prev, +38h next.
// A node with no links while count > 1 (signed) is not in the chain: nothing.
template <class E>
void world_unlink_update_903f30(E& e, u32 s, u32 n) {
    const u32 p = e.r32(n + 0x34);
    if (!p && e.r32(n + 0x38) == 0 && (i32)e.r32(s + 8) > 1) return;
    if (p) e.w32(p + 0x38, e.r32(n + 0x38));
    else e.w32(s, e.r32(n + 0x38));
    const u32 nx = e.r32(n + 0x38);
    if (nx) e.w32(nx + 0x34, e.r32(n + 0x34));
    else e.w32(s + 4, e.r32(n + 0x34));
    e.w32(n + 0x38, 0);
    e.w32(n + 0x34, 0);
    e.w32(s + 8, e.r32(s + 8) - 1u);
}

// 0x903860 World_GroundHeightAt (thiscall world, const vec3* p, float* out), ret 8, EAX = (*out != -1000).
// *out = -1000; for every ground provider (list +34Ch, next +4, owner +8 -> +3D0h): h = vt[28h](x, z) (ST0, stored
// float) and *out = max. Result compare: float out against double -1000 (NaN -> 1).
template <class E>
u32 world_ground_height_903860(E& e, u32 s, u32 pt, u32 out) {
    e.w32(out, ::game::exe::floatBits(-1e+03f));
    for (u32 n = e.r32(s + 0x34C); n; n = e.r32(n + 4)) {
        const u32 o = e.r32(e.r32(n + 8) + 0x3D0);
        const u32 z = x87copy(e.r32(pt + 8)), x = x87copy(e.r32(pt));
        const float h = (float)e.call(vfn(e, o, 0x28), o, std::initializer_list<u32>{x, z}.begin(), 2, RET_ST0).st0;
        if (h > e.rf(out)) e.w32(out, bitsf(h));
    }
    return e.rf(out) == -1000.0f ? 0u : 1u;
}

// 0x59C9B0 World_PointBeyondMapMargin (thiscall world, const vec3* p, float margin), ret 8, EAX 0/1.
// x < min_x(+711Ch) - m, x > +7128h + m, z > +7124h + m, z < +7130h - m (each sum one x87 rounding, ordered compare).
template <class E>
u32 world_beyond_margin_59c9b0(E& e, u32 s, u32 pt, u32 mb) {
    const double m = fbits(mb);
    const double x = fbits(x87copy(e.r32(pt)));
    if (rnd((double)e.rf(s + 0x711C) - m) > x) return 1;
    if (x > rnd((double)e.rf(s + 0x7128) + m)) return 1;
    const double z = fbits(x87copy(e.r32(pt + 8)));
    if (z > rnd((double)e.rf(s + 0x7124) + m)) return 1;
    if (rnd((double)e.rf(s + 0x7130) - m) > z) return 1;
    return 0;
}

// 0x4B48E0 Game_IsAabbInView (thiscall game, aabb), ret 4: camera = (+1ED4h)->+1BCh; 0x0B71590 classify != AAAh.
template <class E>
u32 game_is_aabb_in_view_4b48e0(E& e, u32 s, u32 box) {
    const u32 a = e.r32(s + 0x1ED4);
    if (!a) return 0;
    const u32 c = e.r32(a + 0x1BC);
    if (!c) return 0;
    return call_i(e, ::game::exe::fn::camera::BSP_Camera_ClassifyAabb, c, {box}) != 0xAAAu ? 1u : 0u;
}

// 0x4B4B00 Game_GetControlledVehicle (no args), ret 0: player object [E188D8] if vt[5Ch](5), else its +3D0h if
// vt[5Ch](18h), else 0 (the global is re-read before each use).
template <class E>
u32 game_controlled_vehicle_4b4b00(E& e) {
    u32 p = e.r32(::game::exe::var::playerObject);
    if (!p) return 0;
    if (call_i(e, vfn(e, p, 0x5C), p, {5u}) & 0xFFu) return e.r32(::game::exe::var::playerObject);
    p = e.r32(::game::exe::var::playerObject);
    if (call_i(e, vfn(e, p, 0x5C), p, {0x18u}) & 0xFFu) return e.r32(e.r32(::game::exe::var::playerObject) + 0x3D0);
    return 0;
}

// 0x5D4A10 Game_IsStandardGameMode (no args), ret 0: 0x4BCA50(Game) in {0, 1, 2, 3} (called 4 times like the exe).
template <class E>
u32 game_is_standard_mode_5d4a10(E& e) {
    const u32 m0 = call_i(e, ::game::exe::fn::session::gameMode, e.r32(kGame), {});
    const u32 m1 = call_i(e, ::game::exe::fn::session::gameMode, e.r32(kGame), {});
    const u32 m2 = call_i(e, ::game::exe::fn::session::gameMode, e.r32(kGame), {});
    const u32 m3 = call_i(e, ::game::exe::fn::session::gameMode, e.r32(kGame), {});
    return (m0 == 0 || m1 == 1 || m2 == 2 || m3 == 3) ? 1u : 0u;
}

// 0x7F74B0 PlayerRecord_IsTalking (ECX record), ret 0: talk time +8Ch is reset to 0 when it is past now(Game+64Ch)
// + 10 (one rounding); talking = (+8Ch + 1) > now.
template <class E>
u32 player_is_talking_7f74b0(E& e, u32 r) {
    const u32 g = e.r32(kGame) + 0x64C;
    const double t = e.rf(r + 0x8C);
    if (t > rnd((double)e.rf(g) + 10.0)) e.w32(r + 0x8C, 0);
    const double t1 = rnd((double)e.rf(r + 0x8C) + 1.0);
    return t1 > (double)e.rf(g) ? 1u : 0u;
}

// 0x4C6B20 Game_UpdateCutscenePlayback (thiscall game, float dt), ret 4. Cutscene player +38h; skipped while
// +634h set and +635h clear. 0x530630(prompt singleton 0x425D10; 0); state +60h == 4 -> done; action 3 pressed
// (0x4C43C0) -> 0x45F600 stop, 0x4BEA40 delete (ECX = &local copy), +38h = 0; else 0x45F970 advance(dt).
template <class E>
void game_update_cutscene_4c6b20(E& e, u32 s, u32 dt) {
    const u32 p = e.r32(s + 0x38);
    if (e.r8(s + 0x634) && !e.r8(s + 0x635)) return;
    if (!p) return;
    const u32 ui = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
    call_v(e, ::game::exe::fn::menu::fn_530630, ui, {0u});
    if (e.r32(p + 0x60) == 4) return;
    if (call_i(e, ::game::exe::fn::input::actionPressed, s, {3u}) & 0xFFu) {
        call_v(e, ::game::exe::fn::planes::BSP_EngineMovie_Stop, p, {});
        const u32 mk = e.local_mark();
        const u32 loc = e.local(4);
        e.w32(loc, p);
        call_v(e, ::game::exe::fn::menu::CutscenePlayerPtr_Delete, loc, {});
        e.local_release(mk);
        e.w32(s + 0x38, 0);
        return;
    }
    call_v(e, ::game::exe::fn::planes::BSP_EngineMovie_Advance, p, {x87copy(dt)});
}

// 0x4D3ED0 Game_EnqueueStateRequest (thiscall std::deque<int> {+4 map, +8 mapsize, +0Ch off, +10h size}, const int*),
// ret 4: grow (0x4D20D0(1)) when the back block is full, allocate the block (new 10h), store, size += 1.
template <class E>
void game_enqueue_state_4d3ed0(E& e, u32 s, u32 v) {
    const u32 sz = e.r32(s + 0x10);
    if (!((e.r32(s + 0x0C) + sz) & 3u) && e.r32(s + 8) <= ((sz + 4u) >> 2)) call_v(e, ::game::exe::fn::scene::Game_GrowStateRequestMap, s, {1u});
    const u32 ms = e.r32(s + 8);
    const u32 pos = e.r32(s + 0x0C) + e.r32(s + 0x10);
    u32 blk = pos >> 2;
    if (ms <= blk) blk -= ms;
    if (e.r32(e.r32(s + 4) + blk * 4u) == 0) {
        const u32 nb = call_i(e, kNew, 0, {0x10u});
        e.w32(e.r32(s + 4) + blk * 4u, nb);
    }
    const u32 p = e.r32(e.r32(s + 4) + blk * 4u) + (pos & 3u) * 4u;
    if (p) e.w32(p, e.r32(v));
    e.w32(s + 0x10, e.r32(s + 0x10) + 1u);
}

// 0x4D7F90 Game_RequestReturnToTitle (thiscall game), ret 0: drain (0x4C88A0); online [E198C4] -> enqueue 10h then 2
// on +5D8h, else +5D4h = 2; not signed in (0x67C8F0) -> tail 0xA3E6A0(ECX [F8ABE8]).
template <class E>
void game_return_to_title_4d7f90(E& e, u32 s) {
    call_v(e, ::game::exe::fn::other::BSP_Game_DrainStateRequests, s, {});
    if (e.r32(::game::exe::var::view)) {
        const u32 mk = e.local_mark();
        const u32 loc = e.local(4);
        e.w32(loc, 0x10);
        call_v(e, ::game::exe::fn::mission::addState, s + 0x5D8, {loc});
        e.w32(loc, 2);
        call_v(e, ::game::exe::fn::mission::addState, s + 0x5D8, {loc});
        e.local_release(mk);
    } else {
        e.w32(s + 0x5D4, 2);
    }
    if (call_i(e, ::game::exe::fn::other::BSP_Game_IsSignInStateValid, 0, {}) & 0xFFu) return;
    call_v(e, ::game::exe::fn::network::BSP_XLiveManager_RestartSignin_Provisional, e.r32(::game::exe::var::users), {});
}

// 0x4BB550 Game_OccupyParticipantSlot (thiscall game, idx, name, name2, a3..a11), ret 30h, EAX = [F8A2FC]->vt[28h]().
// Slot = game + 748h + 118h*idx: +8 = 1, strcpy +58h / +78h, fields +80h/+84h/+89h(byte a5)/+88h(byte a6)/+54h/+D0h..
template <class E>
u32 game_occupy_slot_4bb550(E& e, u32 s, const u32* a) {
    const u32 d = a[0] * 0x118u + s + 0x748u;
    e.w8(d + 8, 1);
    u32 q = d + 0x58, src = a[1];
    for (;;) { const u8 c = e.r8(src++); e.w8(q++, c); if (!c) break; }
    q = d + 0x78; src = a[2];
    for (;;) { const u8 c = e.r8(src++); e.w8(q++, c); if (!c) break; }
    e.w32(d + 0x80, a[3]);
    e.w32(d + 0x84, a[4]);
    e.w8(d + 0x89, (u8)a[5]);
    e.w8(d + 0x88, (u8)a[6]);
    e.w32(d + 0x54, a[7]);
    e.w32(d + 0xD0, a[8]);
    e.w32(d + 0xD4, a[9]);
    e.w32(d + 0xD8, a[10]);
    e.w32(d + 0xDC, a[11]);
    const u32 o = e.r32(::game::exe::var::networkSession);
    return call_i(e, vfn(e, o, 0x28), o, {});
}

// 0x45C470 Game_RebuildLocalPlayerUnits (thiscall game), ret 0: +193Ch = 0, tail 0x4C3CB0.
template <class E>
void game_rebuild_local_units_45c470(E& e, u32 s) {
    e.w8(s + 0x193C, 0);
    call_v(e, ::game::exe::fn::mission::listLocalUnits, s, {});
}

// 0x4B4F40 EntityIdTablePair_Reset (thiscall), ret 0: 0x951560 on this and this+54h. Prolog 3 bytes: native only.
template <class E>
void entity_id_pair_reset_4b4f40(E& e, u32 s) {
    call_v(e, ::game::exe::fn::other::BSP_EntityIdTable_Reset, s, {});
    call_v(e, ::game::exe::fn::other::BSP_EntityIdTable_Reset, s + 0x54, {});
}

// 0x9517C0 EntityIdTable_Allocate (thiscall table, u16 id (0 = first free), owner), ret 8, EAX = id (word of the
// record for id 0, else the full argument). Record (10h bytes: +0 next, +4 prev, +8 id, +0Ch owner) moves from the free
// list to the used list head +3Ch; free count +50h -= 1 (rebuilt by 0x951720 when 0). Prolog 4 bytes: native only.
template <class E>
u32 entity_id_allocate_9517c0(E& e, u32 s, u32 id, u32 owner) {
    if (e.r32(s + 0x50) == 0) call_v(e, ::game::exe::fn::scene::EntityIdTable_RebuildFreeList, s, {});
    u32 rec, r;
    if ((id & 0xFFFFu) == 0) {
        rec = e.r32(s + 0x10);
        r = e.r16(rec + 8);
    } else {
        rec = (((id & 0xFFFFu) - e.r32(s + 4)) << 4) + e.r32(s + 0x4C);
        r = id;
    }
    const u32 pv = e.r32(rec + 4);
    e.w32(rec + 0x0C, owner);
    e.w32(e.r32(rec) + 4, pv);
    e.w32(e.r32(rec + 4), e.r32(rec));
    const u32 h = s + 0x3C;
    e.w32(rec + 4, h);
    const u32 f = e.r32(h);
    e.w32(rec, f);
    e.w32(f + 4, rec);
    e.w32(e.r32(rec + 4), rec);
    e.w32(s + 0x50, e.r32(s + 0x50) - 1u);
    return r;
}

// 0x4B8A40 world_view_job scalar delete (thiscall job, flags), ret 4, EAX = job: [E18AD8] = 0, vt CE3818, free.
template <class E>
u32 world_view_job_delete_4b8a40(E& e, u32 s, u32 flags) {
    e.w32(::game::exe::var::data::data_E18AD8, 0);
    e.w32(s, ::game::exe::vtable::NoTable);
    if (flags & 1u) call_v(e, kFree, 0, {s});
    return s;
}

// 0x4A9800 GameClassRegistry_Destroy (thiscall), ret 0: erase the whole tree (0x4A9240(ECX tree +4; &it, tree, head
// first, tree, head)), free the head node, +8/+0Ch = 0, [E187BC] = 0, vt CE3818.
template <class E>
void class_registry_destroy_4a9800(E& e, u32 s) {
    const u32 t = s + 4;
    const u32 head = e.r32(s + 8);
    const u32 mk = e.local_mark();
    const u32 it = e.local(4);
    call_v(e, ::game::exe::fn::other::STL_ClassKeyTree_EraseRange_004a9240, t, {it, t, e.r32(head), t, head});
    e.local_release(mk);
    call_v(e, kFree, 0, {e.r32(t + 4)});
    e.w32(t + 4, 0);
    e.w32(t + 8, 0);
    e.w32(::game::exe::var::data::data_E187BC, 0);
    e.w32(s, ::game::exe::vtable::NoTable);
}

// 0x926FA0 PendingEntityList_Copy (thiscall list, const list* src), ret 4, EAX = list: sentinel 0x924A50, size 0,
// insert range 0x9269B0(list; list, sentinel->next, src, src->head->next, src, src->head) (ebp frame: callee pop
// irrelevant).
template <class E>
u32 pending_list_copy_926fa0(E& e, u32 s, u32 src) {
    const u32 h = call_i(e, ::game::exe::fn::other::STL_list_BuySentinelNode_00924a50, s, {});
    e.w32(s + 4, h);
    e.w32(s + 8, 0);
    const u32 sh = e.r32(src + 4);
    const u32 a[7] = {s, e.r32(h), src, e.r32(sh), src, sh, src};
    e.call(::game::exe::fn::other::STL_list_InsertRange_009269b0, s, a, 7, RET_VOID);
    return s;
}

// ================================================================== messages / net tables
// 0x786C40 PacketStatRecord_Reset (ECX record), ret 0, EAX = record: 4 dwords 0, word +0Ch = 270Fh.
template <class E>
u32 packet_stat_reset_786c40(E& e, u32 s) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    e.w32(s + 0x0C, 0);
    e.w16(s + 0x0C, 0x270F);
    return s;
}

// 0x872180 ForceEvent_IsRequestComplete (thiscall), ret 0: 0xA957D0(this+1Ch) then handle == 0.
template <class E>
u32 force_event_complete_872180(E& e, u32 s) {
    call_v(e, ::game::exe::fn::camera::BSP_GamepadForce_ValidateHandle, s + 0x1C, {});
    return e.r32(s + 0x1C) == 0 ? 1u : 0u;
}

// 0x7EF710 LeaderPromotionMessage_Read (thiscall msg, stream), ret 4, EAX of 0x428D30: header 0x75B4C0, then signed
// dword (3 bits) into +1Ch from the bit cursor stream+4.
template <class E>
u32 leader_promotion_read_7ef710(E& e, u32 s, u32 st) {
    call_v(e, ::game::exe::fn::message::readHeader, s, {st});
    return call_i(e, ::game::exe::fn::reader::word, st + 4, {s + 0x1C, 3u});
}

// 0x761310 BreakupMessage_Construct (ECX msg), ret 0, EAX = msg. Base fields then vt D033C4, type 1; +14h = local
// player id table Game+18CCh[Game+18ECh] when 0..7.
template <class E>
u32 breakup_message_construct_761310(E& e, u32 s) {
    e.w32(s + 4, 3);
    e.w32(s + 8, 0);
    e.w32(s + 0x0C, 0);
    e.w32(s, ::game::exe::var::rdata::rdata_D02C68);
    e.w8(s + 0x10, 0x98);
    const u32 g = e.r32(kGame);
    const i32 i = (i32)e.r32(g + 0x18EC);
    e.w32(s + 0x14, (i >= 0 && i <= 7) ? e.r32(g + (u32)i * 4u + 0x18CC) : 0u);
    e.w16(s + 0x18, 0);
    e.w8(s + 0x1A, 0);
    e.w8(s + 0x1C, 0);
    e.w32(s + 4, 1);
    e.w32(s, ::game::exe::var::rdata::rdata_D033C4);
    return s;
}

// 0x71C830 GameUnitSetCommandMessage_Construct (thiscall msg, unit, const cmd*, u8 flag), ret 0Ch, EAX = msg.
template <class E>
u32 unit_set_command_msg_71c830(E& e, u32 s, u32 unit, u32 cmd, u32 flag) {
    call_v(e, ::game::exe::fn::message::construct, s, {0x5Cu});
    e.w8(s + 0x20, (u8)flag);
    e.w32(s + 4, 1);
    e.w32(s, ::game::exe::var::rdata::rdata_CFD9EC);
    e.w16(s + 0x18, 0);
    e.w8(s + 0x1A, 0);
    e.w8(s + 0x1C, 0);
    e.w16(s + 0x24, e.r16(cmd));
    e.w16(s + 0x26, e.r16(cmd + 2));
    e.w32(s + 0x28, e.r32(cmd + 4));
    e.w32(s + 0x2C, x87copy(e.r32(cmd + 8)));
    e.w32(s + 0x30, x87copy(e.r32(cmd + 0x0C)));
    e.w32(s + 0x34, x87copy(e.r32(cmd + 0x10)));
    e.w32(s + 0x38, x87copy(e.r32(cmd + 0x14)));
    e.w8(s + 0x21, unit ? e.r8(unit + 4) : (u8)0xFF);
    return s;
}

// 0x7814E0 NetTableKey_SetInteger (thiscall key, int), ret 4: release the string block (+8 data, +4 len; pool
// 0x419CC0 -> 0xBD1510(data, len+1, 1)), type +0 = 0, value +0Ch.
template <class E>
void net_key_set_int_7814e0(E& e, u32 s, u32 v) {
    const u32 len = e.r32(s + 4);
    if (len) {
        const u32 d = e.r32(s + 8);
        if (d) {
            const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
            call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {d, len + 1u, 1u});
        }
        e.w32(s + 8, 0);
        e.w32(s + 4, 0);
    }
    e.w32(s + 0x0C, v);
    e.w32(s, 0);
}

// 0x781F60 NetTableSyncMessage_Construct (thiscall msg, const table* src), ret 4, EAX = msg. Base (0x75B430, E0h),
// vt D03824, Lua table at +1Ch (head 0x6EDEA0 at +20h, self-linked, +31h = 1, size +24h = 0), copy from src when it is
// not the own table (0x6EE960 clear, 0x781890 copy).
template <class E>
u32 net_table_sync_construct_781f60(E& e, u32 s, u32 src) {
    call_v(e, ::game::exe::fn::message::construct, s, {0xE0u});
    e.w16(s + 0x18, 0);
    e.w8(s + 0x1A, 0);
    e.w32(s + 4, 0);
    const u32 t = s + 0x1C;
    e.w32(s, ::game::exe::var::rdata::rdata_D03824);
    const u32 h = call_i(e, ::game::exe::fn::script::BSP_MissionLuaVariant_AllocateLinkRecord, t, {});
    e.w32(t + 4, h);
    e.w8(h + 0x31, 1);
    { const u32 x = e.r32(t + 4); e.w32(x + 4, x); }
    { const u32 x = e.r32(t + 4); e.w32(x, x); }
    { const u32 x = e.r32(t + 4); e.w32(x + 8, x); }
    e.w32(t + 8, 0);
    e.w32(s + 0x28, 0);
    e.w32(s + 0x2C, 0);
    e.w32(s + 4, 1);
    if (t != src) {
        const u32 hh = e.r32(t + 4);
        const u32 mk = e.local_mark();
        const u32 it = e.local(4);
        call_v(e, ::game::exe::fn::other::fn_6EE960, t, {it, t, e.r32(hh), t, hh});
        e.local_release(mk);
        call_v(e, ::game::exe::fn::other::fn_781890, t, {src});
    }
    return s;
}

// ================================================================== luot 2b: Node tree, observer search, tick, vectors
constexpr u32 kIatIncrement = ::game::exe::var::imports::interlockedIncrement;   // InterlockedIncrement (stdcall, 1 arg)

// 0xB6D890 Node_PropagateRootRegistration (thiscall node, scene), ret 4. Re-roots the node (+A4h scene, +30h parent):
// a root node moves between scene root lists (0xB72220 unlink, 0xB721F0 prepend); with no scene ref +170h the node
// gets vt[50h](lighting owner, 0) (0xB72110 of its scene for a root, parent+170h otherwise). Children (+34h, +3Ch)
// recurse in C++ (the exe recurses into itself).
template <class E>
void node_propagate_root_b6d890(E& e, u32 s, u32 scene) {
    const u32 c = e.r32(s + 0xA4);
    if (c == scene && e.r32(s + 0x30)) return;
    if (c && !e.r32(s + 0x30)) call_v(e, ::game::exe::fn::other::BSP_NodeRootList_Unlink, c, {s});
    e.w32(s + 0xA4, scene);
    if (scene) {
        const u32 p = e.r32(s + 0x30);
        if (!p) {
            call_v(e, ::game::exe::fn::other::BSP_NodeRootList_Prepend, scene, {s});
            if (!e.r32(s + 0x170)) {
                const u32 sc = e.r32(s + 0xA4);
                const u32 f = vfn(e, s, 0x50);
                const u32 L = call_i(e, ::game::exe::fn::render::BSP_Scene_GetLightingOwner, sc, {});
                call_v(e, f, s, {L, 0u});
            }
        } else if (!e.r32(s + 0x170)) {
            call_v(e, vfn(e, s, 0x50), s, {e.r32(p + 0x170), 0u});
        }
    }
    for (u32 k = e.r32(s + 0x34); k; k = e.r32(k + 0x3C)) node_propagate_root_b6d890(e, k, scene);
}

// 0xB6E680 Node_SetParent (thiscall node, parent), ret 4. Detach (0xB6D940 parent unlink, attachment +A0h unregister
// 0xB8F4C0) or leave the scene root list (0xB6D890(0)); attach: parent->vt[0Ch](0xB8E600 type) picks the attachment
// group (parent itself or parent+A0h), 0xB6E010 prepend child, group -> vt[1Ch](group); no parent / no group ->
// 0xB6D850 unregister attachments (no parent also clears +30h/+A4h/+A0h and re-roots to the old scene). Then world
// transform flags +5Ch (bit 2 -> clear bits 1|3, +138h &= ~30h, descendants 0xB6DA30) and vt[40h]().
template <class E>
void node_set_parent_b6e680(E& e, u32 s, u32 par) {
    const u32 c = e.r32(s + 0x30);
    if (c == par) return;
    if (c) {
        call_v(e, ::game::exe::fn::scene::unlinkChild, c, {s});
        const u32 a = e.r32(s + 0xA0);
        if (a) {
            call_v(e, ::game::exe::fn::scene::leaveGroup, a, {s});
            e.w32(s + 0xA0, 0);
        }
    } else {
        call_v(e, ::game::exe::fn::ship::initModel, s, {0u});
    }
    bool unreg = true;
    if (par) {
        const u32 vt = e.r32(par);
        const u32 t = call_i(e, ::game::exe::fn::scene::typeGroup, 0, {});
        const u32 r = call_i(e, e.r32(vt + 0x0C), par, {t});
        const u32 g = (r & 0xFFu) ? par : e.r32(par + 0xA0);
        call_v(e, ::game::exe::fn::node::addChild, par, {s});
        if (g) {
            call_v(e, vfn(e, s, 0x1C), s, {g});
            unreg = false;
        }
    } else {
        const u32 old = e.r32(s + 0xA4);
        e.w32(s + 0x30, 0);
        e.w32(s + 0xA4, 0);
        e.w32(s + 0xA0, 0);
        call_v(e, ::game::exe::fn::ship::initModel, s, {old});
    }
    if (unreg) call_v(e, ::game::exe::fn::scene::leaveGroups, s, {});
    const u32 f = e.r32(s + 0x5C);
    if (f & 2u) {
        e.w32(s + 0x138, e.r32(s + 0x138) & 0xFFFFFFCFu);
        e.w32(s + 0x5C, f & 0xFFFFFFF5u);
        if (e.r32(s + 0x34)) call_v(e, ::game::exe::fn::scene::forgetWorldPlace, s, {});
    }
    call_v(e, vfn(e, s, 0x40), s, {});
}

// 0x6949D0 Observer_FindPair (ECX observed, EDX observer), ret 0, EAX = pair or 0. Under the owner lock, scan the
// shorter edge array (+4 data, +8 count): observed's pairs for +8 == observer, else observer's pairs for +4 == observed.
template <class E>
u32 observer_find_pair_6949d0(E& e, u32 a, u32 b) {
    const u32 L = e.r32(call_i(e, ::game::exe::fn::shared::lockOfLinks, 0, {}) + 4);
    obs_lock(e, L);
    u32 r = 0;
    if (e.r32(a + 8) < e.r32(b + 8)) {
        const u32 d = e.r32(a + 4);
        const u32 end = d + e.r32(a + 8) * 4u;
        for (u32 q = d; q != end; q += 4) {
            const u32 c = e.r32(q);
            if (e.r32(c + 8) == b) { r = c; break; }
        }
    } else {
        const u32 d = e.r32(b + 4);
        const u32 end = d + e.r32(b + 8) * 4u;
        for (u32 q = d; q != end; q += 4) {
            const u32 c = e.r32(q);
            if (e.r32(c + 4) == a) { r = c; break; }
        }
    }
    obs_unlock(e, L);
    return r;
}

// 0x8759B0 TickElement_RunSubNodes (thiscall element, float dt), ret 4. Sub nodes (first +1Ch, last +20h, count +24h;
// node +8 prev, +0Ch next, +10h remove flag, +11h active flag): active -> vt[0Ch](dt); flagged -> unlink under the
// pending-registry lock (0x875280 ->+4; a lone unlinked node with count > 1 is left), +4 = 0, vt[0](1); stop when the
// count reaches 0. Next is read before the calls.
template <class E>
void tick_element_run_subnodes_8759b0(E& e, u32 s, u32 dt) {
    u32 n = e.r32(s + 0x1C);
    while (n) {
        const u32 nx = e.r32(n + 0x0C);
        if (e.r8(n + 0x11)) call_v(e, vfn(e, n, 0x0C), n, {x87copy(dt)});
        if (e.r8(n + 0x10)) {
            const u32 L = e.r32(call_i(e, ::game::exe::fn::shared::lockOfTree, 0, {}) + 4);
            obs_lock(e, L);
            const u32 p = e.r32(n + 8);
            if (!(p == 0 && e.r32(n + 0x0C) == 0 && (i32)e.r32(s + 0x24) > 1)) {
                if (p) e.w32(p + 0x0C, e.r32(n + 0x0C));
                else e.w32(s + 0x1C, e.r32(n + 0x0C));
                const u32 q = e.r32(n + 0x0C);
                if (q) e.w32(q + 8, e.r32(n + 8));
                else e.w32(s + 0x20, e.r32(n + 8));
                e.w32(n + 0x0C, 0);
                e.w32(n + 8, 0);
                e.w32(s + 0x24, e.r32(s + 0x24) - 1u);
            }
            e.w32(n + 4, 0);
            obs_unlock(e, L);
            call_v(e, vfn(e, n, 0), n, {1u});
            if (e.r32(s + 0x24) == 0) return;
        }
        n = nx;
    }
}

// 0x7B4400 LandStateObserverVector_Reserve (thiscall vec {data, size, cap}, n), ret 4. n < 1 -> 1; grow when cap < n
// (signed): new(18h*n) (0xBF55BE), copy-construct (0x7B3FC0 + vt CF5C94), destroy the old ones (vt[0](0)), free
// (0xBF6989), data = new, cap = n.
template <class E>
void landstate_vec_reserve_7b4400(E& e, u32 s, u32 n) {
    if ((i32)n < 1) n = 1;
    if ((i32)e.r32(s + 8) >= (i32)n) return;
    const u32 buf = call_i(e, ::game::exe::fn::memory::takeBytes, 0, {n * 0x18u});
    for (i32 i = 0; i < (i32)e.r32(s + 4); ++i) {
        const u32 d = (u32)i * 0x18u + buf;
        if (d) {
            call_v(e, ::game::exe::fn::other::BSP_LandStateObserverElement_Copy, d, {e.r32(s) + (u32)i * 0x18u});
            e.w32(d, ::game::exe::var::rdata::rdata_CF5C94);
        }
    }
    for (i32 j = 0; j < (i32)e.r32(s + 4); ++j) {
        const u32 el = e.r32(s) + (u32)j * 0x18u;
        call_v(e, vfn(e, el, 0), el, {0u});
    }
    call_v(e, ::game::exe::fn::crt::free, 0, {e.r32(s)});
    e.w32(s, buf);
    e.w32(s + 8, n);
}

// 0x4C86A0 GameReferenceSlots_ReserveActualStorage (thiscall vec of intrusive refs {data, size, cap}, n), ret 4.
// Same growth as 0x7B4400 with 4-byte slots: copy = AddRef (InterlockedIncrement +4), old = Release
// (InterlockedDecrement +4, zero -> vt[0]() without stack args) and slot = 0.
template <class E>
void ref_slots_reserve_4c86a0(E& e, u32 s, u32 n) {
    if ((i32)n < 1) n = 1;
    if ((i32)e.r32(s + 8) >= (i32)n) return;
    const u32 buf = call_i(e, ::game::exe::fn::memory::takeBytes, 0, {n * 4u});
    if ((i32)e.r32(s + 4) > 0) {
        u32 d = buf;
        for (i32 i = 0; i < (i32)e.r32(s + 4); ++i, d += 4) {
            if (!d) continue;
            const u32 src = e.r32(s) + (u32)i * 4u;
            e.w32(d, 0);
            const u32 r = e.r32(src);
            if (r) {
                e.w32(d, r);
                call_v(e, e.r32(kIatIncrement), 0, {r + 4});
            }
        }
    }
    for (i32 j = 0; j < (i32)e.r32(s + 4); ++j) {
        const u32 slot = e.r32(s) + (u32)j * 4u;
        const u32 o = e.r32(slot);
        if (!o) continue;
        if (call_i(e, e.r32(kIatDecrement), 0, {o + 4}) == 0) call_v(e, vfn(e, o, 0), o, {});
        e.w32(slot, 0);
    }
    call_v(e, ::game::exe::fn::crt::free, 0, {e.r32(s)});
    e.w32(s, buf);
    e.w32(s + 8, n);
}

// 0x98B370 SpatialIndex_SweepSegments (thiscall index, shape, a1, a2), ret 0Ch, AL. Segment list of the shape (start
// vec3 +0, end vec3 +0Ch, stride 18h, count +C0h): 0 -> false; 1 -> 0x98ADD0(&start copy, &end copy, a1, a2, 0)
// (copies are movss: bit exact); more -> segments 1..count-1 until one hits (the first segment is not swept).
template <class E>
u32 spatial_sweep_segments_98b370(E& e, u32 s, u32 sh, u32 a1, u32 a2) {
    const u32 n = e.r32(sh + 0xC0);
    if (!n) return sh & 0xFFFFFF00u;
    if (n == 1) {
        const u32 mk = e.local_mark();
        const u32 A = e.local(12), B = e.local(12);
        for (u32 i = 0; i < 3; ++i) {
            e.w32(A + 4 * i, e.r32(sh + 4 * i));
            e.w32(B + 4 * i, e.r32(sh + 0x0C + 4 * i));
        }
        const u32 r = call_i(e, ::game::exe::fn::hit::lineThroughTree, s, {A, B, a1, a2, 0u});
        e.local_release(mk);
        return r;
    }
    const u32 end = sh + n * 0x18u;
    for (u32 p = sh + 0x18; p != end; p += 0x18)
        if (call_i(e, ::game::exe::fn::hit::lineThroughTree, s, {p, p + 0x0C, a1, a2, 0u}) & 0xFFu) return 1;
    return 0;
}

// local NativeString {size, data} released through the sized pool (0x419CC0 -> 0xBD1510(data, size+1, 1))
template <class E>
inline void native_string_release(E& e, u32 str) {
    const u32 d = e.r32(str + 4);
    if (!d) return;
    const u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
    call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {d, e.r32(str) + 1u, 1u});
}

// 0x4D0FC0 Game_NotifyPlayerLeft (thiscall game, player record), ret 4. Warning channel (+21E0h): 0x985920(record
// +20h, "..." CE78B4); name +58h inserted into the left-players set E18A60 (0x4D0640); record reset (flags, id FFFDh,
// +110h = -1) and slot Game+18F0h[record+1Ch] = 0.
template <class E>
void game_notify_player_left_4d0fc0(E& e, u32 s, u32 rec) {
    const u32 mk = e.local_mark();
    const u32 str = e.local(8);
    const u32 res = e.local(8);
    if (e.r32(s + 0x21E0)) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::leave});
        call_v(e, ::game::exe::fn::other::BSP_WarningManager_DispatchPlayerChannel, e.r32(s + 0x21E0), {e.r32(rec + 0x20), str});
        native_string_release(e, str);
    }
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, str, {rec + 0x58});
    call_v(e, ::game::exe::fn::stl::nativeStringSetCIInsert, ::game::exe::var::data::data_E18A60, {res, str});
    native_string_release(e, str);
    e.local_release(mk);
    const u32 idx = e.r32(rec + 0x1C);
    e.w8(rec + 8, 0);
    e.w8(rec + 0x0C, 0);
    e.w8(rec + 0x18, 0);
    e.w8(rec + 0x1B, 0);
    e.w32(rec + 0x50, 0);
    e.w8(rec + 0x0D, 1);
    e.w16(rec + 0x10, 0xFFFD);
    e.w32(s + idx * 4u + 0x18F0, 0);
    e.w32(rec + 0x110, 0xFFFFFFFFu);
}

// 0x4D94F0 Game_SetHintPause (thiscall game, bool), ret 4. Changes +620h when different and no lock +624h: builds a
// vector<int> of the GUI screens {28h, 55h, 57h, 5Dh, 34h} (0x442190 push_back), 0x4D6480 ParkWidgets(&vec, arg),
// frees the vector buffer.
template <class E>
void game_set_hint_pause_4d94f0(E& e, u32 s, u32 on) {
    if (e.r8(s + 0x620) == (u8)on) return;
    if (e.r32(s + 0x624)) return;
    e.w8(s + 0x620, (u8)on);
    const u32 mk = e.local_mark();
    const u32 vec = e.local(16);   // MSVC 2005 vector: +0 allocator (not initialised), +4 begin, +8 end, +0Ch cap
    const u32 tmp = e.local(4);
    e.w32(vec + 4, 0);
    e.w32(vec + 8, 0);
    e.w32(vec + 0x0C, 0);
    static const u32 ids[5] = {0x28, 0x55, 0x57, 0x5D, 0x34};
    for (u32 id : ids) {
        e.w32(tmp, id);
        call_v(e, ::game::exe::fn::other::fn_442190, vec, {tmp});
    }
    call_v(e, ::game::exe::fn::mission::hidePanels, s, {vec, on});
    const u32 b = e.r32(vec + 4);
    if (b) call_v(e, kFree, 0, {b});
    e.local_release(mk);
}

// 0x4CA2F0 Game_ProcessWindowCloseRequest (thiscall game), ret 0. Consumes the close flag ([109CF04]+180h); ignored
// while [F8ABE8]+3E8h; in states 1/2/4 sets [E1AE75] = 1; otherwise raises the quit prompt (0x531B00(6, &title, 1,
// 0x4BBC50, 1, &text, 0.0f, 0, NativeString by value "CE3A0C", 1) on the 0x425D10 screen) and focuses it (0x530C20).
template <class E>
void game_window_close_4ca2f0(E& e, u32 s) {
    const u32 w = e.r32(::game::exe::var::application);
    const u8 f = e.r8(w + 0x180);
    e.w8(w + 0x180, 0);
    if (!f) return;
    if (e.r8(e.r32(::game::exe::var::users) + 0x3E8)) return;
    const u32 st = e.r32(s + 0x5D4);
    if (st == 1 || st == 2 || st == 4) {
        e.w8(::game::exe::var::menu::quitAnswerValue, 1);
        return;
    }
    const u32 mk = e.local_mark();
    const u32 s1 = e.local(8), s2 = e.local(8), tmp = e.local(8);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, s1, {::game::exe::var::strings::empty});
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, s2, {::game::exe::var::text::FE_pc_main_quit_confirm});
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, tmp, {::game::exe::var::strings::empty});
    const u32 ui = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
    call_v(e, ::game::exe::fn::menuPromptScreen::raise, ui, {6u, s2, 1u, ::game::exe::fn::mission::Game_OnQuitConfirmation, 1u, s1, 0u, 0u, e.r32(tmp), e.r32(tmp + 4), 1u});
    native_string_release(e, s2);
    native_string_release(e, s1);
    e.local_release(mk);
    const u32 ui2 = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
    call_v(e, ::game::exe::fn::frontEndPrompt::focusLastNavigation, ui2, {});
}


// ================================================================== GameGrid
// 0x709CF0 GameGrid_CalculateNormals (thiscall grid), ret 0. Grid W = +3Ch columns, H = +40h rows, positions +8 and
// normals +1Ch (vec3 arrays, row major). Interior cell (y, x): a = p[y-1][x] - p[y+1][x], b = p[y][x-1] - p[y][x+1]
// (float), n = (bz*ay - by*az, az*bx - bz*ax, ax*by - bx*ay) with x87 rounding of each product and difference, then
// 0x42B260 NormalizeVectorWithFloor (ECX = normal). Border normals copy their inner neighbour (columns 0 / W-1 first,
// then rows 0 / H-1). Loop bounds are re-read from the grid like the exe (signed).
template <class E>
void grid_calc_normals_709cf0(E& e, u32 s) {
    for (i32 y = 1; y < (i32)e.r32(s + 0x40) - 1; ++y) {
        for (i32 x = 1; x < (i32)e.r32(s + 0x3C) - 1; ++x) {
            const u32 W = e.r32(s + 0x3C);
            const u32 P = e.r32(s + 8);
            const u32 dn = P + (((u32)(y + 1) * W + (u32)x) * 12u);
            const u32 up = P + (((u32)(y - 1) * W + (u32)x) * 12u);
            const u32 c = ((u32)y * W + (u32)x) * 12u;
            const float ax = e.rf(up) - e.rf(dn), ay = e.rf(up + 4) - e.rf(dn + 4), az = e.rf(up + 8) - e.rf(dn + 8);
            const u32 l = P + c - 12, r = P + c + 12;
            const float bx = e.rf(l) - e.rf(r), by = e.rf(l + 4) - e.rf(r + 4), bz = e.rf(l + 8) - e.rf(r + 8);
            const u32 n = e.r32(s + 0x1C) + c;
            e.wf(n, (float)rnd(rnd((double)bz * ay) - rnd((double)by * az)));
            e.wf(n + 4, (float)rnd(rnd((double)az * bx) - rnd((double)bz * ax)));
            e.wf(n + 8, (float)rnd(rnd((double)ax * by) - rnd((double)bx * ay)));
            const u32 nn = e.r32(s + 0x1C) + ((e.r32(s + 0x3C) * (u32)y + (u32)x) * 12u);
            call_v(e, ::game::exe::fn::math::normalize, nn, {});
        }
    }
    for (i32 y = 0; y < (i32)e.r32(s + 0x40); ++y) {
        const u32 W = e.r32(s + 0x3C);
        const u32 row = e.r32(s + 0x1C) + W * (u32)y * 12u;
        e.w32(row, x87copy(e.r32(row + 0x0C)));
        e.w32(row + 4, x87copy(e.r32(row + 0x10)));
        e.w32(row + 8, x87copy(e.r32(row + 0x14)));
        const u32 end = e.r32(s + 0x1C) + e.r32(s + 0x3C) * (u32)(y + 1) * 12u;
        e.w32(end - 0x0C, x87copy(e.r32(end - 0x18)));
        e.w32(end - 8, x87copy(e.r32(end - 0x14)));
        e.w32(end - 4, x87copy(e.r32(end - 0x10)));
    }
    for (i32 x = 0; x < (i32)e.r32(s + 0x3C); ++x) {
        const u32 N = e.r32(s + 0x1C);
        const u32 src = N + (e.r32(s + 0x3C) + (u32)x) * 12u;
        const u32 dst = N + (u32)x * 12u;
        e.w32(dst, x87copy(e.r32(src)));
        e.w32(dst + 4, x87copy(e.r32(src + 4)));
        e.w32(dst + 8, x87copy(e.r32(src + 8)));
        const u32 H = e.r32(s + 0x40), W = e.r32(s + 0x3C);
        const u32 N2 = e.r32(s + 0x1C);
        const u32 a = N2 + ((H - 2u) * W + (u32)x) * 12u;
        const u32 b = e.r32(s + 0x1C) + ((H - 1u) * W + (u32)x) * 12u;
        e.w32(b, x87copy(e.r32(a)));
        e.w32(b + 4, x87copy(e.r32(a + 4)));
        e.w32(b + 8, x87copy(e.r32(a + 8)));
    }
}

// ================================================================== spatial queries
// AABB reject used by the segment query: node box min +13Ch, max +148h against the query MIN / MAX (float compares,
// NaN never rejects).
template <class E>
inline bool box_rejects(E& e, u32 n, u32 MIN, u32 MAX) {
    return e.rf(n + 0x13C) > e.rf(MAX) || e.rf(MIN) > e.rf(n + 0x148) || e.rf(n + 0x144) > e.rf(MAX + 8) ||
           e.rf(MIN + 8) > e.rf(n + 0x150) || e.rf(n + 0x140) > e.rf(MAX + 4) || e.rf(MIN + 4) > e.rf(n + 0x14C);
}
template <class E>
inline void copy3(E& e, u32 d, u32 s) {   // movss copies: bit exact
    e.w32(d, e.r32(s));
    e.w32(d + 4, e.r32(s + 4));
    e.w32(d + 8, e.r32(s + 8));
}

// 0x98AC20 CollisionNode_TraceSegment (thiscall node, start, end*, exclude, HitRecord* hit, bool shapes_only), ret 14h,
// AL. Shapes (+D0h array, count +F8h): vt[0](start, &end_copy, hit) -> end_copy = hit+8, 0x470370 SetEntity(+4Ch).
// Unless shapes_only: children (+FCh array, +100h count) except `exclude` whose box the segment overlaps (0x85CAD0
// ECX min EDX max) recurse (C++) with shapes_only 0.
template <class E>
u32 collision_trace_segment_98ac20(E& e, u32 s, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    const u32 mk = e.local_mark();
    const u32 END = e.local(12);
    copy3(e, END, a1);
    u8 hit = 0;
    const u32 sb = s + 0xD0;
    const u32 se = s + e.r32(s + 0xF8) * 4u + 0xD0;
    for (u32 p = sb; p != se; p += 4) {
        const u32 sh = e.r32(p);
        if (call_i(e, e.r32(e.r32(sh)), sh, {a0, END, a3}) & 0xFFu) {
            const u32 ent = e.r32(s + 0x4C);
            hit = 1;
            copy3(e, END, a3 + 8);
            call_v(e, ::game::exe::fn::other::BSP_HitRecord_SetEntity, a3, {ent});
        }
    }
    const u32 cb = e.r32(s + 0xFC);
    const u32 ce = cb + e.r32(s + 0x100) * 4u;
    if (!a4) {
        for (u32 p = cb; p != ce; p += 4) {
            const u32 c = e.r32(p);
            if (a2 == c) continue;
            const u32 ov[2] = {a0, END};
            if (!(e.call(::game::exe::fn::other::BSP_Geometry_SegmentOverlapsAabb, c + 0x13C, ov, 2, RET_EAX, c + 0x148).eax & 0xFFu)) continue;
            if (!(collision_trace_segment_98ac20(e, c, a0, END, a2, a3, 0) & 0xFFu)) continue;
            copy3(e, END, a3 + 8);
            hit = 1;
        }
    }
    e.local_release(mk);
    return hit;
}

// 0x98ADD0 SpatialIndex_QuerySegment (thiscall index, start, end*, exclude, HitRecord* hit, int mask), ret 14h, AL.
// Box MIN/MAX of the segment (0x722B20 ECX start EDX end), cells 0x98AD60 clamped to the 150x150 grid (x0, z0 >= 0;
// x1, z1 <= 95h), every node of every cell list (+84h + 4*(150x + z), node +4 next, +8 collision node) then the large
// object list (+8 array, +80h count) is tested: mask > 0 needs node+4Ch ->vt[5Ch](mask), not `exclude`, box overlap,
// 0x85CAD0, 0x98AC20(start, &end_copy, exclude, hit, mask) -> end_copy = hit+8 (the segment shrinks).
extern "C" unsigned x64_more_large_bodies(unsigned grid, unsigned k);     // own/generated_scene/xscene98a500e_01.cpp: number k behind the 30 places of the grid, 0 = no more
template <class E>
u32 spatial_query_segment_98add0(E& e, u32 s, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    const u32 mk = e.local_mark();
    const u32 END = e.local(12), MIN = e.local(12), MAX = e.local(12), CMIN = e.local(8), CMAX = e.local(8);
    copy3(e, END, a1);
    {
        const u32 mm[2] = {MIN, MAX};
        e.call(::game::exe::fn::other::BSP_Vector3f_MinMax, a0, mm, 2, RET_VOID, a1);
    }
    e.call(::game::exe::fn::other::BSP_SpatialIndex_CellOfPoint, CMIN, nullptr, 0, RET_VOID, MIN);
    e.call(::game::exe::fn::other::BSP_SpatialIndex_CellOfPoint, CMAX, nullptr, 0, RET_VOID, MAX);
    i32 x0 = (i32)e.r32(CMIN);
    if (x0 < 0) x0 = 0;
    if ((i32)e.r32(CMIN + 4) < 0) e.w32(CMIN + 4, 0);
    i32 x1 = (i32)e.r32(CMAX);
    if (x1 > 0x95) x1 = 0x95;
    if ((i32)e.r32(CMAX + 4) > 0x95) e.w32(CMAX + 4, 0x95);
    u8 hit = 0;
    auto visit = [&](u32 n) {
        if ((i32)a4 > 0 && e.r32(n + 0x4C)) {
            const u32 o = e.r32(n + 0x4C);
            if (!(call_i(e, vfn(e, o, 0x5C), o, {a4}) & 0xFFu)) return;
        }
        if (a2 == n) return;
        if (box_rejects(e, n, MIN, MAX)) return;
        const u32 ov[2] = {a0, END};
        if (!(e.call(::game::exe::fn::other::BSP_Geometry_SegmentOverlapsAabb, n + 0x13C, ov, 2, RET_EAX, n + 0x148).eax & 0xFFu)) return;
        if (!(call_i(e, ::game::exe::fn::hit::traceInTree, n, {a0, END, a2, a3, a4}) & 0xFFu)) return;
        copy3(e, END, a3 + 8);
        hit = 1;
    };
    if (x0 <= x1) {
        u32 rowp = s + ((u32)x0 * 0x96u + e.r32(CMIN + 4)) * 4u + 0x84u;
        for (u32 cx = (u32)(x1 - x0) + 1u; cx; --cx, rowp += 0x258) {
            const i32 z0 = (i32)e.r32(CMIN + 4), z1 = (i32)e.r32(CMAX + 4);
            if (z0 > z1) continue;
            u32 cell = rowp;
            for (u32 cz = (u32)(z1 - z0) + 1u; cz; --cz, cell += 4)
                for (u32 it = e.r32(cell); it; it = e.r32(it + 4)) visit(e.r32(it + 8));
        }
    }
    for (i32 k = 0; k < (i32)e.r32(s + 0x80); ++k) visit(e.r32(s + 8 + (u32)k * 4u));
    for (u32 k = 0, n; (n = x64_more_large_bodies(s, k)) != 0; ++k) visit(n);   // memreview: the bodies that found no place among the 30
    e.local_release(mk);
    return hit;
}

// 0x98C510 CollisionNode_OverlapSphere (thiscall index, center, float radius, exclude, node, HitVector* out), ret 14h,
// AL. node == exclude -> 0. Local HitRecord (0x470470 reset, 0x470370 entity = node+4Ch, 0x4704B0 destroy):
// node->vt[0Ch](center, radius, exclude, &rec) -> 0x98C460 append to out; children (+FCh, count +100h read once)
// recurse (C++) and OR their result.
template <class E>
u32 collision_overlap_sphere_98c510(E& e, u32 s, u32 a0, u32 rad, u32 ex, u32 node, u32 out) {
    if (node == ex) return 0;
    const u32 mk = e.local_mark();
    const u32 rec = e.local(0x60);
    call_v(e, ::game::exe::fn::hit::reset, rec, {});
    call_v(e, ::game::exe::fn::other::BSP_HitRecord_SetEntity, rec, {e.r32(node + 0x4C)});
    u8 hit = 0;
    const u32 r = x87copy(rad);
    if (call_i(e, vfn(e, node, 0x0C), node, {a0, r, ex, rec}) & 0xFFu) {
        call_v(e, ::game::exe::fn::other::BSP_HitRecordVector_Append, out, {rec});
        hit = 1;
    }
    const i32 n = (i32)e.r32(node + 0x100);
    for (i32 i = 0; i < n; ++i) {
        const u32 c = e.r32(e.r32(node + 0xFC) + (u32)i * 4u);
        hit |= (u8)collision_overlap_sphere_98c510(e, s, a0, x87copy(rad), ex, c, out);
    }
    call_v(e, ::game::exe::fn::hit::letGo, rec, {});
    e.local_release(mk);
    return hit;
}

// 0x98B7D0 SpatialNode_UnionShapeBounds (thiscall node), ret 0. Union of the shape boxes (+D0h array, count +F8h; shape
// min +4, max +10h) into a local box, then 0x98A920 SetLocalBounds(&min, &max). The min.x replacement goes through
// FLD/FSTP (sNaN -> qNaN), the other components are movss copies.
template <class E>
void spatial_union_shape_bounds_98b7d0(E& e, u32 s) {
    const u32 cnt = e.r32(s + 0xF8);
    if (!cnt) return;
    const u32 mk = e.local_mark();
    const u32 MIN = e.local(12), MAX = e.local(12);
    const u32 s0 = e.r32(s + 0xD0);
    copy3(e, MIN, s0 + 4);
    copy3(e, MAX, s0 + 0x10);
    const u32 end = s + cnt * 4u + 0xD0;
    for (u32 p = s + 0xD4; p != end; p += 4) {
        const u32 sh = e.r32(p);
        const u32 vx = x87copy(e.r32(sh + 4));
        if (e.rf(MIN) > fbits(vx)) e.w32(MIN, vx);
        if (e.rf(MIN + 4) > e.rf(sh + 8)) e.w32(MIN + 4, e.r32(sh + 8));
        if (e.rf(MIN + 8) > e.rf(sh + 0x0C)) e.w32(MIN + 8, e.r32(sh + 0x0C));
        if (e.rf(sh + 0x10) > e.rf(MAX)) e.w32(MAX, e.r32(sh + 0x10));
        if (e.rf(sh + 0x14) > e.rf(MAX + 4)) e.w32(MAX + 4, e.r32(sh + 0x14));
        if (e.rf(sh + 0x18) > e.rf(MAX + 8)) e.w32(MAX + 8, e.r32(sh + 0x18));
    }
    call_v(e, ::game::exe::fn::physics::setLocalBox, s, {MIN, MAX});
    e.local_release(mk);
}

// 0x98C630 SpatialIndex_QuerySphere (thiscall index, const vec3* c, float r, exclude, HitVector* out), ret 10h, AL.
// Box c -/+ r (float ops), cells clamped like 0x98ADD0; every collision node of the visited cells is tested once per
// world stamp (node+4 = Game+648h) with 0x98C510(c, r, exclude, node, out); results OR'ed. (The second CellOfPoint
// writes over the box min: not used afterwards.)
template <class E>
u32 spatial_query_sphere_98c630(E& e, u32 s, u32 c, u32 rb, u32 ex, u32 out) {
    const u32 mk = e.local_mark();
    const u32 MIN = e.local(12), MAX = e.local(12), CMIN = e.local(8);
    const float x = fbits(x87copy(e.r32(c))), r = fbits(rb);
    const u32 stamp = e.r32(e.r32(kGame) + 0x648);
    e.wf(MIN, x - r);
    const float y = fbits(x87copy(e.r32(c + 4)));
    e.wf(MIN + 4, y - r);
    const float z = fbits(x87copy(e.r32(c + 8)));
    e.wf(MIN + 8, z - r);
    e.wf(MAX, x + r);
    e.wf(MAX + 4, y + r);
    e.wf(MAX + 8, z + r);
    e.call(::game::exe::fn::other::BSP_SpatialIndex_CellOfPoint, CMIN, nullptr, 0, RET_VOID, MIN);
    const u32 CMAX = MIN;
    e.call(::game::exe::fn::other::BSP_SpatialIndex_CellOfPoint, CMAX, nullptr, 0, RET_VOID, MAX);
    i32 x0 = (i32)e.r32(CMIN);
    if (x0 < 0) x0 = 0;
    if ((i32)e.r32(CMIN + 4) < 0) e.w32(CMIN + 4, 0);
    i32 x1 = (i32)e.r32(CMAX);
    if (x1 > 0x95) x1 = 0x95;
    if ((i32)e.r32(CMAX + 4) > 0x95) e.w32(CMAX + 4, 0x95);
    u8 hit = 0;
    if (x0 <= x1) {
        u32 rowp = s + ((u32)x0 * 0x96u + e.r32(CMIN + 4)) * 4u + 0x84u;
        for (u32 cx = (u32)(x1 - x0) + 1u; cx; --cx, rowp += 0x258) {
            const i32 z0 = (i32)e.r32(CMIN + 4), z1 = (i32)e.r32(CMAX + 4);
            if (z0 > z1) continue;
            u32 cell = rowp;
            for (u32 cz = (u32)(z1 - z0) + 1u; cz; --cz, cell += 4) {
                for (u32 it = e.r32(cell); it; it = e.r32(it + 4)) {
                    const u32 o = e.r32(it + 8);
                    if (e.r32(o + 4) == stamp) continue;
                    e.w32(o + 4, stamp);
                    hit |= (u8)call_i(e, ::game::exe::fn::other::BSP_CollisionNode_OverlapSphere, s, {c, x87copy(rb), ex, e.r32(it + 8), out});
                }
            }
        }
    }
    e.local_release(mk);
    return hit;
}

// std::list<T*> {+0 alloc, +4 head, +8 size}: unlink all and free the nodes (head kept), like the inlined clear().
template <class E>
inline void list_clear_nodes(E& e, u32 headp, u32 sizep) {
    const u32 h = e.r32(headp);
    u32 n = e.r32(h);
    e.w32(h, h);
    const u32 h2 = e.r32(headp);
    e.w32(h2 + 4, h2);
    e.w32(sizep, 0);
    while (n != e.r32(headp)) {
        const u32 nx = e.r32(n);
        call_v(e, kFree, 0, {n});
        n = nx;
    }
}

// 0x9273A0 EntityEventQueues_FlushPending (no args), ret 0. While the activation list (F899A8: head F899AC, size
// F899B0) or the removal list (F899B4: head F899B8, size F899BC) is not empty: copy both (0x926FA0), clear the globals,
// activation copy -> entity->vt[74h](); removal copy -> controlled entity ([E188DC] == vt[18h]()) publishes
// 0x4BCA80(ECX 0); not yet dead (+5Eh) -> flags +5Dh/+5Eh/+5Fh = 1, +5Ch = 0, observers (the registry has links: 0x925C40)
// notified 0x696330, vt[80h](); then the copies are freed.
template <class E>
void entity_event_flush_9273a0(E& e) {
    while (e.r32(::game::exe::var::data::data_F899B0) || e.r32(::game::exe::var::data::data_F899BC)) {
        const u32 mk = e.local_mark();
        const u32 A = e.local(12), B = e.local(12);
        call_v(e, ::game::exe::fn::other::BSP_PendingEntityList_Copy, A, {::game::exe::var::data::data_F899A8});
        call_v(e, ::game::exe::fn::other::BSP_PendingEntityList_Copy, B, {::game::exe::var::data::data_F899B4});
        {   // clear activation list (size written before the free loop)
            const u32 h = e.r32(::game::exe::var::data::data_F899AC);
            u32 n = e.r32(h);
            e.w32(h, h);
            const u32 h2 = e.r32(::game::exe::var::data::data_F899AC);
            e.w32(h2 + 4, h2);
            e.w32(::game::exe::var::data::data_F899B0, 0);
            while (n != e.r32(::game::exe::var::data::data_F899AC)) { const u32 nx = e.r32(n); call_v(e, kFree, 0, {n}); n = nx; }
        }
        {
            const u32 h = e.r32(::game::exe::var::data::data_F899B8);
            u32 n = e.r32(h);
            e.w32(h, h);
            const u32 h2 = e.r32(::game::exe::var::data::data_F899B8);
            e.w32(h2 + 4, h2);
            e.w32(::game::exe::var::data::data_F899BC, 0);
            while (n != e.r32(::game::exe::var::data::data_F899B8)) { const u32 nx = e.r32(n); call_v(e, kFree, 0, {n}); n = nx; }
        }
        for (u32 n = e.r32(e.r32(A + 4)); n != e.r32(A + 4); n = e.r32(n)) {
            const u32 o = e.r32(n + 8);
            call_v(e, vfn(e, o, 0x74), o, {});
        }
        for (u32 n = e.r32(e.r32(B + 4)); n != e.r32(B + 4); n = e.r32(n)) {
            const u32 o = e.r32(n + 8);
            if (call_i(e, vfn(e, o, 0x18), o, {})) {
                const u32 f = vfn(e, o, 0x18);
                const u32 pl = e.r32(::game::exe::var::shipUnit::controlledUnit);
                if (call_i(e, f, o, {}) == pl) call_v(e, ::game::exe::fn::shipUnit::endControl, 0, {});
            }
            if (e.r8(o + 0x5E)) continue;
            e.w8(o + 0x5D, 1);
            e.w8(o + 0x5E, 1);
            e.w8(o + 0x5F, 1);
            e.w8(o + 0x5C, 0);
            // the exe read the links count of the endpoint (+8) under the lock and told 696330; the links are host objects since
            // H1 B2b (own/shared/observers.cpp) and +8 stays 0, so ask the registry (925C40: the same test and the same telling).
            // B20.31: a removed entity told nobody, a watcher kept its pointer (HUD submarine camera -> call of "targ").
            call_v(e, ::game::exe::fn::other::BSP_ObserverEndpoint_NotifySlot04IfAny, o, {});
            call_v(e, vfn(e, o, 0x80), o, {});
        }
        list_clear_nodes(e, B + 4, B + 8);
        call_v(e, kFree, 0, {e.r32(B + 4)});
        list_clear_nodes(e, A + 4, A + 8);
        call_v(e, kFree, 0, {e.r32(A + 4)});
        e.local_release(mk);
    }
}

// ================================================================== matrix interpolators
template <class E>
inline void copy16(E& e, u32 d, u32 s) {   // 16 movss copies
    for (u32 i = 0; i < 0x40; i += 4) e.w32(d + i, e.r32(s + i));
}

// 0x904600 World_UpdateMatrixInterpolators (thiscall world, float dt unused), ret 4. std::list at world+4B0h (head +4B4h,
// size +4B8h); node +8 object, +0Ch/+10h/+14h translation, +18h/+1Ch/+20h rotation x/y/z, +24h duration, +28h base
// matrix, +68h start time. For every node: t = now([F876A4]) - start; if the object is alive (+5Ch): k = clamp(t /
// duration, 0, 1) (NaN stays), M = RZ(-k*rz) * RY(-k*ry) * RX(-k*rx) * T(k*translation) * base (0xB64780/0xB646E0/
// 0xB64640 build, 0x413920 multiply ECX a (out, b), chained through EAX), object->vt[88h](M), pose caches +C8h/+10Ch
// = 0, children (+48h first, +44h next) 0x42ED50, vt[D8h](). Dead object or t > duration: unlink + free the node.
template <class E>
void world_update_matrix_interp_904600(E& e, u32 s) {
    const u32 head = s + 0x4B0;
    const u32 mk = e.local_mark();
    const u32 T = e.local(0x40), RX = e.local(0x40), RY = e.local(0x40), RZ = e.local(0x40);
    const u32 BX = e.local(0x40), BY = e.local(0x40), BZ = e.local(0x40);
    const u32 S1 = e.local(0x40), S2 = e.local(0x40), S3 = e.local(0x40), S4 = e.local(0x40);
    const u32 AX = e.local(4), AY = e.local(4), AZ = e.local(4);
    u32 n = e.r32(e.r32(head + 4));
    while (n != e.r32(head + 4)) {
        const float now = e.rf(::game::exe::var::gameTime);
        const float t = now - e.rf(n + 0x68);
        const u32 o = e.r32(n + 8);
        if (e.r8(o + 0x5C)) {
            const float fr = t / e.rf(n + 0x24);
            float k;
            if (0.0f > fr) k = 0.0f;
            else if (fr > 1.0f) k = 1.0f;
            else k = fr;
            const u32 ob = e.r32(n + 8);
            for (u32 i = 0; i < 0x40; i += 4) e.w32(T + i, 0);
            e.wf(T, 1.0f);
            e.wf(T + 0x14, 1.0f);
            e.wf(T + 0x28, 1.0f);
            e.wf(T + 0x30, e.rf(n + 0x0C) * k);
            e.wf(T + 0x34, e.rf(n + 0x10) * k);
            e.wf(T + 0x38, e.rf(n + 0x14) * k);
            e.wf(T + 0x3C, 1.0f);
            e.wf(AX, -(k * e.rf(n + 0x18)));
            copy16(e, RX, e.call(::game::exe::fn::ship::moveRamps, BX, nullptr, 0, RET_EAX, AX).eax);
            e.wf(AY, -(e.rf(n + 0x1C) * k));
            copy16(e, RY, e.call(::game::exe::fn::matrix::buildRotationY, BY, nullptr, 0, RET_EAX, AY).eax);
            e.wf(AZ, -(e.rf(n + 0x20) * k));
            copy16(e, RZ, e.call(::game::exe::fn::matrix::buildRotationZ, BZ, nullptr, 0, RET_EAX, AZ).eax);
            const u32 fp = e.r32(ob) + 0x88;
            u32 m = call_i(e, ::game::exe::fn::ship::multiplied, RZ, {S4, RY});
            m = call_i(e, ::game::exe::fn::ship::multiplied, m, {S3, RX});
            m = call_i(e, ::game::exe::fn::ship::multiplied, m, {S2, T});
            m = call_i(e, ::game::exe::fn::ship::multiplied, m, {S1, n + 0x28});
            call_v(e, e.r32(fp), ob, {m});
            const u32 o2 = e.r32(n + 8);
            u32 c = e.r32(o2 + 0x48);
            e.w8(o2 + 0xC8, 0);
            e.w8(o2 + 0x10C, 0);
            for (; c; c = e.r32(c + 0x44)) call_v(e, ::game::exe::fn::entity::forgetWorld, c, {});
            const u32 o3 = e.r32(n + 8);
            call_v(e, vfn(e, o3, 0xD8), o3, {});
        }
        if (e.r8(e.r32(n + 8) + 0x5C) && !(t > e.rf(n + 0x24))) {
            n = e.r32(n);
            continue;
        }
        const u32 dead = n;
        n = e.r32(n);
        e.w32(e.r32(dead + 4), e.r32(dead));
        e.w32(e.r32(dead) + 4, e.r32(dead + 4));
        call_v(e, kFree, 0, {dead});
        e.w32(s + 0x4B8, e.r32(s + 0x4B8) - 1u);
    }
    e.local_release(mk);
}

// ================================================================== interface tick
// front-end screen pump: visible (+5) -> active (+4) ? 0x4F71F0 Update(dt) : 0x4B6E50 Close
template <class E>
inline void screen_update_or_close(E& e, u32 scr, u32 dt) {
    if (!scr || !e.r8(scr + 5)) return;
    if (e.r8(scr + 4)) call_v(e, ::game::exe::fn::other::BSP_FrontEndScreen_Update, scr, {x87copy(dt)});
    else call_v(e, ::game::exe::fn::other::BSP_FrontEndScreen_Close, scr, {});
}
// visible screen: active ? Update(dt) : (vt[1Ch]() when +5, clear +4/+5, 0x4F83B0 CommitVisibility)
template <class E>
inline void screen_update_or_hide(E& e, u32 scr, u32 dt) {
    if (e.r8(scr + 4)) {
        call_v(e, ::game::exe::fn::other::BSP_FrontEndScreen_Update, scr, {x87copy(dt)});
        return;
    }
    if (e.r8(scr + 5)) call_v(e, vfn(e, scr, 0x1C), scr, {});
    e.w8(scr + 4, 0);
    e.w8(scr + 5, 0);
    call_v(e, ::game::exe::fn::screen::commitVisibility, scr, {});
}

// 0x4C40F0 Game_UpdateInterfaceOnly (thiscall game), ret 0. Pause edge: ([E188AE] or the previous [E18B34]) and not
// already handled (+719Eh) -> pump the pause screens of [E198C4] (+C8h, +9Ch, +A4h); else the prompt screen
// (0x425D10: +25Ch clear -> 0x4F8830 Pump(dt = +21ECh when +635h else +21F0h), otherwise update/hide it) and the
// screen [E19698]. Then with a pending lock (+624h) the +A4h screen of [E198C4] is shown (+4/+5 = 1, 0x4F83B0,
// vt[18h]()) and the function tail-jumps to 0x5B6960 BlackOutScreen(ECX = that screen).
template <class E>
void game_update_interface_4c40f0(E& e, u32 s) {
    const bool edge = (e.r8(::game::exe::var::mission::windowIsAway) || e.r8(::game::exe::var::data::data_E18B34)) && !e.r8(s + 0x719E);
    e.w8(s + 0x719E, 0);
    e.w8(::game::exe::var::data::data_E18B34, e.r8(::game::exe::var::mission::windowIsAway));
    const u32 dt = s + 0x21F0;
    if (!edge) {
        u32 ui = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
        if (!e.r8(ui + 0x25C)) {
            const u32 v = e.r8(s + 0x635) ? e.r32(s + 0x21EC) : e.r32(s + 0x21F0);
            call_v(e, ::game::exe::fn::other::BSP_FrontEndScreens_Pump, 0, {x87copy(v)});
        } else {
            ui = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
            if (e.r8(ui + 5)) {
                ui = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
                if (e.r8(ui + 4)) {
                    const u32 v = x87copy(e.r32(dt));
                    ui = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
                    call_v(e, ::game::exe::fn::other::BSP_FrontEndScreen_Update, ui, {v});
                } else {
                    ui = call_i(e, ::game::exe::fn::mission::promptScreen, 0, {});
                    if (e.r8(ui + 5)) call_v(e, vfn(e, ui, 0x1C), ui, {});
                    e.w8(ui + 4, 0);
                    e.w8(ui + 5, 0);
                    call_v(e, ::game::exe::fn::screen::commitVisibility, ui, {});
                }
            }
            const u32 x = e.r32(::game::exe::var::menu::pleaseWait);
            if (e.r8(x + 5)) screen_update_or_hide(e, x, e.r32(dt));
        }
    } else if (e.r32(::game::exe::var::view)) {
        screen_update_or_close(e, e.r32(e.r32(::game::exe::var::view) + 0xC8), e.r32(dt));
        screen_update_or_close(e, e.r32(e.r32(::game::exe::var::view) + 0x9C), e.r32(dt));
        screen_update_or_close(e, e.r32(e.r32(::game::exe::var::view) + 0xA4), e.r32(dt));
    }
    if (!e.r32(s + 0x624)) return;
    const u32 m = e.r32(::game::exe::var::view);
    if (!m) return;
    const u32 scr = e.r32(m + 0xA4);
    if (!scr) return;
    e.w8(scr + 4, 1);
    e.w8(scr + 5, 1);
    call_v(e, ::game::exe::fn::screen::commitVisibility, scr, {});
    call_v(e, vfn(e, scr, 0x18), scr, {});
    call_v(e, ::game::exe::fn::hud::BSP_HudNarrativeScreen_BlackOutScreen, e.r32(e.r32(::game::exe::var::view) + 0xA4), {});
}

// ================================================================== game state machine
// 0x4E4430 Game_DrainStateRequestQueue (thiscall game), ret 0. Pops the state deque (+5D8h: map +5DCh, mapsize +5E0h,
// off +5E4h, size +5E8h) into +5D4h and dispatches until empty: 13h -> [E1AE75] = 1 and return; 4 front-end shell
// 0x4E4000; 6/9/16h -> [E198AC]/[E198B4]/[E198B8]->vt[0Ch](); 7 0x4BFC70; 0Ah/0Bh 0x4DFB70; 0Eh 0x4C6B00; 12h ->
// +5D4h = 0Dh, 0x4CD0F0(1,1,1), [E198C4]+DCh ->+4 = 1; 14h 0x4BAC20; 0Fh 0x4D7970(0); 2 0x4D8000; 0Dh stops the loop;
// 10h = leave the scene (pauses off, session broadcast / error screens, teardown 0x4DA780, then movie + result or
// re-queue 4, or the multiplayer exit path that returns without the tail). Tail: state 0Dh with a skip input ends the
// scene; state 10h -> 8 or 5; 0xA95960 PumpCurrentRequests(+21F0h).
template <class E>
void game_drain_state_4e4430(E& e, u32 s) {
    auto tail = [&]() {
        bool skip_tail_10 = false;
        if (e.r32(s + 0x5D4) == 0x0D) {
            const u32 p = e.r32(call_i(e, ::game::exe::fn::input::get, 0, {}) + 4) + 0x180;
            if (e.r8(p + 0x28) && e.rf(p + 0x24) > 0.0f && !(e.r8(p + 0x20) && e.rf(p + 0x1C) > 0.0f)) {
                call_v(e, ::game::exe::fn::units::endScene, s, {0u});
                skip_tail_10 = true;
            }
        }
        if (!skip_tail_10 && e.r32(s + 0x5D4) == 0x10) {
            const u32 x = e.r32(::game::exe::var::menus::network);
            e.w32(s + 0x5D4, (x && e.r8(x + 0x3C)) ? 8u : 5u);
        }
        call_v(e, ::game::exe::fn::camera::BSP_GamepadForce_PumpCurrentRequests, 0, {x87copy(e.r32(s + 0x21F0))});
    };
    // exit path of state 10h when +1EE3h (multiplayer session ending): returns without the tail
    auto mp_exit = [&]() {
        e.w32(::game::exe::var::data::data_E198B0, 0);
        call_v(e, ::game::exe::fn::mission::Game_EnterFrontEndShell, s, {});
        const u32 fe = e.r32(::game::exe::var::menus::main);
        if (fe) call_v(e, vfn(e, fe, 0x0C), fe, {});
        e.w32(s + 0x5D4, 8);
        u32 mm = e.r32(::game::exe::var::menus::network);
        if (mm) {
            call_v(e, ::game::exe::fn::hud::BSP_MultiMenu_OnSceneExit, mm, {});
            mm = e.r32(::game::exe::var::menus::network);
        }
        bool leave = true;   // L49E7
        if (e.r8(s + 0x1EE1) || e.r32(s + 0x624) == 3) {
            if (e.r32(s + 0x1FE4) == 2 && (i32)e.r32(e.r32(s + 0x207C) + 0x9C) >= 7) {
                call_v(e, ::game::exe::fn::network::MNetworkClient_DisconnectAndSetState2, e.r32(s + 0x207C), {});
                mm = e.r32(::game::exe::var::menus::network);
            }
        } else if (e.r8(s + 0x1EE4)) {
            if (mm) call_v(e, ::game::exe::fn::menu::pushNetworkScreen, mm, {4u});
            const bool two = e.r32(s + 0x1FE4) == 2;
            e.w8(s + 0x610, 1);
            mm = e.r32(::game::exe::var::menus::network);
            const u32 fe2 = e.r32(::game::exe::var::menus::main);
            if (!two && fe2 && e.r32(e.r32(mm + 0x50) + 0x54)) {
                e.w8(e.r32(fe2 + 0x60) + 0x3C, 1);
                e.w32(s + 0x624, 0);
                return;
            }
            leave = false;
            if (e.r8(e.r32(::game::exe::var::networkSession) + 0x4D)) {
                if (fe2) {
                    call_v(e, ::game::exe::fn::other::BSP_FrontEndScreen_MarkVisibleAndRefresh, e.r32(fe2 + 0x60), {});
                    mm = e.r32(::game::exe::var::menus::network);
                }
                if (mm) {
                    call_v(e, ::game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, mm, {});
                    call_v(e, ::game::exe::fn::menu::pushNetworkScreen, e.r32(::game::exe::var::menus::network), {4u});
                    e.w32(s + 0x624, 0);
                    return;
                }
            }
        }
        if (leave && mm) call_v(e, ::game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, mm, {});
        e.w32(s + 0x624, 0);
    };
    auto set_error = [&](u32 code) { call_v(e, ::game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, e.r32(e.r32(::game::exe::var::menus::network) + 0x50), {code}); };
    while (e.r32(s + 0x5E8)) {
        const u32 off = e.r32(s + 0x5E4);
        u32 blk = off >> 2;
        if (e.r32(s + 0x5E0) <= blk) blk -= e.r32(s + 0x5E0);
        e.w32(s + 0x5D4, e.r32(e.r32(e.r32(s + 0x5DC) + blk * 4u) + (off & 3u) * 4u));
        {
            const u32 sz = e.r32(s + 0x5E8);
            if (sz) {
                const u32 ms4 = e.r32(s + 0x5E0) * 4u;
                e.w32(s + 0x5E4, e.r32(s + 0x5E4) + 1u);
                if (ms4 <= e.r32(s + 0x5E4)) e.w32(s + 0x5E4, 0);
                e.w32(s + 0x5E8, sz - 1u);
                if (sz - 1u == 0) e.w32(s + 0x5E4, 0);
            }
        }
        const u32 st = e.r32(s + 0x5D4);
        switch (st) {
        case 0x13:
            e.w8(::game::exe::var::menu::quitAnswerValue, 1);
            return;
        case 4: call_v(e, ::game::exe::fn::mission::Game_EnterFrontEndShell, s, {}); break;
        case 5: case 8: case 0x15: case 0x0C: break;
        case 6: { const u32 o = e.r32(::game::exe::var::menus::main); call_v(e, vfn(e, o, 0x0C), o, {}); break; }
        case 7: call_v(e, ::game::exe::fn::hud::BSP_Game_RaiseMultiplayerMenu, s, {}); break;
        case 9: { const u32 o = e.r32(::game::exe::var::menus::network); call_v(e, vfn(e, o, 0x0C), o, {}); break; }
        case 0x0A: case 0x0B: call_v(e, ::game::exe::fn::scene::Game_LoadMissionScene, s, {}); break;
        case 0x0E: call_v(e, ::game::exe::fn::scene::Game_SelectNextSceneRecord, s, {}); break;
        case 0x0D: tail(); return;
        case 0x12:
            e.w32(s + 0x5D4, 0x0D);
            call_v(e, ::game::exe::fn::session::setCinematic, s, {1u, 1u, 1u});
            e.w8(e.r32(e.r32(::game::exe::var::view) + 0xDC) + 4, 1);
            break;
        case 0x14: call_v(e, ::game::exe::fn::menu::Game_RaiseOptionsMenu, s, {}); break;
        case 0x16: { const u32 o = e.r32(::game::exe::var::menus::options); call_v(e, vfn(e, o, 0x0C), o, {}); break; }
        case 0x0F: call_v(e, ::game::exe::fn::units::endScene, s, {0u}); break;
        case 2: call_v(e, ::game::exe::fn::hud::BSP_Game_SetUserPresenceContextForMode, s, {}); break;
        case 0x10: {
            const u8 hp = e.r8(s + 0x620);
            e.w8(s + 0x2180, 0);
            if (hp) call_v(e, ::game::exe::fn::game::setHintPause, s, {0u});
            if (e.r8(s + 0x61F)) call_v(e, ::game::exe::fn::game::setPause, s, {0u});
            if (!e.r32(::game::exe::var::view)) break;
            call_v(e, ::game::exe::fn::mission::Game_SetPresenceContext, s, {});
            if (e.r8(s + 0x1EE3)) {
                if (e.r32(s + 0x1FE4) == 1) {
                    if (e.r8(s + 0x1EE1)) call_v(e, ::game::exe::fn::network::BSP_Session_BroadcastGameClosed, s + 0x1EF0, {0u});
                    else call_v(e, ::game::exe::fn::network::BSP_Session_BroadcastEndScene, s + 0x1EF0, {0u});
                }
                if (e.r32(s + 0x1FE4) == 2 && (call_i(e, ::game::exe::fn::network::BSP_Session_IsClientStage3Or4, s + 0x1EF0, {}) & 0xFFu)) {
                    const u32 nc = e.r32(e.r32(s + 0x207C) + 0x9C);
                    const u32 req = e.r32(e.r32(::game::exe::var::menus::network) + 0x20);
                    call_v(e, ::game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, e.r32(::game::exe::var::menus::network), {});
                    if (e.r32(::game::exe::var::data::data_F1B038) != 2) {
                        call_v(e, ::game::exe::fn::menu::pushNetworkScreen, e.r32(::game::exe::var::menus::network), {0x1Bu});
                        if (req != 0x1B) {
                            if (nc == 3) {
                                set_error(3);
                            } else if (e.r8(e.r32(::game::exe::var::users) + 0x128)) {
                                set_error(6);
                            } else {
                                const u32 x = e.r32(::game::exe::var::networkSession);
                                bool err1 = false;
                                if (x && !(call_i(e, vfn(e, x, 0x19C), x, {}) & 0xFFu)) {
                                    const u32 y = e.r32(::game::exe::var::networkSession);
                                    err1 = !(call_i(e, vfn(e, y, 0x40), y, {}) & 0xFFu);
                                }
                                set_error(err1 ? 1u : 2u);
                            }
                        }
                    }
                }
                e.w32(::game::exe::var::data::data_F1B038, 0);
            } else if (!e.r8(s + 0x1EE1)) {
                const u32 x = e.r32(::game::exe::var::networkSession);
                call_v(e, vfn(e, x, 0x188), x, {});
            }
            call_v(e, ::game::exe::fn::network::BSP_Game_TeardownSessionState, s, {});
            if (e.r8(s + 0x1EE3)) {
                mp_exit();
                return;
            }
            const u32 res = e.r32(s + 0x7188);
            if (res) {
                const u32 mp = e.r32(::game::exe::var::moviePlayer);
                call_v(e, ::game::exe::fn::mission::playFilm, mp, {res + 0x14, 0u, x87copy(::game::exe::floatBits(1e+03f)), 0u});
                e.w8(e.r32(::game::exe::var::moviePlayer) + 0x30, 1);
                call_v(e, ::game::exe::fn::mission::whenFilmEnds, e.r32(::game::exe::var::moviePlayer), {::game::exe::fn::mission::filmEnded});
                call_v(e, ::game::exe::fn::mission::changeSounds, s, {1u});
                call_v(e, ::game::exe::fn::mission::releaseResult, s + 0x7188, {});
                e.w32(s + 0x5D4, 0x11);
                e.w8(s + 0x5EC, 1);
            } else if (!e.r32(s + 0x5E8)) {
                const u32 mk = e.local_mark();
                const u32 loc = e.local(4);
                e.w32(loc, 4);
                call_v(e, ::game::exe::fn::mission::addState, s + 0x5D8, {loc});
                e.local_release(mk);
                e.w32(::game::exe::var::data::data_E198B0, e.r8(s + 0x1EE1) == 0 ? 1u : 0u);
            }
            if (e.r8(s + 0x1EE1)) {
                const u32 x = e.r32(::game::exe::var::menus::network);
                if (x && !e.r32(x + 0x40)) call_v(e, ::game::exe::fn::hud::BSP_MultiMenu_OnSceneExit, x, {});
            }
            break;
        }
        default: break;
        }
    }
    tail();
}

}  // namespace gw
