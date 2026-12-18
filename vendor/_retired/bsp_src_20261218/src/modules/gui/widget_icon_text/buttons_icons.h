// buttons_icons.h - buttons and icons with their pools
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::widget_icon_text {

// ==== buttons

// memory for one button from the button pool
inline GuiButton* __cdecl allocateButton() { return game::guiButtonPoolAllocate(ptr<void>(game::kAllocateButton)); }

// puts a button's place back on the free list of its block
inline void __fastcall freeButton(Pool<GuiButton>* self, int /*edx*/, GuiButton* button) {
    self->lock.enter();
    const uint32_t blockIndex = button->poolBlock;
    PoolBlock<GuiButton>* const block = self->blocks[blockIndex];
    const int32_t distance = static_cast<int32_t>(addressOf(button) - addressOf(block));
    block->freePlaces[block->freeCount] = static_cast<uint16_t>(distance >> 8);                                         // sizeof(GuiButton) = 256
    block->freeCount += 1;
    if (blockIndex < self->firstWithRoom) self->firstWithRoom = blockIndex;
    self->lock.leave();
}

// a place for a button; makes a new block of 64 when all are full
inline GuiButton* __fastcall allocateFromButtonPool(Pool<GuiButton>* self, int /*edx*/) {
    self->lock.enter();
    if (self->firstWithRoom == NO_BLOCK) {
        self->firstWithRoom = self->blockCount;
        PoolBlock<GuiButton>* newBlock = game::allocate<PoolBlock<GuiButton>*>(static_cast<uint32_t>(sizeof(PoolBlock<GuiButton>)));
        if (newBlock != nullptr) newBlock = game::guiButtonPoolInitBlock<PoolBlock<GuiButton>*>(newBlock, self->firstWithRoom);
        if (self->blockCount == self->blockCapacity) {
            const uint32_t capacity = self->blockCapacity * 2 + 2;
            self->blockCapacity = capacity;
            auto* const grown = game::allocateArray<Ptr32<PoolBlock<GuiButton>>*>(capacity * 4);
            for (uint32_t i = 0; i < self->blockCount; ++i) grown[i] = self->blocks[i];
            if (self->blocks != nullptr) freeArray(self->blocks);
            self->blocks = grown;
        }
        self->blocks[self->blockCount] = newBlock;
        self->blockCount += 1;
    }
    PoolBlock<GuiButton>* const block = self->blocks[self->firstWithRoom];
    block->freeCount -= 1;
    GuiButton* const button = block->widgetAt(block->freePlaces[block->freeCount]);
    if (block->freeCount == 0) self->findRoom(self->firstWithRoom + 1);
    self->lock.leave();
    return button;
}

// a new block of 64 text widgets, all free, the first place on top
inline PoolBlock<GuiText>* __fastcall constructTextBlock(PoolBlock<GuiText>* self, int /*edx*/, uint32_t blockIndex) {
    self->freeCount = 64;
    for (uint32_t i = 0; i < 64; ++i) {
        self->freePlaces[i] = static_cast<uint16_t>(63 - i);
        self->widgetAt(i)->poolBlock = blockIndex;
    }
    return self;
}

// ==== pool of the icons

// frees all blocks and takes the pool out of the chain of pools
inline void __fastcall destroyIconPool(Pool<GuiIcon>* self, int /*edx*/) {
    self->vtable = game::kIconPoolVtable;
    for (uint32_t i = 0; i < self->blockCount; ++i) freeMemory(self->blocks[i]);
    if (self->blocks != nullptr) freeArray(self->blocks);
    while (self->lock.held > 0) self->lock.leave();
    callImport<void>(game::kImportDeleteCriticalSection, &self->lock);
    self->vtable = game::kPoolBaseVtable;
    if (self->previous != nullptr) self->previous->next = self->next;
    else global<Ptr32<PoolListElement>>(game::kLastPool) = self->next;
    if (self->next != nullptr) self->next->previous = self->previous;
}

// frees blocks without a used place; the last block moves into the gap
inline void __fastcall trimIconPool(Pool<GuiIcon>* self, int /*edx*/) {
    uint32_t i = 0;
    while (i < self->blockCount) {
        PoolBlock<GuiIcon>* const block = self->blocks[i];
        if (block->freeCount != 64) {
            ++i;
            continue;
        }
        freeMemory(block);
        self->blocks[i] = self->blocks[self->blockCount - 1];
        self->blockCount -= 1;
        if (i < self->blockCount) {
            PoolBlock<GuiIcon>* const moved = self->blocks[i];
            for (uint32_t place = 0; place < 64; ++place) moved->widgetAt(place)->poolBlock = i;
        }
    }
    self->findRoom(0);
}

// ==== icons

inline void __fastcall rebuildCurrentState(GuiIcon* self, int /*edx*/) {
    selectState(self, self->currentState);
}

// turns the icon and switches to the planned state when its time has come
inline void __fastcall updateIcon(GuiIcon* self, int /*edx*/, float seconds) {
    game::guiWidgetUpdate(self, seconds);
    const float speed = self->rotationSpeed;
    if (speed != 0.0f) vcall<void, 0x44>(self, speed * seconds + self->value48);                                        // SetRotate
    const float delay = self->nextStateDelay;
    if (delay > 0.0f) {
        const float left = delay - seconds;
        self->nextStateDelay = left;
        if (left <= 0.0f) {
            vcall<void, 0x88>(self, static_cast<uint32_t>(self->nextState), 0, 1.0f);                                   // SelectState
            self->nextStateDelay = 0.0f;
        }
    }
}

// shows a state, mixed with a second one; nothing happens when that is already shown
inline void __fastcall selectIconState(GuiIcon* self, int /*edx*/, uint32_t state, uint32_t blendState, float blendAmount) {
    const float amount = 0.0f > blendAmount ? 0.0f : blendAmount > 1.0f ? 1.0f : blendAmount;
    const int32_t index = static_cast<int16_t>(state);
    const bool sameState = static_cast<uint16_t>(state) == self->currentState
        || (static_cast<uint32_t>(index) >= self->states.size() && self->filterAllowed != 0);
    if (sameState && self->blendState == blendState && self->blendAmount == amount) return;
    self->blendAmount = amount;
    self->blendState = blendState;
    selectState(self, state);
}

// the size of the widget and of the state on show
inline void __fastcall setIconSize(GuiIcon* self, int /*edx*/, const Vec2* size) {
    game::guiWidgetSetSize(self, size);
    if (self->currentState == 0xFFFF) return;
    self->states.first[static_cast<int16_t>(self->currentState)].size = *size;
    applyFilter(self);
}

// an empty mesh for the node, position 0
inline void __fastcall createIconGeometry(GuiIcon* self, int /*edx*/) {
    if (self->flag74 == 0) {
        SceneNode* const node = self->sceneNode;
        void* const memory = game::meshObjectAllocationContextEntry(ptr<void>(0xBC));                                                // size in ecx
        Counted* const mesh = memory != nullptr ? game::meshObjectConstruct<Counted*>(memory) : nullptr;
        game::generatedModelSetGeometry(node, 0, mesh, -1.0f, -1.0f);
        releaseReference(mesh);
    }
    const Vec3 origin = {0.0f, 0.0f, 0.0f};
    game::guiWidgetSetLocalPositionAndBounds(self, &origin);
}

// false = drawn pixel by pixel, because nothing scales or turns the picture
inline bool __fastcall iconPrefersBilinear(GuiIcon* self, int /*edx*/) {
    if (self->filterAllowed == 0 || self->name104.length != 0) return false;
    if (global<Ptr32<Display>>(game::kDisplay)->nativeResolution != 0 && self->value48 == 0.0f && self->scale[0] == 1.0f && self->scale[1] == 1.0f) {
        const int32_t index = static_cast<int16_t>(self->currentState);
        const void* const state = game::iconStateAt(&self->states, index);                                // states[index], checked
        if (game::guiIconStateDiffersFromNativeSize(state) == 0) return false;
    }
    return true;
}

inline void __fastcall setIconRotation(GuiIcon* self, int /*edx*/, float angle) {
    game::guiWidgetSetRotate(self, angle);
    if (prefersBilinear(self) != self->bilinearFilter) applyFilter(self);
}

inline void __fastcall setIconScale(GuiIcon* self, int /*edx*/, const Vec2* scale) {
    game::guiWidgetSetScale(self, scale);
    if (prefersBilinear(self) != self->bilinearFilter) applyFilter(self);
}

inline GuiIcon* __fastcall copyConstructIcon(GuiIcon* self, int /*edx*/, const GuiIcon* other) {
    copyConstructBase(self, other);
    self->vtable = game::kGuiIconVtable;
    self->currentState = other->currentState;
    game::copyIconStates(&self->states, &other->states);                                                            // copy constructor of the vector
    self->filterAllowed = other->filterAllowed;
    self->loadsDelayed = other->loadsDelayed;
    self->name104.length = 0;                                                                                           // this name is not copied
    self->name104.text = nullptr;
    self->flag10C = other->flag10C;
    self->blendState = other->blendState;
    self->blendAmount = other->blendAmount;
    for (int i = 0; i < 4; ++i) self->value118[i] = other->value118[i];
    self->nextStateDelay = other->nextStateDelay;
    self->nextState = other->nextState;
    self->rotationSpeed = other->rotationSpeed;
    self->bilinearFilter = other->bilinearFilter;
    selectState(self, self->currentState);
    return self;
}

inline void __fastcall destroyIcon(GuiIcon* self, int /*edx*/) {
    self->vtable = game::kGuiIconVtable;
    game::guiIconDelayedLoadsCancelOwner(getDelayedLoads(), self);
    freeString(self->name104);
    game::destroyIconStates(&self->states);                                                                            // destructor of the vector
    destroyBase(self);
}

// destroys, with bit 0 also gives the memory back to the pool
inline GuiIcon* __fastcall deleteIcon(GuiIcon* self, int /*edx*/, uint32_t flags) {
    game::guiIconDestroy(self);
    if (flags & 1) game::guiIconPoolFree(ptr<void>(game::kGuiIconPool), self);
    return self;
}

// a new state with its texture; returns its number.
// Without pivot / size those of the widget are used; a size of 0 x 0 becomes the size of the picture.
inline int32_t __fastcall addIconState(GuiIcon* self, int /*edx*/, const NativeString* textureName, const UvRect* uv, const Vec2* givenPivot, const Vec2* givenSize) {
    Vec2 pivot = givenPivot != nullptr ? *givenPivot : Vec2{self->pivot[0], self->pivot[1]};
    Vec2 size = givenSize != nullptr ? *givenSize : Vec2{self->size[0], self->size[1]};
    UvRect resolvedUv = {0.0f, 0.0f, 1.0f, 1.0f};

    GuiIconState state;
    state.texture = nullptr;
    state.resolvedUv = {0.0f, 0.0f, 1.0f, 1.0f};
    state.size = {0.0f, 0.0f};
    state.loading = 0;
    state.flag3D = 0;
    copyConstruct(&state.textureName, textureName);
    state.uv = *uv;
    state.pivot = pivot;

    if (self->loadsDelayed == 0) {
        const void* const manager = game::guiManagerGetOrCreate<const void*>();
        state.texture = game::guiResolveTextureAndAtlasUV<void*>(manager, textureName, &resolvedUv, &size, 1.0f);
        game::guiIconStateSetResolvedUV(&state, resolvedUv.u0, resolvedUv.v0, resolvedUv.u1, resolvedUv.v1);
        if (size.x == 0.0f && size.y == 0.0f) {
            // BSP_GuiIcon_NativeSizeFromTexture; the first argument is the place for the answer
            size = *game::guiIconNativeSizeFromTexture(&pivot, state.texture, &state.resolvedUv);
        }
    } else {
        game::guiIconStateSetDelayedPlaceholder(&state);
    }
    state.size = size;
    game::iconStatesPushBack(&self->states, &state);
    const int32_t index = static_cast<int32_t>(self->states.size()) - 1;
    game::guiTextureRefRelease(&state);                                                                                   // destructor of the state
    return index;
}

}  // namespace gui::widget_icon_text
