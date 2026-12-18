// entry_input.cpp - the game's DirectInput keyboard / mouse answered from BSP.exe's input ring. x64_s2s3_1312. CHUA THU in game.
// Why: in mode s2 the window the player sees belongs to BSP.exe, so the game's own DirectInput (cooperative level FOREGROUND)
// gets nothing. BSP.exe reads Raw Input and writes InputRing + InputSnapshot (entry_ipc.h); the objects below stand between the
// exe and the real DirectInput. The exe is not patched: it only gets another IDirectInput8A pointer.
//   keyboard, mouse : state from the ring. A tap that began and ended between two polls is seen as down in one poll, up in the next.
//   others (sticks) : the real device; FOREGROUND becomes BACKGROUND, and while BSP.exe is not in front they answer "not
//                     acquired", as a FOREGROUND device does today.
// What the exe calls: FACTS_exe.md 3 (Poll, Acquire, GetDeviceState 256 / 20, SetDataFormat, SetCooperativeLevel).
#ifndef DIRECTINPUT_VERSION
#define DIRECTINPUT_VERSION 0x0800
#endif
#include <windows.h>
#include <dinput.h>
#include <cstring>
#include <new>
#include "entry_input.h"
#include "entry_link.h"
#include "ultra.h"
#include "../../entry_x64/common/entry_ipc.h"

