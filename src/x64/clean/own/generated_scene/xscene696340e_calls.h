// xscene696340e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene696340e_types.h"

namespace game::xscene696340e {
constexpr u32 kFunction_ObserverEndpoint_InvokeCallbackSlot08 = game::exe::fn::other::BSP_ObserverEndpoint_InvokeCallbackSlot08;
constexpr u32 kTable_MissionEntityNameMap = game::exe::var::rdata::rdata_CF82BC;   // table of functions
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(game::exe::var::theGame);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_19>& g_F89A54 = global<Ref<Object_19>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_18>& g_F89AA8 = global<Ref<Object_18>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaObject_SetLightUserdataAtIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B66620, game::exe::fn::mission::setUserdataAtIndex, self, {a1, a2}); }
inline SizedStoragePool* LuaObject_SetLightUserdata(Word self, Word a1, Word a2) { return callVia<SizedStoragePool*>(k3_00B67530, game::exe::fn::mission::setUserdataAtName, self, {a1, a2}); }
inline SizedStoragePool* LuaObject_Destruct(Word self, Word eax_) { return callWith<SizedStoragePool*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<SizedStoragePool*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 LandingTroopManager_RemoveShip(Word self, Word a1, Word a2) { return callVia<s32>(k3_00491E70, game::exe::fn::planes::BSP_LandingTroopManager_RemoveShip, self, {a1, a2}); }
inline Object_22* STL_WarningTree28_AllocateBlankNode() { return callVia<Object_22*>(k3_005826B0, game::exe::fn::other::STL_WarningTree28_AllocateBlankNode_005826b0, 0); }
inline s32 STL_NativeStringIntTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058D860, game::exe::fn::stl::nativeStringIntTreeEraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 ObserverEdges_DispatchSchedule(Word self, Word edx_) { return callRegistersVia<s32>(k3_00695F90, game::exe::fn::other::BSP_ObserverEdges_DispatchSchedule, self, edx_); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline EntityPose* EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<EntityPose*>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
}
}
