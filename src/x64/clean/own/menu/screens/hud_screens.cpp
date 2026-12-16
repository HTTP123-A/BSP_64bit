// hud_screens.cpp - the short functions of the screens shown during a battle: what is shown on entering, hidden on leaving, small states.
#include "../menu.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_hud_screens";
namespace fn {
constexpr u32 kBinocularsUpdate = game::exe::fn::binoculars::update, kBinocularsReset = game::exe::fn::binoculars::reset, kPlaneInstruments = game::exe::fn::plane::instruments;
constexpr u32 kGroupCentre = game::exe::fn::weaponGroups::centre, kGroupUpdate = game::exe::fn::weaponGroups::update, kGroupBind = game::exe::fn::weaponGroups::bind, kGroupRelease = game::exe::fn::weaponGroups::release, kGroupSuspend = game::exe::fn::weaponGroups::suspend;
constexpr u32 kAwards = game::exe::fn::hud::awards, kClearHints = game::exe::fn::hints::clear, kStopBeforeLeaving = game::exe::fn::hud::stopBeforeLeaving, kCollapseOverlays = game::exe::fn::hud::collapseOverlays;
constexpr u32 kVoiceState = game::exe::fn::voice::state, kVoiceStop = game::exe::fn::voice::stop, kOrderGiven = game::exe::fn::unit::orderGiven, kUnitOfPlayer = game::exe::fn::hud::playerUnit;
}  // namespace fn
// screens of the HUD by their place in InGameInterface
constexpr u32 kBinoculars = 0x4C, kGroupView = 0x50, kOrders = 0x58, kPlane = 0x68, kSupport = 0xBC, kPowerups = 0xC0, kUnitPick = 0xCC;
constexpr s32 kRoleGunner = 0x1FE;                                        // ?

Widget* at(void* s, u32 offset) { return field<Ref<Widget>>(s, offset).get(); }
template <bool ON, u32... OFFSETS> void showAll(void* s) { (show(at(s, OFFSETS), ON), ...); }
template <u32... OFFSETS> void showAllAs(void* s, bool on) { (show(at(s, OFFSETS), on), ...); }
template <u32 OFFSET> bool isSet(const void* s) { return field<u8>(s, OFFSET) != 0; }
template <u32 A, u32 B> s32 eitherSet(const void* s) { return isSet<A>(s) || isSet<B>(s); }
void giveUpRole(void* unit) { if (unit) call(calls::kSendRole, unit, {kRoleGunner, 0}); }

// ---- limbo: the player waits for a new unit
void limboExit(Screen* s) { field<u32>(s, 0x14) = 0; }
void limboUpdate(Screen* s, float seconds) {
    call(game::exe::fn::limbo::askReturnKey, s);                                                    // asks for the key that brings him back
    float& left = field<float>(s, 0x18);
    if (!(left > 0)) return;
    left -= seconds;
    if (left > 0) return;
    left = 0;
    show(at(s, 0x10), true);
}
void limboShowMessage(Screen* s) {
    if (!s->isShown) return;
    auto* config = call<u8*>(game::exe::fn::score::settings, 0);
    const char* text = field<Ref<char>>(config, 0xCC).get();
    if (!text) text = &global<char>(game::exe::var::strings::limboMessage);
    setTextAt(at(s, 0xC), text);
}

