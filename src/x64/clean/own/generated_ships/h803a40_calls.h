#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h803a40_types.h"

namespace game::h803a40 {
constexpr u32 kTable_ReconTableScope = 0xD08E5C;   // table of functions
constexpr u32 kText_enemy = 0xD08E64;   // "enemy"
constexpr u32 kText_neutral = 0xCE5604;   // "neutral"
constexpr u32 kText_own = 0xD08E60;   // "own"
constexpr u32 kText_recon = 0xCE74A0;   // "recon"
constexpr u32 kText_unknown = 0xCEB808;   // "unknown"
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
namespace exe {
inline s32 lua_settop(Word self, Word edx_) { return callRegisters<s32>(0xA673E0, self, edx_); }
inline s32 LuaInstance_PushGlobalTableIfNil(Word self, Word a1) { return callVia<s32>(k3_006B8190, 0x6B8190, self, {a1}); }
inline s32 LuaInstance_PopTable(Word self) { return callVia<s32>(k3_006B8210, 0x6B8210, self); }
inline s32 ReconTableScope_ConstructIndexed(Word self, Word a1, Word a2) { return callVia<s32>(k3_00803750, 0x803750, self, {a1, a2}); }
inline s32 ReconTableScope_ConstructNamed(Word self, Word a1, Word a2) { return call<s32>(0x8037D0, self, {a1, a2}); }
inline s32 ReconTables_InstallCategories() { return callVia<s32>(k3_008039E0, 0x8039E0, 0); }
}
}
