#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8c3610_types.h"

namespace game::h8c3610 {
constexpr u32 kText_luaMW_GetDevice_failed = 0xD14DF4;   // "luaMW_GetDevice failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
inline s32& g_F886B8 = global<s32>(0xF886B8);
inline u8& g_F886BC = global<u8>(0xF886BC);
namespace exe {
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_PushValue(Word self) { return call<s32>(0xB663D0, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaObject_PushNil(Word self) { return call<s32>(0xB66430, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<ObjectHandle*>(0xB677E0, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B678E0, 0xB678E0, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByLiteral(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67910, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline Object_5* ObjectHandle_FromLuaTable(Word self) { return callVia<Object_5*>(k3_00888AA0, 0x888AA0, self); }
}
}
