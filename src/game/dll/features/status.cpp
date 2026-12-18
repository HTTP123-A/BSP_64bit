// [status] bsp_status.json next to the exe, rewritten every interval_ms by its own thread (see bspauto.h).
// Scripts wait on it (MOD\analysis\automation\bspauto.ps1 Wait-State) instead of taking screenshots.
// "exit": "" while running, "clean" when the process ends through ExitProcess (atexit of this DLL); a crash leaves ""
// and the last "exception" (vectored handler, fatal codes only), and bspauto.ps1 sees the process gone.
#include "ultra.h"
#include "bspauto.h"
#include "safe_probe.h"   // ultra::t_safeProbe (L 09/12)
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace ultra::bspauto {
namespace {
char g_path[MAX_PATH], g_tmp[MAX_PATH];
int g_interval = 500;
volatile LONG g_excCode, g_excAddr, g_excTick, g_excCount;
DWORD g_t0;
float g_lastGt; DWORD g_lastTick; float g_scale = -1;
double g_lastX, g_lastY, g_lastZ; float g_lastUnitGt; float g_speed = -1;

const char* StateName(int s) {
    switch (s) {
    case 1: return "logos"; case 2: return "title"; case 3: return "init"; case 4: return "frontend";
    case 5: return "menu"; case 6: return "interface"; case 0x0A: return "loading"; case 0x0C: return "press_any_key";
    case 0x0D: return "mission"; case 0x0F: return "debrief"; case 0x10: return "teardown"; case 0x11: return "mission_end";
    case 0x12: return "resume"; case 0x13: return "quit"; default: return "other";
    }
}
void Esc(char* out, size_t n, const char* s) {   // JSON string body
    size_t k = 0;
    for (; *s && k + 7 < n; ++s) {
        const unsigned char ch = static_cast<unsigned char>(*s);
        if (ch == '"' || ch == '\\') { out[k++] = '\\'; out[k++] = static_cast<char>(ch); }
        else if (ch < 0x20 || ch >= 0x7F) { k += sprintf_s(out + k, n - k, "\\u%04x", ch); }
        else out[k++] = static_cast<char>(ch);
    }
    out[k] = 0;
}

Snapshot g_last;   // last snapshot (status thread); used at exit without taking the lock
void Write(const char* exitText, bool atExit = false) {
    Snapshot s;
    if (atExit) s = g_last; else { GetSnapshot(s); g_last = s; }
    const DWORD now = GetTickCount();
    // time scale = game seconds per real second (speed x2 -> 2, pause -> 0)
    if (g_lastTick && now - g_lastTick >= 200) {
        g_scale = (s.gameTime - g_lastGt) / ((now - g_lastTick) / 1000.0f);
        g_lastGt = s.gameTime; g_lastTick = now;
    } else if (!g_lastTick) { g_lastGt = s.gameTime; g_lastTick = now; }
    // unit fields: name|classId|className|type|x|y|z|dead
    char name[96] = "", cls[16] = "", clsName[96] = "", type[32] = "", dead[8] = "";
    double x = 0, y = 0, z = 0;
    if (s.unit[0] && strcmp(s.unit, "none") && strncmp(s.unit, "err|", 4)) {
        char tmp[256]; strcpy_s(tmp, s.unit);
        char* ctx = nullptr; char* f[8] = {};
        int n = 0;
        for (char* t = strtok_s(tmp, "|", &ctx); t && n < 8; t = strtok_s(nullptr, "|", &ctx)) f[n++] = t;
        if (n >= 8) {
            strcpy_s(name, f[0]); strcpy_s(cls, f[1]); strcpy_s(clsName, f[2]); strcpy_s(type, f[3]);
            x = atof(f[4]); y = atof(f[5]); z = atof(f[6]); strcpy_s(dead, f[7]);
            const float dt = s.gameTime - g_lastUnitGt;
            if (dt > 0.2f) {
                if (g_lastUnitGt > 0) {
                    const double dx = x - g_lastX, dy = y - g_lastY, dz = z - g_lastZ;
                    g_speed = static_cast<float>(sqrt(dx * dx + dy * dy + dz * dz) / dt);
                }
                g_lastX = x; g_lastY = y; g_lastZ = z; g_lastUnitGt = s.gameTime;
            }
        }
    } else { g_lastUnitGt = 0; g_speed = -1; }
    char eName[200], eCls[200], eType[64], eStep[400], eLua[600], eCmd[400], eMis[80], eRaw[600];
    Esc(eName, sizeof eName, name); Esc(eCls, sizeof eCls, clsName); Esc(eType, sizeof eType, type);
    Esc(eStep, sizeof eStep, s.step); Esc(eLua, sizeof eLua, s.luaLast); Esc(eCmd, sizeof eCmd, s.cmdLast);
    Esc(eMis, sizeof eMis, s.missionId); Esc(eRaw, sizeof eRaw, s.unit);
    char eSeg[200], eBmsg[400];
    Esc(eSeg, sizeof eSeg, s.benchSeg); Esc(eBmsg, sizeof eBmsg, s.benchMsg);
    SYSTEMTIME t; GetLocalTime(&t);
    char buf[6144];
    const int len = sprintf_s(buf,
        "{\r\n"
        "  \"time\": \"%04d-%02d-%02dT%02d:%02d:%02d.%03d\",\r\n"
        "  \"pid\": %lu,\r\n"
        "  \"uptime_s\": %.1f,\r\n"
        "  \"exit\": \"%s\",\r\n"
        "  \"frames\": %u,\r\n"
        "  \"frame_age_ms\": %ld,\r\n"
        "  \"state\": %d,\r\n"
        "  \"state_name\": \"%s\",\r\n"
        "  \"in_mission\": %s,\r\n"
        "  \"menu_ready\": %s,\r\n"
        "  \"gui_busy\": %s,\r\n"
        "  \"mission_id\": \"%s\",\r\n"
        "  \"game_time\": %.2f,\r\n"
        "  \"time_scale\": %.2f,\r\n"
        "  \"paused\": %s,\r\n"
        "  \"lua_captured\": %s,\r\n"
        "  \"unit\": {\"name\": \"%s\", \"class\": %s, \"class_name\": \"%s\", \"type\": \"%s\", \"x\": %.1f, \"y\": %.1f, \"z\": %.1f, \"speed\": %.1f, \"dead\": %s},\r\n"
        "  \"unit_raw\": \"%s\",\r\n"
        "  \"auto_enabled\": %s,\r\n"
        "  \"auto_step\": \"%s\",\r\n"
        "  \"cmd_done\": %u,\r\n"
        "  \"cmd_pending\": %u,\r\n"
        "  \"cmd_last\": \"%s\",\r\n"
        "  \"lua_last\": \"%s\",\r\n"
        "  \"speed\": {\"factor\": %.2f, \"mode\": \"%s\", \"frame_ms\": %.2f, \"game_dt\": %.4f, \"clamped\": %s},\r\n"
        "  \"bench\": {\"segment\": \"%s\", \"shot\": %u, \"done\": %s, \"msg\": \"%s\"},\r\n"
        "  \"exception\": {\"count\": %ld, \"code\": \"%08lX\", \"address\": \"%08lX\"}\r\n"
        "}\r\n",
        t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, GetCurrentProcessId(),
        (now - g_t0) / 1000.0, exitText, s.frames, s.frames ? static_cast<long>(now - s.lastFrameTick) : -1L, s.state,
        StateName(s.state), s.state == 0x0D ? "true" : "false", s.menuReady ? "true" : "false", s.guiBusy ? "true" : "false",
        eMis, s.gameTime, g_scale, (s.state == 0x0D && g_scale >= 0 && g_scale < 0.01f) ? "true" : "false",
        s.luaCaptured ? "true" : "false", eName, (cls[0] && strspn(cls, "0123456789-") == strlen(cls)) ? cls : "null", eCls, eType, x, y, z, g_speed,
        strcmp(dead, "true") == 0 ? "true" : "false", eRaw, Enabled() ? "true" : "false", eStep, s.cmdDone, s.keysPending,
        eCmd, eLua, s.speedFactor, s.speedMode == 1 ? "auto" : s.speedMode == 2 ? "max" : "fixed", s.frameMs, s.gameDt,
        s.gameDt >= 0.0499f ? "true" : "false", eSeg, s.benchShot, s.benchDone ? "true" : "false", eBmsg, g_excCount, static_cast<unsigned long>(g_excCode), static_cast<unsigned long>(g_excAddr));
    if (len <= 0) return;
    HANDLE h = CreateFileA(g_tmp, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return;
    DWORD w;
    WriteFile(h, buf, static_cast<DWORD>(len), &w, nullptr);
    CloseHandle(h);
    MoveFileExA(g_tmp, g_path, MOVEFILE_REPLACE_EXISTING);
}

DWORD WINAPI Thread(void*) {
    for (;;) {
        Write("");
        Sleep(static_cast<DWORD>(g_interval));
    }
}
LONG CALLBACK OnException(EXCEPTION_POINTERS* e) {
    const DWORD code = e->ExceptionRecord->ExceptionCode;
    if (code == EXCEPTION_ACCESS_VIOLATION && ultra::t_safeProbe > 0) return EXCEPTION_CONTINUE_SEARCH;   // expected, SEH-guarded (safe_probe.h)
    if (code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_ILLEGAL_INSTRUCTION || code == EXCEPTION_STACK_OVERFLOW ||
        code == EXCEPTION_INT_DIVIDE_BY_ZERO || code == EXCEPTION_PRIV_INSTRUCTION || code == 0xC0000409) {
        InterlockedIncrement(&g_excCount);
        InterlockedExchange(&g_excCode, static_cast<LONG>(code));
        InterlockedExchange(&g_excAddr, static_cast<LONG>(reinterpret_cast<uintptr_t>(e->ExceptionRecord->ExceptionAddress)));
        InterlockedExchange(&g_excTick, static_cast<LONG>(GetTickCount()));
    }
    return EXCEPTION_CONTINUE_SEARCH;   // only noted (first chance): the game's own handlers still run
}
}  // namespace
long ExceptionCount() { return g_excCount; }
namespace {
void AtExit() { FlushReports("exit"); Write("clean", true); }   // 09/12: summaries once more (Log has no lock at exit)   // other threads are gone: a lock they held would never be freed
}  // namespace

void StartStatus() {
    char dir[MAX_PATH];
    GetModuleFileNameA(nullptr, dir, MAX_PATH);
    if (char* s = strrchr(dir, '\\')) s[1] = 0;
    sprintf_s(g_path, "%sbsp_status.json", dir);
    sprintf_s(g_tmp, "%sbsp_status.tmp", dir);
    g_interval = IniInt("status", "interval_ms", 500);
    if (g_interval < 100) g_interval = 100;
    g_t0 = GetTickCount();
    AddVectoredExceptionHandler(1, &OnException);
    atexit(&AtExit);
    Write("");
    if (HANDLE h = CreateThread(nullptr, 0, &Thread, nullptr, 0, nullptr)) CloseHandle(h);
    Log("status: %s every %d ms", g_path, g_interval);
}
}  // namespace ultra::bspauto
