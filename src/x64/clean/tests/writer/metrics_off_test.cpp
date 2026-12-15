// metrics_off_test.cpp - the four reports with a statistics object whose library did not start: the exe returns at once then, too.
// Shows that ours takes the same arguments from the stack and leaves the object alone. Not shown: what the exe sends when the library runs.
#include "harness.h"

namespace test {
namespace {
constexpr u32 kSystems = 0xF8ABE8;                                        // who is signed in: nobody
void check(const char* name, u32 function, std::initializer_list<Word> arguments) {
    compare(name, function, 50, [=](Run& run, Random& random) {
        constexpr s32 kBytes = 0x23C, kLibraryRuns = 0x238;
        u8* const object = fresh<u8>(kBytes);
        for (s32 i = 0; i < kBytes; ++i) object[i] = static_cast<u8>(random.next());
        object[kLibraryRuns] = 0;
        global<u32>(kSystems) = addressOf(fresh<u8>(0x4000));
        run(function, object, arguments);
        u32 sum = 0;
        for (s32 i = 0; i < kBytes; ++i) sum = sum * 31 + object[i];
        return say("object %08X", sum);
    });
}
Group group("metrics_off", [] {
    check("sendHardware", 0x753570, {0});
    check("reportMissionStart", 0x753810, {9, 0});
    check("reportMissionEnd", 0x7556A0, {});
    check("uploadTick", 0x757CE0, {0});
});
}  // namespace
}  // namespace test
