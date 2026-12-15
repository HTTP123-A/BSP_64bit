// notes.h - for tests of functions that call much of the game: every call goes to a note taker instead, the same for the exe and for our version.
// It writes down who was called with what, and answers something made from that and from the seed of the case.
#pragma once
#include "harness.h"

namespace test {
inline std::string notes, lastNote;
inline u32 seed, worldFirst, worldEnd;                                    // the made-up objects of the test lie there, at the same place for both sides

inline void startNotes(u32 newSeed) { notes.clear(); lastNote.clear(); seed = newSeed; }
inline std::string nameOf(u32 value) {
    if (value >= worldFirst && value < worldEnd) return say("+%X", value - worldFirst);
    return value < 0x08000000 ? say("%X", value) : "elsewhere";           // stack, heap, texts of this program
}
inline u32 answer(const std::string& note) {
    u32 hash = seed;
    for (char c : note) hash = (hash ^ static_cast<u8>(c)) * 0x01000193;
    hash ^= hash >> 15; hash *= 0x2C1B3CE5; hash ^= hash >> 12;
    if (note != lastNote) notes += note + "; ";                           // asking the same twice in a row is no difference
    lastNote = note;
    return hash;
}
inline u32 argument(const Cpu& c, int i) { return x32::m32(c.esp + 4 * static_cast<u32>(i)); }                                        // from 1
inline float floatArgument(const Cpu& c, int i) { return std::bit_cast<float>(argument(c, i)); }
inline void leaveStub(Cpu& c, int words, u32 eax) {
    c.esp += 4 + 4 * static_cast<u32>(words);
    c.eax = eax;
    c.ecx = c.edx = 0xDEAD0000;
}
inline void leaveStubFloat(Cpu& c, int words, float number) {
    c.top = (c.top - 1) & 7;
    c.st[c.top] = number;
    leaveStub(c, words, 0x5EED);
}
enum Result { kAny, kYesNo, kNumber };
struct Stub { const char* name; int words; Result result; u32 bytes, floats; };                                                      // bit i: argument i is a byte, a float
template <const Stub* STUB> void note(Cpu& c) {
    std::string text = say("%s(%s", STUB->name, nameOf(c.ecx).c_str());
    for (int i = 1; i <= STUB->words; ++i)
        text += STUB->bytes >> i & 1 ? say(" %X", argument(c, i) & 0xFF) : STUB->floats >> i & 1 ? say(" %.2f", floatArgument(c, i)) : " " + nameOf(argument(c, i));
    const u32 hash = answer(text + ")");
    if (STUB->result == kNumber) leaveStubFloat(c, STUB->words, static_cast<float>(hash % 4000) * 0.25f);
    else leaveStub(c, STUB->words, STUB->result == kYesNo ? (hash & 0xFFFFFF00) | (hash >> 8 & 1) : hash);
}
#define STUB(NAME, WORDS, RESULT, BYTES, FLOATS) static constexpr Stub s_##NAME{#NAME, WORDS, RESULT, BYTES, FLOATS}

inline u32 addressFor(x32::Fn f) {                                        // an address for a table of functions: one of the exe that no test here calls
    static u32 next = 0xA40000;
    while (!x32::core_fn(next)) ++next;
    x32::set_fn(next, f, "note");
    return next++;
}
}  // namespace test
