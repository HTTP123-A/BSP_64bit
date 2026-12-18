// front_end_screens.h - the table of screens, requests for them, menu input
#pragma once
#include "../gui_common.h"

namespace gui::screens_core {

// ---------------------------------------------------------------- library pieces

// ---------------------------------------------------------------- the Game object (only what is used here)

inline void* xenonManager() { return global<Ptr32<void>>(game::kUsers); }
inline void* menuManager() { return global<Ptr32<void>>(game::kOnlineMenu); }
inline uint32_t activeUserSlot() { return game::xenonSystemManagerGetActiveUserSlot<uint32_t>(xenonManager()); }

// ---------------------------------------------------------------- front-end screens

struct PagedScreen : Screen { Ptr32<void> page; };
inline PagedScreen* screenAt(int32_t index) { return global<Ptr32<PagedScreen>>(game::kScreens + 4u * static_cast<uint32_t>(index)); }

using PageList = Vector<Ptr32<PageWidget>>;
static_assert(sizeof(PageList) == 16);

// the prompt ("are you sure?") screen, made at the first use under the singleton lock
inline void* __cdecl getPromptScreen() {
    Ptr32<uint8_t>& instance = global<Ptr32<uint8_t>>(game::kPromptScreen);
    return singleton(instance, [&instance] {
        void* const memory = allocate(0x290);
        instance = memory != nullptr ? game::menuPromptScreenConstruct(memory) : nullptr;
        uint8_t* const made = instance;
        game::singletonLifetimeRegister(singletonManager(), made != nullptr ? made + 0xC : nullptr);   // the base class that is deleted at the end of the program
    });
}

inline void __fastcall closeScreen(PagedScreen* self, int /*edx*/) {
    if (self->shown != 0) vcall<void, 0x1C>(self);
    self->active = 0;
    self->shown = 0;
    game::frontEndScreenCommitVisibility(self);
}

struct InterfaceRequest {
    uint32_t vtable;
    uint32_t observerLinks[3];       // +4
    uint8_t active;                  // +10
    uint8_t unknown11[3];
    Ptr32<void> target;              // +14
};
static_assert(sizeof(InterfaceRequest) == 0x18);

// an observer of "target"
inline InterfaceRequest* __fastcall constructRequest(InterfaceRequest* self, int /*edx*/, void* target) {
    self->observerLinks[0] = 0;
    self->observerLinks[1] = 0;
    self->observerLinks[2] = 0;
    self->vtable = game::kInterfaceRequestVtable;
    self->target = target;
    self->active = 1;
    if (target != nullptr) game::observerRegisterPair(target, self);
    return self;
}

// park = true moves the pages of all screens but the listed ones out of sight (x - 1000),
// otherwise (and always for the listed ones) parked pages come back
inline void __stdcall parkScreens(const Vector<int32_t>* keptScreens, uint8_t park) {
    for (int32_t screen = 0; screen < kScreenCount; ++screen) {
        bool kept = false;
        for (uint32_t i = 0; i < game::screenCount(keptScreens); ++i) {
            if (screen == keptScreens->first[i]) kept = true;
        }
        const PagedScreen* const object = screenAt(screen);
        if (object == nullptr) continue;
        PageList pages;
        pages.first = nullptr;
        pages.last = nullptr;
        pages.capacityEnd = nullptr;
        vcall<void, 0x24>(object, &pages);                                       // the screen adds its pages
        const bool hide = park != 0 && !kept;
        for (uint32_t i = 0; i < pages.size(); ++i) {
            if (pages.first[i] == nullptr) continue;
            if ((pages.first[i]->parked != 0) == hide) continue;
            pages.first[i]->parked = hide ? 1 : 0;
            Vec3 scratch;
            const Vec3* const now = resolvedPosition(pages.first[i], &scratch);
            const Vec3 moved = {hide ? now->x - 1000.0f : now->x + 1000.0f, now->y + 0.0f, now->z + 0.0f};
            game::guiWidgetSetResolvedPosition(static_cast<PageWidget*>(pages.first[i]), &moved);
        }
        if (pages.first != nullptr) freeMemory(pages.first);
    }
}

// updates the whole GUI, or only the pages of the prompt, the overlay and the movie player
// while the game is blocked or a prompt is open
inline void __fastcall updateActiveScreens(Game* self, int /*edx*/) {
    const uint8_t& blocked = global<uint8_t>(game::kBlocked);
    const Ptr32<PagedScreen>& overlay = global<Ptr32<PagedScreen>>(game::kPleaseWait);
    if (blocked == 0 && promptScreen()->active == 0 && overlay->active == 0) {
        void* const manager = guiManager();
        game::guiManagerUpdate(manager, self->frameTime, 0);
        return;
    }
    PageList pages;
    pages.first = nullptr;
    pages.last = nullptr;
    pages.capacityEnd = nullptr;
    Ptr32<void> page;
    if (blocked == 0) {
        if (promptScreen()->active != 0) game::frontEndScreenCollectVisiblePages(promptScreen(), &pages);
        if (overlay->active != 0) {
            page = overlay->page;
            game::collectChildren(&pages, &page);
        }
    }
    page = static_cast<const Ptr32<void>*>(static_cast<void*>(global<Ptr32<void>>(game::kMoviePlayer)))[7];              // the movie player's page
    game::collectChildren(&pages, &page);
    if (global<uint32_t>(game::kInGameManagers) == 0 && global<uint32_t>(game::kFrontEndManagers) != 0) {
        NativeString name;
        game::nativeStringAssign<void>(&name, "FE_main");
        void* const manager = guiManager();
        page = game::guiManagerLoadPage<void*>(manager, &name, 1, 0);
        game::collectChildren(&pages, &page);
        releaseString(name);
    }
    const float frameTime = self->frameTime;
    PageList copy;                                                               // passed by value; the callee destroys it
    game::copyPages<void>(&copy, &pages);
    void* const manager = guiManager();
    game::guiManagerUpdatePageList(manager, copy, frameTime);
    if (pages.first != nullptr) freeMemory(pages.first);
}

// five request lists (priority 5 first); the highest priority with an exclusive screen
// decides which screens stay wanted
inline void __cdecl recomputeRequests() {
    uint8_t requested[96];
    std::memset(requested, 0, kScreenCount);
    int32_t& activePriority = global<int32_t>(game::kActivePriority);
    activePriority = 1;
    for (int32_t priority = 5; priority >= 1; --priority) {
        const Vector<int32_t>* const requests = ptr<Vector<int32_t>>(game::kPriorityLists + 0x10 * static_cast<uint32_t>(priority));
        for (uint32_t i = 0; i < game::requestCount(requests); ++i) {
            const int32_t index = requests->first[i];
            const PagedScreen* const screen = screenAt(index);
            if (screen == nullptr) continue;
            if (priority > activePriority && vcall<bool, 8>(screen)) activePriority = priority;      // exclusive (guess)
            requested[index] |= static_cast<uint8_t>(priority >= activePriority);
        }
    }
    // first the screens that go, then those that come; a screen that answers true manages itself
    for (int32_t i = 0; i < kScreenCount; ++i) {
        PagedScreen* const screen = screenAt(i);
        if (screen != nullptr && !vcall<bool, 4>(screen) && requested[i] == 0) screen->active = 0;
    }
    for (int32_t i = 0; i < kScreenCount; ++i) {
        PagedScreen* const screen = screenAt(i);
        if (screen != nullptr && !vcall<bool, 4>(screen) && requested[i] != 0) screen->active = 1;
    }
}

// ---------------------------------------------------------------- menu input
struct ActionState {                 // 0x30 bytes per action
    uint8_t unknown00[0x1C];
    float previousValue;             // +1C
    uint8_t previousActive;          // +20
    uint8_t unknown21[3];
    float value;                     // +24
    uint8_t active;                  // +28
    uint8_t unknown29[7];
};
static_assert(sizeof(ActionState) == 0x30 && offsetof(ActionState, active) == 0x28);

inline const ActionState* actionState(int32_t action) {
    return reinterpret_cast<const ActionState*>(actionTable()) + action;
}

// true when a menu action was just pressed (then 0.4 s pause) or repeats (every 0.1 s);
// asks for the matching menu sound
inline bool __fastcall actionEdgeOrRepeat(Game* self, int /*edx*/, int32_t action) {
    void* const nextRepeatTimes = ptr<void>(game::kNextRepeatTimes);                           // map action -> time of the next repeat
    const ActionState* state = actionState(action);
    const bool pressed = state->active != 0 && state->value > 0.0f && !(state->previousActive != 0 && state->previousValue > 0.0f);
    int32_t key = action;
    if (pressed) {
        const float next = self->clock + 0.4f;
        *game::repeatTimeOfKey(nextRepeatTimes, &key) = next;
    } else {
        state = actionState(action);
        if (state->active == 0 || !(state->value > 0.0f)) return false;
        float* const next = game::repeatTimeOfKey(nextRepeatTimes, &key);
        const float now = self->clock;
        if (!(now > *next)) return false;
        *next = now + 0.1f;
    }
    uint32_t sound = 0;                                                          // byte of the sound request queue
    if (action == 0x4B) sound = 0x1B;                                            // back (guess)
    else if (action == 0x4A || (action >= 0x4E && action <= 0x55)) sound = 0x1A; // accept and the other buttons (guess)
    else if (action == 0x46 || action == 0x47 || action == 0x4C || action == 0x4D || action == 0x57 || action == 0x58) sound = 0x19;   // move (guess)
    if (sound != 0) requestSound(sound);
    return true;
}

}  // namespace gui::screens_core
