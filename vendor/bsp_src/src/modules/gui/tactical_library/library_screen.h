// library_screen.h - the library screen
#pragma once
#include "../gui_common.h"
#include "screens.h"

namespace gui::tactical_library {

// ---------------------------------------------------------------- the library screen

inline void __fastcall resetOrderState(TacticalLibraryScreen* self, int /*edx*/) {
    for (int32_t& state : self->orderState) state = 0;
}

// the entry at the carousel's place, which counts from 1
// (the game ends the program for a place outside the list, so the conversion never leaves the range of int)
inline LibraryEntry* __fastcall entryAtPosition(const LibraryView* self, int /*edx*/) {
    const int32_t index = static_cast<int32_t>(self->position) - 1;
    return static_cast<LibraryEntry*>(self->entries.first) + index;
}

// draws a widget as hovered or not;
// also stops the list's scrolling when one of its buttons is told about
inline void __fastcall onWidgetRefresh(void* handler, int /*edx*/, GuiWidget* widget) {
    TacticalLibraryScreen* const self = reinterpret_cast<TacticalLibraryScreen*>(static_cast<uint8_t*>(handler) - offsetof(TacticalLibraryScreen, widgetHandler));
    if (widgetKind(widget) == 3) {
        vcall<void, 0x4C>(widget, widget->hovered ? 0.5f : 1.0f);
        return;
    }
    bool scrolling = false;
    if (widget == self->scrollButtons[1] || widget == self->scrollButtons[0]) {
        game::guiScrollerSetAutoScroll(self->scroller, 0, 0.0f, 0);
        scrolling = true;
    } else if (widget == self->scrollThumb) {
        game::guiScrollerEndThumbDrag(self->scroller);
        scrolling = true;
    }
    bool frozen = false;                                            // keeps its look
    if (widget == self->buttons[0] || widget == self->buttons[1]) {
        frozen = widgetState(widget) == 3;
    } else {
        for (int32_t i = 0; i < 40; ++i) {
            if (widget != self->orderWidgets[0][i] && widget != self->orderWidgets[1][i]) continue;
            frozen = widgetKind(widget) != 6 || widgetState(widget) >= 3;
            break;
        }
    }
    if (frozen && !scrolling) return;
    if (widgetKind(widget) == 6) vcall<void, 0x88>(widget, widget->hovered != 0, 0, 1.0f);
    else if (widgetKind(widget) == 0x12) vcall<void, 0x84>(widget, widget->hovered != 0);
}

// capital and small letters are the same; nullptr when there is none
inline LibraryEntry* __fastcall findEntryByName(TacticalLibraryScreen* self, int /*edx*/, const NativeString* name) {
    for (uint32_t i = 0; i < self->entries.size(); ++i) {
        const NativeString& entryName = self->entries.first[i].name;
        if (entryName.length != name->length) continue;
        if (entryName.length == 0 || game::stricmp(static_cast<char*>(entryName.text), static_cast<char*>(name->text)) == 0)
            return self->entries.first + i;
    }
    return nullptr;
}

// despite its name it unlocks: when the chosen entry allows it, the session is told
// which vehicle class the player takes; false = not allowed
inline bool __fastcall unlockChosenEntry(TacticalLibraryScreen* self, int /*edx*/) {
    const LibraryEntry& entry = self->view.entries.first[self->view.index];
    if (entry.canUnlock == 0) return false;
    self->unlockNumber = entry.number;
    const NativeString* const rowName = widgetName(selectedRow(self->listbox));
    game::textToLong<int32_t>(textOf(rowName));                     // atol: the game only checks that a group has this number, then takes the first one
    const ClassGroup& group = self->unlockGroups.first[0];
    game::sessionSendPlayerUnlockUnit(self, group.classes.first[self->view.index], self->orderState[0]);
    return true;
}

// operator=
inline LibraryEntry* __fastcall assignEntry(LibraryEntry* self, int /*edx*/, const LibraryEntry* other) {
    assignCounted(&self->picture, other->picture);
    for (int i = 0; i < 4; ++i) self->pictureArea[i] = other->pictureArea[i];
    assignCounted(&self->secondPicture, other->secondPicture);
    for (int i = 0; i < 4; ++i) self->secondArea[i] = other->secondArea[i];
    copyString(&self->name, &other->name);
    copyString(&self->text30, &other->text30);
    copyString(&self->text38, &other->text38);
    self->side = other->side;
    self->flag44 = other->flag44;
    self->locked = other->locked;
    self->canUnlock = other->canUnlock;
    self->number = other->number;
    copyString(&self->text4C, &other->text4C);
    copyString(&self->text54, &other->text54);
    copyString(&self->text5C, &other->text5C);
    copyString(&self->text64, &other->text64);
    return self;
}

// path += name
inline void appendText(NativeString* path, const NativeString& name) {
    if (name.length == 0) return;
    const uint32_t before = path->length;
    resizeString(path, before + name.length, true);
    std::memcpy(static_cast<char*>(path->text) + before, name.text, name.length);
}

// "movies/" + the file of the chosen entry, unless it is locked or a movie runs
inline void __fastcall playEntryMovie(TacticalLibraryScreen* self, int /*edx*/) {
    if (game::moviePlayerIsPlaying(moviePlayer())) return;
    if (self->view.entries.first[self->view.index].locked != 0) return;
    CalledString path("movies/");
    {
        const CalledString file(ptr<const Ptr32<const char>>(game::kFile)[self->view.index]);
        appendText(&path, file);
    }
    game::moviePlayerPlay(moviePlayer(), &path, 1, -5000.0f, 0);
    game::moviePlayerSetCompletion(moviePlayer(), game::kTacticalLibraryStopMovie);              // when it ends: TacticalLibrary_StopMovie
    game::soundStreamRequestFade(frontEnd()->music);     // the music fades
}

// the bar at the bottom: five times key, its text and where it stands (0, 1, 2: left, middle, right is a guess)
inline void rebuildCommandBar(int32_t key0, const NativeString* text0, int32_t key1, const NativeString* text1, int32_t key2, const NativeString* text2,
                              int32_t key3, const NativeString* text3, int32_t key4, const NativeString* text4) {
    game::mainMenuCommandBarRebuild(global<Ptr32<void>>(game::kCommandBar), key0, text0, 0, key1, text1, 1, key2, text2, 1, key3, text3, 1, key4, text4, 2);
}
enum CommandKey : int32_t {          // names after the texts beside them
    KeyNone = 0, KeyContinue = -0x5E, KeyBack = -0x5D, KeySwitchView = -0x59, KeyChange = -0x51, KeyScrollMenu = -0x4E, KeyNavigate = -0x4D
};

// buttons and title of the page "order of battle"
inline void __fastcall showOrderOfBattlePage(TacticalLibraryScreen* self, int /*edx*/) {
    if (self->page != 5) return;
    const GuiWidget* const row = selectedRow(self->listbox);
    if (row == nullptr) return;
    const int32_t side = game::textToLong<int32_t>(textOf(widgetName(row)));        // atol: the row is named after its number
    const int32_t classCount = static_cast<int32_t>(groupAt(&self->battleSides, side)->classes.size());
    const bool canChange = groupAt(&self->battleSides, side)->canChange != 0;
    CalledString switchView("globals.3dview");
    int32_t changeKey = KeyNone;
    CalledString change("");
    if (self->viewMode == 1) switchView.assign("globals.2dview");
    if (classCount > 0 && canChange) {
        changeKey = KeyChange;
        change.assign("globals.change");
    }
    {
        const CalledString back("globals.back"), navigate("globals.navigate"), goOn("globals.continue");
        rebuildCommandBar(KeyContinue, &goOn, KeySwitchView, &switchView, KeyNavigate, &navigate, changeKey, &change, KeyBack, &back);
    }
    const CalledString title("FE.taclib_orderofbattle_title");
    game::frontEndFrameSelect(ptr<void>(0xFFFFFFFF), 0, 0, &title);
}

}  // namespace gui::tactical_library
