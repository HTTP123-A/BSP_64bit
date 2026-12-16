#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5021e0_types.h"

namespace game::h5021e0 {
constexpr u32 kText_DL_Content = 0xCEB49C;   // "DL_Content_"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
namespace exe {
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4CAD40, self, {a1, a2, a3}); }
inline s32 VehicleClassLua_GetUnlockDlcMinimum(Word a1, Word a2) { return call<s32>(0x4FD8D0, 0, {a1, a2}); }
}
}
