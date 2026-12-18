// B4 lua_bindings_hot (claude2, 08/12/2026; review 09/12: +IsFormationFollower, PC53, missing-argument fix): the 20 getter bindings of include\bind_hot_core.h inside bsp_ultra.dll,
// with an in-game compare (shadow). Same scheme as MOD\migrate\lua\adapter32\lua_bind_feature.cpp (GameTime /
// GetPosition / GetRotation): the luaL_Reg entry {name, function} in .data is pointed at a thunk before the Lua states
// are made.
//   [luabindhot] enabled=1            (main.cpp: if (IniInt("luabindhot","enabled",0)) ultra::luabindhot::Install();)
//                mode=shadow          original binding, then the C++ version on the same arguments; every returned
//                                     value compared (number bits, bool, string bytes, same thisTable entry, new tables
//                                     field by field), C++ results popped again -> Lua sees the exe's results only
//                mode=native          C++ version only; falls back to the original when an argument is not what the
//                                     binding expects (non-table unit, nil Ptr, non-string name, thisTable missing)
//                mode=time            original only, timed
//                binds=all | comma list    report_s=20    log_diffs=20
// Every thunk is __fastcall (exe Lua is built /Gr) and raises no Lua error itself. Engine functions are called by
// address exactly as the exe binding calls them (they are getters; in shadow mode they run twice per call, like
// 0x414DB0 in GetPosition). CHƯA THỬ trong game. Test build only: ..\build_dll.ps1 (native-logic merges it).
#include "ultra.h"
#include "lua51.h"
#include "bind_hot_core.h"
#include <windows.h>
#include <intrin.h>
#include <cstdio>
#include <cstring>

