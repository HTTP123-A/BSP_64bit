// by hand: fix_ai, 15.12.2026; the judge: proven
#include "landing_lane_update_formation_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_landing_lane_update_formation {
namespace {
constexpr Matrix kIdentity{{1.0f, 0.0f, 0.0f}, 0.0f, {0.0f, 1.0f, 0.0f}, 0.0f, {0.0f, 0.0f, 1.0f}, 0.0f, {0.0f, 0.0f, 0.0f}, 1.0f};

float sinOf(double angle) { return std::sin(double(float(angle))); }

// the place of one soldier in the row: beside the middle, on the water it sways
Matrix placeInRow(LandingLane* lane, const Matrix& row, float rowTime, s32 column, s32 index, float spacing, float sway) {
    Matrix place = row;
    if (lane->columns > 1) {
        const float aside = (column - (lane->columns - 1.0) * 0.5) * spacing;
        const Vec3 offset{aside * row.right.x, row.right.y * aside, aside * row.right.z};
        place.place = {row.place.x + offset.x, offset.y + row.place.y, offset.z + row.place.z};
    }
    if (lane->landscape && rowTime > lane->startTime) {
        const double time = rowTime, number = index;
        place.place.x = double(sinOf(time * 0.27f + number * 42.45)) * sway * sinOf(time * 0.32f + number * 97.76) + place.place.x;
        place.place.z = double(sinOf(time * 0.29f + number * 54.23)) * sway * sinOf(time * 0.34f + number * 83.87) + place.place.z;
        auto* landscape = lane->landscape.get();
        place.place.y = exe::Landscape_ForwardLocalHeight(landscape, place.place.x, place.place.z) - landscape->waterDepth;
        if (lane->onLand == 0) {
            Vec3 normal{};
            place.up = *exe::Landscape_ForwardLocalNormal(lane->landscape, &normal, place.place.x, place.place.z);
            exe::Matrix_OrthonormalizeFromRowYThenZ(&place);
        }
    }
    if (lane->onLand != 0) {        // two lines
        const double step = index % 2 * double(0.3f) - double(0.15f);
        place.place.x = place.place.x + step;
        place.place.z = step + place.place.z;
    }
    return place;
}

Soldier* newSoldier(LandingLane* lane, s32 index) {
    const s32 pick = exe::WeightedIndex_PickBySeed(index, &lane->prototypePick);
    auto* prototype = (lane->onLand != 0 ? lane->walkers : lane->swimmers)[pick].get();
    auto* soldier = callVirtual<Soldier*>(prototype, 2 /* Clone */);
    const Matrix identity = kIdentity;
    const s32 second = exe::PathObject_GetEntity(lane->path)->field_30;
    const s32 first = exe::PathObject_GetEntity(lane->path)->field_3C;
    callVirtual(soldier, 38, {first, second, &identity});
    auto* end = lane->soldiers.end.get();
    const Ref<Soldier> value{addressOf(soldier)};
    auto* node = exe::SoldierList_NewNode(end, end->previous, &value);
    exe::SoldierList_AddToCount(&lane->soldiers, 1);
    end->previous.address = addressOf(node);
    node->previous->next.address = addressOf(node);
    callVirtual(soldier, 69, {lane});
    callVirtual(soldier, 40);
    if (lane->onLand != 0 && lane->animations && lane->animationsEnd.get() - lane->animations.get() != 0) {
        const s32 animation = exe::WeightedIndex_PickBySeed(index, &lane->animationPick);
        exe::Soldier_StartAnimation(soldier, &lane->animations[animation], 1, 0);
    }
    return soldier;
}

// 497BB0
// puts the soldiers of a landing boat into rows on their way to the beach, and makes those that are not there yet
void LandingLane_UpdateFormation(LandingLane* self, float time, bool always) {
    float spread = (double(time) - self->startTime) / (double(self->spreadTime) - self->startTime);
    if (!(spread > 0.0f)) spread = 0.0f;
    const double tight = 1.0 - spread;
    const float rowStep = double(self->rowStepSpread) * spread + self->rowStep * tight;
    const float spacing = double(self->spacingSpread) * spread + tight * self->spacing;
    const float sway = double(spread) * self->field_48 * self->field_44 * self->field_130;
    auto* missing = self->missing.end->next.get();
    auto* node = self->soldiers.end->next.get();
    s32 index = 0;
    for (s32 row = 0; row < self->rows; ++row, time -= rowStep) {
        Matrix middle = kIdentity;
        Vec3 place{};
        exe::CameraPath_SampleWorld(self->path, time, &place, 0, 0);
        const Vec3 half{self->halfSize.x + spacing, self->halfSize.y + spacing, spacing + self->halfSize.z};
        const Box box{{place.x - half.x, place.y - half.y, place.z - half.z}, {half.x + place.x, place.y + half.y, place.z + half.z}};
        const bool visible = always || exe::Game_IsAabbInView(g_E188A8, &box);
        if (visible) {
            exe::CameraPath_SampleWorld_7B03C0(self->path, time, &middle.place, &middle.forward, 0);
            middle.up = g_worldUp;
            exe::Matrix_OrthonormalizeFromRowYThenZ(&middle);
        }
        for (s32 column = 0; column < self->columns; ++column, ++index) {
            if (missing != self->missing.end.get() && missing->index == index) {
                missing = missing->next.get();
                continue;
            }
            Matrix world{};
            if (visible) world = placeInRow(self, middle, time, column, index, spacing, sway);
            Soldier* soldier;
            if (node == self->soldiers.end.get()) {
                soldier = newSoldier(self, index);
                node = self->soldiers.end.get();
                if (visible) soldier->world = world;
            }
            else {
                soldier = node->soldier.get();
                node = node->next.get();
                if (visible && soldier->shown != 0) exe::Matrix_Copy4x4X87(&soldier->world, &world);
            }
            if (!visible) {
                if (soldier->shown != 0) callVirtual(soldier, 70 /* Hide */);
                continue;
            }
            if (soldier->shown == 0) {
                callVirtual(soldier, 71 /* Show */);
                soldier->world = world;
            }
            auto* scene = soldier->scene.get();
            soldier->field_C8 = 0;
            soldier->field_10C = 0;
            for (; scene; scene = scene->parent.get()) exe::SceneNode_InvalidateSubtreePose(scene);
            callVirtual(soldier, 54);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_LandingLane_UpdateFormation), "ai_landing_lane_update_formation", "LandingLane_UpdateFormation", GAME_MEMBER(LandingLane_UpdateFormation)},
};
extern "C" const x32::Fn k3a_00497BB0 = GAME_MEMBER(LandingLane_UpdateFormation); extern "C" void k3_00497BB0(x32::Cpu& c) { k3a_00497BB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
