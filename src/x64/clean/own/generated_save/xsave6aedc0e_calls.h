// xsave6aedc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave6aedc0e_types.h"

namespace game::xsave6aedc0e {
constexpr u32 kText_ammo = 0xCF9B7C;   // "ammo"
constexpr u32 kText_bombPlatform = 0xCF9B84;   // "_bombPlatform"
constexpr u32 kText_dropBombs = 0xCF9B58;   // "dropBombs"
constexpr u32 kText_dummyTargetVehicle = 0xCFCF7C;   // "_dummyTargetVehicle"
constexpr u32 kText_f = 0xCF8294;   // "_f_"
constexpr u32 kText_msg = 0xCE4AD8;   // "msg"
constexpr u32 kText_openState = 0xCFCF70;   // "openState"
constexpr u32 kText_orgAmmo = 0xCF9B74;   // "orgAmmo"
constexpr u32 kText_p = 0xCF8290;   // "_p_"
constexpr u32 kText_skilllevel = 0xCF9CD8;   // "skilllevel"
constexpr u32 kText_t = 0xCF8298;   // "_t_"
constexpr u32 kText_toRepeatTime = 0xCF9B64;   // "toRepeatTime"
constexpr u32 kText_velocity = 0xCFCF64;   // "velocity"
constexpr u32 kText_whoSaysThat = 0xCFD2E8;   // "whoSaysThat"
constexpr u32 kText_x = 0xCF82F0;   // "__"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(0xE188A8);
namespace exe {
inline s32 MissionSave_EncodeEntityRefByStringKey_placed(Word ebx_, const void* arguments) { return callPlaced<s32>(0x6AEBF0, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionSave_EncodeEntityRefByIntKey_placed(Word self, Word ebx_, const void* arguments) { return callPlaced<s32>(0x6AEDC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionSave_EncodeEntityRefByNumberKey_placed(Word ebx_, const void* arguments) { return callPlaced<s32>(0x6AEF70, {{&Cpu::ebx, ebx_}}, {}, arguments); }
inline s32 MissionSave_NameTablesByIntKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x6B0650, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_StripTableNames_placed(const void* arguments) { return callPlaced<s32>(0x6B1190, {}, {}, arguments); }
inline s32 MissionSave_NameTablesByStringKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x6B1870, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_NameTablesByNumberKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x6B1E40, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_EncodeFunctionRefByStringKey_placed(const void* arguments) { return callPlaced<s32>(0x6B2D30, {}, {}, arguments); }
inline s32 MissionSave_EncodeFunctionRefByIntKey_placed(Word self, const void* arguments) { return callPlaced<s32>(0x6B2E90, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 MissionSave_EncodeFunctionRefByNumberKey_placed(const void* arguments) { return callPlaced<s32>(0x6B2FC0, {}, {}, arguments); }
inline s32 MissionSave_EncodeTableByIntKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x6B3130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_EncodeTableByStringKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x6B3FD0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 MissionSave_EncodeTableByNumberKey_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(0x6B4CB0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_IsLightUserdata(Word self) { return call<bool>(0xB66160, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline bool LuaObject_IsFunction(Word self) { return call<bool>(0xB66200, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline Object_4* LuaObject_ToUserdata(Word self) { return call<Object_4*>(0xB662D0, self); }
inline s32 Lua_ToPointerThunk(Word self) { return call<s32>(0xB662E0, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_SetLStringAtIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B672F0, 0xB672F0, self, {a1, a2}); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return call<s32>(0xB67350, self, {a1}); }
inline s32 LuaObject_SetStringField(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B674C0, 0xB674C0, self, {a1, a2}); }
inline s32 LuaObject_SetString(Word self, Word a1, Word a2) { return call<s32>(0xB67630, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 function_45AFD0(Word self, Word a1) { return callVia<s32>(k3_0045AFD0, 0x45AFD0, self, {a1}); }
inline String* function_5FF5D0(Word self, Word a1) { return callVia<String*>(k3_005FF5D0, 0x5FF5D0, self, {a1}); }
inline s32 NativeString_ConcatFloat(Word self, Word a1, Word a2) { return callVia<s32>(k3_006AF2B0, 0x6AF2B0, self, {a1, a2}); }
inline s32 MissionLuaFunctionNames_Get(Word self) { return call<s32>(0x6B17B0, self); }
inline Object_16* MessageRefMap_FindKeyByValue(Word self, Word a1) { return callVia<Object_16*>(k3_007030D0, 0x7030D0, self, {a1}); }
inline s32 Gun_DebugDumpFields(Word self, Word a1) { return call<s32>(0x72ADC0, self, {a1}); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return call<s32>(0x95BB10, self, {a1}); }
}
}
