// xplanes6bfb90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6bfb90_types.h"

namespace game::xplanes6bfb90 {
constexpr u32 kTable_CG = game::exe::vtable::NoOwner;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 function_6BA790(Word self) { return callVia<s32>(k3_006BA790, game::exe::fn::other::fn_6BA790, self); }
inline s32 function_6BA830(Word self) { return callVia<s32>(k3_006BA830, game::exe::fn::other::fn_6BA830, self); }
inline s32 function_6BA890(Word self) { return callVia<s32>(k3_006BA890, game::exe::fn::other::fn_6BA890, self); }
inline s32 function_6BB7F0(Word self) { return callVia<s32>(k3_006BB7F0, game::exe::fn::other::fn_6BB7F0, self); }
inline s32 function_6BB850(Word self) { return callVia<s32>(k3_006BB850, game::exe::fn::other::fn_6BB850, self); }
inline s32 function_6BB8B0(Word self) { return callVia<s32>(k3_006BB8B0, game::exe::fn::other::fn_6BB8B0, self); }
inline s32 STL_Fill20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006BBBD0, game::exe::fn::other::STL_Fill20_006bbbd0, 0, {a1, a2, a3}); }
inline s32 STL_Fill20_6BBCA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006BBCA0, game::exe::fn::other::STL_Fill20_006bbca0, 0, {a1, a2, a3}); }
inline s32 STL_Copy20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006BBE70, game::exe::fn::other::STL_Copy20_006bbe70, 0, {a1, a2, a3}); }
inline bool AirOps_SquadronTargetWithinRange(Word self) { return callVia<bool>(k3_006BC5E0, game::exe::fn::ai::BSP_AirOps_SquadronTargetWithinRange, self); }
inline s32 function_6BE920(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006BE920, game::exe::fn::planes::fn_6BE920, 0, {a1, a2, a3}); }
inline s32 function_6BEC70(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006BEC70, game::exe::fn::planes::fn_6BEC70, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6BECB0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006BECB0, game::exe::fn::planes::fn_6BECB0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6BECF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006BECF0, game::exe::fn::planes::fn_6BECF0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6C0210(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C0210, game::exe::fn::planes::fn_6C0210, 0, {a1, a2, a3}); }
inline s32 function_6C0240(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C0240, game::exe::fn::planes::fn_6C0240, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006C02F0, game::exe::fn::app::STL_UninitFillN20_006c02f0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6C03B0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006C03B0, game::exe::fn::planes::fn_6C03B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitFillN20_6C03F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006C03F0, game::exe::fn::app::STL_UninitFillN20_006c03f0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_List_Clear(Word self) { return callVia<s32>(k3_006C1430, game::exe::fn::other::STL_List_Clear_006c1430, self); }
inline s32 STL_CopyBackward_Thunk(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C1750, game::exe::fn::other::STL_CopyBackward_Thunk_006c1750, 0, {a1, a2, a3}); }
inline s32 function_6C1790(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C1790, game::exe::fn::other::fn_6C1790, 0, {a1, a2, a3}); }
inline s32 function_6C17D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C17D0, game::exe::fn::other::fn_6C17D0, 0, {a1, a2, a3}); }
inline s32 function_6C4C40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C4C40, game::exe::fn::planes::fn_6C4C40, self, {a1, a2, a3}); }
inline s32 function_6C4D00(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C4D00, game::exe::fn::planes::fn_6C4D00, self, {a1, a2, a3}); }
inline s32 function_6C4D40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C4D40, game::exe::fn::planes::fn_6C4D40, self, {a1, a2, a3}); }
inline s32 function_6C6D80(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C6D80, game::exe::fn::other::fn_6C6D80, self, {a1, a2, a3}); }
inline s32 function_6C6DB0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C6DB0, game::exe::fn::other::fn_6C6DB0, self, {a1, a2, a3}); }
inline s32 function_6C6DE0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C6DE0, game::exe::fn::other::fn_6C6DE0, self, {a1, a2, a3}); }
inline s32 STL_ListIter_RemoveCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<s32>(k3_006C6F90, game::exe::fn::other::STL_ListIter_RemoveCopy_006c6f90, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_6C8A70() { return callVia<s32>(k3_006C8A70, game::exe::fn::planes::fn_6C8A70, 0); }
inline s32 function_6C8AE0() { return callVia<s32>(k3_006C8AE0, game::exe::fn::planes::fn_6C8AE0, 0); }
inline s32 function_6C8B50() { return callVia<s32>(k3_006C8B50, game::exe::fn::planes::fn_6C8B50, 0); }
}
}
