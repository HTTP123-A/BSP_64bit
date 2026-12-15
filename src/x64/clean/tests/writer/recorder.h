// recorder.h - tests of functions that mostly call others: every call goes to a recorder, the same for the exe and for our version. Compared are
// the calls (in any order), all memory of the made-up world, and the result; numbers may differ in their last digits.
//
//   Callee{address, "name", "Tws", act}    T: the object in ecx counts, E: edx counts; then one letter for each word on the stack:
//       w a word   b a byte   f a number   s a String by address   v, V, M, 2, i three numbers, four, sixteen, two, one word by address   x not compared
//   act: what the call does and answers; leave(value) or number(value). Without it: rubbish in eax.
#pragma once
#include "harness.h"
#include <array>
#include <cmath>

namespace x32 { extern Rep* g_rep; }

namespace test::rec {
struct Call {
    Cpu& c;
    u32 result = 0x5EED;
    float number = 0;
    bool hasNumber = false;
    u32 self() const { return c.ecx; }
    u32 word(int i) const { return x32::m32(c.esp + 4 * static_cast<u32>(i)); }                                                    // from 1
    float real(int i) const { return std::bit_cast<float>(word(i)); }
    template <class T> T* at(int i) const { return x32::gp<T>(word(i)); }
    void leave(u32 value) { result = value; }
    void leave(const void* p) { result = addressOf(p); }
    void leaveNumber(float value) { number = value; hasNumber = true; }
};
using Act = void (*)(Call&);
struct Callee { u32 address; const char* name; const char* letters; Act act = nullptr; };

struct Record { std::string name; std::vector<u32> words; std::string text; bool used = false; };
inline std::vector<Record> records;
inline std::array<Callee, 600> callees;
inline int calleeCount = 0;
inline void note(const char* name, std::initializer_list<u32> words) { records.push_back({name, words, {}}); }      // something the test itself wants compared

// ---- the made-up world: one block of memory, then whatever the functions ask from the heap
constexpr u32 kHeap = 0x0D000000, kRoom = 0x80000, kMostHeap = 0x100000;
inline u8* const room = x32::gp<u8>(0x0EA00000);                          // in the far part of the test heap, which no case reaches
inline void* keep(u32 bytes) {                                            // memory for the whole test program; it starts as 0
    static u32 next = 0x0E900000;
    next += (bytes + 15) & ~15u;
    return x32::gp<void>(next - ((bytes + 15) & ~15u));
}
inline u32 roomUsed, heapStart = 0;
inline void startWorld() {
    if (heapStart == 0) heapStart = x32::m32(kHeap);
    constexpr u32 kOurs = 0x0E900000;                                     // the harness writes the used part of the heap again before each case: our tables must lie behind it
    if (heapStart + kMostHeap > kOurs) { std::printf("the heap of the test base reaches %08X: move keep() and room\n", heapStart); std::exit(2); }
    std::memset(room, 0, kRoom);
    std::memset(x32::gp<u8>(heapStart), 0, kMostHeap);
    x32::m32(kHeap) = heapStart;
    roomUsed = 0;
    records.clear();
}
template <class T = u32> T* make(u32 bytes = sizeof(T)) {
    T* made = reinterpret_cast<T*>(room + roomUsed);
    roomUsed += (bytes + 31) & ~15u;
    return made;
}
inline float slack = 1;                                                  // more for long sums, where the exe rounds differently
inline bool isOwnStack(u32 w) { return (w >= 0x08000000 && w < 0x08100000) || (w >= 0x7C000000 && w < 0x7E000000); }      // of the exe, of our code

// ---- recording
inline void addWords(Record& r, u32 address, int count) { for (int i = 0; i < count; ++i) r.words.push_back(address ? x32::m32(address + 4 * static_cast<u32>(i)) : 0); }
inline void record(const Callee& callee, Cpu& c) {                         // without a name: only asks something, how often does not matter
    if (!*callee.name) return;
    Record r{callee.name, {}, {}};
    int stack = 0;
    for (const char* p = callee.letters; *p; ++p) {
        if (*p == 'T') { r.words.push_back(isOwnStack(c.ecx) ? 1 : c.ecx); continue; }
        if (*p == 'E') { r.words.push_back(isOwnStack(c.edx) ? 1 : c.edx); continue; }
        const u32 w = x32::m32(c.esp + 4 * static_cast<u32>(++stack));
        switch (*p) {
            case 'x': break;
            case 'b': r.words.push_back(w & 0xFF); break;
            case 's': r.text += say(*x32::gp<String>(w)); break;
            case 'v': addWords(r, w, 3); break;
            case 'V': addWords(r, w, 4); break;
            case 'M': addWords(r, w, 16); break;
            case '2': addWords(r, w, 2); break;
            case 'i': addWords(r, w, 1); break;
            case 'S': r.text += std::string(x32::gp<char>(w)) ; break;
            default: r.words.push_back(isOwnStack(w) ? 1 : w);
        }
    }
    records.push_back(r);
}
template <int N> void stub(Cpu& c) {
    const Callee& callee = callees[N];
    record(callee, c);
    Call call{c};
    if (callee.act) callee.act(call);
    u32 words = 0;
    for (const char* p = callee.letters; *p; ++p) words += *p != 'T' && *p != 'E';
    c.esp += 4 + 4 * words;
    c.eax = call.result;
    c.ecx = c.edx = 0xDEAD0000;
    if (call.hasNumber) { c.top = (c.top - 1) & 7; c.st[c.top] = call.number; }
}
template <size_t... I> constexpr std::array<x32::Fn, sizeof...(I)> stubs(std::index_sequence<I...>) { return {&stub<I>...}; }
inline x32::Fn stubFor(const Callee& callee) {
    static constexpr auto all = stubs(std::make_index_sequence<600>());
    callees[static_cast<size_t>(calleeCount)] = callee;
    return all[static_cast<size_t>(calleeCount++)];
}
inline void forgetOurs(u32 address) {                                     // else the harness puts our own version where the recorder is
    for (x32::Rep** link = &x32::g_rep; *link; ) { if ((*link)->va == address) *link = (*link)->next; else link = &(*link)->next; }
}
inline void replaceCalls(std::initializer_list<Callee> list) {            // before the first check of a group
    for (const Callee& callee : list) { forgetOurs(callee.address); x32::set_fn(callee.address, stubFor(callee), "recorder"); }
}

// a table of functions for made-up objects. Entries that a test does not name stop the case
inline void unknownSlot(Cpu& c) { x32::gstop(&c, "a virtual function the test does not know"); }
struct Slot { int number; const char* name; const char* letters; Act act = nullptr; };
inline u32 makeTable(std::initializer_list<Slot> slots) {
    static u32 next = 0xA40000;
    const auto enter = [](x32::Fn f) { while (!x32::core_fn(next)) ++next; x32::set_fn(next, f, "recorder"); return next++; };
    static const u32 unknown = enter(unknownSlot);
    u32* table = static_cast<u32*>(keep(4 * 160));
    std::fill_n(table, 160, unknown);
    for (const Slot& s : slots) table[s.number] = enter(stubFor({0, s.name, s.letters, s.act}));
    return addressOf(table);
}

// ---- comparing
inline bool sameWord(u32 a, u32 b) {
    if (a == b) return true;
    static const bool isExact = std::getenv("EXACT") != nullptr;            // no tolerance: a four letter name or a flag can look like a small number
    if (isExact) return false;
    const float x = std::bit_cast<float>(a), y = std::bit_cast<float>(b);
    if (!std::isfinite(x) || !std::isfinite(y)) return std::isnan(x) && std::isnan(y);
    const auto isNumber = [](float f) { return f == 0 || (std::fabs(f) > 1e-12f && std::fabs(f) < 1e15f); };
    return isNumber(x) && isNumber(y) && std::fabs(x - y) <= slack * std::max(2e-5f, 2e-4f * std::max(std::fabs(x), std::fabs(y)));
}
inline std::string say(u32 w) {
    if (w >= addressOf(room) && w < addressOf(room) + kRoom) return test::say("+%X", w - addressOf(room));
    const float f = std::bit_cast<float>(w);
    return std::fabs(f) > 1e-9f && std::fabs(f) < 1e12f ? test::say("%.6g", f) : test::say("%X", w);
}
inline std::string say(const Record& r) {
    std::string t = r.name + "(";
    for (u32 w : r.words) t += say(w) + " ";
    return t + r.text + ")";
}
struct Seen { std::vector<Record> records; std::vector<u32> room, heap, globals; u32 result; double number; };
inline bool same(const Record& a, const Record& b) {
    if (a.name != b.name || a.text != b.text || a.words.size() != b.words.size()) return false;
    for (size_t i = 0; i < a.words.size(); ++i) if (!sameWord(a.words[i], b.words[i])) return false;
    return true;
}
inline std::string difference(Seen& exe, Seen& own, int check) {
    std::string t;
    static const bool isResultWanted = std::getenv("ALL_RESULTS") != nullptr;  // finds functions written without an answer although the exe leaves one
    if ((check & 1 || isResultWanted) && !sameWord(exe.result, own.result)) t += "result " + say(exe.result) + " / " + say(own.result) + "; ";
    if (check & 2 && std::fabs(exe.number - own.number) > 1e-4 * std::max(1.0, std::fabs(exe.number))) t += test::say("number %.7g / %.7g; ", exe.number, own.number);
    if (check & 8 && ((exe.result ^ own.result) & 0xFF)) t += test::say("answer %X / %X; ", exe.result & 0xFF, own.result & 0xFF);
    for (Record& r : own.records) {
        Record* found = nullptr;
        for (Record& e : exe.records) if (!e.used && same(e, r)) { found = &e; break; }
        if (found) found->used = r.used = true;
    }
    for (const Record& r : exe.records) if (!r.used) t += "only exe " + say(r) + "; ";
    for (const Record& r : own.records) if (!r.used) t += "only ours " + say(r) + "; ";
    const auto compareMemory = [&](const char* name, const std::vector<u32>& a, const std::vector<u32>& b) {
        int shown = 0;
        for (size_t i = 0; i < a.size() && shown < 8; ++i)
            if (!sameWord(a[i], b[i])) { t += test::say("%s%zX: ", name, 4 * i) + say(a[i]) + " / " + say(b[i]) + "; "; ++shown; }
    };
    compareMemory("+", exe.room, own.room);
    static const bool isHeapWanted = std::getenv("ALL_HEAP") != nullptr;     // what a function allocates counts in every test
    if (check & 4 || isHeapWanted) compareMemory("heap ", exe.heap, own.heap);
    compareMemory("global ", exe.globals, own.globals);
    return t;
}
enum Check { kResult = 1, kNumber = 2, kHeapToo = 4, kAnswer = 8 };
// BODY(Run&, Random&): makes the world (after startWorld), then calls. globals: words outside the world that count as well
template <class BODY> void check(const char* name, u32 function, int rounds, int what, std::initializer_list<u32> globals, BODY body) {
    const std::vector<u32> places(globals);
    compare(name, function, rounds, [=](Run& run, Random& random) -> std::string {
        static Seen exe;
        startWorld();
        body(run, random);
        Seen seen{records, {}, {}, {}, run.result, run.number};
        seen.room.assign(reinterpret_cast<u32*>(room), reinterpret_cast<u32*>(room + roomUsed));
        seen.heap.assign(x32::gp<u32>(heapStart), x32::gp<u32>(heapStart) + std::min(kMostHeap, 0x8000u) / 4);
        for (u32 place : places) seen.globals.push_back(x32::m32(place));
        if (!run.own) { exe = seen; return ""; }
        return difference(exe, seen, what);
    });
}
// a block of numbers that look like numbers
inline void fillNumbers(void* block, u32 bytes, Random& r, float size = 100) { for (u32 i = 0; i < bytes / 4; ++i) static_cast<float*>(block)[i] = r.number(-size, size); }
inline u32 block(Random& r, u32 bytes = 0x200) { void* b = make(bytes); fillNumbers(b, bytes, r, 50); return addressOf(b); }
}  // namespace test::rec
