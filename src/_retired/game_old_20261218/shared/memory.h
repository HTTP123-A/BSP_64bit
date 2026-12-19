// memory.h - the game's heap, its pool of small blocks (all strings live there) and its locks.
#pragma once
#include "game.h"

namespace game {
// ---- heap: operator new / delete of the game. Memory that the game frees, or that we got from the game, goes through here
void* allocate(u32 bytes);
void release(void* block);
template <class T> T* allocateArray(s32 count) { return static_cast<T*>(allocate(static_cast<u32>(count) * sizeof(T))); }

// ---- locks
struct Lock { u8 system[0x18]; s32 depth; };                              // a CRITICAL_SECTION and how often it is held
static_assert(sizeof(Lock) == 0x1C);
void enter(Lock& lock);
void leave(Lock& lock);
class Guard {                                                             // holds a lock to the end of the block; null = nothing to hold
public:
    explicit Guard(Lock* lock) : lock_(lock) { if (lock_) enter(*lock_); }
    ~Guard() { if (lock_) leave(*lock_); }
    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;
private:
    Lock* lock_;
};

// ---- the list of one-of-a-kind objects that the game deletes at its end
struct Singletons { u32 allocator; Ref<Ref<void>> first, last, limit; Ref<Lock> lock; };
static_assert(sizeof(Singletons) == 0x14);
Singletons& singletons();

// ---- pool of small blocks: one ring of free blocks per size. Whoever gives a block back must name the size he asked for
void* poolAllocate(u32 bytes);
void poolRelease(void* block, u32 bytes);
}  // namespace game
