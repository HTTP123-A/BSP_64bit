// xai9ddcc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ai/driver_state.h"
#include "own/ai/ranges.h"
#include "own/ai/neighbour.h"
#include "own/ai/ship_navigation.h"
#include "own/ai/zone_search.h"
#include "xai9ddcc0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ddcc0e {
namespace {
// 9DDCC0
void ShipAiDebug_Draw(ShipAiDebug* self) {
    DebugDraw debugDraw2{};
    debugDraw2.field_0 = 1.0f;
    debugDraw2.field_4 = 1.0f;
    debugDraw2.field_8 = 1.0f;
    debugDraw2.field_C = 1.0f;
    if (!(g_F8A700 & 1)) {
        global<u32>(game::exe::var::data::data_F8A700) |= 1;
        g_F8A6F0 = 1.0f;
        g_F8A6F4 = 1.0f;
        g_F8A6F8 = 0.0f;
        g_F8A6FC = 1.0f;
    }
    DebugDraw debugDraw{};
    debugDraw.field_0 = self->field_18C;
    const float x_190 = self->field_190;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = x_190;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6F0, 5.0f, &debugDraw2, 1);
    debugDraw2.field_0 = 1.0f;
    debugDraw2.field_4 = 1.0f;
    debugDraw2.field_8 = 1.0f;
    debugDraw2.field_C = 1.0f;
    if (!(g_F8A700 & 1)) {
        global<u32>(game::exe::var::data::data_F8A700) |= 1;
        g_F8A6F0 = 1.0f;
        g_F8A6F4 = 1.0f;
        g_F8A6F8 = 0.0f;
        g_F8A6FC = 1.0f;
    }
    debugDraw.field_0 = self->field_194;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = self->field_198;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6F0, 5.0f, &debugDraw2, 1);
    auto* child_3FC = self->field_3FC.get();
    if (child_3FC) {
        const s32 global_E0E300 = g_E0E300;
        if (global_E0E300 < 0 || child_3FC->field_174 == global_E0E300) {
            const auto& plans = game::ai::planChoiceOf(self);
            game::ai::drawPlan(self->field_2FC == 0 ? plans.followed : plans.worked);
            if (!(g_F8A6EC & 1)) {
                global<u32>(game::exe::var::data::data_F8A6EC) |= 1;
                g_F8A6DC = 0.0f;
                g_F8A6E0 = 1.0f;
                g_F8A6E4 = 1.0f;
                g_F8A6E8 = 1.0f;
            }
            const float x_3C8 = self->field_3C8;
            debugDraw.field_4 = 1.0f;
            debugDraw2.field_0 = self->field_18C;
            debugDraw2.field_4 = 5.0f;
            const float x_1902 = self->field_190;
            debugDraw.field_0 = 0.0f;
            debugDraw.field_8 = 0.0f;
            debugDraw2.field_8 = x_1902;
            exe::DebugDraw_CircleAroundAxis(&debugDraw2, &debugDraw, x_3C8, game::exe::var::data::data_F8A6DC, 64);
            if (!(g_F8A6EC & 1)) {
                global<u32>(game::exe::var::data::data_F8A6EC) |= 1;
                g_F8A6DC = 0.0f;
                g_F8A6E0 = 1.0f;
                g_F8A6E4 = 1.0f;
                g_F8A6E8 = 1.0f;
            }
            const float x_3C82 = self->field_3C8;
            debugDraw2.field_4 = 1.0f;
            debugDraw.field_0 = self->field_194;
            debugDraw.field_4 = 5.0f;
            const float x_198 = self->field_198;
            debugDraw2.field_0 = 0.0f;
            debugDraw2.field_8 = 0.0f;
            debugDraw.field_8 = x_198;
            exe::DebugDraw_CircleAroundAxis(&debugDraw, &debugDraw2, x_3C82, game::exe::var::data::data_F8A6DC, 64);
            if (!(g_F8A6B0 & 1)) {
                global<u32>(game::exe::var::data::data_F8A6B0) |= 1;
                g_F8A6A0 = 1.0f;
                g_F8A6A4 = 0.0f;
                g_F8A6A8 = 0.0f;
                g_F8A6AC = 1.0f;
            }
            exe::AvoidZoneDebug_DrawSelectedSegments(&self->field_A3C, game::exe::var::data::data_F8A6A0);
            if (!(g_F8A700 & 1)) {
                global<u32>(game::exe::var::data::data_F8A700) |= 1;
                g_F8A6F0 = 1.0f;
                g_F8A6F4 = 1.0f;
                g_F8A6F8 = 0.0f;
                g_F8A6FC = 1.0f;
            }
            exe::AvoidZoneDebug_DrawSelectedSegments(&self->field_A5C, game::exe::var::data::data_F8A6F0);
            if (self->field_A90 != 0) {
                auto* colourRecordA = exe::ShipAiDebug_ColourRecordA();
                exe::DebugDraw_WireSphereMarker(&self->field_A94, exe::ShipAiDebug_ColourRecordB(), 5.0f, colourRecordA, 1);
            }
            for (const game::ai::Neighbour* one : game::ai::neighboursOf(self)) exe::ShipAiDebug_DrawBoxLines(game::ai::shellOf(one));
        }
    }
}

