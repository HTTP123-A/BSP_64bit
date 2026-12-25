// missile_map.cpp - draws in-flight Missile shots on the tactical map (HudMapScreen_Update) and minimap (HudMinimapScreen_Update).
// Projection, radar clamping, heading rotation and widget-pool reuse live in missile_map.h; this file adapts them to the game's
// HudMapScreen, HudMinimapScreen and GuiWidget calls. Module: missile_flight (same module as rocket_step.cpp).
#include "../../shared/owners.h"
#include "../../shared/exe_fields.h"
#include <cmath>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../../shared/game.h"
#include "../../exe/addresses.h"
#include "missile_map.h"
#include "own/shared/mission_end.h"
#include "../torpedo_sight.h"


namespace weapons::missile {
namespace {
using game::Ref; using game::Vec3; using game::addressOf; using game::call; using game::callVirtual; using game::global;
using game::s32; using game::u8; using game::u32;

struct Colour { float r, g, b, a; };
static_assert(sizeof(Colour) == 16);

// ---- verified layouts of the game's map, minimap, config and camera structs
struct MapScreenView {
    u8 unknown000[0x30];
    float worldPerScreenX, worldPerScreenY;                 // +30h / +34h
    u8 unknown038[0x58];
    u32 classIconsPage;                                     // +90h: GUI_classicons page
    u8 unknown094[0x18];
    u32 classIconTemplate;                                  // +ACh: map_class_Icon (states [35]/[36] = missile_asm_s / missile_sam_s)
    u8 unknown0B0[0x49C];
    float worldCentreX, worldCentreZ;                       // +54Ch / +550h
};
static_assert(offsetof(MapScreenView, worldPerScreenX) == 0x30 && offsetof(MapScreenView, classIconsPage) == 0x90);
static_assert(offsetof(MapScreenView, classIconTemplate) == 0xAC && offsetof(MapScreenView, worldCentreX) == 0x54C);

struct MinimapScreenView {
    u8 unknown00[0x70];
    u32 templatePlane;                                      // +70h: item_plane_Icon
    u8 unknown74[0xC];
    Colour colourSide1;                                     // +80h: red
    Colour colourSide0;                                     // +90h: blue
    u8 unknownA0[0x20];
    Colour colourSide2;                                     // +C0h: grey
    u8 unknownD0[0x20];
    u32 iconLayer;                                          // +F0h: unit_marker_Group
};
static_assert(offsetof(MinimapScreenView, templatePlane) == 0x70 && offsetof(MinimapScreenView, colourSide1) == 0x80);
static_assert(offsetof(MinimapScreenView, colourSide0) == 0x90 && offsetof(MinimapScreenView, colourSide2) == 0xC0);
static_assert(offsetof(MinimapScreenView, iconLayer) == 0xF0);

struct GlobalConfigView {
    u8 unknown000[0x6C];
    float minimapRadiusMeters;                              // +6Ch
    float minimapMaxRangeMeters;                            // +70h
    u8 unknown074[0x94];
    Colour colourSide0;                                     // +108h: Allied tactical map colour
    u8 unknown118[0x10];
    Colour colourSide1;                                     // +128h: Axis tactical map colour
};
static_assert(offsetof(GlobalConfigView, minimapRadiusMeters) == 0x6C && offsetof(GlobalConfigView, minimapMaxRangeMeters) == 0x70);
static_assert(offsetof(GlobalConfigView, colourSide0) == 0x108 && offsetof(GlobalConfigView, colourSide1) == 0x128);

struct CameraTransformView {
    u8 unknown000[0x5C];
    u8 flags;                                               // +5Ch: bit 1 (value 2) = world matrix is fresh
    u8 unknown05D[0xB3];
    float forwardX;                                         // +110h
    u32 unknown114;
    float forwardZ;                                         // +118h
};
static_assert(offsetof(CameraTransformView, flags) == 0x5C && offsetof(CameraTransformView, forwardX) == 0x110 && offsetof(CameraTransformView, forwardZ) == 0x118);

struct GameCameraView {
    u8 unknown0000[0x18EC];
    s32 localPlayer;                                        // +18ECh
    u8 unknown18F0[0x10C];
    Ref<CameraTransformView> camera;                        // +19FCh
};
static_assert(offsetof(GameCameraView, localPlayer) == 0x18EC && offsetof(GameCameraView, camera) == 0x19FC);

struct EntityPoseView {
    u8 unknown000[0xC8];
    u8 worldValid;                                          // +C8h
    u8 unknown0C9[0x33];
    float worldX, worldY, worldZ;                           // +FCh / +100h / +104h
};
static_assert(offsetof(EntityPoseView, worldValid) == 0xC8 && offsetof(EntityPoseView, worldX) == 0xFC);

constexpr int kSlotSetVisible = 13;
constexpr int kSlotSetRotation = 17;
constexpr int kSlotSetColor = 20;
constexpr int kSlotSelectState = 34;
constexpr u8 kCameraWorldFreshFlag = 0x2;
constexpr s32 kMaxLocalPlayerSlot = 7;
constexpr Colour kNeutralWhite{1.0f, 1.0f, 1.0f, 1.0f};

// ours [realism] torpedo_detect (torpedo_sight.h): the torpedoes the player's side may see join the missiles: its own, and the enemy ones its
// ships have detected (sonar, lookouts). Tactical map: state [18] of map_class_Icon (common/icons/class/ammo_torpedo_s.tga); minimap: the arrow.
constexpr s32 kTorpedoIcon = 17;
u32 controlledUnit() { return ::game::callVia<u32>(k3_004B4B00, game::exe::fn::hud::playerUnit, 0); }   // Game_GetControlledVehicle (one place)
s32 playerSide() {
    const u32 unit = controlledUnit();
    return unit ? *reinterpret_cast<const s32*>(static_cast<uintptr_t>(unit) + offsetof(exe_fields::Entity, side)) : -1;
}
int withTorpedoes(ShotView* views, int count, int most) {
    if (!torpedo_sight::settings().detect || count >= most) return count;
    const s32 side = playerSide();
    if (side < 0) return count;
    static torpedo_sight::Shown seen[game::limits::kMissilesInFlight];
    const int n = torpedo_sight::shownTo(side, seen, most - count < game::limits::kMissilesInFlight ? most - count : game::limits::kMissilesInFlight);
    for (int i = 0; i < n; ++i) {
        const torpedo_sight::Shown& t = seen[i];
        views[count++] = ShotView{0.0, 0, 0, t.side, t.x, t.y, t.z, t.fx, t.fz, 0, 0, kTorpedoIcon};
    }
    return count;
}

map::WidgetPool g_tacticalPool{};
map::WidgetPool g_minimapPool{};
// the pages go with their mission and the next ones may stand at their addresses: bind() would then keep the freed icons
const game::mission_end::Registered kMissionEnd("missile map", +[] { g_tacticalPool = {}; g_minimapPool = {}; });

// ---- tactical map draw (after HudMapScreen_Update)
struct TacticalMapOps {
    u32 classIconTemplate = 0;
    const GlobalConfigView* config = nullptr;

