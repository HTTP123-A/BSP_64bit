// xscene4e7ef0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4e7ef0e_types.h"

namespace game::xscene4e7ef0e {
constexpr u32 kTable_Entity5B = 0xCE8BD0;   // table of functions
constexpr u32 kTable_Entity5B_ = 0xCE8BB4;   // table of functions
constexpr u32 kTable_Entity5B__ = 0xCE8BAC;   // table of functions
constexpr u32 kTable_Entity5B___ = 0xCE8BA8;   // table of functions
constexpr u32 kText_AlliedList = 0xCE56C4;   // "AlliedList"
constexpr u32 kText_Catapult_LaunchedClass = 0xCE9258;   // ".Catapult.LaunchedClass"
constexpr u32 kText_ClassId = 0xCE6920;   // "ClassId"
constexpr u32 kText_ClassName = 0xCE6930;   // "ClassName"
constexpr u32 kText_Count = 0xCE5710;   // "Count"
constexpr u32 kText_HierarchyMatrix = 0xCEA008;   // "HierarchyMatrix"
constexpr u32 kText_HierarchyParent = 0xCEA018;   // "HierarchyParent"
constexpr u32 kText_Icon = 0xCE8EC8;   // "Icon"
constexpr u32 kText_JapanList = 0xCE56D0;   // "JapanList"
constexpr u32 kText_LaunchClassID = 0xCE9270;   // "LaunchClassID"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_Num = 0xCE8B94;   // "Num"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_Race = 0xCE8EE0;   // "Race"
constexpr u32 kText_SetHierarchy = 0xCEA028;   // "SetHierarchy"
constexpr u32 kText_Stock_d = 0xCE56DC;   // "Stock %d"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_VehicleClass = 0xCE9248;   // "VehicleClass."
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_9>* const table_E082EC = &global<Ref<Object_9>>(0xE082EC);
inline Ref<SceneEntity>& g_E18680 = global<Ref<SceneEntity>>(0xE18680);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline ScenePropertyBag* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<ScenePropertyBag*>(k3_00B66380, 0xB66380, self, {a1}); }
inline ScenePropertyBag* LuaObject_Destruct(Word self, Word eax_) { return callWith<ScenePropertyBag*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline LuaReference* LuaObject_ResolveDotPath(Word self, Word a1, Word a2, Word a3) { return call<LuaReference*>(0xB68D70, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Path* operator_new(Word a1) { return call<Path*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 EnumNodePool_Return14h(Word self, Word a1) { return call<s32>(0x43B0A0, self, {a1}); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, 0x467310, 0, {Word(a)...}); }
inline Object_28* SceneClassMap_FindNode(Word self, Word a1, Word a2) { return call<Object_28*>(0x468FB0, self, {a1, a2}); }
inline s32 SceneEntity_RegisterHiddenStockUnit(Word self, Word a1) { return callVia<s32>(k3_0046BE90, 0x46BE90, self, {a1}); }
inline Object_25* Path_Construct(Word self, Word a1) { return callVia<Object_25*>(k3_0047B660, 0x47B660, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 FrameJobPool_GetSingleton(Word self) { return call<s32>(0x4C1130, self); }
inline String* EnumNodePool_Allocate14h(Word self) { return callVia<String*>(k3_004E7C00, 0x4E7C00, self); }
inline s32 SceneUnit_RegisterLaunchStock(Word self, Word ebx_) { return callWith<s32>(0x4E96D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneClassMap_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_004EE1A0, 0x4EE1A0, self, {a1, a2}); }
inline bool ScenePropertyBag_RemoveRecord(Word self, Word a1) { return callVia<bool>(k3_004F01F0, 0x4F01F0, self, {a1}); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4F03C0, self, edx_, {a1}); }
inline s32 EntityNetworkId_FromNameStub(Word a1, Word a2) { return callVia<s32>(k3_006AF3D0, 0x6AF3D0, 0, {a1, a2}); }
inline s32 UnitTickElement_Destruct(Word self) { return call<s32>(0x875490, self); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 ScenePropertyBag_AddMatrixAsFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17) { return callVia<s32>(k3_008F3880, 0x8F3880, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17}); }
inline s32 ScenePropertyBag_AddBoolProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3940, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddReferenceProperty(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008F3AC0, 0x8F3AC0, self, {a1, a2, a3, a4}); }
inline Object_31* EntityFullPathName(Word self, Word edx_) { return callRegistersVia<Object_31*>(k3_00926420, 0x926420, self, edx_); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, 0x928630, self, {a1, a2}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(0x9287B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 VehicleClass_MarkPartyRequired(Word self, Word edx_) { return callRegistersVia<s32>(k3_0095BA60, 0x95BA60, self, edx_); }
}
}
