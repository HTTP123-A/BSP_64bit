// owners_test.cpp - Owners<T> (own/shared/handles.h) against the class it replaced (old_owners.h): the same random calls to both, the same answers.
//   owners_test [ROUNDS] [SEED]    the comparison
//   owners_test dead               asks for the shell of an ended owner: a build with BSP_CHECK_ADDRESSES must stop there with its message
#include "old_owners.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>

using game::Handle;
static std::vector<int> ended[2];                                            // the numbers of the owners that ended, in their order: [0] old, [1] new
struct Plain {
    int side, number;
    char more[40];
    Plain(int s, int n) : side(s), number(n) {}
    ~Plain() { ended[side].push_back(number); number = -1; }
};
struct WithShell {
    int side, number;
    std::uint32_t shellAddress = 0;
    WithShell(int s, int n) : side(s), number(n) {}
    ~WithShell() { ended[side].push_back(number); number = -1; }
};
static const char* step = "";
static int stepNumber = 0;
static void check(bool good, const char* what) {
    if (good) return;
    std::printf("FAIL step %d (%s): %s\n", stepNumber, step, what);
    std::fflush(stdout);
    std::_Exit(1);
}

template <class T> struct Pair {
    old_owners::Owners<T> before;
    game::Owners<T> now;
    std::mt19937 random;
    std::vector<std::uint32_t> addresses;
    std::vector<Handle> handles;                                             // of every life there was, the ended ones too
    std::vector<const T*> pointers;                                          // the same, of the new class
    int next = 0;
    std::size_t most = 0;

    std::uint32_t pick(std::uint32_t n) { return random() % n; }
    std::uint32_t address() { return addresses[pick(std::uint32_t(addresses.size()))]; }
    static int number(const T* owner) { return owner ? owner->number : -2; }
    void compareWhole() {
        std::vector<std::pair<std::uint32_t, int>> a, b;
        before.each([&](std::uint32_t at, T& owner) { a.emplace_back(at, owner.number); });
        now.each([&](std::uint32_t at, T& owner) { b.emplace_back(at, owner.number); check(now.of(at) == &owner, "each() and of() differ"); });
        check(a == b, "each() differs");
        check(before.size() == now.size() && now.size() == b.size(), "size() differs");
        for (const std::uint32_t at : addresses) check(number(before.of(at)) == number(now.of(at)), "of() differs in the whole comparison");
    }
    void remember(std::uint32_t at) {
        handles.push_back(now.handleOf(at));
        pointers.push_back(now.of(at));
        most = most < now.size() ? now.size() : most;
    }
    void one(std::uint32_t dropShare) {
        const std::uint32_t at = address(), what = pick(100);
        ++stepNumber;
        if (what < dropShare) { step = "drop"; before.drop(at); now.drop(at); }
        else if (what < 35) {
            step = "make"; ++next;
            check(before.make(at, 0, next)->number == now.make(at, 1, next)->number, "make() differs");
            remember(at);
        } else if (what < 60) {
            step = "of"; T* owner = now.of(at);
            check(number(before.of(at)) == number(owner), "of() differs");
            check(number(before.of(at + 4)) == number(now.of(at + 4)), "of() of a neighbour address differs");
        } else if (what < 70) {
            step = "adopt"; ++next;                                          // the owners here have no constructor without arguments: adopt's two halves
            const bool there = before.of(at) != nullptr;
            check(there == (now.of(at) != nullptr), "of() before make() differs");
            if (!there) { before.make(at, 0, next); now.make(at, 1, next); remember(at); }
        } else if (what < 80) {
            step = "handleOf"; const Handle a = before.handleOf(at), b = now.handleOf(at);
            check(a == b, "handleOf() differs");
            check(before.shellOf(a) == now.shellOf(b), "shellOf(handle) differs");
            check(!b || now.shellOf(b) == at, "shellOf(handleOf(address)) is another address");
        } else if (what < 92 && !handles.empty()) {
            step = "get"; const Handle h = handles[pick(std::uint32_t(handles.size()))];
            check(number(before.get(h)) == number(now.get(h)), "get() differs");
            check(before.shellOf(h) == now.shellOf(h), "shellOf(an old handle) differs");
        } else if (!pointers.empty()) {
            step = "isLive"; const T* p = pointers[pick(std::uint32_t(pointers.size()))];
            bool there = false;                                              // the memory of an ended owner may hold a new one
            std::uint32_t where = 0;
            now.each([&](std::uint32_t shell, T& owner) { if (&owner == p) { there = true; where = shell; } });
            check(now.isLive(p) == there, "isLive() differs");
            if (there) check(now.shellOf(p) == where, "shellOf(owner) differs");
            check(!now.isLive(nullptr) && !now.shellOf(static_cast<const T*>(nullptr)), "null lives");
            const T* a = before.of(at); const T* b = now.of(at);
            check(before.shellOf(a) == now.shellOf(b) && before.isLive(a) == now.isLive(b), "shellOf(of(address)) differs");
        }
        check(ended[0] == ended[1], "other owners ended");
        ended[0].clear(); ended[1].clear();
    }
    void run(int rounds, unsigned seed) {
        random.seed(seed);
        const std::uint32_t counts[] = {6, 40, 700, 3000};
        for (const std::uint32_t count : counts) {
            addresses.assign({0u, 0xFFFFFFFCu});
            const std::uint32_t base = 0x20000000u + (random() & 0xFFFFFu) * 16, stride = pick(2) ? 16 : 0x9E0;   // objects of one block, or anywhere
            while (addresses.size() < count) addresses.push_back(pick(3) ? base + stride * pick(4 * count) : random() & ~3u);
            for (const std::uint32_t share : {5u, 30u, 17u, 34u}) {         // fills, empties, about even, nearly empty
                for (int i = 0; i < rounds; ++i) one(share);
                step = "whole"; compareWhole();
            }
            step = "dropAll"; before.dropAll(); now.dropAll();
            check(ended[0] == ended[1], "dropAll() ends the owners in another order"); ended[0].clear(); ended[1].clear();
            compareWhole(); check(now.size() == 0, "dropAll() left an owner");
            handles.clear(); pointers.clear();
        }
    }
};

