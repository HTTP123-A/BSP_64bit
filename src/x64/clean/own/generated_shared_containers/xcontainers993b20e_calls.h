#pragma once
#include "../generated_shared_layouts/xlayout993b20e_calls.h"

namespace game::xlayout993b20e::exe {
inline s32 function_992B10(Word self) { return callVia<s32>(k3_00992B10, game::exe::fn::other::fn_992B10, self); }
inline XLiveStatsBlock* function_992C90(Word self) { return callVia<XLiveStatsBlock*>(k3_00992C90, game::exe::fn::network::fn_992C90, self); }
inline s32 XLiveStatRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_009934D0, game::exe::fn::network::BSP_XLiveStatRecord_CopyConstruct, self, {a1}); }
inline XLiveStatsBlock* function_993540(Word a1, Word a2, Word a3) { return callVia<XLiveStatsBlock*>(k3_00993540, game::exe::fn::network::fn_993540, 0, {a1, a2, a3}); }
inline s32 function_9935A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009935A0, game::exe::fn::network::fn_9935A0, 0, {a1, a2, a3}); }
inline XLiveStatsBlock* function_9937B0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<XLiveStatsBlock*>(k3_009937B0, game::exe::fn::other::fn_9937B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_993850() { return callVia<s32>(k3_00993850, game::exe::fn::network::fn_993850, 0); }
inline s32 function_9938C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009938C0, game::exe::fn::other::fn_9938C0, 0, {a1, a2, a3}); }
inline XLiveStatsBlock* function_993AE0(Word self, Word a1, Word a2, Word a3) { return callVia<XLiveStatsBlock*>(k3_00993AE0, game::exe::fn::network::fn_993AE0, self, {a1, a2, a3}); }
inline XLiveStatsBlock* function_993C20(Word self, Word a1, Word a2, Word a3) { return callVia<XLiveStatsBlock*>(k3_00993C20, game::exe::fn::other::fn_993C20, self, {a1, a2, a3}); }
inline s32 function_993CD0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00993CD0, game::exe::fn::network::fn_993CD0, self, {a1, a2, a3, a4}); }
}
