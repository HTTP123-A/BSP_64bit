// xaia00ab0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia00ab0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xaia00ab0 {
namespace {
// A00AB0
Object_1* function_A00AB0(Object_1* object, Object_1* object2, void* to) {
    const s32 value = s32(addressOf(object2) - addressOf(object));
    const s32 value2 = value / 120;
    Object_1* object3 = pointer<Object_1>(s32(addressOf(to)) - value2 * 120);
    if (object != object2) {
        const s32 value3 = s32(addressOf(to) - addressOf(object2));
        do {
            object2 = advance(object2, -120);
            std::memcpy(advance(object2, value3), object2, 120u);
        } while (object2 != object);
    }
    return object3;
}

// A00B10
Object_2* function_A00B10(Object_2* object, Object_2* object2, void* to) {
    const s32 value = s32(addressOf(object2) - addressOf(object));
    const s32 value2 = value / 120;
    Object_2* object3 = pointer<Object_2>(s32(addressOf(to)) - value2 * 120);
    if (object != object2) {
        const s32 value3 = s32(addressOf(to) - addressOf(object2));
        do {
            object2 = advance(object2, -120);
            std::memcpy(advance(object2, value3), object2, 120u);
        } while (object2 != object);
    }
    return object3;
}

// A00C40
void function_A00C40(Object_3* self, Object_3* object, Object_3* object2) {
    u32 local[30]{};
    if (object->field_64 > self->field_64) {
        std::memcpy(local, object, 120u);
        std::memcpy(object, self, 120u);
        std::memcpy(self, local, 120u);
    }
    if (object2->field_64 > object->field_64) {
        std::memcpy(local, object2, 120u);
        std::memcpy(object2, object, 120u);
        std::memcpy(object, local, 120u);
    }
    if (object->field_64 > self->field_64) {
        std::memcpy(local, object, 120u);
        std::memcpy(object, self, 120u);
        std::memcpy(self, local, 120u);
    }
}

// A00CF0
s32 function_A00CF0(Object_5* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31) {
    Object_7& local2 = argumentObject<Object_7>(2);
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        for (;;) {
            const s32 value4 = value * 15;
            const float x = at<float>(self, value4 * 8 + 100);
            value2 = !(x > at<float>(self, value4 * 8 + -20)) ? value : value - 1;
            value = value2 * 2 + 2;
            std::memcpy(self + value3, self + value2, 120u);
            if (value >= arg1) break;
            value3 = value2;
        }
        yes = value != arg1;
    }
    if (!yes) {
        std::memcpy(self + value2, advance(self, arg1 * 120 + -120), 120u);
        value2 = arg1 - 1;
    }
    Object_6 local{};
    std::memcpy(&local, &local2, 120u);
    const s32 value_0 = local.field_0;
    const s32 value_4 = local.field_4;
    const s32 value_8 = local.field_8;
    const s32 value_C = local.field_C;
    const s32 value_10 = local.field_10;
    const s32 value_14 = local.field_14;
    const s32 value_18 = local.field_18;
    const s32 value_1C = local.field_1C;
    const s32 value_20 = local.field_20;
    const s32 value_24 = local.field_24;
    const s32 value_28 = local.field_28;
    const s32 value_2C = local.field_2C;
    const s32 value_30 = local.field_30;
    const s32 value_34 = local.field_34;
    const s32 value_38 = local.field_38;
    const s32 value_3C = local.field_3C;
    const s32 value_40 = local.field_40;
    const s32 value_44 = local.field_44;
    const s32 value_48 = local.field_48;
    const s32 value_4C = local.field_4C;
    const s32 value_50 = local.field_50;
    const s32 value_54 = local.field_54;
    const s32 value_58 = local.field_58;
    const s32 value_5C = local.field_5C;
    const s32 value_60 = local.field_60;
    const s32 value_64 = local.field_64;
    const s32 value_68 = local.field_68;
    const s32 value_6C = local.field_6C;
    const s32 value_70 = local.field_70;
    const s32 value_74 = local.field_74;
    return exe::function_9FFAD0(self, value2, extra, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40, value_44, value_48, value_4C, value_50, value_54, value_58, value_5C, value_60, value_64, value_68, value_6C, value_70, value_74);
}

// A00DD0
void function_A00DD0(Object_8* self, Object_8* object, Object_8* object2) {
    u32 local[30]{};
    if (object->field_64 > self->field_64) {
        std::memcpy(local, object, 120u);
        std::memcpy(object, self, 120u);
        std::memcpy(self, local, 120u);
    }
    if (object2->field_64 > object->field_64) {
        std::memcpy(local, object2, 120u);
        std::memcpy(object2, object, 120u);
        std::memcpy(object, local, 120u);
    }
    if (object->field_64 > self->field_64) {
        std::memcpy(local, object, 120u);
        std::memcpy(object, self, 120u);
        std::memcpy(self, local, 120u);
    }
}

