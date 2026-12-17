// xscene4e7ef0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4e7ef0e_types.h"

namespace game::xscene4e7ef0e {
constexpr u32 kTable_Entity5B = game::exe::vtable::Entity5B;   // table of functions
constexpr u32 kTable_Entity5B_ = game::exe::vtable::Entity5B2;   // table of functions
constexpr u32 kTable_Entity5B__ = game::exe::vtable::Entity5B3;   // table of functions
constexpr u32 kTable_Entity5B___ = game::exe::vtable::Entity5B4;   // table of functions
constexpr u32 kText_AlliedList = game::exe::var::text::AlliedList;   // "AlliedList"
constexpr u32 kText_Catapult_LaunchedClass = game::exe::var::text::Catapult_LaunchedClass;   // ".Catapult.LaunchedClass"
constexpr u32 kText_ClassId = game::exe::var::text::ClassId;   // "ClassId"
constexpr u32 kText_ClassName = game::exe::var::text::ClassName;   // "ClassName"
constexpr u32 kText_Count = game::exe::var::text::Count;   // "Count"
constexpr u32 kText_HierarchyMatrix = game::exe::var::text::HierarchyMatrix;   // "HierarchyMatrix"
constexpr u32 kText_HierarchyParent = game::exe::var::text::HierarchyParent;   // "HierarchyParent"
constexpr u32 kText_Icon = game::exe::var::text::Icon_CE8EC8;   // "Icon"
constexpr u32 kText_JapanList = game::exe::var::text::JapanList;   // "JapanList"
constexpr u32 kText_LaunchClassID = game::exe::var::text::LaunchClassID;   // "LaunchClassID"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_Num = game::exe::var::text::Num;   // "Num"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_Race = game::exe::var::planes::nameRace;   // "Race"
constexpr u32 kText_SetHierarchy = game::exe::var::text::SetHierarchy;   // "SetHierarchy"
constexpr u32 kText_Stock_d = game::exe::var::text::Stock_d;   // "Stock %d"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass_CE9248;   // "VehicleClass."
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_9>* const table_E082EC = &global<Ref<Object_9>>(game::exe::var::data::data_E082EC);
inline Ref<SceneEntity>& g_E18680 = global<Ref<SceneEntity>>(game::exe::var::mission::unitStock);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline ScenePropertyBag* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<ScenePropertyBag*>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline ScenePropertyBag* LuaObject_Destruct(Word self, Word eax_) { return callWith<ScenePropertyBag*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline LuaReference* LuaObject_ResolveDotPath(Word self, Word a1, Word a2, Word a3) { return callVia<LuaReference*>(k3_00B68D70, game::exe::fn::script::BSP_LuaObject_ResolveDotPath, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Path* operator_new(Word a1) { return call<Path*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 EnumNodePool_Return14h(Word self, Word a1) { return callVia<s32>(k3_0043B0A0, game::exe::fn::other::BSP_EnumNodePool_Return14h, self, {a1}); }
template <class... A> s32 FormatToBuffer32(A... a) { return callVia<s32>(k3_00467310, game::exe::fn::other::BSP_FormatToBuffer32, 0, {Word(a)...}); }
inline Object_28* SceneClassMap_FindNode(Word self, Word a1, Word a2) { return callVia<Object_28*>(k3_00468FB0, game::exe::fn::other::BSP_SceneClassMap_FindNode, self, {a1, a2}); }
inline s32 SceneEntity_RegisterHiddenStockUnit(Word self, Word a1) { return callVia<s32>(k3_0046BE90, game::exe::fn::mission::addToStock, self, {a1}); }
inline Object_25* Path_Construct(Word self, Word a1) { return callVia<Object_25*>(k3_0047B660, game::exe::fn::other::BSP_Path_Construct, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 FrameJobPool_GetSingleton(Word self) { return callVia<s32>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
inline String* EnumNodePool_Allocate14h(Word self) { return callVia<String*>(k3_004E7C00, game::exe::fn::other::BSP_EnumNodePool_Allocate14h, self); }
inline s32 SceneUnit_RegisterLaunchStock(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_SceneUnit_RegisterLaunchStock, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneClassMap_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_004EE1A0, game::exe::fn::other::BSP_SceneClassMap_Insert, self, {a1, a2}); }
inline bool ScenePropertyBag_RemoveRecord(Word self, Word a1) { return callVia<bool>(k3_004F01F0, game::exe::fn::other::BSP_ScenePropertyBag_RemoveRecord, self, {a1}); }
inline s32 SceneUnit_DeferHierarchyToProperties(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004F03C0, game::exe::fn::models::BSP_SceneUnit_DeferHierarchyToProperties, self, edx_, {a1}); }
inline s32 EntityNetworkId_FromNameStub(Word a1, Word a2) { return callVia<s32>(k3_006AF3D0, game::exe::fn::units::numberForName, 0, {a1, a2}); }
inline s32 UnitTickElement_Destruct(Word self) { return callVia<s32>(k3_00875490, game::exe::fn::other::BSP_UnitTickElement_Destruct, self); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 ScenePropertyBag_AddMatrixAsFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17) { return callVia<s32>(k3_008F3880, game::exe::fn::other::BSP_ScenePropertyBag_AddMatrixAsFloatArray, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17}); }
inline s32 ScenePropertyBag_AddBoolProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3940, game::exe::fn::other::BSP_ScenePropertyBag_AddBoolProperty, self, {a1, a2}); }
inline s32 ScenePropertyBag_AddReferenceProperty(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008F3AC0, game::exe::fn::planes::addReference, self, {a1, a2, a3, a4}); }
inline Object_31* EntityFullPathName(Word self, Word edx_) { return callRegistersVia<Object_31*>(k3_00926420, game::exe::fn::planes::pathOfUnit, self, edx_); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, game::exe::fn::units::constructEntity, self, {a1, a2}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::units::endEntity, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 VehicleClass_MarkPartyRequired(Word self, Word edx_) { return callRegistersVia<s32>(k3_0095BA60, game::exe::fn::mission::needUnitClass, self, edx_); }
}
}
