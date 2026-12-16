// xscenebb71f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscenebb71f0_types.h"

namespace game::xscenebb71f0 {

namespace exe {
inline s32 MpakDirectoryRecord_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::files::BSP_MpakDirectoryRecord_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
