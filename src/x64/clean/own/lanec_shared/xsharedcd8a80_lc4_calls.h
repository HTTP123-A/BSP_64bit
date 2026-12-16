// xsharedcd8a80_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8a80_lc4_types.h"

namespace game::xsharedcd8a80_lc4 {
constexpr u32 kFunction_CE1050 = 0xCE1050;
constexpr u32 kFunction_CE1080 = 0xCE1080;
constexpr u32 kFunction_LegacySboString_Destroy = 0x4072D0;
constexpr u32 kFunction_STL_StringAt4_InitEmpty = 0x4C53C0;
constexpr u32 kText_filelog__txt = 0xD685D0;   // "_filelog_.txt"
inline String& g_109CEF4 = global<String>(0x109CEF4);
namespace exe {
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
