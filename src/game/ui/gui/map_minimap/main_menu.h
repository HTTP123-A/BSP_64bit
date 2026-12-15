// main_menu.h - main menu
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::map_minimap {

// ================================================================ main menu

struct MainMenuScreen {
    uint8_t unknown00[0x64];
    uint32_t value64, value68;
    uint8_t unknown6C[0xA4];
    uint32_t value110;
    uint8_t unknown114[0x7C];
    float value190, value194, value198;
    uint8_t unknown19C[8];
    float value1A4, value1A8, value1AC;
    uint8_t unknown1B0[0x9C];
    Ptr32<GuiWidget> upperText;      // +24C
    uint8_t unknown250[8];
    Ptr32<GuiWidget> middleText;     // +258
    Ptr32<GuiWidget> lowerText;      // +25C
    uint8_t unknown260[0x50];
    float upperGap, lowerGap;        // +2B0: free height between the texts
    uint8_t unknown2B8[0x10];
    uint32_t value2C8;
    uint8_t unknown2CC[0x20];
    uint32_t value2EC;
    uint8_t unknown2F0[0x180];
    Ptr32<GuiWidget> hiddenWidget;   // +470
    uint8_t unknown474[0xF0];
    uint8_t flag564, flag565;
};
static_assert(offsetof(MainMenuScreen, value64) == 0x64 && offsetof(MainMenuScreen, value110) == 0x110 && offsetof(MainMenuScreen, value190) == 0x190);
static_assert(offsetof(MainMenuScreen, value1A4) == 0x1A4 && offsetof(MainMenuScreen, upperText) == 0x24C && offsetof(MainMenuScreen, middleText) == 0x258);
static_assert(offsetof(MainMenuScreen, upperGap) == 0x2B0 && offsetof(MainMenuScreen, value2C8) == 0x2C8 && offsetof(MainMenuScreen, value2EC) == 0x2EC);
static_assert(offsetof(MainMenuScreen, hiddenWidget) == 0x470 && offsetof(MainMenuScreen, flag564) == 0x564);

// free height between the top of one text and the bottom of the one above it
inline float gapBelow(const GuiWidget* above, float belowY, float aboveY) {
    const float distance = belowY - aboveY;
    return distance - textHeight(above);
}

// registers the screen, measures the text gaps, resets the menu state, sets the display mode
inline void __fastcall registerMainMenu(MainMenuScreen* self, int /*edx*/) {
    Vec3 scratchA, scratchB;
    game::frontEndScreenRegister(self);
    vcall<void, 0x14>(self);
    {
        const float below = resolvedPosition(self->middleText, &scratchA)->y;
        const float above = resolvedPosition(self->upperText, &scratchB)->y;
        self->upperGap = gapBelow(self->upperText, below, above);
    }
    {
        const float below = resolvedPosition(self->lowerText, &scratchB)->y;
        const float above = resolvedPosition(self->middleText, &scratchA)->y;
        self->lowerGap = gapBelow(self->middleText, below, above);
    }
    setVisible(self->hiddenWidget, false);
    self->value64 = self->value68 = 0;
    self->value2C8 = self->value2EC = 0;
    self->value190 = 0.2f;
    self->value194 = 0.39f;
    self->value198 = 0.0f;
    self->value1A4 = self->value1A8 = self->value1AC = 0.0f;
    self->value110 = 0;
    self->flag565 = self->flag564 = 0;
    // the display settings: width, height, flag, value, flag (names are guesses)
    game::d3D9RendererChangePresentationMode(global<Ptr32<void>>(game::kRenderDevice), global<uint32_t>(game::kScreenWidth), global<uint32_t>(game::kScreenHeight),
        global<uint8_t>(game::kFullScreen), global<uint32_t>(game::kAntiAliasing),
                             global<uint8_t>(game::kVerticalSync), 1);
}

inline void constructLua(LuaObject* o) { game::luaObjectConstruct(o); }
inline LuaObject* luaField(const LuaObject* table, LuaObject* out, const char* name) { return game::luaObjectGetByName<LuaObject*>(table, out, name); }
inline const char* luaText(const LuaObject* o) { return game::luaObjectGetString(o); }

// may a vehicle class with this UnlockID be used: no id, an empty id, or an id the player's profile has earned
inline bool isUnlockIdSatisfied(const LuaObject* unlockId) {
    if (game::luaObjectIsNil(unlockId)) return true;
    if (!game::luaObjectIsString(unlockId)) return false;              // not a text
    NativeString forCompare, forProfile;
    const NativeString* const id = makeString(&forCompare, luaText(unlockId));
    bool satisfied = game::nativeStringEqualsCStringInsensitive<bool>(id, "");
    if (!satisfied) {
        makeString(&forProfile, luaText(unlockId));
        satisfied = game::profileIsUnlockSatisfied(playerProfile(), &forProfile);
        releaseString(forProfile);
    }
    releaseString(forCompare);
    return satisfied;
}

// the Lua table VehicleClass[classId] has Unlock = true and a satisfied UnlockID; -1 is always allowed
inline bool __stdcall isVehicleClassUnlocked(uint32_t /*unused*/, int32_t classId) {
    if (classId == -1) return true;
    LuaObject globals, classes, unusedObject, entry, temporary, unlockId;
    const LuaObject* const root = game::luaStateOwnerGetGlobals<const LuaObject*>(&theGame()->lua, &globals);
    luaField(root, &classes, "VehicleClass");
    destructLua(&globals);
    constructLua(&unusedObject);
    constructLua(&entry);
    const LuaObject* const found = game::luaObjectGetByIndex<const LuaObject*>(&classes, &temporary, classId);
    game::luaObjectAssign<uint32_t>(&entry, found);
    destructLua(&temporary);
    bool unlocked = false;
    if (game::luaObjectIsTable(&entry)) {                             // a table
        luaField(&entry, &temporary, "Unlock");
        if (game::luaObjectIsBoolean(&temporary) && game::luaObjectGetBoolean(&temporary) == 1) {
            luaField(&entry, &unlockId, "UnlockID");
            unlocked = isUnlockIdSatisfied(&unlockId);
            destructLua(&unlockId);
        }
        destructLua(&temporary);
    }
    destructLua(&entry);
    destructLua(&unusedObject);
    destructLua(&classes);
    return unlocked;
}

// the part of the main menu that owns the text field of a new profile (at +0Ch of the menu screen)
struct NewProfileTextOwner {
    uint8_t unknown00[0x18];
    NativeString text;               // +18
    int32_t cursor;                  // +20
    Ptr32<GuiText> textWidget; // +24
    uint8_t unknown28[0x184];
    Ptr32<GuiWidget> inputWidget;    // +1AC (guess: the widget that takes the pointer while typing)
};
static_assert(offsetof(NewProfileTextOwner, text) == 0x18 && offsetof(NewProfileTextOwner, textWidget) == 0x24 && offsetof(NewProfileTextOwner, inputWidget) == 0x1AC);

// cuts the profile name to 15 letters and shows it with the cursor
inline void __fastcall onNewProfileTextChanged(NewProfileTextOwner* self, int /*edx*/) {
    constexpr int32_t LONGEST_NAME = 15;
    if (self->text.length > static_cast<uint32_t>(LONGEST_NAME)) {
        NativeString cut;
        assignString(&self->text, game::nativeStringSubstring<const NativeString*>(&self->text, &cut, 0, LONGEST_NAME));
        releaseString(cut);
        if (self->cursor > LONGEST_NAME) self->cursor = LONGEST_NAME;
    }
    setText(self->textWidget, &self->text, 0);
    game::guiTextSetCursorMode(self->textWidget, global<uint8_t>(game::kTextCursorOff) == 0 ? 1 : 0);
    game::guiTextPositionCursor(self->textWidget, self->cursor + 1);
}

// opens screen 0Bh for the selected mission and its side
inline void __fastcall openTacticalLibraryWithSelection(MainMenuScreen* self, int /*edx*/) {
    struct LibraryRequest {
        uint8_t unknown00[0x94];
        int32_t page, item;          // +94 (guess)
        uint32_t mission;
        int32_t side;
        uint8_t flagA4;
    };
    static_assert(offsetof(LibraryRequest, page) == 0x94 && offsetof(LibraryRequest, flagA4) == 0xA4);
    const int32_t side = game::missionRecordSideIndex(game::mainMenuGetSelectedMission<const void*>(self));
    const uint32_t mission = game::mainMenuGetSelectedMission<uint32_t>(self);
    LibraryRequest* const request = static_cast<LibraryRequest*>(static_cast<void*>(frontEnd()->library));
    request->mission = mission;
    request->side = side;
    request->flagA4 = 0;
    request->page = 5;
    request->item = 99;
    pushInterfaceRequest(frontEnd(), 0xB, 0);
}

// one prompt for all queued notices ("title|.:" and every notice after a separator), then empties the queue
inline void __cdecl showQueuedNoticePrompt() {
    TextTree* const queue = ptr<TextTree>(game::kQueue);
    if (queue->size == 0) return;
    NativeString message;
    makeString(&message, queue->size == 1 ? "FE.main_uacp" : "FE.main_uacps");
    {
        NativeString separator;
        makeString(&separator, "|.:");
        appendString(&message, &separator);
        releaseString(separator);
    }
    TextIterator it;
    it.tree = queue;
    it.node = queue->head->left;
    while (it.node != queue->head) {
        {
            const TempString separator("\n");                       // one letter
            appendString(&message, &separator);
        }
        appendString(&message, &it.node->key);
        game::nextTextEntry(&it);                                                   // ++it
    }
    game::freeTextEntries(queue, static_cast<TextNode*>(queue->head->parent));        // deletes all nodes
    queue->head->parent = queue->head;
    queue->size = 0;
    queue->head->left = queue->head;
    queue->head->right = queue->head;
    {
        const TempString extraText("");
        NativeString lastText;
        lastText.length = 0;
        lastText.text = nullptr;
        resizeString(&lastText, 0, true);
        if (lastText.text != nullptr) std::memcpy(lastText.text, "", lastText.length + 1);
        raisePrompt(game::menuPromptScreenGetSingleton<void*>(), 2, &message, 2, 0, &extraText, lastText);
    }
    releaseString(message);
}

// operator[] of a map from text (case does not matter) to bool
inline uint8_t* __fastcall findOrInsertText(TextTree* self, int /*edx*/, const NativeString* key) {
    struct Entry {
        NativeString key;
        uint8_t value;
        uint8_t unknown09[3];
    };
    TextNode* node = game::textEntryLowerBound(self, key);
    if (node == self->head || game::nativeStringLessCaseInsensitive(self, key, &node->key)) {
        Entry entry;
        entry.key.length = 0;
        entry.key.text = nullptr;
        assignString(&entry.key, key);
        entry.value = 0;
        TextIterator inserted;
        node = game::insertTextEntry(self, &inserted, self, node, &entry)->node;
        releaseString(entry.key);
    }
    return &node->value;
}

// after a good load: settings, top page, the mission chosen last; after a failed one the text request is ended
inline void __cdecl onProfileLoaded() {
    const Storage* const storage = theStorage();
    if (storage->result != 0) {
        game::mainMenuFinishAsyncTextRequest(frontEnd()->mainMenu, 1);
        return;
    }
    game::settingsApplyAll(ptr<void>(game::kSettings));
    game::mainMenuBuildTopLevelPage(frontEnd()->mainMenu, 1);
    NativeString missionId;
    const NativeString* const lastMission = game::playerProfileCopyMissionId68(playerProfile(), &missionId);
    game::missionTreeSelectById(frontEnd()->missionTree, lastMission);
    releaseString(missionId);
}

// the profile storage: is a profile of this name there
inline bool profileExists(const Storage* storage, const NativeString* name) { return vcall<bool, 0x14>(storage, name); }

// the typed name is confirmed: makes the profile, or says why it cannot be made
inline void __fastcall onNewProfileCommitted(NewProfileTextOwner* self, int /*edx*/) {
    uint8_t* const mainMenu = reinterpret_cast<uint8_t*>(self) - 0xC;
    setText(self->textWidget, "FE.main_newprofile");
    game::guiTextSetCursorMode(self->textWidget, 2);
    game::textEditorSetActive(self, 0, 0);
    vcall<void, 0x60>(self->inputWidget, 1);
    self->inputWidget->flag77 = 0;
    if (self->text.length == 0) return;

    NativeString name;
    name.length = 0;
    name.text = nullptr;
    assignString(&name, &self->text);
    game::nativeStringTrimLeftSet(&name, " ");                          // trims the same letters on the left and on the right
    game::nativeStringTrimRightSet(&name, " ");
    if (name.length == 0) game::nativeStringAssignCString(&name, "globals.newplayer");

    const Storage* const storage = theStorage();
    if (storage->isReady == 0 || profileExists(storage, &name)) {
        game::playerProfileResetToDefaults(playerProfile());
        game::playerProfileSetName(playerProfile(), &name);
        if (global<uint8_t>(game::kGamepadPresent) == 0) game::inputSettingsLoadForCurrentProfile(game::inputSettingsGetSingleton());
        NativeString defaultName;
        makeString(&defaultName, "globals.newplayer");
        const bool writeNow = game::nativeStringNotEqualCaseInsensitive(&name, &defaultName) && storage->isReady != 0 && profileExists(storage, &name);
        releaseString(defaultName);
        if (writeNow) game::playerProfileRequestWrite(playerProfile(), &name, game::kMainMenuOnAsyncTextRequestDone, 0);     // then MainMenu_OnAsyncTextRequestDone
        game::mainMenuBuildTopLevelPage(mainMenu, 0);
    } else {
        NativeString extraText, message, lastText;
        makeString(&extraText, "");
        const bool nameTaken = vcall<bool, 0x18>(storage);
        makeString(&message, nameTaken ? "FE.profile_nameconflict" : "FE_pc.profile_cantcreate");
        makeString(&lastText, "");
        raisePrompt(game::menuPromptScreenGetSingleton<void*>(), 0, &message, 2, game::kMapNoticePromptResult, &extraText, lastText);
        releaseString(message);
        releaseString(extraText);
    }
    releaseString(name);
}

}  // namespace gui::map_minimap
