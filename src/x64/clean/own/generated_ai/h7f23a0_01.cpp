// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h7f23a0_calls.h"

namespace game::h7f23a0 {
namespace {
// 7F23A0
// the place of a plane in its squadron: number 1, 3, 5 .. fly on the left, 2, 4, 6 .. on the right of the leader
void PlaneSquadron_FormationStationPoint(PlaneSquadron* self, s32 number, Station* out) {
    if (number == 0) return;
    out->heading = callVirtualFloat(self->carrier.get(), 20);
    out->pitch = self->carrier->pitch;
    Vec3 spacing{};
    Matrix world{};
    if (!callVirtual<bool>(self->carrier.get(), 23, {16}) && !callVirtual<bool>(self->carrier.get(), 23, {20})) {
        spacing = exe::GameTuning_GetSingleton(0)->spacing;
        auto* leader = self->carrier.get();
        if (leader->worldValid == 0) exe::EntityPose_RefreshWorld(leader);
        exe::Matrix_Copy4x4X87(&world, &leader->world);
    }
    else {        // only the leader's heading counts
        spacing = exe::GameTuning_GetSingleton(0)->spacingLevel;
        const float heading = callVirtualFloat(self->carrier.get(), 20);
        Matrix turned{};
        exe::Matrix_Copy4x4X87(&turned, exe::Matrix_BuildRotationY(&world, &heading));
        exe::Matrix_Copy4x4X87(&world, &turned);
        auto* leader = self->carrier.get();
        if (leader->worldValid == 0) exe::EntityPose_RefreshWorld(leader);
        world.place = leader->world.place;
    }
    const float wingSpan = self->shape->field_A4 * 1.8f;
    const double aside = spacing.x > wingSpan ? spacing.x : wingSpan;
    const double pair = (number + 1) / 2;
    Vec3 station{};
    bool mirroredOnlySideways = false;
    // formations 2 and 4: the height grows as the formation opens
    const auto setHeight = [&](float share, float tightness) {
        const float one = 1.0f, zero = 0.0f;
        share = exe::Math_MinFloatByRef(&one, &share);
        station.y = pair * spacing.y * exe::Math_MaxFloatByRef(&zero, &share);
        mirroredOnlySideways = 0.2f > tightness;
    };
    switch (self->formation) {
    case 1: {
        const double tightness = self->tightness;
        station = {float(pair * aside * tightness), float(pair * spacing.y * tightness), float(pair * spacing.z * tightness)};
        break;
    }
    case 2: {
        const float one = 1.0f, least = 0.8f;
        station.z = 1.0 / exe::Math_MaxFloatByRef(&one, &self->tightness) * (pair * spacing.z);
        const float tightness = self->tightness;
        const float wide = (double(tightness) - 1.0) * 2.0 + 1.0;
        station.x = pair * aside * exe::Math_MaxFloatByRef(&least, &wide);
        setHeight(2.2f - double(tightness) * 1.2f, tightness);
        break;
    }
    case 3: {
        const bool line = exe::GameTuning_GetSingleton(0)->field_3E8 != 0;
        const double tightness = self->tightness;
        if (line) {
            const double loose = 1.0 - tightness;
            const float looseX = number * aside * 0.15f, tightX = aside * pair;
            const float looseZ = number * double(spacing.z) * 0.8f, tightZ = spacing.z * pair;
            station.x = looseX * loose + tightX * tightness;
            station.z = looseZ * loose + tightZ * tightness;
        }
        else {
            station.x = (0.7f * tightness + 0.3f) * (pair * aside);
            station.z = (0.25 * tightness + 0.75) * (pair * spacing.z);
        }
        station.y = pair * spacing.y * self->tightness;
        break;
    }
    case 4: {
        const double tightness = self->tightness;
        const float least = 0.4f, wide = (tightness - 1.0) * 0.8f + 1.0;
        station.z = (tightness * 0.8f + 0.2f) * (pair * spacing.z);
        station.x = pair * aside * exe::Math_MaxFloatByRef(&least, &wide);
        setHeight(2.4f - double(self->tightness) * 1.4f, self->tightness);
        break;
    }
    case 5:
        station.x = pair * aside;
        break;
    }
    if (number & 1) {
        station.x = -station.x;
        if (!mirroredOnlySideways) {
            if (exe::GameTuning_GetSingleton(0)->field_3E9 == 0) station.y = -station.y;
            if (exe::GameTuning_GetSingleton(0)->field_3E8 == 0) station.z = -station.z;
        }
    }
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(&station, &place, &world);
    out->place = place;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::placeInFormation), "auto_ai", "PlaneSquadron_FormationStationPoint", GAME_MEMBER(PlaneSquadron_FormationStationPoint)},
};
const bool installed = install(rows);
}  // namespace
}
