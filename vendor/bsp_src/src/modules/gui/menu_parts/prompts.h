// prompts.h - prompts
#pragma once
#include "../gui_common.h"
#include "credits.h"

namespace gui::menu_parts {

// ---------------------------------------------------------------- prompts

struct MenuPromptRecord {
    NativeString title;              // +00 (guess)
    int32_t state;                   // +08: 0 = empty, 3 = told nobody
    uint32_t callback;               // +0C: fastcall function told the answer
    NativeString text;               // +10 (guess)
    uint8_t flag18;
    uint8_t unknown19[7];
    uint32_t value20, value24, value28, value2C;
    float time;                      // +30 (guess)
    uint32_t value34;
    NativeString extraText;          // +38 (guess)
    uint8_t answered;                // +40 (guess): 0 = dismissing it puts it into the queue
    uint8_t unknown41[3];
    int32_t slot;                    // +44: 7 = none
};
static_assert(offsetof(MenuPromptRecord, text) == 0x10 && offsetof(MenuPromptRecord, value20) == 0x20 && offsetof(MenuPromptRecord, time) == 0x30);
static_assert(offsetof(MenuPromptRecord, extraText) == 0x38 && offsetof(MenuPromptRecord, slot) == 0x44 && sizeof(MenuPromptRecord) == 0x48);

struct PromptNode {
    Ptr32<PromptNode> next, prev;
    MenuPromptRecord record;         // +08
};
struct PromptList {                  // std::list
    uint32_t unknown00;
    Ptr32<PromptNode> head;
    uint32_t size;
};

struct MenuPromptScreen {
    uint32_t vtable, unknown04, widgetListenerVtable, listListenerVtable, thirdVtable;   // +08, +0C, +10: more base classes
    Ptr32<GuiWidget> page;           // +14
    uint8_t unknown18[0xC];
    Ptr32<GuiWidget> buttonList;     // +24
    uint8_t unknown28[0x18];
    uint32_t stringVectors[2][4];    // +40: two vectors of strings
    MenuPromptRecord slots[7];       // +60
    uint8_t unknown258[0xC];
    int32_t shownPrompt;             // +264 (guess)
    Vector<NativeString> freeTexts;  // +268 (guess)
    PromptList queue;                // +278
};
static_assert(offsetof(MenuPromptScreen, page) == 0x14 && offsetof(MenuPromptScreen, buttonList) == 0x24 && offsetof(MenuPromptScreen, slots) == 0x60);
static_assert(offsetof(MenuPromptScreen, shownPrompt) == 0x264 && offsetof(MenuPromptScreen, freeTexts) == 0x268 && offsetof(MenuPromptScreen, queue) == 0x278);

// selects the first button
inline void __fastcall focusFirstNavigation(MenuPromptScreen* self) {
    if (self->shownPrompt == 0) game::guiListboxSelectIndex(self->buttonList, 0);
}

// gives the text of a string back to the pool; text and length are read before the pool is asked for
inline void releaseMember(const NativeString& s) {
    char* const text = s.text;
    if (text == nullptr) return;
    const uint32_t bytes = s.length + 1;
    void* const pool = stringPool();
    game::sizedStoragePoolReturnBlock(pool, text, bytes, 1);
}

inline void __fastcall destroyPromptRecord(MenuPromptRecord* self) {
    releaseMember(self->extraText);
    releaseMember(self->text);
    releaseMember(self->title);
}

inline MenuPromptRecord* __fastcall copyConstructPromptRecord(MenuPromptRecord* self, int /*edx*/, const MenuPromptRecord* from) {
    copyConstructString(&self->title, &from->title);
    self->state = from->state;
    self->callback = from->callback;
    copyConstructString(&self->text, &from->text);
    self->flag18 = from->flag18;
    self->value20 = from->value20;
    self->value24 = from->value24;
    self->value28 = from->value28;
    self->value2C = from->value2C;
    self->time = from->time;
    self->value34 = from->value34;
    copyConstructString(&self->extraText, &from->extraText);
    self->answered = from->answered;
    self->slot = from->slot;
    return self;
}

inline void __fastcall clearPromptList(PromptList* self) {
    PromptNode* node = self->head->next;
    self->head->next = self->head;
    self->head->prev = self->head;
    self->size = 0;
    while (node != self->head) {
        PromptNode* const next = node->next;
        game::menuPromptRecordDestroy(&node->record);
        freeMemory(node);
        node = next;
    }
}

// gives the last waiting text to a button and takes it out of the list
inline void __fastcall prepareButton(MenuPromptScreen* self, int /*edx*/, const GuiWidget* button) {
    Vector<NativeString>* const texts = &self->freeTexts;
    if (texts->size() == 0) return;
    const uint32_t last = texts->size() - 1;
    setText(button, texts->first + last);
    if (texts->size() == 0) return;
    NativeString* const end = texts->last;
    game::nativeStringRangeDestroy(end - 1, end, texts, button);    // destroys one string; the last argument is an empty object of the library
    texts->last = texts->last - 1;
}

inline void __fastcall destructPromptScreen(MenuPromptScreen* self) {
    self->vtable = game::kMenuPromptScreenVtable;
    self->widgetListenerVtable = game::kPromptWidgetListenerVtable;
    self->listListenerVtable = game::kPromptListListenerVtable;
    self->thirdVtable = game::kPromptThirdVtable;
    void* const manager = guiManager();
    game::guiManagerRemoveAndDestroyPage(manager, self->page);
    game::menuPromptRecordListClear(&self->queue);
    freeMemory(self->queue.head);
    self->queue.head = nullptr;
    Vector<NativeString>* const texts = &self->freeTexts;
    if (texts->first != nullptr) {
        game::nativeStringRangeDestroy(static_cast<NativeString*>(texts->first), addressOf(static_cast<NativeString*>(texts->last)), texts, self);
        freeMemory(texts->first);
    }
    texts->first = nullptr;
    texts->last = nullptr;
    texts->capacityEnd = nullptr;
    game::destroyElements(&self->slots[0], 0x48, 7, game::kDestroyPromptSlot);                                      // destructor of every element
    game::destroyElements(&self->stringVectors[0], 0x10, 2, game::kDestroyStringVector);
    global<uint32_t>(game::kPromptScreen) = 0;                                                                     // the singleton pointer
    self->listListenerVtable = game::kSingletonBaseVtable;
    self->widgetListenerVtable = game::kTacticalLibraryScreenVtable;
    game::frontEndScreenDestruct(self);
}

// empties a slot. An unanswered prompt goes into the queue, an answered one tells its owner
inline void __fastcall dismissSlot(MenuPromptScreen* self, int /*edx*/, int32_t index) {
    constexpr int32_t kStateSilent = 3, kNoSlot = 7, kDismissed = 2;
    MenuPromptRecord* const slot = &self->slots[index];
    if (slot->state == 0) return;
    uint32_t callback = slot->callback;
    if (slot->state == kStateSilent || slot->answered == 0) callback = 0;
    if (slot->answered == 0) {
        PromptList* const queue = &self->queue;
        {                                                                // queue.push_back(MenuPromptRecord())
            MenuPromptRecord empty = {};
            empty.value28 = 1;
            empty.answered = 1;
            empty.slot = kNoSlot;
            PromptNode* const head = queue->head;
            PromptNode* const node = game::makePromptNode(queue, head, static_cast<PromptNode*>(head->prev), &empty);
            game::promptQueueGrow(queue, 1);                          // one more element
            head->prev = node;
            node->prev->next = node;
            game::menuPromptRecordDestroy(&empty);
        }
        MenuPromptRecord* const queued = &queue->head->prev->record;
        queued->slot = index;
        assignString(&queued->title, &slot->title);
        queued->state = slot->state;
        queued->callback = slot->callback;
        assignString(&queued->text, &slot->text);
        queued->flag18 = slot->flag18;
        queued->value20 = slot->value20;
        queued->value24 = slot->value24;
        queued->value28 = slot->value28;
        queued->value2C = slot->value2C;
        queued->time = slot->time;
        queued->value34 = slot->value34;
        assignString(&queued->extraText, &slot->extraText);
        queued->answered = slot->answered;
    }
    slot->state = 0;
    slot->callback = 0;
    slot->flag18 = 0;
    slot->time = 0.0f;
    slot->answered = 1;
    slot->slot = kNoSlot;
    if (callback != 0) icall<void>(callback, ptr<void>(kDismissed));
    game::menuPromptScreenRefresh(self);
}

}  // namespace gui::menu_parts
