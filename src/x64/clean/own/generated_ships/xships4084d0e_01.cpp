// xships4084d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4084d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4084d0e {
namespace {
// 4084D0
Object_1* Mit_PoolAllocator_36_128_PageConstruct(Object_1* page, s32 pageIndex) {
    page->field_1500 = 128;
    auto* object = &page->field_24;
    auto* object2 = as<Object_3>(page->items_1400);
    s32 value = 0;
    for (;;) {
        object2->field_0 = u16(127 - value);
        object->field_0 = pageIndex;
        ++value;
        object2 = advance(object2, 2);
        object = advance(object, 40);
        if (value >= 128) return page;
    }
}

// 40EF40
// to polish: 25 places without a name, block left with break
s32 DYN_ConvexHull_FilteredSupportVertex(s32 extra, Vec3* to, s32 arg1, s32* to2) {
    s32 value{};
    s32 value2{};
    if (arg1 < 4) {
        value = 0;
        value2 = -1;
    }
    else {
        Object_4* object = pointer<Object_4>(*to2 + 8);
        const s32 value3 = -8 - extra;
        const s32 value4 = 4 - extra;
        const s32 value5 = 16 - extra;
        const s32 value6 = -20 - extra;
        Object_5* object2 = pointer<Object_5>(extra + 20);
        value2 = -1;
        auto* object3 = pointer<Object_6>(u32(-12));
        value = 0;
        float y{};
        float x{};
        float x2{};
        float x3{};
        float y2{};
        float z{};
        float x4{};
        float x5{};
        float x6{};
        float z2{};
        float y3{};
        float x7{};
        float x8{};
        float x9{};
        float z3{};
        float y4{};
        float x10{};
        float x11{};
        float x12{};
        float z4{};
        do {
            do {
                if (at<s32>(object, -8) != 0) {
                    if (value2 != -1) {
                        x2 = to->x;
                        y2 = to->y;
                        z2 = to->z;
                        x9 = at<float>(object2, -12) * z2 + at<float>(object2, -16) * y2 + at<float>(object2, -20) * x2;
                        x5 = x2 * at<float>(object3, extra) + y2 * at<float>(object3, extra + 4) + z2 * at<float>(object3, extra + 8);
                        if (!(x9 > x5)) break;
                    }
                    object3 = as<Object_6>(&object2->items_0[value6]);
                    value2 = value;
                }
            } while (false);
            do {
                if (at<s32>(object, -4) != 0) {
                    if (value2 != -1) {
                        x4 = to->x;
                        y3 = to->y;
                        z3 = to->z;
                        x11 = part<float>(object2->items_0, 0) * z3 + at<float>(object2, -4) * y3 + at<float>(object2, -8) * x4;
                        x7 = x4 * at<float>(object3, extra) + y3 * at<float>(object3, extra + 4) + z3 * at<float>(object3, extra + 8);
                        if (!(x11 > x7)) break;
                    }
                    value2 = value + 1;
                    object3 = as<Object_6>(&object2->items_0[value3]);
                }
            } while (false);
            do {
                if (object->field_0 != 0) {
                    if (value2 != -1) {
                        x8 = to->x;
                        y4 = to->y;
                        z4 = to->z;
                        x3 = part<float>(object2->items_0, 12) * z4 + part<float>(object2->items_0, 8) * y4 + part<float>(object2->items_0, 4) * x8;
                        x10 = x8 * at<float>(object3, extra) + y4 * at<float>(object3, extra + 4) + z4 * at<float>(object3, extra + 8);
                        if (!(x3 > x10)) break;
                    }
                    value2 = value + 2;
                    object3 = as<Object_6>(&object2->items_0[value4]);
                }
            } while (false);
            do {
                if (object->field_4 != 0) {
                    if (value2 != -1) {
                        x12 = to->x;
                        y = to->y;
                        z = to->z;
                        x6 = part<float>(object2->items_0, 24) * z + part<float>(object2->items_0, 20) * y + part<float>(object2->items_0, 16) * x12;
                        x = x12 * at<float>(object3, extra) + y * at<float>(object3, extra + 4) + z * at<float>(object3, extra + 8);
                        if (!(x6 > x)) break;
                    }
                    value2 = value + 3;
                    object3 = as<Object_6>(&object2->items_0[value5]);
                }
            } while (false);
            object = advance(object, 16);
            value += 4;
            object2 = advance(object2, 48);
        } while (value < arg1 - 3);
    }
    if (value < arg1) {
        Object_7* object4 = pointer<Object_7>(*to2 + value * 4);
        Object_8* object5 = pointer<Object_8>(extra + value * 12 + 8);
        Object_9* object6 = pointer<Object_9>(value2 * 12);
        const s32 value7 = -8 - extra;
        float x13{};
        float z5{};
        float x14{};
        float x15{};
        float y5{};
        do {
            do {
                if (object4->field_0 != 0) {
                    if (value2 != -1) {
                        y5 = to->y;
                        x14 = to->x;
                        z5 = to->z;
                        x13 = at<float>(object5, -8) * x14 + at<float>(object5, -4) * y5 + z5 * part<float>(object5->items_0, 0);
                        x15 = x14 * at<float>(object6, extra) + y5 * at<float>(object6, extra + 4) + z5 * at<float>(object6, extra + 8);
                        if (!(x13 > x15)) break;
                    }
                    object6 = as<Object_9>(&object5->items_0[value7]);
                    value2 = value;
                }
            } while (false);
            object4 = advance(object4, 4);
            ++value;
            object5 = advance(object5, 12);
        } while (value < arg1);
    }
    return value2;
}

// 420750
bool function_420750(Object_10* self, u32 arg1) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (arg1 == 0u) return false;
    if (arg1 > 0x3FFFFFFFu) exe::function_41FCF0();
    const s32 allocate2 = exe::STL_FloatVector_Allocate(arg1);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(arg1 * 4);
    return true;
}

