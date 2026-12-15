// front_end_managers.h - front-end managers
#pragma once
#include "../gui_common.h"

namespace gui::library_hints {

// ---------------------------------------------------------------- front-end managers
// One manager per part of the menus (front end, options, multiplayer, in game); it shows one "interface" (screen number) at a time.
struct FrontEndManager {
    uint32_t vtable;                 // slots: 08h show, 0Ch deactivate, 10h open interface (number, argument) - names guessed from use
    int32_t currentInterface;        // +04
    uint8_t firstObserver[0x14];     // +08: TargetObserver
    int32_t currentArgument;         // +1C
    int32_t requestedInterface;      // +20
    uint8_t secondObserver[0x14];    // +24: TargetObserver
    int32_t requestedArgument;       // +38
    uint8_t active;                  // +3C: only an active manager serves requests
    uint8_t unknown3D[3];
    Ptr32<void> screens[4];          // +40: the screens the manager made (meaning per class)
    uint8_t unknown50[8];
    Vector<int32_t> interfaceStack;  // +58: interfaces to go back to
};
static_assert(offsetof(FrontEndManager, currentInterface) == 4 && offsetof(FrontEndManager, firstObserver) == 8 && offsetof(FrontEndManager, currentArgument) == 0x1C);
static_assert(offsetof(FrontEndManager, requestedInterface) == 0x20 && offsetof(FrontEndManager, secondObserver) == 0x24 && offsetof(FrontEndManager, requestedArgument) == 0x38);
static_assert(offsetof(FrontEndManager, active) == 0x3C && offsetof(FrontEndManager, screens) == 0x40 && offsetof(FrontEndManager, interfaceStack) == 0x58);

inline FrontEndManager* manager(uint32_t globalAddress) { return global<Ptr32<FrontEndManager>>(globalAddress); }

struct ManagerSetNode {
    Ptr32<ManagerSetNode> left, parent, right;
    Ptr32<FrontEndManager> manager;
};
struct ManagerSet {
    uint32_t unknown00;
    Ptr32<ManagerSetNode> head;      // head->left = first, head = end
};
struct ManagerSetIterator {
    Ptr32<ManagerSet> set;
    Ptr32<ManagerSetNode> node;
};

inline void openRequestedInterface(FrontEndManager* self) { vcall<void, 0x10>(self, self->requestedInterface, self->requestedArgument); }

// new Screen, its constructor, and the first virtual call (slot 10h, loads the screen); `place` keeps the screen
template <uint32_t BYTES, uint32_t CONSTRUCTOR> inline void createScreen(Ptr32<void>* place) {
    void* const memory = allocate(BYTES);
    void* const screen = memory != nullptr ? thiscall<void*, CONSTRUCTOR>(memory) : nullptr;
    *place = screen;
    vcall<void, 0x10>(screen);
}

struct FileBlock { uint32_t words[7]; };   // named block of the file system

// while the lock flag is set only 2Ch and the interfaces below 20h (these clear the flag) get through
inline bool __stdcall rejectInterfaceRequest(int32_t interfaceNumber) {
    uint8_t& locked = global<uint8_t>(game::kLocked);
    if (locked == 0 || interfaceNumber == 0x2C) return false;
    if (interfaceNumber >= 0x20) return true;
    locked = 0;
    return false;
}

// every active manager opens the interface asked for; *served = 1 when one did
inline void __fastcall servicePendingRequests(uint8_t* served, int /*edx*/) {
    constexpr uint32_t managers[] = {game::kFrontEndManagers, game::kOnlineMenu, game::kMenu, game::kInGameManagers};
    for (const uint32_t address : managers) {
        FrontEndManager* const m = manager(address);
        if (m == nullptr || m->active == 0) continue;
        if (m->currentInterface == m->requestedInterface && m->currentArgument == m->requestedArgument) continue;
        openRequestedInterface(m);
        *served = 1;
    }
}

// switches all other managers off, this one on
inline void __fastcall activateManager(FrontEndManager* self, int /*edx*/) {
    ManagerSet* const all = ptr<ManagerSet>(game::kManagerSet);
    ManagerSetIterator it;
    it.node = all->head->left;
    it.set = all;
    while (it.node != all->head) {
        FrontEndManager* const other = it.node->manager;
        if (other != self) vcall<void, 0x0C>(other);
        game::treeIteratorIncrement(&it);
    }
    self->active = 1;
    if (self != manager(game::kInGameManagers)) openRequestedInterface(self);
}

// destructor; leaves the set of managers
inline void __fastcall destroyManagerBase(FrontEndManager* self, int /*edx*/) {
    self->vtable = game::kFrontEndManagerVtable;
    Ptr32<FrontEndManager> key = self;
    game::treeEraseKey(ptr<ManagerSet>(game::kManagerSet), &key);
    game::targetObserverDestruct(self->secondObserver);
    game::targetObserverDestruct(self->firstObserver);
}

inline void registerLocalisationTable(const char* name) {
    const TempString table(name);
    game::localizationRegisterTableName(global<Ptr32<void>>(game::kLocalization), &table);
}

inline void __cdecl registerLocalisationTables() {
    registerLocalisationTable("FE");
    registerLocalisationTable("FE_pc");
}

// screen number of a multiplayer interface, 0 = none
inline int32_t __stdcall mapInterfaceToScreen(int32_t interfaceNumber) {
    switch (interfaceNumber) {
    case 0x03: case 0x04: case 0x0B: return interfaceNumber;
    case 0x0F: case 0x10: case 0x11: case 0x12: case 0x13: return interfaceNumber + 1;
    case 0x14: case 0x15: case 0x16: case 0x17: case 0x18:
    case 0x19: case 0x1A: case 0x1B: case 0x1C: case 0x1D: return interfaceNumber + 2;
    case 0x1E: return 0x54;
    case 0x1F: return 0x5E;
    default: return 0;
    }
}

constexpr int32_t INTERFACE_LOBBY = 0x14, INTERFACE_KEEP_AS_IS = 0x1B;   // names guessed

inline bool lobbyIsOpenOrBelow(const FrontEndManager* self) {
    if (self->requestedInterface == INTERFACE_LOBBY) return true;
    for (uint32_t i = 0; i < self->interfaceStack.size(); ++i)
        if (self->interfaceStack.first[i] == INTERFACE_LOBBY) return true;
    return false;
}

// back from a battle: makes the multiplayer screens again and returns to the lobby when the player came from there
inline void __fastcall multiMenuOnSceneExit(FrontEndManager* self, int /*edx*/) {
    FileBlock block;
    {
        const TempString name("GVMultiMenu::SceneExit");
        game::fileBlockConstruct(&block, &name, 1);
    }
    createScreen<0xF8, game::kMultiMainMenuScreenConstruct>(&self->screens[0]);
    createScreen<0x100, game::kMultiModeSelectorScreenConstruct>(&self->screens[1]);
    createScreen<0x300, game::kMultiGameLobbyScreenConstruct>(&self->screens[2]);
    createScreen<0x2D0, game::kMultiSessionBrowserScreenConstruct>(&self->screens[3]);
    if (self->requestedInterface != INTERFACE_KEEP_AS_IS && lobbyIsOpenOrBelow(self)) game::multiMenuPopRequestInterfaceUpTo(self, INTERFACE_LOBBY);
    vcall<void, 0x08>(self);
    game::fileBlockDestroy(&block);
}

inline void reportLoadingProgress(float fraction) { game::loadingScreenReportProgress(fraction); }

// makes the option screens
inline void __fastcall initOptionsMenu(FrontEndManager* self, int /*edx*/) {
    FileBlock block;
    uint32_t builder[6];   // StringBuilder
    void* const begun = game::stringBuilderConstruct(builder);
    void* const name = game::stringBuilderAppendCString(begun, "GVOptions");
    game::fileBlockScopeConstruct(&block, name, 1);
    game::stringBuilderDestroy(builder);

    global<Ptr32<FrontEndManager>>(game::kMenu) = self;
    reportLoadingProgress(0.35f);
    createScreen<0x270, game::kOptionsScreenConstruct>(&self->screens[0]);
    reportLoadingProgress(0.37f);
    createScreen<0x30, game::kControlLayoutScreenConstruct>(&self->screens[1]);
    createScreen<0x250, game::kControlBindingScreenConstruct>(&self->screens[2]);
    game::frontEndManagerApplyInterfaceRequest(self, 0xC, 0);
    game::fileBlockDestroy(&block);
}

struct MoviePlayer {
    uint32_t vtable;
    uint8_t flag04, flag05;          // visible and wanted visible (guess), applied by CommitVisibility
};

// title picture with the theme movie
inline void __fastcall activateAttractScreen(FrontEndManager* self, int /*edx*/) {
    Ptr32<MoviePlayer>& player = global<Ptr32<MoviePlayer>>(game::kMoviePlayer);
    game::frontEndManagerActivate(self);
    setVisible(self->screens[0], 1);
    MoviePlayer* const movie = player;
    movie->flag04 = 1;
    movie->flag05 = 1;
    game::frontEndScreenCommitVisibility(movie);
    vcall<void, 0x18>(movie);
    const TempString file("movies/PacificTheme.bik");
    game::moviePlayerPlay(player, &file, 1, -902.0f, 1);   // -902 = depth (guess)
}

}  // namespace gui::library_hints
