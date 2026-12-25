// answer_places.h - a place in the game's memory for an answer the game takes by address, when the record itself lives in our own 64-bit memory.
// One ring for each thread: the bots tick on all job threads at once, and an answer must stay as it was written until its caller has read it. With one place for
// all threads a caller read half of the answer of another thread (JM07: "is an entity" of one target, no entity of the other; fault at +C8 of null in 6F7DD0).
// A ring and not one place, because a function of the game may hold two answers at once (the exe answered the addresses of two different records).
#pragma once
#include <cstdint>

namespace game {
template <class T, void* (*Allocate)(std::uint32_t), unsigned kPlaces = 8> class AnswerPlaces {
public:
    static T* put(const T& value) {
        static_assert(kPlaces >= 2);
        static thread_local T* const ring = static_cast<T*>(Allocate(sizeof(T) * kPlaces));      // below 4 GB; kept to the end, as the job threads are
        static thread_local unsigned next = 0;
        T* const place = ring + next++ % kPlaces;
        *place = value;
        return place;
    }
};
}  // namespace game
