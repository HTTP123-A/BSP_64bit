// safe_probe.h (L 09/12): marks an expected, SEH-guarded memory fault on this thread.
// SafeCopy-style readers (__try memcpy of game memory) and shadow port runs that end a fault as a result raise a
// first-chance ACCESS_VIOLATION that their own __except handles. The DLL's vectored handlers (r4null CrashLog -> "CRASH AV"
// line, status.cpp -> bsp_status exception count) would report it as a crash and stop the test run (SHADOW_LOAD 03:10,
// missionload capture_hook SafeCopy at bsp_ultra.dll+172B7E). While t_safeProbe > 0 they skip ACCESS_VIOLATION.
// Header-only (C++17 inline variable) so selftests that compile the same sources need no extra object.
#pragma once
namespace ultra {
inline thread_local int t_safeProbe = 0;
}  // namespace ultra
