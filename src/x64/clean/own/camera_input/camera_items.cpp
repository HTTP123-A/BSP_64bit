// camera_items.cpp - camera items of the resource system: the kinds of item a camera binding takes, and an item going away.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace camera_input {
namespace {
using namespace ::game;

// the three kinds of item a camera binding takes: a table of the game, from data_1090288 up to data_1090294

// B8A1C0
// the first kind of camera item
s32 firstKind() { return global<s32>(::game::exe::var::data::data_1090288); }

// B8AA30
// is this one of the camera item kinds? (the answer is al only: the rest of eax keeps the place it stopped at, as in the exe)
u32 isCameraKind(s32 kind) {
    u32 at = ::game::exe::var::data::data_1090288;
    do {
        if (global<s32>(at) == kind) return (at & ~0xFFu) | 1;
        at += 4;
    } while (at != ::game::exe::var::data::data_1090294);
    return at & ~0xFFu;
}

struct Item { u8 unknown00[0x10]; u32 nameSize; u32 nameLetters; };       // the name: the game's text, its letters from a sized pool
static_assert(offsetof(Item, nameSize) == 0x10 && offsetof(Item, nameLetters) == 0x14);

// B8AA60
// a camera item goes: its name's letters back to their pool (size + 1 for the end), then the resource base
void destroy(Item* self) {
    if (self->nameLetters != 0) {
        const u32 bytes = self->nameSize + 1;
        const u32 pool = call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0);
        call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {self->nameLetters, bytes, 1});
    }
    call(::game::exe::fn::physics::endResource, self);
}

x32::Rep rows[] = {
    {0xB8A1C0, "camera_items", "firstKind", GAME_STDCALL(firstKind)},
    {0xB8AA30, "camera_items", "isCameraKind", GAME_STDCALL(isCameraKind)},
    {0xB8AA60, "camera_items", "destroy", GAME_MEMBER(destroy)},
};
extern "C" const x32::Fn k3a_00B8A1C0 = GAME_STDCALL(firstKind); extern "C" void k3_00B8A1C0(x32::Cpu& c) { k3a_00B8A1C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace camera_input
