// lg_breaker_stats.h (logic-64 11/12): process-wide counters of the lg::Client breaker (lg_client.h), logged by the
// DLL's CPU64 report (src\ultra\settings.cpp). Header only, C++17 inline variables: one copy per binary.
#pragma once
namespace lg {
inline volatile long g_brTrips = 0;   // channels switched to the exe path for breakerMs
inline volatile long g_brSkips = 0;   // ticks not posted while a breaker was open
inline volatile long g_brEnable = 1;  // bsp_ultra.ini [logic64] breaker (main.cpp at start); 0 = no client trips
}  // namespace lg
