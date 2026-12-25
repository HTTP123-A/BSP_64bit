// game_locks.cpp - the locks of own/shared/memory.cpp for tests that use game_memory.cpp: Guard goes out through the imports of the game, as the exe's side does.
#include "own/shared/memory.h"
#include "own/exe/addresses.h"
namespace game {
void enter(Lock& lock) { call(global<u32>(exe::var::imports::enterCriticalSection), 0, {&lock}); ++lock.depth; }
void leave(Lock& lock) { --lock.depth; call(global<u32>(exe::var::imports::leaveCriticalSection), 0, {&lock}); }
}  // namespace game
