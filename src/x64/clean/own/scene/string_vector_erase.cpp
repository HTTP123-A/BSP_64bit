// string_vector_erase.cpp - a vector of the game's strings loses one: the last string takes its place (the order is not kept).
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_string_vector_erase {
namespace {
using namespace ::game;

struct StringVector { Ref<String> items; s32 count; };
static_assert(offsetof(StringVector, items) == 0x0 && offsetof(StringVector, count) == 0x4);

// 43EA00
// erases the string at *place: the last one is copied over it, then the last one's text goes back to the pool
void eraseUnordered(StringVector* self, Ref<String>* place) {
    String* const erased = place->get();
    String* const last = self->items.get() + self->count - 1;
    if (erased != last) {
        call(::game::exe::fn::other::BSP_NativeString_Resize, erased, {last->length, 1});
        if (last->length != 0) call(::game::exe::fn::other::memcpy, 0, {erased->characters, last->characters, erased->length});
    }
    String* const end = self->items.get() + self->count - 1;
    if (end->characters) {
        const u32 pool = call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0);
        call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {end->characters, end->length + 1, 1});
    }
    --self->count;
}

x32::Rep rows[] = {
    {0x43EA00, "scene_string_vector_erase", "eraseUnordered", GAME_MEMBER(eraseUnordered)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_0043EA00 = GAME_MEMBER(eraseUnordered); extern "C" void k3_0043EA00(x32::Cpu& c) { k3a_0043EA00(c); }   // K3 direct target
}  // namespace
}  // namespace scene_string_vector_erase
