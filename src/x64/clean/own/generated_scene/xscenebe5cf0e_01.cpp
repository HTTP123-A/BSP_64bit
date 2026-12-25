// xscenebe5cf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe5cf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebe5cf0e {
namespace {
// BE6630
BSP* AllocateNativeFileStorePendingNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    auto* allocate2 = as<BSP>(allocate(28u));
    if (allocate2) exe::ConstructNativeFileStorePendingNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::AllocateNativeFileStorePendingNode), "auto_scene", "AllocateNativeFileStorePendingNode", GAME_STDCALL(AllocateNativeFileStorePendingNode)},
};
const bool installed = install(rows);
}  // namespace
}
