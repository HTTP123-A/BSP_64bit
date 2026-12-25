// shares_test.cpp - Shares of own/weapons/bomb_sight.h: eight threads ask for the planes of many squadrons at once, as the pilots of a frame do.
#include "bomb_sight.h"
#include <atomic>
#include <cstdio>
#include <thread>
#include <vector>
static bomb_sight::Shares shares;
static std::atomic<int> wrong, told, ready;
constexpr unsigned kThreads = 8, kSquadrons = 200, kRounds = 40, kSteps = 21;  // steps of half a second: 10 s, the log line is due at 2, 4, 6, 8, 10
static void pilots(unsigned who) {
    ++ready; while (ready < static_cast<int>(kThreads)) std::this_thread::yield();
    for (unsigned r = 0; r < kRounds; ++r)
        for (unsigned i = 0; i < kSquadrons; ++i) {                              // a squadron belongs to one thread; the table is everybody's
            const unsigned squadron = 0x20000000u + (r * kSquadrons + i) * 8 * 0x100 + who * 0x100;
            for (unsigned s = 0; s < kSteps; ++s) {
                const auto now = shares.step(squadron, true, 1.0f + 0.5f * static_cast<float>(s));
                told += now.tell;
                // other threads may throw the table away (more than 500 squadrons): then a squadron starts again at 0, but never at a share nobody gave it
                const float steps = now.share * bomb_sight::kCloseUpSeconds * 2.0f;
                if (!(now.share >= 0.0f && now.share <= 1.0f) || steps - static_cast<float>(static_cast<int>(steps)) != 0.0f) ++wrong;
            }
        }
}
int main() {
    // one squadron, one thread: 8 s from the wide place to the close one, a line every 2 s
    int lines = 0; bomb_sight::Shares::Now now{};
    for (unsigned s = 0; s < kSteps; ++s) { now = shares.step(1, true, 1.0f + 0.5f * static_cast<float>(s)); lines += now.tell; }
    if (now.share != 1.0f || lines != 5) { std::printf("FAIL shares: one squadron ends at %.2f with %d lines\n", now.share, lines); return 1; }
    shares.clear();
    if (shares.step(1, true, 11.0f).share != 0.0f) { std::puts("FAIL shares: the mission's end does not forget"); return 1; }
    std::vector<std::thread> all; for (unsigned i = 0; i < kThreads; ++i) all.emplace_back(pilots, i);
    for (auto& t : all) t.join();
    if (wrong) std::printf("FAIL shares: %d answers nobody gave\n", wrong.load());
    else std::printf("shares: 8 threads, %u squadrons, %d lines\n", kThreads * kSquadrons * kRounds, told.load());
    return wrong ? 1 : 0;
}
