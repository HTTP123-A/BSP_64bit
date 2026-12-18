// camera64_table.h - which vtable slot of the game is which camera of modules\camera64. x86 only; also used by the test.
#pragma once
#include "camera64_exe_plane.h"
#include "camera64_exe_ship.h"
#include "camera64_exe_weapon.h"
#include "../../modules/camera64/cam_modes.h"

namespace camx {
// One camera class of the game. `slot` holds its step: thiscall(camera, float dt).
struct Kind {
    const char* name;
    u32 vtable, slot, step, mode;
    u32 part;                                                                     // the step gets camera + part
    void (*gather)(u32 cam, float dt, void* state, void* in);                     // before the step
    void (*load)(u32 cam, void* state);                                           // the state alone, to compare after the step
    void (*apply)(u32 cam, const void* state, const void* before, const cam64::Published& out);   // instead of the exe's step
};

// the orbit cameras: every class has LoadCam / StoreCam / ReadIn
template <class State> void LoadShip(u32 cam, void* s) { LoadCam(*static_cast<State*>(s), cam); }
template <class State, class In> void GatherShip(u32 cam, float dt, void* s, void* i) { LoadShip<State>(cam, s); In& in = *static_cast<In*>(i); in = {}; ReadIn(in, cam, dt); }
template <class State> void ApplyShip(u32 cam, const void* s, const void* b, const cam64::Published& out) {
    StoreCam(*static_cast<const State*>(s), *static_cast<const State*>(b), cam);
    Deliver(out, cam);
}
// the two weapon views: the base and one table
template <class State, const auto& fields> void LoadView(u32 cam, void* s) { auto& c = *static_cast<State*>(s); Load(static_cast<Mover*>(&c), cam, kMover); Load(&c, cam, fields); }
template <class State, const auto& fields, class In, void (*Read)(In&, u32, float)> void GatherView(u32 cam, float dt, void* s, void* i) {
    LoadView<State, fields>(cam, s);
    In& in = *static_cast<In*>(i); in = {}; Read(in, cam, dt);
}
template <class State, const auto& fields, bool deliver> void ApplyView(u32 cam, const void* s, const void* b, const cam64::Published& out) {
    const auto &c = *static_cast<const State*>(s), &before = *static_cast<const State*>(b);
    Store(static_cast<const Mover*>(&c), static_cast<const Mover*>(&before), cam, kMover); Store(&c, &before, cam, fields);
    if constexpr (deliver) Deliver(out, cam);
}

#define CAM64_SHIP_ROW(name, vtable, step, Mode, State, In) {name, vtable, vtable + 0xDC, step, cam64::kMode##Mode, 0, GatherShip<State, In>, LoadShip<State>, ApplyShip<State>}
#define CAM64_VIEW_ROW(name, vtable, slot, step, Mode, part, State, fields, In, Read, deliver) \
    {name, vtable, slot, step, cam64::kMode##Mode, part, GatherView<State, fields, In, Read>, LoadView<State, fields>, ApplyView<State, fields, deliver>}
inline const Kind kKinds[] = {
    CAM64_SHIP_ROW("ship", int(::game::exe::var::rdata::rdata_CEC440), int(::game::exe::fn::ships::BSP_ShipCamera_StepBase), Orbit, Orbit, cam64::OrbitIn),
    CAM64_SHIP_ROW("shipyard", int(::game::exe::var::rdata::rdata_D044B8), int(::game::exe::fn::ships::BSP_ShipyardCamera_Step), Fixed, Orbit, cam64::OrbitIn),
    CAM64_SHIP_ROW("airfield", int(::game::exe::var::rdata::rdata_CEC1F8), int(::game::exe::fn::planes::BSP_AirfieldCamera_Step), Fixed, Orbit, cam64::OrbitIn),
    CAM64_SHIP_ROW("captain", int(::game::exe::var::rdata::rdata_CF5CE8), int(::game::exe::fn::ships::BSP_ShipCaptainCamera_Update), Captain, CaptainCam, cam64::CaptainIn),
    CAM64_SHIP_ROW("submarine", int(::game::exe::var::rdata::rdata_CF6250), int(::game::exe::fn::ships::BSP_SubmarineCamera_Step), Submarine, SubmarineCam, cam64::SubmarineIn),
    CAM64_SHIP_ROW("bomber", int(::game::exe::var::rdata::rdata_CEC5F0), int(::game::exe::fn::weapons::BSP_BomberViewCamera_Step), Bomber, BomberCam, cam64::OrbitIn),
    {"plane_chase", int(::game::exe::var::text::PR), int(::game::exe::var::text::PNC), int(::game::exe::fn::planes::BSP_PlaneChaseCamera_Step), cam64::kModePlaneChase, 0, GatherChase, LoadChase, ApplyChase},
    {"cockpit", int(::game::exe::var::rdata::rdata_CF4410), int(::game::exe::var::rdata::rdata_CF44EC), int(::game::exe::fn::planes::BSP_PlaneCockpitCamera_Step), cam64::kModeCockpit, 0, GatherCockpit, LoadCockpit, ApplyCockpit},
    {"plane_spawn", int(::game::exe::var::rdata::rdata_CF4930), int(::game::exe::var::rdata::rdata_CF4A0C), int(::game::exe::fn::planes::BSP_PlaneSpawnCamera_UpdatePose), cam64::kModePlaneSpawn, 0, GatherSpawn, LoadSpawn, ApplySpawn},
    CAM64_VIEW_ROW("torpedo", int(::game::exe::var::text::RC), int(::game::exe::var::rdata::rdata_CE3F3C), int(::game::exe::fn::weapons::BSP_TorpedoViewCamera_Step), TorpedoView, 0, TorpedoView, kTorpedoView, cam64::TorpedoViewIn, ReadTorpedoIn, true),
    CAM64_VIEW_ROW("bomb", int(::game::exe::var::rdata::rdata_CE3FD0), int(::game::exe::var::rdata::rdata_CE40AC), int(::game::exe::fn::weapons::BSP_BombViewCamera_Step), BombView, 0, BombView, kBombView, cam64::BombViewIn, ReadBombIn, true),
    CAM64_VIEW_ROW("bomb_tick", int(::game::exe::var::rdata::rdata_CE3FD0), int(::game::exe::var::rdata::rdata_CE3F98), int(::game::exe::fn::weapons::BSP_BombViewCamera_UpdateVelocity), BombViewTick, 0x170, BombView, kBombView, cam64::BombTickIn, ReadBombTickIn, false),
};
constexpr size_t kKindCount = sizeof kKinds / sizeof kKinds[0];
}  // namespace camx
