#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "recon_tables_install_types.h"

namespace game::ships_recon_tables_install {
inline Ref<Object_2>& g_E188A8 = owners::game<Ref<Object_2>>();
namespace exe {
inline s32 lua_settop(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A673E0, game::exe::fn::other::fn_A673E0, self, edx_); }
inline s32 LuaInstance_PushGlobalTableIfNil(Word self, Word a1) { return callVia<s32>(k3_006B8190, game::exe::fn::script::BSP_LuaInstance_PushGlobalTableIfNil, self, {a1}); }
inline s32 LuaInstance_PopTable(Word self) { return callVia<s32>(k3_006B8210, game::exe::fn::script::BSP_LuaInstance_PopTable, self); }
inline s32 ReconTableScope_ConstructIndexed(Word self, Word a1, Word a2) { return callVia<s32>(k3_00803750, game::exe::fn::other::BSP_ReconTableScope_ConstructIndexed, self, {a1, a2}); }
inline s32 ReconTableScope_ConstructNamed(Word self, Word a1, Word a2) { return callVia<s32>(k3_008037D0, game::exe::fn::other::BSP_ReconTableScope_ConstructNamed, self, {a1, a2}); }
inline s32 ReconTables_InstallCategories() { return callVia<s32>(k3_008039E0, game::exe::fn::planes::BSP_ReconTables_InstallCategories, 0); }
}
}
