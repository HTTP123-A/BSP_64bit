// xshared768370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared768370e_types.h"

namespace game::xshared768370e {
constexpr u32 kTable_CameraModifier = game::exe::var::rdata::rdata_D04414;   // table of functions
constexpr u32 kTable_MultiScore = game::exe::var::rdata::rdata_D040B8;   // table of functions
constexpr u32 kTable_MultiScore_ = game::exe::var::rdata::rdata_D040A0;   // table of functions
constexpr u32 kTable_MultiScore__ = game::exe::var::rdata::rdata_D04098;   // table of functions
constexpr u32 kTable_MultiScore___ = game::exe::var::rdata::rdata_D04094;   // table of functions
constexpr u32 kTable_MultiScore____ = game::exe::var::rdata::rdata_D0408C;   // table of functions
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D0385C;   // table of functions
constexpr u32 kTable_SessionMessage82 = game::exe::var::rdata::rdata_D02D58;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, game::exe::fn::other::BSP_BitCursor_ReadNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SessionMessage_BOMB_CREATE_Read(Word self, Word a1) { return callVia<s32>(k3_006E06F0, game::exe::fn::message::readBombCreate, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, game::exe::fn::unit::sendToOthers, self, {a1, a2}); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return callVia<s32>(k3_0077E380, game::exe::fn::other::BSP_UnitOwnerEntity_Destruct, self); }
inline s32 UnitOwnerEntity_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_0077E810, game::exe::fn::other::BSP_UnitOwnerEntity_ScalarDeletingDtor, self, {a1}); }
inline s32 function_781260(Word self, Word a1) { return callVia<s32>(k3_00781260, game::exe::fn::scene::fn_781260, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
}
}
