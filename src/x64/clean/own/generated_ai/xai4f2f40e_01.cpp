// xai4f2f40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai4f2f40e_calls.h"
#include "../auto/plain_support.h"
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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_4F3BA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48);
    eax = arg2;
    word2C = ebx;
    word30 = ebp;
    word34 = esi;
    esi = edx;
    fpu.push(memory<float>(esi));
    ebx = arg3;
    part<float>(word28, 0) = float(fpu.pop());
    word38 = edi;
    fpu.push(memory<float>(eax));
    ebp = ecx;
    fpu[0] = fpu.sub(fpu[0], part<float>(word28, 0));
    edi = ebx;
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 4));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg2, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(arg3, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4F3C0E;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg3, 0) = float(fpu.pop());
    fpu.push(part<float>(arg3, 0));
    part<float>(arg3, 0) = float(fpu.pop());
    goto at4F3C19;
at4F3C0E:
    x0 = {};
     fpu.drop();
    arg3 = x0.u[0];
at4F3C19:
    fpu.push(part<float>(word18, 0));
    eax = entry - 0x20;
    fpu.push(part<float>(arg3, 0));
    word3C = eax;
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = entry - 0x18;
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    word40 = ecx;
    edx = entry - 8;
    word44 = edx;
    word48 = ebp;
    edx = entry - 0x10;
    ecx = esi;
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word14, 0), fpu[0]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = -fpu[0];
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    enter(c, entry - 0x48, game::exe::fn::other::BSP_Math_SegmentParameters2D, game::exe::fn::other::BSP_Geometry_CircleSegmentIntersections_004F3BA0 + 0xC0);  // Math_SegmentParameters2D
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    fpu.push(part<float>(word20, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4F3D67;
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at4F3D7C;
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at4F3D09;
    fpu.push(part<float>(arg3, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at4F3D09;
    fpu.push(part<float>(word10, 0));
    edi = ebx + 8;
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(wordC, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word20, 0));
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word1C, 0));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    memory<float>(ebx) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    memory<float>(ebx + 4) = float(fpu.pop());
    goto at4F3D0B;
at4F3D09:
     fpu.drop();
at4F3D0B:
    fpu.push(part<float>(word18, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at4F3D7E;
    fpu.push(part<float>(arg3, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at4F3D7E;
    fpu.push(part<float>(word10, 0));
    eax = edi;
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    edi += 8;
    part<float>(word18, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(wordC, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi));
    fpu[0] = fpu.add(fpu[0], part<float>(word18, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 4));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    eax = edi;
    edi = word38;
    esi = word34;
    eax -= ebx;
    ebp = word30;
    eax = u32(s32(eax) >> 3);
    ebx = word2C;
    c.esp = entry + 0x10; return;
at4F3D67:
    eax = edi;
    fpu[1] = fpu[0]; fpu.drop();
    edi = word38;
     fpu.drop();
    esi = word34;
    eax -= ebx;
    ebp = word30;
    eax = u32(s32(eax) >> 3);
    ebx = word2C;
    c.esp = entry + 0x10; return;
at4F3D7C:
     fpu.drop();
at4F3D7E:
    eax = edi;
     fpu.drop();
    edi = word38;
    esi = word34;
    eax -= ebx;
    ebp = word30;
    eax = u32(s32(eax) >> 3);
    ebx = word2C;
    c.esp = entry + 0x10; return;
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
    checked::checkIndexShift<4>(advance(self, 0x44), arg2);
    exe::STL_CheckedDwordVector_CopyConstruct(arg1, s32((u32(arg2) << 4) + self->field_48));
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
    {EXE_ROW(fn::other::BSP_Geometry_CircleSegmentIntersections_004F3BA0), "auto_ai", "Geometry_CircleSegmentIntersections", enter_4F3BA0},
    {EXE_ROW(fn::AI::fn_4F4130), "auto_ai", "function_4F4130", GAME_MEMBER(function_4F4130)},
    {EXE_ROW(fn::circle2f::intersections), "auto_ai", "Circle2f_Intersections", GAME_REGISTERS(Circle2f_Intersections)},
    {EXE_ROW(fn::other::BSP_Circle2D_TangentPointsFrom), "auto_ai", "Circle2D_TangentPointsFrom", GAME_REGISTERS(Circle2D_TangentPointsFrom)},
    {EXE_ROW(fn::ai::Segment2f_ClipAgainstLine), "auto_ai", "Segment2f_ClipAgainstLine", GAME_REGISTERS(Segment2f_ClipAgainstLine)},
    {EXE_ROW(fn::other::BSP_Segment2f_SegmentDistance), "auto_ai", "Segment2f_SegmentDistance", GAME_REGISTERS(Segment2f_SegmentDistance)},
    {EXE_ROW(fn::AI::fn_4F62C0), "auto_ai", "function_4F62C0", GAME_MEMBER(function_4F62C0)},
    {EXE_ROW(fn::entity::computerHolds), "auto_ai", "Unit_RoleIsAiHeld", GAME_MEMBER(Unit_RoleIsAiHeld)},
};
extern "C" const x32::Fn k3a_004F3BA0 = enter_4F3BA0; extern "C" void k3_004F3BA0(x32::Cpu& c) { k3a_004F3BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F47B0 = GAME_REGISTERS(Circle2f_Intersections); extern "C" void k3_004F47B0(x32::Cpu& c) { k3a_004F47B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F4840 = GAME_REGISTERS(Circle2D_TangentPointsFrom); extern "C" void k3_004F4840(x32::Cpu& c) { k3a_004F4840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F49F0 = GAME_REGISTERS(Segment2f_SegmentDistance); extern "C" void k3_004F49F0(x32::Cpu& c) { k3a_004F49F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F62C0 = GAME_MEMBER(function_4F62C0); extern "C" void k3_004F62C0(x32::Cpu& c) { k3a_004F62C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00521E70 = GAME_MEMBER(Unit_RoleIsAiHeld); extern "C" void k3_00521E70(x32::Cpu& c) { k3a_00521E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F2F40 = GAME_MEMBER(Geometry_NormalizeVector2DWithCutoff); extern "C" void k3_004F2F40(x32::Cpu& c) { k3a_004F2F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F3970 = GAME_MEMBER(Circle2f_TangentChord); extern "C" void k3_004F3970(x32::Cpu& c) { k3a_004F3970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F4130 = GAME_MEMBER(function_4F4130); extern "C" void k3_004F4130(x32::Cpu& c) { k3a_004F4130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
