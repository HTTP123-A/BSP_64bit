// briefing.h - briefing screen
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::pick_counters {

// ---------------------------------------------------------------- briefing screen
// std::map<NativeString, GuiWidget*> of the loaded briefing pages (a red-black tree through a sentinel)
struct BriefingPageNode {
    Ptr32<BriefingPageNode> left, parent, right;
    NativeString name;
    Ptr32<GuiWidget> page;           // +14
    uint8_t colour;                  // +18
    uint8_t isSentinel;              // +19
};
static_assert(offsetof(BriefingPageNode, page) == 0x14 && offsetof(BriefingPageNode, isSentinel) == 0x19);
struct BriefingPageMap {
    uint32_t unknown00;
    Ptr32<BriefingPageNode> head;
    uint32_t size;
};
struct BriefingPageIterator {
    Ptr32<BriefingPageMap> map;
    Ptr32<BriefingPageNode> node;
};

struct BriefingMissionData {         // destroyed as one object
    NativeString text00;
    uint8_t unknown08[0xC];
    NativeString text14;
    Vector<void> list1C;
    Vector<void> list2C;
    uint8_t unknown3C[4];
    int32_t historyCount;            // +40: nonzero = there is a history to read (guess)
    uint8_t unknown44[8];
};
static_assert(offsetof(BriefingMissionData, text14) == 0x14 && offsetof(BriefingMissionData, historyCount) == 0x40);

struct BriefingScreen {
    uint32_t vtable;
    uint32_t unknown04;
    uint32_t vtable08, vtable0C;     // vtables of two more base classes
    Ptr32<GuiWidget> page10, page14;
    uint8_t unknown18[0x14];
    Vector<void> list2C;
    Vector<void> list3C;
    uint8_t unknown4C[0x28];
    Vector<void> list74;
    uint8_t unknown84[0x24];
    NativeString textA8;
    uint8_t unknownB0[4];
    Vector<void> listB4;
    BriefingMissionData mission;     // +C4
    Vector<Ptr32<GuiWidget>> pages;  // +110
    uint32_t currentPage;            // +120
    uint8_t unknown124[8];
    BriefingPageMap objectivePages;  // +12C
};
static_assert(offsetof(BriefingScreen, page10) == 0x10 && offsetof(BriefingScreen, list2C) == 0x2C && offsetof(BriefingScreen, list74) == 0x74);
static_assert(offsetof(BriefingScreen, textA8) == 0xA8 && offsetof(BriefingScreen, listB4) == 0xB4 && offsetof(BriefingScreen, mission) == 0xC4);
static_assert(offsetof(BriefingScreen, pages) == 0x110 && offsetof(BriefingScreen, currentPage) == 0x120 && offsetof(BriefingScreen, objectivePages) == 0x12C);

// wraps currentPage into the number of pages and shows only that page
inline void __fastcall showCurrentPage(BriefingScreen* self, int /*edx*/) {
    const uint32_t count = self->pages.size();
    self->currentPage = (self->currentPage + count) % count;
    for (uint32_t i = 0; i < self->pages.size(); ++i) {
        GuiWidget* const page = static_cast<Ptr32<GuiWidget>*>(self->pages.first)[i];
        setVisible(page, i == self->currentPage);
    }
}

// the command bar below the briefing with play, history, navigate and back
inline void __fastcall buildHelpLine(BriefingScreen* self, int /*edx*/, bool onlyBack, bool noHistory) {
    constexpr int32_t ICON_PLAY = 0xA2, ICON_HISTORY = 0xA7, ICON_NAVIGATE = -0x51, ICON_BACK = -0x5D;
    int32_t playIcon = 0, historyIcon = 0;
    bool inSession = true;
    TempString play, history;
    if (!onlyBack) {
        inSession = theGame()->session.role != 0;
        if (!inSession) {
            playIcon = ICON_PLAY;
            game::nativeStringAssignCString(&play, "FE.briefing_play");
        }
        if (!noHistory && self->mission.historyCount != 0) {
            historyIcon = ICON_HISTORY;
            game::nativeStringAssignCString(&history, "FE.briefing_history");
        }
    }
    const TempString empty("");
    const TempString back("globals.back");
    const TempString navigate("FE_xbox.bhelp_navigate");
    game::mainMenuCommandBarRebuild(static_cast<void*>(global<Ptr32<void>>(game::kCommandBar)), playIcon, &play, static_cast<uint32_t>(inSession), historyIcon, &history, 1,
        ICON_NAVIGATE, &navigate, 1, ICON_BACK, &back, 2, 0, &empty, 1);
}

// makes every widget below root opaque and starts or ends its highlight
inline void __stdcall highlightDescendants(GuiWidget* root, bool highlight) {
    Vector<Ptr32<GuiWidget>> widgets;
    clearVector(widgets);
    game::guiElementCollectDescendants(root, &widgets);                          // root first, then everything below it
    for (uint32_t i = 1; i < widgets.size(); ++i) {
        GuiWidget* const widget = static_cast<Ptr32<GuiWidget>*>(widgets.first)[i];
        Colour colour;
        vcall<void, 0x54>(widget, &colour);
        colour.a = 1.0f;
        vcall<void, 0x50>(widget, &colour);
        game::guiElementApplyHighlightPulse(widget, static_cast<uint32_t>(highlight), 0, 0, 1.0f);
    }
    if (widgets.first != nullptr) freeMemory(widgets.first);
}

// the back button leaves the briefing
inline void __fastcall updateBriefing(BriefingScreen* /*self*/, int /*edx*/, float /*seconds*/) {
    constexpr int32_t ACTION_BACK = 0x4B;
    if (!game::frontEndActionEdgeOrRepeat(theGame(), ACTION_BACK)) return;
    if (theGame()->session.role != 0) game::multiMenuPopRequestInterface(global<Ptr32<void>>(game::kOnlineMenu));   // in a session: MultiMenu_PopRequestInterface
    else game::frontEndManagerPushInterfaceRequest(global<Ptr32<void>>(game::kFrontEndManagers), 2, 0);
}

// loads the GUI page "briefings/<layer>" of every briefing layer, once
inline void __fastcall loadObjectivePages(BriefingScreen* self, int /*edx*/) {
    if (self->objectivePages.size != 0) return;
    Vector<NativeString> layers;
    clearVector(layers);
    game::missionTreeAppendBriefingLayerNames(frontEnd()->missionTree, &layers);
    for (uint32_t i = 0; i < layers.size(); ++i) {
        NativeString* const layer = static_cast<NativeString*>(layers.first) + i;
        NativeString path;
        const auto makePath = [&path](const NativeString* name) {
            const TempString folder("briefings/");
            game::nativeStringConcat<void*>(&folder, &path, name);                      // path = folder + name
        };
        if (global<uint8_t>(game::kAllLayersShowOnePage) != 0) {                                     // every layer shows the same page (a test switch? guess)
            const TempString fixedLayer("IJN05");
            makePath(&fixedLayer);
        } else {
            makePath(layer);
        }
        void* const manager = guiManager();
        Ptr32<GuiWidget>* const entry = game::briefingPageMapIndex(&self->objectivePages, layer);   // map[layer]
        *entry = loadPage(manager, &path);
        game::loadingScreenReportProgress(static_cast<float>(static_cast<int32_t>(i)) * 0.005f + 0.55f);
        releaseString(path);
    }
    if (layers.first != nullptr) {
        game::nativeStringRangeDestroy(static_cast<NativeString*>(layers.first), layers.last, &layers, self);   // destroys the names; it does not use the stack arguments
        freeMemory(layers.first);
    }
}

inline void setBriefingVtables(BriefingScreen* self) {
    self->vtable = game::kBriefingVtable;
    self->vtable08 = game::kBriefingVtable08;
    self->vtable0C = game::kBriefingVtable0C;
}

inline void __fastcall destructBriefing(BriefingScreen* self, int /*edx*/) {
    setBriefingVtables(self);
    removePage(&self->page10);
    removePage(&self->page14);
    BriefingPageMap* const map = &self->objectivePages;
    BriefingPageIterator it;
    it.map = map;
    it.node = map->head->left;
    while (static_cast<BriefingPageNode*>(it.node) != map->head) {
        removePage(&it.node->page);
        game::nextBriefingPage(&it);                                            // ++it
    }
    BriefingPageIterator end;
    BriefingPageNode* const head = map->head;
    game::eraseBriefingPages(map, &end, map, static_cast<BriefingPageNode*>(head->left), map, head);
    freeMemory(map->head);
    map->head = nullptr;
    map->size = 0;
    destroyVector(self->pages);
    game::briefingMissionDataDestroy(&self->mission);
    destroyVector(self->listB4);
    releaseString(self->textA8);
    destroyVector(self->list74);
    destroyVector(self->list3C);
    destroyVector(self->list2C);
    self->vtable08 = game::kTacticalLibraryScreenVtable;
    game::frontEndScreenDestruct(self);
}

inline BriefingScreen* __fastcall constructBriefing(BriefingScreen* self, int /*edx*/) {
    const NativeString none{};
    game::frontEndScreenConstruct(self);
    setBriefingVtables(self);
    clearVector(self->list2C);
    clearVector(self->list3C);
    clearVector(self->list74);
    self->textA8 = none;
    clearVector(self->listB4);
    self->mission.text00 = none;
    self->mission.text14 = none;
    clearVector(self->mission.list1C);
    clearVector(self->mission.list2C);
    clearVector(self->pages);
    BriefingPageMap* const map = &self->objectivePages;
    map->head = game::makeBriefingPageHead(map);                       // a new node as sentinel, linked to itself
    map->head->isSentinel = 1;
    map->head->parent = map->head;
    map->head->left = map->head;
    map->head->right = map->head;
    map->size = 0;
    return self;
}

}  // namespace gui::pick_counters
