// effect_guard.cpp (L 12/12) - [exefix] fx_guard (default 1), fx_guard_id (default 724).
// User crash 12/12 01:34 (Midway, USN, Buffalo): pressing BOOST runs our AFTERBURN2 exe patch (0x60AF2B -> .ultra 0x122F940),
// which loads effect "Turbo_Jet_Flame" (Effects[724]) through 0x871BA0 at 0x122FC05. Its only preload is AB_PRELOAD (bullet
// 82 ExplUnderWaterArmorEfx, P-80 / F-15 .50 cal), so in a mission without those jets the template is not loaded; the engine
// fetch 0x8700E0 then takes its mid-mission load path and ends the process with exit(1).
// Fix (DX11 review of 91E05269: no stack scan, never touch the engine's own fetch path): only THAT call is redirected. The
// call at 0x122FC05 (E8 -> 0x871BA0) now goes to AbCall, which looks id 724 up in the effect manager's template map
// (manager = [0xF87664], the singleton 0x4C1650 returns; map = manager + 4: std::map header [map+4], root [head+4], key +0xC,
// is-nil +0x15, left +0, right +8 - the same walk as 0x86B650, read-only, SEH -> call as before).
//   loaded (or manager not there yet) -> jmp 0x871BA0 with the stack exactly as the patch left it (behaviour unchanged);
//   not loaded -> do what 0x871B50 does for a missing name: *handle = 0, eax = handle, ret 4 (handle = ecx = 0x1230100),
//                 log once, count. AFTERBURN2 already handles a 0 handle (no flame).
// Engine preloads (mission load: AB_PRELOAD on jet missions) never pass through here, so jets keep their flame.
// 22/12 (F7): Turbo_Jet_Flame is loaded with every mission by own/effects/kept_effects.h; AB_PRELOAD (bullet 82) is a borrow that
// tools/checks/kept_effects.py --fix takes out. This guard stays as the backstop for an exe patch that names a number nobody loaded.
#include "../ultra.h"
#include "../../shared/ipc/patched_spots.h"
#include <windows.h>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace ultra::fxguard {
namespace {
int g_id = 724;
volatile LONG g_refused, g_logged;

bool Loaded(int id) {   // read-only walk of the effect manager's std::map<int, template>
    __try {
        const uint8_t* mgr = *reinterpret_cast<const uint8_t* const*>(0xF87664);
        if (!mgr) return true;   // no manager yet: let the exe do what it always did
        const uint8_t* map = mgr + 4;
        const uint8_t* head = *reinterpret_cast<const uint8_t* const*>(map + 4);
        const uint8_t* node = *reinterpret_cast<const uint8_t* const*>(head + 4);   // root
        const uint8_t* best = head;
        for (int guard = 0; guard < 64 && !node[0x15]; ++guard) {
            if (*reinterpret_cast<const int*>(node + 0xC) < id) node = *reinterpret_cast<const uint8_t* const*>(node + 8);
            else { best = node; node = *reinterpret_cast<const uint8_t* const*>(node); }
        }
        return best != head && *reinterpret_cast<const int*>(best + 0xC) == id;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return true;
    }
}
}  // namespace

extern "C" int __stdcall AbAllow() {   // 1 = call 0x871BA0, 0 = skip (template not loaded in this mission)
    if (Loaded(g_id)) return 1;
    InterlockedIncrement(&g_refused);
    if (!InterlockedExchange(&g_logged, 1))
        Log("fxguard: effect %d (AFTERBURN2 Turbo_Jet_Flame) is not loaded in this mission: not created (no exit(1)); further refusals are only counted", g_id);
    return 0;
}

namespace {
__declspec(naked) void AbCall() {   // replaces `call 0x871BA0` at 0x122FC05: ecx = handle slot, edx = name, [esp+4] = flag
    __asm {
        push ecx
        push edx
        call AbAllow
        pop edx
        pop ecx
        test eax, eax
        jz refuse
        push 00871BA0h              // tail call: the stack is exactly the patch's call (ret addr 0x122FC0A, flag)
        ret
    refuse:
        mov dword ptr [ecx], 0      // 0x871B50's own "no effect" result
        mov eax, ecx                // 0x871BA0 returns the handle
        ret 4
    }
}
}  // namespace

