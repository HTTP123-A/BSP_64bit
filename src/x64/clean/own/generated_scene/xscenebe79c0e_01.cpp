// xscenebe79c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe79c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebe79c0e {
namespace {
// BE79C0
void EraseNativeFileStorePendingName(BSP* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    const s32 local22 = local2;
    auto* result = exe::UpperBoundNativeFileStorePendingName(self, local22);
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 result2 = exe::LowerBoundNativeFileStorePendingName(self, local22);
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    local2 = 0;
    exe::DistanceNativeFileStorePendingIterators(self, result2, self, result, &local2);
    u32 local[2]{};
    exe::FileStorePendingTree_EraseRange(self, local, self, result2, self, result);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::EraseNativeFileStorePendingName), "auto_scene", "EraseNativeFileStorePendingName", GAME_MEMBER(EraseNativeFileStorePendingName)},
};
const bool installed = install(rows);
}  // namespace
}
