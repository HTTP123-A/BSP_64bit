// appc_frame.h - app_core: per-frame game delta / unit timers.
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (capstone, asm\*.asm).
// Float rule (as scene_lod): each x87 op = one op in R (float at PC24, double at PC53), stored with st(); SSE ops of
// the exe (movss/comiss) are float ops; FLD/FSTP dword copies use x87copy (sNaN quieted). Build /fp:precise, no FMA.
#pragma once
#include "appc_env.h"

namespace appc {

constexpr u32 kGameSingleton = ::game::exe::var::theGame;      // BSP_Game* (dword)
constexpr u32 kInputGetSingleton = ::game::exe::fn::input::get;  // BSP_InputManager_GetSingleton

// 004C6E30 BSP_Game_ScaleFrameDelta (thiscall Game*, (float* dt), ret 4)
template <class R, class E>
void game_scale_dt_4c6e30(E& e, u32 s, u32 dt) {
    const u32 mode = e.r32(s + 0x1FE4);
    bool scaled = false;
    if (mode != 0) {
        bool bl;
        if (mode == 2) {
            bl = true;
        } else {
            i32 n = 0;
            for (int i = 0; i < 8; ++i) {
                const u32 p = e.r32(s + 0x18CC + 4u * (u32)i);
                if (p && e.r8(p + 8) && !e.r8(p + 9)) ++n;
            }
            bl = n > 1;
        }
        if (e.r32(s + 0x5D4) == 0xD) {
            const double r = call_d(e, ::game::exe::fn::network::Session_UpdateStartGate, s + 0x1EF0, {x87copy(e.r32(dt))});
            e.wf(dt, st<R>((R)r));
        }
        const float v = e.rf(dt);
        if (v > 0.25f && e.r32(::game::exe::var::stepNumber) == 0) e.w32(dt, ::game::exe::floatBits(0.25f));
        if (bl) {
            const float t = st<R>((R)e.rf(dt) * (R)e.rf(::game::exe::var::data::data_E0B6C8));
            e.wf(dt, t);
            e.wf(s + 0x21EC, t);
            e.wf(s + 0x64C, st<R>((R)t + (R)e.rf(s + 0x64C)));
            e.w32(s + 0x21F0, x87copy(e.r32(dt)));
            scaled = true;
        }
    }
    if (scaled) return;
    if ((double)e.rf(dt) > 0.05000000074505806) e.w32(dt, ::game::exe::floatBits(0.05f));   // fld q 0.05; fld dt; fcompi; jbe
    const u32 xb = e.r32(dt);
    e.w32(s + 0x21EC, xb);
    e.wf(s + 0x64C, st<R>((R)fbits(xb) + (R)e.rf(s + 0x64C)));
    e.w32(s + 0x21F0, x87copy(e.r32(dt)));
    u32 p = e.r32(call_i(e, kInputGetSingleton, 0, {}) + 4) + 0x1B0;
    if (e.r8(p + 0x28) && e.rf(p + 0x24) > 0.0f) {
        e.wf(s + 0x21F0, st<R>((R)e.rf(s + 0x21F0) * (R)10.0));
    } else {
        p = e.r32(call_i(e, kInputGetSingleton, 0, {}) + 4) + 0x1E0;
        if (e.r8(p + 0x28) && e.rf(p + 0x24) > 0.0f) {
            e.wf(s + 0x21F0, st<R>((R)e.rf(s + 0x21F0) * (R)30.0));
        } else {
            p = e.r32(call_i(e, kInputGetSingleton, 0, {}) + 4) + 0x240;
            if (e.r8(p + 0x28) && e.rf(p + 0x24) > 0.0f)
                e.wf(s + 0x21F0, st<R>((R)e.rf(dt) * (R)0.30000001192092896));
        }
    }
    if (!e.r8(s + 0x634)) return;
    e.w32(s + 0x21F0, 0);
    p = e.r32(call_i(e, kInputGetSingleton, 0, {}) + 4) + 0x210;
    if (!e.r8(p + 0x28) || !(e.rf(p + 0x24) > 0.0f)) return;
    if (e.r8(p + 0x20) && e.rf(p + 0x1C) > 0.0f) return;
    e.w32(s + 0x21F0, 0x3D088889u);   // 0.0333333351f (0xCE7628)
}

}  // namespace appc
