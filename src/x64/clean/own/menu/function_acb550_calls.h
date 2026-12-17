#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_acb550_types.h"

namespace game::menu_function_acb550 {

namespace exe {
inline s32 STL_PointerVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AA4C50, game::exe::fn::other::STL_PointerVector_CopyConstruct_00aa4c50, self, {a1}); }
inline s32 function_AC9050(Word self) { return callVia<s32>(k3_00AC9050, game::exe::fn::other::fn_AC9050, self); }
inline Object_2* function_AC92C0(Word self) { return callVia<Object_2*>(k3_00AC92C0, game::exe::fn::other::fn_AC92C0, self); }
inline s32 function_ACA6C0() { return callVia<s32>(k3_00ACA6C0, game::exe::fn::menu::fn_ACA6C0, 0); }
inline s32 STL_DwordVectorRecordRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00ACA730, game::exe::fn::stl::dwordVectorRecordRangeDestroy, self, edx_, {a1, a2}); }
inline s32 function_ACA7E0(Word self, Word a1) { return callVia<s32>(k3_00ACA7E0, game::exe::fn::menu::fn_ACA7E0, self, {a1}); }
inline Object_2* function_ACACA0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_2*>(k3_00ACACA0, game::exe::fn::menu::fn_ACACA0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_ACB200(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00ACB200, game::exe::fn::other::fn_ACB200, 0, {a1, a2, a3}); }
inline Object_2* function_ACB380(Word self, Word a1, Word a2, Word a3) { return callVia<Object_2*>(k3_00ACB380, game::exe::fn::menu::fn_ACB380, self, {a1, a2, a3}); }
inline Object_2* function_ACB520(Word self, Word a1, Word a2, Word a3) { return callVia<Object_2*>(k3_00ACB520, game::exe::fn::other::fn_ACB520, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
