// frame_packet.h (parallel_frame_1312, 13/12/2026, CHUA THU in game) - frame packet piece 1 (shadow atlas SHBU), DLL side.
// The logic is frame_packet_core.h/.cpp (pure, tested offline in work\dll\test); this adds the game glue (frame_packet.cpp):
// [frame_packet] ini, the shared memory "Local\bsp_fp_<game pid>" (fp::kMappingBytes, src\shared\frame_packet.h), log lines.
// Wiring (all CHUA THU):
//   render_core_game32.cpp  Bind entry (B44750): `if (ultra::fpk::g_on) { fpk::Bind(...); return; }` after the short_path test
//   r4shadow.cpp            Begin / BeginSmall flush a pending range first (main thread), setter hooks keep fpk::g_dev, draw hooks
//                           OnDraw while learning, retire sites OnRetire, Reset / mission NewGeneration, FrameEnd OnFrameEnd,
//                           device creation OnRingStart
//   main.cpp                Install() after rendercore::Install (needs the Bind hook)
#pragma once
#include "frame_packet_core.h"

namespace ultra::fpk {
void Install();                                    // [frame_packet] shadow / check_frames / log_every (+ gen_on_native, special)
void OnRingStart(W gamePid, const Recorder& rec);   // r4shadow: device created and hooked, ring running: shared memory + g_on
}  // namespace ultra::fpk
