#pragma once
#include "os_sync.h"
#include "../../perf_threads.h"
#include "../../../runtime/frame_scope.h"
#include <atomic>
#include <intrin.h>
#include <algorithm>

namespace frame {
struct Queue {
    // A stale claim must fail even if the next list has the same size.
    alignas(64) std::atomic<uint64_t> open{};
    alignas(64) std::atomic<unsigned> epoch{};
    std::atomic<int> asleep{};
    std::atomic<bool> ending{};
    alignas(64) std::atomic<int> left{};
    std::atomic<bool> waiting{};
    std::atomic<int> toWake{};                                               // chained waking: sleepers the helpers still wake for this round
    bool chain = false;                                                      // tests: chained waking without [perf] threads

    static int64_t now() {
        os::LARGE_INTEGER t;
        os::QueryPerformanceCounter(&t);
        return t.QuadPart;
    }
    static int64_t budget() {
        static const auto ticks = [] {
            os::LARGE_INTEGER rate;
            os::QueryPerformanceFrequency(&rate);
            return rate.QuadPart / 100000;
        }();
        return ticks;
    }
    template<class Job> void take(unsigned number, Job& job) {
        auto word = open.load();
        while (unsigned(word >> 32) == number && unsigned(word)) {
            if (!open.compare_exchange_weak(word, word - 1)) continue;
            job(int(unsigned(word)) - 1);
            if (left.fetch_sub(1) == 1 && waiting.load()) os::WakeByAddressSingle(&left);
            word = open.load();
        }
    }
    template<class Job> void run(int count, int workers, Job job) {
        if (workers <= 0 || count <= 1) {
            while (count > 0) job(--count);
            return;
        }
        left.store(count);
        const unsigned number = epoch.load() + 1;
        open.store((uint64_t(number) << 32) | unsigned(count));
        epoch.store(number);
        const int wanted = std::min(count - 1, workers);
        const int sleepers = asleep.load();
        if (chain || perf::chained()) {                                     // one wake here (a few us of the caller each); the woken helper wakes the next
            toWake.store(wanted - 1);
            if (sleepers && wanted > 0) os::WakeByAddressSingle(&epoch);
        } else if (sleepers && sleepers <= wanted) os::WakeByAddressAll(&epoch);
        else if (sleepers) for (int i = 0; i < wanted; ++i) os::WakeByAddressSingle(&epoch);
        take(number, job);
        if (!left.load()) return;
        const x32::whose::Scope in(x32::whose::Jobs);
        const auto until = now() + budget();
        while (left.load() && now() < until) _mm_pause();
        waiting.store(true);
        for (int n; (n = left.load()) != 0;) os::WaitOnAddress(&left, &n, sizeof n, 0x7fffffff);
        waiting.store(false);
    }
    template<class Job> void work(Job job) {
        unsigned seen = 0;
        for (;;) {
            const auto until = now() + budget();
            while (epoch.load() == seen && !ending.load()) {
                if (now() < until) { _mm_pause(); continue; }
                asleep.fetch_add(1);
                if (!ending.load() && epoch.load() == seen)
                    os::WaitOnAddress(&epoch, &seen, sizeof seen, 0x7fffffff);
                asleep.fetch_sub(1);
            }
            if (ending.load()) return;
            seen = epoch.load();
            // chained waking: pass it on while this round still has jobs nobody took. Only speed depends on it: the caller takes whatever is left
            if ((chain || perf::chained()) && toWake.load(std::memory_order_relaxed) > 0 && asleep.load() && unsigned(open.load() >> 32) == seen &&
                unsigned(open.load()) > 1 && toWake.fetch_sub(1) > 0)
                os::WakeByAddressSingle(&epoch);
            take(seen, job);
        }
    }
    void stop() {
        ending.store(true);
        epoch.fetch_add(1);
        os::WakeByAddressAll(&epoch);
    }
};
}
