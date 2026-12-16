// xaia24c40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia24c40e_types.h"

namespace game::xaia24c40e {

namespace exe {
inline s32 STL_list_copy_construct(Word self, Word a1) { return callVia<s32>(k3_00A17960, game::exe::fn::other::STL_list_copy_construct_00a17960, self, {a1}); }
inline s32 function_A214F0(Word self, Word a1) { return callVia<s32>(k3_00A214F0, game::exe::fn::AI::fn_A214F0, self, {a1}); }
inline s32 function_A21D90(Word self, Word a1) { return callVia<s32>(k3_00A21D90, game::exe::fn::AI::fn_A21D90, self, {a1}); }
inline s32 function_A23360(Word self, Word a1) { return callVia<s32>(k3_00A23360, game::exe::fn::AI::fn_A23360, self, {a1}); }
inline s32 function_A233F0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A233F0, game::exe::fn::AI::fn_A233F0, 0, {a1, a2, a3}); }
inline s32 function_A23470(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A23470, game::exe::fn::AI::fn_A23470, self, edx_); }
inline s32 function_A235A0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return callRegistersVia<s32>(k3_00A235A0, game::exe::fn::AI::fn_A235A0, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline s32 function_A24C40(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A24C40, game::exe::fn::AI::fn_A24C40, self, edx_, {a1}); }
inline s32 function_A24CC0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return callRegistersVia<s32>(k3_00A24CC0, game::exe::fn::AI::fn_A24CC0, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline s32 function_A25520(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A25520, game::exe::fn::AI::fn_A25520, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A25620(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A25620, game::exe::fn::AI::fn_A25620, self, edx_, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
