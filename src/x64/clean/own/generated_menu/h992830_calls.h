#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h992830_types.h"

namespace game::h992830 {
constexpr u32 kTable_SystemOptions = game::exe::var::rdata::rdata_D1D208;   // table of functions
constexpr u32 kText_Language = game::exe::var::text::Language;   // "Language"
constexpr u32 kText_options_txt = game::exe::var::text::options_txt;   // "options.txt"
namespace exe {
inline s32 std_basic_ifstream_dtor(Word self) { return callVia<s32>(k3_00991310, game::exe::fn::files::std_basic_ifstream_dtor_00991310, self); }
inline s32 function_992480(Word a1, Word a2) { return callVia<s32>(k3_00992480, game::exe::fn::menu::fn_992480, 0, {a1, a2}); }
inline s32 std_basic_ifstream_ctor(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009926A0, game::exe::fn::files::std_basic_ifstream_ctor_009926a0, self, {a1, a2, a3, a4}); }
inline s32 function_BF5EC3(Word a1) { return call<s32>(game::exe::fn::other::fn_BF5EC3, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF9611(Word a1) { return callVia<s32>(k3_00BF9611, game::exe::fn::other::fn_BF9611, 0, {a1}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B3FC0, game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {a1, a2, a3}); }
}
}
