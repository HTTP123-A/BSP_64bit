// owners_race.cpp - of() without a lock while another thread makes and drops owners (own/shared/handles.h). Built with ThreadSanitizer and without it.
//   owners_race [SECONDS]
// 1. Owners: permanent owners must always be found, whatever is made and dropped beside them, while the table grows.
// 2. OwnerIndex: a few addresses that share their places change all the time: an answer is null or an owner of the address asked for.
#include "own/shared/handles.h"
#include <chrono>
#include <cstdio>
#include <thread>
#include <vector>

using u32 = std::uint32_t;
static std::atomic<bool> stop{false};
static std::atomic<u32> wrong{0};
static void fail(const char* what, u32 address) { if (!wrong.fetch_add(1)) std::printf("FAIL %s (%08X)\n", what, address); }

struct Body {
    u32 address, twice;
    explicit Body(u32 a) : address(a), twice(a * 2) {}
};
constexpr u32 kPermanent = 60000, kPassing = 512;
static u32 permanentAt(u32 k) { return 0x20000000u + k * 0x140; }
static u32 passingAt(u32 k) { return 0x50000000u + k * 0x90; }

static void bodies(int readers, double seconds) {
    static game::Owners<Body> owners;
    static std::atomic<u32> told{0}, hinted{0};                              // told: with order, must be found; hinted: without, may be null, but if found it is whole
    std::vector<std::thread> threads; std::atomic<std::uint64_t> asked{0};
    for (int r = 0; r < readers; ++r) threads.emplace_back([&, r] {
        std::uint64_t n = 0; u32 random = 12345 + r;
        while (!stop.load(std::memory_order_relaxed)) {
            random = random * 1664525 + 1013904223;
            const bool sure = r & 1; const u32 count = sure ? told.load(std::memory_order_acquire) : hinted.load(std::memory_order_relaxed); ++n;
            if (!count) continue;
            const u32 k = random & 0x10000 ? count - 1 : (random >> 8) % count, at = permanentAt(k);
            const Body* body = owners.of(at);
            if (body ? body->address != at || body->twice != at * 2 : sure) fail(body ? "another owner" : "a living owner is not found", at);
            owners.of(passingAt(random >> 20 & (kPassing - 1)));             // whatever it says: nobody may use that owner
        }
        asked += n;
    });
    const auto end = std::chrono::steady_clock::now() + std::chrono::duration<double>(seconds);
    u32 made = 0, random = 99; std::uint64_t changes = 0;
    while (std::chrono::steady_clock::now() < end && !wrong) {
        for (int i = 0; i < 64; ++i, ++changes) {
            random = random * 1664525 + 1013904223;
            const u32 at = passingAt(random >> 20 & (kPassing - 1));
            if (random & 0x8000) owners.make(at, at); else owners.drop(at);
        }
        for (int i = 0; i < 8 && made < kPermanent; ++i) {
            owners.make(permanentAt(made), permanentAt(made)); ++made;
            hinted.store(made, std::memory_order_relaxed);
            if (made % 4 == 0) told.store(made, std::memory_order_release);
        }
    }
    stop = true; for (auto& t : threads) t.join(); stop = false;
    std::printf("owners: %u permanent, %llu changes, %llu questions\n", made, (unsigned long long)changes, (unsigned long long)asked.load());
}

struct Named { u32 address = 0; };
static void places(int readers, double seconds) {
    static game::OwnerIndex<Named> index; static Named things[24];
    int n = 0;                                                               // addresses that all start at one place of the first table
    for (u32 a = 0x1000; n < 24; a += 4) if (((a * 0x9E3779B9u) >> 28) == 5) things[n++].address = a;
    std::vector<std::thread> threads; std::atomic<std::uint64_t> asked{0}, found{0};
    for (int r = 0; r < readers; ++r) threads.emplace_back([&, r] {
        std::uint64_t q = 0, f = 0; u32 i = r;
        while (!stop.load(std::memory_order_relaxed)) {
            const u32 at = things[++i % 24].address; const Named* got = index.find(at); ++q;
            if (got) { ++f; if (got->address != at) fail("the owner of another address", at); }
        }
        asked += q; found += f;
    });
    const auto end = std::chrono::steady_clock::now() + std::chrono::duration<double>(seconds);
    bool there[24]{}; int living = 0; u32 random = 7; std::uint64_t changes = 0;
    while (std::chrono::steady_clock::now() < end && !wrong) for (int i = 0; i < 64; ++i) {
        random = random * 1664525 + 1013904223; const int k = (random >> 16) % 24;
        if (there[k]) { index.clear(things[k].address); there[k] = false; --living; ++changes; }
        else if (living < 3) { index.set(things[k].address, &things[k]); there[k] = true; ++living; ++changes; }
    }
    stop = true; for (auto& t : threads) t.join(); stop = false;
    std::printf("places: %llu changes, %llu questions, %llu found, table of %u\n", (unsigned long long)changes, (unsigned long long)asked.load(), (unsigned long long)found.load(), unsigned(index.places()));
}

int main(int count, char** words) {
    const double seconds = count > 1 ? std::atof(words[1]) : 4;
    bodies(8, seconds); if (!wrong) places(8, seconds);
    std::printf(wrong ? "FAILED\n" : "PASS race\n"); std::fflush(stdout);
    return wrong ? 1 : 0;
}
