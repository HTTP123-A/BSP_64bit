#pragma once
#include "../generated_shared_layouts/xlayouta44920e_calls.h"

namespace game::xlayouta44920e::exe {
inline s32 function_A44C20_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::network::Heap_Adjust, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 XLiveStatRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00992F60, game::exe::fn::network::BSP_XLiveStatRecord_Assign, self, {a1}); }
inline s32 XLiveStatRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_009934D0, game::exe::fn::network::BSP_XLiveStatRecord_CopyConstruct, self, {a1}); }
inline s32 function_A44B60(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A44B60, game::exe::fn::network::fn_A44B60, self, edx_); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
