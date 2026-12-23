// options_menu.h - options menu
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::pause_options {

// ---- options menu ----------------------------------------------------------------------------------------------------------------------------

struct ContentEntry {                // one downloadable content package
    NativeString name;
    uint8_t unknown08[0xA];
    uint8_t flag12;                  // +12: passed on to the row
    uint8_t unknown13[5];
};
static_assert(sizeof(ContentEntry) == 0x18 && offsetof(ContentEntry, flag12) == 0x12);
struct ContentManager { uint32_t unknown00; Ptr32<ContentEntry> entries; };

struct NameArray { Ptr32<NativeString> data; int32_t size, capacity; };

enum OptionsPage : int32_t { kPageGame = 0, kPageLanguage = 1, kPageAudio = 2, kPageVideo = 3, kPageController = 4, kPageContent = 7 };   // 4 and 7: guesses

struct OptionsScreen {
    uint32_t vtable, unknown04;
    uint32_t listListener;           // +08: base class told about the lists
    uint32_t widgetListener;         // +0C: base class told about the widgets
    uint8_t unknown10[0x6C];
    Ptr32<GuiWidget> children[2];    // +7C
    Ptr32<GuiListbox> listB;         // +84
    Ptr32<GuiListbox> list;          // +88: the rows of the open page
    uint8_t unknown8C[0x14];
    Ptr32<GuiWidget> effectsTest;    // +A0: shown on the row of the effects volume
    Ptr32<GuiWidget> speechTest;     // +A4: shown on the row of the speech volume
    uint8_t unknownA8[0xC8];
    NameArray disabledContent;       // +170
    NameArray lockedContent;         // +17C (guess)
};
static_assert(offsetof(OptionsScreen, children) == 0x7C && offsetof(OptionsScreen, list) == 0x88 && offsetof(OptionsScreen, effectsTest) == 0xA0);
static_assert(offsetof(OptionsScreen, disabledContent) == 0x170 && offsetof(OptionsScreen, lockedContent) == 0x17C);

// takes two strings by value (copies them and gives the originals back)
inline OptionRow* __fastcall constructOptionRow(OptionRow* self, int /*edx*/, uint32_t labelLength, char* labelText, uint32_t valueLength, char* valueText) {
    const NativeString label = {labelLength, labelText}, value = {valueLength, valueText};
    self->label.length = 0;
    self->label.text = nullptr;
    self->value.length = 0;
    self->value.text = nullptr;
    assignString(&self->label, &label);
    assignString(&self->value, &value);
    releaseString(label);
    releaseString(value);
    return self;
}

inline OptionRow* __fastcall copyConstructOptionRow(OptionRow* self, int /*edx*/, const OptionRow* other) {
    copyConstructString(&self->label, &other->label);
    copyConstructString(&self->value, &other->value);
    return self;
}

// the help text of one row, taken from the page's table of texts
inline void showRowHelp(NativeString* help, uint32_t textTable, int32_t row) {
    setHelpLine(game::optionsScreenRowLabelAt(help, textTable, row));
}
inline void destroyString(NativeString* s) { releaseString(*s); }

// help tables of options pages the game does not have (x64 menu/options/video_page.cpp: 8 Graphics and effects, 9 Realism): guest address of a
// table of text pointers, one per row; 0 = none. The same inline variable is declared word for word in video_page.cpp.
inline uint32_t g_extraHelpTables[16] = {};

// another row is selected: its help text, and the test buttons of the volumes.
// self = the base class at +08h
inline void __fastcall onOptionsListActivate(uint32_t* self, int /*edx*/, uint32_t /*not used*/, const GuiListbox* list) {
    const OptionsScreen* const screen = reinterpret_cast<const OptionsScreen*>(reinterpret_cast<const uint8_t*>(self) - offsetof(OptionsScreen, listListener));
    game::guiListboxClearOtherTwo(list, addressOf(static_cast<GuiListbox*>(screen->listB)), static_cast<GuiListbox*>(screen->list));
    const int32_t row = game::guiListboxGetSelectedIndex(list);
    NativeString help;
    switch (global<int32_t>(game::kOptionsPage)) {
    case kPageGame:
        showRowHelp(&help, game::kGamePageHelp, row);
        releaseString(help);
        break;
    case kPageController:
        showRowHelp(&help, game::kControllerPageHelp, row);
        releaseString(help);
        break;
    case kPageContent: {
        const CalledString noHelp("");
        setHelpLine(&noHelp);
        break;
    }
    case kPageAudio:
        showRowHelp(&help, game::kAudioPageHelp, row);
        releaseString(help);
        if (row == 2) setVisible(screen->speechTest, 1);
        else if (row == 3) setVisible(screen->effectsTest, 1);
        else {
            setVisible(screen->speechTest, 0);
            setVisible(screen->effectsTest, 0);
        }
        break;
    case kPageVideo:
        showRowHelp(&help, game::kVideoPageHelp, row);
        destroyString(&help);
        break;
    case kPageLanguage:
        showRowHelp(&help, game::kLanguagePageHelp, row);
        destroyString(&help);
        break;
    default: {
        const int32_t page = global<int32_t>(game::kOptionsPage);
        if (page >= 0 && page < 16 && g_extraHelpTables[page]) {
            showRowHelp(&help, g_extraHelpTables[page], row);
            destroyString(&help);
            break;
        }
        game::nativeStringAssign<void*>(&help, "");
        setHelpLine(&help);
        destroyString(&help);
    }
    }
}

// the text of the value in one row of the list
inline void __fastcall setRowValueText(OptionsScreen* self, int /*edx*/, int32_t row, const NativeString* text) {
    const TempString name("var_Text");
    const GuiWidget* const rowWidget = game::listRowWidget<const GuiWidget*>(self->list, row);
    setText(findChild(rowWidget, &name), text);
}

inline bool contains(const NameArray& names, uint32_t entryOffset) {
    for (int32_t i = 0; i < names.size; ++i) {
        const uint32_t entries = addressOf(static_cast<ContentEntry*>(global<Ptr32<ContentManager>>(game::kOnlineEntry)->entries));
        if (sameName(names.data[i], ptr<const ContentEntry>(entries + entryOffset)->name)) return true;
    }
    return false;
}

// "enabled" / "disabled" behind every content package
inline void __fastcall refreshContentRows(OptionsScreen* self) {
    const Ptr32<const char>* const stateTexts = ptr<const Ptr32<const char>>(game::kStateTexts);      // "FE.opt_disabled", "FE.opt_enabled"
    for (int32_t row = 0; row < self->list->rowCount; ++row) {
        const uint32_t entryOffset = static_cast<uint32_t>(row) * sizeof(ContentEntry);
        const bool enabled = !contains(self->disabledContent, entryOffset);
        const bool locked = contains(self->lockedContent, entryOffset);
        const TempString state(stateTexts[enabled ? 1 : 0]);
        const ContentEntry* const entry = global<Ptr32<ContentManager>>(game::kOnlineEntry)->entries + row;
        game::optionsScreenSetRowValueText(self, row, static_cast<const NativeString*>(&state), static_cast<uint32_t>(locked), static_cast<uint32_t>(entry->flag12));
    }
}

// a click on a slider selects its row and moves the value. self = the base class at +0Ch
inline void __fastcall onSliderEvent(uint32_t* self, int /*edx*/, const GuiWidget* widget) {
    const OptionsScreen* const screen = reinterpret_cast<const OptionsScreen*>(reinterpret_cast<const uint8_t*>(self) - offsetof(OptionsScreen, widgetListener));
    if (widgetKind(widget) != kKindSliderButton || widget->valueD8 == 1) return;
    const int32_t step = game::controlBindingScreenSliderValueFromRow(widget);
    if (step == 0) return;
    game::guiListboxSelectRow(screen->list, static_cast<GuiWidget*>(widget->parent));
    game::optionsScreenAdjustFocusedValue(screen, step);
}

// the settings of the options menu: only what lies between the listed gaps is known
struct OptionsSettings {
    uint32_t vtable;
    uint8_t plainValues[0x94];       // +04: numbers, floats and switches with gaps between them, see kPlainValues
    uint8_t namesA[0xC], namesB[0xC];     // +98, +A4: std::vector of strings
    uint8_t switches[3];             // +B0
    uint8_t unknownB3;
    NativeString text;               // +B4
};
static_assert(offsetof(OptionsSettings, namesA) == 0x98 && offsetof(OptionsSettings, switches) == 0xB0 && offsetof(OptionsSettings, text) == 0xB4);

// the members between +04 and +96 as {first byte, bytes}; the holes are the compiler's filling and are not copied
struct MemberRange { uint8_t offset, size; };
inline constexpr MemberRange kPlainValues[] = {
    {0x04, 6}, {0x0C, 5}, {0x14, 11}, {0x20, 5}, {0x28, 17}, {0x3C, 17}, {0x50, 17}, {0x64, 9}, {0x70, 5}, {0x78, 5}, {0x80, 7}, {0x88, 6}, {0x90, 6}};

inline OptionsSettings* __fastcall assignOptionsSettings(OptionsSettings* self, int /*edx*/, const OptionsSettings* other) {
    for (const MemberRange& r : kPlainValues) std::memcpy(reinterpret_cast<uint8_t*>(self) + r.offset, reinterpret_cast<const uint8_t*>(other) + r.offset, r.size);
    game::nativeStringVectorCopyContents(self->namesA, static_cast<const uint8_t*>(other->namesA));
    game::nativeStringVectorCopyContents(self->namesB, static_cast<const uint8_t*>(other->namesB));
    self->switches[0] = other->switches[0];
    self->switches[1] = other->switches[1];
    self->switches[2] = other->switches[2];
    assignString(&self->text, &other->text);
    return self;
}

inline void __fastcall collectOptionsChildren(OptionsScreen* self, int /*edx*/, void* collector) {
    game::collectChildren(collector, &self->children[0]);
    game::collectChildren(collector, &self->children[1]);
}

// helpers of std::vector<OptionRow> (library code of the game)
using OptionRows = Vector<OptionRow>;
inline OptionRow* copyToNewMemory(OptionRows* rows, const OptionRow* first, const OptionRow* last, OptionRow* to) {
    return game::copyOptionRowsToRaw(first, last, to, rows, to, 0);
}
inline OptionRow* fillNewMemory(OptionRows* rows, OptionRow* to, uint32_t count, const OptionRow* value) { return game::fillRawOptionRows(rows, to, count, value); }
inline void assignRange(OptionRow* first, OptionRow* last, const OptionRow* value) { game::assignOptionRows(first, last, value); }

// std::vector<OptionRow>::insert(position, count, value)
inline void __fastcall insertOptionRows(OptionRows* self, int /*edx*/, void* /*the iterator's vector*/, OptionRow* position, uint32_t count, const OptionRow* value) {
    constexpr uint32_t kMostRows = 0x0FFFFFFF;
    OptionRow copy;                                      // value may lie in the vector itself
    game::optionValueCopyConstruct(&copy, value);
    uint32_t capacity = self->first == nullptr ? 0u : static_cast<uint32_t>(static_cast<OptionRow*>(self->capacityEnd) - static_cast<OptionRow*>(self->first));
    if (count != 0) {
        if (kMostRows - self->size() < count) game::throwOptionRowsTooLong();                      // "vector<T> too long", does not come back
        if (capacity < self->size() + count) {
            capacity = kMostRows - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < self->size() + count) capacity = self->size() + count;
            OptionRow* const memory = game::allocateOptionRows(ptr<void>(capacity), 0);
            OptionRow* end = copyToNewMemory(self, self->first, position, memory);
            end = fillNewMemory(self, end, count, &copy);
            copyToNewMemory(self, position, self->last, end);
            const uint32_t newSize = self->size() + count;
            if (self->first != nullptr) {
                game::destroyOptionRows(self, static_cast<OptionRow*>(self->first), static_cast<OptionRow*>(self->last));       // destroys the old rows
                freeMemory(self->first);
            }
            self->capacityEnd = memory + capacity;
            self->last = memory + newSize;
            self->first = memory;
        } else {
            OptionRow* const oldLast = self->last;
            if (static_cast<uint32_t>(oldLast - position) < count) {
                game::copyOptionRowsBehind<void*>(self, position, oldLast, position + count);        // copies to the raw memory behind the end
                OptionRow* const last = self->last;
                fillNewMemory(self, last, count - static_cast<uint32_t>(last - position), &copy);
                self->last = self->last + count;
                assignRange(position, self->last - count, &copy);
            } else {
                OptionRow* const moved = oldLast - count;
                self->last = game::copyOptionRowsBehind<OptionRow*>(self, moved, oldLast, oldLast);
                game::moveOptionRowsBackward(position, moved, oldLast);                           // copy_backward
                assignRange(position, position + count, &copy);
            }
        }
    }
    game::optionRowDestruct(&copy);
}

// answer to "keep these video settings?": 1 = yes, 0 = no
inline void __fastcall onVideoConfirm(uint32_t answer) {
    struct Menu { uint32_t unknown00[16]; Ptr32<void> screen; };          // +40
    const Ptr32<Menu>& menu = global<Ptr32<Menu>>(game::kMenu);
    const auto screen = [&menu] { return static_cast<void*>(menu->screen); };
    if (menu == nullptr) return;
    game::optionsScreenRefreshHelpLine(screen());
    if (answer == 1) game::optionsScreenCommitSettings(screen());
    else if (answer == 0) game::optionsScreenRevertVideoSettings(screen());
}

}  // namespace gui::pause_options
