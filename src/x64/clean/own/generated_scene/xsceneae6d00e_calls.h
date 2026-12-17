// xsceneae6d00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae6d00e_types.h"

namespace game::xsceneae6d00e {

namespace exe {
inline s32 FoliageTypeRecord_Destroy(Word self) { return callVia<s32>(k3_00AD77E0, game::exe::fn::ocean::BSP_FoliageTypeRecord_Destroy, self); }
inline s32 FoliageTypeRecord_DestroyRange(Word a1, Word a2) { return callVia<s32>(k3_00AD8C30, game::exe::fn::ocean::BSP_FoliageTypeRecord_DestroyRange, 0, {a1, a2}); }
inline s32 function_AE5D90(Word self) { return callVia<s32>(k3_00AE5D90, game::exe::fn::other::fn_AE5D90, self); }
inline FoliageTypeRecord* function_AE5FA0(Word self) { return callVia<FoliageTypeRecord*>(k3_00AE5FA0, game::exe::fn::scene::fn_AE5FA0, self); }
inline s32 FoliageTypeRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AE6720, game::exe::fn::ocean::BSP_FoliageTypeRecord_CopyConstruct, self, {a1}); }
inline s32 FoliageTypeRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00AE6840, game::exe::fn::ocean::BSP_FoliageTypeRecord_Assign, self, {a1}); }
inline s32 function_AE69D0() { return callVia<s32>(k3_00AE69D0, game::exe::fn::scene::fn_AE69D0, 0); }
inline FoliageTypeRecord* function_AE6A40(Word a1, Word a2, Word a3) { return callVia<FoliageTypeRecord*>(k3_00AE6A40, game::exe::fn::scene::fn_AE6A40, 0, {a1, a2, a3}); }
inline FoliageTypeRecord* function_AE6B60(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<FoliageTypeRecord*>(k3_00AE6B60, game::exe::fn::other::fn_AE6B60, self, edx_, {a1, a2, a3, a4}); }
inline FoliageTypeRecord* function_AE6BF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<FoliageTypeRecord*>(k3_00AE6BF0, game::exe::fn::other::fn_AE6BF0, self, edx_, {a1, a2, a3, a4}); }
inline bool function_AE6C80(Word self, Word a1) { return callVia<bool>(k3_00AE6C80, game::exe::fn::shared::fn_AE6C80, self, {a1}); }
inline s32 function_AE6CD0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AE6CD0, game::exe::fn::shared::fn_AE6CD0, self, {a1, a2, a3}); }
inline s32 function_AE6D00(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AE6D00, game::exe::fn::scene::fn_AE6D00, 0, {a1, a2, a3}); }
inline s32 function_AE6D30(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AE6D30, game::exe::fn::other::fn_AE6D30, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AE6E80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AE6E80, game::exe::fn::other::fn_AE6E80, 0, {a1, a2, a3}); }
inline FoliageTypeRecord* function_AE6F10(Word self, Word a1, Word a2, Word a3) { return callVia<FoliageTypeRecord*>(k3_00AE6F10, game::exe::fn::shared::fn_AE6F10, self, {a1, a2, a3}); }
inline FoliageTypeRecord* function_AE6F40(Word self, Word a1, Word a2, Word a3) { return callVia<FoliageTypeRecord*>(k3_00AE6F40, game::exe::fn::scene::fn_AE6F40, self, {a1, a2, a3}); }
inline Object_5* function_AE7030(Word self, Word a1) { return callVia<Object_5*>(k3_00AE7030, game::exe::fn::scene::fn_AE7030, self, {a1}); }
inline FoliageTypeRecord* function_AE7120(Word self, Word a1, Word a2, Word a3) { return callVia<FoliageTypeRecord*>(k3_00AE7120, game::exe::fn::other::fn_AE7120, self, {a1, a2, a3}); }
inline s32 function_AE7150(Word self) { return callVia<s32>(k3_00AE7150, game::exe::fn::shared::fn_AE7150, self); }
inline s32 function_AE7190(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AE7190, game::exe::fn::scene::fn_AE7190, self, {a1, a2, a3, a4}); }
inline Object_2* function_AE74F0(Word self, Word a1) { return callVia<Object_2*>(k3_00AE74F0, game::exe::fn::scene::fn_AE74F0, self, {a1}); }
inline String* function_AE7850(Word a1, Word a2, Word a3) { return callVia<String*>(k3_00AE7850, game::exe::fn::scene::fn_AE7850, 0, {a1, a2, a3}); }
inline s32 function_AE7CF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AE7CF0, game::exe::fn::other::fn_AE7CF0, self, edx_, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
