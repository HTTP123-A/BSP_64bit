// xships6ffa40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6ffa40e_types.h"

namespace game::xships6ffa40e {
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_AutoAttackTarget = game::exe::var::planes::nameAutoAttack;   // "AutoAttackTarget"
constexpr u32 kText_DummyObjectID = game::exe::var::text::DummyObjectID;   // "DummyObjectID"
constexpr u32 kText_FireStance = game::exe::var::text::FireStance;   // "FireStance"
constexpr u32 kText_Invincible = game::exe::var::planes::nameInvincible;   // "Invincible"
constexpr u32 kText_OwnerPlayer = game::exe::var::planes::nameOwnerPlayer;   // "OwnerPlayer"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_Race = game::exe::var::planes::nameRace;   // "Race"
constexpr u32 kText_Skill = game::exe::var::planes::nameSkill;   // "Skill"
constexpr u32 kText_StartSpeed = game::exe::var::text::StartSpeed;   // "StartSpeed"
constexpr u32 kText_TargetDive = game::exe::var::text::TargetDive;   // "TargetDive"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_Vel3D = game::exe::var::text::Vel3D;   // "Vel3D"
inline Ref<BSP>& g_E188A8 = global<Ref<BSP>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_11* SceneUnit_CreateSubmarineGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_11*>(k3_004F05F0, game::exe::fn::ships::BSP_SceneUnit_CreateSubmarineGen, 0, edx_, {a1, a2, a3, a4}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 BombProjectile_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_006E1300, game::exe::fn::bomb::step, self, {a1}); }
inline s32 SessionMessage_VEHICLE_ADD_LAUNCHED_Construct(Word self, Word a1) { return callVia<s32>(k3_006EB9C0, game::exe::fn::rack::planeAddedMessage, self, {a1}); }
inline s32 ObserverMember_SetTarget(Word self, Word a1) { return callVia<s32>(k3_006FF7C0, game::exe::fn::ai::BSP_ObserverMember_SetTarget_006ff7c0, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3710, game::exe::fn::bag::addInt, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddFloatProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3770, game::exe::fn::bag::addFloat, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddVector3PropertyXYZ(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008F37E0, game::exe::fn::bag::addVector, self, {a1, a2, a3, a4}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, game::exe::fn::bag::make, self, {a1}); }
inline BSP* ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<BSP*>(k3_008F5410, game::exe::fn::bag::end, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, game::exe::fn::bag::keep, self, {a1}); }
inline BSP* EntityAncestor(Word self, Word a1) { return callVia<BSP*>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
}
}
