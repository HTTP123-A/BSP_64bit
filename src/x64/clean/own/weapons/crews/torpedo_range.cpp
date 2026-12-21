// torpedo_range.cpp - the range from which a torpedo crew fires: it follows from how large the target it was told to shoot at is.
#include "own/weapons/crews/state/target.h"
#include "own/weapons/guns/guns_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cmath>
#include <cstddef>

namespace weapons {
namespace {
struct TorpedoCrew {
    u8 base[0x58];                                                        // the base part of every crew (crew_base.cpp); its target lives in the owner
    u8 unknown58[0x10];
    float attackRange;
    u8 usesFirstSkill;                                                    // which of the two skill values the range is taken from
};
static_assert(offsetof(TorpedoCrew, attackRange) == 0x68 && offsetof(TorpedoCrew, usesFirstSkill) == 0x6C);

// The size of the target: the length of a unit, else the longest side of the box of its collision node, else 100 m.
void measureTarget(TorpedoCrew* crew) {
    constexpr float kUnknownSize = 100.0f;
    const OrderTarget& ordered = crewTargetOf(crew);
    const auto target = [&ordered] { return reinterpret_cast<const guns::Entity*>(ordered.resolve()); };
    float size = kUnknownSize;
    if (target()) {
        if (target()->isKindOf(kinds::kUnit)) size = static_cast<const guns::Unit*>(target())->cls.get()->length;
        else if (target()->collisionNode()) {
            Vec3 low, high;
            callVia(k3_0098A710, exe::fn::other::node_bounds_0098a710, target()->collisionNode(), {&low, &high});
            const float x = std::fabs(low.x - high.x), y = std::fabs(low.y - high.y), z = std::fabs(low.z - high.z);
            size = x > z ? x : z;
            if (y > size) size = y;
        }
    }
    crew->attackRange = callFloatVia(k3_00901BA0, exe::fn::torpedo::botAttackRange, crew, {size, crew->usesFirstSkill});
}

extern "C" const x32::Fn k3a_00903420 = GAME_MEMBER(measureTarget); extern "C" void k3_00903420(x32::Cpu& c) { k3a_00903420(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::torpedo_bot_target_size_00903420), "weapon_crew_torpedo", "measureTarget", k3a_00903420},
};
const bool installed = install(rows);
}  // namespace
}  // namespace weapons
