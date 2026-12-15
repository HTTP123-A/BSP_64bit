// prof.cpp - sampling profile of boot.exe. prof.exe OUT.tsv SECONDS PERIOD_MS program : starts the program, waits for the mission, samples, then waits for the program to end by itself
// NOTHING IS STOPPED (since 14.12.: SuspendThread + GetThreadContext can hang for ever on a thread inside the graphics driver, GetThreadContext then blocks instead of failing). Threads are opened for queries only.
// What runs is read out of guest memory: each call of translated code leaves its return address at [c.esp], and Cpu and stack of every guest thread are in the list g64_threads (eh/threads.cpp).
// So: guest threads only, as fine as one function; time of our C++ and of the driver counts for the guest function that called it. An untranslated callee of an indirect call shows as "?".
// Lines: M ms (sampling begins)   S ms tid Mcycles current ret ret ... (guest addresses; current = target of the last call, 0 = indirect)   H tid name   T user s kernel s
#define NOMINMAX
#include <windows.h>
#include <tlhelp32.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
typedef unsigned long long u64; typedef unsigned u32;
static HANDLE P;
static bool rd(u64 a, void* p, size_t n) { SIZE_T g = 0; return ReadProcessMemory(P, (void*)a, p, n, &g) && g == n; }
template <class T> static T at(u64 a) { T v{}; rd(a, &v, sizeof v); return v; }
static u64 find_export(u64 base, const char* want) {
    const u32 pe = at<u32>(base + 60); if (at<u32>(base + pe) != 0x4550) return 0; const u32 d = at<u32>(base + pe + 24 + 112); if (!d) return 0; u32 e[10]; if (!rd(base + d, e, sizeof e)) return 0;
    for (u32 i = 0; i < e[6] && i < 5000; ++i) { char n[64] = {}; rd(base + at<u32>(base + e[8] + 4 * i), n, 63); if (!strcmp(n, want)) return base + at<u32>(base + e[7] + 4 * at<unsigned short>(base + e[9] + 2 * i)); }
    return 0;
}
static const u32 T0 = 0x401000, T1 = 0xCE2137; static std::vector<unsigned char> text;
static bool site(u32 r) { if (r < T0 + 7 || r >= T1) return false; const unsigned char* q = &text[r - T0]; return q[-5] == 0xE8 || (q[-2] == 0xFF && (q[-1] & 0x38) == 0x10) || (q[-3] == 0xFF && (q[-2] & 0xF8) == 0x50) || (q[-6] == 0xFF && (q[-5] & 0x38) == 0x10) || (q[-4] == 0xFF && q[-3] == 0x54); }
struct Th { HANDLE h; u64 cyc; bool main; };
int main(int n, char** a) {
    if (n < 5) return 2; const double sec = atof(a[2]), per = atof(a[3]); std::string cmd = std::string("\"") + a[4] + "\"", dir = a[4]; dir.resize(dir.find_last_of("\\/") + 1);
    const char* mark = getenv("PROF_MARK"); if (!mark) mark = "first simulated frame";       // sampling begins when guest64.log says this
    const double wait = getenv("PROF_WAIT") ? atof(getenv("PROF_WAIT")) : 300; const std::string log = dir + "guest64.log"; MoveFileExA(log.c_str(), (log + ".old").c_str(), MOVEFILE_REPLACE_EXISTING);
    SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS); STARTUPINFOA si{sizeof si}; PROCESS_INFORMATION pi; LARGE_INTEGER f, t0, t; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&t0);
    if (!CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW | NORMAL_PRIORITY_CLASS, nullptr, dir.c_str(), &si, &pi)) return printf("start: %lu\n", GetLastError()), 1; P = pi.hProcess;
    const auto ms = [&] { QueryPerformanceCounter(&t); return 1e3 * double(t.QuadPart - t0.QuadPart) / f.QuadPart; }; const auto alive = [&] { return WaitForSingleObject(P, 0) != 0; };
    const auto said = [&] { std::string s; const HANDLE h = CreateFileA(log.c_str(), GENERIC_READ, 7, nullptr, OPEN_EXISTING, 0, nullptr); if (h == INVALID_HANDLE_VALUE) return false; s.resize(GetFileSize(h, nullptr)); DWORD g = 0; ReadFile(h, s.data(), (DWORD)s.size(), &g, nullptr); CloseHandle(h); return s.find(mark) != s.npos; };
    while (alive() && !said()) { if (ms() > wait * 1000) { printf("'%s' did not come within %.0f s: no samples\n", mark, wait); break; } Sleep(250); }
    if (const HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); s != INVALID_HANDLE_VALUE) {      // boot.exe starts itself once more (boot/high.cpp): that second process is the game
        PROCESSENTRY32 e{sizeof e}; for (BOOL k = Process32First(s, &e); k; k = Process32Next(s, &e)) if (e.th32ParentProcessID == pi.dwProcessId && !_strnicmp(e.szExeFile, "boot", 4)) if (const HANDLE h = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | SYNCHRONIZE, FALSE, e.th32ProcessID)) { P = h; break; }
        CloseHandle(s); }
    FILE* out = fopen(a[1], "w"); int code = 0; std::map<u32, Th> th; std::vector<u32> st(0x4000); const double m0 = ms();
    if (alive() && said()) {
        const u64 x = find_export(0x3F0000, "g64_threads"), head = x ? at<u64>(x) : 0; text.resize(T1 - T0); bool ok = head != 0;
        for (u32 k = 0; k < text.size(); k += 0x1000) rd(T0 + k, &text[k], std::min<size_t>(0x1000, text.size() - k));
        if (!ok) printf("this boot.exe has no g64_threads (older than 14.12. 18:30)\n"), code = 3; else fprintf(out, "M\t%.1f\n", m0);
        const HANDLE tm = CreateWaitableTimerExW(nullptr, nullptr, 2, TIMER_ALL_ACCESS);
        while (ok && alive() && ms() - m0 < sec * 1000) {
            int k = 0; for (u64 g = at<u64>(head); g && k < 200; ++k) {
                struct { u64 c; u32 stack, size, teb, tid; u64 name; int nest, own; u64 next, prev; } T; if (!rd(g, &T, sizeof T) || !T.tid || !T.c) break; g = T.next; Th& q = th[T.tid];
                if (!q.h) { q.h = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, 0, T.tid); char nm[40] = {}; rd(T.name, nm, 39); q.main = !strcmp(nm, "main"); fprintf(out, "H\t%u\t%s\n", T.tid, nm); if (!q.h) q.h = INVALID_HANDLE_VALUE; }
                u64 cy = 0; if (q.h == INVALID_HANDLE_VALUE || !QueryThreadCycleTime(q.h, &cy) || (!q.main && cy - q.cyc < 3000)) continue; const double mc = q.cyc ? (cy - q.cyc) * 1e-6 : 0; q.cyc = cy;
                const u32 sp = at<u32>(T.c + 16) & ~3u; if (sp < T.stack || sp >= T.stack + T.size) continue; const u32 len = std::min<u32>(T.stack + T.size - sp, 0x8000) / 4; if (!rd(sp, st.data(), 4 * (size_t)len)) continue;
                u32 m = 0; for (u32 i = 0; i < len && m < 100; ++i) if (site(st[i])) { const u32 r = st[i]; if (!m++) { const unsigned char* p = &text[r - T0]; int rel; memcpy(&rel, p - 4, 4); const u32 to = r + rel; fprintf(out, "S\t%.1f\t%u\t%.3f\t%X", ms(), T.tid, mc, p[-5] == 0xE8 && to >= T0 && to < T1 ? to : 0); } fprintf(out, "\t%X", r); }
                if (m) fputc('\n', out); }
            LARGE_INTEGER w; w.QuadPart = -(LONGLONG)(per * 1e4); SetWaitableTimer(tm, &w, 0, nullptr, nullptr, 0); WaitForSingleObject(tm, 1000);
        }
    }
    FILETIME c0, e0, k0, u0; GetProcessTimes(P, &c0, &e0, &k0, &u0); auto s = [](FILETIME x) { return ((u64)x.dwHighDateTime << 32 | x.dwLowDateTime) / 1e7; }; fprintf(out, "T\tuser\t%.3f\tkernel\t%.3f\n", s(u0), s(k0)); fclose(out);
    if (WaitForSingleObject(P, 180000)) printf("the program still runs (pid %lu); it ends at its own limit=, it is not killed from here\n", pi.dwProcessId); return code;
}
