// xphysicsce1040_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsce1040_lc2_calls.h"

namespace game::xphysicsce1040_lc2 {
namespace {
// CE1040
s32 WeakHandlePool_DestroyStatic() {
    return exe::Pool128x16_Destroy(game::exe::var::data::data_109CE94);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::WeakHandlePool_DestroyStatic), "lanec_shared", "WeakHandlePool_DestroyStatic", GAME_STDCALL(WeakHandlePool_DestroyStatic)},
};
const bool installed = install(rows);
}  // namespace
}
