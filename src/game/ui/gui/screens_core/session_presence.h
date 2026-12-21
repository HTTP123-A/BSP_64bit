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

// XenonSystemManager_GetActiveXuid: 64 bits in edx:eax (thiscall<> keeps only eax in x64)
inline uint64_t activeXuid() {
    return game::xenonSystemManagerGetActiveXuid(xenonManager());
}

inline bool menuHasScreen(uint32_t screen) { return game::menuManagerHasScreen(menuManager(), screen, 0); }

// Keep the local presence cache current.
inline void __fastcall updatePresenceContext(Game* self, int /*edx*/) {
    if (!game::xenonSystemManagerHasSelectedUser(xenonManager())) return;
    int64_t scratch[2];
    const int64_t* const ticks = vcall<const int64_t*, 0x20>(global<Ptr32<void>>(game::kClockSource), &scratch);   // counter, frequency
    const float now = secondsOf(ticks);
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

    savedUserLow = userLow;
    savedUserHigh = userHigh;
    savedMission = missionId;
    savedMode = mode;
}

inline void __fastcall acceptInvite(Game*, int) {
    global<uint32_t>(game::kAcceptedInvite) = 0;
    global<int32_t>(game::kRowOfPage2) = 0;
    global<int32_t>(game::kLastTopRow) = 0;
    menuState() = 1;
}

}  // namespace gui::screens_core
