// xweapons4121a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xweapons4121a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons4121a0 {
namespace {
// 4121A0
void TRIV_body(u32) {

}

// 48F2E0
Object_9* STL_CheckedBitIterator_CopyAdvance(Object_8* self, Object_9* object, s32 arg2) {
    const s32 value_8 = self->field_8;
    Object_10 local{};
    local.field_4 = self->field_4;
    local.field_8 = value_8;
    checked::checkIterator(self->field_0 != 0);
    local.field_0 = self->field_0;
    exe::STL_BitIterator_Advance(&local, arg2);
    const s32 value_0 = local.field_0;
    const s32 value_4 = local.field_4;
    const s32 value_82 = local.field_8;
    object->field_0 = 0;
    object->field_4 = value_4;
    object->field_8 = value_82;
    checked::checkIterator(value_0 != 0);
    object->field_0 = value_0;
    return object;
}

// 5A16F0
Object_65* function_5A16F0(Object_64* self, Object_65* outIterator, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_66 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_66 local2{};
    Object_66* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    outIterator->field_0.address = object->field_0.address;
    outIterator->field_4.address = addressOf(child_44);
    return outIterator;
}

// 71BFF0
s32 WeaponDirector_CommandPathCursor(WeaponDirector* self, u32 arg) {
    s32 value_1A4{};
    if (arg <= 9u) {
        value_1A4 = self->items_1A4[s32(arg)];
        if (value_1A4 != 0) return value_1A4 + 16;
    }
    value_1A4 = self->items_1A4[0];
    return value_1A4 + 16;
}

// 810E90
// to polish: 2 places without a name
s32 Ship_CountLoadedTorpedoTubes(Ship* self) {
    auto* child_3EC = self->field_3EC.get();
    if (!child_3EC) return 0;
    s32 value = 0;
    s32 value2{};
    s32 value3{};
    for (;;) {
        auto* child_8 = child_3EC->field_8.get();
        const s32 value_448 = child_8->field_448;
        s32 value4{};
        if (value_448 < 4) {
            value4 = 0;
        }
        else {
            Object_14* object = pointer<Object_14>(child_8->field_414 + 8);
            s32 value5 = (u32(value_448 - 4) >> 2) + 1;
            value4 = value5 * 4;
            for (;;) {
                if (3.4028235e+38f > at<float>(object, -8)) ++value;
                if (3.4028235e+38f > at<float>(object, -4)) ++value;
                if (3.4028235e+38f > object->field_0) ++value;
                if (3.4028235e+38f > object->field_4) ++value;
                object = advance(object, 16);
                value2 = value5 - 1;
                if (value5 == 1) break;
                value5 = value2;
            }
        }
        if (value4 < value_448) {
            Object_15* object2 = pointer<Object_15>(child_8->field_414 + value4 * 4);
            s32 value6 = value_448 - value4;
            for (;;) {
                if (3.4028235e+38f > object2->field_0) ++value;
                object2 = advance(object2, 4);
                value3 = value6 - 1;
                if (value6 == 1) break;
                value6 = value3;
            }
        }
        child_3EC = child_3EC->field_4.get();
        if (!child_3EC) return value;
    }
}

// 82E960
float ShipClass_TurnCircleRadiusAtThrottle(ShipClass* self, float x1) {
    const float rudderCurveDenominator = exe::ShipClass_ComputeRudderCurveDenominator(x1);
    return rudderCurveDenominator * self->field_520;
}

// 85D020
bool Geometry_SegmentIntersectTriangle(Geometry* self, Vec3* p1, Vec3* a, Vec3* b, Vec3* c, Vec3* out) {
    const float x_0 = self->field_0;
    const float x_4 = self->field_4;
    const float x_8 = self->field_8;
    const float x = a->x;
    const float x2 = b->x - x;
    const float y = a->y;
    const float x3 = b->y - y;
    const float z = a->z;
    const float x4 = b->z - z;
    const float x5 = c->x - x;
    const float x6 = c->y - y;
    const float x7 = c->z - z;
    const float x8 = p1->y - x_4;
    const float x9 = p1->z - x_8;
    const float x10 = x7 * x8 - x6 * x9;
    const float x11 = p1->x - x_0;
    const float x12 = x6 * x11 - x8 * x5;
    const float x13 = x5 * x9 - x7 * x11;
    const float x14 = x13 * x3 + x10 * x2 + x12 * x4;
    if (!(x14 > -0.0001f) || !(0.0001f > x14)) {
        const float x15 = 1.0f / x14;
        const float x16 = x_8 - a->z;
        const float x17 = x_4 - a->y;
        const float x18 = x_0 - x;
        const float x19 = (x13 * x17 + x18 * x10 + x16 * x12) * x15;
        if (!(0.0f > x19) && !(x19 > 1.0f)) {
            const float x20 = x17 * x4 - x16 * x3;
            const float x21 = x18 * x3 - x17 * x2;
            const float x22 = x16 * x2 - x4 * x18;
            const float x23 = (x22 * x8 + x20 * x11 + x21 * x9) * x15;
            if (!(0.0f > x23) && !(x23 + x19 > 1.0f)) {
                const float x24 = x15 * (x22 * x6 + x20 * x5 + x21 * x7);
                if (!(0.0f > x24) && !(x24 > 1.0f)) {
                    out->x = x_0 + x11 * x24;
                    out->y = x_4 + x8 * x24;
                    out->z = x_8 + x9 * x24;
                    return true;
                }
            }
        }
    }
    return false;
}

// 8DD310
Object_70* function_8DD310(Object_69* self, Object_70* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_71 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_71 local2{};
    Object_71* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 8FE140
Entity* Entity_AsShipOrNull(Entity* self) {
    if (self && callVirtual<bool>(self, 23 /* IsKindOf */, {6})) return self;
    return nullptr;
}

// 903420
void torpedo_bot_target_size(Object_1* self) {
    auto* commandTarget = as<CommandTarget>(advance(self, 56));
    Vec3 place{};
    Vec3 place2{};
    float x_A0{};
    if (exe::CommandTarget_ResolveObject(commandTarget)) {
        auto* resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
        if (resolveObject && callVirtual<bool>(resolveObject, 23, {5})) {
            x_A0 = resolveObject->field_538->field_A0;
            self->field_68 = exe::torpedo_bot_attack_range(self, x_A0, self->field_6C);
            return;
        }
        if (callVirtual<s32>(exe::CommandTarget_ResolveObject(commandTarget), 44) != 0) {
            exe::node_bounds(callVirtual<s32>(exe::CommandTarget_ResolveObject(commandTarget), 44), &place, &place2);
            place.x -= place2.x;
            place.y -= place2.y;
            const s32 value = (bitsOf(place.z - place2.z)) & 0x7FFFFFFFu;
            const s32 value2 = bitsOf(place.x) & 0x7FFFFFFFu;
            x_A0 = !(floatOf(value2) > floatOf(value)) ? floatOf(value) : floatOf(value2);
            const s32 value3 = bitsOf(place.y) & 0x7FFFFFFFu;
            if (!(floatOf(value3) > x_A0)) {
                self->field_68 = exe::torpedo_bot_attack_range(self, x_A0, self->field_6C);
                return;
            }
            x_A0 = floatOf(value3);
            self->field_68 = exe::torpedo_bot_attack_range(self, x_A0, self->field_6C);
            return;
        }
    }
    x_A0 = 1e+02f;
    self->field_68 = exe::torpedo_bot_attack_range(self, x_A0, self->field_6C);
}

// 951FC0
void Unit_FlipTorpedoSpreadOffset(Unit* self) {
    const float torpedoAhead = self->torpedoAhead;
    if (torpedoAhead >= 0.0f) {
        self->torpedoAhead = -torpedoAhead - 35.0f;
    }
    else {
        self->torpedoAhead = -0.0f - torpedoAhead;
    }
    const bool yes = self->torpedoAhead > 8e+01f;
    if (std::fabs(float(yes)) != 0.0f) self->torpedoAhead = 0.0f;
}

// 9D9E50
// to polish: block left with break
float ShipAiPathPlan_RemainingLength(ShipAiPathPlan* self, Object_26* object) {
    auto* first = self->first.get();
    if (!first) return 0.0f;
    do {
        s32 value2c4 = self->value2c4;
        if (value2c4 < 0) {
            if (first) break;
        }
        else {
            bool leave = false;
            float x{};
            Object_27* child_20{};
            Object_27* child_24{};
            float x2{};
            for (;;) {
                if (!first) {
                    leave = true;
                    break;
                }
                do {
                    if (first->field_4 == 0) {
                        child_20 = first->field_20.get();
                        if (!child_20) {
                            first->field_4 = first->field_24.address != 0;
                        }
                        else {
                            child_24 = first->field_24.get();
                            if (child_24) {
                                x = first->field_4C + first->field_34 + child_20->field_3C;
                                x2 = first->field_50 + first->field_38 + child_24->field_3C;
                                if (!(x2 >= x)) {
                                    first->field_4 = 1;
                                    break;
                                }
                            }
                            first->field_4 = -1;
                        }
                    }
                } while (false);
                auto* child_242 = first->field_24.get();
                if (child_242 && first->field_4 == 1) {
                    first = child_242;
                }
                else {
                    auto* child_202 = first->field_20.get();
                    first = child_202 && first->field_4 == -1 ? child_202 : nullptr;
                }
                const s32 value = value2c4 - 1;
                if (value2c4 - 1 < 0) break;
                value2c4 = value;
            }
            if (leave) {
                first = self->current.get();
                break;
            }
            if (first) break;
        }
        first = self->current.get();
    } while (false);
    const float x3 = object->field_0 - first->field_18;
    const float x4 = object->field_4 - first->field_1C;
    const float x5 = x3 * x3 + x4 * x4;
    if (!(x5 > 1e-10)) return first->field_3C + 0.0f;
    return first->field_3C + std::sqrt(x5);
}

// 9DCEB0
void ShipAi_NeighbourPassBearing(ShipAi* self, Object_32* object, Object_33* object2) {
    self->turnBudget08[117] = 0;
    self->turnBudget08[116] = 0;
    Object_35 local2{};
    exe::ShipAi_ObstacleNodeSupportPoint(self, &local2, object2);
    const float x_0 = object->field_0;
    Object_34 local{};
    local.field_0 = local2.field_0 - x_0;
    const float x_4 = object->field_4;
    local.field_4 = local2.field_4 - x_4;
    const float x = object2->field_4 * local.field_4 + object2->field_0 * local.field_0;
    local.field_0 = x;
    if (!(0.0f > local.field_0)) {
        const s32 value = part<s32>(self->turnBudget08, 136);
        auto* obstacleNodePassCorner = exe::ShipAi_ObstacleNodePassCorner(self, &local, object, value);
        local2.field_0 = obstacleNodePassCorner->field_0;
        local2.field_4 = obstacleNodePassCorner->field_4;
        local.field_0 = local2.field_0 - x_0;
        local.field_4 = local2.field_4 - x_4;
        const float x_42 = local.field_4;
        const float x_02 = local.field_0;
        const float x2 = x_42 * x_42 + x_02 * x_02;
        part<float>(self->turnBudget08, 108) = x2;
        if (x2 > 225.0f) {
            float x3 = 1.5707964f - float(std::atan2(double(x_42), double(x_02)));
            if (0.0f > x3) x3 += 6.2831855f;
            part<float>(self->turnBudget08, 112) = x3;
            if (value == 1) {
                part<float>(self->turnBudget08, 112) = exe::Math_SubtractWrappedAngle(x3, s32(floatBits(0.08726647f)));
                self->turnBudget08[116] = 1;
                self->turnBudget08[117] = 1;
            }
            else {
                part<float>(self->turnBudget08, 112) = exe::Math_AddWrappedAngle(x3, s32(floatBits(0.08726647f)));
                self->turnBudget08[116] = 1;
                self->turnBudget08[117] = 1;
            }
        }
    }
}

// 9DE5B0
// to be polished: plain form, because: a value of a register nobody set
void enter_9DE5B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    word60 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0x1018);
    enter(c, entry - 0x60, game::exe::fn::body::axisSpeed, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x17);  // UnitController_GetBodyAxisSpeed
    part<float>(word4C, 0) = float(fpu.pop());
    eax = word4C;
    eax &= 0x7FFFFFFFu;
    word4C = eax;
    { const u32 bits = word4C; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A24C))) goto at9DF111;
    fpu.push(memory<float>(esi + 0x318));
    { const u32 bits = memory<u32>(esi + 0x324); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    ecx = memory<u32>(esi + 0x30C);
    word4C = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x184); x0 = {}; x0.u[0] = bits; }
    part<float>(word54, 0) = float(fpu.pop());
    word24 = x0.u[0];
    fpu.push(memory<float>(esi + 0x32C));
    { const u32 bits = memory<u32>(esi + 0x188); x0 = {}; x0.u[0] = bits; }
    part<float>(word50, 0) = float(fpu.pop());
    word4 = ecx;
    fpu.push(part<float>(word50, 0));
    word20 = x0.u[0];
    fpu.push(part<float>(word54, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9DE64F;
    { const u32 bits = word50; x0 = {}; x0.u[0] = bits; }
    goto at9DE655;
at9DE64F:
    { const u32 bits = word54; x0 = {}; x0.u[0] = bits; }
at9DE655:
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0x1018);
    word64 = ebx;
    wordC = x0.u[0];
    x0 = {};
    word68 = edi;
    word10 = x0.u[0];
    word14 = x0.u[0];
    part<u8>(word5C, 3) = u8(1);
    enter(c, entry - 0x68, game::exe::fn::body::axisSpeed, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0xD2);  // UnitController_GetBodyAxisSpeed
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    ebx = 2;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at9DE699;
    { const u32 left = memory<u32>(esi + 0x35C), right = ebx, result = u32(left - right); zero = result == 0; }
    goto at9DE6A0;
at9DE699:
    { const u32 left = memory<u32>(esi + 0x35C), right = 1, result = u32(left - right); zero = result == 0; }
at9DE6A0:
    ecx = memory<u32>(esi + 0x3FC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    part<u8>(word5C, 2) = u8((!zero) ? 1 : 0);
    enter(c, entry - 0x68, eax, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x102);
    part<float>(word54, 0) = float(fpu.pop());
    if (memory<u32>(esi + 0x35C) != ebx) goto at9DE6DB;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x127);  // Math_AddWrappedAngle
    part<float>(word54, 0) = float(fpu.pop());
at9DE6DB:
    if (memory<u8>(esi + 0x160) == 0) goto at9DE8F1;
    fpu.push(memory<float>(esi + 0x324));
    part<float>(word6C, 0) = float(fpu.pop());
    part<u8>(word5C, 3) = u8(0);
    fpu.push(part<float>(word54, 0));
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x156);  // Math_SubtractWrappedAngle
    part<float>(word50, 0) = float(fpu.pop());
    ecx = word50;
    ecx &= 0x7FFFFFFFu;
    word50 = ecx;
    fpu.push(part<float>(word50, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF8858));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEB5A8));
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::math::rampThroughTwo, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x197);  // Math_InterpolateClamped
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word58, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9DE8F1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3854); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esi + 0x354))) goto at9DE774;
    memory<u32>(esi + 0x354) = x0.u[0];
