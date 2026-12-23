#include "ultra.h"
#include "features/bspauto.h"   // BSPCHECK: frames + exception count
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <tlhelp32.h>   // CPU64 report: child processes
#include "lg_breaker_stats.h"   // CPU64 report: lg::Client breaker counters
#include <powerbase.h>   // CPU64 report: CallNtPowerInformation (clock, throttling)
#pragma comment(lib, "powrprof.lib")

namespace ultra {
static const char* IniPath() {
    static char path[MAX_PATH];
    if (!path[0]) {
        GetModuleFileNameA(nullptr, path, MAX_PATH);           // the exe
        char* slash = nullptr;
        for (char* p = path; *p; ++p) if (*p == '\\') slash = p;
        if (slash) { slash[1] = 0; strcat_s(path, "bsp_ultra.ini"); }
    }
    return path;
}
// 22.12: the player's own values (x64 Options > Graphics / Sea and weather / Realism, clean/own/menu/options/video_page.cpp writes them): read once, at
// the first ini read; a key there wins over bsp_ultra.ini and over preset=release (the player chose it in the menu). The file holds only what the
// menu writes. x64: <home>\boot\bsp_user.ini (subst_weapons.py -> PortUserIniPath); here: G64_USER_INI, else bsp_user.ini beside bsp_ultra.ini.
static const char* UserIniPath() {
    static char path[MAX_PATH];
    if (!path[0] && !GetEnvironmentVariableA("G64_USER_INI", path, MAX_PATH)) {
        strcpy_s(path, IniPath());
        if (char* slash = strrchr(path, '\\')) slash[1] = 0;
        strcat_s(path, "bsp_user.ini");
    }
    return path;
}
struct UserKey { char section[48]; char key[48]; char value[64]; };
static const char* UserValue(const char* s, const char* k) {
    static UserKey keys[64];
    static const int count = [] {
        int n = 0;
        static char names[4096], pairs[8192];
        const DWORD got = GetPrivateProfileSectionNamesA(names, sizeof names, UserIniPath());
        for (const char* sec = names; sec < names + got && *sec && n < 64; sec += strlen(sec) + 1) {
            const DWORD len = GetPrivateProfileSectionA(sec, pairs, sizeof pairs, UserIniPath());
            for (const char* p = pairs; p < pairs + len && *p && n < 64; p += strlen(p) + 1) {
                const char* eq = strchr(p, '=');
                if (!eq || *p == ';') continue;
                UserKey& u = keys[n++];
                strncpy_s(u.section, sec, _TRUNCATE);
                strncpy_s(u.key, p, eq - p < 47 ? eq - p : 47);
                strncpy_s(u.value, eq + 1, _TRUNCATE);
            }
        }
        if (n) Log("settings: %d values of the player from %s (Options menu)", n, UserIniPath());
        return n;
    }();
    if (!s || !k) return nullptr;
    for (int i = 0; i < count; ++i)
        if (_stricmp(keys[i].section, s) == 0 && _stricmp(keys[i].key, k) == 0) return keys[i].value;
    return nullptr;
}

// [replace_all] enabled=1 (L 09/12, milestone REPLACE_ALL, MOD\SPRINT_64BIT_2026-12-08.md): every ported module runs its
// C++ replace. A key written in bsp_ultra.ini always wins, so one module can be turned back to the exe for a bisect, for
// example [subai] replace=0. The table only supplies the value of a key that is ABSENT from the ini.
// Add a row here when a module gets a replace mode (and give it a test package first).
namespace {
struct RaDefault { const char* section; const char* key; const char* value; };
const RaDefault kReplaceAll[] = {
    {"subai", "enabled", "1"}, {"subai", "dive", "1"}, {"subai", "replace", "1"},
    {"gunbot", "enabled", "1"}, {"gunbot", "replace", "1"},
    {"flight", "shadow", "1"}, {"flight", "replace", "1"},                       // lg_flight installs only with shadow=1
    {"actuator", "enabled", "1"}, {"actuator", "replace", "1"},
    {"sensor", "enabled", "1"}, {"sensor", "replace", "1"},
    {"shipdrive", "enabled", "1"}, {"shipdrive", "mode", "replace"},
    {"shipstuck", "enabled", "0"},                                                // same entry as shipdrive
    {"guns", "enabled", "1"}, {"guns", "replace_mask", "0x307C010000E"},         // tier A 1,2,3,30,31,32,34 + tier B 20,33,40,41
    {"camshadow", "enabled", "1"}, {"camshadow", "shadow_mask", "0"}, {"camshadow", "replace_mask", "1E0001E"},   // b15b16_regs safe ids
    {"fxshadow", "enabled", "1"}, {"fxshadow", "shadow_mask", "0"}, {"fxshadow", "replace_mask", "3E"},
    {"luabindhot", "enabled", "1"}, {"luabindhot", "mode", "native"},
    {"dyn64", "replace", "1"},                                                    // needs bsp_logic64.exe next to the game exe, else off with a log line
    {"a3tasks", "enabled", "1"}, {"a3tasks", "replace", "1"},                     // 09/12 replace_ai_data review: in REPLACE_ALL ai_data on main
    {"coord", "enabled", "1"}, {"coord", "replace", "1"},
    {"a4s2", "replace", "1"},                                                     // refuses to install while [a4s2cap] enabled=1
    {"dmgq", "replace", "1"},                                                     // collide-cpp B6 09/12: 0x8777D0 in C++, fallback to the exe on any unreadable pointer
    {"prof", "enabled", "0"},                                                     // lg_prof hooks 0x70C370 like guns fn 40
    // 09/12 coordinator, after REPLACE_ALL_B12 main PASS (3x, 3 seeds, bad=0): B11 mmod, B17 alloc, B4 lua system
    {"mmodload", "shadow", "1"}, {"mmodload", "replace", "1"},                   // source=vfs, replace_off_on_diff=1 are the code defaults
    {"alloc", "enabled", "1"}, {"alloc", "small_replace", "1"},                  // small_verify=20000 is the code default
    {"luasys", "enabled", "1"},
    {"audio", "replace", "1"},   // L 09/12: au_inproc 2AB86E03, user OK by ear on B14; no au_inproc.dll = FMOD kept
    {"r7", "state_op", "1"},     // L 09/12: GUI ops carry the pass state (B15X / B16D main: whiterect 0); groups stay [r7] state_op_groups (default 8 = GUI)
};
// [ultra] preset=release|test (claude2 opt_release_preset 09/12, MOD\KE_HOACH_SAU_100_2026-12-09.md 1.3, refine_plan P0.2;
// CHUA THU). Default "test" = exactly the old behaviour. [release] enabled=1 is read as preset=release when [ultra] preset
// is not set.
//   test    : bsp_ultra.ini > kReplaceAll ([replace_all] enabled=1) > code default
//   release : kRelease > bsp_ultra.ini > kReplaceAll > code default, ONLY for the keys listed in kRelease: every
//             check / shadow / verify / dump / trace / capture / recorder path off. The release table wins over the ini on
//             purpose: package inis carry the test values (check_every=64, verify_every=16, vfs64
//             check_every=1, mmodload shadow=1 ...) and must not switch them back on in a release. To bisect or to test a
//             module: [ultra] preset=test. No key here touches replace / mode / enabled of a module that replaces, nor
//             [ultra] report_s or CompRegister: the COMP lines stay as they are (bad = check differences stays 0 since
//             nothing is checked any more).
// Keys marked (new) are read only by the patched file named next to them (HOOK_NOTES.md); before that merge they do nothing.
// Rows with value "0" for check_every / *_every: every module guards "every > 0" (file:line list in HOOK_NOTES.md).
const RaDefault kRelease[] = {
    // replace gates: every N-th call runs exe + C++ and compares -> never
    {"subai", "check_every", "0"}, {"gunbot", "check_every", "0"}, {"coord", "check_every", "0"}, {"actuator", "check_every", "0"},
    {"sensor", "check_every", "0"}, {"shipdrive", "check_every", "0"}, {"a3tasks", "check_every", "0"}, {"a4s2", "check_every", "0"},
    {"animdrive", "check_every", "0"}, {"ballistic", "check_every", "0"}, 
    {"anim64", "check_every", "0"}, {"ai64", "check_every", "0"}, {"fxcam64", "check_every", "0"},
    {"vfshook", "check_every", "0"}, {"dyn64", "check_every", "0"},
    {"flight", "check_every", "0"}, {"flight", "fast_check_every", "0"}, {"guns", "fast_check", "0"},
    {"missionload", "check_every", "0"},
    // shadows that run next to a replace
    {"flight", "shadow", "0"},          // replace_all forced 1; needs main.cpp patch (lg_flight installs on replace=1)
    {"mmodload", "shadow", "0"},        // every fresh .mmod parsed a 2nd time + compared (load time)
    {"anim64", "pose_every", "0"},      // pose64 shadow 1 call in 16
    {"guns", "shadow", "0"},            // (new, features\guns.cpp patch) tier-A site neither replaced nor fast: not hooked
    {"animdrive", "recorders", "0"},    // (new, anim_shadow/anim_replace patch) replace + check_every=0: no call-site recorders
    {"missionload", "shadow64", "0"},
    // verify / per-op reference checks
    {"vdclass", "verify_every", "0"}, {"alloc", "small_verify", "0"},
    {"sensor", "recheck_calls", "0"},   // review 09/12: [frame64] check / x87_check NOT here (they pick the worker's plan values as game state, saving < 1 us)
    // traces, dumps, captures, diagnostics (file writes / extra worker ops)
    {"flight", "dump", "0"}, {"flight", "log_every", "0"}, {"shipphys", "trace", "0"},
    {"dyn64", "stats_every", "0"}, {"dyn64", "diag", "0"}, {"dyncap", "enabled", "0"},
    {"sensor", "capture", "0"}, {"fxcam64", "capture", "0"}, {"dmgq", "capture", "0"}, {"vfshook", "trace", "0"},
    {"alloc", "trace_ops", "0"}, {"missionload", "log_headers", "0"},
    {"msl", "flight_trace", "0"},       // review 09/12: one CSV per missile (msl_step.cpp), a test value must not write files in release
};
bool ReplaceAllOn() {
    static int on = -1;
    if (on < 0) on = GetPrivateProfileIntA("replace_all", "enabled", 0, IniPath()) ? 1 : 0;
    return on == 1;
}
bool ReleaseOn() {
    static int on = -1;
    if (on < 0) {
        char b[32];
        GetPrivateProfileStringA("ultra", "preset", "", b, sizeof b, IniPath());
        b[strcspn(b, " \t;")] = 0;   // GetPrivateProfileString keeps "release   ; comment" as one value
        if (_stricmp(b, "release") == 0) on = 1;
        else if (b[0]) on = 0;       // "test" (or anything else: logged by LogReplaceAll)
        else on = GetPrivateProfileIntA("release", "enabled", 0, IniPath()) ? 1 : 0;
    }
    return on == 1;
}
const char* Find(const RaDefault* t, size_t n, const char* s, const char* k) {
    for (size_t i = 0; i < n; ++i)
        if (_stricmp(t[i].section, s) == 0 && _stricmp(t[i].key, k) == 0) return t[i].value;
    return nullptr;
}
const char* RelValue(const char* s, const char* k) {
    if (!s || !k || !ReleaseOn()) return nullptr;
    return Find(kRelease, sizeof kRelease / sizeof kRelease[0], s, k);
}
const char* RaValue(const char* s, const char* k) {
    if (!ReplaceAllOn() || !s || !k) return nullptr;
    return Find(kReplaceAll, sizeof kReplaceAll / sizeof kReplaceAll[0], s, k);
}
bool InIni(const char* s, const char* k) {
    char buf[8];
    GetPrivateProfileStringA(s, k, "\x01", buf, sizeof buf, IniPath());
    return !(buf[0] == 1 && buf[1] == 0);
}
}  // namespace

namespace {   // L 12/12 (ui_menu / render_rest never installed, silently): remember every [section] key an installer reads
SRWLOCK g_seenLock = SRWLOCK_INIT;
char g_seen[1024][48];
long g_nSeen;
void Seen(const char* s, const char* k) {
    if (!s || !k) return;
    char key[48];
    _snprintf_s(key, sizeof key, _TRUNCATE, "%s\x01%s", s, k);
    AcquireSRWLockExclusive(&g_seenLock);
    bool found = false;
    for (long i = 0; i < g_nSeen && !found; i++) found = _stricmp(g_seen[i], key) == 0;
    if (!found && g_nSeen < 1024) strcpy_s(g_seen[g_nSeen++], key);
    ReleaseSRWLockExclusive(&g_seenLock);
}
bool WasSeen(const char* s, const char* k) {   // k == nullptr: any key of the section
    AcquireSRWLockShared(&g_seenLock);
    bool found = false;
    const size_t n = strlen(s);
    for (long i = 0; i < g_nSeen && !found; i++)
        found = _strnicmp(g_seen[i], s, n) == 0 && g_seen[i][n] == '\x01' && (!k || _stricmp(g_seen[i] + n + 1, k) == 0);
    ReleaseSRWLockShared(&g_seenLock);
    return found;
}
}  // namespace

// After every Install(): a section switched on in the ini that no installer of THIS DLL read (or whose switch key it never
// read) is a test that silently runs without it -> WARNING line (grep "ini audit"). Keys read straight through
// GetPrivateProfile* elsewhere are not seen; those show as false warnings, never as a missed one.
void IniAudit() {
    static char names[16384];
    const DWORD n = GetPrivateProfileSectionNamesA(names, sizeof names, IniPath());
    int warned = 0;
    for (const char* sec = names; sec < names + n && *sec; sec += strlen(sec) + 1) {
        if (!_stricmp(sec, "replace_all") || !_stricmp(sec, "release")) continue;   // read directly in this file
        static const char* kOn[] = {"enabled", "replace", "enable", "all"};
        for (const char* k : kOn) {
            char v[16];
            GetPrivateProfileStringA(sec, k, "", v, sizeof v, IniPath());
            if (!v[0] || strtol(v, nullptr, 0) == 0) continue;
            if (!WasSeen(sec, nullptr)) { Log("ini audit: WARNING [%s] %s=%s but no installer in this DLL read [%s] - NOT installed", sec, k, v, sec); ++warned; break; }
            if (!_stricmp(k, "enabled") && WasSeen(sec, "replace") && GetPrivateProfileIntA(sec, "replace", 0, IniPath())) continue;   // replace=1 supersedes enabled (missionload)
            if (!WasSeen(sec, k)) { Log("ini audit: WARNING [%s] %s=%s is never read by its installer - key ignored", sec, k, v); ++warned; }
        }
    }
    Log("BSPCHECK ini_audit_warnings=%d", warned);
}

int IniInt(const char* s, const char* k, int def) {
    Seen(s, k);
    if (const char* v = UserValue(s, k)) return static_cast<int>(strtol(v, nullptr, 0));   // 22.12: the player's choice in the Options menu
    if (const char* v = RelValue(s, k)) return static_cast<int>(strtol(v, nullptr, 0));   // preset=release: wins over the ini
    if (const char* v = RaValue(s, k); v && !InIni(s, k)) return static_cast<int>(strtol(v, nullptr, 0));
    if (def > 0 && s && k && _stricmp(k, "report_s") == 0 && _stricmp(s, "ultra") != 0 && !InIni(s, k)) {   // 09/12: see ultra.h
        const int u = static_cast<int>(GetPrivateProfileIntA("ultra", "report_s", 20, IniPath()));
        if (u > 0 && u < def) def = u;
    }
    return static_cast<int>(GetPrivateProfileIntA(s, k, def, IniPath()));
}

namespace {
volatile bool g_flushing;
void (*g_flush[128])();   // 32 until A123: it was full, and the summaries of the modules installed last ([camera64], [world_motion] planes) never came
volatile long g_nFlush;
}  // namespace
bool Flushing() { return g_flushing; }
DWORD ReportMs() {
    static int s = -1;
    if (g_flushing) return 0;
    if (s < 0) { s = static_cast<int>(GetPrivateProfileIntA("ultra", "report_s", 20, IniPath())); if (s <= 0) s = 20; }
    return static_cast<DWORD>(s) * 1000;
}
void AddFlush(void (*fn)()) {
    const long i = InterlockedIncrement(&g_nFlush) - 1;
    if (i < static_cast<long>(sizeof g_flush / sizeof g_flush[0])) g_flush[i] = fn;
    else { InterlockedDecrement(&g_nFlush); Log("ERROR AddFlush: table full (%u), a summary at exit is lost", static_cast<unsigned>(sizeof g_flush / sizeof g_flush[0])); }
}
namespace {
struct Comp { const char* id; const char* mode; void (*fn)(CompStats&); };
Comp g_comp[128];
volatile long g_nComp;
void CompPrintAll() {
    const long n = g_nComp < 128 ? g_nComp : 128;
    for (long i = 0; i < n; i++) {
        const Comp& c = g_comp[i];
        if (!c.fn) continue;
        CompStats s;
        __try { c.fn(s); } __except (EXCEPTION_EXECUTE_HANDLER) { s.mode = "error"; }
        CompLine(c.id, s.mode ? s.mode : c.mode, s.calls, s.fallback, s.bad);
    }
    // L 10/12 (pipeline numeric checks): DLL-wide counters as key=value. fatal_first_chance = fatal exception codes seen
    // first-chance by the vectored handler (status.cpp; the game's own handlers may still recover from some)
    ultra::bspauto::Snapshot sn{};
    ultra::bspauto::GetSnapshot(sn);
    WriteCallList();
    Log("BSPCHECK dll_frames=%u fatal_first_chance=%ld comp_components=%ld", sn.frames, ultra::bspauto::ExceptionCount(), n);
}
// CPU64 (logic-64 11/12, CHUA THU in game): user 13:39-13:46 lag spiral (host + 12 bsp_logic64 workers + game threads on
// 16 logical CPUs). Every report: CPU time of the game and of each child process (workers, r4 host) over the interval, in %
// of ONE logical CPU, plus system idle %. Children = processes whose parent pid is the game (Toolhelp snapshot).
ULONGLONG Ft(const FILETIME& f) { return (ULONGLONG(f.dwHighDateTime) << 32) | f.dwLowDateTime; }
// CPU64 report: average current / max MHz over all logical CPUs (throttling check). Struct is not in the SDK headers.
struct PPI { ULONG Number, MaxMhz, CurrentMhz, MhzLimit, MaxIdleState, CurrentIdleState; };
void CpuMhz(double& cur, double& mx, double& lim) {
    static PPI buf[256]; SYSTEM_INFO si; GetSystemInfo(&si);
    const ULONG n = si.dwNumberOfProcessors < 256 ? si.dwNumberOfProcessors : 256;
    cur = mx = lim = 0;
    if (CallNtPowerInformation(ProcessorInformation, nullptr, 0, buf, n * sizeof(PPI)) != 0 || !n) return;
    for (ULONG i = 0; i < n; i++) { cur += buf[i].CurrentMhz; mx += buf[i].MaxMhz; lim += buf[i].MhzLimit; }
    cur /= n; mx /= n; lim /= n;
}
ULONGLONG ProcCpu(HANDLE h) {
    FILETIME c, e, k, u;
    return GetProcessTimes(h, &c, &e, &k, &u) ? Ft(k) + Ft(u) : 0;
}
void CpuReport() {
    struct Kid { DWORD pid; HANDLE h; ULONGLONG last; char exe[40]; bool seen; };
    static Kid kids[48]; static int nk = 0;
    static ULONGLONG lastWall = 0, lastIdle = 0, lastKer = 0, lastUsr = 0, lastSelf = 0;
    const DWORD self = GetCurrentProcessId();
    for (int i = 0; i < nk; i++) kids[i].seen = false;
    if (HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0); snap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32 pe{}; pe.dwSize = sizeof pe;
        for (BOOL ok = Process32First(snap, &pe); ok; ok = Process32Next(snap, &pe)) {
            if (pe.th32ParentProcessID != self) continue;
            int i = 0; while (i < nk && kids[i].pid != pe.th32ProcessID) i++;
            if (i == nk) {
                if (nk == 48) continue;
                HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
                if (!h) continue;
                kids[nk] = Kid{pe.th32ProcessID, h, ProcCpu(h), {}, true};
                strncpy_s(kids[nk].exe, pe.szExeFile, _TRUNCATE);
                nk++;
            }
            kids[i].seen = true;
        }
        CloseHandle(snap);
    }
    FILETIME fi, fk, fu, now;
    GetSystemTimeAsFileTime(&now);
    const ULONGLONG wall = Ft(now), me = ProcCpu(GetCurrentProcess());
    ULONGLONG idle = 0, ker = 0, usr = 0;
    if (GetSystemTimes(&fi, &fk, &fu)) { idle = Ft(fi); ker = Ft(fk); usr = Ft(fu); }   // kernel time includes idle
    char line[1400]; int o = 0;
    const double dt = lastWall ? double(wall - lastWall) : 0;
    if (dt > 0) {
        const ULONGLONG tot = (ker - lastKer) + (usr - lastUsr);
        o += _snprintf_s(line + o, sizeof line - o, _TRUNCATE, "CPU64 dt=%.1fs idle=%.1f%% game=%.1f%%", dt / 1e7,
                         tot ? 100.0 * double(idle - lastIdle) / double(tot) : 0.0, 100.0 * double(me - lastSelf) / dt);
        double wsum = 0; int wn = 0;
        for (int i = 0; i < nk; i++) {
            const ULONGLONG c = ProcCpu(kids[i].h);
            const double pct = 100.0 * double(c - kids[i].last) / dt;
            kids[i].last = c;
            if (!kids[i].seen) continue;
            if (!_stricmp(kids[i].exe, "bsp_logic64.exe")) { wsum += pct; wn++; }
            if (o < int(sizeof line) - 64) o += _snprintf_s(line + o, sizeof line - o, _TRUNCATE, " %s#%lu=%.1f%%", kids[i].exe, kids[i].pid, pct);
        }
        double mc, mm, ml; CpuMhz(mc, mm, ml);
        _snprintf_s(line + o, sizeof line - o, _TRUNCATE, " | logic64 workers %d = %.1f%% | breaker trips %ld skips %ld | mhz %.0f/%.0f lim %.0f", wn, wsum, lg::g_brTrips, lg::g_brSkips, mc, mm, ml);
        Log("%s", line);
    } else
        for (int i = 0; i < nk; i++) kids[i].last = ProcCpu(kids[i].h);
    for (int i = 0; i < nk;)   // drop exited children
        if (!kids[i].seen) { CloseHandle(kids[i].h); kids[i] = kids[--nk]; } else i++;
    lastWall = wall; lastIdle = idle; lastKer = ker; lastUsr = usr; lastSelf = me;
}
DWORD WINAPI CompThread(void*) {
    for (;;) { Sleep(ReportMs() ? ReportMs() : 20000); if (!g_flushing) { CompPrintAll(); CpuReport(); } }
}
}  // namespace
void CompLine(const char* id, const char* mode, long long calls, long long fallback, long long bad) {
    Log("COMP %s mode=%s calls=%lld fallback=%lld bad=%lld", id, mode ? mode : "?", calls, fallback, bad);
}
void CompRegister(const char* id, const char* mode, void (*fn)(CompStats& s)) {
    const long i = InterlockedIncrement(&g_nComp) - 1;
    if (i >= 128) { InterlockedDecrement(&g_nComp); Log("COMP: table full, %s not registered", id); return; }
    g_comp[i].id = id; g_comp[i].mode = mode; MemoryBarrier(); g_comp[i].fn = fn;
    if (i == 0) { if (HANDLE h = CreateThread(nullptr, 0, &CompThread, nullptr, 0, nullptr)) CloseHandle(h); }
}
void FlushReports(const char* why) {   // at exit the other threads are gone: Log writes without its lock (log.cpp)
    ultra::d3dcensus::Flush();   // DX11 12/12: last census table before exit (no-op unless [r4] d3d_census=1)
    LogExitMode();
    g_flushing = true;
    const long n = g_nFlush;
    Log("ultra: flushing %ld summaries (%s)", n, why);
    for (long i = 0; i < n; i++) if (g_flush[i]) g_flush[i]();
    Log("ultra: COMP final (%ld components)", g_nComp < 128 ? g_nComp : 128);
    CompPrintAll();
    g_flushing = false;
}
void IniString(const char* s, const char* k, const char* def, char* out, unsigned size) {   // 07/12 L session ([ocean] mode)
    Seen(s, k);
    if (const char* v = UserValue(s, k)) { strncpy_s(out, size, v, _TRUNCATE); return; }       // 22.12: the player's choice (IniFloat too)
    if (const char* v = RelValue(s, k)) { strncpy_s(out, size, v, _TRUNCATE); return; }        // preset=release (IniFloat too)
    if (const char* v = RaValue(s, k); v && !InIni(s, k)) { strncpy_s(out, size, v, _TRUNCATE); return; }
    GetPrivateProfileStringA(s, k, def, out, size, IniPath());
}
float IniFloat(const char* s, const char* k, float def) {
    char buf[64];
    IniString(s, k, "", buf, sizeof buf);
    return buf[0] ? static_cast<float>(atof(buf)) : def;
}