// ---- views: binoculars, gun sights, free camera
void updateBinoculars(float seconds) { call(fn::kBinocularsUpdate, hudScreen(kBinoculars), {seconds}); }
void centreGroupView() { call(fn::kGroupCentre, hudScreen(kGroupView), {0.5f, 0.5f, field<float>(hudScreen(kBinoculars), 0x38)}); }
void pilotUpdate(Screen*, float seconds) {
    updateBinoculars(seconds);
    if (hudScreen(kPlane)->isShown) call(fn::kPlaneInstruments, hudScreen(kPlane), {seconds, 0, 0});
    centreGroupView();
}
struct GunView : WatchingScreen { Ref<void> unit; Ref<void> group; };     // screen 2F: one weapon group of a unit
void gunViewEnter(GunView* s) {
    call(fn::kGroupBind, hudScreen(kGroupView), {s->unit, s->group});
    if (s->unit) observeOnce(&s->observer, s->unit.get());
}
void gunViewUpdate(GunView* s, float seconds) {
    updateBinoculars(seconds);
    if (s->group) centreGroupView();
    call(fn::kGroupUpdate, hudScreen(kGroupView));
}
void gunViewExit(GunView* s) {
    call(fn::kGroupRelease, hudScreen(kGroupView));
    giveUpRole(s->unit.get());
}
struct OverlayView : WatchingScreen { float zoom; u32 unknown20; Ref<void> unit; u32 unknown28; Ref<void> group; };                  // screen 4A
void overlayEnter(OverlayView* s) {
    call(fn::kGroupBind, hudScreen(kGroupView), {s->unit, s->group});
    if (!s->unit) return;
    observeOnce(&s->observer, s->unit.get());
    s->zoom = field<float>(s->unit.get(), 0x980);
}
void overlayExit(OverlayView* s) {
    call(fn::kGroupRelease, hudScreen(kGroupView));
    giveUpRole(s->unit.get());
    call(fn::kBinocularsReset, hudScreen(kBinoculars));
}
void overlayUpdate(OverlayView* s, float seconds) {
    updateBinoculars(seconds);
    if (s->group) centreGroupView();
}
void unitViewEnter(GunView* s) {                                          // screen 23
    callVia<u32>(k3_004DC940, game::exe::fn::session::setUnitView, theGame(), {1.0f, 1});
    if (s->unit) observeOnce(&s->observer, s->unit.get());
}
void unitViewExit(GunView* s) { giveUpRole(s->unit.get()); }
struct Periscope : WatchingScreen { GAP(1C, 24); Ref<void> unit; u32 unknown28; Ref<void> group; GAP(30, 54); float yaw, pitch; };
void periscopeAttach(Periscope* s) {
    call(fn::kGroupBind, hudScreen(kGroupView), {s->unit, s->group});
    if (!s->unit) return;
    observeOnce(&s->observer, s->unit.get());
    s->yaw = field<float>(s->unit.get(), 0x980);
    s->pitch = field<float>(s->unit.get(), 0x984);
}
void periscopeExit(Periscope* s) {
    callVia<u32>(k3_006506E0, game::exe::fn::periscope::releaseUnit, s);                                                    // lets the unit go
    callRegistersVia<u32>(k3_00452B80, game::exe::fn::sky::sunFlares, game::exe::var::sky::sunFlareState, 0, {0});                            // the flares of the sun
}
struct Binoculars { Screen screen; Observer observer; GAP(1C, 40); Ref<void> unit; float yaw, pitch; u8 hasAngles; };
void binocularsBind(Binoculars* s, u8* unit) {
    if (s->unit) stopObserving(&s->observer, s->unit.get());
    setRef(s->unit, static_cast<void*>(unit));
    if (unit) observe(&s->observer, unit);
    if (!s->hasAngles) return;
    if (unit) { field<float>(unit, 0x384) = s->yaw; field<float>(unit, 0x388) = s->pitch; }
    s->hasAngles = 0;
}
void groupViewExit(Screen* s) {
    call(game::exe::fn::weaponGroups::leaveView, s);
    show(at(s, 0x58), false);
    field<u8>(s, 0xD4) = 0;
}
void forwardToUnit(Screen*, float x, float y, float z) {                  // the free camera steers the unit ?
    Widget* unit = controlledUnit();
    if (!unit) return;
    if (callVirtual<bool>(unit, 23, {6})) y = 0;
    alignas(16) float direction[3] = {x, y, z};
    callVirtual(controlledUnit(), 70, {direction});
}
void pulseParts(u8* s) {                                                  // guns of kind 25h of the plane
    for (u8* part = field<Ref<u8>>(field<Ref<u8>>(s, 0x1C).get(), 0x48).get(); part; part = field<Ref<u8>>(part, 0x44).get()) {
        if (!callVirtual<bool>(part, 23, {0x25})) continue;
        callVirtual(part, 135, {0x2A});
        callVirtual(part, 135, {0x2B});
    }
}
void followExit(Screen* s) { field<u32>(s, 8) = 0; }

