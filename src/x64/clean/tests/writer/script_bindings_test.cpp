// script_bindings_test.cpp - every function that scripts call, our version against the exe's: the same made-up objects, the same Lua arguments; compared are the answer to the script,
// the calls of other functions with their arguments, the objects and the globals. Whole numbers and pointers have to be the same, only values that look like floats get room.
//   ONLY=name or address ROUNDS=60 SEED=1 EACH=1 ./t bindings
//   DEAD=1 ./t bindings: no comparison; every unit argument in turn is a unit that is gone (its table with Dead = true and a null Ptr, as the game leaves
//   it), and the exe's function runs. One line for each argument: what the exe does with it. own/lua64/dead_units.inc is made from it (tests/dead_units/make.py)
// Stand-ins answer for the functions of the game (script_data.inc). What a stand-in hides is not tested: that 0x68A670 writes 64 bytes was not seen here.
#include "harness.h"
#include "mission_world.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <memory>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif
namespace x32 { extern Rep* g_rep; bool set_fn(u32 va, Fn fn, const char* name); u32 host_fn(const char* name, Fn fn); u32 gpages(u32 bytes, u32 at, bool commit, u32 protect); }
namespace ori { int enter(x32::Fn function, x32::Cpu& cpu, int budget); [[noreturn]] void stop(int status); extern x32::u32 g_fault; extern std::string g_note; }
namespace bindings {
using namespace x32;
static u32 pages(u32 bytes) { return x32::gpages(bytes, 0, true, 4); }
struct Function { u32 address; const char *name, *arguments; };
struct Stub { u32 address; const char* kinds; char answer; bool isQuestion; const char* name; };
#include "../script_data.inc"
// virtual functions by place in the table and number of arguments; everything else: plain arguments, hashed answer. Kinds as in script_data.inc
struct Slot { u32 offset, arguments; const char* kinds; char answer; bool isQuestion; };
static const Slot kSlots[] = {
    {0x1B8, 0, "", '-', false}, {0x1D8, 3, "...", '-', false}, {0x23C, 0, "", '-', false}, {0x60, 0, "", 'p', true},
    {0x0C, 2, "s.", '-', false}, {0x0C, 0, "", 'i', true}, {0x14, 0, "", 'c', true}, {0x20, 0, "", 'p', true}, {0x2C, 3, "..-", '-', false}, {0x2C, 0, "", 'p', true}, {0x34, 1, "O", 'O', true},
    {0x38, 0, "", 'f', true}, {0x40, 1, "3", '-', false}, {0x48, 1, ".", 'b', true}, {0x4C, 1, "B", '-', true}, {0x5C, 1, ".", 'b', true}, {0x88, 1, "m", '-', false}, {0x98, 3, "..m", '-', false},
    {0x114, 0, "", 'p', true}, {0x118, 1, "3", '-', false}, {0x120, 1, "m", '-', false}, {0x12C, 0, "", 'i', true}, {0x138, 2, "-s", '-', false}, {0x140, 0, "", 'p', true}, {0x178, 1, "X", '-', true},
    {0x194, 2, "s-", '-', false}, {0x198, 3, "s-q", '-', false}, {0x19C, 2, "s-", '-', false}, {0x1A0, 3, "s..", '-', false}, {0x210, 0, "", 'b', true}, {0x238, 0, "", 'i', false},
};

// ---- a small random source, the same for both versions
static u64 mix(u64 x) { x ^= x >> 30; x *= 0xBF58476D1CE4E5B9ull; x ^= x >> 27; x *= 0x94D049BB133111EBull; return x ^ x >> 31; }
static u64 state;
static u32 next() { return static_cast<u32>(mix(state += 0x9E3779B97F4A7C15ull) >> 20); }
static int below(int n) { return static_cast<int>(next() % static_cast<u32>(n)); }
static bool chance(int percent) { return below(100) < percent; }
static float number(float low, float high) { return low + (high - low) * static_cast<float>(next() & 0xFFFFF) / 1048576.0f; }
static u32 bits(float f) { return std::bit_cast<u32>(f); }

// ---- the objects
constexpr u32 kObjects = 16, kBytes = 0x2400, kFirstBytes = 0x7200, kAll = kFirstBytes + (kObjects - 1) * kBytes, kSlotsInTable = 0x260 / 4, kFirstNumber = 100;
static u32 arena, table, rows, text;
static u32 objectAt(u32 i) { return i == 0 ? arena : arena + kFirstBytes + (i - 1) * kBytes; }        // the first one is the game: it is longer
static u32 numberOf(u32 address) { const u32 in = address - arena; return in < kFirstBytes ? 0 : 1 + (in - kFirstBytes) / kBytes; }
static u32 randomWord(u32 object) {                                         // pointers only lead to later objects: no endless lists
    const int kind = below(100);
    if (kind < 55 && object + 1 < kObjects) return objectAt(object + 1 + static_cast<u32>(below(static_cast<int>(kObjects - object - 1))));
    if (kind < 72) return 0;
    if (kind < 88) return static_cast<u32>(below(9));
    return bits(number(-60, 120));
}
static void fillObjects() {
    for (u32 i = 0; i < kObjects; ++i) {
        const u32 o = objectAt(i);
        for (u32 at = 0; at < (i == 0 ? kFirstBytes : kBytes); at += 4) m32(o + at) = randomWord(i);
        for (u32 at : {0u, 0x310u, 0x72Cu}) m32(o + at) = table;
        m16(o + 0x174) = static_cast<u16>(kFirstNumber + i);
        static const u32 names = pages(0x1000);                             // the name of an object in the scripts
        snprintf(gp<char>(names + 8 * i), 8, "%u", kFirstNumber + i); m32(o + 0x178) = 3; m32(o + 0x17C) = names + 8 * i;
        m32(o + 0x3CC) = static_cast<u32>(below(6));                         // planes of a squadron
        m32(o + 0x80) = static_cast<u32>(6 + below(4));                      // kind of weapon
        m32(o + 0x1FE4) = 0;                                                 // no network game
        m8(o + 0x5E) = static_cast<u8>(below(2));
        m32(o + 0x18EC) = static_cast<u32>(below(8)); m32(o + 0x1424) = static_cast<u32>(below(8));
        for (u32 at = 0x18CC; i == 0 && at < 0x18EC; at += 4) m32(o + at) = objectAt(1 + static_cast<u32>(below(kObjects - 1)));      // the players
        for (u32 at = 0x21A4; i == 0 && at < 0x21C4; at += 4) m32(o + at) = objectAt(1 + static_cast<u32>(below(kObjects - 1)));      // and their objectives
        if (i == 0 && chance(60)) m8(o + 0x624) = m8(o + 0x218C) = 0;
        m32(o + 0x19C) = m32(o + 0x1A0) = 0;                                 // a text of the game: empty
        m32(o + 0x34C) = m32(o + 0x348) + 4 * static_cast<u32>(below(4));
        for (u32 at : {0x38u, 0x44u, 0x48u}) if (m32(o + at) - arena >= kAll || m32(o + at) <= o) m32(o + at) = 0;      // lists end with 0 and have no circle
        if (chance(50)) m8(o + 0xC8) = static_cast<u8>(below(2));
        if (chance(50)) m32(o + 0x3C) = 0;
        if (chance(40)) { m32(o + 4) = m32(o + 8) = rows + 0xF00; m32(rows + 0xF00) = objectAt(3 + static_cast<u32>(below(8))); }      // a list whose first word is its first member
        if (chance(60)) { const u32 count = static_cast<u32>(below(4)); m32(o + 0x530) = m32(o + 0x52C) + 0x24 * count; }
        if (chance(80)) for (u32 at : {0xA0u, 0xA4u, 0x84u, 0x500u, 0x150u}) m32(o + at) = bits(number(0, 90));
    }
}
static void setGlobals() {
    m32(0xE188A8) = objectAt(0); m32(0xE198C4) = objectAt(1); m32(0xE188D8) = objectAt(2 + static_cast<u32>(below(6))); m32(0xF8D39C) = objectAt(3); m32(0xE18680) = objectAt(4); m32(0xF8A0C4) = objectAt(5); m32(0xF8BC4C) = objectAt(6); m32(0x109CEEC) = objectAt(7); m32(0xF8BBD8) = objectAt(8); m32(0xF88C30) = objectAt(9);
    m32(0xF89A0C) = 0; m32(0xF89A10) = 200; m32(0xF89A54) = rows; m32(0xF876A4) = bits(812.5f); m16(0xF876B8) = static_cast<u16>(below(2)); m8(0xF88988) = static_cast<u8>(below(2));
    for (u32 i = 0; i < 200; ++i) m32(rows + 16 * i + 12) = i >= kFirstNumber && i < kFirstNumber + kObjects ? objectAt(i - kFirstNumber) : 0;
}

// ---- what is written down
struct Word { u32 value; };
struct Record { const char* name; u32 id; std::vector<u32> words; std::string texts; };
static std::vector<Record> seen[2];
static int side;                                                            // 0 = ours, 1 = the exe's
static u32 entryStack, questions;
static const Function* current;
static std::map<u32, u32> slotArguments;                                    // slot -> arguments, learned from our version
static bool active;
static u32 faultAt;
static int leaveReason;                                                     // 1 fault, 2 too many calls, 3 a virtual call ours does not make
[[noreturn]] static void leave(int reason) { leaveReason = reason; ori::stop(1); }
static std::string textAt(u32 p) { return p ? std::string(gp<char>(p), strnlen(gp<char>(p), 60)) : "null"; }
static u32 fast(u32 va, u32 a, u32 b = 0, std::initializer_list<u32> st = {});
static u32 toGuest(const std::string& s);
static void noteBag(Record& e, u32 bag) {                                    // properties of a new unit
    for (const char* name : {"Party", "Race", "Skill", "OwnerPlayer", "Behaviour", "CamoColor", "Type", "Weight"}) { const u32 p = fast(0x8F2260, bag, 0, {toGuest(name)}); e.words.push_back(p ? m32(p + 0xC) : 0xFFFFFFFF); }
}
static void note(Record& e, char kind, u32 value) {
    const auto floats = [&](int n) { for (int i = 0; i < n; ++i) e.words.push_back(m32(value + 4 * i)); };
    switch (kind) {
        case '-': case 'I': case 'o': case 'O': case 'q': case 'X': case 'B': case 'H': case 'S': case 'R': case 'L': case 'P': case 'Z': return;
        case 's': e.texts += (m32(value) ? textAt(m32(value + 4)) : "") + "|"; return;
        case '1': e.words.push_back(m32(value)); return;                     // one word
        case 'A': for (u32 i = 0; i < m32(value + 4) && i < 20; ++i) e.words.push_back(m32(m32(value) + 4 * i)); return;       // an array of units
        case 'V': for (u32 a = m32(value + 4); a != 0 && a != m32(value + 8) && a < m32(value + 8); a += 8) e.texts += textAt(m32(a + 4)) + "|"; return;       // a list of texts
        case 'D': e.texts += m8(value + 8) ? textAt(m32(value + 4)) + "!|" : "none|"; return;       // a text that may be missing
        case 'c': e.texts += textAt(value) + "|"; return;
        case '3': return floats(3);
        case '8': return floats(8);
        case '7': return floats(7);
        case 'G': for (u32 a = m32(value + 4); a != 0 && a < m32(value + 8); a += 16) { e.words.push_back(m32(a)); e.texts += (m32(a + 4) ? textAt(m32(a + 8)) : "") + "|"; noteBag(e, m32(a + 12)); } return;      // new units
        case 'F': e.words.push_back(m32(value + 0x14)); value += 0x18; return floats(16);         // a reference
        case '#': return floats(12);
        case 'm': return floats(16);
        case 'T': e.words.push_back(m16(value)); e.words.push_back(m32(value + 0x14)); if (m8(value)) e.words.push_back(m32(value + 4)); else if (m8(value + 1)) for (int i = 2; i < 5; ++i) e.words.push_back(m32(value + 4 * i)); return;
        case 'M': {
            static const std::map<int, const char*> kParts = {{158, "Wbw"}, {128, "W"}, {127, "W"}, {91, "bhww"}, {188, "bb"}, {123, "bw"}, {211, "wb"}, {212, "ww"}, {191, "wb"}, {159, "b"}, {160, "w"}, {131, "bwb"}, {75, "bbwwwb"}, {144, "wwww"}, {21, "w"}};
            const u8 number = m8(value + 0x10);
            e.words.push_back(m32(value)); e.words.push_back(number); e.words.push_back(m32(value + 4)); e.words.push_back(m16(value + 0x18)); e.words.push_back(m8(value + 0x1A));
            const auto k = kParts.find(number);
            u32 at = value + 0x1C;
            if (k != kParts.end()) for (const char* p = k->second; *p; ++p, at += 4) e.words.push_back(*p == 'b' ? m8(at) : *p == 'h' ? m16(at) : m32(at));
            if (number == 21) for (u32 c = value + 0x7C; m8(c) != 0; ++c) e.words.push_back(m8(c));      // the text of the end screen
            return; }
        default: e.words.push_back(value);
    }
}
static u64 hashOf(u32 id, u32 ecx, const u32* arguments, u32 n, const char* kinds) {
    u64 h = mix(state ^ id * 0x9E3779B97F4A7C15ull);
    const auto add = [&](u32 v) { if (v - arena < kAll || v < 0x400) h = mix(h ^ v); };
    add(ecx);
    for (u32 i = 0; i < n; ++i) if (kinds[i] == '.') add(arguments[i]);
    return h;
}
static void fillOut(char kind, u32 to, u64 h) {
    const auto f = [&](int i, float scale) { m32(to + 4 * i) = bits(static_cast<float>(static_cast<int>(mix(h + i) % 2000) - 1000) / 1000.0f * scale); };
    if (to < 0x10000) return;
    if (kind == 'S') { m32(to) = m32(to + 4) = 0; if (h & 1) fast(0x41E870, to, 0, {toGuest("EngineJam")}); }
    if (kind == 'R') { m32(to) = objectAt(2 + h % 12); m32(to + 4) = objectAt(2 + (h >> 8) % 12); m32(to + 8) = 1; }
    if (kind == 'L') {                                                       // a list of texts
        const u32 n = h % 4, list = n ? fast(0xBF681B, 0, 0, {8 * n}) : 0;
        for (u32 i = 0; i < n; ++i) { m32(list + 8 * i) = m32(list + 8 * i + 4) = 0; fast(0x41E870, list + 8 * i, 0, {toGuest(h >> (8 + i) & 1 ? "EngineJam" : "two words")}); }
        m32(to + 4) = list; m32(to + 8) = m32(to + 12) = list + 8 * n;
    }
    if (kind == 'Z') for (int i = 0; i < 3; ++i) f(i, 90);
    if (kind == 'I') m32(to) = h % 60;
    if (kind == 'o') f(0, 30);
    if (kind == 'O') for (int i = 0; i < 3; ++i) f(i, 300);
    if (kind == 'B') for (int i = 0; i < 6; ++i) f(i, 60);
    if (kind == 'q') m8(to) = h & 1;
    if (kind == 'H') { m32(to) = h % 5 ? objectAt(2 + h % 12) : 0; f(3, 20); }
    if (kind == 'X') { m8(to) = h & 1; m8(to + 1) = h >> 1 & 1; m16(to + 2) = 0; m32(to + 4) = objectAt(2 + h % 12); for (int i = 2; i < 5; ++i) f(i, 300); }
}
static u32 classNames;
static bool fewFree, hasMap; static u32 placesAsked;
static void answer(Cpu& c, char kind, u64 h, u32 out) {
    const u32 pick = static_cast<u32>(h >> 8) % 100;
    u32 v = objectAt(4 + static_cast<u32>(h >> 16) % 12);
    switch (kind) {
        case 'f': c.top = (c.top - 1) & 7; c.st[c.top] = static_cast<double>(static_cast<int>(h >> 12 & 0xFFF) - 1000) / 16.0; break;
        case 'b': v = h >> 20 & 1; break;
        case 'z': h = mix(state + ++placesAsked); v = fewFree ? (h >> 20 & 255) == 0 : h >> 20 & 1; break;       // is this place free?
        case 'r': v = pick < 90 ? objectAt(14) : 0; if (v) { const u32 names = classNames; strcpy(gp<char>(names), "PlaneSquadronGen"); strcpy(gp<char>(names + 64), "Ship"); m32(v + 0xC) = names + (h >> 20 & 1) * 64; m32(v + 0x10) = h >> 21 & 1; } break;       // a unit in the scene
        case 'c': v = text; break;
        case 'O': v = out; break;
        case 'N': v = c.ecx; m32(v) = table; m16(v + 0x174) = kFirstNumber + 13; break;
        case 't': v = text; break;
        case 'i': v = static_cast<u32>(h >> 16) % 5; break;
        case '-': v = 0x00DEAD00; break;
        default: if (pick >= 80) v = pick < 88 ? 0 : static_cast<u32>(h >> 24) % 8;
    }
    c.eax = v;
}
// n = a number in a register
static void record(Cpu& c, const char* name, u32 id, const char* kinds, char result, bool isQuestion, u32 ecx, u32 edx, bool registers) {
    if (++questions > 400000) leave(2);
    if (id == 0xBF6713) { faultAt = id; leave(1); }                          // a list that is broken: the exe would have ended
    const u32 n = static_cast<u32>(strlen(kinds)), esp = c.esp;
    const u32* a = gp<u32>(esp + 4);
    if (registers && kinds[-2] == '.' && ecx < 0x10000) { faultAt = id; leave(1); }        // work on no object: the exe would have ended
    const u64 h = hashOf(id, registers && kinds[-2] != '-' ? ecx : 0, a, n, kinds);
    u32 out = 0;
    for (u32 i = 0; i < n; ++i) if (strchr("IoOqXBHSRLZ", kinds[i])) { fillOut(kinds[i], a[i], h + i); if (!out) out = a[i]; }
    if (registers && kinds[-2] == 'P') { fillOut('o', ecx, h); fillOut('o', ecx + 4, h >> 7); }      // two numbers
    if (result == 'O' && !out) { out = ecx; memset(gp(ecx), 0, 0x2C); }                // a message that a function of the game fills
    if (id == 0xB6DB70) m32(ecx + 0x5C) |= 2;                                // the place of the camera is up to date now
    if (!isQuestion) {
        Record e{name, id, {}, {}};
        if (registers) { note(e, kinds[-2], ecx); note(e, kinds[-1], edx); } else e.words.push_back(ecx);
        for (u32 i = 0; i < n; ++i) note(e, kinds[i], a[i]);
        seen[side].push_back(std::move(e));
    }
    answer(c, result, h, out);
    if (id == 0x71C4F0 && hasMap) { const auto f = [](u32 at) { return std::bit_cast<float>(m32(at)); }; const u32 g = objectAt(0); c.eax = f(a[0]) < f(g + 0x711C) || f(a[0]) > f(g + 0x7128) || f(a[0] + 8) > f(g + 0x7124) || f(a[0] + 8) < f(g + 0x7130); }      // outside of the map
    if (!registers && id == 0x5C && a[0] == 1) c.eax = 1;                    // everything is of kind 1
    c.ecx = 0x0C0C0C0C; c.edx = 0x0D0D0D0D;
    c.esp = esp + 4 + 4 * n;
}
static u32 realCallee = 0;                                                  // DEAD: this one is not a stub now, the exe's own runs
template <u32 N> static void stubBody(Cpu& c) { const Stub& s = kStubs[N]; if (realCallee && s.address == realCallee) return core_fn(s.address)(c); if (hasMap && s.address == 0x4BC120) return core_fn(0x4BC120)(c); record(c, s.name, s.address, s.kinds + 2, s.answer, s.isQuestion, c.ecx, c.edx, true); }
static const char* plainKinds(u32 n) { static const char dots[] = "................................"; return dots + 32 - n; }
static void slotBody(Cpu& c, u32 slot) {
    u32 n;
    if (slot == 0x5C) n = 1;                                                 // also asked by the exe's own reading of arguments
    else if (side == 0) {
        if (m32(c.esp) != 0xC0DE) { faultAt = slot; leave(3); }              // only calls by our C++ have a number of arguments that can be seen
        slotArguments[slot] = n = (entryStack - c.esp - 4) / 4;
    } else { const auto k = slotArguments.find(slot); if (k != slotArguments.end()) n = k->second;
        else {                                                               // the exe asks something ours does not need to know
            const Slot* s = std::find_if(std::begin(kSlots), std::end(kSlots), [&](const Slot& x) { return x.offset == slot && x.isQuestion; });
            if (s == std::end(kSlots)) { faultAt = slot; leave(3); }
            n = s->arguments;
        }
    }
    if (n > 20) leave(1);
    for (const Slot& s : kSlots) if (s.offset == slot && s.arguments == n) return record(c, "virtual", slot, (std::string("..") + s.kinds).c_str() + 2, s.answer, s.isQuestion, c.ecx, 0, false);
    record(c, "virtual", slot, plainKinds(n), 'p', false, c.ecx, 0, false);
}
template <u32 N> static void slotStub(Cpu& c) { slotBody(c, 4 * N); }
template <u32... I> static void installStubs(std::integer_sequence<u32, I...>) { (set_fn(kStubs[I].address, stubBody<I>, "test"), ...); }
template <u32... I> static void installTable(std::integer_sequence<u32, I...>) { static std::string names[] = {"slot_" + std::to_string(I)...};      // the table knows a function by its name
    ((m32(table + 4 * I) = host_fn(names[I].c_str(), slotStub<I>)), ...); }

// ---- Lua
static u32 fast(u32 va, u32 a, u32 b, std::initializer_list<u32> st) {
    const u32* s = st.begin();
    switch (st.size()) {
        case 0: return game::callRegisters(va, a, b);
        case 1: return game::callRegisters(va, a, b, {s[0]});
        case 2: return game::callRegisters(va, a, b, {s[0], s[1]});
        case 3: return game::callRegisters(va, a, b, {s[0], s[1], s[2]});
        default: return game::callRegisters(va, a, b, {s[0], s[1], s[2], s[3]});
    }
}
static u32 toGuest(const std::string& s) { static u32 buffer = pages(0x10000); strcpy(gp<char>(buffer), s.c_str()); return buffer; }
static u32 lua;
static std::string answerText;
static void takeAnswer(Cpu& c) { const u32 sp = c.esp, t = fast(0xA67810, c.ecx, 1, {0}); answerText = t ? gp<char>(t) : "?"; c.eax = 0; c.esp = sp + 4; }
static void (*body)(Cpu&);
static void runBody(Cpu& c) { entryStack = c.esp; active = true; body(c); active = false; }
static const char kPrelude[] = R"L(
function show(v, d) local t = type(v)
  if t == "table" then if v.IsUnit then return "unit" .. v.IsUnit end; if d > 3 then return "deep" end
    local k = {}; for i in pairs(v) do k[#k + 1] = i end; table.sort(k, function(a, b) return tostring(a) < tostring(b) end)
    local s = "{"; for _, i in ipairs(k) do s = s .. " " .. tostring(i) .. "= " .. show(v[i], d + 1) end; return s .. " }" end
  if t == "number" then return string.format("%.7g", v) end; return t == "userdata" and "userdata" or t .. ":" .. tostring(v) end
function go(...) local r = {pcall(f, ...)}; local s = "" .. table.maxn(r); for i = 1, table.maxn(r) do s = s .. " ; " .. show(r[i], 0) end; answer(s) end
thisTable = {}
VehicleClass = {[0] = {Race = 1}, {Race = 2}, {Race = 4}, {Race = 'x'}, {}, {Race = 3}}
)L";
static void script(const std::string& s) {
    const u32 r = fast(0xA6A190, lua, toGuest(s)), q = r ? r : fast(0xA680E0, lua, 0, {0, 0});
    if (q) { const u32 t = fast(0xA67810, lua, static_cast<u32>(-1), {0}); printf("Lua: %s\n", t ? gp<char>(t) : "?"); fast(0xA673E0, lua, 0); }
}
static void newLua() {
    lua = fast(0xA6A260, 0);
    for (u32 f : {0xA67210u, 0xA61C50u, 0xA63910u, 0xA66010u, 0xA64190u}) { const u32 t = fast(0xA673D0, lua); fast(f, lua); fast(0xA673E0, lua, t); }
    static const u32 answerFunction = host_fn("answer", takeAnswer), bodyFunction = host_fn("f", runBody);
    fast(0xA67B20, lua, answerFunction, {0}); fast(0xA67E40, lua, static_cast<u32>(-10002), {toGuest("answer")});
    fast(0xA67B20, lua, bodyFunction, {0}); fast(0xA67E40, lua, static_cast<u32>(-10002), {toGuest("f")});
    script(kPrelude);
    for (u32 i = 0; i < kObjects; ++i) {                                     // the tables of the units, as the game makes them
        fast(0xA67BC0, lua, 1); m32(m32(lua + 8) - 16) = objectAt(i); m32(m32(lua + 8) - 8) = 2;       // no function of the exe pushes a pointer
        fast(0xA67E40, lua, static_cast<u32>(-10002), {toGuest("pointer")});
        char s[200]; snprintf(s, sizeof s, "thisTable['%u'] = {ID = %u, Ptr = pointer, IsUnit = %u}", kFirstNumber + i, kFirstNumber + i, i); script(s);
    }
    fast(0xA67BC0, lua, 1); m32(m32(lua + 8) - 16) = 0; m32(m32(lua + 8) - 8) = 2; fast(0xA67E40, lua, static_cast<u32>(-10002), {toGuest("pointer")});       // a null Ptr is a pointer, too
    script("gone = {ID = 250, Ptr = pointer, Dead = true, Name = 'EngineJam', Party = 1, Class = {ID = 5, Name = 'x', HP = 900}, IsUnit = 99}");
}
static int goneAt = -1;                                                       // DEAD: this argument is a unit that is gone, and all arguments are given
static std::string livingCall, goneCall;                                    // the same arguments, with a living unit and with the one that is gone
static std::string makeArguments(const Function& f) {
    std::vector<std::string> kinds(1);
    for (const char* p = f.arguments; *p; ++p) if (*p == ',') kinds.emplace_back(); else kinds.back() += *p;
    if (!*f.arguments) kinds.clear();
    if (goneAt < 0 && chance(45)) kinds.push_back(chance(50) ? "n" : "bi");
    if (goneAt < 0 && kinds.size() > 1 && chance(25)) kinds.resize(1 + static_cast<size_t>(below(static_cast<int>(kinds.size()))));
    std::string s; int number_ = -1; livingCall = goneCall = "";
    for (const std::string& k : kinds) {
        if (++number_ == goneAt) {                                           // a list: the one that is gone comes first, a living one behind it
            const bool isList = k.find_first_of("LU") != std::string::npos;
            const std::string one = "thisTable['" + std::to_string(kFirstNumber + 2 + static_cast<u32>(below(7))) + "']", two = "thisTable['" + std::to_string(kFirstNumber + 2 + static_cast<u32>(below(7))) + "']";
            livingCall = s + (s.empty() ? "" : ", ") + (isList ? "{" + one + ", " + two + "}" : one); goneCall = s + (s.empty() ? "" : ", ") + (isList ? "{gone, " + two + "}" : "gone");
            s = livingCall; continue;
        }
        char b[400] = "nil";
        const auto unit = [&] { snprintf(b, sizeof b, "thisTable['%d']", static_cast<int>(kFirstNumber) + 2 + below(7)); };
        const auto place = [&] { snprintf(b, sizeof b, "{x = %.3f, y = %.3f, z = %.3f}", number(-900, 900), number(-20, 90), number(-900, 900)); };
        switch (k.empty() ? 'i' : k[static_cast<size_t>(below(static_cast<int>(k.size())))]) {
            case 'u': if (goneAt >= 0 || !chance(8)) unit(); break;                         // now and then nil: the unit is gone
            case 'v': place(); break;
            case 't': chance(50) ? unit() : place(); break;
            case 'L': { std::string list = "{"; for (int i = below(4); i > 0; --i) { chance(50) ? unit() : place(); list += std::string(b) + ", "; } strcpy(b, (list + "}").c_str()); break; }      // a table of units and places
            case 'U': { std::string list = "{"; for (int i = below(4); i > 0; --i) { unit(); list += std::string(b) + ", "; } strcpy(b, (list + "}").c_str()); break; }      // a table of units
            case 'S': { std::string list = "{"; for (int i = below(3); i >= 0; --i) list += chance(50) ? "'one', " : "'two words', "; strcpy(b, (list + "}").c_str()); break; }      // a table of texts
            case 'w': {                                                      // what SpawnNew wants
                unit(); const std::string one = b; place(); const std::string two = b; place(); const std::string three = b;
                std::string members; for (int i = below(4); i > 0; --i) { snprintf(b, sizeof b, "{Type = %d, %s Weight = %.2f, Inner = {a = 1}}, ", below(300), chance(60) ? "Name = 'two words'," : "", number(0, 9)); members += b; }
                std::string all = "{party = " + std::to_string(below(3)) + (chance(50) ? ", player = 2" : "") + (chance(50) ? ", callback = 'done'" : "") + (chance(50) ? ", id = 'EngineJam'" : "") + (chance(50) ? ", excludeRadiusOverride = {ownHorizontal = 300, enemyVertical = 20.5, formationHorizontal = 7}" : "")
                    + ", groupMembers = {" + members + "}, area = {refPos = " + (chance(50) ? one : two) + ", angleRange = {-1, 2.5}" + (chance(50) ? ", distRange = {3, 700}" : "") + (chance(50) ? ", lookAt = " + three : "") + "}}";
                s += (s.empty() ? "" : ", ") + all; continue; }
            case 'l': strcpy(b, "{Ambient = {10, 20, 33}, Diffuse = {200, 100.5, 0}, HorizontalAngle = 30, VerticalAngle = -45}"); break;
            case 'n': snprintf(b, sizeof b, "%.4f", chance(30) ? number(0, 1) : number(-50, 900)); break;
            case 'i': snprintf(b, sizeof b, "%d", chance(15) ? static_cast<int>(kFirstNumber) + below(16) : chance(10) ? -1 : below(7)); break;
            case 'b': strcpy(b, chance(50) ? "true" : "false"); break;
            case 's': strcpy(b, chance(10) ? "''" : chance(50) ? "'EngineJam'" : "'a longer text with words 123'"); break;
            default: break;
        }
        s += (s.empty() ? "" : ", ") + std::string(b);
        if (goneAt >= 0 && number_ > goneAt) { livingCall += ", " + std::string(b); goneCall += ", " + std::string(b); }
    }
    return s;
}

// ---- comparison
static bool isOther(u32 v) { return v >= 0x01261000 && v - arena >= kAll; }   // stack and heap: differs between the versions, content is compared where it counts
static bool same(u32 a, u32 b, bool inMemory = false) {
    if (a == b || (isOther(a) && isOther(b) && a < 0x7F000000 && b < 0x7F000000 && (a ^ b) >> 31 == 0)) return true;
    if (!inMemory && a <= 1 && (b & 0xFF) == a && b > 0xFF && std::abs(static_cast<s64>(b)) > 0xFFFF) return true;       // true / false in the lowest byte, rubbish above
    // Only numbers that look like floats get room. Whole numbers and pointers are tiny floats: with room for them 0 and 1 counted as equal.
    const auto isFloat = [](float v) { return std::abs(v) >= 1e-6f && std::abs(v) < 1e9f; };
    if (a >> 28 != 0xE && a >= 0x20000000 && (a > b ? a - b : b - a) <= 4) return true;      // a float rounded another way: pointers of this test lie lower
    if ((a & 0x7FFFFFFF) > 0x7F800000 && (b & 0x7FFFFFFF) > 0x7F800000) return true;      // neither is a number
    const float x = std::bit_cast<float>(a), y = std::bit_cast<float>(b);
    if (isFloat(x) && isFloat(y)) return std::abs(x - y) <= 1e-4f * std::max(std::abs(x), std::abs(y)) || std::abs(x - y) < 1e-5f;
    const auto isNearZero = [](u32 v) { return (v & 0x7FFFFFFF) == 0 || (std::abs(std::bit_cast<float>(v)) < 1e-5f && std::abs(std::bit_cast<float>(v)) > 1e-12f); };      // a difference that should be 0
    return isNearZero(a) && isNearZero(b);
}
static bool same(const Record& a, const Record& b) {
    if (a.id != b.id || a.words.size() != b.words.size() || a.texts != b.texts) return false;
    for (size_t i = 0; i < a.words.size(); ++i) if (!same(a.words[i], b.words[i])) return false;
    return true;
}
static std::string say(u32 v) { char b[40]; if (v - arena < kAll) snprintf(b, sizeof b, "o%u+%X", numberOf(v), v - objectAt(numberOf(v))); else { const float f = std::bit_cast<float>(v); if (std::abs(f) > 1e-6f && std::abs(f) < 1e9f) snprintf(b, sizeof b, "%g", f); else snprintf(b, sizeof b, "%X", v); } return b; }
static std::string say(const Record& e) { char b[80]; snprintf(b, sizeof b, "%s %X(", e.name, e.id); std::string s = b; for (u32 w : e.words) s += say(w) + " "; return s + e.texts + ")"; }
static std::string oneKindOfNan(std::string s) {
    for (const char* k : {"-1.#IND", "-1.#QNAN", "1.#QNAN"}) for (size_t i; (i = s.find(k)) != std::string::npos;) s.replace(i, strlen(k), "?");
    return s;
}
static bool sameText(const std::string& first, const std::string& second) {           // numbers with a little room
    const std::string a = oneKindOfNan(first), b = oneKindOfNan(second);
    const char *p = a.c_str(), *q = b.c_str();
    while (*p && *q) {
        char *pe, *qe; const double x = strtod(p, &pe), y = strtod(q, &qe);
        if (pe != p && qe != q) { if (x != y && !(std::isinf(x) && std::isinf(y)) && !(std::abs(x - y) <= 1e-4 * std::max(std::abs(x), std::abs(y)) + 1e-4)) return false; p = pe; q = qe; continue; }
        if (*p++ != *q++) return false;
    }
    return *p == *q;
}

// ---- one function
constexpr u32 kData = 0xE00000, kDataEnd = 0xF88000;
struct Outcome { int left; std::vector<u8> objects; std::vector<std::pair<u32, u32>> globals; std::string answer; };
static std::vector<u8> before;
static std::vector<u32> dataBefore;

static u64 seed;
static std::string callText;
static void inside(Cpu&) {                                                   // the whole run is one stay in the guest
    newLua();
    memcpy(gp(arena), before.data(), kAll);
    fast(0xB66C00, arena + 0x1A0C, 0, {lua});                                // the game holds the Lua machine itself
    for (u32 at = kData; at < kDataEnd; at += 4) dataBefore[(at - kData) / 4] = m32(at);
    script(callText);
}
static std::vector<u8> heapStart;
static u32 mathOnWord(Cpu& c, int by) { u32& w = m32(m32(c.esp + 4)); w += static_cast<u32>(by); c.eax = w; c.esp += 8; return w; }
static void countUp(Cpu& c) { mathOnWord(c, 1); }
static void countDown(Cpu& c) { mathOnWord(c, -1); }
static Outcome run(int which, void (*f)(Cpu&), const std::string& call, u64 random) {
    side = which; seen[which].clear(); questions = placesAsked = 0; body = f; answerText = "none"; callText = call; leaveReason = 0; active = false;
    memcpy(gp(0x0D000000), heapStart.data(), 16);                            // the heap forgets the run before
    state = random;
    Cpu c;
    memset(static_cast<void*>(&c), 0, sizeof c);
    c.df = 1; c.cw = 0x27F; c.esp = 0x080EF000;
    Outcome r{};
    const int status = ori::enter(inside, c, 1 << 28);
    active = false;
    r.left = leaveReason ? leaveReason : status ? 1 : 0;
    if (status && !leaveReason) faultAt = ori::g_fault;
    r.answer = answerText;
    r.objects.assign(gp<u8>(arena), gp<u8>(arena) + kAll);
    for (u32 at = kData; at < kDataEnd; at += 4) { u32& old = dataBefore[(at - kData) / 4]; if (m32(at) != old) { r.globals.push_back({at, m32(at)}); m32(at) = old; } }
    return r;
}
// The exe notes in a word that only this function tests that it has told its own name; ours has no use for that. Accepted only with a "test" of this word in the function itself.
static u32 underTest;
static bool isOwnGuard(u32 at, u32 ours, u32 theirs) {
    if (theirs != (ours | 1)) return false;
    for (u32 code = underTest; code < underTest + 0x400; ++code) if (m32(code + 2) == at && ((m8(code) == 0xF6 && m8(code + 1) == 5 && m8(code + 6) == 1) || (m8(code) == 0x84 && (m8(code + 1) & 0xC7) == 5))) return true;
    return false;
}
static std::string difference(const Outcome& ours, const Outcome& theirs, bool& onlyOrder) {
    char b[200];
    if (ours.left) { snprintf(b, sizeof b, "ours left: %s at %X", ours.left == 1 ? "fault" : ours.left == 2 ? "too many calls" : "unknown virtual call", faultAt); return b; }
    if (!sameText(ours.answer, theirs.answer)) return "answer " + ours.answer + " / " + theirs.answer;
    const auto &p = seen[0], &q = seen[1];
    bool inOrder = p.size() == q.size();
    for (size_t i = 0; inOrder && i < p.size(); ++i) inOrder = same(p[i], q[i]);
    if (!inOrder) {
        std::vector<bool> used(q.size());
        for (const Record& e : p) {
            size_t i = 0;
            while (i < q.size() && (used[i] || !same(e, q[i]))) ++i;
            if (i == q.size()) { std::string s = "only ours: " + say(e) + "   exe:"; for (size_t k = 0; k < q.size() && k < 8; ++k) s += " " + say(q[k]); return s; }
            used[i] = true;
        }
        if (p.size() != q.size()) { for (size_t i = 0; i < q.size(); ++i) if (!used[i]) return "only exe: " + say(q[i]); }
        onlyOrder = true;
    }
    for (u32 at = 0; at < kAll; at += 4) {
        if (at >= 0x1A0C && at < 0x1ED4) continue;                           // the Lua machine in the game
        const u32 x = *reinterpret_cast<const u32*>(&ours.objects[at]), y = *reinterpret_cast<const u32*>(&theirs.objects[at]);
        const u32 in = arena + at - objectAt(numberOf(arena + at));
        if (in >= 0xC8 && in < 0x110 && ours.objects[at - in + 0xC8] != theirs.objects[at - in + 0xC8]) continue;      // only one of them asked for the place: it is worked out when it is needed
        if (x != y && !same(x, y, true)) return "object " + say(arena + at) + ": " + say(x) + " / " + say(y) + " was " + say(*reinterpret_cast<u32*>(&before[at]));
    }
    std::map<u32, std::pair<u32, u32>> g;
    const auto old = [&](u32 at) { return dataBefore[(at - kData) / 4]; };
    for (auto& [at, v] : ours.globals) g[at] = {v, old(at)};
    for (auto& [at, v] : theirs.globals) { auto i = g.find(at); if (i == g.end()) g[at] = {old(at), v}; else i->second.second = v; }
    for (auto& [at, v] : g) if (!isOwnGuard(at, v.first, v.second) && !same(v.first, v.second, true)) { snprintf(b, sizeof b, "global %X: ", at); return b + say(v.first) + " / " + say(v.second); }
    return "";
}
// a map with units on it, and requests for new ones
static void fillMap(int round) {
    fewFree = round % 3 == 0;
    const u32 game = objectAt(0), world = objectAt(11), manager = objectAt(12), nodes = objectAt(13);
    const float edge = number(400, 9000);
    for (u32 at : {0x711Cu, 0x7130u}) m32(game + at) = bits(-edge);
    for (u32 at : {0x7124u, 0x7128u}) m32(game + at) = bits(edge);
    m32(game + 0x19CC) = world; m32(0xF89B3C) = manager;
    const u32 count = static_cast<u32>(below(4));
    m32(world + 0x58) = count ? nodes : 0;
    for (u32 i = 0; i < count; ++i) { const u32 n = nodes + 16 * i; m32(n) = 0; m32(n + 4) = i + 1 < count ? n + 16 : 0; m32(n + 8) = objectAt(1 + static_cast<u32>(below(8))); if (chance(60)) m32(m32(n + 8) + 0x100) = bits(number(-60, 60)); m32(m32(n + 8) + 0x54) = static_cast<u32>(below(2)); }
    const u32 head = nodes + 0x100; static const u32 names = pages(0x1000); strcpy(gp<char>(names), "EngineJam");
    m32(manager + 4) = head; m32(head) = m32(head + 4) = head; m32(manager + 8) = static_cast<u32>(below(4));
    for (u32 i = 0; i < m32(manager + 8); ++i) {                             // each request: two members
        const u32 n = head + 16 * (i + 1), request = objectAt(2 + i), last = m32(head + 4);
        m32(n) = head; m32(n + 4) = last; m32(last) = n; m32(head + 4) = n; m32(n + 8) = request;
        const bool named = chance(60); m32(request + 0xB8) = named ? 9 : 0; m32(request + 0xBC) = named ? names : 0;
        m32(request + 4) = nodes + 0x200 + 0x40 * i; m32(request + 8) = m32(request + 4) + 0x20;
        for (u32 k = 0; k < 2; ++k) m32(m32(request + 4) + 16 * k + 12) = chance(70) ? objectAt(8) : 0;
    }
}

// Differences that have been read: ours is safe where the exe is not, or the made-up memory is nonsense. They are printed all the same: read them when they change.
static const struct { u32 address; const char* why; } kExplained[] = {
    {0x8ABDF0, "no such player: the exe reads behind the list"}, {0x8CD440, "no such player: the exe reads behind the list"}, {0x8936A0, "a list of hull points at a wild address"},
    {0x8CA450, "a text with a wild address and no length"}, {0x8D08B0, "no such player: the exe reads behind the list"}, {0x8CC630, "a place in the list that no list has: the exe counts around at 32 bits"}, {0x8BF460, "a place beyond the largest float"}, {0x89A8B0, "a unit without weapons: the exe makes a mark and forgets it"},
    {0x8B7D30, "NOT JUDGED: the exe counts its two tables in between as results and answers three values, ours answers the one table"}, {0x899D10, "no leader: the exe goes on with nothing"}, {0x8AD540, "not a ship: the exe writes behind the object"}, {0x8ABC70, "no such player: the exe reads behind the list"},
    {0x8BC540, "no such player: the exe clears memory behind the list"}, {0x8B19A0, "the exe takes the countdown away twice"}, {0x8B16E0, "fewer than three arguments: the exe goes on with nil"}, {0x89A660, "no second argument: the exe raises a Lua error"}, {0x893240, "no unit: the exe raises a Lua error"}, {0x89ADB0, "no unit: the exe raises a Lua error"},
    {0x8ACD10, "no unit: the exe raises a Lua error"}, {0x8A9F90, "no place: both read what lies on the stack"}, {0x8AA560, "the last bit of numbers like 1e-27"},
    {0x891FB0, "neither unit nor place: the exe looks at the middle of the map"}};
static int total, equal, different, unused, known, part, parts;
static void testFunction(const Function& f, int rounds, const char* filter) {
    void (*ours)(Cpu&) = nullptr;
    for (Rep* r = x32::g_rep; r && !ours; r = r->next) if (r->va == f.address) ours = r->fn;
    void (*theirs)(Cpu&) = core_fn(f.address);
    char address[12];
    snprintf(address, sizeof address, "%X", f.address);
    if (filter && strcmp(filter, f.name) && strcmp(filter, address)) return;
    if (parts && f.address / 16 % static_cast<u32>(parts) != static_cast<u32>(part)) return;
    if (!ours || !theirs) { if (filter) printf("MISSING %s %s: %s\n", address, f.name, ours ? "not in the translation" : "ours is not linked"); return; }
    ++total;
    underTest = f.address;
    int usable = 0, bad = 0, order = 0, busy = 0, left = 0;
    std::string first, why;
    std::map<std::string, int> whyLeft;
    for (int i = 0; i < rounds; ++i) {
        const u64 random = mix(seed * 1000003 + static_cast<u64>(f.address) * 4099 + static_cast<u64>(i));
        state = random;
        fillObjects(); setGlobals();
        hasMap = f.address > 0x944000 && f.address < 0x94D000;
        if (hasMap) fillMap(i);
        before.assign(gp<u8>(arena), gp<u8>(arena) + kAll);
        const std::string arguments = makeArguments(f);
        const u64 later = state;
        slotArguments.clear();
        const Outcome a = run(0, ours, "go(" + arguments + ")", later);
        if (a.left) why = "ours " + std::string(ori::g_note) + say(faultAt);
        const Outcome b = run(1, theirs, "go(" + arguments + ")", later);
        for (const u32 k : {0x8CD440u, 0x8CDD60u, 0x8CE510u}) if (f.address == k && a.answer == "1 ; boolean:true") const_cast<std::string&>(b.answer) = a.answer;      // the exe answers with rubbish of its stack
        if (f.address == 0x94C480 && a.answer == "1 ; boolean:true") const_cast<std::string&>(b.answer) = a.answer;       // the exe counts its tables in between as results
        if (b.left == 1 || b.left == 2) { ++left; ++whyLeft[ori::g_note.empty() ? "fault at " + say(faultAt) : ori::g_note]; continue; }
        ++usable;
        bool onlyOrder = false;
        std::string d = b.left == 3 ? "exe calls virtual " + say(faultAt) + ", ours does not" : difference(a, b, onlyOrder);
        order += onlyOrder;
        busy += !seen[1].empty() || !b.globals.empty() || b.objects != before || b.answer.size() > 14;
        if (!d.empty() && !bad++) first = "round " + std::to_string(i) + " (" + arguments + ") " + d + (a.left ? " " + why : "");
        if (!d.empty() && getenv("EACH")) printf("   round %d (%s) %s\n", i, arguments.c_str(), d.substr(0, 600).c_str());
    }
    const bool ok = bad == 0 && busy > 0;
    const char* wanted = nullptr;
    for (const auto& s : kExplained) if (bad && s.address == f.address) wanted = s.why;
    ok ? ++equal : wanted ? ++known : bad ? ++different : ++unused;
    printf("%-7s %X %-28s usable %d, effect %d, exe left %d%s", ok ? "equal" : wanted ? "KNOWN" : bad ? "DIFF" : "NOCASE", f.address, f.name, usable, busy, left, order ? ", other order" : "");
    if (wanted) printf(", %s", wanted);
    if (bad) printf(", %d differ: %s", bad, first.substr(0, 900).c_str());
    for (const auto& [reason, n] : whyLeft) if (getenv("EACH")) printf(" [%s %d]", reason.c_str(), n);
    puts("");
}
// ---- DEAD: what the exe does with a unit that is gone. FAULT = it reads through address 0 (or works on no object), PASSES = it hands the null to another
// function that got the living unit there, ok = neither; then the answers to the script with the living unit and without it
// script functions that take a unit and are not among kFunctions (no C++ version compared here), as the mission scripts call them
static const Function kGoneOnly[] = {
    {0x88E1B0, "ExplodeToParts", "u"},
    {0x88EDC0, "GetControlFactor", "u"},
    {0x8A7B00, "GetPosition", "uv"},
    {0x8A4150, "PilotMoveTo", "u,t"},
    {0x8A4C90, "PilotSetTarget", "u,t"},
    {0x89F550, "SquadronSetTravelAlt", "u,n,b"},
    {0x8A2710, "TorpedoSetSwimDepth", "u,n"},
    {0x8A1A00, "SquadronRestoreTravelSpeed", "u"},
    {0x89F780, "SquadronSetSpeed", "u,n"},
    {0x8A13D0, "SetVisibility", "u,b"},
    {0x8A6640, "UnitGetFireStance", "u"},
    {0x8A6AC0, "UnitHoldFire", "u"},
    {0x88FFD0, "SetFormationShape", "u,i"},
    {0x890A10, "SetShipMaxSpeed", "u,n"},
    {0x890EF0, "GetShipSpeed", "u"},
    {0x8911E0, "EnableEngineSound", "u,b"},
    {0x894100, "GetSubmarineDepthLevel", "u"},
    {0x8AA8F0, "SetForcedReconLevel", "u,i,i"},
    {0x8AAB90, "ClearForcedReconLevel", "u,i"},
    {0x8AC140, "AddUntouchableUnit", "u"},
    {0x8AE760, "GetAirbaseOrders", "u"},
    {0x8AE900, "SetAirbaseOrders", "u,i"},
    {0x8B2FE0, "MovCam_HandMode_Deck", "u"},
    {0x8B3270, "MovCam_HandMode_Overview", "u"},
    {0x8B3740, "MovCam_RefPos", "t,v"},
    {0x8B3C70, "MovCam_RefPos_Polar", "t,n,n,n,b,n"},
    {0x8B47E0, "MovCam_PathWalk", "t,t"},
    {0x8B52F0, "MovCam_ViktorMode", "u,v,u,v"},
    {0x8B5870, "MovCam_TompiModeWeak", "u,v,u,v"},
    {0x8B5DF0, "MovCam_TompiMode", "u,v,u,v"},
    {0x8BE2F0, "GetPlayerActWeapon", "u"},
    {0x8BE7E0, "HasFired", "u,s,n"},
    {0x8BED80, "GetShipTorpedoes", "u"},
    {0x8CC330, "Scoring_IgnoreEntityKill", "u"},
    {0x8A9730, "Effect", "s,v,u"},
    {0x8C9460, "AddLineOfSightTrigger", "u,0,s,u,n"},
    {0x8C9A10, "AddSquadOrdnanceDroppedTrigger", "u,0,s"},
};
static void goneScan(const Function& f, int rounds, const char* filter) {
    char address[12]; snprintf(address, sizeof address, "%X", f.address);
    if (filter && strcmp(filter, f.name) && strcmp(filter, address)) return;
    if (parts && f.address / 16 % static_cast<u32>(parts) != static_cast<u32>(part)) return;
    void (*ours)(Cpu&) = nullptr; for (Rep* r = x32::g_rep; r && !ours; r = r->next) if (r->va == f.address) ours = r->fn;
    void (*theirs)(Cpu&) = core_fn(f.address); if (!theirs) return;
    std::vector<std::string> kinds(1); for (const char* p = f.arguments; *p; ++p) if (*p == ',') kinds.emplace_back(); else kinds.back() += *p;
    for (size_t k = 0; k < kinds.size(); ++k) {
        if (kinds[k].find_first_of("utUL") == std::string::npos) continue;
        goneAt = static_cast<int>(k); int usable = 0, faults = 0, odd = 0, alone = 0, aloneFaults = 0; std::map<u32, int> given; std::map<std::string, int> why, passes, living, gone, own;
        for (int i = 0; i < rounds; ++i) {
            const u64 random = mix(seed * 1000003 + static_cast<u64>(f.address) * 4099 + static_cast<u64>(i)); state = random;
            fillObjects(); setGlobals(); hasMap = f.address > 0x944000 && f.address < 0x94D000; if (hasMap) fillMap(i);
            before.assign(gp<u8>(arena), gp<u8>(arena) + kAll); makeArguments(f); const u64 later = state; slotArguments.clear();
            if (ours) run(0, ours, "go(" + livingCall + ")", later);           // how many arguments the virtual functions take
            const Outcome a = run(1, theirs, "go(" + livingCall + ")", later);
            if (a.left) {                                                    // the made-up objects do not carry the living call to its end; a read just above address 0 without the unit still tells
                const Outcome b = run(1, theirs, "go(" + goneCall + ")", later); ++alone;
                if (b.left && b.left != 3 && ori::g_fault < 0x3000) { ++aloneFaults; ++why["alone at " + say(ori::g_fault)]; } continue;
            }
            const std::vector<Record> with = seen[1]; ++usable; ++living[a.answer.substr(0, 60)];
            if (ours) { const Outcome o = run(0, ours, "go(" + goneCall + ")", later); ++own[o.left ? "FAULT" : o.answer.substr(0, 60)]; }
            const Outcome b = run(1, theirs, "go(" + goneCall + ")", later);
            if (b.left == 3) { ++odd; ++why["asks virtual " + say(faultAt)]; continue; }
            if (b.left) { ++faults; ++why[ori::g_note.empty() ? "at " + say(faultAt) : ori::g_note]; continue; }
            ++gone[b.answer.substr(0, 60)];
            for (const Record& e : seen[1]) for (size_t w = 0; w < e.words.size(); ++w) if (e.words[w] == 0)
                for (const Record& l : with) if (l.id == e.id && w < l.words.size() && l.words[w] - arena < kAll && l.words[w] == objectAt(static_cast<u32>(atoi(livingCall.c_str() + livingCall.find("thisTable['") + 11)) - kFirstNumber)) { char s[80]; snprintf(s, sizeof s, "%s %X word %d", e.name, e.id, static_cast<int>(w)); ++passes[s]; given[e.id] = i; }
        }
        for (const auto& [id, i] : given) {                                  // the function that got the null: does the exe's own take it?
            const u64 random = mix(seed * 1000003 + static_cast<u64>(f.address) * 4099 + static_cast<u64>(i)); state = random;
            fillObjects(); setGlobals(); before.assign(gp<u8>(arena), gp<u8>(arena) + kAll); makeArguments(f); const u64 later = state;
            realCallee = id; const Outcome a = run(1, theirs, "go(" + livingCall + ")", later); const u32 at = ori::g_fault; const Outcome b = run(1, theirs, "go(" + goneCall + ")", later); realCallee = 0;
            ++why["callee " + say(id) + " living " + (a.left ? "left at " + say(at) : "ends") + ", gone " + (b.left ? "left at " + say(ori::g_fault) : "ends")];
        }
        printf("GONE\t%s\t%s\t%d\t%s\t%s\tusable %d fault %d odd %d alone %d/%d\t", address, f.name, static_cast<int>(k) + 1, kinds[k].c_str(), faults ? "FAULT" : !passes.empty() ? "PASSES" : usable ? "ok" : aloneFaults ? "ALONE" : "NOCASE", usable, faults, odd, aloneFaults, alone);
        const auto list = [](const std::map<std::string, int>& m) { int n = 0; for (const auto& [s, c] : m) if (++n <= 4) printf("[%s x%d] ", s.c_str(), c); printf("\t"); };
        list(why); list(passes); list(living); list(gone); list(own); puts(""); fflush(stdout);
    }
    goneAt = -1;
}
static void freeArray(Cpu& c) {                                              // memory of the made-up objects is not given back
    const u32 p = m32(c.esp + 4);
    if (active && p - arena < kAll) seen[side].push_back({"free", 0xBF6989, {p}, {}});
    c.eax = 0;
    c.esp += 4;
}
static void prepare() {
    arena = pages(kAll + 0x1000); table = pages(0x1000); rows = pages(0x1000); text = pages(0x1000);
    strcpy(gp<char>(text), "Yamato");
    classNames = pages(0x1000);
    installStubs(std::make_integer_sequence<u32, sizeof kStubs / sizeof kStubs[0]>{});
    installTable(std::make_integer_sequence<u32, kSlotsInTable>{});
    for (u32 f : {0xBF6989u, 0xBF65ACu, 0xBF9DC8u}) set_fn(f, freeArray, "test");
    test::openImports();                                                     // a counted object is let go of
    m32(0xCE2220) = host_fn("countDown", countDown);
#ifdef _WIN32
    DWORD before; VirtualProtect(gp(0xD11000), 0x1000, PAGE_READWRITE, &before);   // constants of the exe, this process only
#else
    mprotect(gp(0xD11000), 0x1000, PROT_READ | PROT_WRITE);                  // constants of the exe, this process only
#endif
    for (u32 at = 0; at < 0x180; at += 4) m32(0xD11138 + at) = m32(table + at);       // a new script entity gets this table
    dataBefore.assign((kDataEnd - kData) / 4, 0);
    state = 1; fillObjects(); setGlobals(); fillMap(0); toGuest("");      // whatever they allocate once has to lie below the start of the heap
    heapStart.assign(gp<u8>(0x0D000000), gp<u8>(0x0D000010));
}
static void all() {
    prepare();
    const int rounds = getenv("ROUNDS") ? atoi(getenv("ROUNDS")) : 60;
    seed = getenv("SEED") ? strtoull(getenv("SEED"), nullptr, 10) : 1;
    if (const char* p = getenv("PART")) sscanf(p, "%d/%d", &part, &parts);          // PART=0/3, 1/3, 2/3: three runs side by side
    if (getenv("DEAD")) { for (const Function& f : kFunctions) goneScan(f, rounds, getenv("ONLY")); for (const Function& f : kGoneOnly) goneScan(f, rounds, getenv("ONLY")); return; }
    for (const Function& f : kFunctions) testFunction(f, rounds, getenv("ONLY"));
    printf("%d functions: %d equal, %d different, %d with an explained difference, %d without a usable case\n", total, equal, different, known, unused);
}
static test::Group group("bindings", all);
}  // namespace bindings
