// owners_bench.cpp - what one of() costs, the old class and the new one: 1 thread and 8 threads on the same owners.
#include "old_owners.h"
#include <chrono>
#include <cstdio>
#include <thread>
#include <vector>

struct Body { std::uint32_t value; char more[60]; };
constexpr int kOwners = 1500, kAsked = 4096;
static std::uint32_t order[kAsked];
template <class O> double cost(O& owners, int threads, int rounds) {
    std::atomic<int> ready{0}; std::atomic<bool> go{false}; std::atomic<std::uint64_t> sum{0}; std::vector<std::thread> all;
    for (int t = 0; t < threads; ++t) all.emplace_back([&, t] {
        std::uint64_t mine = 0; ++ready; while (!go) std::this_thread::yield();
        for (int r = 0; r < rounds; ++r) for (int i = 0; i < kAsked; ++i) mine += owners.of(order[(i + t * 511) % kAsked])->value;
        sum += mine;
    });
    while (ready < threads) std::this_thread::yield();
    const auto start = std::chrono::steady_clock::now(); go = true; for (auto& t : all) t.join();
    const double ns = std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count();
    return sum ? ns / (double(rounds) * kAsked) : 0;                          // for one call of one thread
}
int main() {
    static old_owners::Owners<Body> before; static game::Owners<Body> now; std::uint32_t random = 1;
    for (int i = 0; i < kOwners; ++i) { before.make(0x20000000 + i * 0x9E0)->value = 1; now.make(0x20000000 + i * 0x9E0)->value = 1; }
    for (auto& at : order) { random = random * 1664525 + 1013904223; at = 0x20000000 + (random >> 8) % kOwners * 0x9E0; }
    for (const int threads : {1, 8}) std::printf("of(), %d thread%s: old %.1f ns, new %.1f ns\n", threads, threads > 1 ? "s" : "", cost(before, threads, threads > 1 ? 200 : 2000), cost(now, threads, 4000));
    double a = 0, b = 0;
    for (int turn = 0; turn < 2; ++turn) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < 2000000; ++i) { const std::uint32_t at = 0x40000000 + i % 700 * 0x140; if (turn) { now.make(at); now.drop(at); } else { before.make(at); before.drop(at); } }
        (turn ? b : a) = std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / 2000000;
    }
    std::printf("make() + drop(): old %.0f ns, new %.0f ns\n", a, b);
}
