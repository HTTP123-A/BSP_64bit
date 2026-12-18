// Game speed-up for testing (MIGRATE_MAP 6.10): the game's clock runs `factor` times faster than real time, so a test
// session reaches battles, explosions, aircraft and mission events sooner and shows more rendering cases per minute.
// How: the exe's import slots (IAT) of kernel32 QueryPerformanceCounter and GetTickCount are redirected in memory (no
// exe bytes on disk change) to functions returning base + (real - realBase) * factor. Our own DLL, DirectInput, FMOD
// sound and the host pacing call the real functions and stay in real time.
//   [speed] enabled=1  factor=2.0  key=119 (F8: next level up)  key_down=118 (F7: next level down)
//           levels=0.25,0.5,1,2,3,4,6,8  mode=fixed|auto|max  max=8
// Dynamic speed (automation session 07/12, MIGRATE_NEXT 4 "Toc do thu dong"): command "speed <f>|up|down|auto|max|fixed"
// in bsp_cmd.txt (features\autostart.cpp), F7/F8, status in bsp_status.json.
// LIMIT FOUND 07/12 in the machine code: single player clamps the game frame delta to 0.05 s (BSP_Game_ScaleFrameDelta
// 0x4C6E30: 0x4C6F3D..0x4C6F54 "if dt > 0.05 then dt = 0.05", then the game's own x10/x30/x0.3 time keys, 0 when paused
// game+634h; result in game+21F0h). So the reachable speed is 0.05 s / real frame time (x3 at 60 fps): above that the
// game only runs slower than the factor says, physics never sees a step above 50 ms. auto/max pick the highest level
// that stays under the clamp (Tick, fed by the frame hook of autostart.cpp).
// SECOND LIMIT (DX11 session stack samples 07/12 22:38): the 60 fps cap is xlive.dll's own frame limiter (AlterBSP
// "XLiveLessNess", called from EndFrameAndPresent 0xB2D8E0 on the renderer worker); xlive imports QueryPerformanceCounter
// / GetTickCount itself, so the exe IAT hook does not reach it. [speed] xlive=1 (default) patches xlive.dll's import slots
// too (its limiter then runs on the scaled clock); xlive_filetime=1 also scales its GetSystemTimeAsFileTime.
// MEASURED 08/12 00:05 (main machine, sync=0, present_every=2): still 16.6 ms frames with all three hooked. Reason
// (xlive.dll disassembly): the per-frame function 0x1025FE10 calls the limiter 0x1025FF20 when [xlive+4D8AF8] != 0;
// the limiter adds the period [xlive+4D8B28] (std::chrono, int64, 100 ns units) to the deadline [xlive+4D8B20] and
// sleep_until()s on the system clock, which the static CRT reads through GetSystemTimePreciseAsFileTime resolved with
// GetProcAddress (no import slot). [speed] xlive_period=1 (default): the period is divided by the factor, so xlive caps
// at 60 x factor real frames per second (= 60 per game second). Checked against the build: the limiter's
// "push <base+4D8B20>" at +25FF48 must match, else nothing is written.
#include "ultra.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace ultra::speed {
namespace {
using QpcFn = BOOL(WINAPI*)(LARGE_INTEGER*);
using TickFn = DWORD(WINAPI*)();
QpcFn g_realQpc; TickFn g_realTick;
CRITICAL_SECTION g_cs;      // writers only (factor changes, keys, auto); the fake clocks themselves take no lock
bool g_installed;
double g_factor = 1.0;
// Clock parameters, read lock-free by every thread that calls the hooked functions (game, loader worker 0xB33C20, xlive,
// fmod...): 4 slots, the writer fills the next slot then publishes its index. Integer math only (factor as 16.16 fixed
// point), so the x87 precision mode (the null device sets PC24, 07/12) cannot change the result.
// 07/12 23:5x: the old version took a critical section and polled GetAsyncKeyState inside FakeQpc on every thread;
// the main machine hung on the loading screen with [speed] on (DX11 report), keys now poll on their own thread.
struct Clk { LONGLONG qReal0, qFake0; ULONGLONG ftReal0, ftFake0; DWORD tReal0, tFake0; LONGLONG num; };
Clk g_clk[4];
volatile LONG g_ci;
using FileTimeFn = void(WINAPI*)(LPFILETIME);
FileTimeFn g_realFileTime;
int g_keyUp, g_keyDown; bool g_upWas, g_downWas;
double g_levels[16]; int g_nLevels;
int g_mode;                 // 0 fixed, 1 auto, 2 max
double g_max = 8;
double g_frameAvg;          // real seconds per frame (smoothed), from Tick
double g_holdUntil;         // auto: stay at 1x until this real time (events)
DWORD g_lastAuto;

// xlive frame limiter period (see the header)
LONGLONG* g_xlPeriod;        // nullptr = not found / off
LONGLONG g_xlPeriod0;
void XlivePeriod(double f);

inline LONGLONG Scale(LONGLONG d, LONGLONG num) {   // d * num / 65536 without overflow for d < 2^47
    const LONGLONG hi = (d >> 16) * num, lo = ((d & 0xFFFF) * num) >> 16;
    return hi + lo;
}
ULONGLONG RealFileTime() {
    FILETIME f; (g_realFileTime ? g_realFileTime : GetSystemTimeAsFileTime)(&f);
    return (static_cast<ULONGLONG>(f.dwHighDateTime) << 32) | f.dwLowDateTime;
}
void Rebase(double f) {   // keep every clock continuous when the factor changes (called with g_cs held)
    LARGE_INTEGER q; g_realQpc(&q); const DWORD t = g_realTick(); const ULONGLONG ft = RealFileTime();
    const LONG cur = g_ci;
    const Clk& o = g_clk[cur & 3];
    Clk& n = g_clk[(cur + 1) & 3];
    n.qFake0 = o.qFake0 + Scale(q.QuadPart - o.qReal0, o.num); n.qReal0 = q.QuadPart;
    n.tFake0 = o.tFake0 + static_cast<DWORD>(Scale(static_cast<LONGLONG>(static_cast<DWORD>(t - o.tReal0)), o.num)); n.tReal0 = t;
    n.ftFake0 = o.ftFake0 + static_cast<ULONGLONG>(Scale(static_cast<LONGLONG>(ft - o.ftReal0), o.num)); n.ftReal0 = ft;
    n.num = static_cast<LONGLONG>(f * 65536.0 + 0.5);
    InterlockedExchange(&g_ci, cur + 1);
    g_factor = f;
    if (g_xlPeriod) {
        const LONGLONG now = *g_xlPeriod;
        if (g_xlPeriod0 < 20000 || g_xlPeriod0 > 1000000) {   // read late (xlive sets it after our install)
            if (now >= 20000 && now <= 1000000) { g_xlPeriod0 = now; Log("speed: xlive limiter period read late: %lld", now); }
        }
        if (g_xlPeriod0 >= 20000 && g_xlPeriod0 <= 1000000) XlivePeriod(f);
    }
}
void XlivePeriod(double f) {
    if (!g_xlPeriod || f <= 0) return;
    LONGLONG v = static_cast<LONGLONG>(static_cast<double>(g_xlPeriod0) / f);
    if (v < 1000) v = 1000;   // 0.1 ms floor
    InterlockedExchange64(g_xlPeriod, v);
}
void XliveFindPeriod(HMODULE x) {
    auto* b = reinterpret_cast<uint8_t*>(x);
    __try {
        const uint8_t* push = b + 0x25FF48;
        if (push[0] != 0x68 || *reinterpret_cast<const uint32_t*>(push + 1) != reinterpret_cast<uintptr_t>(b + 0x4D8B20)) {
            Log("speed: xlive limiter not recognised (other xlive.dll build): period not scaled");
            return;
        }
        auto* per = reinterpret_cast<LONGLONG*>(b + 0x4D8B28);
        const LONGLONG v = *per;
        Log("speed: xlive limiter period %lld (100 ns units, %.1f fps), enabled flag %u", v, v > 0 ? 1e7 / v : 0.0, *reinterpret_cast<uint32_t*>(b + 0x4D8AF8));
        if (v < 20000 || v > 1000000) { Log("speed: xlive period out of range (set later?): will read it again at the first factor change"); }
        g_xlPeriod = per;
        g_xlPeriod0 = v;
    } __except (EXCEPTION_EXECUTE_HANDLER) { Log("speed: xlive limiter check faulted: period not scaled"); g_xlPeriod = nullptr; }
}

int LevelIndex(double f) {   // highest level <= f
    int k = 0;
    for (int i = 0; i < g_nLevels; ++i) if (g_levels[i] <= f + 1e-6) k = i;
    return k;
}
double LevelUp() { const int i = LevelIndex(g_factor); return g_levels[i + 1 < g_nLevels ? i + 1 : i]; }
double LevelDown() { const int i = LevelIndex(g_factor); return g_levels[(g_levels[i] < g_factor - 1e-6) ? i : (i > 0 ? i - 1 : 0)]; }
void SetLocked(double f, const char* why) {
    if (f < 0.1) f = 0.1;
    if (f > 16) f = 16;
    if (f == g_factor) return;
    Rebase(f);
    Log("speed: game clock x%.2f (%s)", f, why);
}
DWORD WINAPI KeyThread(void*) {   // F8 up / F7 down, every 50 ms, off the time path
    for (;;) {
        Sleep(50);
        const bool up = g_keyUp > 0 && (GetAsyncKeyState(g_keyUp) & 0x8000) != 0;
        const bool down = g_keyDown > 0 && (GetAsyncKeyState(g_keyDown) & 0x8000) != 0;
        if ((up && !g_upWas) || (down && !g_downWas)) {
            EnterCriticalSection(&g_cs);
            g_mode = 0;
            if (up && !g_upWas) SetLocked(LevelUp(), "key up");
            if (down && !g_downWas) SetLocked(LevelDown(), "key down");
            LeaveCriticalSection(&g_cs);
        }
        g_upWas = up; g_downWas = down;
    }
}
BOOL WINAPI FakeQpc(LARGE_INTEGER* out) {
    if (!out) return g_realQpc(out);
    const Clk c = g_clk[g_ci & 3];
    LARGE_INTEGER q; g_realQpc(&q);
    out->QuadPart = c.qFake0 + Scale(q.QuadPart - c.qReal0, c.num);
    return TRUE;
}
DWORD WINAPI FakeTick() {
    const Clk c = g_clk[g_ci & 3];
    const DWORD t = g_realTick();
    return c.tFake0 + static_cast<DWORD>(Scale(static_cast<LONGLONG>(static_cast<DWORD>(t - c.tReal0)), c.num));
}
void WINAPI FakeFileTime(LPFILETIME out) {
    const Clk c = g_clk[g_ci & 3];
    const ULONGLONG v = c.ftFake0 + static_cast<ULONGLONG>(Scale(static_cast<LONGLONG>(RealFileTime() - c.ftReal0), c.num));
    out->dwLowDateTime = static_cast<DWORD>(v); out->dwHighDateTime = static_cast<DWORD>(v >> 32);
}
}  // namespace

