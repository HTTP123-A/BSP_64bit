// [autostart] test automation (see bspauto.h). TEST ONLY: enabled=0 by default, nothing below is installed then.
// Hooks (all in memory, the exe on disk is unchanged):
//   app frame      vtable 0xCFEAB0 slot +10h (0xCFEAC0 holds 0x737A50, called from 0xBECE70): our tick runs after the frame
//   lua_pcall      0xA680E0 (jmp, 9 bytes): finds the mission's Lua state and runs our Lua at that safe point
//   DI keyboard    vtable 0xD5B904 slot +10h poll (0xA9A4A0) and +20h QueryDown (0xA95E70): injected keys
// Game calls (evidence = disassembly 07/12 + docs of the decompile repo, MISSION_BRIEFING_START.md / MISSION_LOAD_PATH.md):
//   0x58BDF0 start the mission selected in 0xE194D8 (group) / 0xE194DC (index): what PLAY calls (via 0x005922F0)
//   press start: Enter injected while the title's FE_initial screen (title+40h, Update 0x67CFB0) is up
//   0x4DA6C0 enter the mission (state 0Ch "press any key" -> 0Dh), as 0x4DB920 does on a key edge
//   0x4D7920 GGame request state (thiscall game, int; 13h = quit like the console command "quit")
#include "entry_link.h"
#include "ultra.h"
#include "bspauto.h"
#include "load_prof.h"
#include "lua51.h"
#include "wpn.h"
#include <psapi.h>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <climits>
#include <cstring>
#include <deque>
#include <algorithm>
#include <string>
#include <vector>

namespace ultra::camport { void SetMouseStateFilter(void (*filter)(uint8_t* state)); }   // cam_game32.cpp: our poll replaces 0xA9A180

