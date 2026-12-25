// dead_unit.h - the arguments of a script command that name nothing any more. When a unit dies its script table loses "Ptr" (928C80), so a list a mission made at the
// start still holds the table and the command gets the unit 0. The game read through it; here the command says so and does nothing.
#pragma once
#include "own/hot.h"

namespace script {
inline bool gone(const void* found, const char* command, const char* what = "the unit is dead or was never there") {
    if (found) return false;
    static int said = 0;
    if (said < 200) { ++said; x32::glog("script: %s: %s, nothing is done", command, what); }   // a mission may ask every second
    return true;
}
// a player's number of a command: 0..7
inline bool noPlayer(x32::s32 number, const char* command) {
    static const int one = 1;
    return gone(number >= 0 && number < 8 ? &one : nullptr, command, "there is no player of that number");
}
}  // namespace script
