// xphysicsc48fd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc48fd0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysicsc48fd0e {
namespace {
// C48FD0
// to polish: 13 places without a name
s32 DynGeneralConvexIntersect_ConstructGlobal() {
    g_109EA48 = kTable_GeneralConvexIntersect_Dyn;
    call(imported(kImport_InitializeCriticalSectionAndSpinCount), 0, {game::exe::var::data::data_109ECC0, 10000});
    g_109EA50 = 0.0;
    g_109EA58 = 1.0;
    g_109EA60 = 0.0;
    g_109EA68 = 0.0;
    g_109EA70 = -1.0;
    g_109EAB8 = -1.0;
    g_109EAD0 = -1.0;
    g_109EAD8 = -1.0;
    g_109EAF0 = -1.0;
    g_109EB08 = -1.0;
    g_109EB78 = -1.0;
    g_109EB90 = -1.0;
    g_109EBA8 = -1.0;
    g_109EBB0 = -1.0;
    g_109EBC8 = -1.0;
    g_109EBE0 = -1.0;
    g_109EBE8 = -1.0;
    g_109EC00 = -1.0;
    g_109EC18 = -1.0;
    g_109EC30 = -1.0;
    g_109EC48 = -1.0;
    g_109EC50 = -1.0;
    g_109EC60 = -1.0;
    g_109EC68 = -1.0;
    g_109EC78 = -1.0;
    g_109EC80 = -1.0;
    g_109EC88 = -1.0;
    g_109EC90 = -1.0;
    g_109ECA0 = -1.0;
    g_109ECA8 = -1.0;
    g_109ECB8 = -1.0;
    g_109EA78 = 0.0;
    g_109EA80 = 0.0;
    g_109EA98 = 0.0;
    g_109EAA0 = 0.0;
    g_109EAB0 = 0.0;
    g_109EAC8 = 0.0;
    g_109EAE0 = 0.0;
    g_109EAE8 = 0.0;
    g_109EAF8 = 0.0;
    g_109EB18 = 0.0;
    g_109EB20 = 0.0;
    g_109EB38 = 0.0;
    g_109EB60 = 0.0;
    g_109EB98 = 0.0;
    g_109EBC0 = 0.0;
    g_109EBF0 = 0.0;
    g_109EBF8 = 0.0;
    g_109EC10 = 0.0;
    g_109EC38 = 0.0;
    g_109EC70 = 0.0;
    g_109EC98 = 0.0;
    g_109EA88 = 1.0;
    g_109EA90 = 1.0;
    g_109EAA8 = 1.0;
    g_109EAC0 = 1.0;
    g_109EB00 = 1.0;
    g_109EB10 = 1.0;
    g_109EB28 = 1.0;
    g_109EB30 = 1.0;
    g_109EB40 = 1.0;
    g_109EB48 = 1.0;
    g_109EB50 = 1.0;
    g_109EB58 = 1.0;
    g_109EB68 = 1.0;
    g_109EB70 = 1.0;
    g_109EB80 = 1.0;
    g_109EB88 = 1.0;
    g_109EBA0 = 1.0;
    g_109EBB8 = 1.0;
    g_109EBD0 = 1.0;
    g_109EBD8 = 1.0;
    g_109EC08 = 1.0;
    g_109EC20 = 1.0;
    g_109EC28 = 1.0;
    g_109EC40 = 1.0;
    g_109EC58 = 1.0;
    g_109ECB0 = 1.0;
    auto* object = pointer<Object_1>(game::exe::var::data::data_109EA60);
    for (;;) {
        const double value = at<double>(object, -8);
        const double value2 = at<double>(object, -16);
        const double value_0 = object->field_0;
        const double value3 = 1.0 / std::sqrt(value * value + value2 * value2 + value_0 * value_0);
        object = advance(object, 24);
        at<double>(object, -40) = value3 * at<double>(object, -40);
        at<double>(object, -32) *= value3;
        at<double>(object, -24) = value3 * at<double>(object, -24);
        if (s32(addressOf(object)) >= s32(game::exe::var::data::data_109ECD0)) return s32(game::exe::var::physics::convexTest);
    }
}

// C49230
// to polish: long
void DYN_BoxBox_BuildFaceContacts(Object_2* object, s32 arg1) {
    const s32 value_18 = object->field_164.field_18;
    Object_5 local{};
    local.field_48.address = addressOf(&object->items_0[value_18 * 3 + 48]);
    auto* object2 = as<Object_8>(advance(object, (value_18 * 3 + 6) * 16));
    const s32 value = addressOf(advance(object, (3 - value_18) * 48));
    local.field_10 = floatOf(addressOf(advance(object, (17 - value_18) * 12)));
    s32 value_0{};
    s32 value_02{};
    s32 value_03{};
    if (arg1 == 0) {
        value_02 = value + 12;
        value_03 = value + 24;
        local.field_14 = 2;
        value_0 = 1;
    }
    else {
        const s32 value2 = arg1 - 1;
        if (arg1 == 1) {
            value_03 = value + 24;
            local.field_14 = 2;
            value_0 = 0;
            value_02 = value;
        }
        else if (value2 == 1) {
            value_03 = value + 12;
            local.field_14 = 1;
            value_0 = 0;
            value_02 = value;
        }
        else {
            value_02 = bitsOf(local.field_0);
            value_03 = bitsOf(local.field_0);
            value_0 = bitsOf(local.field_0);
        }
    }
    const s32 value_04 = bitsOf(object->items_0[55]);
    s32 value_05{};
    if (value_04 == 0) {
        local.field_18 = 2;
        value_05 = 1;
    }
    else {
        const s32 value3 = value_04 - 1;
        if (value_04 == 1) {
            local.field_18 = 2;
            value_05 = 0;
        }
        else {
            value_05 = value3 - 1;
            if (value3 == 1) {
                local.field_18 = 1;
            }
            else {
                value_05 = bitsOf(local.field_0);
            }
        }
    }
    struct { Object_6 part; u8 rest[24]; } local2_{};
    Object_6& local2 = local2_.part;
    local2.field_0 = object->items_0[56];
    local2.field_4 = object->items_0[57];
    local2.field_8 = object->items_0[58];
    const s32 value_10 = bitsOf(local.field_10);
    local.field_10 = float(pointer<Object_9>(value_10)->items_0[value_0] * 2.0);
    const double value_102 = local.field_10;
    local.field_0 = float(pointer<Object_10>(value_02)->field_0 * value_102);
    local.field_4 = float(pointer<Object_10>(value_02)->field_4 * value_102);
    local.field_8 = float(value_102 * pointer<Object_10>(value_02)->field_8);
    local.field_20 = float(double(object->items_0[56]) + local.field_0);
    local.field_24 = float(double(object->items_0[57]) + local.field_4);
    local.field_28 = float(double(object->items_0[58]) + local.field_8);
    local.field_10 = float(2.0 * pointer<Object_9>(value_10)->items_0[local.field_14]);
    const double value_103 = local.field_10;
    local.field_1C = float(value_103);
    local.field_10 = pointer<Object_10>(value_03)->field_0;
    const double value_104 = local.field_10;
    const double value_1C = local.field_1C;
    local.field_0 = float(value_104 * value_1C);
    local.field_10 = pointer<Object_10>(value_03)->field_4;
    const double value_105 = local.field_10;
    local.field_4 = float(value_105 * value_1C);
    local.field_10 = pointer<Object_10>(value_03)->field_8;
    const double value_106 = local.field_10;
    local.field_8 = float(value_1C * value_106);
    local.field_2C = float(double(local.field_0) + local.field_20);
    local.field_30 = float(double(local.field_4) + local.field_24);
    local.field_34 = float(double(local.field_8) + local.field_28);
    local.field_10 = float(value_103);
    const double value_107 = local.field_10;
    local.field_0 = float(value_104 * value_107);
    local.field_4 = float(value_105 * value_107);
    local.field_8 = float(value_106 * value_107);
    local.field_38 = float(double(object->items_0[56]) + local.field_0);
    local.field_3C = float(double(object->items_0[57]) + local.field_4);
    local.field_40 = float(double(object->items_0[58]) + local.field_8);
    local.field_0 = float(double(local2.field_0) - object2->field_24);
    local.field_4 = float(double(local2.field_4) - object2->field_28);
    local.field_8 = float(double(local2.field_8) - object2->field_2C);
    local.field_10 = object2->field_4;
    local.field_1C = object2->field_0;
    local.field_14 = bitsOf(object2->field_8);
    const double value_108 = local.field_10;
    const double value_4 = local.field_4;
    const double value_1C2 = local.field_1C;
    const double value_06 = local.field_0;
    const double value_14 = floatOf(local.field_14);
    local2.field_0 = float(value_1C2 * value_06 + value_108 * value_4 + value_14 * local.field_8);
    const double value4 = object2->field_10 * value_4 + value_06 * object2->field_C + double(object2->field_14) * local.field_8;
    local2.field_4 = float(value4);
    const double value5 = value_06 * object2->field_18 + value_4 * object2->field_1C + double(object2->field_20) * local.field_8;
    local2.field_8 = float(value5);
    local.field_0 = float(double(local.field_20) - object2->field_24);
    local.field_4 = float(double(local.field_24) - object2->field_28);
    local.field_8 = float(double(local.field_28) - object2->field_2C);
    const double value_42 = local.field_4;
    const double value_07 = local.field_0;
    local2.field_C = float(value_1C2 * value_07 + value_108 * value_42 + value_14 * local.field_8);
    const double value6 = object2->field_10 * value_42 + value_07 * object2->field_C + double(object2->field_14) * local.field_8;
    local2.field_10 = float(value6);
    const double value7 = value_07 * object2->field_18 + value_42 * object2->field_1C + double(object2->field_20) * local.field_8;
    local2.field_14 = float(value7);
    local.field_0 = float(double(local.field_2C) - object2->field_24);
    local.field_4 = float(double(local.field_30) - object2->field_28);
    local.field_8 = float(double(local.field_34) - object2->field_2C);
    const double value_43 = local.field_4;
    const double value_08 = local.field_0;
    local2.field_18 = float(value_1C2 * value_08 + value_108 * value_43 + value_14 * local.field_8);
    const double value8 = object2->field_10 * value_43 + value_08 * object2->field_C + double(object2->field_14) * local.field_8;
    local2.field_1C = float(value8);
    const double value9 = value_08 * object2->field_18 + value_43 * object2->field_1C + double(object2->field_20) * local.field_8;
    local2.field_20 = float(value9);
    local.field_0 = float(double(local.field_38) - object2->field_24);
    local.field_4 = float(double(local.field_3C) - object2->field_28);
    local.field_8 = float(double(local.field_40) - object2->field_2C);
    const double value_44 = local.field_4;
    const double value_09 = local.field_0;
    const double value_8 = local.field_8;
    auto* child_48 = local.field_48.get();
    const double child_482 = child_48[value_05];
    const s32 value_182 = local.field_18;
    local2.field_24 = float(value_14 * value_8 + value_1C2 * value_09 + value_108 * value_44);
    local.field_0 = float(child_482);
    auto* dyn = &object->field_164;
    const double value10 = object2->field_10 * value_44 + value_09 * object2->field_C;
    const double value_142 = object2->field_14;
    local.field_4 = child_48[value_182];
    local2.field_28 = float(value10 + value_142 * value_8);
    const double value11 = value_09 * object2->field_18 + value_44 * object2->field_1C + value_8 * object2->field_20;
    local2.field_2C = float(value11);
    exe::DYN_BoxBox_ClipQuadToRectangle(dyn, &local2, value_182, &local2.field_30, &local, value_05);
    at<s32>(pointer<u8>(bitsOf(object->items_0[54])), 0) = 0;
    const s32 value12 = s32(bitsOf(object->items_0[54])) + 4;
    const s32 value_010 = dyn->field_0;
    local.field_1C = floatOf(value12);
    local.field_10 = 0.0f;
    if (value_010 > 0) {
        local.field_18 = 0;
        Object_11* object3 = pointer<Object_11>(value12 + 20);
        local.field_14 = addressOf(&local2.field_38);
        auto* object4 = &object->field_10C;
        s32 value13{};
        s32 value_011{};
        do {
            const s32 value_012 = bitsOf(object->items_0[55]);
            at<double>(&local, 0) = local.field_48.get()[value_012];
            const double absFloat = exe::Math_AbsFloat(at<s32>(&local2.field_30, (value_012 + local.field_18) * 4));
            const s32 value_143 = local.field_14;
            local.field_44 = float(at<double>(&local, 0) - absFloat);
            const double value_442 = local.field_44;
            if (!(-0.009999999776482582 > value_442)) {
                local.field_14 = bitsOf(at<float>(pointer<Object_7>(value_143), -4));
                local.field_44 = at<float>(pointer<Object_7>(value_143), -8);
                local.field_0 = pointer<Object_7>(value_143)->field_0;
                const double value_443 = local.field_44;
                const double value_144 = floatOf(local.field_14);
                const double value_013 = local.field_0;
                const double value_24 = object2->field_24;
                const double value14 = value_443 * object2->field_0 + value_144 * object2->field_C + value_013 * object2->field_18 + value_24;
                at<float>(object4, -8) = float(value14);
                const double value_28 = object2->field_28;
                const double value15 = object2->field_10 * value_144 + value_443 * object2->field_4 + object2->field_1C * value_013 + value_28;
                at<float>(object4, -4) = float(value15);
                const double value_2C = object2->field_2C;
                const double value16 = value_443 * object2->field_8 + value_144 * object2->field_14 + value_013 * object2->field_20 + value_2C;
                object4->field_0 = float(value16);
                object3->field_4 = bitsOf(object->field_164.field_8);
                object3->field_8 = bitsOf(object->field_164.field_C);
                object3->field_C = bitsOf(object->field_164.field_10);
                local.field_0 = float(object->field_164.field_14 * 0.5 * value_442);
                const double value_014 = local.field_0;
                local.field_38 = float(object->field_164.field_8 * value_014);
                local.field_3C = float(object->field_164.field_C * value_014);
                local.field_40 = float(value_014 * object->field_164.field_10);
                local.field_20 = float(double(at<float>(object4, -8)) - local.field_38);
                local.field_24 = float(double(at<float>(object4, -4)) - local.field_3C);
                local.field_28 = float(double(object4->field_0) - local.field_40);
                local.field_0 = float(value_442 * 0.5);
                const double value_015 = local.field_0;
                local.field_0 = float(value_015);
                const double value_016 = local.field_0;
                local.field_2C = float(value_016 * object->field_164.field_8);
                const s32 value_1C3 = bitsOf(local.field_1C);
                local.field_30 = float(object->field_164.field_C * value_016);
                local.field_34 = float(value_016 * object->field_164.field_10);
                const double value_20 = local.field_20;
                local.field_7C = float(local.field_2C + value_20);
                local.field_80 = float(double(local.field_30) + local.field_24);
                local.field_84 = float(double(local.field_34) + local.field_28);
                local.field_4C = float(double(local.field_7C) - object->items_0[9]);
                local.field_50 = float(double(local.field_80) - object->items_0[10]);
                local.field_54 = float(double(local.field_84) - object->items_0[11]);
                const double value_50 = local.field_50;
                const double value_4C = local.field_4C;
                const double value_54 = local.field_54;
                const double value17 = object->items_0[2] * value_54 + object->items_0[0] * value_4C + object->items_0[1] * value_50;
                pointer<Object_12>(value_1C3)->field_0 = float(value17);
                const double value18 = object->items_0[4] * value_50 + object->items_0[3] * value_4C + object->items_0[5] * value_54;
                at<float>(object3, -16) = float(value18);
                const double value19 = value_4C * object->items_0[6] + value_50 * object->items_0[7] + value_54 * object->items_0[8];
                at<float>(object3, -12) = float(value19);
                local.field_0 = float(value_015);
                const double value_017 = local.field_0;
                local.field_70 = float(object->field_164.field_8 * value_017);
                local.field_74 = float(object->field_164.field_C * value_017);
                local.field_78 = float(value_017 * object->field_164.field_10);
                local.field_58 = float(value_20 - local.field_70);
                local.field_5C = float(double(local.field_24) - local.field_74);
                local.field_60 = float(double(local.field_28) - local.field_78);
                local.field_1C = floatOf(value_1C3 + 36);
                object3 = advance(object3, 36);
                local.field_64 = float(double(local.field_58) - object->items_0[21]);
                local.field_68 = float(double(local.field_5C) - object->items_0[22]);
                local.field_6C = float(double(local.field_60) - object->items_0[23]);
                const double value_68 = local.field_68;
                const double value_64 = local.field_64;
                const double value_6C = local.field_6C;
                const double value20 = object->items_0[14] * value_6C + object->items_0[13] * value_68 + value_64 * object->items_0[12];
                at<float>(object3, -44) = float(value20);
                const double value21 = object->items_0[16] * value_68 + value_64 * object->items_0[15] + object->items_0[17] * value_6C;
                at<float>(object3, -40) = float(value21);
                const double value22 = value_6C * object->items_0[20] + value_68 * object->items_0[19] + value_64 * object->items_0[18];
                at<float>(object3, -36) = float(value22);
                Object_13* child_0 = pointer<Object_13>(bitsOf(object->items_0[54]));
                ++child_0->field_0;
            }
            local.field_18 += 3;
            value13 = s32(bitsOf(local.field_10)) + 1;
            object4 = advance(object4, 12);
            value_011 = object->field_164.field_0;
            local.field_10 = floatOf(value13);
            local.field_14 = value_143 + 12;
        } while (value13 < value_011);
    }
}

// C4BC50
void DYN_SAPBroadPhaseManager2_ClearProxyPairs(Object_14* object, Object_15* object2) {
    s32 value = 0;
    bool leave{};
    while (value < object2->field_40) {
        Object_17* object3 = pointer<Object_17>(at<s32>(object2->field_3C, value * 4));
        auto* child_0 = object3->field_0.get();
        if (child_0 == object2) child_0 = object3->field_4.get();
        const s32 value_40 = child_0->field_40;
        if (value_40 > 0) {
            auto* child_3C = child_0->field_3C.get();
            s32 value2 = 0;
            for (;;) {
                leave = false;
                if (child_3C->items_0[0].get() == object3) break;
                ++value2;
                child_3C = advance(child_3C, 4);
                if (value2 >= value_40) {
                    leave = true;
                    break;
                }
            }
            if (!leave) exe::DYN_SAPProxy_RemovePairReferenceAt(child_0, value2);
        }
        object3->field_C->field_8.address = object3->field_8.address;
        object3->field_8->field_C.address = object3->field_C.address;
        object3->field_C.address = object->field_AC.address;
        --object->field_D0;
        ++value;
        object->field_AC.address = addressOf(object3);
    }
}

// C4BCD0
// to polish: block left with break
void DYN_SAPBroadPhaseManager2_ErasePair(Object_15* object, Object_15* object2, DYN* dyn) {
    auto* pair = exe::DYN_SAPProxy_FindPair(object2, object);
    if (!pair) return;
    do {
        const s32 value_40 = object->field_40;
        s32 value_402{};
        if (value_40 <= 0) {
            value_402 = object2->field_40;
            if (value_402 <= 0) break;
        }
        else {
            auto* child_3C = object->field_3C.get();
            s32 value = 0;
            bool leave = false;
            do {
                if (child_3C->items_0[0].get() == pair) {
                    leave = true;
                    break;
                }
                ++value;
                child_3C = advance(child_3C, 4);
            } while (value < value_40);
            if (!leave) {
                value_402 = object2->field_40;
                if (value_402 <= 0) break;
            }
            else {
                exe::DYN_SAPProxy_RemovePairReferenceAt(object, value);
                value_402 = object2->field_40;
                if (value_402 <= 0) break;
            }
        }
        auto* child_3C2 = object2->field_3C.get();
        s32 value2 = 0;
        bool leave2{};
        for (;;) {
            leave2 = false;
            if (child_3C2->items_0[0].get() == pair) break;
            ++value2;
            child_3C2 = advance(child_3C2, 4);
            if (value2 >= value_402) {
                leave2 = true;
                break;
            }
        }
        if (!leave2) exe::DYN_SAPProxy_RemovePairReferenceAt(object2, value2);
    } while (false);
    pair->field_C->field_8.address = pair->field_8.address;
    pair->field_8->field_C.address = pair->field_C.address;
    pair->field_C.address = dyn->field_AC.address;
    --dyn->field_D0;
    dyn->field_AC.address = addressOf(pair);
}

// C4BD60
// to polish: 24 places without a name
void DYN_SAPBroadPhaseManager2_ApplyPairDecision(DYN* self, DYN* dyn, Object_15* object, Object_15* object2, s32 arg2) {
    if (object2->field_1C == 0 || object->field_1C == 0) {
        const u32 value = (1u << s32(addressOf(self) & 0x1Fu)) & 3;
        const float x = at<float>(pointer<u8>(at<s32>(object, s32(value) * 4 + 44)), 0);
        const s32 value2 = (1u << s32(value & 0x1Fu)) & 3;
        if (!(at<float>(pointer<u8>(at<s32>(object2, s32(value) * 4 + 32)), 0) > x)) {
            const float x2 = at<float>(pointer<u8>(at<s32>(object2, s32(value) * 4 + 44)), 0);
            if (!(at<float>(pointer<u8>(at<s32>(object, s32(value) * 4 + 32)), 0) > x2)) {
                const float x3 = at<float>(pointer<u8>(at<s32>(object, value2 * 4 + 44)), 0);
                if (!(at<float>(pointer<u8>(at<s32>(object2, value2 * 4 + 32)), 0) > x3)) {
                    const float x4 = at<float>(pointer<u8>(at<s32>(object2, value2 * 4 + 44)), 0);
                    if (!(at<float>(pointer<u8>(at<s32>(object, value2 * 4 + 32)), 0) > x4)) {
                        if (u8(arg2) == 0) {
                            exe::DYN_SAPBroadPhaseManager2_ErasePair(object2, object, dyn);
                        }
                        else {
                            exe::DYN_SAPBroadPhaseManager2_CreatePair(dyn, object2, object);
                        }
                    }
                }
            }
        }
    }
}

// C4BE10
// to polish: 82 places without a name, block left with break
void DYN_SAPBroadPhaseManager2_MoveAxisEndpoints(DYN* dyn, Object_19* object, DYN* dyn2) {
    s32 value{};
    do {
        at<float>(pointer<u8>(at<s32>(object, s32(addressOf(dyn2)) * 4 + 32)), 0) = object->items_4[s32(addressOf(dyn2))];
        at<float>(pointer<u8>(at<s32>(object, s32(addressOf(dyn2)) * 4 + 44)), 0) = at<float>(object, s32(addressOf(dyn2)) * 4 + 16);
        Object_20* object2 = pointer<Object_20>(at<s32>(object, s32(addressOf(dyn2)) * 4 + 32));
        auto* p = &object2->field_C;
        value = addressOf(advance(dyn, s32(addressOf(dyn2)) * 52 + 4));
        auto* p2 = (*p).get();
        Object_15* object3 = pointer<Object_15>(object2->field_4 & 0xFFFFFFFEu);
        const float x_0 = object2->field_0;
        if (addressOf(p2) != u32(value + 32)) {
            auto* child_C = object2;
            while (x_0 > p2->field_0) {
                const u32 value_4 = p2->field_4;
                if (!(value_4 & 1)) exe::DYN_SAPBroadPhaseManager2_ApplyPairDecision(dyn2, dyn, value_4 & 0xFFFFFFFEu, object3, 0);
                p2 = p2->field_C.get();
                child_C = child_C->field_C.get();
                if (addressOf(p2) == u32(value + 32)) break;
            }
            if (child_C != object2) {
                if (child_C->field_C.get() == object2) break;
                object2->field_8->field_C.address = (*p).address;
                (*p)->field_8.address = object2->field_8.address;
                (*p).address = child_C->field_C.address;
                object2->field_8.address = addressOf(child_C);
                child_C->field_C->field_8.address = addressOf(object2);
                child_C->field_C.address = addressOf(object2);
                break;
            }
        }
        auto* child_8 = object2->field_8.get();
        if (addressOf(child_8) != u32(value + 16)) {
            auto* child_82 = object2;
            while (child_8->field_0 > x_0) {
                const u32 value_42 = child_8->field_4;
                Object_15* object4 = pointer<Object_15>(value_42 & 0xFFFFFFFEu);
                if (!(value_42 & 1) && (object3->field_1C == 0 || object4->field_1C == 0)) {
                    const u32 value2 = (1u << s32(addressOf(dyn2) & 0x1Fu)) & 3;
                    const float x = at<float>(pointer<u8>(at<s32>(object4, s32(value2) * 4 + 44)), 0);
                    const s32 value3 = (1u << s32(value2 & 0x1Fu)) & 3;
                    if (!(at<float>(pointer<u8>(at<s32>(object3, s32(value2) * 4 + 32)), 0) > x)) {
                        const float x2 = at<float>(pointer<u8>(at<s32>(object3, s32(value2) * 4 + 44)), 0);
                        if (!(at<float>(pointer<u8>(at<s32>(object4, s32(value2) * 4 + 32)), 0) > x2)) {
                            const float x3 = at<float>(pointer<u8>(at<s32>(object4, value3 * 4 + 44)), 0);
                            if (!(at<float>(pointer<u8>(at<s32>(object3, value3 * 4 + 32)), 0) > x3)) {
                                const float x4 = at<float>(pointer<u8>(at<s32>(object3, value3 * 4 + 44)), 0);
                                if (!(at<float>(pointer<u8>(at<s32>(object4, value3 * 4 + 32)), 0) > x4)) {
                                    exe::DYN_SAPBroadPhaseManager2_CreatePair(dyn, object3, object4);
                                }
                            }
                        }
                    }
                }
                child_8 = child_8->field_8.get();
                child_82 = child_82->field_8.get();
                if (addressOf(child_8) == u32(value + 16)) break;
            }
            if (child_82 != object2 && child_82->field_8.get() != object2) {
                object2->field_8->field_C.address = (*p).address;
                (*p)->field_8.address = object2->field_8.address;
                (*p).address = addressOf(child_82);
                object2->field_8.address = child_82->field_8.address;
                child_82->field_8->field_C.address = addressOf(object2);
                child_82->field_8.address = addressOf(object2);
            }
        }
    } while (false);
    Object_21* object5 = pointer<Object_21>(at<s32>(object, s32(addressOf(dyn2)) * 4 + 44));
    auto* child_C2 = object5->field_C.get();
    Object_15* object6 = pointer<Object_15>(object5->field_4 & 0xFFFFFFFEu);
    const float x_02 = object5->field_0;
    if (addressOf(child_C2) != u32(value + 32)) {
        auto* child_C3 = object5;
        while (x_02 > child_C2->field_0) {
            const u32 value_43 = child_C2->field_4;
            Object_15* object7 = pointer<Object_15>(value_43 & 0xFFFFFFFEu);
            if (value_43 & 1 && (object6->field_1C == 0 || object7->field_1C == 0)) {
                const u32 value4 = (1u << s32(addressOf(dyn2) & 0x1Fu)) & 3;
                const float x5 = at<float>(pointer<u8>(at<s32>(object7, s32(value4) * 4 + 44)), 0);
                const s32 value5 = (1u << s32(value4 & 0x1Fu)) & 3;
                if (!(at<float>(pointer<u8>(at<s32>(object6, s32(value4) * 4 + 32)), 0) > x5)) {
                    const float x6 = at<float>(pointer<u8>(at<s32>(object6, s32(value4) * 4 + 44)), 0);
                    if (!(at<float>(pointer<u8>(at<s32>(object7, s32(value4) * 4 + 32)), 0) > x6)) {
                        const float x7 = at<float>(pointer<u8>(at<s32>(object7, value5 * 4 + 44)), 0);
                        if (!(at<float>(pointer<u8>(at<s32>(object6, value5 * 4 + 32)), 0) > x7)) {
                            const float x8 = at<float>(pointer<u8>(at<s32>(object6, value5 * 4 + 44)), 0);
                            if (!(at<float>(pointer<u8>(at<s32>(object7, value5 * 4 + 32)), 0) > x8)) {
                                exe::DYN_SAPBroadPhaseManager2_CreatePair(dyn, object6, object7);
                            }
                        }
                    }
                }
            }
            child_C3 = child_C3->field_C.get();
            child_C2 = child_C2->field_C.get();
            if (addressOf(child_C2) == u32(value + 32)) break;
        }
        if (object5 != child_C3) {
            if (child_C3->field_C.get() == object5) return;
            object5->field_8->field_C.address = object5->field_C.address;
            object5->field_C->field_8.address = object5->field_8.address;
            auto* child_C4 = child_C3->field_C.get();
            object5->field_8.address = addressOf(child_C3);
            object5->field_C.address = addressOf(child_C4);
            child_C3->field_C->field_8.address = addressOf(object5);
            child_C3->field_C.address = addressOf(object5);
            return;
        }
    }
    auto* child_83 = object5->field_8.get();
    Object_21* object8 = pointer<Object_21>(value + 16);
    if (child_83 == object8) return;
    auto* child_84 = object5;
    while (child_83->field_0 > x_02) {
        const u32 value_44 = child_83->field_4;
        Object_15* object9 = pointer<Object_15>(value_44 & 0xFFFFFFFEu);
        if (value_44 & 1 && (object6->field_1C == 0 || object9->field_1C == 0)) {
            const u32 value6 = (1u << s32(addressOf(dyn2) & 0x1Fu)) & 3;
            const float x9 = at<float>(pointer<u8>(at<s32>(object9, s32(value6) * 4 + 44)), 0);
            const s32 value7 = (1u << s32(value6 & 0x1Fu)) & 3;
            if (!(at<float>(pointer<u8>(at<s32>(object6, s32(value6) * 4 + 32)), 0) > x9)) {
                const float x10 = at<float>(pointer<u8>(at<s32>(object6, s32(value6) * 4 + 44)), 0);
                if (!(at<float>(pointer<u8>(at<s32>(object9, s32(value6) * 4 + 32)), 0) > x10)) {
                    const float x11 = at<float>(pointer<u8>(at<s32>(object9, value7 * 4 + 44)), 0);
                    if (!(at<float>(pointer<u8>(at<s32>(object6, value7 * 4 + 32)), 0) > x11)) {
                        const float x12 = at<float>(pointer<u8>(at<s32>(object6, value7 * 4 + 44)), 0);
                        if (!(at<float>(pointer<u8>(at<s32>(object9, value7 * 4 + 32)), 0) > x12)) {
                            exe::DYN_SAPBroadPhaseManager2_ErasePair(object6, object9, dyn);
                        }
                    }
                }
            }
        }
        child_83 = child_83->field_8.get();
        child_84 = child_84->field_8.get();
        if (child_83 == object8) break;
    }
    if (child_84 == object5 || child_84->field_8.get() == object5) return;
    object5->field_8->field_C.address = object5->field_C.address;
    object5->field_C->field_8.address = object5->field_8.address;
    object5->field_C.address = addressOf(child_84);
    object5->field_8.address = child_84->field_8.address;
    child_84->field_8->field_C.address = addressOf(object5);
    child_84->field_8.address = addressOf(object5);
}

// C4C2A0
void DYN_SAPBroadPhaseManager2_InsertPending(DYN* dyn) {
    u32 value = 0u;
    while (value < dyn->field_240) {
        auto* object = dyn->field_23C.get()[s32(value)].get();
        exe::DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints(dyn, object, 0);
        exe::DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints(dyn, object, 1);
        exe::DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints(dyn, object, 2);
        exe::DYN_SAPBroadPhaseManager2_InsertAxisEndpoints(0, object, dyn);
        exe::DYN_SAPBroadPhaseManager2_InsertAxisEndpoints(1, object, dyn);
        exe::DYN_SAPBroadPhaseManager2_MoveAxisEndpoints(dyn, object, 2);
        ++value;
        object->field_38 = 1;
    }
    dyn->field_240 = 0u;
}

// C4CDA0
Object_22* DYN_SAPProxy_Construct(DYN* self, s32 extra, Object_22* object, Object_23* object2) {
    object->dyn_0.address = addressOf(self);
    object->field_1C = u8(extra);
    object->field_4 = object2->field_0;
    object->field_8 = object2->field_4;
    object->field_C = object2->field_8;
    object->field_10 = object2->field_C;
    object->field_14 = object2->field_10;
    object->field_18 = object2->field_14;
    object->field_3C.address = 0;
    object->field_40 = 0u;
    object->field_44 = 0;
    object->field_44 = 10;
    auto* new_ = exe::operator_new(40);
    auto* p = new_;
    for (u32 i = 0u; i < object->field_40; ++i) {
        if (p) p[i] = object->field_3C.get()[i];
    }
    auto* child_3C = object->field_3C.get();
    if (child_3C) exe::free(child_3C);
    object->field_3C.address = addressOf(new_);
    object->field_38 = 0;
    return object;
}

// C4F040
// to polish: 7 places without a name
void Dyn_LCPSolver_PreStepGroup_Mode0(Dyn* self, Object_25* object, float x1) {
    self->field_EA68.address = addressOf(object);
    exe::Dyn_LCPSolver_SizeConstraintRowBlock(self, object->field_4 * 8);
    exe::Dyn_LCPSolver_BuildConstraintRows(self, x1);
    const s32 value_4 = self->field_4;
    self->field_EAA0 = value_4;
    if (value_4 > self->field_EA70) {
        auto* child_EA6C = self->field_EA6C.get();
        if (child_EA6C) exe::free(child_EA6C);
        self->field_EA6C.address = addressOf(exe::operator_new((highProductUnsigned(u32(value_4), 48u) != 0u ? -1 : 0) | value_4 * 48));
        self->field_EA70 = value_4;
    }
    s32 value = 0;
    s32 value2 = 0;
    while (value2 < self->field_EA70) {
        auto* child_EA6C2 = self->field_EA6C.get();
        at<float>(child_EA6C2, value + 8) = 0.0f;
        at<float>(child_EA6C2, value + 4) = 0.0f;
        at<float>(child_EA6C2, value) = 0.0f;
        auto* child_EA6C3 = self->field_EA6C.get();
        at<float>(child_EA6C3, value + 20) = 0.0f;
        at<float>(child_EA6C3, value + 16) = 0.0f;
        at<float>(child_EA6C3, value + 12) = 0.0f;
        auto* p = as<Vec3>(&self->field_EA6C->items_24[value]);
        p->z = 0.0f;
        p->y = 0.0f;
        p->x = 0.0f;
        auto* p2 = as<Vec3>(advance(self->field_EA6C.get(), value + 24));
        ++value2;
        p2->z = 0.0f;
        p2->y = 0.0f;
        p2->x = 0.0f;
        value += 48;
    }
    exe::Dyn_LCPSolver_ApplyWarmStart(self);
}

// C50310
Object_27* Dyn_Profile_ConstructRoot(Object_27* object) {
    const s32 allocate2 = addressOf(allocate(72u));
    s32 construct{};
    if (allocate2 == 0) {
        construct = 0;
    }
    else {
        construct = exe::Dyn_ProfileNode_Construct(kText_Root, allocate2, 0);
    }
    object->field_0 = construct;
    object->field_4 = construct;
    object->field_8 = 0;
    g_109E9F8.address = addressOf(object);
    std::memset(&object->field_C, 0, 144u);
    return object;
}

// C50390
s32 Dyn_ProfileNode_AppendChild(Object_28* object, s32 arg1, s32 arg2) {
    const s32 allocate2 = addressOf(allocate(72u));
    s32 construct{};
    if (allocate2 == 0) {
        construct = 0;
    }
    else {
        construct = exe::Dyn_ProfileNode_Construct(arg1, allocate2, arg2);
    }
    const u32 value_C = object->field_C;
    if (object->field_8 == value_C) {
        const u32 value = value_C * 2 + 2;
        object->field_C = value;
        auto* new_ = as<Object_29>(exe::operator_new(value * 4));
        auto* object2 = new_;
        for (u32 i = 0u; i < object->field_8; ++i) {
            if (object2) object2->items_0[i] = object->field_4->items_0[i];
        }
        auto* child_4 = object->field_4.get();
        if (child_4) exe::free(child_4);
        object->field_4.address = addressOf(new_);
    }
    auto* p = &object->field_4->items_0[s32(object->field_8)];
    if (p) *p = construct;
    ++object->field_8;
    const s32 value2 = at<s32>(object->field_4, s32(object->field_8) * 4 + -4);
    return value2;
}

// C51C20
void DYN_GeneralConvex_SelectFallbackDirection(Object_30* work) {
    auto* child_0 = work->field_0.get();
    Object_31 local{};
    local.field_0 = float(double(child_0->field_18) + child_0->field_C);
    local.field_4 = float(double(child_0->field_1C) + child_0->field_10);
    Object_34* object = pointer<Object_34>(child_0->field_4 + 8);
    local.field_8 = float(double(child_0->field_20) + child_0->field_14);
    struct { Object_32 part; u8 rest[4]; } local2_{};
    Object_32& local2 = local2_.part;
    local2.field_0 = float(local.field_0 * 0.5);
    local2.field_4 = float(local.field_4 * 0.5);
    local2.field_8 = float(local.field_8 * 0.5);
    const double value_4 = local2.field_4;
    const double value_0 = local2.field_0;
    const double value_8 = local2.field_8;
    const double value_24 = object->field_24;
    const double value = object->field_18 * value_8 + object->field_0 * value_0 + object->field_C * value_4 + value_24;
    local2.field_18 = float(value);
    const double value_28 = object->field_28;
    const double value2 = object->field_10 * value_4 + object->field_4 * value_0 + object->field_1C * value_8 + value_28;
    local2.field_1C = float(value2);
    const double value_2C = object->field_2C;
    const double value3 = value_0 * object->field_8 + value_4 * object->field_14 + value_8 * object->field_20 + value_2C;
    auto* child_4 = work->field_4.get();
    local2.field_20 = float(value3);
    local2.field_0 = float(double(child_4->field_C) + child_4->field_18);
    local2.field_4 = float(double(child_4->field_1C) + child_4->field_10);
    local2.field_8 = float(double(child_4->field_20) + child_4->field_14);
    local.field_0 = float(local2.field_0 * 0.5);
    local.field_4 = float(local2.field_4 * 0.5);
    local.field_8 = float(0.5 * local2.field_8);
    auto* child_42 = child_4->field_4.get();
    auto* object2 = as<Object_37>(advance(child_42, 8));
    const double value_42 = local.field_4;
    const double value_02 = local.field_0;
    const double value_82 = local.field_8;
    const double value_242 = object2->field_24;
    const double value4 = object2->field_18 * value_82 + object2->field_0 * value_02 + child_42->field_14 * value_42 + value_242;
    local2.field_0 = float(value4);
    const double value_282 = object2->field_28;
    const double value5 = object2->field_10 * value_42 + object2->field_4 * value_02 + object2->field_1C * value_82 + value_282;
    local2.field_4 = float(value5);
    const double value_2C2 = object2->field_2C;
    const double value6 = value_02 * object2->field_8 + value_42 * object2->field_14 + value_82 * object2->field_20 + value_2C2;
    local2.field_8 = float(value6);
    local.field_0 = float(double(local2.field_0) - local2.field_18);
    local.field_4 = float(double(local2.field_4) - local2.field_1C);
    local.field_8 = float(double(local2.field_8) - local2.field_20);
    at<double>(&local2, 24) = local.field_0;
    at<double>(&local2, 32) = local.field_4;
    local2.field_28 = local.field_8;
    at<double>(&local, 0) = 3.4028234663852886e+38;
    s32 value7 = 0;
    for (;;) {
        auto* child_1F0 = work->field_1F0.get();
        auto* object3 = as<Object_39>(advance(child_1F0, value7));
        const double value8 = at<double>(child_1F0, value7 + 8) * at<double>(&local2, 32) + object3->field_0 * at<double>(&local2, 24) + object3->field_10 * local2.field_28;
        if (!(9.999999747378752e-06 > value8)) {
            callVirtual(work->field_0.get(), 3, {&local2, object3, &work->field_C});
            auto* child_43 = work->field_4.get();
            local2.field_48 = -object3->field_0;
            local2.field_50 = -object3->field_8;
            local2.field_58 = -object3->field_10;
            callVirtual(child_43, 3, {&local2.field_30, &local2.field_48, &work->field_3C});
            const double value9 = at<double>(&local2, 0);
            const double value_30 = local2.field_30;
            const double value10 = at<double>(&local2, 8);
            const double value_38 = local2.field_38;
            const double value11 = (local2.field_10 - local2.field_40) * object3->field_10;
            const double value12 = value11 + (value9 - value_30) * object3->field_0 + (value10 - value_38) * object3->field_8;
            if (at<double>(&local, 0) > value12) {
                at<double>(&local, 0) = value12;
                work->field_80 = object3->field_0;
                work->field_88 = object3->field_8;
                work->field_90 = object3->field_10;
                work->field_1C0 = value9;
                work->field_1C8 = value10;
                work->field_1D0 = local2.field_10;
                work->field_1D8 = value_30;
                work->field_1E0 = value_38;
                work->field_1E8 = local2.field_40;
            }
        }
        value7 += 24;
        if (value7 >= 624) return;
    }
}

// ---- functions whose arguments come in registers
void enter_C49230(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_BoxBox_BuildFaceContacts(incoming<Object_2*>(c.esi), incomingArgument<s32>(c, 0)); }); }
void enter_C4BC50(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_SAPBroadPhaseManager2_ClearProxyPairs(incoming<Object_14*>(c.ebx), incomingArgument<Object_15*>(c, 0)); }); }
void enter_C4BCD0(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_SAPBroadPhaseManager2_ErasePair(incoming<Object_15*>(c.eax), incoming<Object_15*>(c.ebx), incomingArgument<DYN*>(c, 0)); }); }
void enter_C4BD60(Cpu& c) { enterPrivate(c, 2, [&] { return DYN_SAPBroadPhaseManager2_ApplyPairDecision(incoming<DYN*>(c.ecx), incoming<DYN*>(c.edx), incoming<Object_15*>(c.eax), incomingArgument<Object_15*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_C4C2A0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_SAPBroadPhaseManager2_InsertPending(incoming<DYN*>(c.esi)); }); }
void enter_C4F040(Cpu& c) { enterPrivate(c, 1, [&] { return Dyn_LCPSolver_PreStepGroup_Mode0(incoming<Dyn*>(c.ecx), incoming<Object_25*>(c.eax), incomingArgument<float>(c, 0)); }); }
void enter_C50310(Cpu& c) { enterPrivate(c, 0, [&] { return Dyn_Profile_ConstructRoot(incoming<Object_27*>(c.esi)); }); }
void enter_C50390(Cpu& c) { enterPrivate(c, 2, [&] { return Dyn_ProfileNode_AppendChild(incoming<Object_28*>(c.esi), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_C51C20(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_GeneralConvex_SelectFallbackDirection(incoming<Object_30*>(c.edi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_DynGeneralConvexIntersect_ConstructGlobal), "auto_physics", "DynGeneralConvexIntersect_ConstructGlobal", GAME_STDCALL(DynGeneralConvexIntersect_ConstructGlobal)},
    {s32(game::exe::fn::other::DYN_BoxBox_BuildFaceContacts_00C49230), "auto_physics", "DYN_BoxBox_BuildFaceContacts", enter_C49230},
    {s32(game::exe::fn::other::DYN_SAPBroadPhaseManager2_ClearProxyPairs_00C4BC), "auto_physics", "DYN_SAPBroadPhaseManager2_ClearProxyPairs", enter_C4BC50},
    {s32(game::exe::fn::other::DYN_SAPBroadPhaseManager2_ErasePair_00C4BCD0), "auto_physics", "DYN_SAPBroadPhaseManager2_ErasePair", enter_C4BCD0},
    {s32(game::exe::fn::other::DYN_SAPBroadPhaseManager2_ApplyPairDecision_00C4), "auto_physics", "DYN_SAPBroadPhaseManager2_ApplyPairDecision", enter_C4BD60},
    {EXE_ROW(fn::other::DYN_SAPBroadPhaseManager2_MoveAxisEndpoints_00C4), "auto_physics", "DYN_SAPBroadPhaseManager2_MoveAxisEndpoints", GAME_STDCALL(DYN_SAPBroadPhaseManager2_MoveAxisEndpoints)},
    {s32(game::exe::fn::other::DYN_SAPBroadPhaseManager2_InsertPending_00C4C2A0), "auto_physics", "DYN_SAPBroadPhaseManager2_InsertPending", enter_C4C2A0},
    {EXE_ROW(fn::physics::DYN_SAPProxy_Construct), "auto_physics", "DYN_SAPProxy_Construct", GAME_REGISTERS(DYN_SAPProxy_Construct)},
    {s32(game::exe::fn::other::Dyn_LCPSolver_PreStepGroup_Mode0), "auto_physics", "Dyn_LCPSolver_PreStepGroup_Mode0", enter_C4F040},
    {s32(game::exe::fn::files::Dyn_Profile_ConstructRoot), "auto_physics", "Dyn_Profile_ConstructRoot", enter_C50310},
    {s32(game::exe::fn::other::Dyn_ProfileNode_AppendChild_00C50390), "auto_physics", "Dyn_ProfileNode_AppendChild", enter_C50390},
    {s32(game::exe::fn::other::DYN_GeneralConvex_SelectFallbackDirection_00C51C), "auto_physics", "DYN_GeneralConvex_SelectFallbackDirection", enter_C51C20},
};
extern "C" const x32::Fn k3a_00C48FD0 = GAME_STDCALL(DynGeneralConvexIntersect_ConstructGlobal); extern "C" void k3_00C48FD0(x32::Cpu& c) { k3a_00C48FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C4BE10 = GAME_STDCALL(DYN_SAPBroadPhaseManager2_MoveAxisEndpoints); extern "C" void k3_00C4BE10(x32::Cpu& c) { k3a_00C4BE10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
