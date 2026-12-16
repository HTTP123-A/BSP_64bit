// xscene4969d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4969d0e_types.h"

namespace game::xscene4969d0e {
constexpr u32 kTable_PointAnnouncement = 0xCE6850;   // table of functions
constexpr u32 kTable_SceneProxy = 0xCE6660;   // table of functions
constexpr u32 kTable_TrafficCellTree = 0xCE6860;   // table of functions
constexpr u32 kTable_TrafficManager = 0xCE68D0;   // table of functions
constexpr u32 kText_AnimClassName = 0xCE68C0;   // "AnimClassName"
constexpr u32 kText_HP = 0xCE6750;   // "HP"
constexpr u32 kText_LandVehicleclasses = 0xCE6710;   // "LandVehicleclasses"
constexpr u32 kText_Position = 0xCE68B4;   // "Position"
constexpr u32 kText_SoldierTypes = 0xCE6700;   // "SoldierTypes"
constexpr u32 kText_anims = 0xCE66EC;   // "anims"
constexpr u32 kText_columnDev = 0xCE6724;   // "columnDev"
constexpr u32 kText_columnGap = 0xCE6754;   // "columnGap"
constexpr u32 kText_columns = 0xCE6768;   // "columns"
constexpr u32 kText_cyclic = 0xCE677C;   // "cyclic"
constexpr u32 kText_endPt = 0xCE6784;   // "endPt"
constexpr u32 kText_randomFactor = 0xCE6738;   // "randomFactor"
constexpr u32 kText_rowCount = 0xCE6770;   // "rowCount"
constexpr u32 kText_rowDev = 0xCE6730;   // "rowDev"
constexpr u32 kText_rowGap = 0xCE6760;   // "rowGap"
constexpr u32 kText_speed = 0xCE6748;   // "speed"
constexpr u32 kText_startPt = 0xCE678C;   // "startPt"
constexpr u32 kText_tempID = 0xCE68AC;   // "tempID"
constexpr u32 kText_templates = 0xCE66F4;   // "templates"
inline Ref<EnumTable>& g_E1867C = global<Ref<EnumTable>>(0xE1867C);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline char* NativeString_Assign(Word self, Word a1) { return callVia<char*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x444B10, self, {a1, a2, a3, a4, a5}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, 0x444BE0, self, {a1}); }
inline Object_15* AnimClass_GetOrCreate(Word self) { return callVia<Object_15*>(k3_004722D0, 0x4722D0, self); }
inline bool ScenePropertyBag_IteratorNext(Word self) { return call<bool>(0x47E480, self); }
inline s32 ScenePropertyBag_IteratorBegin(Word self) { return call<s32>(0x480690, self); }
inline s32 QuadTree_CollectNodes(Word self, Word a1, Word a2) { return callVia<s32>(k3_00484AE0, 0x484AE0, self, {a1, a2}); }
inline s32 ScenePropertyBag_IteratorKeyCString(Word self) { return call<s32>(0x484D20, self); }
inline Object_7* function_4857F0(Word a1, Word a2, Word a3) { return call<Object_7*>(0x4857F0, 0, {a1, a2, a3}); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, 0x489DD0, self); }
inline s32 EnumSymbol_ReadWord(Word self, Word ebx_, Word a1) { return callWith<s32>(0x48E840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool EnumSymbol_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(0x48E8D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline EnumSymbol* EnumTable_ReadWord(Word self, Word ebx_, Word a1) { return callWith<EnumSymbol*>(0x48E960, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(0x48E9F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_48FC80(Word self, Word a1) { return call<s32>(0x48FC80, self, {a1}); }
inline s32 function_4906D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4906D0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4914A0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4914A0, self, edx_, {a1, a2}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_493D50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x493D50, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4958C0(Word self, Word a1, Word a2) { return call<s32>(0x4958C0, self, {a1, a2}); }
inline Object_20* STL_Tree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_20*>(0x495F00, self, {a1, a2, a3, a4}); }
inline s32 function_496390(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x496390, self, {a1, a2, a3, a4, a5}); }
inline s32 ListChildNode_Construct(Word self, Word a1) { return callVia<s32>(k3_00496920, 0x496920, self, {a1}); }
inline TempAddedAnim* TempAddedAnim_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<TempAddedAnim*>(k3_00498D60, 0x498D60, self, {a1, a2, a3}); }
inline float* function_499030(Word self, Word a1) { return callVia<float*>(k3_00499030, 0x499030, self, {a1}); }
inline s32 function_499B90(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x499B90, self, {a1, a2, a3, a4, a5}); }
inline s32 function_49A230(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x49A230, self, {a1, a2, a3, a4, a5}); }
inline Ref<TempAddedAnim>* function_49CB60(Word self, Word a1) { return call<Ref<TempAddedAnim>*>(0x49CB60, self, {a1}); }
inline s32 TrafficManager_RebuildLayers(Word self) { return call<s32>(0x49E560, self); }
inline s32 SoldierClass_GetOrLoad(Word self) { return callVia<s32>(k3_004B1400, 0x4B1400, self); }
inline char* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<char*>(k3_00888760, 0x888760, self, edx_); }
inline Object_31* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_31*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
