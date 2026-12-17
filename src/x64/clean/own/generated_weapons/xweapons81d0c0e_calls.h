// xweapons81d0c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons81d0c0e_types.h"

namespace game::xweapons81d0c0e {
constexpr u32 kTable_GunShotCommand = game::exe::vtable::FlakOrder;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D037BC;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CF9324;   // table of functions
constexpr u32 kText_cruiseIsHeading = game::exe::var::text::cruiseIsHeading;   // "cruiseIsHeading"
constexpr u32 kText_cruiseSteerOrHeading = game::exe::var::text::cruiseSteerOrHeading;   // "cruiseSteerOrHeading"
constexpr u32 kText_cruiseThrust = game::exe::var::text::cruiseThrust;   // "cruiseThrust"
constexpr u32 kText_landCollisionAvoidance = game::exe::var::text::landCollisionAvoidance;   // "landCollisionAvoidance"
constexpr u32 kText_shipCollisionAvoidance = game::exe::var::text::shipCollisionAvoidance;   // "shipCollisionAvoidance"
constexpr u32 kText_torpedoAvoidance = game::exe::var::text::torpedoAvoidance;   // "torpedoAvoidance"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 SessionMessage_BOMB_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006E0D20, game::exe::fn::weapons::BSP_SessionMessage_BOMB_CREATE_Construct, self, {a1, a2, a3}); }
inline s32 Gun_SelectFireMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0072D5B0, game::exe::fn::gun::selectMode, self, {a1, a2}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline u32 function_80F110(Word self) { return callVia<u32>(k3_0080F110, game::exe::fn::other::fn_80F110, self); }
inline s32 STL_UninitializedCopy8(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00815340, game::exe::fn::app::STL_UninitializedCopy8_00815340, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_81CB10() { return callVia<s32>(k3_0081CB10, game::exe::fn::weapons::fn_81CB10, 0); }
inline s32 ShipWeaponDirector_Destruct(Word self) { return callVia<s32>(k3_00835F10, game::exe::fn::weapons::BSP_ShipWeaponDirector_Destruct, self); }
inline s32 WeaponDirector_VisitProperties(Word self, Word a1) { return callVia<s32>(k3_008360C0, game::exe::fn::weapons::BSP_WeaponDirector_VisitProperties, self, {a1}); }
inline TorpedoCreateMessage* TorpedoCreateMessage_Construct(Word self, Word a1, Word a2) { return callVia<TorpedoCreateMessage*>(k3_00855CC0, game::exe::fn::weapons::BSP_TorpedoCreateMessage_Construct, self, {a1, a2}); }
inline s32 TurningGun_SetAnglesImmediate(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0085B0F0, game::exe::fn::turningGun::setAngles, self, {a1, a2, a3, a4}); }
}
}