// A00E80
s32 function_A00E80(Object_10* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31) {
    Object_12& local2 = argumentObject<Object_12>(2);
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        for (;;) {
            const s32 value4 = value * 15;
            const float x = at<float>(self, value4 * 8 + 100);
            value2 = !(x > at<float>(self, value4 * 8 + -20)) ? value : value - 1;
            value = value2 * 2 + 2;
            std::memcpy(self + value3, self + value2, 120u);
            if (value >= arg1) break;
            value3 = value2;
        }
        yes = value != arg1;
    }
    if (!yes) {
        std::memcpy(self + value2, advance(self, arg1 * 120 + -120), 120u);
        value2 = arg1 - 1;
    }
    Object_11 local{};
    std::memcpy(&local, &local2, 120u);
    const s32 value_0 = local.field_0;
    const s32 value_4 = local.field_4;
    const s32 value_8 = local.field_8;
    const s32 value_C = local.field_C;
    const s32 value_10 = local.field_10;
    const s32 value_14 = local.field_14;
    const s32 value_18 = local.field_18;
    const s32 value_1C = local.field_1C;
    const s32 value_20 = local.field_20;
    const s32 value_24 = local.field_24;
    const s32 value_28 = local.field_28;
    const s32 value_2C = local.field_2C;
    const s32 value_30 = local.field_30;
    const s32 value_34 = local.field_34;
    const s32 value_38 = local.field_38;
    const s32 value_3C = local.field_3C;
    const s32 value_40 = local.field_40;
    const s32 value_44 = local.field_44;
    const s32 value_48 = local.field_48;
    const s32 value_4C = local.field_4C;
    const s32 value_50 = local.field_50;
    const s32 value_54 = local.field_54;
    const s32 value_58 = local.field_58;
    const s32 value_5C = local.field_5C;
    const s32 value_60 = local.field_60;
    const s32 value_64 = local.field_64;
    const s32 value_68 = local.field_68;
    const s32 value_6C = local.field_6C;
    const s32 value_70 = local.field_70;
    const s32 value_74 = local.field_74;
    return exe::function_9FFB40(self, value2, extra, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40, value_44, value_48, value_4C, value_50, value_54, value_58, value_5C, value_60, value_64, value_68, value_6C, value_70, value_74);
}

// A00FB0
Object_14* function_A00FB0(Object_13* self, Object_13* object, Object_14* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
        }
        object2 = advance(object2, 20);
    }
    return object2;
}

// A00FF0
Object_15* function_A00FF0(s32 value, s32 extra, Object_15* object, u32, u32, u32) {
    for (; value != extra; value += 120) {
        if (object) std::memcpy(object, pointer<void>(value), 120u);
        object = advance(object, 120);
    }
    return object;
}

// A01020
Object_16* function_A01020(s32 value, s32 extra, Object_16* object, u32, u32, u32) {
    for (; value != extra; value += 120) {
        if (object) std::memcpy(object, pointer<void>(value), 120u);
        object = advance(object, 120);
    }
    return object;
}

// A017E0
s32 function_A017E0(s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 == arg2) return arg1;
    for (;;) {
        const s32 value = arg1 + 120;
        std::memcpy(pointer<void>(arg1), pointer<void>(arg3), 120u);
        if (value == arg2) return value;
        arg1 = value;
    }
}

// A01810
s32 function_A01810(s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 == arg2) return arg1;
    for (;;) {
        const s32 value = arg1 + 120;
        std::memcpy(pointer<void>(arg1), pointer<void>(arg3), 120u);
        if (value == arg2) return value;
        arg1 = value;
    }
}

// A018C0
Object_17* function_A018C0(Object_17* self, s32 i, s32 arg1, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {                                                   // rep movsd: forward, one dword at a time (the source may lie inside the run being filled)
            u32* d = reinterpret_cast<u32*>(self); const u32* s = static_cast<const u32*>(pointer<void>(arg1));
            for (u32 k = 0; k < 30u; ++k) d[k] = s[k];
        }
        self = advance(self, 120);
    }
    return self;
}

// A018F0
Object_18* function_A018F0(Object_18* self, s32 i, s32 arg1, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {                                                   // rep movsd: forward, one dword at a time (the source may lie inside the run being filled)
            u32* d = reinterpret_cast<u32*>(self); const u32* s = static_cast<const u32*>(pointer<void>(arg1));
            for (u32 k = 0; k < 30u; ++k) d[k] = s[k];
        }
        self = advance(self, 120);
    }
    return self;
}

// A01A00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A01A00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    if (carry || zero) goto atA01A3B;
    eax = arg1;
    word4 = esi;
atA01A10:
    if (ecx == 0) goto atA01A30;
    esi = memory<u32>(eax);
    memory<u32>(ecx) = esi;
    esi = memory<u32>(eax + 4);
    memory<u32>(ecx + 4) = esi;
    esi = memory<u32>(eax + 8);
    memory<u32>(ecx + 8) = esi;
    esi = memory<u32>(eax + 0xC);
    memory<u32>(ecx + 0xC) = esi;
    esi = memory<u32>(eax + 0x10);
    memory<u32>(ecx + 0x10) = esi;
atA01A30:
    edx -= 1;
    ecx += 0x14u;
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    if (!carry && !zero) goto atA01A10;
    esi = word4;
atA01A3B:
    c.esp = entry + 0x14; return;
}

// A01A90
// to polish: 3 places without a name
void function_A01A90(Object_3* self, Object_3* object, Object_3* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(self));
    const s32 value2 = value / 120;
    const s32 value3 = value2;
    if (value3 <= 40) {
        exe::function_A00C40(self, object, object2);
        return;
    }
    const s32 value4 = value3 + 1;
    const s32 value5 = value4 + s32((value4 >> 31) & 7) >> 3;
    const s32 value6 = value5 * 240;
    const s32 value7 = value5 * 120;
    auto* object3 = advance(self, value7);
    exe::function_A00C40(self, object3, advance(self, value6));
    exe::function_A00C40(s32(addressOf(object)) - value7, object, advance(object, value7));
    Object_3* object4 = pointer<Object_3>(s32(addressOf(object2)) - value7);
    exe::function_A00C40(s32(addressOf(object2)) - value6, object4, object2);
    exe::function_A00C40(object3, object, object4);
}

