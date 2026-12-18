// list_box.h - the list box and its memory pool
#pragma once
#include "../gui_common.h"

namespace gui::movcam_listbox {

// ---------------------------------------------------------------- memory pool of the list boxes
struct ListboxPoolBlock {
    struct Place {
        uint8_t object[0x17C];
        uint32_t owner;
    } places[16];
    uint16_t freePlaces[16];         // +1800
    uint16_t freeCount;              // +1820
};
static_assert(offsetof(ListboxPoolBlock, freePlaces) == 0x1800 && offsetof(ListboxPoolBlock, freeCount) == 0x1820);
struct ListboxPool {
    uint32_t vtable;
    Ptr32<ListboxPool> next, prev;   // +04, +08: list of all pools
    uint8_t lock[0x18];              // +0C: a CRITICAL_SECTION
    int32_t lockDepth;               // +24
    Ptr32<Ptr32<void>> blocks;       // +28
    uint32_t blockCount;             // +2C
};
static_assert(offsetof(ListboxPool, lock) == 0xC && offsetof(ListboxPool, blockCount) == 0x2C);

// all 16 places of the block are free
inline ListboxPoolBlock* __fastcall initPoolBlock(ListboxPoolBlock* self, int /*edx*/, uint32_t owner) {
    self->freeCount = 16;
    for (uint32_t i = 0; i < 16; ++i) {
        self->freePlaces[i] = static_cast<uint16_t>(15 - i);
        self->places[i].owner = owner;
    }
    return self;
}

inline void __fastcall destroyPool(ListboxPool* self) {
    self->vtable = game::kGuiWidgetD5BBF8PoolVtable;
    for (uint32_t i = 0; i < self->blockCount; ++i) freeMemory(static_cast<Ptr32<void>*>(self->blocks)[i]);
    if (self->blocks != nullptr) freeArray(self->blocks);
    while (self->lockDepth > 0) {
        --self->lockDepth;
        callImport<void>(game::kImportLeaveCriticalSection, static_cast<uint8_t*>(self->lock));
    }
    callImport<void>(game::kImportDeleteCriticalSection, static_cast<uint8_t*>(self->lock));
    self->vtable = game::kPoolBaseVtable;
    if (self->next != nullptr) self->next->prev = self->prev;
    else global<Ptr32<ListboxPool>>(game::kLastPool) = self->prev;
    if (self->prev != nullptr) self->prev->next = self->next;
}

// ---------------------------------------------------------------- the list box
struct WidgetIterator { Ptr32<WidgetList> list; Ptr32<WidgetListNode> node; };
struct Listbox : GuiWidget {         // vtable: 80h = selection changed(bool), 8Ch = may the selection move?
    uint8_t unknownE4[8];
    uint32_t valueEC;
    uint8_t unknownF0[0xC];
    WidgetList items;                // +FC
    WidgetIterator selection;        // +108
    uint32_t value110, value114;
    int32_t value118;
    uint8_t flag11C, flag11D, flag11E;
    uint8_t isHorizontal;            // +11F
    uint8_t flag120, flag121;
    uint8_t unknown122[2];
    float values124[5];
    uint8_t flag138;
    uint8_t unknown139[3];
    float value13C;
    uint8_t flag140, flag141;
    uint8_t unknown142[2];
    uint32_t value144;
    uint8_t isPaged;                 // +148
    uint8_t flag149, flag14A, unknown14B;
    WidgetList allItems;             // +14C: every item; items holds only those of the page
    uint32_t pageSize;               // +158
    Ptr32<GuiWidget> backwardIcon;   // +15C
    Ptr32<GuiWidget> forwardIcon;    // +160
    uint32_t firstOfPage;            // +164 (guess)
    float value168;
    uint8_t unknown16C[4];
    uint32_t value170, value174, value178;
};
static_assert(offsetof(Listbox, valueEC) == 0xEC && offsetof(Listbox, items) == 0xFC && offsetof(Listbox, selection) == 0x108 && offsetof(Listbox, isHorizontal) == 0x11F);
static_assert(offsetof(Listbox, values124) == 0x124 && offsetof(Listbox, value144) == 0x144 && offsetof(Listbox, allItems) == 0x14C && offsetof(Listbox, value170) == 0x170);

inline void selectionChanged(Listbox* box) { vcall<void, 0x80>(box, 0); }
inline WidgetListNode* newSentinel(WidgetList* list) { return game::guiListAllocateSentinel(list); }
inline void unlink(WidgetListNode* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
    freeMemory(node);
}

// std::list::remove
inline void __fastcall listRemove(WidgetList* self, int /*edx*/, const Ptr32<GuiWidget>* value) {
    GuiWidget* const wanted = *value;
    WidgetListNode* const end = self->head;
    for (WidgetListNode* node = end->next; node != end;) {
        if (node->widget != wanted) {
            node = node->next;
            continue;
        }
        WidgetListNode* const next = node->next;
        if (node != self->head) {
            unlink(node);
            --self->size;
        }
        node = next;
    }
}

// hides and forgets all items of the page
inline void __fastcall clearItems(Listbox* self) {
    const uint32_t kept = self->value114;
    self->value114 = 0;
    while (self->items.size != 0) {
        vcall<void, 0x34>(static_cast<GuiWidget*>(self->items.head->next->widget), 0);      // SetVisible(false)
        WidgetListNode* const front = self->items.head->next;
        if (front != self->items.head) {
            unlink(front);
            --self->items.size;
        }
    }
    self->selection = {&self->items, self->items.head};
    self->value110 = 0;
    self->value114 = kept;
    selectionChanged(self);
}

inline void __fastcall selectFirstSelectable(Listbox* self) {
    for (WidgetListNode* node = self->items.head->next; node != self->items.head; node = node->next) {
        if (node->widget->flag77 != 0) continue;
        self->selection = {&self->items, node};
        selectionChanged(self);
        return;
    }
}

// the selection goes to the next or previous item that may be selected
inline void __fastcall navigateOneStep(Listbox* self, int /*edx*/, uint32_t forward) {
    if (!vcall<bool, 0x8C>(self)) {
        self->selection = {&self->items, self->items.head};
        selectionChanged(self);
        return;
    }
    if (isSet(forward)) {
        const uint32_t selected = game::listSelectedIndex(self);
        if (selected == game::listRowWidget<uint32_t>(self, self->items.size - 1)) return;  // the last one
        game::selectionNext(&self->selection);                                        // to the next one that may be selected
        if (self->selection.node->widget->flag77 != 0) {
            game::selectionBack(&self->selection);                                    // none: back
            return;
        }
    } else {
        if (self->selection.node == self->items.head->next) return;
        self->selection.node = self->selection.node->prev;
        if (self->selection.node->widget->flag77 != 0) {
            game::selectionNext(&self->selection);
            return;
        }
    }
    selectionChanged(self);
}

inline Listbox* __fastcall constructListbox(Listbox* self) {
    game::uiContextConstruct(self, 11);                                                    // the widget; 11 = its type
    self->vtable = game::kGuiListboxVtable;
    WidgetListNode* const head = newSentinel(&self->items);
    self->items.head = head;
    self->items.size = 0;
    self->selection = {&self->items, head};
    self->flag120 = 1;
    self->value110 = self->value114 = 0;
    self->value118 = -1;
    self->flag11C = self->flag11D = self->flag11E = self->isHorizontal = self->flag121 = 0;
    for (float& v : self->values124) v = 0.0f;
    self->flag149 = self->flag14A = 1;
    self->flag138 = 0;
    self->value13C = 0.0f;
    self->flag140 = self->flag141 = 0;
    self->value144 = 0;
    self->isPaged = 0;
    self->allItems.head = newSentinel(&self->allItems);
    self->allItems.size = 0;
    self->value170 = self->value174 = self->value178 = 0;
    return self;
}

inline void __cdecl layoutFinishedNoOp() {}

inline uint32_t __fastcall getTypeId(const GuiWidget* self) { return self->cloneFlagsIndex; }

inline void keepChildNamed(const Listbox* box, const char* literal, Ptr32<GuiWidget>* child) {
    NativeString name;
    game::nativeStringAssign<void>(&name, literal);                                        // NativeString from a text
    *child = findChild(box, &name);
    releaseString(name);
}

// keeps all items aside and shows pageSize of them at a time
inline void __fastcall enablePaging(Listbox* self, int /*edx*/, uint32_t pageSize) {
    self->valueEC = 0;
    self->isPaged = 1;
    WidgetListNode* const head = self->items.head;
    game::pointerListAssignRange(&self->allItems, &self->items, static_cast<WidgetListNode*>(head->next), &self->items, head, pageSize);
    self->pageSize = pageSize;
    const bool horizontal = self->isHorizontal != 0;
    keepChildNamed(self, horizontal ? "ScrollLeft_Icon" : "ScrollUp_Icon", &self->backwardIcon);
    keepChildNamed(self, horizontal ? "ScrollRight_Icon" : "ScrollDown_Icon", &self->forwardIcon);
    self->firstOfPage = 0;
    self->value168 = 0.0f;
    game::guiListboxSelectIndex(self, 0);
    game::guiListboxRebuildPage(self);
}

}  // namespace gui::movcam_listbox
