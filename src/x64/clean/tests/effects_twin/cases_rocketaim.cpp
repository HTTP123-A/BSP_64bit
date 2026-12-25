// cases_rocketaim.cpp - own/ai/bot_state_rocket_aim.cpp against the frozen translation: one tick of a plane's rocket attack
// modules: own/ai/bot_state_rocket_aim.cpp
// lifted: 7B5430 BF7030 BF704D C08418 C083A5 C0843B
// The translation has the C library's root (BF7030) written into the function itself, ours calls it: so it is run (BF7030 and its parts), not answered.
// Every call out writes the words the game holds at that moment (the state's timer and flags, the steering, dt's stack slot, the stack places it was handed)
// into the arena, where they are compared bit by bit: so the order of writes and calls counts as well.
#include "twin.h"
#include "../../call_check.h"
#include <cmath>
#include <limits>
#include <map>
using namespace twin;

namespace {
constexpr u32 kTick = 0x7B5430, kRocketHoming = 0x468;
struct Vec { float x, y, z; };
void put(u32 at, Vec v) { mf(at) = v.x; mf(at + 4) = v.y; mf(at + 8) = v.z; }
void copy(u32 to, u32 from, u32 words) { for (u32 i = 0; i < words; ++i) m32(to + 4 * i) = m32(from + 4 * i); }

// ---- one attack
struct World {
    u32 self, pilot[2], fresh, aims, local, log, wrongWords, otherOffset, answers;
    u32 changeAt;                                                  // before which call out the state gets another pilot (none: 99)
};
World w;
std::map<u32, int> g_takes;                                        // how many stack words each function takes from the stack
// our C++ says here how many words it gives: the exe never gives more or fewer than the function takes
decltype(x32::call_check) otherCount;                              // a runner that counts, too, keeps its own
void countWords(unsigned va, unsigned self, int words) {
    if (otherCount) otherCount(va, self, words);
    const auto f = g_takes.find(va); if (f != g_takes.end() && f->second != words && w.wrongWords) m32(w.wrongWords) = va;
}

constexpr u32 kLogWords = 32;
void note(const Cpu&, u32 what, std::initializer_list<u32> more = {}) {
    const u32 number = m32(w.log)++; if (number >= 24) return;
    u32 at = w.log + 4 + number * 4 * kLogWords; const auto put = [&](u32 v) { m32(at) = v; at += 4; };
    put(what); put(m32(w.self + 0x18)); put(m16(w.self + 0x1C)); put(m32(w.self + 4));
    for (const u32 pilot : w.pilot) {
        const u32 steering = m32(pilot + 0x18), plane = m32(pilot + 4);
        put(m32(steering + 0x2B0)); put(m32(steering + 0x2B4)); put(m32(steering + 0x2BC)); put(m32(steering + 0x2D0)); put(m32(steering + 0x2D8));
        put(m32(m32(pilot + 0x1C) + 0x40)); put(m8(plane + 0xC8)); put(m8(plane + 0x10C));
    }
    const u32 slot = m32(w.answers); put(slot ? m32(slot) : 0);    // dt's slot on the stack: the exe keeps the timer, later the rocket in it
    for (u32 v : more) put(v);
    if (number == w.changeAt) m32(w.self + 4) = w.pilot[1];
}
u32 stackDouble(const Cpu& c, int i, int half) { return reinterpret_cast<const u32*>(&c.st[(c.top + i) & 7])[half]; }

void game(u32 va, Callee f) { g_takes[va] = f.stack; callee(va, std::move(f)); }
u32 callees() {
    g_takes.clear();
    game(0x9F9E40, {"commandHeadingToPoint", "i x p12", 1, Gives::Nothing, [](Cpu& c, Answer&) { note(c, 2, {argument(c, 0)}); }});
    game(0x414DB0, {"refreshWorld", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) {
        note(c, 3); if (m8(c.ecx + 0xC8)) return;
        copy(c.ecx + 0xCC, w.fresh, 16); m8(c.ecx + 0xC8) = 1; m8(c.ecx + 0x10C) = 0;
    }});
    game(0xB63D50, {"invertAffine", "i p64", 0, Gives::Nothing, [](Cpu& c, Answer&) { note(c, 4); for (u32 i = 0; i < 16; ++i) m32(c.ecx + 4 * i) = m32(c.edx + 4 * i) ^ 0x80000000u; }});
    game(0x4142E0, {"transformPoint", "p12 x p12 p64", 2, Gives::Nothing, [](Cpu& c, Answer&) { note(c, 5, {c.ecx, argument(c, 0)}); copy(argument(c, 0), w.local, 3); }});
    game(0x7B5390, {"setLeadFromFlightTime", "i x i", 1, Gives::Nothing, [](Cpu& c, Answer&) { note(c, 6); }});
    game(0x42B2F0, {"length", "p12 x", 0, Gives::Float, [](Cpu& c, Answer& a) {
        note(c, 7, {c.ecx}); const double x = mf(c.ecx), y = mf(c.ecx + 4), z = mf(c.ecx + 8); a.st0 = static_cast<float>(std::sqrt(x * x + y * y + z * z));
    }});
    game(0x7B5400, {"getBodyAimOffset", "i x p12", 1, Gives::Eax, [](Cpu& c, Answer& a) {      // the game's own gives the place back; here now and then another
        note(c, 8, {argument(c, 0)}); copy(argument(c, 0), c.ecx + 0x80, 3); a.eax = w.otherOffset ? w.otherOffset : argument(c, 0);
    }});
    game(0x80AA20, {"setHomingTarget", "i x i p12 i", 3, Gives::Nothing, [](Cpu& c, Answer&) {
        note(c, 9, {argument(c, 1)}); m32(c.ecx + 0x14) = argument(c, 0); copy(c.ecx + 0x18, argument(c, 1), 3); m32(c.ecx + 0x24) = argument(c, 2);
    }});
    game(0x7BBBA0, {"releaseOrdnance", "i x", 0, Gives::Nothing, [](Cpu& c, Answer&) { note(c, 10); }});
    game(0xBD2F10, {"random between", "i x i i", 2, Gives::Float, [](Cpu& c, Answer&) { note(c, 11); }});
    game(0x9A1A20, {"commandedHeading", "i x", 0, Gives::Float, [](Cpu& c, Answer& a) { note(c, 12); a.st0 = md(w.answers + 8); }});      // always a number on the x87
    game(0x9FABE0, {"setDirectionFromHeadingPitch", "i x i i", 2, Gives::Nothing, [](Cpu& c, Answer&) { note(c, 13); }});
    g_takes[0xBF7030] = 0; for (const u32 part : {0xBF7030, 0xBF704D, 0xC08418, 0xC083A5, 0xC0843B}) through(part);
    game(0xBF701A, {"atan2", "x x", 0, Gives::Float, [](Cpu& c, Answer& a) {
        note(c, 15, {stackDouble(c, 0, 0), stackDouble(c, 0, 1), stackDouble(c, 1, 0), stackDouble(c, 1, 1)});
        a.st0 = std::atan2(c.st[(c.top + 1) & 7], c.st[c.top & 7]); c.top = (c.top + 2) & 7;
    }});
    const u32 aimPoint = madeUp({"aimPoint", "i x o12", 1, Gives::Nothing, [](Cpu& c, Answer&) {
        if (!m32(w.answers)) m32(w.answers) = argument(c, 0) + 16;       // the aim point lies 12 bytes below the return address, dt 4 above it
        note(c, 1, {argument(c, 0)}); const u32 n = m32(w.answers + 4)++; copy(argument(c, 0), w.aims + 12 * std::min(n, 2u), 3);
    }});
    g_takes[aimPoint] = 1;
    return table({aimPoint, madeUp({"another slot, not to be called", "x x"})});
}