at9DE774:
    edi = memory<u32>(esi + 0x3FC);
    fpu.push(memory<float>(esi + 0x330));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
    memory<double>(entry - 0x2C) = fpu.pop();
    edx = edi + 0x9C8;
    ecx = entry - 0x50;
    word50 = x0.u[0];
    enter(c, entry - 0x68, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x1F1);  // Math_MaxFloatByRef
    fpu[0] = fpu.div(memory<double>(entry - 0x2C), fpu[0]);
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3850));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::math::rampThroughTwo, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x228);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], part<float>(word58, 0));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x14C));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3C8));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7818));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::math::rampThroughTwo, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x269);  // Math_InterpolateClamped
    fpu[0] = fpu.mul(fpu[0], part<float>(word50, 0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word58, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9DE8EF;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D78));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x102C));
    fpu.push(part<float>(word50, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9DE85B;
    { const u32 bits = word50; x0 = {}; x0.u[0] = bits; }
    memory<u32>(edi + 0x102C) = x0.u[0];
at9DE85B:
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC730));
    ecx = esi + 0x150;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x68, game::exe::fn::other::BSP_Geometry_HeadingAngle, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x2C0);  // Geometry_HeadingAngle
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x324));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x2DD);  // Math_SubtractWrappedAngle
    { const u8 left = part<u8>(word5C, 2), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word50, 0) = float(fpu.pop());
    if (!zero) goto at9DE8AC;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word50, 0);
    word50 = x0.u[0];
at9DE8AC:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word58, 0);
    edx = entry - 0x58;
    word6C = edx;
    edx = entry - 0x48;
    ecx = entry - 0x50;
    word48 = x0.u[0];
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x322);  // Math_ClampFloatByRef
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x324));
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x337);  // Math_AddWrappedAngle
    memory<float>(esi + 0x324) = float(fpu.pop());
    goto at9DE8F1;
at9DE8EF:
     fpu.drop();