// A01B30
void function_A01B30(Object_5* self, s32 extra, u32, u32) {
    const s32 value = extra - s32(addressOf(self));
    const s32 value2 = value / 120;
    const s32 value3 = value2;
    s32 value4 = value3 - (value3 >> 31) >> 1;
    s32 value5 = addressOf(self + value4);
    Object_19 local{};
    while (value4 > 0) {
        value5 -= 120;
        --value4;
        std::memcpy(&local, pointer<void>(value5), 120u);
        const s32 value_0 = local.field_0;
        const s32 value_4 = local.field_4;
        const s32 value_8 = local.field_8;
        const s32 value_C = local.field_C;
        const s32 value_10 = local.field_10;
        const s32 value_14 = local.field_14;
        const s32 value_18 = local.field_18;
        const s32 value_1C = local.field_1C;
        const s32 value_20 = local.field_20;
        const s32 value_24 = local.field_24;
        const s32 value_28 = local.field_28;
        const s32 value_2C = local.field_2C;
        const s32 value_30 = local.field_30;
        const s32 value_34 = local.field_34;
        const s32 value_38 = local.field_38;
        const s32 value_3C = local.field_3C;
        const s32 value_40 = local.field_40;
        const s32 value_44 = local.field_44;
        const s32 value_48 = local.field_48;
        const s32 value_4C = local.field_4C;
        const s32 value_50 = local.field_50;
        const s32 value_54 = local.field_54;
        const s32 value_58 = local.field_58;
        const s32 value_5C = local.field_5C;
        const s32 value_60 = local.field_60;
        const s32 value_64 = local.field_64;
        const s32 value_68 = local.field_68;
        const s32 value_6C = local.field_6C;
        const s32 value_70 = local.field_70;
        const s32 value_74 = local.field_74;
        exe::function_A00CF0(self, value4, value3, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40, value_44, value_48, value_4C, value_50, value_54, value_58, value_5C, value_60, value_64, value_68, value_6C, value_70, value_74);
    }
}

// A01BB0
// to polish: 2 places without a name
Object_1* function_A01BB0(Object_1* self, Object_1* object, u32) {
    if (self != object) {
        auto* object2 = as<Object_1>(&self->field_78);
        struct { Object_20 part; u8 rest[16]; } local_{};
        Object_20& local = local_.part;
        if (object2 != object) {
            auto* result = object;
            Object_1* object3{};
            for (;;) {
                const float x_64 = self->field_64;
                std::memcpy(&local, object2, 120u);
                const float x_642 = local.field_64;
                Object_1* object4{};
                if (x_642 > x_64) {
                    result = exe::function_A00AB0(self, object2, &object2->field_78);
                    object4 = self;
                }
                else {
                    object4 = object2;
                    for (;;) {
                        object3 = advance(object4, -120);
                        if (!(x_642 > at<float>(object4, -20))) break;
                        std::memcpy(object4, object3, 120u);
                        object4 = object3;
                    }
                }
                object2 = advance(object2, 120);
                std::memcpy(object4, &local, 120u);
                if (object2 == object) return result;
            }
        }
    }
    return object;
}

// A01C80
// to polish: 3 places without a name
void function_A01C80(Object_8* self, Object_8* object, Object_8* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(self));
    const s32 value2 = value / 120;
    const s32 value3 = value2;
    if (value3 <= 40) {
        exe::function_A00DD0(self, object, object2);
        return;
    }
    const s32 value4 = value3 + 1;
    const s32 value5 = value4 + s32((value4 >> 31) & 7) >> 3;
    const s32 value6 = value5 * 240;
    const s32 value7 = value5 * 120;
    auto* object3 = advance(self, value7);
    exe::function_A00DD0(self, object3, advance(self, value6));
    exe::function_A00DD0(s32(addressOf(object)) - value7, object, advance(object, value7));
    Object_8* object4 = pointer<Object_8>(s32(addressOf(object2)) - value7);
    exe::function_A00DD0(s32(addressOf(object2)) - value6, object4, object2);
    exe::function_A00DD0(object3, object, object4);
}

// A01D20
void function_A01D20(Object_10* self, s32 extra, u32, u32) {
    const s32 value = extra - s32(addressOf(self));
    const s32 value2 = value / 120;
    const s32 value3 = value2;
    s32 value4 = value3 - (value3 >> 31) >> 1;
    s32 value5 = addressOf(self + value4);
    Object_21 local{};
    while (value4 > 0) {
        value5 -= 120;
        --value4;
        std::memcpy(&local, pointer<void>(value5), 120u);
        const s32 value_0 = local.field_0;
        const s32 value_4 = local.field_4;
        const s32 value_8 = local.field_8;
        const s32 value_C = local.field_C;
        const s32 value_10 = local.field_10;
        const s32 value_14 = local.field_14;
        const s32 value_18 = local.field_18;
        const s32 value_1C = local.field_1C;
        const s32 value_20 = local.field_20;
        const s32 value_24 = local.field_24;
        const s32 value_28 = local.field_28;
        const s32 value_2C = local.field_2C;
        const s32 value_30 = local.field_30;
        const s32 value_34 = local.field_34;
        const s32 value_38 = local.field_38;
        const s32 value_3C = local.field_3C;
        const s32 value_40 = local.field_40;
        const s32 value_44 = local.field_44;
        const s32 value_48 = local.field_48;
        const s32 value_4C = local.field_4C;
        const s32 value_50 = local.field_50;
        const s32 value_54 = local.field_54;
        const s32 value_58 = local.field_58;
        const s32 value_5C = local.field_5C;
        const s32 value_60 = local.field_60;
        const s32 value_64 = local.field_64;
        const s32 value_68 = local.field_68;
        const s32 value_6C = local.field_6C;
        const s32 value_70 = local.field_70;
        const s32 value_74 = local.field_74;
        exe::function_A00E80(self, value4, value3, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40, value_44, value_48, value_4C, value_50, value_54, value_58, value_5C, value_60, value_64, value_68, value_6C, value_70, value_74);
    }
}