namespace ultra::bspauto {
namespace {
// ---------------------------------------------------------------- exe addresses
constexpr uintptr_t kGame = 0xE188A8;            // GGame*; +5D4h state, +2198h mission id {int len; char* data}
constexpr uintptr_t kFrameClock = 0x1090AB0;     // -> +4 float game time (fadd [eax+4] at 0x4E4D5E)
constexpr uintptr_t kMenuMgr = 0xE198AC;         // front-end manager: +58h main-menu screen, +5Ch mission-tree screen
constexpr uintptr_t kTitle = 0xE198C8;           // title object, +40h press-start screen (0x68D8D0)
constexpr uintptr_t kXenon = 0xF8ABE8;           // +119h signed in (0xA3E510), +3E8h GUI busy (0x4E4C2F)
constexpr uintptr_t kSelGroup = 0xE194D8, kSelMission = 0xE194DC;   // read by 0x5806A0
constexpr uintptr_t kAppVtFrame = 0xCFEAC0, kAppFrame = 0x737A50;
constexpr uintptr_t kKbVtPoll = 0xD5B914, kKbPoll = 0xA9A4A0, kKbVtDown = 0xD5B924, kKbDown = 0xA95E70;
constexpr uintptr_t kLuaPcall = 0xA680E0;        // lua_pcall(L, nargs | nresults, errfunc) __fastcall, ret 8
constexpr uint8_t kLuaPcallOrig[9] = {0x55, 0x8B, 0xEC, 0x8B, 0x45, 0x0C, 0x83, 0xEC, 0x08};
// mission tree (0x5C3470 / 0x5806A0): screen+18h/+1Ch groups (stride 34h), group+28h/+2Ch records (stride 434h),
// record+0 id, +8 name, +20h scene: each {int len; char* data}
constexpr uintptr_t kGroupStride = 0x34, kRecordStride = 0x434;

using ThisFn = void(__thiscall*)(void*);
using ReqStateFn = void(__thiscall*)(void*, int);
using PollFn = char(__thiscall*)(void*, float);
using DownFn = char(__thiscall*)(void*, int);
const auto StartSelected = reinterpret_cast<ThisFn>(0x58BDF0);
const auto EnterMission = reinterpret_cast<ThisFn>(0x4DA6C0);
const auto RequestState = reinterpret_cast<ReqStateFn>(0x4D7920);
const auto AppFrame = reinterpret_cast<ThisFn>(kAppFrame);
const auto KbPoll = reinterpret_cast<PollFn>(kKbPoll);
const auto KbDown = reinterpret_cast<DownFn>(kKbDown);
// Lua 5.1 in the exe (/Gr = __fastcall), found 07/12: lua_pcall 0xA680E0 (calls luaD_pcall 0xA696F0 with f_call
// 0xA680D0, ret 8), luaL_loadbuffer 0xA6A160 (lua_load 0xA681F0 with getS 0xA6A140, ret 8), lua_tolstring 0xA67810 (ret 4)
using LoadBufferFn = int(__fastcall*)(lua::State*, const char*, size_t, const char*);
using PcallFn = int(__fastcall*)(lua::State*, int, int, int);
using ToLStringFn = const char*(__fastcall*)(lua::State*, int, size_t*);
const auto LoadBuffer = reinterpret_cast<LoadBufferFn>(0xA6A160);
const auto Pcall = reinterpret_cast<PcallFn>(kLuaPcall);
const auto ToLString = reinterpret_cast<ToLStringFn>(0xA67810);

// ---------------------------------------------------------------- settings
struct Cfg {
    bool on, pressStart, anyKey, commands;
    char mission[96];
    int unit, unitCount, equipment, unitDelayMs;
    char luaFile[MAX_PATH];
    char base[96];
    int holdMs, gapMs;
    bool traceLoad;       // R5 trace from the moment the mission is chosen (loading screen, worker 0xB33C20)
    char speedReq[16];    // speed to set once the mission runs ("4", "max"): starting at x4 hung the title video (07/12)
} c;

// ---------------------------------------------------------------- state (game thread unless noted)
// L 11/12 (crash 00:42 login / 01:20 startup, user config): g_cs was initialized only in Install(), which main.cpp runs only
// with [autostart] or [status] enabled; settings.cpp CompPrintAll (BSPCHECK dll_*, every component report) calls
// GetSnapshot() in every config -> EnterCriticalSection on an uninitialized section -> ntdll heap corruption. Now a
// static initializer creates it before any thread runs, in every config.
CRITICAL_SECTION g_cs;
struct CsInit { CsInit() { InitializeCriticalSection(&g_cs); } } g_csInit;
Snapshot g_snap;                 // under g_cs
DWORD g_gameThread;
int g_lastState = -1;
uint32_t g_stateFrames;          // frames in the current state
bool g_anyKeyDone, g_missionStarted;
std::string g_missionReq;        // mission to start (ini or command)
lua::State* g_L;                 // mission Lua main state (only while state 0Dh)
lua::State* g_rejected[32]; int g_nRejected, g_rejLogged;
bool g_inLua;
DWORD g_enterTick, g_lastStatusLua, g_lastSelect, g_selectStart;
int g_unitPhase;                 // 0 none, 1 launch pending, 2 selecting, 3 done
bool g_luaFileDone;
bool g_statusLua = true;
DWORD g_lastLuaTick;              // BSPAUTO.Tick() every [autostart] lua_tick_ms
int g_luaTickMs = 100;
long g_excSeen;
// benchmark segment statistics (frame times between BSPAUTO.Tick() segment changes) -> bsp_bench.jsonl
struct Seg { std::string name; std::vector<float> ms; float gt0 = 0; DWORD t0 = 0; uint32_t clamped = 0, paused = 0; double f0 = 0; };
Seg g_seg;
bool g_segOn;
LARGE_INTEGER g_qpf, g_lastQ;
float g_frameMsAvg;          // [status] lua=0 / command "statuslua 0": no BSPAUTO.Status() calls
uint8_t g_inj[256];              // injected DirectInput key state (1 = down)
volatile long g_injAny;
char g_exeDir[MAX_PATH];

struct Cmd {
    enum Kind { Key, Click, Mouse, HoldShift, ReleaseShift, Wait, Lua, LuaFile, Mission, AnyKey, State, Launch, Id } kind;
    std::string arg;
    int a = 0, b = 0, d = -1;
    DWORD started = 0;
};
std::deque<Cmd> g_q;
uint32_t g_pendingId;

void QueueKeys(const std::string& seq);
void TraceStart(const std::string& name);
void SetStep(const char* fmt, ...) {
    char b[160];
    va_list v; va_start(v, fmt); _vsnprintf_s(b, sizeof b, _TRUNCATE, fmt, v); va_end(v);
    EnterCriticalSection(&g_cs); strcpy_s(g_snap.step, b); LeaveCriticalSection(&g_cs);
    Log("auto: %s", b);
}
void SetField(char* dst, size_t n, const char* s) {
    EnterCriticalSection(&g_cs); strncpy_s(dst, n, s, _TRUNCATE); LeaveCriticalSection(&g_cs);
}

uint8_t* Game() { return At<uint8_t*>(kGame); }
int GameState() { uint8_t* g = Game(); return Ptr(g) ? Field<int32_t>(g, 0x5D4) : -1; }

bool SafeStr(const void* strObj, char* out, size_t n) {   // native {int len; char* data}
    out[0] = 0;
    __try {
        const int len = *reinterpret_cast<const int*>(strObj);
        const char* d = *reinterpret_cast<char* const*>(reinterpret_cast<const uint8_t*>(strObj) + 4);
        if (len <= 0 || !Ptr(d)) return false;
        size_t k = 0;
        for (; k + 1 < n && k < static_cast<size_t>(len) && d[k]; ++k) out[k] = d[k];
        out[k] = 0;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { out[0] = 0; return false; }
}

// ---------------------------------------------------------------- mission tree
uint8_t* TreeScreen() {
    uint8_t* m = At<uint8_t*>(kMenuMgr);
    if (!Ptr(m)) return nullptr;
    uint8_t* s = Field<uint8_t*>(m, 0x5C);
    return Ptr(s) ? s : nullptr;
}
bool MenuReady() {
    uint8_t* s = TreeScreen();
    if (!s) return false;
    const uintptr_t b = Field<uintptr_t>(s, 0x18), e = Field<uintptr_t>(s, 0x1C);
    return b >= 0x10000 && e > b && Ptr(Field<void*>(At<uint8_t*>(kMenuMgr), 0x58));
}
bool IContains(const char* hay, const char* needle) {
    const size_t n = strlen(needle);
    for (const char* p = hay; *p; ++p) if (_strnicmp(p, needle, n) == 0) return true;
    return false;
}
// mission = MissionTree id ("TRN3"), text of the scene path ("usn_airtraining") or "group:index"
bool FindMission(const char* want, int& gOut, int& mOut, char* idOut, char* sceneOut) {
    uint8_t* s = TreeScreen();
    if (!s) return false;
    int wg = -1, wm = -1;
    if (sscanf_s(want, "%d:%d", &wg, &wm) != 2) wg = wm = -1;
    const uintptr_t gb = Field<uintptr_t>(s, 0x18), ge = Field<uintptr_t>(s, 0x1C);
    const int ng = static_cast<int>((ge - gb) / kGroupStride);
    int found = 0;
    for (int g = 0; g < ng; ++g) {
        auto* grp = reinterpret_cast<uint8_t*>(gb + g * kGroupStride);
        const uintptr_t rb = Field<uintptr_t>(grp, 0x28), re = Field<uintptr_t>(grp, 0x2C);
        if (rb < 0x10000 || re < rb) continue;
        const int nr = static_cast<int>((re - rb) / kRecordStride);
        for (int m = 0; m < nr; ++m) {
            auto* rec = reinterpret_cast<uint8_t*>(rb + m * kRecordStride);
            char id[32], scene[160];
            SafeStr(rec, id, sizeof id);
            SafeStr(rec + 0x20, scene, sizeof scene);
            bool hit = wg >= 0 ? (g == wg && m == wm) : (_stricmp(id, want) == 0 || (want[0] && IContains(scene, want)));
            if (hit && !found) {
                gOut = g; mOut = m; strcpy_s(idOut, 32, id); strcpy_s(sceneOut, 160, scene);
                found = 1;
            }
        }
    }
    return found != 0;
}
void LogTree() {   // once: what the menu offers (ids + scenes), so tests can name a mission
    uint8_t* s = TreeScreen();
    if (!s) return;
    const uintptr_t gb = Field<uintptr_t>(s, 0x18), ge = Field<uintptr_t>(s, 0x1C);
    const int ng = static_cast<int>((ge - gb) / kGroupStride);
    char path[MAX_PATH];
    sprintf_s(path, "%sbsp_missions.txt", g_exeDir);
    FILE* f = nullptr;
    if (fopen_s(&f, path, "wb") || !f) return;
    for (int g = 0; g < ng; ++g) {
        auto* grp = reinterpret_cast<uint8_t*>(gb + g * kGroupStride);
        const uintptr_t rb = Field<uintptr_t>(grp, 0x28), re = Field<uintptr_t>(grp, 0x2C);
        if (rb < 0x10000 || re < rb) continue;
        const int nr = static_cast<int>((re - rb) / kRecordStride);
        for (int m = 0; m < nr; ++m) {
            auto* rec = reinterpret_cast<uint8_t*>(rb + m * kRecordStride);
            char id[32], name[96], scene[160];
            SafeStr(rec, id, sizeof id); SafeStr(rec + 8, name, sizeof name); SafeStr(rec + 0x20, scene, sizeof scene);
            fprintf(f, "%d:%d\t%s\t%s\t%s\r\n", g, m, id, name, scene);
        }
    }
    fclose(f);
}
bool StartMission(const char* want) {
    int g, m; char id[32], scene[160];
    if (!FindMission(want, g, m, id, scene)) { SetStep("mission '%s' not in the mission tree (see bsp_missions.txt)", want); return false; }
    At<int32_t>(kSelGroup) = g;
    At<int32_t>(kSelMission) = m;
    SetStep("start mission %s (%d:%d) %s", id, g, m, scene);
    ultra::loadprof::Begin(id);
    if (c.traceLoad) { std::string n = "bench_loading_"; n += id; TraceStart(n); }
    StartSelected(Field<void*>(At<uint8_t*>(kMenuMgr), 0x58));   // ECX = main-menu screen (dead in the callee)
    return true;
}

// ---------------------------------------------------------------- Lua (only inside our lua_pcall hook, game thread)
const char kHelper[] = R"LUA(
BSPAUTO = BSPAUTO or {}
function BSPAUTO.Status()
  local ok, s = pcall(function()
    local u = GetSelectedUnit()
    if not u then return "none" end
    local c = u.Class or {}
    local x, y, z = 0, 0, 0
    local okp, p = pcall(GetPosition, u)
    if okp and type(p) == "table" then x = p.x or p[1] or 0; y = p.y or p[2] or 0; z = p.z or p[3] or 0 end
    return string.format("%s|%s|%s|%s|%.1f|%.1f|%.1f|%s", tostring(u.Name), tostring(c.ID), tostring(c.Name),
      tostring(c.Type), x, y, z, tostring(u.Dead))
  end)
  if ok then return s end
  return "err|" .. tostring(s)
end
local function isBase(u)   -- commandhelpers.lua 2850: airbases are AirField or MotherShip
  return type(u) == "table" and not u.Dead and type(u.Class) == "table" and (u.Class.Type == "AirField" or u.Class.Type == "MotherShip")
end
function BSPAUTO.FindBase(name)
  if name and name ~= "" then
    local e = FindEntity(name)
    if isBase(e) then return e end
    return nil, "base '" .. name .. "' not found or not AirField/MotherShip"
  end
  local u = GetSelectedUnit()
  if isBase(u) then return u end
  for _, k in ipairs({"AF", "Airfield", "AirField", "CV", "Carrier", "PlayerCarrier", "PlayerUnit"}) do
    if isBase(Mission[k]) then return Mission[k] end
  end
  return nil, "no airbase: selected " .. tostring(u and u.Name) .. " type " .. tostring(u and u.Class and u.Class.Type) .. " (set base=)"
end
function BSPAUTO.Launch(cls, n, eq, name)
  local base, err = BSPAUTO.FindBase(name)
  if not base then return "fail: " .. err end
  local idx
  if eq and eq >= 0 then idx = LaunchSquadron(base, cls, n, eq) else idx = LaunchSquadron(base, cls, n) end
  if idx == nil then return "LaunchSquadron gave nil (base " .. tostring(base.Name) .. ")" end
  BSPAUTO.base = base; BSPAUTO.slot = idx; BSPAUTO.sq = nil
  return "launched class " .. tostring(cls) .. " slot " .. tostring(idx) .. " from " .. tostring(base.Name)
end
function BSPAUTO.Select()
  local sq = BSPAUTO.sq
  if not sq and BSPAUTO.base then
    local slots = GetProperty(BSPAUTO.base, "slots")
    local s = slots and slots[BSPAUTO.slot]
    if s and s.squadron ~= nil then sq = thisTable[tostring(s.squadron)]; BSPAUTO.sq = sq end
  end
  if not sq then return "waiting: no squadron yet" end
  if sq.Dead then return "fail: squadron dead" end
  local u = GetSelectedUnit()
  if u and (u == sq or (u.ID ~= nil and u.ID == sq.ID)) then return "ok " .. tostring(sq.Name) end
  SetSelectedUnit(sq)
  return "waiting: SetSelectedUnit(" .. tostring(sq.Name) .. ")"
end
return "helper ok"
)LUA";

// runs `code` (a chunk) and copies its first result as text; never raises
bool RunLua(lua::State* L, const char* code, size_t len, const char* name, char* out, size_t outN) {
    out[0] = 0;
    const int top = lua::gettop(L);
    g_inLua = true;
    int r = LoadBuffer(L, code, len, name);
    if (r == 0) r = Pcall(L, 0, 1, 0);
    g_inLua = false;
    if (lua::gettop(L) > top) {
        const int t = lua::type(L, -1);
        if (t == lua::kString || t == lua::kNumber) {
            size_t n = 0;
            const char* s = ToLString(L, -1, &n);
            if (s) strncpy_s(out, outN, s, _TRUNCATE);
        } else if (t == lua::kBoolean || t == lua::kNil) {
            strcpy_s(out, outN, t == lua::kNil ? "nil" : "bool");
        }
    }
    lua::settop(L, top);
    return r == 0;
}
bool RunLua(lua::State* L, const char* code, char* out, size_t outN) { return RunLua(L, code, strlen(code), "=bspauto", out, outN); }

bool IsMainThread(lua::State* L) {   // L->l_G at +10h, global_State.mainthread at +70h (Lua 5.1 layout; l_G+40h/+44h
    __try {                         // GCthreshold/totalbytes checked in lua_tolstring 0xA67848)
        uint8_t* g = Field<uint8_t*>(L, 0x10);
        return Ptr(g) && Field<lua::State*>(g, 0x70) == L;
    } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

void TryCapture(lua::State* L) {
    for (int i = 0; i < g_nRejected && i < 32; ++i) if (g_rejected[i] == L) return;
    char out[64] = "";
    if (IsMainThread(L) && RunLua(L, "return type(Mission)=='table' and type(GetSelectedUnit)=='function' and type(LaunchSquadron)=='function' and 'yes' or 'no'", out, sizeof out) &&
        strcmp(out, "yes") == 0 && RunLua(L, kHelper, sizeof kHelper - 1, "=bspauto_helper", out, sizeof out)) {
        g_L = L;
        EnterCriticalSection(&g_cs); g_snap.luaCaptured = true; LeaveCriticalSection(&g_cs);
        Log("auto: mission Lua state %p (%s)", static_cast<void*>(L), out);
        return;
    }
    g_rejected[g_nRejected++ & 31] = L;
    if (g_rejLogged++ < 12) {
        Log("auto: Lua state %p skipped (main thread %d, check '%s')", static_cast<void*>(L), IsMainThread(L) ? 1 : 0, out);
    }
}

float GameDt() { uint8_t* g = Game(); return Ptr(g) ? Field<float>(g, 0x21F0) : 0; }
float GameTime() { uint8_t* clk = At<uint8_t*>(kFrameClock); return Ptr(clk) ? Field<float>(clk, 4) : 0; }
void SegClose() {
    if (!g_segOn) return;
    g_segOn = false;
    Seg& s = g_seg;
    const size_t n = s.ms.size();
    char line[1024];
    if (n < 2) { s.ms.clear(); return; }
    std::vector<float> v = s.ms;
    std::sort(v.begin(), v.end());
    double sum = 0; for (float x : v) sum += x;
    size_t worst = n / 100; if (worst < 1) worst = 1;   // "1% low" = fps over the slowest 1 % of the frames
    double worstSum = 0; for (size_t i = n - worst; i < n; ++i) worstSum += v[i];
    const double low1 = 1000.0 * worst / worstSum;
    size_t over33 = 0, over50 = 0;   // 11/12 auto-test: frames slower than 30 / 20 fps (big battles)
    for (float x : v) { over33 += x > 33.3f; over50 += x > 50.0f; }
    auto pct = [&](double p) { return v[(std::min)(n - 1, static_cast<size_t>(p * (n - 1) + 0.5))]; };
    PROCESS_MEMORY_COUNTERS_EX pm{}; pm.cb = sizeof pm;
    K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pm), sizeof pm);
    MEMORYSTATUSEX ms{}; ms.dwLength = sizeof ms; GlobalMemoryStatusEx(&ms);
    const double usedVa = (ms.ullTotalVirtual - ms.ullAvailVirtual) / 1048576.0;
    SYSTEMTIME t; GetLocalTime(&t);
    _snprintf_s(line, sizeof line, _TRUNCATE, "{\"time\": \"%02d:%02d:%02d\", \"seg\": \"%s\", \"frames\": %u, \"seconds\": %.2f, \"game_seconds\": %.2f, "
        "\"fps_avg\": %.2f, \"fps_1pct_low\": %.2f, \"ms_avg\": %.2f, \"ms_p50\": %.2f, \"ms_p95\": %.2f, \"ms_p99\": %.2f, \"ms_max\": %.2f, \"over33\": %u, \"over50\": %u, "
        "\"speed_start\": %.2f, \"speed_end\": %.2f, \"clamped_frames\": %u, \"paused_frames\": %u, \"private_mb\": %.0f, \"va_used_mb\": %.0f, \"exceptions\": %ld}\r\n",
        t.wHour, t.wMinute, t.wSecond, s.name.c_str(), static_cast<unsigned>(n), (GetTickCount() - s.t0) / 1000.0, GameTime() - s.gt0,
        1000.0 * n / sum, low1, sum / n, pct(0.5), pct(0.95), pct(0.99), v.back(), static_cast<unsigned>(over33), static_cast<unsigned>(over50), s.f0, speed::Installed() ? speed::Factor() : 1.0,
        s.clamped, s.paused, pm.PrivateUsage / 1048576.0, usedVa, ExceptionCount());
    char path[MAX_PATH];
    sprintf_s(path, "%sbsp_bench.jsonl", g_exeDir);
    FILE* f = nullptr;
    if (fopen_s(&f, path, "ab") == 0 && f) { fputs(line, f); fclose(f); }
    Log("auto: segment '%s' %u frames, %.1f fps avg, 1%% low %.1f", s.name.c_str(), static_cast<unsigned>(n), 1000.0 * n / sum, low1);
    s.ms.clear();
}
void SegOpen(const std::string& name) {
    g_seg.name = name; g_seg.ms.clear(); g_seg.ms.reserve(1 << 14);
    g_seg.gt0 = GameTime(); g_seg.t0 = GetTickCount(); g_seg.clamped = g_seg.paused = 0;
    g_seg.f0 = speed::Installed() ? speed::Factor() : 1.0;
    g_segOn = !name.empty();
}
// R5 trace / capture through the 64-bit host (DX11 session 07/12: F9 = Note("trace start"); the host needs [r4] trace=1).
// Without [r4] the note is dropped by r4shadow::Note itself (g_csInit false).
uint32_t g_traces;
void TraceStart(const std::string& name) {
    if (!IniInt("r4", "enabled", 0)) { Log("auto: trace '%s' skipped ([r4] off)", name.c_str()); return; }
    ++g_traces;
    r4shadow::Note("trace start");
    Log("auto: TRACE start '%s' (#%u, [r4] trace=%d trace_frames=%d)", name.c_str(), g_traces, IniInt("r4", "trace", 0), IniInt("r4", "trace_frames", 0));
    char path[MAX_PATH]; sprintf_s(path, "%sbsp_traces.txt", g_exeDir);
    FILE* f = nullptr;
    SYSTEMTIME t; GetLocalTime(&t);
    if (fopen_s(&f, path, "ab") == 0 && f) { fprintf(f, "%02d:%02d:%02d\t%s\r\n", t.wHour, t.wMinute, t.wSecond, name.c_str()); fclose(f); }
}
void Capture(const std::string& path) {
    if (!IniInt("r4", "enabled", 0)) { Log("auto: capture skipped ([r4] off)"); return; }
    r4shadow::Note(("capture " + path).c_str());
    Log("auto: capture %s", path.c_str());
}
void TraceStart(const std::string& name);
void TickResult(const char* r) {   // "seg=fleet;shot=3;done=0;msg=..."
    std::string s = r, seg; bool hasSeg = false;
    uint32_t shot = 0; bool hasShot = false, done = false;
    std::string msg;
    size_t p = 0;
    while (p < s.size()) {
        size_t q = s.find(';', p); if (q == std::string::npos) q = s.size();
        const std::string kv = s.substr(p, q - p); p = q + 1;
        const size_t e = kv.find('=');
        if (e == std::string::npos) continue;
        const std::string k = kv.substr(0, e), v = kv.substr(e + 1);
        if (k == "seg") { seg = v; hasSeg = true; }
        else if (k == "shot") { shot = static_cast<uint32_t>(atoi(v.c_str())); hasShot = true; }
        else if (k == "done") done = v == "1";
        else if (k == "msg") msg = v;
        else if (k == "trace" && !v.empty()) TraceStart(v);
        else if (k == "keys" && !v.empty()) QueueKeys(v);   // Lua asks for injected keys (Tab map, view keys)
        else if (k == "capture" && !v.empty()) Capture(v);
    }
    if (hasSeg && (seg != g_seg.name || (!g_segOn && !seg.empty()))) {
        SegClose();
        SegOpen(seg);
        if (!seg.empty()) Log("auto: segment '%s' starts", seg.c_str());
    }
    EnterCriticalSection(&g_cs);
    if (hasSeg) strncpy_s(g_snap.benchSeg, seg.c_str(), _TRUNCATE);
    if (hasShot) g_snap.benchShot = shot;
    if (done && !g_snap.benchDone) { g_snap.benchDone = true; }
    if (!msg.empty()) strncpy_s(g_snap.benchMsg, msg.c_str(), _TRUNCATE);
    LeaveCriticalSection(&g_cs);
    if (done) SegClose();
}

void LuaWork(lua::State* L) {
    const DWORD now = GetTickCount();
    char out[256];
    // status line for bsp_status.json
    if (g_statusLua && now - g_lastStatusLua >= 450) {
        g_lastStatusLua = now;
        RunLua(L, "return BSPAUTO.Status()", out, sizeof out);
        SetField(g_snap.unit, sizeof g_snap.unit, out);
    }
    // [autostart] unit=: launch from the selected base (airfield / carrier), then take control of it
    if (c.on && g_unitPhase == 1 && now - g_enterTick >= static_cast<DWORD>(c.unitDelayMs)) {
        char code[256];
        _snprintf_s(code, sizeof code, _TRUNCATE, "return BSPAUTO.Launch(%d,%d,%d,[[%s]])", c.unit, c.unitCount, c.equipment, c.base);
        RunLua(L, code, out, sizeof out);
        SetStep("unit %d: %s", c.unit, out);
        g_unitPhase = strncmp(out, "launched", 8) == 0 ? 2 : 3;
        g_selectStart = g_lastSelect = now;
    } else if (g_unitPhase == 2 && now - g_lastSelect >= 500) {
        g_lastSelect = now;
        RunLua(L, "return BSPAUTO.Select()", out, sizeof out);
        if (strncmp(out, "ok", 2) == 0) { SetStep("unit %d selected: %s", c.unit, out); g_unitPhase = 3; }
        else if (strncmp(out, "fail", 4) == 0 || now - g_selectStart > 90000) { SetStep("unit %d NOT selected: %s", c.unit, out); g_unitPhase = 3; }
    }
    // [autostart] lua= file, once per mission, after the unit step
    if (c.on && c.luaFile[0] && !g_luaFileDone && (g_unitPhase == 0 || g_unitPhase == 3) && now - g_enterTick >= static_cast<DWORD>(c.unitDelayMs)) {
        g_luaFileDone = true;
        Cmd f{Cmd::LuaFile, c.luaFile};
        g_q.push_front(f);
    }
    // BSPAUTO.Tick(): benchmark / bot runners (bench\bspbench.lua) report "seg=..;shot=..;done=..;msg=.."
    if (now - g_lastLuaTick >= static_cast<DWORD>(g_luaTickMs)) {
        g_lastLuaTick = now;
        RunLua(L, "if BSPAUTO and BSPAUTO.Tick then return BSPAUTO.Tick() end return ''", out, sizeof out);
        if (out[0]) TickResult(out);
    }
    // queued Lua commands
    if (!g_q.empty() && (g_q.front().kind == Cmd::Lua || g_q.front().kind == Cmd::LuaFile || g_q.front().kind == Cmd::Launch)) {
        Cmd& q = g_q.front();
        bool ok = true;
        if (q.kind == Cmd::Lua) ok = RunLua(L, q.arg.c_str(), out, sizeof out);
        else if (q.kind == Cmd::Launch) {
            char code[256];
            _snprintf_s(code, sizeof code, _TRUNCATE, "return BSPAUTO.Launch(%d,%d,%d,[[%s]])", q.a, q.b ? q.b : 1, q.d, q.arg.c_str());
            ok = RunLua(L, code, out, sizeof out) && strncmp(out, "launched", 8) == 0;
            c.unit = q.a; g_unitPhase = ok ? 2 : 3; g_selectStart = g_lastSelect = now;
        } else {
            char path[MAX_PATH];
            if (q.arg.size() > 1 && q.arg[1] == ':') strncpy_s(path, q.arg.c_str(), _TRUNCATE); else _snprintf_s(path, sizeof path, _TRUNCATE, "%s%s", g_exeDir, q.arg.c_str());
            FILE* f = nullptr;
            std::string src;
            if (fopen_s(&f, path, "rb") == 0 && f) {
                char buf[4096]; size_t n;
                while ((n = fread(buf, 1, sizeof buf, f)) > 0) src.append(buf, n);
                fclose(f);
                ok = RunLua(L, src.data(), src.size(), "=bspauto_file", out, sizeof out);
            } else { ok = false; _snprintf_s(out, sizeof out, _TRUNCATE, "cannot read %s", path); }
        }
        char res[256];
        _snprintf_s(res, sizeof res, _TRUNCATE, "%s: %s", ok ? "ok" : "ERROR", out);   // out alone can be 255 chars (0xC0000409 07/12 23:42, L session)
        SetField(g_snap.luaLast, sizeof g_snap.luaLast, res);
        Log("auto: lua %.60s -> %s", q.arg.c_str(), res);
        g_q.pop_front();
    }
}

extern "C" void __cdecl OnPcall(lua::State* L) {
    if (g_inLua || GetCurrentThreadId() != g_gameThread || GameState() != 0x0D) return;
    if (L != g_L) {
        if (g_L) return;          // only the captured state does our work
        TryCapture(L);
        if (L != g_L) return;
    }
    LuaWork(L);
}
uintptr_t g_pcallBack = kLuaPcall + 9;
__declspec(naked) void PcallThunk() {
    __asm {
        push ecx
        push edx
        push ecx
        call OnPcall
        add esp, 4
        pop edx
        pop ecx
        push ebp            // the 9 bytes we replaced
        mov ebp, esp
        mov eax, [ebp + 0Ch]
        sub esp, 8
        jmp [g_pcallBack]
    }
}

// bsp_names.tsv identifies mouse poll 0xA9A180. Disassembly of the constructor
// at 0xA9A2EE shows the engine vtable 0xD5B8B0. Poll calls GetDeviceState
// (DI vtable +24h) at 0xA9A24C with 14h bytes at dev+214h (DIMOUSESTATE2).
// Overlay rgbButtons[0] before the engine updates button history at 0xA9A27B.
constexpr uintptr_t kMouseRead = 0xA9A249;
constexpr uint8_t kMouseReadOrig[] = {0x8B, 0x42, 0x24, 0xFF, 0xD0};
uintptr_t g_mouseBack = kMouseRead + sizeof kMouseReadOrig;
bool g_click, g_rclick, g_holdShift;
volatile LONG g_mouseDx, g_mouseDy, g_mousePending;   // 13/12 (auto-test: draw a route on the map): one relative move, taken by the next mouse poll
DWORD g_shiftStart, g_shiftMs;
// 09/12 (white panel B21, DX11): the game's DirectInput devices keep reading in the background, so on the main machine the
// user's own mouse drags (and keys) reached a game started by the pipeline: the GUI drew its drag-select box (guicursor)
// over 73 % of the screen. [auto] background_mute=1 (default, only when the autostart hooks are installed): while the
// game window is not the foreground window, the real mouse state and real keys read as idle; injected input still passes.
bool g_bgMute = true;
volatile LONG g_bgMasked;   // polls masked (mouse + keyboard)
bool GameInBackground() {
    if (ultra::entry::OwnHostWindow()) return !ultra::entry::HostActive();   // x64_s2s3_1312, mode s2: the player sees BSP.exe's window
    HWND f = GetForegroundWindow(); DWORD pid = 0;
    if (f) GetWindowThreadProcessId(f, &pid);
    return pid != GetCurrentProcessId();
}
void __cdecl MouseFilter(uint8_t* st) {   // st = DIMOUSESTATE2 (lX lY lZ, rgbButtons[8]) just filled by GetDeviceState
    if (!g_bgMute || !GameInBackground()) return;
    memset(st, 0, 20);
    if (InterlockedIncrement(&g_bgMasked) == 1) Log("auto: game window in the background: real mouse/keyboard input masked ([auto] background_mute=1)");
}
void __cdecl MouseInject(uint8_t* st) {   // after MouseFilter: only what the command file asked for
    if (g_click) st[0x0C] |= 0x80;
    if (g_rclick) st[0x0D] |= 0x80;
    if (g_mousePending) {
        *reinterpret_cast<LONG*>(st) += InterlockedExchange(&g_mouseDx, 0);
        *reinterpret_cast<LONG*>(st + 4) += InterlockedExchange(&g_mouseDy, 0);
        InterlockedExchange(&g_mousePending, 0);
    }
}
void MouseFilterInject(uint8_t* st) { MouseFilter(st); MouseInject(st); }
__declspec(naked) void MouseReadThunk() {
    __asm {
        mov eax, [edx+24h]
        call eax
        test eax, eax
        js finished
        pushad
        push edi
        call MouseFilter
        add esp, 4
        push edi
        call MouseInject
        add esp, 4
        popad
    finished:
        jmp [g_mouseBack]
    }
}

// 13/12 (auto-test: rclick / mouse had no effect on the laptops): with the game window in the background the device isn't
// acquired, so IDirectInputDevice8::Poll fails at 0xA9A21B and 0xA9A180 returns 0 BEFORE the read above is reached. Wrap the
// whole poll (engine vtable 0xD5B8B0 slot 4), as KbPollHook does: when it failed and something is injected, the state holds only
// the injected move / buttons, and the poll's own tail runs on it (0xA9A252..0xA9A27B: valid flag +210h, sums +228h / +22Ch /
// +230h, button history 0xA99E90). One more poll after the last injection feeds "all released".
constexpr uintptr_t kMouseVtPoll = 0xD5B8C0, kMousePoll = 0xA9A180;
bool g_mouseFed;
char __fastcall MousePollHook(void* dev, void*, float arg) {
    const char ok = reinterpret_cast<PollFn>(kMousePoll)(dev, arg);
    const bool want = g_click || g_rclick || g_mousePending;
    if (ok || (!want && !g_mouseFed)) { if (ok) g_mouseFed = false; return ok; }
    static bool s_logged;
    if (!s_logged) { s_logged = true; Log("auto: mouse not acquired (window in the background): injected clicks / moves are fed to the game's poll"); }
    g_mouseFed = want;
    auto* d = static_cast<uint8_t*>(dev);
    memset(d + 0x214, 0, 20);
    MouseInject(d + 0x214);
    d[0x210] = 1;
    for (int i = 0; i < 3; ++i) *reinterpret_cast<LONG*>(d + 0x228 + 4 * i) += *reinterpret_cast<LONG*>(d + 0x214 + 4 * i);
    reinterpret_cast<void(__thiscall*)(void*)>(0xA99E90)(dev);
    return 1;
}

// ---------------------------------------------------------------- DirectInput keyboard (injected keys)
bool Injected(int code) {
    return g_inj[code] || (code == 0x2A && g_holdShift);
}
char __fastcall KbDownHook(void* dev, void*, int code) {
    const char real = KbDown(dev, code);
    return (code >= 0 && code < 256 && Injected(code)) ? 1 : real;
}
// 12/12 (auto-test: win4060 title stuck 400 s on "press start: Enter", no "masked" line): which branch the keyboard poll
// takes is now counted and logged with every "press start" (fg = acquired in front, bg = acquired behind, na = not
// acquired, inj = polls that carried an injected key). 0 polls in total = the title is not polling the keyboard at all.
volatile LONG g_kbFg, g_kbBg, g_kbNa, g_kbInj;
char __fastcall KbPollHook(void* dev, void*, float arg) {
    const char ok = KbPoll(dev, arg);
    if (g_injAny) InterlockedIncrement(&g_kbInj);
    InterlockedIncrement(!ok ? &g_kbNa : (g_bgMute && GameInBackground()) ? &g_kbBg : &g_kbFg);
    if (ok && g_bgMute && GameInBackground()) {   // acquired in the background: keep only the injected keys (see MouseFilter)
        auto* d = static_cast<uint8_t*>(dev);
        for (int i = 0; i < 256; ++i) d[0x0C + i] = Injected(i) ? 1 : 0;
        InterlockedIncrement(&g_bgMasked);
        return ok;
    }
    if (ok) {
        // 11/12 (auto-test: title stuck 400 s on "press start: Enter", passes other times): acquired in the FOREGROUND, the
        // real poll filled the state buffer and injected keys only reached QueryDown (+20h). Code that reads the state buffer
        // itself (title Update 0x67CFB0) never saw them. OR them in; the poll already moved the old state to +10Ch, so an
        // edge shows as for a real key.
        if (g_injAny || g_holdShift) {
            auto* d = static_cast<uint8_t*>(dev);
            for (int i = 0; i < 256; ++i) if (Injected(i)) d[0x0C + i] = 1;
        }
        return ok;
    }
    if (!g_injAny && !g_holdShift) return ok;
    // device not acquired (window in the background): still feed the injected keys, as the poll's own loop at 0xA9A540
    auto* d = static_cast<uint8_t*>(dev);
    for (int i = 0; i < 256; ++i) {
        d[0x10C + i] = d[0x0C + i];
        d[0x0C + i] = Injected(i) ? 1 : 0;
    }
    return 1;
}

// WPN (native-logic, wpn.h SetExtraKeySource): its group keys 1/2/3 are read by virtual-key code; this answers "is the
// key with this VK injected" by mapping the VK to its scan code (= DIK code for these keys).
bool __cdecl WpnKey(int vk) {
    const UINT sc = MapVirtualKeyA(static_cast<UINT>(vk), MAPVK_VK_TO_VSC);
    return sc > 0 && sc < 256 && Injected(sc);
}

struct KeyName { const char* n; uint8_t dik; };
const KeyName kKeys[] = {
    {"Esc", 0x01}, {"1", 0x02}, {"2", 0x03}, {"3", 0x04}, {"4", 0x05}, {"5", 0x06}, {"6", 0x07}, {"7", 0x08}, {"8", 0x09},
    {"9", 0x0A}, {"0", 0x0B}, {"Back", 0x0E}, {"Backspace", 0x0E}, {"Tab", 0x0F}, {"Q", 0x10}, {"W", 0x11}, {"E", 0x12},
    {"R", 0x13}, {"T", 0x14}, {"Y", 0x15}, {"U", 0x16}, {"I", 0x17}, {"O", 0x18}, {"P", 0x19}, {"Enter", 0x1C},
    {"Ctrl", 0x1D}, {"LCtrl", 0x1D}, {"A", 0x1E}, {"S", 0x1F}, {"D", 0x20}, {"F", 0x21}, {"G", 0x22}, {"H", 0x23},
    {"J", 0x24}, {"K", 0x25}, {"L", 0x26}, {"Shift", 0x2A}, {"LShift", 0x2A}, {"Z", 0x2C}, {"X", 0x2D}, {"C", 0x2E},
    {"V", 0x2F}, {"B", 0x30}, {"N", 0x31}, {"M", 0x32}, {"RShift", 0x36}, {"Alt", 0x38}, {"Space", 0x39}, {"F1", 0x3B},
    {"F2", 0x3C}, {"F3", 0x3D}, {"F4", 0x3E}, {"F5", 0x3F}, {"F6", 0x40}, {"F7", 0x41}, {"F8", 0x42}, {"F9", 0x43},
    {"F10", 0x44}, {"F11", 0x57}, {"F12", 0x58}, {"NumEnter", 0x9C}, {"RCtrl", 0x9D}, {"Home", 0xC7}, {"Up", 0xC8},
    {"PgUp", 0xC9}, {"Left", 0xCB}, {"Right", 0xCD}, {"End", 0xCF}, {"Down", 0xD0}, {"PgDn", 0xD1}, {"Insert", 0xD2},
    {"Delete", 0xD3},
};
int KeyCode(const std::string& s) {
    for (const auto& k : kKeys) if (_stricmp(k.n, s.c_str()) == 0) return k.dik;
    if (s.size() > 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) return static_cast<int>(strtol(s.c_str() + 2, nullptr, 16)) & 0xFF;
    return -1;
}

// ---------------------------------------------------------------- command file bsp_cmd.txt
std::string Trim(std::string s) {
    while (!s.empty() && (s.back() == '\r' || s.back() == '\n' || s.back() == ' ' || s.back() == '\t')) s.pop_back();
    size_t i = 0;
    while (i < s.size() && (s[i] == ' ' || s[i] == '\t')) ++i;
    return s.substr(i);
}
void QueueKeys(const std::string& seq) {   // "Enter,500,Down,hold:Shift:2000,w:300"
    size_t p = 0;
    while (p <= seq.size()) {
        size_t q = seq.find(',', p);
        if (q == std::string::npos) q = seq.size();
        std::string t = Trim(seq.substr(p, q - p));
        p = q + 1;
        if (t.empty()) continue;
        Cmd k{};
        if (t.rfind("w:", 0) == 0) { k.kind = Cmd::Wait; k.a = atoi(t.c_str() + 2); }
        else if (isdigit(static_cast<unsigned char>(t[0])) && t.size() > 1 && t.find_first_not_of("0123456789") == std::string::npos) { k.kind = Cmd::Wait; k.a = atoi(t.c_str()); }
        else {
            int hold = c.holdMs;
            if (t.rfind("hold:", 0) == 0) {
                const size_t c2 = t.find(':', 5);
                hold = c2 == std::string::npos ? c.holdMs : atoi(t.c_str() + c2 + 1);
                t = t.substr(5, c2 == std::string::npos ? std::string::npos : c2 - 5);
            }
            const int code = KeyCode(t);
            if (code < 0) { Log("auto: unknown key '%s'", t.c_str()); continue; }
            k.kind = Cmd::Key; k.a = code; k.b = hold; k.arg = t;
            g_q.push_back(k);
            k = Cmd{}; k.kind = Cmd::Wait; k.a = c.gapMs;
        }
        g_q.push_back(k);
    }
}
void ReadCommandFile() {
    char path[MAX_PATH];
    sprintf_s(path, "%sbsp_cmd.txt", g_exeDir);
    if (GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES) return;
    FILE* f = nullptr;
    if (fopen_s(&f, path, "rb") || !f) return;   // writer still has it open: next frame
    std::string all;
    char buf[4096]; size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0) all.append(buf, n);
    fclose(f);
    DeleteFileA(path);
    size_t p = 0;
    while (p < all.size()) {
        size_t q = all.find('\n', p);
        if (q == std::string::npos) q = all.size();
        std::string line = Trim(all.substr(p, q - p));
        p = q + 1;
        if (line.empty()) continue;
        Log("auto: cmd %.120s", line.c_str());
        const size_t sp = line.find(' ');
        const std::string verb = line.substr(0, sp), arg = sp == std::string::npos ? "" : Trim(line.substr(sp + 1));
        Cmd k{};
        k.arg = arg;
        if (verb == "#id") { k.kind = Cmd::Id; k.a = atoi(arg.c_str()); g_q.push_back(k); }
        else if (verb == "keys" || verb == "key") QueueKeys(arg);
        else if (verb == "mouse") {   // mouse <dx> <dy>: one relative move (counts, as the mouse reports them)
            if (sscanf_s(arg.c_str(), "%d %d", &k.a, &k.b) != 2) { Log("auto: invalid mouse move '%s'", arg.c_str()); continue; }
            k.kind = Cmd::Mouse; g_q.push_back(k);
        }
        else if (verb == "click" || verb == "rclick" || (verb == "hold" && arg.rfind("shift ", 0) == 0)) {
            k.kind = verb == "hold" ? Cmd::HoldShift : Cmd::Click; k.b = verb == "rclick";
            const std::string duration = k.kind == Cmd::Click ? (arg.empty() ? "120" : arg) : Trim(arg.substr(6));
            char* end;
            errno = 0;
            long ms = strtol(duration.c_str(), &end, 10);
            if (*end || ms <= 0 || errno == ERANGE || ms > INT_MAX) { Log("auto: invalid duration '%s'", duration.c_str()); continue; }
            k.a = static_cast<int>(ms);
            g_q.push_back(k);
        }
        else if (verb == "release" && arg == "shift") { k.kind = Cmd::ReleaseShift; g_q.push_back(k); }
        else if (verb == "wait") { k.kind = Cmd::Wait; k.a = atoi(arg.c_str()); g_q.push_back(k); }
        else if (verb == "lua") { k.kind = Cmd::Lua; g_q.push_back(k); }
        else if (verb == "luafile") { k.kind = Cmd::LuaFile; g_q.push_back(k); }
        else if (verb == "mission") { k.kind = Cmd::Mission; g_q.push_back(k); }
        else if (verb == "speed") { speed::Command(arg.c_str()); }
        else if (verb == "trace") { TraceStart(arg.empty() ? std::string("cmd") : arg); }
        else if (verb == "capture") { Capture(arg); }
        else if (verb == "statuslua") { g_statusLua = atoi(arg.c_str()) != 0; Log("auto: status Lua %s", g_statusLua ? "on" : "off"); }
        else if (verb == "anykey") { k.kind = Cmd::AnyKey; g_q.push_back(k); }
        else if (verb == "state") { k.kind = Cmd::State; k.a = static_cast<int>(strtol(arg.c_str(), nullptr, 0)); g_q.push_back(k); }
        else if (verb == "quit") { k.kind = Cmd::State; k.a = 0x13; g_q.push_back(k); }
        else if (verb == "launch") {   // launch <class> [count] [equipment] [base name]
            k.kind = Cmd::Launch; k.b = 1; int used = 0;
            sscanf_s(arg.c_str(), "%d %d %d %n", &k.a, &k.b, &k.d, &used);
            k.arg = used > 0 && used <= static_cast<int>(arg.size()) ? Trim(arg.substr(used)) : "";
            g_q.push_back(k);
        }
        else Log("auto: unknown command '%s'", verb.c_str());
    }
}
void RunQueue() {
    const DWORD now = GetTickCount();
    if (g_holdShift && now - g_shiftStart >= g_shiftMs) g_holdShift = false;
    if (g_q.empty() && g_pendingId) {   // the last item was a Lua command, finished inside OnPcall
        EnterCriticalSection(&g_cs); g_snap.cmdDone = g_pendingId; LeaveCriticalSection(&g_cs);
        g_pendingId = 0;
    }
    for (int guard = 0; guard < 16 && !g_q.empty(); ++guard) {
        Cmd& q = g_q.front();
        if (!q.started) q.started = now ? now : 1;
        switch (q.kind) {
        case Cmd::Click:
        {
            bool& down = q.b ? g_rclick : g_click;
            if (!down) { down = true; Log("auto: %sclick %d ms", q.b ? "r" : "", q.a); return; }
            if (now - q.started < static_cast<DWORD>(q.a)) return;
            down = false;
            g_q.pop_front();
            return;  // allow one released frame between queued clicks
        }
        case Cmd::Mouse:
            if (q.d < 0) {
                q.d = 1; g_mouseDx = q.a; g_mouseDy = q.b; InterlockedExchange(&g_mousePending, 1);
                Log("auto: mouse %d %d", q.a, q.b); return;
            }
            if (g_mousePending) {
                if (now - q.started < 1000) return;
                InterlockedExchange(&g_mousePending, 0); Log("auto: mouse move not taken in 1 s (mouse not acquired?)");
            }
            break;
        case Cmd::HoldShift:
            g_holdShift = true;
            g_shiftStart = now;
            g_shiftMs = static_cast<DWORD>(q.a);
            Log("auto: hold shift %d ms", q.a);
            break;
        case Cmd::ReleaseShift:
            g_holdShift = false;
            Log("auto: release shift");
            break;
        case Cmd::Key:
            if (!g_inj[q.a]) { g_inj[q.a] = 1; InterlockedExchange(&g_injAny, 1); }
            if (now - q.started < static_cast<DWORD>(q.b)) return;
            g_inj[q.a] = 0;
            { bool any = false; for (uint8_t v : g_inj) any |= v != 0; InterlockedExchange(&g_injAny, any ? 1 : 0); }
            SetField(g_snap.cmdLast, sizeof g_snap.cmdLast, ("key " + q.arg).c_str());
            break;
        case Cmd::Wait:
            if (now - q.started < static_cast<DWORD>(q.a)) return;
            break;
        case Cmd::Lua: case Cmd::LuaFile: case Cmd::Launch:
        {   // run by OnPcall (needs the mission's Lua state); here only the timeout
            const int s = GameState();
            const DWORD age = now - q.started;
            if (s == 0x0D && age < 60000) return;
            if (s != 0x0D && s != 4 && s != 5 && age < 180000) return;   // mission loading
            SetField(g_snap.luaLast, sizeof g_snap.luaLast, s == 0x0D ? "ERROR: mission Lua state not found in 60 s" : "ERROR: not in a mission");
            break;
        }
        case Cmd::Mission:
            if (!MenuReady() || (GameState() != 4 && GameState() != 5)) {
                if (now - q.started < 120000) return;
                SetStep("mission %s: menu not ready", q.arg.c_str());
                break;
            }
            StartMission(q.arg.c_str());
            g_missionStarted = true;
            break;
        case Cmd::AnyKey:
            if (GameState() == 0x0C) { SetStep("any key (command)"); EnterMission(Game()); }
            else if (now - q.started < 180000) return;   // still loading
            break;
        case Cmd::State:
            SetStep("request state %d", q.a);
            RequestState(Game(), q.a);
            break;
        case Cmd::Id:
            g_pendingId = static_cast<uint32_t>(q.a);
            break;
        }
        SetField(g_snap.cmdLast, sizeof g_snap.cmdLast, q.arg.c_str());
        g_q.pop_front();
        if (g_q.empty() && g_pendingId) {
            EnterCriticalSection(&g_cs); g_snap.cmdDone = g_pendingId; LeaveCriticalSection(&g_cs);
            g_pendingId = 0;
        }
    }
}

