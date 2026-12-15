// returns_test.cpp - small setters whose caller may read what the exe leaves in eax: the answer is compared, not only the memory.
#include "objects.h"

namespace weapons::returns_test {
using namespace test;
namespace {
void run() {
    quickReset = true;
    struct Setter { const char* name; u32 function; int arguments; bool takesPlaces; };
    static constexpr Setter kSetters[] = {{"startAt", 0x6E05F0, 1, true}, {"boxOf", 0x98A710, 2, true}, {"transpose", 0x6FDD00, 0, false}, {"aimAt", 0x6E3F90, 2, true}, {"setRackAmmo", 0x6E3770, 1, false},
        {"setAmmo", 0x6E3530, 1, false}, {"setGroup", 0x727E10, 2, false}, {"setFlags", 0x71C0A0, 1, false}, {"setPlanes", 0x6EB660, 1, false}, {"setDefaults", 0x836EF0, 0, false}};
    for (const Setter& f : kSetters) compare(f.name, f.function, 300, [&f](Run& go, Random& r) {
        Scene s(r, {});
        const Word a = f.takesPlaces ? Word(s.at(1)) : Word(r.below(90)), b = f.takesPlaces ? Word(s.at(2)) : Word(r.below(90));
        return s.say(f.arguments == 2 ? go(f.function, s.at(0), {a, b}) : f.arguments == 1 ? go(f.function, s.at(0), {a}) : go(f.function, s.at(0)));
    });
    compare("setPathPoint", 0x71C0B0, 300, [](Run& go, Random& r) {
        Scene s(r, {{0x7AE060, "i"}});
        s.link(0, 0x1A4, 1);
        return s.say(go(0x71C0B0, s.at(0), {r.below(90)}));
    });
    compare("trailEnd", 0x6E0CD0, 300, [](Run& go, Random& r) {
        Scene s(r, {{0xB6DB70, ""}});
        s.link(0, 0x110, 1);
        s.byte(1, 0x5C) = r.chance(50) ? 2 : 0;
        return s.say(go(0x6E0CD0, s.at(0), {s.at(2)}));
    });
}
Group group("returns", run);
}  // namespace
}  // namespace weapons::returns_test
