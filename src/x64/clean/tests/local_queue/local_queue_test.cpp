// local_queue_test.cpp - offline test of own/net/local_queue.h, the queue of the local session. A model queue sends as 76E520 does
// (at the insertion place when one is set, else at the end; a full list moves to a new block) and frees as the game does.
#include "local_queue.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <memory>
#include <vector>

namespace {
int g_failed = 0;
void expect(bool ok, const char* what) { if (!ok) { std::printf("FAIL %s\n", what); ++g_failed; } }

struct Message { int id; int tick; int outcome; std::vector<int> sends; bool purgeSelf = false; };

struct Model {
    std::unique_ptr<Message*[]> items{new Message*[2]};
    uint32_t count = 0, room = 2; int64_t insertAt = -1;                   // -1 = no insertion place (+258 = 0)
    bool game = true, running = true;                                    // a game; its state >= 10
    std::vector<int> handled, freed, logged, blocks;                     // blocks: how often the list moved
    std::map<int, Message*> all;
    // Q
    uint32_t size() const { return count; }
    Message* at(uint32_t i) const { return items[i]; }
    void removeAt(uint32_t i) { for (uint32_t k = i; k + 1 < count; ++k) items[k] = items[k + 1]; --count; }
    void setInsertAt(uint32_t i) { insertAt = i; }
    void clearInsertAt() { insertAt = -1; }
    bool live() const { return game; }
    bool keepsWaiting(Message* m) const { return running || m->tick <= 0; }
    void dropped(Message* m) { logged.push_back(m->id); }
    void discard(Message* m) { freed.push_back(m->id); }
    // 76E520
    void send(Message* m) {
        if (count == room) {                                             // a new block, the old one is gone
            std::unique_ptr<Message*[]> grown(new Message*[room * 2 + 2]);
            for (uint32_t k = 0; k < count; ++k) grown[k] = items[k];
            for (uint32_t k = 0; k < count; ++k) items[k] = nullptr;
            items = std::move(grown); room = room * 2 + 2; blocks.push_back(1);
        }
        const uint32_t at = insertAt < 0 ? count : uint32_t(insertAt);
        for (uint32_t k = count; k > at; --k) items[k] = items[k - 1];
        items[at] = m; ++count;
        if (insertAt >= 0) ++insertAt;
    }
    void purge(int id) { for (uint32_t k = 0; k < count; ++k) if (items[k] && items[k]->id == id) { Message* m = items[k]; removeAt(k); discard(m); return; } }
    Message* make(int id, int tick, int outcome, std::vector<int> sends = {}) { auto* m = new Message{id, tick, outcome, sends}; all[id] = m; return m; }
    void drain() {
        net::local_queue::drain(*this, [&](Message* m) {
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
    expect(q.count == 0 && q.insertAt == -1, "queue empty and no insertion place left after the drain");
    expect(!q.blocks.empty(), "the list moved to a new block while handling (the case the exe read freed memory in)");
    expect(q.freed.size() == 6, "every handled message freed once");
    q.make(20, 0, 2); q.send(q.all[20]); expect(q.at(q.count - 1)->id == 20, "a send after the drain goes to the end");
}

// outcomes: not yet stays (in order), taken leaves without being freed, done is freed once
void outcomes() {
    Model q;
    q.make(1, 5, 0); q.make(2, 0, 1); q.make(3, 0, 2); q.make(4, 7, 0);
    for (int id : {1, 2, 3, 4}) q.send(q.all[id]);
    q.drain();
    expect(q.count == 2 && q.at(0)->id == 1 && q.at(1)->id == 4, "messages whose tick has not come stay, in order");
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
    expect(q.count == 1 && q.at(0)->id == 2, "a message of tick 0 waits");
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
}  // namespace

int main() {
    order(); outcomes(); early(); noGame(); purgeWhileHandling();
    std::printf(g_failed ? "local_queue: %d FAILED\n" : "local_queue: ok (order, outcomes, early drop, no game, purge)\n", g_failed);
    return g_failed ? 1 : 0;
}
