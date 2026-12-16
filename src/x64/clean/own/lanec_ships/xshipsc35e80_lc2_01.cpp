// xshipsc35e80_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc35e80_lc2_calls.h"

namespace game::xshipsc35e80_lc2 {
namespace {
// C35E80
// to polish: 34 places without a name, block left with break, long
bool DYN_ConvexHull_CleanupPoints(Object_1* out, u32 count, Object_2* source, s32 stride, u32* countOut, float epsilon, Vec3* scaleOut) {
    *countOut = 0u;
    if (scaleOut) {
        scaleOut->x = 1.0f;
        scaleOut->y = 1.0f;
        scaleOut->z = 1.0f;
    }
    Object_3 local{};
    at<float>(&local, 0) = 3.4028235e+38f;
    local.field_4 = 3.4028235e+38f;
    local.field_8 = 3.4028235e+38f;
    Object_5 local2{};
    at<float>(&local2, 0) = -3.4028235e+38f;
    local2.field_4 = -3.4028235e+38f;
    local2.field_8 = -3.4028235e+38f;
    if (count != 0u) {
        s32 value = -s32(addressOf(source));
        const s32 value2 = -stride;
        auto* object = source;
        u32 value3 = count;
        s32 value4{};
        float x_0{};
        for (;;) {
            auto* object2 = as<Object_4>(advance(&local, value));
            auto* object3 = advance(object, stride);
            const s32 value5 = value + value2;
            auto* object4 = as<Object_6>(advance(&local2, value));
            s32 value6 = 3;
            for (;;) {
                x_0 = object->field_0;
                if (at<float>(object2, s32(addressOf(object))) > x_0) at<float>(object2, s32(addressOf(object))) = x_0;
                if (x_0 > at<float>(object4, s32(addressOf(object)))) at<float>(object4, s32(addressOf(object))) = x_0;
                object = advance(object, 4);
                value4 = value6 - 1;
                if (value6 == 1) break;
                value6 = value4;
            }
            const u32 value7 = value3 - 1;
            if (value3 == 1u) break;
            value = value5;
            object = object3;
            value3 = value7;
        }
    }
    const float x = at<float>(&local, 0);
    float x2 = at<float>(&local2, 0) - x;
    const float x_4 = local.field_4;
    float x3 = local2.field_4 - x_4;
    const float x_8 = local.field_8;
    float x4 = local2.field_8 - x_8;
    at<float>(&local, 0) = x + x2 * 0.5f;
    local.field_4 = x_4 + x3 * 0.5f;
    local.field_8 = x_8 + x4 * 0.5f;
    if (1e-06f > x2 || 1e-06f > x3 || 1e-06f > x4 || count < 3u) {
        float x5 = x2 > 1e-06f && 3.4028235e+38f > x2 ? x2 : 3.4028235e+38f;
        if (x3 > 1e-06f && x5 > x3) x5 = x3;
        if (x4 > 1e-06f && x5 > x4) x5 = x4;
        if (x5 != 3.4028235e+38f) {
            if (1e-06f > x2) x2 = x5 * 0.05f;
            if (1e-06f > x3) x3 = x5 * 0.05f;
            if (1e-06f > x4) x4 = 0.05f * x5;
        }
        else {
            x2 = 0.01f;
            x4 = 0.01f;
            x3 = 0.01f;
        }
        const float x6 = at<float>(&local, 0);
        *countOut = 8u;
        const float x7 = x6 - x2;
        out->field_0 = x7;
        const float x_42 = local.field_4;
        const float x8 = x2 + x6;
        const float x9 = x_42 - x3;
        out->field_4 = x9;
        const float x_82 = local.field_8;
        const float x10 = x3 + x_42;
        const float x11 = x_82 - x4;
        out->field_8 = x11;
        out->field_C = x8;
        out->field_14 = x11;
        out->field_10 = x9;
        out->field_20 = x11;
        out->field_18 = x8;
        out->field_1C = x10;
        out->field_2C = x11;
        const float x12 = x4 + x_82;
        out->field_24 = x7;
        out->field_28 = x10;
        out->field_30 = x7;
        out->field_34 = x9;
        out->field_38 = x12;
        out->field_3C = x8;
        out->field_40 = x9;
        out->field_44 = x12;
        out->field_48 = x8;
        out->field_4C = x10;
        out->field_50 = x12;
        out->field_54 = x7;
        out->field_58 = x10;
        out->field_5C = x12;
        return true;
    }
    if (scaleOut) {
        scaleOut->x = x2;
        scaleOut->y = x3;
        scaleOut->z = x4;
        at<float>(&local2, 0) = 1.0f / x2;
        local2.field_4 = 1.0f / x3;
        local2.field_8 = 1.0f / x4;
        at<float>(&local, 0) = at<float>(&local2, 0) * at<float>(&local, 0);
        local.field_4 = local2.field_4 * local.field_4;
        local.field_8 = local2.field_8 * local.field_8;
    }
    if (count != 0u) {
        const float x_83 = local.field_8;
        float x13{};
        float x14{};
        Object_1* object5{};
        u32 value8{};
        float x15{};
        float x16{};
        float x17{};
        float x18{};
        bool leave{};
        u32 countOut2{};
        float x19{};
        float x_43{};
        Vec3* p{};
        for (;;) {
            auto* object6 = advance(source, stride);
            float x_02 = source->field_0;
            float x_44 = source->field_4;
            float x_84 = source->field_8;
            if (scaleOut) {
                x_02 = x_02 * at<float>(&local2, 0);
                x_44 *= local2.field_4;
                x_84 *= local2.field_8;
            }
            do {
                countOut2 = *countOut;
                if (countOut2 == 0u) {
                    value8 = 0u;
                    if (value8 != countOut2) break;
                }
                else {
                    object5 = out;
                    value8 = 0u;
                    leave = false;
                    do {
                        if (epsilon > std::fabs(object5->field_0 - x_02) && epsilon > std::fabs(object5->field_4 - x_44) && epsilon > std::fabs(object5->field_8 - x_84)) {
                            leave = true;
                            break;
                        }
                        ++value8;
                        object5 = advance(object5, 12);
                    } while (value8 < countOut2);
                    if (!leave) {
                        if (value8 != countOut2) break;
                    }
                    else {
                        x16 = at<float>(&local, 0);
                        x_43 = local.field_4;
                        x15 = x_44 - x_43;
                        x17 = x_02 - x16;
                        x18 = x_84 - x_83;
                        x19 = object5->field_4 - x_43;
                        x13 = object5->field_0 - x16;
                        x14 = object5->field_8 - x_83;
                        if (x18 * x18 + x15 * x15 + x17 * x17 > x14 * x14 + x19 * x19 + x13 * x13) {
                            object5->field_0 = x_02;
                            object5->field_4 = x_44;
                            object5->field_8 = x_84;
                            if (value8 != countOut2) break;
                        }
                        else if (value8 != countOut2) break;
                    }
                }
                p = as<Vec3>(advance(out, s32(countOut2) * 12));
                p->x = x_02;
                p->y = x_44;
                p->z = x_84;
                *countOut = countOut2 + 1;
            } while (false);
            const u32 value9 = count - 1;
            if (count == 1u) break;
            source = object6;
            count = value9;
        }
    }
    const u32 countOut3 = *countOut;
    at<float>(&local, 0) = 3.4028235e+38f;
    local.field_4 = 3.4028235e+38f;
    local.field_8 = 3.4028235e+38f;
    at<float>(&local2, 0) = -3.4028235e+38f;
    local2.field_4 = -3.4028235e+38f;
    local2.field_8 = -3.4028235e+38f;
    if (countOut3 != 0u) {
        u32 countOut4 = *countOut;
        s32 value10 = -s32(addressOf(out));
        auto* object7 = out;
        float x_03{};
        s32 value11{};
        for (;;) {
            auto* object8 = as<Object_4>(advance(&local, value10));
            s32 value12 = 3;
            for (;;) {
                x_03 = object7->field_0;
                if (at<float>(object8, s32(addressOf(object7))) > x_03) at<float>(object8, s32(addressOf(object7))) = x_03;
                if (x_03 > at<float>(&local2, value10 + s32(addressOf(object7)))) at<float>(&local2, value10 + s32(addressOf(object7))) = x_03;
                object7 = advance(object7, 4);
                value11 = value12 - 1;
                if (value12 == 1) break;
                value12 = value11;
            }
            value10 -= 12;
            const u32 value13 = countOut4 - 1;
            if (countOut4 == 1u) break;
            countOut4 = value13;
        }
    }
    const float x20 = at<float>(&local, 0);
    float x21 = at<float>(&local2, 0) - x20;
    const float x_45 = local.field_4;
    float x22 = local2.field_4 - x_45;
    const float x_85 = local.field_8;
    float x23 = local2.field_8 - x_85;
    if (!(1e-06f > x21) && !(1e-06f > x22) && !(1e-06f > x23) && *countOut >= 3u) return true;
    const float x24 = x20 + x21 * 0.5f;
    const float x25 = x_45 + x22 * 0.5f;
    const float x26 = x_85 + 0.5f * x23;
    float x27 = x21 >= 1e-06f && 3.4028235e+38f > x21 ? x21 : 3.4028235e+38f;
    if (x22 >= 1e-06f && x27 > x22) x27 = x22;
    if (x23 >= 1e-06f && x27 > x23) x27 = x23;
    if (x27 != 3.4028235e+38f) {
        if (1e-06f > x21) x21 = x27 * 0.05f;
        if (1e-06f > x22) x22 = x27 * 0.05f;
        if (1e-06f > x23) x23 = 0.05f * x27;
    }
    else {
        x21 = 0.01f;
        x22 = 0.01f;
        x23 = 0.01f;
    }
    const float x28 = x24 - x21;
    out->field_0 = x28;
    const float x29 = x21 + x24;
    const float x30 = x25 - x22;
    out->field_4 = x30;
    const float x31 = x22 + x25;
    const float x33 = x26 - x23;
    out->field_8 = x33;
    out->field_C = x29;
    out->field_14 = x33;
    out->field_10 = x30;
    out->field_20 = x33;
    out->field_18 = x29;
    out->field_1C = x31;
    out->field_2C = x33;
    const float x34 = x23 + x26;
    out->field_24 = x28;
    out->field_28 = x31;
    out->field_30 = x28;
    out->field_34 = x30;
    out->field_38 = x34;
    out->field_3C = x29;
    out->field_40 = x30;
    out->field_44 = x34;
    out->field_48 = x29;
    out->field_4C = x31;
    out->field_50 = x34;
    out->field_54 = x28;
    out->field_58 = x31;
    out->field_5C = x34;
    *countOut = 8u;
    return true;
}

// ---- functions whose arguments come in registers
void enter_C35E80(Cpu& c) { enterPrivate(c, 6, [&] { return DYN_ConvexHull_CleanupPoints(incoming<Object_1*>(c.edx), incomingArgument<u32>(c, 0), incomingArgument<Object_2*>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<u32*>(c, 3), incomingArgument<float>(c, 4), incomingArgument<Vec3*>(c, 5)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::DYN_ConvexHull_CleanupPoints_00C35E80), "lanec_ships", "DYN_ConvexHull_CleanupPoints", enter_C35E80},
};
const bool installed = install(rows);
}  // namespace
}
