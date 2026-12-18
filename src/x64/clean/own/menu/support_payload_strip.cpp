// support_payload_strip.cpp - the support manager screen's strip of payload icons: every icon, caption and marker is hidden, the marker
// of the chosen slot is shown, then the payload list (the screen has two; the first one that has items) is read around the chosen
// payload: the payload itself goes to its slot, the ones before it fill the slots in front, the ones after it the slots behind (up to
// slot 3; the list wraps round only when it has more than 4 items). The icons of the filled slots are shown with their frames.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/containers.h"

namespace menu_support_payload_strip {
namespace {
using namespace ::game;

struct Widget { u32 table; };                                   // only its virtual table is used
constexpr int kShow = 13, kSetFrame = 34;                       // slots 34h and 88h of the table
struct SupportScreen {
    u8 pad0[0x8C];
    Ref<Widget> icons[4];                                       // 8C
    Ref<Widget> captions[4];                                    // 9C
    u8 padAC[0x20];
    Ref<Widget> markers[4];                                     // CC
    u8 padDC[0x208];
    List<u32> payloads;                                         // 2E4 the first list: items are payload ids
    u8 pad2F0[0x20];
    s32 chosen;                                                 // 310 index of the chosen payload in the list
    s32 chosenSlot;                                             // 314 the slot of the strip it goes to
    u8 pad318[0x64];
    List<u32> altPayloads;                                      // 37C the second list, used when the first is empty
};
static_assert(offsetof(SupportScreen, icons) == 0x8C && offsetof(SupportScreen, captions) == 0x9C && offsetof(SupportScreen, markers) == 0xCC);
static_assert(offsetof(SupportScreen, payloads) == 0x2E4 && offsetof(SupportScreen, chosen) == 0x310 && offsetof(SupportScreen, altPayloads) == 0x37C);
using Node = List<u32>::Node;

// the exe's frame: 20h bytes of locals under the return address and four saved registers
constexpr u32 kFrameBytes = 48;
constexpr s32 kCountAt = -32, kIndexAt = -28, kFirstNodeAt = -20, kSlotsAt = -16;   // count of filled slots, running slot, ring start, the 4 frames
u32& slotFrame(u32 entry, u32 slot) { return frameWord<u32>(entry, kSlotsAt + static_cast<s32>(slot * 4)); }

// the checked iterator of the exe's library reports a read of the ring's head node
void rejectEnd() { call(::game::exe::fn::crt::invalidParameter, 0); }
u32 iconFrame(SupportScreen* self, u32 payload) { return call(::game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, self, {payload}); }

// fills the slot frames from the list around the chosen payload; answers how many slots are filled
s32 fillSlots(SupportScreen* self, List<u32>& list, u32 entry, u32& answer) {
    s32& count = frameWord<s32>(entry, kCountAt);
    s32& index = frameWord<s32>(entry, kIndexAt);
    Node* const head = list.head.get();
    Node* at = head->next.get();
    for (s32 i = 0; i < self->chosen; ++i) {
        if (at == head) rejectEnd();
        at = at->next.get();
    }
    if (at == head) rejectEnd();
    const s32 slot = self->chosenSlot;
    answer = iconFrame(self, at->value);
    slotFrame(entry, slot) = answer;
    count = 1;
    index = slot - 1;
    if (index >= 0) {
        count = slot + 1;
        do {                                                    // the payloads in front of the chosen one, walking backwards
            Node* const first = list.head->next.get();
            frameWord<u32>(entry, kFirstNodeAt) = addressOf(first);
            if (at == first) at = head;
            at = at->previous.get();
            if (at == head) { rejectEnd(); if (at == head) rejectEnd(); }
            answer = iconFrame(self, at->value);
            slotFrame(entry, index) = answer;
            index = index - 1;
        } while (index >= 0);
    }
    at = list.head->next.get();                                 // back to the chosen payload
    for (s32 i = 0; i < self->chosen; ++i) {
        if (at == head) rejectEnd();
        at = at->next.get();
    }
    s32 next = self->chosenSlot + 1;
    while (next <= 3) {                                         // the payloads behind it
        if (at == head) rejectEnd();
        frameWord<u32>(entry, kFirstNodeAt) = addressOf(list.head.get());
        at = at->next.get();
        if (at == list.head.get()) {
            if (static_cast<u32>(list.count) <= 4) break;
            at = list.head->next.get();
        }
        if (at == list.head.get()) rejectEnd();
        answer = iconFrame(self, at->value);
        ++count;
        slotFrame(entry, next) = answer;
        ++next;
    }
    return count;
}

// 65A740
u32 updatePayloadStrip(SupportScreen* self) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    u32 answer = 0;
    for (int i = 0; i < 4; ++i) {
        answer = callVirtual(self->icons[i].get(), kShow, {0});
        answer = callVirtual(self->captions[i].get(), kShow, {0});
        answer = callVirtual(self->markers[i].get(), kShow, {0});
    }
    const Ref<Widget>* const icons = self->icons;
    const Ref<Widget>* const markers = self->markers;
    answer = callVirtual(markers[self->chosenSlot].get(), kShow, {1});
    List<u32>* list;
    if (self->payloads.count != 0) list = &self->payloads;
    else if (self->altPayloads.count != 0) list = &self->altPayloads;
    else return answer;
    fillSlots(self, *list, entry, answer);
    const s32 filled = frameWord<s32>(entry, kCountAt);
    if (filled <= 0) return answer;
    for (s32 i = 0; i < filled; ++i) {
        answer = callVirtual(icons[i].get(), kShow, {1});
        answer = callVirtual(icons[i].get(), kSetFrame, {static_cast<u16>(slotFrame(entry, i)), 0, 1.0f});
    }
    return answer;
}

x32::Rep rows[] = {
    {0x65A740, "menu_support_payload_strip", "updatePayloadStrip", GAME_MEMBER(updatePayloadStrip)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace menu_support_payload_strip
