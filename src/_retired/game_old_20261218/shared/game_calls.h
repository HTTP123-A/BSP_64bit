// game_calls.h - addresses of the game that the shared code still needs: functions it calls, globals it reads.
#pragma once
#include "game.h"

namespace game::calls {
// C library
constexpr u32 kNew = 0xBF681B, kMalloc = 0xBF9F1A, kFree = 0xBF9DC8;
// imports of the exe: the word holds the function
constexpr u32 kInitializeLock = 0xCE220C, kLeaveLock = 0xCE2210, kDeleteLock = 0xCE2214, kEnterLock = 0xCE2218;
// one-of-a-kind objects
constexpr u32 kGetSingletons = 0x415350, kRegisterSingleton = 0xBD0C30, kForgetSingleton = 0xBCFCA0;
constexpr u32 kSingletons = 0x1090AA0, kPoolIsGone = 0x1090AA4, kPool = 0x1090AA8;
// pools of equal objects
constexpr u32 kNewestPool = 0xE188B4, kPoolListTable = 0xD7A0C0;
constexpr u32 kPoolTable = 0xD68200, kEmptyTable = 0xCE3818;
}  // namespace game::calls
