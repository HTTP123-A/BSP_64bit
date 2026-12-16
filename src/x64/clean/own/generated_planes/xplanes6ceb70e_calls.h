// xplanes6ceb70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6ceb70e_types.h"

namespace game::xplanes6ceb70e {
constexpr u32 kTable_AirField = 0xCF8C08;   // table of functions
constexpr u32 kTable_AirFieldSite = 0xCF89F8;   // table of functions
constexpr u32 kTable_AirField_ = 0xCF8BEC;   // table of functions
constexpr u32 kTable_AirField__ = 0xCF8BE4;   // table of functions
constexpr u32 kTable_AirField___ = 0xCF8BE0;   // table of functions
constexpr u32 kTable_AirField____ = 0xCF8BD8;   // table of functions
constexpr u32 kTable_AirField_____ = 0xCF8BC0;   // table of functions
constexpr u32 kTable_AirField______ = 0xCF8BBC;   // table of functions
constexpr u32 kTable_AirField_______ = 0xCF8BA0;   // table of functions
constexpr u32 kTable_AirOpsSite = 0xCF8948;   // table of functions
constexpr u32 kTable_AirOpsSite_ = 0xCF899C;   // table of functions
constexpr u32 kTable_MotherShipSite = 0xCF89B4;   // table of functions
constexpr u32 kText_RunwayLength = 0xCF8AD8;   // "RunwayLength"
constexpr u32 kText_RunwayWidth = 0xCF8AE8;   // "RunwayWidth"
constexpr u32 kText_eN = 0xCE89E8;   // "`eN"
constexpr u32 kText_eN_ = 0xCF8B18;   // "`eN"
constexpr u32 kText_lastLandingTime = 0xCF89D8;   // "lastLandingTime"
constexpr u32 kText_planes = 0xCF8880;   // "planes"
constexpr u32 kText_readyPlane = 0xCF89E8;   // "readyPlane"
inline Ref<Object_23>& g_E188A8 = global<Ref<Object_23>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 SpatialIndex_DetachNode(Word self, Word a1) { return callVia<s32>(k3_0098A500, 0x98A500, self, {a1}); }
inline s32 SpatialNode_UnionShapeBounds(Word self) { return call<s32>(0x98B7D0, self); }
inline s32 SpatialIndex_AttachNode(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0098BA10, 0x98BA10, self, {a1, a2, a3, a4}); }
inline Object_12* operator_new(Word a1) { return call<Object_12*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
inline s32 CollisionNode_InitFields(Word self) { return callVia<s32>(k3_004E6480, 0x4E6480, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 AirOpsBlock_SetRunwayDimensions(Word self, Word a1, Word a2) { return callVia<s32>(k3_006BF0D0, 0x6BF0D0, self, {a1, a2}); }
inline s32 AirOpsBlock_CreateHolder(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C0D20, 0x6C0D20, self, {a1, a2, a3}); }
inline s32 AirOpsBlock_Destruct(Word self) { return call<s32>(0x6CA410, self); }
inline s32 AirOpsBlock_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_006CAC00, 0x6CAC00, self, {a1}); }
inline s32 AirOps_LoadFromScene(Word self, Word a1) { return call<s32>(0x6CADD0, self, {a1}); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 AirOpsSite_PushOccupant(Word self, Word a1) { return callVia<s32>(k3_006CE910, 0x6CE910, self, {a1}); }
inline s32 AirOpsSiteOccupants_OnNotify(Word self, Word a1) { return call<s32>(0x6CEFF0, self, {a1}); }
inline s32 SaveReader_ReadObserverRef(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006CF0A0, 0x6CF0A0, self, edx_, {a1, a2}); }
inline AirOpsSite* AirOpsSite_Construct(Word self) { return callVia<AirOpsSite*>(k3_006CF100, 0x6CF100, self); }
inline s32 AirFieldRunwayShape_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006D1990, 0x6D1990, self, {a1, a2, a3, a4}); }
inline AirField* AirField_Construct(Word self, Word a1) { return callVia<AirField*>(k3_006D1C20, 0x6D1C20, self, {a1}); }
inline Object_25* UnitGunneryAi_Construct(Word self) { return callVia<Object_25*>(k3_00864580, 0x864580, self); }
inline Object_19* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_19*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 PropertyBag_GetSkill(Word self) { return callVia<s32>(k3_00927A80, 0x927A80, self); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, 0x9553D0, self, {a1}); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return call<s32>(0x955420, self); }
inline s32 UnitGameObject_Destruct(Word self) { return callVia<s32>(k3_00959940, 0x959940, self); }
inline s32 UnitGameObject_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0095CC90, 0x95CC90, self, {a1, a2}); }
}
}
