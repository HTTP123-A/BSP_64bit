// cam_ship.h - ship captain, submarine, bomber view, and what a ship camera takes over from the one before it.
#pragma once
#include "cam_mover.h"

#define CAM64_MODES_SHIP(X) \
    X(Captain, 20, CaptainCam, CaptainIn, CaptainStep)       \
    X(Submarine, 21, SubmarineCam, SubmarineIn, SubmarineStep)  \
    X(Bomber, 22, BomberCam, OrbitIn, BomberStep)            \
    X(CaptainAdopt, 23, CaptainCam, CaptainCam, CaptainAdopt)   \
    X(SubmarineAdopt, 24, SubmarineCam, SubmarineCam, SubmarineAdopt) \
    X(ShipAdopt, 25, ShipCam, ShipCam, ShipAdopt)

namespace cam64 {

// ---- where a ship class puts its camera, seen from the hull's heading
struct CameraSeat {
    float height = 0;                             // class: over the ship's origin (submarines)
    float along = 0, aside = 0, up = 0;           // stretch of the offset along the heading, across it, straight up
    float eyeHeight = 0;                          // height over the sea (surface ships)
    float hullLength = 0;                         // how much the eye goes down with the bow (submarines)
    float scale = 0;                              // game settings: of the whole offset
};
struct ShipCam : Orbit {
    float kept390 = 0, kept394 = 0, kept398 = 0;  // no step reads them, only handed over
    float pitchLow = 0, pitchHigh = 0;            // limits of the mouse
};
constexpr Vec3 kWorldUp = {0, 1, 0};
inline Vec3 Level(const Vec3& v) { return {v.x, 0.0f, v.z}; }

inline void LookLevel(Mat4& m, const Vec3& forward) { m.SetRow(2, Level(forward)); m.SetRow(1, kWorldUp); }
inline void YawView(Mat4& m, float yaw) { m = Mul(RotY(-yaw), m); }
inline void PitchView(Mat4& m, float pitch) { m = Mul(RotX(-pitch), m); }

// How far the eye stands from the ship: the view direction, cut into its part along the heading, its part straight up and the rest, each stretched by
// the ship's class. Looking forward the eye goes back along the deck, looking aside it goes over the rail.
inline Vec3 SeatOffset(const Vec3& view, const Vec3& shipForward, const CameraSeat& seat) {
    const Vec3 ahead = NormalizedFloor(Level(shipForward));
    Vec3 along = ahead * Dot(view, ahead), up = kWorldUp * Dot(view, kWorldUp);
    Vec3 aside = view - (up + along);
    along = along * (seat.along * seat.scale);
    up = up * (seat.up * seat.scale);
    aside = aside * (seat.scale * seat.aside);
    return (aside + up) + along;
}

// ---- captain: on the bridge of the own ship
struct CaptainCam : ShipCam {
    Mat4 seat = Identity();                       // the pose on the bridge, without zoom
    uint32_t worldYaw = 0;                        // yaw is a world heading (a ship that is in the world), not one from the bow
    float sway = 0, swayWant = 0;                 // metres to the side in a turn
    uint32_t hold = 0;                            // this step leaves the pose alone (a script put it there)
};
struct CaptainIn : OrbitIn {
    uint32_t shipLives = 0;
    float shipSpeed = 0, shipTurn = 0;
    CameraSeat seat;
    float zoomPerOffset = 0;                      // game settings
};
inline void CaptainSway(CaptainCam& c, const CaptainIn& in) {      // toward turn rate * speed * 3 within half a second
    const float twice = in.dt + in.dt, k = twice < 1.0f ? twice : 1.0f;
    c.swayWant = (in.shipTurn * in.shipSpeed * 3.0f - c.swayWant) * k + c.swayWant;
    c.sway = (c.swayWant - c.sway) * k + c.sway;
}
inline void CaptainPlace(CaptainCam& c, const CaptainIn& in) {
    const Mat4& ship = in.target.world;
    if (!c.worldYaw && in.shipLives) {
        c.worldYaw = 1;
        c.yaw = AddAngle(c.yaw, -AnglesOf(ship).yaw);
    }
    Vec3 eye = {ship.m[12], in.seat.eyeHeight, ship.m[14]};
    if (!c.worldYaw) {
        LookLevel(c.aim, ship.RowV(2));
        Orthonormalize(c.aim);
        YawView(c.aim, c.yaw);
        eye = eye - c.aim.RowV(0) * c.sway;
    } else c.aim = RotY(-c.yaw);
    if (c.pitch < 0.0f) PitchView(c.aim, c.pitch);                             // looking down moves the seat, looking up only the head
    const Vec3 offset = SeatOffset(c.aim.RowV(2), ship.RowV(2), in.seat);
    c.zoomWant = LengthOrZero({offset.x * in.zoomPerOffset, 0.0f, in.zoomPerOffset * offset.z});
    eye = eye - offset;
    if (c.pitch >= 0.0f) PitchView(c.aim, c.pitch);
    c.aim.SetPos(eye);
    c.seat = c.aim;
    ApplyZoom(c, in);
}
template <class World> void CaptainStep(CaptainCam& c, const CaptainIn& in, World& world, Published& out) {
    if (c.countdown) --c.countdown;
    if (in.target.id) CaptainSway(c, in);
    UpdateFocus(c, in, c.worldYaw == 0);
    if (in.target.id && !c.hold) CaptainPlace(c, in);
    if (c.active) {
        c.local = c.aim;
        Publish(c, in, world, out);
    }
    c.hold = 0;
}

// ---- submarine: from the deck, under water, or through the periscope
enum Depth : uint32_t { kSurfaced = 0, kSubmerged = 1, kPeriscope = 2 };
struct SubmarineCam : ShipCam {
    uint32_t scope = 0;                           // the model part of the periscope (opaque)
    Vec3 scopePoint{};                            // the lens in that part
    uint32_t fresh = 0;                           // not placed yet
    uint32_t keepHeight = 0;                      // the boat is lost, the eye does not sink with it
    float lastHeight = 0;                         // eye height when that began
    uint32_t depth = kSurfaced;
};
struct SubmarineIn : OrbitIn {
    uint32_t shipLives = 0;
    float periscopeDepth = 0;                     // negative
    CameraSeat seat;
    Mat4 scope = Identity();                      // world pose of the periscope part
    float zoomPerOffset = 0;                      // game settings (ShipCamera.ZoomOffset); 0 = the exe's zoom length stays (ZoomOffset x class Length, 0x432E60)
};
inline void SubmarineSurfaced(SubmarineCam& c, const SubmarineIn& in) {
    const Mat4& ship = in.target.world;
    const float bow = (ship.m[9] * in.seat.hullLength) * 0.3f;   // how high the bow is lifted
    Vec3 eye = {ship.m[12], (ship.m[13] - bow) + in.seat.height, ship.m[14]};
    LookLevel(c.aim, ship.RowV(2));
    Orthonormalize(c.aim);
    YawView(c.aim, c.yaw);
    if (c.pitch < 0.0f) PitchView(c.aim, c.pitch);
    const Vec3 offset = SeatOffset(c.aim.RowV(2), ship.RowV(2), in.seat);
    // binoculars: as the captain's, the eye goes along the line of sight past the boat by a quarter of the seat's distance (owner 23.12). The exe's
    // length, ZoomOffset x the class Length, has nothing to do with the seat: Typhoon (seat 230 m, Length 100) stayed behind the sail, Kilo (115 / 100)
    // ended in it (tools/checks/binoc_view.py)
    if (in.zoomPerOffset > 0.0f) c.zoomWant = LengthOrZero({offset.x * in.zoomPerOffset, 0.0f, in.zoomPerOffset * offset.z});
    eye = eye - offset;
    if (c.pitch >= 0.0f) PitchView(c.aim, c.pitch);
    c.aim.SetPos(eye);
    c.fresh = 0;
}
inline void SubmarineSubmerged(SubmarineCam& c, const SubmarineIn& in, bool limitPitch) {   // never steeper down than the depth allows, 3 m under the sea
    const Mat4& ship = in.target.world;
    const float lowest = ship.m[13] / 50.0f, pitch = c.pitch > lowest ? c.pitch : lowest;
    if (limitPitch) c.pitch = pitch;
    LookLevel(c.aim, ship.RowV(2));
    Orthonormalize(c.aim);
    YawView(c.aim, c.yaw);
    PitchView(c.aim, pitch);
    Vec3 eye = ship.Pos() - SeatOffset(c.aim.RowV(2), ship.RowV(2), in.seat);
    eye.y = (in.seat.height < 10.0f ? in.seat.height : 10.0f) + eye.y;
    if (!(eye.y < -3.0f)) eye.y = -3.0f;
    c.aim.SetPos(eye);
    c.fresh = 0;
}
inline void SubmarinePeriscope(SubmarineCam& c, const SubmarineIn& in) {
    constexpr float kTilt = 0.20943951606750488f;                             // 12 degrees up and down
    if (-kTilt > c.pitch) c.pitch = -kTilt;
    else if (c.pitch > kTilt) c.pitch = kTilt;
    const Mat4 yaw = RotY(-c.yaw);
    c.aim = Mul(Mul(RotX(-c.pitch), yaw), in.target.world);
    Vec3 eye = MovePoint(c.scopePoint, in.scope);
    eye.y = eye.y + 2.0f;
    if (eye.y > 0.0f) eye.y = eye.y * 1.1f;
    c.aim.SetPos(eye);
}
// from the deck to under water: both poses are made, eye and the point 150 m ahead go from one to the other with the boat's height
inline void SubmarineBlend(SubmarineCam& c, const SubmarineIn& in, float part) {
    auto ahead = [&] { return c.aim.RowV(2) * 150.0f + c.aim.Pos(); };
    const float rest = 1.0f - part;
    const Vec3 eye0 = c.aim.Pos(), look0 = ahead();
    SubmarineSubmerged(c, in, false);
    const Vec3 eye1 = c.aim.Pos(), look1 = ahead();
    const Vec3 eye = eye0 * part + eye1 * rest, look = look0 * part + look1 * rest;
    c.aim.SetRow(2, Normalized(look - eye));
    Orthonormalize(c.aim);
    Orthonormalize(c.aim);                                                // the exe does it twice and the second one moves bits
    c.aim.SetPos(eye);
}
inline void SubmarinePlace(SubmarineCam& c, const SubmarineIn& in) {
    if (c.depth == kPeriscope) { SubmarinePeriscope(c, in); return; }
    const float y = in.target.world.m[13], d = in.periscopeDepth + 2.0f, dive = d < -8.0f ? -8.0f : d;
    if (c.depth == kSurfaced) { if ((dive - 0.5f) > y) c.depth = kSubmerged; }
    else if (c.depth == kSubmerged) { if (y > (dive + 0.5f)) c.depth = kSurfaced; }
    if (c.depth != kSurfaced) { SubmarineSubmerged(c, in, true); return; }
    SubmarineSurfaced(c, in);
    const float top = dive + 2.5f;
    if (top > y) SubmarineBlend(c, in, Interp(dive + 0.5f, 0.0f, top, 1.0f, y));
}
template <class World> void SubmarineStep(SubmarineCam& c, const SubmarineIn& in, World& world, Published& out) {
    UpdateFocus(c, in, true);
    if (!c.keepHeight && (!in.target.id || in.shipLives)) { c.keepHeight = 1; c.lastHeight = c.aim.m[13]; }
    if (static_cast<int32_t>(c.countdown) > 0) --c.countdown;
    if (in.target.id) {
        SubmarinePlace(c, in);
        ApplyZoom(c, in);
    }
    if (c.keepHeight) {                                                       // over the sea: at least 3 m or the old height; under it: 125 m deep at most
        const float lowest = c.lastHeight > 0.0f ? (c.lastHeight < 3.0f ? 3.0f : c.lastHeight) : -125.0f;
        if (!(c.aim.m[13] > lowest)) c.aim.m[13] = lowest;
    }
    if (!c.active) return;
    c.local = c.aim;
    Publish(c, in, world, out);
}

// ---- bomber view: around the plane whose bomb sight is used, 10 m over it
struct BomberCam : Orbit {
    float newView = 0, newPitch = 0, newYaw = 0;  // globals: not 0 = the mission script (PlayerSetBomberView) wants these angles, once
};
template <class World> void BomberStep(BomberCam& c, const OrbitIn& in, World& world, Published& out) {
    if (c.newView != 0.0f) { c.yaw = c.newYaw; c.pitch = c.newPitch; c.newView = 0.0f; }
    UpdateFocus(c, in, true);
    if (in.target.id) {
        const Mat4& plane = in.target.world;
        const Vec3 eye = {plane.m[12], plane.m[13] + 10.0f, plane.m[14]};
        LookLevel(c.local, plane.RowV(2));
        Orthonormalize(c.local);
        YawView(c.local, c.yaw);
        PitchView(c.local, c.pitch);
        c.local.SetPos(eye - c.local.RowV(2) * c.distance);
        ApplyZoom(c, in);                                                     // moves `aim`, which this camera does not show: zoom has no effect here
    }
    Publish(c, in, world, out);
}

// ---- a new camera goes on where the last one stood
inline void TakeView(ShipCam& c, const ShipCam& from) {
    c.countdown = 10;
    c.distance = from.distance;
    c.yaw = from.yaw; c.pitch = from.pitch;
    c.kept390 = from.kept390; c.kept394 = from.kept394; c.kept398 = from.kept398;
    c.zoomOn = from.zoomOn; c.zoomWant = from.zoomWant; c.zoomNow = from.zoomNow;
    c.pitchLow = from.pitchLow; c.pitchHigh = from.pitchHigh;
    c.aim = from.aim;
}
template <class World> void ShipAdopt(ShipCam& c, const ShipCam& from, World&, Published&) { TakeView(c, from); }
template <class World> void CaptainAdopt(CaptainCam& c, const CaptainCam& from, World&, Published&) {   // only from the same ship
    if (c.target != from.target) return;
    TakeView(c, from);
    c.worldYaw = from.worldYaw; c.sway = from.sway; c.swayWant = from.swayWant;
}
template <class World> void SubmarineAdopt(SubmarineCam& c, const SubmarineCam& from, World&, Published&) {
    c.fresh = 1;
    if (c.target != from.target) return;
    TakeView(c, from);
    c.scopePoint = from.scopePoint;
    c.depth = from.depth;
    c.keepHeight = 0;
}

}  // namespace cam64