// ---- orders
void orderExit(Screen* s) { field<u8>(s, 0x81) = field<u8>(s, 0x82) = 0; }
void orderClose(Screen* s) {
    field<u8>(s, 0x82) = field<u8>(s, 0x81) = 0;
    show(at(s, 8), false);
    call(fn::kGroupSuspend, hudScreen(kGroupView));
    field<u8>(hudScreen(kPlane), 0x190) = 1;
    call(fn::kCollapseOverlays, hud(), {0, 0});
    call(fn::kStopBeforeLeaving, hud());
}
void openSubmenu(Screen*) {
    callRegistersVia<u32>(k3_004F8670, game::exe::fn::screens::showOnLevel3, 0, 0, {0x3B, 0x2A, 0x49, 0});                 // list of screens shown on level 3, ends with 0
    callVia<u32>(k3_004D8B70, game::exe::fn::screens::openList, 0, {theGame(), 0x18, 0xF, 0x19, 0});
    field<u8>(hudScreen(kOrders), 4) = 0;
}
void returnToBase(Screen*) {
    struct { u32 kind[2]; Vec3 place; float unknown14; } order{{}, global<Vec3>(game::exe::var::nowhere), 0};
    call(fn::kOrderGiven, controlledUnit(), {game::exe::var::returnToBaseOrder, &order, 1});
    field<u8>(hudScreen(kPlane), 0x190) = 1;
}

// ---- panels
void countersShow(Screen* s, bool on) { show(at(s, 8), on); }
void countersEnter(Screen* s) { countersShow(s, true); }
void countersExit(Screen* s) { countersShow(s, false); }
void counterSetValue(u8* counter, float seconds) {                        // and how it is written: 0 hours, 1 minutes, 2 seconds
    u8* text = field<Ref<u8>>(counter, 0x10).get();
    field<float>(text, 0x98) = seconds;
    field<s32>(text, 0xA0) = seconds >= 3600 ? 0 : seconds >= 60 ? 1 : 2;
}
void minimapEnter(Screen* s) { bindLayout(s); showAll<true, 0x48, 0xF0, 0x1C>(s); }
void narrativeShowDefault(Screen* s) { showAll<false, 0x28, 0xAC>(s); show(at(s, 0x24), true); }
void narrativeBlackOut(Screen* s) {
    show(at(s, 0xBC), true);
    setColour(at(s, 0xBC), {0, 0, 0, 1});
}
void panelSetPending(u8* panel, float a, float b) { field<u8>(panel, 0x168) = 1; field<float>(panel, 0x170) = a; field<float>(panel, 0x174) = b; }
void panelStopVoice(u8* panel) {
    field<float>(panel, 0x88) = field<float>(panel, 0x8C) = 0;
    const s32 slot = field<s32>(panel, 0x70);
    if (slot < 0) return;
    u8* voice = panel + 8 + 0x18 * slot;
    if (call(fn::kVoiceState, voice)) call(fn::kVoiceStop, voice);
}
void hintsEnter(Screen* s) {
    show(at(s, 0x1C), true);
    show(at(s, 0x20), false);
    call(calls::kSetHintPause, theGame(), {0});
    show(at(s, 0x24), false);
    call(fn::kClearHints, call<void*>(exe::fn::hud::awards, 0));
}
void warningShowWait(Screen* s) { field<u8>(s, 0x2C) = 1; show(at(s, 0x68), true); setText(at(s, 0x50), "ingame.wait"); }
void warningHideWait(Screen* s) { field<u8>(s, 0x2C) = 0; show(at(s, 0x68), false); setTextAt(at(s, 0x50), &global<char>(calls::kEmptyText)); }
void markersEnter(Screen* s) { field<float>(s, 0x88) = 0.023f; field<float>(s, 0x44) = field<float>(s, 0x48) = 0.5f; }
void frameStatsEnter(Screen* s) { field<float>(s, 0x7C) = 3.40282347e+38f; field<float>(s, 0x80) = -3.40282347e+38f; }

