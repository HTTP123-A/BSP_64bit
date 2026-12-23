// posix_k32_test.cpp - unit test of linux/posix_k32.h (plan step P1): the kernel32 calls the Linux host serves with Linux itself.
//   ./posix_k32_test            last line: POSIX_K32 PASS | POSIX_K32 FAIL: <reasons>
//   POSIX_K32_PLANT=cs_noop ./posix_k32_test --expect-fail     (the lock does nothing, as the oracle's stand-in did: must be CAUGHT)
// Cases (the Windows player's tests/imports/c_lock.cpp style: 6 threads, recursion, TryEnter, a plain counter that must come out exact):
//   lock     6 threads x 60000 rounds, each round enters twice (recursion), sometimes through TryEnter; inside, a plain counter and an overlap meter
//   atomics  6 threads x 200000 InterlockedIncrement / Decrement / ExchangeAdd on one word; CompareExchange and Exchange return values
//   ids      thread ids nonzero, different per thread, the same within one thread; process id = getpid()
//   clock    FILETIME within 2 s of time(), in 100 ns units since 1601, never going back over 1000 calls
//   stuck    a lock left held by a thread that does not exist here: the waiter reports it after about 1 s, and enters once it is freed
#include "../posix_k32.h"
#include <chrono>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

namespace {
std::string bad;
void fail(const std::string& why) { bad += (bad.empty() ? "" : "; ") + why; std::printf("  FAIL %s\n", why.c_str()); }

void lockCase() {
    alignas(8) static posixk32::Cs cs; posixk32::csInit(&cs, 4000);
    static long counter = 0; static std::atomic<int> inside{0}, overlap{0}, tried{0};
    constexpr int kThreads = 6, kRounds = 60000;
    std::vector<std::thread> t;
    for (int i = 0; i < kThreads; ++i)
        t.emplace_back([i] {
            unsigned r = static_cast<unsigned>(i + 1) * 7919u;
            const int32_t me = static_cast<int32_t>(posixk32::threadId());
            for (int k = 0; k < kRounds; ++k) {
                r = r * 1103515245u + 12345u;
                if ((r >> 16) % 8 == 0 && posixk32::csTry(&cs, me)) ++tried; else posixk32::csEnter(&cs);
                posixk32::csEnter(&cs);                                     // recursion
                if (inside.fetch_add(1) != 0) ++overlap;
                const long v = counter; if ((r >> 20) % 64 == 0) std::this_thread::yield(); counter = v + 1;   // a plain read-modify-write
                inside.fetch_sub(1);
                posixk32::csLeave(&cs); posixk32::csLeave(&cs);
            }
        });
    for (auto& x : t) x.join();
    std::printf("lock: counter %ld of %d, overlap %d, TryEnter took %d, end owner %d rec %d waiters %d\n", counter, kThreads * kRounds, overlap.load(), tried.load(), cs.owner, cs.rec, cs.waiters);
    if (counter != kThreads * kRounds) fail("lock: counter " + std::to_string(counter) + " of " + std::to_string(kThreads * kRounds));
    if (overlap) fail("lock: " + std::to_string(overlap.load()) + " rounds with two threads inside");
    if (cs.owner || cs.rec || cs.waiters) fail("lock: not free at the end");
}
void atomicsCase() {
    alignas(4) static int32_t w = 0;
    constexpr int kThreads = 6, kRounds = 200000;
    std::vector<std::thread> t;
    for (int i = 0; i < kThreads; ++i) t.emplace_back([] { for (int k = 0; k < kRounds; ++k) { posixk32::increment(&w); posixk32::exchangeAdd(&w, 3); posixk32::decrement(&w); } });
    for (auto& x : t) x.join();
    const int32_t want = kThreads * kRounds * 3;
    int32_t v = 5; const int32_t a = posixk32::compareExchange(&v, 9, 5), b = posixk32::compareExchange(&v, 1, 5), c = posixk32::exchange(&v, 7);
    std::printf("atomics: word %d of %d; CompareExchange 5->9 gave %d, 5->1 gave %d, Exchange gave %d, now %d\n", w, want, a, b, c, v);
    if (w != want) fail("atomics: word " + std::to_string(w) + " of " + std::to_string(want));
    if (a != 5 || b != 9 || c != 9 || v != 7) fail("atomics: compare/exchange answers wrong");
}
void idsCase() {
    const uint32_t main1 = posixk32::threadId(), main2 = posixk32::threadId();
    uint32_t other = 0; std::thread([&] { other = posixk32::threadId(); }).join();
    std::printf("ids: main %u (again %u), other thread %u, process %u (getpid %d)\n", main1, main2, other, posixk32::processId(), getpid());
    if (!main1 || main1 != main2 || !other || other == main1) fail("ids: thread ids wrong");
    if (posixk32::processId() != static_cast<uint32_t>(getpid())) fail("ids: process id wrong");
}
void clockCase() {
    const uint64_t f = posixk32::fileTimeNow(); const time_t now = time(nullptr);
    const long long fromUnix = static_cast<long long>(f / 10000000ull) - 11644473600ll;
    uint64_t last = f; int back = 0; for (int i = 0; i < 1000; ++i) { const uint64_t g = posixk32::fileTimeNow(); if (g < last) ++back; last = g; }
    std::printf("clock: FILETIME %llu = unix %lld, time() %lld, went back %d times in 1000\n", static_cast<unsigned long long>(f), fromUnix, static_cast<long long>(now), back);
    if (fromUnix < now - 2 || fromUnix > now + 2) fail("clock: FILETIME not the time of day");
    if (back) fail("clock: went back");
}
int stuckSeen = 0;
void stuckCase() {
    alignas(8) static posixk32::Cs cs; posixk32::csInit(&cs, 0);
    cs.owner = 99999; cs.rec = 1;                                            // as a lock of a snapshot taken while another thread held it
    posixk32::onStuck() = [](const posixk32::Cs*, int32_t owner) { if (owner == 99999) ++stuckSeen; };
    const auto t0 = std::chrono::steady_clock::now(); bool entered = false;
    std::thread w([&] { posixk32::csEnter(&cs); entered = true; posixk32::csLeave(&cs); });
    while (!stuckSeen && std::chrono::steady_clock::now() - t0 < std::chrono::seconds(5)) std::this_thread::sleep_for(std::chrono::milliseconds(20));
    const double told = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    cs.rec = 0; std::atomic_ref<int32_t>(cs.owner).store(0); syscall(SYS_futex, &cs.owner, FUTEX_WAKE_PRIVATE, 1, nullptr, nullptr, 0);
    w.join();
    std::printf("stuck: told %d time(s) after %.1f s, entered after the owner let go: %s\n", stuckSeen, told, entered ? "yes" : "no");
    if (stuckSeen != 1) fail("stuck: a lock held by a missing thread was not reported once");
    if (!entered) fail("stuck: the waiter never entered");
}
}  // namespace

int main(int argc, char** argv) {
    const bool expectFail = argc > 1 && std::string(argv[1]) == "--expect-fail";
    if (posixk32::plantNoop()) std::printf("plant: POSIX_K32_PLANT=cs_noop (the lock does nothing)\n");
    lockCase(); atomicsCase(); idsCase(); clockCase(); stuckCase();
    std::printf("POSIX_K32 %s\n", bad.empty() ? "PASS" : ("FAIL: " + bad).c_str());
    if (expectFail) { std::printf("POSIX_K32 PLANT %s\n", bad.empty() ? "MISSED" : "CAUGHT"); return bad.empty() ? 1 : 0; }
    return bad.empty() ? 0 : 1;
}
