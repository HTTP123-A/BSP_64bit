// xscene7420b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7420b0e_types.h"

namespace game::xscene7420b0e {
constexpr u32 kText_Mv = 0xD03630;   // " Mv"
constexpr u32 kText_Path = 0xCEA738;   // "Path"
constexpr u32 kText_kemeny = 0xCFFD90;   // "kemeny"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<Object_27>& g_E19A70 = global<Ref<Object_27>>(0xE19A70);
namespace exe {
inline s32 function_A4D610(Word a1, Word a2) { return call<s32>(0xA4D610, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x467050, self, {a1, a2, a3}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline Vec3* TargetDescriptor_ResolvePosition(Word self, Word a1) { return call<Vec3*>(0x6F7DD0, self, {a1}); }
inline Object_18* GameResource_LookupNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_18*>(k3_00718870, 0x718870, self, {a1, a2}); }
inline s32 PointsArray_ReserveCapacity(Word self, Word a1) { return callVia<s32>(k3_0074D190, 0x74D190, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline Object_14* EntityOrderMessage_CommandFromOrdinal(Word self) { return callVia<Object_14*>(k3_0077A050, 0x77A050, self); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, 0x77F0E0, self); }
inline s32 Entity_PathInterfaceForKind(Word self) { return callVia<s32>(k3_007AC9D0, 0x7AC9D0, self); }
inline s32 WeaponDirector_SetFireTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00835860, 0x835860, self, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline Entity* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<Entity*>(k3_00925A90, 0x925A90, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline Object_3* PropertyBag_GetSkill(Word self) { return callVia<Object_3*>(k3_00927A80, 0x927A80, self); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return call<s32>(0x928560, self); }
inline s32 VehicleClass_BindModelData(Word self) { return call<s32>(0x95F500, self); }
}
}
