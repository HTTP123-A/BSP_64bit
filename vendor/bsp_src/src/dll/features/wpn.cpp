// WPN (MIGRATE_NEXT_2026-12-07 step 1): weapon selection for the player's multi-weapon jet, in C++.
// Replaces, in memory only, the asm patches in battlestationspacific.exe:
//   WPNCYCLE6 (_ultra_tools\scripts\wpncycle6_build.py, .ultra2 0x1251000..0x12517A3, KINDOFF 0x1251236 = 7Fh) and
//   AAMAIM    (_ultra_tools\scripts\aamaim_build.py,    .ultra2 0x1251800..0x125185C).
// Behaviour is the same as the asm as installed (checked by MOD\native\test\wpn: the asm bytes from the exe and this
// code run side by side on the same fake planes, frame by frame):
//   keys 1/2/3 (read first in every plane HUD frame) = bomb / anti-ship+ground / air-to-air group, same key again = next type
//   of that group with ammo; text at once through the narrative Override call; 60 HUD frames after entering a jet the first
//   type with ammo is selected; "WEAPON EMPTY" once when the selected type runs dry (no automatic switch); every 8 HUD
//   frames queued narrative lines starting "WEAP" / "AAM " (except the first) are freed; release loop: the player's jet
//   (and planes with its vtable + class) releases only the selected type, bombs all at once (+0.1 s each), missiles one
//   per click; Lua GetPlayerActWeapon returns "planeaim" while the player's plane is in aim modes 4..7 (Shift);
//   PlaneGlobals Dynamics.Ceiling (AI only) = 5000 while the player flies a jet.
// Not ported: the KIND routine (plane weapon kind 12h for the AAM group). KINDOFF disabled it in the exe because it crashed
// (0xC000000D, drop indicator 0x609620 walks widgets of another payload frame). The Shift reticle (AAMRET) is not
// installed either (removed 06/12); it belongs to a later C++ HUD step.
//
// Switch (bsp_ultra.ini):
//   [wpn]
//   enabled=1   C++ (this file) takes the four hook sites; 0 = the asm in the exe runs as before (rollback, no exe change)
// Never both: Install() checks every site first (stock bytes or exactly the WPNCYCLE6 / AAMAIM jump) and patches all four
// or none, so the asm entry points are never reached once C++ owns the sites. CEILJET (0x1251900) still reads the player
// plane vtable at 0x1255004: this file keeps the asm's public bss words up to date (0x1255000/04/08/0C/1C/B4).
#include "ultra.h"
#include "wpn.h"
#include <cstddef>
#include <cstring>

