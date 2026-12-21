// harness.h - runs a function of the exe (its translation) and our replacement on inputs a test makes itself, and compares what the test says about the results.
// Linked by fn_tools/ora/mybuild.py with the memory image of the oracle, without its made-up cases:  python mybuild.py WORKTREE test.exe
#pragma once
#include "../../own/shared/containers.h"
#include "../../own/exe/addresses.h"
#include <cstdio>
#include <functional>
#include <string>
#include <vector>

namespace test {
// the unit group of a unit (+284) lives in units::RoleState::group. A case writes the shell's word: the exe reads it there, and our body's owner takes it from
// the shell when the body first asks (every case starts without owners, bsp_owners_reset). Asking the owner here would take the other words of the shell too early.
inline void setGroup(const void* unit, const void* group) {
    x32::m32(static_cast<x32::u32>(reinterpret_cast<std::uintptr_t>(unit)) + 0x284) = static_cast<x32::u32>(reinterpret_cast<std::uintptr_t>(group));
}
using namespace game;

struct Random {
    u64 state;
    u32 next() { state ^= state << 13; state ^= state >> 7; state ^= state << 17; return static_cast<u32>(state >> 16); }
    s32 below(s32 n) { return n > 0 ? static_cast<s32>(next() % static_cast<u32>(n)) : 0; }
    float number(float low, float high) { return low + (high - low) * static_cast<float>(next() & 0xFFFFFF) / 16777216.0f; }
    bool chance(int percent) { return below(100) < percent; }
};

// one call of either version; result = eax, number = st0
struct Run {
    bool own;
    u32 result;
    double number;
    u32 eax = 0, ebx = 0x11111111, esi = 0x22222222, edi = 0x33333333;    // what the next call finds there
    u32 operator()(u32 function, Word self, std::initializer_list<Word> arguments = {}, Word second = 0, bool isCounted = true);
    u32 prepare(u32 function, Word self, std::initializer_list<Word> arguments = {}, Word second = 0) {                   // the game's own version for both sides
        const bool before = own;
        own = false;
        (*this)(function, self, arguments, second, false);
        own = before;
        return result;
    }
};
using Case = std::function<std::string(Run&, Random&)>;                    // makes its inputs from Random, calls, and says what came out
void compare(const char* name, u32 function, int rounds, const Case& make); // function 0: a test of several functions together
void keepStandIn(u32 function);                                             // a function that a test replaced itself: ours does not take its place
extern bool quickReset;                                                   // between two cases the heap only forgets what was allocated (fast)
extern bool resetGlobals;                                                 // the globals of the game get their first values back before every case
extern u32 gameCaller;                                                    // a function of the game without a version of ours: both sides run it, ours calls our versions below it
extern bool (*hasStandIn)(u32 function);                                  // a test that puts its own answer in place of a game function names it here
extern bool quiet;                                                        // says only what differs
extern void (*putNotes)();                                                // puts note takers in the place of functions that we have replaced, too
struct Group { const char* name; void (*run)(); Group* next; Group(const char* n, void (*r)()); };

std::string say(const char* format, ...);
template <class T> T* fresh(s32 count = 1) { return static_cast<T*>(std::memset(allocate(static_cast<u32>(count) * sizeof(T)), 0, static_cast<size_t>(count) * sizeof(T))); }
std::string about(float v);                                               // a number that may differ a little between the two versions
extern float closeness;                                                   // how much: this part of the number, and at least a thousandth of this
inline std::string about(const Vec3& v) { return about(v.x) + about(v.y) + about(v.z); }
inline std::string say(const String& s) { return say("%d:%s ", s.length, std::string(s.view()).c_str()); }
}  // namespace test
