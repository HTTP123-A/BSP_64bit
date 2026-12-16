#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8c6990_types.h"

namespace game::h8c6990 {
constexpr u32 kText_luaMW_RemoveListener_failed = 0xD1517C;   // "luaMW_RemoveListener failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32& g_F88798 = global<s32>(0xF88798);
inline u8& g_F8879C = global<u8>(0xF8879C);
inline s32& g_F8A0C4 = global<s32>(0xF8A0C4);
namespace exe {
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 function_1252BB6(Word self, Word a1, Word a2) { return call<s32>(0x1252BB6, self, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