    u32 cloneWidget() const {
        if (!classIconTemplate) return 0;
        return ::game::callVia<u32>(k3_00AAB4C0, game::exe::fn::widget::clone, classIconTemplate, {0});
    }
    bool isInside(float x, float y, float z) const {
        const Vec3 point{x, y, z};
        return ::game::callVia<bool>(k3_0059D410, game::exe::fn::hud::BSP_HudMap_IsPointInsideMapArea, 0, {&point});
    }
    void place(u32 widget, const map::TacticalMapPlacement& p) const {
        callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSelectState, {p.icon, 0, 1.0f});
        const Vec3 pos{p.x, p.y, p.z};
        ::game::callVia<u32>(k3_00AA8240, game::exe::fn::widget::setPlace, widget, {&pos});
        const Colour colour = config ? (p.side == 0 ? config->colourSide0 : p.side == 1 ? config->colourSide1 : kNeutralWhite) : kNeutralWhite;
        callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSetColor, {&colour});
        callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSetVisible, {1});
    }
    void hide(u32 widget) const {
        callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSetVisible, {0});
    }
};

void drawTacticalMap(u32 screenAddress) {
    if (!screenAddress) return;
    const auto* screen = reinterpret_cast<const MapScreenView*>(static_cast<uintptr_t>(screenAddress));
    if (!screen->classIconsPage || !screen->classIconTemplate) return;
    static ShotView views[game::limits::kMissilesInFlight];
    const int count = withTorpedoes(views, missilesInFlight(views, game::limits::kMissilesInFlight), game::limits::kMissilesInFlight);
    if (count == 0 && g_tacticalPool.allocated == 0) return;
    map::TacticalMapSpec spec{};
    spec.worldCentreX = screen->worldCentreX;
    spec.worldCentreZ = screen->worldCentreZ;
    spec.worldPerScreenX = screen->worldPerScreenX;
    spec.worldPerScreenY = screen->worldPerScreenY;
    spec.originX = global<float>(game::exe::var::data::mapOriginX);
    spec.originY = global<float>(game::exe::var::data::mapOriginY);
    const auto* config = ::game::callVia<const GlobalConfigView*>(k3_00432650, game::exe::fn::score::settings, 0);
    TacticalMapOps ops{screen->classIconTemplate, config};
    map::syncTacticalMap(ops, g_tacticalPool, screenAddress, screen->classIconsPage, spec, views, count);
}

