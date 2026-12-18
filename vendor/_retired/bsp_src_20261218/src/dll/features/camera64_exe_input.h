// camera64_exe_input.h - the exe's side of modules\camera64\cam_input.h: devices, actions, binoculars.
// x86 only. Read* = gather (never writes), Store* / Deliver* = what the exe's function would have written or called.
#pragma once
#include "camera64_exe.h"
#include "../../modules/camera64/cam_input.h"

namespace camx {
using namespace cam64;
inline int32_t I(u32 a) { return M<int32_t>(a); }

// ---------------------------------------------------------------- 1. devices
constexpr Field kKeyboard[] = {CAM64_F(Keyboard, now, 0xC), CAM64_F(Keyboard, before, 0x10C), CAM64_F(Keyboard, raw, 0x20C)};
constexpr Field kMouse[] = {
    CAM64_F(Mouse, now, 0xC), CAM64_F(Mouse, before, 0x10C), CAM64_B(Mouse, valid, 0x210), CAM64_F(Mouse, report, 0x214), CAM64_F(Mouse, sum, 0x228),
    CAM64_B(Mouse, owned, 0x234), CAM64_B(Mouse, swapped, 0x235), CAM64_F(Mouse, doubleClick, 0x238),
};
constexpr Field kPad[] = {CAM64_F(Pad, report, 0x228), CAM64_F(Pad, motor, 0x238), CAM64_B(Pad, connected, 0x23C)};
constexpr Field kStick[] = {
    CAM64_B(Stick, valid, 0x28C), CAM64_F(Stick, touched, 0xB30), CAM64_F(Stick, touchedWay, 0xB34), CAM64_F(Stick, busyUntil, 0xB38),
    CAM64_F(Stick, trigger, 0xB40),
};
// the DirectInput calls of the poll functions (not pure: they stay on the side that owns the device). di = IDirectInputDevice8*
template <class... A> long Com(u32 di, u32 slot, A... a) { return reinterpret_cast<long(__stdcall*)(u32, A...)>(static_cast<uintptr_t>(M<u32>(M<u32>(di) + slot)))(di, a...); }
inline u32 ReadDevice(u32 di, u32 bytes, void* report) {
    if (!di) return kReadNothing;
    if (Com(di, 0x64) < 0) { Com(di, 0x1C); return kReadLost; }               // Poll, Acquire
    return Com(di, 0x24, bytes, A(report)) < 0 ? kReadFailed : kReadOk;       // GetDeviceState
}
inline void ReadKeyboardIn(KeyboardIn& in) { const u32 app = M<u32>(0x109CF04); in.blocked = M<u8>(app + 0x170); }
inline void ReadMouseIn(MouseIn& in) {
    const u32 app = M<u32>(0x109CF04);
    in.settingsChanged = M<u8>(app + 0x2C);
    if (in.settingsChanged) {
        in.swapButtons = reinterpret_cast<u32(__stdcall*)(u32)>(static_cast<uintptr_t>(M<u32>(0xCE230C)))(0x17);   // GetSystemMetrics(SM_SWAPBUTTON)
        in.doubleClickMs = reinterpret_cast<u32(__stdcall*)()>(static_cast<uintptr_t>(M<u32>(0xCE2308)))();         // GetDoubleClickTime
    }
    in.invertY = M<u8>(0xF8BC04);
    in.speed = M<float>(0xE12FB0);
}
inline void OwnMouse(u32 obj) {                   // before the read, as the exe: exclusive, foreground
    const u32 di = M<u32>(obj + 0x20C);
    if (di && !M<u8>(obj + 0x234)) Com(di, 0x34, M<u32>(M<u32>(0x109CF04) + 0x30), 5u);
}
inline void ReadPadIn(PadIn& in) { in.rumbleOn = M<u8>(0xE12F2C); memcpy(in.mask, &M<u8>(0xE12F40), sizeof in.mask); }
inline bool LoadStick(Stick& s, u32 obj) {        // false = more objects than we have room for
    const u32 n = M<u32>(obj + 0x22C);
    if (n > kStickObjects) return false;
    Load(&s, obj, kStick);
    memcpy(s.value, &M<u8>(M<u32>(obj + 0x298)), 4 * n); memcpy(s.rest, &M<u8>(M<u32>(obj + 0x294)), 4 * n);
    return true;
}
inline void StoreStick(const Stick& s, const Stick& before, u32 obj) {
    const u32 n = M<u32>(obj + 0x22C);
    Store(&s, &before, obj, kStick);
    memcpy(&M<u8>(M<u32>(obj + 0x298)), s.value, 4 * n); memcpy(&M<u8>(M<u32>(obj + 0x294)), s.rest, 4 * n);
}
inline void ReadStickIn(StickIn& in, u32 obj) {
    in.objects = M<u32>(obj + 0x22C);
    for (u32 i = 0; i < in.objects; ++i) {
        const u32 o = M<u32>(obj + 0x290) + 0x1C * i;
        in.object[i].low = I(o + 0x10); in.object[i].range = I(o + 0x18); in.object[i].kind = static_cast<u8>(M<u32>(o + 8)); in.object[i].hasRange = M<u8>(o + 0xC) != 0;
    }
    for (u32 i = 0; i < kStickControls; ++i) {
        const u32 c = obj + 0x29C + 0xC * i;
        in.control[i].kind = static_cast<u8>(M<u32>(c) > 0xFF ? 0xFF : M<u32>(c)); in.control[i].object = static_cast<int16_t>(I(c + 4)); in.control[i].relative = M<u8>(c + 8) != 0;
    }
    in.blocked = M<u8>(obj + 0xB2C); in.isXbox = M<u8>(obj + 0xB3C);
    const u32 t = VCall<u32>(M<u32>(0x1090AB0), 0x14);
    in.ticks = M<int64_t>(t); in.ticksPerSecond = M<int64_t>(t + 8);
}

// ---------------------------------------------------------------- 2. actions. backend = [F8BBF4]: +68 + 24h * class: +8 first, +C end of the devices in use
inline u32 DevicesOf(u32 cls, u32& first) { const u32 c = M<u32>(0xF8BBF4) + 0x68 + 0x24 * cls; first = M<u32>(c + 8); return first ? (M<u32>(c + 0xC) - first) >> 2 : 0; }
inline u8 IdOf(u32 device) {
    for (u32 c = 0, p; device && c < 3; ++c) for (u32 i = 0, n = DevicesOf(c, p); i < n && i < 8; ++i) if (M<u32>(p + 4 * i) == device) return static_cast<u8>(c * 8 + i);
    return static_cast<u8>(kNoDevice);
}
inline u32 DeviceOf(u8 id) { u32 p; return id == kNoDevice || (id & 7u) >= DevicesOf(id >> 3, p) ? 0 : M<u32>(p + 4 * (id & 7)); }
inline void ReadPanel(Panel& p, u32 device) {
    for (u32 c = 0; c < kStickControls; ++c) {    // the table of a stick ends there
        p.value[c] = VCall<float>(device, 0x24, c);
        SetBit(p.down, c, VCall<u8>(device, 0x20, c) != 0);
        SetBit(p.relative, c, VCall<u8>(device, 0x1C, c) != 0);
    }
}
// once per update, for all actions. false = more devices than we have room for: the exe has to do it
inline bool ReadDevices(Devices& d, u32 (&count)[3]) {
    u32 p[3];
    for (u32 c = 0; c < 3; ++c) count[c] = DevicesOf(c, p[c]);
    if (count[0] > 1 || count[1] > 1 || count[2] > kPads) return false;
    if (count[0]) for (u32 c = 0; c < 256; ++c) SetBit(d.keys, c, VCall<u8>(M<u32>(p[0]), 0x20, c) != 0);
    if (count[1]) ReadPanel(d.mouse, M<u32>(p[1]));
    for (u32 i = 0; i < count[2]; ++i) ReadPanel(d.pad[i], M<u32>(p[2] + 4 * i));
    return true;
}
inline bool ReadControl(Control& c, u32 cls, u32 index, u32 control) {
    if ((cls != 0xFFFFFFFFu && cls > 2) || control > 0xFFFF) return false;
    c.device = static_cast<u8>(cls == 0xFFFFFFFFu ? kNoDevice : cls); c.index = static_cast<u8>(index > 0xFF ? 0xFF : index); c.control = static_cast<uint16_t>(control);
    return true;
}
inline bool ReadKeys(Control* k, u8* link, u8& n, u32 from, u32 count) {     // modifier, 14h: +0 class, +4 index, +8 device, +C control
    if (count > kMaxKeys) return false;
    n = static_cast<u8>(count);
    for (u32 i = 0; i < count; ++i, from += 0x14) { if (!ReadControl(k[i], M<u32>(from), M<u32>(from + 4), M<u32>(from + 0xC)) || k[i].device == kNoDevice) return false; link[i] = IdOf(M<u32>(from + 8)); }
    return true;
}
// everything of one action but the devices; false = it does not fit
inline bool ReadAction(Action& a, ActionIn& in, u32 obj, float dt, bool rebind) {
    in.dt = dt; in.rebind = rebind; in.active = M<u8>(obj + 1) != 0; in.bindings = M<u32>(obj + 0x14);
    if (in.bindings > kMaxBindings) return false;
    a.value = M<float>(obj + 0x24); a.valueBefore = M<float>(obj + 0x1C); a.down = M<u8>(obj + 0x28); a.downBefore = M<u8>(obj + 0x20);
    for (u32 i = 0, b = M<u32>(obj + 0x10); i < in.bindings; ++i, b += 0x34) {
        Binding& o = in.binding[i]; BindingLink& l = a.link[i];
        l.enabled = M<u8>(b); l.device = IdOf(M<u32>(b + 0xC));
        if (M<u32>(b + 0xC) && l.device == kNoDevice) return false;           // a device nobody has in the list any more
        o.curve = M<u8>(b + 1); o.unit = M<u8>(b + 0x14); o.sensitivity = M<float>(b + 0x30);
        if (!ReadControl(o.what, M<u32>(b + 4), M<u32>(b + 8), M<u32>(b + 0x10))) return false;
        if (!ReadKeys(o.with, l.with, o.withCount, M<u32>(b + 0x18), M<u32>(b + 0x1C)) || !ReadKeys(o.without, l.without, o.withoutCount, M<u32>(b + 0x24), M<u32>(b + 0x28))) return false;
    }
    const u32 g = M<u32>(obj + 0x2C);
    in.hasGesture = g != 0;
    if (g) memcpy(&a.gesture, &M<u8>(g + 8), sizeof a.gesture);
    in.tapTime = M<float>(0xE12F20); in.repeatAfter = M<float>(0xE12F24); in.repeatEvery = M<float>(0xE12F28);
    return true;
}
static_assert(sizeof(Gesture) == 0x1C && offsetof(Gesture, sinceUp) == 0xC, "Gesture = +8..+23");
inline bool StoreLinks(u32 from, const u8* link, u32 n) {                     // as 91E80: up to the first device that is not there
    for (u32 i = 0; i < n; ++i, from += 0x14) { M<u32>(from + 8) = DeviceOf(link[i]); if (link[i] == kNoDevice) return false; }
    return true;
}
inline void StoreAction(const Action& a, const ActionIn& in, u32 obj) {
    M<float>(obj + 0x24) = a.value; M<float>(obj + 0x1C) = a.valueBefore; M<u8>(obj + 0x28) = static_cast<u8>(a.down); M<u8>(obj + 0x20) = static_cast<u8>(a.downBefore);
    if (in.hasGesture) memcpy(&M<u8>(M<u32>(obj + 0x2C) + 8), &a.gesture, sizeof a.gesture);
    if (!in.rebind) return;
    for (u32 i = 0, b = M<u32>(obj + 0x10); i < in.bindings; ++i, b += 0x34) {
        const BindingLink& l = a.link[i];
        M<u8>(b) = l.enabled;
        if (in.binding[i].what.device == kNoDevice) continue;
        M<u32>(b + 0xC) = DeviceOf(l.device);
        if (l.device != kNoDevice && StoreLinks(M<u32>(b + 0x18), l.with, in.binding[i].withCount)) StoreLinks(M<u32>(b + 0x24), l.without, in.binding[i].withoutCount);
    }
}

// ---------------------------------------------------------------- 3. readers
inline u32 ActionAt(u32 i) { return M<u32>(M<u32>(0xF8BBF8) + 4) + 0x30 * i; }
inline ActionValue ReadActionValue(u32 i) { const u32 a = ActionAt(i); return {M<float>(a + 0x24), M<float>(a + 0x1C), M<u8>(a + 0x28), M<u8>(a + 0x20)}; }
inline bool ActionRelative(u32 i) {               // A92090
    const u32 a = ActionAt(i);
    for (u32 n = M<u32>(a + 0x14), b = M<u32>(a + 0x10); n; --n, b += 0x34) if (const u32 d = M<u32>(b + 0xC)) if (VCall<u8>(d, 0x1C, M<u32>(b + 0x10))) return true;
    return false;
}
// std::map / std::set of the exe: node +0 left, +4 parent, +8 right, byte `nil` = the end node
inline u32 NextNode(u32 n, u32 nil) {
    if (!M<u8>(M<u32>(n + 8) + nil)) { n = M<u32>(n + 8); while (!M<u8>(M<u32>(n) + nil)) n = M<u32>(n); return n; }
    u32 p = M<u32>(n + 4);
    while (!M<u8>(p + nil) && n == M<u32>(p + 8)) { n = p; p = M<u32>(p + 4); }
    return p;
}
// manager = the WarningManager. false = more listeners than we have room for. (The exe makes an empty channel when there is none; nothing depends on it.)
inline bool ReadChannel(ChannelIn& in, u32 manager) {
    const u32 channels = M<u32>(manager + 0xF8 + 4);
    u32 ch = 0;
    for (u32 n = M<u32>(channels); n != channels && !ch; n = NextNode(n, 0x21)) if (M<u32>(n + 0xC) == 5 && !_stricmp(&M<char>(M<u32>(n + 0x10)), "input")) ch = n + 0x14;
    if (!ch || !M<u32>(ch + 8)) return true;
    const u32 end = M<u32>(ch + 4);
    for (u32 n = M<u32>(end); n != end; n = NextNode(n, 0x19)) {
        const u32 entry = M<u32>(n + 0x14), last = M<u32>(entry + 0x14);      // +4 name of the Lua function, +10 its actions
        for (u32 k = M<u32>(last); k != last; k = NextNode(k, 0x11)) {
            if (in.listeners == kMaxListeners) return false;
            in.listener[in.listeners++] = {entry + 4, M<u32>(k + 0xC), ReadActionValue(M<u32>(k + 0xC))};
        }
    }
    return true;
}

// ---------------------------------------------------------------- binoculars: object b, mover = [b +40]
constexpr Field kZoomAxis[] = {
    CAM64_F(Binoculars, zoom.scale, 0x38), CAM64_F(Binoculars, zoom.goal, 0x28), CAM64_B(Binoculars, zoom.moving, 0x2C), CAM64_B(Binoculars, zoom.outward, 0x2D),
    CAM64_B(Binoculars, zoom.inward, 0x2E), CAM64_F(Binoculars, raised, 0x30), CAM64_B(Binoculars, wentUp, 0x34), CAM64_B(Binoculars, wentDown, 0x35),
};
inline u32 ZoomSound() { const u32 hud = M<u32>(0xE198C4); return hud ? M<u32>(hud + 0x84) : 0; }
inline void ReadZoomIn(ZoomAxisIn& in, float most, float dt) {
    in.most = most; in.dt = dt;
    in.axis = ReadActionValue(116).value; in.axisBack = ReadActionValue(224).value;
    in.axisRelative = ActionRelative(116) || ActionRelative(224);
    in.keyPressed = Pressed(ReadActionValue(224));
    in.hasSound = ZoomSound() != 0;
}
inline void DeliverSoundOff() { const u32 s = ZoomSound(); M<u8>(s + 0x1C) = 1; VCall<u32>(M<u32>(s + 0x20), 0x34, 0u); }
inline void LoadBinoculars(Binoculars& s, u32 b) {
    Load(&s, b, kZoomAxis);
    s.nearBefore = M<float>(0xE18DA8);
    if (const u32 m = M<u32>(b + 0x40)) { s.pitch = M<float>(m + 0x388); s.moverZoom = M<u8>(m + 0x3A0); }
}
inline void ReadBinocularsIn(BinocularsIn& in, u32 b, float dt) {
    ReadZoomIn(in.zoom, M<float>(b + 0x3C), dt);
    if (const u32 m = M<u32>(b + 0x40)) {
        in.hasMover = 1; in.lowest = M<float>(m + 0x3EC); in.highest = M<float>(m + 0x3F0);
        if (const u32 c = M<u32>(m + 0x1BC)) { in.hasCamera = 1; in.cameraNear = M<float>(c + 0x1D4); }
    }
    const u32 unit = M<u32>(0xE188D8), hud = M<u32>(0xE198C4), game = M<u32>(0xE188A8);
    in.hasUnit = unit != 0; in.unit06 = IsKind(unit, 6); in.unit18 = IsKind(unit, 0x18); in.unit46 = IsKind(unit, 0x46);
    in.mapOpen = in.unit46 && hud && M<u32>(M<u32>(hud + 0x40) + 0x1C) != 0;
    in.inGame = M<u8>(game + 0x634); in.screenFixed = M<u8>(game + 0x61C); in.screen = M<u32>(game + 0x614); in.screenOther = M<u32>(game + 0x1FE4);
    in.viewShown = hud && VCall<u8>(M<u32>(M<u32>(hud + 0xA8) + 0x20), 0x38) != 0;
    in.hasGameCamera = M<u32>(game + 0x19FC) != 0;
    in.fovBase = M<float>(This<u32>(0x432650, 0) + 0xF8); in.fovScale = M<float>(0xF889B4);
}
inline void StoreBinoculars(const Binoculars& s, const Binoculars& before, u32 b) {
    Store(&s, &before, b, kZoomAxis);
    M<float>(0xE18DA8) = s.nearBefore;
    if (const u32 m = M<u32>(b + 0x40)) { M<float>(m + 0x388) = s.pitch; M<u8>(m + 0x3A0) = static_cast<u8>(s.moverZoom); }
}
inline void DeliverBinoculars(const Binoculars& s, u32 b, float dt) {
    const u32 m = M<u32>(b + 0x40), game = M<u32>(0xE188A8);
    if (s.setNear) This<void>(0xB6FBF0, M<u32>(m + 0x1BC), s.nearPlane);
    if (s.tellUnit) This<void>(0x817380, M<u32>(0xE188D8), s.unitLooks);
    if (s.showZoom) M<u32>(game + 0x1A04) = 1;
    if (s.setFov) This<void>(0xB6FBB0, M<u32>(game + 0x19FC), s.fov);
    if (m) for (u32 i = 0; i < s.showZoom; ++i) VCall<void>(m, 0xDC, 0.0f);   // the camera's own step, no time passes
    if (s.zoom.soundOff) DeliverSoundOff();
    if (s.picture) VCall<u32>(M<u32>(b + 0x20), 0x34, s.picture == 1 ? 1u : 0u);
    if (s.flare == 1) This<void>(0x452BD0, 0xE081A0, dt, s.zoom.scale);
    if (s.flare == 2) This<void>(0x452B80, 0xE081A0, 0u);
}
// turning: flag = the address of the recentre byte (binoculars +24)
inline void ReadTurn(Turn& t, TurnIn& in, u32 mover, u32 flag, float dt, float scale) {
    t = {M<float>(mover + 0x384), M<float>(mover + 0x388), M<u8>(flag)};
    in.dt = dt; in.scale = scale; in.sensitivity = M<float>(This<u32>(0x432650, 0) + 4);
    in.lowest = M<float>(mover + 0x3EC); in.highest = M<float>(mover + 0x3F0);
    in.axisX = ReadActionValue(114).value; in.axisY = ReadActionValue(115).value;
    in.recentrePressed = Pressed(ReadActionValue(117));
    if (!t.recentre) return;
    const u32 unit = M<u32>(0xE188D8);
    const UnitKinds k = {IsKind(unit, 8), IsKind(unit, 0xE), IsKind(unit, 0x10), IsKind(unit, 0x18)};
    in.aheadPitch = AheadPitch(k);
    if (unit && AheadIsHeading(k, M<u32>(mover + 0x3F4) != 0)) in.aheadYaw = VCall<float>(unit, 0xC8);
}
inline void StoreTurn(const Turn& t, u32 mover, u32 flag) { M<float>(mover + 0x384) = t.yaw; M<float>(mover + 0x388) = t.pitch; M<u8>(flag) = static_cast<u8>(t.recentre); }

}  // namespace camx
