// slabs.cpp - the rooms behind pools.cpp: slabs with 32 or 64 rooms each; a room knows the number of its slab, a slab its free rooms.
#include "../shared/memory.h"
#include "render_calls.h"

namespace game::render {
namespace {
constexpr s32 kNone = -1;
template <u32 SIZE, u32 ROOMS> struct Slab {                              // the last word of a room: number of its slab
    struct Room { u8 a[SIZE - 4]; u32 slab; };
    Room rooms[ROOMS];
    u16 free[ROOMS];
    u16 freeCount;

    void renumber(u32 number) { for (Room& room : rooms) room.slab = number; }
};
template <class SLAB> struct Pool {
    u8 a[0xC]; Lock lock; Array<Ref<SLAB>> slabs; u32 firstFree;          // the first slab with a free room

    void findFree(u32 from) {
        firstFree = static_cast<u32>(kNone);
        for (u32 i = from; i < static_cast<u32>(slabs.count); ++i) if (slabs[static_cast<s32>(i)]->freeCount != 0) { firstFree = i; return; }
    }
};
using SmallPool = Pool<Slab<16, 32>>;
AT(SmallPool, slabs, 0x28); AT(SmallPool, firstFree, 0x34);

template <u32 SIZE, u32 ROOMS> Slab<SIZE, ROOMS>* constructSlab(Slab<SIZE, ROOMS>* self, u32 number) {
    self->freeCount = ROOMS;
    for (u32 i = 0; i < ROOMS; ++i) self->free[i] = static_cast<u16>(ROOMS - 1 - i);                                         // the first room goes first
    self->renumber(number);
    return self;
}
template <u32 SIZE, u32 ROOMS> void* take(Pool<Slab<SIZE, ROOMS>>* self) {
    using Kind = Slab<SIZE, ROOMS>;
    const Guard guard(&self->lock);
    auto& slabs = self->slabs;
    if (self->firstFree == static_cast<u32>(kNone)) {
        Kind* slab = constructSlab(static_cast<Kind*>(allocate(sizeof(Kind))), static_cast<u32>(slabs.count));
        self->firstFree = static_cast<u32>(slabs.count);
        if (slabs.count == slabs.capacity) slabs.reserve(2 * slabs.capacity + 2);
        slabs.append({addressOf(slab)});
    }
    Kind& slab = *slabs[static_cast<s32>(self->firstFree)].get();
    void* room = &slab.rooms[slab.free[--slab.freeCount]];
    if (slab.freeCount == 0) self->findFree(self->firstFree + 1);
    return room;
}
template <u32 SIZE, u32 ROOMS> void giveBack(Pool<Slab<SIZE, ROOMS>>* self, typename Slab<SIZE, ROOMS>::Room* room) {
    const Guard guard(&self->lock);
    Slab<SIZE, ROOMS>& slab = *self->slabs[static_cast<s32>(room->slab)].get();
    const s32 bytes = static_cast<s32>(reinterpret_cast<const u8*>(room) - reinterpret_cast<const u8*>(slab.rooms));
    slab.free[slab.freeCount++] = static_cast<u16>(bytes / static_cast<s32>(SIZE));   // B49591: a signed division of the bytes (a room pointer off the grid rounds to zero)
    self->firstFree = std::min(self->firstFree, room->slab);              // none = the largest number
}
template <u32 SIZE, u32 ROOMS> void freeEmpty(Pool<Slab<SIZE, ROOMS>>* self) {    // the last slab takes the number of an empty one
    auto& slabs = self->slabs;
    for (s32 i = 0; i < slabs.count;) {
        if (slabs[i]->freeCount != ROOMS) { ++i; continue; }
        release(slabs[i].get());
        slabs[i] = slabs[--slabs.count];
        if (i < slabs.count) slabs[i]->renumber(static_cast<u32>(i));
    }
    self->findFree(0);
}

x32::Rep rows[] = {
    {0xB85650, "render_slabs", "sectionSlab", GAME_MEMBER((constructSlab<0x64, 64>))},
    {0xB48DF0, "render_slabs", "bufferSlab", GAME_MEMBER((constructSlab<0x30, 32>))},
    {0xB48EB0, "render_slabs", "vertexStreamSlab", GAME_MEMBER((constructSlab<0x78, 32>))},
    {0xB5FF50, "render_slabs", "layoutSlab", GAME_MEMBER((constructSlab<0x48, 32>))},
    {0xB620F0, "render_slabs", "stateListSlab", GAME_MEMBER((constructSlab<0x10, 32>))},
    {0xB85D30, "render_slabs", "takeSection", GAME_MEMBER((take<0x64, 64>))},
    {0xB7B810, "render_slabs", "takePointLight", GAME_MEMBER((take<0x200, 32>))},
    {0xB62630, "render_slabs", "takeStateList", GAME_MEMBER((take<0x10, 32>))},
    {0xB605B0, "render_slabs", "takeLayout", GAME_MEMBER((take<0x48, 32>))},
    {0xB4AC60, "render_slabs", "takeBuffer", GAME_MEMBER((take<0x30, 32>))},
    {0xB4AE80, "render_slabs", "takeVertexStream", GAME_MEMBER((take<0x78, 32>))},
    {0xB40A40, "render_slabs", "givePass", GAME_MEMBER((giveBack<0x8C, 32>))},
    {0xB49570, "render_slabs", "giveVertexStream", GAME_MEMBER((giveBack<0x78, 32>))},
    {0xB62280, "render_slabs", "giveStateList", GAME_MEMBER((giveBack<0x10, 32>))},
    {0xB7B1D0, "render_slabs", "givePointLight", GAME_MEMBER((giveBack<0x200, 32>))},
    {0xB7B2F0, "render_slabs", "giveDirectLight", GAME_MEMBER((giveBack<0x1F0, 32>))},
    {0xB85C90, "render_slabs", "freeSections", GAME_MEMBER((freeEmpty<0x64, 64>))},
    {0xB48050, "render_slabs", "freeDeclaredLayouts", GAME_MEMBER((freeEmpty<0x44, 32>))},
    {0xB4A3F0, "render_slabs", "freeVertexStreams", GAME_MEMBER((freeEmpty<0x78, 32>))},
    {0xB60350, "render_slabs", "freeLayouts", GAME_MEMBER((freeEmpty<0x48, 32>))},
    {0xB62590, "render_slabs", "freeStateLists", GAME_MEMBER((freeEmpty<0x10, 32>))},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
