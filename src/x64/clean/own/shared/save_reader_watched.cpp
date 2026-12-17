// save_reader_watched.cpp - a watched object read from a save: the holder stops watching the old object and starts watching
// the one read (by reference, or by the unit's number).
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace shared_save_reader_watched {
namespace {
using namespace ::game;

struct Watcher { u8 unknown00[0x14]; Ref<void> watched; u16 number; };
static_assert(offsetof(Watcher, watched) == 0x14 && offsetof(Watcher, number) == 0x18);
struct Archive;
constexpr int kReadValue = 4;                          // table slot: read(name {a, b} by value, value {kind, where} by value)
constexpr u32 kNumber16 = 1, kObjectReference = 4;

// the old one lets go of the holder, the new one gets it (both fastcall: object in ecx, holder in edx)
void watch(Watcher* holder, u32 object) {
    if (holder->watched.address == object) return;
    if (holder->watched) callRegisters(::game::exe::fn::entity::watchEnds, holder->watched, holder);
    holder->watched.address = object;
    if (object) callRegisters(::game::exe::fn::entity::watch, object, holder);
}

// the object of a unit number: two tables, the first for the low numbers
u32 objectOfNumber(u32 number) {
    struct Entry { u32 unknown[3]; Ref<void> object; };
    struct Numbers { s32 first, end; u8 unknown08[0x40]; Ref<Entry> entries; };
    static_assert(offsetof(Numbers, end) == 0x4 && offsetof(Numbers, entries) == 0x48 && sizeof(Entry) == 16);
    const auto& low = global<Numbers>(::game::exe::var::planes::lowNumbers);
    const auto& table = static_cast<s32>(number) < low.end ? low : global<Numbers>(::game::exe::var::planes::highNumbers);
    return table.entries.get()[static_cast<s32>(number) - table.first].object.address;
}

// 6CF0A0
// fastcall: archive in ecx, holder in edx, then the value's name (two words). The value's slot starts with the archive's
// address (the exe's push ecx): a save without the value hands that on
void readWatchedReference(Archive* archive, Watcher* holder, u32 name0, u32 name1) {
    u32 object = addressOf(archive);
    callVirtual(archive, kReadValue, {name0, name1, kObjectReference, &object});
    watch(holder, object);
}

// 6E6B10
// the unit number "id"; number 0 leaves the holder as it is. The slot starts with the holder's address (push ecx)
void readWatchedNumber(Watcher* self, Archive* archive) {
    u32 slot = addressOf(self);
    callVirtual(archive, kReadValue, {0, ::game::exe::var::text::id, kNumber16, &slot});
    const u16 number = static_cast<u16>(slot);
    self->number = number;
    if (number == 0) return;
    watch(self, objectOfNumber(number));
}

x32::Rep rows[] = {
    {0x6CF0A0, "shared_save_reader_watched", "readWatchedReference", GAME_REGISTERS(readWatchedReference)},
    {0x6E6B10, "shared_save_reader_watched", "readWatchedNumber", GAME_MEMBER(readWatchedNumber)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_006CF0A0 = GAME_REGISTERS(readWatchedReference); extern "C" void k3_006CF0A0(x32::Cpu& c) { k3a_006CF0A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E6B10 = GAME_MEMBER(readWatchedNumber); extern "C" void k3_006E6B10(x32::Cpu& c) { k3a_006E6B10(c); }   // K3 direct target
}  // namespace
}  // namespace shared_save_reader_watched
