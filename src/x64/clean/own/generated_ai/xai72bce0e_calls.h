// xai72bce0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai72bce0e_types.h"

namespace game::xai72bce0e {
constexpr u32 kTable_GunBot = game::exe::var::rdata::rdata_CFE000;   // table of functions
constexpr u32 kTable_GunBot_ = game::exe::var::rdata::rdata_CFDFE8;   // table of functions
constexpr u32 kTable_UnitGroup = game::exe::var::rdata::rdata_D02D44;   // table of functions
inline Ref<Object_19>& g_E188A8 = global<Ref<Object_19>>(game::exe::var::theGame);
inline s32& g_E19990 = global<s32>(game::exe::var::data::data_E19990);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Observer* CommandTarget_ResolveObject(Word self) { return callVia<Observer*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 UnitGroup_SetLeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_0070D0C0, game::exe::fn::other::BSP_UnitGroup_SetLeader, self, {a1, a2}); }
inline UnitGroup* UnitGroup_SelectSuccessor(Word self, Word a1) { return callVia<UnitGroup*>(k3_0070D8D0, game::exe::fn::other::BSP_UnitGroup_SelectSuccessor, self, {a1}); }
inline s32 UnitGroup_DetachMember(Word self, Word edi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_UnitGroup_DetachMember, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, game::exe::fn::other::BSP_TickSubnodeOwner_DestructBase, self); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0072BBD0, game::exe::fn::weapons::BSP_GunBot_ConstructBase, self, {a1}); }
inline GunBot* GunBot_ConstructMuzzleClass(Word self) { return callVia<GunBot*>(k3_0072BE40, game::exe::fn::weapons::BSP_GunBot_ConstructMuzzleClass, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline Object_7* GunBot_ConstructLeadClass(Word self) { return callVia<Object_7*>(k3_008FE740, game::exe::fn::weapons::BSP_GunBot_ConstructLeadClass, self); }
inline Object_7* GunBot_ConstructTurretClass(Word self) { return callVia<Object_7*>(k3_008FE9F0, game::exe::fn::weapons::BSP_GunBot_ConstructTurretClass, self); }
inline Object_8* GunBot_ConstructBallisticClass(Word self) { return callVia<Object_8*>(k3_008FEFD0, game::exe::fn::weapons::BSP_GunBot_ConstructBallisticClass, self); }
inline Object_9* GunBot_ConstructTorpedoClass(Word self) { return callVia<Object_9*>(k3_008FF260, game::exe::fn::weapons::BSP_GunBot_ConstructTorpedoClass, self); }
inline Object_10* GunBot_ConstructDepthChargeClass(Word self) { return callVia<Object_10*>(k3_008FF4A0, game::exe::fn::weapons::BSP_GunBot_ConstructDepthChargeClass, self); }
inline s32 SlotCounter_Increment(Word self, Word a1) { return callVia<s32>(k3_00905300, game::exe::fn::other::BSP_SlotCounter_Increment, self, {a1}); }
inline s32 Entity_FindAncestorOfKind(Word self, Word a1) { return callVia<s32>(k3_00922E90, game::exe::fn::other::BSP_Entity_FindAncestorOfKind, self, {a1}); }
}
}
