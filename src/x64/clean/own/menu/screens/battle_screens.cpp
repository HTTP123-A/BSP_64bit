// battle_screens.cpp - small screens of the battle: depth and air of a submarine, a plane that starts, waiting for the others, warnings, binoculars, spectator.
#include "screen_parts.h"
#include "loading_texts.h"
#include "../widgets/text_parts.h"
#include "own/shared/working_precision.h"
#include <cmath>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_battle_screens";
constexpr u32 kUnitList = 64, kWarnings = 196;                            // screens of the HUD by their place in InGameInterface
constexpr float kFullCircle = 6.2831855f;                                 // radians

// ---- submarine: arrows for depth and air
struct SubmarineScreen : Screen {
    Ref<Widget> page, wantedDepth, depth, air, airWarning;
    u8 isFading, gap1D[3];
    float warningAlpha;
};
AT_OFFSET(SubmarineScreen, warningAlpha, 0x20);
SubmarineScreen* submarineConstruct(SubmarineScreen* s) { constructScreen(s, ::game::exe::vtable::HudSubmarineScreen); return s; }
void submarineDestruct(SubmarineScreen* s) {
    s->table = ::game::exe::vtable::HudSubmarineScreen;
    removePage(s->page.get());
    destroyScreen(s);
}
void submarineRegister(SubmarineScreen* s) {
    registerScreen(s);
    bindLayout(s);
    s->isFading = 0;
    s->warningAlpha = 0;
}
void submarineBindLayout(SubmarineScreen* s) {
    setRef(s->page, PageFile("GUI_sub").widget);
    setRef(s->wantedDepth, Child(s->page, "sub_depht_arrow_dest_Icon").widget);
    setRef(s->depth, Child(s->page, "sub_depth_arrow_Icon").widget);
    setRef(s->air, Child(s->page, "sub_air_arrow_Icon").widget);
    setRef(s->airWarning, Child(s->page, "sub_air_warning_Icon").widget);
}
void submarinePulseWarning(SubmarineScreen* s) {                          // one step up and down with each frame, between hidden and a bit more than half visible
    constexpr float kStep = 0.02f, kBrightest = 0.6f;
    s->warningAlpha = s->isFading ? s->warningAlpha - kStep : s->warningAlpha + kStep;
    const float alpha = s->warningAlpha;
    if (alpha <= 0) s->isFading = 0;
    else if (alpha >= kBrightest) s->isFading = 1;
    setAlpha(s->airWarning.get(), alpha);
}

// ---- a plane of the player starts: the view goes with it
struct Deck { GAP(00, 7C); Ref<void> unit; };                             // ? the part of a ship or airfield that planes start from
struct Site { u32 unknown0; Ref<Deck> deck; };                            // where a plane lands
struct PlaneClass { GAP(000, 198); float unknown198; };                   // ? 0: no plane that goes home
struct Squadron { GAP(000, 404); Ref<void> home; };                       // ship or airfield
struct Plane {
    GAP(000, 538); Ref<PlaneClass> planeClass;
    GAP(53C, 904); u8 isLanding;
    GAP(905, 9D4); Ref<Squadron> squadron;
    GAP(9D8, BF4); Ref<Site> site;
};
AT_OFFSET(Plane, planeClass, 0x538); AT_OFFSET(Plane, isLanding, 0x904); AT_OFFSET(Plane, squadron, 0x9D4); AT_OFFSET(Plane, site, 0xBF4);
struct PlaneSpawnScreen : WatchingScreen { Ref<void> camera; Ref<Plane> plane; Ref<Deck> deck; Ref<Widget> page; };
AT_OFFSET(PlaneSpawnScreen, plane, 0x20); static_assert(sizeof(PlaneSpawnScreen) == 0x2C);
Screen* warningScreen() { return hudScreen(kWarnings); }

