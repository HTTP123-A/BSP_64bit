// effect_list_guards_test.cpp - own/effects/live_effects.cpp alone: the guards of the list of running parts (changes/effects_clean.tsv 8679D0, 866CD0).
//   stopPart(null): false, although the list has an empty place (the exe takes that place and reads address 0); a part that runs is still stopped
//   partNamed: a number behind the running places, or below 0, gives no part and asks nobody to make one; a number inside them still makes the part
#define NOMINMAX
#include <windows.h>
#include "../../own/effects/live_effects.cpp"
#include <cstdarg>

namespace {
using x32::u8; using x32::u32;
int bad = 0, made = 0, stopped = 0, lockDepth = 0, number = 0;
u32 lockObject = 0, kindObject = 0, partObject = 0;
u8* room = nullptr;
void expect(bool ok, const char* what) { if (!ok) { ++bad; printf("FAIL %s\n", what); } }
u32 at(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
}  // namespace
namespace game {
void enter(Lock&) { ++lockDepth; }
void leave(Lock&) { --lockDepth; }
void* allocate(u32 bytes) { void* p = room; room += (bytes + 31) & ~15u; return p; }
void release(void*) {}
int compareNames(const char* a, const char* b) { return _stricmp(a, b); }
}  // namespace game
namespace x32 {
void glog(const char* format, ...) { va_list a; va_start(a, format); vprintf(format, a); va_end(a); printf("\n"); }
Rep::Rep(u32, const char*, const char*, Fn) {}
bool rep_own(Rep*) { return true; }
Cpu* cur() { static Cpu cpu{}; return &cpu; }
void call(Cpu& c, u32 address) {
    const auto leave = [&c](int words, u32 result) { c.esp += 4 * (words + 1); c.eax = result; };
    const auto word = [&c](int i) { return game::global<u32>(c.esp + 4 + 4 * i); };
    if (address == ::game::exe::fn::effects::effectLock) return leave(0, lockObject);
    if (address == ::game::exe::fn::effects::findPartOfKind) {             // (name, out kind, out number): found
        game::global<u32>(word(1)) = kindObject;
        ++game::global<u32>(kindObject + 4);
        game::global<u32>(word(2)) = static_cast<u32>(number);
        return leave(3, 1);
    }
    if (address == 0x700 + effects::PartKind::kCreate) { ++made; return leave(1, partObject); }
    if (address == 0x800 + effects::Part::kStop) { ++stopped; return leave(0, 0); }
    ++bad; printf("FAIL unexpected call of %08X\n", address); leave(0, 0);
}
}  // namespace x32
int main() {
    using namespace effects;
    u8* low = static_cast<u8*>(VirtualAlloc(reinterpret_cast<void*>(0x30000000), 1 << 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (!low) { printf("no memory below 4 GB\n"); return 2; }
    room = low + 0x90000; x32::cur()->esp = at(low + 0x80000);
    auto* holder = reinterpret_cast<u32*>(low + 0x1000); holder[1] = at(low + 0x2000); lockObject = at(holder);
    auto* kindTable = reinterpret_cast<u32*>(low + 0x3000); auto* partTable = reinterpret_cast<u32*>(low + 0x4000);
    for (u32 i = 0; i < 32; ++i) { kindTable[i] = 0x700 + i; partTable[i] = 0x800 + i; }
    auto* partKind = reinterpret_cast<PartKind*>(low + 0x5000); partKind->table = at(kindTable); partKind->users = 100; kindObject = at(partKind);
    auto* part = reinterpret_cast<Part*>(low + 0x6000); part->table = at(partTable); part->users = 100; part->isRunning = 1; partObject = at(part);
    auto* effect = reinterpret_cast<Effect*>(low + 0x7000); auto* places = reinterpret_cast<u32*>(low + 0x8000);
    effect->running.items.address = at(places); effect->running.count = effect->running.capacity = 2; places[0] = 0; places[1] = at(part); places[2] = 0; places[3] = 0xDEAD;
    effect->kind.address = at(low + 0x9000);

    expect(!effect->stopPart(nullptr), "no part is not stopped");
    expect(stopped == 0 && places[0] == 0 && places[1] == at(part) && effect->fading.count == 0, "stopping no part changes nothing");
    expect(effect->stopPart(part) && stopped == 1 && places[1] == 0 && effect->fading.count == 1, "a part that runs is stopped and fades");

    game::String name{};
    for (const int outside : {2, 3, -1}) {
        number = outside;
        expect(effect->partNamed(name) == nullptr, "a part behind the places is none");
        expect(made == 0 && places[2] == 0 && places[3] == 0xDEAD, "nothing is made or written behind the places");
    }
    number = 1;
    expect(effect->partNamed(name) == part && made == 1 && places[1] == at(part), "a part inside the places is made");
    expect(lockDepth == 0, "the lock is left again");
    printf(bad ? "effect_list_guards: %d FAILED\n" : "effect_list_guards: all right\n", bad);
    return bad != 0;
}
namespace ultra { void Log(const char*, ...) {} }                            // for own/shared/mission_end.cpp