// ---------------------------------------------------------------- frame tick (game thread, after the app frame)
void Tick() {
    ultra::r4null::ReserveCrashStack();   // the thread that runs frames and Lua commands
    const int st = GameState();
    if (st != g_lastState) {
        Log("auto: game state %d -> %d", g_lastState, st);
        ultra::loadprof::State(st);
        if (st == 0x0C) g_anyKeyDone = false;
        if (st == 0x0D) {
            if (c.on && c.speedReq[0]) { SetStep("speed %s (mission running)", c.speedReq); speed::Command(c.speedReq); c.speedReq[0] = 0; }
            g_enterTick = GetTickCount();
            g_unitPhase = (c.on && c.unit > 0) ? 1 : 0;
            g_luaFileDone = false;
            ultra::heapcheck::Check("mission load done");
        }
        if (st != 0x0D) {
            g_L = nullptr; g_nRejected = 0;
            EnterCriticalSection(&g_cs); g_snap.luaCaptured = false; g_snap.unit[0] = 0; LeaveCriticalSection(&g_cs);
        }
        g_lastState = st;
        g_stateFrames = 0;
    }
    ++g_stateFrames;
    const bool ready = (st == 4 || st == 5) && MenuReady();
    if (c.on) {
        // press start: the title's FE_initial screen (title+40h) is up -> Enter, as a player. Its Update 0x67CFB0
        // reads the key and takes the signed-in (0x67CC60) or the offline branch (0x67D494) itself. Again every 4 s.
        if (c.pressStart && st == 2 && g_stateFrames >= 60 && g_q.empty()) {
            uint8_t* t = At<uint8_t*>(kTitle);
            static DWORD lastEnter;
            if (Ptr(t) && Ptr(Field<void*>(t, 0x40)) && GetTickCount() - lastEnter > 4000) {
                lastEnter = GetTickCount();
                SetStep("press start: Enter");
                Log("auto: press start: keyboard polls since last press: fg %ld bg %ld not-acquired %ld with-injected %ld; foreground window %s",
                    InterlockedExchange(&g_kbFg, 0), InterlockedExchange(&g_kbBg, 0), InterlockedExchange(&g_kbNa, 0),
                    InterlockedExchange(&g_kbInj, 0), GameInBackground() ? "another process" : "the game");
                QueueKeys("Enter");
            }
        }
        // straight into the mission
        if (ready && !g_missionStarted && !g_missionReq.empty() && g_stateFrames >= 30) {
            static bool logged;
            if (!logged) { logged = true; LogTree(); }
            g_missionStarted = true;
            StartMission(g_missionReq.c_str());
        }
        // "press any key"
        // 11/12 (auto-test: stuck at "any key (0x4DA6C0)" on WING_HINGEFIX, game_time 13.8 s): it was one-shot. If the game is
        // not ready to leave 0x0C yet, nothing tried again. Now retried every 2 s while the state stays 0x0C (logged).
        // DX11 11/12: a retry during a slow load would enter the mission twice (a fake crash). A load blocks the frame loop,
        // so retry only if >= 120 frames ticked since the last try (the any-key screen is running, nothing loading), max 3.
        static DWORD lastAnyKey; static int anyKeyTries; static uint64_t anyKeyFrame;
        if (c.anyKey && st == 0x0C && g_stateFrames >= 20 && (!g_anyKeyDone ||
            (anyKeyTries < 3 && GetTickCount() - lastAnyKey > 2000 && g_snap.frames - anyKeyFrame >= 120))) {
            anyKeyTries = g_anyKeyDone ? anyKeyTries + 1 : 1;
            g_anyKeyDone = true; lastAnyKey = GetTickCount(); anyKeyFrame = g_snap.frames;
            SetStep("any key (0x4DA6C0) try %d", anyKeyTries);
            if (anyKeyTries > 1) Log("auto: still in state 0x0C after %d s, EnterMission again (retry %d)", 2 * (anyKeyTries - 1), anyKeyTries);
            EnterMission(Game());
        }
        if (c.commands && (g_snap.frames & 7) == 0) ReadCommandFile();
        RunQueue();
    }
    if (ready) { static bool logged2; if (!logged2) { logged2 = true; LogTree(); } }
    // snapshot for status.cpp
    char id[32] = "";
    uint8_t* g = Game();
    if (Ptr(g) && st >= 0x0A) SafeStr(g + 0x2198, id, sizeof id);
    float gt = 0;
    uint8_t* clk = At<uint8_t*>(kFrameClock);
    if (Ptr(clk)) gt = Field<float>(clk, 4);
    uint8_t* x = At<uint8_t*>(kXenon);
    EnterCriticalSection(&g_cs);
    ++g_snap.frames;
    g_snap.lastFrameTick = GetTickCount();
    g_snap.state = st;
    g_snap.gameTime = gt;
    g_snap.menuReady = ready;
    g_snap.guiBusy = Ptr(x) && Field<uint8_t>(x, 0x3E8) != 0;
    strcpy_s(g_snap.missionId, id);
    g_snap.keysPending = static_cast<uint32_t>(g_q.size());
    g_snap.speedFactor = speed::Installed() ? speed::Factor() : 0;
    g_snap.speedMode = speed::Mode();
    g_snap.frameMs = g_frameMsAvg;
    g_snap.gameDt = (st == 0x0D) ? GameDt() : 0;
    LeaveCriticalSection(&g_cs);
}

