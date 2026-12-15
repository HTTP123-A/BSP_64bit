// argcheck.h - run-time net: argument words that a clean function passes, against the ret of the exe function it calls. Off by default (argcheck::on).
// Call BEFORE the guest call, in x32::asm_call and in the call helper of own/shared/game.h:  if (argcheck::on) [[unlikely]] argcheck::test(target, ecx, n);
// One line per target, count and caller. "WRONG" = ret n differs. "DOUBTFUL" = words for a function with plain ret although ecx is set (the fault of 522F10; a cdecl function with a stray ecx looks the same).
#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <mutex>
#include <set>
#include <tuple>
extern "C" __declspec(dllimport) unsigned short __stdcall RtlCaptureStackBackTrace(unsigned long, unsigned long, void**, unsigned long*);
namespace argcheck {
struct Entry { uint32_t address; uint16_t bytes; };
inline constexpr Entry kTable[] = {
#include "argcount.inc"
};
inline bool on = false;
inline void (*line)(const char*) = [](const char* s) { fputs(s, stderr); };
__declspec(noinline) inline void test(uint32_t target, uint32_t ecx, int words) {
    target &= 0x0FFFFFFFu;                                                // core_va
    const Entry* const e = std::lower_bound(std::begin(kTable), std::end(kTable), target, [](const Entry& a, uint32_t b) { return a.address < b; });
    if (e == std::end(kTable) || e->address != target || e->bytes == 4 * words) return;
    if (e->bytes == 0 && ecx == 0) return;                                // cdecl
    void* from[4] = {};
    RtlCaptureStackBackTrace(1, 4, from, nullptr);
    static std::mutex lock;
    static std::set<std::tuple<uint32_t, int, void*, void*>> seen;
    const std::lock_guard guard(lock);
    if (!seen.emplace(target, words, from[0], from[1]).second) return;
    char text[200];
    snprintf(text, sizeof text, "argcheck %s %06X takes %d bytes, given %d, ecx %08X, from %p %p %p %p\n", e->bytes ? "WRONG" : "DOUBTFUL", target, e->bytes, 4 * words, ecx, from[0], from[1], from[2], from[3]);
    line(text);
}
}  // namespace argcheck
