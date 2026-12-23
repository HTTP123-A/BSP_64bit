// gunnery_candidates_test.cpp - the whole row 864FE0 UnitGunneryAi_Tick (generated_ai/xmixed864fe0r_01.cpp) with a unit that sees 0 to 300 targets
// (+ the [aa] spread case: 6 machine guns, 3 planes, 2 guns each):
// its gun must be offered every target once, the lowest rank number first and inside a rank the nearest. The exe has 80 places: with 81 targets and more
// a number of the order lies on the pointer of candidate 0, and the row reads address number + C4 (USN05 20/12: 000000F2).
#define NOMINMAX
#define K3_VIA_DISPATCHER                                                  // every call of the row arrives in x32::call below
#include <windows.h>
#include <algorithm>
#include "../../own/generated_ai/xmixed864fe0r_01.cpp"
#include <cstdarg>
#include <cstdio>
namespace weapons::director {                                             // B20 (W2): 864FE0 asks the director owner; the test unit has no director order
const OrderTarget& newestAttackTarget(const void*) { static OrderTarget none{}; return none; }
}

extern "C" {
#define DIRECT(A) void k3_##A(x32::Cpu&) {}
DIRECT(00403560) DIRECT(00427EB0) DIRECT(0042B2F0) DIRECT(0042EDD0) DIRECT(0042EE00) DIRECT(00432650) DIRECT(00521EA0) DIRECT(005459E0) DIRECT(0063BCD0)
DIRECT(00727F10) DIRECT(00728000) DIRECT(00729B90) DIRECT(00729BC0) DIRECT(008053C0) DIRECT(00862110) DIRECT(00862440) DIRECT(008624C0) DIRECT(00862C30) DIRECT(00862CD0)
DIRECT(00863990) DIRECT(00863BF0) DIRECT(00864CA0) DIRECT(00864D90)
}
namespace {
using x32::u8; using x32::u32; using x32::s32;
constexpr u32 kNothing = 0x700, kYes = 0x701;                              // two functions in the tables of the test's objects
struct Target { u32 address; s32 rank; float distance; };
std::vector<Target> targets;
std::vector<u32> offered;
bool accepting = false;                                                    // the AA case: every gun accepts every target
std::vector<std::pair<u32, u32>> given;                                    // (gun, target) of Gun_SetBotFireTarget
u32 settingsObject, knowledgeObject;
int cleared = 0, bad = 0;
void expect(bool ok, const char* what, int n) { if (!ok) { ++bad; printf("FAIL %d targets: %s\n", n, what); } }
LONG WINAPI onFault(EXCEPTION_POINTERS* e) {
    printf("gunnery_candidates: FAILED with %d targets: the row reads address %08X\n", int(targets.size()), u32(e->ExceptionRecord->ExceptionInformation[1]));
    fflush(stdout); _exit(1);
}
}
namespace x32 {
void glog(const char* format, ...) { va_list a; va_start(a, format); vprintf(format, a); va_end(a); printf("\n"); }
Rep::Rep(u32, const char*, const char*, Fn) {}
bool rep_own(Rep*) { return true; }
Cpu* cur() { static Cpu cpu{}; return &cpu; }
void call(Cpu& c, u32 address) {
    namespace fn = ::game::exe::fn;
    const auto word = [&c](int i) { return game::global<u32>(c.esp + 4 + 4 * i); };
    c.eax = 0;
    switch (address) {
    case kNothing: case fn::shared::vector_constructor_iterator: case fn::weapons::BSP_Entity_UnitAiSuppressesGunnery: case fn::weapons::BSP_UnitGunneryVisibility_Age:
    case fn::weapons::BSP_Gun_IsTorpedoClassLauncher: return;
    case kYes: case fn::weapons::BSP_UnitGunneryVisibility_Test: c.eax = 1; return;
    case fn::score::settings: c.eax = settingsObject; return;
    case fn::entity::knowledgeOf: c.eax = knowledgeObject; return;
    case fn::weapons::BSP_UnitGunneryAi_ScoreCandidate:
        for (const Target& t : targets) if (t.address == word(1)) { game::global<float>(word(2)) = t.distance; c.eax = 1; }
        return;
    case fn::weapons::BSP_Gun_BotSlotAcceptsTarget: offered.push_back(word(0)); c.eax = accepting; return;      // no: the next one is offered, too
    case fn::weapons::BSP_Gun_SetBotFireTarget: given.push_back({c.ecx, word(0)}); return;
    case fn::weapons::BSP_UnitGunneryAi_AddGunToTargetRecord: return;
    case fn::gun::forgetTarget: ++cleared; return;
    }
    ++bad; printf("FAIL unexpected call of %08X\n", address);
}
}
int main() {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    SetUnhandledExceptionFilter(onFault);
    using namespace game; using namespace game::xmixed864fe0r;
    u8* low = static_cast<u8*>(VirtualAlloc(reinterpret_cast<void*>(0x30000000), 1 << 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (!low || !VirtualAlloc(reinterpret_cast<void*>(0xE10000), 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) { printf("no memory at the game's places\n"); return 2; }
    const u32 room = addressOf(low);
    const auto place = [](u32 a) -> u32& { return global<u32>(a); };
    const u32 tick = room + 0x1000, unit = room + 0x2000, table = room + 0x3000, head = room + 0x4000, gunNode = room + 0x5000, gun = room + 0x6000;
    settingsObject = room + 0x7000; knowledgeObject = room + 0x8000; x32::cur()->esp = room + 0xF0000;
    for (u32 i = 0; i < 100; ++i) place(table + 4 * i) = kNothing;
    const u32 yesTable = room + 0x3800; place(yesTable + 4) = kYes;
    const u32 filter = room + 0x3900, director = room + 0x3A00; place(filter) = yesTable; place(director) = table;
    place(unit) = table; place(unit + 0x394) = 1; place(unit + 0x398) = gunNode; place(gunNode + 8) = gun;
    place(tick + 0x50) = unit; place(tick + 0x58) = 1; place(tick + 0x5C) = director; place(tick + 0x60) = filter; place(tick + 0x70) = 1; place(tick + 0x80) = 1;
    place(tick + 0xB0 + 4) = head; place(head) = head;
    for (s32 kind = 0; kind < 97; ++kind) table_E19BF8[kind] = kind * 7 % 5;
    for (const int n : {0, 1, 4, 5, 79, 80, 81, 82, 85, 120, 300}) {
        targets.clear(); offered.clear(); cleared = 0;
        u32 last = knowledgeObject + 0xDE8; place(last) = 0;
        for (int i = 0; i < n; ++i) {
            const u32 node = room + 0x10000 + i * 0x200, sighting = node + 0x10, target = node + 0x20;
            const s32 kind = i * 31 % 97;
            place(node + 8) = sighting; place(sighting + 4) = target; place(target + 0xC4) = u32(kind); place(node + 4) = 0;
            place(last) = node; last = node + 4;
            targets.push_back({target, table_E19BF8[kind], float(i * 37 % 50)});
        }
        UnitGunneryAi_Tick(pointer<UnitGunneryAi>(tick), 1.0f);
        std::vector<Target> wanted = targets;                              // the list of the row, last = first choice; equals keep the order in which they were seen
        std::stable_sort(wanted.begin(), wanted.end(), [](const Target& a, const Target& b) { return a.rank != b.rank ? a.rank > b.rank : a.distance > b.distance; });
        bool same = offered.size() == wanted.size();
        for (size_t i = 0; same && i < wanted.size(); ++i) same = offered[i] == wanted[wanted.size() - 1 - i].address;
        expect(same, "the gun is offered each target once, in order", n);
        expect(cleared == 1, "a gun without a target forgets its old one", n);
    }
    // ours ([aa] spread, own/weapons/aa/aa_rules.h): category 1 (machine guns), 6 guns that accept everything, 3 planes: 2 guns each, not 6 on one
    {
        place(unit + 0x394) = 0; place(unit + 0x394 + 12) = 1; place(tick + 0x70) = 0x0101; place(tick + 0x84) = 1;   // items_70 are bytes
        const u32 aaClass = room + 0x9000; place(aaClass + 0x80) = 1;
        u32 link = unit + 0x398 + 12;
        for (int g = 0; g < 6; ++g) {
            const u32 node = room + 0xA000 + g * 0x10, aaGun = room + 0xB000 + g * 0x400;
            place(aaGun + 0x3F4) = aaClass; place(node + 8) = aaGun; place(node + 4) = 0;
            place(link) = node; link = node + 4;
        }
        targets.clear(); offered.clear(); given.clear(); cleared = 0; accepting = true;
        u32 last = knowledgeObject + 0xDE8; place(last) = 0;
        for (int i = 0; i < 3; ++i) {
            const u32 node = room + 0x10000 + i * 0x200, sighting = node + 0x10, target = node + 0x20;
            place(node + 8) = sighting; place(sighting + 4) = target; place(target + 0xC4) = 0; place(node + 4) = 0;
            place(last) = node; last = node + 4;
            targets.push_back({target, table_E19BF8[0], float(100 + i * 50)});
        }
        UnitGunneryAi_Tick(pointer<UnitGunneryAi>(tick), 1.0f);
        std::vector<int> per(3, 0);
        for (const auto& [g, t] : given) for (int i = 0; i < 3; ++i) per[i] += targets[i].address == t;
        expect(given.size() == 6, "aa spread: every gun gets a target", int(given.size()));
        expect(per[0] == 2 && per[1] == 2 && per[2] == 2, "aa spread: 2 guns on each of 3 planes", per[0] * 100 + per[1] * 10 + per[2]);
        accepting = false;
    }
    printf(bad ? "gunnery_candidates: %d FAILED\n" : "gunnery_candidates: all right\n", bad);
    return bad != 0;
}