void __fastcall FrameHook(void* app, void*) {
    AppFrame(app);
    if (!g_gameThread) { g_gameThread = GetCurrentThreadId(); QueryPerformanceFrequency(&g_qpf); QueryPerformanceCounter(&g_lastQ); }
    LARGE_INTEGER q; QueryPerformanceCounter(&q);   // our import: real time even with [speed]
    const double real = static_cast<double>(q.QuadPart - g_lastQ.QuadPart) / g_qpf.QuadPart;
    g_lastQ = q;
    g_frameMsAvg = g_frameMsAvg > 0 ? g_frameMsAvg * 0.9f + static_cast<float>(real * 1000) * 0.1f : static_cast<float>(real * 1000);
    speed::Tick(real);
    if (g_segOn && real > 0 && real < 5) {
        g_seg.ms.push_back(static_cast<float>(real * 1000));
        const float dt = GameDt();
        if (dt >= 0.0499f) ++g_seg.clamped;
        if (dt <= 0) ++g_seg.paused;
    }
    const long exc = ExceptionCount();
    if (exc != g_excSeen) { g_excSeen = exc; speed::Event("fatal exception seen", 10); }
    Tick();
}

char g_docs[MAX_PATH];
using SpecialFolderFn = BOOL(WINAPI*)(HWND, LPSTR, int, BOOL);
SpecialFolderFn g_originalSpecialFolder;

