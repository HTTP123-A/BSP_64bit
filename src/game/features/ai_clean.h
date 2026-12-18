// ai_clean.h - what the two files share that put our AI (modules/ai/clean) into the game: ai_clean.cpp (land, pilots, installing), ai_clean_flight.cpp
// (formation flight, clocks).
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "ultra.h"
#include "../../modules/ai/game_calls.h"

namespace ultra::aiclean {
struct Switch { const char* key; bool on; };                                 // [ai_clean] key
struct Row {                                                                 // one function of the game and ours in its place
    uintptr_t va;
    const char* name;
    const void* function;
    unsigned stackBytes;
    const Switch* group;
    volatile long* calls;
};
struct Rows { const Row* row; int count; };
Rows FlightRows();
// The older copy's jump must stand at va: ours takes its place. false = somebody else is there, logged
bool replaceOlderCopy(uintptr_t va, const char* name, const void* function, unsigned stackBytes, volatile long* calls);
extern Switch g_formation, g_clocks;
}  // namespace ultra::aiclean
