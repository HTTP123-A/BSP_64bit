// xaia1b9f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia1b9f0_types.h"

namespace game::xaia1b9f0 {

namespace exe {
inline s32 function_A1A5D0(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00A1A5D0, game::exe::fn::AI::fn_A1A5D0, self, edx_, {a1, a2, a3}); }
inline s32 function_A1B980(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A1B980, game::exe::fn::AI::fn_A1B980, self, edx_, {a1}); }
inline s32 function_A1B9F0(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00A1B9F0, game::exe::fn::AI::fn_A1B9F0, self, edx_, {a1, a2, a3}); }
inline s32 function_A1C6C0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A1C6C0, game::exe::fn::AI::fn_A1C6C0, self, edx_, {a1}); }
inline bool AiGroup_CommandIsEngaged(Word self) { return callVia<bool>(k3_00A2CB10, game::exe::fn::other::BSP_AiGroup_CommandIsEngaged, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
