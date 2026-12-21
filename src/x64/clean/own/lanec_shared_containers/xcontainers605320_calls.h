#pragma once
#include "../lanec_shared_layouts/xlayout605320_calls.h"

namespace game::xlayout605320::exe {
inline s32 HudScoreRow_Destroy(Word self) { return callVia<s32>(k3_0060DE10, game::exe::fn::hud::BSP_HudScoreRow_Destroy, self); }
inline s32 HudScoreRow_Assign(Word self, Word a1) { return callVia<s32>(k3_0060DFB0, game::exe::fn::hud::BSP_HudScoreRow_Assign, self, {a1}); }
inline HudScoreRow* STL_HudScoreRowVector_CopyForward(Word a1, Word a2, Word a3) { return callVia<HudScoreRow*>(k3_0060F0F0, game::exe::fn::hud::STL_HudScoreRowVector_CopyForward, 0, {a1, a2, a3}); }
inline s32 STL_HudScoreRowVector_UninitializedFill(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0060F6E0, game::exe::fn::hud::STL_HudScoreRowVector_UninitializedFill, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Tree_NodeConstruct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00614FF0, game::exe::fn::other::STL_Tree_NodeConstruct_00614FF0, self, {a1, a2, a3, a4, a5}); }
inline Object_20* function_616440(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_20*>(k3_00616440, game::exe::fn::other::fn_616440, self, {a1, a2, a3, a4}); }
}
