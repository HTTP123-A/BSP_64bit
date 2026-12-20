// xscene7ada60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene7ada60e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7ada60e {
namespace {
// 7ADA60
s32 PathSource_NearestIndex(OwnedPointsPathSource* self, Vec3* to) {
    if (callVirtual<s32>(self, 3) == 0) return -1;
    u32 local[3]{};
    auto* result = callVirtual<Vec3*>(self, 2, {local, 0});
    Vector3 vector3{};
    vector3.field_0 = to->x - result->x;
    vector3.field_4 = to->y - result->y;
    vector3.field_8 = to->z - result->z;
    float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
    if (callVirtual<s32>(self, 3) <= 1) return 0;
    s32 value = 1;
    s32 value2 = 0;
    for (;;) {
        auto* result2 = callVirtual<Vec3*>(self, 2, {local, 1});
        vector3.field_0 = to->x - result2->x;
        vector3.field_4 = to->y - result2->y;
        vector3.field_8 = to->z - result2->z;
        const float x_0 = vector3.field_0;
        const float x_4 = vector3.field_4;
        const float x_8 = vector3.field_8;
        const float x = x_0 * x_0 + x_4 * x_4 + x_8 * x_8;
        const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
        if (lengthFloatThreshold > x2) {
            value2 = value;
            lengthFloatThreshold = x2;
        }
        ++value;
        if (value >= callVirtual<s32>(self, 3)) return value2;
    }
}

// 7ADB90
Vec3* PathCursor_PointAtIndex(RefHolderDB04* self, Vec3* out, s32 index) {
    auto* child_4 = self->field_4.get();
    if (!child_4) {
        out->x = g_F87574;
        out->y = g_F87578;
        out->z = g_F8757C;
        return out;
    }
    if (index < 0) index = self->field_8;
    Vec3 place{};
    callVirtual(child_4, 2, {&place, index});
    out->x = place.x;
    out->y = place.y;
    out->z = place.z;
    return out;
}

// 7ADC30
bool EntityCommand_SlotHasNoLegs(EntityCommand* self) {
    auto* child_4 = self->field_4.get();
    if (child_4 && callVirtual<s32>(child_4, 3) > 0) return false;
    return true;
}

// 7ADC60
bool EntityCommand_IsOnFinalLeg(EntityCommand* self) {
    auto* child_4 = self->field_4.get();
    if (!child_4 || callVirtual<s32>(child_4, 3) <= 0) return true;
    const s32 value_C = self->field_C;
    if (value_C == 1) {
        if (self->field_10 != 0) {
            const s32 result = callVirtual<s32>(self->field_4.get(), 3);
            if (self->field_8 == result - 1) return true;
            if (self->field_10 != 0) return false;
        }
        if (self->field_8 == 0) return true;
    }
    return false;
}

// 7ADCC0
s32 EntityCommand_PathCursorNextIndex(EntityCommand* self) {
    const s32 value_C = self->field_C;
    const s32 value = value_C - 1;
    s32 value_8 = self->field_8;
    s32 value2{};
    if (value_C != 1) {
        const s32 value3 = value - 1;
        if (value != 1) {
            const s32 value4 = u8(value3 - 1);
            if (value3 != 1) return value_8;
            if (self->field_10 != u8(value4)) {
                if (value_8 != callVirtual<s32>(self->field_4.get(), 3) - 1) return value_8 + 1;
                return 0;
            }
            if (value_8 != 0) {
                value2 = value_8 - 1;
                return value2;
            }
            value_8 = callVirtual<s32>(self->field_4.get(), 3);
            value2 = value_8 - 1;
            return value2;
        }
        if (value_8 == 0) {
            self->field_10 = 1;
            return 1;
        }
        if (value_8 == callVirtual<s32>(self->field_4.get(), 3) - 1) {
            self->field_10 = 0;
            return value_8 - 1;
        }
    }
    if (self->field_10 != 0) return value_8 + 1;
    value2 = value_8 - 1;
    return value2;
}

// 7AE930
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_7AE930(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    u32 &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84);
    u32 &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94);
    u32 &word98 = memory<u32>(entry - 0x98), &wordA8 = memory<u32>(entry - 0xA8);
    word88 = ebx;
    word8C = esi;
    word90 = edi;
    edi = arg2;
    esi = ecx;
    ecx = edi;
    enter(c, entry - 0x90, game::exe::fn::other::BSP_Vector3f_Length, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x19);  // Vector3f_Length
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word7C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7AE963;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word84, 0) = float(fpu.pop());
    goto at7AE96E;