// 42A9D0
s32 ShipCamera_OnObservedReleased(ShipCamera* self, s32 arg1) {
    if (arg1 == self->field_39C) self->field_39C = 0;
    return arg1;
}

// 42C5A0
void ShipCamera_FocusPoint(ShipCamera* self, float x, float y, float z, float a3, float a4, float a5, float a6) {
    self->field_3D8 = 0;
    self->field_3C8 = x;
    self->field_3CC = y;
    self->field_3D0 = z;
    self->field_3D4 = a4;
    self->field_3DC = a3;
    self->field_3E0 = a5;
    self->field_3E4 = a6;
}

// 42CB70
void SubmarineCamera_SelectMode(SubmarineCamera* self, s32 extra, s32 arg1) {
    if (u8(arg1) != 0) {
        self->field_40C = 2;
        return;
    }
    auto* entityPose_3AC = self->entityPose_3AC.get();
    if (entityPose_3AC) {
        if (entityPose_3AC->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_3AC, extra);
        if (!(-8.0f > entityPose_3AC->field_100)) {
            self->field_40C = 0;
            self->field_404 = 1;
            return;
        }
        self->field_40C = 1;
        self->field_404 = 1;
    }
}

// ---- functions whose arguments come in registers
void enter_4084D0(Cpu& c) { enterPrivate(c, 0, [&] { return Mit_PoolAllocator_36_128_PageConstruct(incoming<Object_1*>(c.eax), incoming<s32>(c.edi)); }); }
void enter_40EF40(Cpu& c) { enterPrivate(c, 2, [&] { return DYN_ConvexHull_FilteredSupportVertex(incoming<s32>(c.edx), incoming<Vec3*>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32*>(c, 1)); }); }
void enter_42CB70(Cpu& c) { enterPrivate(c, 1, [&] { return SubmarineCamera_SelectMode(incoming<SubmarineCamera*>(c.ecx), incoming<s32>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Mit_PoolAllocator_36_128_PageConstruct_004084D0), "auto_ships", "Mit_PoolAllocator_36_128_PageConstruct", enter_4084D0},
    {s32(game::exe::fn::render::DYN_ConvexHull_FilteredSupportVertex_0040EF40), "auto_ships", "DYN_ConvexHull_FilteredSupportVertex", enter_40EF40},
    {EXE_ROW(fn::ships::fn_420750), "auto_ships", "function_420750", GAME_MEMBER(function_420750)},
    {EXE_ROW(fn::ships::ShipCamera_OnObservedReleased), "auto_ships", "ShipCamera_OnObservedReleased", GAME_MEMBER(ShipCamera_OnObservedReleased)},
    {EXE_ROW(fn::ships::ShipCamera_FocusPoint), "auto_ships", "ShipCamera_FocusPoint", GAME_MEMBER(ShipCamera_FocusPoint)},
    {s32(game::exe::fn::ships::BSP_SubmarineCamera_SelectMode), "auto_ships", "SubmarineCamera_SelectMode", enter_42CB70},
};
extern "C" const x32::Fn k3a_00420750 = GAME_MEMBER(function_420750); extern "C" void k3_00420750(x32::Cpu& c) { k3a_00420750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0042CB70 = &::game::xships4084d0e::enter_42CB70; extern "C" void k3_0042CB70(x32::Cpu& c) { k3a_0042CB70(c); }   // K3 direct target (batch 6: adapter of this module)