namespace ultra::wpn {
static_assert(sizeof(void*) == 4, "Legacy32_ structs exist only in the 32-bit DLL");
namespace {

// ---------------------------------------------------------------- engine layout (views: only the evidenced fields)
// Evidence: WPNCYCLE6 / AAMAIM asm (tested in game 06/12, install_log WPNCYCLE3..6, AAMAIM) and the exe code they hook.
#pragma pack(push, 1)
struct Legacy32_DeviceClass {
    uint8_t _p000[0x54];
    const char* name;            // +054h  WPNCYCLE6 ENUM/SHOW "mov eax,[eax+54h]" (0x125142B, 0x12514C9); DeviceClass Name
    uint8_t _p058[0xE0 - 0x58];
    int32_t repeatTimeBits;      // +0E0h  float RepeatTime, compared as int32 bits with 1.0f (asm 0x1251420, 0x125168F)
};
static_assert(offsetof(Legacy32_DeviceClass, name) == 0x54);
static_assert(offsetof(Legacy32_DeviceClass, repeatTimeBits) == 0xE0);
static_assert(sizeof(Legacy32_DeviceClass) == 0xE4);

struct Legacy32_HangItem {       // bomb hanging on a platform
    uint8_t _p000[0x44];
    Legacy32_HangItem* next;     // +044h  ENUM count loop "mov esi,[esi+44h]"
};
static_assert(offsetof(Legacy32_HangItem, next) == 0x44);
static_assert(sizeof(Legacy32_HangItem) == 0x48);

struct Legacy32_Device {
    const void* vtable;          // +000h  0xCF96A8 MBombPlatform / 0xCF9918 multi platform (ENUM)
    uint8_t _p004[0x40];
    Legacy32_Device* next;       // +044h  release loop 0x7C0ECE "mov esi,[esi+44h]"
    Legacy32_HangItem* hang;     // +048h  bombs on the platform (ENUM; vt+21Ch 0x6E34D0 walks the same list)
    uint8_t _p04C[0x3F4 - 0x4C];
    Legacy32_DeviceClass* cls;   // +3F4h  DeviceClass (release filter 0x1251689 "mov eax,[esi+3F4h]")
    uint8_t _p3F8[0x484 - 0x3F8];
    int32_t reserve;             // +484h  reserve ammo (ENUM "mov eax,[edx+484h]")
};
static_assert(offsetof(Legacy32_Device, next) == 0x44);
static_assert(offsetof(Legacy32_Device, hang) == 0x48);
static_assert(offsetof(Legacy32_Device, cls) == 0x3F4);
static_assert(offsetof(Legacy32_Device, reserve) == 0x484);
static_assert(sizeof(Legacy32_Device) == 0x488);

struct Legacy32_PlaneClass {
    uint8_t _p000[0x144];
    uint8_t jetEngines;          // +144h  JetEngines (asm ELIG "cmp byte [ecx+144h],0"; wingsweep.cpp)
};
static_assert(offsetof(Legacy32_PlaneClass, jetEngines) == 0x144);

struct Legacy32_Plane {
    const void* vtable;          // +000h
    uint8_t _p004[0x44];
    Legacy32_Device* devices;    // +048h  device list (0x7C0D9A "mov esi,[ebp+48h]")
    uint8_t _p04C[0x538 - 0x4C];
    Legacy32_PlaneClass* cls;    // +538h  (0x7C0E6D "mov ebx,[ebp+538h]")
    uint8_t _p53C[0x900 - 0x53C];
    int32_t mode;                // +900h  4..7 = bomb / aim modes accepted by the release gate 0x7CEA33 (Shift)
};
static_assert(offsetof(Legacy32_Plane, devices) == 0x48);
static_assert(offsetof(Legacy32_Plane, cls) == 0x538);
static_assert(offsetof(Legacy32_Plane, mode) == 0x900);
static_assert(sizeof(Legacy32_Plane) == 0x904);

struct Legacy32_PlaneHud {
    uint8_t _p000[0xB8];
    Legacy32_Plane* plane;       // +0B8h  0x60ABF0 "mov ecx,[esi+0B8h]" (plane HUD update)
};
static_assert(offsetof(Legacy32_PlaneHud, plane) == 0xB8);

struct Legacy32_NarrNode {       // narrative queue node
    Legacy32_NarrNode* next;     // +000h
    Legacy32_NarrNode* prev;     // +004h
    uint32_t payload;            // +008h  object destroyed by 0x733DC0 (ecx = node+8)
    int32_t len;                 // +00Ch  text length
    const char* text;            // +010h  text
};
static_assert(offsetof(Legacy32_NarrNode, payload) == 0x8);
static_assert(offsetof(Legacy32_NarrNode, len) == 0xC);
static_assert(offsetof(Legacy32_NarrNode, text) == 0x10);

struct Legacy32_Narrative {      // [game+21E8h]
    uint8_t _p000[0x8];
    Legacy32_NarrNode* sentinel; // +008h
    int32_t count;               // +00Ch
};
static_assert(offsetof(Legacy32_Narrative, sentinel) == 0x8);
static_assert(offsetof(Legacy32_Narrative, count) == 0xC);

struct Legacy32_Game {
    uint8_t _p000[0x21E8];
    Legacy32_Narrative* narrative;  // +21E8h  (WPNCYCLE4..6 TAIL / PURGE)
};
static_assert(offsetof(Legacy32_Game, narrative) == 0x21E8);

struct Legacy32_PlaneGlobals {
    uint8_t _p000[0x210];
    uint32_t ceilingBits;        // +210h  Dynamics.Ceiling (float), read only by AI pilots (install_log CEILING / CEILING2)
};
static_assert(offsetof(Legacy32_PlaneGlobals, ceilingBits) == 0x210);

struct Legacy32_StrRef {         // 1st / 2nd argument of the narrative Override 0x734E50
    int32_t len;
    const char* text;
};
static_assert(sizeof(Legacy32_StrRef) == 8);

struct Legacy32_AsmWpnBss {      // public words of the asm WPNCYCLE6 bss 0x1255000 (CEILJET reads +04h)
    Legacy32_Plane* plane;       // +00h WPLANE
    const void* vtable;          // +04h WPVT   <- CEILJET 0x1251905
    Legacy32_PlaneClass* cls;    // +08h WPCLS
    Legacy32_DeviceClass* sel;   // +0Ch WSEL
    uint8_t _p010[0x1C - 0x10];
    uint32_t frame;              // +1Ch WFRM   <- asm AAMAIM
    uint8_t _p020[0xB4 - 0x20];
    int32_t selCat;              // +B4h WSELCAT
};
static_assert(offsetof(Legacy32_AsmWpnBss, vtable) == 0x4);
static_assert(offsetof(Legacy32_AsmWpnBss, frame) == 0x1C);
static_assert(offsetof(Legacy32_AsmWpnBss, selCat) == 0xB4);
#pragma pack(pop)

// ---------------------------------------------------------------- exe addresses
constexpr uintptr_t kHookHud = 0x60ABF0, kHookFilt = 0x7C0DC9, kHookAfter = 0x7C0E19, kHookAim = 0x8BE3DA;
constexpr uintptr_t kAsmHud = 0x1251000, kAsmFilt = 0x1251657, kAsmAfter = 0x125167D, kAsmAim = 0x1251800;  // asm entries
constexpr uintptr_t kGame = 0xE188A8;           // Legacy32_Game*
constexpr uintptr_t kPlaneGlobals = 0xF87440;   // Legacy32_PlaneGlobals*
constexpr uintptr_t kAsmBss = 0x1255000;        // WPNCYCLE6 bss (.ultra2)
constexpr uintptr_t kIatGetFocus = 0xCE2310, kIatGetProcAddress = 0xCE20F4, kIatGetModuleHandleA = 0xCE215C;
const void* const kVtBombPlatform = reinterpret_cast<const void*>(0xCF96A8);
const void* const kVtMultiPlatform = reinterpret_cast<const void*>(0xCF9918);
using OverrideFn = void(__thiscall*)(Legacy32_Narrative*, const Legacy32_StrRef*, const Legacy32_StrRef*, int32_t);  // ret 0Ch
using NodeDtorFn = void(__thiscall*)(uint32_t* payload);
using FreeFn = void(__cdecl*)(void*);
const auto NarrOverride = reinterpret_cast<OverrideFn>(0x734E50);  // replaces the line on screen at once
const auto NarrNodeDtor = reinterpret_cast<NodeDtorFn>(0x733DC0);
const auto ExeFree = reinterpret_cast<FreeFn>(0xBF65AC);            // the exe's CRT free (nodes come from its heap)
using GetFocusFn = HWND(WINAPI*)();
using GetModuleHandleAFn = HMODULE(WINAPI*)(LPCSTR);
using GetProcAddressFn = FARPROC(WINAPI*)(HMODULE, LPCSTR);
using GetAsyncKeyStateFn = SHORT(WINAPI*)(int);

// jump-back targets (variables: the thunks jump through them)
uintptr_t g_filtBack = 0x7C0DD1, g_nextDev = 0x7C0ECE, g_afterBack = 0x7C0E1F, g_loopEnd = 0x7C0EE0, g_aimBack = 0x8BE3E1;
const float g_gap = 0.1f;                       // bombs-all: next bomb +0.1 s
const char g_planeAim[] = "planeaim";

// ---------------------------------------------------------------- tables (edit here to add groups / keys / texts)
constexpr int kGroups = 3;
int g_vk[kGroups] = {'1', '2', '3'};           // [wpn] key1..key3
const char* const kNoneText[kGroups + 1] = {nullptr, "WEAPON: NO BOMBS ON BOARD",
                                            "WEAPON: NO ANTI-SHIP/GROUND WEAPON ON BOARD", "WEAPON: NO AIR-TO-AIR MISSILE ON BOARD"};
const char* const kAamPrefix[] = {"AIM-", "R-33"};   // group 3 = DeviceClass Name starts with one of these (4 bytes)
constexpr int32_t kOneBits = 0x3F800000;        // 1.0f: RepeatTime below = bombs (group 1)
constexpr int kAutoFrames = 60, kMaxKinds = 8, kMaxDevices = 200, kMaxHang = 64, kPurgeMax = 64, kTextMax = 60;
constexpr uint32_t kJetCeilingBits = 0x459C4000;  // 5000.0f
const char kPre[] = "WEAPON SELECTED: ", kPreEmpty[] = "WEAPON EMPTY: ", kSufKeys[] = " - 1 BOMB 2 AGM 3 AAM",
           kSufPress[] = " - PRESS 1/2/3", kBombs[] = "BOMBS", kUnknown[] = "?";

// ---------------------------------------------------------------- state (single game thread, like the asm bss)
struct Kinds {
    Legacy32_DeviceClass* cls[kMaxKinds];
    int32_t ammo[kMaxKinds];
    Legacy32_Device* dev[kMaxKinds];
    int32_t cat[kMaxKinds];
    uint32_t n;
};
struct State {
    Legacy32_Plane* plane;
    const void* vtable;
    Legacy32_PlaneClass* cls;
    Legacy32_DeviceClass* sel;
    int32_t selCat;
    uint8_t keys[4];
    int32_t autoLeft;
    uint32_t frame;
    uint32_t announced;     // "empty" said for the current selection
    uint32_t ceiling0;      // saved stock PlaneGlobals ceiling (bits)
    uint32_t logged;
    bool keyResolved;
    GetAsyncKeyStateFn gaks;
    uint32_t aimLast, aimStale;
    Kinds k;
    char text[256];
    Legacy32_StrRef str, empty;
};
State g;
bool g_mirror;
volatile long g_badRole;      // GetPlayerActWeapon calls with a garbage role index (see AimThunk)
long g_badRoleLogged;
uint32_t g_logMax = 100;

// ---------------------------------------------------------------- helpers
void Mirror() {
    if (!g_mirror) return;
    auto& b = At<Legacy32_AsmWpnBss>(kAsmBss);
    b.plane = g.plane; b.vtable = g.vtable; b.cls = g.cls; b.sel = g.sel; b.frame = g.frame; b.selCat = g.selCat;
}

int32_t GroupOf(const Legacy32_DeviceClass* c) {
    if (c->repeatTimeBits < kOneBits) return 1;                 // signed compare of the float bits, as the asm
    const char* nm = c->name;
    if (!Ptr(nm)) return 2;
    for (const char* p : kAamPrefix) if (memcmp(nm, p, 4) == 0) return 3;
    return 2;
}

// distinct bomb-platform DeviceClasses of the plane (max 8) with their ammo: reserve (if > 0) + bombs hanging (max 64 each)
uint32_t Enum(Legacy32_Plane* plane) {
    Kinds& k = g.k;
    uint32_t n = 0;
    Legacy32_Device* d = plane->devices;
    for (int budget = kMaxDevices; d && --budget != 0; d = d->next) {
        if (d->vtable != kVtBombPlatform && d->vtable != kVtMultiPlatform) continue;
        Legacy32_DeviceClass* c = d->cls;
        if (!c) continue;
        uint32_t i = 0;
        while (i < n && k.cls[i] != c) ++i;
        if (i == n) {
            if (n >= kMaxKinds) continue;
            k.cls[n] = c; k.dev[n] = d; k.ammo[n] = 0; k.cat[n] = GroupOf(c);
            ++n;
        }
        int32_t a = d->reserve > 0 ? d->reserve : 0;
        int left = kMaxHang;
        for (Legacy32_HangItem* h = d->hang; h; h = h->next) { ++a; if (--left == 0) break; }
        k.ammo[i] += a;
    }
    k.n = n;
    return n;
}

// Enum, then 0 unless the player's plane class has JetEngines
uint32_t Eligible(Legacy32_Plane* plane) {
    uint32_t n = Enum(plane);
    Legacy32_PlaneClass* c = plane->cls;
    if (!Ptr(c) || !c->jetEngines) return 0;
    return n;
}

int FindSel(uint32_t n) {
    for (uint32_t i = 0; i < n; ++i) if (g.k.cls[i] == g.sel) return static_cast<int>(i);
    return -1;
}

char* Copy(char* d, const char* s) {
    for (int left = kTextMax; *s; ) { *d++ = *s++; if (--left == 0) break; }
    return d;
}

void Purge() {
    auto* game = At<Legacy32_Game*>(kGame);
    if (!game) return;
    Legacy32_Narrative* list = game->narrative;
    if (!list) return;
    Legacy32_NarrNode* sent = list->sentinel;
    if (!sent) return;
    Legacy32_NarrNode* first = sent->next;
    if (first == sent) return;
    Legacy32_NarrNode* node = first->next;   // the first line (on screen) stays
    for (int budget = kPurgeMax; node != sent && --budget != 0; ) {
        const char* t = node->text;
        if (node->len >= 4 && Ptr(t) && (memcmp(t, "WEAP", 4) == 0 || memcmp(t, "AAM ", 4) == 0)) {
            Legacy32_NarrNode* next = node->next;
            Legacy32_NarrNode* prev = node->prev;
            prev->next = next; next->prev = prev;
            --list->count;
            NarrNodeDtor(&node->payload);
            ExeFree(node);
            node = next;
        } else {
            node = node->next;
        }
    }
}

// g.text .. end = the line: log, show at once, drop older queued mod lines
void Say(char* end) {
    *end = 0;
    g.str.len = static_cast<int32_t>(end - g.text);
    g.str.text = g.text;
    if (g.logged < g_logMax) { ++g.logged; Log("wpn: %s (n%u)", g.text, g.k.n); }
    auto* game = At<Legacy32_Game*>(kGame);
    if (!game || !game->narrative) return;
    NarrOverride(game->narrative, &g.str, &g.empty, 0);
    Purge();
}

// pre + name + " (" + ammo + ")" + suf
void Show(uint32_t i, const char* pre, const char* suf) {
    char* d = Copy(g.text, pre);
    const char* nm = kUnknown;
    const char* real = g.k.cls[i]->name;
    if (Ptr(real)) nm = memcmp(real, "glob", 4) == 0 ? kBombs : real;   // globals.* class names = bombs
    d = Copy(d, nm);
    *d++ = ' '; *d++ = '(';
    const uint32_t a = static_cast<uint32_t>(g.k.ammo[i]);
    if (a > 999) {
        *d++ = '+';
    } else {
        char dig[4]; int nd = 0; uint32_t v = a;
        do { dig[nd++] = static_cast<char>('0' + v % 10); v /= 10; } while (v);
        while (nd) *d++ = dig[--nd];
    }
    *d++ = ')';
    d = Copy(d, suf);
    Say(d);
}

void Select(uint32_t i, uint32_t announced) {
    g.selCat = g.k.cat[i];
    g.sel = g.k.cls[i];
    g.announced = announced;
}

// key of group grp (1..3) pressed
void KeyPress(Legacy32_Plane* plane, int32_t grp) {
    const uint32_t n = Eligible(plane);
    if (n < 2) return;
    const int cur = FindSel(n);
    int c = (cur != -1 && g.k.cat[cur] == grp) ? cur : -1;   // same group: continue after the current type
    for (uint32_t left = n; ; ) {
        if (++c >= static_cast<int>(n)) c = 0;
        if (g.k.cat[c] == grp && g.k.ammo[c] > 0) {
            Select(c, 0);
            Show(c, kPre, "");
            return;
        }
        if (--left == 0) break;
    }
    for (uint32_t i = 0; i < n; ++i) {                        // group carried but empty: select its first type
        if (g.k.cat[i] == grp) {
            Select(i, 1);
            Show(i, kPreEmpty, kSufPress);
            return;
        }
    }
    Say(Copy(g.text, kNoneText[grp]));                         // group not carried: selection unchanged
}

KeySourceFn g_extraKey;   // test automation (SetExtraKeySource); nullptr = asm-identical key reading

// with an extra key source: a key is down if injected, or (window focused) physically down
bool KeysWithExtra(Legacy32_Plane* plane) {
    if (!g.keyResolved) {
        g.keyResolved = true;
        HMODULE u = At<GetModuleHandleAFn>(kIatGetModuleHandleA)("user32");
        if (u) g.gaks = reinterpret_cast<GetAsyncKeyStateFn>(At<GetProcAddressFn>(kIatGetProcAddress)(u, "GetAsyncKeyState"));
    }
    const bool focus = At<GetFocusFn>(kIatGetFocus)() != nullptr;
    for (int k = 0; k < kGroups; ++k) {
        const bool down = g_extraKey(g_vk[k]) || (focus && g.gaks && (static_cast<uint16_t>(g.gaks(g_vk[k])) & 0x8000));
        if (down) {
            if (!g.keys[k]) { g.keys[k] = 1; KeyPress(plane, k + 1); return true; }
        } else {
            g.keys[k] = 0;
        }
    }
    return false;
}

// true = a new key press was handled (the rest of the frame is skipped, as in the asm)
bool Keys(Legacy32_Plane* plane) {
    if (g_extraKey) return KeysWithExtra(plane);
    if (!g.keyResolved) {
        g.keyResolved = true;
        HMODULE u = At<GetModuleHandleAFn>(kIatGetModuleHandleA)("user32");
        if (u) g.gaks = reinterpret_cast<GetAsyncKeyStateFn>(At<GetProcAddressFn>(kIatGetProcAddress)(u, "GetAsyncKeyState"));
    }
    if (!g.gaks) return false;
    if (!At<GetFocusFn>(kIatGetFocus)()) {   // game window not focused: all keys up
        memset(g.keys, 0, sizeof g.keys);
        return false;
    }
    for (int k = 0; k < kGroups; ++k) {
        if (static_cast<uint16_t>(g.gaks(g_vk[k])) & 0x8000) {
            if (!g.keys[k]) {
                g.keys[k] = 1;
                KeyPress(plane, k + 1);
                return true;
            }
        } else {
            g.keys[k] = 0;
        }
    }
    return false;
}

// AI ceiling 5000 while the player flies a jet, else the saved stock value
void JetAiCeiling(Legacy32_Plane* plane) {
    auto* pg = At<Legacy32_PlaneGlobals*>(kPlaneGlobals);
    if (!pg) return;
    uint32_t v = g.ceiling0;
    if (!v) { v = pg->ceilingBits; g.ceiling0 = v; }
    Legacy32_PlaneClass* c = plane->cls;
    if (Ptr(c) && c->jetEngines) v = kJetCeilingBits;
    pg->ceilingBits = v;
}

void HudFrame(Legacy32_PlaneHud* hud) {
    Legacy32_Plane* plane = hud->plane;
    if (!plane) return;
    JetAiCeiling(plane);
    if (plane != g.plane) {                                     // entered another plane
        g.plane = plane; g.vtable = plane->vtable; g.cls = plane->cls;
        g.sel = nullptr; g.announced = 0; g.selCat = 0; g.autoLeft = kAutoFrames;
    }
    ++g.frame;
    if ((g.frame & 7) == 0) Purge();
    if (Keys(plane)) return;
    if (g.autoLeft != 0 && --g.autoLeft == 0) {                // one-time selection of the first type with ammo
        const uint32_t n = Eligible(plane);
        if (n < 2) return;
        for (uint32_t i = 0; i < n; ++i) {
            if (g.k.ammo[i] > 0) { Select(i, 0); Show(i, kPre, kSufKeys); return; }
        }
        return;
    }
    if ((g.frame & 0xF) != 0 || !g.sel || g.announced) return; // every 16 frames: selected type ran dry -> say it once
    const uint32_t n = Enum(plane);
    const int i = FindSel(n);
    if (i < 0 || g.k.ammo[i] > 0) return;
    g.announced = 1;
    Show(i, kPreEmpty, kSufPress);
}

void __stdcall HudTick(Legacy32_PlaneHud* hud) {
    HudFrame(hud);
    Mirror();
}

// the release loop works on the player's selection: same plane, or same vtable + class (as the asm MINE)
bool Mine(const Legacy32_Plane* p) {
    if (!g.sel) return false;
    if (p == g.plane) return true;
    return p->vtable == g.vtable && p->cls == g.cls;
}

uint32_t __stdcall FiltSkip(Legacy32_Plane* plane, Legacy32_Device* dev) {   // 1 = skip this device
    return Mine(plane) && dev->cls != g.sel;
}

uint32_t __stdcall AfterMode(Legacy32_Plane* plane, Legacy32_Device* dev) {  // 0 stock, 1 end of loop, 2 next device +0.1 s
    if (!Mine(plane)) return 0;
    const Legacy32_DeviceClass* c = dev->cls;
    if (!Ptr(c)) return 1;   // (asm would fault; cannot happen: FILT let only the selected class through)
    return c->repeatTimeBits >= kOneBits ? 1 : 2;
}

int32_t ReadMode(const Legacy32_Plane* p) {   // the plane may be gone (mission reloaded within 16 calls): no fault
    __try { return p->mode; } __except (EXCEPTION_EXECUTE_HANDLER) { return -1; }
}

uint32_t __stdcall AimIsPlaneAim() {
    const long bad = g_badRole;
    if (bad != g_badRoleLogged && g_badRoleLogged < 50) {   // first 50 changes only
        g_badRoleLogged = bad;
        Log("wpn: GetPlayerActWeapon got %ld garbage role index(es) so far (answered \"look\" instead of faulting)", bad);
    }
    if (g.frame != g.aimLast) {          // plane HUD ran since the last call
        g.aimLast = g.frame; g.aimStale = 0;
    } else {
        if (g.aimStale >= 16) return 0;  // not in a plane any more
        ++g.aimStale;
    }
    const Legacy32_Plane* p = g.plane;
    if (!p) return 0;
    return static_cast<uint32_t>(ReadMode(p) - 4) <= 3;
}

// ---------------------------------------------------------------- thunks. Every one saves the x87/SSE state (the release
// function keeps values in xmm0) and the general registers; only the registers the replaced instructions set change.
__declspec(naked) void HudThunk() {      // "call" from 0x60ABF0 (6 bytes: call + nop) replacing mov ecx,[esi+0B8h]
    __asm {
        pushfd
        pushad
        cld
        mov ebx, esp
        sub esp, 512
        and esp, 0FFFFFFF0h
        fxsave [esp]
        push esi
        call HudTick
        fxrstor [esp]
        mov esp, ebx
        popad
        popfd
        mov ecx, [esi + 0B8h]
        ret
    }
}

__declspec(naked) void FiltThunk() {     // jmp from 0x7C0DC9 replacing mov eax,[esi] / mov edx,[eax+210h]
    __asm {
        pushad
        cld
        mov ebx, esp
        sub esp, 512
        and esp, 0FFFFFFF0h
        fxsave [esp]
        push esi
        push ebp
        call FiltSkip
        fxrstor [esp]
        mov esp, ebx
        test eax, eax
        popad                       // flags survive popad
        jnz skip
        mov eax, [esi]
        mov edx, [eax + 210h]
        jmp dword ptr [g_filtBack]
    skip:
        jmp dword ptr [g_nextDev]
    }
}

__declspec(naked) void AfterThunk() {    // jmp from 0x7C0E19 replacing mov eax,[ebp+0] / mov edx,[eax+5Ch]
    __asm {
        pushad
        cld
        mov ebx, esp
        sub esp, 512
        and esp, 0FFFFFFF0h
        fxsave [esp]
        push esi
        push ebp
        call AfterMode
        fxrstor [esp]
        mov esp, ebx
        cmp eax, 1
        popad
        jb stock
        mov byte ptr [esp + 13h], 1  // "released something" flag of the loop (does not touch flags)
        je loopend
        fld dword ptr [esp + 14h]    // next bomb of the same type 0.1 s later
        fadd dword ptr [g_gap]
        fstp dword ptr [esp + 14h]
        jmp dword ptr [g_nextDev]
    loopend:
        jmp dword ptr [g_loopEnd]
    stock:
        mov eax, [ebp + 0]
        mov edx, [eax + 5Ch]
        jmp dword ptr [g_afterBack]
    }
}

// Crash fix 07/12 20:27 (main machine, mission 1 just after "press any key", x2 speed): the game reads the role index as
// [[[0xE198C4]+50h]+44h] with no check (0x8BE3CE..0x8BE3D7); while a mission loads that object is stale and the index
// garbage (0x3DC29680) -> the original table read faulted (the asm AAMAIM replayed the same instruction). Valid roles are
// 0..6 (look, aarole, aaflakrole, artilleryrole, torpedorole, depthchargerole, invalid): anything else returns "look"
// (what the game returns for planes) and is counted (g_badRole, logged by the HUD).
__declspec(naked) void AimThunk() {      // jmp from 0x8BE3DA (luaMW_GetPlayerActWeapon) replacing mov ecx,[eax*4+0E0CFC4h]
    __asm {
        cmp eax, 6
        ja badrole
        mov ecx, dword ptr [eax * 4 + 0E0CFC4h]
        jmp roleok
    badrole:
        mov ecx, dword ptr ds:[0E0CFC4h]    // role 0 "look"
        lock inc dword ptr [g_badRole]
    roleok:
        pushad
        cld
        mov ebx, esp
        sub esp, 512
        and esp, 0FFFFFFF0h
        fxsave [esp]
        call AimIsPlaneAim
        fxrstor [esp]
        mov esp, ebx
        test eax, eax
        popad
        jz back
        lea ecx, g_planeAim
    back:
        jmp dword ptr [g_aimBack]
    }
}

}  // namespace
uint32_t __cdecl RoleName(uint32_t index) {      // AimThunk as plain C++
    if (index > 6) { InterlockedIncrement(&g_badRole); index = 0; }
    const uint32_t name = At<uint32_t>(0xE0CFC4 + index * 4);
    return AimIsPlaneAim() ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_planeAim)) : name;
}
bool OwnsAimSite() {
    const auto* p = reinterpret_cast<const uint8_t*>(kHookAim);
    int32_t rel; memcpy(&rel, p + 1, 4);
    return p[0] == 0xE9 && kHookAim + 5 + rel == reinterpret_cast<uintptr_t>(&AimThunk);
}
namespace {
// ---------------------------------------------------------------- install
struct Site {
    const char* name;
    uintptr_t at;
    uint8_t len;
    uint8_t op;            // E8 call / E9 jmp
    uint8_t orig[8];       // stock bytes
    uintptr_t asmTarget;   // the asm patch: op rel32(asmTarget) + nops
    const void* cpp;
};

void Encode(uint8_t* out, const Site& s, uintptr_t target) {
    out[0] = s.op;
    const int32_t rel = static_cast<int32_t>(target - (s.at + 5));
    memcpy(out + 1, &rel, 4);
    for (int i = 5; i < s.len; ++i) out[i] = 0x90;
}

bool BssMirrorUsable() {
    MEMORY_BASIC_INFORMATION mi{};
    if (!VirtualQuery(reinterpret_cast<void*>(kAsmBss), &mi, sizeof mi)) return false;
    const DWORD w = PAGE_READWRITE | PAGE_EXECUTE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_WRITECOPY;
    return mi.State == MEM_COMMIT && mi.Type == MEM_IMAGE && (mi.Protect & w) != 0 &&
           reinterpret_cast<uintptr_t>(mi.BaseAddress) + mi.RegionSize >= kAsmBss + sizeof(Legacy32_AsmWpnBss);
}
}  // namespace