bool Installed() { return g_installed; }
double Factor() { return g_factor; }
int Mode() { return g_mode; }
double FrameSeconds() { return g_frameAvg; }

// "2", "0.5", "up", "down", "auto", "max", "fixed": returns false (and logs) when [speed] is not installed
bool Command(const char* arg) {
    if (!g_installed) { Log("speed: '%s' ignored: [speed] enabled=0 (restart the game with it on)", arg); return false; }
    EnterCriticalSection(&g_cs);
    if (!_stricmp(arg, "up")) { g_mode = 0; SetLocked(LevelUp(), "command up"); }
    else if (!_stricmp(arg, "down")) { g_mode = 0; SetLocked(LevelDown(), "command down"); }
    else if (!_stricmp(arg, "auto")) { g_mode = 1; Log("speed: auto (highest level under the 0.05 s clamp, 1x around events, max x%.2f)", g_max); }
    else if (!_stricmp(arg, "max")) { g_mode = 2; Log("speed: max (highest level under the 0.05 s clamp, up to x%.2f)", g_max); }
    else if (!_stricmp(arg, "fixed")) { g_mode = 0; }
    else { const double f = atof(arg); if (f > 0) { g_mode = 0; SetLocked(f, "command"); } }
    LeaveCriticalSection(&g_cs);
    return true;
}
// auto: an event that needs a close look (new SEH fault, trace start...) -> 1x for `seconds` real time
void Event(const char* what, double seconds) {
    if (!g_installed || g_mode != 1) return;
    EnterCriticalSection(&g_cs);
    g_holdUntil = g_realTick() / 1000.0 + seconds;
    SetLocked(1.0, what);
    LeaveCriticalSection(&g_cs);
}
// once per frame from the frame hook: real seconds of the last frame
void Tick(double realFrame) {
    if (!g_installed) return;
    if (realFrame > 0 && realFrame < 1.0) g_frameAvg = g_frameAvg > 0 ? g_frameAvg * 0.95 + realFrame * 0.05 : realFrame;
    if (g_mode == 0 || g_frameAvg <= 0) return;
    const DWORD now = g_realTick();
    if (now - g_lastAuto < 1000) return;   // decide once a second
    g_lastAuto = now;
    EnterCriticalSection(&g_cs);
    if (g_mode == 1 && now / 1000.0 < g_holdUntil) { LeaveCriticalSection(&g_cs); return; }
    // the game step is factor x real frame time and is clamped at 0.05 s: go up to the highest level whose step stays
    // under 85 % of the clamp, come down only when the current one passes 95 % (08/12: the old rule kept x4 at 5.3 ms
    // frames although x8 fitted)
    const double up = 0.05 * 0.85 / g_frameAvg, down = 0.05 * 0.95 / g_frameAvg;
    double best = g_levels[0];
    for (int i = 0; i < g_nLevels; ++i) if (g_levels[i] <= up && g_levels[i] <= g_max) best = g_levels[i];
    if (best < g_factor && g_factor <= down) best = g_factor;   // still fits: keep it
    if (best != g_factor) {
        char why[64]; sprintf_s(why, "%s, frame %.1f ms", g_mode == 1 ? "auto" : "max", g_frameAvg * 1000);
        SetLocked(best, why);
    }
    LeaveCriticalSection(&g_cs);
}

