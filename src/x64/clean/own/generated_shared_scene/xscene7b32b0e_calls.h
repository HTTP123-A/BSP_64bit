#pragma once
#include "../generated_shared_layouts/xlayout7b32b0e_calls.h"

namespace game::xlayout7b32b0e::exe {
inline Object_5* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_5*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, game::exe::fn::unitOwnerEntity::activateAndRegister, self); }
inline s32 ScenePath_LoadSourceHolder(Word self, Word a1) { return callVia<s32>(k3_007B34F0, game::exe::fn::other::BSP_ScenePath_LoadSourceHolder, self, {a1}); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
inline s32 game_entity_unlink_from_parent_list(Word self) { return callVia<s32>(k3_00928570, game::exe::fn::entity::leaveWorld, self); }
}