// ---- support and power-ups
template <s32 MODE> s32 supportIsMode(const Screen* s) { return field<s32>(s, 0x5C) == MODE; }
void supportDeleteClones(Screen* s) {
    for (u32 i = 0; i < 4; ++i) for (const u32 row : {0x7Cu, 0xACu}) if (Widget* w = at(s, row + 4 * i)) deleteWidget(w);
}
void powerupRefreshIfShown(void*) {
    if (!hud()) return;
    Screen* s = hudScreen(kPowerups);
    if (s->isShown) call(game::exe::fn::powerups::refresh, s);
}
void powerupUse(void* manager, u8* item) {                                // by the local player
    const s32 side = ofGame<s32>(0x18EC);
    const u32 target = callVia<u32>(k3_008E45D0, game::exe::fn::powerups::targetOf, manager, {field<u32>(item, 4)});
    call(game::exe::fn::powerups::use, manager, {item, side, target});
}

// ---- black bars of a film
struct FilmBars : Screen { u8 isOn, isMoving, gap0A[2]; float height; GAP(10, 1C); float full; };
void hideInfo() { call(game::exe::fn::support::hide, hudScreen(kSupport)); call(game::exe::fn::powerups::hide, hudScreen(kPowerups)); }
void barsShow(FilmBars* s) {
    hideInfo();
    s->isMoving = 0;
    s->isOn = 1;
    if (s->height < 0) s->height = 0;
}
void barsHide(FilmBars* s) {
    s->isOn = 0;
    s->isMoving = 1;
    if (s->height > s->full) s->height = s->full;
}
void barsShowAtOnce(FilmBars* s) {
    hideInfo();
    s->height = s->full;
    s->isMoving = 0;
    s->isOn = 1;
}
u32 movieCamera(u8* s) {
    if (!field<u8>(s, 0x20)) callVia<u32>(k3_005CD1A0, game::exe::fn::movieCamera::follow, s, {controlledUnit()});
    call(game::exe::fn::movieCamera::make, s);                                                    // makes the camera
    return field<u32>(s, 0x1C);
}
void movieCameraDebugEnter(Screen*) {
    setInputContext(3, 0);
    if (!ofGame<u32>(0x19FC)) return;
    call(game::exe::fn::camera::setValue1C4, ofGame<Ref<void>>(0x19FC).get(), {global<float>(game::exe::var::settings::debugCameraValue)});
    call(game::exe::fn::camera::setValue1D4, ofGame<Ref<void>>(0x19FC).get(), {2.0f});
}

