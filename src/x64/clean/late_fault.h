// late_fault.h - Linux: `__try { work(); } __except (late() ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {}` for a helper thread (jobs.h).
// d3d9/short_many.h leaves a helper behind that is not ready in time; the game may give back the memory such a helper still reads. On Windows its
// fault ends the work and nothing else (__try there); without this, on Linux it would end the game. The signal handler (clean/linux/boot/
// seh_linux.cpp) asks late_fault::take first: it jumps back here when the work is late. As with __except, no destructor of the work runs.
#pragma once
#if !defined(_WIN32)
#include <atomic>
#include <csetjmp>
namespace late_fault {
struct Guard { sigjmp_buf back; bool (*late)(); };
inline thread_local Guard* volatile t_guard;                                   // the innermost work of this thread; null = none
// for the signal handler: does not return when this thread runs work that is late
inline void take() { Guard* g = t_guard; if (g && g->late()) { t_guard = nullptr; siglongjmp(g->back, 1); } }
// false = the work faulted while late() said true; every other fault goes its usual way
template <class Work> bool run(bool (*late)(), Work&& work) {
    Guard g; g.late = late;
    if (sigsetjmp(g.back, 0)) return false;                              // 0: the handler runs with SA_NODEFER, no signal is blocked
    // the fences: the compiler sees no reader of t_guard (the signal handler is one) and would drop the store or move the work's reads over it
    t_guard = &g; std::atomic_signal_fence(std::memory_order_seq_cst); work(); std::atomic_signal_fence(std::memory_order_seq_cst); t_guard = nullptr; return true;
}
}  // namespace late_fault
#endif
