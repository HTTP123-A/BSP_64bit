#pragma once
#include "../generated_shared_layouts/xlayout7ef490e_calls.h"

namespace game::xlayout7ef490e::exe {
inline Object_20* AllocateNativeFileblockGateNode(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_007F8390, game::exe::fn::other::BSP_AllocateNativeFileblockGateNode, 0, {a1, a2, a3}); }
inline s32 STL_list_GrowSizeChecked(Word self, Word a1) { return callVia<s32>(k3_007FA3A0, game::exe::fn::other::STL_list_GrowSizeChecked_007fa3a0, self, {a1}); }
}