// ---- InGameInterface itself
s32 isTransition(s32 screen) { return screen == 0x29 || screen == 0x2B || screen == 0x2C || screen == 0x2D; }
s32 transitionPending(const u8* manager) { return isTransition(field<s32>(manager, 0x20)); }
s32 screen8CIsShown(const u8* manager) { const u8* s = field<Ref<u8>>(manager, 0x8C).get(); return s && s[4]; }
s32 baseScreenIsActive(const u8* manager) { const s32 screen = field<s32>(manager, 0x20); return screen == 0x31 || screen == 0x32; }
void requestScene(u8* manager, u8* unit) {                                // go to the view of this unit, if it is one that can be commanded
    if (unit == field<Ref<u8>>(manager, 0x38).get() || !unit) return;
    if (!unit[0x5C] || unit[0x5D] || unit[0x60] || unit[0x5E] || transitionPending(manager)) return;
    openScreen(manager, 0x20, unit);
}
void requestSceneAfterPick(u8* manager) {
    if (!field<Ref<u8>>(manager, 0x54).get()[4]) return;
    callRegistersVia<u32>(k3_004F85D0, game::exe::fn::screens::clearLevel3, 0, 0, {0});
    callVia<u32>(k3_004D8AE0, game::exe::fn::screens::closeList, 0, {theGame(), 0});
    requestScene(manager, call<u8*>(fn::kUnitOfPlayer, 0));
}
void storeArgument(u8* manager, u32 value) { field<u32>(manager, 0x1C) = value; }
struct HudRoot { GAP(0, 1C); u32 keepsInterface; GAP(20, CC); u32 interface; Observer observer; Ref<void> watched; };
AT_OFFSET(HudRoot, observer, 0xD0);
void rootSetInterface(HudRoot* s, u32 interface, void* watched) {
    if (s->keepsInterface) return;
    s->interface = interface;
    if (s->watched.get() == watched) return;
    if (s->watched) stopObserving(&s->observer, s->watched.get());
    setRef(s->watched, watched);
    if (watched) observe(&s->observer, watched);
}
void rootPushInterface(void*) {                                           // the view of the controlled unit
    call(game::exe::fn::hud::pushScreen54, hudScreen(0x54));
    callVia<u32>(k3_005251C0, game::exe::fn::unitPick::push, hudScreen(kUnitPick));
    const u32 argument = callVirtual(controlledUnit(), 80);
    openScreen(hud(), 0x20, argument);
}
void rootEnsureSelectable(u8* s) {                                        // in a network game the unit may belong to somebody else by now
    if (!theGame()) return;
    const u8* player = ofGame<Ref<u8>>(0x18CC + 4 * ofGame<u32>(0x18EC)).get();
    if (!player || player[0x19] || !controlledUnit() || !isNetworkGame()) return;
    if (!callRegisters<bool>(game::exe::fn::entity::isSelectable, controlledUnit(), ofGame<u32>(0x18EC), {1})) callVia<u32>(k3_006485A0, game::exe::fn::hud::makeSelectable, s);   // fastcall: ecx unit, edx player index (exe 64893C); K3 on 6485A0 only
}
Widget* controlled(void*) { return controlledUnit(); }

// ---- picking units
void unitPickEnter(u8* s) {
    const s32 mode = field<s32>(s, 0x30);
    if (mode >= 4 && mode <= 6) { setInputContext(4, 1); setInputContext(0xE, 1); }
    field<s32>(s, 0x30) = 0;
    field<float>(s, 0xEC) = 0.25f;
}
u32 pickValue(const u8* rows, s32 row) {                                  // the second value of a row, or its replacement
    const u8* r = rows + 0x34 * row;
    return field<u32>(r, r[0x14] ? 0xC : 8);
}
Colour* attackMoveColour(void*, void* unit, u32 target) {
    const bool attacks = ofGame<u8>(0x19C4) && callVirtual<bool>(unit, 23, {6}) && callVirtual<bool>(unit, 91, {Text("attackmove"), target});
    return &global<Colour>(attacks ? game::exe::var::attackMoveOrder : game::exe::var::orders);
}

// ---- pause, scores
void pauseResume(Screen* s) {
    field<u8>(object<void>(calls::kHelpBar), 4) = 0;
    setInputContext(0x1B, 0);
    setCinematic(false, false, true);
    call(calls::kSetPause, theGame(), {0});
    soundRequests()[0x1A] = 1;
    s->isWanted = 0;
    callRegisters(game::exe::fn::screens::restoreLevel, 3, game::exe::var::screens::savedList);                                 // the screens that were there before
    call(calls::kSetMenuInput, theGame(), {3, game::exe::var::screens::savedInput});
}
void pauseOpen(Screen* s) {
    setInputContext(0x1B, 5);
    soundRequests()[0x1A] = 1;
    showNow(s);
    callVia<u32>(k3_004F81D0, game::exe::fn::screenList::assign, game::exe::var::screens::savedList, {game::exe::var::screens::level3List});
    callVia<u32>(k3_004D3740, game::exe::fn::byteList::assign, game::exe::var::screens::savedInput, {&ofGame<u8>(0x590)});
}
void pauseExit(Screen*) { call(game::exe::fn::pause::leave, 0); }
void networkPauseStoreRow(Screen*, u32, Widget* list) { global<s32>(game::exe::var::pause::networkRow) = selectedRow(list); }
void networkPauseExit(Screen* s) {
    field<u8>(s, 0x1C) = 1;
    if (field<u8>(hudScreen(0xD8), 0x10)) callVia<u32>(k3_005FD890, game::exe::fn::hud::closeScreenD8, hudScreen(0xD8), {0, 1});
    pauseExit(s);
}
void tacticalSheetExit(Screen*) {                                         // hides the help bar; the sheet itself is left as it is, as in the game
    Screen* help = object<Screen>(calls::kHelpBar);
    if (help->isShown) exit(help);
    help->isWanted = help->isShown = 0;
    commitVisibility(help);
}
void tacticalSheetUpdate(Screen* s, float) { if (actionRepeats(0x4A) || actionRepeats(0x4B)) call(game::exe::fn::tacticalSheet::turnPage, s); }
void queueSelection(Screen* s, float a, float b) { field<float>(s, 0x40) = a; field<float>(s, 0x44) = b; field<u8>(s, 0x48) = 1; }
s32 scoringSelfManaged(const Screen*) { return !isNetworkGame(); }
template <u32 FUNCTION> void partCalls(u8* part, u32, u32) { call(FUNCTION, part - 8); }                                              // a list tells its screen
void powerupListChanged(u8* part, u32) { call(game::exe::fn::powerups::refresh, part - 8); }

