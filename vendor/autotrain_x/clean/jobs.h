// jobs.h - work of one frame spread over the cores. each(count, grain, work) calls work(i) for every i below count, on this thread and the helpers, and comes back when all are done.
// Rules for the work: it writes only what belongs to i, reads nothing another i writes, and never calls into the game (a helper has no Cpu: x32::cur() is null there).
// Then the result is the same bytes as a plain loop, whatever the order. Sums over all i: keep one per i and add them up afterwards in order.
// Switch: jobs=N in replace.ini = number of helpers (missing or 0: a plain loop). Helpers start once, with the game, and never in a battle.
#pragma once
#include <type_traits>
namespace jobs {
void start(int helpers);                                                  // once, before the first each()
int helpers();
void run(int count, int grain, void (*work)(void*, int from, int to), void* what);
// the helpers alone begin with the work; the caller does something else meanwhile and then calls close(), which waits for the parts that were begun. What nobody has begun by then is not done.
// false = no helpers, or busy: nothing happens, no close()
bool open(int count, int grain, void (*work)(void*, int from, int to), void* what);
void close();
// The two waits of open() and close() for a helper end after WAIT_MS: close() = false: a helper is still inside its part (Windows took the core away, or it hangs). The caller does the open parts again by
// himself, elsewhere: what the helper was given must stay valid for ever. Until the helper has left, every open() answers false; after that all is as before. run() and each() have no such limit: not for the game.
bool close_in_time();
inline constexpr int WAIT_MS = 50;
template <class Work> void each(int count, int grain, Work&& work) {
    if (count <= grain || !helpers()) { for (int i = 0; i < count; ++i) work(i); return; }
    run(count, grain, [](void* what, int from, int to) { auto& work = *static_cast<std::remove_reference_t<Work>*>(what); for (int i = from; i < to; ++i) work(i); }, &work);
}
}  // namespace jobs
