// hitch_probe.cpp - claude2 / opt_hitches (09/12/2026). CHUA THU trong game. Xem hitch_probe.h va HOOK_NOTES.md.
//
// ini (bsp_ultra.ini):
//   [hitch]
//   enabled=0        ; 1 = do tung khung, ghi dong HITCH cho khung >= hitch_ms
//   hitch_ms=50
//   max_lines=400    ; so dong HITCH toi da moi phien (sau do chi dem)
//   luagc=1          ; hook luaC_step 0xA6CEE0 + luaC_fullgc 0xA6CF60 (chi khi enabled=1)
//   report_s=60      ; dong tong ket "HITCH summary" (so khung > nguong theo top)
//
// Luat: x87 PC24/PC53 khong doi (duong scope chi so nguyen, thunk Lua GC luu/khoi phuc moi thanh ghi + EFLAGS bang
// pushad/pushfd); thread_local cho ngan xep scope; dia chi exe co bang chung (bsp_dis.py, xem HOOK_NOTES).
#include "hitch_probe.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <intrin.h>
#include <cstdarg>
#include <cstdio>
#include <cstring>

#ifdef HITCH_PROBE_STANDALONE       // bai thu offline: ham thay cho ultra.h
namespace ultra {
void Log(const char* fmt, ...);
int IniInt(const char* section, const char* key, int def);
bool HookJmp(const char* name, uintptr_t at, const uint8_t* orig, size_t len, const void* target);
struct CompStats { long long calls = 0, fallback = 0, bad = 0; const char* mode = nullptr; };   // cung dang voi ultra.h
void CompRegister(const char* id, const char* mode, void (*fn)(CompStats& s));
}
#else
#include "ultra.h"
#endif

