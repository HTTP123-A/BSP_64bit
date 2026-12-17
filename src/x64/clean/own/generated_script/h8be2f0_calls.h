#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8be2f0_types.h"

namespace game::h8be2f0 {
constexpr u32 kText_planeaim = game::exe::var::ultra::ultra_1251854;   // "planeaim"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline s32* const table_E0CFC4 = &global<s32>(game::exe::var::data::data_E0CFC4);
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(game::exe::var::view);
inline s32& g_F88588 = global<s32>(game::exe::var::data::data_F88588);
inline u32& g_F8858C = global<u32>(game::exe::var::data::data_F8858C);
inline Ref<Object_7>& g_aimingUnit = global<Ref<Object_7>>(game::exe::var::ultra::ultra_1255000);
inline s32& g_frame = global<s32>(game::exe::var::ultra::ultra_125501C);
inline s32& g_askedFrame = global<s32>(game::exe::var::ultra::ultra_1255200);
inline u32& g_asked = global<u32>(game::exe::var::ultra::ultra_1255204);
namespace exe {
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaObject_PushCString(Word self, Word a1) { return callVia<s32>(k3_00B66710, game::exe::fn::script::BSP_LuaObject_PushCString, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
