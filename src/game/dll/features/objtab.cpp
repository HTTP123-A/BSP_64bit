// objtab.cpp (L 11/12, coordinator + auto-test): diagnostics for the front-end screen table 0xE18B60..0xE18CDC (95 slots).
// auto-test: IJN01 seed 12 crashes ~125 s in both arms at 0x4F891E (mov eax,[edx+20h], edx=0): the updater 0x4F8872 walks the
// table and calls obj->vtbl[0x20/4](dt) on an object that was freed without its base destructor (0x4F71A0 / 0x4F75E0, which
// clear the slot), so the slot still points at it.
// [objtab] enabled=1 (default 0): replaces three tiny exe functions with identical C++ that also logs (EAX results kept):
//   0x4F71D0 Register   thiscall(this) ret 0: slot = this->vtbl[0](); table[slot] = this; returns slot (EAX)
//   0x4F71A0 BaseDtor   thiscall(this) ret 0: *this = 0xCEAE54; clear every slot == this; EAX = 0xE18CDC (loop end)
//   0x4F75E0 ScalarDtor thiscall(this, flags) ret 4: same, then operator delete 0xBF65AC if flags & 1; returns this
// Every registration logs slot, object, class vtable and the slot's previous occupant; every unregistration logs the class.
// A scan thread (scan_ms, default 1000) flags a slot whose object no longer has an exe vtable (0, outside the image, or the base
// vtable 0xCEAE54) and names the class that registered it. On an AV inside the updater (0x4F8860..0x4F8A00) the vectored
// handler writes the table once to objtab_crash.txt next to the exe, lock-free (slot, ptr, vtbl, [4], [5], registering class). Lines capped (max_lines, default 3000).
// CHUA THU in game.
#include "bsp_ckpt.h"
#include "../ultra.h"
#include <windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdarg>
#include <cstring>

namespace ultra::objtab {
namespace {
constexpr uintptr_t kTable = 0xE18B60, kTableEnd = 0xE18CDC, kBaseVt = 0xCEAE54, kDelete = 0xBF65AC;
constexpr int kSlots = static_cast<int>((kTableEnd - kTable) / 4);   // 95
constexpr uintptr_t kImgLo = 0x400000, kImgHi = 0x1300000;
uint32_t* const g_tab = reinterpret_cast<uint32_t*>(kTable);
volatile uint32_t g_regVt[kSlots];     // class vtable of the object that last registered each slot
volatile DWORD g_regTick[kSlots];
volatile uint32_t g_flagged[kSlots];   // object already reported stale for this slot
volatile LONG g_lines, g_regs, g_unregs, g_stale, g_dumped, g_outOfRange;
LONG g_maxLines = 3000;

void Line(const char* fmt, ...) {
    if (InterlockedIncrement(&g_lines) > g_maxLines) return;
    char buf[512];
    va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    Log("objtab %s", buf);
}
// SEH-guarded read (no C++ objects in this function)
bool Read32(uintptr_t a, uint32_t* out) {
    __try { *out = *reinterpret_cast<volatile uint32_t*>(a); return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}
bool ExeVt(uint32_t vt) { return vt >= kImgLo && vt < kImgHi && vt != kBaseVt; }

// 0x4F71D0: push esi; mov esi,ecx; mov eax,[esi]; mov edx,[eax]; call edx; mov [eax*4+E18B60],esi; pop esi; ret
uint32_t __fastcall Register(void* self, void*) {
    BSP_CKPT(kObjRegister, reinterpret_cast<uintptr_t>(self), 0);
    const uint32_t vt = *reinterpret_cast<uint32_t*>(self);
    using SlotFn = uint32_t(__fastcall*)(void*, void*);   // thiscall, no stack args == fastcall(ecx, edx)
    const uint32_t slot = reinterpret_cast<SlotFn>(static_cast<uintptr_t>(*reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(vt))))(self, nullptr);
    const uint32_t prev = g_tab[slot];
    g_tab[slot] = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    InterlockedIncrement(&g_regs);
    if (slot < static_cast<uint32_t>(kSlots)) { g_regVt[slot] = vt; g_regTick[slot] = GetTickCount(); g_flagged[slot] = 0; }
    else {   // DX11 11/12: the exe writes past the 95-slot table here (no bound check, same as the exe) - a UAF suspect
        InterlockedIncrement(&g_outOfRange);
        Line("OUT OF RANGE slot=%u obj=%p vt=%08X wrote %08X (past table end %08X)", slot, self, vt,
             static_cast<unsigned>(kTable + 4u * slot), static_cast<unsigned>(kTableEnd));
    }
    uint32_t pvt = 0;
    if (prev) Read32(prev, &pvt);
    Line("reg slot=%u obj=%p vt=%08X prev=%08X prev_vt=%08X%s", slot, self, vt, prev, pvt,
         prev && prev != reinterpret_cast<uintptr_t>(self) ? " (overwritten while live)" : "");
    return slot;
}
int ClearSlots(void* self) {
    int n = 0;
    for (int i = 0; i < kSlots; ++i)
        if (g_tab[i] == static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self))) { g_tab[i] = 0; ++n; }
    return n;
}
// 0x4F71A0: mov [ecx],CEAE54; clear slots == ecx; ret  (EAX = 0xE18CDC at exit)
uint32_t __fastcall BaseDtor(void* self, void*) {
    BSP_CKPT(kObjDtor, reinterpret_cast<uintptr_t>(self), 0);
    const uint32_t vt = *reinterpret_cast<uint32_t*>(self);
    *reinterpret_cast<uint32_t*>(self) = kBaseVt;
    const int n = ClearSlots(self);
    InterlockedIncrement(&g_unregs);
    Line("unreg obj=%p vt=%08X slots=%d via 4F71A0", self, vt, n);
    return static_cast<uint32_t>(kTableEnd);
}
// 0x4F75E0: same + operator delete if (flags & 1); ret 4; EAX = this
void* __fastcall ScalarDtor(void* self, void*, uint32_t flags) {
    const uint32_t vt = *reinterpret_cast<uint32_t*>(self);
    *reinterpret_cast<uint32_t*>(self) = kBaseVt;
    const int n = ClearSlots(self);
    InterlockedIncrement(&g_unregs);
    Line("unreg obj=%p vt=%08X slots=%d via 4F75E0 flags=%u", self, vt, n, flags);
    if (flags & 1) reinterpret_cast<void(__cdecl*)(void*)>(kDelete)(self);
    return self;
}