// ---- the picture that covers everything while the game loads
void waitEnter(Screen* s) {
    callRegistersVia<u32>(k3_00A94C50, game::exe::fn::input::setPadShaking, 0, 0);                                        // no shaking game pads
    call(exe::fn::input::update, input(), {0.0f});
    field<float>(s, 0x10) = -1;
    call(game::exe::fn::gui::beginWait, guiManager());
    call(game::exe::fn::gui::setWaitInput, guiManager(), {0});
}
void waitExit(Screen* s) { callRegistersVia<u32>(k3_00A94C50, game::exe::fn::input::setPadShaking, global<u8>(game::exe::var::settings::padShaking) == 0, 0); show(at(s, 0xC), false); }
void waitUpdate(Screen* s, float) {                                       // remembers when the first picture was shown
    if (field<float>(s, 0x10) != -1) return;
    struct { long long ticks, perSecond; } room, *clock = callVirtual<decltype(room)*>(object<void>(game::exe::var::timer), 8, {&room});
    field<float>(s, 0x10) = static_cast<float>(static_cast<double>(clock->ticks) / static_cast<double>(clock->perSecond));
}
void waitHide(Screen* s) {
    call(game::exe::fn::gui::endWait, guiManager());
    if (s->isShown) exit(s);
    s->isWanted = s->isShown = 0;
    commitVisibility(s);
}
void waitShow(Screen* s, bool withPicture) {                              // a second thread draws it
    showNow(s);
    show(at(s, 0xC), withPicture);
    void* manager = guiManager();
    const u32 worker = field<u32>(s, 8);
    call(game::exe::fn::gui::addWorker, manager, {worker, game::exe::fn::hud::waitWorker, worker, 0x19});
}

