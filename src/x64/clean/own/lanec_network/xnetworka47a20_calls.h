// xnetworka47a20_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka47a20_types.h"

namespace game::xnetworka47a20 {
constexpr u32 kImport_DSOUND_1 = game::exe::var::import::dsound_ordinal_1;   // import
constexpr u32 kImport_DSOUND_2 = game::exe::var::import::dsound_ordinal_2;   // import
constexpr u32 kImport_getCPUUsage_System_FMOD_QAG_AW4FMOD_RESULT_PAM000_Z = game::exe::var::import::fmodex_getCPUUsage_System_FMOD_QAG_AW4FMOD_RESULT_PAM000_Z;   // import
constexpr u32 kImport_xlive_5216 = game::exe::var::import::xlive_ordinal_5216;   // import
constexpr u32 kImport_xlive_5252 = game::exe::var::import::xlive_ordinal_5252;   // import
constexpr u32 kImport_xlive_5281 = game::exe::var::import::xlive_ordinal_5281;   // import
constexpr u32 kImport_xlive_5284 = game::exe::var::import::xlive_ordinal_5284;   // import
constexpr u32 kImport_xlive_5286 = game::exe::var::import::xlive_ordinal_5286;   // import
constexpr u32 kImport_xlive_5312 = game::exe::var::import::xlive_ordinal_5312;   // import
constexpr u32 kImport_xlive_5317 = game::exe::var::import::xlive_ordinal_5317;   // import
constexpr u32 kTable_XLiveTaskStubPair = game::exe::var::rdata::rdata_D24764;   // table of functions
namespace exe {
inline bool function_A48F00() { return callVia<bool>(k3_00A48F00, game::exe::fn::network::fn_A48F00, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
