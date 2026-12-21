// xcontainers561660e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers561660e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout561660e {
namespace {
// 562BA0
void LeaderboardRowVector_ThrowLengthError() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 562C10
s32 LeaderboardRowRange_Copy(Object_12* object, Object_12* object2, s32 arg3) {
    const s32 value = (s32(addressOf(object2) - addressOf(object)) >> 6) * 64 + arg3;
    const s32 value2 = arg3 - s32(addressOf(object));
    for (; object != object2; ++object) exe::LeaderboardRow_Assign(advance(object, value2), object);
    return value;
}

// 562C50
void LeaderboardRowRange_Fill(LeaderboardRow* leaderboardRow, LeaderboardRow* leaderboardRow2, Object_12* object) {
    for (; leaderboardRow != leaderboardRow2; ++leaderboardRow) exe::LeaderboardRow_Assign(leaderboardRow, object);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_562BA0), "auto_shared_containers", "LeaderboardRowVector_ThrowLengthError", GAME_STDCALL(LeaderboardRowVector_ThrowLengthError)},
    {EXE_ROW(fn::network::fn_562C10), "auto_shared_containers", "LeaderboardRowRange_Copy", GAME_CDECL(LeaderboardRowRange_Copy)},
    {EXE_ROW(fn::network::fn_562C50), "auto_shared_containers", "LeaderboardRowRange_Fill", GAME_CDECL(LeaderboardRowRange_Fill)},
};
extern "C" const x32::Fn k3a_00562BA0 = GAME_STDCALL(LeaderboardRowVector_ThrowLengthError); extern "C" void k3_00562BA0(x32::Cpu& c) { k3a_00562BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562C10 = GAME_CDECL(LeaderboardRowRange_Copy); extern "C" void k3_00562C10(x32::Cpu& c) { k3a_00562C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562C50 = GAME_CDECL(LeaderboardRowRange_Fill); extern "C" void k3_00562C50(x32::Cpu& c) { k3a_00562C50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