// ---- [fxguard] test_boost_s (default 0 = off; test copies only): auto-test may not inject keys, so this holds BOOST for
// 2 s every N s of mission time. The plane's boost byte is [[esi + 0xB8] + 0x9F8] (what AFTERBURN2 at 0x122FA48 and the exe
// at 0x60AF31 read); it is set right before the exe's call to AFTERBURN2 at 0x60AF2B, which is redirected through BoostTap.
int g_testBoostMs;
// ---- [engine_fx] (L 12/12, user fast track v1): enabled (default 0), prop_boost_shake (default 0.02 per frame).
// PROP planes (class jet-engine count [[plane+0x538]+0x254] == 0, the test AFTERBURN2 uses) while BOOST is held get a light
// camera shake. DX11 review 33924FEE: (a) adding per frame made it FPS-dependent and piled up to the clamp -> now a FLOOR:
// camera+0x1C0 = max(current, prop_boost_shake clamped like the exe: cap +0x1C4, minimum +0x1C8) while boost was seen in the last 150 ms; (b) 0x60AF2B's thread is not proven
// to be the camera's -> BoostTap only publishes the request, OnPresent (device thread = main thread) applies it.
// Camera: the engine's own Camera_Shake path (Lua binding 0x8B8040 -> 0x42C3D0 thiscall(camera = [[0xE188A8]+0x1ED4],
// float add): camera+0x1C0 += add, clamped to the camera's max +0x1C8, decayed by the camera). Jets keep AFTERBURN2's flame.
// Propeller speed vs throttle is the engine's own Rotor table (planeglobals.lua, layer ENGINE_FX_1212). diag=1 logs the
// player plane's candidate throttle fields every 2 s for the jet-plume step (v2).
int g_efxOn, g_efxDiag;
float g_efxShake = 0.02f;
volatile LONG64 g_shakeUntil;   // GetTickCount64 deadline of the current prop-boost shake request

// ---- [engine_fx] jet_flame (default 1 when enabled; L 12/12 v3): the player jet's exhaust flame follows the throttle.
// OWN effects (no borrowed ids/fields): Effects[900..903] EFX_JetFlame_S/M/L/XL in autoload/zz_engine_fx.lua (layer
// ENGINE_FX_1212), particles/efx_jetflame_*.pes (plane_jetengine_ab.pes scaled 0.40/0.65/0.85/1.0).
// Registry preloader: the plane class loader's own effect load (call 0x870CD0 at 0x7D30C2, EngineFireEfx: ecx = out handle,
// edx = id, push flag; class-load time, where the engine itself loads effect templates) is wrapped: after the original
// call, each registry id that is not in the manager's map is loaded the same way and its handle (one reference) is kept.
// Throttle: [plane + 0x9F0] (what PlaneFxComponent_Step 0x7EB38E smooths), our own lag tau 1.5 s up / 2.0 s down.
// Bands: < 0.25 none, < 0.60 S, < 0.90 M, else L; BOOST ([plane+0x9F8]) = XL. A band must hold 300 ms (boost: at once).
// Display: AFTERBURN2 (.ultra 0x122F940) does the spawning at every jet point and the stop/release. Its two boost tests
// (cmp byte [edi+0x9F8],0 at 0x122FA30 / 0x122FA48) now read our flag g_flameOn, and its template slot [0x1230100] gets
// the band's template. A band change = flag off for one frame (AFTERBURN2 stops + releases its instances), then the new
// template + flag on. Its spawn counter [0x1230128] (disables AFTERBURN2 for good at 2000) is reduced by the instances
// we had it stop, so switching never uses it up.
int g_jetFlame;
constexpr int kFxIds[5] = {0, 900, 901, 902, 903};
const char* const kFxNames[5] = {"none", "EFX_JetFlame_S", "EFX_JetFlame_M", "EFX_JetFlame_L", "EFX_JetFlame_XL"};
void* g_fxTmpl[5];
extern "C" volatile uint8_t g_flameOn = 0;
int g_band, g_cand = -1;
ULONGLONG g_candSince, g_lastTick;
float g_thrS;
bool g_stopping;
LONG g_stopCount;

