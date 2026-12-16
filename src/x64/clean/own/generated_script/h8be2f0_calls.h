#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8be2f0_types.h"

namespace game::h8be2f0 {
constexpr u32 kText_planeaim = 0x1251854;   // "planeaim"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32* const table_E0CFC4 = &global<s32>(0xE0CFC4);
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(0xE198C4);
inline s32& g_F88588 = global<s32>(0xF88588);
inline u32& g_F8858C = global<u32>(0xF8858C);
inline Ref<Object_7>& g_aimingUnit = global<Ref<Object_7>>(0x1255000);
inline s32& g_frame = global<s32>(0x125501C);
inline s32& g_askedFrame = global<s32>(0x1255200);
inline u32& g_asked = global<u32>(0x1255204);
namespace exe {
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaObject_PushCString(Word self, Word a1) { return call<s32>(0xB66710, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
