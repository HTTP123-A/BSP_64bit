#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha063a0_types.h"

namespace game::ha063a0 {

namespace exe {
inline bool AiKey4_Less(Word a1, Word a2) { return callVia<bool>(k3_009FEC40, game::exe::fn::other::BSP_AiKey4_Less, 0, {a1, a2}); }
inline bool function_9FEC90(Word self, Word a1) { return callVia<bool>(k3_009FEC90, game::exe::fn::other::fn_9FEC90, self, {a1}); }
inline s32 function_9FEF90(Word self) { return callVia<s32>(k3_009FEF90, game::exe::fn::other::fn_9FEF90, self); }
inline s32 function_9FF140(Word self) { return callVia<s32>(k3_009FF140, game::exe::fn::other::fn_9FF140, self); }
inline s32 function_A050A0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A050A0, game::exe::fn::other::fn_A050A0, self, {a1, a2, a3, a4}); }
inline Object_6* function_A05870(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_00A05870, game::exe::fn::AI::fn_A05870, self, {a1, a2}); }
}
}
