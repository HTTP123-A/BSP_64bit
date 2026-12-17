#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5021e0_types.h"

namespace game::h5021e0 {
constexpr u32 kText_DL_Content = game::exe::var::text::DL_Content;   // "DL_Content_"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CAD40, game::exe::fn::other::BSP_String_ReplaceSubstrings, self, {a1, a2, a3}); }
inline s32 VehicleClassLua_GetUnlockDlcMinimum(Word a1, Word a2) { return callVia<s32>(k3_004FD8D0, game::exe::fn::script::BSP_VehicleClassLua_GetUnlockDlcMinimum, 0, {a1, a2}); }
}
}
