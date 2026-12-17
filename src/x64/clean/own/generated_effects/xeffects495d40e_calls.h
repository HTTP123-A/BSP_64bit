// xeffects495d40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects495d40e_types.h"

namespace game::xeffects495d40e {
constexpr u32 kTable_PlaneDebrisSpawner = game::exe::var::rdata::rdata_CE6830;   // table of functions
constexpr u32 kTable_PlaneDebrisSpawner_ = game::exe::var::rdata::rdata_CE65E8;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_DeviceExplosionChanceDistMul = game::exe::var::text::DeviceExplosionChanceDistMul;   // "DeviceExplosionChanceDistMul"
constexpr u32 kText_DeviceExplosionChanceDistRange = game::exe::var::text::DeviceExplosionChanceDistRange;   // "DeviceExplosionChanceDistRange"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E186E8 = global<s32>(game::exe::var::data::data_E186E8);
inline float& g_E186F4 = global<float>(game::exe::var::data::data_E186F4);
inline float& g_E186F8 = global<float>(game::exe::var::data::data_E186F8);
inline s32& g_E1874C = global<s32>(game::exe::var::data::data_E1874C);
inline s32& g_E18750 = global<s32>(game::exe::var::data::data_E18750);
inline s32& g_E18754 = global<s32>(game::exe::var::data::data_E18754);
inline s32& g_E18758 = global<s32>(game::exe::var::data::data_E18758);
inline Ref<Ref<Object_15>>& g_E18760 = global<Ref<Ref<Object_15>>>(game::exe::var::data::data_E18760);
inline s32& g_E18764 = global<s32>(game::exe::var::data::data_E18764);
inline float& g_E187C8 = global<float>(game::exe::var::data::data_E187C8);
inline float& g_E187CC = global<float>(game::exe::var::data::data_E187CC);
inline float& g_E187D0 = global<float>(game::exe::var::data::data_E187D0);
inline float& g_E187D4 = global<float>(game::exe::var::data::data_E187D4);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool Unit_UsesSmallTurnRollLimit(Word self) { return callVia<bool>(k3_0047B880, game::exe::fn::planes::turnsWell, self); }
inline s32 Record54_CopyAssign(Word self, Word a1) { return callVia<s32>(k3_0047F930, game::exe::fn::other::BSP_Record54_CopyAssign_0047F930, self, {a1}); }
inline s32 function_48E100(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0048E100, game::exe::fn::effects::fn_48E100, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00492210, game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, self, {a1, a2}); }
inline s32 STL_Vector_InsertN_Record54(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00493770, game::exe::fn::other::STL_Vector_InsertN_Record54_00493770, self, {a1, a2, a3, a4}); }
inline s32 ListChildNode_Construct(Word self, Word a1) { return callVia<s32>(k3_00496920, game::exe::fn::other::BSP_ListChildNode_Construct, self, {a1}); }
inline PlaneDebrisSpawner* PlaneDebrisSpawner_Construct(Word self, Word a1, Word a2) { return callVia<PlaneDebrisSpawner*>(k3_00498E60, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Construct, self, {a1, a2}); }
inline s32 ShipExplosion_ReadPartsTable(Word self, Word edx_) { return callRegistersVia<s32>(k3_004AED50, game::exe::fn::ships::BSP_ShipExplosion_ReadPartsTable, self, edx_); }
inline s32 Wreck_Destruct(Word self) { return callVia<s32>(k3_004B2590, game::exe::fn::other::BSP_Wreck_Destruct, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
