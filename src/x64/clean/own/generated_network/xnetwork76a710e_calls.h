// xnetwork76a710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76a710e_types.h"

namespace game::xnetwork76a710e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kTable_Session = 0xD0385C;   // table of functions
constexpr u32 kTable_SessionMessage05 = 0xD02FF8;   // table of functions
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(0xE198C4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return call<s32>(0xBF9280, 0, {a1, a2, a3}); }
inline s32 MovCam_SetDeviationFactor(Word self, Word a1) { return call<s32>(0x5CAF90, self, {a1}); }
inline s32 HudEngineMovieScreen_ShowBlackBars(Word self) { return call<s32>(0x5CB0F0, self); }
inline s32 HudEngineMovieScreen_HideBlackBars(Word self) { return call<s32>(0x5CB130, self); }
inline s32 HudMovieScreen_ShowBlackBars(Word self) { return callVia<s32>(k3_005CBC30, 0x5CBC30, self); }
inline s32 HudMovieScreen_HideBlackBars(Word self) { return callVia<s32>(k3_005CBCC0, 0x5CBCC0, self); }
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, 0x5CD160, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 MNetworkClient_TailConnectToServer(Word self) { return callVia<s32>(k3_007828B0, 0x7828B0, self); }
inline s32 MovCamInterpolator_Init(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x78E370, self, {a1, a2, a3, a4, a5}); }
inline s32 MovCam_AddInterpolator(Word self, Word a1) { return callVia<s32>(k3_0079F6D0, 0x79F6D0, self, {a1}); }
inline s32 MovCam_ReceivePathPoints(Word self, Word a1) { return call<s32>(0x7A7C60, self, {a1}); }
}
}
