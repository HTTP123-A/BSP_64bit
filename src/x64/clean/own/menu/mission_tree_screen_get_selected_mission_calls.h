#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "mission_tree_screen_get_selected_mission_types.h"

namespace game::menu_mission_tree_screen_get_selected_mission {
inline Ref<Object_3>& g_E188A8 = owners::game<Ref<Object_3>>();
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
