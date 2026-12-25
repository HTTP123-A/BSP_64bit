// answer_places_test.cpp - own/shared/answer_places.h: what a thread was given stays as it is until the thread has asked eight more times, whatever the others do.
#include "answer_places.h"
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <vector>
struct Target { unsigned words[6]; };
static void* take(std::uint32_t bytes) { return std::malloc(bytes); }
using Places = game::AnswerPlaces<Target, &take>;
static std::atomic<int> mixed, lost, ready;
static Target made(unsigned v) { return {{v, v ^ 0x11111111u, v ^ 0x22222222u, v ^ 0x33333333u, v ^ 0x44444444u, v ^ 0x55555555u}}; }
static bool is(const volatile Target* t, unsigned v) { for (unsigned i = 0; i < 6; ++i) if (t->words[i] != (v ^ i * 0x11111111u)) return false; return true; }
static void bot(unsigned who) {
    ++ready; while (ready < 8) std::this_thread::yield();
    for (unsigned i = 0; i < 400000; ++i) {
        const unsigned a = who << 28 | i << 1, b = a | 1;
        const volatile Target* const first = Places::put(made(a)); const volatile Target* const second = Places::put(made(b));      // a function of the game that holds two answers
        if (!is(second, b)) ++mixed;
        if (!is(first, a)) ++lost;
    }
}
int main() {
    std::vector<std::thread> bots; for (unsigned i = 1; i <= 8; ++i) bots.emplace_back(bot, i);
    for (auto& t : bots) t.join();
    if (mixed || lost) std::printf("FAIL answer places: %d answers of another thread, %d first answers overwritten\n", mixed.load(), lost.load());
    else std::puts("answer places: 8 threads, 6400000 answers, each its own");
    return mixed || lost ? 1 : 0;
}
