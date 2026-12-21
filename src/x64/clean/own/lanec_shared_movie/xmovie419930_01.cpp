// xmovie419930_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmovie419930_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout419930 {
namespace {
// AAF0E0
void SubtitleTextRange_Destroy(String* self, String* string, u32, u32) {
    for (; self != string; self = advance(self, 20)) self->destroy();
}

// AAF120
void SubtitleRowRange_Destroy(String* self, String* string, u32, u32) {
    for (; self != string; self = advance(self, 36)) self->destroy();
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_inst_00aaf0e0), "lanec_shared_movie", "SubtitleTextRange_Destroy", GAME_REGISTERS(SubtitleTextRange_Destroy)},
    {EXE_ROW(fn::other::STL_inst_00aaf120), "lanec_shared_movie", "SubtitleRowRange_Destroy", GAME_REGISTERS(SubtitleRowRange_Destroy)},
};
extern "C" const x32::Fn k3a_00AAF0E0 = GAME_REGISTERS(SubtitleTextRange_Destroy); extern "C" void k3_00AAF0E0(x32::Cpu& c) { k3a_00AAF0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAF120 = GAME_REGISTERS(SubtitleRowRange_Destroy); extern "C" void k3_00AAF120(x32::Cpu& c) { k3a_00AAF120(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
