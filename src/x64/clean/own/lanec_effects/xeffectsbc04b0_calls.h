// xeffectsbc04b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xeffectsbc04b0_types.h"

namespace game::xeffectsbc04b0 {
constexpr u32 kFunction_BCCDA0 = 0xBCCDA0;
constexpr u32 kFunction_BCCDC0 = 0xBCCDC0;
constexpr u32 kText__1_2_1 = 0xD643F8;   // "1.2.1"
constexpr u32 kText_crc_mismatch = 0xD654BE;   // " crc mismatch"
namespace exe {
inline s32 inflateReset(Word self) { return call<s32>(0xBC9650, self); }
inline s32 inflateInit2(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xBC96A0, self, edx_, {a1, a2}); }
inline s32 function_BC9770(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xBC9770, self, edx_, {a1}); }
inline s32 function_BC9890(Word self, Word edx_) { return callRegisters<s32>(0xBC9890, self, edx_); }
inline s32 function_BCACB0(Word self) { return call<s32>(0xBCACB0, self); }
}
}
