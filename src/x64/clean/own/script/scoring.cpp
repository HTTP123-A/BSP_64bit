// scoring.cpp - script functions for the result of a mission: completed or not, scores, medals, unlocked bonuses, messages of the end screen.
#include "../shared/owners.h"
#include "call.h"
#include "calls.h"
#include "../native64/marshal.h"

namespace script {
namespace {
// Most functions begin with the place of a player. In a single player game scripts leave it out: there it is the local player.
struct PlayerThen {
    int32_t player, next;                                                    // next = number of the argument behind it
    explicit PlayerThen(const Call& call) : player(owners::game<Ref<Game>>().get()->localPlayer), next(0) {
        if (owners::game<Ref<Game>>().get()->sessionMode == 0) return;
        player = call.integer(0);
        next = 1;
    }
};
// The functions that set or add a score also take (player, name, score) in a single player game and ignore the player
int32_t nameArgument(const Call& call, const PlayerThen& who) { return owners::game<Ref<Game>>().get()->sessionMode == 0 && call.count() == 3 ? 1 : who.next; }

template <ScoreWork work> void change(Call& call) {
    const PlayerThen who(call);
    const int32_t name = nameArgument(call, who);
    changeScore(work, who.player, Text(call, name), call.integer(name + 1));
}
void addMissionScore(Call& call) {
    const PlayerThen who(call);
    changeScore(ScoreWork::AddMission, who.player, Text(call, who.next), call.integer(who.next + 1));
}
template <ScoreWork work> void ask(Call& call) {
    const PlayerThen who(call);
    call.push(score(work, who.player, Text(call, who.next)));
}
// Scoring_SetActionMedal(name [, on])
template <ScoreWork work> void medal(Call& call) {
    const PlayerThen who(call);
    changeScore(work, who.player, Text(call, who.next), call.boolean(who.next + 1, true));
}
void setMissionCompleted(Call& call) {
    const PlayerThen who(call);
    setCompleted(who.player, call.boolean(who.next, true));
}
void setRankingOf(Call& call) {
    const PlayerThen who(call);
    setRanking(who.player, call.integer(who.next));
}
void forceRefresh(Call& call) { refreshScoreTable(PlayerThen(call).player); }
void getTotalMissionScore(Call& call) {
    const int32_t player = PlayerThen(call).player;
    call.push(player >= 0 && player < kPlayers ? owners::game<Ref<Game>>().get()->scoring->players[player].missionScore : 0);
}
void setFinalFunction(Call& call) { setFinalScoring(Text(call, 0)); }
void runRealPlayTime(Call& call) { call.push(runPlayTime(call.boolean(0))); }
void getRealPlayTime(Call& call) { call.push(owners::game<Ref<Game>>().get()->scoring->playTime); }
// Scoring_ClearPlayerScore(player)
void clearPlayerScore(Call& call) {
    const int32_t player = call.integer(0);
    if (!call.isInteger(0) || player < 0 || player >= kPlayers) return;
    Scoring& scoring = *owners::game<Ref<Game>>().get()->scoring.get();
    ScoreRecord& record = scoring.players[player];
    const int32_t a = record.kept008, b = record.kept250;                    // ? what they are
    clearRecord(&record);
    record.kept008 = a;
    record.kept250 = b;
    scoring.isChanged[player] = 1;
}

// ---- what the player keeps
// SetAchievements([player,] name [, count])
void setAchievements(Call& call) {
    const bool named = call.isInteger(0);
    const int32_t player = named ? call.integer(0) : owners::game<Ref<Game>>().get()->localPlayer, name = named ? 1 : 0;
    grantAward(player, Text(call, name), call.integer(name + 1, 1));
}
// Scoring_GrantBonus(name, name, name, text or number)
void grantBonusOf(Call& call) {
    const Text a(call, 0), b(call, 1), c(call, 2);
    if (call.isString(3)) grantBonus(a, b, c, Text(call, 3));
    else grantBonus(a, b, c, call.integer(3));
}
void isUnlockedOf(Call& call) { call.push(isUnlocked(Text(call, 0))); }

// ---- messages of the end screen. A player on another machine gets his as a message of the session
enum class EndText : int32_t { Condition = 21, Victory = 22, Second = 23 };
void showEndText(const Player& player, int32_t slot, EndText which, const char* text) {
    if (player.isElsewhere != 0) return sendToMachine(player.connection, EndTextMessage(static_cast<int32_t>(which), slot, text));
    if (which == EndText::Condition) setConditionMessage(text);
    else if (which == EndText::Victory) setVictoryMessage(text);
    else setSecondMessage(text);
}
void setConditionMessageOf(Call& call) {
    const PlayerThen who(call);
    if (who.player < 0 || who.player >= kPlayers) return;
    const Player* const player = owners::game<Ref<Game>>().get()->players[who.player].get();
    if (player->connection != 0) showEndText(*player, who.player, EndText::Condition, call.text(who.next));
}
// Scoring_SetVictoryMessage(text, second text)
void setVictoryMessages(Call& call) {
    for (int32_t i = 0; i < kPlayers; ++i) {
        const Player* const player = owners::game<Ref<Game>>().get()->players[i].get();
        if (player->isComputer != 0) continue;
        showEndText(*player, i, EndText::Victory, call.text(0));
        showEndText(*player, i, EndText::Second, call.text(1));
    }
}

// A single-player session must have a score record for its local player.
int checkScorePlayer(uint32_t, int (*known)(uint32_t, uint32_t), char* why, uint32_t size) {
    if (!known || !known(owners::gamePlace(), sizeof(Ref<Game>))) return 1;
    const auto session = owners::game<Ref<Game>>();
    if (!session || !known(session.address, offsetof(Game, sessionMode) + sizeof(int32_t))) return 1;
    if (session->sessionMode != 0) return 1;
    const int32_t player = session->localPlayer;
    if (player >= 0 && player < kPlayers) return 1;
    if (why && size) std::snprintf(why, size, "No score record for local player %d", player);
    return 0;
}
const bool scorePlayerRegistered = [] {
    static FsTwinRow row{game::exe::fn::script::BSP_LuaScoring_GetTotalMissionScore,
        game::native64::kTwinImport | game::native64::kTwinShared, 0, 0, 0,
        "Game", "getTotalMissionScore", "Local player has a score record", nullptr,
        &checkScorePlayer, nullptr, &checkScorePlayer, nullptr};
    game::native64::addTwinRow(&row);
    return true;
}();

const Row kRows[] = {
    ROW(0x8B8640, "Scoring_SetFinalScoringFunctionName", setFinalFunction),
    ROW(0x8B87F0, "Scoring_RealPlayTimeRunning", runRealPlayTime),
    ROW(0x8B8970, "Scoring_GetRealPlayTime", getRealPlayTime),
    ROW(0x8B8AD0, "LuaScoring_SetMissionCompleted", setMissionCompleted),
    ROW(0x8B8CA0, "Scoring_SetRanking", setRankingOf),
    ROW(0x8B8E60, "Scoring_ForceRefreshScoringTable", forceRefresh),
    ROW(0x8B8FF0, "LuaScoring_GetTotalMissionScore", getTotalMissionScore),
    ROW(0x8B95C0, "LuaScoring_AddMissionScore", addMissionScore),
    ROW(0x8B97F0, "LuaScoring_SetMissionMedal", medal<ScoreWork::MissionMedal>),
    ROW(0x8BB530, "Scoring_SetActionMedal", medal<ScoreWork::ActionMedal>),
    ROW(0x8B9A30, "LuaScoring_SetActionScore", change<ScoreWork::SetAction>),
    ROW(0x8B9E90, "Scoring_AddActionScore", change<ScoreWork::AddAction>),
    ROW(0x8B9C90, "Scoring_GetActionScore", ask<ScoreWork::GetAction>),
    ROW(0x8BA0F0, "LuaScoring_SetShipScore", change<ScoreWork::SetShip>),
    ROW(0x8BA550, "Scoring_AddShipScore", change<ScoreWork::AddShip>),
    ROW(0x8BA350, "Scoring_GetShipScore", ask<ScoreWork::GetShip>),
    ROW(0x8BA7B0, "LuaScoring_SetPlaneScore", change<ScoreWork::SetPlane>),
    ROW(0x8BAC10, "Scoring_AddPlaneScore", change<ScoreWork::AddPlane>),
    ROW(0x8BAA10, "Scoring_GetPlaneScore", ask<ScoreWork::GetPlane>),
    ROW(0x8BAE70, "Scoring_SetCommandScore", change<ScoreWork::SetCommand>),
    ROW(0x8BB2D0, "Scoring_AddCommandScore", change<ScoreWork::AddCommand>),
    ROW(0x8BB0D0, "Scoring_GetCommandScore", ask<ScoreWork::GetCommand>),
    ROW(0x8BB770, "ScoringGrantBonus", grantBonusOf),
    ROW(0x8BBC40, "ScoringIsUnlocked", isUnlockedOf),
    ROW(0x8BBE00, "ScoringSetConditionMessage", setConditionMessageOf),
    ROW(0x8BC0C0, "ScoringSetVictoryMessage", setVictoryMessages),
    ROW(0x8BC540, "ScoringClearPlayerScore", clearPlayerScore),
    ROW(0x8BC740, "SetAchievements", setAchievements),
};
}  // namespace
SCRIPT_MODULE(script_scoring, kRows)
}  // namespace script
