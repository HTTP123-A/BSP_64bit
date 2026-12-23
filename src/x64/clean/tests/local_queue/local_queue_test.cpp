// local_queue_test.cpp - offline test of own/net/local_queue.h, the queue of the local session. A model queue sends as 76E520 does
// (at the insertion place when one is set, else at the end; a full list moves to a new block) and frees as the game does.
#include "local_queue.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

namespace {
int g_failed = 0;
void expect(bool ok, const char* what) { if (!ok) { std::printf("FAIL %s\n", what); ++g_failed; } }

struct Message { int id; int tick; int outcome; std::vector<int> sends; bool purgeSelf = false; };

struct Model {
    std::unique_ptr<Message*[]> items{new Message*[2]};
    uint32_t count = 0, roomN = 2; int64_t place = -1;                   // -1 = no insertion place (+258 = 0)
    bool game = true, running = true;                                    // a game; its state >= 10
    std::vector<int> handled, freed, logged, blocks;                     // blocks: how often the list moved
    std::map<int, Message*> all;
    // the lock: every look at or change of the list is made under it (job threads send at the same time), never across a handler
    bool held = false;
    mutable uint32_t unguarded = 0, relocked = 0, handledLocked = 0, freedLocked = 0;
    void need() const { if (!held) ++unguarded; }
    struct Guard { Model* m; ~Guard() { m->held = false; } };
    Guard lock() { if (held) ++relocked; held = true; return Guard{this}; }
    Message* item(uint32_t i) const { return items[i]; }
    // Q
    uint32_t size() const { need(); return count; }
    Message* at(uint32_t i) const { need(); return items[i]; }
    void removeAt(uint32_t i) { need(); for (uint32_t k = i; k + 1 < count; ++k) items[k] = items[k + 1]; --count; }
    void setInsertAt(uint32_t i) { need(); place = i; }
    void clearInsertAt() { need(); place = -1; }
    bool live() const { return game; }
    bool keepsWaiting(Message* m) const { return running || m->tick <= 0; }
    void dropped(Message* m) { logged.push_back(m->id); }
    void discard(Message* m) { if (held) ++freedLocked; freed.push_back(m->id); }
    // insert (76E520)
    uint32_t overflows = 0;
    uint32_t room() const { need(); return roomN; }
    void grow() {                                                        // a new block, the old one is gone
        need();
        std::unique_ptr<Message*[]> grown(new Message*[roomN * 2 + 2]);
        for (uint32_t k = 0; k < count; ++k) grown[k] = items[k];
        for (uint32_t k = 0; k < count; ++k) items[k] = nullptr;
        items = std::move(grown); roomN = roomN * 2 + 2; blocks.push_back(1);
    }
    bool hasInsertAt() const { need(); return place >= 0; }
    uint32_t insertAt() const { need(); return uint32_t(place); }
    void placeAt(uint32_t at, Message* m) {
        need();
        if (count >= roomN || at > count) { ++overflows; return; }        // the exe wrote past its block here
        for (uint32_t k = count; k > at; --k) items[k] = items[k - 1];
        items[at] = m; ++count;
    }
    void send(Message* m) { net::local_queue::insert(*this, m); }
    void purge(int id) {
        Message* gone = nullptr;
        { const Guard g = lock(); for (uint32_t k = 0; k < count; ++k) if (items[k] && items[k]->id == id) { gone = items[k]; removeAt(k); break; } }
        if (gone) discard(gone);
    }
    Message* make(int id, int tick, int outcome, std::vector<int> sends = {}) { auto* m = new Message{id, tick, outcome, sends}; all[id] = m; return m; }
    void drain() {
        net::local_queue::drain(*this, [&](Message* m) {
            if (held) ++handledLocked;
            handled.push_back(m->id);
            for (int s : m->sends) send(all.at(s));
            if (m->purgeSelf) purge(m->id);
            return m->outcome;
        });
    }
};

// order: a message sent while handling is handled right after the one that sent it, before older ones; nested sends keep their order
void order() {
    Model q;
    q.make(10, 0, 2); q.make(11, 0, 2); q.make(12, 0, 2); q.make(1, 0, 2, {10, 11}); q.make(2, 0, 2, {12}); q.make(3, 0, 2);
    q.send(q.all[1]); q.send(q.all[2]); q.send(q.all[3]);
    q.drain();
    expect(q.handled == std::vector<int>({1, 10, 11, 2, 12, 3}), "nested sends follow their sender in order");
    expect(q.count == 0 && q.place == -1, "queue empty and no insertion place left after the drain");
    expect(!q.blocks.empty(), "the list moved to a new block while handling (the case the exe read freed memory in)");
    expect(q.freed.size() == 6, "every handled message freed once");
    q.make(20, 0, 2); q.send(q.all[20]); expect(q.item(q.count - 1)->id == 20, "a send after the drain goes to the end");
}

// outcomes: not yet stays (in order), taken leaves without being freed, done is freed once
void outcomes() {
    Model q;
    q.make(1, 5, 0); q.make(2, 0, 1); q.make(3, 0, 2); q.make(4, 7, 0);
    for (int id : {1, 2, 3, 4}) q.send(q.all[id]);
    q.drain();
    expect(q.count == 2 && q.item(0)->id == 1 && q.item(1)->id == 4, "messages whose tick has not come stay, in order");
    expect(q.freed == std::vector<int>({3}), "a taken message is not freed, a done one is");
    q.all[1]->outcome = 2; q.all[4]->outcome = 2; q.drain();
    expect(q.count == 0 && q.freed == std::vector<int>({3, 1, 4}), "waiting messages are handled at their tick");
}

// before the mission runs a late message (tick > 0) that is not yet handled is dropped with a log line; tick <= 0 waits
void early() {
    Model q; q.running = false;
    q.make(1, 9, 0); q.make(2, 0, 0);
    q.send(q.all[1]); q.send(q.all[2]);
    q.drain();
    expect(q.logged == std::vector<int>({1}) && q.freed == std::vector<int>({1}), "a late message before the mission runs is logged and freed");
    expect(q.count == 1 && q.item(0)->id == 2, "a message of tick 0 waits");
}

// no game: every message leaves and is freed, nobody handles it
void noGame() {
    Model q; q.game = false;
    q.make(1, 0, 1); q.send(q.all[1]); q.drain();
    expect(q.handled.empty() && q.freed == std::vector<int>({1}) && q.count == 0, "without a game messages are freed unhandled");
}

// a handler that takes its own message out (purge of an entity's messages): it is freed once, the next message is not lost
void purgeWhileHandling() {
    Model q;
    q.make(1, 0, 2); q.make(2, 0, 2); q.all[1]->purgeSelf = true;
    q.send(q.all[1]); q.send(q.all[2]);
    q.drain();
    expect(q.freed == std::vector<int>({1, 2}), "a purged message is freed once and the one behind it still handled");
}
// sends outside a drain go to the end and a full list grows (the exe wrote past its block); nested sends never overflow either
void appendGrows() {
    Model q;
    for (int id = 1; id <= 5; ++id) { q.make(id, 0, 2); q.send(q.all[id]); }
    bool inOrder = q.count == 5; for (uint32_t k = 0; k < q.count; ++k) inOrder = inOrder && q.item(k)->id == int(k) + 1;
    expect(q.overflows == 0 && inOrder, "sends outside a drain go to the end, the list grows when full");
    q.make(10, 0, 2); q.make(11, 0, 2); q.make(12, 0, 2); q.all[1]->sends = {10, 11, 12};
    q.drain();
    expect(q.overflows == 0, "nested sends grow a full list too");
}

// the lock (22.12 flights: two job threads sent at once and the list held a freed message twice): every look at or change of the list
// in the tests above was made under it, no handler ran and nothing was freed under it, nobody took it twice
void lockDiscipline() {
    Model q;
    q.make(10, 0, 2); q.make(11, 0, 1); q.make(1, 0, 2, {10, 11}); q.make(2, 5, 0); q.make(3, 0, 2); q.all[3]->purgeSelf = true;
    for (int id : {1, 2, 3}) q.send(q.all[id]);
    q.drain();
    expect(q.unguarded == 0, "every look at or change of the list is made under the lock");
    expect(q.relocked == 0, "nobody takes the lock it holds (a handler that sends would wait for ever)");
    expect(q.handledLocked == 0, "no handler runs under the lock (it sends into the same list)");
    expect(q.freedLocked == 0, "a message is freed after the lock is given back");
    expect(!q.held, "the lock is given back after the drain");
}

// four job threads send at once into one list with a real lock: every message is there once, none lost, none twice
struct SharedList {
    std::mutex m;
    std::vector<int*> items = std::vector<int*>(2);
    uint32_t count = 0;
    std::unique_lock<std::mutex> lock() { return std::unique_lock<std::mutex>(m); }
    uint32_t size() const { return count; }
    uint32_t room() const { return uint32_t(items.size()); }
    void grow() { std::vector<int*> grown(items.size() * 2 + 2); for (uint32_t k = 0; k < count; ++k) grown[k] = items[k]; items.swap(grown); }
    bool hasInsertAt() const { return false; }
    uint32_t insertAt() const { return 0; }
    void setInsertAt(uint32_t) {}
    void placeAt(uint32_t at, int* v) { if (at >= items.size()) return; items[at] = v; ++count; }
};
void sendsAtOnce() {
    constexpr int kThreads = 4, kEach = 20000;
    static int ids[kThreads * kEach];
    SharedList list;
    std::vector<std::thread> threads;
    for (int t = 0; t < kThreads; ++t)
        threads.emplace_back([&list, t] { for (int k = 0; k < kEach; ++k) { int* v = &ids[t * kEach + k]; net::local_queue::insert(list, v); } });
    for (auto& thread : threads) thread.join();
    std::vector<int> seen(kThreads * kEach);
    bool once = list.count == uint32_t(kThreads * kEach);
    for (uint32_t k = 0; once && k < list.count; ++k) {
        const ptrdiff_t at = list.items[k] - ids;
        once = at >= 0 && at < kThreads * kEach && seen[size_t(at)]++ == 0;
    }
    expect(once, "sends from four threads at once: each message in the list exactly once");
}
}  // namespace

int main() {
    order(); outcomes(); early(); noGame(); purgeWhileHandling(); appendGrows(); lockDiscipline(); sendsAtOnce();
    std::printf(g_failed ? "local_queue: %d FAILED\n" : "local_queue: ok (order, outcomes, early drop, no game, purge, growth, lock, four threads)\n", g_failed);
    return g_failed ? 1 : 0;
}
