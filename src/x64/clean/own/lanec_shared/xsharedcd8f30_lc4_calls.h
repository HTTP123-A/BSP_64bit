// xsharedcd8f30_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd8f30_lc4_types.h"

namespace game::xsharedcd8f30_lc4 {
inline double& g_109DB48 = global<double>(game::exe::var::data::data_109DB48);
namespace exe {
inline float PerfCounter_CalibrateTicksPerSecond() { return callFloat(game::exe::fn::other::BSP_PerfCounter_CalibrateTicksPerSecond, 0); }
}
}
