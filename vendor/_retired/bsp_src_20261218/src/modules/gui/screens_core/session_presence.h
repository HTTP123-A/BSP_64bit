// session_presence.h - session and presence
#pragma once
#include "../gui_common.h"
#include "front_end_screens.h"

namespace gui::screens_core {

// ---------------------------------------------------------------- session and presence
struct SessionMessage {
    uint32_t vtable;
    int32_t value04;
    uint32_t unknown08[2];
    uint8_t kind;                    // +10
    uint8_t unknown11[3];
    uint32_t sender;                 // +14
};
static_assert(sizeof(SessionMessage) == 0x18);

// "press a button" screen: any new button press starts the mission; a host without other
// players, or with value624 set, sends message 0xC and starts at once
inline void __fastcall updateDeviceWaitScreen(Game* self, int /*edx*/) {
    if (self->session.role == 0 || self->paused != 0) {
        uint8_t* const devices = inputBackend();
        const uint8_t down = game::inputDeviceTableAnyDynamicDeviceButtonDown(devices);
        uint8_t& wasDown = devices[0xDD];
        const bool newPress = wasDown == 0 && down != 0;
        wasDown = down;
        if (!newPress) return;
        if (promptIsOpen()) return;
        if (static_cast<const uint8_t*>(xenonManager())[0x3E8] != 0) return;
        game::inputManagerUpdate(inputManager(), 0.0f);
    } else {
        if (self->session.role != 1) return;
        int32_t present = 0;
        for (const Player* const player : theGame()->players) {
            if (player->computer == 0 && player->flag0E == 0) ++present;
        }
        if (present >= 1 && self->value624 == 0) return;
        SessionMessage message;
        game::sessionMessageConstructBase(&message, 0xC);
        message.value04 = 1;
        message.vtable = game::kGameUpdateDeviceWaitScreenVtable;
        Session* const session = &self->session;
        game::sessionSend(session, &message, 0);
        void* transport = session->transport;
        if (transport == nullptr) transport = session->fallbackTransport;
        game::sessionTransportFlushPeerBuffers(transport);
    }
    game::gameEnterMissionState(self);
}

// XUserSetContext(slot, context, value) and XUserSetContextEx(.., overlapped) of Games for Windows Live; the slot is asked for at every call
inline void setUserContext(uint32_t context, uint32_t value) { game::setUserContext(activeUserSlot(), context, value); }
inline void setUserContextEx(uint32_t context, uint32_t value) { game::setUserContextEx(activeUserSlot(), context, value, 0); }
constexpr uint32_t kContextPresence = 0x8001;

// XenonSystemManager_GetActiveXuid: 64 bits in edx:eax (thiscall<> keeps only eax in x64)
inline uint64_t activeXuid() {
    return game::xenonSystemManagerGetActiveXuid(xenonManager());
}

inline bool menuHasScreen(uint32_t screen) { return game::menuManagerHasScreen(menuManager(), screen, 0); }

// what the other players read: 1 = other, 2 = pause, 3 to 5 = the kinds of missions, 6 = waiting room
inline uint32_t activityNumber(const Game* self, uint32_t campaign, bool paused) {
    if (campaign >= 1 && campaign <= 3) return campaign + 2;
    if (campaign != 4) return 1;
    if (paused) return 2;
    return self->state == 8 && menuManager() != nullptr && menuHasScreen(0x14) ? 6 : 1;
}

// tells Live every 3 seconds, or at a change, what the player is doing
inline void __fastcall updatePresenceContext(Game* self, int /*edx*/) {
    if (!game::xenonSystemManagerHasSelectedUser(xenonManager())) return;
    int64_t scratch[2];
    const int64_t* const ticks = vcall<const int64_t*, 0x20>(global<Ptr32<void>>(game::kClockSource), &scratch);   // counter, frequency
    const float now = secondsOf(ticks);
    const bool inSession = theGame()->session.role != 0;
    const bool paused = theGame()->paused != 0;

    float& lastUpdate = global<float>(game::kLastUpdate);
    uint8_t& firstUpdate = global<uint8_t>(game::kFirstUpdate);
    if (firstUpdate != 0) lastUpdate = now;
    firstUpdate = 0;
    bool due = false;
    if (now - lastUpdate > 3.0f) {
        due = true;
        lastUpdate = now;
    }
    bool inLobby = false;
    if (menuManager() != nullptr && self->state == 8) inLobby = menuHasScreen(0x14) && !paused;
    const bool inMenus = self->state != 0xD && !inLobby;
    const World* const mission = self->mission;
    if (mission == nullptr || inMenus) {
        if (due) setUserContext(kContextPresence, 5);
        return;
    }

    bool changed = self->presenceDirty != 0 || due;
    self->presenceDirty = 0;
    const uint32_t missionId = mission->missionId;
    const Game* const game = theGame();
    uint32_t mode = game->gameMode;
    if (game->oneSlotAlways == 0 && game->session.role == 0 && mode != 9) mode = 8;
    uint32_t& savedMode = global<uint32_t>(game::kSavedMode);
    uint32_t& savedMission = global<uint32_t>(game::kSavedMission);
    uint32_t& savedUserLow = global<uint32_t>(game::kSavedUserLow);
    uint32_t& savedUserHigh = global<uint32_t>(game::kSavedUserHigh);
    const uint64_t user = activeXuid();
    const uint32_t userLow = static_cast<uint32_t>(user), userHigh = static_cast<uint32_t>(user >> 32);
    if (savedUserLow != userLow || savedUserHigh != userHigh) changed = true;
    if (savedMission != missionId) changed = true;
    if (savedMode == mode && !changed) return;

    const uint32_t campaign = game::gameGetMissionCampaignKind(self);
    const uint32_t modeText = mode >= 4 && mode <= 7 ? mode - 3 : 0;
    setUserContextEx(0, activityNumber(self, campaign, paused));
    setUserContextEx(1, campaign == 1 || campaign == 2 ? 0 : missionId);
    setUserContextEx(0xF, modeText);
    setUserContextEx(kContextPresence, inSession ? 3 : 2);
    savedUserLow = userLow;
    savedUserHigh = userHigh;
    savedMission = missionId;
    savedMode = mode;
}

// an invitation was accepted: joins it when it is for the active user,
// otherwise back to the title screen
inline void __fastcall acceptInvite(Game* self, int /*edx*/) {
    void* const firstManager = xenonManager();
    Game* const game = theGame();
    if (game::xenonSystemManagerHasSelectedUser(firstManager)) setUserContext(kContextPresence, 4);
    game->presenceDirty = 1;
    if (self->paused != 0) self->paused = 0;
    void* const manager = xenonManager();
    const uint32_t invite = game::xenonSystemManagerGetAcceptedInviteInfo(manager);
    global<uint32_t>(game::kAcceptedInvite) = invite;
    if (global<uint32_t>(game::kFrontEndManagers) != 0) {
        const uint32_t invited = game::xenonSystemManagerFindSlotForInvitee(manager);
        if (invited == game::xenonSystemManagerGetActiveUserSlot<uint32_t>(manager)) {
            const Ptr32<void>& moviePlayer = global<Ptr32<void>>(game::kMoviePlayer);
            if (moviePlayer != nullptr && game::moviePlayerIsPlaying(moviePlayer)) game::moviePlayerStop(moviePlayer);   // stop a playing movie
            game::multiMenuPopRequestInterfaceUpTo(menuManager(), 0xF);
            game::gameAcceptPendingInvite();
            game::gameRaiseMultiplayerMenu(self);
            return;
        }
    }
    if (self->state != 2) game::gameRequestReturnToTitle(self);
}

}  // namespace gui::screens_core
