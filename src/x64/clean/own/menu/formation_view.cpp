#include "own/shared/mission_end.h"
#include "own/camera_input/lens.h"
// formation_view.cpp - zoom and pan of the formation screen (HudFormationScreen, Orders > Formations), B20.11 deployzoom. The math is
// formation_view.h; this file runs it in the game:
//   frame()        once per update of the screen (53A8E0, generated_ai/h53a8e0_01.cpp): reads the keys, sets the orthographic box
//                  (+30h / +34h) from the circle (+90h) and the zoom; the old box was the map's closest zoom level (see formation_view.h)
//   toScreen / toFormation / centreWorld / markerScale   the mapping that 53A8E0 uses for the drag, the lines, the cursor and the markers
//   pickNearest()  the pick of 535F50 (HudFormationScreen_DragPickNearestMember) with the same mapping; 53A8E0 calls it instead of 535F50
//   InterfaceView_DrawTargetOrtho 535430 (moved here from generated_render/xrender4d2660e_01.cpp with its row): the camera looks at the
//                  centre of the view, not always at the leader
// Keys (input actions of IG_FORMATION, tools/keys/keys_patch.py FORM_ACTIONS; Controls menu rows "Formation zoom in / out", "Formation pan
// (hold)"): IC_FORM_ZOOM 112 = mouse wheel, '=' / '-', pad RT / LT (below 0 = in, as IC_MAP_ZOOM); IC_FORM_PAN 113 = right mouse held, the
// view follows the pointer. A ship dragged into the edge of the screen pans the view while zoomed in (also with the pad).
#include "../generated_render/xrender4d2660e_calls.h"
#include "formation_view.h"
#include <chrono>

namespace x32 { void glog(const char* format, ...); }

namespace formation_view {
using namespace game;
namespace {
constexpr u32 kZoomAction = 112, kPanAction = 113;                       // keys_patch.py FORM_ACTIONS (checked by keys_check: same numbers)
constexpr float kRepeatAfter = 0.35f, kRepeatEvery = 0.09f;              // a zoom key held: steps again
// HudFormationScreen fields (h53a8e0_types.h, xai538f80f_01.cpp)
constexpr u32 kBoxW = 48, kBoxH = 52, kDragging = 124, kSelected = 140, kRadius = 144, kList = 172, kGroup = 312;   // hex 0x30 0x34 0x7C 0x8C 0x90 0xAC 0x138

template <class T> T& fld(u32 address, u32 offset) { return *pointer<T>(address + offset); }
template <class T> T& fld(void* object, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset); }   // the screen (game memory)
struct State {
    void* screen = nullptr;
    u32 group = 0;
    View view;
    Frame frame;
    float lastX = 0.5f, lastY = 0.5f, held = 0.0f, logged = -1.0f, zoomValue = 0.0f;
    bool panning = false;
    std::chrono::steady_clock::time_point seen{};
};
State g;
const ::game::mission_end::Registered kViewEnd("formation view", nullptr, +[] { g = {}; });

u32 guiManager() { return call<u32>(::game::exe::fn::gui::managerOf, 0); }
void cursor(float& x, float& y) { const u32 m = guiManager(); x = fld<float>(m, 0x5C); y = fld<float>(m, 0x60); }
float actionValue(u32 action) {
    const u32 holder = call<u32>(::game::exe::fn::input::get, 0);
    const u32 manager = holder ? fld<u32>(holder, 4) : 0;
    return manager ? fld<float>(manager, 36 + 48 * action) : 0.0f;    // the action's record: 30h bytes each, value at +24h (map zoom 196: +24E4h) (hex 0x24 0x30)
}
bool held(u32 action) { return call<bool>(::game::exe::fn::camera::BSP_InputManager_IsActionHeld, 0, {action}); }
Frame aspect() {
    float out[2] = {1.0f, 1.0f};                                         // on the stack: below 4 GB, the game may write it
    call(::game::exe::fn::render::shapeOf, out);                          // Gui_GetAspectExtent AA1FE0: (GUI aspect / (4/3), GUI aspect / screen aspect)
    Frame f;
    f.wf = std::isfinite(out[0]) && out[0] > 0.2f && out[0] < 5.0f ? out[0] : 1.0f;
    f.vf = std::isfinite(out[1]) && out[1] > 0.2f && out[1] < 5.0f ? out[1] : 1.0f;
    return f;
}
State& stateOf(void* screen) {
    const auto now = std::chrono::steady_clock::now();
    const u32 group = fld<u32>(screen, kGroup);
    // a new opening of the screen (no update for a second) or another formation: back to the default view
    if (g.screen != screen || g.group != group || now - g.seen > std::chrono::seconds(1)) {
        const bool first = g.screen == nullptr;
        g = State{};
        g.screen = screen; g.group = group;
        cursor(g.lastX, g.lastY);
        if (first) x32::glog("formation_view: formation screen %08X: box from the circle, zoom %.2f..%.2f, wheel / = - / pad triggers zoom, right mouse pans",
                             static_cast<unsigned>(reinterpret_cast<uintptr_t>(screen)), zoomOutMost(), zoomInMost(View{std::max(fld<float>(screen, kRadius), 1.0f)}));
    }
    g.seen = now;
    return g;
}
void writeBox(void* screen, const State& s) {
    const Box b = box(s.view, s.frame);
    fld<float>(screen, kBoxW) = b.w;
    fld<float>(screen, kBoxH) = b.h;
}
}  // namespace

