// two_threads_test.cpp - hooks that the workers of the frame run for several objects at once (guest_test.h, together()). Plants: the same code without its lock.
// flags: -fno-sanitize=address,undefined -fsanitize=thread
#define GUEST_TEST_WITHOUT_TEXT
#include "guest_test.h"
#include "../../own/shared/memory.h"
#include "../../own/shared/strings.cpp"
#include "../../own/weapons/bomb_sight.cpp"
int ultra::IniInt(const char*, const char*, int other) { return other; }
float ultra::IniFloat(const char*, const char*, float other) { return other; }
static std::map<const void*, game::planes::SquadronRecord>& records() { static std::map<const void*, game::planes::SquadronRecord> all; return all; }
game::planes::SquadronRecord& game::planes::recordOf(const Squadron* squadron) { return records().at(squadron); }

TEST("the places of many squadrons' wingmen (7F23A0, the crash of USN09)") {
    constexpr int kThreads = 8, kSquadrons = 700;                             // more than the 500 at which the table is emptied
    static u32 squadrons[kSquadrons]; const u32 where = block(12);
    for (u32& s : squadrons) {
        s = block(0x40); auto& r = records()[reinterpret_cast<const void*>(uintptr_t(s))]; r.roster.count = 1;
        r.roster.items[0] = reinterpret_cast<decltype(+r.roster.items[0])>(uintptr_t(block(0x900)));
    }
    stub(::game::exe::fn::entity::worldPosition, [where](Cpu& c) { c.eax = where; });
    stub(::game::exe::fn::planes::placeInFormation, [](Cpu& c) { c.esp += 12; });
    bomb_sight::g_stationNext = [](Cpu& c) { x32::call(c, ::game::exe::fn::planes::placeInFormation); };
    guest_test::together(kThreads, 6000, [](int thread, int round) {
        Cpu& c = *x32::cur(); const Cpu before = c; static thread_local const u32 station = block(20);
        c.ecx = squadrons[(thread * 91 + round) % kSquadrons]; c.esp -= 12; word(c.esp + 4) = 1; word(c.esp + 8) = station;
        bomb_sight::onStation(c); c = before;
    });
    bomb_sight::g_shares.clear();
}
