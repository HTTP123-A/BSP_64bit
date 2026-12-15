// targets_test.cpp - how squadrons choose targets themselves (squadron_targets) against the exe
#include "stage.h"
using namespace stage;

namespace {
u32 argument(Cpu& c, int i) { return x32::m32(c.esp + 4 * i); }
void leave(Cpu& c, int words, u32 eax = 0) { c.eax = eax; c.esp += 4 + 4 * words; }
void leaveFloat(Cpu& c, int words, double value) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = value; c.esp += 4 + 4 * words; }
std::string yes(const Run& go) { return say(" = %d", (go.result & 0xFF) != 0); }
u32 salted(u32 address, u32 n) { return (address >> 5) * 2654435761u >> 24 & n; }
void answer(std::map<u32, x32::Fn>& m, std::initializer_list<u32> questions, x32::Fn f) { for (u32 q : questions) m[q] = f; }
const u32 kOrders[] = {0xE08F28, 0xE08F30, 0xE08F20, 0xE08F18, 0xE08F50, 0xE08F48, 0xE08F38, 0xE08F38, 0xE08F68, 0xE08F80, 0xE08F88, 0xE08F58, 0xE08F58, 0xE08F90, 0xE08FA0, 0xE08FA0, 0xE08F70};
std::string target(u32 t) { return say("%d%d %d ", x32::m8(t), x32::m8(t + 1), x32::m16(t + 2)) + now->name(x32::m32(t + 4)) + vec(t + 8) + say(" %g", x32::mf(t + 20)); }

