// by hand: fix_ai, 15.12.2026; the judge: proven
#include "game_check_multiplayer_player_count_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::mission_game_check_multiplayer_player_count {
namespace {
// are there players enough for the mode? Two in mode 7, else one on each side
bool enoughPlayers(Game* self) {
    s32 first = 0, second = 0;
    if (g_session && g_session->running) {
        for (ParticipantSlot& slot : self->slots) {
            if (!exe::ParticipantSlot_IsActive(&slot)) continue;
            if (slot.side == 0) ++first;
            else if (slot.side == 1) ++second;
        }
    }
    else {
        exe::Game_CountActiveParticipantsBySide(g_game, &first, &second);
    }
    if (exe::Game_GetEffectiveGameMode(g_game) == 7) return first + second > 1;
    return first > 0 && second > 0;
}

// the message "not enough players" for 8 seconds, then the end of the scene
void waitForEnd(Game* self) {
    if (!g_endPlanned) {
        self->field_1EE5 = 1;
        g_endTime = float(g_time + 8.0);
        g_endPlanned = 1;
        return;
    }
    String empty{}, message{};
    exe::NativeString_Assign(&empty, game::exe::var::strings::empty);
    exe::NativeString_Assign(&message, game::exe::var::text::ingame_multi_notenoughplayer);
    exe::NarrativeList_ReplaceAll(self->subtitles, &message, &empty, 0);
    exe::NativeString_DestroyStorage(&message);
    exe::NativeString_DestroyStorage(&empty);
    if (self->sessionMode == 1 && g_time >= g_endTime) {
        exe::Game_EndScene(self, 0);
        g_endPlanned = 0;
    }
}

// reports once that every player of a side has surrendered
void checkSurrender(Game* self) {
    constexpr s32 kNobody = -99;        // no player has this side
    s32 fighting[3] = {kNobody, kNobody, kNobody};
    const s32 count = g_game->mission->playerCount;
    if (count <= 0) return;
    for (s32 i = 0; i < count; ++i) {
        const Player* player = self->players[i].get();
        if (player->unused) continue;
        s32& side = fighting[player->side];
        if (side < 0) side = 0;
        if (!player->surrendered) ++side;
    }
    if (fighting[0] != 0 && fighting[1] != 0) return;
    exe::WarningManager_DispatchSurrenderChannel(self->warningManager, fighting[0] != 0);
    g_surrenderReported = 1;
    exe::MenuPromptScreen_DismissAll(exe::MenuPromptScreen_GetSingleton(0));
}

// 4D87B0
void Game_CheckMultiplayerPlayerCount(Game* self) {
    const s32 sessionMode = self->sessionMode;
    if (!sessionMode || !self->mission || self->state != 13) return;
    if (!self->paused) {
        if (!enoughPlayers(self)) return waitForEnd(self);
        g_endPlanned = 0;
    }
    if (!g_surrenderReported && sessionMode == 1) checkSurrender(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::checkPlayers), "mission_game_check_multiplayer_player_count", "Game_CheckMultiplayerPlayerCount", GAME_MEMBER(Game_CheckMultiplayerPlayerCount)},
};
extern "C" const x32::Fn k3a_004D87B0 = GAME_MEMBER(Game_CheckMultiplayerPlayerCount); extern "C" void k3_004D87B0(x32::Cpu& c) { k3a_004D87B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