void Install() {
    InitializeCriticalSection(&g_cs);
    HMODULE k = GetModuleHandleA("kernel32.dll");
    g_realQpc = reinterpret_cast<QpcFn>(GetProcAddress(k, "QueryPerformanceCounter"));
    g_realTick = reinterpret_cast<TickFn>(GetProcAddress(k, "GetTickCount"));
    g_realFileTime = reinterpret_cast<FileTimeFn>(GetProcAddress(k, "GetSystemTimeAsFileTime"));
    g_factor = IniFloat("speed", "factor", 2.0f);
    if (g_factor < 0.25 || g_factor > 16) g_factor = 1.0;
    {
        LARGE_INTEGER q; g_realQpc(&q);
        Clk& c = g_clk[0];
        c.qReal0 = c.qFake0 = q.QuadPart; c.tReal0 = c.tFake0 = g_realTick(); c.ftReal0 = c.ftFake0 = RealFileTime();
        c.num = static_cast<LONGLONG>(g_factor * 65536.0 + 0.5);
        g_ci = 0;
    }
    g_keyUp = IniInt("speed", "key", VK_F8);
    g_keyDown = IniInt("speed", "key_down", VK_F7);
    g_max = IniFloat("speed", "max", 8.0f);
    char buf[128], ini[MAX_PATH];
    GetModuleFileNameA(nullptr, ini, MAX_PATH);
    if (char* s = strrchr(ini, '\\')) { s[1] = 0; strcat_s(ini, "bsp_ultra.ini"); }
    GetPrivateProfileStringA("speed", "levels", "0.25,0.5,1,2,3,4,6,8", buf, sizeof buf, ini);
    char* ctx = nullptr;
    for (char* t = strtok_s(buf, ",", &ctx); t && g_nLevels < 16; t = strtok_s(nullptr, ",", &ctx)) {
        const double v = atof(t);
        if (v > 0 && (g_nLevels == 0 || v > g_levels[g_nLevels - 1])) g_levels[g_nLevels++] = v;
    }
    if (!g_nLevels) { g_levels[0] = 1; g_nLevels = 1; }
    GetPrivateProfileStringA("speed", "mode", "fixed", buf, sizeof buf, ini);
    g_mode = !_stricmp(buf, "auto") ? 1 : !_stricmp(buf, "max") ? 2 : 0;
    const bool a = PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realQpc), reinterpret_cast<void*>(&FakeQpc));
    const bool b = PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realTick), reinterpret_cast<void*>(&FakeTick));
    g_installed = a || b;
    if (g_installed && (g_keyUp > 0 || g_keyDown > 0)) { if (HANDLE h = CreateThread(nullptr, 0, &KeyThread, nullptr, 0, nullptr)) CloseHandle(h); }
    // xlive.dll frame limiter (see the header): same fake clocks in its import table
    if (IniInt("speed", "xlive", 1)) {
        if (HMODULE x = GetModuleHandleA("xlive.dll")) {
            const bool xa = PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realQpc), reinterpret_cast<void*>(&FakeQpc), x);
            const bool xb = PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realTick), reinterpret_cast<void*>(&FakeTick), x);
            bool xc = false;
            if (IniInt("speed", "xlive_filetime", 0)) {
                xc = PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realFileTime), reinterpret_cast<void*>(&FakeFileTime), x);
            }
            Log("speed: xlive.dll clocks: QueryPerformanceCounter %s, GetTickCount %s, GetSystemTimeAsFileTime %s", xa ? "hooked" : "NOT FOUND",
                xb ? "hooked" : "NOT FOUND", xc ? "hooked" : "not hooked");
            if (IniInt("speed", "xlive_period", 1)) { XliveFindPeriod(x); if (g_xlPeriod0 >= 20000 && g_xlPeriod0 <= 1000000) XlivePeriod(g_factor); }
        } else {
            Log("speed: xlive.dll not loaded at install: its frame limiter keeps real time");
        }
    }
    Log("speed: game clock x%.1f mode %s (QueryPerformanceCounter %s, GetTickCount %s; F8 up / F7 down through %d levels)", g_factor,
        g_mode == 1 ? "auto" : g_mode == 2 ? "max" : "fixed", a ? "hooked" : "NOT FOUND", b ? "hooked" : "NOT FOUND", g_nLevels);
}
}  // namespace ultra::speed