at9DE8F1:
    ecx = esi;
    enter(c, entry - 0x68, game::exe::fn::weapons::BSP_ShipAi_TorpedoAvoidanceAllowed, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x348);  // ShipAi_TorpedoAvoidanceAllowed
    if (u8(eax) == 0) goto at9DE96C;
    x0 = {};
    if (!(x0.f[0] > memory<float>(esi + 0x354))) goto at9DE96C;
    fpu.push(memory<float>(esi + 0x350));
    ecx = esi + 0x34C;
    fpu.push(memory<float>(ecx));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A268));
    fpu.push(part<float>(word48, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9DE96C;
    enter(c, entry - 0x68, game::exe::fn::other::BSP_Geometry_HeadingAngle, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x387);  // Geometry_HeadingAngle
    part<float>(word48, 0) = float(fpu.pop());
    { const u32 left = memory<u32>(esi + 0x35C), right = ebx, result = u32(left - right); zero = result == 0; }
    fpu.push(part<float>(word48, 0));
    memory<float>(esi + 0x324) = float(fpu[0]);
    if (!zero) goto at9DE96A;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    part<float>(word6C, 0) = float(fpu.pop());
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x3B2);  // Math_AddWrappedAngle
    memory<float>(esi + 0x324) = float(fpu.pop());
    goto at9DE96C;
at9DE96A:
     fpu.drop();
at9DE96C:
    if (s32(memory<u32>(esi + 0x604)) <= 0) goto at9DEE0B;
    eax = memory<u32>(esi + 0x3FC);
    x0 = {};
    ecx = memory<u32>(eax + 0x1018);
    word44 = x0.u[0];
    word40 = x0.u[0];
    enter(c, entry - 0x68, game::exe::fn::body::axisSpeed, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x3E9);  // UnitController_GetBodyAxisSpeed
    part<float>(word48, 0) = float(fpu.pop());
    ebx = memory<u32>(esi + 0x3FC);
    fpu.push(part<float>(word48, 0));
    eax = memory<u32>(ebx + 0x538);
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x500));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69D0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9DEB88;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x0 = {}; x0.u[0] = bits; }
at9DE9D3:
    word50 = x0.u[0];
at9DE9D9:
    { const u32 left = memory<u32>(esi + 0x604), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    fpu.push(memory<float>(esi + 0x174));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x184));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x178));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x188));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word50, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word3C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word30, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x184));
    fpu[0] = fpu.add(fpu[0], part<float>(word3C, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x188));
    fpu[0] = fpu.add(fpu[0], part<float>(word38, 0));
    part<float>(word28, 0) = float(fpu.pop());
    if (less || zero) goto at9DEBB9;
    word6C = ebp;
    ebp = memory<u32>(esi + 0x604);
    edi = esi + 0x608;
at9DEA50:
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx + 0x14);
    if (eax == 0) goto at9DEBAC;
    { const u32 bits = memory<u32>(ecx + 0x78); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at9DEBAC;
    if (memory<u8>(eax + 0x5C) == 0) goto at9DEBAC;
    if (memory<u8>(eax + 0x5D) != 0) goto at9DEBAC;
    if (memory<u8>(eax + 0x60) != 0) goto at9DEBAC;
    if (memory<u8>(eax + 0x5E) != 0) goto at9DEBAC;
    eax = ecx;
    ecx = memory<u32>(eax + 0x14);
    fpu.push(memory<float>(ecx + 0x9C8));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebx + 0x9C8));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D78));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x20));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x24));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    part<float>(word3C, 0) = float(fpu[0]);
    fpu.push(part<float>(word30, 0));
    part<float>(word38, 0) = float(fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(part<float>(word58, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9DEBAA;
    fpu.push(part<float>(word50, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9DEBAC;
    ecx = entry - 0x3C;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x55D);  // Vector2f_LengthWithCutoff
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.div(fpu[0], part<float>(word50, 0));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D08));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7804));
    part<float>(word80, 0) = float(fpu.pop());
    enter(c, entry - 0x80, game::exe::fn::math::rampThroughTwo, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x59C);  // Math_InterpolateClamped
    fpu[0] = fpu.div(fpu[0], part<float>(word58, 0));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word3C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word30, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word44, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word40, 0));
    part<float>(word40, 0) = float(fpu.pop());
    goto at9DEBAC;
at9DEB88:
    { const u32 bits = word50; x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9DE9D3;
    word50 = x1.u[0];
    goto at9DE9D9;
at9DEBAA:
     fpu.drop();
at9DEBAC:
    edi += 4;
    ebp -= 1;
    if (ebp != 0) goto at9DEA50;
    ebp = word6C;
at9DEBB9:
    fpu.push(part<float>(word40, 0));
    fpu.push(part<float>(word44, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word48, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9DEE09;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    part<float>(word58, 0) = float(fpu.pop());
    { const u32 bits = word58; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A24C))) goto at9DEE0B;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220));
    fpu.push(part<float>(word58, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9DEC35;
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word44, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word40, 0), fpu[0]);
    part<float>(word40, 0) = float(fpu.pop());
    goto at9DEC39;
at9DEC35:
     fpu.drop();
     fpu.drop();
at9DEC39:
    fpu.push(part<float>(word40, 0));
    fpu.push(part<float>(word44, 0));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9DEC70;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
at9DEC70:
    fpu.push(part<float>(word54, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x6D3);  // Math_SubtractWrappedAngle
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3830));
    fpu.push(part<float>(word58, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9DEC9F;
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3D28), fpu[0]);
    goto at9DECAF;
at9DEC9F:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CF48A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9DECB7;
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3D18), fpu[0]);
at9DECAF:
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
at9DECB7:
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CED5D8));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3D0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D049A8));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu.push(part<float>(word50, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9DECF5;
    { const u32 bits = word50; x1 = {}; x1.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    goto at9DED09;
at9DECF5:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9DED03;
    { const u32 bits = word54; x1 = {}; x1.u[0] = bits; }
    goto at9DED09;
at9DED03:
    { const u32 bits = word58; x1 = {}; x1.u[0] = bits; }
at9DED09:
    { const u8 left = part<u8>(word5C, 2), right = 0, result = u8(left - right); zero = result == 0; }
    x0 = x1;
    word58 = x0.u[0];
    if (!zero) goto at9DED2B;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= x1.f[0];
    word58 = x0.u[0];
at9DED2B:
    eax = memory<u32>(esi + 0x304);
    if (eax != 1) goto at9DED93;
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at9DEDE8;
    fpu.push(memory<float>(esi + 0x324));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x7AC);  // Math_SubtractWrappedAngle
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9DED71;
    x0 = {};
    goto at9DED77;
at9DED71:
    { const u32 bits = word50; x0 = {}; x0.u[0] = bits; }
at9DED77:
    fpu.push(part<float>(word58, 0));
    word50 = x0.u[0];
    fpu.push(part<float>(word50, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9DEDE8;
    word58 = x0.u[0];
    goto at9DEDE8;
at9DED93:
    if (eax != 2) goto at9DEDE8;
    x1 = {};
    if (!(x1.f[0] > x0.f[0])) goto at9DEDE8;
    fpu.push(memory<float>(esi + 0x324));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x809);  // Math_SubtractWrappedAngle
    x0 = {};
    part<float>(word48, 0) = float(fpu.pop());
    edx = entry - 0x48;
    ecx = entry - 0x4C;
    word4C = x0.u[0];
    enter(c, entry - 0x68, game::exe::fn::other::BSP_Math_MinFloatByRef, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x823);  // Math_MinFloatByRef
    part<float>(word48, 0) = float(fpu.pop());
    edx = entry - 0x48;
    ecx = entry - 0x58;
    enter(c, entry - 0x68, game::exe::fn::other::BSP_Math_MaxFloatByRef, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x834);  // Math_MaxFloatByRef
    part<float>(word58, 0) = float(fpu.pop());
at9DEDE8:
    fpu.push(part<float>(word58, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x324));
    part<float>(word70, 0) = float(fpu.pop());
    enter(c, entry - 0x70, game::exe::fn::math::addWrappedAngle, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x851);  // Math_AddWrappedAngle
    memory<float>(esi + 0x324) = float(fpu.pop());
    goto at9DEE0B;
at9DEE09:
     fpu.drop();
at9DEE0B:
    { const u8 left = part<u8>(word5C, 3), right = 0, result = u8(left - right); zero = result == 0; }
    edi = word68;
    ebx = word64;
    if (zero) goto at9DF111;
    ecx = memory<u32>(esi + 0x3FC);
    enter(c, entry - 0x60, game::exe::fn::entity::isOccupantOwner, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x873);  // UnitInstance_IsOccupantOwner
    if (u8(eax) == 0) goto at9DF065;
    edx = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(edx + 0x284);
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d400, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x88C);  // ShipGroup_StationExtent_0070d400
    part<float>(word50, 0) = float(fpu.pop());
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0x284);
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d5d0, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x8A1);  // ShipGroup_StationExtent_0070d5d0
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    fpu.push(part<float>(word4C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9DEE6B;
    { const u32 bits = word4C; x0 = {}; x0.u[0] = bits; }
    goto at9DEE71;
at9DEE6B:
    { const u32 bits = word50; x0 = {}; x0.u[0] = bits; }
at9DEE71:
    ecx = memory<u32>(esi + 0x3FC);
    word4C = x0.u[0];
    fpu.push(part<float>(word4C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DE0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x9C8));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3DB0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    fpu.push(part<float>(word58, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9DEEBF;
    { const u32 bits = word4C; x0 = {}; x0.u[0] = bits; }
    word58 = x0.u[0];
at9DEEBF:
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x32C));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu.push(part<float>(word4C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9DEEE3;
    { const u32 bits = word4C; x0 = {}; x0.u[0] = bits; }
    word58 = x0.u[0];
at9DEEE3:
    ecx = memory<u32>(ecx + 0x284);
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_ControllerAreaKey, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x93E);  // ShipGroup_ControllerAreaKey
    if (eax != word4) goto at9DEF83;
    { const u32 left = memory<u32>(esi + 0x35C), right = 2, result = u32(left - right); zero = result == 0; }
    { const u32 bits = word58; x0 = {}; x0.u[0] = bits; }
    wordC = x0.u[0];
    if (!zero) goto at9DEF48;
    ecx = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(ecx + 0x284);
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d5d0, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x96E);  // ShipGroup_StationExtent_0070d5d0
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    edx = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(edx + 0x284);
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d400, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x989);  // ShipGroup_StationExtent_0070d400
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    part<float>(word10, 0) = float(fpu.pop());
    goto at9DF09B;
at9DEF48:
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0x284);
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d400, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x9A9);  // ShipGroup_StationExtent_0070d400
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    ecx = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(ecx + 0x284);
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d5d0, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0x9C4);  // ShipGroup_StationExtent_0070d5d0
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    part<float>(word10, 0) = float(fpu.pop());
    goto at9DF09B;