at7AE963:
    x0 = {};
     fpu.drop();
    word84 = x0.u[0];
at7AE96E:
    fpu.push(memory<float>(edi));
    eax = memory<u32>(esi + 8);
    { const u32 result = u32(eax); zero = result == 0; }
    fpu.push(part<float>(word84, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word84, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 8));
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word80, 0));
    part<float>(word58, 0) = float(fpu.pop());
    if (zero) goto at7AE9B7;
    ecx = memory<u32>(esi + 0xC);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at7AE9BC;
at7AE9B7:
    enter(c, entry - 0x90, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x8C);  // LIBCRT_unmatched_00bf6713
at7AE9BC:
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(edx);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ebx = arg1;
    word78 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word74 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = entry - 0x60;
    word94 = eax;
    edx = ebx;
    ecx = entry - 0x78;
    word70 = x0.u[0];
    enter(c, entry - 0x94, game::exe::fn::other::BSP_Geometry_PointLineDistance, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0xC8);  // Geometry_PointLineDistance
    part<float>(word80, 0) = float(fpu.pop());
    ecx = esi;
    edi = 1;
    enter(c, entry - 0x90, game::exe::fn::script::pathPointCountCall, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0xD8);
    if (s32(eax) <= s32(edi)) goto at7AECFA;
