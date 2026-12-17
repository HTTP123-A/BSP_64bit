// xaia0b420_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia0b420_lc1g_types.h"

namespace game::xaia0b420_lc1g {
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
constexpr u32 kText__6_2f_6_2f = game::exe::var::text::n6_2f_6_2f_D21EAC;   // ":    %6.2f (%6.2f)"
constexpr u32 kText_aiVStable__s_from__s_txt = game::exe::var::text::aiVStable_s_from_s_txt;   // "aiVStable_%s_from_%s.txt"
constexpr u32 kText_all = game::exe::var::text::all;   // "all"
constexpr u32 kText_enemy = game::exe::var::text::enemy_D08E64;   // "enemy"
constexpr u32 kText_neutral = game::exe::var::text::neutral;   // "neutral"
constexpr u32 kText_s = game::exe::var::rdata::rdata_D21DB8;   // "  - %s                                                "
constexpr u32 kText_s_VS_s = game::exe::var::rdata::rdata_D21E80;   // "    %s  VS  %s \n"
constexpr u32 kText_s_s_target_weight_from = game::exe::var::rdata::rdata_D21EC0;   // "\n  %s %s target weight from: \n"
constexpr u32 kText_wt = game::exe::var::text::wt;   // "wt"
inline s32* const table_E0CD80 = &global<s32>(game::exe::var::data::data_E0CD80);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline float Ai_ClassWeightForClassId(Word self) { return callFloatVia(k3_009FDF30, game::exe::fn::ai::classWeightForClassId, self); }
inline s32 AiDebug_NameOrEmpty(Word self) { return callVia<s32>(k3_00A02010, game::exe::fn::other::BSP_AiDebug_NameOrEmpty, self); }
inline s32 function_A04B40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A04B40, game::exe::fn::AI::fn_A04B40, self, edx_, {a1}); }
inline s32 function_A07B60(Word self, Word a1) { return callVia<s32>(k3_00A07B60, game::exe::fn::AI::fn_A07B60, self, {a1}); }
inline float Ai_TargetWeight(Word self, Word edx_, Word a1, Word a2) { return callFloatRegistersVia(k3_00A08460, game::exe::fn::ai::targetWeight, self, edx_, {a1, a2}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsTable(Word self) { return callVia<u8>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline Object_10* LuaObject_Assign(Word self, Word a1) { return callVia<Object_10*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline Object_10* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF75B3(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF75B3, game::exe::fn::other::fn_BF75B3, 0, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline VehicleClass* function_BF8417(Word a1) { return callVia<VehicleClass*>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline bool function_BF924E(Word a1) { return callVia<bool>(k3_00BF924E, game::exe::fn::other::fn_BF924E, 0, {a1}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9280, game::exe::fn::other::strncpy, 0, {a1, a2, a3}); }
inline s32 function_BFB08B(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::mission::writeToFile, 0, {a1, a2, a3, a4}); }
inline s32 strcmp(Word a1, Word a2) { return callVia<s32>(k3_00C05920, game::exe::fn::other::strcmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 VehicleClassRegistry_ResizeCache(Word self, Word a1) { return callVia<s32>(k3_00437BD0, game::exe::fn::vehicleClassRegistry::resizeCache, self, {a1}); }
inline Object_12* VehicleClassRegistry_GetSingleton(Word self) { return callVia<Object_12*>(k3_00437F50, game::exe::fn::mission::unitClasses, self); }
inline Object_10* function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline AiDebug* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<AiDebug*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
