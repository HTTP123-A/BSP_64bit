// acq_rel.h - LoadAcquire / StoreRelease of the shared-memory links, one definition (tidy2 23.12). They were copied word for word into
// entry_ipc.h, file_table.h, vfs_link.h, world_link.h (both) and world_motion_link.h, world_shots_link.h (LoadAcquire), which now take them
// with a using-declaration. Compiler barriers only: x64 / x86 keep store order and load order, the barrier stops the compiler moving the
// access. world_motion_link.h and world_shots_link.h keep their own StoreRelease (a second barrier after the store).
#pragma once
#include <stdint.h>
#include <intrin.h>

namespace bspsync {
inline uint32_t LoadAcquire(const volatile uint32_t* p) { const uint32_t v = *p; _ReadWriteBarrier(); return v; }
inline void StoreRelease(volatile uint32_t* p, uint32_t v) { _ReadWriteBarrier(); *p = v; }
}  // namespace bspsync
