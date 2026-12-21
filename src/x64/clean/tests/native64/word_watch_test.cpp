// word_watch_test.cpp - the word watch (own/shared/word_watch.h) on a real type: the buttons of the mouse, whose shell bytes a widget still read after they had moved (21/12).
// Built by tools/checks/word_watch_check.py with the watch's own switches. Argument: good | widget | helper | copy | translated | vector | string | late | wrote | stale | moved | lent
// Every run also meets the exe once: the shell, behind the owner, is imported back (the import is no reader).
#include "own/input/device_owner/state.h"
#include "own/native64/marshal.h"
#include <windows.h>
#include <intrin.h>
#include <cstdio>
#include <cstring>
struct HistoryShell { std::uint32_t dispatch, refs, slot; input::Keys now, before; };
#include "own/native64/marshal_device_history.h"
using namespace game;
namespace game::native64 {                                                // the judge's list of rows: not needed here
void addTwinRow(FsTwinRow*) {}
void addExporter(void (*)()) {}
void addMeeting(void (*)(), void (*)()) {}
void exportEverything() {}
}
Owners<input::DeviceHistory>& mice() { static Owners<input::DeviceHistory> all; return all; }
const bool twinned = native64::registerTwin<HistoryShell, input::DeviceHistory, native64::DeviceHistoryMarshal, &mice>();

__declspec(noinline) bool askOwner(std::uint32_t mouse) { return mice().of(mouse)->pressed(0); }
__declspec(noinline) bool neighbours(std::uint32_t mouse) { auto* s = reinterpret_cast<HistoryShell*>(std::uintptr_t(mouse)); return ++s->refs && s->slot == 7; }
__declspec(noinline) bool oldWidget(const std::uint8_t* mouse, unsigned button) { return mouse[0xC + button] && !mouse[0x10C + button]; }            // as the list box read it
__declspec(noinline) std::uint8_t helper(const std::uint8_t* p) { return *p; }                                                                        // the address was worked out elsewhere
__declspec(noinline) void copyAll(void* to, std::uint32_t mouse, unsigned n) { std::memcpy(to, reinterpret_cast<void*>(std::uintptr_t(mouse)), n); }
__declspec(noinline) std::uint32_t translated(const std::uint32_t* registers) { return *reinterpret_cast<std::uint32_t*>(std::uintptr_t(registers[1] + 0x10C)); }   // as the translated code reads
__declspec(noinline) float vectorLoad(const void* p) { return _mm_cvtss_f32(_mm_loadu_ps(static_cast<const float*>(p))); }
__declspec(noinline) void stringMove(void* to, const void* from) { __movsb(static_cast<unsigned char*>(to), static_cast<const unsigned char*>(from), 16); }
// A function that writes the old place and reads it back to copy it on (Airframe +908, EnginePower +58, 21/12): its own value, not behind.
__declspec(noinline) std::uint8_t writeThenRead(volatile std::uint8_t* mouse, bool write, bool read) { if (write) mouse[0xD] = 0; return read ? mouse[0xD] : 0; }
__declspec(noinline) void ownerMoves(std::uint32_t mouse) { mice().of(mouse)->now[1] = 2; }
__declspec(noinline) std::uint8_t writeMoveRead(volatile std::uint8_t* mouse, std::uint32_t at) { mouse[0xD] = 0; ownerMoves(at); return mouse[0xD]; }   // the owner moved on in between

int main(int n, char** a) {
    const char* what = n > 1 ? a[1] : "good";
    void* memory = VirtualAlloc(reinterpret_cast<void*>(0x30000000), 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!memory) return 2;
    auto* s = new (static_cast<char*>(memory) + 0x234) HistoryShell{1, 1, 7};
    s->now[0] = 1;
    const std::uint32_t at = native64::shellAddress(s), next = at + 0x1000;
    unsigned seen = 0; std::uint8_t copy[sizeof(HistoryShell)];
    mice().adopt(at, [&](input::DeviceHistory& to) { native64::Check all; if (!native64::DeviceHistoryMarshal::importFrom(*s, to, all)) std::abort(); });   // the import may read the old words
    mice().make(next);
    for (int tick = 0; tick < 1000; ++tick) {
        seen += askOwner(at) + neighbours(at);
        if (tick < 998) continue;
        mice().of(at)->now[1] = 1;                                           // the mouse moves on in the owner alone: whoever reads the old place of this button gets a wrong answer
        if (!std::strcmp(what, "widget")) seen += oldWidget(reinterpret_cast<std::uint8_t*>(s), 1);
        if (!std::strcmp(what, "helper")) seen += helper(&s->before[3]);
        if (!std::strcmp(what, "copy")) copyAll(copy, at, sizeof copy), seen += copy[0];
        if (!std::strcmp(what, "translated")) { const std::uint32_t registers[2] = {0, at}; seen += translated(registers); }
        if (!std::strcmp(what, "vector")) seen += vectorLoad(&s->before[0]) != 0;
        if (!std::strcmp(what, "string")) stringMove(copy, &s->before[0]), seen += copy[0];
        if (!std::strcmp(what, "wrote")) seen += writeThenRead(reinterpret_cast<std::uint8_t*>(s), true, true);
        if (!std::strcmp(what, "stale") && tick == 998) { writeThenRead(reinterpret_cast<std::uint8_t*>(s), true, false); Sleep(5); seen += writeThenRead(reinterpret_cast<std::uint8_t*>(s), false, true); }   // a read a frame later
        if (!std::strcmp(what, "moved")) seen += writeMoveRead(reinterpret_cast<std::uint8_t*>(s), at);
        if (tick == 998) {                                                  // a meeting: the shell lent to the exe is read there on purpose
            watch::Lend lend(at, sizeof(HistoryShell));
            seen += oldWidget(reinterpret_cast<std::uint8_t*>(s), 1);
            if (!std::strcmp(what, "lent")) seen += helper(reinterpret_cast<std::uint8_t*>(std::uintptr_t(next + 0xC)));   // another shell, not lent: still a reader
        }
        if (tick == 999) { native64::Check all; if (!native64::DeviceHistoryMarshal::importFrom(*s, *mice().of(at), all)) std::abort(); }   // as after the exe in a meeting
    }
    mice().drop(at); mice().drop(next);
    seen += s->now[1];                                                      // the shell is nobody's now: free to read
    if (!std::strcmp(what, "late")) { mice().make(next); seen += helper(reinterpret_cast<std::uint8_t*>(std::uintptr_t(next + 0xC))); }
    std::printf("played on: %u\n", seen);
    return 0;
}
