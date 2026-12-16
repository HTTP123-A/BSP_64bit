// xsound93fc80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound93fc80e_calls.h"

namespace game::xsound93fc80e {
namespace {
// 93FC80
void singleton_owner_destruct(s32* self) {
    auto* p = self + 1;
    exe::array12_resize(p, 0);
    exe::free(*p);
    g_F89B24 = 0;
    *self = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::singleton_owner_destruct), "auto_sound", "singleton_owner_destruct", GAME_MEMBER(singleton_owner_destruct)},
};
const bool installed = install(rows);
}  // namespace
}
