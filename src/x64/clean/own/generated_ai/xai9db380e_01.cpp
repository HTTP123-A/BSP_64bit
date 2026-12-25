// xai9db380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ai/zone_search.h"
#include "xai9db380e_calls.h"
#include "own/ai/path_plan.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9db380e {
namespace {
// 9DB380
void ShipAiObserverMember_DestructA(ShipAiObserverMember* self) {
    exe::ShipAiObserverMember_DestructBody(advance(self, 8));
    self->field_0 = kTable_Vt00D056D0;
}

// 9DB3D0
void ShipAiObserverMember_DestructB(ShipAiObserverMember* self) {
    exe::ShipAiObserverMember_DestructBody(advance(self, 8));
    self->field_0 = kTable_Vt00D056D0;
}

// 9DB420
void ShipAiObserverMember_DestructC(ShipAiObserverMember* self) {
    exe::ShipAiObserverMember_DestructBody(advance(self, 8));
    self->field_0 = kTable_Vt00D056D0;
}

// 9DB470
void ShipAiBrain_DestructMembers(ShipAiBrain* self) {
    auto* child_D4 = self->field_D4.get();
    self->field_D0 = kText_x;
    if (child_D4) callVirtual(child_D4, 2);
    auto* object = &self->field_58;
    exe::ShipAiObserverMember_DestructBody(&object->field_8);
    object->field_0 = kTable_Vt00D056D0;
    auto* object2 = &self->field_34;
    exe::ShipAiObserverMember_DestructBody(&object2->field_8);
    object2->field_0 = kTable_Vt00D056D0;
    auto* botStateRegistry = !self ? nullptr : &self->field_20;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::ShipAiObserverMember_DestructBody(&self->field_8);
    self->field_0 = kTable_Vt00D056D0;
}

// 9DBBC0
s32 LinkedList_ElementAt(LinkedList* self, s32 arg1) {
    if (arg1 < 0 || arg1 >= self->field_0) return 0;
    auto* child_4 = self->field_4.get();
    if (!child_4) return 0;
    s32 value = 0;
    while (arg1 != value) {
        child_4 = child_4->field_4.get();
        ++value;
        if (!child_4) return 0;
    }
    if (!child_4) return 0;
    return child_4->field_8;
}

// 9DC060
bool ShipAi_RefreshContactTrack_Provisional(ShipAi* self, s32 extra) {
    if (self->field_64 != 0) return self->field_64 == 0;
    const s32 value_48 = bitsOf(self->field_48);
    Math math{};
    Geometry geometry{};
    if (value_48 != 0) {
        if (pointer<EntityPose>(value_48)->worldValid == 0) exe::EntityPose_RefreshWorld(value_48, extra);
        const float x_104 = pointer<EntityPose>(value_48)->field_104;
        self->sectors = pointer<EntityPose>(value_48)->field_FC;
        self->field_30 = x_104;
        auto* result = callVirtual<Vec3*>(pointer<void>(bitsOf(self->field_48)), 13, {&geometry});
        const float z = result->z;
        auto* vector2f = as<Vector2f>(&self->deadline15c.field_C);
        vector2f->field_0 = result->x;
        vector2f->field_4 = z;
        math.field_0 = exe::Vector2f_LengthWithCutoff(vector2f);
        const float x_0 = math.field_0;
        self->deadline15c.field_0 = x_0;
        math.field_0 = x_0;
        const float x_02 = math.field_0;
        vector2f->field_0 /= x_02;
        vector2f->field_4 /= x_02;
        self->deadline15c.field_8 = at<float>(pointer<u8>(bitsOf(self->field_48)), 1132);
        self->deadline15c.field_0 = self->deadline15c.field_4 + self->deadline15c.field_0;
        return self->field_64 == 0;
    }
    const s32 value_60 = self->field_60;
    if (value_60 == 0) {
        self->field_64 = 1;
        return self->field_64 == 0;
    }
    if (pointer<EntityPose>(value_60)->worldValid == 0) exe::EntityPose_RefreshWorld(value_60, extra);
    const float x_1042 = pointer<EntityPose>(value_60)->field_104;
    self->sectors = pointer<EntityPose>(value_60)->field_FC;
    self->field_30 = x_1042;
    auto* math2 = &self->deadline15c;
    math2->field_0 = exe::UnitController_GetBodyAxisSpeed(at<s32>(pointer<u8>(self->field_60), 4120));
    const float result2 = callVirtualFloat(pointer<void>(self->field_60), 20);
    const float x_03 = math2->field_0;
    const s32 value_602 = self->field_60;
    if (x_03 > 0.0f) {
        math.field_0 = x_03;
    }
    else {
        math.field_0 = -0.0f - x_03;
    }
    math.field_0 = exe::Math_InterpolateClamped(1.0f, 0, 5.0f, 2.0f, math.field_0);
    const float currentCommandYawRate = exe::UnitInstance_GetCurrentCommandYawRate(value_602);
    float local{};
    local = 0.35f;
    math.field_0 = currentCommandYawRate * math.field_0;
    geometry.field_0 = -0.35f;
    exe::Math_ClampInPlace(&math, &geometry, &local);
    float subtractWrappedAngle{};
    if (math2->field_0 > -0.4f) {
        subtractWrappedAngle = exe::Math_SubtractWrappedAngle(result2, math.field_0);
        geometry.field_0 = 0.1f;
        math2->field_0 = exe::Math_MaxFloatByRef(math2, &geometry);
    }
    else {
        const float addWrappedAngle = exe::Math_AddWrappedAngle(result2, 0x40490fdb);
        subtractWrappedAngle = exe::Math_AddWrappedAngle(addWrappedAngle, math.field_0);
        math2->field_0 = -0.0f - math2->field_0;
    }
    auto* headingToDirection = exe::Geometry_HeadingToDirection(&geometry, subtractWrappedAngle);
    self->deadline15c.field_C = headingToDirection->field_0;
    at<float>(&self->deadline15c, 16) = headingToDirection->field_4;
    self->deadline15c.field_8 = subtractWrappedAngle;
    return self->field_64 == 0;
}

// 9DD9C0
void drawOnePlan(const game::ai::PathPlan* self) {
    if (self->first) game::ai::drawPathTree(self->first);
    if (pointer<Object_34>(addressOf(self->ship))->field_174 != g_E0E300) return;
    const float x_4C = self->turnRadius;
    Object_33 local{};
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = 1.0f;
    Vec3 place{};
    place.y = 1.0f;
    DebugDraw debugDraw{};
    debugDraw.field_0 = self->turnCentre.x;
    const float x_64 = self->turnCentre.y;
    place.x = 0.0f;
    place.z = 0.0f;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = x_64;
    exe::DebugDraw_CircleAroundAxis(&debugDraw, &place, x_4C, &local, 64);
    const u32 global_F8A700 = g_F8A700;
    if (!(global_F8A700 & 1)) {
        const u32 value = global_F8A700 | 1;
        g_F8A700 = value;
        g_F8A6F0 = 1.0f;
        g_F8A6F4 = 1.0f;
        g_F8A6F8 = 0.0f;
        g_F8A6FC = 1.0f;
        if (!(value & 1)) {
            g_F8A700 = value | 1;
            g_F8A6F0 = 1.0f;
            g_F8A6F4 = 1.0f;
            g_F8A6F8 = 0.0f;
            g_F8A6FC = 1.0f;
        }
    }
    debugDraw.field_0 = self->ahead.x;
    const float x_54 = self->ahead.y;
    debugDraw.field_4 = 0.0f;
    debugDraw.field_8 = x_54;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6F0, 1e+01f, game::exe::var::data::data_F8A6F0, 1);
    const u32 global_F8A6D8 = g_F8A6D8;
    if (!(global_F8A6D8 & 1)) {
        const u32 value2 = global_F8A6D8 | 1;
        g_F8A6D8 = value2;
        g_F8A6C8 = 0.0f;
        g_F8A6CC = 0.0f;
        g_F8A6D0 = 1.0f;
        g_F8A6D4 = 1.0f;
        if (!(value2 & 1)) {
            g_F8A6D8 = value2 | 1;
            g_F8A6C8 = 0.0f;
            g_F8A6CC = 0.0f;
            g_F8A6D0 = 1.0f;
            g_F8A6D4 = 1.0f;
        }
    }
    const float x_58 = self->unknown58.x;
    debugDraw.field_4 = 0.0f;
    const float x_5C = self->unknown58.y;
    debugDraw.field_0 = x_58;
    debugDraw.field_8 = x_5C;
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6C8, 1e+01f, game::exe::var::data::data_F8A6C8, 1);
}
void ShipAiDebug_DrawPlan(game::ai::PathPlanShell* self) { drawOnePlan(game::ai::pathPlanOf(self)); }

