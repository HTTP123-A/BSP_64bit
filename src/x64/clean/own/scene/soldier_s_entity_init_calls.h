#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "soldier_s_entity_init_types.h"

namespace game::scene_soldier_s_entity_init {

namespace exe {
inline s32 NativeTaggedB6_ReadDword38(Word self) { return callVia<s32>(k3_00B6D980, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword38_00b6d980, self); }
inline void Node_SetWord50(Word self, Word a1) { callVia<u32>(k3_00B6DCA0, game::exe::fn::other::BSP_Node_SetWord50, self, {a1}); }
inline SoldierGlobals* SoldierGlobals_GetSingleton() { return callVia<SoldierGlobals*>(k3_00485520, game::exe::fn::scene::soldierSettings, 0); }
inline void ClassEntity37_SEntityInitBase(Word self) { callVia<u32>(k3_0048DBD0, game::exe::fn::app::BSP_ClassEntity37_SEntityInitBase, self); }
}
}