namespace ultra::entryinput {
namespace {
using bspe::EntryBlock;
// dxguid.lib is not linked: the few ids we need (dinput.h)
constexpr GUID kIidUnknown = {0x00000000, 0x0000, 0x0000, {0xC0, 0, 0, 0, 0, 0, 0, 0x46}};
constexpr GUID kIidDI8A = {0xBF798030, 0x483A, 0x4DA2, {0xAA, 0x99, 0x5D, 0x64, 0xED, 0x36, 0x97, 0x00}};
constexpr GUID kIidDev8A = {0x54D41080, 0xDC15, 0x4833, {0xA4, 0x1B, 0x74, 0x8F, 0x73, 0xA3, 0x81, 0x79}};
constexpr GUID kSysKeyboard = {0x6F1D2B61, 0xD5A0, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};
constexpr GUID kSysMouse = {0x6F1D2B60, 0xD5A0, 0x11CF, {0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};

bool g_wrapped;

int64_t Now() { LARGE_INTEGER q; QueryPerformanceCounter(&q); return q.QuadPart; }

// ---------------------------------------------------------------- one key or button
// cur = the player's key now, rep = what the last poll told the game, n = changes the game has not seen yet.
// Always: rep ^ (n & 1) == cur. At most 4 are kept (a double click made during one long frame stays a double click; more than
// that is cut to the last ones, so a long loading does not replay old taps).
struct Latch {
    bool cur, rep;
    uint8_t n;
    void Set(bool down) { if (down != cur) { cur = down; n = n < 4 ? n + 1 : 3; } }
    bool Take() { if (n) { rep = !rep; --n; } return rep; }
    void Idle() { rep = false; n = cur ? 1 : 0; }        // the game sees "up"; a key still held is a new press afterwards
};

// ---------------------------------------------------------------- latency: 16 steps per power of two, microseconds
struct Histogram {
    uint32_t count[28 * 16];
    uint32_t total;
    static uint32_t Slot(uint32_t us) {
        if (us < 16) return us;
        unsigned long b; _BitScanReverse(&b, us);        // b >= 4
        const uint32_t s = (b - 3) * 16 + ((us >> (b - 4)) & 15);
        return s < 28 * 16 ? s : 28 * 16 - 1;
    }
    static uint32_t Value(uint32_t s) { return s < 16 ? s : (16 + (s & 15)) << (s / 16 - 1); }   // lower edge of the slot
    void Add(uint32_t us) { ++count[Slot(us)]; ++total; }
    uint32_t Percentile(uint32_t p) const {
        const uint64_t want = (uint64_t(total) * p + 99) / 100;
        uint64_t sum = 0;
        for (uint32_t i = 0; i < 28 * 16; ++i) if ((sum += count[i]) >= want && want) return Value(i);
        return 0;
    }
};

// ---------------------------------------------------------------- the one reader of the ring (keyboard and mouse object share it)
struct Reader {
    SRWLOCK lock = SRWLOCK_INIT;
    Latch key[256], button[8];
    uint32_t takenX, takenY, takenWheel;                 // sum of all movement read so far = the snapshot's accumulators (wrap around)
    uint32_t x, y, wheel;                                // movement since the last mouse poll
    uint32_t droppedSeen, droppedAtStart, resyncs, events;
    bool started;
    int64_t lastReport, freq;
    Histogram lat;

    void Apply(const bspe::InputEvent& e) {
        if (e.device == bspe::kDevKeyboard) { if (e.code < 256) key[e.code].Set(e.x != 0); return; }
        if (e.device != bspe::kDevMouse) return;
        if (e.code == 0) { x += e.x; y += e.y; takenX += e.x; takenY += e.y; }
        else if (e.code <= 8) button[e.code - 1].Set(e.x != 0);
        else if (e.code == 9) { wheel += e.x; takenWheel += e.x; }
    }
    void Pop(EntryBlock* b, int64_t now, uint32_t upTo, bool apply) {
        bspe::InputEvent e;
        while (static_cast<int32_t>(upTo - b->input.readPos) > 0 && bspe::InputPop(b, &e)) {
            if (!apply) continue;
            ++events;
            const int64_t us = (now - static_cast<int64_t>(e.qpc)) * 1000000 / freq;
            lat.Add(us < 0 ? 0 : us > 0x7FFFFFFF ? 0x7FFFFFFF : static_cast<uint32_t>(us));
            Apply(e);
        }
    }
    // BSP.exe lost events (ring full) or this is the first poll: take the state from the snapshot. snap.reserved = the ring
    // position the snapshot belongs to; it must not be older than what we have read. false = it is being written, next poll.
    bool Resync(EntryBlock* b, int64_t now) {
        bspe::SnapshotData s{};
        bool ok = false;
        for (int i = 0; i < 256 && !ok; ++i) {
            ok = bspe::SnapRead(&b->snap, &s) && static_cast<int32_t>(s.reserved - b->input.readPos) >= 0;
            if (!ok) YieldProcessor();
        }
        if (!ok) return false;
        Pop(b, now, s.reserved, started);                // taps that did reach the ring still count
        if (started) { x += s.mouseDx - takenX; y += s.mouseDy - takenY; wheel += s.mouseWheel - takenWheel; }
        takenX = s.mouseDx; takenY = s.mouseDy; takenWheel = s.mouseWheel;
        for (int i = 0; i < 256; ++i) key[i].Set(s.keys[i] != 0);
        for (int i = 0; i < 8; ++i) button[i].Set((s.mouseButtons >> i) & 1);
        return true;
    }
    bool Update(EntryBlock* b, int64_t now) {            // lock held; false = BSP.exe is not in front: everything up, nothing moves
        const uint32_t dropped = bspe::LoadAcquire(&b->h.inputDropped);   // before the snapshot: BSP.exe writes the snapshot first
        if (!started || dropped != droppedSeen) {
            if (Resync(b, now)) {
                if (started) ++resyncs; else droppedAtStart = dropped;
                droppedSeen = dropped; started = true;
            }
        }
        if (started) Pop(b, now, bspe::LoadAcquire(&b->input.writePos), true);
        if (bspe::LoadAcquire(&b->h.hostActive)) return true;   // after the ring: an event that came with "active" is never thrown away
        for (Latch& k : key) k.Idle();
        for (Latch& k : button) k.Idle();
        x = y = wheel = 0;
        return false;
    }
} g_in;

EntryBlock* Blk() { return entry::Block(); }
bool HostActive() { EntryBlock* b = Blk(); return b && b->h.hostActive != 0; }

void ReportEvery60s(int64_t now) {
    if (!g_in.lastReport) g_in.lastReport = now;
    if (now - g_in.lastReport < 60 * g_in.freq) return;
    g_in.lastReport = now;
    Report();
}

HRESULT KeyboardState(DWORD size, void* out) {
    EntryBlock* b = Blk();
    if (!b || !out || size != 256) return DIERR_INVALIDPARAM;
    auto* keys = static_cast<uint8_t*>(out);
    const int64_t now = Now();
    AcquireSRWLockExclusive(&g_in.lock);
    const bool active = g_in.Update(b, now);
    for (int i = 0; i < 256; ++i) keys[i] = active && g_in.key[i].Take() ? 0x80 : 0;
    ReleaseSRWLockExclusive(&g_in.lock);
    ReportEvery60s(now);
    return DI_OK;
}

HRESULT MouseState(DWORD size, void* out) {
    EntryBlock* b = Blk();
    if (!b || !out || (size != sizeof(DIMOUSESTATE) && size != sizeof(DIMOUSESTATE2))) return DIERR_INVALIDPARAM;
    DIMOUSESTATE2 m{};
    const int64_t now = Now();
    AcquireSRWLockExclusive(&g_in.lock);
    const bool active = g_in.Update(b, now);
    m.lX = static_cast<LONG>(g_in.x); m.lY = static_cast<LONG>(g_in.y); m.lZ = static_cast<LONG>(g_in.wheel);
    g_in.x = g_in.y = g_in.wheel = 0;
    for (int i = 0; i < 8; ++i) m.rgbButtons[i] = active && g_in.button[i].Take() ? 0x80 : 0;
    ReleaseSRWLockExclusive(&g_in.lock);
    memcpy(out, &m, size);                               // DIMOUSESTATE = the first 16 bytes of DIMOUSESTATE2
    ReportEvery60s(now);
    return DI_OK;
}

// ---------------------------------------------------------------- IDirectInputDevice8A
enum class Kind { keyboard, mouse, other };

class Device final : public IDirectInputDevice8A {
public:
    Device(IDirectInputDevice8A* real, Kind kind) : real_(real), kind_(kind) {}

    STDMETHODIMP QueryInterface(REFIID id, void** out) override {
        if (!out) return E_POINTER;
        if (id == kIidUnknown || id == kIidDev8A) { AddRef(); *out = this; return S_OK; }
        return real_->QueryInterface(id, out);
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&refs_); }
    STDMETHODIMP_(ULONG) Release() override {
        const LONG n = InterlockedDecrement(&refs_);
        if (!n) { real_->Release(); delete this; }
        return n;
    }

    // --- the state and who owns the device
    STDMETHODIMP Acquire() override {
        if (Ours()) return DI_OK;
        if (!HostActive()) return DIERR_OTHERAPPHASPRIO;
        const HRESULT hr = real_->Acquire();
        if (SUCCEEDED(hr)) acquired_ = true;
        return hr;
    }
    STDMETHODIMP Unacquire() override { acquired_ = false; return Ours() ? DI_OK : real_->Unacquire(); }
    STDMETHODIMP Poll() override { return Ours() ? DI_OK : InFront() ? real_->Poll() : DIERR_NOTACQUIRED; }
    STDMETHODIMP GetDeviceState(DWORD size, void* out) override {
        if (kind_ == Kind::keyboard) return KeyboardState(size, out);
        if (kind_ == Kind::mouse) return MouseState(size, out);
        return InFront() ? real_->GetDeviceState(size, out) : DIERR_NOTACQUIRED;
    }
    STDMETHODIMP GetDeviceData(DWORD size, DIDEVICEOBJECTDATA* out, DWORD* count, DWORD flags) override {
        if (Ours()) { if (count) *count = 0; return DIERR_NOTBUFFERED; }   // the exe does not use it
        return InFront() ? real_->GetDeviceData(size, out, count, flags) : DIERR_NOTACQUIRED;
    }
    STDMETHODIMP SetCooperativeLevel(HWND w, DWORD flags) override {
        if (Ours()) return DI_OK;                        // the exe's window is hidden; BSP.exe owns keyboard and mouse
        if (!(flags & DISCL_FOREGROUND)) return real_->SetCooperativeLevel(w, flags);
        DWORD f = (flags & ~static_cast<DWORD>(DISCL_FOREGROUND)) | DISCL_BACKGROUND;
        HRESULT hr = real_->SetCooperativeLevel(w, f);
        if (FAILED(hr) && (f & DISCL_EXCLUSIVE)) {
            f = (f & ~static_cast<DWORD>(DISCL_EXCLUSIVE)) | DISCL_NONEXCLUSIVE;
            hr = real_->SetCooperativeLevel(w, f);
        }
        Log("entry input: controller cooperative level 0x%lX -> 0x%lX, result 0x%08lX", flags, f, hr);
        return hr;
    }
    // the real keyboard / mouse hears these too (GetProperty must fit), but its answer cannot stop the game
    STDMETHODIMP SetDataFormat(const DIDATAFORMAT* f) override { const HRESULT hr = real_->SetDataFormat(f); return Ours() ? DI_OK : hr; }
    STDMETHODIMP SetProperty(REFGUID g, const DIPROPHEADER* p) override { const HRESULT hr = real_->SetProperty(g, p); return Ours() ? DI_OK : hr; }
    STDMETHODIMP SetEventNotification(HANDLE e) override { const HRESULT hr = real_->SetEventNotification(e); return Ours() ? DI_POLLEDDEVICE : hr; }

    // --- everything else: the real device
    STDMETHODIMP GetCapabilities(DIDEVCAPS* c) override { return real_->GetCapabilities(c); }
    STDMETHODIMP EnumObjects(LPDIENUMDEVICEOBJECTSCALLBACKA cb, void* ref, DWORD f) override { return real_->EnumObjects(cb, ref, f); }
    STDMETHODIMP GetProperty(REFGUID g, DIPROPHEADER* p) override { return real_->GetProperty(g, p); }
    STDMETHODIMP GetObjectInfo(DIDEVICEOBJECTINSTANCEA* o, DWORD obj, DWORD how) override { return real_->GetObjectInfo(o, obj, how); }
    STDMETHODIMP GetDeviceInfo(DIDEVICEINSTANCEA* i) override { return real_->GetDeviceInfo(i); }
    STDMETHODIMP RunControlPanel(HWND w, DWORD f) override { return real_->RunControlPanel(w, f); }
    STDMETHODIMP Initialize(HINSTANCE h, DWORD v, REFGUID g) override { return real_->Initialize(h, v, g); }
    STDMETHODIMP CreateEffect(REFGUID g, const DIEFFECT* e, IDirectInputEffect** out, IUnknown* u) override { return real_->CreateEffect(g, e, out, u); }
    STDMETHODIMP EnumEffects(LPDIENUMEFFECTSCALLBACKA cb, void* ref, DWORD t) override { return real_->EnumEffects(cb, ref, t); }
    STDMETHODIMP GetEffectInfo(DIEFFECTINFOA* i, REFGUID g) override { return real_->GetEffectInfo(i, g); }
    STDMETHODIMP GetForceFeedbackState(DWORD* s) override { return real_->GetForceFeedbackState(s); }
    STDMETHODIMP SendForceFeedbackCommand(DWORD f) override { return real_->SendForceFeedbackCommand(f); }
    STDMETHODIMP EnumCreatedEffectObjects(LPDIENUMCREATEDEFFECTOBJECTSCALLBACK cb, void* ref, DWORD f) override { return real_->EnumCreatedEffectObjects(cb, ref, f); }
    STDMETHODIMP Escape(DIEFFESCAPE* e) override { return real_->Escape(e); }
    STDMETHODIMP SendDeviceData(DWORD size, const DIDEVICEOBJECTDATA* d, DWORD* n, DWORD f) override { return real_->SendDeviceData(size, d, n, f); }
    STDMETHODIMP EnumEffectsInFile(LPCSTR file, LPDIENUMEFFECTSINFILECALLBACK cb, void* ref, DWORD f) override { return real_->EnumEffectsInFile(file, cb, ref, f); }
    STDMETHODIMP WriteEffectToFile(LPCSTR file, DWORD n, DIFILEEFFECT* e, DWORD f) override { return real_->WriteEffectToFile(file, n, e, f); }
    STDMETHODIMP BuildActionMap(DIACTIONFORMATA* a, LPCSTR user, DWORD f) override { return real_->BuildActionMap(a, user, f); }
    STDMETHODIMP SetActionMap(DIACTIONFORMATA* a, LPCSTR user, DWORD f) override { return real_->SetActionMap(a, user, f); }
    STDMETHODIMP GetImageInfo(DIDEVICEIMAGEINFOHEADERA* h) override { return real_->GetImageInfo(h); }

private:
    ~Device() = default;
    bool Ours() const { return kind_ != Kind::other; }
    bool InFront() {                                     // a controller, BSP.exe not in front: let go of it (this also stops its effects)
        if (HostActive()) return true;
        if (acquired_) { acquired_ = false; real_->Unacquire(); }
        return false;
    }
    volatile LONG refs_ = 1;
    IDirectInputDevice8A* real_;
    Kind kind_;
    bool acquired_ = false;
};

Kind KindOf(REFGUID id, IDirectInputDevice8A* d) {
    if (id == kSysKeyboard) return Kind::keyboard;
    if (id == kSysMouse) return Kind::mouse;
    DIDEVICEINSTANCEA i{}; i.dwSize = sizeof i;
    if (FAILED(d->GetDeviceInfo(&i))) return Kind::other;
    const BYTE t = GET_DIDEVICE_TYPE(i.dwDevType);
    return t == DI8DEVTYPE_KEYBOARD ? Kind::keyboard : t == DI8DEVTYPE_MOUSE ? Kind::mouse : Kind::other;
}

// ---------------------------------------------------------------- IDirectInput8A
class Root final : public IDirectInput8A {
public:
    explicit Root(IDirectInput8A* real) : real_(real) {}
    STDMETHODIMP QueryInterface(REFIID id, void** out) override {
        if (!out) return E_POINTER;
        if (id == kIidUnknown || id == kIidDI8A) { AddRef(); *out = this; return S_OK; }
        return real_->QueryInterface(id, out);
    }
    STDMETHODIMP_(ULONG) AddRef() override { return InterlockedIncrement(&refs_); }
    STDMETHODIMP_(ULONG) Release() override {
        const LONG n = InterlockedDecrement(&refs_);
        if (!n) { real_->Release(); delete this; }
        return n;
    }
    STDMETHODIMP CreateDevice(REFGUID id, IDirectInputDevice8A** out, IUnknown* outer) override {
        const HRESULT hr = real_->CreateDevice(id, out, outer);
        if (FAILED(hr) || !out || !*out || outer) return hr;
        const Kind k = KindOf(id, *out);
        if (auto* d = new (std::nothrow) Device(*out, k)) {
            *out = d;
            Log("entry input: %s", k == Kind::keyboard ? "keyboard from BSP.exe" : k == Kind::mouse ? "mouse from BSP.exe" : "controller, read by the game itself");
        }
        return hr;
    }
    STDMETHODIMP EnumDevices(DWORD t, LPDIENUMDEVICESCALLBACKA cb, void* ref, DWORD f) override { return real_->EnumDevices(t, cb, ref, f); }
    STDMETHODIMP GetDeviceStatus(REFGUID g) override { return real_->GetDeviceStatus(g); }
    STDMETHODIMP RunControlPanel(HWND w, DWORD f) override { return real_->RunControlPanel(w, f); }
    STDMETHODIMP Initialize(HINSTANCE h, DWORD v) override { return real_->Initialize(h, v); }
    STDMETHODIMP FindDevice(REFGUID c, LPCSTR name, GUID* out) override { return real_->FindDevice(c, name, out); }
    STDMETHODIMP EnumDevicesBySemantics(LPCSTR user, DIACTIONFORMATA* a, LPDIENUMDEVICESBYSEMANTICSCBA cb, void* ref, DWORD f) override {
        return real_->EnumDevicesBySemantics(user, a, cb, ref, f);
    }
    STDMETHODIMP ConfigureDevices(LPDICONFIGUREDEVICESCALLBACK cb, DICONFIGUREDEVICESPARAMSA* p, DWORD f, void* ref) override {
        return real_->ConfigureDevices(cb, p, f, ref);
    }
private:
    ~Root() = default;
    volatile LONG refs_ = 1;
    IDirectInput8A* real_;
};

}  // namespace

void Report() {                                          // reads plain counters, no lock (the process may be ending)
    EntryBlock* b = Blk();
    if (!g_wrapped || !b) return;
    Log("BSPCHECK entry_input_events=%u entry_input_lat_us_p50=%u entry_input_lat_us_p99=%u entry_input_dropped=%u entry_input_resync=%u", g_in.events,
        g_in.lat.Percentile(50), g_in.lat.Percentile(99), g_in.started ? b->h.inputDropped - g_in.droppedAtStart : 0, g_in.resyncs);
}

bool KeyDown(unsigned char dik) {
    EntryBlock* b = Blk();
    return g_wrapped && b && b->h.hostActive && static_cast<const volatile uint8_t*>(b->snap.data.keys)[dik] != 0;
}

}  // namespace ultra::entryinput

