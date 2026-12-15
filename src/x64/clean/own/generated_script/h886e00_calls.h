#pragma once
#include "h886e00_types.h"

namespace game::h886e00 {
constexpr u32 kTable_MissionLua = 0xD0E6F4;   // table of functions
constexpr u32 kText_Function = 0xD0E78C;   // "<Function>"
namespace exe {
inline s32 NativeString_DestroyStorage(Word self) { return call<s32>(0x41DD20, self); }
inline String* NativeString_Assign(Word self, Word a1) { return call<String*>(0x41E870, self, {a1}); }
inline s32 LuaMachine_GetTop(Word self) { return call<s32>(0x6B7E70, self); }
inline s32 LuaStack_Type(Word self, Word a1) { return call<s32>(0x6B7EC0, self, {a1}); }
inline s32 LuaStack_IsString(Word self, Word a1) { return call<s32>(0x6B7F60, self, {a1}); }
inline u8 LuaStack_ToBoolean(Word self, Word a1) { return call<u8>(0x6B8000, self, {a1}); }
inline float LuaStack_ToFloat(Word self, Word a1) { return callFloat(0x6B8020, self, {a1}); }
inline s32 LuaStack_ToIntegerLowWord(Word self, Word a1) { return call<s32>(0x6B8040, self, {a1}); }
inline s32 LuaStack_ToString(Word self, Word a1) { return call<s32>(0x6B8060, self, {a1}); }
inline s32 LuaStack_ToUserdata(Word self, Word a1) { return call<s32>(0x6B80A0, self, {a1}); }
inline s32 LuaMachine_PushNil(Word self) { return call<s32>(0x6B8130, self); }
inline s32 LuaStack_Next(Word self, Word a1) { return call<s32>(0x6B85B0, self, {a1}); }
inline s32 LuaMachine_Pop(Word self, Word a1) { return call<s32>(0x6B85F0, self, {a1}); }
inline s32 LuaStack_GetCallerInfo(Word self, Word a1, Word a2) { return call<s32>(0x6B86B0, self, {a1, a2}); }
inline s32 MissionLuaVariantMap_DestroyNode(Word self) { return call<s32>(0x6EE040, self); }
inline s32 LuaVariantPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x6EE0D0, self, {a1, a2}); }
inline s32 LuaVariantMap_InsertUnique(Word self, Word a1, Word a2) { return call<s32>(0x6EE4E0, self, {a1, a2}); }
inline s32 function_6EEAB0(Word self) { return call<s32>(0x6EEAB0, self); }
inline s32 MissionLuaVariant_InitializeHeader(Word self) { return call<s32>(0x6EEAF0, self); }
inline s32 NetTableKey_SetString(Word self, Word a1) { return call<s32>(0x781430, self, {a1}); }
inline s32 NetTableKey_SetInteger(Word self, Word a1) { return call<s32>(0x7814E0, self, {a1}); }
inline s32 variant_destruct(Word self) { return call<s32>(0x884AF0, self); }
inline s32 variant_clear(Word self) { return call<s32>(0x886920, self); }
inline s32 variant_set_number(Word self, Word a1) { return call<s32>(0x8869D0, self, {a1}); }
inline s32 variant_set_int(Word self, Word a1) { return call<s32>(0x8869F0, self, {a1}); }
inline s32 variant_set_string(Word self, Word a1) { return call<s32>(0x886A10, self, {a1}); }
inline s32 variant_set_pointer(Word self, Word a1) { return call<s32>(0x886B30, self, {a1}); }
inline s32 variant_set_map(Word self, Word a1) { return call<s32>(0x886B50, self, {a1}); }
inline s32 MissionLua_BuildVariantFromStack(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x886E00, self, {a1, a2, a3, a4}); }
}
}
