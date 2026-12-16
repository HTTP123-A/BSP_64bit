// platform_test.cpp - unit test of the portable pieces of the native port (run by native_probe.sh on Linux; exit 0 = all good):
//   VaPlaces (a va_list over 8-byte places) with the C library's vsnprintf, os_sync.h (futex wait/wake, counter), the x87 thunks of
//   motion_kernel.h / plane_kernel.h against the x87 instructions themselves.
#include "../../../own/shared/va_places.h"
#include "../../../own/shared/os_sync.h"
#include "../../../gen_src/entry_x64/common/motion_kernel.h"
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <thread>
static int bad = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #x); ++bad; } } while (0)
static int formatted(char* to, size_t n, const char* form, std::decay_t<va_list> list) { return std::vsnprintf(to, n, form, list); }
int main() {
    unsigned long long places[8]; double d = 2.5; const char* text = "abc";
    places[0] = 7; std::memcpy(&places[1], &d, 8); places[2] = reinterpret_cast<uintptr_t>(text); places[3] = static_cast<unsigned>(-3); places[4] = 'z';
    VaPlaces v; char out[64]; formatted(out, sizeof out, "%d %.2f %s %d %c", v.over(places));
    CHECK(std::strcmp(out, "7 2.50 abc -3 z") == 0);
    for (int i = 0; i < 20; ++i) places[i % 8] = i; VaPlaces w; formatted(out, sizeof out, "%d %d %d %d %d %d %d %d", w.over(places));   // past the 6 registers
    CHECK(std::strcmp(out, "16 17 18 19 12 13 14 15") == 0);
    std::atomic<uint32_t> word{0}; std::atomic<bool> woke{false};
    std::thread t([&] { uint32_t seen = 0; while (word.load() == 0) os::WaitOnAddress(&word, &seen, 4, 1000); woke = true; });
    std::this_thread::sleep_for(std::chrono::milliseconds(50)); word = 1; os::WakeByAddressAll(&word); t.join(); CHECK(woke.load());
    os::LARGE_INTEGER r, a, b; os::QueryPerformanceFrequency(&r); os::QueryPerformanceCounter(&a); os::QueryPerformanceCounter(&b); CHECK(r.QuadPart > 0 && b.QuadPart >= a.QuadPart);
    for (float x : {0.0f, 0.5f, 1.0f, 3.14159265f, -2.0f, 100.0f, 1e5f}) {
        long double s, c; __asm__("fsin" : "=t"(s) : "0"(static_cast<long double>(x))); __asm__("fcos" : "=t"(c) : "0"(static_cast<long double>(x)));
        CHECK(motk::FSin(x) == static_cast<double>(s)); CHECK(motk::FCos(x) == static_cast<double>(c));
        CHECK(std::fabs(motk::FSin(x) - std::sin(static_cast<double>(x))) < 1e-9);
    }
    std::printf(bad ? "platform_test: %d FAIL\n" : "platform_test: PASS\n", bad);
    return bad != 0;
}
