// xships6ffa40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6ffa40e_types.h"

namespace game::xships6ffa40e {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_AutoAttackTarget = 0xCF87EC;   // "AutoAttackTarget"
constexpr u32 kText_DummyObjectID = 0xCFC840;   // "DummyObjectID"
constexpr u32 kText_FireStance = 0xCFC850;   // "FireStance"
constexpr u32 kText_Invincible = 0xCF8800;   // "Invincible"
constexpr u32 kText_OwnerPlayer = 0xCF882C;   // "OwnerPlayer"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_Race = 0xCE8EE0;   // "Race"
constexpr u32 kText_Skill = 0xCF8838;   // "Skill"
constexpr u32 kText_StartSpeed = 0xCFCCFC;   // "StartSpeed"
constexpr u32 kText_TargetDive = 0xCFCCF0;   // "TargetDive"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_Vel3D = 0xCFC85C;   // "Vel3D"
inline Ref<BSP>& g_E188A8 = global<Ref<BSP>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Object_11* SceneUnit_CreateSubmarineGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_11*>(0x4F05F0, 0, edx_, {a1, a2, a3, a4}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 BombProjectile_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_006E1300, 0x6E1300, self, {a1}); }
inline s32 SessionMessage_VEHICLE_ADD_LAUNCHED_Construct(Word self, Word a1) { return callVia<s32>(k3_006EB9C0, 0x6EB9C0, self, {a1}); }
inline s32 ObserverMember_SetTarget(Word self, Word a1) { return call<s32>(0x6FF7C0, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3710, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddFloatProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3770, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddVector3PropertyXYZ(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8F37E0, self, {a1, a2, a3, a4}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, 0x8F41A0, self, {a1}); }
inline BSP* ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<BSP*>(k3_008F5410, 0x8F5410, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, 0x922E20, self, {a1}); }
inline BSP* EntityAncestor(Word self, Word a1) { return callVia<BSP*>(k3_00923810, 0x923810, self, {a1}); }
}
}
