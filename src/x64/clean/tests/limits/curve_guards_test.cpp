// curve_guards_test.cpp - own/effects/curves.cpp + particle_text.cpp: lines of a particle file that the exe cannot take (changes/effects_clean.tsv AFC470, AF5740).
// Every block has a canary behind it and is filled with 0xCD, so a read of what nobody wrote gives a strange number and a write behind it is seen.
#define NOMINMAX
#include <windows.h>
#include "../../own/effects/curves.cpp"
#if defined(RETIRED_STRICT)                                                // tools/checks/retired_ranges.py: the same test with the retired pool's page closed (own/shared/retired_watch.h)
#include "own/shared/weak_owner.cpp"
#include "../../own/shared/retired_watch.h"
namespace ultra { void IniString(const char*, const char*, const char* value, char* out, unsigned size) { std::snprintf(out, size, "%s", value); } }
#endif
#include <cstdarg>
#include <map>
#include <string>

namespace {
using x32::u8; using x32::u32;
int bad = 0;
u8* room = nullptr;
std::map<u32, u32> blocks;                                                // address -> bytes
void expect(bool ok, const std::string& what) { if (!ok) { ++bad; printf("FAIL %s\n", what.c_str()); } }
u32 at(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
void* take(u32 bytes) {
    u8* p = room; room += (bytes + 47) & ~15u; std::memset(p, 0xCD, bytes + 16); std::memset(p + bytes, 0xA5, 16); blocks[at(p)] = bytes; return p;
}
bool isClean() {
    for (const auto& [address, bytes] : blocks) for (u32 i = 0; i < 16; ++i) if (game::global<u8>(address + bytes + i) != 0xA5) return false;
    return true;
}
}  // namespace
namespace game {
void enter(Lock&) {}
void leave(Lock&) {}
void* allocate(u32 bytes) { return take(bytes); }
void release(void*) {}
void* poolAllocate(u32 bytes) { return take(bytes); }
void poolRelease(void*, u32) {}
#if !defined(RETIRED_STRICT)
bool retire(std::uint32_t, std::uint32_t, const char*) { return true; }   // shared/retired_watch.cpp is a test of its own (tools/checks/retired_ranges.py, tests/native64/retired_range_test.cpp)
#endif
void String::resize(int, bool) { ++bad; printf("FAIL a text was made\n"); }   // only TextFile::load would
int compareNames(const char* a, const char* b) { return _stricmp(a, b); }
}  // namespace game
namespace x32 {
void glog(const char* format, ...) { va_list a; va_start(a, format); vprintf(format, a); va_end(a); printf("\n"); }
Rep::Rep(u32, const char*, const char*, Fn) {}
bool rep_own(Rep*) { return true; }
Cpu* cur() { static Cpu cpu{}; return &cpu; }
void call(Cpu& c, u32 address) { ++bad; printf("FAIL unexpected call of %08X\n", address); c.esp += 4; }
}  // namespace x32
int main() {
    using namespace effects;
    u8* low = static_cast<u8*>(VirtualAlloc(reinterpret_cast<void*>(0x30000000), 1 << 24, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    const u32 buffer = ::game::exe::var::data::lineBuffer, after = ::game::exe::var::effects::modelCount;
    bool globals = low != nullptr;
    for (u32 page = buffer & ~0xFFFFu; page <= (after & ~0xFFFFu); page += 0x10000) globals &= VirtualAlloc(reinterpret_cast<void*>(static_cast<uintptr_t>(page)), 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) != nullptr;
    if (!globals) { printf("no memory at the game's addresses\n"); return 2; }
    room = low + 0x10000; x32::cur()->esp = at(low + 0x8000);
#if defined(RETIRED_STRICT)
    const auto weakPage = shared_weak_owner::weakPoolShell() & ~0xFFFFu;
    if (!VirtualAlloc(reinterpret_cast<void*>(uintptr_t(weakPage)), 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) return 2;
    game::retiredStopNow();                                               // F8D344 is retired (curves.cpp): a touch of it ends the program with exit 86 and names the function; its neighbours on the page (modelCount) pass
#endif
#if defined(RETIRED_STRICT)
    shared_weak_owner::startWeakPool();
    auto* slot = shared_weak_owner::takeWeakSlot();
    auto& weak = shared_weak_owner::WeakHandleOwner::get().pool;
    auto saved = weak.handleOf(slot);
    expect(slot && saved && weak.resolve(saved) == slot, "live weak handle");
    shared_weak_owner::giveWeakSlot(slot);
    expect(!weak.resolve(saved), "stale weak handle finds nothing");
    expect(shared_weak_owner::takeWeakSlot() == slot && !weak.resolve(saved), "weak slot reused");
#endif
    const auto curveOf = [](const std::string& line) {
        CurveKeys keys; keys.construct(); keys.startFlat(0.0f, 0.0f); keys.read(line.c_str());
        return keys.makeCurve();
    };
    // good lines: as the game
    Curve* c = curveOf("Linear 3 0 1 50 3 100 5");
    expect(c && c->count == 2 && c->at(25.0f) == 2.0f && c->at(100.0f) == 5.0f && c->highest() == 5.0f, "a good line");
    expect(curveOf("Const 7")->at(50.0f) == 7.0f, "a constant line");
    // the last point is not at 100: the last piece goes on, nothing behind the block is read
    c = curveOf("Linear 3 0 1 50 3 80 4");
    expect(c != nullptr, "a line that ends at 80 gives a curve");
    if (c) expect(c->count == 2 && c->at(25.0f) == 2.0f && c->at(100.0f) == 3.0f && c->areaTo(100.0f) == 250.0f && c->highest() == 3.0f, "a line that ends at 80: its last good value goes on to 100");
    // the first point is not at 0: its value everywhere
    for (const char* line : {"Linear 2 10 1 100 2", "Hermite 2 10 1 0 0 1 0 100 2 -1 0 0 0"}) {
        c = curveOf(line);
        expect(c && c->at(1.0f) == 1.0f && c->at(50.0f) == 1.0f && c->at(100.0f) == 1.0f && c->highest() == 1.0f && c->areaTo(100.0f) == 100.0f, std::string("no usable point: ") + line);
    }
    // more pieces than a byte can count
    std::string many = "Linear 400";
    for (int i = 0; i < 400; ++i) many += " " + std::to_string(i == 399 ? 100.0 : i * 0.25) + " 1";
    c = curveOf(many);
    expect(c && c->count == 255 && c->at(99.0f) == 1.0f && c->at(10.0f) == 1.0f, "400 points: 255 pieces, the last one goes on");
    expect(isClean(), "nothing is written behind a block");
    // a line longer than the line buffer
    game::global<u32>(after) = 0x12345678;
    const std::string text = std::string(6000, 'x') + "\nshort\n";
    auto* data = static_cast<char*>(take(static_cast<u32>(text.size()))); std::memcpy(data, text.data(), text.size());
    TextFile file{}; file.data.address = at(data); file.bytes = file.end = static_cast<s32>(text.size());
    PoolText line;
    expect(file.next(line) && line.view().size() == 4095, "a line of 6,000 keeps 4,095");
    expect(game::global<u32>(after) == 0x12345678, "what lies behind the line buffer stays");
    expect(file.next(line) && line.view() == "short", "the next line is the next one");
    expect(isClean(), "nothing is written behind a block (text)");
    printf(bad ? "curve_guards: %d FAILED\n" : "curve_guards: all right\n", bad);
    return bad != 0;
}