// ---- minimap draw (after HudMinimapScreen_Update)
struct MinimapOps {
    const MinimapScreenView* screen = nullptr;

    u32 cloneWidget() const {
        if (!screen || !screen->templatePlane || !screen->iconLayer) return 0;
        const u32 widget = ::game::callVia<u32>(k3_00AAB4C0, game::exe::fn::widget::clone, screen->templatePlane, {0});
        if (!widget) return 0;
        ::game::callVia<u32>(k3_00AAA5A0, game::exe::fn::menu::attach, screen->iconLayer, {widget, 0});
        return widget;
    }
    void place(u32 widget, const map::MinimapPlacement& p) const {
        const Vec3 localPos{p.localX, p.localY, p.localZ};
        ::game::callVia<u32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, widget, {&localPos});
        callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSetRotation, {p.rotationRad});
        const Colour& colour = p.side == 0 ? screen->colourSide0 : p.side == 1 ? screen->colourSide1 : screen->colourSide2;
        callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSetColor, {&colour});
        callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSetVisible, {1});
    }
    void hide(u32 widget) const {
        callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSetVisible, {0});
    }
};

void drawMinimap(u32 screenAddress) {
    if (!screenAddress) return;
    const auto* screen = reinterpret_cast<const MinimapScreenView*>(static_cast<uintptr_t>(screenAddress));
    if (!screen->templatePlane || !screen->iconLayer) return;
    static ShotView views[game::limits::kMissilesInFlight];
    const int count = withTorpedoes(views, missilesInFlight(views, game::limits::kMissilesInFlight), game::limits::kMissilesInFlight);
    if (count == 0 && g_minimapPool.allocated == 0) return;

    const u32 gameAddress = owners::game<u32>();
    const auto* game = reinterpret_cast<const GameCameraView*>(static_cast<uintptr_t>(gameAddress));
    const u32 controlledAddress = controlledUnit();
    if (!game || game->localPlayer < 0 || game->localPlayer > kMaxLocalPlayerSlot || !controlledAddress) {
        MinimapOps ops{screen};
        map::syncMinimap(ops, g_minimapPool, screenAddress, screen->iconLayer, {}, nullptr, 0);
        return;
    }
    const auto* config = ::game::callVia<const GlobalConfigView*>(k3_00432650, game::exe::fn::score::settings, 0);
    auto* camera = game->camera.get();
    if (!config || !camera) return;

    auto* controlled = reinterpret_cast<EntityPoseView*>(static_cast<uintptr_t>(controlledAddress));
    if (controlled->worldValid == 0) ::game::callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, controlled);
    if ((camera->flags & kCameraWorldFreshFlag) == 0) ::game::callVia<u32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, camera);

    map::MinimapSpec spec{};
    spec.originX = controlled->worldX;
    spec.originY = controlled->worldY;
    spec.originZ = controlled->worldZ;
    spec.radarRadiusMeters = config->minimapRadiusMeters;
    spec.maxRangeMeters = config->minimapMaxRangeMeters;
    spec.cameraRotationRad = -std::atan2(camera->forwardX, camera->forwardZ);
    MinimapOps ops{screen};
    map::syncMinimap(ops, g_minimapPool, screenAddress, screen->iconLayer, spec, views, count);
}

