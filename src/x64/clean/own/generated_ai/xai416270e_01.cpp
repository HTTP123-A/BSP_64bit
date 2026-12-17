// xai416270e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai416270e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai416270e {
namespace {
// 416270
// to polish: block left with break, long
u8 AvoidZoneOutline_WalkToCircle(Object_1* child_142, Geometry* geometry, float x3, s32 arg4, s32 arg5, Object_3* object) {
    Object_4 local{};
    Object_5 local2{};
    Object_6 local3{};
    s32 value{};
    float x_8{};
    float x_C{};
    do {
        const float x = x3 * x3;
        float x2{};
        float x4{};
        if (u8(arg4) == 0) {
            if (!child_142) {
                value = 0;
                return u8(value);
            }
            const s32 value2 = u8(arg5);
            const float x_0 = geometry->field_0;
            const float x_4 = geometry->field_4;
            float x5 = 0.0f;
            bool leave = false;
            for (;;) {
                x_8 = child_142->field_8;
                local2.field_0 = x_8;
                x_C = child_142->field_C;
                local2.field_4 = x_C;
                local.field_0 = child_142->field_0;
                local.field_4 = child_142->field_4;
                const float x_02 = local.field_0;
                local2.field_18 = x_02 - x_0;
                const float x_42 = local.field_4;
                local2.field_1C = x_42 - x_4;
                const float x_1C = local2.field_1C;
                const float x_18 = local2.field_18;
                const float x6 = x_1C * x_1C + x_18 * x_18;
                const float x_03 = local2.field_0;
                local2.field_10 = x_02 - x_03;
                const float x_43 = local2.field_4;
                local2.field_14 = x_42 - x_43;
                local3.field_0 = -local2.field_14;
                local2.field_8 = x_0 - x_03;
                local2.field_C = x_4 - x_43;
                if (0.0f > local2.field_C * local2.field_10 + local2.field_8 * local3.field_0) {
                    leave = true;
                    break;
                }
                if (x6 > x) break;
                child_142 = child_142->field_14.get();
                if (!child_142) {
                    object->field_0 = local.field_0;
                    object->field_4 = local.field_4;
                    return 1;
                }
                if (u8(value2) == 0 && x5 > x6) {
                    leave = true;
                    break;
                }
                x5 = x6;
            }
            if (leave) break;
            const s32 result = exe::Geometry_CircleSegmentIntersections(geometry, &local2, x3, &local, &local3);
            if (result < 2) {
                if (result != 1) {
                    object->field_0 = local.field_0;
                    object->field_4 = local.field_4;
                    return 1;
                }
                object->field_0 = local3.field_0;
                object->field_4 = local3.field_4;
                return 1;
            }
            const float x_04 = local.field_0;
            local2.field_18 = local3.field_0 - x_04;
            const float x_44 = local.field_4;
            local2.field_1C = local3.field_4 - x_44;
            local2.field_10 = local3.field_8 - x_04;
            local2.field_14 = local3.field_C - x_44;
            const float x_1C2 = local2.field_1C;
            const float x_182 = local2.field_18;
            const float x_14 = local2.field_14;
            const float x_10 = local2.field_10;
            x4 = x_1C2 * x_1C2 + x_182 * x_182;
            x2 = x_14 * x_14 + x_10 * x_10;
        }
        else {
            if (!child_142) {
                value = 0;
                return u8(value);
            }
            const s32 value3 = u8(arg5);
            const float x_05 = geometry->field_0;
            const float x_45 = geometry->field_4;
            float x7 = 0.0f;
            bool leave2 = false;
            for (;;) {
                x_8 = child_142->field_0;
                local2.field_0 = x_8;
                x_C = child_142->field_4;
                local2.field_4 = x_C;
                local.field_0 = child_142->field_8;
                local.field_4 = child_142->field_C;
                const float x_06 = local.field_0;
                local2.field_8 = x_06 - x_05;
                const float x_46 = local.field_4;
                local2.field_C = x_46 - x_45;
                const float x_C2 = local2.field_C;
                const float x_82 = local2.field_8;
                const float x8 = x_C2 * x_C2 + x_82 * x_82;
                const float x_47 = local2.field_4;
                local2.field_18 = x_46 - x_47;
                const float x_07 = local2.field_0;
                local2.field_1C = -(x_06 - x_07);
                local2.field_10 = x_05 - x_07;
                local2.field_14 = x_45 - x_47;
                if (0.0f > local2.field_14 * local2.field_1C + local2.field_10 * local2.field_18) {
                    leave2 = true;
                    break;
                }
                if (x8 > x) break;
                child_142 = child_142->field_10.get();
                if (!child_142) {
                    object->field_0 = local.field_0;
                    object->field_4 = local.field_4;
                    return 1;
                }
                if (u8(value3) == 0 && x7 > x8) {
                    leave2 = true;
                    break;
                }
                x7 = x8;
            }
            if (leave2) break;
            const s32 result2 = exe::Geometry_CircleSegmentIntersections(geometry, &local2, x3, &local, &local3);
            if (result2 < 2) {
                if (result2 == 1) {
                    object->field_0 = local3.field_0;
                    object->field_4 = local3.field_4;
                    return 1;
                }
                object->field_0 = local.field_0;
                object->field_4 = local.field_4;
                return 1;
            }
            const float x_08 = local.field_0;
            local2.field_18 = local3.field_0 - x_08;
            const float x_48 = local.field_4;
            local2.field_1C = local3.field_4 - x_48;
            local2.field_10 = local3.field_8 - x_08;
            local2.field_14 = local3.field_C - x_48;
            const float x_1C3 = local2.field_1C;
            const float x_183 = local2.field_18;
            const float x_142 = local2.field_14;
            const float x_102 = local2.field_10;
            x4 = x_1C3 * x_1C3 + x_183 * x_183;
            x2 = x_142 * x_142 + x_102 * x_102;
        }
        if (!(x2 > x4)) {
            object->field_0 = local3.field_8;
            object->field_4 = local3.field_C;
            return 1;
        }
        object->field_0 = local3.field_0;
        object->field_4 = local3.field_4;
        return 1;
    } while (false);
    object->field_0 = x_8;
    object->field_4 = x_C;
    value = 1;
    return u8(value);
}

// 4167C0
void AvoidZone_ClearOwnedCornerRecords(AvoidZone* self) {
    for (u32 i = 0u; i < u32(self->count); ++i) exe::free(at<s32>(self->corners, s32(i) * 4));
    self->count = 0;
}

// 416CD0
// to polish: 4 places without a name
bool AvoidZone_SegmentKeepsOut(AvoidZone* self, Math* p0, Math* p1) {
    if (exe::function_4F2B00(&self->low, p0, p1) == 0) return true;
    if (!exe::AvoidZone_ContainsPoint(self, p0) && !exe::AvoidZone_ContainsPoint(self, p1)) {
        auto* corners = self->corners.get();
        Object_10* object = pointer<Object_10>(at<s32>(corners, self->count * 4 + -4));
        const s32 count = self->count;
        auto* corners2 = self->corners.get();
        Math math2{};
        math2.field_0 = object->field_0;
        math2.field_4 = object->field_4;
        if (corners == advance(corners2, count * 4)) return true;
        Math math{};
        float local[2]{};
        for (;;) {
            Object_11* child_0 = pointer<Object_11>(corners->items_0[0]);
            math.field_0 = child_0->field_0;
            math.field_4 = child_0->field_4;
            if (exe::Math_SegmentCrossing2D(&math2, &math, p0, p1, local)) break;
            corners = advance(corners, 4);
            auto* object2 = advance(self->corners.get(), self->count * 4);
            math2.field_0 = math.field_0;
            math2.field_4 = math.field_4;
            if (corners == object2) return true;
        }
    }
    return false;
}

// 416DD0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_416DD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    const u32 aligned = (entry - 4) & 0xFFFFFFF8u;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &low4 = memory<u32>(aligned - 4), &low8 = memory<u32>(aligned - 8), &lowC = memory<u32>(aligned - 0xC);
    u32 &low10 = memory<u32>(aligned - 0x10), &low14 = memory<u32>(aligned - 0x14), &low18 = memory<u32>(aligned - 0x18), &low1C = memory<u32>(aligned - 0x1C);
    u32 &low20 = memory<u32>(aligned - 0x20), &low24 = memory<u32>(aligned - 0x24), &low28 = memory<u32>(aligned - 0x28), &low2C = memory<u32>(aligned - 0x2C);
    u32 &low30 = memory<u32>(aligned - 0x30), &low34 = memory<u32>(aligned - 0x34), &low38 = memory<u32>(aligned - 0x38), &low3C = memory<u32>(aligned - 0x3C);
    u32 &low40 = memory<u32>(aligned - 0x40), &low44 = memory<u32>(aligned - 0x44);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    low30 = ebx;
    ebx = arg2;
    low34 = esi;
    low38 = edi;
    edi = ecx;
    low3C = ebx;
    low40 = eax;
    ecx = edi + 0x14;
    enter(c, aligned - 0x40, game::exe::fn::AI::fn_4F2B00, game::exe::fn::ai::BSP_AvoidZone_SegmentHit + 0x1E);
    if (u8(eax) != 0) goto at416DFB;
    edi = low38;
    esi = low34;
    ebx = low30;
    ebp = word4;
    c.esp = entry + 0x14; return;
at416DFB:
    fpu.push(memory<float>(ebx));
    esi = arg3;
    memory<float>(esi) = float(fpu.pop());
    setLow(ecx, 0);
    fpu.push(memory<float>(ebx + 4));
    part<u8>(low2C, 3) = u8(u8(ecx));
    memory<float>(esi + 4) = float(fpu.pop());
    edx = memory<u32>(edi + 4);
    ebx = memory<u32>(edi);
    eax = memory<u32>(ebx + edx * 4 - 4);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    low18 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(edi + 4);
    edx = memory<u32>(edi);
    eax = edx + eax * 4;
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    low28 = 0xFFFFFFFFu;
    low14 = x0.u[0];
    if (zero) goto at416F16;
at416E44:
    ecx = arg1;
    fpu.push(memory<float>(ecx));
    eax = memory<u32>(ebx);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    low20 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    part<float>(low10, 0) = float(fpu.pop());
    low1C = x0.u[0];
    fpu.push(memory<float>(ecx + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 4));
    part<float>(lowC, 0) = float(fpu.pop());
    fpu.push(part<float>(low10, 0));
    fpu.push(part<float>(lowC, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(low24, 0) = float(fpu.pop());
    fpu.push(part<float>(low24, 0));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at416F01;
    edx = aligned - 8;
    low3C = edx;
    eax = aligned - 0x20;
    low40 = eax;
    edx = aligned - 0x18;
    low44 = edx;
    edx = esi;
    enter(c, aligned - 0x44, game::exe::fn::other::BSP_Math_SegmentCrossing2D, game::exe::fn::ai::BSP_AvoidZone_SegmentHit + 0xDA);  // Math_SegmentCrossing2D
    if (u8(eax) == 0) goto at416ED1;
    eax = arg4;
    ecx = low28;
    { const u32 bits = low8; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax) = ecx;
    memory<u32>(esi) = x0.u[0];
    { const u32 bits = low4; x0 = {}; x0.u[0] = bits; }
    part<u8>(low2C, 3) = u8(1);
    memory<u32>(esi + 4) = x0.u[0];
at416ED1:
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(edi);
    { const u32 bits = low20; x0 = {}; x0.u[0] = bits; }
    low28 += 1;
    ebx += 4;
    ecx = eax + edx * 4;
    { const u32 left = ebx, right = ecx, result = u32(left - right); zero = result == 0; }
    low18 = x0.u[0];
    { const u32 bits = low1C; x0 = {}; x0.u[0] = bits; }
    low14 = x0.u[0];
    if (!zero) goto at416E44;
at416F01:
    setLow(ecx, part<u8>(low2C, 3));
    if (u8(ecx) == 0) goto at416F16;
    eax = arg4;
    if (s32(memory<u32>(eax)) >= 0) goto at416F16;
    edx = memory<u32>(edi + 4);
    memory<u32>(eax) += edx;
at416F16:
    edi = low38;
    esi = low34;
    setLow(eax, u8(ecx));
    ebx = low30;
    ebp = word4;
    c.esp = entry + 0x14; return;
}


// 417580
Object_12* AvoidZone_PushPointOutside(AvoidZone* self, Object_12* polygon, Math* point, float margin, s32 testContainment) {
    u8 local3[4]{};
    at<s32>(&local3[0], 0) = testContainment;
    if (*local3 != 0 && (!exe::Geometry_ContainsPoint(&self->low, point) || !exe::AvoidZone_ContainsPoint(self, point))) {
        polygon->field_0 = point->field_0;
        polygon->field_4 = point->field_4;
        return polygon;
    }
    Object_13 local{};
    u32 local2[4]{};
    exe::AvoidZone_ClosestOffsetBoundaryPoint(self, point, &local, local2, local3, margin);
    polygon->field_0 = local.field_0;
    polygon->field_4 = local.field_4;
    return polygon;
}

// 417610
s32 AvoidZone_CornerRecordAtSignedIndex(AvoidZone* self, s32 index) {
    return at<s32>(self->corners, index % self->count * 4);
}

// 417630
Object_14* AvoidZone_SelectSegmentRunsInBox(AvoidZone* self, Geometry* geometry) {
    if (!(self->low.field_0 > geometry->field_8) && !(geometry->field_0 > self->low.field_8) && !(self->low.field_4 > geometry->field_C) && !(geometry->field_4 > self->low.field_C)) {
        auto* corners = self->corners.get();
        Object_10* object = pointer<Object_10>(at<s32>(corners, self->count * 4 + -4));
        const s32 count = self->count;
        Math math{};
        math.field_0 = object->field_0;
        auto* object2 = advance(self->corners.get(), count * 4);
        math.field_4 = object->field_4;
        Math math2{};
        if (corners != object2) {
            Object_14* child_10 = nullptr;
            Object_14* object3 = nullptr;
            Object_14* object4 = nullptr;
            Object_14* child_18 = nullptr;
            Object_8* object5{};
            u32 value{};
            do {
                Object_11* child_0 = pointer<Object_11>(corners->items_0[0]);
                const float x_0 = math.field_0;
                math2.field_0 = child_0->field_0;
                const float x_4 = child_0->field_4;
                value &= 0xFFFFFFu;
                math2.field_4 = x_4;
                if (math2.field_0 >= math.field_0) {
                    math2.field_10 = x_0;
                    math2.field_8 = math2.field_0;
                }
                else {
                    math2.field_8 = x_0;
                    math2.field_10 = math2.field_0;
                }
                const float x_42 = math.field_4;
                if (math2.field_4 >= math.field_4) {
                    math2.field_14 = x_42;
                    math2.field_C = x_4;
                }
                else {
                    math2.field_C = x_42;
                    math2.field_14 = x_4;
                }
                if (math2.field_8 > geometry->field_0 && geometry->field_8 > math2.field_10 && math2.field_C > geometry->field_4 && geometry->field_C > math2.field_14 && exe::function_4F2B00(geometry, &math, &math2) != 0) {
                    value = (value & 0xFFFFFFu) | 0x1000000u;
                    auto* allocate2 = as<AvoidZoneSegment>(allocate(32u));
                    Object_14* initialize{};
                    if (!allocate2) {
                        initialize = nullptr;
                    }
                    else {
                        initialize = exe::AvoidZoneSegment_Initialize(allocate2, &math, &math2);
                    }
                    if (!child_10) {
                        auto* child_102 = object4;
                        while (child_102) {
                            child_102->field_18.address = addressOf(initialize);
                            child_102 = child_102->field_10.get();
                        }
                        child_10 = initialize;
                    }
                    else {
                        object3->field_10.address = addressOf(initialize);
                        initialize->field_14.address = addressOf(object3);
                    }
                    if (!child_18) {
                        child_18 = initialize;
                        object3 = initialize;
                    }
                    else {
                        object3 = initialize;
                    }
                }
                else if (child_10) {
                    object3 = nullptr;
                    object4 = child_10;
                    child_10 = nullptr;
                }
                corners = advance(corners, 4);
                object5 = advance(self->corners.get(), self->count * 4);
                math.field_0 = math2.field_0;
                math.field_4 = math2.field_4;
            } while (corners != object5);
            if (value >> 24 != 0u && child_18) {
                child_18->field_14.address = addressOf(object3);
                object3->field_10.address = addressOf(child_18);
                if (child_18 == child_10) {
                    object3->field_1C = 1;
                }
                else {
                    child_18 = child_18->field_18.get();
                }
                while (child_10) {
                    child_10->field_18.address = 0;
                    if (child_10->field_1C != 0) break;
                    child_10 = child_10->field_10.get();
                }
            }
            return child_18;
        }
    }
    return nullptr;
}

// 4178F0
AvoidZone* AvoidZoneGroup_ZoneContainingPoint(AvoidZoneGroup* self, Math* point) {
    for (auto* colour = self->colour.get(); colour != advance(self->colour.get(), self->names * 4); colour = advance(colour, 4)) {
        if (exe::AvoidZone_ContainsPoint(colour->avoidZone_0, point)) return colour->avoidZone_0.get();
    }
    return nullptr;
}

// 417940
bool AvoidZoneGroup_SegmentKeepsOut(AvoidZoneGroup* self, Math* p0, Math* p1) {
    for (auto* colour = self->colour.get(); colour != advance(self->colour.get(), self->names * 4); colour = advance(colour, 4)) {
        if (!exe::AvoidZone_SegmentKeepsOut(colour->avoidZone_0, p0, p1)) return false;
    }
    return true;
}

// 4179D0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_4179D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20);
    eax = arg2;
    fpu.push(memory<float>(eax));
    word4 = ebx;
    word8 = ebp;
    ebp = arg3;
    memory<float>(ebp) = float(fpu.pop());
    wordC = esi;
    fpu.push(memory<float>(eax + 4));
    word10 = edi;
    edi = ecx;
    memory<float>(ebp + 4) = float(fpu.pop());
    eax = memory<u32>(edi + 8);
    ecx = memory<u32>(edi + 4);
    esi = memory<u32>(edi + 4);
    edx = ecx + eax * 4;
    setLow(ebx, 0);
    if (esi == edx) goto at417A31;
    goto at417A00;
at417A00:
    eax = arg5;
    ecx = arg1;
    word14 = eax;
    word18 = ebp;
    word1C = ebp;
    word20 = ecx;
    ecx = memory<u32>(esi);
    enter(c, entry - 0x20, game::exe::fn::ai::BSP_AvoidZone_SegmentHit, game::exe::fn::ai::BSP_AvoidZoneGroup_SegmentHit + 0x43);  // AvoidZone_SegmentHit
    if (u8(eax) == 0) goto at417A21;
    edx = memory<u32>(esi);
    eax = arg4;
    setLow(ebx, 1);
    memory<u32>(eax) = edx;
at417A21:
    ecx = memory<u32>(edi + 8);
    edx = memory<u32>(edi + 4);
    esi += 4;
    eax = edx + ecx * 4;
    if (esi != eax) goto at417A00;
at417A31:
    edi = word10;
    esi = wordC;
    ebp = word8;
    setLow(eax, u8(ebx));
    ebx = word4;
    c.esp = entry + 0x18; return;
}

// 417A40
// to polish: 2 places without a name
Object_14* AvoidZoneGroup_SelectSegmentRunsInBox(AvoidZoneGroup* self, Geometry* geometry) {
    auto* colour = self->colour.get();
    if (colour == advance(self->colour.get(), self->names * 4)) return nullptr;
    Object_14* child_10 = nullptr;
    Object_14* object = nullptr;
    Object_14* child_18{};
    for (;;) {
        auto* selectSegmentRunsInBox = exe::AvoidZone_SelectSegmentRunsInBox(colour->avoidZone_0, geometry);
        if (selectSegmentRunsInBox) {
            if (!child_10) {
                object = selectSegmentRunsInBox;
            }
            else {
                child_10->field_18.address = addressOf(selectSegmentRunsInBox);
                if (child_10->field_10) {
                    while (child_10->field_1C == 0) {
                        child_10 = child_10->field_10.get();
                        child_10->field_18.address = addressOf(selectSegmentRunsInBox);
                        if (!child_10->field_10) break;
                    }
                }
                selectSegmentRunsInBox = child_10;
            }
            child_10 = selectSegmentRunsInBox->field_18.get();
            if (!child_10) {
                child_10 = selectSegmentRunsInBox;
            }
            else {
                for (;;) {
                    child_18 = child_10->field_18.get();
                    if (!child_18) break;
                    child_10 = child_18;
                }
            }
        }
        colour = advance(colour, 4);
        if (colour == advance(self->colour.get(), self->names * 4)) return object;
    }
}

// 417B10
// to polish: block left with break
Math* AvoidZoneGroup_OffsetPointSequential(AvoidZoneGroup* self, Math* math, Object_19* object, float x3, s32 arg4) {
    auto* colour = self->colour.get();
    math->field_0 = object->field_0;
    const float x_4 = object->field_4;
    Object_20 local{};
    local.avoidZoneGroup_4.address = addressOf(self);
    math->field_4 = x_4;
    Object_13 local2{};
    u32 local3[4]{};
    bool leave{};
    float x_0{};
    float x_8{};
    float x_82{};
    AvoidZone* avoidZone_0{};
    float x_42{};
    for (; colour != advance(self->colour.get(), self->names * 4); colour = advance(colour, 4)) {
        do {
            avoidZone_0 = colour->avoidZone_0.get();
            leave = false;
            if (u8(arg4) != 0) {
                local.field_8 = math->field_0;
                x_82 = local.field_8;
                if (x_82 >= avoidZone_0->low.field_0 && avoidZone_0->low.field_8 > x_82) {
                    local.field_8 = math->field_4;
                    x_8 = local.field_8;
                    if (x_8 >= avoidZone_0->low.field_4 && avoidZone_0->low.field_C > x_8) {
                        if (exe::AvoidZone_ContainsPoint(avoidZone_0, math)) break;
                        self = local.avoidZoneGroup_4.get();
                    }
                }
                x_0 = math->field_0;
                x_42 = math->field_4;
                leave = true;
            }
        } while (false);
        if (!leave) {
            exe::AvoidZone_ClosestOffsetBoundaryPoint(avoidZone_0, math, &local2, local3, &local.field_3, x3);
            x_0 = local2.field_0;
            x_42 = local2.field_4;
            self = local.avoidZoneGroup_4.get();
        }
        math->field_0 = x_0;
        math->field_4 = x_42;
    }
    return math;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_AvoidZoneOutline_WalkToCircle), "auto_ai", "AvoidZoneOutline_WalkToCircle", GAME_STDCALL(AvoidZoneOutline_WalkToCircle)},
    {EXE_ROW(fn::ai::BSP_AvoidZone_ClearOwnedCornerRecords), "auto_ai", "AvoidZone_ClearOwnedCornerRecords", GAME_MEMBER(AvoidZone_ClearOwnedCornerRecords)},
    {EXE_ROW(fn::ai::BSP_AvoidZone_SegmentKeepsOut), "auto_ai", "AvoidZone_SegmentKeepsOut", GAME_MEMBER(AvoidZone_SegmentKeepsOut)},
    {EXE_ROW(fn::ai::BSP_AvoidZone_SegmentHit), "auto_ai", "AvoidZone_SegmentHit", enter_416DD0},
    {EXE_ROW(fn::ai::BSP_AvoidZone_PushPointOutside), "auto_ai", "AvoidZone_PushPointOutside", GAME_MEMBER(AvoidZone_PushPointOutside)},
    {EXE_ROW(fn::avoidZone::cornerRecordAtSignedIndex), "auto_ai", "AvoidZone_CornerRecordAtSignedIndex", GAME_MEMBER(AvoidZone_CornerRecordAtSignedIndex)},
    {EXE_ROW(fn::ai::BSP_AvoidZone_SelectSegmentRunsInBox), "auto_ai", "AvoidZone_SelectSegmentRunsInBox", GAME_MEMBER(AvoidZone_SelectSegmentRunsInBox)},
    {EXE_ROW(fn::avoidZoneGroup::zoneContainingPoint), "auto_ai", "AvoidZoneGroup_ZoneContainingPoint", GAME_MEMBER(AvoidZoneGroup_ZoneContainingPoint)},
    {EXE_ROW(fn::zones::lineIsFree), "auto_ai", "AvoidZoneGroup_SegmentKeepsOut", GAME_MEMBER(AvoidZoneGroup_SegmentKeepsOut)},
    {EXE_ROW(fn::ai::BSP_AvoidZoneGroup_SegmentHit), "auto_ai", "AvoidZoneGroup_SegmentHit", enter_4179D0},
    {EXE_ROW(fn::ai::BSP_AvoidZoneGroup_SelectSegmentRunsInBox), "auto_ai", "AvoidZoneGroup_SelectSegmentRunsInBox", GAME_MEMBER(AvoidZoneGroup_SelectSegmentRunsInBox)},
    {EXE_ROW(fn::avoidZoneGroup::offsetPointSequential), "auto_ai", "AvoidZoneGroup_OffsetPointSequential", GAME_MEMBER(AvoidZoneGroup_OffsetPointSequential)},
};
extern "C" const x32::Fn k3a_00416270 = GAME_STDCALL(AvoidZoneOutline_WalkToCircle); extern "C" void k3_00416270(x32::Cpu& c) { k3a_00416270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004167C0 = GAME_MEMBER(AvoidZone_ClearOwnedCornerRecords); extern "C" void k3_004167C0(x32::Cpu& c) { k3a_004167C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00416CD0 = GAME_MEMBER(AvoidZone_SegmentKeepsOut); extern "C" void k3_00416CD0(x32::Cpu& c) { k3a_00416CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00417580 = GAME_MEMBER(AvoidZone_PushPointOutside); extern "C" void k3_00417580(x32::Cpu& c) { k3a_00417580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00417630 = GAME_MEMBER(AvoidZone_SelectSegmentRunsInBox); extern "C" void k3_00417630(x32::Cpu& c) { k3a_00417630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004178F0 = GAME_MEMBER(AvoidZoneGroup_ZoneContainingPoint); extern "C" void k3_004178F0(x32::Cpu& c) { k3a_004178F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004179D0 = enter_4179D0; extern "C" void k3_004179D0(x32::Cpu& c) { k3a_004179D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00417A40 = GAME_MEMBER(AvoidZoneGroup_SelectSegmentRunsInBox); extern "C" void k3_00417A40(x32::Cpu& c) { k3a_00417A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00417B10 = GAME_MEMBER(AvoidZoneGroup_OffsetPointSequential); extern "C" void k3_00417B10(x32::Cpu& c) { k3a_00417B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00417610 = GAME_MEMBER(AvoidZone_CornerRecordAtSignedIndex); extern "C" void k3_00417610(x32::Cpu& c) { k3a_00417610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