at9DEF83:
    { const u32 bits = memory<u32>(esi + 0x184); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esi + 0x324));
    word64 = ecx;
    word24 = x0.u[0];
    part<float>(word64, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(esi + 0x188); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x2C;
    word20 = x0.u[0];
    enter(c, entry - 0x64, game::exe::fn::math::directionOf, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0xA02);  // Geometry_HeadingToDirection
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(edx + 0x284);
    word1C = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_ControllerAreaKey, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0xA28);  // ShipGroup_ControllerAreaKey
    { const u32 left = memory<u32>(esi + 0x35C), right = 2, result = u32(left - right); zero = result == 0; }
    { const u32 bits = word58; x0 = {}; x0.u[0] = bits; }
    word4 = eax;
    wordC = x0.u[0];
    if (!zero) goto at9DF01F;
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0x284);
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d5d0, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0xA52);  // ShipGroup_StationExtent_0070d5d0
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    ecx = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(ecx + 0x284);
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d400, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0xA6D);  // ShipGroup_StationExtent_0070d400
    goto at9DF04B;
at9DF01F:
    edx = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(edx + 0x284);
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d400, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0xA80);  // ShipGroup_StationExtent_0070d400
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    eax = memory<u32>(esi + 0x3FC);
    ecx = memory<u32>(eax + 0x284);
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x60, game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d5d0, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0xA9B);  // ShipGroup_StationExtent_0070d5d0
at9DF04B:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    ecx = entry - 0x24;
    word64 = ecx;
    ecx = esi + 0xA64;
    part<float>(word10, 0) = float(fpu.pop());
    goto at9DF0FA;
at9DF065:
    ecx = memory<u32>(esi + 0x3FC);
    enter(c, entry - 0x60, game::exe::fn::unit::isFormationFollower, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0xAC0);  // Unit_IsFormationFollower
    if (u8(eax) == 0) goto at9DF09B;
    if (memory<u8>(esi + 0x3A5) == 0) goto at9DF09B;
    edx = memory<u32>(esi + 0x3FC);
    fpu.push(memory<float>(edx + 0x9CC));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DE0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    part<float>(word14, 0) = float(fpu.pop());
at9DF09B:
    fpu.push(memory<float>(esi + 0x324));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9DF0C1;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    part<float>(word54, 0) = float(fpu.pop());
    goto at9DF0C3;
at9DF0C1:
     fpu.drop();
at9DF0C3:
    fpu.push(part<float>(word54, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word58, 0) = float(fpu.pop());
    { const u32 bits = word58; x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(word54, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word4C, 0) = float(fpu.pop());
    word1C = x0.u[0];
    { const u32 bits = word4C; x0 = {}; x0.u[0] = bits; }
    eax = entry - 0x24;
    word18 = x0.u[0];
    word64 = eax;
    ecx = esi + 0xA44;
at9DF0FA:
    enter(c, entry - 0x64, game::exe::fn::ships::BSP_ShipAiAvoidZoneSearcher_FreeBearing, game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass + 0xB4F);  // ShipAiAvoidZoneSearcher_FreeBearing
    if (u8(eax) == 0) goto at9DF111;
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x324) = x0.u[0];
at9DF111:
    esi = word60;
    c.esp = entry + 8; return;
}

// 9F3DD0
bool ShipAi_SyncStateToCurrentCommand(ShipAi* self) {
    s32 currentCommand = exe::WeaponDirector_CurrentCommand(callVirtual<WeaponDirector*>(self->field_B00.get(), 69));
    if (self->field_B00->field_184 == 0) {
        if (currentCommand == 0) return false;
    }
    else {
        currentCommand = game::exe::var::script::setTurnsValue2;
    }
    if (callVirtual<s32>(self->field_2264.get(), 9) == currentCommand) return false;
    exe::Bot_SubControllerForCommand(self, currentCommand);
    return true;
}

