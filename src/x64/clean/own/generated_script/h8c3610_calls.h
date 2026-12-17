#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8c3610_types.h"

namespace game::h8c3610 {
constexpr u32 kText_luaMW_GetDevice_failed = game::exe::var::text::luaMW_GetDevice_failed;   // "luaMW_GetDevice failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
constexpr u32 kText_thisTable = game::exe::var::text::thisTable;   // "thisTable"
inline s32& g_F886B8 = global<s32>(game::exe::var::data::data_F886B8);
inline u8& g_F886BC = global<u8>(game::exe::var::data::data_F886BC);
namespace exe {
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_PushValue(Word self) { return callVia<s32>(k3_00B663D0, game::exe::fn::lua::push, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaObject_PushNil(Word self) { return callVia<s32>(k3_00B66430, game::exe::fn::lua::pushNil, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<ObjectHandle*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B678E0, game::exe::fn::lua::byString, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByLiteral(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67910, game::exe::fn::lua::byText, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline Object_5* ObjectHandle_FromLuaTable(Word self) { return callVia<Object_5*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
}
}
