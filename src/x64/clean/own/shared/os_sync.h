// os_sync.h - the few system calls the frame jobs need, one spelling for Windows and POSIX (Linux): wait on a 4-byte word / wake its waiters,
// and the high-resolution counter. The names are Windows' own, in namespace os: on Windows they ARE the system functions (using-declarations,
// so the MSVC object is byte-equal to the one that called them directly); on Linux the same names are a futex and CLOCK_MONOTONIC.
#pragma once
#include <cstddef>
#include <cstdint>
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#pragma comment(lib, "synchronization.lib")
namespace os {
using ::LARGE_INTEGER;
using ::QueryPerformanceFrequency;
using ::QueryPerformanceCounter;
using ::WaitOnAddress;                                                       // sleep while *at == *expected (size bytes), at most milliseconds; may return early
using ::WakeByAddressAll;
using ::WakeByAddressSingle;
}  // namespace os
#else
#include <climits>
#include <cstring>
#include <ctime>
#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>
namespace os {
union LARGE_INTEGER { int64_t QuadPart; };
inline int QueryPerformanceFrequency(LARGE_INTEGER* rate) { rate->QuadPart = 1000000000; return 1; }
inline int QueryPerformanceCounter(LARGE_INTEGER* now) {
    timespec t; clock_gettime(CLOCK_MONOTONIC, &t); now->QuadPart = static_cast<int64_t>(t.tv_sec) * 1000000000 + t.tv_nsec; return 1; }
inline int WaitOnAddress(volatile void* at, void* expected, size_t size, uint32_t milliseconds) {
    if (size != 4) return 0;                                                 // futex words are 4 bytes; the callers only wait on 4-byte counters
    uint32_t value; std::memcpy(&value, expected, 4);
    const timespec most{static_cast<time_t>(milliseconds / 1000), static_cast<decltype(timespec::tv_nsec)>(milliseconds % 1000) * 1000000};
    return syscall(SYS_futex, const_cast<void*>(at), FUTEX_WAIT_PRIVATE, value, &most, nullptr, 0) == 0;
}
inline void WakeByAddressAll(void* at) { syscall(SYS_futex, at, FUTEX_WAKE_PRIVATE, INT_MAX, nullptr, nullptr, 0); }
inline void WakeByAddressSingle(void* at) { syscall(SYS_futex, at, FUTEX_WAKE_PRIVATE, 1, nullptr, nullptr, 0); }
}  // namespace os
#endif
