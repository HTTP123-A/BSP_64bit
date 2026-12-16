// xships8206f0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships8206f0f_types.h"

namespace game::xships8206f0f {
constexpr u32 kText_CommandBuilding = 0xCE5870;   // "CommandBuilding"
constexpr u32 kText_LandingCommanderPlayer = 0xCFFC94;   // "LandingCommanderPlayer"
constexpr u32 kText_LandingPoint = 0xCE9238;   // "LandingPoint"
constexpr u32 kText_LandingShip = 0xCEB7BC;   // "LandingShip"
constexpr u32 kText_OwnerPlayer = 0xCF882C;   // "OwnerPlayer"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_Race = 0xCE8EE0;   // "Race"
constexpr u32 kText_Skill = 0xCF8838;   // "Skill"
constexpr u32 kText_SpawnPhase = 0xCFFCAC;   // "SpawnPhase"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
inline float& g_E0B68C = global<float>(0xE0B68C);
inline float& g_E0B690 = global<float>(0xE0B690);
inline float& g_E0B694 = global<float>(0xE0B694);
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(0xE188A8);
namespace exe {
inline Object_25* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<Object_25*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_22* operator_new(Word a1) { return call<Object_22*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline float Segment2f_SegmentDistance(Word self, Word edx_, Word a1, Word a2) { return callFloatRegistersVia(k3_004F49F0, 0x4F49F0, self, edx_, {a1, a2}); }
inline s32 BuildingPad_SetOccupant(Word self, Word a1) { return callVia<s32>(k3_006AC490, 0x6AC490, self, {a1}); }
inline s32 Object764_EnterCriticalSection(Word self) { return callVia<s32>(k3_006F1EE0, 0x6F1EE0, self); }
inline s32 Object764_LeaveCriticalSection(Word self) { return callVia<s32>(k3_006F1F00, 0x6F1F00, self); }
inline s32 CommandBuilding_TakeLandingPad(Word self, Word a1) { return callVia<s32>(k3_006F2A50, 0x6F2A50, self, {a1}); }
inline s32 CommandBuilding_FindNearestLandingSite(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x6F2C30, self, edx_, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, 0x74D190, self, {a1}); }
inline s32 PointsArray_PushBack(Word self, Word a1) { return callVia<s32>(k3_0074D450, 0x74D450, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 FloatArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_008153E0, 0x8153E0, self, {a1}); }
inline s32 FloatArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00818030, 0x818030, self, {a1}); }
inline s32 function_81DAC0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x81DAC0, self, {a1, a2, a3, a4}); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3710, self, {a1, a2}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, 0x8F41A0, self, {a1}); }
inline s32 ScenePropertyBag_DestroyOwnedRecords(Word self) { return callVia<s32>(k3_008F5410, 0x8F5410, self); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(0x903860, self, {a1, a2}); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, 0x922E20, self, {a1}); }
}
}
