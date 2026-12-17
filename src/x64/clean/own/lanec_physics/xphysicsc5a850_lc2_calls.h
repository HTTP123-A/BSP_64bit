// xphysicsc5a850_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysicsc5a850_lc2_types.h"

namespace game::xphysicsc5a850_lc2 {

namespace exe {
inline s32 DynSap_UpdateAxisEndpoints(Word esi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_DynSap_UpdateAxisEndpoints_00C4C700, {{&Cpu::esi, esi_}}, {a1, a2}); }
inline s32 DynSap_ProcessPendingEndpoints(Word edi_) { return callWith<s32>(game::exe::fn::other::BSP_DynSap_ProcessPendingEndpoints_00C4CBF0, {{&Cpu::edi, edi_}}, {}); }
inline s32 DynSap_RebuildRadixPairs(Word a1) { return callVia<s32>(k3_00C54DA0, game::exe::fn::other::BSP_DynSap_RebuildRadixPairs_00C54DA0, 0, {a1}); }
}
}
