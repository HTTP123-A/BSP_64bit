// xnetworka47a20_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetworka47a20_types.h"

namespace game::xnetworka47a20 {
constexpr u32 kImport_DSOUND_1 = 0xCE2058;   // import
constexpr u32 kImport_DSOUND_2 = 0xCE205C;   // import
constexpr u32 kImport_getCPUUsage_System_FMOD_QAG_AW4FMOD_RESULT_PAM000_Z = 0xCE2510;   // import
constexpr u32 kImport_xlive_5216 = 0xCE2668;   // import
constexpr u32 kImport_xlive_5252 = 0xCE2664;   // import
constexpr u32 kImport_xlive_5281 = 0xCE268C;   // import
constexpr u32 kImport_xlive_5284 = 0xCE2684;   // import
constexpr u32 kImport_xlive_5286 = 0xCE2688;   // import
constexpr u32 kImport_xlive_5312 = 0xCE2690;   // import
constexpr u32 kImport_xlive_5317 = 0xCE2674;   // import
constexpr u32 kTable_XLiveTaskStubPair = 0xD24764;   // table of functions
namespace exe {
inline bool function_A48F00() { return call<bool>(0xA48F00, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
