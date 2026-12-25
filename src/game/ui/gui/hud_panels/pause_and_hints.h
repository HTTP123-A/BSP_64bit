// pause_and_hints.h - pause menu of a session, hints for the class of the unit, sign-in
#pragma once
#include "../gui_common.h"
#include "edge_counter.h"

namespace gui::hud_panels {

// ================================================================ pause menu of a session
struct PauseMultiScreen {
    uint8_t unknown00[8];
    uint32_t listener;               // +08
    uint32_t unknown0C;
    Ptr32<GuiWidget> page;           // +10
    Ptr32<GuiWidget> left, right;    // +14: arrows beside the ready line
    uint8_t flag1C;
    uint8_t unknown1D[3];
    Ptr32<GuiWidget> list;           // +20
    float timer;                     // +24
};
static_assert(offsetof(PauseMultiScreen, list) == 0x20 && offsetof(PauseMultiScreen, timer) == 0x24);

inline void __fastcall enterPauseMulti(PauseMultiScreen* self) {
    {
        const CalledString title(theGame()->paused != 0 ? "ingame.paused" : "ingame.pause_multi_title");
        game::frontEndFrameSelect(nullptr, 0, 0, static_cast<const NativeString*>(&title));
    }
    findChild(&self->list, self->page, "Main_Listbox");
    findChild(&self->left, self->list, "felki_bal_Icon");
    findChild(&self->right, self->list, "felki_jobb_Icon");
    setVisible(self->left, 0);
    setVisible(self->right, 0);
    game::guiListboxSetListener(static_cast<GuiWidget*>(self->list), &self->listener);
    setEnabled(self->list, 1);
    self->flag1C = 0;

    uint8_t* const rowIsThere = ptr<uint8_t>(game::kOptionRowIsThere);                                    // the lines of the menu
    const bool paused = theGame()->paused != 0;
    rowIsThere[0] = 1;
    rowIsThere[1] = 0;
    rowIsThere[2] = rowIsThere[3] = rowIsThere[4] = 1;
    rowIsThere[5] = !paused && theGame()->players[theGame()->localPlayer]->flag1B == 0;
    rowIsThere[6] = !paused && rowIsThere[5] == 0;
    rowIsThere[7] = rowIsThere[8] = 1;
    game::hudPauseMultiScreenBuildMenuRows(static_cast<GuiWidget*>(self->list), 0);

    int32_t row = 0;                                                                       // the ready line comes after the first two
    for (int32_t i = 0; i < 2; ++i) if (rowIsThere[i] != 0) ++row;
    const auto rowText = [self, row] { return game::listRowWidget<GuiWidget*>(static_cast<GuiWidget*>(self->list), row); };
    const float aside = textWidth(rowText()) * 0.5f + 0.015f;
    Vec3 scratch;
    const Vec3* place = resolvedPosition(rowText(), &scratch);
    const Vec3 leftPlace = {place->x - aside, static_cast<float>(place->y - 0.001f), static_cast<float>(place->z - 0.0)};
    setResolvedPosition(self->left, &leftPlace);
    place = resolvedPosition(rowText(), &scratch);
    const Vec3 rightPlace = {place->x + aside, static_cast<float>(place->y - 0.001f), static_cast<float>(place->z + 0.0)};
    setResolvedPosition(self->right, &rightPlace);
    self->timer = 0.1f;
}

// ================================================================ hints for the class of the controlled unit
struct ClassHintTracker {
    uint8_t unknown00[0x18];
    int32_t lastClass;               // +18
    uint8_t unknown1C[0x44];
    NativeString activeHint;         // +60
};
static_assert(offsetof(ClassHintTracker, lastClass) == 0x18 && offsetof(ClassHintTracker, activeHint) == 0x60);

inline bool isListed(const char* hint) {                                                      // the player has read it already
    const CalledString name(hint);
    return game::awardTrackerStoredHintListContains(playerProfile(), static_cast<const NativeString*>(&name));
}
inline int32_t unitClass() { return vcall<int32_t, 0>(&controlledUnit()->classObject); }
inline const char* hintOfClass(int32_t unitClassNumber) {
    switch (unitClassNumber) {
    case 0: return "MOTHERSHIP";
    case 1: return "DESTROYER";
    case 2: return "PT";
    case 0xD: return "SUBMARINE";
    case 3: return "BATTLESHIP";
    case 4: return "CRUISER";
    case 5: return "TROOP_TRANSPORT";
    case 6: return "LST";
    case 7: {
        const auto ammunition = [] { return game::planeSquadronAmmoType(controlledUnit()); };
        if (ammunition() == 5) return "PARATROOPER";
        return ammunition() == 6 ? "OHKA_PAYLOAD" : "LEVELBOMBER";
    }
    case 8: return "DIVEBOMBER";
    case 9: return "TORPEDOBOMBER";
    case 0xA: return "FIGHTER";
    case 0xB: return "RECONPLANE";
    case 0xC: return controlledUnit()->leader()->vehicleClass->isOhka != 0 ? "OHKA" : "KAMIKAZE";
    case 0xF: return "COMMANDBUILDING";
    default: return nullptr;
    }
}

// first the basics of ship, submarine or plane, then the class
inline void __fastcall updateClassHints(ClassHintTracker* self) {
    if (gameMode() == 9 || game::awardHintIsActive(inGame()->hint) || controlledUnit() == nullptr) return;
    if (self->lastClass == unitClass()) return;
    if (isKind(controlledUnit(), kSquadron) && inGame()->squadron->isRunning == 0) return;
    if (isKind(controlledUnit(), kShip) && inGame()->ship->isRunning == 0) return;

    const char* basics = nullptr;
    if (isKind(controlledUnit(), kSubmarine)) basics = "BASICSUB";
    else if (isKind(controlledUnit(), kPlane) || isKind(controlledUnit(), kSquadron)) basics = "BASICPLANE";
    else if (isKind(controlledUnit(), kShip)) basics = "BASICSHIP";
    if (basics != nullptr && !isListed(basics)) {
        const CalledString name(basics);
        triggerHint(self, &name, 0);
        return;
    }
    {
        const CalledString none("");
        if (game::nativeStringNotEqualCaseInsensitive(&self->activeHint, static_cast<const NativeString*>(&none))
            && game::awardTrackerIsActiveHintBlocking(self, static_cast<const NativeString*>(&self->activeHint))) return;
    }
    CalledString name;
    self->lastClass = unitClass();
    if (const char* const hint = hintOfClass(self->lastClass)) {
        game::nativeStringAssignCString(&name, hint);
        triggerHint(self, &name, 0);
    }
}

// ================================================================ sign-in at the first screen

// the profile of the player who signed in is read, or written when there is none
inline void __cdecl applySignIn() {
    Profile* const profile = playerProfile();
    void* const system = global<Ptr32<void>>(game::kUsers);                                    // XenonSystemManager
    game::playerProfileResetToDefaults(profile);
    game::profileManagerRefreshCheckpointState(game::profileManagerGetSingleton());
    CalledString name;
    game::nativeStringAssign<void*>(static_cast<NativeString*>(&name), game::xenonSystemManagerGetSelectedUsername(system));
    game::playerProfileSetName(profile, static_cast<const NativeString*>(&name));
    game::playerProfileSetDisplayName(profile, static_cast<const NativeString*>(&name));
    const uint64_t player = game::xenonSystemManagerGetActiveXuid(system);
    profile->userLow = static_cast<uint32_t>(player);
    profile->userHigh = static_cast<uint32_t>(player >> 32);
    Storage* const storage = theStorage();
    game::storageOperationResetAvailability(storage);
    const uint64_t online = game::xenonSystemManagerGetOnlineXuid(system);
    char digits[128];
    game::sprintf(static_cast<char*>(digits), "%llx", static_cast<uint32_t>(online), static_cast<uint32_t>(online >> 32));
    const TempString file(digits);
    const NativeString* const fileName = &file;
    if (storage->isReady == 0) {
        game::playerProfileCommitContentState(profile);
        if (theStorage()->result == 0) {
            game::menuPromptScreenDismissAll(promptScreen());
            game::titleScreenSkip();
        }
        return;
    }
    if (vcall<bool, 0x1C>(storage, fileName, 1)) {
        {
            const CalledString title(""), message("globals.saving_xbox");
            NativeString none;
            game::nativeStringAssign<void*>(&none, "");
            raisePrompt(promptScreen(), 0, &message, 3, 0, &title, none);
        }
        game::playerProfileRequestRead(profile, fileName, game::kPressStartScreenOnStorageComplete);
    } else {                                                             // memreview: the exe asked first for 1 MB of room (table +14); without it nothing was read, written or said,
                                                                         // and the title screen waited for ever. A save that fails says so, then the title goes on
        game::inputSettingsLoadForCurrentProfile(game::inputSettingsGetSingleton());
        vcall<void, 0xC>(inputBackend());
        game::settingsSetXboxCompatibilityMode(ptr<void>(game::kSettings), vcall<uint32_t, 8>(inputBackend()));
        game::playerProfileRequestWrite(profile, fileName, game::kPressStartScreenOnStorageComplete, 0);
    }
    game::playerProfileCommitContentState(profile);
    game::inputConfigurationLoad(&theGame()->inputConfiguration);
}

}  // namespace gui::hud_panels
