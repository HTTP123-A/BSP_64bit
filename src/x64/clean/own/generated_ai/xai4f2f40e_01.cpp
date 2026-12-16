// xai4f2f40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai4f2f40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai4f2f40e {
namespace {
// 4F2F40
void Geometry_NormalizeVector2DWithCutoff(Geometry* self) {
    const float x_4 = self->field_4;
    const float x_0 = self->field_0;
    const float x = x_4 * x_4 + x_0 * x_0;
    const float x2 = !(x > 1e-10) ? 1e-05f : std::sqrt(x);
    self->field_0 = x_0 / x2;
    self->field_4 = x_4 / x2;
}

// 4F3560
bool Math_RelativeEqualFloat(float first, float second) {
    float x = first - second;
    if (!(second > 0.0f)) second = -0.0f - second;
    if (!(first > 0.0f)) first = -0.0f - first;
    if (first > second) second = first;
    if (!(x > 0.0f)) x = -0.0f - x;
    if (1.0f > second) second = 1.0f;
    if (!(second * g_E0830C > x)) return false;
    return true;
}

// 4F3630
bool Math_SegmentParameters2D(Math* self, Vector2f* da, Geometry* b0, Object_4* db, Object_5* t, Object_6* u) {
    const float x_0 = da->field_0;
    const float x_02 = self->field_0;
    const float x_4 = da->field_4;
    const float x_42 = self->field_4;
    const float x_03 = b0->field_0;
    const float x_04 = db->field_0;
    const float x_43 = b0->field_4;
    const float x_44 = db->field_4;
    const float x = x_04 * x_4 - x_44 * x_0;
    if (exe::Math_RelativeEqualFloat(x, 0)) return false;
    const float x2 = (x_44 * x_02 + x_04 * x_43 - x_44 * x_03 - x_04 * x_42) / x;
    t->field_0 = x2;
    const float x3 = (x_42 * x_0 + x_03 * x_4 - x_02 * x_4 - x_43 * x_0) / -x;
    u->field_0 = x3;
    return true;
}

// 4F3970
bool Circle2f_TangentChord(Circle2f* self, Object_8* object, Object_9* object2, Object_10* object3) {
    const float x_0 = object->field_0;
    const float centre = self->centre;
    const float x = x_0 - centre;
    const float x_4 = self->field_4;
    const float x2 = object->field_4 - x_4;
    const float x3 = x2 * x2 + x * x;
    const float x4 = !(x3 > 1e-10) ? 0.0f : std::sqrt(x3);
    if (!(1e-06f > x4)) {
        const float x5 = x / x4;
        const float x6 = x2 / x4;
        const float radius = self->radius;
        if (!(1e-06f > std::fabs(x4 - radius))) {
            if (!(x4 > radius)) {
                const float radius2 = self->radius;
                object2->field_0 = x_0;
                object2->field_4 = object->field_4;
                const float x7 = std::sqrt(radius2 * radius2 - x4 * x4);
                object3->field_0 = -x6 * x7;
                object3->field_4 = x7 * x5;
                return true;
            }
            const float radius3 = self->radius;
            const float radius4 = self->radius;
            const float x8 = radius3 * radius3 / x4;
            object2->field_0 = centre + x5 * x8;
            object2->field_4 = x_4 + x8 * x6;
            const float x9 = std::sqrt(x4 * x4 - radius4 * radius4) * radius3 / x4;
            object3->field_0 = (-0.0f - x6) * x9;
            object3->field_4 = x5 * x9;
            return true;
        }
    }
    return false;
}

// 4F3BA0
s32 Geometry_CircleSegmentIntersections(Geometry* self, Math* math, float x1, Object_11* object, Object_12* object2) {
    const float x_0 = math->field_0;
    Object_5 local2{};
    local2.field_0 = object->field_0 - x_0;
    const float x_4 = math->field_4;
    local2.field_4 = object->field_4 - x_4;
    const float x_02 = local2.field_0;
    const float x_42 = local2.field_4;
    const float x = x_02 * x_02 + x_42 * x_42;
    const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
    Vector2f vector2f{};
    vector2f.field_0 = local2.field_0 / x2;
    vector2f.field_4 = local2.field_4 / x2;
    Object_4 local3{};
    local3.field_0 = -vector2f.field_4;
    local3.field_4 = vector2f.field_0;
    Object_6 local{};
    exe::Math_SegmentParameters2D(math, &vector2f, self, &local3, &local2, &local);
    const float x_03 = local.field_0;
    if (!(x_03 > -x1)) return 0;
    Object_12* object3{};
    if (x1 > x_03) {
        const float x_04 = local2.field_0;
        const float x3 = std::sqrt(x1 * x1 - x_03 * x_03);
        local2.field_0 = x_04 + x3;
        const float x4 = x_04 - x3;
        if (x4 > 0.0f && x2 > x4) {
            object3 = as<Object_12>(&object2->field_8);
            local.field_0 = vector2f.field_0 * x4;
            local.field_4 = x4 * vector2f.field_4;
            const float x5 = x_4 + local.field_4;
            object2->field_0 = x_0 + local.field_0;
            object2->field_4 = x5;
        }
        else {
            object3 = object2;
        }
        const float x_05 = local2.field_0;
        if (x_05 > 0.0f && x2 > x_05) {
            local2.field_0 = vector2f.field_0 * x_05;
            local2.field_4 = x_05 * vector2f.field_4;
            vector2f.field_0 = math->field_0 + local2.field_0;
            vector2f.field_4 = local2.field_4 + math->field_4;
            object3->field_0 = vector2f.field_0;
            object3->field_4 = vector2f.field_4;
            return s32(addressOf(&object3->field_8) - addressOf(object2)) >> 3;
        }
    }
    else {
        object3 = object2;
    }
    return s32(addressOf(object3) - addressOf(object2)) >> 3;
}

// 4F4130
s32 function_4F4130(Object_13* self) {
    const s32 value_48 = self->field_48;
    if (value_48 != 0) return self->field_4C - value_48 >> 4;
    return 0;
}

// 4F47B0
void Circle2f_Intersections(Circle2f* self, Object_14* object, s32 arg1, s32 arg2) {
    exe::Circle2f_IntersectionsByCenters(self, object, self->radius, object->field_8, arg1, arg2);
}

// 4F4840
void Circle2D_TangentPointsFrom(Circle2D* self, s32 extra, float x1, s32 arg2, s32 arg3) {
    Circle2D circle2D{};
    circle2D.field_0 = self->field_0;
    circle2D.field_4 = self->field_4;
    circle2D.field_8 = x1;
    exe::Circle2D_TangentPoints(&circle2D, extra, arg2, arg3);
}

// 4F4880
// to polish: block left with break
s32 Segment2f_ClipAgainstLine(Segment2f* self, Math* math, float x1, s32 arg2, s32 arg3, s32 arg4) {
    Object_6& local3 = argumentObject<Object_6>(2);
    const s32 value_0 = bitsOf(local3.field_0);
    Vector2f vector2f{};
    vector2f.field_0 = pointer<Object_17>(value_0)->field_0 - math->field_0;
    vector2f.field_4 = pointer<Object_17>(value_0)->field_4 - math->field_4;
    local3.field_0 = exe::Vector2f_ReciprocalLength(&vector2f);
    const float x_0 = local3.field_0;
    Object_5 local{};
    local.field_0 = vector2f.field_0 * x_0;
    local.field_4 = x_0 * vector2f.field_4;
    Object_4 local2{};
    local2.field_0 = -local.field_4;
    const float x_02 = local.field_0;
    local2.field_4 = x_02;
    Geometry geometry{};
    geometry.field_0 = self->field_0 - local2.field_0;
    geometry.field_4 = self->field_4 - x_02;
    exe::Math_SegmentParameters2D(math, &vector2f, &geometry, &local2, &local, &local3);
    const float x_03 = local3.field_0;
    if (!(x_03 >= -x1) || !(x1 >= x_03)) return 0;
    float x{};
    s32 value{};
    s32 value_4{};
    do {
        local3.field_0 = x1 * x1 - x_03 * x_03;
        local3.field_0 = std::sqrt(local3.field_0);
        local3.field_0 = local3.field_0;
        const float lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
        value_4 = bitsOf(local3.field_4);
        local3.field_0 /= lengthWithCutoff;
        const float x_04 = local.field_0;
        const float x_05 = local3.field_0;
        local3.field_0 = x_04 - x_05;
        x = x_04 + x_05;
        if (local3.field_0 >= 0.0f) {
            const float x_06 = local3.field_0;
            if (1.0f >= x_06) {
                *pointer<float>(value_4) = x_06;
                value = 1;
                break;
            }
        }
        value = 0;
    } while (false);
    if (!(x >= 0.0f) || !(1.0f >= x)) return value;
    if (value != 0) value_4 = local3.field_8;
    *pointer<float>(value_4) = x;
    const s32 value2 = value + 1;
    return value2;
}

// 4F49F0
float Segment2f_SegmentDistance(Segment2f* self, Segment2f* segment2f, Segment2f* segment2f2, Segment2f* segment2f3) {
    float local[2]{};
    if (exe::Math_SegmentCrossing2D(self, segment2f, segment2f2, segment2f3, local)) return 0.0f;
    float pointDistance = exe::Segment2f_PointDistance(self, segment2f, segment2f2);
    *local = exe::Segment2f_PointDistance(self, segment2f, segment2f3);
    const float pointDistance2 = exe::Segment2f_PointDistance(segment2f2, segment2f3, self);
    float pointDistance3 = exe::Segment2f_PointDistance(segment2f2, segment2f3, segment2f);
    if (pointDistance3 > pointDistance2) pointDistance3 = pointDistance2;
    if (!(*local > pointDistance)) pointDistance = *local;
    if (!(pointDistance3 > pointDistance)) return pointDistance3;
    return pointDistance;
}

// 4F62C0
s32 function_4F62C0(Object_18* self, s32 arg1, s32 arg2) {
    exe::STL_CheckedDwordVector_CopyConstruct(arg1, arg2 * 16 + self->field_48);
    return arg1;
}

// 521E70
bool Unit_RoleIsAiHeld(Unit* self, s32 arg1) {
    const s32 controllingPlayer = self->controllingPlayer[arg1];
    if (controllingPlayer != 8 && !exe::PartySlot_IsAiHeld(controllingPlayer)) return false;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Geometry_NormalizeVector2DWithCutoff), "auto_ai", "Geometry_NormalizeVector2DWithCutoff", GAME_MEMBER(Geometry_NormalizeVector2DWithCutoff)},
    {EXE_ROW(fn::other::BSP_Math_RelativeEqualFloat), "auto_ai", "Math_RelativeEqualFloat", GAME_STDCALL(Math_RelativeEqualFloat)},
    {EXE_ROW(fn::other::BSP_Math_SegmentParameters2D), "auto_ai", "Math_SegmentParameters2D", GAME_REGISTERS(Math_SegmentParameters2D)},
    {EXE_ROW(fn::circle2f::tangentChord), "auto_ai", "Circle2f_TangentChord", GAME_MEMBER(Circle2f_TangentChord)},
    {EXE_ROW(fn::other::BSP_Geometry_CircleSegmentIntersections_004F3BA0), "auto_ai", "Geometry_CircleSegmentIntersections", GAME_REGISTERS(Geometry_CircleSegmentIntersections)},
    {EXE_ROW(fn::AI::fn_4F4130), "auto_ai", "function_4F4130", GAME_MEMBER(function_4F4130)},
    {EXE_ROW(fn::circle2f::intersections), "auto_ai", "Circle2f_Intersections", GAME_REGISTERS(Circle2f_Intersections)},
    {EXE_ROW(fn::other::BSP_Circle2D_TangentPointsFrom), "auto_ai", "Circle2D_TangentPointsFrom", GAME_REGISTERS(Circle2D_TangentPointsFrom)},
    {EXE_ROW(fn::ai::Segment2f_ClipAgainstLine), "auto_ai", "Segment2f_ClipAgainstLine", GAME_REGISTERS(Segment2f_ClipAgainstLine)},
    {EXE_ROW(fn::other::BSP_Segment2f_SegmentDistance), "auto_ai", "Segment2f_SegmentDistance", GAME_REGISTERS(Segment2f_SegmentDistance)},
    {EXE_ROW(fn::AI::fn_4F62C0), "auto_ai", "function_4F62C0", GAME_MEMBER(function_4F62C0)},
    {EXE_ROW(fn::entity::computerHolds), "auto_ai", "Unit_RoleIsAiHeld", GAME_MEMBER(Unit_RoleIsAiHeld)},
};
extern "C" const x32::Fn k3a_004F3630 = GAME_REGISTERS(Math_SegmentParameters2D); extern "C" void k3_004F3630(x32::Cpu& c) { k3a_004F3630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F3BA0 = GAME_REGISTERS(Geometry_CircleSegmentIntersections); extern "C" void k3_004F3BA0(x32::Cpu& c) { k3a_004F3BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F47B0 = GAME_REGISTERS(Circle2f_Intersections); extern "C" void k3_004F47B0(x32::Cpu& c) { k3a_004F47B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F4840 = GAME_REGISTERS(Circle2D_TangentPointsFrom); extern "C" void k3_004F4840(x32::Cpu& c) { k3a_004F4840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F49F0 = GAME_REGISTERS(Segment2f_SegmentDistance); extern "C" void k3_004F49F0(x32::Cpu& c) { k3a_004F49F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F62C0 = GAME_MEMBER(function_4F62C0); extern "C" void k3_004F62C0(x32::Cpu& c) { k3a_004F62C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00521E70 = GAME_MEMBER(Unit_RoleIsAiHeld); extern "C" void k3_00521E70(x32::Cpu& c) { k3a_00521E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F2F40 = GAME_MEMBER(Geometry_NormalizeVector2DWithCutoff); extern "C" void k3_004F2F40(x32::Cpu& c) { k3a_004F2F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F3560 = GAME_STDCALL(Math_RelativeEqualFloat); extern "C" void k3_004F3560(x32::Cpu& c) { k3a_004F3560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F3970 = GAME_MEMBER(Circle2f_TangentChord); extern "C" void k3_004F3970(x32::Cpu& c) { k3a_004F3970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F4130 = GAME_MEMBER(function_4F4130); extern "C" void k3_004F4130(x32::Cpu& c) { k3a_004F4130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