// DX11 11/12: the crash dump takes no lock (Log has one): text goes into a static buffer and straight to objtab_crash.txt
// next to the exe with CreateFile/WriteFile. Called once (g_dumped).
char g_dump[16384];
char g_dumpPath[MAX_PATH];
int DumpAppend(int at, const char* fmt, ...) {
    if (at >= static_cast<int>(sizeof g_dump) - 1) return at;
    va_list ap; va_start(ap, fmt);
    const int n = _vsnprintf_s(g_dump + at, sizeof g_dump - at, _TRUNCATE, fmt, ap);
    va_end(ap);
    return n < 0 ? static_cast<int>(sizeof g_dump) - 1 : at + n;
}
void DumpTable(const CONTEXT* c, uintptr_t at) {
    int n = DumpAppend(0, "objtab AV at %08X in the screen updater (edx=%08X ecx=%08X esi=%08X edi=%08X) tick=%lu\r\n",
                       static_cast<unsigned>(at), c->Edx, c->Ecx, c->Esi, c->Edi, GetTickCount());
    for (int i = 0; i < kSlots; ++i) {
        const uint32_t p = g_tab[i];
        if (!p) continue;
        uint32_t vt = 0, f4 = 0, f5 = 0;
        const bool r = Read32(p, &vt); Read32(p + 16, &f4); Read32(p + 20, &f5);
        n = DumpAppend(n, "  slot=%d ptr=%08X vt=%08X%s [4]=%08X [5]=%08X reg_vt=%08X reg_age_ms=%lu\r\n", i, p, vt,
                       r ? (ExeVt(vt) ? "" : " BAD") : " UNREADABLE", f4, f5, g_regVt[i], static_cast<unsigned long>(GetTickCount() - g_regTick[i]));
    }
    n = DumpAppend(n, "  regs=%ld unregs=%ld stale=%ld out_of_range=%ld\r\n", g_regs, g_unregs, g_stale, g_outOfRange);
    HANDLE h = CreateFileA(g_dumpPath, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, g_dump, static_cast<DWORD>(n), &w, nullptr); FlushFileBuffers(h); CloseHandle(h); }
}
void Scan() {
    for (int i = 0; i < kSlots; ++i) {
        const uint32_t p = g_tab[i];
        if (!p || g_flagged[i] == p) continue;
        uint32_t vt = 0;
        const bool r = Read32(p, &vt);
        if (r && ExeVt(vt)) continue;
        g_flagged[i] = p;
        InterlockedIncrement(&g_stale);
        Line("STALE slot=%d ptr=%08X vt=%08X%s registered by vt=%08X %lu ms ago", i, p, vt, r ? "" : " (unreadable)",
             g_regVt[i], static_cast<unsigned long>(GetTickCount() - g_regTick[i]));
    }
}
DWORD WINAPI ScanThread(void* arg) {
    const DWORD ms = static_cast<DWORD>(reinterpret_cast<uintptr_t>(arg));
    DWORD last = GetTickCount();
    for (;;) {
        Sleep(ms);
        Scan();
        if (GetTickCount() - last >= 20000) {
            last = GetTickCount();
            Log("BSPCHECK objtab_regs=%ld objtab_unregs=%ld objtab_stale=%ld objtab_dumped=%ld objtab_out_of_range=%ld", g_regs, g_unregs, g_stale, g_dumped, g_outOfRange);
        }
    }
}
LONG CALLBACK OnException(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    const uintptr_t at = reinterpret_cast<uintptr_t>(e->ExceptionRecord->ExceptionAddress);
    if (at >= 0x4F8860 && at < 0x4F8A00 && InterlockedExchange(&g_dumped, 1) == 0) {
        DumpTable(e->ContextRecord, at);
    }
    return EXCEPTION_CONTINUE_SEARCH;   // only noted: the game's own handlers still run
}
}  // namespace