// Called by the proxy after a successful real DirectInput8Create for IID_IDirectInput8A. *di8 is replaced by our object, or left alone.
extern "C" HRESULT __stdcall UltraWrapDI8(void** di8) {
#pragma comment(linker, "/EXPORT:UltraWrapDI8=" __FUNCDNAME__)
    using namespace ultra::entryinput;
    if (!di8 || !*di8) return S_FALSE;
    bspe::EntryBlock* b = ultra::entry::Block();
    if (!b) return S_FALSE;                              // bsp_hybrid.exe started directly (developer path): the game's own DirectInput
    // finish8 REMOVE_OLD: started by BSP.exe = always wrapped, the [entry] input switch is gone. Keyboard and mouse never come from
    // the real DirectInput here; when BSP.exe does not feed them they stay idle and every reason is logged (no silent fallback).
    if (!bspe::LoadAcquire(&b->h.inputReady))
        ultra::Log("ERROR entry input: BSP.exe does not feed keyboard and mouse: inputReady 0, mode %u, hostFlags 0x%X, hostWindow %08X, hostReady %u, "
                   "launcher pid %u, launcherState %u: the game gets NO keyboard and mouse (no fallback to its own DirectInput)", b->h.mode,
                   b->h.hostFlags, b->h.hostWindow, b->h.hostReady, b->h.launcherPid, b->h.launcherState);
    LARGE_INTEGER f; QueryPerformanceFrequency(&f); g_in.freq = f.QuadPart;
    auto* w = new (std::nothrow) Root(static_cast<IDirectInput8A*>(*di8));
    if (!w) return E_OUTOFMEMORY;
    *di8 = w;
    g_wrapped = true;
    InterlockedOr(reinterpret_cast<volatile LONG*>(&b->h.workerFlags), static_cast<LONG>(bspe::kWorkerInput));
    ultra::Log("entry input: on, keyboard and mouse come from BSP.exe");
    return S_OK;
}
