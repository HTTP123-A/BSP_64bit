// game_memory.cpp - the test's own/shared/memory.cpp: heap and string pool of ours go out through the addresses of the game, so both sides are answered by world.h.
#include "own/shared/memory.h"
namespace game {
void* allocate(u32 bytes) { return call<void*>(0xBF55BE, 0, {bytes}); }
void release(void* block) { call(0xBF6989, 0, {block}); }                // free(null) is passed on here: the exe's side calls it, too
void* poolAllocate(u32 bytes) { return call<void*>(0xBD1120, call<void*>(0x419CC0, 0), {bytes, 1}); }
void poolRelease(void* block, u32 bytes) { if (block) call(0xBD1510, call<void*>(0x419CC0, 0), {block, bytes, 1}); }
}  // namespace game
