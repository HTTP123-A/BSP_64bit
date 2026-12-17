// xai70d100e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai70d100e_types.h"

namespace game::xai70d100e {
constexpr u32 kTable_UnitGroup = game::exe::var::rdata::rdata_CFD6F8;   // table of functions
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 UnitGroup_InitWithLeader(Word self, Word a1) { return callVia<s32>(k3_0070D7B0, game::exe::fn::app::BSP_UnitGroup_InitWithLeader, self, {a1}); }
inline Observer* UnitGroup_SelectSuccessor(Word self, Word a1) { return callVia<Observer*>(k3_0070D8D0, game::exe::fn::other::BSP_UnitGroup_SelectSuccessor, self, {a1}); }
inline s32 UnitGroup_RefreshSpeedCeiling(Word self) { return callVia<s32>(k3_0070DA00, game::exe::fn::other::BSP_UnitGroup_RefreshSpeedCeiling, self); }
inline UnitGroup* UnitGroup_Construct(Word self) { return callVia<UnitGroup*>(k3_0070DAB0, game::exe::fn::other::BSP_UnitGroup_Construct, self); }
inline s32 UnitGroup_DetachMember(Word self, Word edi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_UnitGroup_DetachMember, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 UnitWake_HandoffPoseAndTrail(Word self, Word a1) { return callVia<s32>(k3_00815E20, game::exe::fn::ocean::BSP_UnitWake_HandoffPoseAndTrail, self, {a1}); }
inline float ShipClass_GetTurnRadius(Word self) { return callFloatVia(k3_0082E850, game::exe::fn::ship::turnRadius, self); }
}
}
