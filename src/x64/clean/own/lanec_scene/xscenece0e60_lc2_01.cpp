// xscenece0e60_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenece0e60_lc2_calls.h"

namespace game::xscenece0e60_lc2 {
namespace {
// CE0E60
s32 ModelBase_DestroyStaticNodePool() {
    return exe::NativeNodePool_Destroy(game::exe::var::scene::nodePool2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::ModelBase_DestroyStaticNodePool), "lanec_scene", "ModelBase_DestroyStaticNodePool", GAME_STDCALL(ModelBase_DestroyStaticNodePool)},
};
const bool installed = install(rows);
}  // namespace
}
