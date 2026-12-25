// r4test.cpp - the static renderer as boot.exe links it (renderer/build.py links it and checks its map: the r4session markers bracket .r4i$m).
// Run by hand only (it makes a Direct3D 11 device on a hidden window): r4test.exe <analysis folder> <absolute log path> -> init, close, r4_reset, init, close, DONE.
#include <windows.h>
#include <cstdio>
#include <cstdlib>
extern "C" { int r4_shader_dump(const wchar_t*, const wchar_t*); int r4_init(void*, const wchar_t*, const wchar_t*, const char*, int, unsigned); int r4_close(); int r4_reset(); unsigned r4_lost(); }
static LONG WINAPI seh(EXCEPTION_POINTERS* e) {
    HMODULE m = nullptr; GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCWSTR)e->ExceptionRecord->ExceptionAddress, &m);
    printf("EXCEPTION %08lX at %p (module base %p, rva %llX) info %llX %llX\n", e->ExceptionRecord->ExceptionCode, e->ExceptionRecord->ExceptionAddress, m,
           (unsigned long long)((char*)e->ExceptionRecord->ExceptionAddress - (char*)m), (unsigned long long)e->ExceptionRecord->ExceptionInformation[0], (unsigned long long)e->ExceptionRecord->ExceptionInformation[1]);
    fflush(stdout); TerminateProcess(GetCurrentProcess(), 9); return 0;
}
int wmain(int argc, wchar_t** argv) {
    // linux_native R2: r4test.exe --shader-dump <analysis> <absolute log>: no device; with BSP_SHADER_CACHE=dump (+ BSP_SHADER_CACHE_DIR) writes the Linux shader cache
    if (argc > 3 && !wcscmp(argv[1], L"--shader-dump")) { const int r = r4_shader_dump(argv[2], argv[3]); printf("shader dump: %d\n", r); return r == 0 ? 0 : 1; }
    SetUnhandledExceptionFilter(seh); AddVectoredExceptionHandler(1, [](EXCEPTION_POINTERS* e) -> LONG { if (e->ExceptionRecord->ExceptionCode == 0xC0000005) seh(e); return EXCEPTION_CONTINUE_SEARCH; });
    WNDCLASSW wc{}; wc.lpfnWndProc = DefWindowProcW; wc.hInstance = GetModuleHandleW(nullptr); wc.lpszClassName = L"r4test"; RegisterClassW(&wc);
    const bool pre = argc > 3 && !wcscmp(argv[1], L"--prewarm");   // r4test.exe --prewarm <analysis> <log> [the [v] options]: one session, every shader of the game as a draw (shader_prewarm_check.inl)
    HWND w = CreateWindowExW(0, L"r4test", L"r4test", WS_POPUP, -2000, -2000, 640, 480, nullptr, nullptr, wc.hInstance, nullptr);   // never shown
    if (pre) {
        char v[2048] = ""; if (argc > 4) WideCharToMultiByte(CP_ACP, 0, argv[4], -1, v, sizeof v, nullptr, nullptr);
        if (!r4_init(w, argv[2], argv[3], v, 0, 1)) { printf("r4_init failed\n"); return 2; }
        if (const char* ms = getenv("R4TEST_MENU_MS")) Sleep(atoi(ms));   // the time a player spends in the menu
        const int r = r4_shader_dump(argv[2], nullptr); printf("prewarm: %d, r4_close %d\n", r, r4_close()); return r ? 1 : 0;
    }
    for (int round = 0; round < 2; ++round) {
        int ok = r4_init(w, argv[1], argv[2], "", 0, 1); printf("round %d: r4_init %d lost %u\n", round, ok, r4_lost()); fflush(stdout);
        printf("round %d: r4_close %d\n", round, r4_close()); fflush(stdout);
        if (round == 0) { printf("r4_reset %d\n", r4_reset()); fflush(stdout); }
    }
    printf("DONE\n"); return 0;
}
