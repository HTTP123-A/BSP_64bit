// xships9eb4d1e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9eb4d1e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships9eb4d1e {
namespace {
// 9FE120
u8 Entity_IsShip(Entity* self) {
    return u8(callVirtual<s32>(self, 23 /* IsKindOf */, {6}));
}

// C31EA0
s32 function_C31EA0(Object_2* self) {
    return self->field_6C;
}

// C31F20
Object_4* function_C31F20(Object_3* self, Object_4* object) {
    auto* child_4 = self->field_4.get();
    auto* object2 = as<Object_6>(&child_4->field_C);
    object->field_0 = child_4->field_C;
    const s32 value_8 = object2->field_8;
    object->field_4 = object2->field_4;
    object->field_8 = value_8;
    return object;
}

// C32050
void function_C32050(Object_7* self, Object_8* object) {
    auto* child_4 = self->field_4.get();
    child_4->field_38.field_0 = object->field_0;
    auto* object2 = &child_4->field_38;
    object2->field_4 = object->field_4;
    object2->field_8 = object->field_8;
    self->field_50 &= 0xFFFFFFEDu;
}

// C32510
// to polish: 15 places without a name
void DYN_ConvexHull_CompactVertices(s32 extra, s32* to, float* to2, Object_11* object, s32* to3, s32 arg4) {
    auto* new_ = exe::operator_new((highProductUnsigned(u32(extra), 4u) != 0u ? -1 : 0) | extra * 4);
    std::memset(new_, 0, u32(extra * 4));
    *to = 0;
    u32 i{};
    if (arg4 < 4) {
        i = 0u;
    }
    else {
        s32 value = (u32(arg4 - 4) >> 2) + 1;
        auto* object2 = as<Object_12>(to3 + 2);
        i = value * 4;
        for (;;) {
            const s32 value2 = at<s32>(object2, -8);
            const s32 new_2 = new_[value2];
            if (new_2 == 0) {
                const s32 to4 = *to;
                auto* p = as<Vec3>(advance(to2, value2 * 12));
                at<s32>(object2, -8) = to4;
                auto* p2 = as<Vec3>(advance(object, to4 * 12));
                p2->x = p->x;
                p2->y = p->y;
                p2->z = p->z;
                const s32 value3 = to4 + 1;
                *to = value3;
                new_[value2] = value3;
            }
            else {
                at<s32>(object2, -8) = new_2 - 1;
            }
            const s32 value4 = at<s32>(object2, -4);
            const s32 new_3 = new_[value4];
            if (new_3 == 0) {
                const s32 to5 = *to;
                auto* p3 = as<Vec3>(advance(to2, value4 * 12));
                at<s32>(object2, -4) = to5;
                auto* p4 = as<Vec3>(advance(object, to5 * 12));
                p4->x = p3->x;
                p4->y = p3->y;
                p4->z = p3->z;
                const s32 value5 = to5 + 1;
                *to = value5;
                new_[value4] = value5;
            }
            else {
                at<s32>(object2, -4) = new_3 - 1;
            }
            const s32 value_0 = object2->field_0;
            const s32 new_4 = new_[value_0];
            if (new_4 == 0) {
                const s32 to6 = *to;
                object2->field_0 = to6;
                const s32 value6 = value_0 * 3;
                auto* p5 = as<Vec3>(to2 + value6);
                const s32 value7 = to6 * 3;
                at<float>(object, value7 * 4) = to2[value6];
                auto* p6 = as<Vec3>(object + value7);
                const s32 value8 = to6 + 1;
                p6->y = p5->y;
                *to = value8;
                p6->z = p5->z;
                new_[value_0] = value8;
            }
            else {
                object2->field_0 = new_4 - 1;
            }
            const s32 value_4 = object2->field_4;
            const s32 new_5 = new_[value_4];
            if (new_5 == 0) {
                const s32 to7 = *to;
                object2->field_4 = to7;
                const s32 value9 = value_4 * 3;
                auto* p7 = as<Vec3>(to2 + value9);
                auto* p8 = as<Vec3>(advance(object, to7 * 12));
                p8->x = to2[value9];
                const s32 value10 = to7 + 1;
                p8->y = p7->y;
                *to = value10;
                p8->z = p7->z;
                new_[value_4] = value10;
            }
            else {
                object2->field_4 = new_5 - 1;
            }
            object2 = advance(object2, 16);
            const s32 value11 = value - 1;
            if (value == 1) break;
            value = value11;
        }
    }
    for (; i < u32(arg4); ++i) {
        const s32 to32 = to3[i];
        const s32 new_6 = new_[to32];
        if (new_6 == 0) {
            const s32 to8 = *to;
            to3[i] = to8;
            const s32 value12 = to32 * 3;
            auto* p9 = as<Vec3>(to2 + value12);
            auto* p10 = as<Vec3>(advance(object, to8 * 12));
            p10->x = to2[value12];
            const s32 value13 = to8 + 1;
            p10->y = p9->y;
            *to = value13;
            p10->z = p9->z;
            new_[to32] = value13;
        }
        else {
            to3[i] = new_6 - 1;
        }
    }
    exe::free(new_);
}

// ---- functions whose arguments come in registers
void enter_C32510(Cpu& c) { enterPrivate(c, 4, [&] { return DYN_ConvexHull_CompactVertices(incoming<s32>(c.eax), incoming<s32*>(c.esi), incomingArgument<float*>(c, 0), incomingArgument<Object_11*>(c, 1), incomingArgument<s32*>(c, 2), incomingArgument<s32>(c, 3)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::Entity_IsShip), "auto_ships", "Entity_IsShip", GAME_MEMBER(Entity_IsShip)},
    {EXE_ROW(fn::ships::function_C31EA0), "auto_ships", "function_C31EA0", GAME_MEMBER(function_C31EA0)},
    {EXE_ROW(fn::ships::fn_C31F20), "auto_ships", "function_C31F20", GAME_MEMBER(function_C31F20)},
    {EXE_ROW(fn::ships::fn_C32050), "auto_ships", "function_C32050", GAME_MEMBER(function_C32050)},
    {s32(game::exe::fn::ships::DYN_ConvexHull_CompactVertices_00C32510), "auto_ships", "DYN_ConvexHull_CompactVertices", enter_C32510},
};
extern "C" const x32::Fn k3a_00C31F20 = GAME_MEMBER(function_C31F20); extern "C" void k3_00C31F20(x32::Cpu& c) { k3a_00C31F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C32050 = GAME_MEMBER(function_C32050); extern "C" void k3_00C32050(x32::Cpu& c) { k3a_00C32050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
