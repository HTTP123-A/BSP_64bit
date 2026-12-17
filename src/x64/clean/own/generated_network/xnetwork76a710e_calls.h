// xnetwork76a710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76a710e_types.h"

namespace game::xnetwork76a710e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D0385C;   // table of functions
constexpr u32 kTable_SessionMessage05 = game::exe::var::rdata::rdata_D02FF8;   // table of functions
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(game::exe::var::view);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9280, game::exe::fn::other::strncpy, 0, {a1, a2, a3}); }
inline s32 MovCam_SetDeviationFactor(Word self, Word a1) { return callVia<s32>(k3_005CAF90, game::exe::fn::movCam::setDeviationFactor, self, {a1}); }
inline s32 HudEngineMovieScreen_ShowBlackBars(Word self) { return callVia<s32>(k3_005CB0F0, game::exe::fn::hudEngineMovieScreen::showBlackBars, self); }
inline s32 HudEngineMovieScreen_HideBlackBars(Word self) { return callVia<s32>(k3_005CB130, game::exe::fn::hudEngineMovieScreen::hideBlackBars, self); }
inline s32 HudMovieScreen_ShowBlackBars(Word self) { return callVia<s32>(k3_005CBC30, game::exe::fn::hudMovieScreen::showBlackBars, self); }
inline s32 HudMovieScreen_HideBlackBars(Word self) { return callVia<s32>(k3_005CBCC0, game::exe::fn::hudMovieScreen::hideBlackBars, self); }
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, game::exe::fn::movCam::ensureTarget, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 MNetworkClient_TailConnectToServer(Word self) { return callVia<s32>(k3_007828B0, game::exe::fn::network::BSP_MNetworkClient_TailConnectToServer, self); }
inline s32 MovCamInterpolator_Init(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0078E370, game::exe::fn::app::BSP_MovCamInterpolator_Init, self, {a1, a2, a3, a4, a5}); }
inline s32 MovCam_AddInterpolator(Word self, Word a1) { return callVia<s32>(k3_0079F6D0, game::exe::fn::other::BSP_MovCam_AddInterpolator, self, {a1}); }
inline s32 MovCam_ReceivePathPoints(Word self, Word a1) { return callVia<s32>(k3_007A7C60, game::exe::fn::other::BSP_MovCam_ReceivePathPoints, self, {a1}); }
}
}
