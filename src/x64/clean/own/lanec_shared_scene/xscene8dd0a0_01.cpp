// xscene8dd0a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8dd0a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout8dd0a0 {
namespace {
// 8F7C60
void ScenePropertyBag_NoOp() {

}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::function_8F7C60), "lanec_shared_scene", "ScenePropertyBag_NoOp", GAME_STDCALL(ScenePropertyBag_NoOp)},
};
const bool installed = install(rows);
}  // namespace
}
