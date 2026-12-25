// contact_jobs.h - [perf] contacts=1: the shape tests of the contact pairs of one physics step (collide.cpp) on the jobs helpers.
// Two phases, so that the result is the same bytes as the plain loop for any split:
//   find (helpers): pair i runs its shape tests and writes only found[i]: the touching shape combos (their numbers in the order of walk)
//                   and their Touches; more than kKept: overflow, and the keeping phase runs the plain loop of that pair again.
//   keepAll (the caller): in the order of the pairs and combos, what the plain loop does with a touch (manifold, points, listeners).
// The tests read only shapes and poses, which nothing writes during the step's contacts; the keeping writes only manifolds and lists.
// Header only, no game types: the offline test (tests/contact_jobs_test.cpp) runs this code with made-up shapes.
//   walk(i, visit)      calls visit(shape A, shape B, body A, body B) for every combo of pair i in the plain loop's order; stops when visit says false
//   test(a, b, A, B, t) the pure test: true = they touch, t = where
//   keep(a, b, A, B, t) what the plain loop keeps of a touch
//   again(i)            the plain loop of pair i
// The helpers come in through perf::runOnHelpers (jobs::run, which gives them the caller's MXCSR); null (no helpers, the logic host) or the gate off:
// runNow says null and the caller runs its plain loop.
#pragma once
#include "../../perf_threads.h"
#include <cstdint>
#include <vector>

namespace contact_jobs {
constexpr int kKept = 4;                                                  // touching shape combos one pair keeps
constexpr int kFewestPairs = 32;                                          // fewer pairs: the plain loop (a round on the helpers costs a few us)
constexpr int kPairsPerRun = 8;                                           // pairs one helper takes at a time
constexpr int kMostCombo = 0xFFFF;
using RunFn = void (*)(int count, int grain, void (*work)(void*, int from, int to), void* what);

template <class Touches> struct Found {
    int count;                                                            // combos kept
    bool overflow;                                                        // keepAll runs the plain loop of this pair
    uint16_t combo[kKept];
    Touches touches[kKept];
};

// the run the caller may use now: null = the plain loop
inline RunFn runNow(int pairs) {
    if (pairs < kFewestPairs || perf::contacts.load(std::memory_order_relaxed) <= 0) return nullptr;
    return perf::runOnHelpers.load(std::memory_order_relaxed);
}

// the tests of pair i into f (also the body of every helper run)
template <class Touches, class Walk, class Test> void findOne(Found<Touches>& f, int i, Walk& walk, Test& test) {
    // MT_JOB_BEGIN contact_jobs_find
    f.count = 0;
    f.overflow = false;
    int combo = 0;
    walk(i, [&](auto&&... parts) {
        Touches t;
        if (test(parts..., t)) {
            if (f.count == kKept || combo > kMostCombo) { f.overflow = true; return false; }
            f.combo[f.count] = static_cast<uint16_t>(combo);
            f.touches[f.count] = t;
            ++f.count;
        }
        ++combo;
        return true;
    });
    // MT_JOB_END contact_jobs_find
}
// findOne for every pair below pairs, on the helpers and the caller; found grows to pairs. false = nothing done (run null)
template <class Touches, class Walk, class Test> bool find(std::vector<Found<Touches>>& found, int pairs, Walk& walk, Test& test, RunFn run) {
    if (!run || pairs <= 0) return false;
    if (found.size() < static_cast<size_t>(pairs)) found.resize(static_cast<size_t>(pairs));
    struct Job { Found<Touches>* found; Walk* walk; Test* test; } job{found.data(), &walk, &test};
    run(pairs, kPairsPerRun, [](void* what, int from, int to) {
        // MT_JOB_BEGIN contact_jobs_run
        const Job& j = *static_cast<const Job*>(what);
        for (int i = from; i < to; ++i) findOne(j.found[i], i, *j.walk, *j.test);
        // MT_JOB_END contact_jobs_run
    }, &job);
    return true;
}
// the caller, after find: what the plain loop keeps, in its order. Returns the pairs that ran again (overflow)
template <class Touches, class Walk, class Keep, class Again>
int keepAll(const std::vector<Found<Touches>>& found, int pairs, Walk& walk, Keep& keep, Again& again) {
    int overflow = 0;
    for (int i = 0; i < pairs; ++i) {
        const Found<Touches>& f = found[static_cast<size_t>(i)];
        if (f.overflow) { ++overflow; again(i); continue; }
        if (f.count == 0) continue;
        int combo = 0, next = 0;
        walk(i, [&](auto&&... parts) {
            if (f.combo[next] == combo) keep(parts..., f.touches[next++]);
            ++combo;
            return next < f.count;
        });
    }
    return overflow;
}
}  // namespace contact_jobs