BOOL WINAPI SpecialHook(HWND owner, LPSTR path, int csidl, BOOL create) {
    const int id = csidl & ~0x8000;  // CSIDL_FLAG_CREATE
    if (!path || (id != 5 && id != 0x0C))
        return g_originalSpecialFolder(owner, path, csidl, create);

    strcpy_s(path, MAX_PATH, g_docs);
    static LONG calls;
    if (InterlockedIncrement(&calls) <= 4)
        Log("auto: SHGetSpecialFolderPathA(csidl %d) -> %s", csidl, path);
    return TRUE;
}

bool PatchDocsIat() {
    auto* base = reinterpret_cast<uint8_t*>(GetModuleHandleA(nullptr));
    auto* nt = reinterpret_cast<IMAGE_NT_HEADERS*>(base + reinterpret_cast<IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const auto& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (!dir.VirtualAddress) return false;
    for (auto* d = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + dir.VirtualAddress); d->Name; ++d) {
        if (!d->OriginalFirstThunk || _stricmp(reinterpret_cast<char*>(base + d->Name), "SHELL32.dll") != 0) continue;
        auto* names = reinterpret_cast<IMAGE_THUNK_DATA*>(base + d->OriginalFirstThunk);
        auto* iat = reinterpret_cast<IMAGE_THUNK_DATA*>(base + d->FirstThunk);
        for (; names->u1.AddressOfData; ++names, ++iat) {
            if (IMAGE_SNAP_BY_ORDINAL(names->u1.Ordinal)) continue;
            auto* entry = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base + names->u1.AddressOfData);
            if (strcmp(reinterpret_cast<char*>(entry->Name), "SHGetSpecialFolderPathA") != 0) continue;
            DWORD old;
            if (!VirtualProtect(&iat->u1.Function, sizeof iat->u1.Function, PAGE_READWRITE, &old)) return false;
            g_originalSpecialFolder = reinterpret_cast<SpecialFolderFn>(iat->u1.Function);
            iat->u1.Function = reinterpret_cast<DWORD>(&SpecialHook);
            VirtualProtect(&iat->u1.Function, sizeof iat->u1.Function, old, &old);
            return true;
        }
    }
    return false;
}

