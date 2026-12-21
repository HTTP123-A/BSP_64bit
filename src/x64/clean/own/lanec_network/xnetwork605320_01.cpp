// xnetwork605320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork605320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout605320 {
namespace {
// 605320
SessionMessage196* SessionMessage196_ScalarDelete(SessionMessage196* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage196_ScalarDelete), "lanec_network", "SessionMessage196_ScalarDelete", GAME_MEMBER(SessionMessage196_ScalarDelete)},
};
const bool installed = install(rows);
}  // namespace
}
