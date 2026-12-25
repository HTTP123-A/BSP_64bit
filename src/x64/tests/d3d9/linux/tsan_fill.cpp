// tsan_fill.cpp - for render_thread.py's thread sanitizer build only: two things gcc 11's sanitizer does not know, which would drown the real reports.
// 1. std::condition_variable::wait_for waits with pthread_cond_clockwait (glibc 2.30): the sanitizer does not see the mutex go and come back ("double
//    lock of a mutex", then races everywhere). Here it becomes pthread_cond_timedwait, which it knows.
// 2. volatile flags (g_closing, g_framesDone ...): with --param tsan-distinguish-volatile=1 they arrive here. Written = release, read = acquire: what
//    MSVC makes of them and what an x86-64 processor does with the plain loads and stores gcc makes.
#include <pthread.h>
#include <time.h>
extern "C" {
int pthread_cond_clockwait(pthread_cond_t* c, pthread_mutex_t* m, clockid_t clock, const struct timespec* until) {
    timespec now, wall; clock_gettime(clock, &now); clock_gettime(CLOCK_REALTIME, &wall);
    long long ns = (until->tv_sec - now.tv_sec) * 1000000000ll + (until->tv_nsec - now.tv_nsec); if (ns < 0) ns = 0;
    ns += wall.tv_nsec; wall.tv_sec += ns / 1000000000; wall.tv_nsec = ns % 1000000000; return pthread_cond_timedwait(c, m, &wall);
}
void __tsan_acquire(void*); void __tsan_release(void*);
#define N(n) void __tsan_volatile_read##n(void* p) { __tsan_acquire(p); } void __tsan_volatile_write##n(void* p) { __tsan_release(p); } \
    void __tsan_unaligned_volatile_read##n(void* p) { __tsan_acquire(p); } void __tsan_unaligned_volatile_write##n(void* p) { __tsan_release(p); }
N(1) N(2) N(4) N(8) N(16)
}