at7AEA10:
    ecx = memory<u32>(esi + 8);
    if (ecx == 0) goto at7AEA23;
    eax = memory<u32>(esi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at7AEA28;
at7AEA23:
    enter(c, entry - 0x90, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0xF8);  // LIBCRT_unmatched_00bf6713
at7AEA28:
    ecx = memory<u32>(esi + 8);
    eax = memory<u32>(ecx + edi * 4);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word30 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x60;
    word2C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    word94 = edx;
    edx = ebx;
    ecx = entry - 0x30;
    word28 = x0.u[0];
    enter(c, entry - 0x94, game::exe::fn::other::BSP_Geometry_PointLineDistance, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x12E);  // Geometry_PointLineDistance
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu.push(part<float>(word80, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7AEA7C;
    { const u32 bits = word84; x0 = {}; x0.u[0] = bits; }
    word80 = x0.u[0];
at7AEA7C:
    { const u32 bits = word60; x0 = {}; x0.u[0] = bits; }
    word94 = 0;
    eax = entry - 0xC;
    word98 = eax;
    eax = (entry - 0xA4);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = word5C; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = word58; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 8) = x0.u[0];
    ecx = memory<u32>(esi + 8);
    if (ecx == 0) goto at7AEAC1;
    eax = memory<u32>(esi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    ecx = edi - 1;
    if (ecx < eax) goto at7AEAC6;
at7AEAC1:
    enter(c, entry - 0xA4, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x196);  // LIBCRT_unmatched_00bf6713
at7AEAC6:
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(edx + edi * 4 - 4);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word78 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = edx;
    { const u32 result = u32(ecx); zero = result == 0; }
    word74 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    word70 = x0.u[0];
    if (zero) goto at7AEAFF;
    eax = memory<u32>(esi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at7AEB04;
at7AEAFF:
    enter(c, entry - 0xA4, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x1D4);  // LIBCRT_unmatched_00bf6713
at7AEB04:
    eax = memory<u32>(esi + 8);
    eax = memory<u32>(eax + edi * 4);
    fpu.push(memory<float>(eax));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word78, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word74, 0));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word70, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(part<float>(word68, 0));
    fpu.push(part<float>(word6C, 0));
    fpu.push(part<float>(word64, 0));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word84, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word84, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word84, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word84, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word84, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7AEBA7;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word7C, 0) = float(fpu.pop());
    goto at7AEBB2;
at7AEBA7:
    x0 = {};
     fpu.drop();
    word7C = x0.u[0];
at7AEBB2:
    fpu.push(part<float>(word6C, 0));
    ecx = memory<u32>(esi + 8);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu.push(part<float>(word7C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word68, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word44, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word64, 0));
    part<float>(word40, 0) = float(fpu.pop());
    if (zero) goto at7AEBE9;
    eax = memory<u32>(esi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at7AEBEE;
at7AEBE9:
    enter(c, entry - 0xA4, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x2BE);  // LIBCRT_unmatched_00bf6713
at7AEBEE:
    ecx = memory<u32>(esi + 8);
    eax = memory<u32>(ecx + edi * 4);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    wordA8 = ebx;
    edx = entry - 0x48;
    ecx = entry - 0x18;
    word10 = x0.u[0];
    enter(c, entry - 0xA8, game::exe::fn::other::BSP_Geometry_ClosestPointsBetweenLines, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x2FE);  // Geometry_ClosestPointsBetweenLines
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu.push(part<float>(word80, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7AECE8;
    ecx = memory<u32>(esi + 8);
    if (ecx == 0) goto at7AEC57;
    eax = memory<u32>(esi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at7AEC5C;
at7AEC57:
    enter(c, entry - 0x90, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x32C);  // LIBCRT_unmatched_00bf6713
at7AEC5C:
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(edx + edi * 4);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word3C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = edx;
    { const u32 result = u32(ecx); zero = result == 0; }
    word38 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    word34 = x0.u[0];
    if (zero) goto at7AEC97;
    eax = memory<u32>(esi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    ecx = edi - 1;
    if (ecx < eax) goto at7AEC9C;
at7AEC97:
    enter(c, entry - 0x90, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x36C);  // LIBCRT_unmatched_00bf6713
at7AEC9C:
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(edx + edi * 4 - 4);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    word24 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word20 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = entry - 0x3C;
    word94 = eax;
    edx = entry - 0x24;
    ecx = entry - 0xC;
    word1C = x0.u[0];
    enter(c, entry - 0x94, game::exe::fn::other::BSP_Geometry_PointProjectsOntoSegment, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x3A8);  // Geometry_PointProjectsOntoSegment
    if (u8(eax) == 0) goto at7AECE8;
    { const u32 bits = word84; x0 = {}; x0.u[0] = bits; }
    word80 = x0.u[0];
at7AECE8:
    ecx = esi;
    edi += 1;
    enter(c, entry - 0x90, game::exe::fn::script::pathPointCountCall, game::exe::fn::scene::Point3PtrArray_DistanceToLine + 0x3C2);
    if (s32(edi) < s32(eax)) goto at7AEA10;
at7AECFA:
    fpu.push(part<float>(word80, 0));
    edi = word90;
    esi = word8C;
    ebx = word88;
    c.esp = entry + 0xC; return;
}


// 7AED10
s32 Point3PtrArray_NearestPointIndex(Point3PtrArray* self, Vector4f* vector4f, float* to) {
    ::game::checked::checkIndex<4>(advance(self, 4), 0);
    auto* child_0 = self->field_8->items_0[0].get();
    const float x = vector4f->field_0 - child_0->x;
    const float x2 = vector4f->field_4 - child_0->y;
    const float x3 = vector4f->field_8 - child_0->z;
    const float x4 = x * x + x2 * x2 + x3 * x3;
    float x5 = !(x4 > 1e-10) ? 0.0f : std::sqrt(x4);
    s32 value{};
    if (exe::function_415870(self) <= 1) {
        value = 0;
    }
    else {
        s32 value2 = 1;
        value = 0;
        do {
            ::game::checked::checkIndex<4>(advance(self, 4), value2);
            auto* child_02 = advance(&self->field_8->items_0[0], s32(u32(value2) * 4))->get();
            const float x6 = vector4f->field_4 - child_02->y;
            const float x7 = vector4f->field_0 - child_02->x;
            const float x8 = vector4f->field_8 - child_02->z;
            const float x9 = x6 * x6 + x7 * x7 + x8 * x8;
            const float x10 = !(x9 > 1e-10) ? 0.0f : std::sqrt(x9);
            if (x5 > x10) {
                x5 = x10;
                value = value2;
            }
            ++value2;
        } while (value2 < exe::function_415870(self));
    }
    if (to) *to = x5;
    return value;
}

// 7AF110
s32 PathComponent_SavePoints(Path* self, Object_14* archive) {
    callVirtual(archive, 1, {0, kText_pathBaseEntity});
    exe::Point3PtrArray_SaveToArchive(self, archive);
    return callVirtual<s32>(archive, 2);
}

// 7AF740
Vec3* ScenePath_PointToWorldCached(ScenePath* self, Vec3* to, s32 arg2) {
    auto* matrix = as<Matrix>(advance(self->entityPose_14.get(), 116));
    ::game::checked::checkIndex<4>(advance(self, 4), arg2);
    auto* p = advance(self->slots.get(), s32(u32(arg2) * 4))->get();
    const float y = p->y;
    const float z = p->z;
    Vector4f vector4f{};
    vector4f.field_0 = p->x;
    vector4f.field_4 = y;
    vector4f.field_8 = z;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, matrix);
    const float x_4 = transform->field_4;
    const float x_8 = transform->field_8;
    const float x = 1.0f / transform->field_C;
    to->x = transform->field_0 * x;
    to->y = x_4 * x;
    to->z = x * x_8;
    return to;
}

// 7AF800
Vec3* ScenePath_TransformPointToWorld(ScenePath* self, s32 extra, Vec3* to, s32 arg2) {
    auto* entityPose_14 = self->entityPose_14.get();
    if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, extra);
    auto* matrix = &entityPose_14->world;
    ::game::checked::checkIndex<4>(advance(self, 4), arg2);
    auto* p = advance(self->slots.get(), s32(u32(arg2) * 4))->get();
    const float y = p->y;
    const float z = p->z;
    Vector4f vector4f{};
    vector4f.field_0 = p->x;
    vector4f.field_4 = y;
    vector4f.field_8 = z;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, matrix);
    const float x_4 = transform->field_4;
    const float x_8 = transform->field_8;
    const float x = 1.0f / transform->field_C;
    to->x = transform->field_0 * x;
    to->y = x_4 * x;
    to->z = x * x_8;
    return to;
}

// 7B0900
void ScenePath_NearestPointIndexWorld(ScenePath* self, s32 extra, Vec3* to, float* to2) {
    auto* entityPose_14 = self->entityPose_14.get();
    if (entityPose_14->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(entityPose_14, extra);
        entityPose_14->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_14->field_110, &entityPose_14->world);
    }
    Vector4f vector4f{};
    vector4f.field_0 = to->x;
    vector4f.field_4 = to->y;
    vector4f.field_8 = to->z;
    vector4f.field_C = 1.0f;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, &entityPose_14->field_110);
    vector4f.field_10 = transform->field_0;
    vector4f.field_14 = transform->field_4;
    vector4f.field_18 = transform->field_8;
    vector4f.field_1C = transform->field_C;
    const float x = 1.0f / vector4f.field_1C;
    vector4f.field_0 = vector4f.field_10 * x;
    vector4f.field_4 = vector4f.field_14 * x;
    vector4f.field_8 = x * vector4f.field_18;
    exe::Point3PtrArray_NearestPointIndex(self, &vector4f, to2);
}

