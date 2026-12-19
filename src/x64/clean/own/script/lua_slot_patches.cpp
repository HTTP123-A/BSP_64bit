// lua_slot_patches.cpp - code of the mod that lives in the exe image, as C++ (it was translated machine code until now):
//   LUASLOT_C (section .ultra): the Lua state owner keeps, per stack slot, the objects that look at it. The exe has 50 slots in the owner; the patch moves
//   them into a block of 340 when 50 do not suffice (see script/lua_state_owner_release_tracked_object.cpp for the release side).
//   safepos (section .ultra2): Lua GetPosition of a unit that the engine has already freed answers nil instead of ending the game.
// Everything here keeps the registers the exe's own callers expect (the patches are reached by calls that were laid into the exe's code).
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include <atomic>

namespace script_lua_slot_patches {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

constexpr int kInlineSlots = 50, kBlockSlots = 340, kTrackersPerSlot = 5;
constexpr u32 kBlockMarker = 1369944332u;                                         // in the count of the first inline record: the records lie in a block
constexpr u32 kBlockHeader = 16, kBlockSize = 8192, kBlockCount = 16;
struct Tracked { u8 unknown00[0x10]; u8 listed; };                                // an object that looks at a slot
struct SlotRecord { u32 trackers[kTrackersPerSlot]; s32 count; };
static_assert(sizeof(SlotRecord) == 0x18);
struct Owner {
    u8 unknown00[0x14];
    SlotRecord records[kInlineSlots];
    s32 slotsInUse;
};
static_assert(offsetof(Owner, slotsInUse) == 0x4C4);
struct Stats { u32 lock, blocksTaken, failures, reclaimed, released; };           // at luaSlotBlockStats
static_assert(sizeof(Stats) == 0x14);

Stats& stats() { return global<Stats>(exe::var::ultra::luaSlotBlockStats); }
u32& blockOwner(u32 block) { return global<u32>(block); }                          // the first word of a block: the owner it was given to, 0 = free
bool inBlock(const Owner* owner) { return static_cast<u32>(owner->records[0].count) == kBlockMarker; }
u32 blockOf(const Owner* owner) { return owner->records[0].trackers[0]; }          // where the owner's first record's trackers would be: the block's address

struct Records { SlotRecord* first; u32 capacity; };
// 122F4A0
Records recordsOf(Owner* owner) {
    if (!inBlock(owner)) return {owner->records, kInlineSlots};
    return {x32::gp<SlotRecord>(blockOf(owner) + kBlockHeader), kBlockSlots};
}

// 122F4BE: the owner goes away; its block is free again
void releaseBlock(Owner* owner) {
    if (!inBlock(owner)) return;
    const u32 offset = blockOf(owner) - exe::var::ultra::ultra_1231000;
    if (offset >= kBlockCount * kBlockSize || offset % kBlockSize) return;
    if (blockOwner(exe::var::ultra::ultra_1231000 + offset) != addressOf(owner)) return;
    blockOwner(exe::var::ultra::ultra_1231000 + offset) = 0;
    ++stats().released;
}

// 122F4F5: the owner's 50 records move into a free block of 340. A block whose owner is a dead object of this thread's stack (below `sp`, or
// no longer pointing at it) counts as free. 0 = no block.
u32 moveToBlock(Owner* owner, u32 sp) {
    Stats& s = stats();
    std::atomic_ref<u32> lock(s.lock);
    while (lock.exchange(1)) {}
    u32 block = exe::var::ultra::ultra_1231000;
    u32 taken = 0;
    for (u32 i = 0; i < kBlockCount && !taken; ++i, block += kBlockSize)
        if (blockOwner(block) == 0) taken = block;
    if (!taken) {
        const u32 stackLimit = global<u32>(x32::g_fs + 8), stackBase = global<u32>(x32::g_fs + 4);
        block = exe::var::ultra::ultra_1231000;
        for (u32 i = 0; i < kBlockCount && !taken; ++i, block += kBlockSize) {
            const u32 holder = blockOwner(block);
            if (holder < stackLimit || holder >= stackBase) continue;              // not an object of this thread's stack: keep
            const Owner* other = x32::gp<Owner>(holder);
            if (holder >= sp && inBlock(other) && blockOf(other) == block) continue;   // alive
            ++s.reclaimed;
            taken = block;
        }
    }
    if (!taken) { lock.store(0); return 0; }
    blockOwner(taken) = addressOf(owner);
    lock.store(0);
    SlotRecord* const records = x32::gp<SlotRecord>(taken + kBlockHeader);
    for (int i = 0; i < kBlockSlots; ++i) records[i].count = 0;
    for (int i = 0; i < kInlineSlots; ++i) records[i] = owner->records[i];
    owner->records[0].trackers[0] = taken;
    owner->records[0].count = static_cast<s32>(kBlockMarker);
    ++s.blocksTaken;
    return taken;
}

// 122F5E7: `object` starts looking at slot `slot`. No room (or a bad slot): the object is told it is not listed and the failure is counted.
void registerTracked(Owner* owner, s32 slot, Tracked* object, u32 sp) {
    if (slot >= 0) {
        for (;;) {
            const Records table = recordsOf(owner);
            if (static_cast<u32>(slot) < table.capacity) {
                SlotRecord& record = table.first[slot];
                if (static_cast<u32>(record.count) >= kTrackersPerSlot) break;
                record.trackers[record.count] = addressOf(object);
                ++record.count;
                if (slot + 1 > owner->slotsInUse) owner->slotsInUse = slot + 1;
                return;
            }
            if (inBlock(owner) || !moveToBlock(owner, sp)) break;
        }
    }
    object->listed = 0;
    ++stats().failures;
}

// ---- the register entries (these are called from exe-style code that expects its registers back)
void rowRecordsOf(Cpu& c) {                      // ebx = owner; answers esi, eax
    const Records table = recordsOf(x32::gp<Owner>(c.ebx));
    c.esi = addressOf(table.first);
    c.eax = table.capacity;
    c.esp += 4;
}
void rowReleaseBlock(Cpu& c) {                   // ecx = owner; keeps everything
    releaseBlock(x32::gp<Owner>(c.ecx));
    c.esp += 4;
}
void rowMoveToBlock(Cpu& c) {                    // ebx = owner; eax = block or 0; keeps ecx edx esi edi ebp
    const u32 entry = c.esp;
    c.eax = moveToBlock(x32::gp<Owner>(c.ebx), entry - 20);   // the exe's esp when it compares with the owners: below its five pushes
    c.esp = entry + 4;
}
void rowRegister(Cpu& c) {                       // stdcall (owner, slot, object); the exe keeps every register (pushal)
    const u32 entry = c.esp;
    registerTracked(x32::gp<Owner>(global<u32>(entry + 4)), static_cast<s32>(global<u32>(entry + 8)), x32::gp<Tracked>(global<u32>(entry + 12)), entry - 56);
    c.esp = entry + 16;
}

// ---- safepos
constexpr u32 kPageMask = 63;
struct Seen { u32 page, tick; };
Seen* seen() { return &global<Seen>(exe::var::ultra::readableSeen); }
// 1252AF7: the page of `address` is committed, readable and no guard page. A page found readable stays so for the rest of the tick.
bool memoryReadable(u32 address) {
    if (address < 65536) return false;
    const u32 page = address >> 12;
    const u32 now = call<u32>(global<u32>(exe::var::import::kernel32_GetTickCount), 0);
    Seen& entry = seen()[page & kPageMask];
    if (entry.page == page && entry.tick == now) return true;
    ExeFrame frame(28);                                                      // the MEMORY_BASIC_INFORMATION lies on the game's stack
    const u32 info = cpu().esp;
    if (!call<u32>(global<u32>(exe::var::import::kernel32_VirtualQuery), 0, {address, info, 28})) return false;
    const u32 state = global<u32>(info + 16), protect = global<u32>(info + 20);
    if (state != 4096 || (protect & 0x101) || !(protect & 0xEE)) return false;   // committed; not no-access / guard; some read right
    entry = {page, now};
    return true;
}
// 12526A3: a unit, its second block (+108h) and (a live unit, or a vtable of the exe's data) can be read
int unitReadable(u32 unit) {
    constexpr u32 kEndOffset = 264, kAliveOffset = 200, kVtableRegion = 1204224;
    if (memoryReadable(unit) && memoryReadable(unit + kEndOffset) &&
        (global<u8>(unit + kAliveOffset) || global<u32>(unit) - exe::var::import::advapi32_FreeSid < kVtableRegion))
        return 1;
    global<u32>(exe::var::ultra::unitUnreadable) = 1;
    return 0;
}
// 12524A2: the Lua function GetPosition. The patch of 8A7C24 (inside it) sets the flag through unitReadable; then the answer is nil.
int luaGetPositionGuarded(u32 lua) {
    const u32 top = call<u32>(exe::fn::other::fn_A673D0, lua);
    global<u32>(exe::var::ultra::unitUnreadable) = 0;
    const int answers = static_cast<int>(call<u32>(exe::fn::script::LuaBinding_GetPosition, lua));
    if (!global<u32>(exe::var::ultra::unitUnreadable)) return answers;
    global<u32>(exe::var::ultra::unitUnreadable) = 0;
    callRegisters(exe::fn::other::fn_A673E0, lua, top);                           // settop(top)
    call<u32>(exe::fn::other::fn_A679C0, lua);                                    // pushnil
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mod::luaSlotRecordsOf), "script_lua_slot_patches", "luaSlotRecordsOf", rowRecordsOf},
    {EXE_ROW(fn::mod::luaSlotBlockRelease), "script_lua_slot_patches", "luaSlotBlockRelease", rowReleaseBlock},
    {EXE_ROW(fn::mod::luaSlotMoveToBlock), "script_lua_slot_patches", "luaSlotMoveToBlock", rowMoveToBlock},
    {EXE_ROW(fn::mod::luaSlotRegister), "script_lua_slot_patches", "luaSlotRegister", rowRegister},
    {EXE_ROW(fn::mod::memoryReadable), "script_lua_slot_patches", "memoryReadable", GAME_CDECL(memoryReadable)},
    {EXE_ROW(fn::mod::unitReadable), "script_lua_slot_patches", "unitReadable", GAME_REGISTERS(unitReadable)},
    {EXE_ROW(fn::mod::luaGetPositionGuarded), "script_lua_slot_patches", "luaGetPositionGuarded", GAME_REGISTERS(luaGetPositionGuarded)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace script_lua_slot_patches
