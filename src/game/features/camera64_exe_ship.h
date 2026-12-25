// camera64_exe_ship.h - the exe's side of modules\camera64\cam_ship.h. x86 only.
// Gather reads the game and never writes; Apply writes back what a step changed.
#pragma once
#include "camera64_exe.h"
#include "../../modules/camera64/cam_ship.h"

namespace camx {
using cam64::BomberCam;
using cam64::CaptainCam;
using cam64::ShipCam;
using cam64::SubmarineCam;
constexpr Field kShip[] = {
    CAM64_F(ShipCam, kept390, 0x390), CAM64_F(ShipCam, kept394, 0x394), CAM64_F(ShipCam, kept398, 0x398),
    CAM64_F(ShipCam, pitchLow, 0x3EC), CAM64_F(ShipCam, pitchHigh, 0x3F0),
};
constexpr Field kCaptain[] = {
    CAM64_F(CaptainCam, seat, 0x2F8), CAM64_F(CaptainCam, worldYaw, 0x3F4), CAM64_F(CaptainCam, sway, 0x3F8), CAM64_F(CaptainCam, swayWant, 0x3FC),
    CAM64_B(CaptainCam, hold, 0x400),
};
constexpr Field kSubmarine[] = {
    CAM64_F(SubmarineCam, scope, 0x3F4), CAM64_F(SubmarineCam, scopePoint, 0x3F8), CAM64_B(SubmarineCam, fresh, 0x404),
    CAM64_B(SubmarineCam, keepHeight, 0x405), CAM64_F(SubmarineCam, lastHeight, 0x408), CAM64_F(SubmarineCam, depth, 0x40C),
};
constexpr u32 kBomberView = ::game::exe::var::script::bomberView;             // three floats: newView, newPitch, newYaw

inline void LoadCam(Orbit& c, u32 cam) { Load(static_cast<Mover*>(&c), cam, kMover); Load(&c, cam, kOrbit); }
inline void LoadCam(ShipCam& c, u32 cam) { LoadCam(static_cast<Orbit&>(c), cam); Load(&c, cam, kShip); }
inline void LoadCam(CaptainCam& c, u32 cam) { LoadCam(static_cast<ShipCam&>(c), cam); Load(&c, cam, kCaptain); }
inline void LoadCam(SubmarineCam& c, u32 cam) { LoadCam(static_cast<ShipCam&>(c), cam); Load(&c, cam, kSubmarine); }
inline void LoadCam(BomberCam& c, u32 cam) { LoadCam(static_cast<Orbit&>(c), cam); memcpy(&c.newView, &M<u8>(kBomberView), 12); }

inline void StoreCam(const Orbit& c, const Orbit& b, u32 cam) { Store(static_cast<const Mover*>(&c), static_cast<const Mover*>(&b), cam, kMover); Store(&c, &b, cam, kOrbit); }
inline void StoreCam(const ShipCam& c, const ShipCam& b, u32 cam) { StoreCam(static_cast<const Orbit&>(c), b, cam); Store(&c, &b, cam, kShip); }
inline void StoreCam(const CaptainCam& c, const CaptainCam& b, u32 cam) { StoreCam(static_cast<const ShipCam&>(c), b, cam); Store(&c, &b, cam, kCaptain); }
inline void StoreCam(const SubmarineCam& c, const SubmarineCam& b, u32 cam) { StoreCam(static_cast<const ShipCam&>(c), b, cam); Store(&c, &b, cam, kSubmarine); }
inline void StoreCam(const BomberCam& c, const BomberCam& b, u32 cam) {
    StoreCam(static_cast<const Orbit&>(c), b, cam);
    if (memcmp(&c.newView, &b.newView, 4)) M<float>(kBomberView) = c.newView;
}

inline u32 Settings() { return reinterpret_cast<u32(__cdecl*)()>(0x424C40)(); }
inline void ReadSeat(cam64::CameraSeat& s, u32 unit) {
    const u32 cls = M<u32>(unit + 0x538);
    s.height = M<float>(cls + 0x538); s.along = M<float>(cls + 0x53C); s.aside = M<float>(cls + 0x540); s.up = M<float>(cls + 0x544);
    s.eyeHeight = M<float>(cls + 0x548); s.hullLength = M<float>(cls + 0xA0);
    s.scale = M<float>(Settings() + 0x454);
}
inline void ReadIn(cam64::CaptainIn& in, u32 cam, float dt) {
    ReadOrbitIn(in, cam, dt);
    const u32 ship = M<u32>(cam + 0x3AC);
    if (!ship) return;
    in.shipLives = M<u8>(ship + 0x5D); in.shipSpeed = M<float>(ship + 0x980); in.shipTurn = M<float>(ship + 0x984);
    ReadSeat(in.seat, ship);
    in.zoomPerOffset = M<float>(Settings() + 0x450);
}
inline void ReadIn(cam64::SubmarineIn& in, u32 cam, float dt) {
    ReadOrbitIn(in, cam, dt);
    const u32 boat = M<u32>(cam + 0x3AC);
    if (!boat) return;
    in.shipLives = M<u8>(boat + 0x5D); in.periscopeDepth = M<float>(boat + 0x1204);
    ReadSeat(in.seat, boat);
    in.zoomPerOffset = M<float>(Settings() + 0x450);
    if (M<u32>(cam + 0x40C) == cam64::kPeriscope) in.scope = PartWorld(M<u32>(cam + 0x3F4));
}
inline void ReadIn(cam64::OrbitIn& in, u32 cam, float dt) { ReadOrbitIn(in, cam, dt); }

}  // namespace camx
