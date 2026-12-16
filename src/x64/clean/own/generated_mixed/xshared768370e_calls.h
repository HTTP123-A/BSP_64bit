// xshared768370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared768370e_types.h"

namespace game::xshared768370e {
constexpr u32 kTable_CameraModifier = 0xD04414;   // table of functions
constexpr u32 kTable_MultiScore = 0xD040B8;   // table of functions
constexpr u32 kTable_MultiScore_ = 0xD040A0;   // table of functions
constexpr u32 kTable_MultiScore__ = 0xD04098;   // table of functions
constexpr u32 kTable_MultiScore___ = 0xD04094;   // table of functions
constexpr u32 kTable_MultiScore____ = 0xD0408C;   // table of functions
constexpr u32 kTable_Session = 0xD0385C;   // table of functions
constexpr u32 kTable_SessionMessage82 = 0xD02D58;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, 0x4294F0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SessionMessage_BOMB_CREATE_Read(Word self, Word a1) { return callVia<s32>(k3_006E06F0, 0x6E06F0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, 0x77C7B0, self, {a1, a2}); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return call<s32>(0x77E380, self); }
inline s32 UnitOwnerEntity_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x77E810, self, {a1}); }
inline s32 function_781260(Word self, Word a1) { return call<s32>(0x781260, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
}
}