struct Hunt : Stage {                                                        // a squadron, its orders and the enemies that its side sees
    Squadron* squadron;
    u32 bot, director, sightings;
    u32 order() { return random.chance(6) ? 0 : kOrders[random.below(17)]; }
    Unit* enemy() {
        static const s32 kinds[] = {6, 6, 8, 0x18, 0x18, 0xF, 0x1B, 0x1C, 2, 0x17};
        Unit* u = unit(kinds[random.below(10)], 1, 3000);
        u->removed = random.chance(10); u->dead = random.chance(10);
        if (random.chance(45) || x32::m32(addressOf(u) + 0x1F00) == 0x1B) { Unit* base = unit(random.chance(50) ? 0x46 : random.chance(30) ? 0x45 : 0x1C, 1); base->isProtected = random.chance(20); x32::m32(addressOf(u) + 0x1F30) = addressOf(base); }
        if (random.chance(50)) x32::m32(addressOf(u) + 0x1F34) = 0xE08F90;
        if (x32::m32(addressOf(u) + 0x1F00) == 0x18) { auto* s = static_cast<Squadron*>(u); for (s32 i = 0; i < s->planeCount; ++i) setRef(s->planes[i], unit(0xF, 1, 6000)); }
        if (u->classId != 0x18 && random.chance(60)) { Unit* q = unit(0x18, 1); x32::m32(addressOf(q) + 0x1F34) = random.chance(70) ? 0xE08F90 : 0; x32::m32(addressOf(u) + 0x9D4) = addressOf(q); }
        return u;
    }
    explicit Hunt(Random& r) : Stage((prepare(), r)) {
        static const x32::Fn group = [](Cpu& c) { leave(c, 0, (c.ecx >> 3) * 5 % 4); };
        for (u32 o : kOrders) x32::m32(o) = makeTable(0x0FF15000, {{3, group}}, 8);
        global<u8>(0xE17BF2) = random.chance(50);
        squadron = static_cast<Squadron*>(unit(0x18, random.below(2), 3000));
        for (s32 i = 0; i < squadron->planeCount; ++i) { Unit* p = unit(random.chance(15) ? 0x13 : 0xF, squadron->side); p->leadingParty = random.chance(30) ? 8 : random.below(8); p->unknown184 = random.chance(25); setRef(squadron->planes[i], p); }
        squadron->hasDropped = random.chance(50); squadron->unknown370 = random.chance(70) ? 2 : 1;
        sightings = addressOf(fresh<u8>(0xE00));
        Unit* some = nullptr;
        for (s32 i = random.below(6); i > 0; --i) {
            auto* node = fresh<u32>(3); auto* sight = fresh<u32>(2);
            node[1] = x32::m32(sightings + 0xDE8); node[2] = addressOf(sight); sight[1] = addressOf(some = enemy()); x32::m32(sightings + 0xDE8) = addressOf(node);
        }
        seen = sightings;
        if (!some || random.chance(40)) some = enemy();
        director = addressOf(fresh<u8>(0x200)); names.push_back({director, "director"});
        x32::m32(director) = makeTable(0x0FF15100, {{20, [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 0x1F0)); }}}, 32);
        x32::m32(director + 0x1F0) = random.below(3); x32::m32(director + 0x30) = random.chance(75) ? 1 : random.below(4); x32::m8(director + 0x3C) = random.chance(60); x32::m8(director + 0x3D) = random.chance(60); x32::m32(director + 0x54) = order();
        x32::m32(director + 0x5C) = random.chance(80) ? addressOf(some) : 0; x32::m32(director + 0x1F4) = random.chance(50) ? x32::m32(director + 0x54) : order(); x32::m32(director + 0x1F8) = random.next();
        auto* guard = reinterpret_cast<Vec3*>(static_cast<uintptr_t>(director + 0x1D0)); *guard = *place(3000); x32::m8(director + 0x1DC) = random.chance(65);
        auto* b = fresh<u32>(0x20); bot = addressOf(b); names.push_back({bot, "bot"});
        static const x32::Fn on = [](Cpu& c) { leave(c, 0, x32::m32(c.ecx) & 1); };
        static const x32::Fn score = [](Cpu& c) { leaveFloat(c, 1, salted(argument(c, 1), 31) * 0.04 - 0.1); };
        static const x32::Fn fits = [](Cpu& c) { leave(c, 1, salted(argument(c, 1), 3) != 0); };
        const u32 table = makeTable(0x0FF15200, {{1, [](Cpu& c) { leave(c, 0, (c.ecx >> 3 & 3) != 1); }}, {2, score}, {3, fits}}, 8);
        (void)on;
        b[1] = director; b[2] = addressOf(squadron); b[3] = b[5] = b[7] = table; b[4] = b[6] = b[8] = b[11] = bot; b[10] = random.below(2); b[12] = random.chance(90) ? bot + 0xC + 8 * random.below(3) : 0; b[13] = random.chance(50) ? addressOf(some) : 0;
        for (int i : {0x3C, 0x3D, 0x3E}) x32::m8(bot + i) = random.chance(30);
    }
    ~Hunt() { moreStubs.clear(); }
    static inline u32 seen = 0;
    static void prepare() {
        answer(moreStubs, {0x7ED920, 0x7EDAC0, 0x7ED7E0, 0x7ED8D0, 0x7EDA10, 0x7ED880, 0x7ED790}, [](Cpu& c) { leave(c, 1, salted(c.ecx + 77 * static_cast<u32>(c.esp & 0), 3) == 0); });
        moreStubs[0x7EDAC0] = [](Cpu& c) { leave(c, 0, salted(c.ecx, 7) == 0); };
        moreStubs[0x7ED7E0] = [](Cpu& c) { leave(c, 1, salted(c.ecx, 7) == 1); };
        moreStubs[0x7ED8D0] = [](Cpu& c) { leave(c, 1, salted(c.ecx, 7) == 2); };
        moreStubs[0x7EDA10] = [](Cpu& c) { leave(c, 1, salted(c.ecx, 7) == 3); };
        moreStubs[0x7ED880] = [](Cpu& c) { leave(c, 1, salted(c.ecx, 7) == 4); };
        moreStubs[0x7ED790] = [](Cpu& c) { leave(c, 1, salted(c.ecx + 64, 1)); };
        answer(moreStubs, {0x7EE6B0, 0x7EE720, 0x7EE8B0, 0x852820}, [](Cpu& c) { leave(c, 0, salted(c.ecx, 3) != 1); });
        answer(moreStubs, {0x811F50}, [](Cpu& c) { leave(c, 1, salted(c.ecx, 1)); });
        moreStubs[0x7B58D0] = [](Cpu& c) { leave(c, 0, salted(c.ecx, 1)); };
        moreStubs[0x922DC0] = [](Cpu& c) { leave(c, 0, salted(c.ecx, 1)); };
        moreStubs[0x7EE8F0] = [](Cpu& c) { written += say("can attack %X ", argument(c, 1)) + now->name(argument(c, 2)) + say(" %d %d\n", argument(c, 3) & 0xFF, argument(c, 4) & 0xFF); leave(c, 4, salted(argument(c, 2), 7) != 2); };
        moreStubs[0x521F10] = [](Cpu& c) { leave(c, 1, salted(c.ecx, 1)); };
        moreStubs[0x927C90] = [](Cpu& c) { leave(c, 1, salted(c.ecx, 1)); };
        moreStubs[0x927F10] = [](Cpu& c) { leave(c, 1, argument(c, 1) & 1); };
        moreStubs[0x71C4F0] = [](Cpu& c) { leave(c, 1, static_cast<s32>(x32::mf(argument(c, 1))) & 1); };
        moreStubs[0x71BE40] = [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 0x1F4)); };
        moreStubs[0x71EB60] = [](Cpu& c) { leave(c, 0, c.ecx + 0x58); };
        moreStubs[0x521EA0] = [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 4)); };
        moreStubs[0x71BE60] = [](Cpu& c) { leave(c, 0, x32::m32(c.ecx + 0x1F8) & 1); };
        moreStubs[0x80DC70] = [](Cpu& c) { leave(c, 0, (x32::m32(c.ecx + 0x1F8) >> 1 & 3) == 0); };
        moreStubs[0x71DF70] = [](Cpu& c) { leave(c, 0, (x32::m32(c.ecx + 0x1F8) >> 3 & 7) != 0); };
        moreStubs[0x9F7FE0] = [](Cpu& c) { written += say("near guard %X %g\n", argument(c, 1) - x32::m32(c.ecx + 4), x32::mf(c.esp + 8)); leave(c, 2, x32::m32(x32::m32(c.ecx + 4) + 0x1F8) >> 6 & 1); };
        moreStubs[0x71E430] = [](Cpu& c) { written += "end " + now->name(c.ecx) + say(" %X %d\n", argument(c, 1), argument(c, 2)); leave(c, 2); };
        moreStubs[0x71ECF0] = [](Cpu& c) { written += "add " + now->name(c.ecx) + say(" %X ", argument(c, 1)) + target(argument(c, 2)) + "\n"; leave(c, 2); };
        moreStubs[0x71D980] = [](Cpu& c) { written += "insert " + now->name(c.ecx) + say(" %X ", argument(c, 1)) + target(argument(c, 2)) + "\n"; leave(c, 2); };
        moreStubs[0x71D9E0] = [](Cpu& c) { written += "own targets " + now->name(c.ecx) + say(" %d\n", argument(c, 1)); leave(c, 1); };
        moreStubs[0x71D880] = [](Cpu& c) { written += "clear " + now->name(c.ecx) + "\n"; leave(c, 0); };
        moreStubs[0x8053C0] = [](Cpu& c) { written += say("side %d\n", c.ecx); leave(c, 0, seen); };
        moreStubs[0x7EEC50] = [](Cpu& c) { written += "choose " + now->name(argument(c, 1)) + say(" %d %d\n", argument(c, 2) & 0xFF, argument(c, 3)); leave(c, 3, kOrders[salted(argument(c, 1), 15)]); };
        moreStubs[0x9F6D80] = [](Cpu& c) { const u32 o = argument(c, 1); leave(c, 1, o >= 0xE08F18 && o <= 0xE08F50); };
        moreStubs[0x9F5B70] = [](Cpu& c) { written += "score " + now->name(argument(c, 1)) + "\n"; leave(c, 1); };
        moreStubs[0x71E4C0] = [](Cpu& c) { std::memcpy(reinterpret_cast<void*>(static_cast<uintptr_t>(argument(c, 1))), reinterpret_cast<void*>(static_cast<uintptr_t>(c.ecx + 0x1D0)), 13); leave(c, 1, argument(c, 1)); };
        moreStubs[0x42E740] = [](Cpu& c) { x32::mf(x32::m32(0xE188A8) + 0x594) = 2000.0f; leave(c, 0, x32::m32(0xE188A8)); };
    }
    std::string show() const {
        std::string t = written;
        for (s32 i = 10; i < 16; ++i) { const u32 w = x32::m32(bot + 4 * i); t += i == 14 ? say(" %g", x32::mf(bot + 4 * i)) : " " + name(w) + (w > bot && w < bot + 0x80 ? say("+%X", w - bot) : say(" %X", w < 0x10000000 ? w : 0)); }
        return t;
    }
};
void targets() {
    const auto bot = [](const char* name, u32 va, int words, int answers) {
        compare(name, va, 4000, [=](Run& go, Random& r) { Hunt s(r); if (words) go(va, s.bot, {r.number(0, 2)}); else go(va, s.bot); return s.show() + (answers ? say(" = %X", go.result - s.bot) : ""); }); };
    bot("filterFor", 0x9F6C80, 0, 1); bot("forgetOrders", 0x9F6DD0, 1, 0); bot("endOrders", 0x9F7C90, 0, 0); bot("checkOrder", 0x9F8160, 0, 0); bot("lookAround", 0x9F8470, 1, 0);
    compare("chooseTarget", 0x9F7810, 4000, [](Run& go, Random& r) { Hunt s(r); if (!x32::m32(s.bot + 0x30)) x32::m32(s.bot + 0x30) = s.bot + 0xC; go(0x9F7810, s.bot + 0x2C, {1.0f}); return s.show(); });
    compare("isAllowed", 0x9F7480, 4000, [](Run& go, Random& r) { Hunt s(r); go(0x9F7480, s.bot + 0x2C, {s.enemy()}); return yes(go); });
    compare("attackOrderFor", 0x9F6D60, 200, [](Run& go, Random& r) { Hunt s(r); go(0x9F6D60, s.bot, {s.squadron, r.below(2)}); return s.show() + say(" = %X", go.result); });
    for (u32 va : {0x9F7150u, 0x9F72A0u}) compare(va == 0x9F7150 ? "distanceTo" : "distanceWithGuard", va, 600, [va](Run& go, Random& r) { Hunt s(r); go(va, s.bot + 0x1C, {s.enemy()}); return number(static_cast<float>(go.number)); });
    compare("isNearGuardPlace", 0x9F7F40, 600, [](Run& go, Random& r) { Hunt s(r); go(0x9F7F40, s.bot + 0x1C, {s.enemy()}); return yes(go); });
    compare("accepts", 0x9F7010, 600, [](Run& go, Random& r) { Hunt s(r); go(0x9F7010, s.bot + 0x1C, {r.chance(90) ? s.enemy() : nullptr}); return yes(go); });
    compare("constructGuardFilter", 0x9F7210, 100, [](Run& go, Random& r) { Hunt s(r); auto* f = fresh<u32>(3); go(0x9F7210, f, {s.bot}); return say("%X %d %d", f[0], f[1] == s.bot, f[2] & 0xFF); });
    compare("looksForTargets", 0x9F5610, 600, [](Run& go, Random& r) { Hunt s(r); auto* b = fresh<u32>(4); b[3] = s.director; go(0x9F5610, b); return yes(go); });
    compare("isArmedKamikaze", 0x9F6BE0, 600, [](Run& go, Random& r) { Hunt s(r); Unit* u = s.enemy(); x32::m8(addressOf(u) + 0xC24) = r.chance(50); go(0x9F6BE0, u); return yes(go); });
    compare("canReachDepth", 0x9F59F0, 2000, [](Run& go, Random& r) {
        Hunt s(r); Unit* u = s.unit(6, 0);
        for (s32 i = r.below(4); i > 0; --i) { Unit* p = s.unit(r.chance(80) ? 0x20 : 0x24, 0); auto* type = fresh<u32>(0x24); type[0x20] = 5 + r.below(5); x32::m32(addressOf(p) + 0x3F4) = addressOf(type); p->nextPart = u->firstPart; setRef(u->firstPart, p); }
        go(0x9F59F0, 0, {u, r.chance(90) ? s.unit(r.chance(70) ? 8 : 6, 1) : nullptr}); return yes(go); });
    compare("searchTargets", 0x9F5D30, 1000, [](Run& go, Random& r) { Hunt s(r); auto* f = fresh<u32>(8); f[5] = addressOf(s.squadron); f[6] = f[7] = 5; go(0x9F5D30, f); return written + say("%d %d", f[6], f[7]); });
    compare("rankOf", 0x9F7B00, 1000, [](Run& go, Random& r) { Hunt s(r); auto* v = fresh<Vector<s32>>(); static const s32 k[] = {6, 8, 0x18, 0xF, 0x1B, 0x1C, 2, 5}; for (s32 i = r.below(5); i > 0; --i) v->append(k[r.below(8)]); go(0x9F7B00, 0, {v, s.enemy()}); return say("%d", go.result); });
}
const test::Group kTests[] = {{"targets", targets}};
}  // namespace