void Install() {
    for (int k = 0; k < kGroups; ++k) {
        static const char* const key[kGroups] = {"key1", "key2", "key3"};
        g_vk[k] = IniInt("wpn", key[k], g_vk[k]);
    }
    g_logMax = static_cast<uint32_t>(IniInt("wpn", "log_texts", 100));
    Site sites[] = {
        {"wpn hud", kHookHud, 6, 0xE8, {0x8B, 0x8E, 0xB8, 0x00, 0x00, 0x00}, kAsmHud, &HudThunk},
        {"wpn filt", kHookFilt, 8, 0xE9, {0x8B, 0x06, 0x8B, 0x90, 0x10, 0x02, 0x00, 0x00}, kAsmFilt, &FiltThunk},
        {"wpn after", kHookAfter, 6, 0xE9, {0x8B, 0x45, 0x00, 0x8B, 0x50, 0x5C}, kAsmAfter, &AfterThunk},
        {"wpn aim", kHookAim, 7, 0xE9, {0x8B, 0x0C, 0x85, 0xC4, 0xCF, 0xE0, 0x00}, kAsmAim, &AimThunk},
    };
    const char* found[4];
    for (int i = 0; i < 4; ++i) {   // all four checked before any is written: C++ takes all sites or none
        const Site& s = sites[i];
        uint8_t asmBytes[8];
        Encode(asmBytes, s, s.asmTarget);
        const auto* p = reinterpret_cast<const uint8_t*>(s.at);
        if (memcmp(p, s.orig, s.len) == 0) found[i] = "stock";
        else if (memcmp(p, asmBytes, s.len) == 0) found[i] = "asm";
        else {
            char hex[3 * 8 + 1] = {};
            for (int j = 0; j < s.len; ++j) wsprintfA(hex + 3 * j, "%02X ", p[j]);
            Log("%s: unknown bytes at %08X (%s) - C++ weapon selection NOT installed, the exe code stays", s.name, s.at, hex);
            return;
        }
    }
    g_mirror = BssMirrorUsable();
    DWORD old[4];
    for (int i = 0; i < 4; ++i) {   // make all four writable first, so a failure leaves every site as it was
        if (!VirtualProtect(reinterpret_cast<void*>(sites[i].at), sites[i].len, PAGE_EXECUTE_READWRITE, &old[i])) {
            Log("%s: VirtualProtect failed %lu - C++ weapon selection NOT installed", sites[i].name, GetLastError());
            for (int j = 0; j < i; ++j) VirtualProtect(reinterpret_cast<void*>(sites[j].at), sites[j].len, old[j], &old[j]);
            return;
        }
    }
    for (int i = 0; i < 4; ++i) {
        const Site& s = sites[i];
        uint8_t bytes[8];
        Encode(bytes, s, reinterpret_cast<uintptr_t>(s.cpp));
        auto* p = reinterpret_cast<uint8_t*>(s.at);
        memcpy(p, bytes, s.len);
        VirtualProtect(p, s.len, old[i], &old[i]);
        FlushInstructionCache(GetCurrentProcess(), p, s.len);
        Log("%s: %08X was %s -> C++ %08X", s.name, s.at, found[i], reinterpret_cast<uintptr_t>(s.cpp));
    }
    Log("wpn: C++ weapon selection active (keys %d/%d/%d, asm bss mirror for CEILJET %s)", g_vk[0], g_vk[1], g_vk[2], g_mirror ? "on" : "off");
}

void SetExtraKeySource(KeySourceFn fn) {
    g_extraKey = fn;
    Log("wpn: extra key source %s", fn ? "set (test automation)" : "cleared");
}

namespace test {
Thunks Get() { return {reinterpret_cast<void*>(&HudThunk), reinterpret_cast<void*>(&FiltThunk), reinterpret_cast<void*>(&AfterThunk), reinterpret_cast<void*>(&AimThunk)}; }
void Reset(bool mirror) { g = State{}; g_mirror = mirror; }
}  // namespace test
}  // namespace ultra::wpn
