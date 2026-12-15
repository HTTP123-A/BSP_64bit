// stubs.cpp - the changes bsp_ultra.dll makes to the exe while the game runs, as 32-bit code that becomes part of the exe image BEFORE it is translated.
// patches/image.py compiles this, links it at 0x1252000 (free end of our section .ultra2) and writes the jumps of sites.tsv. Never runs as 32-bit code in the
// product: the lifter translates it like every other function of the exe. No CRT, no imports of its own (import slots of the exe are used).
// Source of every part: BSP_Source/src/dll/features/<file named in the heading>. Logging and fault handlers (__try) are left out; values come from settings.h.
#include <intrin.h>
#include <stdint.h>
#include "settings.h"     // written by image.py from config/game/bsp_ultra.ini
using u8 = uint8_t; using u32 = uint32_t; using i32 = int32_t;
extern "C" int _fltused = 0;
extern "C" { void X0051EAA0(); void X005B9BAA(); void X00728180(); void X007309AC(); void X007309DD(); void X007B9599(); void X007D03A7(); void X007EB6D7(); void X00871BA0(); void X008A7C2B(); void X008A7C4B(); void X00980D30(); void X00980DB2(); void X00980DD6(); void X0122F940(); void X0122FB6B(); }   // addresses of the exe, image.py gives them to the linker: direct jumps, which the lifter follows
template <class T> inline T& At(u32 a) { return *reinterpret_cast<T*>(a); }
template <class T> inline volatile T& Vol(u32 a) { return *reinterpret_cast<volatile T*>(a); }
inline u32 Ticks() { return At<u32(__stdcall*)()>(0xCE22AC)(); }                          // import GetTickCount
extern "C" {

// ---- jetland.cpp: landing speed limit of AI planes. Replaces the asm routine 0x12519E0 (eax = control block, keeps everything): also for planes without
// jet engines from JL_MIN_MAXSPD up (B-1B), and the limit is at most JL_CAP_MAX
const float jl_factor = JL_FACTOR, jl_min_maxspd = JL_MIN_MAXSPD, jl_cap_max = JL_CAP_MAX;
__declspec(naked) void JetlandCap() {
    __asm {
        pushfd
        push ecx
        push edx
        mov ecx, [eax + 2F0h]
        cmp ecx, 10000h
        jb out_
        mov edx, [ecx + 538h]
        cmp edx, 10000h
        jb out_
        sub esp, 8
        movss [esp], xmm0
        movss [esp + 4], xmm1
        cmp byte ptr [edx + 144h], 0
        jne limit
        movss xmm0, [edx + 188h]
        comiss xmm0, jl_min_maxspd
        jb back
    limit:
        movss xmm0, [edx + 184h]
        mulss xmm0, jl_factor
        movss xmm1, jl_cap_max
        comiss xmm0, xmm1
        jbe have
        movss xmm0, xmm1
    have:
        movss xmm1, [eax + 2B4h]
        comiss xmm1, xmm0
        jbe back
        movss [eax + 2B4h], xmm0
    back:
        movss xmm0, [esp]
        movss xmm1, [esp + 4]
        add esp, 8
    out_:
        pop edx
        pop ecx
        popfd
        ret
    }
}

// ---- scalecb.cpp: binoculars. The stepper 0x51EAA0 is shared with the periscope: its two constants become these cells, which differ from the exe's only during
// the call for the binoculars (0x51EFDF)
float sc_thresh = 0.25f; double sc_step = 0.75;
const float sc_div = float(1.0 / BINOC_ZOOM), sc_min = float(1.0 / float(1.0 / BINOC_ZOOM)); const double sc_step_bin = 1.0 - double(float(1.0 / float(1.0 / BINOC_ZOOM)));
__declspec(naked) void BinocStep() {
    __asm {
        mov eax, sc_div
        mov [esp + 4], eax
        mov eax, sc_min
        mov sc_thresh, eax
        mov eax, dword ptr sc_step_bin
        mov dword ptr sc_step, eax
        mov eax, dword ptr sc_step_bin + 4
        mov dword ptr sc_step + 4, eax
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        call X0051EAA0
        mov sc_thresh, 3E800000h
        mov dword ptr sc_step, 0
        mov dword ptr sc_step + 4, 3FE80000h
        ret 18h
    }
}

// ---- heapcheck.cpp, [exefix] drawlist_cap: the draw records of one frame (array at [0x108FE88]+4, 40 bytes each) had room for 10,000 and no check. Now DRAW_CAP, one
// spare place, and an append beyond the limit goes to the spare place. Called instead of the import at the 11 places that append
long __stdcall DrawCount(volatile long* p) {
    const u32 list = Vol<u32>(0x108FE88);
    if (!list || reinterpret_cast<u32>(p) != list + 8) return _InterlockedIncrement(p);
    for (long v = *p;;) {
        if (v >= DRAW_CAP) return DRAW_CAP + 1;
        const long w = _InterlockedCompareExchange(p, v + 1, v);
        if (w == v) return v + 1;
        v = w;
    }
}

// ---- exitfix.cpp: RemoveListener without a manager (the game is closing). listener_fix.cpp: ... of a listener that does not exist
__declspec(naked) void RemoveListenerNoManager() {
    __asm {
        test ecx, ecx
        jz none
        jmp X00980D30
    none:
        xor eax, eax
        ret 8
    }
}
__declspec(naked) void RemoveListenerMissing() {
    __asm {
        mov edi, [esp + 14h]
        test ebp, ebp
        jz gone
        cmp edi, [ebp + 4]
        je gone
        jmp X00980DB2
    gone:
        jmp X00980DD6
    }
}

// ---- fade_watch.cpp, [exefix] fade_keep: a fade to black that is asked for again while it runs does not start over, so its function at the end is called
int __fastcall FadeKeep(u32 screen, const u32* a) {                                         // a: darkness, seconds, {length, text}*
    const u32* const name = reinterpret_cast<const u32*>(a[2]); const u32 n = name ? name[0] : 0;
    if (!n || At<u32>(screen + 0xCC) != n || !(At<float>(screen + 0xC4) == At<float>(reinterpret_cast<u32>(a))) || !(At<float>(screen + 0xC8) <= At<float>(reinterpret_cast<u32>(a + 1)))) return 0;
    const u8 *p = At<const u8*>(screen + 0xD0), *q = reinterpret_cast<const u8*>(name[1]);
    for (u32 i = 0; i < n; ++i) {
        u32 x = p[i], y = q[i]; if (x - 'A' < 26u) x += 32; if (y - 'A' < 26u) y += 32;
        if (x != y) return 0;
        if (!x) break;
    }
    return 1;
}
__declspec(naked) void FadeArm() {
    __asm {
        push ecx
        lea edx, [esp + 8]
        call FadeKeep
        pop ecx
        test eax, eax
        jnz keep
        fld dword ptr [esp + 8]
        movss xmm0, dword ptr [esp + 4]
        jmp X005B9BAA
    keep:
        ret 0Ch
    }
}

// ---- effect_guard.cpp, [exefix] fx_guard: the afterburner (our AFTERBURN2 at 0x122F940) asks for effect 724; not loaded in this mission = no flame, the engine would end the game
int __fastcall EffectLoaded(i32 id) {                                                       // std::map of the effect manager, read only
    const u32 mgr = Vol<u32>(0xF87664); if (!mgr) return 1;
    const u32 head = At<u32>(mgr + 8); u32 node = At<u32>(head + 4), best = head;
    for (int k = 0; k < 64 && !At<u8>(node + 0x15); ++k) { if (At<i32>(node + 0xC) < id) node = At<u32>(node + 8); else { best = node; node = At<u32>(node); } }
    return best != head && At<i32>(best + 0xC) == id;
}
__declspec(naked) void AfterburnEffect() {
    __asm {
        push ecx
        push edx
        mov ecx, 724
        call EffectLoaded
        pop edx
        pop ecx
        test eax, eax
        jz none
        jmp X00871BA0
    none:
        mov dword ptr [ecx], 0
        mov eax, ecx
        ret 4
    }
}

// ---- effect_guard.cpp, [exefix] flame_release: the flames of AFTERBURN2 are stopped and released with their plane (0x7D03A0 destructor, 0x7B9590 removal) and when another screen takes the slots
__declspec(naked) void FlameStop() {
    __asm {
        pushad
        pushfd
        cmp dword ptr ds:[0123010Ch], 0
        je done
        call X0122FB6B
    done:
        popfd
        popad
        ret
    }
}
void __fastcall FlamePlaneGone(u32 plane) {
    if (!Vol<u32>(0x123010C) || Vol<u32>(0x1230108) != plane) return;
    FlameStop();
    Vol<u32>(0x1230108) = 0; Vol<u32>(0x1230100) = 0; Vol<u8>(0x1230120) = 0;
}
__declspec(naked) void PlaneDestructor() {
    __asm {
        pushad
        pushfd
        call FlamePlaneGone
        popfd
        popad
        push -1
        push 00C8CF2Fh
        jmp X007D03A7
    }
}
__declspec(naked) void PlaneRemoved() {
    __asm {
        pushad
        pushfd
        call FlamePlaneGone
        popfd
        popad
        push esi
        mov esi, ecx
        mov ecx, [esi + 0DF4h]
        jmp X007B9599
    }
}

// ---- effect_guard.cpp, [engine_fx]: flame by throttle (effects 900..903), propeller speed by airspeed, camera shake of propeller planes with boost
u8 fx_flame;                                                                                 // read by AFTERBURN2 instead of the boost byte
static u32 fx_tmpl[5], fx_candSince, fx_lastTick, fx_shakeUntil, fx_airPlane, fx_airAt; static i32 fx_band, fx_cand = -1, fx_stopCount; static float fx_thr, fx_air; static bool fx_stopping, fx_defined[5], fx_shake;
static const char* const fx_name[5] = {"", "EFX_JetFlame_S", "EFX_JetFlame_M", "EFX_JetFlame_L", "EFX_JetFlame_XL"};
static const char* const fx_file[5] = {"", "particles\\efx_jetflame_s.pes", "particles\\efx_jetflame_m.pes", "particles\\efx_jetflame_l.pes", "particles\\efx_jetflame_xl.pes"};
u32 __fastcall PreloadFlames(u32* out, i32 id, i32 flag) {                                   // instead of 0x870CD0 at 0x7D30C2 (a plane class is loaded)
    using Fetch = u32(__fastcall*)(u32*, i32, i32); const Fetch fetch = reinterpret_cast<Fetch>(0x870CD0);
    const u32 r = fetch(out, id, flag);
    for (i32 i = 1; i < 5; ++i) {
        if (EffectLoaded(899 + i)) continue;
        if (!fx_defined[i]) {                                                                // a missing definition or file would end the game
            if (At<u32(__stdcall*)(const char*)>(0xCE2120)(fx_file[i]) == 0xFFFFFFFFu) continue;
            const struct { u32 set; const char* text; } key = {1, fx_name[i]};
            if (reinterpret_cast<i32(__stdcall*)(const void*)>(0x871750)(&key) != 899 + i) continue;
            fx_defined[i] = true;
        }
        u32 h = 0; fetch(&h, 899 + i, 1); if (h) fx_tmpl[i] = h;                             // the reference is kept: the effect stays for the mission
    }
    return r;
}
static void JetFlame(u32 plane, u32 now) {
    const i32 active = Vol<i32>(0x123010C);
    if (fx_stopping) { const i32 c = Vol<i32>(0x1230128) - fx_stopCount; Vol<i32>(0x1230128) = c < 0 ? 0 : c; fx_stopping = false; fx_band = 0; }
    if (fx_flame && fx_band > 0 && !Vol<u32>(0x1230100) && EffectLoaded(899 + fx_band)) Vol<u32>(0x1230100) = fx_tmpl[fx_band];
    float thr = At<float>(plane + 0x9F0); if (!(thr >= 0.0f && thr <= 1.5f)) thr = 0.0f;
    const float dt = fx_lastTick ? static_cast<float>(static_cast<i32>(now - fx_lastTick)) * 0.001f : 0.0f; fx_lastTick = now;
    const float tau = thr > fx_thr ? 1.5f : 2.0f; fx_thr += (thr - fx_thr) * (dt >= tau ? 1.0f : dt / tau);
    const bool boost = At<u8>(plane + 0x9F8) != 0; const i32 want = boost ? 4 : fx_thr < 0.25f ? 0 : fx_thr < 0.60f ? 1 : fx_thr < 0.90f ? 2 : 3;
    if (want != fx_cand) { fx_cand = want; fx_candSince = now; }
    if (want == fx_band || (!boost && now - fx_candSince < 300)) return;
    if (fx_flame && active) { fx_flame = 0; fx_stopping = true; fx_stopCount = active; return; }
    fx_band = want; if (want == 0 || !fx_tmpl[want] || !EffectLoaded(899 + want)) { fx_flame = 0; return; }
    Vol<u32>(0x1230100) = fx_tmpl[want]; fx_flame = 1;
}
void __fastcall BoostStep(u32 ctl) {
    const u32 plane = At<u32>(ctl + 0xB8); if (!plane) return;
    const u32 now = Ticks();
    const float v = reinterpret_cast<float(__thiscall*)(u32)>(0x7D99C0)(plane + 0xAB0);
    if (v == v) { *const_cast<volatile float*>(&fx_air) = v; *const_cast<volatile u32*>(&fx_airPlane) = plane; *const_cast<volatile u32*>(&fx_airAt) = now; }
    const u32 cls = At<u32>(plane + 0x538); const i32 jets = cls ? At<i32>(cls + 0x254) : 0;
    if (jets == 0 && At<u8>(plane + 0x9F8)) { fx_shakeUntil = now + 150; fx_shake = true; }
    if (jets > 0) JetFlame(plane, now); else fx_flame = 0;
}
__declspec(naked) void BoostCall() {                                                         // instead of the call of AFTERBURN2 0x122F940 (esi = the player's plane control)
    __asm {
        pushad
        pushfd
        mov ecx, esi
        call BoostStep
        popfd
        popad
        jmp X0122F940
    }
}
void __fastcall RotorSpeed(u32 comp, float* target) {
    const u32 plane = At<u32>(comp + 4); if (!plane || plane != *const_cast<volatile u32*>(&fx_airPlane) || Ticks() - *const_cast<volatile u32*>(&fx_airAt) > 500) return;
    const float v = *const_cast<volatile float*>(&fx_air); float a = (v > 0.0f ? v : 0.0f) / 100.0f; if (a > 1.3f) a = 1.3f;
    const float t = *target; float m = t + 0.25f * a * (1.0f - (t < 1.0f ? t : 1.0f)); const float w = 0.6f * a;
    if (w > m) m = w;
    if (At<u8>(plane + 0x9F8)) m *= 1.25f;
    *target = m;
}
__declspec(naked) void RotorTarget() {                                                       // in front of the loop 0x7EB6D7 over the propellers
    __asm {
        pushad
        pushfd
        mov ecx, esi
        lea edx, [esp + 40h]
        call RotorSpeed
        popfd
        popad
        xor edi, edi
        cmp dword ptr [esi + 0Ch], edi
        jmp X007EB6D7
    }
}
void Shake() {                                                                                // once per frame on the main thread
    if (!fx_shake) return;
    if (static_cast<i32>(Ticks() - fx_shakeUntil) > 0) { fx_shake = false; return; }
    const u32 app = At<u32>(0xE188A8), cam = app ? At<u32>(app + 0x1ED4) : 0; if (!cam) return;
    const float mx = At<float>(cam + 0x1C4), mn = At<float>(cam + 0x1C8); float want = (mx > 0.0f && 0.02f > mx) ? mx : 0.02f;
    if (want < mn) want = mn;
    if (At<float>(cam + 0x1C0) < want) At<float>(cam + 0x1C0) = want;
}
__declspec(naked) void FrameCall() {                                                          // 0xBEC1F7, message loop: the platform's frame function, vtable +20h
    __asm {
        call Shake
        mov edx, [esi]
        mov eax, [edx + 20h]
        mov ecx, esi
        jmp eax
    }
}

// ---- modules/guns/src/guns_fire.h, FIX HOUSTON: a gun with a recoil distance whose model has no barrel nodes has no recoil records; the exe ends the game (0xC000000D) at
// the checked access, now this shot has no recoil. 0x7309A4: ecx = barrel, edi = vector of 20-byte records
__declspec(naked) void RecoilRecord() {
    __asm {
        mov eax, [edi + 4]
        test eax, eax
        jz none
        mov edx, [edi + 8]
        sub edx, eax
        imul eax, ecx, 20
        cmp eax, edx
        jae none
        push ecx
        mov ecx, edi
        call X00728180
        jmp X007309AC
    none:
        jmp X007309DD
    }
}

// ---- safepos.cpp: Lua GetPosition of a unit the engine has already freed returns nil. The DLL catches the fault; here the address is checked before it is read
static u32 gp_bad; static struct { u32 page, tick; } gp_seen[64];
static bool Readable(u32 a) {
    if (a < 0x10000) return false;
    const u32 page = a >> 12, now = Ticks(); auto& s = gp_seen[page & 63]; if (s.page == page && s.tick == now) return true;
    u32 m[7]; if (!At<u32(__stdcall*)(u32, void*, u32)>(0xCE2070)(a, m, sizeof m) || m[4] != 0x1000 || (m[5] & 0x101) || !(m[5] & 0xEE)) return false;   // VirtualQuery: committed, readable, no guard page
    s.page = page; s.tick = now; return true;
}
int __fastcall UnitReadable(u32 e) { if (Readable(e) && Readable(e + 0x108) && (At<u8>(e + 0xC8) || At<u32>(e) - 0xCE2000 < 0x126000)) return 1; gp_bad = 1; return 0; }
__declspec(naked) void GetPositionUnit() {                                                    // 0x8A7C24: esi = the unit
    __asm {
        mov ecx, esi
        call UnitReadable
        test eax, eax
        jz gone
        cmp byte ptr [esi + 0C8h], 0
        jmp X008A7C2B
    gone:
        mov byte ptr [esp + 524h], 4
        jmp X008A7C4B
    }
}
using Lua = u32; using LuaFn = int(__fastcall*)(Lua);
inline void Settop(Lua L, int n) { reinterpret_cast<void(__fastcall*)(Lua, int)>(0xA673E0)(L, n); }
inline int Gettop(Lua L) { return reinterpret_cast<int(__fastcall*)(Lua)>(0xA673D0)(L); }
inline void Pushnil(Lua L) { reinterpret_cast<void(__fastcall*)(Lua)>(0xA679C0)(L); }
inline void Pushstring(Lua L, const char* s) { reinterpret_cast<void(__fastcall*)(Lua, const char*)>(0xA67A50)(L, s); }
int __fastcall GetPosition(Lua L) {
    const int top = Gettop(L); gp_bad = 0; const int n = reinterpret_cast<LuaFn>(0x8A7B00)(L); if (!gp_bad) return n;
    gp_bad = 0; Settop(L, top); Pushnil(L); return 1;
}

// ---- luabridge.cpp, [lua] sandbox: scripts can't start programs, end the process or load libraries
int __fastcall LuaExecute(Lua L) { const double r = Gettop(L) == 0 ? 0.0 : 1.0; reinterpret_cast<void(__fastcall*)(Lua, double)>(0xA679D0)(L, r); return 1; }
int __fastcall LuaExit(Lua) { return 0; }
int __fastcall LuaPopen(Lua L) { Pushnil(L); Pushstring(L, "blocked by bsp_ultra lua sandbox"); return 2; }
int __fastcall LuaLoadlib(Lua L) { LuaPopen(L); Pushstring(L, "absent"); return 3; }

// ---- xlive/stub/alter_compat.cpp: the game gets its real command line instead of the fixed "cachedload". boot.exe writes the text here before WinMain runs
char command_line[1024] = {0};
}