// 9F3F80
// to polish: block left with break, long
void ShipAi_DriveOrderRing(ShipAi* self, float x1) {
    const float x_380 = self->field_380;
    Math math2{};
    math2.field_0 = x_380;
    if (x_380 >= 0.0f) {
        if (3.0f > self->field_348.field_C) self->field_348.field_C = 3.0f;
        math2.field_0 -= x1;
        const float x_0 = math2.field_0;
        self->field_380 = x_0;
        if (0.0f > x_0) {
            self->field_380 = -1.0f;
            self->field_384 = 0.0f;
        }
    }
    if (self->field_3F5 != 0) return;
    auto* unitOrderRing_3FC = self->unitOrderRing_3FC.get();
    auto* unitController_1018 = unitOrderRing_3FC->unitController_1018.get();
    const s32 value = unitOrderRing_3FC->field_97C * 32;
    Math math{};
    math.field_8 = at<float>(unitOrderRing_3FC, unitOrderRing_3FC->field_97C * 32 + 2108);
    math.field_C = at<float>(unitOrderRing_3FC, value + 2104);
    math.field_4 = exe::UnitController_GetBodyAxisSpeed(unitController_1018);
    const float x_4 = math.field_4;
    const u32 value2 = x_4 > -0.4f ? 65536u : 0u;
    const bool yes = 0.4f > x_4;
    const u32 value3 = (value2 & 0xFFFFFFu) | yes * 0x1000000;
    float result = callVirtualFloat(self->unitOrderRing_3FC.get(), 20);
    if (self->field_35C == 2) result = exe::Math_AddWrappedAngle(result, 0x40490fdb);
    const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(self->field_324, result);
    const s32 value_35C = self->field_35C;
    math.field_0 = subtractWrappedAngle;
    u32 value4{};
    if (value_35C != 0 && (value_35C != 1 || u8(value3 >> 16) == 0) && (value_35C != 2 || !yes)) {
        value4 = 0u;
    }
    else {
        value4 = 256u;
    }
    u32 value5{};
    if (value_35C != 0 && (value_35C != 1 || self->field_364 == 0) && (value_35C != 2 || self->field_364 != 0)) {
        value5 = value4 & 0xFF00u;
    }
    else {
        value5 = u16((value4 & 0xFFFFFF00u) | 1);
    }
    do {
        if (value_35C != 0) {
            s32 value6 = u8(value3 >> 16);
            if (self->field_364 == 0) value6 = yes;
            value5 &= 0xFF00FFFFu;
            if (u8(value6) == 0) break;
        }
        value5 = (value5 & 0xFF00FFFFu) | 0x10000u;
    } while (false);
    s32 value7{};
    if ((value_35C != 1 || self->field_36C == self->field_364) && (value_35C != 2 || self->field_36C != self->field_364)) {
        value7 = 0;
    }
    else {
        value7 = 1;
    }
    Math* math3{};
    do {
        math2.field_0 = self->field_37C / self->unitOrderRing_3FC->field_9CC;
        const float interpolateClamped = exe::Math_InterpolateClamped(1.0f, 1.0f, 4.0f, 0, math2.field_0);
        math2.field_0 = self->field_A84.field_0;
        math3 = &self->field_A84;
        const float x_02 = math2.field_0;
        float x{};
        if (interpolateClamped > x_02 + 0.05f) {
            const float x_42 = self->field_A84.field_4;
            if (1.0f > x_42) self->field_A84.field_4 = x1 * 2.0f + x_42;
            const float x_8 = self->field_A84.field_8;
            if (x_8 > 0.0f) self->field_A84.field_8 = x_8 - x1;
            if (!(self->field_A84.field_4 >= 1.0f)) break;
            x = 2.0f * x1;
        }
        else {
            if (!(x_02 - 0.05f > interpolateClamped)) {
                exe::Math_StepTowards(math3, interpolateClamped, 2.0f * x1);
                const float x_82 = self->field_A84.field_8;
                if (x_82 > 0.0f) self->field_A84.field_8 = x_82 - x1;
                const float x_43 = self->field_A84.field_4;
                if (!(x_43 > 0.0f)) break;
                self->field_A84.field_4 = x_43 - x1;
                break;
            }
            const float x_83 = self->field_A84.field_8;
            if (1.0f > x_83) self->field_A84.field_8 = x_83 + x1;
            const float x_44 = self->field_A84.field_4;
            if (x_44 > 0.0f) self->field_A84.field_4 = x_44 - x1;
            if (!(self->field_A84.field_8 >= 1.0f)) break;
            x = x1;
        }
        exe::Math_StepTowards(math3, interpolateClamped, x);
    } while (false);
    const float x_03 = math3->field_0;
    math2.field_0 = x_03;
    if (x_03 > 0.01f) {
        const float x_04 = math2.field_0;
        math2.field_0 = x_04 + x_04;
        const float x2 = !(math2.field_0 > 1.5f) ? math2.field_0 : 1.5f;
        auto* unitOrderRing_3FC2 = self->unitOrderRing_3FC.get();
        const float x_102C = unitOrderRing_3FC2->field_102C;
        math2.field_0 = x2;
        if (math2.field_0 > x_102C) unitOrderRing_3FC2->field_102C = x2;
    }
    if (u8(value5 >> 8) == 0) result = exe::Math_AddWrappedAngle(result, 0x40490fdb);
    do {
        if (self->field_35C == 0) {
            self->field_1D0.field_0 = 0.0f;
        }
        else if (self->field_1C8 != 0) {
            auto* p = &self->field_344;
            math2.field_0 = 1.0f;
            math2.field_0 = exe::Math_MaxFloatByRef(&math2, p);
            math2.field_0 = exe::UnitBot_ComputeThrottleCeiling(self, math.field_0, math3->field_0, math2.field_0);
            const float x_05 = math2.field_0;
            self->field_1D0.field_0 = x_05;
            if (u8(value7) != 0) {
                const float p2 = *p;
                if (self->field_364 == 0) {
                    math2.field_0 = -p2;
                    if (!(math2.field_0 > x_05)) break;
                }
                else {
                    math2.field_0 = p2;
                    if (!(x_05 > math2.field_0)) break;
                }
                self->field_1D0.field_0 = math2.field_0;
            }
        }
    } while (false);
    auto* math4 = &self->field_1D0;
    exe::ShipAi_SnapThrottleToProfile(advance(self, 4), math4, math4, -1.5f, 1.5f);
    s32 value8{};
    if (u8(value3 >> 16) == 0) {
        value8 = 1;
    }
    else {
        value8 = value3 >> 24 == 0u ? 0 : self->field_364 == 0;
    }
    if (self->field_1C4 != 0) self->field_1D0.field_4 = exe::ShipAi_RudderFromHeadingError(self, math.field_0);
    const s32 value9 = u8(value5 >> 8);
    if (u8(value9) != 0 && u8(value5) != 0 && 0.0f > self->field_33C) {
        math2.field_0 = -0.0f - self->field_348.field_0;
        exe::Math_ClampInPlace(&self->field_1D0.field_4, &math2, &self->field_348);
    }
    const float x_45 = self->field_1D0.field_4;
    s32 value10{};
    if (x_45 > 0.65f) {
        value10 = 0;
    }
    else if (x_45 > 0.25f) {
        value10 = 1;
    }
    else {
        value10 = !(x_45 > -0.25f) ? (x_45 > -0.65f ? 3 : 4) : 2;
    }
    if (u8(value3 >> 16) == 0) value10 = 4 - value10;
    const s32 value11 = value8 * 6;
    const s32 value12 = (value11 + value10) * 44;
    auto* object = as<Object_30>(&self->turnBudget08[value12]);
    if (self->items_81C[value12] != 0 || object->field_848 != 0) {
        if (3.0f > self->field_348.field_C) self->field_348.field_C = 3.0f;
        auto* unitOrderRing_3FC3 = self->unitOrderRing_3FC.get();
        if (1.5f > unitOrderRing_3FC3->field_1034) unitOrderRing_3FC3->field_1034 = 1.5f;
        auto* unitOrderRing_3FC4 = self->unitOrderRing_3FC.get();
        if (1.5f > unitOrderRing_3FC4->field_102C) unitOrderRing_3FC4->field_102C = 1.5f;
        do {
            if (value10 > 2) {
                if (object->field_848 == 0) break;
            }
            else if (object->field_81C != 0) break;
            ++value10;
        } while (false);
        const s32 value13 = (value11 + value10) * 44;
        math2.field_0 = at<float>(self, value13 + 2088);
        ShipAi* shipAi = pointer<ShipAi>(at<s32>(self, value13 + 2092));
        const s32 value14 = at<s32>(self, value13 + 2096);
        math.field_0 = exe::Math_SubtractWrappedAngle(math2.field_0, result);
        self->field_1D0.field_4 = exe::ShipAi_RudderFromHeadingError(self, math.field_0);
        if (self->field_35C == 0) {
            if (u8(value3 >> 16) == 0) {
                if (value3 >> 24 != 0u) {
                    math2.field_0 = 1.0f;
                    math.field_0 = 0.0f;
                    exe::Math_ClampInPlace(&self->field_1D0, &math, &math2);
                }
            }
            else if (value3 >> 24 == 0u) {
                math2.field_0 = 0.0f;
                math.field_0 = -1.0f;
                exe::Math_ClampInPlace(&self->field_1D0, &math, &math2);
            }
        }
        else {
            do {
                if (u8(value9) != 0 && u8(value5) != 0 && shipAi) {
                    Object_63* object2 = pointer<Object_63>(part<s32>(shipAi->turnBudget08, 20));
                    if (object2 && object2->field_5E == 0) {
                        const bool yes2 = part<s32>(shipAi->turnBudget08, 136) != value14;
                        if (!yes2) {
                            if (object2->field_184 == yes2) break;
                            math2.field_0 = exe::ShipAi_NeighbourClosingSpeed(shipAi, &self->field_184, value14);
                            if (!(math2.field_0 > self->field_3C4 * 0.75f)) break;
                        }
                        self->field_380 = 1.0f;
                        math2.field_0 = exe::UnitController_GetBodyAxisSpeed(at<s32>(pointer<u8>(part<s32>(shipAi->turnBudget08, 20)), 4120));
                        math2.field_0 = floatOf(bitsOf(math2.field_0) & 0x7FFFFFFFu);
                        if (2.0f > math2.field_0) self->field_384 = 2.0f - math2.field_0 + self->field_384;
                    }
                }
            } while (false);
            Math* math5{};
            float x3{};
            float x_06{};
            Math* math6{};
            if (self->field_380 > 0.0f) {
                math5 = &self->field_1D0;
                math6 = math5;
                x_06 = -1.0f;
                x3 = 0.0f;
            }
            else {
                math2.field_0 = exe::UnitBot_ComputeThrottleCeiling(self, math.field_0, 1.0f, 1.0f);
                x_06 = math2.field_0;
                math6 = &self->field_1D0;
                math6->field_0 = x_06;
                if (x_06 >= 0.0f) {
                    x3 = x_06;
                    x_06 = -0.5f;
                }
                else {
                    x3 = 0.5f;
                }
            }
            exe::ShipAi_SnapThrottleToProfile(advance(self, 4), math5, math6, x_06, x3);
        }
    }
    if (self->field_35C != 0 && (0.0f > self->field_380 || self->field_384 > 1e+01f)) {
        auto* object3 = &self->field_950;
        s32 value15 = 1;
        s32 value16 = 1;
        s32 value17 = 4;
        for (;;) {
            if (at<u8>(object3, -264) == 0) value15 = 0;
            if (object3->field_0 == 0) value16 = 0;
            object3 = advance(object3, 44);
            const s32 value18 = value17 - 1;
            if (value17 == 1) break;
            value17 = value18;
        }
        s32 value19 = u8(value15);
        if (value8 != 0) value19 = u8(value16);
        s32 value20{};
        u32 value21{};
        do {
            value21 = (value5 & 0xFFFFFFu) | u8(value19) * 0x1000000;
            if (u8(value19) == 0) {
                value20 = 0;
            }
            else {
                auto* unitOrderRing_3FC5 = self->unitOrderRing_3FC.get();
                if (1.5f > unitOrderRing_3FC5->field_1034) unitOrderRing_3FC5->field_1034 = 1.5f;
                float x_46{};
                float x_47{};
                if (value8 == 0) {
                    if (self->field_1D0.field_0 > 0.0f) self->field_1D0.field_0 = 0.0f;
                    if (self->field_364 == 0) {
                        value20 = 0;
                        break;
                    }
                    x_47 = math.field_4;
                    x_46 = 0.4f;
                }
                else {
                    if (0.0f > self->field_1D0.field_0) self->field_1D0.field_0 = 0.0f;
                    if (self->field_364 != 0) {
                        value20 = 0;
                        break;
                    }
                    x_46 = math.field_4;
                    x_47 = -0.4f;
                }
                value20 = x_46 > x_47;
            }
        } while (false);
        if (u8(value21) == 0) {
            if (self->field_36C == 0 && self->field_370 == 0 && self->field_1C8 != 0) {
                s32 value22 = u8(value16);
                if (self->field_364 == 0) value22 = u8(value15);
                if (u8(value22) == 0) value20 = 2;
            }
        }
        else if (u8(value21 >> 8) != 0 && self->field_384 >= 1e+01f) {
            if (u8(value3 >> 16) != 0 && value3 >> 24 != 0u) value20 = 3;
        }
        else if (u8(value21 >> 16) != 0) {
            const s32 value_370 = self->field_370;
            if (value_370 == 0) {
                if (value20 == 0) self->field_378 = value20;
            }
            else if (self->field_378 == 0 && (value_370 == 1 || value_370 == 3 || self->field_384 > 1e+01f)) {
                auto* unitOrderRing_3FC6 = self->unitOrderRing_3FC.get();
                if (0.5f > unitOrderRing_3FC6->field_102C) {
                    unitOrderRing_3FC6->field_102C = 0.5f;
                    value20 = 4;
                }
                else {
                    value20 = 4;
                }
            }
        }
        bool leave{};
        do {
            leave = false;
            bool yes3{};
            if (self->field_35C != 0 && self->field_36C != 0 && u8(value21) != 0 && value21 >> 24 == 0u) {
                if (value20 != 0) break;
                if (self->field_364 == 0) {
                    yes3 = self->field_378 == 1;
                }
                else {
                    yes3 = self->field_378 == 2;
                }
            }
            else {
                yes3 = value20 == 0;
            }
            if (yes3) leave = true;
        } while (false);
        if (!leave) {
            auto* unitOrderRing_3FC7 = self->unitOrderRing_3FC.get();
            if (0.5f > unitOrderRing_3FC7->field_1034) unitOrderRing_3FC7->field_1034 = 0.5f;
            if (self->field_364 == 0) {
                if (0.0f > self->field_1D0.field_0) self->field_1D0.field_0 = 0.0f;
                if (math.field_4 > -0.4f) {
                    if (0.0f > self->field_368) {
                        self->field_384 = 0.0f;
                        self->field_364 = 1;
                        self->field_374 = -1.0f;
                        self->field_368 = 1.0f;
                    }
                    self->field_378 = 2;
                }
            }
            else {
                if (self->field_1D0.field_0 > 0.0f) self->field_1D0.field_0 = 0.0f;
                if (0.4f > math.field_4) {
                    if (0.0f > self->field_368) {
                        self->field_384 = 0.0f;
                        self->field_364 = 0;
                        self->field_374 = -1.0f;
                        self->field_368 = 1.0f;
                    }
                    self->field_378 = 1;
                }
            }
        }
    }
    math2.field_0 = self->field_1D0.field_0;
    math2.field_0 = floatOf(bitsOf(math2.field_0) & 0x7FFFFFFFu);
    if (0.05f > math2.field_0) {
        math2.field_0 = exe::UnitController_GetBodyAxisSpeed(self->unitOrderRing_3FC->unitController_1018);
        math2.field_0 = floatOf(bitsOf(math2.field_0) & 0x7FFFFFFFu);
        if (1.0f > math2.field_0) self->field_1D0.field_4 = 0.0f;
    }
    math2.field_0 = self->field_1D0.field_0;
    const float x4 = x1 * 1.5f;
    math.field_4 = x4;
    const float x_C = math.field_C;
    const float x_07 = math2.field_0;
    const float x_48 = math.field_4;
    if (x_48 > std::fabs(x_C - x_07)) {
        math.field_C = math2.field_0;
    }
    else {
        const float x5 = !(x_07 > x_C) ? x_C - x_48 : x_C + x_48;
        math.field_C = x5;
    }
    const float x_49 = self->field_1D0.field_4;
    math.field_4 = x4;
    const float x_84 = math.field_8;
    math2.field_0 = x_84 - x_49;
    math2.field_0 = floatOf(bitsOf(math2.field_0) & 0x7FFFFFFFu);
    const float x_410 = math.field_4;
    if (x_410 > math2.field_0) {
        math.field_8 = x_49;
    }
    else {
        const float x6 = !(x_49 > x_84) ? x_84 - x_410 : x_84 + x_410;
        math.field_8 = x6;
    }
    exe::UnitOrderRing_SetWriteSlotParamB(self->unitOrderRing_3FC, math.field_8);
    exe::UnitOrderRing_SetWriteSlotParamA(self->unitOrderRing_3FC, math.field_C);
}