using FetchById = void*(__fastcall*)(void** out, int id, int flag);   // 0x870CD0, ret 4, returns out
// DX11 review 2728491A: a fetch of an id with no effect DEFINITION takes 0x8700E0's file-load path -> exit(1) at mission
// start (DLL and data layer out of step, or zz_engine_fx.lua loaded before effects.lua wiped Effects). So before any
// preload, each id must resolve by NAME through the engine's own name -> id lookup 0x871750, and its .pes must exist.
// 0x871750 is stdcall(const EngineName*): the key is the engine's 2-dword name {+0 non-zero when set, +4 const char*}
// (its map's lower_bound 0x4BF370 tests [key] != 0 and strcmp's [key+4] with node+0x10; caller 0x871B50 checks [key] != 0).
// E6DB4613 passed a bare char*: "JetF" (name bytes 4..7) was read as the string pointer -> caught AVs at exe+7F7ED0.
struct EngineName { uint32_t set; const char* str; };
using IdByName = int(__stdcall*)(const EngineName*);
bool g_fxDefined[5];
bool DefinitionOk(int i) {
    if (g_fxDefined[i]) return true;
    char path[MAX_PATH]; GetModuleFileNameA(nullptr, path, MAX_PATH);
    if (char* s = strrchr(path, 92)) s[1] = 0;
    static const char* const kPes[5] = {"", "efx_jetflame_s.pes", "efx_jetflame_m.pes", "efx_jetflame_l.pes", "efx_jetflame_xl.pes"};
    char f[MAX_PATH]; snprintf(f, sizeof f, "%sparticles\\%s", path, kPes[i]);
    if (GetFileAttributesA(f) == INVALID_FILE_ATTRIBUTES) return false;
    int id = -1;
    {   // DX11: 0x871750 builds the engine's name -> id map from Lua Effects ONCE ([0xF87678] != 0 once built); log whether
        // the engine built it before our first call (at class load all autoload files have run, so ours being first is fine)
        static volatile LONG once;
        if (!InterlockedExchange(&once, 1))
            Log("engine_fx registry: effect name map %s before our first lookup", *reinterpret_cast<volatile LONG*>(0xF87678) ? "already built by the engine" : "NOT built yet (our lookup builds it, at class load)");
    }
    const EngineName key{1u, kFxNames[i]};
    __try { id = reinterpret_cast<IdByName>(0x871750)(&key); } __except (EXCEPTION_EXECUTE_HANDLER) { id = -1; }
    g_fxDefined[i] = id == kFxIds[i];
    return g_fxDefined[i];
}
void RegistryPreload() {
    for (int i = 1; i < 5; ++i) {
        if (Loaded(kFxIds[i])) continue;
        if (!DefinitionOk(i)) {
            static volatile LONG logged[5];
            if (!InterlockedExchange(&logged[i], 1))
                Log("engine_fx registry: effect %d %s has no definition (layer ENGINE_FX_V3_1212 not installed?): NOT preloaded, that band shows no flame", kFxIds[i], kFxNames[i]);
            continue;
        }
        void* h = nullptr;
        __try { reinterpret_cast<FetchById>(0x870CD0)(&h, kFxIds[i], 1); } __except (EXCEPTION_EXECUTE_HANDLER) { h = nullptr; }
        if (h) g_fxTmpl[i] = h;   // keep the reference: the template stays for the mission
        Log("engine_fx registry: effect %d %s %s (template %p)", kFxIds[i], kFxNames[i], Loaded(kFxIds[i]) ? "preloaded" : "NOT loaded (zz_engine_fx.lua / .pes missing?)", h);
    }
}
void* __fastcall PreloadHook(void** out, int id, int flag) {   // replaces the call at 0x7D30C2
    void* r = reinterpret_cast<FetchById>(0x870CD0)(out, id, flag);
    if (g_jetFlame) RegistryPreload();
    return r;
}