// 7B0B40
s32 Path_SaveEntityAndPoints(Path* self, Object_14* archive) {
    exe::GameEntity_SaveThinkTimingRoles(self, archive);
    callVirtual(archive, 1, {0, kText_pathBaseEntity});
    exe::Point3PtrArray_SaveToArchive(&self->field_1E4, archive);
    return callVirtual<s32>(archive, 2);
}

// ---- functions whose arguments come in registers
void enter_7AF800(Cpu& c) { enterPrivate(c, 2, [&] { return ScenePath_TransformPointToWorld(incoming<ScenePath*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Vec3*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_7B0900(Cpu& c) { enterPrivate(c, 2, [&] { return ScenePath_NearestPointIndexWorld(incoming<ScenePath*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Vec3*>(c, 0), incomingArgument<float*>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::PathSource_NearestIndex), "auto_scene", "PathSource_NearestIndex", GAME_MEMBER(PathSource_NearestIndex)},
    {EXE_ROW(fn::other::BSP_PathCursor_PointAtIndex), "auto_scene", "PathCursor_PointAtIndex", GAME_MEMBER(PathCursor_PointAtIndex)},
    {EXE_ROW(fn::entityCommand::slotHasNoLegs), "auto_scene", "EntityCommand_SlotHasNoLegs", GAME_MEMBER(EntityCommand_SlotHasNoLegs)},
    {EXE_ROW(fn::entityCommand::isOnFinalLeg), "auto_scene", "EntityCommand_IsOnFinalLeg", GAME_MEMBER(EntityCommand_IsOnFinalLeg)},
    {EXE_ROW(fn::scene::EntityCommand_PathCursorNextIndex), "auto_scene", "EntityCommand_PathCursorNextIndex", GAME_MEMBER(EntityCommand_PathCursorNextIndex)},
    {EXE_ROW(fn::scene::Point3PtrArray_DistanceToLine), "auto_scene", "Point3PtrArray_DistanceToLine", enter_7AE930},
    {EXE_ROW(fn::other::BSP_Point3PtrArray_NearestPointIndex), "auto_scene", "Point3PtrArray_NearestPointIndex", GAME_MEMBER(Point3PtrArray_NearestPointIndex)},
    {EXE_ROW(fn::scene::PathComponent_SavePoints), "auto_scene", "PathComponent_SavePoints", GAME_MEMBER(PathComponent_SavePoints)},
    {EXE_ROW(fn::other::BSP_ScenePath_PointToWorldCached), "auto_scene", "ScenePath_PointToWorldCached", GAME_MEMBER(ScenePath_PointToWorldCached)},
    {s32(game::exe::fn::planes::pointOfPath), "auto_scene", "ScenePath_TransformPointToWorld", enter_7AF800},
    {s32(game::exe::fn::other::BSP_ScenePath_NearestPointIndexWorld), "auto_scene", "ScenePath_NearestPointIndexWorld", enter_7B0900},
    {EXE_ROW(fn::path::saveEntityAndPoints), "auto_scene", "Path_SaveEntityAndPoints", GAME_MEMBER(Path_SaveEntityAndPoints)},
};
extern "C" const x32::Fn k3a_007ADB90 = GAME_MEMBER(PathCursor_PointAtIndex); extern "C" void k3_007ADB90(x32::Cpu& c) { k3a_007ADB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ADC30 = GAME_MEMBER(EntityCommand_SlotHasNoLegs); extern "C" void k3_007ADC30(x32::Cpu& c) { k3a_007ADC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ADC60 = GAME_MEMBER(EntityCommand_IsOnFinalLeg); extern "C" void k3_007ADC60(x32::Cpu& c) { k3a_007ADC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007AED10 = GAME_MEMBER(Point3PtrArray_NearestPointIndex); extern "C" void k3_007AED10(x32::Cpu& c) { k3a_007AED10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007AF740 = GAME_MEMBER(ScenePath_PointToWorldCached); extern "C" void k3_007AF740(x32::Cpu& c) { k3a_007AF740(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007AF800 = &::game::xscene7ada60e::enter_7AF800; extern "C" void k3_007AF800(x32::Cpu& c) { k3a_007AF800(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007B0900 = &::game::xscene7ada60e::enter_7B0900; extern "C" void k3_007B0900(x32::Cpu& c) { k3a_007B0900(c); }   // K3 direct target (batch 6: adapter of this module)
