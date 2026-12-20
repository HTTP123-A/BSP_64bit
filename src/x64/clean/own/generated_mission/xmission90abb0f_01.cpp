// xmission90abb0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission90abb0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission90abb0f {
namespace {
// 90ABB0
// to polish: long
void MissionScoreRecord_SendSync(MissionScoreRecord* self) {
    auto* object_9 = g_E188A8.get();
    const s32 value_1FE4 = object_9->field_1FE4;
    Object_4 local{};
    local.missionScoreRecord_8.address = addressOf(self);
    if (value_1FE4 == 1 && object_9->field_218C == 0) {
        struct { SessionMessage part; u8 rest[4]; } sessionMessage_{};
        SessionMessage& sessionMessage = sessionMessage_.part;
        exe::SessionMessage_ConstructBase(&sessionMessage, 21);
        sessionMessage.field_4 = 1;
        sessionMessage.vtable = kTable_LuaBinding;
        const s32 value_250 = self->field_250;
        const s32 value_4 = self->field_4;
        const float x_14 = self->field_14;
        sessionMessage.position = self->missionCompleted00;
        sessionMessage.field_34 = self->field_8;
        const s32 value_17C = self->field_17C;
        sessionMessage.direction = value_250;
        sessionMessage.field_78 = value_250;
        const s32 value_1E8 = self->field_1E8;
        sessionMessage.field_30 = value_4;
        const s32 value_1E4 = self->field_1E4;
        sessionMessage.field_74 = value_17C;
        const s32 value_1CC = self->field_1CC;
        sessionMessage.field_6C = value_1E8;
        const s32 value_1C8 = self->field_1C8;
        sessionMessage.field_68 = value_1E4;
        const s32 value_178 = self->field_178;
        sessionMessage.field_3C = value_1CC;
        const s32 value_1D8 = self->field_1D8;
        sessionMessage.field_38 = value_1C8;
        const s32 value_1D4 = self->field_1D4;
        sessionMessage.field_70 = value_178;
        const s32 value_1D0 = self->field_1D0;
        sessionMessage.field_48 = value_1D8;
        const s32 value_184 = self->field_184;
        sessionMessage.field_44 = value_1D4;
        const s32 value_1E0 = self->field_1E0;
        sessionMessage.field_40 = value_1D0;
        const s32 value_1DC = self->field_1DC;
        sessionMessage.field_58 = value_184;
        const s32 value_18C = self->field_18C;
        sessionMessage.field_50 = value_1E0;
        const s32 value_188 = self->field_188;
        sessionMessage.field_4C = value_1DC;
        const s32 value_180 = self->field_180;
        sessionMessage.field_28 = x_14;
        const float x_C = self->field_C;
        sessionMessage.field_60 = value_18C;
        sessionMessage.field_5C = value_188;
        sessionMessage.field_54 = value_180;
        const s32 value_194 = self->field_194;
        sessionMessage.entries = x_C;
        const float x_10 = self->field_10;
        sessionMessage.name = 0;
        sessionMessage.field_24 = x_10;
        sessionMessage.field_64 = value_194;
        exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
        auto* child_0 = self->field_18.field_4->field_0.get();
        auto* object = &self->field_18;
        local.field_0.address = addressOf(object);
        local.field_4.address = addressOf(child_0);
        s32 value_02{};
        for (;;) {
            auto* child_4 = object->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object));
            if (child_0 == child_4) break;
            sessionMessage.name = 2;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_0 = child_0->field_10.field_0;
            if (value_0 == 0) value_0 = game::exe::var::data::data_F899A0;
            auto* object2 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_02 = pointer<Object_11>(value_0)->field_0;
                object2->field_0 = u8(value_02);
                ++value_0;
                object2 = advance(object2, 1);
            } while (u8(value_02) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_0->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_0 = local.field_4.get();
        }
        auto* missionScoreRecord_8 = local.missionScoreRecord_8.get();
        auto* child_02 = missionScoreRecord_8->field_24.field_4->field_0.get();
        auto* object3 = &missionScoreRecord_8->field_24;
        local.field_0.address = addressOf(object3);
        local.field_4.address = addressOf(child_02);
        s32 value_04{};
        for (;;) {
            auto* child_42 = object3->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object3));
            if (child_02 == child_42) break;
            sessionMessage.name = 3;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_03 = child_02->field_10.field_0;
            if (value_03 == 0) value_03 = game::exe::var::data::data_F899A0;
            auto* object4 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_04 = pointer<Object_11>(value_03)->field_0;
                object4->field_0 = u8(value_04);
                ++value_03;
                object4 = advance(object4, 1);
            } while (u8(value_04) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_02->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_02 = local.field_4.get();
        }
        auto* missionScoreRecord_82 = local.missionScoreRecord_8.get();
        auto* child_03 = missionScoreRecord_82->field_30.field_4->field_0.get();
        auto* object5 = &missionScoreRecord_82->field_30;
        local.field_0.address = addressOf(object5);
        local.field_4.address = addressOf(child_03);
        s32 value_06{};
        for (;;) {
            auto* child_43 = object5->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object5));
            if (child_03 == child_43) break;
            sessionMessage.name = 4;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_05 = child_03->field_10.field_0;
            if (value_05 == 0) value_05 = game::exe::var::data::data_F899A0;
            auto* object6 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_06 = pointer<Object_11>(value_05)->field_0;
                object6->field_0 = u8(value_06);
                ++value_05;
                object6 = advance(object6, 1);
            } while (u8(value_06) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_03->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_03 = local.field_4.get();
        }
        auto* missionScoreRecord_83 = local.missionScoreRecord_8.get();
        auto* child_04 = missionScoreRecord_83->field_3C.field_4->field_0.get();
        auto* object7 = &missionScoreRecord_83->field_3C;
        local.field_0.address = addressOf(object7);
        local.field_4.address = addressOf(child_04);
        s32 value_08{};
        for (;;) {
            auto* child_44 = object7->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object7));
            if (child_04 == child_44) break;
            sessionMessage.name = 5;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_07 = child_04->field_10.field_0;
            if (value_07 == 0) value_07 = game::exe::var::data::data_F899A0;
            auto* object8 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_08 = pointer<Object_11>(value_07)->field_0;
                object8->field_0 = u8(value_08);
                ++value_07;
                object8 = advance(object8, 1);
            } while (u8(value_08) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_04->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_04 = local.field_4.get();
        }
        auto* missionScoreRecord_84 = local.missionScoreRecord_8.get();
        auto* child_05 = missionScoreRecord_84->field_48.field_4->field_0.get();
        auto* object9 = &missionScoreRecord_84->field_48;
        local.field_0.address = addressOf(object9);
        local.field_4.address = addressOf(child_05);
        s32 value_010{};
        for (;;) {
            auto* child_45 = object9->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object9));
            if (child_05 == child_45) break;
            sessionMessage.name = 6;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_09 = child_05->field_10.field_0;
            if (value_09 == 0) value_09 = game::exe::var::data::data_F899A0;
            auto* object10 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_010 = pointer<Object_11>(value_09)->field_0;
                object10->field_0 = u8(value_010);
                ++value_09;
                object10 = advance(object10, 1);
            } while (u8(value_010) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_05->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_05 = local.field_4.get();
        }
        auto* missionScoreRecord_85 = local.missionScoreRecord_8.get();
        auto* child_06 = missionScoreRecord_85->field_54.field_4->field_0.get();
        auto* object11 = &missionScoreRecord_85->field_54;
        local.field_0.address = addressOf(object11);
        local.field_4.address = addressOf(child_06);
        s32 value_012{};
        for (;;) {
            auto* child_46 = object11->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object11));
            if (child_06 == child_46) break;
            sessionMessage.name = 7;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_011 = child_06->field_10.field_0;
            if (value_011 == 0) value_011 = game::exe::var::data::data_F899A0;
            auto* object12 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_012 = pointer<Object_11>(value_011)->field_0;
                object12->field_0 = u8(value_012);
                ++value_011;
                object12 = advance(object12, 1);
            } while (u8(value_012) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_06->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_06 = local.field_4.get();
        }
        auto* missionScoreRecord_86 = local.missionScoreRecord_8.get();
        auto* child_07 = missionScoreRecord_86->field_60.field_4->field_0.get();
        auto* object13 = &missionScoreRecord_86->field_60;
        local.field_0.address = addressOf(object13);
        local.field_4.address = addressOf(child_07);
        s32 value_014{};
        for (;;) {
            auto* child_47 = object13->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object13));
            if (child_07 == child_47) break;
            sessionMessage.name = 8;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_013 = child_07->field_10.field_0;
            if (value_013 == 0) value_013 = game::exe::var::data::data_F899A0;
            auto* object14 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_014 = pointer<Object_11>(value_013)->field_0;
                object14->field_0 = u8(value_014);
                ++value_013;
                object14 = advance(object14, 1);
            } while (u8(value_014) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_07->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_07 = local.field_4.get();
        }
        auto* missionScoreRecord_87 = local.missionScoreRecord_8.get();
        auto* child_08 = missionScoreRecord_87->field_6C.field_4->field_0.get();
        auto* object15 = &missionScoreRecord_87->field_6C;
        local.field_0.address = addressOf(object15);
        local.field_4.address = addressOf(child_08);
        s32 value_016{};
        for (;;) {
            auto* child_48 = object15->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object15));
            if (child_08 == child_48) break;
            sessionMessage.name = 19;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_015 = child_08->field_10.field_0;
            if (value_015 == 0) value_015 = game::exe::var::data::data_F899A0;
            auto* object16 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_016 = pointer<Object_11>(value_015)->field_0;
                object16->field_0 = u8(value_016);
                ++value_015;
                object16 = advance(object16, 1);
            } while (u8(value_016) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_08->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_08 = local.field_4.get();
        }
        auto* missionScoreRecord_88 = local.missionScoreRecord_8.get();
        auto* child_09 = missionScoreRecord_88->field_1EC.field_4->field_0.get();
        auto* object17 = &missionScoreRecord_88->field_1EC;
        local.field_0.address = addressOf(object17);
        local.field_4.address = addressOf(child_09);
        s32 value_018{};
        for (;;) {
            auto* child_49 = object17->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object17));
            if (child_09 == child_49) break;
            sessionMessage.name = 9;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_017 = child_09->field_10.field_0;
            if (value_017 == 0) value_017 = game::exe::var::data::data_F899A0;
            auto* object18 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_018 = pointer<Object_11>(value_017)->field_0;
                object18->field_0 = u8(value_018);
                ++value_017;
                object18 = advance(object18, 1);
            } while (u8(value_018) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_09->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_09 = local.field_4.get();
        }
        auto* missionScoreRecord_89 = local.missionScoreRecord_8.get();
        auto* child_010 = missionScoreRecord_89->field_1F8.field_4->field_0.get();
        auto* object19 = &missionScoreRecord_89->field_1F8;
        local.field_0.address = addressOf(object19);
        local.field_4.address = addressOf(child_010);
        s32 value_020{};
        for (;;) {
            auto* child_410 = object19->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object19));
            if (child_010 == child_410) break;
            sessionMessage.name = 10;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_019 = child_010->field_10.field_0;
            if (value_019 == 0) value_019 = game::exe::var::data::data_F899A0;
            auto* object20 = as<Object_8>(sessionMessage.items_7C);
            do {
                value_020 = pointer<Object_11>(value_019)->field_0;
                object20->field_0 = u8(value_020);
                ++value_019;
                object20 = advance(object20, 1);
            } while (u8(value_020) != 0);
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_188 = child_010->field_10.field_4;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::STL_NativeStringIntTree_IncrementIterator(&local);
            child_010 = local.field_4.get();
        }
        auto* missionScoreRecord_810 = local.missionScoreRecord_8.get();
        auto* child_011 = missionScoreRecord_810->field_114.field_4->field_0.get();
        auto* object21 = &missionScoreRecord_810->field_114;
        local.field_0.address = addressOf(object21);
        local.field_4.address = addressOf(child_011);
        for (;;) {
            auto* child_411 = object21->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object21));
            if (child_011 == child_411) break;
            sessionMessage.name = 15;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            sessionMessage.field_180 = child_011->field_C;
            checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
            sessionMessage.field_18C = floatOf(child_011->field_10.field_0);
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::function_57F510(&local);
            child_011 = local.field_4.get();
        }
        auto* missionScoreRecord_811 = local.missionScoreRecord_8.get();
        auto* child_012 = missionScoreRecord_811->field_B4.field_4->field_0.get();
        auto* child_013 = &missionScoreRecord_811->field_B4;
        local.field_0.address = addressOf(child_013);
        local.field_4.address = addressOf(child_012);
        Object_5 local2{};
        Object_6 local3{};
        s32 value_42{};
        Object_3* object23{};
        s32 value_44{};
        Object_3* object22{};
        s32 value_45{};
        s32 value_43{};
        for (;;) {
            auto* missionScoreRecord_812 = local.missionScoreRecord_8.get();
            auto* child_412 = missionScoreRecord_812->field_B4.field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(&missionScoreRecord_812->field_B4));
            if (child_012 == child_412) break;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_46 = at<s32>(pointer<u8>(child_012->field_10.field_4), 0);
            auto* child_014 = &child_012->field_10;
            local2.field_4 = value_46;
            local2.field_0.address = addressOf(child_014);
            for (;;) {
                checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                object23 = &child_012->field_10;
                value_45 = object23->field_4;
                checked::checkIteratorOwner(local2.field_0.address, addressOf(object23));
                if (value_46 == value_45) break;
                checked::checkIteratorNode(local2.field_0.address, u32(local2.field_4));
                value_43 = local2.field_4;
                value_44 = at<s32>(pointer<u8>(pointer<Object_11>(value_43)->field_10.field_4), 0);
                object22 = pointer<Object_3>(value_43 + 16);
                local3.field_4 = value_44;
                local3.field_0.address = addressOf(object22);
                for (;;) {
                    checked::checkIterator(u32(local2.field_4) != at<u32>(local2.field_0.address, 4));
                    value_42 = object22->field_4;
                    checked::checkIteratorOwner(local3.field_0.address, addressOf(object22));
                    if (value_44 == value_42) break;
                    sessionMessage.name = 11;
                    checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                    sessionMessage.field_17C = local.field_4->field_C;
                    checked::checkIterator(u32(local2.field_4) != at<u32>(local2.field_0.address, 4));
                    sessionMessage.field_180 = at<s32>(pointer<u8>(local2.field_4), 12);
                    checked::checkIteratorNode(local3.field_0.address, u32(local3.field_4));
                    sessionMessage.field_184 = pointer<Object_11>(value_44)->field_C;
                    checked::checkIterator(u32(local3.field_4) != at<u32>(local3.field_0.address, 4));
                    sessionMessage.field_188 = pointer<Object_11>(value_44)->field_10.field_0;
                    exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
                    exe::function_57F4A0(&local3);
                    value_44 = local3.field_4;
                }
                exe::function_57F920(&local2);
                value_46 = local2.field_4;
                child_014 = local2.field_0.get();
                child_012 = local.field_4.get();
                child_013 = local.field_0.get();
            }
            exe::function_57F3C0(&local);
            child_012 = local.field_4.get();
            child_013 = local.field_0.get();
        }
        auto* missionScoreRecord_813 = local.missionScoreRecord_8.get();
        auto* child_015 = missionScoreRecord_813->field_C0.field_4->field_0.get();
        auto* child_016 = &missionScoreRecord_813->field_C0;
        local.field_0.address = addressOf(child_016);
        local.field_4.address = addressOf(child_015);
        s32 value_47{};
        s32 value_48{};
        s32 value_49{};
        Object_3* object24{};
        s32 value_410{};
        Object_3* object25{};
        for (;;) {
            auto* missionScoreRecord_814 = local.missionScoreRecord_8.get();
            auto* child_413 = missionScoreRecord_814->field_C0.field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(&missionScoreRecord_814->field_C0));
            if (child_015 == child_413) break;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_411 = at<s32>(pointer<u8>(child_015->field_10.field_4), 0);
            auto* child_017 = &child_015->field_10;
            local2.field_4 = value_411;
            local2.field_0.address = addressOf(child_017);
            for (;;) {
                checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                object24 = &child_015->field_10;
                value_47 = object24->field_4;
                checked::checkIteratorOwner(local2.field_0.address, addressOf(object24));
                if (value_411 == value_47) break;
                checked::checkIteratorNode(local2.field_0.address, u32(local2.field_4));
                value_49 = local2.field_4;
                value_410 = at<s32>(pointer<u8>(pointer<Object_11>(value_49)->field_10.field_4), 0);
                object25 = pointer<Object_3>(value_49 + 16);
                local3.field_4 = value_410;
                local3.field_0.address = addressOf(object25);
                for (;;) {
                    checked::checkIterator(u32(local2.field_4) != at<u32>(local2.field_0.address, 4));
                    value_48 = object25->field_4;
                    checked::checkIteratorOwner(local3.field_0.address, addressOf(object25));
                    if (value_410 == value_48) break;
                    sessionMessage.name = 13;
                    checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                    sessionMessage.field_17C = local.field_4->field_C;
                    checked::checkIterator(u32(local2.field_4) != at<u32>(local2.field_0.address, 4));
                    sessionMessage.field_180 = at<s32>(pointer<u8>(local2.field_4), 12);
                    checked::checkIteratorNode(local3.field_0.address, u32(local3.field_4));
                    sessionMessage.field_184 = pointer<Object_11>(value_410)->field_C;
                    checked::checkIterator(u32(local3.field_4) != at<u32>(local3.field_0.address, 4));
                    sessionMessage.field_188 = pointer<Object_11>(value_410)->field_10.field_0;
                    exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
                    exe::function_57F4A0(&local3);
                    value_410 = local3.field_4;
                }
                exe::function_57F920(&local2);
                value_411 = local2.field_4;
                child_017 = local2.field_0.get();
                child_015 = local.field_4.get();
                child_016 = local.field_0.get();
            }
            exe::function_57F3C0(&local);
            child_015 = local.field_4.get();
            child_016 = local.field_0.get();
        }
        auto* missionScoreRecord_815 = local.missionScoreRecord_8.get();
        auto* child_018 = missionScoreRecord_815->field_A8.field_4->field_0.get();
        auto* child_019 = &missionScoreRecord_815->field_A8;
        local.field_0.address = addressOf(child_019);
        local.field_4.address = addressOf(child_018);
        s32 value_412{};
        s32 value_414{};
        Object_3* object27{};
        s32 value_415{};
        s32 value_413{};
        Object_3* object26{};
        for (;;) {
            auto* missionScoreRecord_816 = local.missionScoreRecord_8.get();
            auto* child_414 = missionScoreRecord_816->field_A8.field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(&missionScoreRecord_816->field_A8));
            if (child_018 == child_414) break;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_416 = at<s32>(pointer<u8>(child_018->field_10.field_4), 0);
            auto* child_020 = &child_018->field_10;
            local2.field_4 = value_416;
            local2.field_0.address = addressOf(child_020);
            for (;;) {
                checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                object26 = &child_018->field_10;
                value_412 = object26->field_4;
                checked::checkIteratorOwner(local2.field_0.address, addressOf(object26));
                if (value_416 == value_412) break;
                checked::checkIteratorNode(local2.field_0.address, u32(local2.field_4));
                value_413 = local2.field_4;
                value_414 = at<s32>(pointer<u8>(pointer<Object_11>(value_413)->field_10.field_4), 0);
                object27 = pointer<Object_3>(value_413 + 16);
                local3.field_4 = value_414;
                local3.field_0.address = addressOf(object27);
                for (;;) {
                    checked::checkIterator(u32(local2.field_4) != at<u32>(local2.field_0.address, 4));
                    value_415 = object27->field_4;
                    checked::checkIteratorOwner(local3.field_0.address, addressOf(object27));
                    if (value_414 == value_415) break;
                    sessionMessage.name = 14;
                    checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                    sessionMessage.field_180 = local.field_4->field_C;
                    checked::checkIterator(u32(local2.field_4) != at<u32>(local2.field_0.address, 4));
                    sessionMessage.field_17C = at<s32>(pointer<u8>(local2.field_4), 12);
                    checked::checkIteratorNode(local3.field_0.address, u32(local3.field_4));
                    sessionMessage.field_184 = pointer<Object_11>(value_414)->field_C;
                    checked::checkIterator(u32(local3.field_4) != at<u32>(local3.field_0.address, 4));
                    sessionMessage.field_188 = pointer<Object_11>(value_414)->field_10.field_0;
                    exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
                    exe::function_57F4A0(&local3);
                    value_414 = local3.field_4;
                }
                exe::function_57F430(&local2);
                value_416 = local2.field_4;
                child_020 = local2.field_0.get();
                child_018 = local.field_4.get();
                child_019 = local.field_0.get();
            }
            exe::function_57F350(&local);
            child_018 = local.field_4.get();
            child_019 = local.field_0.get();
        }
        auto* missionScoreRecord_817 = local.missionScoreRecord_8.get();
        auto* child_021 = missionScoreRecord_817->field_9C.field_4->field_0.get();
        auto* child_022 = &missionScoreRecord_817->field_9C;
        local.field_0.address = addressOf(child_022);
        local.field_4.address = addressOf(child_021);
        Object_3* object28{};
        Object_3* object29{};
        s32 value_417{};
        s32 value_419{};
        s32 value_420{};
        s32 value_418{};
        for (;;) {
            auto* missionScoreRecord_818 = local.missionScoreRecord_8.get();
            auto* child_415 = missionScoreRecord_818->field_9C.field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(&missionScoreRecord_818->field_9C));
            if (child_021 == child_415) break;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_421 = at<s32>(pointer<u8>(child_021->field_10.field_4), 0);
            auto* child_023 = &child_021->field_10;
            local2.field_4 = value_421;
            local2.field_0.address = addressOf(child_023);
            for (;;) {
                checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                object28 = &child_021->field_10;
                value_417 = object28->field_4;
                checked::checkIteratorOwner(local2.field_0.address, addressOf(object28));
                if (value_421 == value_417) break;
                checked::checkIteratorNode(local2.field_0.address, u32(local2.field_4));
                value_418 = local2.field_4;
                value_419 = at<s32>(pointer<u8>(pointer<Object_11>(value_418)->field_10.field_4), 0);
                object29 = pointer<Object_3>(value_418 + 16);
                local3.field_4 = value_419;
                local3.field_0.address = addressOf(object29);
                for (;;) {
                    checked::checkIterator(u32(local2.field_4) != at<u32>(local2.field_0.address, 4));
                    value_420 = object29->field_4;
                    checked::checkIteratorOwner(local3.field_0.address, addressOf(object29));
                    if (value_419 == value_420) break;
                    sessionMessage.name = 12;
                    checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                    sessionMessage.field_180 = local.field_4->field_C;
                    checked::checkIterator(u32(local2.field_4) != at<u32>(local2.field_0.address, 4));
                    sessionMessage.field_17C = at<s32>(pointer<u8>(local2.field_4), 12);
                    checked::checkIteratorNode(local3.field_0.address, u32(local3.field_4));
                    sessionMessage.field_184 = pointer<Object_11>(value_419)->field_C;
                    checked::checkIterator(u32(local3.field_4) != at<u32>(local3.field_0.address, 4));
                    sessionMessage.field_188 = pointer<Object_11>(value_419)->field_10.field_0;
                    exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
                    exe::function_57F4A0(&local3);
                    value_419 = local3.field_4;
                }
                exe::function_57F430(&local2);
                value_421 = local2.field_4;
                child_023 = local2.field_0.get();
                child_021 = local.field_4.get();
                child_022 = local.field_0.get();
            }
            exe::function_57F350(&local);
            child_021 = local.field_4.get();
            child_022 = local.field_0.get();
        }
        auto* missionScoreRecord_819 = local.missionScoreRecord_8.get();
        auto* child_024 = missionScoreRecord_819->field_CC.field_4->field_0.get();
        auto* child_025 = &missionScoreRecord_819->field_CC;
        local.field_0.address = addressOf(child_025);
        local.field_4.address = addressOf(child_024);
        s32 value_422{};
        for (;;) {
            auto* missionScoreRecord_820 = local.missionScoreRecord_8.get();
            auto* child_416 = missionScoreRecord_820->field_CC.field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(&missionScoreRecord_820->field_CC));
            if (child_024 == child_416) break;
            checked::checkIteratorNode(local.field_0.address, local.field_4.address);
            s32 value_423 = at<s32>(pointer<u8>(child_024->field_10.field_4), 0);
            auto* child_026 = &child_024->field_10;
            local3.field_4 = value_423;
            local3.field_0.address = addressOf(child_026);
            for (;;) {
                checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                value_422 = child_024->field_10.field_4;
                checked::checkIteratorOwner(local3.field_0.address, addressOf(&child_024->field_10));
                if (value_423 == value_422) break;
                sessionMessage.name = 16;
                checked::checkIteratorNode(local3.field_0.address, u32(local3.field_4));
                sessionMessage.field_180 = pointer<Object_11>(value_423)->field_C;
                checked::checkIterator(local.field_4.address != at<u32>(local.field_0.address, 4));
                sessionMessage.field_17C = child_024->field_C;
                checked::checkIterator(u32(local3.field_4) != at<u32>(local3.field_0.address, 4));
                sessionMessage.field_188 = pointer<Object_11>(value_423)->field_10.field_0;
                exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
                exe::function_57F4A0(&local3);
                value_423 = local3.field_4;
                child_026 = local3.field_0.get();
                child_025 = local.field_0.get();
            }
            exe::function_57F430(&local);
            child_024 = local.field_4.get();
            child_025 = local.field_0.get();
        }
        auto* missionScoreRecord_821 = local.missionScoreRecord_8.get();
        s32 value_424 = at<s32>(pointer<u8>(missionScoreRecord_821->field_D8.field_4), 0);
        auto* object30 = &missionScoreRecord_821->field_D8;
        local3.field_0.address = addressOf(object30);
        local3.field_4 = value_424;
        for (;;) {
            const s32 value_425 = object30->field_4;
            checked::checkIteratorOwner(local3.field_0.address, addressOf(object30));
            if (value_424 == value_425) break;
            sessionMessage.name = 17;
            checked::checkIteratorNode(local3.field_0.address, u32(local3.field_4));
            sessionMessage.field_180 = pointer<Object_11>(value_424)->field_C;
            checked::checkIterator(u32(local3.field_4) != at<u32>(local3.field_0.address, 4));
            sessionMessage.field_188 = pointer<Object_11>(value_424)->field_10.field_0;
            exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
            exe::function_57F4A0(&local3);
            value_424 = local3.field_4;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionScoreRecord_SendSync), "auto_mission", "MissionScoreRecord_SendSync", GAME_MEMBER(MissionScoreRecord_SendSync)},
};
extern "C" const x32::Fn k3a_0090ABB0 = GAME_MEMBER(MissionScoreRecord_SendSync); extern "C" void k3_0090ABB0(x32::Cpu& c) { k3a_0090ABB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
