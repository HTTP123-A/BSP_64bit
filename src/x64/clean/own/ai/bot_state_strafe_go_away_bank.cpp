// bot_state_strafe_go_away_bank.cpp - a fighter leaving a strafing run picks its bank: the turn from its heading to the
// aim point (a sixth of a half turn = full bank, clamped to -1 .. 1), then a random bank within 1 of that, times 20 degrees.
#include "ai_calls.h"
#include "units.h"

namespace ai_bot_state_strafe_go_away_bank {
namespace {
using namespace ::game;
using namespace ::game::ai;

struct Pilot { u32 table; Ref<Unit> plane; };
struct GoAwayState { u32 table; Ref<Pilot> pilot; u8 unknown08[0x14]; float bank; };
static_assert(offsetof(GoAwayState, pilot) == 0x4 && offsetof(GoAwayState, bank) == 0x1C);
constexpr int kAimPoint = 0, kHeading = 20;                     // table slots: of the pilot (aim point, out), of the plane
// the exe's double constants (floats widened)
constexpr double kQuarterTurn = 1.5707963705062866, kFullTurn = 6.2831854820251465, kFullBankTurn = 0.5235987901687622;
constexpr double kBankAngle = 0.3490658700466156, kLeft = -1.0;

// x87 CRT helper (_CIatan2): st(1) = y, st(0) = x, the result in st(0)
float crtAtan2(float y, float x) {
    Cpu& c = cpu();
    c.top = (c.top - 1) & 7;
    c.st[c.top & 7] = y;
    c.top = (c.top - 1) & 7;
    c.st[c.top & 7] = x;
    return callFloat(::game::exe::fn::libcrt::atan2, 0);
}

// 9CB780
void replanBank(GoAwayState* self) {
    Vec3 aim;
    callVirtual(self->pilot.get(), kAimPoint, {&aim});
    Unit* const plane = self->pilot.get()->plane.get();
    const Vec3& at = positionOf(plane);
    const float dx = aim.x - at.x;
    const float dz = aim.z - at.z;
    float direction = crtAtan2(-dz, -dx);
    direction = static_cast<float>(kQuarterTurn - direction);
    if (0.0f > direction) direction = static_cast<float>(direction + kFullTurn);
    const float heading = callVirtualFloat(self->pilot.get()->plane.get(), kHeading);
    const float turn = callFloat(::game::exe::fn::math::turnBetween, 0, {direction, heading});
    float wanted = static_cast<float>(turn / kFullBankTurn);
    if (-1.0f > wanted) wanted = -1.0f;
    else if (wanted > 1.0f) wanted = 1.0f;
    const float low = wanted - 1.0f, high = wanted + 1.0f;
    const float chosen = callFloat(::game::exe::fn::random::between, 1, {low, high});
    self->bank = static_cast<float>(double(chosen) * kBankAngle * kLeft);
}

x32::Rep rows[] = {
    {0x9CB780, "ai_bot_state_strafe_go_away_bank", "replanBank", GAME_MEMBER(replanBank)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_009CB780 = GAME_MEMBER(replanBank); extern "C" void k3_009CB780(x32::Cpu& c) { k3a_009CB780(c); }   // K3 direct target
}  // namespace
}  // namespace ai_bot_state_strafe_go_away_bank
