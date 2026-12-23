// session_queue.h - the session's list of waiting messages (Session +24C items, +250 count, +254 room, +258 where a send goes while it
// is drained) as the queue of local_queue.h. One list for both ends: the send (local_session.cpp, 76E520) and the drains
// (session_pump_receive_queue.cpp, 76C600 / 777850). S: a session type with queue, queueLength, queueRoom, nextInQueue.
#pragma once
#include "local_queue.h"
#include <mutex>

namespace net::session_queue {
// the one session's list is sent to from the job threads of the fixed step while the game's thread may drain it: one lock for all ends
inline std::mutex& listLock() { static std::mutex m; return m; }
template <class S, class M> struct GuestList {
    S* self;
    std::unique_lock<std::mutex> lock() const { return std::unique_lock<std::mutex>(listLock()); }
    uint32_t size() const { return uint32_t(self->queueLength); }
    M* at(uint32_t i) const { return self->queue.get()[i].get(); }
    void removeAt(uint32_t i) { auto* const list = self->queue.get(); for (uint32_t k = i; k + 1 < size(); ++k) list[k] = list[k + 1]; --self->queueLength; }
    void setInsertAt(uint32_t i) { self->nextInQueue.address = game::addressOf(self->queue.get() + i); }
    void clearInsertAt() { self->nextInQueue.address = 0; }
    bool hasInsertAt() const { return self->nextInQueue.address != 0; }
    uint32_t insertAt() const { return uint32_t(self->nextInQueue.get() - self->queue.get()); }
    uint32_t room() const { return self->queueRoom; }
    void placeAt(uint32_t at, M* message) {
        auto* const list = self->queue.get();
        for (uint32_t k = size(); k > at; --k) list[k] = list[k - 1];
        list[at].address = game::addressOf(message);
        ++self->queueLength;
    }
    // a new block of room * 2 + 2 places from the game's heap, the old one given back (as 76E520)
    void grow() {
        const uint32_t room = self->queueRoom * 2 + 2;
        auto* const block = game::pointer<std::remove_reference_t<decltype(*self->queue.get())>>(game::call<uint32_t>(game::exe::fn::memory::takeBytes, 0, {room * 4}));
        const uint32_t old = self->queue.address;
        for (uint32_t k = 0; k < size(); ++k) block[k] = self->queue.get()[k];
        if (old) game::call<int32_t>(game::exe::fn::crt::free, 0, {old});
        self->queue.address = game::addressOf(block);
        self->queueRoom = room;
    }
};
}  // namespace net::session_queue