// A01DA0
// to polish: 2 places without a name
Object_2* function_A01DA0(Object_2* self, Object_2* object, u32) {
    if (self != object) {
        auto* object2 = as<Object_2>(&self->field_78);
        struct { Object_22 part; u8 rest[16]; } local_{};
        Object_22& local = local_.part;
        if (object2 != object) {
            auto* result = object;
            Object_2* object3{};
            for (;;) {
                const float x_64 = self->field_64;
                std::memcpy(&local, object2, 120u);
                const float x_642 = local.field_64;
                Object_2* object4{};
                if (x_642 > x_64) {
                    result = exe::function_A00B10(self, object2, &object2->field_78);
                    object4 = self;
                }
                else {
                    object4 = object2;
                    for (;;) {
                        object3 = advance(object4, -120);
                        if (!(x_642 > at<float>(object4, -20))) break;
                        std::memcpy(object4, object3, 120u);
                        object4 = object3;
                    }
                }
                object2 = advance(object2, 120);
                std::memcpy(object4, &local, 120u);
                if (object2 == object) return result;
            }
        }
    }
    return object;
}

// A01F30
void function_A01F30(Object_5* self, s32 extra, u32) {
    const s32 value = extra - 120;
    u32 local2[30]{};
    std::memcpy(local2, pointer<void>(value), 120u);
    const s32 value2 = extra - s32(addressOf(self)) - 120;
    std::memcpy(pointer<void>(value), self, 120u);
    Object_23 local{};
    std::memcpy(&local, local2, 120u);
    const s32 value3 = value2 / 120;
    const s32 value4 = value3;
    const s32 value_0 = local.field_0;
    const s32 value_4 = local.field_4;
    const s32 value_8 = local.field_8;
    const s32 value_C = local.field_C;
    const s32 value_10 = local.field_10;
    const s32 value_14 = local.field_14;
    const s32 value_18 = local.field_18;
    const s32 value_1C = local.field_1C;
    const s32 value_20 = local.field_20;
    const s32 value_24 = local.field_24;
    const s32 value_28 = local.field_28;
    const s32 value_2C = local.field_2C;
    const s32 value_30 = local.field_30;
    const s32 value_34 = local.field_34;
    const s32 value_38 = local.field_38;
    const s32 value_3C = local.field_3C;
    const s32 value_40 = local.field_40;
    const s32 value_44 = local.field_44;
    const s32 value_48 = local.field_48;
    const s32 value_4C = local.field_4C;
    const s32 value_50 = local.field_50;
    const s32 value_54 = local.field_54;
    const s32 value_58 = local.field_58;
    const s32 value_5C = local.field_5C;
    const s32 value_60 = local.field_60;
    const s32 value_64 = local.field_64;
    const s32 value_68 = local.field_68;
    const s32 value_6C = local.field_6C;
    const s32 value_70 = local.field_70;
    const s32 value_74 = local.field_74;
    exe::function_A00CF0(self, 0, value4, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40, value_44, value_48, value_4C, value_50, value_54, value_58, value_5C, value_60, value_64, value_68, value_6C, value_70, value_74);
}

// A01FA0
void function_A01FA0(Object_10* self, s32 extra, u32) {
    const s32 value = extra - 120;
    u32 local2[30]{};
    std::memcpy(local2, pointer<void>(value), 120u);
    const s32 value2 = extra - s32(addressOf(self)) - 120;
    std::memcpy(pointer<void>(value), self, 120u);
    Object_24 local{};
    std::memcpy(&local, local2, 120u);
    const s32 value3 = value2 / 120;
    const s32 value4 = value3;
    const s32 value_0 = local.field_0;
    const s32 value_4 = local.field_4;
    const s32 value_8 = local.field_8;
    const s32 value_C = local.field_C;
    const s32 value_10 = local.field_10;
    const s32 value_14 = local.field_14;
    const s32 value_18 = local.field_18;
    const s32 value_1C = local.field_1C;
    const s32 value_20 = local.field_20;
    const s32 value_24 = local.field_24;
    const s32 value_28 = local.field_28;
    const s32 value_2C = local.field_2C;
    const s32 value_30 = local.field_30;
    const s32 value_34 = local.field_34;
    const s32 value_38 = local.field_38;
    const s32 value_3C = local.field_3C;
    const s32 value_40 = local.field_40;
    const s32 value_44 = local.field_44;
    const s32 value_48 = local.field_48;
    const s32 value_4C = local.field_4C;
    const s32 value_50 = local.field_50;
    const s32 value_54 = local.field_54;
    const s32 value_58 = local.field_58;
    const s32 value_5C = local.field_5C;
    const s32 value_60 = local.field_60;
    const s32 value_64 = local.field_64;
    const s32 value_68 = local.field_68;
    const s32 value_6C = local.field_6C;
    const s32 value_70 = local.field_70;
    const s32 value_74 = local.field_74;
    exe::function_A00E80(self, 0, value4, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40, value_44, value_48, value_4C, value_50, value_54, value_58, value_5C, value_60, value_64, value_68, value_6C, value_70, value_74);
}

// A02010
s32 AiDebug_NameOrEmpty(AiDebug* self) {
    const s32 value_5C = self->field_5C;
    if (value_5C != 0) return value_5C;
    return s32(game::exe::var::data::data_F8A728);
}

