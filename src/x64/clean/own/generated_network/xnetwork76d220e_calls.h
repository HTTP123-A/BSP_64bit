// xnetwork76d220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76d220e_types.h"

namespace game::xnetwork76d220e {
constexpr u32 kTable_SessionMessage = 0xD0319C;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD031B0;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xD031C4;   // table of functions
constexpr u32 kTable_SessionMessage___ = 0xD031D8;   // table of functions
constexpr u32 kTable_SessionMessage____ = 0xD031EC;   // table of functions
constexpr u32 kTable_SessionMessage_____ = 0xD03200;   // table of functions
constexpr u32 kTable_SessionMessage______ = 0xD03228;   // table of functions
constexpr u32 kTable_SessionMessage_______ = 0xD02ED4;   // table of functions
inline Ref<Object_10>& g_E198C4 = global<Ref<Object_10>>(0xE198C4);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline Ref<Object_2>& g_F8A2FC = global<Ref<Object_2>>(0xF8A2FC);
namespace exe {
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, 0x5CD160, self); }
inline MovieCameraKeyframe* HudMovieScreen_GetCamera(Word self) { return call<MovieCameraKeyframe*>(0x5CD240, self); }
inline s32 SessionMessage_MOVCAMNEW_ADDPOSITION_Destruct(Word self) { return callVia<s32>(k3_0075B2D0, 0x75B2D0, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage2D_ResolveEntity(Word self) { return callVia<s32>(k3_0076BD70, 0x76BD70, self); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 MovieCameraKeyframe_ShiftStartTime(Word self, Word a1, Word a2) { return call<s32>(0x7A2D30, self, {a1, a2}); }
inline s32 MovCam_SetHandModeTargeted(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007A6B40, 0x7A6B40, self, {a1, a2, a3}); }
inline s32 ScoreSyncMessage_Apply(Word self, Word ebx_) { return callWith<s32>(0x91C650, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
