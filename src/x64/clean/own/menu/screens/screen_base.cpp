// screen_base.cpp - what all screens of the menus and the HUD have in common. A screen has a number; the table kScreens finds it by that number.
// Functions of its table: 0 number, 1 "opens and closes itself", 3 delete, 4 register, 5 load the layout, 6 enter, 7 exit, 8 update, 9 its pages.
#include "../menu.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
void registerScreen(Screen* s) {
    const u32 number = callVirtual(s, 0);
    global<u32>(calls::kScreens + 4 * number) = addressOf(s);
}
void constructScreen(Screen* s, u32 table) {
    s->table = table;
    s->isWanted = s->isShown = 0;
}
void destroyScreen(Screen* s) {                                           // leaves the table of screens
    s->table = calls::kScreenTable;
    for (u32 at = calls::kScreens; at < calls::kScreensEnd; at += 4)
        if (global<u32>(at) == addressOf(s)) global<u32>(at) = 0;
}

namespace {
constexpr char kModule[] = "menu_screens";
template <u32 NUMBER> u32 screenNumber(const Screen*) { return NUMBER; }
Screen* constructBase(Screen* s) { constructScreen(s, calls::kScreenTable); return s; }
void update(Screen* s, float seconds) { updateScreen(s, seconds); }
void markVisibleAndEnter(Screen* s) { showNow(s); }
Screen* deleteBase(Screen* s, u32 how) {
    destroyScreen(s);
    if (how & 1) game::release(s);
    return s;
}
template <u32 TABLE> Screen* deleteAs(Screen* s, u32 how) { s->table = TABLE; return deleteBase(s, how); }

// shows or hides the pages of a screen as isShown says
void commitPages(Screen* s) {
    WidgetList pages{};
    callVirtual(s, 9, {&pages});
    for (const Ref<Widget>& page : pages) if (page) show(page, s->isShown);
    game::release(pages.first.get());
}
// the pages themselves: one or more pointers in the screen
template <u32... OFFSETS> void collectPages(Screen* s, WidgetList* pages) { (addPage(pages, &field<Ref<Widget>>(s, OFFSETS)), ...); }
void collectPromptPages(Screen* s, WidgetList* pages) {                   // the question itself, and its dark background while it is shown
    addPage(pages, &field<Ref<Widget>>(s, 0x14));
    const Ref<Widget>& background = field<Ref<Widget>>(s, 0x18);
    if (isVisible(background.get())) addPage(pages, &background);
}

// ---- constructors and destructors of plain screens
template <u32 TABLE, u32... ZEROES> Screen* construct(Screen* s) {
    constructScreen(s, TABLE);
    ((field<u32>(s, ZEROES) = 0), ...);
    return s;
}
template <u32 TABLE, u32 OBSERVER_TABLE, u32... ZEROES> WatchingScreen* constructWatching(WatchingScreen* s) {
    constructScreen(s, TABLE);
    field<u32>(s, 8) = OBSERVER_TABLE;
    for (u32 at = 0xC; at <= 0x14; at += 4) field<u32>(s, at) = 0;
    field<u8>(s, 0x18) = 0;
    ((field<u32>(s, ZEROES) = 0), ...);
    return s;
}
// screens that listen to a list (table at +8) and to other widgets (table at +C)
template <u32 TABLE, u32 LIST_TABLE, u32 WIDGET_TABLE, u32... ZEROES> Screen* constructListening(Screen* s) {
    constructScreen(s, TABLE);
    field<u32>(s, 8) = LIST_TABLE;
    field<u32>(s, 0xC) = WIDGET_TABLE;
    ((field<u32>(s, ZEROES) = 0), ...);
    return s;
}
constexpr u32 kConstructScroller = 0x683610;
template <u32 TABLE, u32 LIST_TABLE, u32 WIDGET_TABLE, u32 SCROLLER> Screen* constructScrolling(Screen* s) {
    constructListening<TABLE, LIST_TABLE, WIDGET_TABLE>(s);
    call(kConstructScroller, &field<u32>(s, SCROLLER));
    return s;
}
template <u32 TABLE, u32 PAGE> void destroyWithPage(Screen* s) {          // the page is deleted, too
    s->table = TABLE;
    removePage(field<Ref<Widget>>(s, PAGE).get());
    destroyScreen(s);
}
void destroyWatching(WatchingScreen* s) {
    call(calls::kEndObserver, s ? &s->observer : nullptr);
    destroyScreen(s);
}
template <u32 TABLE, u32 OBSERVER_TABLE> void destroyWatchingAs(WatchingScreen* s) {
    s->table = TABLE;
    s->observer.table = OBSERVER_TABLE;
    destroyWatching(s);
}
void destroyPauseOfNetworkGame(Screen* s) {
    s->table = 0xCF1D70;
    field<u32>(s, 8) = 0xCF1D5C;
    field<u32>(s, 0xC) = 0xCF1D3C;
    removePage(field<Ref<Widget>>(s, 0x10).get());
    global<u32>(0xE19550) = 0;
    field<u32>(s, 8) = calls::kListListenerTable;
    destroyScreen(s);
}
void destroyTacticalSheet(Screen* s) {
    s->table = 0xCF6CEC;
    field<u32>(s, 8) = 0xCF6CD8;
    removePage(field<Ref<Widget>>(s, 0xC).get());
    field<u32>(s, 8) = calls::kListListenerTable;
    destroyScreen(s);
}
// a call that arrives through the second table of a screen (its listener or observer part): back to the whole object
template <u32 PART, u32 FUNCTION> u32 deleteThroughPart(u8* part, u32 how) { return call(FUNCTION, part - PART, {how}); }

// ---- registering
void registerOnly(Screen* s) { registerScreen(s); }
void registerAndLoad(Screen* s) { registerScreen(s); bindLayout(s); }
template <u32 OFFSET> void registerAndClear(Screen* s) { registerScreen(s); field<u32>(s, OFFSET) = 0; }
void registerModeSelector(Screen* s) {
    registerScreen(s);
    bindLayout(s);
    field<s32>(s, 0xF4) = -1;
    field<u32>(s, 0x10) = 0;
}
void registerNetworkMainMenu(Screen* s) {
    registerScreen(s);
    bindLayout(s);
    field<float>(s, 0xF0) = 0;
    field<u32>(s, 0xE0) = field<u32>(s, 0xE4) = 0;
    field<float>(s, 0xEC) = placeOf(field<Ref<Widget>>(s, 0xDC).get()).y;
    field<s32>(s, 0xF4) = -1;
    call(0x5EA030, s);                                                    // places the locks of the achievements
}
void registerScoring(Screen* s) {
    registerScreen(s);
    bindLayout(s);
    show(field<Ref<Widget>>(s, 0x44), false);
}

// ---- the object an observer looks at is gone
template <u32... OFFSETS> void forget(Observer* part, u32 gone) { (void)((field<u32>(part, OFFSETS) == gone ? (field<u32>(part, OFFSETS) = 0, true) : false) || ...); }
void forgetMovieUnit(Observer* part, u32 gone) {
    if (field<u32>(part, 0x14) != gone) return;
    field<u32>(part, 0x14) = 0;
    field<u8>(part, 0x18) = 0;
}
void forgetPeriscopeUnit(Observer* part, u32 gone) {
    if (field<u32>(part, 0x1C) == gone) field<u32>(part, 0x1C) = field<u32>(part, 0x20) = 0;
    else if (field<u32>(part, 0x24) == gone) field<u32>(part, 0x24) = 0;
}
void forgetOverlayUnit(Observer* part, u32 gone) {                        // the second observer looks at something that belongs to it
    if (field<u32>(part, 0x28) != gone) return;
    auto* second = reinterpret_cast<Observer*>(reinterpret_cast<u8*>(part) + 0x14);
    Ref<void>& target = field<Ref<void>>(second, 0x14);
    if (!target) return;
    stopObserving(second, target.get());
    target.address = 0;
}
void forgetControlledUnit(Observer* part, u32 gone) {
    if (gone != global<u32>(calls::kControlledUnit)) return;
    field<u32>(part, 0x14) = 0;
    callVia<u32>(k3_004C0890, 0x4C0890, 0);                                                    // the player controls nothing
    field<u8>(part, 0xBA) = 0;
    field<s16>(part, 0xBC) = -1;
}
void forgetAlways(Observer* part, u32) { field<u32>(part, 0x18) = 0; }

// ---- part of several constructors: the only object of its class says good-bye
template <u32 PLACE> void clearSingleton(u32* self) { global<u32>(PLACE) = 0; *self = calls::kNoTable; }

Observer* constructCommonOverlay(WatchingScreen* s) {
    constructWatching<0xCF7A38, 0xCF7A20, 0x20, 0x24, 0x28, 0x30>(s);
    field<u8>(s, 0x2C) = 1;
    field<u32>(s, 0x1C) = 0xCE75CC;
    return reinterpret_cast<Observer*>(s);
}
void destroyCommonOverlay(WatchingScreen* s) {
    callVia<u32>(k3_004B7EF0, 0x4B7EF0, &field<u32>(s, 0x1C));                                 // its second observer
    destroyWatching(s);
}
Screen* constructFrontEndFrame(Screen* s) { constructScreen(s, 0xCEC39C); field<u32>(s, 8) = 0xCEC398; return s; }
Screen* constructFrameStats(Screen* s) { return construct<0xCEDA10, 0x08, 0x78, 0x68, 0x6C, 0x70, 0x74>(s); }
Screen* constructCheats(Screen* s) {
    construct<0xCECA28, 0x2C, 0x30, 0x34, 0x40, 0x10, 0x14>(s);
    field<u32>(s, 0x20) = 0xCECA24;
    field<u8>(s, 0x1A) = field<u8>(s, 0x0E) = field<u8>(s, 0x0D) = field<u8>(s, 0x0C) = 0;
    field<u32>(s, 8) = 1;
    return s;
}
void destroyCheats(Screen* s) {
    s->table = 0xCECA28;
    call(0x51F910, &field<u32>(s, 0x20));
    destroyScreen(s);
}
WatchingScreen* constructBinoculars(WatchingScreen* s) {
    constructWatching<0xCEC9B0, 0xCEC998, 0x44, 0x48>(s);
    field<u8>(s, 0x4C) = 0;
    return s;
}
WatchingScreen* constructGroupView(WatchingScreen* s) {                   // screen 2E
    constructWatching<0xCEDF34, 0xCEDF1C, 0x20, 0x24, 0x28, 0x30, 0x34, 0x38, 0x40, 0xE4, 0xE8, 0xEC, 0xF0, 0xF4, 0xF8>(s);
    field<u8>(s, 0x3C) = 1;
    field<u32>(s, 0x2C) = 0xCEDDB8;
    return s;
}
WatchingScreen* constructMovie(WatchingScreen* s) {
    constructWatching<0xCF17A8, 0xCF1790, 0x1C, 0x24>(s);
    field<u8>(s, 0x20) = field<u8>(s, 0x21) = field<u8>(s, 0x22) = 0;
    return s;
}
WatchingScreen* constructPeriscope(WatchingScreen* s) {
    return constructWatching<0xCF639C, 0xCF6384, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x38, 0x3C, 0x40, 0x44, 0x4C, 0x50, 0x54, 0x58, 0x70>(s);
}
Screen* constructEngineMovie(Screen* s) {
    construct<0xCF17D0, 0x0C>(s);
    field<u8>(s, 8) = field<u8>(s, 9) = 0;
    return s;
}
Screen* constructWithFlag14(Screen* s, u32 table) { constructScreen(s, table); field<u32>(s, 0x10) = 0; field<u8>(s, 0x14) = 0; return s; }
Screen* constructSpectator(Screen* s) { constructWithFlag14(s, 0xCF5998); field<u32>(s, 0xC) = 0; return s; }
Screen* constructMissionTree(Screen* s) {
    construct<0xCF170C, 0x18, 0x1C, 0x20, 0x28, 0x2C, 0x30>(s);
    field<u32>(s, 8) = 0xCF16F8;
    return s;
}
Screen* constructPressStart(Screen* s) { return constructWithFlag14(s, 0xCF6D90); }

x32::Rep rows[] = {
    MENU_ROW(0x4F8B30, screenNumber<0x56>),  // movie player
    MENU_ROW(0x51F9D0, screenNumber<0x52>),  // cheat menu
    MENU_ROW(0x524D10, screenNumber<0x29>),  // HUD of a plane ?
    MENU_ROW(0x52B060, screenNumber<0x51>),  // HudCountersScreen
    MENU_ROW(0x52FD60, screenNumber<0x08>),  // CreditsScreen
    MENU_ROW(0x532310, screenNumber<0x55>),  // MenuPromptScreen
    MENU_ROW(0x53BA50, screenNumber<0x57>),  // FrameStatsScreen
    MENU_ROW(0x540360, screenNumber<0x2B>),  // HudFreeCameraScreen
    MENU_ROW(0x547370, screenNumber<0x2E>),  // HudScreen2E
    MENU_ROW(0x54A960, screenNumber<0x58>),  // MainMenuCommandOwner
    MENU_ROW(0x54D660, screenNumber<0x34>),  // HudHintsScreen
    MENU_ROW(0x54ECF0, screenNumber<0x2C>),  // HudIdleCameraScreen
    MENU_ROW(0x565D60, screenNumber<0x32>),  // HudLimboScreen
    MENU_ROW(0x57C230, screenNumber<0x59>),  // LoadingScreen
    MENU_ROW(0x5A8EE0, screenNumber<0x4C>),  // HudMapScreen
    MENU_ROW(0x5B9E90, screenNumber<0x33>),  // HudNarrativeScreen
    MENU_ROW(0x5C06B0, screenNumber<0x35>),  // HudMinimapScreen
    MENU_ROW(0x5CB070, screenNumber<0x37>),  // HudMovieScreen
    MENU_ROW(0x5CB0D0, screenNumber<0x38>),  // HudEngineMovieScreen
    MENU_ROW(0x5CE5B0, screenNumber<0x36>),  // HudMovieCameraDebugScreen
    MENU_ROW(0x5D2F40, screenNumber<0x1D>),  // MultiErrorScreen
    MENU_ROW(0x5D3580, screenNumber<0x19>),  // HudPauseMultiScreen
    MENU_ROW(0x5E6E00, screenNumber<0x10>),  // MultiMainMenuScreen
    MENU_ROW(0x5EA930, screenNumber<0x11>),  // MultiModeSelectorScreen
    MENU_ROW(0x5EDFD0, screenNumber<0x39>),  // HudObjectivesScreen
    MENU_ROW(0x5F9460, screenNumber<0x3B>),  // HudOrderScreen
    MENU_ROW(0x5FFA80, screenNumber<0x3C>),  // HudPauseScreen
    MENU_ROW(0x6047A0, screenNumber<0x3D>),  // HudPauseCheatScreen
    MENU_ROW(0x60C6B0, screenNumber<0x40>),  // HudScreenSlot40
    MENU_ROW(0x60D2B0, screenNumber<0x53>),  // PleaseWaitScreen
    MENU_ROW(0x60FE00, screenNumber<0x5E>),  // HudScoringScreen
    MENU_ROW(0x619160, screenNumber<0x4F>),  // HudPowerupManagerScreen
    MENU_ROW(0x636DC0, screenNumber<0x5A>),  // HudSceneInitScreen
    MENU_ROW(0x6405E0, screenNumber<0x4D>),  // HudMarkersScreen
    MENU_ROW(0x643DC0, screenNumber<0x43>),  // HudSpectatorScreen
    MENU_ROW(0x647FE0, screenNumber<0x44>),  // InGameHudRootScreen
    MENU_ROW(0x650AC0, screenNumber<0x47>),  // HudPeriscopeScreen
    MENU_ROW(0x6730F0, screenNumber<0x4E>),  // HudSupportManagerScreen
    MENU_ROW(0x67AF60, screenNumber<0x54>),  // HudTacticalSheetScreen
    MENU_ROW(0x67BE50, screenNumber<0x49>),  // HudFollowScreen49
    MENU_ROW(0x67C860, screenNumber<0x5C>),  // PressStartScreen
    MENU_ROW(0x67F050, screenNumber<0x05>),  // UnitLibraryScreen
    MENU_ROW(0x682140, screenNumber<0x50>),  // HudWarningScreen
    MENU_ROW(0x68A400, screenNumber<0x46>),  // HudScreenSlot46
    MENU_ROW(0x68A4E0, screenNumber<0x2F>),  // HudScreenSlot2F
    MENU_ROW(0x68A5D0, screenNumber<0x4A>),  // HudBinocularsOverlayScreen
    MENU_ROW(0x509D60, screenNumber<0x0B>),  // TacticalLibraryScreen
    MENU_ROW(0x517D30, screenNumber<0x0C>),  // FrontEndFrame
    MENU_ROW(0x5F1CA0, screenNumber<0x0D>),  // OptionsScreen
    MENU_ROW(0x4F7180, constructBase),
    MENU_ROW(0x4F71A0, destroyScreen),
    MENU_ROW(0x4F71D0, registerOnly),
    MENU_ROW(0x54ED00, registerOnly),
    MENU_ROW(0x4F71F0, update),
    MENU_ROW(0x4F75E0, deleteBase),
    MENU_ROW(0x4F83B0, commitPages),
    MENU_ROW(0x4B6E30, markVisibleAndEnter),
    MENU_ROW(0x67BED0, deleteAs<0xCF6D68>),
    MENU_ROW(0x5CBD60, deleteAs<0xCF17D0>),
    // pages
    MENU_ROW(0x4F8F00, collectPages<0x1C>),
    MENU_ROW(0x51E270, collectPages<0x10>),
    MENU_ROW(0x52D1D0, collectPages<0x08>),
    MENU_ROW(0x52FD70, collectPages<0x0C>),
    MENU_ROW(0x532350, collectPages<0x14>),
    MENU_ROW(0x5905E0, collectPages<0x470>),
    MENU_ROW(0x60FE40, collectPages<0x44>),
    MENU_ROW(0x626760, collectPages<0x20>),
    MENU_ROW(0x640600, collectPages<0x8C>),
    MENU_ROW(0x651360, collectPages<0x6C>),
    MENU_ROW(0x682EC0, collectPages<0x70>),
    MENU_ROW(0x509DA0, collectPages<0x4DC, 0x4E0, 0x4E4>),
    MENU_ROW(0x528A60, collectPages<0x10, 0x14>),
    MENU_ROW(0x5482D0, collectPages<0xDC, 0x58>),
    MENU_ROW(0x54B500, collectPages<0x24, 0x28>),
    MENU_ROW(0x558680, collectPages<0x14, 0x18>),
    MENU_ROW(0x5A8F20, collectPages<0x8C, 0x90>),
    MENU_ROW(0x5BB0F0, collectPages<0x20, 0x24>),
    MENU_ROW(0x5E7AE0, collectPages<0x18, 0x1C>),
    MENU_ROW(0x619170, collectPages<0xB0, 0x24>),
    MENU_ROW(0x673100, collectPages<0x78, 0x16C>),
    MENU_ROW(0x5329C0, collectPromptPages),
    // constructors
    MENU_ROW(0x5F9440, construct<0xCF3B7C>),
    MENU_ROW(0x604780, construct<0xCF41A0>),
    MENU_ROW(0x60D290, construct<0xCF4AB8>),
    MENU_ROW(0x565D40, construct<0xCEEBAC>),
    MENU_ROW(0x67BE30, construct<0xCF6D68, 0x08>),
    MENU_ROW(0x52B030, construct<0xCED0AC, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28>),
    MENU_ROW(0x5178B0, constructWatching<0xCEC194, 0xCEC17C, 0x1C>),
    MENU_ROW(0x54F8C0, constructWatching<0xCEE408, 0xCEE3F0, 0x1C>),
    MENU_ROW(0x636D90, constructWatching<0xCF569C, 0xCF5684>),
    MENU_ROW(0x51E950, constructBinoculars),
    MENU_ROW(0x5472F0, constructGroupView),
    MENU_ROW(0x5CC120, constructMovie),
    MENU_ROW(0x650B00, constructPeriscope),
    MENU_ROW(0x68A8A0, constructCommonOverlay),
    MENU_ROW(0x527D00, constructListening<0xCECF48, 0xCECF34, 0xCECF14>),
    MENU_ROW(0x5D3540, constructListening<0xCF1D70, 0xCF1D5C, 0xCF1D3C, 0x24>),
    MENU_ROW(0x60FD90, constructListening<0xCF4B98, 0xCF4B84, 0xCF4B64, 0x20, 0x24, 0x28, 0x30, 0x34, 0x38>),
    MENU_ROW(0x5E6D90, constructScrolling<0xCF2708, 0xCF26F4, 0xCF26D4, 0x6C>),
    MENU_ROW(0x5EA8C0, constructScrolling<0xCF2B44, 0xCF2B30, 0xCF2B10, 0x3C>),
    MENU_ROW(0x517D10, constructFrontEndFrame),
    MENU_ROW(0x53BA10, constructFrameStats),
    MENU_ROW(0x51F990, constructCheats),
    MENU_ROW(0x5CB0A0, constructEngineMovie),
    MENU_ROW(0x643DA0, constructSpectator),
    MENU_ROW(0x67C840, constructPressStart),
    MENU_ROW(0x5CA880, constructMissionTree),
    // destructors
    MENU_ROW(0x565E60, destroyWithPage<0xCEEBAC, 0x08>),
    MENU_ROW(0x5F9D70, destroyWithPage<0xCF3B7C, 0x08>),
    MENU_ROW(0x604810, destroyWithPage<0xCF41A0, 0x08>),
    MENU_ROW(0x60D330, destroyWithPage<0xCF4AB8, 0x08>),
    MENU_ROW(0x643E00, destroyWithPage<0xCF5998, 0x08>),
    MENU_ROW(0x67C9E0, destroyWithPage<0xCF6D90, 0x08>),
    MENU_ROW(0x53C440, destroyWithPage<0xCEDA10, 0x0C>),
    MENU_ROW(0x517620, destroyWatchingAs<0xCEC194, 0xCEC17C>),
    MENU_ROW(0x54EC90, destroyWatchingAs<0xCEE408, 0xCEE3F0>),
    MENU_ROW(0x60C650, destroyWatchingAs<0xCF48C8, 0xCF48B0>),
    MENU_ROW(0x68A330, destroyWatching),
    MENU_ROW(0x68A420, destroyWatching),
    MENU_ROW(0x68A4F0, destroyWatching),
    MENU_ROW(0x68A5F0, destroyWatching),
    MENU_ROW(0x68A910, destroyCommonOverlay),
    MENU_ROW(0x51F9F0, destroyCheats),
    MENU_ROW(0x5D3710, destroyPauseOfNetworkGame),
    MENU_ROW(0x67B040, destroyTacticalSheet),
    MENU_ROW(0x4F8B50, deleteThroughPart<8, 0x4F8CD0>),
    MENU_ROW(0x51E260, deleteThroughPart<8, 0x51E5F0>),
    MENU_ROW(0x524D20, deleteThroughPart<8, 0x524F90>),
    MENU_ROW(0x524D30, deleteThroughPart<0x18, 0x524F90>),
    // registering
    MENU_ROW(0x67BE80, registerAndLoad),
    MENU_ROW(0x5176A0, registerAndClear<0x20>),
    MENU_ROW(0x521670, registerAndClear<0xB8>),
    MENU_ROW(0x5EA7C0, registerModeSelector),
    MENU_ROW(0x5EA720, registerNetworkMainMenu),
    MENU_ROW(0x60D740, registerScoring),
    // the observed object is gone
    MENU_ROW(0x5176C0, forget<0x14, 0x18>),
    MENU_ROW(0x67B3A0, forget<0x44, 0x48>),
    MENU_ROW(0x5CAF70, forget<0x28>),
    MENU_ROW(0x5CB080, forgetMovieUnit),
    MENU_ROW(0x6502D0, forgetPeriscopeUnit),
    MENU_ROW(0x67BC60, forgetOverlayUnit),
    MENU_ROW(0x644A20, forgetControlledUnit),
    MENU_ROW(0x68DF50, forgetAlways),
    // one-of-a-kind objects
    MENU_ROW(0x425A80, clearSingleton<0xE17664>),
    MENU_ROW(0x4B4E00, clearSingleton<0xE198D0>),
    MENU_ROW(0x4F93A0, clearSingleton<0xE18D4C>),
    MENU_ROW(0x517CF0, clearSingleton<0xE18D80>),
    MENU_ROW(0x530CC0, clearSingleton<0xE18E6C>),
    MENU_ROW(0x6FB8F0, clearSingleton<0xE19AAC>),
    MENU_ROW(0xAC31F0, clearSingleton<0xF8BF44>),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
