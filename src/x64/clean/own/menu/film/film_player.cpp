// film_player.cpp - the full-screen films (logos, films between missions, the library of the tactics) and the film a mission script orders for its end.
#include "film.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/shared/strings.h"

namespace menu::film {
namespace {
constexpr char kModule[] = "menu_film_player";
constexpr s32 kSkipAction = 3, kOtherSkipAction = 1;                      // ? escape and the click or button that confirms
constexpr s32 kFilmRuns = 13;                                             // what the automatic test is told every frame of a film
constexpr float kBlackBehind = 1.0f;                                      // the black picture stands this much deeper than the film
constexpr float kMissionFilmDepth = -200.0f;                              // in front of the whole HUD
constexpr u32 kEndOfMissionFilm = 29064;                                  // place in the Game

// ---- the page
void initialize(FilmPlayer* player) {
    call(exe::fn::weaponGroups::beginScreen, player);
    const auto page = [] { const OwnedString name("_FullScreenMovies"); return Ref<Widget>{call<u32>(exe::fn::weaponGroups::loadPage, guiManager(), {&name, 1, 0})}; };
    player->page = page();
    show(player->page, false);
    const auto child = [player](const char* widget) {
        const OwnedString name(widget);
        return Ref<Widget>{call<u32>(exe::fn::widget::findChild, player->page.get(), {&name, 1})};
    };
    player->wideFilm = child("ShrinkWideScreen_Movie");
    player->film = child("MoviePlay_Movie");
    player->black = child("BlackMovie_Icon");
    show(player->black, false);
}
void destruct(FilmPlayer* player) {
    player->table = exe::var::rdata::moviePlayerVtable;
    player->observer.table = exe::var::rdata::moviePlayerSecondVtable;
    removePage(player->page.get());
    call(exe::fn::observer::end, &player->observer);
    call(exe::fn::weaponGroups::endScreen, player);
}
void nothing() {}

// isWideFilm: the file is a wide picture; on a normal screen it goes into the widget that leaves bars above and below
void play(FilmPlayer* player, const String* file, u8 isWideFilm, float depth, u32 how) {
    player->maySkip = 0;                                                  // the caller allows it afterwards
    show(player->wideFilm, false);
    show(player->film, false);
    const bool isWideScreen = field<u8>(owners::application<hot::Ref<void>>().get(), 0xD) != 0;
    player->playing = isWideFilm && !isWideScreen ? player->wideFilm : player->film;
    call(exe::fn::hud::BSP_GuiMovie_SetSource, player->playing.get(), {file, how});
    call(exe::fn::hud::BSP_GuiWidget_SetLocalZ, player->playing.get(), {depth});
    show(player->playing, true);
    show(player->black, true);
    call(exe::fn::hud::BSP_GuiWidget_SetLocalZ, player->black.get(), {depth + kBlackBehind});
    player->isWanted = 1;
}
void update(FilmPlayer* player, float) {
    if (!player->playing) return;
    const bool isInGame = owners::view<hot::Ref<void>>().get() != nullptr;
    if ((isInGame || player->maySkip) && (actionPressed(kSkipAction) || actionPressed(kOtherSkipAction))) {
        actionPressed(kOtherSkipAction);                                  // both count as used: the screen behind the film does not see them any more
        actionPressed(kSkipAction);
        call(exe::fn::hud::BSP_GuiMovie_Skip, player->playing.get());
    }
    call(exe::fn::autoTest::step, call<void*>(exe::fn::mission::hintsOwner, 0), {kFilmRuns});
}

// ---- the film at the end of a mission: a script names it, the end of the mission plays it
MissionFilm* constructMissionFilm(MissionFilm* film, const String* name) {
    film->unknown00 = film->unknown04 = film->unknown1C = 0;
    film->depth = 0;
    film->unknown0C = 1.0f;
    film->unknown10 = film->unknown11 = film->unknown20 = film->endedByScript = 0;
    film->name.construct();
    film->name.assign(*name);
    return film;
}
void orderMissionFilm(void* game, const String* name, u8 endedByScript) {  // a second order replaces the first
    auto& ordered = field<Ref<MissionFilm>>(game, kEndOfMissionFilm);
    if (MissionFilm* before = ordered.get()) {
        before->name.destroy();
        release(before);
        ordered.address = 0;
    }
    MissionFilm* film = constructMissionFilm(static_cast<MissionFilm*>(allocate(sizeof(MissionFilm))), name);
    ordered.address = addressOf(film);
    film->depth = kMissionFilmDepth;
    film->endedByScript = endedByScript;
}
void playMissionFilm(const char* name, u8 endsNow) {                      // the script's PlayBinkMovie. endsNow 0 = the film waits for the end of the mission
    {
        const OwnedString folder("movies/");
        OwnedString file;
        call(exe::fn::other::BSP_NativeString_Concat, &folder, {&file, name});
        orderMissionFilm(owners::game<hot::Ref<void>>().get(), &file, endsNow);
    }
    if (endsNow) call(exe::fn::units::endScene, owners::game<hot::Ref<void>>().get(), {0});
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::app::BSP_MoviePlayer_Initialize, initialize),
    MENU_ROW(exe::fn::menu::MoviePlayer_Destruct, destruct),
    MENU_STDCALL(exe::fn::scene::MoviePlayer_Virtual18_NoOp, nothing),
    MENU_ROW(exe::fn::mission::playFilm, play),
    MENU_ROW(exe::fn::menu::MoviePlayer_Update, update),
    MENU_ROW(exe::fn::script::BSP_EndOfMissionMovie_Construct, constructMissionFilm),
    MENU_ROW(exe::fn::script::BSP_Game_SetEndOfMissionMovie, orderMissionFilm),
    MENU_ROW2(exe::fn::game::playNamedMovie, playMissionFilm),
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu::film
extern "C" const x32::Fn k3a_004F8A20 = game::entryOf<x32::CC_THISCALL, &::menu::film::play>(); extern "C" void k3_004F8A20(x32::Cpu& c) { k3a_004F8A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CC3F0 = game::entryOf<x32::CC_THISCALL, &::menu::film::constructMissionFilm>(); extern "C" void k3_004CC3F0(x32::Cpu& c) { k3a_004CC3F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CD390 = game::entryOf<x32::CC_THISCALL, &::menu::film::orderMissionFilm>(); extern "C" void k3_004CD390(x32::Cpu& c) { k3a_004CD390(c); }   // K3 direct target
