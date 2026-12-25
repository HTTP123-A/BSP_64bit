// bomb_sight.cpp - the bomb sight of the level bombers in the game (rules and design: bomb_sight.h). Module "bomb_sight", [bomb_sight] enabled=1 in
// bsp_ultra.ini. Open while the player holds the bomb view key (action 167: Shift, left trigger) in a level bomber with bombs, outside camera.
// Goes ROUND these functions (x32::wrap_fn):
//   6068A0 PlaneHudScreen_UpdateViewFov: the game sets its view angle; then ours, from the zoom and the distance to the impact point, and
//          the camera's aim (camera64/bomb_sight_view.h, used by ChaseStep). Sight closed = the game's angle and camera come back by themselves.
//   609BD0 HudPlaneScreen_UpdateInstruments: the widgets bomb_sight_* of gui_plane.lua (a layout without them: only the picture)
//          mask and two sides, the ring at the impact point, the lead mark of the ship aimed at, the fighter arrow, one line of numbers
//   60ABD0 HudPlaneEffectsScreen_Update: the zoom button also switches the cockpit (action 223); not while the sight is open
//   7B8C90 Plane_SetPilotCommandBlock: the stick of the plane whose sight is open: height and wings held, the player steers the heading
//   7F23A0 the place of a wingman: close behind the leader while his sight is open. Not for computer squadrons: there each plane aims and drops by
//          itself, closing up brought no more hits (25.12: B-17 89 against 84, G4M 47 against 57)
//   A9A180 the mouse is read: the wheel steps the zoom while the sight is open and the game sees no wheel then
// The bombs, the formation's drop and the drop mark stay the game's.
#include "bomb_sight.h"
#include "bomb_spread.h"                                                  // before all that brings windows.h: its macro "far" is a name in there
#include "../menu/menu.h"
#include "../menu/shown_altitude.h"
#include "../shared/exe_fields.h"
#include "../shared/mission_end.h"
#include "../shared/exe_frame.h"
#include "../ai/units.h"                                                   // game::ai::Game / World (the ships of the world, chain kShips)
#include "../ai/ai_calls.h"
#include "../ai/attack_ctl_level.h"
#include "../ai/director.h"
#include "../input/input.h"
#include "../planes/airframe.h"
#include "../planes/planes_types.h"
#include "clock.h"
#include "gen_src/modules/camera64/bomb_sight_view.h"
#include <cstdio>

namespace x32 { void glog(const char* format, ...); }
namespace ultra { int IniInt(const char*, const char*, int); float IniFloat(const char*, const char*, float); }