bool PatchPtr(const char* name, uintptr_t slot, uintptr_t expect, const void* hook) {
    auto* p = reinterpret_cast<uintptr_t*>(slot);
    if (*p != expect) { Log("auto: %s: slot %08X holds %08X, not %08X - not hooked", name, slot, *p, expect); return false; }
    DWORD old;
    if (!VirtualProtect(p, 4, PAGE_READWRITE, &old)) return false;
    *p = reinterpret_cast<uintptr_t>(hook);
    VirtualProtect(p, 4, old, &old);
    Log("auto: %s: slot %08X -> %08X", name, slot, reinterpret_cast<uintptr_t>(hook));
    return true;
}
}  // namespace

void GetSnapshot(Snapshot& out) {
    EnterCriticalSection(&g_cs);
    out = g_snap;
    LeaveCriticalSection(&g_cs);
}
bool Enabled() { return c.on; }
void StartStatus();   // status.cpp

void Install() {
    GetModuleFileNameA(nullptr, g_exeDir, MAX_PATH);
    if (char* s = strrchr(g_exeDir, '\\')) s[1] = 0;
    char ini[MAX_PATH];
    sprintf_s(ini, "%sbsp_ultra.ini", g_exeDir);
    c.on = IniInt("autostart", "enabled", 0) != 0;
    IniString("autostart", "docs", "", g_docs, MAX_PATH);
    if (g_docs[0]) {
        CreateDirectoryA(g_docs, nullptr);
        const bool ok = PatchDocsIat();
        Log("auto: My Documents -> %s (%s)", g_docs, ok ? "IAT patched" : "SHGetSpecialFolderPathA NOT in the IAT");
    }
    c.pressStart = IniInt("autostart", "press_start", 1) != 0;
    c.anyKey = IniInt("autostart", "any_key", 1) != 0;
    c.commands = IniInt("autostart", "commands", 1) != 0;
    GetPrivateProfileStringA("autostart", "mission", "", c.mission, sizeof c.mission, ini);
    GetPrivateProfileStringA("autostart", "lua", "", c.luaFile, sizeof c.luaFile, ini);
    c.unit = IniInt("autostart", "unit", 0);
    c.unitCount = IniInt("autostart", "unit_count", 1);
    c.equipment = IniInt("autostart", "equipment", -1);
    c.unitDelayMs = IniInt("autostart", "unit_delay_ms", 3000);
    g_statusLua = IniInt("status", "lua", 1) != 0;
    g_luaTickMs = IniInt("autostart", "lua_tick_ms", 100);
    GetPrivateProfileStringA("autostart", "base", "", c.base, sizeof c.base, ini);
    c.holdMs = IniInt("autostart", "key_hold_ms", 120);
    c.gapMs = IniInt("autostart", "key_gap_ms", 250);
    g_missionReq = c.mission;
    // a one-shot request file overrides the ini mission (bspauto.ps1 Start-Game -Mission writes it)
    // Armed only by that file (or persist=1): a game started the usual way by another session keeps its normal menus
    // even when the ini still says enabled=1.
    char req[MAX_PATH];
    sprintf_s(req, "%sbsp_autostart.txt", g_exeDir);
    const bool armed = GetFileAttributesA(req) != INVALID_FILE_ATTRIBUTES || IniInt("autostart", "persist", 0) != 0;
    if (!armed) c.on = false;
    if (FILE* f = nullptr; fopen_s(&f, req, "rb") == 0 && f) {
        char line[256] = "";
        while (fgets(line, sizeof line, f)) {
            std::string l = Trim(line);
            if (l.rfind("mission=", 0) == 0) g_missionReq = l.substr(8);
            else if (l.rfind("unit=", 0) == 0) c.unit = atoi(l.c_str() + 5);
            else if (l.rfind("unit_count=", 0) == 0) c.unitCount = atoi(l.c_str() + 11);
            else if (l.rfind("equipment=", 0) == 0) c.equipment = atoi(l.c_str() + 10);
            else if (l.rfind("lua=", 0) == 0) strcpy_s(c.luaFile, l.substr(4).c_str());
            else if (l.rfind("base=", 0) == 0) strcpy_s(c.base, l.substr(5).c_str());
            else if (l.rfind("trace_load=", 0) == 0) c.traceLoad = atoi(l.c_str() + 11) != 0;
            else if (l.rfind("speed=", 0) == 0) strncpy_s(c.speedReq, l.substr(6).c_str(), _TRUNCATE);
        }
        fclose(f);
        DeleteFileA(req);
    }
    Log("auto: autostart %s (mission '%s' unit %d count %d equipment %d lua '%s' press_start %d any_key %d commands %d)",
        c.on ? "ON" : "off", g_missionReq.c_str(), c.unit, c.unitCount, c.equipment, c.luaFile, c.pressStart, c.anyKey, c.commands);
    PatchPtr("app frame", kAppVtFrame, kAppFrame, reinterpret_cast<const void*>(&FrameHook));
    HookJmp("auto lua_pcall", kLuaPcall, kLuaPcallOrig, sizeof kLuaPcallOrig, reinterpret_cast<const void*>(&PcallThunk));
    if (c.on) {
        g_bgMute = IniInt("auto", "background_mute", 1) != 0;
        Log("auto: background_mute %d (real mouse/keys ignored while the game window is not in front)", g_bgMute ? 1 : 0);
        PatchPtr("DI keyboard poll", kKbVtPoll, kKbPoll, reinterpret_cast<const void*>(&KbPollHook));
        HookJmp("DI mouse read", kMouseRead, kMouseReadOrig, sizeof kMouseReadOrig, reinterpret_cast<const void*>(&MouseReadThunk));
        camport::SetMouseStateFilter(&MouseFilterInject);   // the hook above sits in the exe function, which our C++ poll no longer runs
        PatchPtr("DI mouse poll", kMouseVtPoll, kMousePoll, reinterpret_cast<const void*>(&MousePollHook));
        PatchPtr("DI keyboard down", kKbVtDown, kKbDown, reinterpret_cast<const void*>(&KbDownHook));
        if (IniInt("wpn", "enabled", 0)) wpn::SetExtraKeySource(&WpnKey);   // injected 1/2/3 reach WPN without focus
    }
    if (IniInt("status", "enabled", 0)) StartStatus();
}
}  // namespace ultra::bspauto
