#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h886e00_types.h"

namespace game::h886e00 {
constexpr u32 kTable_MissionLua = game::exe::var::rdata::rdata_D0E6F4;   // table of functions
constexpr u32 kText_Function = game::exe::var::text::Function_D0E78C;   // "<Function>"
namespace exe {
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 LuaMachine_GetTop(Word self) { return callVia<s32>(k3_006B7E70, game::exe::fn::script::BSP_LuaMachine_GetTop, self); }
inline s32 LuaStack_Type(Word self, Word a1) { return callVia<s32>(k3_006B7EC0, game::exe::fn::script::BSP_LuaStack_Type, self, {a1}); }
inline s32 LuaStack_IsString(Word self, Word a1) { return callVia<s32>(k3_006B7F60, game::exe::fn::script::BSP_LuaStack_IsString, self, {a1}); }
inline u8 LuaStack_ToBoolean(Word self, Word a1) { return callVia<u8>(k3_006B8000, game::exe::fn::script::BSP_LuaStack_ToBoolean, self, {a1}); }
inline float LuaStack_ToFloat(Word self, Word a1) { return callFloatVia(k3_006B8020, game::exe::fn::script::BSP_LuaStack_ToFloat, self, {a1}); }
inline s32 LuaStack_ToIntegerLowWord(Word self, Word a1) { return callVia<s32>(k3_006B8040, game::exe::fn::script::BSP_LuaStack_ToIntegerLowWord, self, {a1}); }
inline s32 LuaStack_ToString(Word self, Word a1) { return callVia<s32>(k3_006B8060, game::exe::fn::script::BSP_LuaStack_ToString, self, {a1}); }
inline s32 LuaStack_ToUserdata(Word self, Word a1) { return callVia<s32>(k3_006B80A0, game::exe::fn::script::BSP_LuaStack_ToUserdata, self, {a1}); }
inline s32 LuaMachine_PushNil(Word self) { return callVia<s32>(k3_006B8130, game::exe::fn::script::BSP_LuaMachine_PushNil, self); }
inline s32 LuaStack_Next(Word self, Word a1) { return callVia<s32>(k3_006B85B0, game::exe::fn::script::BSP_LuaStack_Next, self, {a1}); }
inline s32 LuaMachine_Pop(Word self, Word a1) { return callVia<s32>(k3_006B85F0, game::exe::fn::script::BSP_LuaMachine_Pop, self, {a1}); }
inline s32 LuaStack_GetCallerInfo(Word self, Word a1, Word a2) { return callVia<s32>(k3_006B86B0, game::exe::fn::script::BSP_LuaStack_GetCallerInfo, self, {a1, a2}); }
inline s32 MissionLuaVariantMap_DestroyNode(Word self) { return callVia<s32>(k3_006EE040, game::exe::fn::script::BSP_MissionLuaVariantMap_DestroyNode, self); }
inline s32 LuaVariantPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_006EE0D0, game::exe::fn::script::BSP_LuaVariantPair_Construct, self, {a1, a2}); }
inline s32 LuaVariantMap_InsertUnique(Word self, Word a1, Word a2) { return callVia<s32>(k3_006EE4E0, game::exe::fn::script::BSP_LuaVariantMap_InsertUnique, self, {a1, a2}); }
inline s32 function_6EEAB0(Word self) { return callVia<s32>(k3_006EEAB0, game::exe::fn::other::fn_6EEAB0, self); }
inline s32 MissionLuaVariant_InitializeHeader(Word self) { return callVia<s32>(k3_006EEAF0, game::exe::fn::script::BSP_MissionLuaVariant_InitializeHeader, self); }
inline s32 NetTableKey_SetString(Word self, Word a1) { return callVia<s32>(k3_00781430, game::exe::fn::other::BSP_NetTableKey_SetString, self, {a1}); }
inline s32 NetTableKey_SetInteger(Word self, Word a1) { return callVia<s32>(k3_007814E0, game::exe::fn::other::BSP_NetTableKey_SetInteger, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, game::exe::fn::other::variant_clear_00886920, self); }
inline s32 variant_set_number(Word self, Word a1) { return callVia<s32>(k3_008869D0, game::exe::fn::other::variant_set_number_008869d0, self, {a1}); }
inline s32 variant_set_int(Word self, Word a1) { return callVia<s32>(k3_008869F0, game::exe::fn::other::variant_set_int_008869f0, self, {a1}); }
inline s32 variant_set_string(Word self, Word a1) { return callVia<s32>(k3_00886A10, game::exe::fn::other::variant_set_string_00886a10, self, {a1}); }
inline s32 variant_set_pointer(Word self, Word a1) { return callVia<s32>(k3_00886B30, game::exe::fn::other::variant_set_pointer_00886b30, self, {a1}); }
inline s32 variant_set_map(Word self, Word a1) { return callVia<s32>(k3_00886B50, game::exe::fn::other::variant_set_map_00886b50, self, {a1}); }
inline s32 MissionLua_BuildVariantFromStack(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00886E00, game::exe::fn::script::BSP_MissionLua_BuildVariantFromStack, self, {a1, a2, a3, a4}); }
}
}