void Install() {
    if (!IniInt("objtab", "enabled", 0)) return;
    g_maxLines = IniInt("objtab", "max_lines", 3000);
    GetModuleFileNameA(nullptr, g_dumpPath, MAX_PATH);
    if (char* sl = strrchr(g_dumpPath, '\\')) strcpy_s(sl + 1, MAX_PATH - (sl + 1 - g_dumpPath), "objtab_crash.txt");
    static const uint8_t kReg[] = {0x56, 0x8B, 0xF1, 0x8B, 0x06};                              // push esi; mov esi,ecx; mov eax,[esi]
    static const uint8_t kBase[] = {0xC7, 0x01, 0x54, 0xAE, 0xCE, 0x00};                         // mov dword [ecx],0CEAE54h
    static const uint8_t kScalar[] = {0x56, 0x8B, 0xF1, 0xC7, 0x06, 0x54, 0xAE, 0xCE, 0x00};    // push esi; mov esi,ecx; mov [esi],0CEAE54h
    int ok = 0;
    ok += HookJmp("objtab_reg", 0x4F71D0, kReg, sizeof kReg, reinterpret_cast<const void*>(&Register));
    ok += HookJmp("objtab_base", 0x4F71A0, kBase, sizeof kBase, reinterpret_cast<const void*>(&BaseDtor));
    ok += HookJmp("objtab_scalar", 0x4F75E0, kScalar, sizeof kScalar, reinterpret_cast<const void*>(&ScalarDtor));
    AddVectoredExceptionHandler(1, &OnException);
    const int ms = IniInt("objtab", "scan_ms", 1000);
    if (HANDLE h = CreateThread(nullptr, 0, &ScanThread, reinterpret_cast<void*>(static_cast<uintptr_t>(ms < 100 ? 100 : ms)), 0, nullptr)) CloseHandle(h);
    for (int i = 0; i < kSlots; ++i) if (g_tab[i]) { uint32_t vt = 0; Read32(g_tab[i], &vt); g_regVt[i] = vt; g_regTick[i] = GetTickCount(); }
    Log("objtab: %d/3 hooks (4F71D0 reg, 4F71A0 / 4F75E0 dtors), scan %d ms, crash dump for 4F8860..4F8A00. CHUA THU", ok, ms);
    Log("BSPCHECK objtab_hooked=%d", ok);
}
}  // namespace ultra::objtab
