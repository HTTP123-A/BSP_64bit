// game_flow.cpp - the states of the game around a mission: start, pause, end, and what follows from them for sound, picture and input.
#include "../shared/owners.h"
#include "mission_game.h"
#include <cstring>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/mission/view_kind.h"

namespace mission { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace mission {
namespace {
enum State : s32 { kReloading = 10, kInMission = 13, kAfterMission = 15, kLeaving = 16 };                                        // ? names
enum { kPlayers = 8, kTeamSize = 4 };

struct StateQueue {                                                       // states that the game goes to, one after the other
    u32 unknown00;
    Ref<Ref<s32>> blocks;                                                 // 4 states each
    u32 blockCount, first, count;
    s32 last() const {
        const u32 place = first + count - 1;
        return blocks.get()[place / 4 % blockCount].get()[place % 4];
    }
    void add(s32 state) { call(exe::fn::mission::addState, this, {&state}); }
};
struct Lobby {                                                            // how a mission with several players is set up
    struct Seat { s32 unknown00, side; u8 unknown08[0x118]; };
    Seat seats[kPlayers];
    u8 unknown900[0xC];
    String missionFile;
    u8 unknown914[0x98C - 0x914];
    s32 commonSide;                                                       // of all players in co-operative games
};
AT(Lobby, missionFile, 0x90C); AT(Lobby, commonSide, 0x98C);
struct Participant { s32 side; u8 unknown04[0x114]; };
struct Result { u8 unknown00[8]; float volume; u8 unknown0C[8]; u32 film; u8 unknown18[9]; u8 endsMission; };                   // what is shown at the end
AT(Result, film, 0x14); AT(Result, endsMission, 0x21);

// the fields of the game that belong to this file
struct Flow {
    u8 unknown0000[0x30];
    Ref<void> dynamics;                                                   // ?
    u8 unknown0034[0x5D4 - 0x34];
    s32 state;
    StateQueue next;
    u8 stateIsForced, unknown05ED[0x5FC - 0x5ED];
    Ref<Lobby> lobby;
    u8 unknown0600[8];
    u8 isStarting, unknown0609[0x614 - 0x609];
    s32 mode, unknown0618;
    u8 isModeForced, unknown061D[2], isMenuOpen, hasTutorial, unknown0621[0x634 - 0x621];
    u8 isPaused, isPausedSilently, unknown0636[0x1030 - 0x636];
    Participant participants[kPlayers];
    u8 unknown18F0[0x1964 - 0x18F0];
    struct UnitLinks { u32 unknown0[3]; } unitLists[8];                   // of the local player
    u8 unknown19C4[0x19CC - 0x19C4];
    Ref<void> world;
    u8 unknown19D0[0x19FC - 0x19D0];
    Ref<void> camera;
    u32 unknown1A00;
    u8 movedViewKind[4];                                                     // view::kindOf
    u8 unknown1A08[0x1EE1 - 0x1A08];
    u8 unknown1EE1, unknown1EE2, hasOthers, unknown1EE4, unknown1EE5, unknown1EE6[10];
    u8 session[0x2180 - 0x1EF0];
    u8 unknown2180, unknown2181[11], mayPauseOnline, unknown218D[0x21F0 - 0x218D];
    float unknown21F0;
    u8 unknown21F4[0x7188 - 0x21F4];
    Ref<Result> result;

