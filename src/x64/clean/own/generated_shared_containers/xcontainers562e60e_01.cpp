// xcontainers562e60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers562e60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout562e60e {
namespace {
// 562E60
s32 TMPL_LeaderboardRow_CopyBackward(LeaderboardRow* leaderboardRow, LeaderboardRow* leaderboardRow2, LeaderboardRow* leaderboardRow3) {
    const s32 value = s32(addressOf(leaderboardRow3)) - (s32(addressOf(leaderboardRow2) - addressOf(leaderboardRow)) >> 6) * 64;
    if (leaderboardRow != leaderboardRow2) {
        const s32 value2 = s32(addressOf(leaderboardRow3) - addressOf(leaderboardRow2));
        do {
            leaderboardRow2 = advance(leaderboardRow2, -64);
            exe::LeaderboardRow_Assign(advance(leaderboardRow2, value2), leaderboardRow2);
        } while (leaderboardRow2 != leaderboardRow);
    }
    return value;
}

// 562EE0
LeaderboardRow* LeaderboardRowVector_FillAndAdvance(LeaderboardRowVector* self, LeaderboardRow* leaderboardRow, u32 arg2, LeaderboardRow* leaderboardRow2) {
    exe::function_562C80(leaderboardRow, arg2, leaderboardRow2, self, leaderboardRow2, addressOf(self) & 0xFFFFFF00u);
    return advance(leaderboardRow, s32(arg2) * 64);
}

// 562F20
void LeaderboardRowRange_Destroy(LeaderboardRow* leaderboardRow, LeaderboardRow* leaderboardRow2) {
    for (; leaderboardRow != leaderboardRow2; leaderboardRow = advance(leaderboardRow, 64)) {
        exe::LeaderboardRow_Destroy(leaderboardRow);
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::TMPL_LeaderboardRow_CopyBackward_00562e60), "auto_shared_containers", "TMPL_LeaderboardRow_CopyBackward", GAME_CDECL(TMPL_LeaderboardRow_CopyBackward)},
    {EXE_ROW(fn::network::fn_562EE0), "auto_shared_containers", "LeaderboardRowVector_FillAndAdvance", GAME_MEMBER(LeaderboardRowVector_FillAndAdvance)},
    {EXE_ROW(fn::network::fn_562F20), "auto_shared_containers", "LeaderboardRowRange_Destroy", GAME_STDCALL(LeaderboardRowRange_Destroy)},
};
extern "C" const x32::Fn k3a_00562E60 = GAME_CDECL(TMPL_LeaderboardRow_CopyBackward); extern "C" void k3_00562E60(x32::Cpu& c) { k3a_00562E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562EE0 = GAME_MEMBER(LeaderboardRowVector_FillAndAdvance); extern "C" void k3_00562EE0(x32::Cpu& c) { k3a_00562EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562F20 = GAME_STDCALL(LeaderboardRowRange_Destroy); extern "C" void k3_00562F20(x32::Cpu& c) { k3a_00562F20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
