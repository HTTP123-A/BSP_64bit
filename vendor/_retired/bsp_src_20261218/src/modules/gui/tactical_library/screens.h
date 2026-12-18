// screens.h - the screens and the requests for them
#pragma once
#include "../gui_common.h"

namespace gui::tactical_library {

// ---------------------------------------------------------------- small pieces the game inlined everywhere
inline const char* textOf(const NativeString* s) {
    const char* const text = s->text;
    return text ? text : "";
}

inline void copyString(NativeString* to, const NativeString* from) {
    if (to == from) return;
    resizeString(to, from->length, true);
    if (from->length != 0) std::memcpy(to->text, from->text, to->length);
}

inline void enterCriticalSection(void* section) { callImport<void>(game::kImportEnterCriticalSection, section); }
inline void leaveCriticalSection(void* section) { callImport<void>(game::kImportLeaveCriticalSection, section); }

// ---- virtual functions of the widgets used here (names by use)
inline void showWidget(GuiWidget* widget, int32_t visible) { vcall<void, 0x34>(widget, visible); }
inline void renameWidget(GuiWidget* widget, const NativeString* name) { vcall<void, 0x2C>(widget, name); }
inline int16_t widgetState(const GuiWidget* widget) { return static_cast<int16_t>(vcall<uint32_t, 0x94>(widget)); }
inline GuiWidget* selectedRow(const GuiWidget* listbox) { return game::listSelectedRowNumber(listbox); }

// ---------------------------------------------------------------- the screens
using ScreenList = Vector<uint32_t>;
static_assert(sizeof(ScreenList) == 16);

// one entry of the library (unit, movie, nose art ...)
struct LibraryEntry {
    Ptr32<Counted> picture;
    float pictureArea[4];            // +04: part of the atlas
    Ptr32<Counted> secondPicture;    // +14
    float secondArea[4];             // +18
    NativeString name;               // +28: FindEntryByName looks here
    NativeString text30, text38;
    int32_t side;                    // +40: nose art: IsJapan
    uint8_t flag44;
    uint8_t locked;                  // +45: a locked movie does not start (guess)
    uint8_t canUnlock;               // +46 (guess)
    uint8_t unknown47;
    int32_t number;                  // +48: nose art: index in the Lua table
    NativeString text4C, text54, text5C, text64;
};
static_assert(offsetof(LibraryEntry, secondPicture) == 0x14 && offsetof(LibraryEntry, name) == 0x28 && offsetof(LibraryEntry, side) == 0x40);
static_assert(offsetof(LibraryEntry, number) == 0x48 && offsetof(LibraryEntry, text5C) == 0x5C && sizeof(LibraryEntry) == 0x6C);

// the list the player turns through
struct LibraryView {
    uint32_t index;                  // +00: the chosen entry
    float position;                  // +04: place of the carousel, 1 = first entry
    uint8_t unknown08[8];
    Vector<LibraryEntry> entries;    // +10
};
static_assert(offsetof(LibraryView, entries) == 0x10 && sizeof(LibraryView) == 0x20);

// a group of vehicle classes (a side of the order of battle, or the classes that can be unlocked)
struct ClassGroup {
    uint8_t unknown00[0xC];
    uint8_t canChange;               // +0C: the button "change" is offered (guess)
    uint8_t unknown0D[0xB];
    Vector<int32_t> classes;         // +18: vehicle class numbers
    uint32_t unknown28;
};
static_assert(offsetof(ClassGroup, classes) == 0x18 && sizeof(ClassGroup) == 0x2C);
inline ClassGroup* groupAt(const Vector<ClassGroup>* groups, int32_t index) { return game::groupAtIndex(groups, index); }

struct MenuTitle {
    Ptr32<const char> text;
    uint32_t unknown04;
};
static_assert(sizeof(MenuTitle) == 8);

struct TacticalLibraryScreen {
    uint8_t unknown00[0x68];
    uint32_t widgetHandler;          // +68: second base class, told about the widgets
    uint8_t unknown6C[0x24];
    int32_t viewMode;                // +90: 1 = the flat picture (2D), else the 3D model
    int32_t page;                    // +94: 5 = order of battle, 6 = unlocks
    int32_t value98;
    uint8_t unknown9C[0xC];
    Ptr32<GuiWidget> widgetA8;
    Ptr32<GuiWidget> rowTemplate;    // +AC: a row of the list is a copy of it
    uint8_t unknownB0[8];
    Ptr32<GuiWidget> listbox;        // +B8
    uint8_t unknownBC[8];
    Ptr32<GuiWidget> widgetC4;
    uint8_t unknownC8[4];
    uint8_t scroller[0x6C];          // +CC: GuiScroller, its true size is not known
    int32_t orderState[40];          // +138
    Ptr32<GuiWidget> orderWidgets[2][40];   // +1D8, +278
    uint8_t unknown318[0x2C];
    MenuTitle powerUpTitles[3];      // +344
    MenuTitle academyTitles[13];     // +35C
    uint8_t unknown3C4[0x20];
    Vector<LibraryEntry> entries;    // +3E4
    uint8_t unknown3F4[0x20];
    Vector<LibraryEntry> noseArt;    // +414
    uint8_t unknown424[0x10];
    LibraryView view;                // +434
    int32_t unlockClass;             // +454: vehicle class to unlock, -1 = none
    uint32_t unlockIndex;            // +458: its place in the group
    Vector<ClassGroup> battleSides;  // +45C
    Vector<ClassGroup> unlockGroups; // +46C
    uint8_t unknown47C[0x34];
    int32_t unlockNumber;            // +4B0: number of the entry that was unlocked
    uint8_t unknown4B4[0x48];
    Ptr32<GuiWidget> widget4FC;
    uint8_t unknown500[0x74];
    Ptr32<GuiWidget> buttons[2];     // +574
    uint8_t unknown57C[0x3C];
    Ptr32<GuiWidget> scrollButtons[2];      // +5B8
    Ptr32<GuiWidget> scrollThumb;    // +5C0
};
static_assert(offsetof(TacticalLibraryScreen, viewMode) == 0x90 && offsetof(TacticalLibraryScreen, widgetA8) == 0xA8 && offsetof(TacticalLibraryScreen, listbox) == 0xB8);
static_assert(offsetof(TacticalLibraryScreen, widgetC4) == 0xC4 && offsetof(TacticalLibraryScreen, scroller) == 0xCC && offsetof(TacticalLibraryScreen, orderState) == 0x138);
static_assert(offsetof(TacticalLibraryScreen, orderWidgets) == 0x1D8 && offsetof(TacticalLibraryScreen, powerUpTitles) == 0x344);
static_assert(offsetof(TacticalLibraryScreen, academyTitles) == 0x35C);
static_assert(offsetof(TacticalLibraryScreen, entries) == 0x3E4 && offsetof(TacticalLibraryScreen, noseArt) == 0x414 && offsetof(TacticalLibraryScreen, view) == 0x434);
static_assert(offsetof(TacticalLibraryScreen, unlockClass) == 0x454 && offsetof(TacticalLibraryScreen, unlockGroups) == 0x46C);
static_assert(offsetof(TacticalLibraryScreen, unlockNumber) == 0x4B0);
static_assert(offsetof(TacticalLibraryScreen, widget4FC) == 0x4FC && offsetof(TacticalLibraryScreen, buttons) == 0x574 && offsetof(TacticalLibraryScreen, scrollThumb) == 0x5C0);

struct MoviePlayer {
    Screen screen;
    uint32_t secondVtable;           // +08
    uint32_t value0C, value10, value14;
    uint8_t flag18, unknown19[3];
    uint32_t value1C, value20;
    uint8_t unknown24[0xC];
    uint8_t flag30;
};
static_assert(offsetof(MoviePlayer, secondVtable) == 8 && offsetof(MoviePlayer, value1C) == 0x1C && offsetof(MoviePlayer, flag30) == 0x30);
inline MoviePlayer* moviePlayer() { return global<Ptr32<MoviePlayer>>(game::kMoviePlayer); }

// ---- the loading queue: jobs one after another; a job = a file and the resources made from it by a worker thread
struct LoadingWorkItem {
    NativeString resourceName;
    uint32_t userData;               // +08
    uint32_t resource;               // +0C
};
static_assert(sizeof(LoadingWorkItem) == 16);
enum LoadingState : int32_t { Waiting = 0, Requested = 1, FileReady = 2, Working = 3 };
struct LoadingJob {
    int32_t state;
    uint8_t cancelled;               // +04: also set when the file could not be asked for
    uint8_t unknown05[3];
    Ptr32<LoadingWorkItem> items;    // +08, with count and capacity a growing array
    int32_t itemCount, itemCapacity;
    NativeString fileName;           // +14
    uint32_t finished;               // +1C: stdcall function (resource, userData) for each item, or 0
};
static_assert(offsetof(LoadingJob, items) == 8 && offsetof(LoadingJob, fileName) == 0x14 && offsetof(LoadingJob, finished) == 0x1C);
struct LoadingQueue {
    uint32_t vtable;
    uint8_t unknown04[8];
    Ptr32<void> worker;              // +0C: thread object
    PtrArray<LoadingJob> jobs;       // +10
    uint32_t unknown1C;
};
static_assert(offsetof(LoadingQueue, worker) == 0xC && offsetof(LoadingQueue, jobs) == 0x10 && sizeof(LoadingQueue) == 0x20);
struct LoadingWorker {               // what the thread function is given
    int32_t stop;
    Ptr32<LoadingJob> job;
    Ptr32<void> signal;              // +08: virtual 8 = wait for work, 0Ch = work done (by use)
};
inline void retireFrontJob(LoadingQueue* queue) { game::loadingQueueRetireFront(queue); }
inline void startWork(LoadingQueue* queue, LoadingJob* job) { game::loadingQueueStartWork(queue, job); }

struct AwardRecord {
    NativeString text00;
    uint32_t value08;
    NativeString text0C, text14, text1C;
    uint32_t value24;
    NativeString text28;
    uint8_t indexList[0x14];         // +30
    Vector<uint32_t> values;         // +44
};
static_assert(offsetof(AwardRecord, text28) == 0x28 && offsetof(AwardRecord, indexList) == 0x30 && offsetof(AwardRecord, values) == 0x44);

// ---------------------------------------------------------------- front-end screens

// the highest level (5 .. 1) whose list of screens is not empty, else 0
inline int32_t __cdecl topPopulatedLevel() {
    const ScreenList* const lists = ptr<const ScreenList>(game::kPriorityLists);
    for (int32_t level = 5; level >= 1; --level)
        if (lists[level].size() != 0) return level;
    return 0;
}

// the screens of one priority level are replaced by those given (a list closed by 0)
inline void setLevel(int32_t level, const uint32_t* screens) {
    ScreenList wanted;
    wanted.first = nullptr;
    wanted.last = nullptr;
    wanted.capacityEnd = nullptr;
    for (uint32_t screen; (screen = *screens) != 0; ++screens) game::screenListPushBack(&wanted, &screen);
    global<uint8_t>(game::kRequestsChanged) = 1;
    game::assignScreenList(ptr<ScreenList>(game::kPriorityLists) + level, &wanted);
    game::frontEndScreensRecomputeRequests();
    if (wanted.first != nullptr) game::freeObject(static_cast<uint32_t*>(wanted.first));
}

// variadic in the game, closed by 0; its 18 callers push at most 11 numbers and the 0,
// so twelve parameters cover every call (what lies behind the 0 is never looked at)
inline void __cdecl setLevel1(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h, uint32_t i, uint32_t j, uint32_t k, uint32_t l) {
    const uint32_t screens[] = {a, b, c, d, e, f, g, h, i, j, k, l, 0};
    setLevel(1, screens);
}

// the same for level 4
inline void __cdecl setLevel4(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t g, uint32_t h, uint32_t i, uint32_t j, uint32_t k, uint32_t l) {
    const uint32_t screens[] = {a, b, c, d, e, f, g, h, i, j, k, l, 0};
    setLevel(4, screens);
}

// leaves the screens nobody wants any more, enters the new ones, updates the active ones.
// While a question is on the screen only that is updated, except in a running multiplayer session (guess for the two globals)
inline void __stdcall pumpScreens(float seconds) {
    if (promptIsOpen()) {
        if (promptScreen()->shown != 0) vcall<void, 0x20>(promptScreen(), seconds);
        if (theGame()->session.role == 0) return;
        if (global<uint32_t>(game::kInGameManagers) == 0) return;
    }
    global<uint8_t>(game::kRequestsChanged) = 0;
    const Ptr32<Screen>* const screens = ptr<const Ptr32<Screen>>(game::kScreens);
    for (int32_t i = 0; i < kScreenCount; ++i) {
        Screen* const screen = screens[i];
        if (screen == nullptr || screen->active != 0 || screen->shown == 0) continue;
        vcall<void, 0x1C>(screen);                  // leave
        if (screen->shown == 0) continue;
        screen->shown = 0;
        commitVisibility(screen);
    }
    for (int32_t i = 0; i < kScreenCount; ++i) {
        Screen* const screen = screens[i];
        if (screen == nullptr || screen->active == 0 || screen->shown != 0) continue;
        screen->shown = 1;
        commitVisibility(screen);
        vcall<void, 0x18>(screen);                  // enter
    }
    for (int32_t i = 0; i < kScreenCount; ++i) {
        Screen* const screen = screens[i];
        if (screen != nullptr && screen->active != 0 && screen->shown != 0) vcall<void, 0x20>(screen, seconds);   // update
    }
}

inline MoviePlayer* __fastcall constructMoviePlayer(MoviePlayer* self, int /*edx*/) {
    game::frontEndScreenConstruct(self);
    self->value0C = self->value10 = self->value14 = 0;
    self->flag18 = 0;
    self->value1C = self->value20 = 0;
    self->flag30 = 0;
    self->screen.vtable = game::kMoviePlayerVtable;
    self->secondVtable = game::kMoviePlayerSecondVtable;
    return self;
}

}  // namespace gui::tactical_library
