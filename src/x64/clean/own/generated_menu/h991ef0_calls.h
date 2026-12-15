#pragma once
#include "h991ef0_types.h"

namespace game::h991ef0 {
constexpr u32 kText_d_d_d_d = 0xD1D538;   // "%d.%d.%d.%d"
constexpr u32 kText_s = 0xCEB484;   // "%s"
inline s32& g_E0CFF8 = global<s32>(0xE0CFF8);
namespace exe {
inline bool HardwareInfo_SupportsDisplayMode(Word self, Word a1, Word a2) { return call<bool>(0x98E0E0, self, {a1, a2}); }
inline s32 function_991C20(Word self, Word a1) { return call<s32>(0x991C20, self, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline Object_7* function_CE18C0(Word self, Word a1) { return call<Object_7*>(0xCE18C0, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
}
}
