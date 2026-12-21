#pragma once
#include "../generated_shared_layouts/xlayouta45d90e_calls.h"

namespace game::xlayouta45d90e::exe {
inline s32 function_A44E20_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::network::fn_A44E20, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 XLiveStatRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_009934D0, game::exe::fn::network::BSP_XLiveStatRecord_CopyConstruct, self, {a1}); }
inline s32 function_A45150(Word self, Word a1) { return callVia<s32>(k3_00A45150, game::exe::fn::other::fn_A45150, self, {a1}); }
inline Object_18* function_A456D0(Word a1, Word a2, Word a3) { return callVia<Object_18*>(k3_00A456D0, game::exe::fn::network::fn_A456D0, 0, {a1, a2, a3}); }
inline s32 function_A46010(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A46010, game::exe::fn::network::fn_A46010, self, {a1, a2, a3, a4}); }
inline s32 LegacySboStringPair_Construct(Word self, Word a1) { return callVia<s32>(k3_00588640, game::exe::fn::other::BSP_LegacySboStringPair_Construct_00588640, self, {a1}); }
}