namespace bomb_sight {
namespace {
using namespace ::menu;
struct Settings { bool on; float rate; };
const Settings& settings() {
    static const Settings s{ultra::IniInt("bomb_sight", "enabled", 1) != 0, ultra::IniFloat("bomb_sight", "aim_rate", 4.0f)};
    return s;
}
struct ViewScreen {                                                        // PlaneHudScreen (6082D0 writes bombView every frame; plane +900h is the phase of the flight, not this)
    u8 unknown000[0x94];
    u32 outsideCamera;                                                      // 0 in the cockpit
    u8 unknown098[0x20];
    u32 plane;
    u8 fireLocked, bombView;
};
static_assert(offsetof(ViewScreen, outsideCamera) == 0x94 && offsetof(ViewScreen, plane) == 0xB8 && offsetof(ViewScreen, bombView) == 0xBD);
constexpr s32 kLevelBomber = 16, kPlaneView = 2;
constexpr s32 kSightAction = 167, kCockpitAction = 223, kZoomAction = 224;   // IC_PLANE_BOMBSWITCH; the last two: both on the middle button; the key page gives a pad's right stick only the first
constexpr int kIsKind = 23;
struct PlaneSize { u8 unknown00[0xA8]; float height; };                     // VehicleClass: length, width, height
constexpr float kPlaneAngle = 0.69813174f;                                  // Globals.FOVs.Plane 40 degrees: the view at factor 1

struct State {
    u32 plane = 0;
    int zoom = kFirstZoom;
    Aim aim;
    Vec place{}, impact{};                                                  // the plane, and where a bomb dropped now falls
    float fall = 0.0f, time = -1.0f;
    bool on = false, drawn = false, mayDrop = false;
    float zoomedAt = -1.0f;                                                 // game time of the last press of a zoom button
    Hold hold;
    Stick stick{};                                                          // the last one it gave
};
State g;
int g_unseen = 0, g_wheel = 0;                                              // readings of the mouse since the last look: a HUD that stopped lets go; the wheel's way
constexpr int kUnseen = 8, kNotch = 120;                                    // one notch of the wheel (WHEEL_DELTA)
template <class T> T& at(u32 address) { return *reinterpret_cast<T*>(static_cast<uintptr_t>(address)); }
Vec vec(const Vec3& v) { return {v.x, v.y, v.z}; }
bool isOpenNow() { return g.on && g_unseen <= kUnseen; }
bool isOpenOf(u32 plane) { return plane && plane == g.plane && isOpenNow(); }
::input::Action& action(s32 number) { return owners::inputManager<::game::Ref<::input::InputManager>>().get()->actions[number]; }
bool isHeld(s32 number) { const ::input::Action& a = action(number); return a.down && a.value > 0.0f; }
bool carries(u32 plane, u32 what) { return call<bool>(what, &at<u8>(plane), {0}); }
Load loadOf(u32 plane) {
    const u32 cls = at<exe_fields::Unit>(plane).unitClass;
    return {callVirtual<bool>(&at<u8>(plane), kIsKind, {kLevelBomber}), cls && attack_ctl::bombsLevel(static_cast<unsigned>(at<exe_fields::VehicleClass>(cls).number)),
            carries(plane, exe::fn::armedPlane::carriesBombs), carries(plane, exe::fn::armedPlane::carriesTorpedo)};
}
bool sightOf(const ViewScreen& screen) {
    const u32 plane = screen.plane;
    if (!plane || !isHeld(kSightAction)) return false;
    return isOpen(g.on && g.plane == plane, true, screen.outsideCamera != 0, !at<exe_fields::Entity>(plane).dead, loadOf(plane));
}
// the game's own gates: its bomb view (roll and pitch within the limit, bombs, doors), the attitude of the release, the doors open
bool mayDropNow(const ViewScreen& screen) {
    const auto* plane = &at<u8>(screen.plane);
    return screen.bombView && carries(screen.plane, exe::fn::planes::canDrop) && call<bool>(exe::fn::weapons::BSP_Plane_BombReleaseAttitudeGate, plane) &&
           call<bool>(exe::fn::other::BSP_Unit_CanReleaseOrdnance, plane);
}
Vec velocityOf(const void* unit) {
    alignas(16) Vec3 speed{};
    callVirtual(unit, exe::slot::entity::velocityOf / 4, {&speed});
    return vec(speed);
}
void setZoom(int zoom) { if (zoom != g.zoom) { g.zoom = zoom; x32::glog("bomb_sight: %.0f m of sea", kSeaWidth[zoom]); } }
// one press may come as two actions, in the same picture
void pressZoom() {
    const float now = ::weapons::gameTime();
    if (std::fabs(now - g.zoomedAt) < 0.1f) return;
    g.zoomedAt = now;
    setZoom(nextZoom(g.zoom));
}

// after the game has set its own view angle
void look(u32 screen) {
    const u32 plane = at<ViewScreen>(screen).plane;
    const bool on = sightOf(at<ViewScreen>(screen));
    if (on && (!g.on || g.plane != plane)) {
        const bool drawn = g.drawn;
        const int zoom = g.zoom;
        g = State{};
        g.plane = plane; g.zoom = zoom; g.on = true; g.drawn = drawn;
        g_wheel = 0;
        x32::glog("bomb_sight: on, class %d", at<exe_fields::VehicleClass>(at<exe_fields::Unit>(plane).unitClass).number);
    }
    g_unseen = 0;
    if (!on) { if (g.on) x32::glog("bomb_sight: off, key %d (%.2f) outside camera %d plane %d", isHeld(kSightAction), action(kSightAction).value, at<ViewScreen>(screen).outsideCamera != 0, plane != 0); g.on = false; return; }
    if (actionPressed(kZoomAction)) pressZoom();
    if (const int notches = g_wheel / kNotch) { g_wheel -= notches * kNotch; setZoom(wheelZoom(g.zoom, notches)); }
    alignas(16) Vec3 impact{};
    call(exe::fn::weapons::BSP_Plane_PredictBombImpactPoint, &at<u8>(plane), {&impact});
    g.place = vec(*call<const Vec3*>(exe::fn::entity::worldPosition, &at<u8>(plane)));
    g.impact = vec(impact);
    const float now = ::weapons::gameTime();
    follow(g.aim, g.impact - g.place, now, settings().rate);
    g.fall = fallTime(g.impact - g.place, level(velocityOf(&at<u8>(plane))));
    g.mayDrop = mayDropNow(at<ViewScreen>(screen));
    const float angle = viewAngle(kSeaWidth[g.zoom], length(g.aim.to));
    call(exe::fn::session::setUnitView, owners::game<hot::Ref<void>>().get(), {angle / kPlaneAngle, kPlaneView});
    cam64::g_bombSightView = {plane, cam64::kBombSightSteps, eyeBelow(at<PlaneSize>(at<exe_fields::Unit>(plane).unitClass).height), {g.aim.to.x, g.aim.to.y, g.aim.to.z}};
    if (now - g.time > 2.0f || now < g.time) {
        g.time = now;
        x32::glog("bomb_sight: height %.0f impact %.0f m ahead fall %.1f s zoom %.0f m angle %.1f deg; hold %.0f m pitch %.1f trim %.1f roll %.1f stick %.2f %.2f", g.place.y, level(g.aim.to), g.fall, kSeaWidth[g.zoom], angle * 57.29578f,
                  g.hold.height, ::game::planes::airframeAt(plane).attitude.pitch * 57.29578f, g.hold.trim * 57.29578f, ::game::planes::airframeAt(plane).attitude.roll * 57.29578f, g.stick.pitch, g.stick.roll);
    }
}

// ---- the stick
void steer(u32 plane, ::game::planes::PilotCommand& command) {
    const auto& angles = ::game::planes::airframeAt(plane).attitude;
    const auto& cls = *reinterpret_cast<const ::game::planes::Plane*>(static_cast<uintptr_t>(plane))->cls.get();
    const Vec speed = velocityOf(&at<u8>(plane));
    const Vec place = vec(*call<const Vec3*>(exe::fn::entity::worldPosition, &at<u8>(plane)));
    const Stick stick = g.stick = holdLevel(g.hold, {place.y, speed.y, length(speed), angles.pitch, angles.roll, cls.pitchRate, cls.rollRate, std::atan2(speed.x, speed.z)},
                                  {command.yaw, command.pitch, command.roll}, ::weapons::gameTime());
    command.yaw = stick.yaw;
    command.pitch = stick.pitch;
    command.roll = stick.roll;
}

// ---- close formation
Shares g_shares;
const ::game::mission_end::Registered kMissionEnd("bomb sight", nullptr, +[] { g_shares.clear(); g = State{}; });
struct Station { Vec3 place; float heading, pitch; };                       // 7F23A0 writes it
void closeUp(u32 squadron, s32 index, Station& station) {
    const auto& planes = ::game::planes::rosterAt(squadron);
    const auto* leader = planes.count > 0 ? planes.items[0] : nullptr;
    if (!leader || index <= 0) return;
    const u32 leads = ::game::addressOf(leader);
    const Vec place = vec(*call<const Vec3*>(exe::fn::entity::worldPosition, leader));
    const float now = ::weapons::gameTime();
    const auto [share, tell] = g_shares.step(squadron, isOpenOf(leads), now);
    if (share <= 0.0f) return;
    const auto& cls = at<exe_fields::VehicleClass>(at<exe_fields::Unit>(leads).unitClass);
    const auto& front = at<exe_fields::Entity>(leads).world.forward;
    const Vec ahead = Vec{front[0], 0.0f, front[2]} * (1.0f / std::max(std::hypot(front[0], front[2]), 1e-4f));
    float along[8], gap = 1e9f;                                             // squadrons have at most 5 planes
    const s32 count = std::min<s32>(planes.count, 8);
    for (s32 i = 0; i < count; ++i) {
        const Vec off = vec(*call<const Vec3*>(exe::fn::entity::worldPosition, planes.items[i])) - place;
        along[i] = off.x * ahead.x + off.z * ahead.z;
        for (s32 j = 0; j < i; ++j) gap = std::min(gap, std::fabs(along[i] - along[j]));
    }
    const Vec to = closePlace(vec(station.place), place, ahead, closeSlot(index, cls.width), share, roomFor(gap, cls.width));
    station.place = {to.x, to.y, to.z};
    if (!tell) return;
    char text[200];
    int n = 0;
    float least = 1e9f;
    for (s32 i = 1; i < planes.count && n < 150; ++i) {
        const Vec off = vec(*call<const Vec3*>(exe::fn::entity::worldPosition, planes.items[i])) - place;
        n += std::snprintf(text + n, sizeof text - n, " %d: %.0f right %.0f back %.0f up;", i, off.x * ahead.z - off.z * ahead.x, -(off.x * ahead.x + off.z * ahead.z), off.y);
        for (s32 j = 0; j < i; ++j)
            least = std::min(least, length(vec(*call<const Vec3*>(exe::fn::entity::worldPosition, planes.items[j])) - (place + off)));
    }
    if (n) x32::glog("bomb_sight: formation %08X close %.2f:%s least %.0f m, span %.0f", squadron, share, text, least, cls.width);
}

// ---- the widgets, placed by the middle of the picture (0.5, 0.5) whatever the page's own shift on a wide screen
constexpr const char* kFrame[] = {"bomb_sight_mask_Icon", "bomb_sight_left_Icon", "bomb_sight_right_Icon"};
constexpr const char *kRing = "bomb_sight_ring_Icon", *kLead = "bomb_sight_lead_Icon", *kArrow = "bomb_sight_arrow_Icon", *kLine = "bomb_sight_info_Text";
constexpr Colour kWhite{1.0f, 1.0f, 1.0f, 1.0f}, kGreen{0.35f, 1.0f, 0.4f, 1.0f}, kAmber{1.0f, 0.75f, 0.2f, 1.0f}, kRed{1.0f, 0.22f, 0.15f, 1.0f};
constexpr float kPageX = 0.75f;                                              // the page is 4/3 of its height wide: one height = 0.75 of its x
float g_alarmLogged = -1.0f;
constexpr float kFarthest = 3000.0f;                                        // metres: no ship covers more while a bomb falls
constexpr float kSideMiddle = 0.875f, kSideWide = 1.0f, kLineBelow = 0.44f;                   // middle of a side panel from the middle of the picture; the text line
Widget* child(u32 page, const char* name) { const OwnedString text(name); return call<Widget*>(exe::fn::widget::findChild, page, {&text, 1}); }
void put(Widget* w, u32 page, float x, float y) {
    const Vec3 corner = placeOf(&at<Widget>(page));
    call(exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, w, {x - corner.x, y - corner.y});
}
void hide(Widget* w) { if (w) show(w, false); }
// a mark on a place of the sea, where the camera shows it
void mark(Widget* w, u32 page, const Vec& where, const Colour& colour) {
    if (!w) return;
    const Vec3 world{where.x, where.y, where.z};
    float picture[8] = {};
    constexpr s32 kOnScreen = 7;
    if (callRegisters<s32>(exe::fn::camera::BSP_Camera_ProjectWorldToScreen, &world, picture, {1, 1}) != kOnScreen) { hide(w); return; }
    put(w, page, picture[0], picture[1]);                                   // a place on the page: the middle of the picture = 0.5, 0.5
    setColour(w, colour);
    show(w, true);
}
// the living ship that a bomb dropped now misses least, within half the frame
const ::game::ai::Unit* aimedAt(const Vec& impact, float fall, float within) {
    const auto* const game = owners::game<::game::Ref<::game::ai::Game>>().get();
    const auto* const world = game ? game->world.get() : nullptr;
    const ::game::ai::Unit* best = nullptr;
    if (!world) return nullptr;
    for (const ::game::ai::Unit* unit : world->chains[::game::ai::kShips]) {
        if (!unit->isActive()) continue;
        const Vec place = vec(::game::ai::positionOf(unit));
        if (level(place - impact) > kFarthest) continue;
        const float off = miss(impact, place, velocityOf(unit), fall);
        if (off < within) { within = off; best = unit; }
    }
    return best;
}
// the enemy fighter that is the nearest danger, of those the player's side knows (as weapons/missiles/aam_lock.cpp contactsOf)
struct SideKnowledge { u8 unknown000[0xDE8]; u32 flying; };
struct SeenNode { u32 unknown0, next, seen; };
struct Seen { u32 unknown0, unit; };
static_assert(offsetof(SideKnowledge, flying) == 0xDE8);
bool isFighter(const ::game::ai::Unit* unit) {                              // a plane that is made neither for bombs, torpedoes nor looking out
    constexpr s32 kPlane = 15, kNotFighters[] = {16, 17, 18, 21, 22};
    if (!callVirtual<bool>(unit, kIsKind, {kPlane})) return false;
    for (const s32 kind : kNotFighters) if (callVirtual<bool>(unit, kIsKind, {kind})) return false;
    return true;
}
bool nearestFighter(Vec& to) {
    const auto* me = &at<::game::ai::Unit>(g.plane);
    const Vec own = velocityOf(me);
    const u32 knowledge = call<u32>(exe::fn::entity::knowledgeOf, me->side);
    float worst = 0.0f;
    int guard = 0;
    for (u32 node = knowledge ? at<SideKnowledge>(knowledge).flying : 0; node && ++guard < 500; node = at<SeenNode>(node).next) {
        const u32 seen = at<SeenNode>(node).seen, unit = seen ? at<Seen>(seen).unit : 0;
        if (!unit || unit == g.plane) continue;
        const auto* other = &at<::game::ai::Unit>(unit);
        if (!other->isActive() || !isFighter(other) || !callRegisters<s32>(exe::fn::entity::areHostile, me->side, other->side)) continue;
        const Vec way = vec(::game::ai::positionOf(other)) - g.place;
        const float danger = alarm(way, velocityOf(other) - own);
        if (danger > worst) { worst = danger; to = way; }
    }
    return worst > 0.0f;
}
void setSize(Widget* w, float wide, float high) {
    ExeFrame frame(sizeof(Vec2));                                          // the size on the game's stack: a host local has no game address
    Vec2* size = x32::gp<Vec2>(cpu().esp);
    *size = {wide, high};
    callVirtual(w, 22, {size});
}
// the part of the page's height that the picture shows: 1 from 4:3 to 16:9; a wider picture cuts the game's page above and below (21:9: 0.75). The
// sight is made smaller by it, so its window keeps kFramePart of the picture, and with it the metres of sea
float visiblePart() {
    ExeFrame frame(2 * sizeof(float));                                     // on the game's stack, as above
    float* shape = x32::gp<float>(cpu().esp);
    shape[0] = shape[1] = 1.0f;
    call(exe::fn::render::shapeOf, shape);
    return shape[1] > 0.2f && shape[1] < 2.0f ? shape[1] : 1.0f;
}
void turnTo(Widget* w, float angle) { callVirtual(w, 17, {angle}); }         // radians against the clock
void draw(u32 screen) {
    const auto& hud = at<exe_fields::PlaneScreen>(screen);
    const u32 page = hud.page;
    if (!page || (!g.on && !g.drawn)) return;
    Widget *ring = child(page, kRing), *lead = child(page, kLead), *line = child(page, kLine), *arrow = child(page, kArrow);
    const bool on = g.on && hud.plane == g.plane;
    const float seen = visiblePart();
    for (int i = 0; i < 3; ++i) {
        Widget* part = child(page, kFrame[i]);
        if (!part) continue;
        if (on) {
            setSize(part, (i ? kSideWide : kPageX) * seen, seen);
            put(part, page, 0.5f + (i ? (i == 1 ? -kSideMiddle : kSideMiddle) : 0.0f) * seen, 0.5f);
        }
        show(part, on);
    }
    g.drawn = on;
    if (!on) { hide(ring); hide(lead); hide(line); hide(arrow); return; }
    const float width = kSeaWidth[g.zoom], spread = bomb_spread::radiusAt(g.place.y);
    bool good = false;
    if (const ::game::ai::Unit* ship = aimedAt(g.impact, g.fall, reach(width))) {
        const Vec there = leadPoint(vec(::game::ai::positionOf(ship)), velocityOf(ship), g.fall);
        good = onTarget(g.impact, there, spread);
        mark(lead, page, there, good ? kGreen : kAmber);
    } else hide(lead);
    const Ring colour = ringColour(g.mayDrop, good);
    if (const float high = ringSize(spread / width) * seen; ring) setSize(ring, high * kPageX, high);
    mark(ring, page, g.impact, colour == Ring::kRed ? kRed : colour == Ring::kGreen ? kGreen : kWhite);
    if (Vec to{}; arrow && nearestFighter(to)) {
        const Mark at = arrowAt(g.aim.to, to);
        put(arrow, page, 0.5f + at.x * kPageX * seen, 0.5f + at.y * seen);
        turnTo(arrow, -at.turn);
        setColour(arrow, kRed);
        show(arrow, true);
        const float now = ::weapons::gameTime();
        if (now - g_alarmLogged > 2.0f || now < g_alarmLogged) { g_alarmLogged = now; x32::glog("bomb_sight: fighter %.0f m away, %.0f deg from ahead", length(to), at.turn * 57.29578f); }
    } else hide(arrow);
    if (line) {
        char text[64];
        std::snprintf(text, sizeof text, "%.0f m   %.0f s   %.0f m", ::shown::altitude(g.place.y), g.fall, ::shown::altitude(width));
        const OwnedString shown(text);
        call(exe::fn::widget::setTextSource, line, {&shown, 1});
        put(line, page, 0.5f, 0.5f + kLineBelow * seen);
        show(line, true);
    }
}

x32::Fn g_viewNext = nullptr, g_hudNext = nullptr, g_effectsNext = nullptr, g_commandNext = nullptr, g_stationNext = nullptr, g_mouseNext = nullptr;
template <class DO> void keepingAnswer(x32::Cpu& c, DO work) {
    const x32::Cpu answer = c;
    work();
    c = answer;
}
template <x32::Fn* NEXT, void (*DO)(u32)> void around(x32::Cpu& c) {
    const u32 screen = c.ecx;
    (*NEXT)(c);
    if (screen) keepingAnswer(c, [&] { DO(screen); });
}
void beforeEffects(x32::Cpu& c) {                                           // "pressed" = down now and not before
    if (isOpenNow()) {
        ::input::Action& a = action(kCockpitAction);
        if (a.down && !a.downBefore) pressZoom();
        a.downBefore = a.down; a.valueBefore = a.value;
    }
    g_effectsNext(c);
}
void onCommand(x32::Cpu& c) {
    const u32 plane = c.ecx, block = at<u32>(c.esp + 4);
    if (!block || !isOpenOf(plane)) { g_commandNext(c); return; }
    auto& command = at<::game::planes::PilotCommand>(block);
    const ::game::planes::PilotCommand asked = command;
    keepingAnswer(c, [&] { steer(plane, command); });
    g_commandNext(c);
    command = asked;
}
void onStation(x32::Cpu& c) {
    const u32 squadron = c.ecx, index = at<u32>(c.esp + 4), station = at<u32>(c.esp + 8);
    g_stationNext(c);
    if (squadron && station) keepingAnswer(c, [&] { closeUp(squadron, static_cast<s32>(index), at<Station>(station)); });
}
void onMouse(x32::Cpu& c) {
    const u32 mouse = c.ecx;
    g_mouseNext(c);
    if (g_unseen <= kUnseen) ++g_unseen;
    if (!mouse || !isOpenNow()) return;
    auto& m = at<::input::Mouse>(mouse);
    if (m.isRead) { g_wheel += m.moved[2]; m.moved[2] = 0; }
}
}  // namespace
}  // namespace bomb_sight

