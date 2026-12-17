// xscript894c00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript894c00e_types.h"

namespace game::xscript894c00e {
constexpr u32 kText_luaMW_IsAreaEmpty_failed = game::exe::var::text::luaMW_IsAreaEmpty_failed;   // "luaMW_IsAreaEmpty failed:"
constexpr u32 kText_luaMW_RemoveAllAirBasePlanes_failed = game::exe::var::text::luaMW_RemoveAllAirBasePlanes_failed;   // "luaMW_RemoveAllAirBasePlanes failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline s32& g_F87B78 = global<s32>(game::exe::var::data::data_F87B78);
inline u8& g_F87B7C = global<u8>(game::exe::var::data::data_F87B7C);
inline s32& g_F87C28 = global<s32>(game::exe::var::data::data_F87C28);
inline u8& g_F87C2C = global<u8>(game::exe::var::data::data_F87C2C);
namespace exe {
inline bool spatial_any_ship_in_box(Word self, Word a1, Word a2) { return callVia<bool>(k3_0098B450, game::exe::fn::spatial::anyShipInBox, self, {a1, a2}); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline AirOps* LuaObject_ResultCount(Word self) { return callVia<AirOps*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaObject_PushBoolean(Word self, Word a1) { return callVia<s32>(k3_00B66450, game::exe::fn::planes::pushYesNo, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 SpatialIndex_GetSingleton(Word self) { return callVia<s32>(k3_0042E630, game::exe::fn::hit::space, self); }
inline AirOps* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<AirOps*>(k3_006BCD20, game::exe::fn::planes::airBaseOf, self, edx_); }
inline s32 AirOps_RemoveAllStock(Word self) { return callVia<s32>(k3_006C8840, game::exe::fn::airOps::removeAllStock, self); }
inline AirOps* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<AirOps*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline AirOps* ObjectHandle_FromLuaTable(Word self) { return callVia<AirOps*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
}
}
