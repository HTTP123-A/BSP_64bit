// camera64_exe_view.h - the exe's side of cam_view.h: gather, apply and one function per exe function.
// x86 only. Run = who executes the step: (mode, state, in) -> state.
#pragma once
#include "camera64_exe.h"
#include "../../modules/camera64/cam_view.h"

namespace camx {

// ---- the render camera (vtable D62CF0)
using cam64::RenderCam;
constexpr Field kRenderCam[] = {
    CAM64_F(RenderCam, poseFlags, 0x5C), CAM64_F(RenderCam, view, 0x60), CAM64_F(RenderCam, local, 0xB0), CAM64_F(RenderCam, world, 0xF0),
    CAM64_F(RenderCam, boundsFlags, 0x138), CAM64_F(RenderCam, lookAt, 0x1A0), CAM64_F(RenderCam, forward, 0x1AC), CAM64_F(RenderCam, fov, 0x1C4),
    CAM64_F(RenderCam, aspect, 0x1C8), CAM64_F(RenderCam, zNear, 0x1D4), CAM64_F(RenderCam, zFar, 0x1D8), CAM64_F(RenderCam, lens, 0x1E0),
    CAM64_F(RenderCam, viewProjection, 0x220), CAM64_F(RenderCam, inverse, 0x260), CAM64_F(RenderCam, projection, 0x2A0),
    CAM64_F(RenderCam, flags, 0x2F0), CAM64_F(RenderCam, planes, 0x2F4),
};
inline cam64::Mat4 MatrixAt(u32 a) { cam64::Mat4 m; memcpy(&m, &M<u8>(a), 64); return m; }
// view of a render node without writing its caches (B6FCB0); its world: PartWorld
inline cam64::Mat4 NodeView(u32 node) {
    if (M<u32>(node + 0x5C) & 8) return MatrixAt(node + 0x60);
    const cam64::Mat4 w = PartWorld(node);
    return cam64::InverseKeepW(w);
}
inline void ReadParent(cam64::RenderParent& p, u32 node) {
    const u32 parent = M<u32>(node + 0x30);
    p.there = parent != 0;
    if (parent) { p.world = PartWorld(parent); p.view = NodeView(parent); }
}
// after the new pose is in the object: the group and the nodes below hear of it, with the game's own functions
inline void TellNode(u32 node, u32 times) {
    if (!times) return;
    const u32 group = M<u32>(node + 0xA0);
    if (group) for (u32 i = 0; i < times; ++i) VCall<u32>(group, 0x3C);
    This<void>(0xB6DA30, node);
}
// kind: 0 = B71460 world pose, 1 = B71490 view matrix, 2 = B71430 pose in the parent
template <class Run> void RenderPose(u32 node, u32 kind, u32 matrix, Run run) {
    RenderCam c; Load(&c, node, kRenderCam);
    const RenderCam before = c;
    cam64::RenderPoseIn in; in.kind = kind; in.pose = MatrixAt(matrix); ReadParent(in.parent, node);
    run(cam64::kModeRenderPose, c, in);
    Store(&c, &before, node, kRenderCam);
    TellNode(node, c.notify);
}
// B6FCB0, B6FCF0, B70490, B70510, B70710: returns the address the exe's function returns
template <class Run> u32 RenderAsk(u32 node, u32 what, Run run) {
    static constexpr u32 kAt[] = {0x60, 0x2A0, 0x220, 0x260, 0x2F4};
    RenderCam c; Load(&c, node, kRenderCam);
    const RenderCam before = c;
    cam64::RenderAskIn in; in.what = what; ReadParent(in.parent, node);
    run(cam64::kModeRenderAsk, c, in);
    Store(&c, &before, node, kRenderCam);
    return node + kAt[what];
}
template <class Run> void RenderLens(u32 node, u32 what, float value, u32 matrix, Run run) {
    RenderCam c; Load(&c, node, kRenderCam);
    const RenderCam before = c;
    cam64::RenderLensIn in; in.what = what; in.value = value; if (what == 4) in.projection = MatrixAt(matrix);
    run(cam64::kModeRenderLens, c, in);
    Store(&c, &before, node, kRenderCam);
}

// ---- what a mover sees: 42E180 (what 0), 42E3D0 (1, one point), 42E460 (2, six floats)
constexpr Field kSight[] = {CAM64_B(cam64::Sight, built, 0x1F4), CAM64_F(cam64::Sight, world, 0x1F8), CAM64_F(cam64::Sight, local, 0x258)};
template <class Run> u32 Sees(u32 cam, u32 what, const float* p, Run run) {
    cam64::Sight s; Load(&s, cam, kSight);
    const cam64::Sight before = s;
    cam64::SightIn in; in.what = what;
    const u32 node = M<u32>(cam + 0x1BC);
    if (!s.built) {                                                           // the exe reads them only then
        in.camera = PartWorld(node);
        in.fov = M<float>(node + 0x1C4); in.aspect = M<float>(node + 0x1C8); in.zNear = M<float>(node + 0x1D4);
        in.gameFov = M<float>(M<u32>(M<u32>(0xE188A8) + 0x19FC) + 0x1C4);
    }
    if (what) memcpy(&in.a, p, what == 1 ? 12 : 24);                          // a, b follow each other
    run(cam64::kModeSight, s, in);
    Store(&s, &before, cam, kSight);
    return s.answer;
}
static_assert(offsetof(cam64::SightIn, b) == offsetof(cam64::SightIn, a) + 12, "SightIn");

// ---- shake
constexpr Field kShake[] = {CAM64_F(cam64::ShakeSetup, now, 0x1C0), CAM64_F(cam64::ShakeSetup, most, 0x1C4), CAM64_F(cam64::ShakeSetup, size, 0x1D0), CAM64_F(cam64::ShakeSetup, speed, 0x1DC)};
template <class Run> void RunShake(u32 cam, const cam64::ShakeIn& in, Run run) {
    cam64::ShakeSetup c; Load(&c, cam, kShake);
    const cam64::ShakeSetup before = c;
    run(cam64::kModeShake, c, in);
    Store(&c, &before, cam, kShake);
}
template <class Run> void SetShake(u32 cam, const float* six, Run run) { cam64::ShakeIn in; in.what = 0; memcpy(&in.size, six, 24); RunShake(cam, in, run); }   // 42C4C0
template <class Run> void RaiseShake(u32 cam, float amount, Run run) { cam64::ShakeIn in; in.what = 2; in.amount = amount; RunShake(cam, in, run); }              // 42C450
// 445790. The game's own lookup is used (444BE0: a name that is not in the list is added with 0, as before); it copies the key, so a key on our stack is enough.
template <class Run> void WeatherShake(u32 weather, u32 cam, Run run) {
    if (!cam) return;
    const char* name = VCall<const char*>(cam, 0x12C);
    const struct { u32 length, text; } key = {static_cast<u32>(strlen(name)), A(name)};
    cam64::ShakeIn in; in.what = 1;
    in.ofWeather = M<float>(This<u32>(0x444BE0, weather + 0x68, weather + 0x2C));
    in.ofCamera = M<float>(This<u32>(0x444BE0, weather + 0x5C, A(&key)));
    memcpy(&in.size, &M<u8>(weather + 0x44), 24);
    RunShake(cam, in, run);
}

// ---- one camera to the next
using cam64::OrbitMemory;
using cam64::ChaseMemory;
constexpr Field kOrbitMemory[] = {
    CAM64_F(OrbitMemory, local, 0x74), CAM64_F(OrbitMemory, race, 0x58), CAM64_B(OrbitMemory, alive, 0x5C), CAM64_B(OrbitMemory, shown, 0xBD),
    CAM64_F(OrbitMemory, aim, 0x2B8), CAM64_F(OrbitMemory, yaw, 0x384), CAM64_F(OrbitMemory, pitch, 0x388), CAM64_F(OrbitMemory, distance, 0x38C),
    CAM64_F(OrbitMemory, f390, 0x390), CAM64_F(OrbitMemory, f394, 0x394), CAM64_F(OrbitMemory, f398, 0x398), CAM64_B(OrbitMemory, zoomOn, 0x3A0),
    CAM64_F(OrbitMemory, zoomWant, 0x3A4), CAM64_F(OrbitMemory, zoomNow, 0x3A8), CAM64_F(OrbitMemory, target, 0x3AC), CAM64_F(OrbitMemory, focusId, 0x3C4),
    CAM64_F(OrbitMemory, focusTime, 0x3D4), CAM64_B(OrbitMemory, focusIsObject, 0x3D8), CAM64_F(OrbitMemory, yawAdd, 0x3E0), CAM64_F(OrbitMemory, pitchAdd, 0x3E4),
    CAM64_F(OrbitMemory, countdown, 0x3E8),
    CAM64_F(OrbitMemory, pitchMin, 0x3EC), CAM64_F(OrbitMemory, pitchMax, 0x3F0),   // from here on the plain orbit has other things or nothing
    CAM64_F(OrbitMemory, u3F4, 0x3F4), CAM64_F(OrbitMemory, f3F8, 0x3F8), CAM64_F(OrbitMemory, f3FC, 0x3FC), CAM64_F(OrbitMemory, f400, 0x400),
    CAM64_B(OrbitMemory, b404, 0x404), CAM64_B(OrbitMemory, b405, 0x405), CAM64_F(OrbitMemory, u40C, 0x40C),
};
constexpr Field kChaseMemory[] = {
    CAM64_F(ChaseMemory, local, 0x74), CAM64_F(ChaseMemory, race, 0x58), CAM64_B(ChaseMemory, alive, 0x5C), CAM64_B(ChaseMemory, shown, 0xBD),
    CAM64_F(ChaseMemory, aim, 0x2B8), CAM64_F(ChaseMemory, target, 0x388), CAM64_F(ChaseMemory, distance, 0x398), CAM64_F(ChaseMemory, offsetWant, 0x39C),
    CAM64_F(ChaseMemory, f3AC, 0x3AC), CAM64_F(ChaseMemory, offset, 0x3B0), CAM64_F(ChaseMemory, pitchMore, 0x3C0), CAM64_F(ChaseMemory, yawWant, 0x3C4),
    CAM64_F(ChaseMemory, rollWant, 0x3C8), CAM64_F(ChaseMemory, yaw, 0x3CC), CAM64_F(ChaseMemory, roll, 0x3D0), CAM64_F(ChaseMemory, pitchWant, 0x3D4),
    CAM64_F(ChaseMemory, pitch, 0x3DC), CAM64_F(ChaseMemory, f3E4, 0x3E4), CAM64_F(ChaseMemory, turnRate, 0x3E8), CAM64_F(ChaseMemory, turnFloor, 0x3EC),
    CAM64_B(ChaseMemory, freeLook, 0x3F0), CAM64_F(ChaseMemory, f3F4, 0x3F4), CAM64_F(ChaseMemory, countdown, 0x3F8),
};
constexpr u32 kKindSubmarine = 0x4F, kKindCaptain = 0x50, kKindChase = 0x51, kKindFilm = 0x54;   // what vt+5C of a camera answers to
// the camera whose state can be taken over: the one before, or (film camera) the one it stands for (798D70); 0 = none of that kind
inline u32 SourceOf(u32 prev, u32 kind) {
    if (!prev || IsKind(prev, kind)) return prev;
    if (!IsKind(prev, kKindFilm)) return 0;
    prev = This<u32>(0x798D70, prev);
    return prev && IsKind(prev, kind) ? prev : 0;
}
template <class In> void ReadSide(In& in, u32 cam) { const u32 p = M<u32>(cam + 0x3C); in.hasParent = p != 0; in.parentRace = p ? M<int32_t>(p + 0x58) : 0; }
// what = OrbitMemoryDo; from = the camera before (42DC20, 42DF80, 42DFD0, 42EAC0, 42EB90), 0 for the reset 42F5C0
template <class Run> void RunOrbitMemory(u32 cam, u32 what, u32 from, Run run) {
    if (what == cam64::kAdoptCaptain || what == cam64::kAdoptSubmarine) from = SourceOf(from, what == cam64::kAdoptCaptain ? kKindCaptain : kKindSubmarine);
    OrbitMemory c; Load(&c, cam, kOrbitMemory);
    const OrbitMemory before = c;
    cam64::OrbitMemoryIn in; in.what = what; in.hasFrom = from != 0; ReadSide(in, cam);
    if (from) Load(&in.from, from, kOrbitMemory);
    run(cam64::kModeOrbitMemory, c, in);
    if (before.focusId && !c.focusId) reinterpret_cast<void(__fastcall*)(u32, u32)>(0x6952A0)(before.focusId, cam + 0x3B0);   // no longer watches the old focus
    Store(&c, &before, cam, kOrbitMemory);
}
// what = ChaseMemoryDo (42CD50, 42CEA0, 42CC30)
template <class Run> void RunChaseMemory(u32 cam, u32 what, u32 from, Run run) {
    if (what == cam64::kAdoptChase) from = SourceOf(from, kKindChase);
    ChaseMemory c; Load(&c, cam, kChaseMemory);
    const ChaseMemory before = c;
    cam64::ChaseMemoryIn in; in.what = what; in.hasFrom = from != 0; ReadSide(in, cam);
    if (from) Load(&in.from, from, kChaseMemory);
    run(cam64::kModeChaseMemory, c, in);
    Store(&c, &before, cam, kChaseMemory);
}

// ---- 42AA00, 42AC60
using cam64::LookAngles;
template <class Run> void SetAngles(u32 cam, float a, float b, bool atOnce, Run run) {
    LookAngles c = {{M<float>(cam + 0x384), M<float>(cam + 0x398)}, {M<float>(cam + 0x38C), M<float>(cam + 0x3A0)}, {M<float>(cam + 0x394), M<float>(cam + 0x3A8)}};
    cam64::LookAnglesIn in; in.angle[0] = a; in.angle[1] = b; in.atOnce = atOnce;
    run(cam64::kModeLookAngles, c, in);
    M<float>(cam + 0x384) = c.want[0]; M<float>(cam + 0x398) = c.want[1]; M<float>(cam + 0x38C) = c.now[0];
    M<float>(cam + 0x3A0) = c.now[1]; M<float>(cam + 0x394) = c.speed[0]; M<float>(cam + 0x3A8) = c.speed[1];
}
template <class Run> void Towards(u32 value, float goal, float step, Run run) {
    cam64::StepTowardsState c; c.value = M<float>(value);
    cam64::StepTowardsIn in; in.goal = goal; in.step = step;
    run(cam64::kModeStepTowards, c, in);
    M<float>(value) = c.value;
}

}  // namespace camx