// A02730
// to polish: 8 places without a name, long
void function_A02730(Object_26* self, Object_3* object, Object_4* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(object));
    const s32 value2 = value / 120;
    const s32 value3 = value2;
    auto* object3 = advance(object, (value3 - (value3 >> 31) >> 1) * 120);
    exe::function_A01A90(object, object3, advance(object2, -120));
    auto* object4 = &object3->field_78;
    for (; object < object3; object3 = advance(object3, -120)) {
        const float x_64 = object3->field_64;
        const float x = at<float>(object3, -20);
        if (x > x_64 || x_64 > x) break;
    }
    bool leave = false;
    const s32 value4 = s32(addressOf(object2) - addressOf(object4)) + 119;
    const s32 value5 = value4 / 120;
    if (value5 >= 4) {
        const float x_642 = object3->field_64;
        bool leave2 = false;
        for (;;) {
            const float x_643 = object4->field_64;
            if (x_643 > x_642 || x_642 > x_643) {
                leave = true;
                break;
            }
            const float x_DC = object4->field_DC;
            if (x_DC > x_642 || x_642 > x_DC) {
                object4 = advance(object4, 120);
                leave = true;
                break;
            }
            const float x_154 = object4->field_154;
            if (x_154 > x_642 || x_642 > x_154) {
                object4 = advance(object4, 240);
                leave = true;
                break;
            }
            const float x_1CC = object4->field_1CC;
            if (x_1CC > x_642 || x_642 > x_1CC) break;
            object4 = advance(object4, 480);
            if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -360)))) {
                leave2 = true;
                break;
            }
        }
        if (!leave2 && !leave) {
            object4 = advance(object4, 360);
            leave = true;
        }
    }
    if (!leave && object4 < object2) {
        const float x_644 = object3->field_64;
        do {
            const float x_645 = object4->field_64;
            if (x_645 > x_644 || x_644 > x_645) break;
            object4 = advance(object4, 120);
        } while (object4 < object2);
    }
    auto* object5 = object4;
    auto* object6 = object3;
    u32 local[30]{};
    u32 local2[30]{};
    u32 local3[30]{};
    u32 local4[30]{};
    u32 local5[30]{};
    u32 local6[30]{};
    u32 local7[30]{};
    float x_646{};
    float x_647{};
    float x_648{};
    float x_649{};
    void* p{};
    void* p2{};
    void* p3{};
    float x_6410{};
    float x_6411{};
    float x_1CC2{};
    Object_4* object8{};
    float x_6412{};
    float x_1542{};
    float x_6413{};
    float x_DC2{};
    float x_6414{};
    for (;;) {
        bool leave3 = false;
        bool leave4 = false;
        const s32 value6 = s32(addressOf(object2) - addressOf(object4)) + 119;
        const s32 value7 = value6 / 120;
        Object_4* object9{};
        if (value7 >= 4) {
            object9 = object5;
            bool leave5 = false;
            for (;;) {
                x_646 = object4->field_64;
                x_648 = object3->field_64;
                if (!(x_648 > x_646)) {
                    if (x_646 > x_648) {
                        leave4 = true;
                        break;
                    }
                    object9 = as<Object_4>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    std::memcpy(object5, object4, 120u);
                    std::memcpy(object4, local, 120u);
                    object5 = object9;
                }
                x_DC2 = object4->field_DC;
                x_6414 = object3->field_64;
                if (!(x_6414 > x_DC2)) {
                    if (x_DC2 > x_6414) {
                        object4 = advance(object4, 120);
                        object8 = object5;
                        object5 = object9;
                        leave3 = true;
                        break;
                    }
                    object9 = as<Object_4>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    p3 = &object4->field_78;
                    std::memcpy(object5, p3, 120u);
                    std::memcpy(p3, local, 120u);
                    object5 = object9;
                }
                x_1542 = object4->field_154;
                x_6413 = object3->field_64;
                if (!(x_6413 > x_1542)) {
                    if (x_1542 > x_6413) {
                        object4 = advance(object4, 240);
                        object8 = object5;
                        object5 = object9;
                        leave3 = true;
                        break;
                    }
                    object9 = as<Object_4>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    p = &object4->field_F0;
                    std::memcpy(object5, p, 120u);
                    std::memcpy(p, local, 120u);
                    object5 = object9;
                }
                x_1CC2 = object4->field_1CC;
                x_6412 = object3->field_64;
                if (!(x_6412 > x_1CC2)) {
                    if (x_1CC2 > x_6412) break;
                    object9 = as<Object_4>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    p2 = &object4->field_168;
                    std::memcpy(object5, p2, 120u);
                    std::memcpy(p2, local, 120u);
                    object5 = object9;
                }
                object4 = advance(object4, 480);
                if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -360)))) {
                    leave5 = true;
                    break;
                }
            }
            if (!leave4 && !leave3 && !leave5) {
                object4 = advance(object4, 360);
                object8 = object5;
                object5 = object9;
                leave3 = true;
            }
        }
        else {
            object9 = object5;
        }
        if (!leave4 && !leave3 && object4 < object2) {
            do {
                x_647 = object4->field_64;
                x_649 = object3->field_64;
                if (!(x_649 > x_647)) {
                    if (x_647 > x_649) break;
                    object9 = as<Object_4>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    std::memcpy(object5, object4, 120u);
                    std::memcpy(object4, local, 120u);
                    object5 = object9;
                }
                object4 = advance(object4, 120);
            } while (object4 < object2);
        }
        if (!leave3) {
            object8 = object5;
            object5 = object9;
        }
        bool yes = object6 != object;
        Object_3* object10{};
        if (object6 <= object) {
            object10 = object3;
        }
        else {
            auto* object7 = as<Object_27>(advance(object6, -120));
            auto* object11 = object3;
            do {
                x_6410 = object3->field_64;
                x_6411 = object7->field_64;
                if (!(x_6411 > x_6410)) {
                    if (x_6410 > x_6411) break;
                    object3 = advance(object3, -120);
                    std::memcpy(local6, object3, 120u);
                    std::memcpy(object3, object7, 120u);
                    std::memcpy(object7, local6, 120u);
                    object11 = object3;
                    object8 = object5;
                }
                object6 = advance(object6, -120);
                object7 = advance(object7, -120);
            } while (object < object6);
            yes = object6 != object;
            object10 = object3;
            object3 = object11;
        }
        if (yes) {
            object6 = advance(object6, -120);
            if (object4 == object2) {
                object3 = advance(object10, -120);
                if (object6 == object3) {
                    object5 = object8;
                }
                else {
                    std::memcpy(local3, object6, 120u);
                    std::memcpy(object6, object3, 120u);
                    std::memcpy(object3, local3, 120u);
                }
                object5 = advance(object5, -120);
                std::memcpy(local5, object3, 120u);
                std::memcpy(object3, object5, 120u);
                std::memcpy(object5, local5, 120u);
            }
            else {
                std::memcpy(local7, object4, 120u);
                std::memcpy(object4, object6, 120u);
                std::memcpy(object6, local7, 120u);
                object4 = advance(object4, 120);
            }
        }
        else {
            if (object4 == object2) {
                self->field_0.address = addressOf(object10);
                self->field_4.address = addressOf(object8);
                return;
            }
            if (object8 == object4) {
                object5 = object8;
            }
            else {
                std::memcpy(local4, object10, 120u);
                std::memcpy(object3, object5, 120u);
                std::memcpy(object5, local4, 120u);
                object10 = object3;
            }
            object5 = advance(object5, 120);
            object3 = as<Object_3>(&object10->field_78);
            std::memcpy(local2, object10, 120u);
            std::memcpy(object10, object4, 120u);
            std::memcpy(object4, local2, 120u);
            object4 = advance(object4, 120);
        }
    }
}