// ---- wraps around the game's screen updates (thiscall, ret 4). They go ROUND whatever runs there (auto_menu's C++ of the same update has the
// address too, and a second row at one address is "not used": B10.39 drew no missile), put on by missile_map_install after the table is final.
x32::Fn g_tacticalNext = nullptr, g_minimapNext = nullptr;
void updateTacticalMap(x32::Cpu& c) {
    const u32 screen = c.ecx;
    g_tacticalNext(c);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    drawTacticalMap(screen);
    c.eax = eax;
    c.ecx = ecx;
    c.edx = edx;
}
void updateMinimap(x32::Cpu& c) {
    const u32 screen = c.ecx;
    g_minimapNext(c);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    drawMinimap(screen);
    c.eax = eax;
    c.ecx = ecx;
    c.edx = edx;
}
}  // namespace
namespace aam { void forgetBox(); }                                       // aam_lock.cpp
// the mission's screens go (68B630) and the clones with them: the next mission can get its screens at the same addresses, bind() would not see it
void forgetWidgets() {
    g_tacticalPool = {};
    g_minimapPool = {};
    aam::forgetBox();
}
}  // namespace weapons::missile

namespace x32 {
bool rep_on(const char* module, u32 va);                                  // replace.cpp: the switch of a module at an address
// replace_install() calls it after the last row is in the table (clean\replace.cpp). Twice is harmless: the second call finds its own wrap.
void missile_map_install() {
    using namespace weapons::missile;
    if (!rep_on("missile_flight", ::game::exe::fn::hud::BSP_HudMapScreen_Update)) { glog("missile_map: off (missile_flight=0)"); return; }
    const Fn t = wrap_fn(::game::exe::fn::hud::BSP_HudMapScreen_Update, &updateTacticalMap);
    if (t && t != &updateTacticalMap) g_tacticalNext = t;
    const Fn m = wrap_fn(::game::exe::fn::menu::HudMinimapScreen_Update, &updateMinimap);
    if (m && m != &updateMinimap) g_minimapNext = m;
    if (!g_tacticalNext || !g_minimapNext) {                              // put back what was there: no missile symbols, the maps as before
        if (g_tacticalNext) wrap_fn(::game::exe::fn::hud::BSP_HudMapScreen_Update, g_tacticalNext);
        if (g_minimapNext) wrap_fn(::game::exe::fn::menu::HudMinimapScreen_Update, g_minimapNext);
        g_tacticalNext = g_minimapNext = nullptr;
        glog("missile_map: no HudMapScreen_Update / HudMinimapScreen_Update to wrap: no missile symbols");
        return;
    }
    glog("missile_map: Missile shots drawn after HudMapScreen_Update and HudMinimapScreen_Update");
}
}  // namespace x32
extern "C" int x64_keep_missile_map() { return 1; }
