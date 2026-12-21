// observers.h - the observer registry of observers.cpp (DESIGN H1 section 12 B2): a link joins a watched object and a watcher, both named by the address of
// their endpoint (an Observer / ObserversWatched part of a guest object); the links themselves are host objects.
#pragma once
#include "game.h"

namespace game::observers {
using Hear = void (*)(u32 key, u32 teller, int slot);                    // a host watcher hears slot 1, 2 or 3 of the object it watches (its key, the teller's)
void watchKeys(u32 watched, u32 watcher);                                 // the same by keys: a host watcher has no guest object, only a key
void unwatchKeys(u32 watched, u32 watcher);
void hostWatcher(u32 key, Hear hear);                                     // the key watches through hear() instead of the slots of a guest object
void endHostWatcher(u32 key);                                             // every link of the key goes (as 695870)
void watch(const void* watched, const void* watcher);                    // 694A60: a second registration of the same pair counts up
void unwatch(const void* watched, const void* watcher);                  // 6952A0: counts down, the link goes at zero
bool isWatching(const void* watched, const void* watcher);               // 694AF0
s32 count(const void* endpoint);                                         // how many links the endpoint has (the exe read the count of its array, +8)
void tellEach(const void* self, int slot);                               // 696330 / 696340: slot 1 or 2 of each watcher of self, with self
}  // namespace game::observers
