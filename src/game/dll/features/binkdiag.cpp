#define CINTERFACE
#include "../ultra.h"
#include <mmsystem.h>
#include <dsound.h>
#include <atomic>
#include <bit>
#include <cstdio>
#include <cstring>

namespace ultra::binkdiag {
namespace {
std::atomic<long> opens{}, volumes{}, zeroVolumes{}, creates{}, remaining{};
bool detail() {
    long n = remaining.load();
    while (n > 0) {
        if (remaining.compare_exchange_weak(n, n - 1)) return true;
    }
    return false;
}

void* (WINAPI *openBink)(const char*, DWORD);
void (WINAPI *setTracks)(DWORD, DWORD*);
void (WINAPI *setVolume)(void*, DWORD, int);
int (WINAPI *setSystem)(FARPROC, DWORD);

// [binkdiag] no_audio (default 0; L 12/12, win4060 title stuck: the exe never logged "Playing movie", i.e. BinkWait
// (0xA4CD89) never released the first frame of the title's background movie; Bink paces video by its sound clock). 1 =
// open every movie with no sound track (BinkSetSoundTrack(0, 0) right before BinkOpen), so Bink paces by the system clock.
bool g_noAudio;
void* WINAPI onOpen(const char* file, DWORD flags) {
    ++opens;
    if (g_noAudio && setTracks) setTracks(0, nullptr);
    void* handle = openBink(file, flags);
    if (detail()) {
        // Bink can also take a file handle or a memory image.
        if (!file || (flags & (0x00800000u | 0x04000000u)))
            Log("binkdiag BinkOpen source=%p flags=0x%08lX handle=%p", file, flags, handle);
        else
            Log("binkdiag BinkOpen file=%.700s flags=0x%08lX handle=%p", file, flags, handle);
    }
    return handle;
}
void WINAPI onTracks(DWORD count, DWORD* ids) {
    setTracks(count, ids);
    if (!detail()) return;
    char list[384]{};
    size_t used = 0;
    // This DLL consumes at most 32 IDs (RVA D320).
    for (DWORD i = 0; i < count && i < 32; ++i)
        used += sprintf_s(list + used, sizeof(list) - used, "%s%lu", i ? "," : "", ids[i]);
    Log("binkdiag BinkSetSoundTrack count=%lu ids=[%s]", count, list);
}
void WINAPI onVolume(void* handle, DWORD track, int volume) {
    ++volumes;
    if (!volume) ++zeroVolumes;
    setVolume(handle, track, volume);
    if (detail()) Log("binkdiag BinkSetVolume handle=%p track=%lu volume=%d", handle, track, volume);
}
int WINAPI onSystem(FARPROC fn, DWORD param) {
    int result = setSystem(fn, param);
    if (detail()) Log("binkdiag BinkSetSoundSystem fn=%p param=%lu result=%d", std::bit_cast<void*>(fn), param, result);
    return result;
}

using Table = IDirectSoundVtbl;
struct Record {
    Table* table;
    decltype(Table::CreateSoundBuffer) buffer;
    decltype(Table::SetCooperativeLevel) coop;
    Record* next;
};
SRWLOCK lock = SRWLOCK_INIT;
Record* records{};
std::atomic<HWND> creationForeground{};
Record* find(Table* table) {
    for (auto* p = records; p; p = p->next)
        if (p->table == table) return p;
    return nullptr;
}
Record originals(IDirectSound* device) {
    AcquireSRWLockShared(&lock);
    Record result = *find(device->lpVtbl);
    ReleaseSRWLockShared(&lock);
    return result;
}
HRESULT WINAPI onBuffer(IDirectSound* device, LPCDSBUFFERDESC desc, LPDIRECTSOUNDBUFFER* out, IUnknown* outer) {
    DWORD flags = desc ? desc->dwFlags : 0;
    DWORD bytes = desc ? desc->dwBufferBytes : 0;
    HRESULT hr = originals(device).buffer(device, desc, out, outer);
    if (detail()) Log("binkdiag CreateSoundBuffer device=%p flags=0x%08lX GLOBALFOCUS=%d CTRLVOLUME=%d bytes=%lu hr=0x%08lX",
        device, flags, !!(flags & DSBCAPS_GLOBALFOCUS), !!(flags & DSBCAPS_CTRLVOLUME), bytes, hr);
    return hr;
}
HRESULT WINAPI onCoop(IDirectSound* device, HWND hwnd, DWORD level) {
    HWND foreground = GetForegroundWindow();
    HRESULT hr = originals(device).coop(device, hwnd, level);
    if (detail()) Log("binkdiag SetCooperativeLevel device=%p hwnd=%p level=%lu foreground=%p last_create_foreground=%p hr=0x%08lX",
        device, hwnd, level, foreground, creationForeground.load(), hr);
    return hr;
}
bool patchDevice(IDirectSound* device) {
    Table* table = device->lpVtbl;
    AcquireSRWLockExclusive(&lock);
    Record* record = find(table);
    if (record && table->CreateSoundBuffer == onBuffer && table->SetCooperativeLevel == onCoop) {
        ReleaseSRWLockExclusive(&lock);
        return true;
    }
    DWORD old;
    bool ok = false;
    if (!record) {
        record = static_cast<Record*>(HeapAlloc(GetProcessHeap(), 0, sizeof(Record)));
        if (record) {
            *record = {table, nullptr, nullptr, records};
            records = record;
        }
    }
    if (record && VirtualProtect(table, sizeof(Table), PAGE_READWRITE, &old)) {
        if (table->CreateSoundBuffer != onBuffer) record->buffer = table->CreateSoundBuffer;
        if (table->SetCooperativeLevel != onCoop) record->coop = table->SetCooperativeLevel;
        InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&table->CreateSoundBuffer), std::bit_cast<void*>(&onBuffer));
        InterlockedExchangePointer(reinterpret_cast<void* volatile*>(&table->SetCooperativeLevel), std::bit_cast<void*>(&onCoop));
        ok = VirtualProtect(table, sizeof(Table), old, &old) != FALSE;
    }
    ReleaseSRWLockExclusive(&lock);
    return ok;
}