// adopt() itself: once made, the import runs once.
struct Adopted { int value = 0; };
static void adoptOnce() {
    step = "adopt"; game::Owners<Adopted> now; int imports = 0;
    for (int i = 0; i < 3; ++i) check(now.adopt(0x1000, [&](Adopted& a) { a.value = 7; ++imports; })->value == 7, "adopt() gives another owner");
    check(imports == 1 && now.size() == 1, "adopt() imports again");
    now.drop(0x1000);
    now.adopt(0x1000, [&](Adopted&) { ++imports; });
    check(imports == 2, "adopt() after drop() does not import");
}
// Shells for ever: always 300 live, each at an address of its own. The table must not grow with the number of the lives.
static void longLife() {
    step = "long life"; static Adopted things[300]; static std::uint32_t at[300]; game::OwnerIndex<Adopted> index; std::mt19937 random(5);
    for (int i = 0; i < 2000000; ++i) {
        const int k = random() % 300;
        if (at[k]) index.clear(at[k]);
        do at[k] = (random() & ~3u) | 0x1000; while (index.find(at[k]));
        index.set(at[k], &things[k]);
        if (i % 1000 == 0) for (int j = 0; j < 300; ++j) check(!at[j] || index.find(at[j]) == &things[j], "an owner is not found");
    }
    std::printf("long life: 2000000 lives, 300 at once: %u places\n", unsigned(index.places()));
    check(index.places() <= 2048, "the table grows without end");
}

int main(int count, char** words) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (count > 1 && !std::strcmp(words[1], "dead")) {
        game::Owners<WithShell> owners; const WithShell* gone = owners.make(0x1000, 1, 1); owners.drop(0x1000);
        std::printf("shell %X\n", owners.shellOf(gone));                    // never printed in a checked build
        return 0;
    }
    const int rounds = count > 1 ? std::atoi(words[1]) : 20000; const unsigned seed = count > 2 ? unsigned(std::atoi(words[2])) : 1;
    Pair<Plain> plain; plain.run(rounds, seed);
    Pair<WithShell> withShell; withShell.run(rounds, seed + 1);
    adoptOnce(); longLife();
    std::printf("PASS owners: %d calls, at most %u and %u owners at once\n", stepNumber, unsigned(plain.most), unsigned(withShell.most));
    std::fflush(stdout); std::_Exit(0);
}
