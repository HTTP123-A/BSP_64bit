// appc_misc.h - app_core: small init / tick helpers.
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (capstone, asm\*.asm).
#pragma once
#include "appc_env.h"

namespace appc {

// 0078E370 BSP_MovCamInterpolator_Init (thiscall, 5 args, ret 14h) -> this. movss copies (bitwise).
template <class E>
u32 movcam_interp_init_78e370(E& e, u32 s, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    e.w32(s + 4, a1);
    e.w32(s + 8, a2);
    e.w32(s + 0xC, a3);
    e.w32(s + 0x10, a4);
    e.w32(s, a0);
    e.w32(s + 0x14, 0);
    return s;
}

// 007F1000 BSP_CommandRecord_InitWithEntity (thiscall, (a0, entity), ret 8) -> this
template <class E>
u32 command_record_init_7f1000(E& e, u32 s, u32 a0, u32 ent) {
    e.w32(s, a0);
    e.w32(s + 0xC, e.r32(::game::exe::var::nowhere));
    e.w32(s + 0x10, e.r32(::game::exe::var::data::data_F87578));
    e.w32(s + 0x14, e.r32(::game::exe::var::data::data_F8757C));
    e.w16(s + 4, 0);
    e.w32(s + 8, ent);
    if (!ent) {
        e.w8(s + 4, 0);
        e.w16(s + 6, 0);
    } else {
        e.w8(s + 4, 1);
        e.w16(s + 6, e.r16(ent + 0x174));
    }
    e.w32(s + 0x18, 0);
    return s;
}

// 00BD1000 BSP_GameAllocator_InitBins (thiscall, ret 0) -> this. 129 bins: base[i] = i * FE0h at +200000h,
// last[i] = base[i] - 1 at +200204h (lea ebp, [edx-1] before edx += FE0h); then +200408h = +20040Ch = 0 and next[0] = 7FFFFh.
template <class E>
u32 allocator_init_bins_bd1000(E& e, u32 s) {
    u32 off = 0;
    for (u32 i = 0; i < 0x81; ++i) {
        e.w32(s + 0x200000 + 4 * i, off);
        e.w32(s + 0x200204 + 4 * i, off - 1u);
        off += 0xFE0;
    }
    e.w32(s + 0x200408, 0);
    e.w32(s + 0x20040C, 0);
    e.w32(s + 0x200204, 0x7FFFF);
    return s;
}

// 009FA3A0 BSP_ReleaseTimer_Tick (thiscall, (float dt), ret 4)
template <class R, class E>
void release_timer_tick_9fa3a0(E& e, u32 s, u32 dtb) {
    if (!e.r8(s + 0xC)) return;
    const float t = st<R>((R)e.rf(s + 0x10) - (R)fbits(dtb));
    e.wf(s + 0x10, t);
    if (!(0.0f > t)) return;
    if ((call_i(e, ::game::exe::fn::other::BSP_Unit_CanReleaseOrdnance, e.r32(s), {}) & 0xFF) == 0) return;
    call_v(e, ::game::exe::fn::planes::releaseOrdnance, e.r32(s), {});
    const double r = call_d(e, ::game::exe::fn::random::between, 1, {x87copy(e.r32(s + 4)), x87copy(e.r32(s + 8))});
    const u32 u = e.r32(s);
    e.wf(s + 0x10, (float)r);
    const u32 idx = e.r16(::game::exe::var::pictureParity);
    if (!e.r8(u + idx * 8u + 0x9C0)) e.w8(s + 0xD, 1);
}

// 008F8700 BSP_SpawnRefFrame_OnObservedReleased (thiscall, (obj), ret 4)
template <class E>
u32 spawnref_on_released_8f8700(E& e, u32 s, u32 obj) {
    if (obj != e.r32(s + 0x14)) return obj;
    return call_i(e, ::game::exe::fn::app::BSP_SpawnRefFrame_FreezeToMatrix, s, {});
}

// 00714FF0 CG_SingletonE19B8C_ScalarDelete (thiscall, (flags), ret 4) -> this
template <class E>
u32 singleton_e19b8c_delete_714ff0(E& e, u32 s, u32 flags) {
    e.w32(::game::exe::var::zoneDescResourceParser::keptAt, 0);
    e.w32(s, ::game::exe::vtable::NoTable);
    if (flags & 1) call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {s});   // _free (cdecl)
    return s;
}

// 0043F7B0 BSP_DeviceEntity_InitHealthAndParts (thiscall, ret 0)
template <class E>
u32 device_init_health_43f7b0(E& e, u32 s) {
    call_v(e, ::game::exe::fn::unitInstance::initHealthAndParts, s, {});
    const u32 r = call_i(e, ::game::exe::fn::decalList::registerOwner, e.r32(::game::exe::var::ship::initModel), {});
    e.w32(s + 0x168, r);
    return r;
}

// 0079C000 BSP_KeyframeEvent_SetFunction (thiscall, (NativeString* src), ret 4): this+4 = *src
// (NativeString {size, data}: Resize(size, 1) 0x41DD40 then memcpy(data, src.data, size) if src.size != 0)
template <class E>
void keyframe_set_function_79c000(E& e, u32 s, u32 src) {
    const u32 d = s + 4;
    if (d == src) return;
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, d, {e.r32(src), 1});
    if (e.r32(src) == 0) return;
    const u32 n = e.r32(d), sp = e.r32(src + 4), dp = e.r32(d + 4);
    call_v(e, ::game::exe::fn::other::memcpy, 0, {dp, sp, n});   // _memcpy (cdecl)
}

}  // namespace appc
