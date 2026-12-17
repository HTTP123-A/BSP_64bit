// gunnery_can_see_target.cpp - a ship's gunnery asks its visibility part whether the target can be seen.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ai_gunnery_can_see_target {
namespace {
using namespace ::game;

struct Gunnery { u8 unknown00[0x68]; Ref<void> visibility; };
static_assert(offsetof(Gunnery, visibility) == 0x68);

// 864FD0
// the visibility part answers (its whole eax: callers read only the low byte, but the exe hands it on unchanged)
u32 canSeeTarget(Gunnery* self, u32 target) { return call(::game::exe::fn::weapons::BSP_UnitGunneryVisibility_Test, self->visibility, {target}); }

x32::Rep rows[] = {
    {0x864FD0, "ai_gunnery_can_see_target", "canSeeTarget", GAME_MEMBER(canSeeTarget)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00864FD0 = GAME_MEMBER(canSeeTarget); extern "C" void k3_00864FD0(x32::Cpu& c) { k3a_00864FD0(c); }   // K3 direct target
}  // namespace
}  // namespace ai_gunnery_can_see_target
