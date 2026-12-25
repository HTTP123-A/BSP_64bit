// film_screens.cpp - the screens of the HUD while a film of the scene plays: black bars, camera of the film, hidden parts of the HUD. The movement of the bars: own/menu/hud_engine_movie_screen_update_black_bars.cpp.
#include "screen_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_film_screens";
constexpr s32 kHost = 1;                                                  // session mode of the game
struct GameFields { GAP(00, 1FE4); s32 sessionMode; }; AT_OFFSET(GameFields, sessionMode, 0x1FE4);
s32 sessionMode() { return ofGame<s32>(offsetof(GameFields, sessionMode)); }

// ---- the HUD goes out of the picture while a film plays
void hideHud(bool hidden) {
    Vector<s32> screens{};                                                // these stay, by their numbers
    for (s32 number : {54, 55, 56, 83, 51, 85, 71, 90}) screens.append(number);
    call(exe::fn::mission::hidePanels, owners::game<hot::Ref<void>>().get(), {&screens, hidden});
    ::game::release(screens.first.get());
}
void setBarHeightOfPicture(float height) { call(exe::fn::render::BSP_RenderService_SetValue224, owners::renderService<hot::Ref<void>>().get(), {height}); }                    // ? the renderer hears how much the bars cover
void setInputContext(s32 context, s32 level) { call(exe::fn::input::setContext, call<void*>(exe::fn::input::get, 0), {context, level}); }
constexpr s32 kFilmContext = 30, kPauseContext = 3;                       // ? of the input

// ---- the screen with the camera of the film. In a network game the host tells the others about the bars
struct FilmScreen : WatchingScreen {
    Ref<void> camera;
    u8 isEngaged, barsComeIn, barsGoOut, gap23;
    float barHeight;                                                      // share of the height of the picture
    GAP(28, 30);
    Ref<Widget> page;
    float fullBarHeight;
};
AT_OFFSET(FilmScreen, camera, 0x1C); AT_OFFSET(FilmScreen, barHeight, 0x24); AT_OFFSET(FilmScreen, page, 0x30); AT_OFFSET(FilmScreen, fullBarHeight, 0x34);
struct BarsMessage { u32 table; s32 unknown04; u32 unknown08[4]; u8 comeIn, gap19[3]; };
AT_OFFSET(BarsMessage, comeIn, 0x18); static_assert(sizeof(BarsMessage) == 0x1C);
void tellOthers(bool comeIn) {
    constexpr s32 kBlackBars = 52;                                        // kind of message
    if (sessionMode() != kHost) return;
    BarsMessage message{};
    call(exe::fn::message::construct, &message, {kBlackBars});
    message.table = ::game::exe::vtable::BlackBarsMessage;
    message.unknown04 = 1;
    message.comeIn = comeIn;
    call(exe::fn::mission::sendToAll, &ofGame<u32>(0x1EF0), {&message, 0});
}
void showBars(FilmScreen* s) {
    s->barsGoOut = 0;
    s->barsComeIn = 1;
    if (s->barHeight < 0) s->barHeight = 0;
    tellOthers(true);
}
void hideBars(FilmScreen* s) {
    s->barsComeIn = 0;
    s->barsGoOut = 1;
    if (s->barHeight > s->fullBarHeight) s->barHeight = s->fullBarHeight;
    tellOthers(false);
}
void engage(FilmScreen* s, void* unit) {                                  // the film begins; the player gives the unit back
    constexpr s32 kFilmInterface = 44, kAllRoles = 511;
    callRegisters(exe::fn::other::BSP_RandomThreads_Seed, 1, 12345);              // the same chances in every showing
    callRegisters(exe::fn::other::BSP_RandomThreads_Seed, 0, 54321);
    call(exe::fn::screen::open, owners::view<hot::Ref<void>>().get(), {kFilmInterface, unit});
    if (owners::game<hot::Ref<void>>() && sessionMode() != 0) {
        global<u8>(::game::exe::var::data::locked) = 1;
        setInputContext(kFilmContext, 5);
    }
    call(exe::fn::movieCamera::make, s);
    const auto& steered = owners::playerObject<hot::Ref<void>>();
    if (steered && call<bool>(exe::fn::unit::isLocalPlayersRole, steered.get(), {0})) call(exe::fn::message::sendRole, steered.get(), {kAllRoles, 0});
    s->isEngaged = 1;
}
u8& filmPlays() { return ofGame<u8>(0x61D); }                             // ?
void enterFilm(FilmScreen* s) {
    if (!s->isEngaged) call(exe::fn::movieCamera::follow, s, {owners::playerObject<hot::Ref<void>>().get()});
    call(exe::fn::movieCamera::make, s);
    filmPlays() = 1;
    hideHud(true);
}
void exitFilm(FilmScreen*) {
    setBarHeightOfPicture(0);
    setInputContext(kFilmContext, 0);
    filmPlays() = 0;
    setInputContext(kPauseContext, 0);
    hideHud(false);
}

