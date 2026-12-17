// xscenebd9200e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebd9200e_types.h"

namespace game::xscenebd9200e {
constexpr u32 kTable_VFS = game::exe::var::rdata::rdata_D68380;   // table of functions
namespace exe {
inline s32 VFS_AdvanceMountIterator(Word self) { return callVia<s32>(k3_00BD97E0, game::exe::fn::files::BSP_VFS_AdvanceMountIterator, self); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
