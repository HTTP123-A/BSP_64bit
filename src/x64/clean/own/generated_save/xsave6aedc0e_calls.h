// xsave6aedc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave6aedc0e_types.h"

namespace game::xsave6aedc0e {
constexpr u32 kText_ammo = game::exe::var::text::ammo;   // "ammo"
constexpr u32 kText_bombPlatform = game::exe::var::text::bombPlatform;   // "_bombPlatform"
constexpr u32 kText_dropBombs = game::exe::var::text::dropBombs;   // "dropBombs"
constexpr u32 kText_dummyTargetVehicle = game::exe::var::text::dummyTargetVehicle;   // "_dummyTargetVehicle"
constexpr u32 kText_f = game::exe::var::rdata::rdata_CF8294;   // "_f_"
constexpr u32 kText_msg = game::exe::var::text::msg;   // "msg"
constexpr u32 kText_openState = game::exe::var::text::openState;   // "openState"
constexpr u32 kText_orgAmmo = game::exe::var::text::orgAmmo;   // "orgAmmo"
constexpr u32 kText_p = game::exe::var::rdata::rdata_CF8290;   // "_p_"
constexpr u32 kText_skilllevel = game::exe::var::text::skilllevel;   // "skilllevel"
constexpr u32 kText_t = game::exe::var::rdata::rdata_CF8298;   // "_t_"
constexpr u32 kText_toRepeatTime = game::exe::var::text::toRepeatTime;   // "toRepeatTime"
constexpr u32 kText_velocity = game::exe::var::text::velocity;   // "velocity"
constexpr u32 kText_whoSaysThat = game::exe::var::text::whoSaysThat;   // "whoSaysThat"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF82F0;   // "__"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(game::exe::var::theGame);
namespace exe {
inline s32 MissionSave_EncodeEntityRefByStringKey_placed(Word ebx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_EncodeEntityRefByStringKey, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionSave_EncodeEntityRefByIntKey_placed(Word self, Word ebx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_EncodeEntityRefByIntKey, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionSave_EncodeEntityRefByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_EncodeEntityRefByNumberKey, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionSave_NameTablesByIntKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_NameTablesByIntKey, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_StripTableNames_placed(const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_StripTableNames, {}, {}, arguments); }
inline s32 MissionSave_NameTablesByStringKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_NameTablesByStringKey, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_NameTablesByNumberKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_NameTablesByNumberKey, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_EncodeFunctionRefByStringKey_placed(const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_EncodeFunctionRefByStringKey, {}, {}, arguments); }
inline s32 MissionSave_EncodeFunctionRefByIntKey_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_EncodeFunctionRefByIntKey, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 MissionSave_EncodeFunctionRefByNumberKey_placed(const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_EncodeFunctionRefByNumberKey, {}, {}, arguments); }
inline s32 MissionSave_EncodeTableByIntKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_EncodeTableByIntKey, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_EncodeTableByStringKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_EncodeTableByStringKey, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_EncodeTableByNumberKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_MissionSave_EncodeTableByNumberKey, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsLightUserdata(Word self) { return callVia<bool>(k3_00B66160, game::exe::fn::render::BSP_LuaObject_IsLightUserdata, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline bool LuaObject_IsFunction(Word self) { return callVia<bool>(k3_00B66200, game::exe::fn::script::BSP_LuaObject_IsFunction, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline Object_4* LuaObject_ToUserdata(Word self) { return callVia<Object_4*>(k3_00B662D0, game::exe::fn::mission::asUserdata, self); }
inline s32 Lua_ToPointerThunk(Word self) { return callVia<s32>(k3_00B662E0, game::exe::fn::mission::asPointer, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_SetLStringAtIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B672F0, game::exe::fn::luaObject::setLStringAtIndex, self, {a1, a2}); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return callVia<s32>(k3_00B67350, game::exe::fn::mission::setNilAtName, self, {a1}); }
inline s32 LuaObject_SetStringField(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B674C0, game::exe::fn::script::BSP_LuaObject_SetStringField, self, {a1, a2}); }
inline s32 LuaObject_SetString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67630, game::exe::fn::luaObject::setString, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 function_45AFD0(Word self, Word a1) { return callVia<s32>(k3_0045AFD0, game::exe::fn::shared::fn_45AFD0, self, {a1}); }
inline String* function_5FF5D0(Word self, Word a1) { return callVia<String*>(k3_005FF5D0, game::exe::fn::menu::fn_5FF5D0, self, {a1}); }
inline s32 NativeString_ConcatFloat(Word self, Word a1, Word a2) { return callVia<s32>(k3_006AF2B0, game::exe::fn::other::BSP_NativeString_ConcatFloat, self, {a1, a2}); }
inline s32 MissionLuaFunctionNames_Get(Word self) { return callVia<s32>(k3_006B17B0, game::exe::fn::script::BSP_MissionLuaFunctionNames_Get, self); }
inline Object_16* MessageRefMap_FindKeyByValue(Word self, Word a1) { return callVia<Object_16*>(k3_007030D0, game::exe::fn::other::BSP_MessageRefMap_FindKeyByValue, self, {a1}); }
inline s32 Gun_DebugDumpFields(Word self, Word a1) { return callVia<s32>(k3_0072ADC0, game::exe::fn::weapons::BSP_Gun_DebugDumpFields, self, {a1}); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return callVia<s32>(k3_0095BB10, game::exe::fn::files::BSP_VehicleUnit_LoadArchiveCommon, self, {a1}); }
}
}