PlaneSpawnScreen* planeSpawnConstruct(PlaneSpawnScreen* s) {
    constructScreen(s, ::game::exe::vtable::HudPlaneSpawnScreen);
    s->observer.table = ::game::exe::vtable::HudPlaneSpawnObserver;
    s->observer.links[0] = s->observer.links[1] = s->observer.target.address = 0;
    s->observer.unknown10 = 0;
    s->camera.address = s->plane.address = s->deck.address = 0;
    return s;
}
void planeSpawnDestruct(PlaneSpawnScreen* s) {
    s->table = ::game::exe::vtable::HudPlaneSpawnScreen;
    s->observer.table = ::game::exe::vtable::HudPlaneSpawnObserver;
    removePage(s->page.get());
    call(exe::fn::hud::BSP_HudScreenSlot40_Destruct, s);
}
void planeSpawnRegister(PlaneSpawnScreen* s) {
    registerScreen(s);
    setRef(s->page, PageFile("GUI_plane_spawn").widget);
}
void planeSpawnEnter(PlaneSpawnScreen*) { call(exe::fn::hud::BSP_HudWarningScreen_ShowWait, warningScreen()); }
void planeSpawnExit(PlaneSpawnScreen* s) {
    if (s->plane) { stopObserving(&s->observer, s->plane.get()); s->plane.address = 0; }
    if (s->deck) { stopObserving(&s->observer, s->deck->unit.get()); s->deck.address = 0; }
    if (s->camera) { stopObserving(&s->observer, s->camera.get()); s->camera.address = 0; }
    call(exe::fn::hud::BSP_HudWarningScreen_HideWait, warningScreen());
}
void planeSpawnUpdate(PlaneSpawnScreen* s, float) {                       // the plane can be steered: its squadron becomes the unit of the player. No plane any more: any other unit
    if (!s->plane) call(::game::exe::fn::inGameHudRoot::forceSelectUnit, hudScreen(kUnitList));
    else if (call<bool>(exe::fn::planes::BSP_Plane_IsLocalInputEnabled, s->plane)) call(exe::fn::unit::show, hudScreen(kUnitList), {s->plane->squadron});
}
void planeSpawnForget(Observer* observer, void* gone) {                   // the observer of the screen is told that a unit is deleted
    auto* s = reinterpret_cast<PlaneSpawnScreen*>(reinterpret_cast<u8*>(observer) - offsetof(PlaneSpawnScreen, observer));
    if (s->deck && s->deck->unit.get() == gone) s->deck.address = 0;
    if (s->plane.get() == gone) s->plane.address = 0;
    if (s->camera.get() == gone) s->camera.address = 0;
}
void* planeSpawnHome(const PlaneSpawnScreen* s) {                         // the unit that the camera looks at beside the plane, null: none
    const Plane* plane = s->plane.get();
    if (plane->isLanding) return plane->site ? plane->site->deck->unit.get() : nullptr;
    if (plane->planeClass->unknown198 == 0 || !plane->squadron) return nullptr;
    return plane->squadron->home.get();
}

// ---- before the battle: "press a key to start", in a network game "waiting for the others"
struct BattleGame { GAP(0, 64C); float seconds; GAP(650, 1FE4); s32 sessionMode; GAP(1FE8, 218C); u8 isGuest; };             // sessionMode 0: no network. isGuest: ?
AT_OFFSET(BattleGame, seconds, 0x64C); AT_OFFSET(BattleGame, sessionMode, 0x1FE4); AT_OFFSET(BattleGame, isGuest, 0x218C);
struct SceneInitScreen : WatchingScreen { Ref<Widget> page, message; Colour messageColour; };
AT_OFFSET(SceneInitScreen, messageColour, 0x24);
const BattleGame* game() { return owners::game<hot::Ref<BattleGame>>().get(); }
Screen* pleaseWait() { return owners::pleaseWait<hot::Ref<Screen>>().get(); }
bool waitsForOthers() { return game()->sessionMode != 0 && !game()->isGuest; }

