// unit_flag_94.cpp - one byte flag of a unit (+0x94), read by the network, ocean and plane code.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace shared_unit_flag_94 {
namespace {
using namespace ::game;

struct Holder { u8 unknown00[0x94]; u8 flag; };
static_assert(offsetof(Holder, flag) == 0x94);

// 7D7A80
// the flag
u8 flagOf(const Holder* self) { return self->flag; }

x32::Rep rows[] = {
    {0x7D7A80, "shared_unit_flag_94", "flagOf", GAME_MEMBER(flagOf)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_007D7A80 = GAME_MEMBER(flagOf); extern "C" void k3_007D7A80(x32::Cpu& c) { k3a_007D7A80(c); }   // K3 direct target
}  // namespace
}  // namespace shared_unit_flag_94