void LogReplaceAll() {
    {   // preset line first (also without replace_all): the grader / user sees which profile ran
        char b[32];
        GetPrivateProfileStringA("ultra", "preset", "", b, sizeof b, IniPath());
        b[strcspn(b, " \t;")] = 0;
        if (b[0] && _stricmp(b, "release") != 0 && _stricmp(b, "test") != 0) Log("preset: [ultra] preset=%s unknown - test used", b);
        if (ReleaseOn()) {
            int over = 0;
            for (const auto& d : kRelease) if (InIni(d.section, d.key)) ++over;
            Log("preset: release (%d check/shadow/verify/dump keys forced off, %d of them also set in the ini: ignored). CHUA THU",
                int(sizeof kRelease / sizeof kRelease[0]), over);
            for (const auto& d : kRelease)
                if (InIni(d.section, d.key)) {
                    char v[64];
                    GetPrivateProfileStringA(d.section, d.key, "", v, sizeof v, IniPath());
                    v[strcspn(v, " \t;")] = 0;
                    if (strcmp(v, d.value) != 0) Log("preset:   [%s] %s=%s in the ini ignored (release %s)", d.section, d.key, v, d.value);
                }
        } else {
            Log("preset: test (ini values and the replace_all table as before)");
        }
    }
    if (!ReplaceAllOn()) return;
    int fromTable = 0, fromIni = 0;
    for (const auto& d : kReplaceAll) (InIni(d.section, d.key) ? fromIni : fromTable)++;
    Log("replace_all: ON, %d key(s) from the table, %d key(s) set in the ini win", fromTable, fromIni);
    for (const auto& d : kReplaceAll)
        if (InIni(d.section, d.key)) {
            char buf[64];
            GetPrivateProfileStringA(d.section, d.key, "", buf, sizeof buf, IniPath());
            Log("replace_all:   [%s] %s=%s from the ini (table %s)", d.section, d.key, buf, d.value);
        }
}
}  // namespace ultra
