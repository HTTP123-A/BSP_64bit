// local_queue.h - the one queue of the local session: every message the game sends to itself waits here until its tick, then goes to
// whoever handles it (N1 step 5, LOCAL_SESSION.md). No game headers here, so the offline test (tests/local_queue) runs this exact code.
//
// The queue is the session's ordered list (Session +24C items, +250 count, +254 room, +258 the insertion place). Sending a message to
// oneself (76E520) puts a copy at the insertion place when one is set, else at the end; draining sets the insertion place just behind
// the message being handled, so a message sent while another is handled is handled right after it, before older ones.
// One drain for both session kinds: alone (76C600, every message goes to the entity dispatcher 780670) and host (777850, the session's
// own kinds first). The drain counts places, never keeps a pointer into the list: a send while handling may grow the list to a new
// block (the exe kept a pointer into the freed one).
// Sends come from the job threads of the fixed step at the same time (the exe's append counted with InterlockedIncrement): every look at
// or change of the list is made under q.lock(), never while a handler runs (a handler sends into the same list).
#pragma once
#include <cstdint>

namespace net::local_queue {
// what the handler did with a message
enum Outcome : int32_t {
    kNotYet = 0,   // its tick has not come: it stays (or is dropped before the mission runs, see keepsWaiting)
    kTaken = 1,    // somebody else keeps it now: it leaves the queue, nobody frees it here
    kDone = 2,     // handled: it leaves the queue and is freed once
};

// drain: Q has lock() (a guard: the list is ours while it lives), size(), at(i), removeAt(i), setInsertAt(i), clearInsertAt(), live(),
// keepsWaiting(m), dropped(m), discard(m); deliver(m) -> Outcome.
template <class Q, class Deliver> void drain(Q& q, Deliver&& deliver) {
    for (uint32_t i = 0;;) {
        decltype(q.at(0)) message{};
        {
            const auto guard = q.lock();
            if (i >= q.size()) break;
            message = q.at(i);
            q.setInsertAt(i + 1);                                          // a send while handling lands right behind this one
        }
        int32_t outcome = kDone;
        if (q.live() && message) {
            outcome = deliver(message);
            if (outcome == kNotYet) {
                if (q.keepsWaiting(message)) { ++i; continue; }
                q.dropped(message);                                        // a late message before the mission runs: said in the log, freed
                outcome = kDone;
            }
        }
        {
            const auto guard = q.lock();
            if (i >= q.size() || q.at(i) != message) continue;             // the handler took it out itself (purge of an entity's messages)
            q.removeAt(i);
        }
        if (outcome == kDone && message) q.discard(message);
    }
    const auto guard = q.lock();
    q.clearInsertAt();
}

// Q also: room(), grow() (room * 2 + 2, the old block freed), hasInsertAt(), insertAt(), placeAt(i, m) (moves i.. up by one, size + 1).
// While a drain runs the message goes right behind the one being handled (and the place moves behind it), else to the end. A full list
// grows in both cases (the exe grew it only in the first and wrote past the end of the block in the second).
template <class Q, class M> void insert(Q& q, M message) {
    const auto guard = q.lock();                                           // two job threads sending at once take turns
    const bool nested = q.hasInsertAt();
    const uint32_t at = nested ? q.insertAt() : q.size();                  // a place, counted before the list may move
    if (q.size() == q.room()) q.grow();
    q.placeAt(at, message);
    if (nested) q.setInsertAt(at + 1);
}
}  // namespace net::local_queue
