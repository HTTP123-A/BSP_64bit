// cam_input.h - what the player does, for the cameras. Two stages, each a step with plain values in and out:
//   1. the bindings of one action + what the devices say (cam_devices.h) -> value, down, tap / double tap / hold / repeat of the action: ActionStep
//   2. the readers of actions: EdgesStep, ChannelStep (keys of a mission script), binoculars: BinocularsStep, TurnStep, ZoomAxisStep
#pragma once
#include "cam_devices.h"

#define CAM64_MODES_INPUT(X) \
    X(Keyboard, 60, Keyboard, KeyboardIn, KeyboardStep) \
    X(Mouse, 61, Mouse, MouseIn, MouseStep) \
    X(Pad, 62, Pad, PadIn, PadStep) \
    X(Stick, 63, Stick, StickIn, StickStep) \
    X(Action, 64, Action, ActionIn, ActionStep) \
    X(Edges, 65, Edges, EdgesIn, EdgesStep) \
    X(Channel, 66, Channel, ChannelIn, ChannelStep) \
    X(Binoculars, 67, Binoculars, BinocularsIn, BinocularsStep) \
    X(Turn, 68, Turn, TurnIn, TurnStep) \
    X(ZoomAxis, 69, ZoomAxis, ZoomAxisIn, ZoomAxisStep)

