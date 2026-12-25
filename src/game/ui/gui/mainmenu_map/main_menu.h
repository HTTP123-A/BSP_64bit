// main_menu.h - end of the main menu screen; what its rows do
#pragma once
#include "../gui_common.h"
#include "mission_map.h"

namespace gui::mainmenu_map {

// ---------------------------------------------------------------- end of the main menu screen

inline void releaseMember(Ptr32<void>* member) {                         // reference count at +4, destructor in the first vtable slot
    void* const object = *member;
    if (object == nullptr) return;
    dropReference(static_cast<Counted*>(object));
    *member = nullptr;
}

struct LibraryString {               // std::string of the game's library
    uint32_t unknown00;
    union {
        char inPlace[16];
        uint32_t text;               // char*, when capacity >= 16
    };
    uint32_t length, capacity;
};
static_assert(offsetof(LibraryString, length) == 0x14 && sizeof(LibraryString) == 0x1C);
inline void destroyString(LibraryString* s) {
    if (s->capacity >= 16) freeMemory(ptr<void>(s->text));
    s->capacity = 15;
    s->length = 0;
    s->inPlace[0] = 0;
}

struct MainMenuObject {              // the whole screen, as its destructor sees it
    uint32_t vtable, unknown04;
    uint32_t listVtable, textVtable; // +08: base classes: listener of the list, listener of texts
    uint8_t unknown010[0x30];
    uint32_t pageVtable;             // +40
    uint8_t unknown044[0x2C];
    AnyVector vectors70[10];         // +70
    uint8_t unknown110[0x24];
    AnyVector mapPoints[5];          // +134
    uint8_t unknown184[0xC0];
    Ptr32<GuiWidget> page244, page248;
    uint8_t unknown24C[0x34];
    uint8_t object280[0x18];
    uint8_t object298[0xC];
    uint8_t object2A4[0x28];
    AnyVector vector2CC, vector2DC;
    uint8_t unknown2EC[4];
    Ptr32<GuiWidget> page2F0;
    uint8_t unknown2F4[0xD0];
    uint8_t listScreen[0x50];        // +3C4 (guess)
    uint8_t textScreen[0x5C];        // +414 (guess)
    Ptr32<GuiWidget> page470;
    uint8_t unknown474[0xC];
    uint32_t texts480;               // +480: a vector of NativeString, its memory
    uint8_t unknown484[0x6C];
    AnyVector texts4F0;              // of NativeString
    uint8_t unknown500[4];
    LibraryString string504, string520;
    uint8_t unknown53C[0x34];
    Ptr32<void> previews[2];         // +570 (guess)
};
static_assert(offsetof(MainMenuObject, vectors70) == 0x70 && offsetof(MainMenuObject, mapPoints) == 0x134 && offsetof(MainMenuObject, page244) == 0x244);
static_assert(offsetof(MainMenuObject, object280) == 0x280 && offsetof(MainMenuObject, object2A4) == 0x2A4 && offsetof(MainMenuObject, vector2DC) == 0x2DC);
static_assert(offsetof(MainMenuObject, listScreen) == 0x3C4 && offsetof(MainMenuObject, textScreen) == 0x414 && offsetof(MainMenuObject, page470) == 0x470);
static_assert(offsetof(MainMenuObject, texts4F0) == 0x4F0 && offsetof(MainMenuObject, string520) == 0x520 && offsetof(MainMenuObject, previews) == 0x570);

inline void __fastcall destructMainMenu(MainMenuObject* self) {
    self->vtable = game::kMainMenuScreenVtable;
    self->listVtable = game::kMainMenuListVtable;
    self->textVtable = game::kMainMenuTextVtable;
    self->pageVtable = game::kMainMenuPageVtable;
    game::debugTextListDestroyRows(self->listScreen);
    game::debugTextListClear(self->textScreen);
    const Ptr32<GuiWidget>* const pages[4] = {&self->page470, &self->page2F0, &self->page244, &self->page248};
    for (const Ptr32<GuiWidget>* page : pages) {
        void* const manager = guiManager();
        game::guiManagerRemoveAndDestroyPage(manager, *page);
    }
    game::mainMenuScreenReleaseMissionPreview(self);
    releaseMember(&self->previews[1]);
    releaseMember(&self->previews[0]);
    destroyString(&self->string520);
    destroyString(&self->string504);
    AnyVector& texts = self->texts4F0;
    if (texts.first != nullptr) {
        game::nativeStringRangeDestroy(texts.first, texts.last, &texts, self);                     // gives the strings back
        freeMemory(texts.first);
    }
    clearVector(texts);
    game::nativeStringVectorResize(&self->texts480, 0);
    game::freeArray(self->texts480);
    game::debugTextListDestruct(self->textScreen);
    game::cheatMenuScreenDestroyMembers(self->listScreen);
    freeVector(self->vector2DC);
    freeVector(self->vector2CC);
    game::closeMissionMapObject(self->object2A4);
    game::closeMissionMapObject(self->object298);
    game::closeMissionMapObject(self->object280);
    game::destroyElements(self->mapPoints, 0x10, 5, game::kDestroyVector);                                      // destroys the five vectors
    for (int32_t k = 9; k >= 0; --k) freeVector(self->vectors70[k]);
    game::textListenerBaseDestroy(&self->textVtable);
    self->listVtable = game::kTacticalLibraryScreenVtable;
    game::frontEndScreenDestruct(self);
}

// ---------------------------------------------------------------- a row of the main menu was chosen

enum MenuState : int32_t {           // page that is open; 4 to 7: the side is a guess (SelectCampaign of 597870: 4 -> group 1, 5 -> 2, 6 -> 3, 7 -> 4)
    kMenuTopLevel = 1, kMenuSinglePlayer = 2, kRetiredPage = 3, kMenuUsCampaign = 4, kMenuJapaneseCampaign = 5,
    kMenuUsExtra = 6, kMenuJapaneseExtra = 7, kMenuSingleMissions = 8, kMenuTacticalLibrary = 11, kMenuOther = 12
};                                   // 8: Challenges (group 0) or, opened from the row "Training" (key 6 in rowOfPage1), Training (group 5), from "Post-War" (key 7) group 6

struct MenuListListener {            // base class of the main menu screen at +8
    uint8_t unknown000[0x54];
    uint8_t flag54;                  // +54
    uint8_t unknown055[0x15B];
    Ptr32<GuiWidget> list;           // +1B0
    uint8_t unknown1B4[0x3A8];
    uint8_t secondSide;              // +55C: the mission is one of the pages 5 and 7
};
static_assert(offsetof(MenuListListener, list) == 0x1B0 && offsetof(MenuListListener, secondSide) == 0x55C);
inline void* screenOf(MenuListListener* self) { return reinterpret_cast<uint8_t*>(self) - 8; }
inline int32_t selectedRow(const MenuListListener* self) { return game::guiListboxGetSelectedData<int32_t>(self->list); }
struct Checkpoint {                  // saved place in a mission
    uint32_t unknown00, unknown04;
    int32_t vehicleClass;            // +8
    NativeString vehicleName;        // +C (guess)
};
static_assert(offsetof(Checkpoint, vehicleName) == 0xC);

inline void raisePrompt(const void* message, uint32_t onAnswer, const NativeString* title, const NativeString& lastText) {
    void* const prompt = game::menuPromptScreenGetSingleton<void*>();
    game::menuPromptScreenRaise(prompt, 5, message, 1, onAnswer, 0, title, 0.0f, 0, lastText, 1);          // lastText by value, the prompt gives it back
}
// "<header><vehicle name><message>": the saved checkpoint cannot be used as it is
template <class STRING> inline void raiseVehiclePrompt(const Checkpoint& checkpoint, const char* header, const NativeString* suffix, const NativeString* title) {
    NativeString lastText;
    game::nativeStringAssign<void*>(&lastText, "");
    STRING start;
    const void* const front = game::nativeStringConstructPrefixedHeader<const void*>(&start, header, &checkpoint.vehicleName);
    STRING message;
    const void* const whole = game::nativeStringConcat<const void*>(front, &message, suffix);
    raisePrompt(whole, game::kMainMenuOnMissionDetailPromptResult, title, lastText);
}

inline void* selectedMissionOf(void* screen) { return game::mainMenuGetSelectedMission<void*>(screen); }
inline void openMission(MenuListListener* self) {
    const int32_t row = selectedRow(self);
    selectedMission() = row;
    global<int32_t>(game::kShownSession) = row;
    self->secondSide = menuState() == kMenuJapaneseCampaign || menuState() == kMenuJapaneseExtra;
    void* const screen = screenOf(self);
    void* checkpoints = playerProfile();
    void* mission = selectedMissionOf(screen);
    if (!game::hasCheckpoint(checkpoints, mission)) {                                              // has a checkpoint (guess)
        self->flag54 = 0;
        game::mainMenuBuildMissionDetailPage(screen);
        return;
    }
    Checkpoint checkpoint;
    checkpoints = playerProfile();
    mission = selectedMissionOf(screen);
    game::profileCheckpointMapGetCopy(checkpoints, &checkpoint, mission);
    checkpoints = playerProfile();
    mission = selectedMissionOf(screen);
    const char* const unusable = "|.\n|globals.continue_without_checkpoint";
    if (!game::playerProfileCheckpointVehicleClassValid(checkpoints, mission)) {
        const CalledString title(""), suffix(unusable);
        raiseVehiclePrompt<CalledString>(checkpoint, "globals.checkpoint_unit_notavailable|.\n|.", &suffix, &title);
    } else if (!game::mainMenuIsVehicleClassUnlocked(screen, static_cast<int32_t>(self->secondSide == 0), checkpoint.vehicleClass)) {
        const CalledString title(""), suffix(unusable);
        raiseVehiclePrompt<CalledString>(checkpoint, "globals.checkpoint_unit_locked|.\n|.", &suffix, &title);
    } else {
        const CalledString title(""), message("globals.checkpoint_available");
        NativeString lastText;
        game::nativeStringAssign<void*>(&lastText, "");
        raisePrompt(&message, game::kMainMenuOnPlayMissionPromptResultThunk, &title, lastText);
    }
    game::frontEndPromptFocusLastNavigation(game::menuPromptScreenGetSingleton<void*>());
    releaseString(checkpoint.vehicleName);
}

// `row` is the key of the row (its valueD8, hints_loading_menu.h kSinglePlayerKeys), not its place in the list.
// Key 6 "Training" (B20.9 trainrow 22/12, CHUA THU trong game) opens the same page 8 as key 4 (Challenges): every exe function of the menu
// treats page 8 alike (A plays at once, B goes back, map widget +320h, list selector 2); which group page 8 lists comes from the key kept in
// rowOfPage1 here: 6 -> group 5 (training ranges), 7 -> group 6 (Post-War Campaign, B20.10 pwrow), else group 0 (last3_list.h SelectCampaign). A new page number would need all those
// functions changed (5993A0, 599DB0, 5966F0, 5987F0 test the numbers 4..8 one by one or as a range).
inline void chooseSinglePlayerRow(MenuListListener* self) {
    const int32_t row = selectedRow(self);
    global<int32_t>(game::kRowOfPage1) = row;
    MenuState page;
    switch (row) {
    case 0: page = kMenuUsCampaign; break;
    case 1: page = kMenuJapaneseCampaign; break;
    case 2: page = kMenuUsExtra; break;
    case 3: page = kMenuJapaneseExtra; break;
    case 4: page = kMenuSingleMissions; break;
    case 5: game::mainMenuRequestSessionStates(); return;
    case 6: page = kMenuSingleMissions; break;
    case 7: page = kMenuSingleMissions; break;                     // B20.10 pwrow: Post-War Campaign (group 6)
    default: return;
    }
    game::mainMenuScreenBuildMissionListPage(screenOf(self), static_cast<int32_t>(page));
}

struct LibraryScreen {               // the screen of the unit library, power-ups and tutorials
    uint8_t unknown00[0x94];
    int32_t view;                    // +94
    int32_t returnState;             // +98 (guess)
    int32_t value9C, valueA0;
    uint8_t flagA4;
};
static_assert(offsetof(LibraryScreen, flagA4) == 0xA4);
inline LibraryScreen* libraryScreen() { return static_cast<LibraryScreen*>(static_cast<void*>(frontEnd()->library)); }
inline void requestInterface(int32_t which) { game::frontEndManagerPushInterfaceRequest(frontEnd(), which, 0); }
inline void openLibrary(int32_t view) {
    constexpr int32_t kInterfaceLibrary = 11;
    requestInterface(kInterfaceLibrary);
    LibraryScreen* const library = libraryScreen();
    library->view = view;
    library->returnState = 99;
}

inline void chooseLibraryRow(MenuListListener* self) {
    const int32_t row = selectedRow(self);
    global<int32_t>(game::kRowOfPage3) = row;
    switch (row) {
    case 0: game::mainMenuOpenTacticalLibrary(screenOf(self)); return;                                           // OpenTacticalLibrary (row "naval academy")
    case 1: {
        LibraryScreen* const library = libraryScreen();
        library->value9C = 0;
        library->valueA0 = 2;
        library->flagA4 = 0;
        openLibrary(2);
        return;
    }
    case 2: openLibrary(1); return;
    case 3: openLibrary(3); return;
    case 4: openLibrary(0); return;
    case 6: requestInterface(8); return;
    default: return;
    }
}

inline void __fastcall onMenuRowChosen(MenuListListener* self, int /*edx*/, uint32_t /*list*/, uint32_t /*row*/) {
    switch (menuState()) {
    case kMenuTopLevel: game::mainMenuActivateTopLevelItem(screenOf(self)); return;
    case kMenuSinglePlayer: chooseSinglePlayerRow(self); return;
    case kRetiredPage: game::mainMenuBuildTopLevelPage(screenOf(self), 1); return;
    case kMenuUsCampaign: case kMenuJapaneseCampaign: case kMenuUsExtra: case kMenuJapaneseExtra: openMission(self); return;
    case kMenuSingleMissions: {
        const int32_t row = selectedRow(self);
        selectedMission() = row;
        global<int32_t>(game::kShownSession) = row;
        game::mainMenuPlaySelectedMission(screenOf(self));
        return;
    }
    case kMenuTacticalLibrary: chooseLibraryRow(self); return;
    case kMenuOther: global<int32_t>(game::kOtherMenuRow) = selectedRow(self); return;
    default: return;
    }
}

}  // namespace gui::mainmenu_map