std::atomic<decltype(&DirectSoundCreate)> createSound{};
HRESULT WINAPI onCreate(LPCGUID guid, IDirectSound** out, IUnknown* outer) {
    ++creates;
    HWND foreground = GetForegroundWindow();
    HRESULT hr = createSound.load()(guid, out, outer);
    IDirectSound* device = SUCCEEDED(hr) && out ? *out : nullptr;
    bool patched = false;
    if (device) {
        creationForeground = foreground;
        patched = patchDevice(device);
    }
    if (detail()) Log("binkdiag DirectSoundCreate device=%p create_foreground=%p hr=0x%08lX patched=%d", device, foreground, hr, patched);
    return hr;
}
FARPROC WINAPI onLookup(HMODULE module, LPCSTR name) {
    FARPROC real = GetProcAddress(module, name);
    if (real && reinterpret_cast<uintptr_t>(name) > 0xffff && !strcmp(name, "DirectSoundCreate")
        && module == GetModuleHandleA("dsound.dll")) {
        createSound = std::bit_cast<decltype(&DirectSoundCreate)>(real);
        return std::bit_cast<FARPROC>(&onCreate);
    }
    return real;
}
template<class Fn>
void attach(HMODULE bink, const char* name, Fn& original, Fn hook) {
    original = std::bit_cast<Fn>(GetProcAddress(bink, name));
    bool ok = original && PatchIat("binkw32.dll", std::bit_cast<void*>(original), std::bit_cast<void*>(hook));
    if (detail()) Log("binkdiag import name=%s patched=%d", name, ok);
}
DWORD WINAPI report(void*) {
    for (;;) {
        Sleep(20000);
        Log("BSPCHECK binkdiag_opens=%ld binkdiag_setvolume=%ld binkdiag_vol0=%ld binkdiag_dscreate=%ld",
            opens.load(), volumes.load(), zeroVolumes.load(), creates.load());
    }
}
// ---- [bink] stall_fix (default 1; L 12/12 from DX11's win4060 diagnosis): the exe opens movies with a sound track
// (0xA4CAC6 BinkSetSoundTrack(1,..), 0xA4CAE5 BinkOpen(.., SNDTRACK)) on Bink's own DirectSound on the DEFAULT endpoint
// (0x73DFC1 BinkSetSoundSystem(BinkOpenDirectSound, 0)). On win4060 that endpoint is a sleeping HDMI monitor: it reports
// OK but its play cursor never moves, Bink paces video by that clock, so BinkWait (IAT 0xCE23B0) never returns 0, the
// title movie never shows frame 1 ("Playing movie" never logged) and the title never offers Press Start.
// Watchdog on the exe's BinkWait import: per handle, if BinkWait keeps saying "wait" while FrameNum (BINK+0xC) does not
// move for > stall_ms (750; a frame is 33 ms), BinkSetSoundOnOff(h, 0) once: Bink falls back to the system clock and the
// movie plays on, silent only where the endpoint is stuck. One log line per handle.
int (WINAPI *realWait)(void*);
int (WINAPI *soundOnOff)(void*, int);
DWORD g_stallMs = 750;
// DX11 review 113111B5: a PAUSED movie (BinkPause, IAT 0xCE23BC: pause menu in a cutscene, alt-tab) also waits with a
// still FrameNum -> paused slots are not timed, and unpausing restarts the clock; BinkClose (IAT 0xCE23CC) frees the slot
// first, so a new movie at a recycled address starts clean.
struct Watch { void* h; unsigned frame; DWORD since; bool fixed; bool paused; };
int (WINAPI *realPause)(void*, int);
void (WINAPI *realClose)(void*);
Watch g_watch[8];
SRWLOCK g_watchLock = SRWLOCK_INIT;
std::atomic<long> stallFixes{};
Watch* SlotFor(void* h, unsigned frame, DWORD now) {   // under g_watchLock: h's slot, or a free / the oldest one, reset
    for (auto& x : g_watch) if (x.h == h) return &x;
    Watch* w = &g_watch[0];
    for (auto& x : g_watch) { if (!x.h) { w = &x; break; } if (x.since < w->since) w = &x; }
    *w = {h, frame, now, false, false};
    return w;
}
int WINAPI onWait(void* h) {
    const int r = realWait(h);
    if (!h) return r;
    const unsigned frame = *static_cast<const unsigned*>(static_cast<const void*>(static_cast<const char*>(h) + 0xC));
    const DWORD now = GetTickCount();
    AcquireSRWLockExclusive(&g_watchLock);
    Watch* w = SlotFor(h, frame, now);
    bool fire = false;
    if (w->paused || r == 0 || frame != w->frame) { w->frame = frame; w->since = now; }
    else if (!w->fixed && now - w->since > g_stallMs) { w->fixed = true; fire = true; }
    ReleaseSRWLockExclusive(&g_watchLock);
    if (fire) {
        soundOnOff(h, 0);
        ++stallFixes;
        Log("bink audio clock stalled (movie %p, frame %u, BinkWait waiting %lu ms): sound off for this movie -> system clock", h, frame, g_stallMs);
    }
    return r;
}
int WINAPI onPause(void* h, int pause) {
    const int r = realPause(h, pause);
    AcquireSRWLockExclusive(&g_watchLock);
    if (h) {   // DX11: a movie may be paused (0xA4CB60 SetPaused) before its first BinkWait -> create its slot here too
        const unsigned frame = *static_cast<const unsigned*>(static_cast<const void*>(static_cast<const char*>(h) + 0xC));
        Watch* w = SlotFor(h, frame, GetTickCount());
        w->paused = pause != 0; w->since = GetTickCount();
    }
    ReleaseSRWLockExclusive(&g_watchLock);
    return r;
}
void WINAPI onClose(void* h) {
    AcquireSRWLockExclusive(&g_watchLock);
    for (auto& x : g_watch) if (h && x.h == h) x = {};
    ReleaseSRWLockExclusive(&g_watchLock);
    realClose(h);
}
} // namespace

