// xships8434d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships8434d0e_types.h"

namespace game::xships8434d0e {
constexpr u32 kTable_SessionMessage = 0xD035A4;   // table of functions
constexpr u32 kTable_SessionMessageA8 = 0xCF64EC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_Dive = 0xD0B6A4;   // "Dive"
constexpr u32 kText_Equipment = 0xCF69AC;   // "Equipment"
constexpr u32 kText_OwnerPlayer = 0xCF882C;   // "OwnerPlayer"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_Race = 0xCE8EE0;   // "Race"
constexpr u32 kText_ShipYardLaunch = 0xD0659C;   // "ShipYardLaunch"
constexpr u32 kText_Skill = 0xCF8838;   // "Skill"
constexpr u32 kText_State = 0xCF8818;   // "State"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_VelocitySI = 0xCF880C;   // "VelocitySI"
constexpr u32 kText_WingCount = 0xCF8840;   // "WingCount"
constexpr u32 kText_pge = 0xCF64D8;   // "pge"
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_12>& g_F89A54 = global<Ref<Object_12>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_11>& g_F89AA8 = global<Ref<Object_11>>(0xF89AA8);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline Object_8* Matrix_Copy4x4X87(Word self, Word a1) { return call<Object_8*>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Entity* SceneUnit_CreateDestroyerGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Entity*>(0x4F0520, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreateSubmarineGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Entity*>(0x4F05F0, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreateTBoatGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Entity*>(0x4F06C0, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreateLandingShipGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Entity*>(0x4F0790, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreateMotherShipGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Entity*>(0x4F0860, 0, edx_, {a1, a2, a3, a4}); }
inline Entity* SceneUnit_CreatePlaneSquadronGen(Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Entity*>(0x4F0AD0, 0, edx_, {a1, a2, a3, a4}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, 0x77C7B0, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloat(0x78CF20, self, {a1, a2}); }
inline Object_8* ScenePath_TransformPointToWorld(Word self, Word a1, Word a2) { return call<Object_8*>(0x7AF800, self, {a1, a2}); }
inline s32 function_843320(Word self, Word a1) { return callVia<s32>(k3_00843320, 0x843320, self, {a1}); }
inline Object_22* Shipyard_FindFreeLiveHangar(Word self) { return callVia<Object_22*>(k3_00844CE0, 0x844CE0, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3710, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddFloatProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3770, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddBoolProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3940, self, {a1, a2}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, 0x8F41A0, self, {a1}); }
inline s32 ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<s32>(k3_008F5410, 0x8F5410, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, 0x922E20, self, {a1}); }
inline s32 function_951F10(Word self) { return callVia<s32>(k3_00951F10, 0x951F10, self); }
}
}
