// test_handles.cpp - shared/handles.h alone: owners found by address and by handle, a handle of an ended life finds nothing,
// slots are used again with a new generation, adopt reads the object once, owner memory lies above 4 GB, many threads at once.
// cl /nologo /EHsc /std:c++20 /O1 test_handles.cpp   (or g++ -std=c++20 -O1 -pthread)
#include "../../clean/own/shared/handles.h"
#include <cstdio>
#include <thread>

namespace {
int failures = 0;
void expect(bool ok, const char* what) {
    if (!ok) { ++failures; std::printf("FAIL %s\n", what); }
}
struct State {
    int value = 0;
    static inline int alive = 0;
    State() { ++alive; }
    explicit State(int v) : value(v) { ++alive; }
    ~State() { --alive; }
};
}  // namespace

int main() {
    game::Owners<State> owners;
    State* a = owners.make(0x1000, 7);
    expect(a && a->value == 7, "make gives the owner");
    expect(owners.of(0x1000) == a, "of finds it by address");
    expect(owners.of(0x2000) == nullptr, "another address has none");
    expect(reinterpret_cast<std::uintptr_t>(a) >> 32 != 0, "owner memory lies above 4 GB");
    const game::Handle h = owners.handleOf(0x1000);
    expect(static_cast<bool>(h) && owners.get(h) == a, "the handle finds the owner");

    owners.drop(0x1000);
    expect(State::alive == 0, "drop ends the owner");
    expect(owners.get(h) == nullptr, "an old handle finds nothing");
    expect(owners.of(0x1000) == nullptr, "the address has none after drop");

    State* b = owners.make(0x3000, 9);
    const game::Handle h2 = owners.handleOf(0x3000);
    expect(h2.slot == h.slot && h2.generation != h.generation, "the slot is used again with a new generation");
    expect(owners.get(h) == nullptr && owners.get(h2) == b, "old and new handle of one slot");

    State* again = owners.make(0x3000, 11);                                   // an object at the same place again: the old owner ends
    expect(again->value == 11 && State::alive == 1 && owners.get(h2) == nullptr, "make on a used address ends the old owner");

    int reads = 0;
    State* adopted = owners.adopt(0x4000, [&](State& s) { s.value = 42; ++reads; });
    State* same = owners.adopt(0x4000, [&](State& s) { s.value = -1; ++reads; });
    expect(adopted == same && adopted->value == 42 && reads == 1, "adopt reads the object once");

    std::thread workers[8];
    for (int t = 0; t < 8; ++t)
        workers[t] = std::thread([&owners, t] {
            for (std::uint32_t i = 0; i < 2000; ++i) {
                const std::uint32_t at = 0x100000u + (static_cast<std::uint32_t>(t) << 16) + i * 16;
                owners.make(at, static_cast<int>(i));
                if (!owners.of(at) || owners.of(at)->value != static_cast<int>(i)) { ++failures; return; }
                owners.drop(at);
            }
        });
    for (auto& w : workers) w.join();
    expect(owners.size() == 2 && State::alive == 2, "threads leave only the two owners made before");
    bsp_owners_reset();                                                       // what the judge does between two cases
    expect(State::alive == 0 && owners.size() == 0, "all owners ended");
    std::printf("%s (%d failures)\n", failures ? "FAIL" : "PASS", failures);
    return failures ? 1 : 0;
}
