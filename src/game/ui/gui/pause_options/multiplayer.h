// multiplayer.h - save games, the multiplayer main menu
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::pause_options {

// ---- save games / records --------------------------------------------------------------------------------------------------------------------

struct MenuRecord {
    uint8_t unknown00[0x10];
    NativeString name;               // +10: ends with "_<number>"
    uint8_t unknown18[0x41C];
};
static_assert(sizeof(MenuRecord) == 0x434);
struct MenuRecordTable {
    uint8_t unknown00[0x24];
    Vector<MenuRecord> records;      // +24
};
static_assert(offsetof(MenuRecordTable, records) == 0x24);

// bit n - 1 is set for every record whose name ends with "_n"
inline uint64_t __stdcall usedRecordNumbers(uint32_t /*not used*/) {
    const auto table = [] { return static_cast<MenuRecordTable*>(static_cast<void*>(frontEnd()->missionTree)); };
    uint32_t lowBits = 0, highBits = 0;
    for (const MenuRecord* record = table()->records.first; record != table()->records.last; ++record) {
        if (record->name.length == 0) continue;
        NativeString number;
        {
            const TempString underscore("_");
            const int32_t found = game::nativeStringReverseFindHeader(&record->name, static_cast<const NativeString*>(&underscore), 0x7FFFFFFF);   // last one
            substring(&record->name, &number, found + 1, 0x7FFFFFFF);
        }
        const char* const digits = number.text != nullptr ? static_cast<const char*>(number.text) : "";
        const uint32_t bit = (game::textToLong<uint32_t>(digits) - 1) & 0xFF;                // atol
        if (bit < 32) lowBits |= 1u << bit;
        else if (bit < 64) highBits |= 1u << (bit - 32);
        releaseString(number);
    }
    return static_cast<uint64_t>(highBits) << 32 | lowBits;
}

// ---- multiplayer main menu -------------------------------------------------------------------------------------------------------------------

struct MultiMainMenuScreen {
    uint8_t unknown00[0x10];
    int32_t achievementRows;         // +10
    uint8_t unknown14[0xC];
    Ptr32<GuiListbox> modeList;      // +20: ranked, player, quick, custom, create
    Ptr32<GuiListbox> innerList;     // +24: takes the place of modeList (guess)
    uint8_t unknown28[0x44];
    GuiScroller scroller;            // +6C
    uint8_t unknownC8[0xC];
    Ptr32<GuiWidget> widgetD4;       // +D4: hidden when the mode list comes back
    Ptr32<GuiWidget> achievements;   // +D8: its children are the achievement icons
    Ptr32<GuiWidget> firstIcon;      // +DC: gives the place of the first icon and of its lock
    uint8_t unknownE0[8];
    Ptr32<GuiWidget> widgetE8;       // +E8: scaled back to 1
    uint8_t unknownEC[8];
    int32_t valueF4;                 // +F4: -1 when the menu starts anew
};
static_assert(offsetof(MultiMainMenuScreen, modeList) == 0x20 && offsetof(MultiMainMenuScreen, scroller) == 0x6C && offsetof(MultiMainMenuScreen, achievements) == 0xD8);
static_assert(offsetof(MultiMainMenuScreen, widgetE8) == 0xE8 && offsetof(MultiMainMenuScreen, valueF4) == 0xF4);

inline void* onlineService() { return global<Ptr32<void>>(game::kOnlineService); }          // the object behind the online functions (guess)

inline void __fastcall exitMultiMainMenu(MultiMainMenuScreen* self) {
    clearRows(self->modeList);
    clearRows(self->innerList);
}

// starts the two game states of a session
inline bool __cdecl requestSessionStates() {
    vcall<void, 0x1A0>(onlineService(), 1);
    theGame()->paused = 1;
    requestState(6);
    requestState(7);
    return true;
}

// back from the inner list to the list of modes; without a connection the menu is left
inline void __fastcall refreshOnlineState(MultiMainMenuScreen* self) {
    const bool online = self && vcall<bool, 0x198>(onlineService());
    if (!online || self->innerList->flag85 == 0) {
        vcall<void, 0x1A0>(onlineService(), 2);
        vcall<void, 0xDC>(onlineService());
        {
            const CalledString noName("");
            game::playerProfileSetDisplayName(playerProfile(), static_cast<const NativeString*>(&noName));
        }
        requestState(9);
        requestState(4);
        if (self) self->valueF4 = -1;
        return;
    }
    if (self->innerList->flag77 != 0) {
        const Vec2 fullScale = {1.0f, 1.0f};
        vcall<void, 0x48>(self->widgetE8, &fullScale);                                       // SetScale
        setVisible(self->widgetD4, 0);
    }
    vcall<void, 0x60>(self->modeList, 1);
    setVisible(self->modeList, 1);
    self->modeList->flag77 = 0;
    vcall<void, 0x60>(self->innerList, 0);
    setVisible(self->innerList, 0);
    self->innerList->flag77 = 1;
    game::multiMainMenuScreenSetButtonsVisible(self, 0);
    const uint32_t mode = game::guiListboxGetSelectedData<uint32_t>(self->modeList);
    const CalledString help(ptr<const Ptr32<const char>>(game::kHelp)[mode]);                   // "FE.multi_ranked_help" ...
    setHelpLine(&help);
}

// puts the visible achievement icons into rows of three
inline void __fastcall layoutAchievementLocks(MultiMainMenuScreen* self) {
    constexpr int32_t kColumns = 3, kRowsOnScreen = 3;
    constexpr float kColumnWidth = 0.084375f, kRowHeight = 0.102778f;
    const Vec3 origin = *localPosition(self->firstIcon);
    Vec3 lockPosition;
    {
        const TempString lockName("achievement_lock_Icon");
        lockPosition = *localPosition(findChild(self->firstIcon, &lockName));
    }
    int32_t placed = 0;
    const WidgetListNode* node = self->achievements->children.head->next;
    for (uint32_t child = 0; child < self->achievements->children.size; ++child, node = node->next) {
        const GuiWidget* const icon = node->widget;
        if (icon->flag76 == 0) continue;
        const Vec3 position = {origin.x + static_cast<float>(placed % kColumns) * kColumnWidth, origin.y + static_cast<float>(placed / kColumns) * kRowHeight, origin.z};
        setLocalPositionAndBounds(node->widget, &position);
        const TempString lockName("achievement_lock_Icon");
        setLocalPositionAndBounds(findChild(node->widget, &lockName), &lockPosition);
        ++placed;
    }
    const int32_t rows = (placed + kColumns - 1) / kColumns;
    self->achievementRows = rows;
    game::guiScrollerAttachContent(&self->scroller, 0);
    game::guiScrollerSetScrollRange(&self->scroller, static_cast<float>(rows - kRowsOnScreen) * kRowHeight);
    game::multiMainMenuScreenUpdateSessionList(self);
}

}  // namespace gui::pause_options
