// lua_state_owner_release_tracked_object.cpp - the Lua state owner keeps, for every slot of its stack, the objects that look at it.
// An object that stops looking is taken out of its slot; when a slot has none left, the slot is closed and the later slots move down.
// (This is the text of the game as patched: the slots lie in the owner, 50 of them, or in a block of 340 when the owner says so.)
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace script_lua_state_owner_release_tracked_object {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct Tracked { u8 unknown00[8]; s32 slot; u8 unknown0C[4]; u8 listed; };          // looks at one slot of the owner
static_assert(offsetof(Tracked, slot) == 8 && offsetof(Tracked, listed) == 0x10);
constexpr int kTrackersPerSlot = 5;
struct SlotRecord { Ref<Tracked> trackers[kTrackersPerSlot]; s32 count; };         // the objects that look at the slot
static_assert(sizeof(SlotRecord) == 0x18 && offsetof(SlotRecord, count) == 0x14);
constexpr int kInlineSlots = 50, kBlockSlots = 340;
constexpr u32 kBlockMarker = 1369944332u;                                        // in the count of the first inline record: the records lie in a block
constexpr u32 kBlockSkip = 16;                                                     // the block's header, in bytes
struct Owner {
    u8 unknown00[4]; Ref<void> cursor; u8 unknown08[4]; s32 firstSlot; u8 unknown10[4];
    SlotRecord records[kInlineSlots];
    s32 slotsInUse;
};
static_assert(offsetof(Owner, cursor) == 4 && offsetof(Owner, firstSlot) == 0xC && offsetof(Owner, records) == 0x14 && offsetof(Owner, slotsInUse) == 0x4C4);

struct Records { SlotRecord* first; u32 capacity; };
// where the records are and how many fit (the patch at 122F4A0)
Records recordsOf(Owner* owner) {
    if (static_cast<u32>(owner->records[0].count) != kBlockMarker) return {owner->records, kInlineSlots};
    return {x32::gp<SlotRecord>(owner->records[0].trackers[0].address + kBlockSkip), kBlockSlots};
}

// B66DE0
// `tracked` stops looking at slot first + index (when it is listed). A slot left with none is closed: with `endCursor`
// the owner's cursor is told (the slot it stands on is left, else the slot is dropped), the later slots move one place
// down and the objects looking at them, which know their slot, count one less
void releaseTracked(Owner* self, Tracked* tracked, s32 index, u32 endCursor) {
    if (!tracked->listed) return;
    const u32 slot = static_cast<u32>(self->firstSlot + index);
    const Records table = recordsOf(self);
    if (slot >= table.capacity) return;
    SlotRecord* record = &table.first[slot];

    s32 at = 0;
    while (at < record->count && record->trackers[at].address != addressOf(tracked)) ++at;
    if (at < record->count) {
        const s32 last = record->count - 1;
        record->trackers[at] = record->trackers[last];
        record->count = last;
    }
    if (record->count != 0) return;

    if (endCursor & 0xFF) {
        const u32 current = call(exe::fn::other::fn_A673D0, self->cursor);
        if (static_cast<u32>(index) == current) callRegisters(exe::fn::other::fn_A673E0, self->cursor, ~1u);
        else callRegisters(exe::fn::other::fn_A67430, self->cursor, static_cast<u32>(index));
    }
    const s32 inUse = self->slotsInUse;
    if (slot == static_cast<u32>(inUse - 1) || slot >= static_cast<u32>(inUse)) return;

    SlotRecord* const lastInUse = &table.first[inUse - 1];
    for (SlotRecord* moved = record; moved < lastInUse; ++moved) *moved = moved[1];
    lastInUse->count = 0;
    for (SlotRecord* later = record; later < &table.first[inUse]; ++later)
        for (s32 i = 0; i < later->count; ++i) later->trackers[i].get()->slot -= 1;
}

x32::Rep rows[] = {
    {0xB66DE0, "script_lua_state_owner_release_tracked_object", "releaseTracked", GAME_MEMBER(releaseTracked)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace script_lua_state_owner_release_tracked_object