// ---- places. Whole numbers whose length is whole too: the same bits at every precision, so that "equal" can be met exactly
Vec whole() {
    static const int kSides[][3] = {{1, 2, 2}, {2, 3, 6}, {4, 4, 7}, {2, 6, 9}, {6, 6, 7}, {3, 4, 12}, {0, 3, 4}, {0, 0, 1}, {8, 9, 12}, {0, 0, 0}};
    const int* s = kSides[number(10)]; const u32 turn = number(3); const float by = static_cast<float>(1 + number(60)) * oneOf({4.0f, 1.0f, 0.25f});
    const auto side = [&](u32 i) { return static_cast<float>(s[(i + turn) % 3]) * (chance(0.3f) ? -by : by); };
    return {side(0), side(1), side(2)};
}
// around the square 1e-10, below which the game takes a distance for zero
Vec tiny() {
    const float e = oneOf({1e-5f, std::nextafter(1e-5f, 1.0f), std::nextafter(1e-5f, 0.0f), 5e-6f, 2e-5f});
    switch (number(3)) { case 0: return {e, 0, 0}; case 1: return {0, 0, chance() ? e : -e}; default: return {0, e, 0}; }
}
Vec anywhere() { const float wide = oneOf({5.0f, 60.0f, 900.0f}); return {real(-wide, wide), real(-wide, wide), real(-300, 1500)}; }
float lengthOf(Vec v) { const float s = static_cast<float>(double(v.x) * v.x + double(v.y) * v.y + double(v.z) * v.z); return s > 1e-10 ? static_cast<float>(std::sqrt(double(s))) : 0.0f; }
float leadOf(Vec v) { const float a = lengthOf(v) * 0.75f; return a > v.z ? a : v.z; }

