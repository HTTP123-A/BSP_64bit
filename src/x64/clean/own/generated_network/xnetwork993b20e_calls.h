// xnetwork993b20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork993b20e_types.h"

namespace game::xnetwork993b20e {
constexpr u32 kTable_XLiveStatsBlock = game::exe::var::rdata::rdata_D1D5B0;   // table of functions
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
namespace exe {
inline s32 function_992B10(Word self) { return callVia<s32>(k3_00992B10, game::exe::fn::other::fn_992B10, self); }
inline XLiveStatsBlock* function_992C90(Word self) { return callVia<XLiveStatsBlock*>(k3_00992C90, game::exe::fn::network::fn_992C90, self); }
inline s32 XLiveStatsField_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00993140, game::exe::fn::network::BSP_XLiveStatsField_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 XLiveStatRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_009934D0, game::exe::fn::network::BSP_XLiveStatRecord_CopyConstruct, self, {a1}); }
inline XLiveStatsBlock* function_993540(Word a1, Word a2, Word a3) { return callVia<XLiveStatsBlock*>(k3_00993540, game::exe::fn::network::fn_993540, 0, {a1, a2, a3}); }
inline s32 function_9935A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009935A0, game::exe::fn::network::fn_9935A0, 0, {a1, a2, a3}); }
inline XLiveStatsBlock* function_9937B0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<XLiveStatsBlock*>(k3_009937B0, game::exe::fn::other::fn_9937B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_993850() { return callVia<s32>(k3_00993850, game::exe::fn::network::fn_993850, 0); }
inline s32 function_9938C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009938C0, game::exe::fn::other::fn_9938C0, 0, {a1, a2, a3}); }
inline s32 function_993990(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00993990, game::exe::fn::network::fn_993990, self, edx_, {a1, a2}); }
inline XLiveStatsBlock* function_993AE0(Word self, Word a1, Word a2, Word a3) { return callVia<XLiveStatsBlock*>(k3_00993AE0, game::exe::fn::network::fn_993AE0, self, {a1, a2, a3}); }
inline XLiveStatsBlock* function_993B70(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<XLiveStatsBlock*>(k3_00993B70, game::exe::fn::network::fn_993B70, self, {a1, a2, a3, a4, a5}); }
inline XLiveStatsBlock* function_993C20(Word self, Word a1, Word a2, Word a3) { return callVia<XLiveStatsBlock*>(k3_00993C20, game::exe::fn::other::fn_993C20, self, {a1, a2, a3}); }
inline s32 function_993CD0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00993CD0, game::exe::fn::network::fn_993CD0, self, {a1, a2, a3, a4}); }
inline s32 function_994240(Word self, Word a1) { return callVia<s32>(k3_00994240, game::exe::fn::other::fn_994240, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, game::exe::fn::network::BSP_SessionRecord_DestroyRange, self, edx_, {a1, a2}); }
inline s32 OnlinePlayerInfo_Assign(Word self, Word a1) { return callVia<s32>(k3_006883B0, game::exe::fn::other::BSP_OnlinePlayerInfo_Assign, self, {a1}); }
}
}