void InstallStallFix() {
    if (!IniInt("bink", "stall_fix", 1)) { Log("bink: stall_fix off"); return; }
    HMODULE bink = GetModuleHandleA("binkw32.dll");
    if (!bink) return;
    realWait = std::bit_cast<decltype(realWait)>(GetProcAddress(bink, "_BinkWait@4"));
    soundOnOff = std::bit_cast<decltype(soundOnOff)>(GetProcAddress(bink, "_BinkSetSoundOnOff@8"));
    const int ms = IniInt("bink", "stall_ms", 750);
    g_stallMs = ms >= 200 ? static_cast<DWORD>(ms) : 750;
    realPause = std::bit_cast<decltype(realPause)>(GetProcAddress(bink, "_BinkPause@8"));
    realClose = std::bit_cast<decltype(realClose)>(GetProcAddress(bink, "_BinkClose@4"));
    // pause + close tracking first: without them the watchdog must not run (a pause would mute a cutscene)
    const bool track = realPause && realClose
        && PatchIat("binkw32.dll", std::bit_cast<void*>(realPause), std::bit_cast<void*>(&onPause))
        && PatchIat("binkw32.dll", std::bit_cast<void*>(realClose), std::bit_cast<void*>(&onClose));
    const bool ok = track && realWait && soundOnOff && PatchIat("binkw32.dll", std::bit_cast<void*>(realWait), std::bit_cast<void*>(&onWait));
    Log("bink: stall_fix %s (a movie whose audio clock does not advance for %lu ms switches to the system clock)", ok ? "on" : "NOT installed", g_stallMs);
}

void Install() {
    InstallStallFix();
    if (!IniInt("binkdiag", "enabled", 0)) return;
    static std::atomic_flag installed{};
    if (installed.test_and_set()) return;
    remaining = IniInt("binkdiag", "max_lines", 400);
    g_noAudio = IniInt("binkdiag", "no_audio", 0) != 0;
    if (g_noAudio) Log("binkdiag: no_audio=1: movies open without a sound track (Bink paces them by the system clock)");
    HMODULE bink = GetModuleHandleA("binkw32.dll");
    if (bink) {
        FARPROC lookup = GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetProcAddress");
        bool ok = lookup && PatchIat("KERNEL32.dll", std::bit_cast<void*>(lookup), std::bit_cast<void*>(&onLookup), bink);
        if (detail()) Log("binkdiag import module=binkw32 name=GetProcAddress patched=%d", ok);
        attach(bink, "_BinkSetSoundSystem@8", setSystem, onSystem);
        attach(bink, "_BinkSetSoundTrack@8", setTracks, onTracks);
        attach(bink, "_BinkSetVolume@12", setVolume, onVolume);
        attach(bink, "_BinkOpen@8", openBink, onOpen);
    } else if (detail()) Log("binkdiag binkw32 missing");
    HANDLE thread = CreateThread(nullptr, 0, report, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
    else if (detail()) Log("binkdiag reporter failed error=%lu", GetLastError());
}
} // namespace ultra::binkdiag
