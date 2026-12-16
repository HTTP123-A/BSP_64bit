// xsharedb922e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedb922e0_calls.h"

namespace game::xsharedb922e0 {
namespace {
// B922E0
s32 function_B922E0() {
    return g_109042C;
}

// B93180
ResourceItem* function_B93180(ResourceItem* self, u32 arg1) {
    self->table = kTable_ResourceInterface;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B931D0
s32 ReadNativeMeshResourceType() {
    return g_1090468;
}

// B93280
ResourceItem* function_B93280(ResourceItem* self, u32 arg1) {
    self->table = kTable_ResourceInterface;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B93660
ResourceItem* function_B93660(ResourceItem* self, u32 arg1) {
    self->table = kTable_ResourceInterface;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B94E90
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
// to polish: 12 places without a name
void OceanFft32_Rows(OceanFft32* self) {
    auto* object = &self->field_4;
    const s32 value = s32(addressOf(self) - addressOf(object));
    s32 value2 = 0;
    s32 value3 = 0;
    do {
        if (value2 < value3) {
            const float x = at<float>(object, value);
            at<float>(object, value) = at<float>(self, value3 * 8);
            at<float>(self, value3 * 8) = x;
            const float x2 = part<float>(object->items_0, 0);
            part<float>(object->items_0, 0) = at<float>(&self->field_4, value3 * 8);
            at<float>(&self->field_4, value3 * 8) = x2;
        }
        s32 value4{};
        if (value3 < 16) {
            value4 = 16;
        }
        else {
            value4 = 16;
            do {
                value3 -= value4;
                value4 = value4 >> 1;
            } while (value4 <= value3);
        }
        ++value2;
        value3 += value4;
        object = advance(object, 8);
    } while (value2 < 31);
    void* p = &self->field_100;
    float x3 = -1.0f;
    s32 value5 = 1;
    float x4 = 0.0f;
    s32 value6 = 5;
    float x_0{};
    float x5{};
    float x_02{};
    s32 value7{};
    s32 value8{};
    Object_4* object2{};
    OceanFft32* oceanFft32{};
    float x6{};
    Object_4* object3{};
    float x7{};
    for (;;) {
        const s32 value9 = value5 * 2;
        if (value5 > 0) {
            auto* object4 = &self->field_4;
            auto* object5 = as<Object_4>(advance(object4, value5 * 8));
            const s32 value10 = s32(addressOf(object4) - addressOf(self));
            auto* oceanFft322 = self;
            float x8 = 1.0f;
            float x9 = 0.0f;
            for (;;) {
                object2 = advance(object5, value);
                value8 = value9 * 8;
                object3 = object5;
                for (oceanFft32 = oceanFft322; addressOf(oceanFft32) < addressOf(p); oceanFft32 = advance(oceanFft32, value8)) {
                    x_0 = object2->field_0;
                    x_02 = object3->field_0;
                    x7 = x_0 * x8 - x_02 * x9;
                    object2->field_0 = oceanFft32->field_0 - x7;
                    object2 = advance(object2, value8);
                    x5 = x_0 * x9 + x_02 * x8;
                    object3->field_0 = at<float>(oceanFft32, value10) - x5;
                    object3 = advance(object3, value8);
                    oceanFft32->field_0 = x7 + oceanFft32->field_0;
                    at<float>(oceanFft32, value10) = x5 + at<float>(oceanFft32, value10);
                }
                oceanFft322 = advance(oceanFft322, 8);
                object5 = advance(object5, 8);
                value7 = value5 - 1;
                x6 = x8 * x4 + x9 * x3;
                x8 = x8 * x3 - x9 * x4;
                if (value5 == 1) break;
                x9 = x6;
                value5 = value7;
            }
        }
        x4 = std::sqrt((1.0f - x3) * 0.5f);
        const s32 value11 = value6 - 1;
        x3 = std::sqrt((x3 + 1.0f) * 0.5f);
        if (value6 == 1) return;
        value5 = value9;
        value6 = value11;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_B922E0), "lanec_shared", "function_B922E0", GAME_STDCALL(function_B922E0)},
    {EXE_ROW(fn::shared::function_B93180), "lanec_shared", "function_B93180", GAME_MEMBER(function_B93180)},
    {EXE_ROW(fn::shared::ReadNativeMeshResourceType), "lanec_shared", "ReadNativeMeshResourceType", GAME_STDCALL(ReadNativeMeshResourceType)},
    {EXE_ROW(fn::shared::function_B93280), "lanec_shared", "function_B93280", GAME_MEMBER(function_B93280)},
    {EXE_ROW(fn::shared::function_B93660), "lanec_shared", "function_B93660", GAME_MEMBER(function_B93660)},
    {EXE_ROW(fn::shared::OceanFft32_Rows), "lanec_shared", "OceanFft32_Rows", GAME_MEMBER(OceanFft32_Rows)},
};
const bool installed = install(rows);
}  // namespace
}
