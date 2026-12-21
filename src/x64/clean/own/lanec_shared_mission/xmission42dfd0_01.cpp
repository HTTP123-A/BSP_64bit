// xmission42dfd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission42dfd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42dfd0 {
namespace {
// 5BCA70
void MissionCountdown_NoOp(u32) {

}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::function_5BCA70), "lanec_shared_mission", "MissionCountdown_NoOp", GAME_STDCALL(MissionCountdown_NoOp)},
};
const bool installed = install(rows);
}  // namespace
}
