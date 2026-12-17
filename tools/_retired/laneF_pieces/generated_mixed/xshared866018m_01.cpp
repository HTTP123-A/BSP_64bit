// xshared866018m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared866018m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared866018m {
namespace {
// 866018
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_866018(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    setLow(eax, 0);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_866018), "auto_mixed", "sub_866018", enter_866018},
};
const bool installed = install(rows);
}  // namespace
}
