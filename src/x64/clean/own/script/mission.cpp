// mission.cpp - script functions for the course of a mission: dialogs, texts, countdown, time and weather, pause, end, players.
#include "../shared/owners.h"
#include "call.h"
#include "calls.h"

namespace script {
namespace {
// ---- dialogs: StartDialog(name, table of lines)
void startDialogOf(Call& call) {
    call.read(1, [&](const LuaObject* lines) { startDialog(call.text(0), *lines); });
}
void breakDialogOf(Call& call) { breakDialog(call.text(0)); }
void killDialogOf(Call& call) { killDialog(call.text(0)); }

// ---- texts of the mission: MissionNarrative(owner, text [, values that go into the text ...]). ? owner
template <TextPlace place> void narrative(Call& call) {
    const CallValues given(call.owner.state, kAllArguments, 4);
    if (given.count() < 1) return;
    showText(place, given.content(0), given.count() >= 2 ? given.text(1) : String{}, given.count() >= 3 ? given.copyFrom(2) : nullptr);
}
void narrativeParty(Call& call) { sendTextToSide(call.integer(0), Text(call, 1)); }
void narrativePlayer(Call& call) { sendTextToPlayer(call.integer(0), Text(call, 1)); }
void narrativeClear(Call&) { clearTexts(); }
void narrativeSize(Call& call) { call.push(textCount()); }

// ---- countdown: Countdown(text, ?, seconds [, function at the end [, values ...]])
void countdown(Call& call) {
    const CallValues given(call.owner.state, kAllArguments, 4);
    if (given.count() < 3) return;
    showCountdown(owners::view<Ref<Hud>>().get(), given.text(0), given.content(2));
    startCountdown(given.content(0), given.content(1), given.content(2), given.count() >= 4 ? given.text(3) : String{}, given.count() >= 5 ? given.copyFrom(4) : nullptr);
}
// CountdownCancel() -> seconds that were left
void countdownCancel(Call& call) {
    hideCountdown(owners::view<Ref<Hud>>().get());
    float left = 0.0f;
    stopCountdown(&left);
    call.push(left);
}
void countdownTimeLeft(Call& call) {
    const CountdownAndTexts& texts = *owners::game<Ref<Game>>().get()->texts.get();
    call.push(std::max(0.0f, texts.countdownSeconds - (gameTime() - texts.countdownStart)));
}

// ---- time of the day, weather
void setDayTime(Call& call) { setTime(call.integer(0), call.integer(1, 0), call.integer(2, 0)); }
void getDayTime(Call& call) {
    int32_t hours = 0, minutes = 0, seconds = 0;
    splitTime(&hours, &minutes, &seconds);
    lua_cpp::LuaTable table(call);
    putInteger(&table.value, "hours", hours);
    putInteger(&table.value, "minutes", minutes);
    putInteger(&table.value, "seconds", seconds);
}
void setWeatherOf(Call& call) { setWeather(call.text(0)); }

// ---- the running game
void getDifficulty(Call& call) { call.push(owners::game<Ref<Game>>().get()->sessionMode == 0 ? owners::game<Ref<Game>>().get()->difficulty : 2); }
void enableInput(Call& call) {
    constexpr int32_t kScriptBlocks = 30, kFree = 0, kBlocked = 5;           // ? words
    setInputLevel(kScriptBlocks, call.boolean(0) ? kFree : kBlocked);
}
void pause(Call& call) { pauseGame(call.boolean(0)); }
// SetSkipMovie([name]): what comes when the player skips the film. ?
void setSkipMovie(Call& call) { owners::game<Ref<Game>>().get()->movies->skipTo.assign(call.has(0) ? call.text(0) : ""); }
// LuaGame_EndScene(): a lost mission of a single player offers a new start
void endSceneOf(Call&) {
    const Scoring& scoring = *owners::game<Ref<Game>>().get()->scoring.get();
    const bool isLost = scoring.players[scoring.player].isCompleted == 0;
    if (!isLost || owners::game<Ref<Game>>().get()->sessionMode != 0) return endScene(false);
    if (hasCheckpoint()) {
        raisePrompt(5, game::OwnedString("globals.restartfromcheckpoint"), 4);
        focusFirstAnswer();
    } else {
        raisePrompt(4, game::OwnedString("globals.restartmission|.\n|FE_xbox.ingame_quitting|.\n|globals.areyousure"), 1);
        focusLastAnswer();
    }                                                                        // the answer ends the scene or starts it again
}
void endTraining(Call&) { endScene(true); }

// ---- players of a game: places 0 .. 7
Player* playerArgument(const Call& call) {
    const int32_t slot = call.integer(0);
    return owners::game<Ref<Game>>().get() != nullptr && slot >= 0 && slot < kPlayers ? owners::game<Ref<Game>>().get()->players[slot].get() : nullptr;
}
void getPlayerIndexBySlot(Call& call) {
    // DIFFS1219: as 8ABD86..8ABD99: the slot is NOT tested (any number reads the word at game + 18CC + 4 * slot, 32-bit address arithmetic); no game = 0
    const int32_t slot = call.integer(0);
    const Game* const game = owners::game<Ref<Game>>().get();
    if (game == nullptr) return call.push(0);
    const Player* const player = ptr<const Ref<Player>>(game::addressOf(&game->players[0]) + static_cast<uint32_t>(slot) * 4u)->get();
    call.push(player != nullptr ? player->index : 0);                        // a null player: the exe faults at [0 + 1C]
}
void getValidPlayerInSlot(Call& call) {
    const Player* const player = playerArgument(call);
    call.push(player != nullptr && player->isUsed != 0 && player->isComputer == 0);
}
// Multi_GetPlayers() -> {[place] = side} of the human players
void getPlayers(Call& call) {
    lua_cpp::LuaTable table(call);
    for (int32_t i = 0; i < kPlayers; ++i)
        if (owners::game<Ref<Game>>().get()->players[i]->isComputer == 0) putInteger(&table.value, i, owners::game<Ref<Game>>().get()->players[i]->side);
}
// GetPlayerDetails() -> {[place] = {party, ai, playerindex, playerslot, playerName, ailevel}}
void getPlayerDetails(Call& call) {
    lua_cpp::LuaTable table(call);
    for (int32_t i = 0; i < kPlayers; ++i) {
        const Player& player = *owners::game<Ref<Game>>().get()->players[i].get();
        if (player.isUsed == 0 || (player.isComputer != 0 && player.isComputerShown == 0)) continue;
        addTable(&table.value, i);
        LuaValue one;
        LuaObject* const entry = lua_cpp::getByIndex(&table.value, &one, i);
        putInteger(entry, "party", player.side);
        putBoolean(entry, "ai", player.isComputer != 0);
        putInteger(entry, "playerindex", player.index);
        putInteger(entry, "playerslot", i);
        lua_cpp::setText(entry, "playerName", player.name);
        putInteger(entry, "ailevel", player.computerLevel);
    }
}
void isLimboGuiActive(Call& call) { call.push(owners::view<Ref<Hud>>().get() != nullptr && owners::view<Ref<Hud>>().get()->limbo && owners::view<Ref<Hud>>().get()->limbo->isActive != 0); }
void nothing(Call&) {}                                                       // Save: the publisher took the body out. EndSCore: only works in network games

const Row kRows[] = {
    ROW(0x8B0540, "StartDialog", startDialogOf),
    ROW(0x8B07C0, "BreakDialog", breakDialogOf),
    ROW(0x8B0940, "KillDialog", killDialogOf),
    ROW(0x8B0C10, "MissionNarrative", narrative<TextPlace::Last>),
    ROW(0x8B0E10, "MissionNarrativeUrgent", narrative<TextPlace::First>),
    ROW(0x8B1010, "MissionNarrativeOverride", narrative<TextPlace::Only>),
    ROW(0x8B1210, "MissionNarrativeParty", narrativeParty),
    ROW(0x8B13E0, "MissionNarrativePlayer", narrativePlayer),
    ROW(0x8B15B0, "MissionNarrativeClear", narrativeClear),
    ROW(0x8B0AC0, "MissionNarrativeSize", narrativeSize),
    ROW(0x8B16E0, "Countdown", countdown),
    ROW(0x8B19A0, "CountdownCancel", countdownCancel),
    ROW(0x8B1B40, "CountdownTimeLeft", countdownTimeLeft),
    ROW(0x8B1CC0, "SetDayTime", setDayTime),
    ROW(0x8B1EC0, "GetDayTime", getDayTime),
    ROW(0x8B21A0, "SetWeather", setWeatherOf),
    ROW(0x8AE030, "GetDifficulty", getDifficulty),
    ROW(0x8AFBD0, "EnableInput", enableInput),
    ROW(0x8AFD50, "Pause", pause),
    ROW(0x8B28C0, "SetSkipMovie", setSkipMovie),
    ROW(0x8B01B0, "LuaGame_EndScene", endSceneOf),
    ROW(0x8B0470, "TraingingGroundEndScene", endTraining),
    ROW(0x8ABC70, "GetPlayerIndexBySlot", getPlayerIndexBySlot),
    ROW(0x8ABDF0, "GetValidPlayerInSlot", getValidPlayerInSlot),
    ROW(0x8BCD80, "Multi_GetPlayers", getPlayers),
    ROW(0x8BCF10, "GetPlayerDetails", getPlayerDetails),
    ROW(0x8AB6F0, "IsLimboGuiActive", isLimboGuiActive),
    ROW(0x8AC9D0, "Save", nothing),
    ROW(0x8AFFC0, "EndSCore", nothing),
};
}  // namespace
SCRIPT_MODULE(script_mission, kRows)
}  // namespace script
