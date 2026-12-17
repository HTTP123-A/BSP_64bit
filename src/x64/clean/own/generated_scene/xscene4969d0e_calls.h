// xscene4969d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4969d0e_types.h"

namespace game::xscene4969d0e {
constexpr u32 kTable_PointAnnouncement = game::exe::var::rdata::rdata_CE6850;   // table of functions
constexpr u32 kTable_SceneProxy = game::exe::var::rdata::rdata_CE6660;   // table of functions
constexpr u32 kTable_TrafficCellTree = game::exe::var::rdata::rdata_CE6860;   // table of functions
constexpr u32 kTable_TrafficManager = game::exe::var::rdata::rdata_CE68D0;   // table of functions
constexpr u32 kText_AnimClassName = game::exe::var::text::AnimClassName;   // "AnimClassName"
constexpr u32 kText_HP = game::exe::var::text::HP;   // "HP"
constexpr u32 kText_LandVehicleclasses = game::exe::var::text::LandVehicleclasses;   // "LandVehicleclasses"
constexpr u32 kText_Position = game::exe::var::text::Position;   // "Position"
constexpr u32 kText_SoldierTypes = game::exe::var::text::SoldierTypes;   // "SoldierTypes"
constexpr u32 kText_anims = game::exe::var::text::anims;   // "anims"
constexpr u32 kText_columnDev = game::exe::var::text::columnDev;   // "columnDev"
constexpr u32 kText_columnGap = game::exe::var::text::columnGap;   // "columnGap"
constexpr u32 kText_columns = game::exe::var::text::columns;   // "columns"
constexpr u32 kText_cyclic = game::exe::var::text::cyclic;   // "cyclic"
constexpr u32 kText_endPt = game::exe::var::text::endPt;   // "endPt"
constexpr u32 kText_randomFactor = game::exe::var::text::randomFactor;   // "randomFactor"
constexpr u32 kText_rowCount = game::exe::var::text::rowCount;   // "rowCount"
constexpr u32 kText_rowDev = game::exe::var::text::rowDev;   // "rowDev"
constexpr u32 kText_rowGap = game::exe::var::text::rowGap;   // "rowGap"
constexpr u32 kText_speed = game::exe::var::text::speed;   // "speed"
constexpr u32 kText_startPt = game::exe::var::text::startPt;   // "startPt"
constexpr u32 kText_tempID = game::exe::var::text::tempID;   // "tempID"
constexpr u32 kText_templates = game::exe::var::text::templates;   // "templates"
inline Ref<EnumTable>& g_E1867C = global<Ref<EnumTable>>(game::exe::var::data::data_E1867C);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline char* NativeString_Assign(Word self, Word a1) { return callVia<char*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00444B10, game::exe::fn::stl::stringScalarTreeEraseRangeN1C, self, {a1, a2, a3, a4, a5}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, self, {a1}); }
inline Object_15* AnimClass_GetOrCreate(Word self) { return callVia<Object_15*>(k3_004722D0, game::exe::fn::models::BSP_AnimClass_GetOrCreate, self); }
inline bool ScenePropertyBag_IteratorNext(Word self) { return callVia<bool>(k3_0047E480, game::exe::fn::other::BSP_ScenePropertyBag_IteratorNext, self); }
inline s32 ScenePropertyBag_IteratorBegin(Word self) { return callVia<s32>(k3_00480690, game::exe::fn::other::BSP_ScenePropertyBag_IteratorBegin, self); }
inline s32 QuadTree_CollectNodes(Word self, Word a1, Word a2) { return callVia<s32>(k3_00484AE0, game::exe::fn::other::BSP_QuadTree_CollectNodes, self, {a1, a2}); }
inline s32 ScenePropertyBag_IteratorKeyCString(Word self) { return callVia<s32>(k3_00484D20, game::exe::fn::other::BSP_ScenePropertyBag_IteratorKeyCString, self); }
inline Object_7* function_4857F0(Word a1, Word a2, Word a3) { return callVia<Object_7*>(k3_004857F0, game::exe::fn::shared::makeValueNode, 0, {a1, a2, a3}); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, game::exe::fn::other::BSP_ListNode_Destruct, self); }
inline s32 EnumSymbol_ReadWord(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_EnumSymbol_ReadWord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool EnumSymbol_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_EnumSymbol_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline EnumSymbol* EnumTable_ReadWord(Word self, Word ebx_, Word a1) { return callWith<EnumSymbol*>(game::exe::fn::other::BSP_EnumTable_ReadWord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_ScenePropertyBag_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_48FC80(Word self, Word a1) { return callVia<s32>(k3_0048FC80, game::exe::fn::other::valueListGrow, self, {a1}); }
inline s32 function_4906D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004906D0, game::exe::fn::other::fn_4906D0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4914A0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004914A0, game::exe::fn::scene::fn_4914A0, self, edx_, {a1, a2}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00492A00, game::exe::fn::other::fn_492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_493D50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00493D50, game::exe::fn::other::fn_493D50, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4958C0(Word self, Word a1, Word a2) { return callVia<s32>(k3_004958C0, game::exe::fn::other::fn_4958C0, self, {a1, a2}); }
inline Object_20* STL_Tree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_20*>(k3_00495F00, game::exe::fn::other::STL_Tree_InsertHint_00495F00, self, {a1, a2, a3, a4}); }
inline s32 function_496390(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00496390, game::exe::fn::other::fn_496390, self, {a1, a2, a3, a4, a5}); }
inline s32 ListChildNode_Construct(Word self, Word a1) { return callVia<s32>(k3_00496920, game::exe::fn::other::BSP_ListChildNode_Construct, self, {a1}); }
inline TempAddedAnim* TempAddedAnim_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<TempAddedAnim*>(k3_00498D60, game::exe::fn::models::BSP_TempAddedAnim_Construct, self, {a1, a2, a3}); }
inline float* function_499030(Word self, Word a1) { return callVia<float*>(k3_00499030, game::exe::fn::shared::fn_499030, self, {a1}); }
inline s32 function_499B90(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00499B90, game::exe::fn::other::fn_499B90, self, {a1, a2, a3, a4, a5}); }
inline s32 function_49A230(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049A230, game::exe::fn::other::fn_49A230, self, {a1, a2, a3, a4, a5}); }
inline Ref<TempAddedAnim>* function_49CB60(Word self, Word a1) { return callVia<Ref<TempAddedAnim>*>(k3_0049CB60, game::exe::fn::other::fn_49CB60, self, {a1}); }
inline s32 TrafficManager_RebuildLayers(Word self) { return callVia<s32>(k3_0049E560, game::exe::fn::other::BSP_TrafficManager_RebuildLayers, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, self); }
inline char* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<char*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline Object_31* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_31*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
