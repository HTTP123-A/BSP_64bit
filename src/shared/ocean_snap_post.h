// ocean_snap_post.h (finish9_sea_1412 DRAFT_2, 14/12, CHUA THU): plain function pointer from the C++ Game_OnMove body
// (game_world gw_world3.h, which replaces 0x4E4A40 as a whole) to [ocean] snap_early (dll/features/ocean.cpp).
// src 2 = right after Game_ScaleFrameDelta 0x4C6E30 (game+64Ch final), src 1 = right after Game_UpdateInMissionSubsystems
// 0x4C40A0 (its RunFixedSimulationSteps 0x875BB0 made [F876A4] final). nullptr = snap_early off. No byte patch anywhere.
#pragma once
namespace oceansnap {
inline void (__cdecl* volatile g_postHook)(unsigned src) = nullptr;
inline void AfterGameCall(unsigned src) { if (auto f = g_postHook) f(src); }
}
