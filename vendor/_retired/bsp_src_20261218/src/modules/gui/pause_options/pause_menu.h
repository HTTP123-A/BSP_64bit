// pause_menu.h - the pause menu with its minimap
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::pause_options {

// ---- minimap ---------------------------------------------------------------------------------------------------------------------------------

struct MinimapMarkerNode {
    Ptr32<MinimapMarkerNode> left, parent, right;
    Ptr32<void> unit;                // +0C: key, watched by the screen
    Ptr32<void> marker;              // +10: owned
    uint8_t colour, isHead;          // +14
};
static_assert(offsetof(MinimapMarkerNode, unit) == 0xC && offsetof(MinimapMarkerNode, isHead) == 0x15);

struct HudMinimapScreen {
    uint8_t unknown00[8];
    uint32_t observer;               // +08: base class that watches the units
    uint8_t unknown0C[0xEC];
    Tree<MinimapMarkerNode> markers;   // +F8
    uint8_t unknown104[0x50];
    int32_t usedMarkers[5];          // +154: -1 = none
};
static_assert(offsetof(HudMinimapScreen, markers) == 0xF8 && offsetof(HudMinimapScreen, usedMarkers) == 0x154);

// deletes every marker, stops watching the units, empties the map
inline void __fastcall exitMinimapScreen(HudMinimapScreen* self) {
    Tree<MinimapMarkerNode>* const markers = &self->markers;
    TreeIterator<MinimapMarkerNode> it = {markers, markers->head->left};
    while (it.node != markers->head) {
        if (it.node->marker != nullptr) vcall<void, 0>(it.node->marker, 1);                  // deleting destructor
        game::observerUnregisterPair<void>(it.node->unit, &self->observer);
        game::nextMinimapMarker(&it);                                                       // next node
    }
    MinimapMarkerNode* node = markers->head->parent;
    while (node->isHead == 0) {
        game::freeMinimapMarkerSubtree(markers, static_cast<MinimapMarkerNode*>(node->right));     // frees the right half
        MinimapMarkerNode* const left = node->left;
        freeMemory(node);
        node = left;
    }
    makeEmpty(markers);
    for (int32_t& used : self->usedMarkers) used = -1;
    game::hudMinimapScreenHideUnusedMarkers(self);
}

// ---- pause menu ------------------------------------------------------------------------------------------------------------------------------

// a text is half transparent while it has the focus
inline void __stdcall dimFocusedText(const GuiWidget* widget, uint8_t focused) {
    if (widgetKind(widget) == kKindText) setAlpha(widget, focused == 0 ? 1.0f : 0.5f);
}

inline void __stdcall onPauseFocus(const GuiWidget* widget, uint8_t focused) {
    if (widgetKind(widget) == kKindText) {
        setAlpha(widget, focused == 0 ? 1.0f : 0.5f);
        return;
    }
    dimOtherKinds(widget, focused);
}

struct PauseMapNode {                // std::map<int, NativeString>: row number -> name of the award / cheat
    Ptr32<PauseMapNode> left, parent, right;
    int32_t row;
    NativeString name;
    uint8_t colour, isHead;          // +18
};
static_assert(offsetof(PauseMapNode, isHead) == 0x19);

struct HudPauseScreen {
    uint32_t vtable, unknown04, widgetListenerVtable, listListenerVtable;   // +08 and +0C: two more base classes
    uint8_t unknown10[4];
    Ptr32<GuiWidget> widgets[3];     // +14
    uint8_t unknown20[0xC];
    Ptr32<GuiListbox> cheatList;     // +2C
    uint8_t unknown30[0x14];
    Ptr32<GuiWidget> rowTemplate;    // +44
    uint8_t unknown48[0x1C];
    uint32_t objectiveList, objectiveListHead, objectiveListSize;           // +64: std::list
    uint8_t unknown70[0xC];
    Ptr32<GuiWidget> scrollButton;   // +7C: ends the drag of the scroller
    Ptr32<GuiWidget> scrollThumb;    // +80
    float fullThumbHeight;           // +84
    uint8_t unknown88[0xC];
    Vec2 thumbSize;                  // +94
    GuiScroller scroller;            // +9C
    uint8_t unknownF8[0x24];
    Tree<PauseMapNode> rowNames;  // +11C
    uint32_t stringList, stringListHead, stringListSize;                    // +128: std::list
};
static_assert(offsetof(HudPauseScreen, cheatList) == 0x2C && offsetof(HudPauseScreen, rowTemplate) == 0x44 && offsetof(HudPauseScreen, objectiveList) == 0x64);
static_assert(offsetof(HudPauseScreen, scrollButton) == 0x7C && offsetof(HudPauseScreen, thumbSize) == 0x94 && offsetof(HudPauseScreen, rowNames) == 0x11C);
static_assert(offsetof(HudPauseScreen, stringListSize) == 0x130);

// the same by the widget's own hover flag. self = the base class at +0Ch
inline void __fastcall onPauseWidgetRefresh(void* self, int /*edx*/, const GuiWidget* widget) {
    HudPauseScreen* const screen = reinterpret_cast<HudPauseScreen*>(static_cast<uint8_t*>(self) - offsetof(HudPauseScreen, listListenerVtable));
    if (widgetKind(widget) == kKindText) {
        setAlpha(widget, widget->hovered == 0 ? 1.0f : 0.5f);
        return;
    }
    if (widget == screen->scrollButton) game::guiScrollerEndThumbDrag(&screen->scroller);
    dimOtherKinds(widget, widget->hovered);
}

// puts its three widgets into the caller's list
inline void __fastcall collectPauseChildren(HudPauseScreen* self, int /*edx*/, void* collector) {
    game::collectChildren(collector, &self->widgets[0]);
    game::collectChildren(collector, &self->widgets[1]);
    game::collectChildren(collector, &self->widgets[2]);
}

inline HudPauseScreen* __fastcall constructPauseScreen(HudPauseScreen* self) {
    game::frontEndScreenConstruct(self);
    self->vtable = game::kHudPauseScreenVtable;
    self->widgetListenerVtable = game::kPauseWidgetListenerVtable;
    self->listListenerVtable = game::kPauseListListenerVtable;
    self->objectiveListHead = game::objectiveWidgetListAllocateSentinel();
    self->objectiveListSize = 0;
    game::guiScrollerConstruct(&self->scroller);
    self->rowNames.head = game::makeRowNameHead(&self->rowNames);
    self->rowNames.head->isHead = 1;
    makeEmpty(&self->rowNames);
    self->stringListHead = game::pooledStringListAllocateSentinelPlain();
    self->stringListSize = 0;
    return self;
}

struct AwardNode {                   // std::map of the AwardTracker (+94h) by name
    Ptr32<AwardNode> left, parent, right;
    NativeString name;               // +0C
};

inline Tree<AwardNode>& tips() {
    struct Tracker { uint8_t unknown00[0x94]; Tree<AwardNode> tips; };
    return static_cast<Tracker*>(awardTracker())->tips;
}
// one row per entry of the AwardTracker; long names are cut to 20 letters and "..."
inline void __fastcall buildCheatList(HudPauseScreen* self) {
    constexpr int32_t kLongestName = 20, kRowsPerPage = 16;
    game::guiListboxClearItems(self->cheatList);
    game::freeRowNames(&self->rowNames, static_cast<PauseMapNode*>(self->rowNames.head->parent));
    makeEmpty(&self->rowNames);
    int32_t rowNumber = 0;
    TreeIterator<AwardNode> it;
    it.tree = &tips();
    it.node = it.tree->head->left;
    while (it.node != tips().head) {
        GuiText* const row = static_cast<GuiText*>(cloneWidget(self->rowTemplate));
        const NativeString* const name = &it.node->name;
        setText(row, name);
        assignString(game::rowNameAt(&self->rowNames, &rowNumber), name);  // rowNames[rowNumber] = name
        ++rowNumber;
        const int32_t shownLength = row->text.length;
        NativeString shown;
        game::nativeStringConstructFromWideLowBytes(&shown, row->text.text != nullptr ? static_cast<const uint16_t*>(row->text.text)
            : ptr<const uint16_t>(game::kEmptyWideRowText));
        if (shownLength > kLongestName) {
            const TempString dots("...");
            NativeString beginning, shortened;
            substring(&shown, &beginning, 0, kLongestName);
            setText(row, game::nativeStringConcat<const NativeString*>(&beginning, &shortened, static_cast<const NativeString*>(&dots)));
            releaseString(shortened);
            releaseString(beginning);
        }
        insertRow(self->cheatList, row);
        releaseString(shown);
        game::nextAward(&it);                                                       // next node
    }
    game::guiListboxEnablePaging(self->cheatList, kRowsPerPage);
    const int32_t rows = self->cheatList->itemCount;
    const float width = widgetSize(self->scrollThumb)->x;
    self->thumbSize.y = rows <= kRowsPerPage ? self->fullThumbHeight : 16.0f / static_cast<float>(rows) * self->fullThumbHeight;
    self->thumbSize.x = width;
    vcall<void, 0x58>(self->scrollThumb, &self->thumbSize);                                  // SetSize
}

// the rows of the pause menu in a multiplayer game; focusedEntry = entry to select
inline void __fastcall buildPauseMenuRows(GuiListbox* list, int focusedEntry) {
    constexpr int32_t kEntries = 9, kPauseTips = 2;
    const uint8_t* const entryShown = ptr<const uint8_t>(game::kOptionRowIsThere);
    const Ptr32<const char>* const entryTexts = ptr<const Ptr32<const char>>(game::kEntryTexts);      // "^FE.multi_ingame_resume" ...
    uint32_t& lastSelected = global<uint32_t>(game::kLastSelected);

    setListener(list, 0);
    clearRows(list);
    GuiWidget* rowTemplate;
    {
        const TempString templateName("MainListbox_Text");
        rowTemplate = findChild(list, &templateName);
    }
    uint32_t selected = 0, rows = 0;
    for (int32_t entry = 0; entry < kEntries; ++entry) {
        if (entry == focusedEntry) selected = rows;
        if (entryShown[entry] == 0) continue;
        const GuiWidget* const row = cloneWidget(rowTemplate);
        if (entry == kPauseTips) {
            const bool noTips = tips().size == 0;
            vcall<void, 0x7C>(row, static_cast<int32_t>(noTips));                            // greyed out (guess)
        }
        insertRow(list, row);
        game::guiTextSetLocalisedCString(row, static_cast<const char*>(entryTexts[entry]), 1);
        ++rows;
    }
    if (focusedEntry == 0) {
        struct Rows { uint32_t unknown00[2], count; };
        const uint32_t rowCount = static_cast<const Rows*>(game::listSelectedRow(list))->count;
        if (lastSelected >= rowCount) lastSelected = rowCount;
        selected = lastSelected;
    }
    game::guiListboxSelectIndex(list, selected);
    vcall<void, 0x80>(list, 1);
    const Screen* const pauseScreen = inGame()->pause;
    setListener(list, pauseScreen != nullptr ? pauseScreen + 1 : nullptr);                    // the listener lies behind the first base class
    game::guiListboxResetHighlight(list, 1, 1);
}

}  // namespace gui::pause_options