// how a value lies to the one it is held against
enum Side { kPasses, kFails, kEqual, kJustAbove, kJustBelow };
float beside(float v, Side s, bool mustBeAbove) {
    const float inf = std::numeric_limits<float>::infinity();
    switch (s) {
        case kEqual: return v;
        case kJustAbove: return std::nextafter(v, inf);
        case kJustBelow: return std::nextafter(v, -inf);
        default: return (s == kPasses) == mustBeAbove ? v + std::fabs(v) * real(0.01f, 1) + 0.01f : v - std::fabs(v) * real(0.01f, 1) - 0.01f;
    }
}
struct Sides { Side timer = kPasses, far = kPasses, near = kPasses, ratio = kPasses; bool rocket = true; };
void makePilot(u32 pilot, u32 classTable, Vec local, Sides s) {
    const u32 plane = arena(0x160), settings = arena(0x120), steering = arena(0x2E0), controls = arena(0x80), rocket = arena(0x4A0);
    fill(pilot, 0xE0); fill(plane, 0x160); fill(settings, 0x120); fill(steering, 0x2E0); fill(controls, 0x80);
    m32(pilot) = classTable; m32(pilot + 4) = plane; m32(pilot + 0x14) = settings; m32(pilot + 0x18) = steering; m32(pilot + 0x1C) = controls;
    const float lead = leadOf(local), flat = static_cast<float>(std::sqrt(double(local.x) * local.x + double(local.y) * local.y)), ratio = lead != 0 ? flat / lead : 0;
    mf(pilot + 0x38) = beside(lead, s.far, true); mf(pilot + 0x3C) = beside(lead, s.near, false); mf(pilot + 0x48) = real(-3, 3);
    m32(pilot + 0x70) = chance(0.1f) ? 0 : arena(16); put(pilot + 0x80, anywhere()); m32(pilot + 0xD4) = s.rocket ? rocket : 0;
    mf(settings + 0x108) = real(50, 900); mf(settings + 0x10C) = real(0.5f, 9); mf(settings + 0x110) = beside(ratio, s.ratio, true);
    m8(plane + 0xC8) = oneOf<u8>({0, 1, 1, 0x80}); m8(plane + 0x10C) = oneOf<u8>({0, 1, 1, 0x80});
    for (u32 i = 0; i < 16; ++i) mf(plane + 0xCC + 4 * i) = real(-500, 500), mf(plane + 0x110 + 4 * i) = real(-1, 1);
}
// aim: from the plane to the aim point in the world; local: the same as the plane sees it (the test's own: nothing of the game ties them here)
u32 makeWorld(Vec aim, Vec local, Sides s, bool isWhole) {
    w = {}; w.changeAt = 99; const u32 classTable = callees();
    w.self = arena(0x20); w.pilot[0] = arena(0xE0); w.pilot[1] = arena(0xE0); w.fresh = arena(64); w.aims = arena(36); w.local = arena(12);
    w.log = arena(4 + 24 * 4 * kLogWords); w.wrongWords = arena(4); w.answers = arena(16); if (chance(0.3f)) { w.otherOffset = arena(12); fill(w.otherOffset, 12); }
    if (x32::call_check != countWords) { otherCount = x32::call_check; x32::call_check = countWords; }
    md(w.answers + 8) = chance(0.2f) ? 0.0 : real(-4, 4) + real(-1, 1) * 1e-9;
    fill(w.self, 0x20); m32(w.self + 4) = w.pilot[0]; put(w.local, local);
    makePilot(w.pilot[0], classTable, local, s); makePilot(w.pilot[1], classTable, local, s);
    const auto place = [&] { return isWhole ? static_cast<float>(static_cast<int>(number(4000)) - 2000) : real(-4000, 4000); };
    for (u32 i = 0; i < 16; ++i) mf(w.fresh + 4 * i) = real(-1, 1);
    const Vec at{place(), place(), place()}; put(w.fresh + 0x30, at);
    for (const u32 pilot : w.pilot) if (m8(m32(pilot + 4) + 0xC8)) put(m32(pilot + 4) + 0xFC, at);
    put(w.aims, {place(), place(), place()}); put(w.aims + 12, {at.x + aim.x, at.y + aim.y, at.z + aim.z}); put(w.aims + 24, {place(), place(), place()});
    const float dt = oneOf({0.05f, 0.25f, 1.0f, 0.0f}); mf(w.self + 0x18) = beside(dt, s.timer, false);
    return bits(dt);
}
void tick(u32 dt) { both({kTick, "BotStateRocketAim_Tick", 1, Pops::All, Gives::Nothing}, w.self, 0, {dt}); }
Vec aimWay() { switch (number(5)) { case 0: return tiny(); case 1: return whole(); case 2: return {0, real(-900, 900), 0}; default: return anywhere(); } }
}  // namespace

