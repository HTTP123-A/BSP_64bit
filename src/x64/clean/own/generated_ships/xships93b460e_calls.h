// xships93b460e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships93b460e_types.h"

namespace game::xships93b460e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 MissionEntity_OnKilledPlayerUnit(Word self) { return callVia<s32>(k3_00779AF0, game::exe::fn::planes::onKilledUnit, self); }
inline Object_1* function_93A1C0(Word self) { return callVia<Object_1*>(k3_0093A1C0, game::exe::fn::ships::fn_93A1C0, self); }
inline s32 named_row_copy_construct(Word self, Word a1) { return callVia<s32>(k3_0093AD30, game::exe::fn::other::named_row_copy_construct_0093ad30, self, {a1}); }
inline s32 named_row_fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0093AD90, game::exe::fn::other::named_row_fill_0093ad90, 0, {a1, a2, a3}); }
inline s32 named_row_copy_backward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0093AEC0, game::exe::fn::other::named_row_copy_backward_0093aec0, 0, {a1, a2, a3}); }
inline Object_1* named_row_uninit_copy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_1*>(k3_0093B070, game::exe::fn::app::named_row_uninit_copy_0093b070, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_93B150() { return callVia<s32>(k3_0093B150, game::exe::fn::ships::fn_93B150, 0); }
inline Object_1* function_93B1C0(Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_0093B1C0, game::exe::fn::ships::fn_93B1C0, 0, {a1, a2, a3}); }
inline s32 named_row_uninit_fill_n(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0093B210, game::exe::fn::app::named_row_uninit_fill_n_0093b210, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_93B300(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0093B300, game::exe::fn::ships::fn_93B300, self, edx_, {a1, a2}); }
inline s32 function_93B460(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0093B460, game::exe::fn::ships::fn_93B460, 0, {a1, a2, a3}); }
inline Object_1* function_93B4F0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_0093B4F0, game::exe::fn::ships::fn_93B4F0, self, {a1, a2, a3}); }
inline Object_1* function_93B5C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_1*>(k3_0093B5C0, game::exe::fn::ships::fn_93B5C0, self, {a1, a2, a3, a4, a5}); }
inline Object_1* function_93B620(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_0093B620, game::exe::fn::other::fn_93B620, self, {a1, a2, a3}); }
inline s32 insert_n_named_row(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0093B690, game::exe::fn::other::insert_n_named_row_0093b690, self, {a1, a2, a3, a4}); }
}
}