// 9E2F10
void ShipAiGoalMember_OnObservedReleased(ShipAi* self, s32 extra, Object_22* object) {
    const s32 value_0 = bitsOf(self->deadline158.field_0);
    if (pointer<Observer>(value_0)->field_C8 == 0) exe::EntityPose_RefreshWorld(value_0, extra);
    auto* vector3f = as<Vector3f>(&self->deadline158.field_4);
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(vector3f, &place, value_0 + 204);
    vector3f->field_0 = place.x;
    vector3f->field_4 = place.y;
    vector3f->field_8 = bitsOf(place.z);
    part<u8>(self->classReference168, 0) = 1;
    const s32 result = callVirtual<s32>(object, 1);
    if (result == s32(bitsOf(self->deadline158.field_0))) {
        self->deadline158.field_0 = 0.0f;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 9E4920
ShipAiSubAttack* function_9E4920(ShipAiSubAttack* self, u32 arg1) {
    exe::ShipAiObserverMember_DestructBody(&self->seeded);
    self->intervalC8 = kTable_Vt00D056D0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_9E2F10(Cpu& c) { enterPrivate(c, 1, [&] { return ShipAiGoalMember_OnObservedReleased(incoming<ShipAi*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Object_22*>(c, 0)); }); }

// Hand-written lifetime rows for the captain and its embedded records.
ShipAi* seedSteering(ShipAi* self) {
    game::ai::startSteering(self);
    game::ai::seedBackup(self);
    game::ai::startPlans(pointer<void>(addressOf(self) - u32(offsetof(game::ai::Navigation, shellSteering))));
    self->field_164 = 0.0f;
    self->field_178 = 0.0f;
    self->field_16C = 0.0f;
    self->field_168 = bitsOf(0.0f);
    self->field_160 = 0.0f;
    self->field_170 = 0.0f;
    part<u8>(self->field_174, 0) = 0;
    self->field_184 = 1.0f;
    self->field_180 = 1.0f;
    self->field_17C = game::ai::ranges::approachMetres;
    self->field_188 = 0.0f;
    self->field_18C = 0.0f;
    self->field_190 = -1.0f;
    self->field_1AC.field_14 = -1.0f;
    self->field_1AC.field_10 = -1.0f;
    self->field_1AC.field_4 = 0.0f;
    self->field_1A4 = 0.0f;
    self->field_19C = 0.0f;
    self->field_1AC.field_C = bitsOf(0.0f);
    self->field_198 = 0.0f;
    part<u8>(self->field_1A0, 0) = 1;
    self->field_1AC.field_0 = 0.0f;
    self->field_1AC.field_8 = 0.0f;
    part<u8>(self->field_1A8, 0) = 0;
    self->field_1AC.field_18 = 0;
    self->field_1AC.field_19 = 0;
    self->field_1AC.field_1A = 0;
    game::ai::startStation(self);
    game::ai::seedBackupStation(self);
    self->field_20C = 0.15f;
    self->field_200 = 1e+01f;
    self->field_214 = 1e+02f;
    self->field_210 = 1e+02f;
    self->field_204 = 4e+02f;
    self->field_208 = 4e+02f;
    self->field_220 = 5e+01f;
    self->field_218 = 4e+02f;
    self->field_21C = game::ai::ranges::approachMetres;
    return self;
}

void destroyNavigation(Unknown* self) {
    game::ai::endNavigation(self);
    game::ai::endSectors(self);
    self->vtable = kTable_ShipAi;
    auto* obstacles = &self->field_404;
    for (s32 i = 0; i < self->field_400; ++i) {
        const s32 obstacle = obstacles[i];
        if (obstacle != 0) {
            exe::ObservedOwnerBase_Destroy(obstacle + 76);
            exe::ShipAiPathNode_ObserverDestructBody(obstacle + 52);
            exe::free(obstacle);
            obstacles[i] = 0;
        }
    }
    game::ai::endNeighbours(self);
    game::ai::endZones(self);
    game::ai::endPlans(self);
}

ShipAi* constructNavigation(ShipAi* self, EntityPose* ship) {
    self->turnBudget08 = kTable_ShipAi;
    game::ai::startCosts(&self->field_4);
    auto* profile = as<Object_7>(self->items_46);
    profile->field_100 = 1;
    std::memset(profile, 0, 256u);
    self->field_148 = 0.0f;
    self->field_14C = 0.0f;
    self->field_170 = 0.0f;
    part<u8>(self->field_160, 0) = 0;
    self->field_164 = 0.0f;
    self->field_168 = 0;
    self->field_15C = 1e+11f;
    self->field_158 = 1e+11f;
    exe::ShipAi_NavigationBlockSeedDefaults(&self->field_1AC.field_18);
    self->field_3EA = 0;
    self->field_3E9 = 0;
    self->field_3E8 = 0;
    game::ai::startSectors(self);
    // Three zone searches start without a layer or segments.
    game::ai::startZones(self);
    self->field_A90 = 0;
    self->entityPose_3FC.address = addressOf(ship);
    auto* submarine = ship && callVirtual<bool>(ship, 23, {8}) ? ship : nullptr;
    self->entityPose_3F8.address = addressOf(submarine);
    self->field_168 = ship->shipClass_538->field_570;
    const float fullRadius = exe::ShipClass_TurnCircleRadiusAtThrottle(self->entityPose_3FC->shipClass_538, 1.0f);
    auto* entityPose_3FC = self->entityPose_3FC.get();
    self->field_3C8 = fullRadius;
    self->field_3E4 = entityPose_3FC->field_9C8 * 0.45f;
    float lookAhead = entityPose_3FC->shipClass_538->topSpeed * 1.5f;
    const float minimum = entityPose_3FC->field_9C8 * 0.4f;
    if (minimum > lookAhead) lookAhead = minimum;
    self->field_3D4 = lookAhead;
    self->field_3D8 = 1.5f * lookAhead;
    const float cruiseRadius = exe::ShipClass_TurnCircleRadiusAtThrottle(entityPose_3FC->shipClass_538, s32(floatBits(0.9f)));
    auto* hull = self->entityPose_3FC.get();
    self->field_3CC = cruiseRadius;
    float angle = hull->shipClass_538->field_4F8;
    if (0.06981317f > angle) angle = 0.06981317f;
    const float radius = self->field_3C8;
    self->field_3D0 = angle;
    float diameter = radius + radius;
    self->field_340 = diameter;
    self->field_1AC.field_8 = self->field_3E4 / (cruiseRadius * 1.5f);
    const float length = hull->field_9C8;
    self->field_1AC.field_C = bitsOf(std::sqrt(cruiseRadius * cruiseRadius - length * length * 0.25f));
    for (int i = 0; i < 2; ++i) game::ai::planOfTwo(self, i).ship = pointer<game::ai::Ship>(addressOf(hull));
    if (2.5e+02f > diameter) diameter = 2.5e+02f;
    self->field_318 = diameter;
    self->items_400[0] = 0u;
    game::ai::startNeighbours(self);
    self->field_148 = -exe::Random_UniformFloatRange(0, 0, 1.0f);
    game::ai::startCrowding(self);
    self->field_3F0 = 3;
    self->field_3EC = 1;
    self->field_3F4 = 1;
    self->field_3F5 = 0;
    exe::ShipAi_HullPreStep(self, 1);
    return self;
}

x32::Rep lifetimeRows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_NavigationBlockSeedDefaults), "ai_ships", "seedSteering", GAME_MEMBER(seedSteering)},
    {EXE_ROW(fn::other::Unknown_Dtor_009e0130), "ai_ships", "destroyNavigation", GAME_MEMBER(destroyNavigation)},
    {EXE_ROW(fn::ships::BSP_ShipAi_NavigationBlockConstruct), "ai_ships", "constructNavigation", GAME_MEMBER(constructNavigation)},
};
extern "C" const x32::Fn k3a_009DFCB0 = GAME_MEMBER(seedSteering); extern "C" void k3_009DFCB0(x32::Cpu& c) { k3a_009DFCB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E0130 = GAME_MEMBER(destroyNavigation); extern "C" void k3_009E0130(x32::Cpu& c) { k3a_009E0130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E4330 = GAME_MEMBER(constructNavigation); extern "C" void k3_009E4330(x32::Cpu& c) { k3a_009E4330(c); }   // K3 direct target
const bool lifetimeInstalled = install(lifetimeRows);

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::ShipAiDebug_Draw), "auto_ai", "ShipAiDebug_Draw", GAME_MEMBER(ShipAiDebug_Draw)},
    {s32(game::exe::fn::ships::BSP_ShipAiGoalMember_OnObservedReleased), "auto_ai", "ShipAiGoalMember_OnObservedReleased", enter_9E2F10},
    {EXE_ROW(fn::ai::function_9E4920), "auto_ai", "function_9E4920", GAME_MEMBER(function_9E4920)},
};
const bool installed = install(rows);
}  // namespace
}
