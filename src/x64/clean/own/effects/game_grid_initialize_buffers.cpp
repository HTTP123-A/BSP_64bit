// by hand: fix_network, 15.12.2026; the judge: proven
#include "game_grid_initialize_buffers_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_game_grid_initialize_buffers {
namespace {
// 70B330
// to polish: long
void GameGrid_InitializeBuffers(GameGrid* self, Object_2* object) {
    auto* gameGrid = advance(self, 60);
    exe::GameGrid_CopyDescriptor(gameGrid, object);
    const s32 value = object->field_4 * object->field_0;
    self->field_4 = value;
    self->field_8.address = addressOf(exe::operator_new((highProductUnsigned(u32(value), 12u) != 0u ? -1 : 0) | value * 12));
    const s32 value_4 = self->field_4;
    self->field_C = addressOf(exe::operator_new((highProductUnsigned(u32(value_4), 12u) != 0u ? -1 : 0) | value_4 * 12));
    const s32 value_42 = self->field_4;
    self->field_10 = addressOf(exe::operator_new((highProductUnsigned(u32(value_42), 12u) != 0u ? -1 : 0) | value_42 * 12));
    const s32 value_43 = self->field_4;
    self->field_14 = addressOf(exe::operator_new((highProductUnsigned(u32(value_43), 12u) != 0u ? -1 : 0) | value_43 * 12));
    const s32 value_44 = self->field_4;
    self->field_18 = addressOf(exe::operator_new((highProductUnsigned(u32(value_44), 12u) != 0u ? -1 : 0) | value_44 * 12));
    const s32 value_45 = self->field_4;
    self->field_1C = addressOf(exe::operator_new((highProductUnsigned(u32(value_45), 12u) != 0u ? -1 : 0) | value_45 * 12));
    const s32 value_40 = self->field_40;
    const s32 value_0 = gameGrid->field_0;
    self->field_60 = self->field_48 / float(value_40 - 1);
    self->field_5C = self->field_44 / float(value_0 - 1);
    s32 value2{};
    if (value_40 <= 0) {
        value2 = 0;
    }
    else {
        s32 value3 = 0;
        s32 value4 = 0;
        Vec3* p{};
        Vec3* p2{};
        float x{};
        float x2{};
        for (;;) {
            const float x3 = float(value3);
            s32 value5 = 0;
            s32 value6 = 0;
            while (value6 < gameGrid->field_0) {
                x = float(value5) * self->field_5C;
                x2 = x3 * self->field_60;
                p2 = as<Vec3>(advance(self->field_8.get(), (gameGrid->field_0 * value4 + value6) * 12));
                --value5;
                p2->x = 0.0f;
                p2->y = x2;
                p2->z = x;
                p = pointer<Vec3>(self->field_10 + (gameGrid->field_0 * value4 + value6) * 12);
                ++value6;
                p->x = 0.0f;
                p->y = 0.0f;
                p->z = 0.0f;
            }
            const float x4 = -self->field_44 * 0.1f * std::sin(float(value4) * 3.1415927f / float(self->field_40));
            value2 = value4 + 1;
            --value3;
            at<float>(self->field_8, gameGrid->field_0 * value4 * 12 + 8) = x4;
            if (value2 >= self->field_40) break;
            value4 = value2;
        }
    }
    exe::GameGrid_CalculateNormals(self);
    String string{};
    string.construct(pointer<char>(game::exe::var::text::gunvc_mvfm));
    auto* result = callVirtual<Object_5*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    const s32 value_46 = self->field_4;
    const s32 value7 = (self->field_40 * 4 - 4) * (gameGrid->field_0 - 1);
    self->field_80 = value7;
    auto* child_78 = self->field_78.get();
    auto* object_7 = g_F8D394.get();
    if (child_78) {
        letGo(child_78);
        self->field_78.address = 0;
    }
    self->field_78.address = addressOf(callVirtual<Object_6*>(object_7, 23, {value_46 * 2, 4096, result}));
    auto* child_7C = self->field_7C.get();
    if (child_7C) {
        letGo(child_7C);
        self->field_7C.address = 0;
    }
    auto* result2 = callVirtual<Object_8*>(object_7, 24, {self->field_80 * 3, 1, 101});
    self->field_7C.address = addressOf(result2);
    auto* result3 = callVirtual<Object_9*>(result2, 3, {0, 0, 0});
    s32 value8 = 0;
    Object_13* object2{};
    Object_10* object3{};
    Object_12* object4{};
    Object_11* object5{};
    s32 i{};
    s32 value9{};
    for (s32 j = 0; j < self->field_40 - 1; ++j) {
        for (i = 0; i < gameGrid->field_0 - 1; ++i) {
            value9 = u16(value8);
            result3->field_0 = u16(value9);
            object3 = as<Object_10>(result3->items_2);
            object3->field_0 = u16(value9 + 1);
            object3->field_2.field_0 = u16(u16(part<u16>(gameGrid->field_0, 0) + u16(value9)) + 1);
            object5 = &object3->field_2;
            object5->field_2 = u16(value9);
            object4 = &object5->field_4;
            object4->field_0 = u16(u16(part<u16>(gameGrid->field_0, 0) + u16(value9)) + 1);
            object2 = &object4->field_2;
            object2->field_0 = u16(part<u16>(gameGrid->field_0, 0) + u16(value9));
            result3 = as<Object_9>(advance(object2, 2));
            value8 = u16(value8 + 1);
        }
        value8 = u16(value8 + 1);
    }
    s32 value10{};
    if (self->field_40 - 1 <= 0) {
        value10 = 0;
    }
    else {
        s32 value11 = value_46;
        value10 = 0;
        s32 value12{};
        Object_14* object6{};
        Object_15* object7{};
        Object_16* object8{};
        s32 k{};
        do {
            for (k = 0; k < gameGrid->field_0 - 1; ++k) {
                value12 = u16(value11);
                result3->field_0 = u16(value12);
                part<u16>(result3->items_2, 0) = u16(u16(part<u16>(self->field_40, 0) + u16(value12)) + 1);
                object8 = as<Object_16>(advance(result3, 4));
                object8->field_0 = u16(value12 + 1);
                part<u16>(object8->items_2, 0) = u16(value12);
                object6 = as<Object_14>(object8->items_2);
                object6->field_2 = u16(part<u16>(gameGrid->field_0, 0) + u16(value12));
                object7 = &object6->field_4;
                object7->field_0 = u16(u16(part<u16>(gameGrid->field_0, 0) + u16(value12)) + 1);
                result3 = as<Object_9>(advance(object7, 2));
                value11 = u16(value11 + 1);
            }
            ++value10;
            value11 = u16(value11 + 1);
        } while (value10 < self->field_40 - 1);
    }
    callVirtual(self->field_7C.get(), 4);
    callVirtual(self->field_78.get(), 4, {0, 0, 0});
    const float x5 = 1.0f - 0.0f;
    for (s32 m = 0; m < value_46; ++m) {
        const s32 value_402 = self->field_40;
        auto* child_782 = self->field_78.get();
        const float x6 = float(-(m % value_402)) * self->field_5C;
        const float x7 = float(-(m / value_402)) * self->field_60;
        Vec3* p3 = pointer<Vec3>(child_782->field_C * m + child_782->field_10 + child_782->field_8);
        p3->y = x7;
        p3->x = 0.0f;
        p3->z = x6;
        auto* child_783 = self->field_78.get();
        const s32 value15 = m + value_46;
        Vec3* p4 = pointer<Vec3>(child_783->field_C * value15 + child_783->field_10 + child_783->field_8);
        p4->y = x7;
        p4->x = 0.0f;
        p4->z = x6;
        const s32 value_02 = gameGrid->field_0;
        const float x_64 = self->field_64;
        const float x8 = (float(m % value_02) / float(value_02 - 1) - 0.0f) * (self->field_6C - x_64) / x5 + x_64;
        auto* child_784 = self->field_78.get();
        const float x_68 = self->field_68;
        const float x9 = (float(m / value_02) / float(self->field_40 - 1) - 0.0f) * (self->field_70 - x_68) / x5 + x_68;
        Object_17* object9 = pointer<Object_17>(child_784->field_C * m + child_784->field_28 + child_784->field_8);
        object9->field_0 = x8;
        object9->field_4 = x9;
        auto* child_785 = self->field_78.get();
        const s32 value_34 = child_785->field_34;
        if (value_34 < 0) {
            const s32 value16 = child_785->field_C * m + child_785->field_8;
            at<float>(child_785->field_38, value16) = 1.0f;
            at<float>(child_785->field_3C, value16) = 1.0f;
            at<float>(child_785->field_40, value16) = 1.0f;
            at<float>(child_785->field_44, value16) = 1.0f;
        }
        else {
            at<s32>(pointer<u8>(child_785->field_C * m), child_785->field_8 + value_34) = -1;        // white
        }
        auto* child_786 = self->field_78.get();
        Object_22* object10 = pointer<Object_22>(child_786->field_C * value15 + child_786->field_28 + child_786->field_8);
        object10->field_0 = x8;
        object10->field_4 = x9;
        auto* child_787 = self->field_78.get();
        const s32 value_342 = child_787->field_34;
        if (value_342 < 0) {
            const s32 value17 = child_787->field_C * value15 + child_787->field_8;
            at<float>(child_787->field_38, value17) = 1.0f;
            at<float>(child_787->field_3C, value17) = 1.0f;
            at<float>(child_787->field_40, value17) = 1.0f;
            at<float>(child_787->field_44, value17) = 1.0f;
        }
        else {
            at<s32>(pointer<u8>(child_787->field_C * value15), child_787->field_8 + value_342) = -1;        // white
        }
    }
    callVirtual(self->field_78.get(), 5);
    letGo(result);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_GameGrid_InitializeBuffers), "effects_game_grid_initialize_buffers", "GameGrid_InitializeBuffers", GAME_MEMBER(GameGrid_InitializeBuffers)},
};
extern "C" const x32::Fn k3a_0070B330 = GAME_MEMBER(GameGrid_InitializeBuffers); extern "C" void k3_0070B330(x32::Cpu& c) { k3a_0070B330(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
