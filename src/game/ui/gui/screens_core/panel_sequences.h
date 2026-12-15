// panel_sequences.h - timed sequences of panels
#pragma once
#include "../gui_common.h"

namespace gui::screens_core {

// ---------------------------------------------------------------- panel sequences: std::map<name, SequenceEntry>
struct SequenceEntry {
    uint32_t vtable;
    uint8_t unknown04[0x10];
    Vector<Ptr32<void>> commands;    // +14
    uint32_t position;               // +24: next command
    Vector<uint8_t> slots;           // +28: elements of 0x14 bytes
    uint8_t discard;                 // +38: thrown away at the next step (guess)
};
static_assert(offsetof(SequenceEntry, position) == 0x24 && offsetof(SequenceEntry, slots) == 0x28 && offsetof(SequenceEntry, discard) == 0x38);

struct SequenceNode {
    Ptr32<SequenceNode> left, parent, right;
    uint8_t pair[0x48];              // +C: name and entry
    uint8_t colour;                  // +54
    uint8_t isHead;                  // +55
    uint8_t unknown56[2];
};
static_assert(sizeof(SequenceNode) == 0x58 && offsetof(SequenceNode, colour) == 0x54);
struct SequenceMap {
    uint32_t unknown00;
    Ptr32<SequenceNode> head;
    uint32_t size;
};
struct SequenceIterator {
    Ptr32<SequenceMap> owner;
    Ptr32<SequenceNode> node;
};

struct PanelOwner {
    uint8_t unknown00[0x1C];
    SequenceMap sequences;           // +1C
    NativeString current;            // +28: name of the running sequence
    uint8_t unknown30[4];
    int32_t state;                   // +34: 0 idle, 1 running, 2 changing over
};
static_assert(offsetof(PanelOwner, sequences) == 0x1C && offsetof(PanelOwner, current) == 0x28 && offsetof(PanelOwner, state) == 0x34);

inline void* voicePanel() { return inGame()->hint; }

// the inlined clear() of a library tree
inline void clearSequences(SequenceMap* map) {
    game::panelSequenceMapDestroySubtree(map, static_cast<SequenceNode*>(map->head->parent));
    map->head->parent = map->head;
    map->size = 0;
    map->head->left = map->head;
    map->head->right = map->head;
}

// destructor
inline void __fastcall destroyEntry(SequenceEntry* self, int /*edx*/) {
    self->vtable = game::kPanelSequenceEntryVtable;
    for (uint32_t i = 0; i < self->commands.size(); ++i) {
        Ptr32<void>& command = self->commands.first[i];
        if (command != nullptr) {
            vcall<void, 0>(command, 1);                                          // delete
            command = nullptr;
        }
    }
    if (self->slots.first != nullptr) {
        uint8_t* slot = self->slots.first;
        uint8_t* const end = self->slots.last;
        for (; slot != end; slot += 0x14) game::panelSequenceSlotDestroy(slot);
        freeMemory(self->slots.first);
    }
    self->slots.first = nullptr;
    self->slots.last = nullptr;
    self->slots.capacityEnd = nullptr;
    if (self->commands.first != nullptr) freeMemory(self->commands.first);
    self->commands.first = nullptr;
    self->commands.last = nullptr;
    self->commands.capacityEnd = nullptr;
}

// a new tree node
inline SequenceNode* __stdcall buyNode(SequenceNode* left, SequenceNode* parent, SequenceNode* right, const void* pair, uint8_t colour) {
    SequenceNode* const node = static_cast<SequenceNode*>(allocate(sizeof(SequenceNode)));
    if (node != nullptr) {
        node->left = left;
        node->parent = parent;
        node->right = right;
        game::panelSequencePairCopyConstruct(&node->pair, pair);
        node->colour = colour;
        node->isHead = 0;
    }
    return node;
}

inline SequenceIterator* __fastcall eraseRange(SequenceMap* self, int /*edx*/, SequenceIterator* out, SequenceMap* firstOwner, SequenceNode* firstNode,
    SequenceMap* lastOwner, SequenceNode* lastNode) {
    (void)lastOwner;                                                             // only looked at by the library's checks
    if (firstNode == self->head->left && lastNode == self->head) {               // everything
        clearSequences(self);
        SequenceNode* const begin = self->head->left;
        out->owner = self;
        out->node = begin;
        return out;
    }
    SequenceIterator first = {firstOwner, firstNode};
    while (first.node != lastNode) {
        const SequenceIterator erased = first;
        game::nextHint(&first);                                        // ++first
        SequenceIterator scratch;
        game::panelSequenceMapEraseIterator(self, &scratch, static_cast<SequenceMap*>(erased.owner), static_cast<SequenceNode*>(erased.node));
    }
    out->owner = first.owner;
    out->node = first.node;
    return out;
}

inline void __fastcall resetPanelOwner(PanelOwner* self, int /*edx*/) {
    clearSequences(&self->sequences);
    resizeString(&self->current, 0, false);
    if (self->current.text != nullptr) std::memcpy(self->current.text, "", self->current.length);
    game::panelOwnerStopVoice(voicePanel());
    self->state = 0;
}

inline SequenceEntry* currentEntry(PanelOwner* owner) { return game::panelSequenceMapLookupOrInsert(&owner->sequences, &owner->current); }   // map[name]

// takes the running sequence out of the map and forgets its name
inline void dropCurrent(PanelOwner* owner) {
    SequenceIterator scratch, erased;
    const SequenceIterator* const found = game::panelSequenceMapFind(&owner->sequences, &scratch, &owner->current);
    game::panelSequenceMapEraseIterator(&owner->sequences, &erased, static_cast<SequenceMap*>(found->owner), static_cast<SequenceNode*>(found->node));
    game::nativeStringAssignCString(&owner->current, "");
}

// one step of the panel talk; false = nothing is running
inline bool __fastcall advanceSequence(PanelOwner* self, int /*edx*/) {
    if (self->state == 0) {
        if (self->sequences.size == 0) return false;
    } else if (self->state == 2) {
        game::voicePanelResetRows(voicePanel());
    } else if (self->state == 1) {
        const SequenceEntry* const entry = currentEntry(self);
        if (entry->position >= entry->commands.size()) {
            dropCurrent(self);
        } else if (entry->discard != 0) {
            dropCurrent(self);
            return true;
        }
        NativeString previous;
        game::nativeStringCopyConstruct<void>(&previous, &self->current);
        game::panelSequenceSelectCurrent(self);
        if (self->current.length == 0) {
            game::voicePanelResetRows(voicePanel());
            self->state = 0;
            releaseString(previous);
            return false;
        }
        if (previous.length == 0) {
            game::voicePanelResetRows(voicePanel());
            if (static_cast<int32_t>(currentEntry(self)->position) > 0) game::panelSequenceConsumeCommands(self);
            else game::panelSequenceStep(self);
        } else if (game::nativeStringNotEqualCaseInsensitive(&previous, &self->current)) {        // another sequence now
            self->state = 2;
        } else {
            game::panelSequenceStep(self);
        }
        releaseString(previous);
        return true;
    } else {
        return false;
    }
    game::panelSequenceSelectCurrent(self);
    game::panelSequenceStep(self);
    self->state = 1;
    return true;
}

}  // namespace gui::screens_core
