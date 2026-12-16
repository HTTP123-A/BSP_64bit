// xsharedbee070_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbee070_calls.h"

namespace game::xsharedbee070 {
namespace {
// BEE070
void* FrameClock_GetInterval(FrameClock* self) {
    return &self->interval;
}

// BEF4C0
bool MemoryStream_IsOpen() {
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::FrameClock_GetInterval), "lanec_shared", "FrameClock_GetInterval", GAME_MEMBER(FrameClock_GetInterval)},
    {EXE_ROW(fn::shared::MemoryStream_IsOpen), "lanec_shared", "MemoryStream_IsOpen", GAME_STDCALL(MemoryStream_IsOpen)},
};
const bool installed = install(rows);
}  // namespace
}