namespace cam64 {

// ================================================================ 1. actions
constexpr uint32_t kMaxBindings = 8, kMaxKeys = 4, kPads = 4, kNoDevice = 0xFF;
struct Control { uint8_t device = kNoDevice, index = 0; uint16_t control = 0; };   // device class (0 keyboard, 1 mouse, 2 pad / stick; FF = not bound), which one
struct Binding {                                  // 34h
    Control what;
    uint8_t curve = 0, unit = 0;                  // small movements finer; no sensitivity
    uint8_t withCount = 0, withoutCount = 0;
    float sensitivity = 1;
    Control with[kMaxKeys], without[kMaxKeys];    // these must be down; these must be up (Shift, Ctrl...)
};
struct BindingLink {                              // which device answers (class * 8 + index), looked up again when a device comes or goes
    uint8_t enabled = 0;
    uint8_t device = kNoDevice;
    uint8_t with[kMaxKeys] = {kNoDevice, kNoDevice, kNoDevice, kNoDevice}, without[kMaxKeys] = {kNoDevice, kNoDevice, kNoDevice, kNoDevice};
    uint8_t pad[2] = {};
};
struct Gesture {                                  // 24h: what a menu or the ship control makes of a key over time
    uint8_t tap = 0, singleTap = 0, doubleTap = 0;            // pressed soon after it was let go
    uint8_t shortUp = 0, singleUp = 0, doubleUp = 0;          // let go soon after it was pressed
    uint8_t repeat = 0, held = 0, heldNow = 0;
    uint8_t tapBefore = 0, upBefore = 0, holdPending = 0;
    float sinceUp = 0, sincePress = 0, holdTime = 0, repeatTime = 0;
};
struct Action {
    float value = 0, valueBefore = 0;
    uint32_t down = 0, downBefore = 0;            // bytes
    BindingLink link[kMaxBindings];
    Gesture gesture;
};
struct Devices {
    uint32_t keys[8] = {};                        // Keyboard::down
    Panel mouse, pad[kPads];
    const Panel* At(uint32_t d) const { return d == 8 ? &mouse : d >= 16 && d < 16 + kPads ? &pad[d - 16] : nullptr; }
    bool Down(uint32_t d, uint32_t c) const { if (d == 0) return c < 256 && Bit(keys, c); const Panel* p = At(d); return p && p->Down(c); }
    float Value(uint32_t d, uint32_t c) const { if (d == 0) return KeyValue(Down(d, c)); const Panel* p = At(d); return p ? p->Value(c) : 0.0f; }
    bool Relative(uint32_t d, uint32_t c) const { const Panel* p = At(d); return p && p->Relative(c); }
};
struct ActionIn {
    float dt = 0;
    uint32_t active = 1;
    uint32_t rebind = 0;                          // a device came or went
    uint32_t count[3] = {1, 1, 0};                // devices in use per class
    uint32_t bindings = 0;
    uint32_t hasGesture = 0;
    float tapTime = 0.25f, repeatAfter = 0.5f, repeatEvery = 0.1f;
    Binding binding[kMaxBindings];
    Devices devices;
};
inline uint8_t FindDevice(const ActionIn& in, const Control& c) { return c.index < in.count[c.device] ? static_cast<uint8_t>(c.device * 8 + c.index) : static_cast<uint8_t>(kNoDevice); }
inline bool FindAll(const ActionIn& in, const Control* keys, uint32_t n, uint8_t* out) {
    for (uint32_t i = 0; i < n; ++i) if ((out[i] = FindDevice(in, keys[i])) == kNoDevice) return false;
    return true;
}
inline void Rebind(Action& a, const ActionIn& in) {                           // a binding works only when all its devices are there
    for (uint32_t i = 0; i < in.bindings; ++i) {
        const Binding& b = in.binding[i];
        BindingLink& l = a.link[i];
        l.enabled = 0;
        if (b.what.device == kNoDevice) continue;                             // (the old device stays noted, as in the game)
        l.device = FindDevice(in, b.what);
        l.enabled = l.device != kNoDevice && FindAll(in, b.with, b.withCount, l.with) && FindAll(in, b.without, b.withoutCount, l.without);
    }
}
inline bool AnyRelative(const Action& a, const ActionIn& in) {
    for (uint32_t i = 0; i < in.bindings; ++i) if (in.devices.Relative(a.link[i].device, in.binding[i].what.control)) return true;
    return false;
}
inline float SquareStick(float a, float other) {                   // a stick moves in a circle, the action wants the full way in the corners too
    const float aa = std::abs(a), ab = std::abs(other), longest = aa > ab ? aa : ab;
    const float k = 1.0f / longest, x = k * a, y = k * other;
    const float r = (std::sqrt(x * x + y * y)) * a;
    return r > 1.0f ? 1.0f : r;
}
inline float FineCurve(float v) {                                  // the first half of the way makes an eighth of the value
    const float a = std::abs(v);
    if (a < 0.5f) return v * 0.25f;
    const float x = (a - 0.5f) * 0.875f;
    const float r = x + x + 0.125f;
    return v < 0.0f ? -r : r;
}
inline float Together(float sum, float v) {                        // two bindings the same way: the stronger; against each other: the sum
    if (v >= 0.0f && sum >= 0.0f) return v > sum ? v : sum;
    if (v <= 0.0f && sum <= 0.0f) return sum > v ? v : sum;
    return v + sum;
}
inline void PollBindings(Action& a, const ActionIn& in) {
    const Devices& d = in.devices;
    a.valueBefore = a.value;
    a.downBefore = a.down;
    a.value = 0.0f;
    a.down = 0;
    const bool relative = AnyRelative(a, in);
    bool unit = false;                                                        // one binding without sensitivity turns it off for all
    for (uint32_t i = 0; i < in.bindings; ++i) unit |= in.binding[i].unit != 0;
    for (uint32_t i = 0; i < in.bindings; ++i) {
        const Binding& b = in.binding[i];
        const BindingLink& l = a.link[i];
        bool ok = l.enabled != 0;
        for (uint32_t k = 0; ok && k < b.withCount; ++k) ok = d.Down(l.with[k], b.with[k].control);
        for (uint32_t k = 0; ok && k < b.withoutCount; ++k) ok = !d.Down(l.without[k], b.without[k].control);
        if (!ok) continue;
        const uint32_t c = b.what.control;
        float v = d.Value(l.device, c);
        if (v != 0.0f && !relative && b.what.device == 2 && c >= 0x3C && c <= 0x3F && !d.Relative(l.device, c ^ 1u)) v = SquareStick(v, d.Value(l.device, c ^ 1u));
        if (b.curve) v = FineCurve(v);
        v = (unit ? 1.0f : b.sensitivity) * v;
        a.value = Together(a.value, v);
        a.down = a.down || d.Down(l.device, c);
    }
}
inline void UpdateGesture(Gesture& g, const ActionIn& in, bool before, bool now) {
    const float dt = in.dt;
    g.tap = g.doubleTap = g.shortUp = g.doubleUp = g.repeat = g.held = g.heldNow = 0;
    g.sinceUp = g.sinceUp + dt;
    g.sincePress = g.sincePress + dt;
    if (g.sinceUp > in.tapTime || g.sincePress > in.tapTime) g.tapBefore = g.upBefore = 0;
    if (now) {
        g.holdTime = g.holdTime + dt;
        g.repeatTime = g.repeatTime + dt;
        if (!before) {
            g.holdPending = 1;
            if (g.tapBefore) g.doubleTap = 1;
            if (in.tapTime > g.sinceUp) g.tap = g.tapBefore = 1;
            g.sincePress = 0.0f;
        } else if (g.repeatTime > in.repeatAfter) {
            g.repeat = 1;
            g.repeatTime = g.repeatTime - in.repeatEvery;
        }
        if (g.holdTime >= in.tapTime) {
            g.held = 1;
            if (g.holdPending) { g.heldNow = 1; g.holdPending = 0; }
        }
    } else {
        g.holdTime = g.repeatTime = 0.0f;
        g.holdPending = 0;
        if (before) {
            if (g.upBefore) g.doubleUp = 1;
            if (in.tapTime > g.sincePress) g.shortUp = g.upBefore = 1;
            g.sinceUp = 0.0f;
        }
    }
    g.singleTap = g.tap && !g.doubleTap;
    g.singleUp = g.shortUp && !g.doubleUp;
}
inline bool IsHeld(uint32_t down, float value) { return down && value > 0.0f; }
template <class World> void ActionStep(Action& a, const ActionIn& in, World&, Published&) {   // one action of
    if (in.rebind) Rebind(a, in);
    if (!in.active) return;
    PollBindings(a, in);
    if (in.hasGesture) UpdateGesture(a.gesture, in, IsHeld(a.downBefore, a.valueBefore), IsHeld(a.down, a.value));
}

// ================================================================ 2. who reads the actions
struct ActionValue { float value = 0, valueBefore = 0; uint32_t down = 0, downBefore = 0; };
inline bool Held(const ActionValue& a) { return IsHeld(a.down, a.value); }
inline bool Pressed(const ActionValue& a) { return Held(a) && !IsHeld(a.downBefore, a.valueBefore); }
inline bool Released(const ActionValue& a) { return !Held(a) && IsHeld(a.downBefore, a.valueBefore); }
inline bool WentDown(const ActionValue& a) { return a.down && !a.downBefore; }                              // any value, also 0 and negative
struct Edges { uint32_t held = 0, pressed = 0, released = 0, wentDown = 0; };
struct EdgesIn { ActionValue action; };
template <class World> void EdgesStep(Edges& e, const EdgesIn& in, World&, Published&) {
    e = {Held(in.action), Pressed(in.action), Released(in.action), WentDown(in.action)};
}

// a mission script may listen to actions (its channel "input"): pairs of (Lua function, action). Every listened action that went down this
// frame calls its function with (action, value); the calls are made after the whole list was looked at.
constexpr uint32_t kMaxListeners = 64;
struct Listener { uint32_t function = 0, action = 0; ActionValue now; };      // function: opaque
struct LuaCall { uint32_t function = 0, action = 0; float value = 0; };
struct ChannelIn { uint32_t listeners = 0; Listener listener[kMaxListeners]; };
struct Channel { uint32_t calls = 0; LuaCall call[kMaxListeners]; };
template <class World> void ChannelStep(Channel& c, const ChannelIn& in, World&, Published&) {
    c = {};
    for (uint32_t i = 0; i < in.listeners; ++i) {
        const Listener& l = in.listener[i];
        if (WentDown(l.now)) c.call[c.calls++] = {l.function, l.action, l.now.value};
    }
}

// ---- the zoom of binoculars and gun sights: scale 1 = not enlarged, 1 / most = most enlarged
struct ZoomAxis {
    float scale = 1;                              // what is shown
    float goal = 1;                               // where the zoom key goes to: 1, 0.25
    uint32_t moving = 0, outward = 0, inward = 0; // bytes
    uint32_t soundOff = 0;                        // out: a sound of the HUD is stopped
};
struct ZoomAxisIn {
    float most = 0, dt = 0;                       // the strongest zoom
    uint32_t keepGoal = 0;
    float axis = 0, axisBack = 0;                 // the values of actions 116 and 224
    uint32_t axisRelative = 0;                    // of one of them: the axis is a position, not a speed
    uint32_t keyPressed = 0;                      // action 224 pressed this frame
    uint32_t hasSound = 0;
};
inline void StepTowards(float& v, float goal, float step) {
    const float now = v, away = std::abs(now - goal);
    if (step > away) v = goal;
    else v = goal > now ? now + step : now - step;
}
inline void MoveZoom(ZoomAxis& z, const ZoomAxisIn& in) {
    const bool key = in.keyPressed || (z.outward && z.inward);
    const float way = in.axis - in.axisBack;
    if (in.axis != 0.0f) {
        if (in.axisRelative) {
            const float end = 1.0f / in.most;
            z.scale = (1.0f - end) * (way - -1.0f) * 0.5f + end;
        } else if (way > 0.0f) StepTowards(z.scale, 1.0f, way * 0.5f * in.dt);
        else StepTowards(z.scale, 1.0f / in.most, way * -0.5f * in.dt);
    } else if (key) {
        if (z.goal > 0.25f) {
            if (!in.keepGoal) z.goal = z.goal - 0.75f;
            z.inward = 1; z.outward = 0; z.moving = 1;
        } else {
            z.goal = 1.0f;
            z.outward = 1; z.inward = 0; z.moving = 0;
            z.scale = z.goal;
            if (in.hasSound) z.soundOff = 1;
        }
    }
    if (!z.moving) return;
    if (z.outward) {
        z.scale = in.dt * 5.0f + z.scale;
        if (z.scale > z.goal) { z.scale = z.goal; z.moving = 0; }
    } else if (z.inward) {
        z.scale = z.scale - in.dt * 5.0f;
        if (z.goal > z.scale) { z.scale = z.goal; z.moving = 0; }
    }
}
template <class World> void ZoomAxisStep(ZoomAxis& z, const ZoomAxisIn& in, World&, Published&) { z.soundOff = 0; MoveZoom(z, in); }

// ---- turning a camera by mouse or stick
struct Turn {
    float yaw = 0, pitch = 0;
    uint32_t recentre = 0;                        // byte: the camera turns back to straight ahead
};
enum TurnPart : uint32_t { kTurnAll = 0, kTurnAddPitch = 1 };
struct TurnIn {
    uint32_t part = kTurnAll;
    float addPitch = 0;                           // kTurnAddPitch
    float dt = 0, scale = 1;                      // scale: of the zoom; enlarged = slower
    float sensitivity = 1;                        // config
    float lowest = 0, highest = 0;
    float axisX = 0, axisY = 0;                   // the values of actions 114 and 115
    uint32_t recentrePressed = 0;                 // action 117
    float aheadYaw = 0, aheadPitch = 0;           // where straight ahead is
};
// straight ahead depends on the class of the unit the player controls: its heading or 0, 10 degrees down or level
struct UnitKinds { uint32_t k08 = 0, k0E = 0, k10 = 0, k18 = 0; };
inline bool AheadIsHeading(const UnitKinds& u, bool moverHasOwner) { return !u.k08 && !u.k18 && moverHasOwner; }
inline float AheadPitch(const UnitKinds& u) { return u.k0E || u.k18 || u.k10 || u.k08 ? 0.0f : -0.174532935f; }
inline void AddPitch(Turn& t, const TurnIn& in, float d) {
    t.pitch = AddAngle(t.pitch, d);
    if (in.lowest > t.pitch) t.pitch = in.lowest;
    else if (t.pitch > in.highest) t.pitch = in.highest;
}
inline float Within50(float v) { return v < -50.0f ? -50.0f : v > 50.0f ? 50.0f : v; }
template <class World> void TurnStep(Turn& t, const TurnIn& in, World&, Published&) {
    if (in.part == kTurnAddPitch) return AddPitch(t, in, in.addPitch);
    const float x = Within50(in.axisX), y = Within50(in.axisY), dt = in.dt > 0.5f ? 0.5f : in.dt;
    t.yaw = AddAngle(t.yaw, dt * -1.0f * in.scale * x * in.sensitivity);
    AddPitch(t, in, dt * 0.5f * in.scale * y * in.sensitivity);
    if (!t.recentre) { if (in.recentrePressed) t.recentre = 1; return; }
    if (fabs(x) > 0.5f || fabs(y) > 0.5f) { t.recentre = 0; return; }           // the player looks around himself again
    Orbit c;
    c.yaw = t.yaw; c.pitch = t.pitch;
    const float step = in.dt * kPi;
    if (TurnToward(c, in.aheadYaw, step, in.aheadPitch, step)) t.recentre = 0;
    t.yaw = c.yaw; t.pitch = c.pitch;
}

// ---- binoculars
enum BinocularsPart : uint32_t { kBinocularsRaise = 0, kBinocularsSwitch = 1, kBinocularsShowZoom = 2 };
struct Binoculars {
    ZoomAxis zoom;                                // scale and goal
    uint32_t raised = 0;
    uint32_t wentUp = 0, wentDown = 0;            // bytes: in this frame
    float nearBefore = 0;                         // the near plane of the camera without binoculars
    float pitch = 0;
    uint32_t moverZoom = 0;
    // what the rest of the game has to do now
    uint32_t setNear = 0; float nearPlane = 0;    // of the mover's render camera
    uint32_t tellUnit = 0, unitLooks = 0;         // the parts of the unit that would be in the picture are hidden
    uint32_t showZoom = 0;                        // how often ran: game = 1 and, with a mover, a camera step with dt = 0 each time
    uint32_t setFov = 0; float fov = 0;           // of the game's camera
    uint32_t picture = 0;                         // the widget: 1 = show, 2 = hide
    uint32_t flare = 0;                           // the sun in the lens: 1 = on, with its scale, 2 = off
};
struct BinocularsIn {
    uint32_t part = kBinocularsRaise;
    ZoomAxisIn zoom;                              // most =
    uint32_t hasMover = 0, hasCamera = 0;
    float cameraNear = 0;
    float lowest = 0, highest = 0;
    uint32_t hasUnit = 0, unit06 = 0, unit18 = 0, unit46 = 0;   // the controlled unit and its kinds
    uint32_t mapOpen = 0;
    // may the field of view be set now?
    uint32_t inGame = 0, screenFixed = 0, screen = 0, screenOther = 0;
    uint32_t viewShown = 0;                       // hud, its widget visible
    uint32_t hasGameCamera = 0;
    float fovBase = 0, fovScale = 1;              // config
};
inline bool FovMayChange(const BinocularsIn& in) {
    if (!in.inGame) return true;
    return in.viewShown && (in.screen == 8 || (!in.screenFixed && !in.screenOther && in.screen != 9));
}
inline void ShowZoom(Binoculars& b, const BinocularsIn& in) {
    ++b.showZoom;
    if (FovMayChange(in) && in.hasGameCamera) { b.setFov = 1; b.fov = in.fovBase * in.fovScale * b.zoom.scale; }
    if (!in.hasMover) return;
    b.moverZoom = b.raised == 1;
    Turn t;
    t.pitch = b.pitch;
    TurnIn limits;
    limits.lowest = in.lowest; limits.highest = in.highest;
    AddPitch(t, limits, 0.0f);
    b.pitch = t.pitch;
}
inline void SwitchBinoculars(Binoculars& b, const BinocularsIn& in) {   // up, or down when the zoom is at one of its ends
    const bool camera = in.hasMover && in.hasCamera;
    if (b.raised == 1) {
        if (b.zoom.scale == 0.25f || b.zoom.scale == 1.0f) {
            b.zoom.scale = b.zoom.goal = 1.0f;
            b.raised = 0;
            b.wentDown = 1;
            b.zoom.moving = b.zoom.outward = b.zoom.inward = 0;
            if (b.nearBefore != 0.0f && camera) { b.setNear = 1; b.nearPlane = b.nearBefore; }
        }
    } else if (b.raised == 0 && b.zoom.scale == 1.0f) {
        b.raised = 1;
        b.wentUp = 1;
        if (camera) { b.nearBefore = in.cameraNear; b.setNear = 1; b.nearPlane = 1.5f; }
    }
    if (in.unit06) { b.tellUnit = 1; b.unitLooks = b.raised == 1; }
    ShowZoom(b, in);
}
template <class World> void BinocularsStep(Binoculars& b, const BinocularsIn& in, World&, Published&) {
    b.setNear = b.tellUnit = b.unitLooks = b.showZoom = b.setFov = b.picture = b.flare = b.zoom.soundOff = 0;
    b.nearPlane = b.fov = 0.0f;
    if (in.part == kBinocularsSwitch) return SwitchBinoculars(b, in);
    if (in.part == kBinocularsShowZoom) return ShowZoom(b, in);
    b.wentUp = b.wentDown = 0;
    const bool zoomsIn = b.raised == 0 && in.zoom.axis < -0.5f;
    const bool zoomsOut = b.raised == 1 && in.zoom.axis > 0.5f && b.zoom.scale >= 1.0f;
    if ((zoomsIn || zoomsOut || in.zoom.keyPressed) && in.hasUnit && !in.unit18 && !(in.unit46 && in.mapOpen)) SwitchBinoculars(b, in);
    if (!in.hasMover) return;
    if (b.raised != 1) { b.picture = b.flare = 2; return; }
    MoveZoom(b.zoom, in.zoom);
    ShowZoom(b, in);
    b.picture = b.flare = 1;
}

}  // namespace cam64