void frame(void* screen, float dt) {
    State& s = stateOf(screen);
    s.view.radius = std::max(fld<float>(screen, kRadius), 1.0f);
    s.frame = aspect();
    if (!(dt > 0.0f && dt < 0.5f)) dt = 0.0f;
    float x, y;
    cursor(x, y);
    // zoom: one step per press (a wheel notch is a press), then repeats while a key / trigger stays down
    // the edge is ours, not actionPressed / IsActionHeld (4C43C0 / 4C5090): those count only values above 0, so the zoom-in inputs (mul -1:
    // '=', wheel up, pad RT) never stepped (train 2 flight FV_lenovo_H1: '-' zoomed out to 0.61, '=' x9 did nothing)
    const float value = actionValue(kZoomAction);
    const bool edge = value != 0.0f && s.zoomValue == 0.0f;
    s.zoomValue = value;
    float factor = 1.0f;
    if (edge) { factor = zoomFactor(value); s.held = 0.0f; }
    else if (value != 0.0f) {
        s.held += dt;
        if (s.held >= kRepeatAfter) { factor = zoomFactor(value); s.held -= kRepeatEvery; }
    } else s.held = 0.0f;
    if (factor != 1.0f) zoomAt(s.view, s.frame, x, y, factor);
    // pan: right mouse (IC_FORM_PAN) held = the formation follows the pointer
    const bool pan = held(kPanAction);
    if (pan && s.panning) grab(s.view, s.frame, x - s.lastX, y - s.lastY);
    s.panning = pan;
    // a ship dragged to the edge (mouse or pad) moves the view that way
    if (fld<u8>(screen, kDragging) != 0) edgePan(s.view, s.frame, x, y, dt);
    clampPan(s.view);
    s.lastX = x; s.lastY = y;
    writeBox(screen, s);
    if (s.view.zoom != s.logged) {
        const Box b = box(s.view, s.frame);
        x32::glog("formation_view: zoom %.2f box %.0f x %.0f m radius %.0f m centre %.0f %.0f aspect %.3f %.3f marker x%.2f", s.view.zoom, b.w, b.h,
                  s.view.radius, s.view.cx, s.view.cz, s.frame.wf, s.frame.vf, markerScale(s.view));
        s.logged = s.view.zoom;
    }
}
void toScreen(void* screen, float fx, float fz, float& sx, float& sy) { const State& s = stateOf(screen); formation_view::toScreen(s.view, s.frame, fx, fz, sx, sy); }
void toFormation(void* screen, float sx, float sy, float& fx, float& fz) { const State& s = stateOf(screen); formation_view::toFormation(s.view, s.frame, sx, sy, fx, fz); }
float markerScale(void* screen) { return formation_view::markerScale(stateOf(screen).view); }
// the world point under the centre of the screen: leader-local (lx, 0, lz) through the leader's matrix (rows: right, up, forward, place)
void centreWorld(void* screen, const float* leader, float out[3]) {
    float lx, lz;
    centreLocal(stateOf(screen).view, lx, lz);
    out[0] = leader[12] + lx * leader[0] + lz * leader[8];
    out[1] = 0.0f;
    out[2] = leader[14] + lx * leader[2] + lz * leader[10];
}

