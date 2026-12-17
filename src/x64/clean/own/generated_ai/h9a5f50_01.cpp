// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9a5f50_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9a5f50 {
namespace {
Vec2 wayTo(const Vec3* to, const Vec3& from) { return {to->x - from.x, to->z - from.z}; }

// 9A5F50
// the approach of a plane with depth charges: where is the target, where will a charge fall now, and is it time
void BotApproachDepthCharge_Update(BotApproachDepthCharge* self, float seconds) {
    if (!self->unit || !self->control) return;
    if (self->control->field_3AD == 0) {
        self->field_34 = 0.0f;
        self->field_38 = exe::GameTuning_GetSingleton(0)->field_49C;
    }
    const auto* control = self->control.get();
    if (!(control->maxSpread > self->field_3C)) self->field_3C = control->maxSpread;
    if (!(control->maxSpread > self->field_38)) self->field_38 = control->maxSpread;
    self->hasDepthCharges = exe::WeaponController_HasDepthChargeOrdnance(self->unit, 0);
    bool lost = !self->weapons;
    if (!lost) {
        const WeaponSlot& slot = self->weapons->slots[self->control->weaponIndex];
        if ((slot.usesOther != 0 ? slot.roundsOther : slot.rounds) >= 1) {
            exe::BotApproachTargetRef_Update(&self->target, seconds);
            self->lostSeconds = 0.0f;
        }
        else if (1500.0f > self->distance) {
            self->lostSeconds += seconds;
            lost = self->lostSeconds > exe::GameTuning_GetSingleton(0)->field_4BC;
            if (lost) exe::BotApproachTargetRef_SetTarget(&self->target, 0);
        }
    }
    if (lost) {
        self->inReach = 0;
        self->turnSize = 0.0f;
        self->seconds += seconds;
        return;
    }
    auto* unit = self->unit.get();
    if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
    Vec3 place{};
    Vec2 way = wayTo(callVirtual<Vec3*>(self, 0, {&place}), unit->place);
    self->distance = exe::Vector2f_LengthWithCutoff(&way);
    self->heading = exe::Geometry_HeadingAngle(&way);
    const float hullHeading = callVirtualFloat(self->unit.get(), 20 /* GetHullHeading */);
    self->turn = exe::Math_SubtractWrappedAngle(self->heading, hullHeading);
    const bool near = self->reach + 100.0 > self->distance;
    self->inReach = near || (self->inReach != 0 && exe::PilotControl_AltLoadoutActive(self->control));
    if (self->hasDepthCharges == 0) {
        exe::BotApproachTargetRef_SetProjTimeClamped(&self->target, 0.0f);
        unit = self->unit.get();
        if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
        self->dropPlace = unit->place;
        control = self->control.get();
        self->field_58 = 0.0f;
        self->turnSize = 0.0f;
        if (!exe::PilotControl_AltLoadoutActive(control)) {        // near enough for the leader and for this plane
            bool inReach = true;
            auto* leader = control->leader.get();
            if (leader != self->unit.get()) {
                const Vec3 from = *exe::EntityPose_GetWorldPositionRefreshed(leader);
                Vec3 place2{};
                const Vec2 leaderWay = wayTo(callVirtual<Vec3*>(self, 0, {&place2}), from);
                inReach = self->reach > exe::Vector2f_LengthWithCutoff(&leaderWay);
            }
            self->inReach = inReach && self->reach > self->distance;
        }
        self->seconds += seconds;
        return;
    }
    exe::BotApproachDepthCharge_UpdateFallLead(self);
    const float speed = callVirtualFloat(self->unit.get(), 14);
    const float one = 1.0f, most = 20.0f;
    const double distance = self->distance;
    const float flight = distance / exe::Math_MaxFloatByRef(&one, &speed);
    const float projected = double(exe::Math_MinFloatByRef(&most, &flight)) + self->field_6C;
    exe::BotApproachTargetRef_SetProjTimeClamped(&self->target, projected);
    const double fallSeconds = self->fallSeconds;
    Vec3 velocity{};
    const auto* speeds = callVirtual<Vec3*>(self->unit.get(), 13, {&velocity});
    const float aheadX = speeds->x * fallSeconds, aheadZ = speeds->z * fallSeconds;
    unit = self->unit.get();
    if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
    self->dropPlace = {aheadX + unit->place.x, 0.0f, unit->place.z + aheadZ};
    Vec3 place3{};
    way = wayTo(callVirtual<Vec3*>(self, 0, {&place3}), self->dropPlace);
    const float missed = exe::Vector2f_LengthWithCutoff(&way);
    const float heading = exe::Geometry_HeadingAngle(&way);
    const float turn = exe::Math_SubtractWrappedAngle(callVirtualFloat(self->unit.get(), 20 /* GetHullHeading */), heading);
    self->turnSize = turn > 0.0f ? turn : -turn;
    const float least = 60.0f;
    if (missed > exe::Math_MaxFloatByRef(&least, &self->field_58)) {
        self->field_60 = self->distance;
        self->field_5C = 0.0f;
    }
    else {
        const float along = float(std::cos(double(self->turnSize))) * double(missed);
        const float limit = self->field_58;
        self->field_60 = along;
        if (limit > along) {
            self->field_60 = limit - 1.0f;
            self->field_5C = double(limit) * seconds * double(0.1f) + self->field_5C;
        }
        else {
            self->field_5C = 0.0f;
        }
    }
    self->seconds += seconds;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_Update), "auto_ai", "BotApproachDepthCharge_Update", GAME_MEMBER(BotApproachDepthCharge_Update)},
};
extern "C" const x32::Fn k3a_009A5F50 = GAME_MEMBER(BotApproachDepthCharge_Update); extern "C" void k3_009A5F50(x32::Cpu& c) { k3a_009A5F50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