// everything passes: the rocket is told its target and released
TWIN(release) {
    static const char* const kRoot = "the C library's root, run only for ours: its ways for numbers below zero and no number, which the test against 1e-10 keeps out";
    for (const u32 label : {0xBF708Bu, 0xBF70A2u, 0xBF70A9u, 0xBF70BEu, 0xBF70CBu, 0xBF706Eu}) unreached(label, kRoot);
    unreached(0xC08460, "the C library's root: only a chip that reports lost digits as an error goes past it");
    Vec local = anywhere(); local.z = std::fabs(local.z) + 1; tick(makeWorld(aimWay(), local, {}, false));
}
// each test of the release fails now and then: timer not out, too far, too near, off the nose, no rocket, behind
TWIN(refusals) {
    const auto side = [] { return chance(0.15f) ? kFails : kPasses; }; const Sides s{side(), side(), side(), side(), chance(0.85f)};
    Vec local = chance(0.1f) ? tiny() : anywhere(); if (chance(0.8f)) local.z = std::fabs(local.z); tick(makeWorld(aimWay(), local, s, false));
}
// every test met exactly, or by the smallest step beside it
TWIN(edges) {
    const auto side = [] { return chance(0.6f) ? kPasses : oneOf({kEqual, kJustAbove, kJustBelow}); }; const Sides s{side(), side(), side(), side(), true};
    Vec local = whole(); if (chance(0.7f)) local.z = std::fabs(local.z); if (chance(0.1f)) local.z = -0.0f; tick(makeWorld(whole(), local, s, true));
}
// no number, endless, without size: one or two of the words the game reads. Left out on purpose:
// - no number as what is taken away (dt, the plane's place): the translation makes a - b as a + (-b) and so turns the sign of "no number"; the chip and ours keep it
// - a signalling "no number" in the homingTurnRate and in the point the matrix gives: the exe's fld / fstp makes it quiet on the way into the call, ours hands it on as it
//   is. The matrix's point comes out of the x87 and is never signalling; the homingTurnRate is a number of the settings
TWIN(strange) {
    Vec local = anywhere(); const u32 dt = makeWorld(aimWay(), local, {}, false); u32 given = dt;
    const u32 pilot = w.pilot[0], settings = m32(pilot + 0x14), plane = m32(pilot + 4);
    const auto sized = [] { return oneOf<u32>({0x7F800000, 0xFF800000, 0x80000000, 0, 1, 0x80012345, 0x7F7FFFFF, 0x7149F2CA}); };
    const auto quiet = [=] { return chance(0.3f) ? oneOf<u32>({0x7FC00000, 0xFFC12345}) : sized(); };
    const auto any = [=] { return chance(0.2f) ? oneOf<u32>({0x7F800001, 0xFF812345}) : quiet(); };
    for (u32 n = 1 + number(2); n; --n) switch (number(4)) {
        case 0: if (chance(0.3f)) given = sized(); else m32(oneOf({plane + 0xFC, plane + 0x100, plane + 0x104, w.fresh + 0x30, w.fresh + 0x38})) = sized(); break;
        case 1: m32(oneOf({settings + 0x108, w.local, w.local + 4, w.local + 8})) = quiet(); break;
        default: m32(oneOf({w.self + 0x18, pilot + 0x38, pilot + 0x3C, pilot + 0x48, settings + 0x10C, settings + 0x110, w.aims + 12, w.aims + 16, w.aims + 20})) = any(); break;
    }
    tick(given);
}
// the state gets another pilot in the middle of a call: which words are read anew behind each call
TWIN(anotherPilot) {
    Vec local = anywhere(); local.z = std::fabs(local.z) + 1; const u32 dt = makeWorld(aimWay(), local, {}, false); w.changeAt = number(17); tick(dt);
}
