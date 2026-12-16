// xphysics4062f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysics4062f0_calls.h"
#include "../auto/plain_support.h"

namespace game::xphysics4062f0 {
namespace {
// 4062F0
BoxShape_Dyn* function_4062F0(BoxShape_Dyn* self, u32 arg1) {
    self->field_0 = kTable_Shape_Dyn;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 406510
bool DYN_GeneralConvex_SimplexEdgeRegion(DYN* self, s32 extra, s32 extra2, s32 extra3) {
    const s32 value = extra2 * 3;
    auto* object = as<Object_5>(advance(&self->items_0[value], 8));
    const s32 value2 = extra * 3;
    auto* object2 = as<Object_5>(advance(&self->items_0[value2], 8));
    const double value3 = (at<double>(&self->items_0, value * 8 + 8) - at<double>(&self->items_0, value2 * 8 + 8)) * (object2->field_0 - self->field_70);
    const double value4 = (object2->field_10 - self->field_80) * (object->field_10 - object2->field_10);
    const double value5 = value3 + (object->field_8 - object2->field_8) * (object2->field_8 - self->field_78) + value4;
    if (0.0 >= value5) {
        const double value6 = (object2->field_0 - object->field_0) * (object->field_0 - self->field_70);
        const double value7 = (object->field_10 - self->field_80) * (object2->field_10 - object->field_10);
        const double value8 = value6 + (object2->field_8 - object->field_8) * (object->field_8 - self->field_78) + value7;
        if (0.0 >= value8) {
            const s32 value9 = extra3 * 3;
            auto* object3 = as<Object_5>(advance(&self->items_0[value9], 8));
            const double value10 = at<double>(&self->items_0, value9 * 8 + 8) - object2->field_0;
            const double value11 = object3->field_8 - object2->field_8;
            const double value12 = object3->field_10 - object2->field_10;
            const double value13 = object->field_0 - object2->field_0;
            const double value14 = object->field_8 - object2->field_8;
            const double value15 = object->field_10 - object2->field_10;
            const double value16 = value14 * value12 - value15 * value11;
            const double value17 = value15 * value10 - value12 * value13;
            const double value18 = value13 * value11 - value10 * value14;
            const double value19 = object->field_0 - object2->field_0;
            const double value20 = object->field_8 - object2->field_8;
            const double value21 = object->field_10 - object2->field_10;
            const double value22 = (value20 * value18 - value21 * value17) * (object2->field_0 - self->field_70);
            const double value23 = (value19 * value17 - value16 * value20) * (object2->field_10 - self->field_80);
            const double value24 = value22 + (value21 * value16 - value18 * value19) * (object2->field_8 - self->field_78) + value23;
            if (0.0 > value24) {
                at<double>(&self->items_0[1], 0) = object2->field_0;
                self->field_10.field_0 = object2->field_8;
                self->field_10.field_8 = object2->field_10;
                self->field_20 = object->field_0;
                self->field_28 = object->field_8;
                self->field_30 = object->field_10;
                self->field_68 = 2;
                const double value25 = at<double>(&self->items_0[1], 0) - self->field_20;
                const double value26 = self->field_10.field_0 - self->field_28;
                const double value27 = self->field_10.field_8 - self->field_30;
                const double value28 = at<double>(&self->items_0[1], 0) - self->field_70;
                const double value29 = self->field_10.field_0 - self->field_78;
                const double value30 = self->field_10.field_8 - self->field_80;
                const double value31 = self->field_20 - at<double>(&self->items_0[1], 0);
                const double value32 = self->field_28 - self->field_10.field_0;
                const double value33 = self->field_30 - self->field_10.field_8;
                const double value34 = value32 * value30 - value33 * value29;
                const double value35 = value33 * value28 - value30 * value31;
                const double value36 = value29 * value31 - value28 * value32;
                self->field_88 = value35 * value27 - value36 * value26;
                self->field_90 = value36 * value25 - value27 * value34;
                self->field_98 = value26 * value34 - value25 * value35;
                return true;
            }
        }
    }
    return false;
}

// 407BB0
// to polish: 7 places without a name
s32 Mit_0IA_0BE_cPoolAllocator_vslot0(cPoolAllocator__0BE__0IA* self) {
    u32 value = 0u;
    s32 value2{};
    while (value < self->field_2C) {
        Object_8* object = pointer<Object_8>(at<s32>(self->field_28, s32(value) * 4));
        if (object->field_D00 == 128) {
            exe::free(object);
            auto* child_28 = self->field_28.get();
            at<s32>(child_28, s32(value) * 4) = at<s32>(child_28, s32(self->field_2C) * 4 + -4);
            --self->field_2C;
            if (value < self->field_2C) {
                Object_9* object2 = pointer<Object_9>(at<s32>(self->field_28, s32(value) * 4) + 20);
                s32 value3 = 128;
                for (;;) {
                    object2->field_0 = value;
                    object2 = advance(object2, 24);
                    value2 = value3 - 1;
                    if (value3 == 1) break;
                    value3 = value2;
                }
            }
            --value;
        }
        ++value;
    }
    self->field_34 = -1;
    if (self->field_2C == 0u) return 0;
    auto* child_282 = self->field_28.get();
    s32 value4 = 0;
    for (;;) {
        if (child_282->items_0[0]->field_D00 != 0) {
            self->field_34 = value4;
            return value4;
        }
        ++value4;
        child_282 = advance(child_282, 4);
        if (u32(value4) >= self->field_2C) return value4;
    }
}

// 408FD0
// to polish: 2 places without a name
void DYN_VectorOfVectors_Destroy(Object_10* object) {
    if (object->field_0) {
        const s32 value = 0;
        for (u32 i = 0u; i < object->field_4; ++i) {
            const s32 value2 = at<s32>(object->field_0, s32(i) * 12);
            if (value2 != 0) exe::free_BF6989(value2);
        }
        exe::free_BF6989(object->field_0);
    }
}

// 4095D0
Object_13* DYN_MotionPool_Allocate(Object_12* object) {
    if (!object->field_C) {
        auto* malloc = exe::malloc(0x30d40);
        auto* object2 = as<Object_14>(&malloc->field_C4);
        s32 value = 999;
        s32 value2{};
        for (;;) {
            object2->field_0.address = addressOf(&object2->field_4);
            object2 = advance(object2, 200);
            value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
        malloc->field_30D3C = value2;
        const u32 value_8 = object->field_8;
        object->field_C.address = addressOf(malloc);
        if (object->field_4 == value_8) {
            const u32 value3 = value_8 * 2 + 2;
            object->field_8 = value3;
            auto* new_ = exe::operator_new(value3 * 4);
            auto* p = new_;
            for (u32 i = 0u; i < object->field_4; ++i) {
                if (p) p[i] = object->field_0.get()[i];
            }
            auto* child_0 = object->field_0.get();
            if (child_0) exe::free_BF6989(child_0);
            object->field_0.address = addressOf(new_);
        }
        auto* p2 = as<Ref<Object_13>>(object->field_0.get() + s32(object->field_4));
        if (p2) (*p2).address = addressOf(malloc);
        ++object->field_4;
    }
    auto* child_C = object->field_C.get();
    auto* child_C4 = child_C->field_C4.get();
    ++object->field_D8.field_C8;
    object->field_C.address = addressOf(child_C4);
    child_C->field_C4.address = addressOf(&object->field_D8);
    child_C->field_C0.address = object->field_D8.field_C0.address;
    object->field_D8.field_C0->field_C4.address = addressOf(child_C);
    object->field_D8.field_C0.address = addressOf(child_C);
    return child_C;
}

// 409960
// to polish: 9 places without a name
void DYN_Vector24_Resize(u32 extra, Object_15* object) {
    if (extra > object->field_4) {
        if (extra > object->field_8) {
            object->field_8 = extra;
            const s32 new_ = addressOf(exe::operator_new(extra * 24));
            Object_16* object2 = pointer<Object_16>(new_ + 8);
            const s32 value = -8 - new_;
            for (u32 i = 0u; i < object->field_4; ++i) {
                if (advance(object2, s32(i) * 24) != pointer<Object_16>(0x8)) {
                    auto* object3 = as<Object_17>(advance(object2, s32(i) * 24 + value + object->field_0));
                    at<s32>(object2, s32(i) * 24 + -8) = kTable_Task_Dyn;
                    at<s32>(object2, s32(i) * 24 + -4) = object3->field_4;
                    at<s32>(object2, s32(i) * 24 + -8) = kText_P8;
                    at<s32>(object2, s32(i) * 24) = object3->field_8;
                    at<s32>(object2, s32(i) * 24 + 4) = object3->field_C;
                    at<s32>(object2, s32(i) * 24 + 8) = object3->field_10;
                    at<float>(object2, s32(i) * 24 + 12) = object3->field_14;
                }
            }
            const s32 value_0 = object->field_0;
            if (value_0 != 0) exe::free_BF6989(value_0);
            object->field_0 = new_;
        }
        const u32 value_4 = object->field_4;
        if (value_4 < extra) {
            s32 value2 = value_4 * 24;
            s32 value3 = extra - value_4;
            for (;;) {
                s32* p = pointer<s32>(object->field_0 + value2);
                if (p) *p = kText_P8;
                value2 += 24;
                const s32 value4 = value3 - 1;
                if (value3 == 1) break;
                value3 = value4;
            }
        }
    }
    object->field_4 = extra;
}

// 409FB0
// to polish: 4 places without a name
u16* DYN_Vector2_Assign(Object_18* object, Object_19* object2) {
    if (object->field_4) object->field_4.address = 0;
    auto* child_4 = object2->field_4.get();
    if (object->field_8.get() < child_4) {
        object->field_8.address = addressOf(child_4);
        auto* new_ = as<Object_20>(exe::operator_new(s32(addressOf(child_4)) * 2));
        auto* object3 = new_;
        for (u32 i = 0u; i < object->field_4.address; ++i) {
            if (object3) at<u16>(object3, s32(i) * 2) = at<u16>(object->field_0, s32(i) * 2);
        }
        auto* child_0 = object->field_0.get();
        if (child_0) exe::free_BF6989(child_0);
        object->field_0.address = addressOf(new_);
    }
    auto* child_42 = object2->field_4.get();
    object->field_4.address = addressOf(child_42);
    if (!object2->field_4) return child_42;
    u32 value = 0u;
    for (;;) {
        const s32 value2 = value * 2;
        auto* p = as<u16>(&object->field_0->items_0[value2]);
        if (p) *p = at<u16>(object2->field_0, value2);
        ++value;
        if (value >= object2->field_4.address) return p;
    }
}

// 40A560
void DYN_Vector_FreeBuffer_40A560(s32* to) {
    const s32 to2 = *to;
    if (to2 != 0) exe::free_BF6989(to2);
}

// 40AC90
Object_22* DYN_SAPPairPool_Construct(Object_22* object) {
    object->field_0.address = 0;
    object->field_4 = 0u;
    object->field_8 = 0u;
    object->field_28.address = addressOf(&object->field_10);
    object->field_2C = 0;
    object->field_18 = 0;
    object->field_1C.address = addressOf(&object->field_20);
    object->field_C.address = 0;
    object->field_30 = 0;
    auto* malloc = as<Object_23>(exe::malloc(16000));
    auto* object2 = as<Object_24>(advance(malloc, 12));
    s32 value = 999;
    for (;;) {
        object2->field_0.address = addressOf(&object2->field_4);
        object2 = advance(object2, 16);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    malloc->field_3E7C = 0;
    const u32 value_8 = object->field_8;
    object->field_C.address = addressOf(malloc);
    if (object->field_4 == value_8) {
        const u32 value3 = value_8 * 2 + 2;
        object->field_8 = value3;
        auto* new_ = exe::operator_new(value3 * 4);
        auto* p = new_;
        for (u32 i = 0u; i < object->field_4; ++i) {
            if (p) p[i] = object->field_0.get()[i];
        }
        auto* child_0 = object->field_0.get();
        if (child_0) exe::free_BF6989(child_0);
        object->field_0.address = addressOf(new_);
    }
    auto* p2 = as<Ref<Object_23>>(object->field_0.get() + s32(object->field_4));
    if (p2) (*p2).address = addressOf(malloc);
    ++object->field_4;
    return object;
}

// 40AFF0
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
void DYN_Pool68_FreePages(Object_25* object) {
    for (u32 i = 0u; i < object->field_4; ++i) release(pointer<void>(object->field_0.get()[i]));
    auto* child_0 = object->field_0.get();
    if (child_0) exe::free_BF6989(child_0);
}

// 40BB10
// to polish: 155 places without a name, long
s32 DYN_RadixSort_FloatKey(DYN* self, Object_26* object, s32 arg1) {
    struct { Object_29 part; u8 rest[4072]; } local_{};
    Object_29& local = local_.part;
    std::memset(&local, 0, 4096u);
    s32 i{};
    if (arg1 < 4) {
        i = 0;
    }
    else {
        s32 value = (u32(arg1 - 4) >> 2) + 1;
        auto* object2 = as<Object_31>(&object->field_10);
        i = value * 4;
        for (;;) {
            const u32 value2 = at<s32>(object2, -16);
            const u32 value3 = ((~s32(value2 >> 31) + 1) | 0x80000000u) ^ value2;
            const s32 value4 = u8(value3) * 16;
            ++at<s32>(&local, value4);
            const s32 value5 = u8(value3 >> 8) * 16;
            ++at<s32>(&local.field_4, value5);
            const float x = at<float>(object2, -8);
            const s32 value6 = u8(value3 >> 16) * 16;
            ++at<s32>(&local.field_4, value6 + 4);
            const s32 value7 = (value3 >> 24) * 16;
            ++at<s32>(&local.field_4, value7 + 8);
            const u32 value8 = bitsOf(x);
            const float x_0 = object2->field_0;
            const u32 value9 = ((~s32(value8 >> 31) + 1) | 0x80000000u) ^ value8;
            const s32 value10 = u8(value9) * 16;
            ++at<s32>(&local, value10);
            const s32 value11 = u8(value9 >> 8) * 16;
            ++at<s32>(&local.field_4, value11);
            const s32 value12 = u8(value9 >> 16) * 16;
            ++at<s32>(&local.field_4, value12 + 4);
            const s32 value13 = (value9 >> 24) * 16;
            ++at<s32>(&local.field_4, value13 + 8);
            const u32 value14 = bitsOf(x_0);
            const u32 value15 = ((~s32(value14 >> 31) + 1) | 0x80000000u) ^ value14;
            const s32 value16 = u8(value15) * 16;
            ++at<s32>(&local, value16);
            const s32 value17 = u8(value15 >> 8) * 16;
            ++at<s32>(&local.field_4, value17);
            const s32 value18 = u8(value15 >> 16) * 16;
            ++at<s32>(&local.field_4, value18 + 4);
            const float x_8 = object2->field_8;
            const s32 value19 = (value15 >> 24) * 16;
            ++at<s32>(&local.field_4, value19 + 8);
            const u32 value20 = bitsOf(x_8);
            const u32 value21 = ((~s32(value20 >> 31) + 1) | 0x80000000u) ^ value20;
            const s32 value22 = u8(value21) * 16;
            ++at<s32>(&local, value22);
            const s32 value23 = u8(value21 >> 8) * 16;
            ++at<s32>(&local.field_4, value23);
            const s32 value24 = u8(value21 >> 16) * 16;
            ++at<s32>(&local.field_4, value24 + 4);
            const s32 value25 = (value21 >> 24) * 16;
            ++at<s32>(&local.field_4, value25 + 8);
            object2 = advance(object2, 32);
            const s32 value26 = value - 1;
            if (value == 1) break;
            value = value26;
        }
    }
    for (; i < arg1; ++i) {
        const u32 value_0 = object->items_0[i].field_0;
        const u32 value27 = ((~s32(value_0 >> 31) + 1) | 0x80000000u) ^ value_0;
        const s32 value28 = u8(value27) * 16;
        ++at<s32>(&local, value28);
        const s32 value29 = u8(value27 >> 8) * 16;
        ++at<s32>(&local.field_4, value29);
        const s32 value30 = u8(value27 >> 16) * 16;
        ++at<s32>(&local.field_4, value30 + 4);
        const s32 value31 = (value27 >> 24) * 16;
        ++at<s32>(&local.field_4, value31 + 8);
    }
    auto* object3 = &local.field_4;
    s32 value32 = 0;
    s32 value33 = 0;
    s32 value34 = 0;
    s32 value35 = 0;
    s32 value36 = 256;
    for (;;) {
        const s32 value37 = at<s32>(object3, -4);
        at<s32>(object3, -4) = value32;
        value32 += value37;
        const s32 value_02 = object3->field_0;
        object3->field_0 = value33;
        value33 += value_02;
        const s32 value_4 = object3->field_4;
        object3->field_4 = value34;
        value34 += value_4;
        const s32 value_8 = object3->field_8;
        object3->field_8 = value35;
        value35 += value_8;
        object3 = advance(object3, 16);
        const s32 value38 = value36 - 1;
        if (value36 == 1) break;
        value36 = value38;
    }
    s32 value39{};
    if (arg1 < 4) {
        value39 = 0;
    }
    else {
        s32 value40 = (u32(arg1 - 4) >> 2) + 1;
        value39 = value40 * 4;
        auto* object4 = &object->field_10;
        for (;;) {
            const u32 value41 = at<s32>(object4, -16);
            auto* p = as<s32>(advance(&local, u8(u8(u8(~s32(value41 >> 31)) + 1) ^ value41) * 16));
            const s32 p2 = *p;
            *p = p2 + 1;
            self->items_0[p2].field_0 = at<s32>(object4, -16);
            self->items_0[p2].field_4 = at<s32>(object4, -12);
            const u32 value42 = at<s32>(object4, -8);
            auto* p3 = as<s32>(advance(&local, u8(u8(u8(~s32(value42 >> 31)) + 1) ^ value42) * 16));
            const s32 p32 = *p3;
            *p3 = p32 + 1;
            self->items_0[p32].field_0 = at<s32>(object4, -8);
            self->items_0[p32].field_4 = at<s32>(object4, -4);
            const u32 value_03 = object4->field_0;
            auto* p4 = as<s32>(advance(&local, u8(u8(u8(~s32(value_03 >> 31)) + 1) ^ value_03) * 16));
            const s32 p42 = *p4;
            *p4 = p42 + 1;
            self->items_0[p42].field_0 = object4->field_0;
            self->items_0[p42].field_4 = object4->field_4;
            const u32 value_82 = object4->field_8;
            auto* p5 = as<s32>(advance(&local, u8(u8(u8(~s32(value_82 >> 31)) + 1) ^ value_82) * 16));
            const s32 p52 = *p5;
            *p5 = p52 + 1;
            self->items_0[p52].field_0 = object4->field_8;
            auto* object5 = advance(object4, 32);
            const s32 value43 = value40 - 1;
            self->items_0[p52].field_4 = object4->field_C;
            if (value40 == 1) break;
            object4 = object5;
            value40 = value43;
        }
    }
    if (value39 < arg1) {
        auto* object6 = &object->items_0[value39];
        s32 value44 = arg1 - value39;
        for (;;) {
            const u32 value_04 = object6->field_0;
            auto* p6 = as<s32>(advance(&local, u8(u8(u8(~s32(value_04 >> 31)) + 1) ^ value_04) * 16));
            const s32 p62 = *p6;
            *p6 = p62 + 1;
            self->items_0[p62].field_0 = object6->field_0;
            auto* object7 = advance(object6, 8);
            const s32 value45 = value44 - 1;
            self->items_0[p62].field_4 = object6->field_4;
            if (value44 == 1) break;
            object6 = object7;
            value44 = value45;
        }
    }
    s32 value46{};
    if (arg1 < 4) {
        value46 = 0;
    }
    else {
        s32 value47 = (u32(arg1 - 4) >> 2) + 1;
        value46 = value47 * 4;
        auto* object8 = &self->field_10;
        for (;;) {
            const u32 value48 = at<s32>(object8, -16);
            auto* p7 = as<s32>(advance(&local, s32(u16(u16(~s32(value48 >> 31) + 1) ^ value48) >> 8) * 16 + 4));
            const s32 p72 = *p7;
            *p7 = p72 + 1;
            object->items_0[p72].field_0 = at<s32>(object8, -16);
            object->items_0[p72].field_4 = at<s32>(object8, -12);
            const u32 value49 = at<s32>(object8, -8);
            object8 += 2;
            auto* p8 = as<s32>(advance(&local, s32(u16(u16(~s32(value49 >> 31) + 1) ^ value49) >> 8) * 16 + 4));
            const s32 p82 = *p8;
            *p8 = p82 + 1;
            object->items_0[p82].field_0 = at<s32>(object8, -40);
            object->items_0[p82].field_4 = at<s32>(object8, -36);
            const u32 value50 = at<s32>(object8, -32);
            auto* p9 = as<s32>(advance(&local, s32(u16(u16(~s32(value50 >> 31) + 1) ^ value50) >> 8) * 16 + 4));
            const s32 p92 = *p9;
            *p9 = p92 + 1;
            object->items_0[p92].field_0 = at<s32>(object8, -32);
            object->items_0[p92].field_4 = at<s32>(object8, -28);
            const u32 value51 = at<s32>(object8, -24);
            const s32 value52 = value47 - 1;
            auto* p10 = as<s32>(advance(&local, s32(u16(u16(~s32(value51 >> 31) + 1) ^ value51) >> 8) * 16 + 4));
            const s32 p102 = *p10;
            *p10 = p102 + 1;
            object->items_0[p102].field_0 = at<s32>(object8, -24);
            object->items_0[p102].field_4 = at<s32>(object8, -20);
            if (value47 == 1) break;
            value47 = value52;
        }
    }
    if (value46 < arg1) {
        s32 value53 = arg1 - value46;
        auto* object9 = &self->items_0[value46];
        for (;;) {
            const u32 value_05 = object9->field_0;
            auto* p11 = as<s32>(advance(&local, s32(u16(u16(~s32(value_05 >> 31) + 1) ^ value_05) >> 8) * 16 + 4));
            const s32 p112 = *p11;
            *p11 = p112 + 1;
            object->items_0[p112].field_0 = object9->field_0;
            auto* object10 = advance(object9, 8);
            const s32 value54 = value53 - 1;
            object->items_0[p112].field_4 = object9->field_4;
            if (value53 == 1) break;
            object9 = object10;
            value53 = value54;
        }
    }
    s32 value55{};
    if (arg1 < 4) {
        value55 = 0;
    }
    else {
        s32 value56 = (u32(arg1 - 4) >> 2) + 1;
        value55 = value56 * 4;
        auto* object11 = &object->field_10;
        for (;;) {
            const u32 value57 = at<s32>(object11, -16);
            auto* p12 = as<s32>(advance(&local, u8(((~s32(value57 >> 31) + 1) ^ value57) >> 16) * 16 + 8));
            const s32 p122 = *p12;
            *p12 = p122 + 1;
            self->items_0[p122].field_0 = at<s32>(object11, -16);
            self->items_0[p122].field_4 = at<s32>(object11, -12);
            const u32 value58 = at<s32>(object11, -8);
            auto* p13 = as<s32>(advance(&local, u8(((~s32(value58 >> 31) + 1) ^ value58) >> 16) * 16 + 8));
            const s32 p132 = *p13;
            *p13 = p132 + 1;
            self->items_0[p132].field_0 = at<s32>(object11, -8);
            self->items_0[p132].field_4 = at<s32>(object11, -4);
            const u32 value_06 = object11->field_0;
            auto* p14 = as<s32>(advance(&local, u8(((~s32(value_06 >> 31) + 1) ^ value_06) >> 16) * 16 + 8));
            const s32 p142 = *p14;
            *p14 = p142 + 1;
            self->items_0[p142].field_0 = object11->field_0;
            self->items_0[p142].field_4 = object11->field_4;
            const u32 value_83 = object11->field_8;
            auto* p15 = as<s32>(advance(&local, u8(((~s32(value_83 >> 31) + 1) ^ value_83) >> 16) * 16 + 8));
            const s32 p152 = *p15;
            *p15 = p152 + 1;
            self->items_0[p152].field_0 = object11->field_8;
            auto* object12 = advance(object11, 32);
            const s32 value59 = value56 - 1;
            self->items_0[p152].field_4 = object11->field_C;
            if (value56 == 1) break;
            object11 = object12;
            value56 = value59;
        }
    }
    if (value55 < arg1) {
        auto* object13 = &object->items_0[value55];
        s32 value60 = arg1 - value55;
        for (;;) {
            const u32 value_07 = object13->field_0;
            auto* p16 = as<s32>(advance(&local, u8(((~s32(value_07 >> 31) + 1) ^ value_07) >> 16) * 16 + 8));
            const s32 p162 = *p16;
            *p16 = p162 + 1;
            self->items_0[p162].field_0 = object13->field_0;
            auto* object14 = advance(object13, 8);
            const s32 value61 = value60 - 1;
            self->items_0[p162].field_4 = object13->field_4;
            if (value60 == 1) break;
            object13 = object14;
            value60 = value61;
        }
    }
    s32 value62{};
    if (arg1 < 4) {
        value62 = 0;
    }
    else {
        s32 value63 = (u32(arg1 - 4) >> 2) + 1;
        value62 = value63 * 4;
        auto* object15 = &self->field_10;
        for (;;) {
            const u32 value64 = at<s32>(object15, -16);
            auto* p17 = as<s32>(advance(&local, s32((((~s32(value64 >> 31) + 1) | 0x80FFFFFFu) ^ value64) >> 24) * 16 + 12));
            const s32 p172 = *p17;
            *p17 = p172 + 1;
            object->items_0[p172].field_0 = at<s32>(object15, -16);
            object->items_0[p172].field_4 = at<s32>(object15, -12);
            const u32 value65 = at<s32>(object15, -8);
            auto* p18 = as<s32>(advance(&local, s32((((~s32(value65 >> 31) + 1) | 0x80FFFFFFu) ^ value65) >> 24) * 16 + 12));
            const s32 p182 = *p18;
            *p18 = p182 + 1;
            object->items_0[p182].field_0 = at<s32>(object15, -8);
            object->items_0[p182].field_4 = at<s32>(object15, -4);
            const u32 value66 = part<s32>(object15->field_0, 0);
            auto* p19 = as<s32>(advance(&local, s32((((~s32(value66 >> 31) + 1) | 0x80FFFFFFu) ^ value66) >> 24) * 16 + 12));
            const s32 p192 = *p19;
            *p19 = p192 + 1;
            object->items_0[p192].field_0 = part<s32>(object15->field_0, 0);
            object->items_0[p192].field_4 = part<s32>(object15->field_0, 4);
            const u32 value67 = part<s32>(object15->field_8, 0);
            auto* p20 = as<s32>(advance(&local, s32((((~s32(value67 >> 31) + 1) | 0x80FFFFFFu) ^ value67) >> 24) * 16 + 12));
            const s32 p202 = *p20;
            *p20 = p202 + 1;
            object->items_0[p202].field_0 = part<s32>(object15->field_8, 0);
            auto* object16 = advance(object15, 32);
            const s32 value68 = value63 - 1;
            object->items_0[p202].field_4 = part<s32>(object15->field_8, 4);
            if (value63 == 1) break;
            object15 = object16;
            value63 = value68;
        }
    }
    if (value62 >= arg1) return value62;
    auto* object17 = &self->items_0[value62];
    s32 value69 = arg1 - value62;
    for (;;) {
        const u32 value_08 = object17->field_0;
        auto* p21 = as<s32>(advance(&local, s32((((~s32(value_08 >> 31) + 1) | 0x80FFFFFFu) ^ value_08) >> 24) * 16 + 12));
        const s32 p212 = *p21;
        *p21 = p212 + 1;
        object->items_0[p212].field_0 = object17->field_0;
        auto* object18 = advance(object17, 8);
        const s32 value70 = value69 - 1;
        object->items_0[p212].field_4 = object17->field_4;
        if (value69 == 1) return p212;
        object17 = object18;
        value69 = value70;
    }
}

// 40D760
s32* DYN_Vector_FreeBuffer_40D760(s32* to) {
    const s32 to2 = *to;
    if (to2 != 0) exe::free_BF6989(to2);
    return to;
}

// 40D7B0
Object_33* DYN_Vector4_CopyConstruct(Object_32* object, Object_33* object2) {
    const u32 value_4 = object->field_4;
    if (value_4 == 0u) {
        object2->field_0 = 0;
        object2->field_8 = 0u;
        object2->field_4 = 0u;
        return object2;
    }
    object2->field_8 = value_4;
    object2->field_0 = addressOf(exe::operator_new(value_4 * 4));
    const u32 value_8 = object2->field_8;
    object2->field_4 = value_8;
    if (value_8 != 0u) {
        u32 value = 0u;
        do {
            const s32 value2 = value * 4;
            s32* p = pointer<s32>(object2->field_0 + value2);
            if (p) *p = at<s32>(object->field_0, value2);
            ++value;
        } while (value < object2->field_4);
    }
    return object2;
}

// 40E000
void DYN_Vector4_SetCapacity(s32 extra, Object_35* object) {
    object->field_8 = extra;
    auto* new_ = exe::operator_new(extra * 4);
    auto* p = new_;
    for (u32 i = 0u; i < object->field_4; ++i) {
        if (p) p[i] = object->field_0.get()[i];
    }
    auto* child_0 = object->field_0.get();
    if (child_0) exe::free_BF6989(child_0);
    object->field_0.address = addressOf(new_);
}

// 40E7D0
void DYN_Vector4_PushBack_40E7D0(Object_36* object) {
    const s32 value = object->field_8 * 2 + 2;
    object->field_8 = value;
    auto* new_ = exe::operator_new(value * 4);
    auto* p = new_;
    for (u32 i = 0u; i < object->field_4; ++i) {
        if (p) p[i] = object->field_0.get()[i];
    }
    auto* child_0 = object->field_0.get();
    if (child_0) exe::free_BF6989(child_0);
    object->field_0.address = addressOf(new_);
}

// 40F810
Object_38* Dyn_ContactPointerVector_CopyConstruct(Object_37* object, Object_38* object2) {
    const u32 value_4 = object->field_4;
    if (value_4 == 0u) {
        object2->field_0 = 0;
        object2->field_8 = 0u;
        object2->field_4 = 0u;
        return object2;
    }
    object2->field_8 = value_4;
    object2->field_0 = addressOf(exe::operator_new(value_4 * 4));
    const u32 value_8 = object2->field_8;
    object2->field_4 = value_8;
    if (value_8 != 0u) {
        u32 value = 0u;
        do {
            const s32 value2 = value * 4;
            s32* p = pointer<s32>(object2->field_0 + value2);
            if (p) *p = at<s32>(object->field_0, value2);
            ++value;
        } while (value < object2->field_4);
    }
    return object2;
}

// 40FDE0
s32* DYN_Vector4_PushBack_40FDE0(Object_40* object, s32* to) {
    const u32 value_8 = object->field_8;
    if (object->field_4 == value_8) {
        const u32 value = value_8 * 2 + 2;
        object->field_8 = value;
        auto* new_ = exe::operator_new(value * 4);
        auto* p = new_;
        for (u32 i = 0u; i < object->field_4; ++i) {
            if (p) p[i] = object->field_0.get()[i];
        }
        auto* child_0 = object->field_0.get();
        if (child_0) exe::free_BF6989(child_0);
        object->field_0.address = addressOf(new_);
    }
    auto* p2 = object->field_0.get() + s32(object->field_4);
    if (p2) *p2 = *to;
    ++object->field_4;
    return p2;
}

// 40FFC0
void DYN_Vector4_PushBack_40FFC0(Object_41* object) {
    const s32 value = object->field_8 * 2 + 2;
    object->field_8 = value;
    auto* new_ = exe::operator_new(value * 4);
    auto* p = new_;
    for (u32 i = 0u; i < object->field_4; ++i) {
        if (p) p[i] = object->field_0.get()[i];
    }
    auto* child_0 = object->field_0.get();
    if (child_0) exe::free_BF6989(child_0);
    object->field_0.address = addressOf(new_);
}

// 410010
void DYN_Vector4_PushBack_410010(Object_42* object) {
    const s32 value = object->field_8 * 2 + 2;
    object->field_8 = value;
    auto* new_ = exe::operator_new(value * 4);
    auto* p = new_;
    for (u32 i = 0u; i < object->field_4; ++i) {
        if (p) p[i] = object->field_0.get()[i];
    }
    auto* child_0 = object->field_0.get();
    if (child_0) exe::free_BF6989(child_0);
    object->field_0.address = addressOf(new_);
}

// 410060
void DYN_Vector4_PushBack_410060(Object_43* object) {
    const s32 value = object->field_8 * 2 + 2;
    object->field_8 = value;
    auto* new_ = exe::operator_new(value * 4);
    auto* p = new_;
    for (u32 i = 0u; i < object->field_4; ++i) {
        if (p) p[i] = object->field_0.get()[i];
    }
    auto* child_0 = object->field_0.get();
    if (child_0) exe::free_BF6989(child_0);
    object->field_0.address = addressOf(new_);
}

// 410820
s32 ArchiveWriterRef_ForwardSlot04(ArchiveWriterRef* self, s32 arg1, s32 arg2) {
    return callVirtual<s32>(self->field_8.get(), 1, {arg1, arg2});
}

// 410840
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_410840(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    ecx = memory<u32>(ecx + 8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 8);
    { leaveTo(c, entry, edx); return; }
}

// 4117C0
Length_error_std* NativeLegacyLogicError_ScalarDelete(Length_error_std* self, u32 arg1) {
    self->field_0 = kTable_logic_error_std;
    if (self->field_24 >= 16u) exe::free(self->field_10);
    self->field_24 = 15u;
    self->field_20 = 0;
    part<u8>(self->field_10, 0) = 0;
    exe::AllocatorExceptionBase_Cleanup(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 411FF0
s32 Float_Equals(Float* self, float value) {
    if (self->field_0 != value) return 0;
    return 1;
}

// 413560
Object_49* Mit_Mat44_Multiply(Mat44* self, Object_48* object, Object_49* object2) {
    const float x_20 = object2->field_20;
    const float x_30 = object2->field_30;
    const float x_C = object->field_C;
    const float x_10 = object2->field_10;
    const float x_4 = object->field_4;
    const float x_0 = object2->field_0;
    const float x_02 = object->field_0;
    const float x_8 = object->field_8;
    const float x = x_0 * x_02 + x_10 * x_4 + x_8 * x_20 + x_C * x_30;
    self->field_0 = x;
    const float x_14 = object2->field_14;
    const float x_42 = object2->field_4;
    const float x_24 = object2->field_24;
    const float x_34 = object2->field_34;
    const float x2 = x_42 * x_02 + x_14 * x_4 + x_24 * x_8 + x_34 * x_C;
    self->field_4 = x2;
    const float x_18 = object2->field_18;
    const float x_82 = object2->field_8;
    const float x_28 = object2->field_28;
    const float x_38 = object2->field_38;
    const float x3 = x_82 * x_02 + x_18 * x_4 + x_28 * x_8 + x_38 * x_C;
    self->field_8 = x3;
    const float x_1C = object2->field_1C;
    const float x_C2 = object2->field_C;
    const float x_2C = object2->field_2C;
    const float x_3C = object2->field_3C;
    const float x4 = x_8 * x_2C + x_4 * x_1C + x_02 * x_C2 + x_3C * x_C;
    self->field_C = x4;
    const float x_142 = object->field_14;
    const float x_102 = object->field_10;
    const float x_182 = object->field_18;
    const float x_1C2 = object->field_1C;
    const float x5 = x_1C2 * x_30 + x_182 * x_20 + x_102 * x_0 + x_142 * x_10;
    self->field_10 = x5;
    const float x6 = x_102 * x_42 + x_142 * x_14 + x_182 * x_24 + x_1C2 * x_34;
    self->field_14 = x6;
    const float x7 = x_102 * x_82 + x_142 * x_18 + x_182 * x_28 + x_1C2 * x_38;
    self->field_18 = x7;
    const float x8 = x_102 * x_C2 + x_142 * x_1C + x_182 * x_2C + x_1C2 * x_3C;
    self->field_1C = x8;
    const float x_242 = object->field_24;
    const float x_202 = object->field_20;
    const float x_282 = object->field_28;
    const float x_2C2 = object->field_2C;
    const float x9 = x_202 * x_0 + x_242 * x_10 + x_282 * x_20 + x_2C2 * x_30;
    self->field_20 = x9;
    const float x10 = x_202 * x_42 + x_242 * x_14 + x_282 * x_24 + x_2C2 * x_34;
    self->field_24 = x10;
    const float x11 = x_202 * x_82 + x_242 * x_18 + x_282 * x_28 + x_2C2 * x_38;
    self->field_28 = x11;
    const float x12 = x_202 * x_C2 + x_242 * x_1C + x_282 * x_2C + x_2C2 * x_3C;
    self->field_2C = x12;
    const float x_302 = object->field_30;
    const float x_342 = object->field_34;
    const float x_382 = object->field_38;
    const float x_3C2 = object->field_3C;
    const float x13 = x_30 * x_3C2 + x_20 * x_382 + x_10 * x_342 + x_0 * x_302;
    self->field_30 = x13;
    const float x14 = x_42 * x_302 + x_342 * x_14 + x_382 * x_24 + x_3C2 * x_34;
    self->field_34 = x14;
    const float x15 = x_302 * x_82 + x_342 * x_18 + x_382 * x_28 + x_3C2 * x_38;
    self->field_38 = x15;
    const float x16 = x_382 * x_2C + x_342 * x_1C + x_302 * x_C2 + x_3C2 * x_3C;
    self->field_3C = x16;
    return object2;
}

// ---- functions whose arguments come in registers
void enter_406510(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_GeneralConvex_SimplexEdgeRegion(incoming<DYN*>(c.ecx), incoming<s32>(c.edx), incoming<s32>(c.eax), incoming<s32>(c.edi)); }); }
void enter_408FD0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_VectorOfVectors_Destroy(incoming<Object_10*>(c.esi)); }); }
void enter_4095D0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_MotionPool_Allocate(incoming<Object_12*>(c.esi)); }); }
void enter_409960(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector24_Resize(incoming<u32>(c.ebx), incoming<Object_15*>(c.esi)); }); }
void enter_409FB0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector2_Assign(incoming<Object_18*>(c.esi), incoming<Object_19*>(c.edi)); }); }
void enter_40A560(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector_FreeBuffer_40A560(incoming<s32*>(c.eax)); }); }
void enter_40AFF0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Pool68_FreePages(incoming<Object_25*>(c.eax)); }); }
void enter_40BB10(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_RadixSort_FloatKey(incoming<DYN*>(c.ecx), incoming<Object_26*>(c.esi), incomingArgument<s32>(c, 0)); }); }
void enter_40D760(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector_FreeBuffer_40D760(incoming<s32*>(c.esi)); }); }
void enter_40D7B0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector4_CopyConstruct(incoming<Object_32*>(c.ebx), incoming<Object_33*>(c.esi)); }); }
void enter_40E000(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector4_SetCapacity(incoming<s32>(c.eax), incoming<Object_35*>(c.esi)); }); }
void enter_40E7D0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector4_PushBack_40E7D0(incoming<Object_36*>(c.esi)); }); }
void enter_40F810(Cpu& c) { enterPrivate(c, 0, [&] { return Dyn_ContactPointerVector_CopyConstruct(incoming<Object_37*>(c.ebx), incoming<Object_38*>(c.esi)); }); }
void enter_40FDE0(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_Vector4_PushBack_40FDE0(incoming<Object_40*>(c.esi), incomingArgument<s32*>(c, 0)); }); }
void enter_40FFC0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector4_PushBack_40FFC0(incoming<Object_41*>(c.esi)); }); }
void enter_410010(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector4_PushBack_410010(incoming<Object_42*>(c.esi)); }); }
void enter_410060(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_Vector4_PushBack_410060(incoming<Object_43*>(c.esi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::function_4062F0), "lanec_physics", "function_4062F0", GAME_MEMBER(function_4062F0)},
    {s32(game::exe::fn::other::DYN_GeneralConvex_SimplexEdgeRegion_00406510), "lanec_physics", "DYN_GeneralConvex_SimplexEdgeRegion", enter_406510},
    {EXE_ROW(fn::physics::Mit_0IA_0BE_cPoolAllocator_vslot0), "lanec_physics", "Mit_0IA_0BE_cPoolAllocator_vslot0", GAME_MEMBER(Mit_0IA_0BE_cPoolAllocator_vslot0)},
    {s32(game::exe::fn::other::DYN_VectorOfVectors_Destroy_00408FD0), "lanec_physics", "DYN_VectorOfVectors_Destroy", enter_408FD0},
    {s32(game::exe::fn::other::DYN_MotionPool_Allocate_004095D0), "lanec_physics", "DYN_MotionPool_Allocate", enter_4095D0},
    {s32(game::exe::fn::other::DYN_Vector24_Resize_00409960), "lanec_physics", "DYN_Vector24_Resize", enter_409960},
    {s32(game::exe::fn::other::DYN_Vector2_Assign_00409FB0), "lanec_physics", "DYN_Vector2_Assign", enter_409FB0},
    {s32(game::exe::fn::other::DYN_Vector_FreeBuffer_0040A560), "lanec_physics", "DYN_Vector_FreeBuffer_40A560", enter_40A560},
    {EXE_ROW(fn::physics::DYN_SAPPairPool_Construct), "lanec_physics", "DYN_SAPPairPool_Construct", GAME_STDCALL(DYN_SAPPairPool_Construct)},
    {s32(game::exe::fn::other::DYN_Pool68_FreePages_0040AFF0), "lanec_physics", "DYN_Pool68_FreePages", enter_40AFF0},
    {s32(game::exe::fn::other::DYN_RadixSort_FloatKey_0040BB10), "lanec_physics", "DYN_RadixSort_FloatKey", enter_40BB10},
    {s32(game::exe::fn::other::DYN_Vector_FreeBuffer_0040D760), "lanec_physics", "DYN_Vector_FreeBuffer_40D760", enter_40D760},
    {s32(game::exe::fn::other::DYN_Vector4_CopyConstruct_0040D7B0), "lanec_physics", "DYN_Vector4_CopyConstruct", enter_40D7B0},
    {s32(game::exe::fn::other::DYN_Vector4_SetCapacity_0040E000), "lanec_physics", "DYN_Vector4_SetCapacity", enter_40E000},
    {s32(game::exe::fn::other::DYN_Vector4_PushBack_0040E7D0), "lanec_physics", "DYN_Vector4_PushBack_40E7D0", enter_40E7D0},
    {s32(game::exe::fn::other::Dyn_ContactPointerVector_CopyConstruct_0040F810), "lanec_physics", "Dyn_ContactPointerVector_CopyConstruct", enter_40F810},
    {s32(game::exe::fn::other::DYN_Vector4_PushBack_0040FDE0), "lanec_physics", "DYN_Vector4_PushBack_40FDE0", enter_40FDE0},
    {s32(game::exe::fn::other::DYN_Vector4_PushBack_0040FFC0), "lanec_physics", "DYN_Vector4_PushBack_40FFC0", enter_40FFC0},
    {s32(game::exe::fn::other::DYN_Vector4_PushBack_00410010), "lanec_physics", "DYN_Vector4_PushBack_410010", enter_410010},
    {s32(game::exe::fn::other::DYN_Vector4_PushBack_00410060), "lanec_physics", "DYN_Vector4_PushBack_410060", enter_410060},
    {EXE_ROW(fn::physics::ArchiveWriterRef_ForwardSlot04), "lanec_physics", "ArchiveWriterRef_ForwardSlot04", GAME_MEMBER(ArchiveWriterRef_ForwardSlot04)},
    {s32(game::exe::fn::files::BSP_ArchiveWriterRef_ForwardSlot08), "lanec_physics", "ArchiveWriterRef_ForwardSlot08", enter_410840},
    {EXE_ROW(fn::physics::NativeLegacyLogicError_ScalarDelete), "lanec_physics", "NativeLegacyLogicError_ScalarDelete", GAME_MEMBER(NativeLegacyLogicError_ScalarDelete)},
    {EXE_ROW(fn::physics::Float_Equals), "lanec_physics", "Float_Equals", GAME_MEMBER(Float_Equals)},
    {EXE_ROW(fn::physics::Mit_Mat44_Multiply), "lanec_physics", "Mit_Mat44_Multiply", GAME_REGISTERS(Mit_Mat44_Multiply)},
};
const bool installed = install(rows);
}  // namespace
}