namespace x32 {
// replace_install() calls it after the last row is in the table (clean\replace.cpp), after hud_readouts_install (both go round 609BD0)
void bomb_sight_install() {
    using namespace bomb_sight;
    if (!settings().on) { glog("bomb_sight: off ([bomb_sight] enabled=0)"); return; }
    struct Hook { u32 va; Fn fn; Fn* next; };
    const Hook hooks[] = {{::game::exe::fn::planes::BSP_PlaneHudScreen_UpdateViewFov, &around<&g_viewNext, &look>, &g_viewNext},
                          {::game::exe::fn::plane::instruments, &around<&g_hudNext, &draw>, &g_hudNext},
                          {::game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Update, &beforeEffects, &g_effectsNext},
                          {::game::exe::fn::planes::BSP_Plane_SetPilotCommandBlock, &onCommand, &g_commandNext},
                          {::game::exe::fn::planes::placeInFormation, &onStation, &g_stationNext},
                          {::game::exe::fn::camera::BSP_MouseDevice_PollState, &onMouse, &g_mouseNext}};
    int on = 0;
    for (const Hook& h : hooks) {
        const Fn f = wrap_fn(h.va, h.fn);
        if (f && f != h.fn) { *h.next = f; ++on; }
        else if (f) wrap_fn(h.va, f);                                        // our own wrap came back: put it back as it was
    }
    glog("bomb_sight: %d of %d functions wrapped", on, static_cast<int>(sizeof hooks / sizeof *hooks));
}
}  // namespace x32
extern "C" int x64_keep_bomb_sight() { return 1; }
