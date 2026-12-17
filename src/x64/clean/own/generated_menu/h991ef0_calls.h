#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h991ef0_types.h"

namespace game::h991ef0 {
constexpr u32 kText_d_d_d_d = game::exe::var::text::d_d_d_d;   // "%d.%d.%d.%d"
constexpr u32 kText_s = game::exe::var::rdata::rdata_CEB484;   // "%s"
inline s32& g_E0CFF8 = global<s32>(game::exe::var::data::gpuNames);
namespace exe {
inline bool HardwareInfo_SupportsDisplayMode(Word self, Word a1, Word a2) { return callVia<bool>(k3_0098E0E0, game::exe::fn::other::BSP_HardwareInfo_SupportsDisplayMode, self, {a1, a2}); }
inline s32 function_991C20(Word self, Word a1) { return callVia<s32>(k3_00991C20, game::exe::fn::other::fn_991C20, self, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline Object_7* function_CE18C0(Word self, Word a1) { return call<Object_7*>(game::exe::var::rdata::rdata_CE18C0, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
}
}