void sceneInitDestruct(SceneInitScreen* s) {
    s->table = ::game::exe::vtable::HudSceneInitScreen;
    s->observer.table = ::game::exe::vtable::HudSceneInitObserver;
    removePage(s->page.get());
    call(exe::fn::observer::end, &s->observer);
    destroyScreen(s);
}
const String* shownHint() {                                               // null: none. The game read behind the list when no hint had been shown yet
    const LoadingTexts& texts = loadingTexts();
    return static_cast<u32>(loadingHint()) < static_cast<u32>(texts.hints.size()) ? &texts.hints[loadingHint()] : nullptr;
}
void sceneInitEnter(SceneInitScreen* s) {
    constexpr float kPictureWidth = 960.0f;                               // pixels
    constexpr double kFrameEdges = 0.26666666666666666;                   // of the frame round the title, both sides together
    constexpr float kSmallestFrame = 0.533333361f;
    setText(s->message.get(), waitsForOthers() ? "ingame.init_waitothers" : "FE_pc.init_start");
    show(s->page, true);
    {
        const OwnedString none;
        const String* hint = shownHint();
        setTextFrom(Child(s->page, "hint_Text").widget, hint ? hint : &none);
    }
    Widget* background = Child(s->page, "bg_Group").widget;
    Widget* title = Child(background, "title_Text").widget;
    setTextFrom(title, &loadingTexts().title);
    setFrame(Child(background, "frameFlag_Icon").widget, loadingTexts().hasSecondFlag != 0);
    Widget* frame = Child(background, "loadingLogo_FrameBox").widget;
    const float titleWidth = static_cast<const TextWidget*>(title)->textWidth / kPictureWidth;
    const Vec2 size{titleWidth > kFrameEdges ? static_cast<float>(titleWidth + kFrameEdges) : kSmallestFrame, frame->size.y};
    callVirtual(frame, 22, {&size});
    if (waitsForOthers()) showNow(pleaseWait());
}
void sceneInitExit(SceneInitScreen*) { pleaseWait()->isWanted = 0; }
void sceneInitUpdate(SceneInitScreen* s, float) {                         // the message pulses
    constexpr float kSpeed = 2.0f, kChange = 0.75f, kDarkest = 0.25f;     // radians in a second; shares of alpha
    constexpr s32 kSceneInitStep = 11;                                    // ? of the automatic test
    const WorkingPrecision kept;
    const float wave = std::fabs(static_cast<float>(std::sin(static_cast<double>(game()->seconds * kSpeed))));
    setColour(s->message.get(), {s->messageColour.r, s->messageColour.g, s->messageColour.b, static_cast<float>(kept(static_cast<double>(wave) * kChange) + kDarkest)});
    call(::game::exe::fn::autoTest::step, call<void*>(exe::fn::mission::hintsOwner, 0), {kSceneInitStep});
}

// ---- warnings: air, shallow water, the edge of the map, too slow to fly
enum Warning : s32 { kStall, kOxygen, kShallowWater, kExitZone, kWarningKinds };
struct WarningScreen : Screen {
    float timeLeft[kWarningKinds], shownFor[kWarningKinds];               // seconds
    u8 isRaised[kWarningKinds], showsWait, gap2D[3];
    Ref<void> soundClasses[kWarningKinds];
    Counted<CountedObject> sounds[kWarningKinds];
    Ref<Widget> text, icons[2], unknown5C, second, third, first;          // the groups: first = the warnings themselves, second and third = messages of a mission
    float unknown6C;                                                      // ? 1
    Ref<Widget> page;
    Ref<void> lastUnit;
    float frameSeconds;
};
AT_OFFSET(WarningScreen, sounds, 0x40); AT_OFFSET(WarningScreen, first, 0x68); AT_OFFSET(WarningScreen, page, 0x70); AT_OFFSET(WarningScreen, frameSeconds, 0x78);