// 535F50 HudFormationScreen_DragPickNearestMember with the view's mapping: the member (not the leader) nearest the pointer within [CE3DB8]
// becomes the selected one (+8Ch, list row), dragging starts (+7Ch) and the pointer jumps onto it. true = one was picked.
bool pickNearest(void* screen) {
    const u32 group = fld<u32>(screen, kGroup);
    if (!group) return false;
    const u32 leader = fld<u32>(group, 20);   // hex 0x14
    if (leader && fld<u8>(leader, 200) == 0) call(::game::exe::fn::entity::refreshWorld, leader);   // hex 0xC8
    const s32 n = fld<s32>(group, 1272);   // hex 0x4F8
    float x, y;
    cursor(x, y);
    float best = global<float>(::game::exe::var::rdata::rdata_CE3DB8);
    bool picked = false;
    for (s32 i = 0; i < n; ++i) {
        const u32 record = call<u32>(::game::exe::fn::unitGroup::memberRecordAt, group, {i});
        const u32 member = record ? fld<u32>(record, 0) : 0;
        if (!member || member == fld<u32>(group, 20)) continue;   // hex 0x14
        float sx, sy;
        toScreen(screen, fld<float>(record, 16), fld<float>(record, 32), sx, sy);   // hex 0x10 0x20
        const float d = std::sqrt((sx - x) * (sx - x) + (sy - y) * (sy - y));
        if (!(best > d)) continue;
        const s32 index = call<s32>(::game::exe::fn::other::BSP_UnitGroup_IndexOfMember, group, {member});
        fld<s32>(screen, kSelected) = index;
        call(::game::exe::fn::listbox::selectRow, fld<u32>(screen, kList), {index});
        best = d;
        fld<u8>(screen, kDragging) = 1;
        picked = true;
        call(::game::exe::fn::hud::BSP_GuiManager_SetCursorPosition, guiManager(), {sx, sy});
    }
    return picked;
}
}  // namespace formation_view

// ---- 535430 InterfaceView_DrawTargetOrtho (the formation screen's drawing), moved from generated_render/xrender4d2660e_01.cpp with its row:
// the circle models stay on the leader, the camera looks down at the centre of the view (formation_view::centreWorld) instead of the leader
namespace game::xrender4d2660e {
namespace formation_moved {
void InterfaceView_DrawTargetOrtho(InterfaceView* self, s32 extra) {
    if (self->field_4 == 0) return;
    auto* child_138 = self->field_138.get();
    auto* entityPose_14 = child_138->entityPose_14.get();
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, child_138);
    auto* object = &entityPose_14->world;
    self->field_17C = object->field_30;
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, object);
    auto* child_178 = self->field_178.get();
    const float x_38 = object->field_38;
    struct { Object_24 part; u8 rest[60]; } local_{};
    Object_24& local = local_.part;
    local.field_0 = self->field_17C;
    self->field_180 = x_38;
    local.field_4 = self->field_18C;
    local.field_8 = x_38;
    callVirtual(child_178, 12, {&local});
    auto* child_174 = self->field_174.get();
    local.field_0 = self->field_17C;
    local.field_4 = self->field_188;
    local.field_8 = self->field_180;
    auto* result = callVirtual<Object_26*>(child_174, 12, {&local});
    if (entityPose_14->worldValid == 0) result = exe::EntityPose_RefreshWorld(entityPose_14, result);
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, result);
    const s32 value_20 = object->field_20;
    const s32 value_24 = object->field_24;
    const s32 value_28 = object->field_28;
    float centre[3];
    formation_view::centreWorld(self, reinterpret_cast<const float*>(object), centre);
    local.field_0 = centre[0];
    local.field_4 = 0.0f;
    local.field_8 = centre[2];
    local.field_C.x = centre[0];
    local.field_C.y = optics::mapHeight;
    local.field_C.z = centre[2];
    const s32 buildLookAt = exe::Matrix_BuildLookAt(&local.field_18, &local.field_C, &local, value_20, value_24, value_28);
    exe::Camera_SetViewMatrix(self->camera_10, buildLookAt);
    const float x_34 = self->field_34;
    const float x_302 = self->field_30;
    exe::Camera_SetGuiOrthoProjection(self->camera_10, 0.5f * -x_302, x_302 * 0.5f, -x_34 * 0.5f, x_34 * 0.5f, optics::initialNear, s32(floatBits(optics::mapFar)));
    exe::Simple3dScene_SubmitRender(&self->field_8, extra);
}
void enter_535430(Cpu& c) { enterPrivate(c, 0, [&] { return InterfaceView_DrawTargetOrtho(incoming<InterfaceView*>(c.ecx), incoming<s32>(c.ebx)); }); }
x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_InterfaceView_DrawTargetOrtho), "formation_view", "InterfaceView_DrawTargetOrtho", enter_535430},
};
const bool installed = install(rows);
}  // namespace formation_moved
}  // namespace game::xrender4d2660e
extern "C" const x32::Fn k3a_00535430 = &::game::xrender4d2660e::formation_moved::enter_535430; extern "C" void k3_00535430(x32::Cpu& c) { k3a_00535430(c); }   // K3 direct target (moved with the function)
