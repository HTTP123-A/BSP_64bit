// xlayouta4d554_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayouta4d554_types.h"

namespace game::xlayouta4d554 {
constexpr u32 kImport_CreateToolhelp32Snapshot = game::exe::var::import::kernel32_CreateToolhelp32Snapshot;   // import
constexpr u32 kImport_Process32FirstW = game::exe::var::import::kernel32_Process32FirstW;   // import
constexpr u32 kImport_Process32NextW = game::exe::var::import::kernel32_Process32NextW;   // import
constexpr u32 kImport_xlive_22 = game::exe::var::import::xlive_ordinal_22;   // import
constexpr u32 kImport_xlive_5008 = game::exe::var::import::xlive_ordinal_5008;   // import
constexpr u32 kImport_xlive_5022 = game::exe::var::import::xlive_ordinal_5022;   // import
constexpr u32 kImport_xlive_5276 = game::exe::var::import::xlive_ordinal_5276;   // import
constexpr u32 kImport_xlive_5304 = game::exe::var::import::xlive_ordinal_5304;   // import
constexpr u32 kImport_xlive_5305 = game::exe::var::import::xlive_ordinal_5305;   // import
constexpr u32 kImport_xlive_5307 = game::exe::var::import::xlive_ordinal_5307;   // import
constexpr u32 kImport_xlive_5314 = game::exe::var::import::xlive_ordinal_5314;   // import
constexpr u32 kImport_xlive_5319 = game::exe::var::import::xlive_ordinal_5319;   // import
constexpr u32 kImport_xlive_5344 = game::exe::var::import::xlive_ordinal_5344;   // import
constexpr u32 kImport_xlive_5345 = game::exe::var::import::xlive_ordinal_5345;   // import
constexpr u32 kImport_xlive_70 = game::exe::var::import::xlive_ordinal_70;   // import
constexpr u32 kText_debug = game::exe::var::text::debug_CF8324;   // "debug"
constexpr u32 kText_fmod = game::exe::var::text::fmod;   // "fmod"
constexpr u32 kText_huge = game::exe::var::text::huge;   // "huge"
constexpr u32 kText_malformed_pattern_ends_with = game::exe::var::text::malformed_pattern_ends_with;   // "malformed pattern (ends with '%%')"
constexpr u32 kText_malformed_pattern_missing = game::exe::var::text::malformed_pattern_missing;   // "malformed pattern (missing ']')"
constexpr u32 kText_math = game::exe::var::text::math;   // "math"
constexpr u32 kText_mod = game::exe::var::text::mod;   // "mod"
constexpr u32 kText_pi = game::exe::var::text::pi;   // "pi"
constexpr u32 kText_too_many_captures = game::exe::var::text::too_many_captures;   // "too many captures"
constexpr u32 kText_unbalanced_pattern = game::exe::var::text::unbalanced_pattern;   // "unbalanced pattern"
inline double& g_E15870 = global<double>(game::exe::var::data::data_E15870);
namespace exe {

}
}
