#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "unit_game_object_destruct_types.h"

namespace game::ships_unit_game_object_destruct {
inline Ref<CountedObject>& g_E188DC = owners::controlledUnit<Ref<CountedObject>>();
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool function_BF7C6E(Word a1, Word a2, Word a3, Word a4) { return call<bool>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, game::exe::fn::shipUnit::endControl, self); }
inline s32 UnitTickableEntity_Destruct(Word self) { return callVia<s32>(k3_0087A410, game::exe::fn::other::BSP_UnitTickableEntity_Destruct, self); }
inline s32 GunCategoryList_Clear(Word self) { return callVia<s32>(k3_00955EB0, game::exe::fn::weapons::BSP_GunCategoryList_Clear, self); }
}
}
