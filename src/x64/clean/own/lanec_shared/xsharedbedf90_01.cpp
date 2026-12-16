// xsharedbedf90_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbedf90_calls.h"

namespace game::xsharedbedf90 {
namespace {
// BEDF90
void function_BEDF90() {

}

// BEE050
void* FrameClock_GetCurrent(FrameClock* self) {
    return &self->current;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_BEDF90), "lanec_shared", "function_BEDF90", GAME_STDCALL(function_BEDF90)},
    {EXE_ROW(fn::shared::FrameClock_GetCurrent), "lanec_shared", "FrameClock_GetCurrent", GAME_MEMBER(FrameClock_GetCurrent)},
};
const bool installed = install(rows);
}  // namespace
}
