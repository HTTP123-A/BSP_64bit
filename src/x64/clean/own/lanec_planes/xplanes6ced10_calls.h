// xplanes6ced10_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6ced10_types.h"

namespace game::xplanes6ced10 {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline s32& g_E19954 = global<s32>(game::exe::var::data::data_E19954);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 ElevatorPlatform_StartTravel(Word self, Word a1, Word a2) { return callVia<s32>(k3_006FBCE0, game::exe::fn::other::BSP_ElevatorPlatform_StartTravel, self, {a1, a2}); }
inline s32 ElevatorPlatform_SendEmptyDown(Word self) { return callVia<s32>(k3_006FC640, game::exe::fn::other::BSP_ElevatorPlatform_SendEmptyDown, self); }
inline s32 ElevatorPlatform_SendEmptyUp(Word self) { return callVia<s32>(k3_006FC6B0, game::exe::fn::other::BSP_ElevatorPlatform_SendEmptyUp, self); }
inline s32 ElevatorPlatform_TakePlaneDown(Word self, Word a1) { return callVia<s32>(k3_006FC720, game::exe::fn::planes::BSP_ElevatorPlatform_TakePlaneDown, self, {a1}); }
inline s32 ElevatorPlatform_GoUpWithPlane(Word self, Word a1) { return callVia<s32>(k3_006FC810, game::exe::fn::planes::BSP_ElevatorPlatform_GoUpWithPlane, self, {a1}); }
inline s32 Plane_PlaceOnLaunchSpotLocked(Word self, Word a1) { return callVia<s32>(k3_007C5F60, game::exe::fn::planes::placeOnDeck, self, {a1}); }
}
}
