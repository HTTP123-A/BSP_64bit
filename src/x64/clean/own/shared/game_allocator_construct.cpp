// by hand: fix_network, 15.12.2026; the judge: proven
#include "game_allocator_construct_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::shared_game_allocator_construct {
namespace {
// BD1570
GameAllocator* GameAllocator_Construct(GameAllocator* self) {
    self->field_0 = game::exe::var::rdata::rdata_D68204;
    exe::GameAllocator_InitBins(advance(self, 4));
    auto* object = &self->field_B89A98;
    call(imported(game::exe::var::scene::startLock), 0, {object});
    object->field_18 = 0;
    self->field_B89A94 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_GameAllocator_Construct), "shared_game_allocator_construct", "GameAllocator_Construct", GAME_MEMBER(GameAllocator_Construct)},
};
extern "C" const x32::Fn k3a_00BD1570 = GAME_MEMBER(GameAllocator_Construct); extern "C" void k3_00BD1570(x32::Cpu& c) { k3a_00BD1570(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