void setWarningAlpha(WarningScreen* s, float alpha) {
    setAlpha(s->text.get(), alpha);
    for (const Ref<Widget>& icon : s->icons) setAlpha(icon.get(), alpha);
}
void warningRegister(WarningScreen* s) {
    registerScreen(s);
    setRef(s->page, PageFile("GUI_Warning").widget);
    bindLayout(s);
    s->showsWait = 0;
}
void warningBindLayout(WarningScreen* s) {
    setRef(s->first, Child(s->page, "first_Group").widget);
    setRef(s->text, Child(s->first, "warning_text").widget);
    setRef(s->icons[0], Child(s->first, "warning_1_Icon").widget);
    setRef(s->icons[1], Child(s->first, "warning_2_Icon").widget);
    s->unknown6C = 1;
    setRef(s->second, Child(s->page, "second_Group").widget);
    setRef(s->third, Child(s->page, "third_Group").widget);
    setColour(Child(s->third, "warning_2_text").widget, {1, 1, 1, 1});
}
void warningReset(WarningScreen* s) {
    if (s->showsWait) return;
    show(s->first, false);
    setWarningAlpha(s, 1);
}
void warningExit(WarningScreen* s) {
    show(s->first, false);
    for (Counted<CountedObject>& sound : s->sounds) {
        if (!sound) continue;
        callVirtual(sound.get(), 2, {0});                                 // stops it
        sound.set(nullptr);
    }
}
// text and signs go up and down together, once in a second, and are never quite dark
template <Warning KIND> void warningShow(WarningScreen* s, const char* text) {
    constexpr float kChange = 0.7f, kDarkest = 0.3f;                      // shares of alpha
    float& seconds = s->shownFor[KIND];
    seconds = s->frameSeconds + seconds;
    show(s->first, true);
    setText(s->text.get(), text);
    const WorkingPrecision kept;
    const float wave = static_cast<float>(std::sin(static_cast<double>(seconds * kFullCircle)));
    setWarningAlpha(s, static_cast<float>(kept(kept(kept(static_cast<double>(wave) + 1.0) * 0.5) * kChange) + kDarkest));
}
void playSound(WarningScreen* s, Warning kind) { call(exe::fn::hud::BSP_HudWarningScreen_PlayWarningSound, s, {kind}); }
void warningShowOxygen(WarningScreen* s) { warningShow<kOxygen>(s, "ingame.warning_o2"); playSound(s, kOxygen); }
void warningShowShallowWater(WarningScreen* s) { warningShow<kShallowWater>(s, "ingame.warning_shallowwater"); playSound(s, kShallowWater); }
void warningShowExitZone(WarningScreen* s) { warningShow<kExitZone>(s, "ingame.warning_exitezone"); playSound(s, kExitZone); }
void warningShowStall(WarningScreen* s) {
    warningShow<kStall>(s, "ingame.warning_stall");
    {
        const OwnedString hint("Advanced_Hint_Stall");
        call(::game::exe::fn::awardTracker::triggerHint, call<void*>(exe::fn::hud::awards, 0), {&hint, 0});
    }
    playSound(s, kStall);
}
void warningSetThirdText(WarningScreen* s, String text) {                 // the text is ours: it ends here
    setTextFrom(Child(s->third, "warning_2_text").widget, &text);
    text.destroy();
}
void warningShowSecond(WarningScreen* s, const String* text, const Colour* colour, s32 picture) {                         // a message of the mission with the same picture on both sides
    callVirtual(Child(s->second, "second_Text").widget, 20, {colour});
    setTextFrom(Child(s->second, "second_Text").widget, text);
    setFrame(Child(s->second, "second_1_Icon").widget, picture);
    setFrame(Child(s->second, "second_2_Icon").widget, picture);
    show(s->second, true);
}

// ---- binoculars
struct BinocularsScreen : WatchingScreen {
    Ref<Widget> page, overlay;
    u8 turnsToTarget, gap25[3];
    float wantedZoom;
    u8 inputSteps[3], gap2F;
    s32 isRaised;
    u8 wasJustRaised, wasJustLowered, gap36[2];
    float zoom;                                                           // factor of the angle of view, 1 = none
    float unknown3C;                                                      // ? 4
    Ref<void> camera;
};
AT_OFFSET(BinocularsScreen, wantedZoom, 0x28); AT_OFFSET(BinocularsScreen, isRaised, 0x30); AT_OFFSET(BinocularsScreen, camera, 0x40);
void binocularsDestruct(BinocularsScreen* s) {
    s->table = ::game::exe::vtable::HudBinocularsScreen;
    s->observer.table = ::game::exe::vtable::HudBinocularsScreen2;
    removePage(s->page.get());
    call(exe::fn::observer::end, &s->observer);
    destroyScreen(s);
}
void binocularsRegister(BinocularsScreen* s) {
    registerScreen(s);
    for (u8& step : s->inputSteps) step = 0;
    s->wantedZoom = s->zoom = 1;
    setRef(s->page, PageFile("GUI_binoculars").widget);
    s->unknown3C = 4;
    s->isRaised = 0;
    s->camera.address = 0;
    s->wasJustRaised = s->wasJustLowered = s->turnsToTarget = 0;
}
void binocularsEnter(BinocularsScreen* s) {
    setRef(s->overlay, Child(s->page, "Tavcso_Model").widget);
    call(exe::fn::hud::BSP_HudBinoculars_ApplyFov, s);
}
struct BinocularsOverlayScreen : WatchingScreen { u32 unknown1C; u8 unknown20, gap21[3]; u32 unknown24, unknown28, unknown2C; };        // ?
AT_OFFSET(BinocularsOverlayScreen, unknown24, 0x24);
void overlayRegister(BinocularsOverlayScreen* s) {
    registerScreen(s);
    show(PageFile("GUI_binoculars").widget, false);                           // loaded here, so it is there when the binoculars are taken
    s->unknown24 = s->unknown28 = s->unknown2C = 0;
    s->unknown20 = 0;
}
void overlayPages(BinocularsOverlayScreen*, WidgetList*) {}

