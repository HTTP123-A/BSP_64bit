// bot_approach_depth_charge_fall_lead.cpp - a plane's depth charge run: how long before the target the charge must fall,
// from the plane's height and the depth of the aim point.
#include "ai_calls.h"
#include "units.h"

namespace ai_bot_approach_depth_charge_fall_lead {
namespace {
using namespace ::game;
using namespace ::game::ai;

struct DepthChargeApproach { u32 table; Ref<Unit> plane; u8 unknown08[0x5C]; float fallLead; };
static_assert(offsetof(DepthChargeApproach, plane) == 0x4 && offsetof(DepthChargeApproach, fallLead) == 0x64);
constexpr int kAimPoint = 0;                       // table slot: the point to aim at, written to the given place
constexpr double kBaseTime = 0.15000000596046448;  // the float 0.15 as the exe's double
constexpr double kPerMetreBelow = 0.019999999552965164;   // the float 0.02 as the exe's double

// 9A3300
// fall time from the plane's height, plus 0.15 s and 0.02 s for every metre the aim point lies below the surface
void updateFallLead(DepthChargeApproach* self) {
    Unit* const plane = self->plane.get();
    const float height = positionOf(plane).y;
    const float fallTime = callFloat(::game::exe::fn::weapon::dropFallTime, self->plane, {height});
    Vec3 aim;
    const Vec3* point = callVirtual<const Vec3*>(self, kAimPoint, {&aim});
    const float y = point->y;
    const float below = y > 0.0f ? 0.0f : y;
    const float extra = static_cast<float>(kBaseTime - below * kPerMetreBelow);
    self->fallLead = extra + fallTime;
}

x32::Rep rows[] = {
    {0x9A3300, "ai_bot_approach_depth_charge_fall_lead", "updateFallLead", GAME_MEMBER(updateFallLead)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_009A3300 = GAME_MEMBER(updateFallLead); extern "C" void k3_009A3300(x32::Cpu& c) { k3a_009A3300(c); }   // K3 direct target
}  // namespace
}  // namespace ai_bot_approach_depth_charge_fall_lead
