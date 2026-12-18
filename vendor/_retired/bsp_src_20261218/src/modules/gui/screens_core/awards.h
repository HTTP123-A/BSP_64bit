// awards.h - awards and texts
#pragma once
#include "../gui_common.h"

namespace gui::screens_core {

// ---------------------------------------------------------------- awards and texts
struct LocalisedEntry {
    uint8_t flag00;
    uint8_t unknown01[3];
    uint32_t value04;
    uint32_t length;                 // +8: a wide string, length without the 0
    Ptr32<uint16_t> text;            // +C
    uint32_t values[20];             // +10
};
static_assert(sizeof(LocalisedEntry) == 0x60);

inline LocalisedEntry* __fastcall assignLocalised(LocalisedEntry* self, int /*edx*/, const LocalisedEntry* other) {
    self->flag00 = other->flag00;
    self->value04 = other->value04;
    if (self != other) {
        game::wideStringResize(&self->length, other->length, 1);
        if (other->length != 0) {
            const uint16_t* from = other->text;
            uint16_t* to = self->text;
            uint16_t letter;
            do {
                letter = *from++;
                *to++ = letter;
            } while (letter != 0);
        }
    }
    for (int i = 0; i < 20; ++i) self->values[i] = other->values[i];
    return self;
}

struct HintDeque {
    uint32_t unknown00;
    Ptr32<Ptr32<NativeString>> blocks;   // +4: two strings per block
    uint32_t blockCount;             // +8
    uint32_t offset;                 // +C: index of the first string
    uint32_t size;                   // +10
};
static_assert(offsetof(HintDeque, size) == 0x10);

// destructor of a std::deque<NativeString>
inline void __fastcall destroyHintDeque(HintDeque* self, int /*edx*/) {
    while (self->size != 0) {
        const uint32_t last = self->size + self->offset - 1;
        uint32_t block = last / 2;
        if (self->blockCount <= block) block -= self->blockCount;                // the blocks form a ring
        releaseString(self->blocks[block][last & 1]);
        if (--self->size == 0) self->offset = 0;
    }
    for (uint32_t i = self->blockCount; i > 0;) {
        --i;
        if (self->blocks[i] != nullptr) freeMemory(self->blocks[i]);
    }
    if (self->blocks != nullptr) freeMemory(self->blocks);
    self->blocks = nullptr;
    self->blockCount = 0;
}

struct AnyTree { uint32_t unknown00; Ptr32<Ptr32<void>> head; uint32_t size; };                   // head[0] = first node
struct AnyList { uint32_t unknown00; Ptr32<void> head; uint32_t size; };
struct AwardTracker {
    uint32_t vtable;
    uint32_t unknown04;
    NativeString text08, text10;
    uint32_t unknown18;
    NativeString text1C;
    uint32_t unknown24;
    NativeString text28;
    AnyTree tree30, tree3C;
    AnyList list48, list54;
    NativeString text60;
    HintDeque hints;                 // +68
    AnyTree tree7C, tree88, tree94;
};
static_assert(offsetof(AwardTracker, text1C) == 0x1C && offsetof(AwardTracker, tree30) == 0x30 && offsetof(AwardTracker, list54) == 0x54 && offsetof(AwardTracker, text60) == 0x60);
static_assert(offsetof(AwardTracker, hints) == 0x68 && offsetof(AwardTracker, tree7C) == 0x7C && offsetof(AwardTracker, tree94) == 0x94);

// the inlined destructor of a library tree
template <uint32_t ERASE_RANGE> inline void destroyTree(AnyTree* tree) {
    uint32_t scratch[2];                                                         // the iterator that erase(begin, end) gives back
    Ptr32<void>* const head = tree->head;
    thiscall<void, ERASE_RANGE>(tree, &scratch, tree, static_cast<void*>(head[0]), tree, head);
    freeMemory(tree->head);
    tree->head = nullptr;
    tree->size = 0;
}
inline void destroyStringList(AnyList* list) {
    game::pooledStringListClearStorage(list);
    freeMemory(list->head);
    list->head = nullptr;
}

// destructor
inline void __fastcall destroyAwardTracker(AwardTracker* self, int /*edx*/) {
    destroyTree<game::kFreePresenceTree>(&self->tree94);
    destroyTree<game::kFreePresenceTree>(&self->tree88);
    destroyTree<game::kFreePresenceTree>(&self->tree7C);
    game::awardTrackerDrainHintDeque(&self->hints);
    releaseString(self->text60);
    destroyStringList(&self->list54);
    destroyStringList(&self->list48);
    destroyTree<game::kStringScalarTreeEraseRangeN1C>(&self->tree3C);
    destroyTree<game::kFreeProviderTree>(&self->tree30);
    releaseString(self->text28);
    releaseString(self->text1C);
    releaseString(self->text10);
    releaseString(self->text08);
    global<uint32_t>(game::kPresenceInstance) = 0;                                              // the singleton is gone
    self->vtable = game::kSingletonBaseVtable;
}

}  // namespace gui::screens_core