// ---- spectator
struct SpectatorScreen : Screen { Ref<Widget> page; };
void spectatorRegister(SpectatorScreen* s) {
    registerScreen(s);
    setRef(s->page, PageFile("GUI_spectator").widget);
    s->isWanted = 1;
}

x32::Rep rows[] = {
    // submarine
    MENU_ROW(::game::exe::fn::ships::BSP_HudSubmarineScreen_Construct, submarineConstruct),
    MENU_ROW(::game::exe::fn::ships::HudSubmarineScreen_Destruct, submarineDestruct),
    MENU_ROW(::game::exe::fn::ships::HudSubmarineScreen_GetScreenId, screenNumber<72>),
    MENU_ROW(::game::exe::fn::ships::HudSubmarineScreen_Register, submarineRegister),
    MENU_ROW(::game::exe::fn::ships::BSP_HudSubmarineScreen_LoadLayout, submarineBindLayout),
    MENU_ROW(::game::exe::fn::menu::HudSubmarineScreen_Enter, nothing),
    MENU_ROW(::game::exe::fn::ships::BSP_HudSubmarineScreen_PulseAlpha, submarinePulseWarning),
    MENU_ROW(::game::exe::fn::ships::HudSubmarineScreen_CollectChildren, collectPage<SubmarineScreen>),
    // a plane that starts
    MENU_ROW(::game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Construct, planeSpawnConstruct),
    MENU_ROW(::game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Destroy, planeSpawnDestruct),
    MENU_ROW(::game::exe::fn::planes::HudPlaneSpawnScreen_GetScreenId, screenNumber<65>),
    MENU_ROW(::game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Register, planeSpawnRegister),
    MENU_ROW(::game::exe::fn::planes::HudPlaneSpawnScreen_Enter, planeSpawnEnter),
    MENU_ROW(::game::exe::fn::planes::HudPlaneSpawnScreen_Exit, planeSpawnExit),
    MENU_ROW(::game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Update, planeSpawnUpdate),
    MENU_ROW(::game::exe::fn::planes::HudPlaneSpawnScreen_OnObjectReleased, planeSpawnForget),
    MENU_ROW(::game::exe::fn::planes::HudPlaneSpawnScreen_GetHomeEntity, planeSpawnHome),
    MENU_ROW(::game::exe::fn::planes::HudPlaneSpawnScreen_CollectChildren, collectPage<PlaneSpawnScreen>),
    // before the battle
    MENU_ROW(::game::exe::fn::hud::BSP_HudSceneInitScreen_Destruct, sceneInitDestruct),
    MENU_ROW(::game::exe::fn::menu::HudSceneInitScreen_OccludesLowerLevels, opensItself),
    MENU_ROW(::game::exe::fn::menu::HudSceneInitScreen_IsSelfManaged, opensItself),
    MENU_ROW(::game::exe::fn::menu::HudSceneInitScreen_Enter, sceneInitEnter),
    MENU_ROW(::game::exe::fn::menu::HudSceneInitScreen_Exit, sceneInitExit),
    MENU_ROW(::game::exe::fn::menu::HudSceneInitScreen_Update, sceneInitUpdate),
    MENU_ROW(::game::exe::fn::menu::HudSceneInitScreen_CollectChildren, collectPage<SceneInitScreen>),
    // warnings
    MENU_ROW(::game::exe::fn::menu::HudWarningScreen_Register, warningRegister),
    MENU_ROW(::game::exe::fn::menu::HudWarningScreen_Layout, warningBindLayout),
    MENU_ROW(::game::exe::fn::menu::HudWarningScreen_ResetWidgets, warningReset),
    MENU_ROW(::game::exe::fn::menu::HudWarningScreen_Exit, warningExit),
    MENU_ROW(::game::exe::fn::hud::BSP_HudWarningScreen_ShowOxygen, warningShowOxygen),
    MENU_ROW(::game::exe::fn::ocean::BSP_HudWarningScreen_ShowShallowWater, warningShowShallowWater),
    MENU_ROW(::game::exe::fn::hud::BSP_HudWarningScreen_ShowExitZone, warningShowExitZone),
    MENU_ROW(::game::exe::fn::planes::BSP_HudWarningScreen_ShowStall, warningShowStall),
    MENU_ROW(::game::exe::fn::hud::BSP_HudWarningScreen_SetWarning2Text, warningSetThirdText),
    MENU_ROW(::game::exe::fn::hud::BSP_HudWarningScreen_ShowSecondText, warningShowSecond),
    // binoculars, spectator, common overlay
    MENU_ROW(::game::exe::fn::hud::BSP_HudBinocularsScreen_Destruct, binocularsDestruct),
    MENU_ROW(::game::exe::fn::menu::HudBinocularsScreen_Register, binocularsRegister),
    MENU_ROW(::game::exe::fn::menu::HudBinocularsScreen_Enter, binocularsEnter),
    MENU_ROW(::game::exe::fn::shared::HudBinocularsScreen_CollectChildren, collectPage<BinocularsScreen>),
    MENU_ROW(::game::exe::fn::menu::HudBinocularsOverlayScreen_Register, overlayRegister),
    MENU_ROW(::game::exe::fn::menu::HudBinocularsOverlayScreen_CollectChildrenNoOp, overlayPages),
    MENU_ROW(::game::exe::fn::menu::HudSpectatorScreen_IsSelfManaged, opensItself),
    MENU_ROW(::game::exe::fn::hud::BSP_HudSpectatorScreen_Register, spectatorRegister),
    MENU_ROW(::game::exe::fn::menu::HudSpectatorScreen_Exit, nothing),
    MENU_ROW(::game::exe::fn::menu::HudSpectatorScreen_Update, nothingEachFrame),
    MENU_ROW(::game::exe::fn::menu::HudSpectatorScreen_CollectChildren, collectPage<SpectatorScreen>),
    MENU_ROW(::game::exe::fn::menu::HudCommonOverlayScreen_GetScreenId, screenNumber<39>),
    MENU_ROW(::game::exe::fn::menu::HudCommonOverlayScreen_Register, registerScreen),
    MENU_ROW(::game::exe::fn::menu::HudCommonOverlayScreen_Enter, nothing),
    MENU_ROW(::game::exe::fn::menu::HudCommonOverlayScreen_Exit, nothing),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_00650140 = game::entryOf<x32::CC_THISCALL, &::menu::submarineConstruct>(); extern "C" void k3_00650140(x32::Cpu& c) { k3a_00650140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006501A0 = game::entryOf<x32::CC_THISCALL, &::menu::submarinePulseWarning>(); extern "C" void k3_006501A0(x32::Cpu& c) { k3a_006501A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0060CAE0 = game::entryOf<x32::CC_THISCALL, &::menu::planeSpawnConstruct>(); extern "C" void k3_0060CAE0(x32::Cpu& c) { k3a_0060CAE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00682BD0 = game::entryOf<x32::CC_THISCALL, &::menu::warningSetThirdText>(); extern "C" void k3_00682BD0(x32::Cpu& c) { k3a_00682BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00682990 = game::entryOf<x32::CC_THISCALL, &::menu::warningShowSecond>(); extern "C" void k3_00682990(x32::Cpu& c) { k3a_00682990(c); }   // K3 direct target