// ---- the screen with the two bars
struct BarsScreen : Screen {
    u8 barsComeIn, barsGoOut, gap0A[2];
    float barHeight;
    Ref<Widget> upperBar, lowerBar, page;
    float fullBarHeight;
};
AT_OFFSET(BarsScreen, upperBar, 0x10); static_assert(sizeof(BarsScreen) == 0x20);
struct WindowShape { GAP(00, 0D); u8 isWide; };
AT_OFFSET(WindowShape, isWide, 0xD);
void registerBars(BarsScreen* s) {
    registerScreen(s);
    s->barsGoOut = s->barsComeIn = 0;
    setRef(s->page, PageFile("GUI_movie").widget);
    setRef(s->upperBar, Child(s->page, "up_Icon").widget);
    setRef(s->lowerBar, Child(s->page, "down_Icon").widget);
    s->fullBarHeight = owners::application<hot::Ref<WindowShape>>()->isWide ? 0.14f : 0.18f;
}
struct EndedFilm { GAP(00, 60); s32 state; };
void exitBars(BarsScreen*) {                                              // a film that has ended is thrown away
    constexpr s32 kEnded = 4;
    setBarHeightOfPicture(0);
    auto& film = ofGame<Ref<EndedFilm>>(0x38);
    if (film && film->state == kEnded) {
        call(exe::fn::other::BSP_CutscenePlayer_Destruct, film);
        ::game::release(film.get());
        film.address = 0;
    }
    hideHud(false);
}

// ---- the screen of the people who made the films: it moves the camera by hand
struct CameraToolScreen : WatchingScreen {
    Ref<Widget> page, targetNames, deckPlace, cursor, arrow;
    GAP(30, 7C);
    float unknown7C;
};
AT_OFFSET(CameraToolScreen, unknown7C, 0x7C);
void bindTool(CameraToolScreen* s) {
    setRef(s->targetNames, Child(s->page, "TargetNames_Text").widget);
    setRef(s->deckPlace, Child(s->page, "DeckPosName_Text").widget);
    setRef(s->cursor, Child(s->page, "TempEditCursor_Icon").widget);
    setRef(s->arrow, Child(s->page, "TempEditArrow_Icon").widget);
    for (const Ref<Widget>& widget : {s->targetNames, s->deckPlace, s->cursor, s->arrow}) show(widget, false);
    call(exe::fn::hud::BSP_HudMovieScreen_EnsureMovCam, s);
    s->unknown7C = 0;
}

x32::Rep rows[] = {
    MENU_ROW(::game::exe::fn::hudMovieScreen::showBlackBars, showBars),
    MENU_ROW(::game::exe::fn::hudMovieScreen::hideBlackBars, hideBars),
    MENU_ROW(::game::exe::fn::movieCamera::follow, engage),
    MENU_ROW(::game::exe::fn::menu::HudMovieScreen_Enter, enterFilm),
    MENU_ROW(::game::exe::fn::menu::HudMovieScreen_Exit, exitFilm),
    MENU_ROW(::game::exe::fn::menu::HudMovieScreen_CollectChildren, collectPage<FilmScreen>),
    MENU_ROW(::game::exe::fn::menu::HudEngineMovieScreen_Register, registerBars),
    MENU_ROW(::game::exe::fn::menu::HudEngineMovieScreen_Exit, exitBars),
    MENU_ROW(::game::exe::fn::menu::HudMovieCameraDebugScreen_BindWidgets, bindTool),
    MENU_ROW(::game::exe::fn::menu::HudMovieCameraDebugScreen_UpdateNoOp, nothingEachFrame),
    MENU_ROW(::game::exe::fn::menu::HudMovieCameraDebugScreen_CollectChildren, collectPage<CameraToolScreen>),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu
extern "C" const x32::Fn k3a_005CBC30 = game::entryOf<x32::CC_THISCALL, &::menu::showBars>(); extern "C" void k3_005CBC30(x32::Cpu& c) { k3a_005CBC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CBCC0 = game::entryOf<x32::CC_THISCALL, &::menu::hideBars>(); extern "C" void k3_005CBCC0(x32::Cpu& c) { k3a_005CBCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CD1A0 = game::entryOf<x32::CC_THISCALL, &::menu::engage>(); extern "C" void k3_005CD1A0(x32::Cpu& c) { k3a_005CD1A0(c); }   // K3 direct target
