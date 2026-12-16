// xplanes6ced10_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6ced10_types.h"

namespace game::xplanes6ced10 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline s32& g_E19954 = global<s32>(0xE19954);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 ElevatorPlatform_StartTravel(Word self, Word a1, Word a2) { return callVia<s32>(k3_006FBCE0, 0x6FBCE0, self, {a1, a2}); }
inline s32 ElevatorPlatform_SendEmptyDown(Word self) { return callVia<s32>(k3_006FC640, 0x6FC640, self); }
inline s32 ElevatorPlatform_SendEmptyUp(Word self) { return callVia<s32>(k3_006FC6B0, 0x6FC6B0, self); }
inline s32 ElevatorPlatform_TakePlaneDown(Word self, Word a1) { return callVia<s32>(k3_006FC720, 0x6FC720, self, {a1}); }
inline s32 ElevatorPlatform_GoUpWithPlane(Word self, Word a1) { return call<s32>(0x6FC810, self, {a1}); }
inline s32 Plane_PlaceOnLaunchSpotLocked(Word self, Word a1) { return call<s32>(0x7C5F60, self, {a1}); }
}
}
