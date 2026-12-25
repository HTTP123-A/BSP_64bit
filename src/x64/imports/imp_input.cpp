// imp_input.cpp - dinput8, xinput1_3, dsound.
// DirectInput: the exe uses the interface without looking at the result, so it must exist: one keyboard and one mouse (as on every PC) that nobody touches, no joystick.
// Real input: boot\live.ini input=1 / pad=1 (imp_live.cpp).
#include "imp.h"
#include "live.h"
using namespace x32;
namespace x32 { bool (*g_di_state)(int device, void* out, u32 bytes) = nullptr; }   // device 0 keyboard (256 bytes), 1 mouse (DIMOUSESTATE2, 20 bytes); false = nothing pressed
namespace {
const u32 DI_OK_ = 0, DIERR_NOINTERFACE = 0x80004002, DIERR_DEVICENOTREG = 0x80040154, DIERR_UNSUPPORTED_ = 0x80004001, DIERR_INVALIDPARAM_ = 0x80070057, S_FALSE_ = 1;
// GUID_SysKeyboard {6F1D2B61-...}, GUID_SysMouse {6F1D2B60-...}
const u8 TAIL[12] = {0xA0, 0xD5, 0xCF, 0x11, 0xBF, 0xC7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00};
void sys_guid(u8* g, int dev) { *(u32*)g = dev ? 0x6F1D2B60 : 0x6F1D2B61; memcpy(g + 4, TAIL, 12); }
struct G_OBJ { u32 vt; volatile LONG ref; u32 dev; };   // a guest object: 12 bytes (long made it 24 on Linux, dev at +16)
static_assert(sizeof(G_OBJ) == 12);
struct G_DEVINST { u32 size; u8 inst[16], prod[16]; u32 type; char name[260], product[260]; u8 ff[16]; u16 page, usage; };
static_assert(sizeof(G_DEVINST) == 0x244);
u32 g_vt_di, g_vt_dev;
void devinst(G_DEVINST& d, int dev) { const u32 n = d.size; memset(&d, 0, sizeof d); d.size = n; sys_guid(d.inst, dev); sys_guid(d.prod, dev); d.type = dev ? 0x112 : 0x413; strcpy_s(d.name, dev ? "Mouse" : "Keyboard"); strcpy_s(d.product, d.name); }
u32 object(u32 vt, u32 dev) { const u32 p = gmalloc(sizeof(G_OBJ), true); *gp<G_OBJ>(p) = {vt, 1, dev}; return p; }
// method body: A(0) = this. n = stack words with this
#define M(name, n) static void b_##name(Cpu& c); static void m_##name(Cpu& c) { const u32 sp = c.esp; b_##name(c); c.esp = sp + 4 + 4 * (n); } static void b_##name(Cpu& c)
#define OPEN(name, n) M(name, n) { gstop(&c, "DirectInput method %s: not written", #name); }
M(AddRef, 1) { RET32(_InterlockedIncrement(&AP(G_OBJ, 0)->ref)); }
M(Release, 1) { const LONG r = _InterlockedDecrement(&AP(G_OBJ, 0)->ref); if (!r) gfree(A(0)); RET32(r); }
M(QI, 3) { if (A(2)) *AP(u32, 2) = 0; RET32(DIERR_NOINTERFACE); }
M(CreateDevice, 4) {
    const u32 g = *AP(u32, 1); if (!A(2)) RET32(DIERR_INVALIDPARAM_);
    if (memcmp(AP(u8, 1) + 4, TAIL, 12) || (g != 0x6F1D2B60 && g != 0x6F1D2B61)) { *AP(u32, 2) = 0; RET32(DIERR_DEVICENOTREG); }
    *AP(u32, 2) = object(g_vt_dev, g == 0x6F1D2B60); RET32(DI_OK_);
}
M(EnumDevices, 5) {   // (this, class, callback(LPCDIDEVICEINSTANCEA, ref), ref, flags). Class 0 all, 2 pointer, 3 keyboard, 4 game controller; also a plain device type
    const u32 cl = A(1), p = gmalloc(0x244);
    for (int dev = 0; dev < 2; ++dev) if (!cl || cl == (dev ? 2u : 3u) || cl == (dev ? 0x12u : 0x13u)) { gp<G_DEVINST>(p)->size = 0x244; devinst(*gp<G_DEVINST>(p), dev); if (!gcall(c, A(2), {p, A(3)})) break; }
    gfree(p); RET32(DI_OK_);
}
M(GetDeviceStatus, 2) { const u32 g = *AP(u32, 1); RET32(g == 0x6F1D2B60 || g == 0x6F1D2B61 ? DI_OK_ : S_FALSE_); }
M(Ok1, 1) { RET32(DI_OK_); } M(Ok2, 2) { RET32(DI_OK_); } M(Ok3, 3) { RET32(DI_OK_); } M(Poll, 1) { RET32(S_FALSE_); }   // DI_NOEFFECT: the device needs no polling
M(No3, 3) { RET32(DIERR_UNSUPPORTED_); } M(No5, 5) { RET32(DIERR_UNSUPPORTED_); } M(No2, 2) { RET32(DIERR_UNSUPPORTED_); }
M(GetCapabilities, 2) { u32* d = AP(u32, 1); const u32 n = d[0], dev = AP(G_OBJ, 0)->dev; if (n != 44 && n != 24) RET32(DIERR_INVALIDPARAM_); memset(d + 1, 0, n - 4); d[1] = 3; d[2] = dev ? 0x112 : 0x413; d[3] = dev ? 3 : 0; d[4] = dev ? 8 : 128; RET32(DI_OK_); }
M(EnumObjects, 4) { ONCE_LOG("DirectInput EnumObjects: empty list"); RET32(DI_OK_); }
M(GetDeviceState, 3) { memset(AP(void, 2), 0, A(1)); if (g_di_state) g_di_state((int)AP(G_OBJ, 0)->dev, AP(void, 2), A(1)); RET32(DI_OK_); }
M(GetDeviceData, 5) { if (A(3)) *AP(u32, 3) = 0; RET32(DI_OK_); }
M(GetDeviceInfo, 2) { G_DEVINST& d = *AP(G_DEVINST, 1); if (d.size != 0x244) RET32(DIERR_INVALIDPARAM_); devinst(d, (int)AP(G_OBJ, 0)->dev); RET32(DI_OK_); }
OPEN(FindDevice, 3) OPEN(EnumSem, 6) OPEN(Configure, 5) OPEN(ObjInfo, 4) OPEN(SendData, 5) OPEN(EnumFile, 5) OPEN(WriteFile_, 5) OPEN(Map, 4) OPEN(Image, 2)
#undef M
u32 vtable(const char* name, std::initializer_list<Fn> f) { const u32 v = gmalloc(4 * (u32)f.size()); u32 k = 0; for (Fn x : f) gp<u32>(v)[k++] = host_fn(name, x); return v; }
}
IMP(dinput8, DirectInput8Create, 5) {   // (instance, version, riid, out, outer)
    if (!A(3)) RET32(0x80004003);
    if (!g_vt_di) {
        g_vt_dev = vtable("IDirectInputDevice8A", {m_QI, m_AddRef, m_Release, m_GetCapabilities, m_EnumObjects, m_No3, m_Ok3, m_Ok1, m_Ok1, m_GetDeviceState, m_GetDeviceData, m_Ok2, m_Ok2, m_Ok3, m_ObjInfo, m_GetDeviceInfo, m_Ok3, m_No5 /*Initialize: 4*/,
            m_No5, m_SendData /*EnumEffects 4*/, m_No3, m_No2, m_No2, m_SendData, m_No2, m_Poll, m_SendData, m_EnumFile, m_WriteFile_, m_Map, m_Map, m_Image});
        u32* d = gp<u32>(g_vt_dev); d[17] = host_fn("IDirectInputDevice8A::Initialize", m_Map); d[19] = host_fn("IDirectInputDevice8A::EnumEffects", m_Map); d[23] = host_fn("IDirectInputDevice8A::EnumCreatedEffectObjects", m_Map);
        g_vt_di = vtable("IDirectInput8A", {m_QI, m_AddRef, m_Release, m_CreateDevice, m_EnumDevices, m_GetDeviceStatus, m_Ok3, m_Ok3, m_FindDevice /*4*/, m_EnumSem, m_Configure}); gp<u32>(g_vt_di)[8] = host_fn("IDirectInput8A::FindDevice", m_Map);
    }
    *AP(u32, 3) = object(g_vt_di, 0); RET32(DI_OK_);
}
// ---- XInput: no pad connected unless pad=1
IMPO(xinput1_3, 2, 2) { if (A(0) > 3) RET32(ERROR_BAD_ARGUMENTS); RET32(input::pad_get(A(0), AP(void, 1))); }   // GetState
IMPO(xinput1_3, 3, 2) { if (A(0) > 3) RET32(ERROR_BAD_ARGUMENTS); RET32(input::pad_set(A(0), AP(void, 1))); }   // SetState
IMPO(xinput1_3, 5, 1) { input::pad_enable(A(0) != 0); }                                                   // Enable
// ---- DirectSound (hardware report only): no driver
IMPO(dsound, 1, 3) { if (A(1)) *AP(u32, 1) = 0; RET32(0x88780078); }    // DirectSoundCreate: DSERR_NODRIVER
IMPO(dsound, 2, 2) { RET32(0); }                                        // DirectSoundEnumerateA: nothing to list
// ---- Linux (plan L5): the same three answers from SDL2 events (native_input.h): DirectInput GetDeviceState is hooked by imp_user32_sdl.inc when the first window comes up
#ifndef _WIN32
#include "../clean/linux/native_player/native_input.h"
namespace x32::input {
u32 pad_get(u32 i, void* state) { return native::input::padGet(i, state); }
u32 pad_set(u32 i, void* vibration) { return native::input::padSet(i, vibration); }   // XInputSetState -> SDL_GameControllerRumble
void pad_enable(bool on) { native::input::padEnable(on); }
void hold(bool on) { native::input::hold(on); }
}
#endif
