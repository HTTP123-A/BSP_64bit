// driven_gate.h - W1 "BSP.exe drives the frame" (worker32_1312, 13/12/2026). CHUA THU in game.
// One pointer, read by EVERY C++ owner of the exe's main loop Win32Platform_RunLoop 0xBEC1A0:
//   modules\b8\b8_jobs.cpp fBEC1A0 ([lift_lab] b8_jobs=1, the A79 default), modules\platform_core\src\pcore_port.h
//   platform_run_loop_bec1a0 ([platform_core] frame=1 or a lift_lab row), dll\features\entry_driven_hook.cpp (when nobody else took it).
// Their "no message waiting and frames on" branch becomes:
//     const bspe::DrivenFrameFn d = bspe::g_drivenFrame;
//     if (!d || !d(self)) <vcall self+0x20 RunFrame as before>;
// nullptr (the default: not started by BSP.exe, bsp_entry.ini driven=0, [entry] driven=0 or a refusal) = exactly the old loop, one load + one
// branch per frame. Set once by dll\features\entry_driven.cpp before the loop starts, never changed afterwards.
// The function returns 1 when it handled the call (it ran RunFrame itself, or it went back to the message pump because a window message
// arrived while it waited for BSP.exe's tick), 0 = the caller runs the frame itself.
#pragma once
#include <stdint.h>

namespace bspe {
using DrivenFrameFn = int(__cdecl*)(uint32_t self);
inline DrivenFrameFn volatile g_drivenFrame = nullptr;
}  // namespace bspe