namespace ultra::luabindhot {
namespace {
using lua::State;
using bindhot::u32;
// lapi.c addresses not in lua51.h (MOD\migrate\lua\adapter32\lua_exe_adapter.h, disassembly-checked 08/12)
const auto lremove = reinterpret_cast<void(__fastcall*)(State*, int)>(0xA67430);
const auto lsettable = reinterpret_cast<void(__fastcall*)(State*, int)>(0xA67E10);
const auto lrawget = reinterpret_cast<void(__fastcall*)(State*, int)>(0xA67CA0);
const auto lnext = reinterpret_cast<int(__fastcall*)(State*, int)>(0xA683A0);
const auto ltouserdata = reinterpret_cast<void*(__fastcall*)(State*, int)>(0xA67910);   // tag 2 -> p, tag 7 -> p+18h

enum Mode { kTime = 0, kShadow = 1, kNative = 2 };
int g_mode = kShadow, g_logDiffs = 20, g_reportMs = 20000;
uint32_t g_diffLogged;
uint32_t g_pc53;   // GetCameraState runs of the C++ version with precision control != PC24

// ---------------------------------------------------------------- the real host
struct NStr { u32 len; const char* p; };   // exe NativeString {length, buffer} (0x41E870 writes [+0] len, [+4] ptr)

struct RealH {
    State* L;
    int nargs;          // arguments of the call: in shadow mode the exe's results sit above them
    int t = 0;          // stack index of the result table (NewTable)
    bool fail = false;  // something the exe would have raised a Lua error for: caller restores the stack
    // arguments
    u32 ArgPtr(int k) {
        if (k >= nargs) { fail = true; return 0; }   // ArgsOk already refuses this
        lua::getfield(L, k + 1, "Ptr");
        const u32 p = reinterpret_cast<u32>(ltouserdata(L, -1));
        lua::settop(L, -2);
        return p;
    }
    double ArgNum(int k) { return k < nargs ? lua::tonumber(L, k + 1) : 0.0; }   // absent: lua_tonumber of "none"
    static bool Pc53() {
        unsigned short cw = 0;
        __asm fnstcw cw
        if (!(cw & 0x300)) return false;
        ++g_pc53;
        return true;
    }
    // memory
    static uint8_t U8(u32 a) { return *reinterpret_cast<const uint8_t*>(a); }
    static uint16_t U16(u32 a) { return *reinterpret_cast<const uint16_t*>(a); }
    static u32 U32(u32 a) { return *reinterpret_cast<const u32*>(a); }
    static float F32(u32 a) { return *reinterpret_cast<const float*>(a); }
    // engine
    static u32 CallThis(u32 fn, u32 ecx) { return reinterpret_cast<u32(__thiscall*)(void*)>(fn)(reinterpret_cast<void*>(ecx)); }
    static double CallThisF(u32 fn, u32 ecx) {   // ST0 -> float (fstp dword), as the exe binding stores it
        return reinterpret_cast<float(__thiscall*)(void*)>(fn)(reinterpret_cast<void*>(ecx));
    }
    static u32 CallFastDl0(u32 fn, u32 ecx) { return reinterpret_cast<u32(__fastcall*)(u32, u32)>(fn)(ecx, 0); }
    static void** Vt(u32 obj) { return *reinterpret_cast<void***>(obj); }
    static u32 VCall0(u32 obj, u32 off) { return reinterpret_cast<u32(__thiscall*)(void*)>(Vt(obj)[off / 4])(reinterpret_cast<void*>(obj)); }
    static u32 VCall1(u32 obj, u32 off, u32 a) {
        return reinterpret_cast<u32(__thiscall*)(void*, u32)>(Vt(obj)[off / 4])(reinterpret_cast<void*>(obj), a);
    }
    static void VCallBuf(u32 obj, u32 off, uint8_t* buf) {
        reinterpret_cast<void(__thiscall*)(void*, void*)>(Vt(obj)[off / 4])(reinterpret_cast<void*>(obj), buf);
    }
    static u32 CallThisBuf(u32 fn, const uint8_t* buf) { return reinterpret_cast<u32(__thiscall*)(const void*)>(fn)(buf); }
    static void CallVoid(u32 fn, u32 ecx) { reinterpret_cast<void(__thiscall*)(void*)>(fn)(reinterpret_cast<void*>(ecx)); }
    static void MatrixToEuler(u32 m, float r[3]) {
        reinterpret_cast<void(__fastcall*)(const void*, float*, float*, float*)>(bindhot::F_MatrixToEuler)(
            reinterpret_cast<const void*>(m), &r[0], &r[1], &r[2]);
    }
    u32 Listener(u32 fn, u32 mgr, int a, int b) {
        uint32_t la = 0, lb = 0;
        const char* sa = lua::tolstring(L, a + 1, &la);
        const char* sb = lua::tolstring(L, b + 1, &lb);
        NStr na{static_cast<u32>(std::strlen(sa)), sa}, nb{static_cast<u32>(std::strlen(sb)), sb};   // strlen: as 0x41E870
        return reinterpret_cast<u32(__thiscall*)(void*, NStr*, NStr*)>(fn)(reinterpret_cast<void*>(mgr), &na, &nb);
    }
    // results
    void PushBool(bool b) { lua::pushboolean(L, b ? 1 : 0); }
    void PushInt(int32_t i) { lua::pushnumber(L, static_cast<double>(i)); }
    void PushFloat(float f) { lua::pushnumber(L, static_cast<double>(f)); }
    void PushNil() { lua::pushnil(L); }
    void PushStr(u32 p) { lua::pushstring(L, reinterpret_cast<const char*>(p)); }   // NULL -> nil (Lua 5.1)
    void PushUnit(uint16_t id) {
        lua::getfield(L, lua::kGlobalsIndex, "thisTable");
        if (lua::type(L, -1) != lua::kTable) { fail = true; return; }   // exe: Lua error -> let the exe do it
        char buf[16];
        std::snprintf(buf, sizeof buf, "%d", static_cast<int>(id));
        lua::pushstring(L, buf);
        lua::gettable(L, -2);
        lremove(L, -2);
    }
    void NewTable() { lua::createtable(L, 0, 0); t = lua::gettop(L); }
    void SetIndexUnit(int32_t i, uint16_t id) {
        char buf[16];
        std::snprintf(buf, sizeof buf, "%d", static_cast<int>(id));
        lua::pushnumber(L, static_cast<double>(i));
        lua::pushstring(L, buf);
        lsettable(L, t);
    }
    void SetNewSub(const char* name) { lua::pushstring(L, name); lua::createtable(L, 0, 0); lsettable(L, t); }
    void SetXyz(int obj, const float v[3]) {
        static const char* k[3] = {"x", "y", "z"};
        for (int i = 0; i < 3; ++i) { lua::pushstring(L, k[i]); lua::pushnumber(L, v[i]); lsettable(L, obj); }
    }
    void SetVec(const char* name, const float v[3]) {
        if (!name) { SetXyz(t, v); return; }
        lua::pushstring(L, name);
        lua::gettable(L, t);
        SetXyz(lua::gettop(L), v);
        lua::settop(L, -2);
    }
    void SetNum(const char* name, float f) { lua::pushstring(L, name); lua::pushnumber(L, f); lsettable(L, t); }
};

// arguments the C++ version can take without the exe raising a Lua error / crashing first
enum Arg { aUnit, aUnit0, aNum, aOpt, aStr, aNone };
struct Bind {
    const char* name;
    uintptr_t entry, orig;
    lua::CFunction thunk;
    Arg a0, a1;
    bool on;
    uint32_t calls, cmp, diff, fallback;
    uint64_t origCyc, natCyc;
};
template <int I> int __fastcall Thunk(State* L);
#define B(n, e, f, a0, a1) {#n, e, f, &Thunk<bindhot::k##n>, a0, a1}
Bind g_b[bindhot::kCount] = {
    B(IsPlayerControlled, 0xE0BB20, 0x8A5EF0, aUnit, aNone),
    B(GetSelectedUnit, 0xE0C040, 0x8AB070, aNone, aNone),
    B(GetCameraState, 0xE0C5A0, 0x8BF6A0, aNone, aNone),
    B(IsReadyToSendPlanes, 0xE0B9B8, 0x895D20, aUnit, aNone),
    B(GetSquadronPlanes, 0xE0BD50, 0x89CC50, aUnit, aNone),
    B(TrulyDead, 0xE0BAB8, 0x899500, aUnit0, aNone),
    B(GetCrewLevel, 0xE0BF90, 0x8950D0, aUnit, aNone),
    B(GetFormationLeader, 0xE0BA38, 0x899AF0, aUnit, aNone),
    B(GetShipMaxSpeed, 0xE0BF00, 0x890BB0, aUnit, aNone),
    B(IsInvincible, 0xE0B998, 0x897CB0, aUnit, aNone),
    B(GetPlaneEquipment, 0xE0C560, 0x8BEA50, aUnit, aNone),
    B(GetSquadronPlane, 0xE0BD58, 0x89CFE0, aUnit, aNum),
    B(GetPrimaryTarget, 0xE0C700, 0x8A9460, aUnit, aNone),
    B(GetSquadronLanded, 0xE0BD60, 0x89CE60, aUnit, aNone),
    B(GetSquadFlyTime, 0xE0BB68, 0x8A5D60, aUnit, aNone),
    B(GetCatapultStock, 0xE0BB40, 0x892DE0, aUnit, aNone),
    B(Scoring_GetTotalMissionScore, 0xE0C3A8, 0x8B8FF0, aOpt, aNone),
    B(GetGuiName, 0xE0B980, 0x88DAA0, aUnit, aNone),
    B(IsListenerActive, 0xE0C7A0, 0x8C6BB0, aStr, aStr),
    B(IsFormationFollower, 0xE0BA30, 0x899980, aUnit, aNone),
};
#undef B

bool ArgOk(State* L, int idx, Arg a, int nargs) {
    // a unit / name argument the script did not pass: leave the call to the exe (index idx is then not an argument)
    if ((a == aUnit || a == aUnit0 || a == aStr) && idx > nargs) return false;
    switch (a) {
    case aUnit:
    case aUnit0: {
        if (lua::type(L, idx) != lua::kTable) return false;
        lua::getfield(L, idx, "Ptr");
        const bool ok = a == aUnit0 || ltouserdata(L, -1) != nullptr;
        lua::settop(L, -2);
        return ok;
    }
    case aStr: { const int t = lua::type(L, idx); return t == lua::kString || t == lua::kNumber; }
    default: return true;   // numbers: lua_tonumber of anything (0 when not a number), like the exe
    }
}
bool ArgsOk(State* L, const Bind& b, int nargs) { return ArgOk(L, 1, b.a0, nargs) && ArgOk(L, 2, b.a1, nargs); }

// run the C++ version; returns the number of results it pushed, or -1 (stack restored) when it bailed out
int RunCpp(State* L, int id, int nargs) {
    const int top0 = lua::gettop(L);
    RealH h{L, nargs};
    bindhot::Run(id, h);
    if (h.fail) { lua::settop(L, top0); return -1; }
    return lua::gettop(L) - top0;
}

// ---- compare one exe result with one C++ result (same depth rules as the exe can produce: tables of numbers/strings
// and one nested level)
bool SameBits(double a, double b) { return std::memcmp(&a, &b, sizeof a) == 0; }
bool Same(State* L, int i, int j, int depth) {
    const int ti = lua::type(L, i), tj = lua::type(L, j);
    if (ti != tj) return false;
    switch (ti) {
    case lua::kNil: return true;
    case lua::kNumber: return SameBits(lua::tonumber(L, i), lua::tonumber(L, j));
    case lua::kBoolean: return lua::toboolean(L, i) == lua::toboolean(L, j);
    case lua::kString: {
        uint32_t li = 0, lj = 0;
        const char* si = lua::tolstring(L, i, &li);
        const char* sj = lua::tolstring(L, j, &lj);
        return li == lj && std::memcmp(si, sj, li) == 0;
    }
    case lua::kTable: {
        if (lua::rawequal(L, i, j)) return true;
        if (depth >= 2) return false;
        int ni = 0, nj = 0;
        bool ok = true;
        lua::pushnil(L);
        while (lnext(L, i)) {                 // key -2, value -1
            ++ni;
            const int v = lua::gettop(L);
            lua::pushvalue(L, v - 1);         // key copy
            lrawget(L, j);                    // j[key]
            ok = ok && Same(L, v, v + 1, depth + 1);
            lua::settop(L, v - 1);            // keep key for next
            if (!ok) { lua::settop(L, v - 2); return false; }
        }
        lua::pushnil(L);
        while (lnext(L, j)) { ++nj; lua::settop(L, -2); }
        return ni == nj;
    }
    default: return lua::rawequal(L, i, j) != 0;
    }
}
const char* TypeName(int t) {
    static const char* n[] = {"nil", "bool", "lud", "num", "str", "table", "func", "ud", "thread"};
    return t >= 0 && t < 9 ? n[t] : "none";
}
void LogDiff(State* L, const Bind& b, int n, int m, int ro, int rc) {
    if (g_diffLogged >= static_cast<uint32_t>(g_logDiffs)) return;
    ++g_diffLogged;
    char s[256];
    int k = std::snprintf(s, sizeof s, "LUABINDHOT diff %s exe n=%d cpp n=%d", b.name, n, m);
    for (int i = 0; i < n && i < m && k < 200; ++i) {
        const int ti = lua::type(L, ro + i), tj = lua::type(L, rc + i);
        k += std::snprintf(s + k, sizeof s - k, " | %s/%s", TypeName(ti), TypeName(tj));
        if (ti == lua::kNumber && tj == lua::kNumber)
            k += std::snprintf(s + k, sizeof s - k, " %.17g/%.17g", lua::tonumber(L, ro + i), lua::tonumber(L, rc + i));
    }
    Log("%s", s);
}

uint64_t g_lastTsc, g_lastQpc, g_qpf;
ULONGLONG g_lastReport;
void Report() {
    const ULONGLONG now = GetTickCount64();
    if (now - g_lastReport < static_cast<ULONGLONG>(g_reportMs)) return;
    g_lastReport = now;
    LARGE_INTEGER q;
    QueryPerformanceCounter(&q);
    const uint64_t tsc = __rdtsc();
    const double mhz = (g_lastQpc && q.QuadPart > static_cast<LONGLONG>(g_lastQpc))
                           ? double(tsc - g_lastTsc) / (double(q.QuadPart - g_lastQpc) / double(g_qpf)) / 1e6 : 0.0;
    g_lastTsc = tsc; g_lastQpc = q.QuadPart;
    if (mhz <= 0) return;
    for (Bind& s : g_b) {
        if (!s.on || !s.calls) continue;
        const uint32_t natCalls = g_mode == kShadow ? s.cmp : s.calls - s.fallback;
        const uint32_t origCalls = g_mode == kNative ? s.fallback : s.calls;
        Log("LUABINDHOT %-28s mode=%d calls=%u orig=%.3f us/call native=%.3f us/call cmp=%u diff=%u fallback=%u", s.name,
            g_mode, s.calls, origCalls ? s.origCyc / mhz / origCalls : 0.0, natCalls ? s.natCyc / mhz / natCalls : 0.0,
            s.cmp, s.diff, s.fallback);
    }
    if (g_pc53) Log("LUABINDHOT GetCameraState C++ runs off PC24 (PC53 variant): %u", g_pc53);
}

int Call(int id, State* L) {
    Bind& b = g_b[id];
    ++b.calls;
    const lua::CFunction orig = reinterpret_cast<lua::CFunction>(b.orig);
    const int nargs = lua::gettop(L);   // before the exe pushes anything
    if (g_mode == kNative) {
        const uint64_t t0 = __rdtsc();
        if (ArgsOk(L, b, nargs)) {
            const int m = RunCpp(L, id, nargs);
            if (m >= 0) { b.natCyc += __rdtsc() - t0; Report(); return m; }
        }
        ++b.fallback;
        const uint64_t t1 = __rdtsc();
        const int n = orig(L);
        b.origCyc += __rdtsc() - t1;
        Report();
        return n;
    }
    const uint64_t t0 = __rdtsc();
    const int n = orig(L);
    const uint64_t t1 = __rdtsc();
    b.origCyc += t1 - t0;
    if (g_mode == kShadow) {
        // the exe results are the top n values; arguments below them are unchanged (tolstring may have turned a
        // number argument into a string in place, the same for both)
        const int top = lua::gettop(L);
        if (n >= 0 && n <= top && ArgsOk(L, b, nargs)) {
            const uint64_t t2 = __rdtsc();
            const int m = RunCpp(L, id, nargs);
            b.natCyc += __rdtsc() - t2;
            if (m < 0) ++b.fallback;
            else {
                ++b.cmp;
                bool ok = m == n;
                for (int i = 0; ok && i < n; ++i) ok = Same(L, top - n + 1 + i, top + 1 + i, 0);
                if (!ok) { ++b.diff; LogDiff(L, b, n, m, top - n + 1, top + 1); }
                lua::settop(L, top);
            }
        } else {
            ++b.fallback;
        }
    }
    Report();
    return n;
}
template <int I> int __fastcall Thunk(State* L) { return Call(I, L); }

bool Patch(Bind& s) {
    auto* ent = reinterpret_cast<uint32_t*>(s.entry);
    __try {
        if (std::strcmp(reinterpret_cast<const char*>(ent[0]), s.name) != 0 || ent[1] != s.orig) {
            Log("luabindhot: %s entry %08X does not match (name %08X func %08X): not patched", s.name, unsigned(s.entry),
                unsigned(ent[0]), unsigned(ent[1]));
            return false;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        Log("luabindhot: %s entry %08X unreadable", s.name, unsigned(s.entry));
        return false;
    }
    DWORD old;
    if (!VirtualProtect(ent + 1, 4, PAGE_READWRITE, &old)) return false;
    ent[1] = reinterpret_cast<uint32_t>(s.thunk);
    VirtualProtect(ent + 1, 4, old, &old);
    return true;
}

// COMP line (MOD\native\COMP_LINE.md, 09/12): reads the counters only (reporter thread / exit)
void Comp(CompStats& s) {
    long long calls = 0, cmp = 0, diff = 0, fb = 0;
    for (const Bind& b : g_b) {
        if (!b.on) continue;
        calls += b.calls; cmp += b.cmp; diff += b.diff; fb += b.fallback;
    }
    if (g_mode == kNative) { s.calls = calls - fb; s.fallback = fb; s.mode = "replace"; }   // fallback = ran the exe binding
    else { s.calls = cmp; s.mode = g_mode == kShadow ? "shadow" : "time"; }                 // pure shadow: fallback 0
    s.bad = diff;
}
}  // namespace

void Install() {
    static bool done;
    if (done) return;
    done = true;
    char mode[16], binds[600];
    IniString("luabindhot", "mode", "shadow", mode, sizeof mode);
    IniString("luabindhot", "binds", "all", binds, sizeof binds);
    g_mode = _stricmp(mode, "native") == 0 ? kNative : _stricmp(mode, "time") == 0 ? kTime : kShadow;
    g_logDiffs = IniInt("luabindhot", "log_diffs", 20);
    g_reportMs = IniInt("luabindhot", "report_s", 20) * 1000;
    LARGE_INTEGER f;
    QueryPerformanceFrequency(&f);
    g_qpf = f.QuadPart;
    const bool all = _stricmp(binds, "all") == 0;
    char list[610];
    wsprintfA(list, ",%s,", binds);
    int n = 0;
    for (Bind& s : g_b) {
        char key[48];
        wsprintfA(key, ",%s,", s.name);
        if (!all && !strstr(list, key)) continue;
        s.on = Patch(s);
        n += s.on;
    }
    Log("luabindhot: mode %s, %d binding(s) patched (%s)", g_mode == kNative ? "native" : g_mode == kTime ? "time" : "shadow",
        n, binds);
    CompRegister("luabindhot", g_mode == kNative ? "replace" : g_mode == kTime ? "time" : "shadow", &Comp);
}
}  // namespace ultra::luabindhot