x32::Rep rows[] = {
    MENU_ROW(0x565D70, limboExit),
    MENU_ROW(0x565E00, limboUpdate),
    MENU_ROW(0x566050, limboShowMessage),
    MENU_ROW(0x5191B0, pilotUpdate),
    MENU_ROW(0x5212A0, gunViewEnter),
    MENU_ROW(0x521240, gunViewUpdate),
    MENU_ROW(0x5212E0, gunViewExit),
    MENU_ROW(0x67C050, overlayEnter),
    MENU_ROW(0x67C0A0, overlayExit),
    MENU_ROW(0x67C0E0, overlayUpdate),
    MENU_ROW(0x517820, unitViewEnter),
    MENU_ROW(0x517860, unitViewExit),
    MENU_ROW(0x650210, periscopeAttach),
    MENU_ROW(0x650810, periscopeExit),
    MENU_ROW(0x51E730, binocularsBind),
    MENU_ROW(0x5470A0, groupViewExit),
    MENU_ROW(0x53D230, forwardToUnit),
    MENU_ROW(0x519020, pulseParts),
    MENU_ROW(0x67BEC0, followExit),
    MENU_ROW(0x5F9480, orderExit),
    MENU_ROW(0x5F9520, orderClose),
    MENU_ROW(0x5F98B0, openSubmenu),
    MENU_ROW(0x5F9AA0, returnToBase),
    MENU_ROW(0x5F9410, eitherSet<0x156, 0x157>),
    MENU_ROW(0x5FC620, eitherSet<0x81, 0x82>),
    MENU_ROW(0x611750, eitherSet<0x1F9, 0x13F>),
    MENU_ROW(0x528C40, countersEnter),
    MENU_ROW(0x528C50, countersExit),
    MENU_ROW(0x528BE0, counterSetValue),
    MENU_ROW(0x5BCA30, showAllAs<0x48, 0xF0, 0x1C>),
    MENU_ROW(0x5BD550, minimapEnter),
    MENU_ROW(0x5B5BD0, narrativeShowDefault),
    MENU_ROW(0x5B6960, narrativeBlackOut),
    MENU_ROW(0x5BCA80, panelSetPending),
    MENU_ROW(0x5B68D0, panelStopVoice),
    MENU_ROW(0x54E380, hintsEnter),
    MENU_ROW(0x681E60, showAll<false, 0x68, 0x60, 0x64>),
    MENU_ROW(0x681E90, warningShowWait),
    MENU_ROW(0x681EC0, warningHideWait),
    MENU_ROW(0x639480, markersEnter),
    MENU_ROW(0x53BA70, frameStatsEnter),
    MENU_ROW(0x6529F0, supportIsMode<1>),
    MENU_ROW(0x652A00, supportIsMode<2>),
    MENU_ROW(0x652A60, supportDeleteClones),
    MENU_ROW(0x652AA0, showAll<true, 0xF8, 0xFC>),
    MENU_ROW(0x652AD0, showAll<false, 0xF8, 0xFC>),
    MENU_ROW(0x652B00, showAll<true, 0x100, 0x104>),
    MENU_ROW(0x652B30, showAll<false, 0x100, 0x104>),
    MENU_ROW(0x652B60, showAll<false, 0x16C>),
    MENU_ROW(0x8E4660, powerupRefreshIfShown),
    MENU_ROW(0x8EB6E0, powerupUse),
    MENU_ROW(0x5CB0F0, barsShow),
    MENU_ROW(0x5CB130, barsHide),
    MENU_ROW(0x5CB160, barsShowAtOnce),
    MENU_ROW(0x5CD240, movieCamera),
    MENU_ROW(0x5CC590, movieCameraDebugEnter),
    MENU_ROW(0x5B66D0, transitionPending),
    MENU_ROW(0x68A120, screen8CIsShown),
    MENU_ROW(0x68A140, baseScreenIsActive),
    MENU_ROW(0x68AA40, requestScene),
    MENU_ROW(0x68AA90, requestSceneAfterPick),
    MENU_ROW(0x644220, storeArgument),
    MENU_ROW(0x644230, controlled),
    MENU_ROW(0x646040, rootSetInterface),
    MENU_ROW(0x647040, rootPushInterface),
    MENU_ROW(0x648930, rootEnsureSelectable),
    MENU_ROW(0x524960, unitPickEnter),
    MENU_ROW(0x521F10, pickValue),
    MENU_ROW(0x522680, attackMoveColour),
    MENU_ROW(0x5FD440, pauseResume),
    MENU_ROW(0x5FF0D0, pauseOpen),
    MENU_ROW(0x5FD880, pauseExit),
    MENU_ROW(0x5D34E0, networkPauseStoreRow),
    MENU_ROW(0x5D3960, networkPauseExit),
    MENU_ROW(0x67AFA0, tacticalSheetExit),
    MENU_ROW(0x67B0B0, tacticalSheetUpdate),
    MENU_ROW(0x67B3D0, queueSelection),
    MENU_ROW(0x60FE20, scoringSelfManaged),
    MENU_ROW(0x60DE00, partCalls<0x60DD10>),
    MENU_ROW(0x61B840, powerupListChanged),
    MENU_ROW(0x60D390, waitEnter),
    MENU_ROW(0x60D2D0, waitExit),
    MENU_ROW(0x60D2F0, waitUpdate),
    MENU_ROW(0x60D3E0, waitHide),
    MENU_ROW(0x60D6E0, waitShow),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
