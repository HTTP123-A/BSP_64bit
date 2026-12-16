// capture_probe_test.cpp - fault sim, regression test of the B10.21 capture crash (16.12): "guest fault C0000005 at 10000A80" at CRT start, exit 3.
// Model of the game: guest memory reserved below 4 GB but not committed, and a VECTORED handler that stops the program on an access violation (guest64's
// guest-fault handler). The first capture read guest objects through __try: the vectored handler runs first, so the __try never saw it.
//   capture_probe_test            -> runs both ways in child processes; PASS when the old way dies with 3 (reproduced) and readable() reads nothing (fixed)
// Build: cl /nologo /EHsc /std:c++20 /O1 tests\capture_probe_test.cpp /Fe:out\capture_probe_test.exe (from src/x64/clean)
#include "../capture_probe.h"
#include <cstdio>
#include <cstring>
#include <string>
static LONG CALLBACK guest_fault(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode == EXCEPTION_ACCESS_VIOLATION) { printf("guest fault C0000005 at address %08llX: STOP\n", (unsigned long long)e->ExceptionRecord->ExceptionInformation[1]); fflush(stdout); ExitProcess(3); }
    return EXCEPTION_CONTINUE_SEARCH;
}
static uint32_t reserved_page() {                       // like mem.cpp: a guest range below 4 GB, reserved, the page in question not committed
    for (uint64_t a = 0x10000000; a < 0xE0000000; a += 0x1000000) if (void* p = VirtualAlloc((void*)a, 0x100000, MEM_RESERVE, PAGE_NOACCESS)) return (uint32_t)(uintptr_t)p + 0xA80;
    return 0;
}
static int old_way(uint32_t at) { char b[512]; __try { memcpy(b, (const void*)(uintptr_t)at, sizeof b); return 0; } __except (EXCEPTION_EXECUTE_HANDLER) { return 1; } }
int main(int argc, char** argv) {
    if (argc > 1) {
        AddVectoredExceptionHandler(1, guest_fault); const uint32_t at = reserved_page(); if (!at) return 9;
        if (!strcmp(argv[1], "old")) { const int r = old_way(at); printf("old: __try caught it (%d)\n", r); return 0; }
        char b[512]; const uint32_t n = readable(at, sizeof b); if (n == sizeof b) memcpy(b, (const void*)(uintptr_t)at, sizeof b);
        const uint32_t live = at - 0xA80 + 0x10000; VirtualAlloc((void*)(uintptr_t)live, 4096, MEM_COMMIT, PAGE_READWRITE);   // a committed guest block next to it
        const uint32_t m = readable(live, 64), edge = readable(live + 4096 - 32, 64);   // the end of the block: only 32 bytes
        printf("new: %u bytes readable at the reserved page, %u at a committed block, %u across its end\n", n, m, edge); return n == 0 && m == 64 && edge == 32 ? 0 : 5;
    }
    auto child = [&](const char* how) { std::string cmd = std::string("\"") + argv[0] + "\" " + how; STARTUPINFOA si{sizeof si}; PROCESS_INFORMATION pi{};
        if (!CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi)) return -1; WaitForSingleObject(pi.hProcess, 20000); DWORD c = 0; GetExitCodeProcess(pi.hProcess, &c); return (int)c; };
    const int o = child("old"), n = child("new"); const bool ok = o == 3 && n == 0;
    printf("old way exit %d (3 = the B10.21 crash reproduced), new way exit %d -> %s\n", o, n, ok ? "PASS" : "FAIL"); return ok ? 0 : 1;
}