// ---- [engine_fx] prop_air (default 1 when enabled; L 12/12 v3, user: "prop speed a gradient of throttle and airspeed"):
// PlaneFxComponent_Step computes the rotor target m_t = lerp(Idle, Max, engine power) and hands it to every rotor's StepRpm
// (vtable +0x10) in the loop at 0x7EB6D2 ([esp+0x1C] = target, comp = esi, plane = [comp+4]). Hooked right before the loop:
//   v = forward speed (PlaneFlight_ForwardSpeed 0x7D99C0 on plane+0xAB0), a = clamp(v / prop_vref, 0, 1.3)
//   m = max(m_t + prop_air_gain * a * (1 - m_t), prop_windmill * a)     (airspeed adds RPM, a dive windmills the prop)
//   BOOST ([plane+0x9F8]) -> m *= prop_boost_over (overspeed).   Engine off (rotor+9) still stops the rotor in StepRpm.
float g_vref = 100.0f, g_airGain = 0.25f, g_windmill = 0.6f, g_boostOver = 1.25f;
int g_propAir;
volatile DWORD g_tapThread;   // BoostTap's thread (the plane-update thread)
// DX11 review: 0x7D99C0 fills a lazy cache (obj+0x10C flag), so it is called ONLY in BoostTap, on the plane-update thread,
// for the player's plane; the rotor step (another thread in the E6DB4613 runs: rotor 12180 / 5848 vs plane 13308 / 25700)
// only reads the published value. Player-only by construction; a stale value (> 500 ms) turns the airspeed term off.
void* volatile g_airPlane;
volatile LONG g_airSpeedBits;
volatile ULONGLONG g_airAt;
void PublishAirspeed(uint8_t* plane, ULONGLONG now) {   // BoostTap only
    if (!g_propAir) return;
    using SpeedFn = float(__thiscall*)(void*);
    float v = 0.0f;
    __try { v = reinterpret_cast<SpeedFn>(0x7D99C0)(plane + 0xAB0); } __except (EXCEPTION_EXECUTE_HANDLER) { return; }
    if (!(v == v)) return;   // NaN
    InterlockedExchange(&g_airSpeedBits, std::bit_cast<LONG>(v));
    g_airPlane = plane;
    InterlockedExchange64(reinterpret_cast<volatile LONG64*>(&g_airAt), static_cast<LONG64>(now));
}
extern "C" void __stdcall RotorTarget(const uint8_t* comp, float* target) {
    if (g_efxDiag) { static volatile LONG once2; if (!InterlockedExchange(&once2, 1)) Log("engine_fx diag: RotorTarget thread %lu (BoostTap %lu; airspeed read on BoostTap's thread only)", GetCurrentThreadId(), g_tapThread); }
    __try {
        uint8_t* plane = *reinterpret_cast<uint8_t* const*>(comp + 4);
        if (!plane || plane != g_airPlane) return;   // player plane only
        const ULONGLONG at = static_cast<ULONGLONG>(InterlockedCompareExchange64(reinterpret_cast<volatile LONG64*>(&g_airAt), 0, 0));
        if (GetTickCount64() - at > 500) return;
        const float v = std::bit_cast<float>(InterlockedCompareExchange(&g_airSpeedBits, 0, 0));
        float a = (v > 0.0f ? v : 0.0f) / g_vref; if (a > 1.3f) a = 1.3f;
        const float mt = *target;
        float m = mt + g_airGain * a * (1.0f - (mt < 1.0f ? mt : 1.0f));
        const float w = g_windmill * a;
        if (w > m) m = w;
        if (plane[0x9F8]) m *= g_boostOver;
        *target = m;
        static ULONGLONG last;
        const ULONGLONG now = GetTickCount64();
        if (g_efxDiag && now - last > 1000) { last = now; Log("engine_fx diag: prop plane %p speed %.1f target %.3f -> %.3f boost %d", plane, v, mt, m, plane[0x9F8]); }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}
__declspec(naked) void RotorTargetStub() {   // replaces xor edi,edi ; cmp [esi+0Ch],edi at 0x7EB6D2 (5 bytes)
    __asm {
        pushad
        pushfd
        lea eax, [esp + 40h]        // [esp+1Ch] at the hook + 24h (pushad 20h + pushfd 4)
        push eax
        push esi
        call RotorTarget
        popfd
        popad
        xor edi, edi
        cmp dword ptr [esi + 0Ch], edi
        push 007EB6D7h              // jle 0x7EB70A follows; push/ret keep the flags
        ret
    }
}

void JetFlameStep(uint8_t* plane, ULONGLONG now) {
    volatile LONG* const counter = reinterpret_cast<volatile LONG*>(0x1230128);
    const LONG active = *reinterpret_cast<volatile LONG*>(0x123010C);
    if (g_stopping) {   // AFTERBURN2 ran last frame with the flag off: its instances are stopped and released
        LONG c = *counter - g_stopCount; *counter = c < 0 ? 0 : c;
        g_stopping = false; g_band = 0;
    }
    if (g_flameOn && g_band > 0 && !*reinterpret_cast<void* volatile*>(0x1230100) && Loaded(kFxIds[g_band]))
        *reinterpret_cast<void* volatile*>(0x1230100) = g_fxTmpl[g_band];   // AFTERBURN2 clears its slot on a plane change
    float thr = *reinterpret_cast<const float*>(plane + 0x9F0);
    if (!(thr >= 0.0f && thr <= 1.5f)) thr = 0.0f;
    const float dt = g_lastTick ? static_cast<float>(now - g_lastTick) * 0.001f : 0.0f;
    g_lastTick = now;
    const float tau = thr > g_thrS ? 1.5f : 2.0f;
    const float a = dt >= tau ? 1.0f : dt / tau;
    g_thrS += (thr - g_thrS) * a;
    const bool boost = plane[0x9F8] != 0;
    const int want = boost ? 4 : g_thrS < 0.25f ? 0 : g_thrS < 0.60f ? 1 : g_thrS < 0.90f ? 2 : 3;
    if (want != g_cand) { g_cand = want; g_candSince = now; }
    if (want == g_band || (!boost && now - g_candSince < 300)) return;
    if (g_flameOn && active) {   // stop first; AFTERBURN2 releases its instances this frame
        g_flameOn = 0; g_stopping = true; g_stopCount = active;
        return;
    }
    g_band = want;
    if (want == 0 || !g_fxTmpl[want] || !Loaded(kFxIds[want])) { g_flameOn = 0; return; }
    *reinterpret_cast<void* volatile*>(0x1230100) = g_fxTmpl[want];
    g_flameOn = 1;
}
extern "C" void __stdcall BoostTap(uint8_t* ctl) {
    static ULONGLONG t0, lastLog, lastDiag;
    __try {
        uint8_t* plane = *reinterpret_cast<uint8_t**>(ctl + 0xB8);
        if (!plane) return;
        if (!g_tapThread) g_tapThread = GetCurrentThreadId();
        const ULONGLONG now = GetTickCount64();
        if (g_efxOn) PublishAirspeed(plane, now);
        if (g_testBoostMs) {
            if (!t0) t0 = now;
            if ((now - t0) % static_cast<ULONGLONG>(g_testBoostMs) < 2000) {
                plane[0x9F8] = 1;
                if (now - lastLog > 10000) { lastLog = now; Log("fxguard test_boost: BOOST held on plane %p", plane); }
            }
        }
        if (!g_efxOn) return;
        const uint8_t* cls = *reinterpret_cast<uint8_t* const*>(plane + 0x538);
        const int jets = cls ? *reinterpret_cast<const int*>(cls + 0x254) : 0;
        if (g_efxDiag && now - lastDiag > 2000) {
            lastDiag = now;
            Log("engine_fx diag: plane %p jets %d boost %d f980 %.3f f984 %.3f fFC4 %.3f fFDC %.3f", plane, jets, plane[0x9F8],
                *reinterpret_cast<float*>(plane + 0x980), *reinterpret_cast<float*>(plane + 0x984),
                *reinterpret_cast<float*>(plane + 0xFC4), *reinterpret_cast<float*>(plane + 0xFDC));
        }
        if (g_efxDiag) {
            static volatile LONG once;
            if (!InterlockedExchange(&once, 1)) Log("engine_fx diag: BoostTap thread %lu", GetCurrentThreadId());
        }
        if (jets == 0 && plane[0x9F8] && g_efxShake > 0.0f)
            InterlockedExchange64(&g_shakeUntil, static_cast<LONG64>(now + 150));
        if (g_jetFlame) {
            if (jets > 0) JetFlameStep(plane, now);
            else g_flameOn = 0;
            static ULONGLONG lastFx;
            if (g_efxDiag && now - lastFx > 1000) {
                lastFx = now;
                Log("engine_fx diag: throttle %.0f%% (raw %.3f) boost %d band %s flame %d active %ld spawns %ld",
                    g_thrS * 100.0f, *reinterpret_cast<const float*>(plane + 0x9F0), plane[0x9F8], kFxNames[g_band], g_flameOn,
                    *reinterpret_cast<volatile LONG*>(0x123010C), *reinterpret_cast<volatile LONG*>(0x1230128));
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}
namespace {
__declspec(naked) void BoostStub() {   // replaces `call 0x122F940` at 0x60AF2B (esi = player plane controller)
    __asm {
        pushad
        pushfd
        push esi
        call BoostTap
        popfd
        popad
        push 0122F940h
        ret
    }
}
}  // namespace

// ---- [exefix] flame_release (default 1; L 13/12): AFTERBURN2's flames go away with their plane.
// Player crash 13/12 17:00:50 (Pearl Harbor flown in a jet, then Coral Sea: three pool threads in ParticleModel_Update 0xAF6DD0 with [model+18Ch] = 0). Dump
// bsp_hybrid.exe.30112.dmp: of 249 effects in the manager's list ([0xF8765C]+1Ch) exactly two had a freed model, both EFX_JetFlame_L, both held only by AFTERBURN2's
// slots 0x1230110 / 14; their plane [0x1230108] and HUD screen [0x1230104] were freed memory too.
// Cause: a flame's particle model is a child of the plane's node (plane+4A4h) and dies with it, but the effect stays in the manager's update list until somebody
// releases it. AFTERBURN2 released it only from the HUD screen's tick, which no longer runs when the mission ends; and when another screen took the slots over
// (0x122F9A6) it wrote 0 over them without releasing. The engine's own plane effects are released in the plane's destructor (0x7E2550, 0x7EC490).
// Now: 0x7D03A0 (destructor of every plane class; the node is released later, in its base 0x959940) releases the flames of that plane first, and the take-over
// releases what is still in the slots. A71 (DX11's find): a plane removed by the event flush 0x9273A0 goes through its virtual +80h = 0x7B9590 (all 9 plane vtables)
// first, which sets plane+4A4h = 0 without a release (0x951FB0), so the node may be gone before the destructor: released at the start of 0x7B9590 too. All use AFTERBURN2's own stop routine 0x122FB6B (StopChildren, +9 = 1, release: what the engine does).
volatile LONG g_flameFreed;
__declspec(naked) void FlameStop() {   // AFTERBURN2's stop routine with every register kept; does nothing for empty slots
    __asm {
        pushad
        pushfd
        cmp dword ptr ds:[0123010Ch], 0
        je done
        mov eax, 0122FB6Bh
        call eax
    done:
        popfd
        popad
        ret
    }
}
extern "C" void __stdcall FlamePlaneGone(uint32_t plane) {   // before the plane's own members go
    if (*reinterpret_cast<volatile LONG*>(0x123010C) == 0 || *reinterpret_cast<volatile uint32_t*>(0x1230108) != plane) return;
    FlameStop();
    *reinterpret_cast<volatile uint32_t*>(0x1230108) = 0;
    *reinterpret_cast<volatile uint32_t*>(0x1230100) = 0;   // template slot: filled again by JetFlameStep / AFTERBURN2 for the next plane
    *reinterpret_cast<volatile uint8_t*>(0x1230120) = 0;
    const LONG n = InterlockedIncrement(&g_flameFreed);
    if (n <= 20) Log("flame_release: plane %08X is going away, its jet flames are stopped and released first", plane);
}
namespace {
__declspec(naked) void PlaneDtorStub() {   // replaces push -1 ; push 0C8CF2Fh at 0x7D03A0 (ecx = plane)
    __asm {
        pushad
        pushfd
        push ecx
        call FlamePlaneGone
        popfd
        popad
        push -1
        push 00C8CF2Fh
        push 007D03A7h
        ret
    }
}
__declspec(naked) void PlaneKilledStub() {   // replaces push esi ; mov esi, ecx ; mov ecx, [esi+0DF4h] at 0x7B9590 (ecx = plane)
    __asm {
        pushad
        pushfd
        push ecx
        call FlamePlaneGone
        popfd
        popad
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esi + 0DF4h]
        push 007B9599h
        ret
    }
}
}  // namespace
void FlameReleaseInstall() {
    if (!IniInt("exefix", "flame_release", 1)) { Log("flame_release: off"); return; }
    static const uint8_t kStop[6] = {0xFF, 0x35, 0x0C, 0x01, 0x23, 0x01};                                    // 0x122FB6B: push [0x123010C]
    static const uint8_t kTake[10] = {0xC7, 0x05, 0x0C, 0x01, 0x23, 0x01, 0x00, 0x00, 0x00, 0x00};          // 0x122F9C0: mov [0x123010C], 0
    static const uint8_t kDtor[7] = {0x6A, 0xFF, 0x68, 0x2F, 0xCF, 0xC8, 0x00};
    if (memcmp(reinterpret_cast<const void*>(0x122FB6B), kStop, sizeof kStop) || memcmp(reinterpret_cast<const void*>(0x122F9C0), kTake, sizeof kTake)) {
        Log("flame_release: not installed (exe without AFTERBURN2)");
        return;
    }
    auto* p = reinterpret_cast<uint8_t*>(0x122F9C0);
    DWORD old;
    if (!VirtualProtect(p, 10, PAGE_EXECUTE_READWRITE, &old)) { Log("flame_release: VirtualProtect failed %lu", GetLastError()); return; }
    uint8_t code[10] = {0xE8, 0, 0, 0, 0, 0x90, 0x90, 0x90, 0x90, 0x90};                                     // call FlameStop (keeps all registers, ends with [0x123010C] = 0)
    const int32_t rel = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&FlameStop) - (0x122F9C0 + 5));
    memcpy(code + 1, &rel, 4);
    memcpy(p, code, sizeof code);
    VirtualProtect(p, 10, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 10);
    const bool d = HookJmp("flame_release plane destructor", 0x7D03A0, kDtor, sizeof kDtor, reinterpret_cast<const void*>(&PlaneDtorStub));
    static const uint8_t kKilled[9] = {0x56, 0x8B, 0xF1, 0x8B, 0x8E, 0xF4, 0x0D, 0x00, 0x00};
    const bool k = HookJmp("flame_release plane removed", 0x7B9590, kKilled, sizeof kKilled, reinterpret_cast<const void*>(&PlaneKilledStub));
    AddFlush([] { if (g_flameFreed) Log("BSPCHECK flame_released_with_plane=%ld", g_flameFreed); });
    Log("flame_release: take-over on, plane destructor %s, plane removed %s (CHUA THU)", d ? "on" : "NOT hooked", k ? "on" : "NOT hooked");
}

void Install() {
    FlameReleaseInstall();
    if (!IniInt("exefix", "fx_guard", 1)) { Log("fxguard: off ([exefix] fx_guard=0)"); return; }
    g_id = IniInt("exefix", "fx_guard_id", 724);
    auto* p = reinterpret_cast<uint8_t*>(0x122FC05);
    const int32_t relOrig = static_cast<int32_t>(0x871BA0 - (0x122FC05 + 5));
    int32_t rel = 0;
    memcpy(&rel, p + 1, 4);
    if (p[0] != 0xE8 || rel != relOrig) {   // AFTERBURN2 not installed in this exe (or a different build): nothing to guard
        Log("fxguard: AFTERBURN2 call not found at 0122FC05 (exe without AFTERBURN2?): not installed");
        return;
    }
    DWORD old;
    if (!VirtualProtect(p, 5, PAGE_EXECUTE_READWRITE, &old)) { Log("fxguard: VirtualProtect failed %lu", GetLastError()); return; }
    const int32_t relNew = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&AbCall) - (0x122FC05 + 5));
    memcpy(p + 1, &relNew, 4);
    VirtualProtect(p, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 5);
    g_testBoostMs = IniInt("fxguard", "test_boost_s", 0) * 1000;
    if (g_testBoostMs < 5000) g_testBoostMs = 0;
    g_efxOn = IniInt("engine_fx", "enabled", 0);
    g_efxDiag = IniInt("engine_fx", "diag", 0);
    { char b[32]{}; IniString("engine_fx", "prop_boost_shake", "0.02", b, sizeof b); g_efxShake = static_cast<float>(atof(b)); }
    if (g_testBoostMs || g_efxOn) {
        auto* q = reinterpret_cast<uint8_t*>(0x60AF2B);
        int32_t r = 0; memcpy(&r, q + 1, 4);
        if (q[0] == 0xE8 && r == static_cast<int32_t>(0x122F940 - (0x60AF2B + 5)) && VirtualProtect(q, 5, PAGE_EXECUTE_READWRITE, &old)) {
            const int32_t rn = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&BoostStub) - (0x60AF2B + 5));
            memcpy(q + 1, &rn, 4); VirtualProtect(q, 5, old, &old); FlushInstructionCache(GetCurrentProcess(), q, 5);
            if (g_testBoostMs) Log("fxguard: TEST test_boost_s=%d: BOOST held 2 s every %d s (test copies only)", g_testBoostMs / 1000, g_testBoostMs / 1000);
            if (g_efxOn) Log("engine_fx: on (prop boost camera shake %.3f/frame, diag %d)", g_efxShake, g_efxDiag);
            if (g_efxOn && IniInt("engine_fx", "prop_air", 1)) {
                auto rdf = [](const char* k, float d) { char b[32]{}; IniString("engine_fx", k, "", b, sizeof b); return b[0] ? static_cast<float>(atof(b)) : d; };
                g_vref = rdf("prop_vref", 100.0f); if (g_vref < 1.0f) g_vref = 100.0f;
                g_airGain = rdf("prop_air_gain", 0.25f); g_windmill = rdf("prop_windmill", 0.6f); g_boostOver = rdf("prop_boost_over", 1.25f);
                static const uint8_t kRt[5] = {0x33, 0xFF, 0x39, 0x7E, 0x0C};
                g_propAir = HookJmp("engine_fx rotor target", 0x7EB6D2, kRt, 5, reinterpret_cast<const void*>(&RotorTargetStub)) ? 1 : 0;
                if (g_propAir) patched_spots::rotorTarget = reinterpret_cast<patched_spots::RotorTargetFn>(&RotorTarget);   // for the C++ version of 7EB380
                Log("engine_fx: prop_air %s (vref %.0f, air gain %.2f, windmill %.2f, boost overspeed x%.2f)", g_propAir ? "on" : "NOT installed", g_vref, g_airGain, g_windmill, g_boostOver);
            }
            if (g_efxOn && IniInt("engine_fx", "jet_flame", 1)) {
                static const uint8_t kCmp[7] = {0x80, 0xBF, 0xF8, 0x09, 0x00, 0x00, 0x00};   // cmp byte [edi+0x9F8],0
                auto* c1 = reinterpret_cast<uint8_t*>(0x122FA30);
                auto* c2 = reinterpret_cast<uint8_t*>(0x122FA48);
                auto* pc = reinterpret_cast<uint8_t*>(0x7D30C2);
                int32_t pr = 0; memcpy(&pr, pc + 1, 4);
                if (!memcmp(c1, kCmp, 7) && !memcmp(c2, kCmp, 7) && pc[0] == 0xE8 && pr == static_cast<int32_t>(0x870CD0 - (0x7D30C2 + 5))) {
                    uint8_t rep7[7] = {0x80, 0x3D, 0, 0, 0, 0, 0x00};   // cmp byte [g_flameOn],0
                    const uint32_t fa = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&g_flameOn));
                    memcpy(rep7 + 2, &fa, 4);
                    uint8_t* const cs[2] = {c1, c2};
                    for (uint8_t* c : cs) {
                        VirtualProtect(c, 7, PAGE_EXECUTE_READWRITE, &old); memcpy(c, rep7, 7); VirtualProtect(c, 7, old, &old);
                        FlushInstructionCache(GetCurrentProcess(), c, 7);
                    }
                    const int32_t pn = static_cast<int32_t>(reinterpret_cast<uintptr_t>(&PreloadHook) - (0x7D30C2 + 5));
                    VirtualProtect(pc, 5, PAGE_EXECUTE_READWRITE, &old); memcpy(pc + 1, &pn, 4); VirtualProtect(pc, 5, old, &old);
                    FlushInstructionCache(GetCurrentProcess(), pc, 5);
                    g_jetFlame = 1;
                    Log("engine_fx: jet_flame on: own effects 900-903 preloaded at plane class load (0x7D30C2); AFTERBURN2 boost tests -> throttle band flag");
                } else {
                    Log("engine_fx: jet_flame NOT installed (AFTERBURN2 / class loader bytes differ)");
                }
            }
        } else {
            Log("fxguard: test_boost_s / engine_fx set but 0x60AF2B is not the AFTERBURN2 call: not installed");
        }
    }
    Log("fxguard: on: AFTERBURN2's effect call (0122FC05) checks that effect %d is loaded first; the engine's own fetch is untouched", g_id);
}
long Refused() { return g_refused; }