// AF0460
float FoliageGroupManager_GetShaderTime(FoliageGroupManager* self) {
    return self->field_2C;
}

// B46A70
// to polish: long
void ShaderConstants_GatherAndUploadSystemPrefix(ShaderConstants* self, Transform* transform) {
    ShaderConstants shaderConstants{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants, exe::RenderService_GetSystemMatrix1D8(g_F8D39C));
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    const float x_124 = transform->field_124;
    const float x_128 = transform->field_128;
    shaderConstants.field_60 = transform->field_120;
    shaderConstants.field_64 = x_124;
    shaderConstants.field_68 = x_128;
    ShaderConstants shaderConstants2{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants2, exe::Camera_GetViewMatrix(transform));
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    ShaderConstants shaderConstants3{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants3, &transform->world);
    ShaderConstants shaderConstants4{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants4, exe::Camera_GetViewProjectionMatrix(transform));
    ShaderConstants shaderConstants6{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants6, exe::Camera_GetProjectionMatrix(transform));
    ShaderConstants shaderConstants5{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants5, exe::Camera_GetInverseViewProjection(transform));
    shaderConstants6.field_40 = g_108FC30;
    shaderConstants6.field_44 = g_108FC34;
    shaderConstants6.field_48 = g_108FC38;
    shaderConstants6.field_4C = g_108FC3C;
    shaderConstants6.field_50 = g_108FC40;
    shaderConstants6.field_54 = g_108FC44;
    shaderConstants6.field_58 = g_108FC48;
    shaderConstants6.field_5C = g_108FC4C;
    shaderConstants6.field_60 = g_108FC50;
    shaderConstants6.field_64 = g_108FC54;
    shaderConstants6.field_68 = g_108FC58;
    shaderConstants6.field_6C = g_108FC5C;
    shaderConstants6.field_70 = g_108FC60;
    shaderConstants6.field_74 = g_108FC64;
    shaderConstants6.field_78 = g_108FC68;
    shaderConstants6.field_7C = g_108FC6C;
    auto* projectedXAxis = exe::Camera_GetProjectedXAxis(transform);
    shaderConstants6.field_80 = projectedXAxis->x;
    shaderConstants6.field_84 = projectedXAxis->y;
    shaderConstants6.field_88 = projectedXAxis->z;
    auto* projectedYAxis = exe::Camera_GetProjectedYAxis(transform);
    auto* particleClock = g_1090AB0.get();
    shaderConstants6.field_90 = projectedYAxis->x;
    shaderConstants6.field_94 = projectedYAxis->y;
    shaderConstants6.field_98 = projectedYAxis->z;
    shaderConstants6.field_A0 = particleClock->lifetimeVtable;
    auto* singleton = exe::ParticleClock_GetSingleton(particleClock);
    shaderConstants6.field_A4 = singleton->field_18;
    shaderConstants6.field_A8 = exe::FoliageGroupManager_GetShaderTime(g_F8C274);
    shaderConstants6.field_AC = exe::Foliage_GetScalar08(g_F8C210);
    auto* result = callVirtual<Object_45*>(g_1090AB0.get(), 7);
    shaderConstants6.field_B0 = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
    auto* region84 = exe::RenderService_GetRegion84(g_F8D39C);
    shaderConstants6.field_B4 = float(region84->field_24);
    auto* region842 = exe::RenderService_GetRegion84(g_F8D39C);
    const float x = 1.0f / transform->field_1C4;
    const s32 value_174 = transform->field_174;
    shaderConstants6.field_B8 = region842->field_28;
    Object_42 local2{};
    local2.field_1D0 = float(value_174);
    shaderConstants6.field_BC = x;
    const s32 byte11 = exe::Foliage_GetByte11(g_F8C210);
    auto* fogOwner_184 = transform->fogOwner_184.get();
    local2.field_1D4 = float(u8(byte11));
    Object_41 local{};
    if (fogOwner_184) {
        local2.field_1A0 = exe::FogOwner_LoadScalar80_X87(fogOwner_184);
        local2.field_1A4 = exe::FogOwner_LoadScalar84_X87(fogOwner_184);
        local2.field_1B0 = exe::FogOwner_LoadScalar88_X87(fogOwner_184);
        local2.field_1B4 = exe::FogOwner_LoadScalar8C_X87(fogOwner_184);
        local2.field_1B8 = exe::FogOwner_LoadScalar90_X87(fogOwner_184);
        shaderConstants6.field_C0 = exe::FogOwner_LoadScalar6C_X87(fogOwner_184);
        shaderConstants6.field_C4 = exe::FogOwner_LoadScalar70_X87(fogOwner_184);
        shaderConstants6.field_C8 = exe::FogOwner_LoadScalar68_X87(fogOwner_184);
        shaderConstants6.field_D0 = exe::FogOwner_LoadScalar74_X87(fogOwner_184);
        shaderConstants6.field_D4 = exe::FogOwner_LoadScalar78_X87(fogOwner_184);
        shaderConstants6.field_D8 = exe::FogOwner_LoadScalar7C_X87(fogOwner_184);
        u32 value = 0u;
        auto* object = &local;
        do {
            auto* directionalColor = exe::FogOwner_GetDirectionalColor(fogOwner_184, value);
            object->field_0 = directionalColor->field_0;
            object->field_4 = directionalColor->field_4;
            object->field_8 = directionalColor->field_8;
            object->field_C = directionalColor->field_C;
            ++value;
            object = advance(object, 16);
        } while (value < 4u);
        auto* color = exe::AmbientLight_GetColor(transform->fogOwner_184);
        shaderConstants6.field_E0 = color->field_0;
        shaderConstants6.field_E4 = color->field_4;
        shaderConstants6.field_E8 = color->field_8;
        auto* fogOwner_1842 = transform->fogOwner_184.get();
        shaderConstants6.field_EC = color->field_C;
        auto* underwaterColor = exe::FogOwner_GetUnderwaterColor(fogOwner_1842);
        local2.field_1C0 = underwaterColor->field_0;
        local2.field_1C4 = underwaterColor->field_4;
        local2.field_1C8 = underwaterColor->field_8;
        local2.field_1CC = underwaterColor->field_C;
    }
    if (self) {
        auto* lightingOwner = exe::Scene_GetLightingOwner(self);
        if (lightingOwner) {
            auto* child_1C = lightingOwner->field_1C.get();
            auto* child_1C2 = (*child_1C).get();
            checked::checkIterator(addressOf(child_1C2) != addressOf(child_1C));
            auto* lightEnvironment_10 = lightingOwner->lightEnvironment_10.get();
            auto* light_8 = child_1C2->light_8.get();
            s32 value_1C0{};
            if (transform->field_198 == 3) {
                auto* mode3AmbientColor = exe::LightEnvironment_GetMode3AmbientColor(lightEnvironment_10);
                local.field_50 = mode3AmbientColor->field_0;
                local.field_54 = mode3AmbientColor->field_4;
                local.field_58 = mode3AmbientColor->field_8;
                local.field_5C = mode3AmbientColor->field_C;
                local.field_60 = light_8->field_1B4;
                local.field_64 = light_8->field_1B8;
                local.field_68 = light_8->field_1BC;
                value_1C0 = light_8->field_1C0;
            }
            else {
                auto* ambientColor = exe::LightEnvironment_GetAmbientColor(lightEnvironment_10);
                local.field_50 = ambientColor->field_0;
                local.field_54 = ambientColor->field_4;
                local.field_58 = ambientColor->field_8;
                local.field_5C = ambientColor->field_C;
                local.field_60 = light_8->field_184;
                local.field_64 = light_8->field_188;
                local.field_68 = light_8->field_18C;
                value_1C0 = light_8->field_190;
            }
            local.field_6C = value_1C0;
            local.field_70 = light_8->field_194;
            local.field_74 = light_8->field_198;
            local.field_78 = light_8->field_19C;
            local.field_7C = light_8->field_1A0;
            local2.field_60 = light_8->field_1E0;
            local2.field_64 = light_8->field_1E4;
            local2.field_68 = light_8->field_1E8;
            local.field_40 = 128.0f;
            u32 value2 = 0u;
            auto* object2 = &local2;
            do {
                auto* ambientCubeFace = exe::LightEnvironment_GetAmbientCubeFace(lightEnvironment_10, value2);
                object2->field_0 = ambientCubeFace->field_0;
                object2->field_4 = ambientCubeFace->field_4;
                object2->field_8 = ambientCubeFace->field_8;
                object2->field_C = ambientCubeFace->field_C;
                ++value2;
                object2 = advance(object2, 16);
            } while (value2 < 6u);
            auto* shadowMapOwner = exe::Light_GetShadowMapOwner(light_8);
            if (shadowMapOwner) {
                local2.field_70 = shadowMapOwner->field_144;
                local2.field_74 = shadowMapOwner->field_154;
                local2.field_78 = shadowMapOwner->field_164;
                local2.field_7C = shadowMapOwner->field_174;
                local2.field_80 = shadowMapOwner->field_148;
                local2.field_84 = shadowMapOwner->field_158;
                local2.field_88 = shadowMapOwner->field_168;
                local2.field_8C = shadowMapOwner->field_178;
                local2.field_90 = shadowMapOwner->field_14C;
                local2.field_94 = shadowMapOwner->field_15C;
                local2.field_98 = shadowMapOwner->field_16C;
                local2.field_9C = shadowMapOwner->field_17C;
                local2.field_A0 = shadowMapOwner->field_150;
                local2.field_A4 = shadowMapOwner->field_160;
                local2.field_A8 = shadowMapOwner->field_170;
                local2.field_AC = shadowMapOwner->field_180;
                local2.field_B0 = shadowMapOwner->field_184;
                local2.field_B4 = shadowMapOwner->field_194;
                local2.field_B8 = shadowMapOwner->field_1A4;
                local2.field_BC = shadowMapOwner->field_1B4;
                local2.field_C0 = shadowMapOwner->field_188;
                local2.field_C4 = shadowMapOwner->field_198;
                local2.field_C8 = shadowMapOwner->field_1A8;
                local2.field_CC = shadowMapOwner->field_1B8;
                local2.field_D0 = shadowMapOwner->field_18C;
                local2.field_D4 = shadowMapOwner->field_19C;
                local2.field_D8 = shadowMapOwner->field_1AC;
                local2.field_DC = shadowMapOwner->field_1BC;
                local2.field_E0 = shadowMapOwner->field_190;
                local2.field_E4 = shadowMapOwner->field_1A0;
                local2.field_E8 = shadowMapOwner->field_1B0;
                local2.field_EC = shadowMapOwner->field_1C0;
                local2.field_F0 = shadowMapOwner->field_1C4;
                local2.field_F4 = shadowMapOwner->field_1D4;
                local2.field_F8 = shadowMapOwner->field_1E4;
                local2.field_FC = shadowMapOwner->field_1F4;
                local2.field_100 = shadowMapOwner->field_1C8;
                local2.field_104 = shadowMapOwner->field_1D8;
                local2.field_108 = shadowMapOwner->field_1E8;
                local2.field_10C = shadowMapOwner->field_1F8;
                local2.field_110 = shadowMapOwner->field_1CC;
                local2.field_114 = shadowMapOwner->field_1DC;
                local2.field_118 = shadowMapOwner->field_1EC;
                local2.field_11C = shadowMapOwner->field_1FC;
                local2.field_120 = shadowMapOwner->field_1D0;
                local2.field_124 = shadowMapOwner->field_1E0;
                local2.field_128 = shadowMapOwner->field_1F0;
                local2.field_12C = shadowMapOwner->field_200;
                local2.field_130 = shadowMapOwner->field_204;
                local2.field_134 = shadowMapOwner->field_214;
                local2.field_138 = shadowMapOwner->field_224;
                local2.field_13C = shadowMapOwner->field_234;
                local2.field_140 = shadowMapOwner->field_208;
                local2.field_144 = shadowMapOwner->field_218;
                local2.field_148 = shadowMapOwner->field_228;
                local2.field_14C = shadowMapOwner->field_238;
                local2.field_150 = shadowMapOwner->field_20C;
                local2.field_154 = shadowMapOwner->field_21C;
                local2.field_158 = shadowMapOwner->field_22C;
                local2.field_15C = shadowMapOwner->field_23C;
                local2.field_160 = shadowMapOwner->field_210;
                local2.field_164 = shadowMapOwner->field_220;
                local2.field_168 = shadowMapOwner->field_230;
                local2.field_16C = shadowMapOwner->field_240;
                const float x_3C = shadowMapOwner->field_3C;
                const float x_40 = shadowMapOwner->field_40;
                local2.field_170 = shadowMapOwner->field_38;
                local2.field_174 = x_3C;
                local2.field_178 = x_40;
                const float x_394 = shadowMapOwner->field_394;
                const float x_398 = shadowMapOwner->field_398;
                const float x_39C = shadowMapOwner->field_39C;
                local2.field_180 = shadowMapOwner->field_390;
                local2.field_184 = x_394;
                local2.field_188 = x_398;
                local2.field_18C = x_39C;
                const s32 result2 = callVirtual<s32>(callVirtual<Object_59*>(shadowMapOwner, 2), 15);
                float x2 = float(result2);
                if (result2 < 0) x2 += 4.2949673e+09f;
                local2.field_1E0 = x2;
                const s32 result3 = callVirtual<s32>(callVirtual<Object_60*>(shadowMapOwner, 2), 16);
                float x3 = float(result3);
                if (result3 < 0) x3 += 4.2949673e+09f;
                local2.field_1E4 = x3;
                local2.field_1E8 = 1.0f / local2.field_1E0;
                local2.field_1EC = 1.0f / local2.field_1E4;
            }
        }
    }
    if (exe::Camera_GetContextDepthScale43C(transform)) {
        auto* contextDepthScale43C = exe::Camera_GetContextDepthScale43C(transform);
        local2.field_190 = contextDepthScale43C->field_0;
        local2.field_194 = contextDepthScale43C->field_4;
        local2.field_198 = contextDepthScale43C->field_8;
        local2.field_19C = contextDepthScale43C->field_C;
    }
    exe::D3D9Renderer_SetVertexShaderConstantsF(g_F8D394, 0, &shaderConstants, g_E13078);
    exe::D3D9Renderer_SetPixelShaderConstantsF(g_F8D394, 0, &shaderConstants, g_E13078);
}

