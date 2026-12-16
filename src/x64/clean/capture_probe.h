// capture_probe.h - fault sim CAPTURE: how much guest memory can be read at an address, asked of Windows (VirtualQuery), never tried.
// Why not __try: the guest64 runtime has a VECTORED exception handler, which runs before every __try frame and stops the game on an access violation
// (B10.21, 16.12: "guest fault C0000005 at 10000A80" at CRT start, a reserved but uncommitted guest page). Test: tests/capture_probe_test.cpp.
#pragma once
#include <cstdint>
#define NOMINMAX
#include <windows.h>
inline uint32_t readable(uint32_t from, uint32_t n) {                          // bytes readable from 'from' (0..n), asked of Windows, not tried
    uint32_t got = 0;
    while (got < n) {
        MEMORY_BASIC_INFORMATION m; if (!VirtualQuery((const void*)(uintptr_t)(from + got), &m, sizeof m)) break;
        const DWORD pr = m.Protect & 0xFF;
        if (m.State != MEM_COMMIT || (m.Protect & (PAGE_GUARD | PAGE_NOACCESS)) || !(pr & (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))) break;
        const uint64_t end = (uint64_t)(uintptr_t)m.BaseAddress + m.RegionSize; got = end - from >= n ? n : (uint32_t)(end - from);
    }
    return got;
}