void OnPresent() {   // device (main) thread, once per frame
    if (!g_efxOn) return;
    const ULONGLONG now = GetTickCount64();
    if (static_cast<LONG64>(now) > g_shakeUntil) return;
    __try {
        const uint8_t* app = *reinterpret_cast<uint8_t* const*>(0xE188A8);
        uint8_t* cam = app ? *reinterpret_cast<uint8_t* const*>(app + 0x1ED4) : nullptr;
        if (!cam) return;
        float& cur = *reinterpret_cast<float*>(cam + 0x1C0);
        // DX11 (full disasm of 0x42C3D0): after the add, cur = max(cur, [+0x1C8]) (floor), then cur = min(cur, [+0x1C4]) (cap)
        const float mx = *reinterpret_cast<const float*>(cam + 0x1C4);
        const float mn = *reinterpret_cast<const float*>(cam + 0x1C8);
        float want = (mx > 0.0f && g_efxShake > mx) ? mx : g_efxShake;
        if (want < mn) want = mn;   // same clamp order as the exe
        if (cur < want) cur = want;   // floor, not add: same strength at any FPS, never piles up
        static ULONGLONG lastDiag;
        if (g_efxDiag && now - lastDiag > 2000) {
            lastDiag = now;
            Log("engine_fx diag: present thread %lu shake 1C0 %.3f 1C4(cap) %.3f 1C8(min) %.3f want %.3f", GetCurrentThreadId(), cur, mx, mn, want);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}
}  // namespace ultra::fxguard
