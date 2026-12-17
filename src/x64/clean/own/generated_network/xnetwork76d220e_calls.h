// xnetwork76d220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76d220e_types.h"

namespace game::xnetwork76d220e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D0319C;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D031B0;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_D031C4;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::rdata::rdata_D031D8;   // table of functions
constexpr u32 kTable_SessionMessage____ = game::exe::var::rdata::rdata_D031EC;   // table of functions
constexpr u32 kTable_SessionMessage_____ = game::exe::var::rdata::rdata_D03200;   // table of functions
constexpr u32 kTable_SessionMessage______ = game::exe::var::rdata::rdata_D03228;   // table of functions
constexpr u32 kTable_SessionMessage_______ = game::exe::var::rdata::rdata_D02ED4;   // table of functions
inline Ref<Object_10>& g_E198C4 = global<Ref<Object_10>>(game::exe::var::view);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline Ref<Object_2>& g_F8A2FC = global<Ref<Object_2>>(game::exe::var::networkSession);
namespace exe {
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, game::exe::fn::movCam::ensureTarget, self); }
inline MovieCameraKeyframe* HudMovieScreen_GetCamera(Word self) { return callVia<MovieCameraKeyframe*>(k3_005CD240, game::exe::fn::hudMovieScreen::getCamera, self); }
inline s32 SessionMessage_MOVCAMNEW_ADDPOSITION_Destruct(Word self) { return callVia<s32>(k3_0075B2D0, game::exe::fn::network::BSP_SessionMessage_MOVCAMNEW_ADDPOSITION_Destruc, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage2D_ResolveEntity(Word self) { return callVia<s32>(k3_0076BD70, game::exe::fn::network::BSP_SessionMessage2D_ResolveEntity, self); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 MovieCameraKeyframe_ShiftStartTime(Word self, Word a1, Word a2) { return callVia<s32>(k3_007A2D30, game::exe::fn::camera::MovieCameraKeyframe_ShiftStartTime, self, {a1, a2}); }
inline s32 MovCam_SetHandModeTargeted(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007A6B40, game::exe::fn::movCam::setHandModeTargeted, self, {a1, a2, a3}); }
inline s32 ScoreSyncMessage_Apply(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_ScoreSyncMessage_Apply, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
