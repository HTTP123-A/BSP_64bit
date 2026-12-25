// effect_null_kind_test.cpp - own/effects/live_effects.cpp alone: an effect without a kind (not loaded in this mission, or no such name) is no effect.
// Crash of 20 Dec 2026: the starter at a place (8685E0) asked "is it near enough" with a null kind and the game read address 0Ch; 8689C0 had the test.
//   both starters, null kind: the answer is none, nothing asks for the distance, nothing is made, nothing is let go, the lock is left again
//   both starters, a kind that is too far: the distance is asked once, the answer is none, and the kind that came by value is let go once
#define NOMINMAX
#include <windows.h>
#include "../../own/effects/live_effects.cpp"
#include <cstdarg>

namespace {
using x32::u8; using x32::u32;
int bad = 0, distanceAsked = 0, nullAsked = 0, deleted = 0, lockDepth = 0, lockTaken = 0;
u32 lockObject = 0;
void expect(bool ok, const char* what) { if (!ok) { ++bad; printf("FAIL %s\n", what); } }
}  // namespace
namespace game {                                                          // shared/memory.cpp is not linked: the lock only counts, nothing may be made or freed here
void enter(Lock&) { ++lockDepth; ++lockTaken; }
void leave(Lock&) { --lockDepth; }
void* allocate(u32) { ++bad; printf("FAIL something was made\n"); return nullptr; }
void release(void*) {}
int compareNames(const char* a, const char* b) { return _stricmp(a, b); }
}  // namespace game
namespace x32 {
void glog(const char* format, ...) { va_list a; va_start(a, format); vprintf(format, a); va_end(a); printf("\n"); }
Rep::Rep(u32, const char*, const char*, Fn) {}                            // the rows are not registered: the starters are called by name
bool rep_own(Rep*) { return true; }
Cpu* cur() { static Cpu cpu{}; return &cpu; }
void call(Cpu& c, u32 address) {                                          // the game's functions that live_effects.cpp calls; each takes its stack words with it
    const auto leave = [&c](int words, u32 result) { c.esp += 4 * (words + 1); c.eax = result; };
    if (address == ::game::exe::fn::effects::effectLock) return leave(0, lockObject);
    if (address == ::game::exe::fn::effects::isNearEnough) { ++distanceAsked; nullAsked += c.ecx == 0; return leave(2, 0); }
    if (address == 0x666) { ++deleted; return leave(0, 0); }
    ++bad; printf("FAIL unexpected call of %08X\n", address); leave(0, 0);
}
}  // namespace x32
int main() {
    u8* low = static_cast<u8*>(VirtualAlloc(reinterpret_cast<void*>(0x30000000), 1 << 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    bool globals = low != nullptr;
    for (const u32 at : {::game::exe::var::data::data_F87610, ::game::exe::var::theGame})
        globals &= VirtualAlloc(reinterpret_cast<void*>(static_cast<uintptr_t>(at & ~0xFFFFu)), 0x20000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) != nullptr;
    if (!globals) { printf("no memory at the game's addresses\n"); return 2; }
    const auto at = [](const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); };
    x32::cur()->esp = at(low + 0x80000);
    using effects::EffectKind; using effects::SceneNode; using effects::Effect; using game::Ref; using game::Vec3;
    auto* world = reinterpret_cast<u32*>(low + 0x1000); game::global<u32>(::game::exe::var::theGame) = at(world);
    auto* holder = reinterpret_cast<u32*>(low + 0x12000); holder[1] = at(low + 0x13000); lockObject = at(holder);
    auto* kind = reinterpret_cast<EffectKind*>(low + 0x14000); auto* table = reinterpret_cast<u32*>(low + 0x15000); for (int i = 0; i < 16; ++i) table[i] = 0x666;
    auto* place = reinterpret_cast<Vec3*>(low + 0x16000); *place = {1.0f, 2.0f, 3.0f};
    auto* out = reinterpret_cast<Ref<Effect>*>(low + 0x17000);
    auto* parent = reinterpret_cast<SceneNode*>(low + 0x18000); parent->flags = SceneNode::kWorldIsFresh;
    for (int onNode = 0; onNode < 2; ++onNode) for (int withKind = 0; withKind < 2; ++withKind) {
        distanceAsked = nullAsked = deleted = lockTaken = 0; out->address = 0xDEAD; kind->table = at(table); kind->users = 1;
        EffectKind* given = withKind ? kind : nullptr;
        if (onNode) effects::createOn(out, parent, given, place, false, 0, 0); else effects::createAt(out, nullptr, given, place, 0, 0);
        printf("%s, %s kind: distance asked %d, let go %d\n", onNode ? "8689C0 on a node" : "8685E0 at a place", withKind ? "a far" : "no", distanceAsked, deleted);
        expect(out->address == 0, "the answer is none");
        expect(lockTaken == 1 && lockDepth == 0, "the lock of the effects is taken once and left");
        expect(nullAsked == 0, "the game is never asked about a null kind");
        expect(distanceAsked == withKind, "the distance is asked for a kind only");
        expect(deleted == withKind, "the kind that came by value is let go, a null one is not");
    }
    printf(bad ? "effect_null_kind: %d FAILED\n" : "effect_null_kind: all right\n", bad);
    return bad != 0;
}
namespace ultra { void Log(const char*, ...) {} }                            // for own/shared/mission_end.cpp
