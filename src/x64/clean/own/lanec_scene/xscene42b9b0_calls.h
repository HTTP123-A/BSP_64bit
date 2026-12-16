// xscene42b9b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene42b9b0_types.h"

namespace game::xscene42b9b0 {
inline s32* const table_E0CD80 = &global<s32>(game::exe::var::data::data_E0CD80);
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
}
}
