// xshared574370_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared574370_types.h"

namespace game::xshared574370 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 STL_NativeStringRange_Assign(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048DA50, game::exe::fn::other::STL_NativeStringRange_Assign_0048da50, 0, {a1, a2, a3}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline Object_4* function_57FC60(Word self) { return callVia<Object_4*>(k3_0057FC60, game::exe::fn::other::fn_57FC60, self); }
inline Object_4* TMPL_Pod8_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_4*>(k3_00582ED0, game::exe::fn::app::TMPL_Pod8_UninitCopy_00582ed0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_58A080() { return callVia<s32>(k3_0058A080, game::exe::fn::mission::fn_58A080, 0); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058AD40, game::exe::fn::script::STL_MissionScalarTree_EraseRange_0058ad40, self, {a1, a2, a3, a4, a5}); }
inline s32 function_58D4B0(Word self, Word a1) { return callVia<s32>(k3_0058D4B0, game::exe::fn::other::fn_58D4B0, self, {a1}); }
inline s32 STL_MissionNestedCounterTree_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_005914B0, game::exe::fn::script::STL_MissionNestedCounterTree_EraseSubtree_005914, self, {a1}); }
inline s32 STL_MissionNestedCounterTree_EraseSubtree_591800(Word self, Word a1) { return callVia<s32>(k3_00591800, game::exe::fn::script::STL_MissionNestedCounterTree_EraseSubtree_005918, self, {a1}); }
inline s32 STL_MissionNestedCounterTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00591A30, game::exe::fn::script::STL_MissionNestedCounterTree_EraseRange_00591a30, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_MissionNestedCounterTree_EraseRange_591C00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00591C00, game::exe::fn::script::STL_MissionNestedCounterTree_EraseRange_00591c00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_591D90(Word self, Word a1) { return callVia<s32>(k3_00591D90, game::exe::fn::other::fn_591D90, self, {a1}); }
inline s32 function_591E20(Word self, Word a1) { return callVia<s32>(k3_00591E20, game::exe::fn::other::fn_591E20, self, {a1}); }
inline s32 STL_MissionDamageCounterTree_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_00592A20, game::exe::fn::script::STL_MissionDamageCounterTree_EraseSubtree, self, {a1}); }
inline s32 STL_MissionKillCounterTree_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_00592EA0, game::exe::fn::script::STL_MissionKillCounterTree_EraseSubtree, self, {a1}); }
inline s32 function_5A0AC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005A0AC0, game::exe::fn::other::fn_5A0AC0, self, {a1, a2, a3, a4, a5}); }
}
}