// A02D90
// to polish: 8 places without a name, long
void function_A02D90(Object_28* self, Object_8* object, Object_9* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(object));
    const s32 value2 = value / 120;
    const s32 value3 = value2;
    auto* object3 = advance(object, (value3 - (value3 >> 31) >> 1) * 120);
    exe::function_A01C80(object, object3, advance(object2, -120));
    auto* object4 = &object3->field_78;
    for (; object < object3; object3 = advance(object3, -120)) {
        const float x_64 = object3->field_64;
        const float x = at<float>(object3, -20);
        if (x > x_64 || x_64 > x) break;
    }
    bool leave = false;
    const s32 value4 = s32(addressOf(object2) - addressOf(object4)) + 119;
    const s32 value5 = value4 / 120;
    if (value5 >= 4) {
        const float x_642 = object3->field_64;
        bool leave2 = false;
        for (;;) {
            const float x_643 = object4->field_64;
            if (x_643 > x_642 || x_642 > x_643) {
                leave = true;
                break;
            }
            const float x_DC = object4->field_DC;
            if (x_DC > x_642 || x_642 > x_DC) {
                object4 = advance(object4, 120);
                leave = true;
                break;
            }
            const float x_154 = object4->field_154;
            if (x_154 > x_642 || x_642 > x_154) {
                object4 = advance(object4, 240);
                leave = true;
                break;
            }
            const float x_1CC = object4->field_1CC;
            if (x_1CC > x_642 || x_642 > x_1CC) break;
            object4 = advance(object4, 480);
            if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -360)))) {
                leave2 = true;
                break;
            }
        }
        if (!leave2 && !leave) {
            object4 = advance(object4, 360);
            leave = true;
        }
    }
    if (!leave && object4 < object2) {
        const float x_644 = object3->field_64;
        do {
            const float x_645 = object4->field_64;
            if (x_645 > x_644 || x_644 > x_645) break;
            object4 = advance(object4, 120);
        } while (object4 < object2);
    }
    auto* object5 = object4;
    auto* object6 = object3;
    u32 local[30]{};
    u32 local2[30]{};
    u32 local3[30]{};
    u32 local4[30]{};
    u32 local5[30]{};
    u32 local6[30]{};
    u32 local7[30]{};
    Object_9* object7{};
    float x_1CC2{};
    float x_646{};
    float x_1542{};
    float x_647{};
    float x_DC2{};
    float x_648{};
    float x_649{};
    float x_6410{};
    float x_6411{};
    float x_6412{};
    void* p{};
    void* p2{};
    float x_6413{};
    float x_6414{};
    void* p3{};
    for (;;) {
        bool leave3 = false;
        bool leave4 = false;
        const s32 value6 = s32(addressOf(object2) - addressOf(object4)) + 119;
        const s32 value7 = value6 / 120;
        Object_9* object9{};
        if (value7 >= 4) {
            object9 = object5;
            bool leave5 = false;
            for (;;) {
                x_649 = object4->field_64;
                x_6411 = object3->field_64;
                if (!(x_6411 > x_649)) {
                    if (x_649 > x_6411) {
                        leave4 = true;
                        break;
                    }
                    object9 = as<Object_9>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    std::memcpy(object5, object4, 120u);
                    std::memcpy(object4, local, 120u);
                    object5 = object9;
                }
                x_DC2 = object4->field_DC;
                x_648 = object3->field_64;
                if (!(x_648 > x_DC2)) {
                    if (x_DC2 > x_648) {
                        object4 = advance(object4, 120);
                        object7 = object5;
                        object5 = object9;
                        leave3 = true;
                        break;
                    }
                    object9 = as<Object_9>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    p3 = &object4->field_78;
                    std::memcpy(object5, p3, 120u);
                    std::memcpy(p3, local, 120u);
                    object5 = object9;
                }
                x_1542 = object4->field_154;
                x_647 = object3->field_64;
                if (!(x_647 > x_1542)) {
                    if (x_1542 > x_647) {
                        object4 = advance(object4, 240);
                        object7 = object5;
                        object5 = object9;
                        leave3 = true;
                        break;
                    }
                    object9 = as<Object_9>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    p2 = &object4->field_F0;
                    std::memcpy(object5, p2, 120u);
                    std::memcpy(p2, local, 120u);
                    object5 = object9;
                }
                x_1CC2 = object4->field_1CC;
                x_646 = object3->field_64;
                if (!(x_646 > x_1CC2)) {
                    if (x_1CC2 > x_646) break;
                    object9 = as<Object_9>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    p = &object4->field_168;
                    std::memcpy(object5, p, 120u);
                    std::memcpy(p, local, 120u);
                    object5 = object9;
                }
                object4 = advance(object4, 480);
                if (s32(addressOf(object4)) >= s32(addressOf(advance(object2, -360)))) {
                    leave5 = true;
                    break;
                }
            }
            if (!leave4 && !leave3 && !leave5) {
                object4 = advance(object4, 360);
                object7 = object5;
                object5 = object9;
                leave3 = true;
            }
        }
        else {
            object9 = object5;
        }
        if (!leave4 && !leave3 && object4 < object2) {
            do {
                x_6410 = object4->field_64;
                x_6412 = object3->field_64;
                if (!(x_6412 > x_6410)) {
                    if (x_6410 > x_6412) break;
                    object9 = as<Object_9>(&object5->field_78);
                    std::memcpy(local, object5, 120u);
                    std::memcpy(object5, object4, 120u);
                    std::memcpy(object4, local, 120u);
                    object5 = object9;
                }
                object4 = advance(object4, 120);
            } while (object4 < object2);
        }
        if (!leave3) {
            object7 = object5;
            object5 = object9;
        }
        bool yes = object6 != object;
        Object_8* object10{};
        if (object6 <= object) {
            object10 = object3;
        }
        else {
            auto* object8 = as<Object_29>(advance(object6, -120));
            auto* object11 = object3;
            do {
                x_6413 = object3->field_64;
                x_6414 = object8->field_64;
                if (!(x_6414 > x_6413)) {
                    if (x_6413 > x_6414) break;
                    object3 = advance(object3, -120);
                    std::memcpy(local6, object3, 120u);
                    std::memcpy(object3, object8, 120u);
                    std::memcpy(object8, local6, 120u);
                    object11 = object3;
                    object7 = object5;
                }
                object6 = advance(object6, -120);
                object8 = advance(object8, -120);
            } while (object < object6);
            yes = object6 != object;
            object10 = object3;
            object3 = object11;
        }
        if (yes) {
            object6 = advance(object6, -120);
            if (object4 == object2) {
                object3 = advance(object10, -120);
                if (object6 == object3) {
                    object5 = object7;
                }
                else {
                    std::memcpy(local3, object6, 120u);
                    std::memcpy(object6, object3, 120u);
                    std::memcpy(object3, local3, 120u);
                }
                object5 = advance(object5, -120);
                std::memcpy(local5, object3, 120u);
                std::memcpy(object3, object5, 120u);
                std::memcpy(object5, local5, 120u);
            }
            else {
                std::memcpy(local7, object4, 120u);
                std::memcpy(object4, object6, 120u);
                std::memcpy(object6, local7, 120u);
                object4 = advance(object4, 120);
            }
        }
        else {
            if (object4 == object2) {
                self->field_0.address = addressOf(object10);
                self->field_4.address = addressOf(object7);
                return;
            }
            if (object7 == object4) {
                object5 = object7;
            }
            else {
                std::memcpy(local4, object10, 120u);
                std::memcpy(object3, object5, 120u);
                std::memcpy(object5, local4, 120u);
                object10 = object3;
            }
            object5 = advance(object5, 120);
            object3 = as<Object_8>(&object10->field_78);
            std::memcpy(local2, object10, 120u);
            std::memcpy(object10, object4, 120u);
            std::memcpy(object4, local2, 120u);
            object4 = advance(object4, 120);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_A00AB0), "lanec_ai", "function_A00AB0", GAME_CDECL(function_A00AB0)},
    {EXE_ROW(fn::AI::fn_A00B10), "lanec_ai", "function_A00B10", GAME_CDECL(function_A00B10)},
    {EXE_ROW(fn::AI::fn_A00C40), "lanec_ai", "function_A00C40", GAME_REGISTERS(function_A00C40)},
    {EXE_ROW(fn::AI::fn_A00CF0), "lanec_ai", "function_A00CF0", GAME_REGISTERS(function_A00CF0)},
    {EXE_ROW(fn::AI::fn_A00DD0), "lanec_ai", "function_A00DD0", GAME_REGISTERS(function_A00DD0)},
    {EXE_ROW(fn::AI::fn_A00E80), "lanec_ai", "function_A00E80", GAME_REGISTERS(function_A00E80)},
    {EXE_ROW(fn::AI::fn_A00FB0), "lanec_ai", "function_A00FB0", GAME_REGISTERS(function_A00FB0)},
    {EXE_ROW(fn::AI::fn_A00FF0), "lanec_ai", "function_A00FF0", GAME_REGISTERS(function_A00FF0)},
    {EXE_ROW(fn::AI::fn_A01020), "lanec_ai", "function_A01020", GAME_REGISTERS(function_A01020)},
    {EXE_ROW(fn::AI::fn_A017E0), "lanec_ai", "function_A017E0", GAME_CDECL(function_A017E0)},
    {EXE_ROW(fn::AI::fn_A01810), "lanec_ai", "function_A01810", GAME_CDECL(function_A01810)},
    {EXE_ROW(fn::AI::fn_A018C0), "lanec_ai", "function_A018C0", GAME_REGISTERS(function_A018C0)},
    {EXE_ROW(fn::AI::fn_A018F0), "lanec_ai", "function_A018F0", GAME_REGISTERS(function_A018F0)},
    {s32(game::exe::fn::shared::fn_A01A00), "lanec_ai", "sub_A01A00", enter_A01A00},
    {EXE_ROW(fn::AI::fn_A01A90), "lanec_ai", "function_A01A90", GAME_REGISTERS(function_A01A90)},
    {EXE_ROW(fn::AI::fn_A01B30), "lanec_ai", "function_A01B30", GAME_REGISTERS(function_A01B30)},
    {EXE_ROW(fn::AI::fn_A01BB0), "lanec_ai", "function_A01BB0", GAME_REGISTERS(function_A01BB0)},
    {EXE_ROW(fn::AI::fn_A01C80), "lanec_ai", "function_A01C80", GAME_REGISTERS(function_A01C80)},
    {EXE_ROW(fn::AI::fn_A01D20), "lanec_ai", "function_A01D20", GAME_REGISTERS(function_A01D20)},
    {EXE_ROW(fn::AI::fn_A01DA0), "lanec_ai", "function_A01DA0", GAME_REGISTERS(function_A01DA0)},
    {EXE_ROW(fn::AI::fn_A01F30), "lanec_ai", "function_A01F30", GAME_REGISTERS(function_A01F30)},
    {EXE_ROW(fn::AI::fn_A01FA0), "lanec_ai", "function_A01FA0", GAME_REGISTERS(function_A01FA0)},
    {EXE_ROW(fn::other::BSP_AiDebug_NameOrEmpty), "lanec_ai", "AiDebug_NameOrEmpty", GAME_MEMBER(AiDebug_NameOrEmpty)},
    {EXE_ROW(fn::AI::fn_A02730), "lanec_ai", "function_A02730", GAME_REGISTERS(function_A02730)},
    {EXE_ROW(fn::AI::fn_A02D90), "lanec_ai", "function_A02D90", GAME_REGISTERS(function_A02D90)},
};
extern "C" const x32::Fn k3a_00A00AB0 = GAME_CDECL(function_A00AB0); extern "C" void k3_00A00AB0(x32::Cpu& c) { k3a_00A00AB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00B10 = GAME_CDECL(function_A00B10); extern "C" void k3_00A00B10(x32::Cpu& c) { k3a_00A00B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00C40 = GAME_REGISTERS(function_A00C40); extern "C" void k3_00A00C40(x32::Cpu& c) { k3a_00A00C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00CF0 = GAME_REGISTERS(function_A00CF0); extern "C" void k3_00A00CF0(x32::Cpu& c) { k3a_00A00CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00DD0 = GAME_REGISTERS(function_A00DD0); extern "C" void k3_00A00DD0(x32::Cpu& c) { k3a_00A00DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00E80 = GAME_REGISTERS(function_A00E80); extern "C" void k3_00A00E80(x32::Cpu& c) { k3a_00A00E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00FB0 = GAME_REGISTERS(function_A00FB0); extern "C" void k3_00A00FB0(x32::Cpu& c) { k3a_00A00FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A00FF0 = GAME_REGISTERS(function_A00FF0); extern "C" void k3_00A00FF0(x32::Cpu& c) { k3a_00A00FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01020 = GAME_REGISTERS(function_A01020); extern "C" void k3_00A01020(x32::Cpu& c) { k3a_00A01020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A017E0 = GAME_CDECL(function_A017E0); extern "C" void k3_00A017E0(x32::Cpu& c) { k3a_00A017E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01810 = GAME_CDECL(function_A01810); extern "C" void k3_00A01810(x32::Cpu& c) { k3a_00A01810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A018C0 = GAME_REGISTERS(function_A018C0); extern "C" void k3_00A018C0(x32::Cpu& c) { k3a_00A018C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A018F0 = GAME_REGISTERS(function_A018F0); extern "C" void k3_00A018F0(x32::Cpu& c) { k3a_00A018F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01A90 = GAME_REGISTERS(function_A01A90); extern "C" void k3_00A01A90(x32::Cpu& c) { k3a_00A01A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01B30 = GAME_REGISTERS(function_A01B30); extern "C" void k3_00A01B30(x32::Cpu& c) { k3a_00A01B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01BB0 = GAME_REGISTERS(function_A01BB0); extern "C" void k3_00A01BB0(x32::Cpu& c) { k3a_00A01BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01C80 = GAME_REGISTERS(function_A01C80); extern "C" void k3_00A01C80(x32::Cpu& c) { k3a_00A01C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01D20 = GAME_REGISTERS(function_A01D20); extern "C" void k3_00A01D20(x32::Cpu& c) { k3a_00A01D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01DA0 = GAME_REGISTERS(function_A01DA0); extern "C" void k3_00A01DA0(x32::Cpu& c) { k3a_00A01DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01F30 = GAME_REGISTERS(function_A01F30); extern "C" void k3_00A01F30(x32::Cpu& c) { k3a_00A01F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A01FA0 = GAME_REGISTERS(function_A01FA0); extern "C" void k3_00A01FA0(x32::Cpu& c) { k3a_00A01FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A02010 = GAME_MEMBER(AiDebug_NameOrEmpty); extern "C" void k3_00A02010(x32::Cpu& c) { k3a_00A02010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A02730 = GAME_REGISTERS(function_A02730); extern "C" void k3_00A02730(x32::Cpu& c) { k3a_00A02730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A02D90 = GAME_REGISTERS(function_A02D90); extern "C" void k3_00A02D90(x32::Cpu& c) { k3a_00A02D90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