// B650B0
Plane* Plane_Normalize(Plane* self) {
    const float length2 = exe::Vector3f_Length(self);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    self->vtable *= x;
    self->field_4 *= x;
    self->unit = x * self->unit;
    self->distance = x * self->distance;
    return self;
}

// B6E870
void Transform_SetWorldMatrix(Node* self, s32 arg1) {
    exe::Matrix_Copy4x4X87(&self->world, arg1);
    auto* sizeFromParent = self->sizeFromParent.get();
    if (sizeFromParent) callVirtual(sizeFromParent, 15);
    exe::Transform_DeriveLocalFromWorld(self);
    exe::Transform_InvalidateValidDescendants(self);
    callVirtual(self, 16 /* NotifyWorldChanged */);
    self->flags = 2;
}

// B7AA30
Object_54* LightEnvironment_GetMode3AmbientColor(LightEnvironment* self) {
    return &self->field_28;
}

// B84C90
Object_48* FogOwner_GetUnderwaterColor(FogOwner* self) {
    return &self->field_18;
}

// B84DB0
float FogOwner_LoadScalar84_X87(FogOwner* self) {
    return self->field_84;
}

// B85590
void DrawSection_SetInstanceCount(DrawSection* self, s32 arg1) {
    self->field_1C = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::TRIV_body_004121a0), "lanec_weapons", "TRIV_body", GAME_STDCALL(TRIV_body)},
    {EXE_ROW(fn::other::STL_CheckedBitIterator_CopyAdvance_0048F2E0), "lanec_weapons", "STL_CheckedBitIterator_CopyAdvance", GAME_MEMBER(STL_CheckedBitIterator_CopyAdvance)},
    {EXE_ROW(fn::script::removeFromArrowsCall), "lanec_weapons", "function_5A16F0", GAME_MEMBER(function_5A16F0)},
    {EXE_ROW(fn::planes::pathOfOrder), "lanec_weapons", "WeaponDirector_CommandPathCursor", GAME_MEMBER(WeaponDirector_CommandPathCursor)},
    {EXE_ROW(fn::unit::loadedTubes), "lanec_weapons", "Ship_CountLoadedTorpedoTubes", GAME_MEMBER(Ship_CountLoadedTorpedoTubes)},
    {EXE_ROW(fn::planes::BSP_ShipClass_TurnCircleRadiusAtThrottle), "lanec_weapons", "ShipClass_TurnCircleRadiusAtThrottle", GAME_MEMBER(ShipClass_TurnCircleRadiusAtThrottle)},
    {EXE_ROW(fn::weapons::Geometry_SegmentIntersectTriangle), "lanec_weapons", "Geometry_SegmentIntersectTriangle", GAME_REGISTERS(Geometry_SegmentIntersectTriangle)},
    {EXE_ROW(fn::weapons::function_8DD310), "lanec_weapons", "function_8DD310", GAME_MEMBER(function_8DD310)},
    {EXE_ROW(fn::weapons::Entity_AsShipOrNull), "lanec_weapons", "Entity_AsShipOrNull", GAME_MEMBER(Entity_AsShipOrNull)},
    {EXE_ROW(fn::weapons::torpedo_bot_target_size_00903420), "lanec_weapons", "torpedo_bot_target_size", GAME_MEMBER(torpedo_bot_target_size)},
    {EXE_ROW(fn::crew::nextTorpedoSpread), "lanec_weapons", "Unit_FlipTorpedoSpreadOffset", GAME_MEMBER(Unit_FlipTorpedoSpreadOffset)},
    {EXE_ROW(fn::ships::BSP_ShipAiPathPlan_RemainingLength), "lanec_weapons", "ShipAiPathPlan_RemainingLength", GAME_MEMBER(ShipAiPathPlan_RemainingLength)},
    {EXE_ROW(fn::ships::BSP_ShipAi_NeighbourPassBearing), "lanec_weapons", "ShipAi_NeighbourPassBearing", GAME_MEMBER(ShipAi_NeighbourPassBearing)},
    {s32(game::exe::fn::ships::BSP_ShipAi_HeadingTargetFinalPass), "lanec_weapons", "ShipAi_HeadingTargetFinalPass", enter_9DE5B0},
    {EXE_ROW(fn::ships::BSP_ShipAi_SyncStateToCurrentCommand), "lanec_weapons", "ShipAi_SyncStateToCurrentCommand", GAME_MEMBER(ShipAi_SyncStateToCurrentCommand)},
    {EXE_ROW(fn::ships::BSP_ShipAi_DriveOrderRing), "lanec_weapons", "ShipAi_DriveOrderRing", GAME_MEMBER(ShipAi_DriveOrderRing)},
    {EXE_ROW(fn::render::BSP_FoliageGroupManager_GetShaderTime), "lanec_weapons", "FoliageGroupManager_GetShaderTime", GAME_MEMBER(FoliageGroupManager_GetShaderTime)},
    {EXE_ROW(fn::shaderConstants::gatherAndUploadSystemPrefix), "lanec_weapons", "ShaderConstants_GatherAndUploadSystemPrefix", GAME_REGISTERS(ShaderConstants_GatherAndUploadSystemPrefix)},
    {EXE_ROW(fn::weapons::Plane_Normalize), "lanec_weapons", "Plane_Normalize", GAME_MEMBER(Plane_Normalize)},
    {EXE_ROW(fn::scene::setNodeWorldPlace), "lanec_weapons", "Transform_SetWorldMatrix", GAME_MEMBER(Transform_SetWorldMatrix)},
    {EXE_ROW(fn::render::BSP_LightEnvironment_GetMode3AmbientColor), "lanec_weapons", "LightEnvironment_GetMode3AmbientColor", GAME_MEMBER(LightEnvironment_GetMode3AmbientColor)},
    {EXE_ROW(fn::render::BSP_FogOwner_GetUnderwaterColor), "lanec_weapons", "FogOwner_GetUnderwaterColor", GAME_MEMBER(FogOwner_GetUnderwaterColor)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar84_X87), "lanec_weapons", "FogOwner_LoadScalar84_X87", GAME_MEMBER(FogOwner_LoadScalar84_X87)},
    {EXE_ROW(fn::render::BSP_DrawSection_SetInstanceCount), "lanec_weapons", "DrawSection_SetInstanceCount", GAME_MEMBER(DrawSection_SetInstanceCount)},
};
extern "C" const x32::Fn k3a_00AF0460 = GAME_MEMBER(FoliageGroupManager_GetShaderTime); extern "C" void k3_00AF0460(x32::Cpu& c) { k3a_00AF0460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004121A0 = GAME_STDCALL(TRIV_body); extern "C" void k3_004121A0(x32::Cpu& c) { k3a_004121A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048F2E0 = GAME_MEMBER(STL_CheckedBitIterator_CopyAdvance); extern "C" void k3_0048F2E0(x32::Cpu& c) { k3a_0048F2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A16F0 = GAME_MEMBER(function_5A16F0); extern "C" void k3_005A16F0(x32::Cpu& c) { k3a_005A16F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7AA30 = GAME_MEMBER(LightEnvironment_GetMode3AmbientColor); extern "C" void k3_00B7AA30(x32::Cpu& c) { k3a_00B7AA30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84C90 = GAME_MEMBER(FogOwner_GetUnderwaterColor); extern "C" void k3_00B84C90(x32::Cpu& c) { k3a_00B84C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84DB0 = GAME_MEMBER(FogOwner_LoadScalar84_X87); extern "C" void k3_00B84DB0(x32::Cpu& c) { k3a_00B84DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B85590 = GAME_MEMBER(DrawSection_SetInstanceCount); extern "C" void k3_00B85590(x32::Cpu& c) { k3a_00B85590(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
