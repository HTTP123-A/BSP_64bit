#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h992830_types.h"

namespace game::h992830 {
constexpr u32 kTable_SystemOptions = 0xD1D208;   // table of functions
constexpr u32 kText_Language = 0xD15F1C;   // "Language"
constexpr u32 kText_options_txt = 0xCFF11C;   // "options.txt"
namespace exe {
inline s32 std_basic_ifstream_dtor(Word self) { return call<s32>(0x991310, self); }
inline s32 function_992480(Word a1, Word a2) { return call<s32>(0x992480, 0, {a1, a2}); }
inline s32 std_basic_ifstream_ctor(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009926A0, 0x9926A0, self, {a1, a2, a3, a4}); }
inline s32 function_BF5EC3(Word a1) { return call<s32>(0xBF5EC3, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF9611(Word a1) { return call<s32>(0xBF9611, 0, {a1}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return call<s32>(0x4B3FC0, 0, {a1, a2, a3}); }
}
}