    Game& game() { return *reinterpret_cast<Game*>(this); }
    bool isAlone() { return game().sessionMode == kAlone; }
    bool soundStaysOff() const { return state == kLeaving || (next.count != 0 && next.last() == kLeaving); }
    void setPaused(u8 paused, u8 isSilent, bool stopsDialogs);
    void setMenuOpen(u32 isOpen);
    void setMode(s32 mode, bool isForced);
    void setView(float angle, s32 kind);
    void enterMission();
    void endMission();
    s32 campaign() const;
};
AT(Flow, next, 0x5D8); AT(Flow, lobby, 0x5FC); AT(Flow, mode, 0x614); AT(Flow, isModeForced, 0x61C); AT(Flow, isPaused, 0x634); AT(Flow, participants, 0x1030); AT(Flow, unitLists, 0x1964); AT(Flow, world, 0x19CC);
AT(Flow, camera, 0x19FC); AT(Flow, hasOthers, 0x1EE3); AT(Flow, session, 0x1EF0); AT(Flow, mayPauseOnline, 0x218C); AT(Flow, unknown21F0, 0x21F0); AT(Flow, result, 0x7188);
Flow& flow() { return *reinterpret_cast<Flow*>(&(*owners::game<Ref<Game>>().get())); }

template <class T> T& field(void* of, u32 at) { return *reinterpret_cast<T*>(static_cast<u8*>(of) + at); }
bool hasHud() { return owners::view<u32>() != 0; }
void* hudPart(u32 at) { return field<Ref<void>>(&(*owners::view<Ref<Hud>>().get()), at).get(); }
enum HudPart : u32 { kTutorial = 0xA8, kPauseMenu = 0xD8, kMap = 0xE8 };                                                         // ? the last one
void* input() { return call<void*>(exe::fn::input::get, 0); }
void pauseDialogs(bool paused) { call(exe::fn::mission::pauseDialogs, owners::dialogs<hot::Ref<void>>().get(), {paused}); }
void pauseSounds(const char* kind, bool paused) {
    void* sounds = owners::sounds<hot::Ref<void>>().get();
    const OwnedString name(kind);
    call(exe::fn::mission::pauseSoundClass, sounds, {call(exe::fn::mission::findSoundClass, sounds, {&name}), paused});
}

// ---- pause
void Flow::setPaused(u8 paused, u8 isSilent, bool stopsDialogs) {
    if (paused && !isAlone() && !mayPauseOnline && hasHud() && !isStarting) return;
    auto* prompt = call<u8*>(exe::fn::mission::promptScreen, 0);
    if (prompt[0x25C]) {                                                  // a question is open: the pause comes or goes with it
        prompt[0x261] = paused;
        return;
    }
    if (paused != isPaused) {
        isPaused = paused;
        const bool isQuiet = paused || soundStaysOff();
        pauseSounds("3DEffect", isQuiet);
        pauseSounds("InGameGUI", paused);
        pauseSounds("Warnings", isQuiet);
        pauseSounds("Sonar", isQuiet);
        game::callRegisters(exe::fn::input::setPadShaking, paused ? 0 : game::global<u8>(exe::var::settings::padShaking) == 0, 0);
        if (paused) {
            if (stopsDialogs) pauseDialogs(true);
            unknown21F0 = 0;
        } else pauseDialogs(isQuiet);
    }
    isPausedSilently = isPaused ? isSilent : 0;
}
void pauseForWindow(u32 isAway) {                                         // the window of the game lost or got the focus
    const bool paused = (isAway & 0xFF) != 0;
    Flow& game = flow();
    game::global<u8>(exe::var::mission::windowIsAway) = static_cast<u8>(isAway);   // the exe keeps the whole byte it was given
    u8& didPause = game::global<u8>(exe::var::mission::pausedForWindow);
    if (game.state != kInMission || (!game.isAlone() && !game.mayPauseOnline)) return;
    if (paused) {
        if (game.isPaused) return;
        didPause = 1;
        game.setPaused(true, false, false);
        call(exe::fn::mission::openPauseMenu, hudPart(kPauseMenu));
        pauseDialogs(true);
        return;
    }
    if (didPause) {
        game.setPaused(false, false, false);
        call(exe::fn::mission::closePauseMenu, hudPart(kPauseMenu));
        pauseDialogs(false);
        call(exe::fn::input::update, input(), {0.0f});                       // forget the keys that were pressed elsewhere
    }
    didPause = 0;
}
void Flow::setMenuOpen(u32 isOpenNow) {                                   // the menu that covers the mission
    const bool isOpen = (isOpenNow & 0xFF) != 0;
    if (isMenuOpen == static_cast<u8>(isOpenNow)) return;
    isMenuOpen = static_cast<u8>(isOpenNow);
    if (isOpen && hasTutorial) call(exe::fn::mission::nextTutorialStep, hudPart(kTutorial));
    if (!isAlone() && !isOpen && hasHud() && hudPart(kMap) && field<u8>(hudPart(kMap), 4)) {
        field<s32>(input(), 0x20) = 1;
        call(exe::fn::mission::refreshInput, input());
    }
    static constexpr s32 kPanels[] = {13, 14, 15, 40, 60, 61, 83, 85, 87, 88, 89, 92, 93, 25, 94, 12};                           // parts of the HUD that go away
    Vector<s32> panels;
    panels.construct();
    for (const s32 panel : kPanels) panels.append(panel);
    call(exe::fn::mission::hidePanels, this, {&panels, isOpenNow});
    panels.destroy();
}

// ---- start and end of a mission
void Flow::setMode(s32 to, bool isForced) {
    constexpr s32 kCooperative = 7;
    isModeForced = isForced;
    mode = unknown0618 = to;
    if (isAlone() || !lobby) return;
    for (s32 i = 0; i < kPlayers; ++i) participants[i].side = game().players[i]->side = lobby->seats[i].side = to == kCooperative ? lobby->commonSide : i / kTeamSize;
}
void Flow::enterMission() {
    unknown21F0 = 0;
    call(exe::fn::mission::releaseDynamics, dynamics.get());
    unknown1EE1 = unknown1EE2 = unknown1EE4 = unknown1EE5 = 0;
    hasOthers = !isAlone();
    if (isAlone() && game().hasLocalPlayer()) field<u16>(game().players[game().localPlayer].get(), 0x10) = 1;
    call(exe::fn::mission::setLoudness, owners::sounds<hot::Ref<void>>().get(), {game::global<float>(exe::var::mission::loudness)});
    state = kInMission;
    call(exe::fn::mission::showMissionHud, this, {0});
    if (!isAlone()) {
        call(exe::fn::mission::checkPlayers, this);
        if (state != kInMission) return;                                  // nobody else is there
    }
    setPaused(false, false, true);
    isStarting = 0;
}
// the script said that the mission is won or lost: the film comes, then the next state
void Flow::endMission() {
    if (next.count != 0 || !result) return;
    constexpr int kStepSlot = 3;
    for (int i = 0; i < 3; ++i) {                                         // what was decided in the last moment still happens
        if (i > 0) call(exe::fn::mission::applyActivations, world.get());
        callVirtual(world.get(), kStepSlot, {0.0f});
    }
    call(exe::fn::mission::listLocalUnits, this);
    call(exe::fn::mission::playFilm, owners::moviePlayer<hot::Ref<void>>().get(), {&result->film, 0, result->volume, 0});
    call(exe::fn::mission::whenFilmEnds, owners::moviePlayer<hot::Ref<void>>().get(), {exe::fn::mission::filmEnded});
    if (result->endsMission) {
        next.add(kAfterMission);
        stateIsForced = 1;
    }
    call(exe::fn::mission::changeSounds, this, {1});
    call(exe::fn::mission::releaseResult, &result);
}
s32 Flow::campaign() const {                                              // by the folder of the mission file
    enum { kNone, kJapan, kUsa, kTraining, kMultiplayer };
    struct Folder { const char *name, *lowerCase; s32 campaign; };
    static constexpr Folder kFolders[] = {{"/IJN/", "/ijn/", kJapan}, {"/Multi/", "/multi/", kMultiplayer}, {"/USN/", "/usn/", kUsa}, {"/TrainingGrounds/", "/traininggrounds/", kTraining}};
    if (!lobby) return kNone;
    const char* const file = lobby->missionFile.characters.get();          // as 4BFFA0: strstr on the text up to its 0, nothing without a text
    if (!file) return kNone;
    for (const Folder& folder : kFolders) if (std::strstr(file, folder.name) || std::strstr(file, folder.lowerCase)) return folder.campaign;
    return kNone;
}
void requestState(Flow* game, s32 state) { game->next.add(state); }
void restart(Flow* game) {
    game->next.add(kReloading);
    call(exe::fn::mission::reloadMission, game->session);
}
void backToTitle(Flow* game) {
    call(exe::fn::mission::closeMenus, game);
    call(exe::fn::mission::leaveSession, game);
    game->unknown2180 = 0;
    call(exe::fn::mission::showTitle, game);
}
void forgetStates(Flow* game) { if (game->next.count != 0) game->next.first = game->next.count = 0; }
void setMission(Flow* game, const String* name) { game->game().mission.assign(name->view()); }

// ---- units and camera
void forgetLocalUnits(Flow* game) { for (auto& list : game->unitLists) call(exe::fn::mission::clearUnitLinks, &list); }
void controlUnit(Unit* unit) {                                            // what the local player steers; it is also where he hears from
    constexpr int kSoundSlot = 6;
    owners::playerObjectPlace<Ref<Unit>>().address = addressOf(unit);
    const Unit* ears = !unit ? nullptr : unit->isA(kScoredUnit) ? unit : unit->isA(kSquadron) ? reinterpret_cast<Squadron*>(unit)->planes[0].get() : nullptr;
    const u32 place = ears && (ears->isA(kKind0F) || ears->isA(kSquadron)) ? callVirtual(ears, kSoundSlot) : 0;
    owners::controlledUnitPlace<u32>() = place;
    call(exe::fn::mission::setListener, owners::renderService<hot::Ref<void>>().get(), {place});
}
void* createUnit(Flow* game, u32 a, u32 b, u32 c, float d) {
    void* unit = call<void*>(exe::fn::mission::createUnit, owners::unitStock<hot::Ref<void>>().get(), {a, b, c, d});
    if (!game->isAlone()) call(exe::fn::mission::shareUnits, game, {0});
    return unit;
}
void Flow::setView(float angle, s32 kind) {
    ::view::kindOf(this) = kind;
    const Flow& now = flow();
    if (now.isPaused) {                                                   // ? a tutorial stops the mission but lets the player look around
        enum { kTutorialMode = 8, kMode9 = 9 };
        const bool isKnown = now.isModeForced || !flow().isAlone() || now.mode == kTutorialMode || now.mode == kMode9;
        if ((isKnown && now.mode != kTutorialMode) || !hasHud()) return;
        constexpr int kLetsLookSlot = 14;
        if (!callVirtual<bool>(field<Ref<void>>(hudPart(kTutorial), 0x20).get(), kLetsLookSlot)) return;
    }
    void* settings = call<void*>(exe::fn::score::settings, 0);
    if (camera) call(exe::fn::camera::setValue1C4, camera.get(), {static_cast<float>(static_cast<double>(field<float>(settings, 0xF4 + 4 * static_cast<u32>(kind))) * game::global<float>(exe::var::settings::debugCameraValue) * angle)});
}
void setPaused(Flow* game, u32 paused, u32 isSilent, u32 stopsDialogs) { game->setPaused(paused & 0xFF, isSilent & 0xFF, stopsDialogs & 0xFF); }
void setMode(Flow* game, s32 mode, u32 isForced) { game->setMode(mode, isForced & 0xFF); }

x32::Rep rows[] = {
    {0x4CD0F0, "mission_flow", "setPaused", GAME_MEMBER(setPaused)},
    {0x4CEB40, "mission_flow", "pauseForWindow", GAME_REGISTERS(pauseForWindow)},
    {0x4D95F0, "mission_flow", "Flow::setMenuOpen", GAME_METHOD(&Flow::setMenuOpen)},
    {0x4BC890, "mission_flow", "setMode", GAME_MEMBER(setMode)},
    {0x4DA6C0, "mission_flow", "Flow::enterMission", GAME_METHOD(&Flow::enterMission)},
    {0x4D7EA0, "mission_flow", "Flow::endMission", GAME_METHOD(&Flow::endMission)},
    {0x4BFFA0, "mission_flow", "Flow::campaign", GAME_METHOD(&Flow::campaign)},
    {0x4D7920, "mission_flow", "requestState", GAME_MEMBER(requestState)},
    {0x4D7940, "mission_flow", "restart", GAME_MEMBER(restart)},
    {0x4DB220, "mission_flow", "backToTitle", GAME_MEMBER(backToTitle)},
    {0x4C88A0, "mission_flow", "forgetStates", GAME_MEMBER(forgetStates)},
    {0x4C89A0, "mission_flow", "setMission", GAME_MEMBER(setMission)},
    {0x4BFDF0, "mission_flow", "forgetLocalUnits", GAME_MEMBER(forgetLocalUnits)},
    {0x4C0890, "mission_flow", "controlUnit", GAME_REGISTERS(controlUnit)},
    {0x4C6BE0, "mission_flow", "createUnit", GAME_MEMBER(createUnit)},
    {0x4DC940, "mission_flow", "Flow::setView", GAME_METHOD(&Flow::setView)},
};
extern "C" const x32::Fn k3a_004C0890 = GAME_REGISTERS(controlUnit); extern "C" void k3_004C0890(x32::Cpu& c) { k3a_004C0890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C89A0 = GAME_MEMBER(setMission); extern "C" void k3_004C89A0(x32::Cpu& c) { k3a_004C89A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CD0F0 = GAME_MEMBER(setPaused); extern "C" void k3_004CD0F0(x32::Cpu& c) { k3a_004CD0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CEB40 = GAME_REGISTERS(pauseForWindow); extern "C" void k3_004CEB40(x32::Cpu& c) { k3a_004CEB40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D7920 = GAME_MEMBER(requestState); extern "C" void k3_004D7920(x32::Cpu& c) { k3a_004D7920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D7940 = GAME_MEMBER(restart); extern "C" void k3_004D7940(x32::Cpu& c) { k3a_004D7940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D95F0 = GAME_METHOD(&Flow::setMenuOpen); extern "C" void k3_004D95F0(x32::Cpu& c) { k3a_004D95F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DA6C0 = GAME_METHOD(&Flow::enterMission); extern "C" void k3_004DA6C0(x32::Cpu& c) { k3a_004DA6C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DC940 = GAME_METHOD(&Flow::setView); extern "C" void k3_004DC940(x32::Cpu& c) { k3a_004DC940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BC890 = GAME_MEMBER(setMode); extern "C" void k3_004BC890(x32::Cpu& c) { k3a_004BC890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C88A0 = GAME_MEMBER(forgetStates); extern "C" void k3_004C88A0(x32::Cpu& c) { k3a_004C88A0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