namespace ultra { namespace hitch {

volatile int g_on = 0;
namespace {
int g_hitchMs = 50, g_maxLines = 400, g_reportS = 60;
int g_rec = 0, g_recMs = 25, g_ratioPct = 150, g_window = 120;   // DRAFT_1 recorder rule
DWORD g_mainTid = 0;
// game thread: only the game thread writes (FrameEnd is on the game thread too) -> no atomics
uint64_t g_main[K_COUNT];
uint32_t g_gcCalls, g_smallReads; uint64_t g_smallBytes;
uint64_t g_cnt[C_COUNT_], g_cntTotal[C_COUNT_];
// other threads
volatile LONG64 g_bg[K_COUNT];
volatile LONG64 g_cntBg[C_COUNT_];
// FrameEnd
LARGE_INTEGER g_qf, g_lastQ; uint64_t g_lastTsc; uint32_t g_lines, g_framesOver, g_topCount[K_COUNT + 1]; DWORD g_lastReport;
uint64_t g_frames;
constexpr int kWinMax = 512;
uint32_t g_win[kWinMax], g_winTmp[kWinMax]; int g_winN, g_winAt;   // main time (us) of the last g_window frames
char g_last[1400];
void (*g_sink)(const char*) = nullptr;
// simcost_1412 DRAFT_2: fixed steps (0x875BB0) run in this frame = change of the exe step counter [0xF876B0] (+1 per 0.05 s step;
// read only, set by Install when the exe image covers it; 0 in the offline test). "steps N" in the HITCH line: a "tick" frame with
// steps 0 had no simulation step at all.
bool g_stepsOk; uint32_t g_prevSteps;
inline uint32_t StepsNow() { return g_stepsOk ? *reinterpret_cast<volatile const uint32_t*>(static_cast<uintptr_t>(0xF876B0)) : 0; }

struct TStack { int depth; int isMain; uint8_t kind[32]; uint64_t t0; };
thread_local TStack t_st = {0, -1, {}, 0};

inline bool IsMain(TStack& s) {
    if (s.isMain < 0) { if (!g_mainTid) return false; s.isMain = GetCurrentThreadId() == g_mainTid ? 1 : 0; }
    return s.isMain == 1;
}
inline void Charge(TStack& s, int k, uint64_t d) {
    if (IsMain(s)) g_main[k] += d; else InterlockedExchangeAdd64(&g_bg[k], static_cast<LONG64>(d));
}
// names = cause names of hitch_attr.py ("cause" column); short = columns of the HITCH line
// simcost_1412 DRAFT_2: K_SIM was printed as "sim" but it is the self time of the WHOLE game tick 0x4E4A40 (fixed step, draw
// submit, everything no finer stage claims; FLIGHT_1: the fixed step 875BB0 is only ~13 % of a slow frame). Now "game_tick" / "tick".
const char* const kNames[K_COUNT + 1] = {"vfs_main", "mmod_parse", "tex_readback", "host_pacing", "tex_upload", "lua_gc",
                                         "lua_sys", "worker_spawn", "mission_load", "game_tick", "ai", "anim", "effects", "systems",
                                         "draw_build", "loading_queue", "ring_wait", "lock_wait", "job_wait", "other_main"};
const char* const kShort[K_COUNT + 1] = {"vfs", "mmod", "readback", "pacing", "upload", "luagc", "lua", "spawn", "mission",
                                         "tick", "ai", "anim", "fx", "sys", "draw", "loadq", "ringwait", "lock", "jobwait", "other"};
static_assert(sizeof(kNames) / sizeof(kNames[0]) == K_COUNT + 1, "kNames");
static_assert(sizeof(kShort) / sizeof(kShort[0]) == K_COUNT + 1, "kShort");
const char* const kCntShort[C_COUNT_] = {"tex", "buf", "shader", "decl", "fpkey", "up_kb", "files"};
static_assert(sizeof(kCntShort) / sizeof(kCntShort[0]) == C_COUNT_, "kCntShort");
// order of the columns in the line: stages first, then the waits, then the rest (pacing is printed in the head, not as a column)
const uint8_t kOrder[K_COUNT] = {K_SIM, K_AI, K_ANIM, K_FX, K_SYS, K_DRAW, K_LOADQ, K_UPLOAD, K_RINGWAIT, K_LOCK, K_JOBWAIT,
                                 K_READBACK, K_VFS, K_MMOD, K_LUA, K_LUAGC, K_SPAWN, K_MISSION, K_PACING};
static_assert(sizeof(kOrder) == K_COUNT, "kOrder");

// safe append: truncates when full, NEVER calls the invalid-parameter handler (sprintf_s on a full buffer ends the process)
void Af(char* b, size_t cap, int& n, const char* fmt, ...) {
    if (n < 0 || static_cast<size_t>(n) + 1 >= cap) return;
    va_list a; va_start(a, fmt);
    const int r = _vsnprintf_s(b + n, cap - n, _TRUNCATE, fmt, a);
    va_end(a);
    n += r < 0 ? static_cast<int>(strlen(b + n)) : r;
}
void Emit(const char* line) {
    strncpy_s(g_last, line, _TRUNCATE);
    if (g_sink) g_sink(line); else Log("%s", line);
}
// median of the window (integers, insertion sort on a copy: only for frames already above rec_ms)
uint32_t WinMedian() {
    const int n = g_winN;
    if (!n) return 0;
    for (int i = 0; i < n; ++i) {
        const uint32_t v = g_win[i]; int j = i;
        while (j > 0 && g_winTmp[j - 1] > v) { g_winTmp[j] = g_winTmp[j - 1]; --j; }
        g_winTmp[j] = v;
    }
    return g_winTmp[n / 2];
}
void WinPush(uint32_t us) {
    g_win[g_winAt] = us;
    g_winAt = (g_winAt + 1) % g_window;
    if (g_winN < g_window) ++g_winN;
}
void ResetFrame() {
    for (int i = 0; i < K_COUNT; ++i) InterlockedExchange64(&g_bg[i], 0);
    memset(g_main, 0, sizeof g_main); g_gcCalls = g_smallReads = 0; g_smallBytes = 0;
    for (int i = 0; i < C_COUNT_; ++i) { g_cntTotal[i] += g_cnt[i]; g_cnt[i] = 0; }
}
}  // namespace

const char* KindName(int k) { return k >= 0 && k <= K_COUNT ? kNames[k] : "?"; }
const char* LastLine() { return g_last; }
void SetSinkForTest(void (*sink)(const char*)) { g_sink = sink; }
void CountSmallRead(uint32_t bytes) {
    if (!g_on) return;
    TStack& s = t_st;
    if (IsMain(s)) { ++g_smallReads; g_smallBytes += bytes; }
}
void CountSlow(int c, uint32_t n) {
    if (c < 0 || c >= C_COUNT_) return;
    TStack& s = t_st;
    if (IsMain(s)) g_cnt[c] += n; else InterlockedExchangeAdd64(&g_cntBg[c], static_cast<LONG64>(n));
}

void Enter(int k) {
    TStack& s = t_st;
    const uint64_t now = __rdtsc();
    if (s.depth > 0 && s.depth <= 32) Charge(s, s.kind[s.depth - 1], now - s.t0);   // pause the parent
    if (s.depth < 32) s.kind[s.depth] = static_cast<uint8_t>(k);
    ++s.depth; s.t0 = now;
    if (k == K_LUAGC && IsMain(s)) ++g_gcCalls;
}
void Leave(int k) {
    TStack& s = t_st;
    if (s.depth <= 0) return;                                       // stray Leave (scope opened before the switch): ignored
    const uint64_t now = __rdtsc();
    const int top = s.depth <= 32 ? s.kind[s.depth - 1] : k;
    Charge(s, top, now - s.t0);
    --s.depth; s.t0 = now;                                          // the parent goes on from here
}

void FrameEnd(uint32_t frame) {
    if (!g_on) return;
    LARGE_INTEGER q; QueryPerformanceCounter(&q); const uint64_t tsc = __rdtsc();
    if (!g_mainTid) {                                               // first call: this thread is the game thread
        g_mainTid = GetCurrentThreadId(); t_st.isMain = 1; QueryPerformanceFrequency(&g_qf);
        g_lastQ = q; g_lastTsc = tsc; g_lastReport = GetTickCount();
        ResetFrame(); memset(g_cntTotal, 0, sizeof g_cntTotal);
        g_prevSteps = StepsNow();
        return;
    }
    if (GetCurrentThreadId() != g_mainTid) return;                  // game thread only
    const uint32_t stepsNow = StepsNow();
    uint32_t steps = stepsNow - g_prevSteps; if (steps > 1000) steps = 0;   // counter reset (new mission) shows as a huge value
    g_prevSteps = stepsNow;
    TStack& s = t_st;
    if (s.depth > 0 && s.depth <= 32) { Charge(s, s.kind[s.depth - 1], tsc - s.t0); s.t0 = tsc; }   // open scopes: counted up to here
    ++g_frames;
    const double ms = 1000.0 * static_cast<double>(q.QuadPart - g_lastQ.QuadPart) / static_cast<double>(g_qf.QuadPart);
    const uint64_t dtsc = tsc - g_lastTsc;
    const double kt = dtsc ? ms / static_cast<double>(dtsc) : 0.0;  // ms per TSC tick of this very frame (no calibration needed)
    const double pacingMs = static_cast<double>(g_main[K_PACING]) * kt;
    const double mainMs = ms > pacingMs ? ms - pacingMs : 0.0;      // main thread time without the pacing wait
    bool hit;
    uint32_t medUs = 0;
    if (g_rec) {
        hit = mainMs > g_recMs && dtsc;
        if (hit && g_winN >= 30) { medUs = WinMedian(); hit = mainMs * 1000.0 * 100.0 > static_cast<double>(medUs) * g_ratioPct; }
        WinPush(mainMs > 4.0e6 ? 0xFFFFFFFFu : static_cast<uint32_t>(mainMs * 1000.0));
    } else {
        hit = ms >= g_hitchMs && dtsc;
    }
    if (hit) {
        double v[K_COUNT + 1], sum = 0; int top = K_COUNT;
        for (int i = 0; i < K_COUNT; ++i) { v[i] = static_cast<double>(g_main[i]) * kt; if (i != K_PACING) sum += v[i]; }
        v[K_COUNT] = mainMs > sum ? mainMs - sum : 0.0;
        for (int i = 0; i <= K_COUNT; ++i) if (i != K_PACING && v[i] > v[top]) top = i;
        ++g_framesOver; ++g_topCount[top];
        if (g_lines < static_cast<uint32_t>(g_maxLines)) {
            ++g_lines;
            char b[1400]; int n = 0;
            Af(b, sizeof b, n, "HITCH frame %u main %.1f ms (wall %.1f, pacing %.1f, median %.1f) top=%s |", frame, mainMs, ms, pacingMs,
               medUs / 1000.0, kNames[top]);
            for (int j = 0; j < K_COUNT; ++j) if (kOrder[j] != K_PACING) Af(b, sizeof b, n, " %s %.1f", kShort[kOrder[j]], v[kOrder[j]]);
            Af(b, sizeof b, n, " other %.1f | new", v[K_COUNT]);
            for (int c = 0; c < C_COUNT_; ++c) Af(b, sizeof b, n, " %s %llu", kCntShort[c],
                                                  static_cast<unsigned long long>(c == C_UPLOAD_BYTES ? g_cnt[c] >> 10 : g_cnt[c]));
            Af(b, sizeof b, n, " | small_reads %u (%.1f KB) gc_calls %u steps %u", g_smallReads, g_smallBytes / 1024.0, g_gcCalls, steps);
            double bgv[K_COUNT]; bool anyBg = false;
            for (int i = 0; i < K_COUNT; ++i) { bgv[i] = static_cast<double>(InterlockedExchange64(&g_bg[i], 0)) * kt; anyBg |= bgv[i] >= 1.0; }
            if (anyBg) { Af(b, sizeof b, n, " | bg"); for (int i = 0; i < K_COUNT; ++i) if (bgv[i] >= 1.0) Af(b, sizeof b, n, " %s %.1f", kShort[i], bgv[i]); }
            bool anyCb = false; LONG64 cb[C_COUNT_];
            for (int c = 0; c < C_COUNT_; ++c) { cb[c] = InterlockedExchange64(&g_cntBg[c], 0); anyCb |= cb[c] != 0; }
            if (anyCb) { Af(b, sizeof b, n, " | bg new"); for (int c = 0; c < C_COUNT_; ++c) if (cb[c]) Af(b, sizeof b, n, " %s %lld", kCntShort[c],
                                                                    static_cast<long long>(c == C_UPLOAD_BYTES ? cb[c] >> 10 : cb[c])); }
            Emit(b);
        }
    }
    for (int c = 0; c < C_COUNT_; ++c) InterlockedExchange64(&g_cntBg[c], 0);
    ResetFrame();
    g_lastQ = q; g_lastTsc = tsc;
    if (g_reportS > 0 && GetTickCount() - g_lastReport >= static_cast<DWORD>(g_reportS) * 1000u) {
        g_lastReport = GetTickCount();
        char b[700]; int n = 0;
        if (g_rec) Af(b, sizeof b, n, "HITCH summary: %u of %llu frames over (main > %d ms and > %d %% of median %.1f ms; lines %u/%d); top:", g_framesOver,
                      static_cast<unsigned long long>(g_frames), g_recMs, g_ratioPct, WinMedian() / 1000.0, g_lines, g_maxLines);
        else Af(b, sizeof b, n, "HITCH summary: %u frames >= %d ms (lines %u/%d); top:", g_framesOver, g_hitchMs, g_lines, g_maxLines);
        for (int i = 0; i <= K_COUNT; ++i) if (g_topCount[i]) Af(b, sizeof b, n, " %s %u", kNames[i], g_topCount[i]);
        Af(b, sizeof b, n, " | game-thread new since start:");
        for (int c = 0; c < C_COUNT_; ++c) Af(b, sizeof b, n, " %s %llu", kCntShort[c],
                                              static_cast<unsigned long long>(c == C_UPLOAD_BYTES ? g_cntTotal[c] >> 10 : g_cntTotal[c]));
        if (g_sink) g_sink(b); else Log("%s", b);
    }
}

void ConfigureForTest(int rec, int recMs, int ratioPct, int window, int maxLines) {
    g_rec = rec; g_recMs = recMs; g_ratioPct = ratioPct; g_window = window < 1 ? 1 : window > kWinMax ? kWinMax : window;
    g_maxLines = maxLines; g_reportS = 0; g_winN = g_winAt = 0; g_on = 1;
}

// ------------------------------------------------------------------ Lua GC (exe Lua 5.1, LTCG: L trong ecx)
// luaC_step   0xA6CEE0: 53 56 8B D9 8B 73 10  push ebx / push esi / mov ebx,ecx / mov esi,[ebx+10h]   (17 noi goi, ret thuong)
// luaC_fullgc 0xA6CF60: 56 57 8B F9 8B 77 10  push esi / push edi / mov edi,ecx / mov esi,[edi+10h]   (goi tu lua_gc 0xA682BC)
// Bang chung: MOD\tools\scripts\bsp_dis.py a6cee0 / a6cf60; singlestep 0xA6CDE0 chi duoc goi tu hai ham nay (3 lenh call).
// Ca hai doc L tu ecx, khong doc doi so tren stack -> thunk them 1 dia chi tra ve tren stack la an toan.
#if defined(_M_IX86)
namespace {
uintptr_t g_stepCont, g_fullCont;   // dia chi tiep theo sau 7 byte da ghi de
void __cdecl HitchGcEnter() { if (g_on) Enter(K_LUAGC); }
void __cdecl HitchGcLeave() { if (g_on) Leave(K_LUAGC); }
__declspec(naked) void StepTramp() {
    __asm {
        push ebx
        push esi
        mov ebx, ecx
        mov esi, [ebx + 10h]
        jmp dword ptr [g_stepCont]
    }
}
__declspec(naked) void StepThunk() {
    __asm {
        pushad
        pushfd
        call HitchGcEnter
        popfd
        popad
        call StepTramp
        pushad
        pushfd
        call HitchGcLeave
        popfd
        popad
        ret
    }
}
__declspec(naked) void FullTramp() {
    __asm {
        push esi
        push edi
        mov edi, ecx
        mov esi, [edi + 10h]
        jmp dword ptr [g_fullCont]
    }
}
__declspec(naked) void FullThunk() {
    __asm {
        pushad
        pushfd
        call HitchGcEnter
        popfd
        popad
        call FullTramp
        pushad
        pushfd
        call HitchGcLeave
        popfd
        popad
        ret
    }
}
const uint8_t kStepOrig[7] = {0x53, 0x56, 0x8B, 0xD9, 0x8B, 0x73, 0x10};
const uint8_t kFullOrig[7] = {0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x77, 0x10};
}  // namespace
// tach rieng de bai thu offline tro vao ham gia co cung 7 byte dau
bool InstallLuaGcAt(uintptr_t step, uintptr_t full) {
    bool ok = true;
    if (step) { g_stepCont = step + 7; ok &= HookJmp("hitch luaC_step", step, kStepOrig, 7, reinterpret_cast<const void*>(&StepThunk)); }
    if (full) { g_fullCont = full + 7; ok &= HookJmp("hitch luaC_fullgc", full, kFullOrig, 7, reinterpret_cast<const void*>(&FullThunk)); }
    return ok;
}
#else
bool InstallLuaGcAt(uintptr_t, uintptr_t) { return false; }
#endif

// dong COMP chuan (ultra.h CompRegister): chay tren luong bao cao hoac luc thoat, CHI doc bo dem. calls = so khung >= hitch_ms.
static void CompFn(CompStats& s) { s.calls = g_framesOver; s.fallback = 0; s.bad = 0; s.mode = "probe"; }
void Install() {
    g_on = 0;
    g_rec = IniInt("hitch", "rec", 0) ? 1 : 0;
    if (!g_rec && !IniInt("hitch", "enabled", 0)) return;
    g_hitchMs = IniInt("hitch", "hitch_ms", 50); if (g_hitchMs < 5) g_hitchMs = 5;
    g_maxLines = IniInt("hitch", "max_lines", 400);
    g_reportS = IniInt("hitch", "report_s", 60);
    g_recMs = IniInt("hitch", "rec_ms", 25); if (g_recMs < 1) g_recMs = 1;
    g_ratioPct = IniInt("hitch", "rec_ratio_pct", 150); if (g_ratioPct < 100) g_ratioPct = 100;
    g_window = IniInt("hitch", "rec_window", 120); if (g_window < 31) g_window = 31; if (g_window > kWinMax) g_window = kWinMax;
    bool gc = false;
    if (IniInt("hitch", "luagc", 1)) gc = InstallLuaGcAt(0xA6CEE0, 0xA6CF60);
#ifndef HITCH_PROBE_STANDALONE
    {   // [0xF876B0] inside the exe image (the step counter of 0x875BB0): read once per frame by FrameEnd
        const auto* exe = reinterpret_cast<const uint8_t*>(GetModuleHandleA(nullptr));
        const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(exe + reinterpret_cast<const IMAGE_DOS_HEADER*>(exe)->e_lfanew);
        const uintptr_t lo = reinterpret_cast<uintptr_t>(exe), hi = lo + nt->OptionalHeader.SizeOfImage;
        g_stepsOk = lo <= 0xF876B0 && 0xF876B4 <= hi;
    }
#endif
    g_on = 1;
    CompRegister("hitch", g_rec ? "rec" : "probe", CompFn);
    if (g_rec)
        Log("hitch: RECORDER ON (main time without pacing > %d ms and > %d %% of the median of %d frames -> HITCH lines, max %d; Lua GC %s; "
            "stages tick (= self of the whole game tick 4E4A40, not only the fixed step; see steps N)/ai/anim/fx/sys/draw/loadq/upload/"
            "ringwait/lock/jobwait/readback/luagc/spawn + other) (CHUA THU)",
            g_recMs, g_ratioPct, g_window, g_maxLines, gc ? "hooked 0xA6CEE0/0xA6CF60" : "not hooked");
    else
        Log("hitch: ON (frames >= %d ms -> HITCH lines, max %d; Lua GC %s) (CHUA THU)", g_hitchMs, g_maxLines,
            gc ? "hooked 0xA6CEE0/0xA6CF60" : "not hooked");
}

}}  // namespace ultra::hitch