// ---- functions whose arguments come in registers
void enter_9DC060(Cpu& c) { enterPrivate(c, 0, [&] { return ShipAi_RefreshContactTrack_Provisional(incoming<ShipAi*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::ShipAiObserverMember_DestructA), "auto_ai", "ShipAiObserverMember_DestructA", GAME_MEMBER(ShipAiObserverMember_DestructA)},
    {EXE_ROW(fn::ai::ShipAiObserverMember_DestructB), "auto_ai", "ShipAiObserverMember_DestructB", GAME_MEMBER(ShipAiObserverMember_DestructB)},
    {EXE_ROW(fn::ai::ShipAiObserverMember_DestructC), "auto_ai", "ShipAiObserverMember_DestructC", GAME_MEMBER(ShipAiObserverMember_DestructC)},
    {EXE_ROW(fn::ships::BSP_ShipAiBrain_DestructMembers), "auto_ai", "ShipAiBrain_DestructMembers", GAME_MEMBER(ShipAiBrain_DestructMembers)},
    {EXE_ROW(fn::other::BSP_LinkedList_ElementAt), "auto_ai", "LinkedList_ElementAt", GAME_MEMBER(LinkedList_ElementAt)},
    {s32(game::exe::fn::ships::BSP_ShipAi_RefreshContactTrack_Provisional), "auto_ai", "ShipAi_RefreshContactTrack_Provisional", enter_9DC060},
    {EXE_ROW(fn::render::BSP_ShipAiDebug_DrawPlan), "auto_ai", "ShipAiDebug_DrawPlan", GAME_MEMBER(ShipAiDebug_DrawPlan)},
};
extern "C" const x32::Fn k3a_009DB470 = GAME_MEMBER(ShipAiBrain_DestructMembers); extern "C" void k3_009DB470(x32::Cpu& c) { k3a_009DB470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009DD9C0 = GAME_MEMBER(ShipAiDebug_DrawPlan); extern "C" void k3_009DD9C0(x32::Cpu& c) { k3a_009DD9C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009DC060 = &::game::xai9db380e::enter_9DC060; extern "C" void k3_009DC060(x32::Cpu& c) { k3a_009DC060(c); }   // K3 direct target (batch 6: adapter of this module)
namespace game::ai { void drawPlan(const PathPlan* plan) { return ::game::xai9db380e::drawOnePlan(plan); } }
