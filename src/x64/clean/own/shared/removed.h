// removed.h - the body of a row whose function the game no longer reaches (network play was removed). If a caller ever reaches it anyway, the game stops
// with the name of the function instead of running the exe's code on words that live in 64-bit owners. The judge prints it as "C++ stops: ... removed: NAME";
// MOD_CHANGES lines of the kind removal with that text in their judge column let the gate take it as on purpose (tools/faultsim/gate/weigh.py).
#pragma once
#include "own/shared/handles.h"
#include <cstdio>
#include <cstdlib>

namespace game {
[[noreturn]] inline void removedRow(const char* name) {
    char text[200]; std::snprintf(text, sizeof text, "removed: %s (network play was removed, no caller is left)", name);
    ownerSay(text, true); std::abort();
}
}  // namespace game
