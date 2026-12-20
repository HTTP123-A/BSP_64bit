// xships4a3610e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships4a3610e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4a3610e {
namespace {
// 4A3610
// to polish: long
ShipIdleActors* ShipIdleActors_Construct(ShipIdleActors* self, s32 arg1, Object_7* object) {
    struct { Object_9 part; u8 rest[12]; } local2_{};
    Object_9& local2 = local2_.part;
    local2.field_10 = 0u;
    exe::ListChildNode_Construct(self, arg1);
    self->field_0 = kText_PkJ;
    self->field_28.field_0 = 0;
    self->field_28.field_8.address = 0;
    self->field_28.field_C = 0u;
    self->field_38 = 0;
    self->field_44.address = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50.field_4.address = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_60.field_4 = 0;
    self->field_68 = 0;
    self->field_6C = 0;
    auto* object2 = &self->field_70;
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    auto* object3 = &self->field_80;
    object3->field_0 = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    object3->field_10 = 0;
    self->field_4 = 3;
    self->field_20.address = addressOf(object);
    auto* child_538 = object->field_538.get();
    const s32 value_700 = child_538->field_700;
    s32 value{};
    if (value_700 == 0) {
        value = 0;
    }
    else {
        const s32 value2 = child_538->field_704 - value_700;
        const s32 value3 = value2 / 28;
        value = value3;
    }
    self->field_24 = value;
    exe::STL_CheckedBitVector_Resize(&self->field_28, value, 0);
    self->field_3C = 1;
    exe::function_495770(&self->field_40, self->field_24, 0);
    exe::function_4958C0(&self->field_50, self->field_24, 0);
    exe::STL_CheckedNativeStringVector_Resize(&self->field_60, self->field_24, 0, 0);
    exe::function_495A20(object2, self->field_24, 0);
    exe::STL_CheckedBitVector_Resize(object3, self->field_24, 0);
    self->field_94 = 0;
    if (self->field_24 > 0) {
        local2.field_90 = 0;
        s32 value4 = 0;
        Object_8 local{};
        float* p{};
        u32 value5{};
        s32 nameByValue{};
        VehicleClass* vehicleClass_C{};
        char* characters{};
        Object_16* child_4{};
        Object_16* child_C{};
        s32* child_34{};
        s32 nameByValue2{};
        Object_18* child_8{};
        Object_19* child_38{};
        Object_20* object4{};
        u32 orLoad{};
        s32 value6{};
        s32 value_54{};
        char* singleton{};
        Object_20* child_58{};
        Object_16* child_C2{};
        float* p2{};
        s32 value_0{};
        s32* child_44{};
        VehicleClass* vehicleClass_C2{};
        Object_21* child_48{};
        s32 value_64{};
        u32 orCreate{};
        Object_22* child_68{};
        do {
            auto* child_5382 = object->field_538.get();
            checked::checkIndex<28>(advance(child_5382, 0x6FC), value4);
            const u32 value7 = u32(value4) * 28;
            local2.field_8C.address = child_5382->field_700 + value7;
            auto* child_5383 = object->field_538.get();
            checked::checkIndex<28>(advance(child_5383, 0x6FC), value4);
            local2.field_0.address = value7 + child_5383->field_700 + 12;
            local2.field_94.field_0 = 0;
            local2.field_94.field_8.address = 0;
            local2.field_94.field_C = 0u;
            local2.field_A4 = 0;
            local2.field_44.address = 0;
            local2.field_48.address = 0;
            local2.field_4C = 0;
            local2.field_34.address = 0;
            local2.field_38.address = 0;
            local2.field_3C = 0;
            local2.field_64 = 0;
            local2.field_68.address = 0;
            local2.field_6C = 0;
            local2.field_80.address = 0;
            local2.field_84.address = 0;
            local2.field_88 = 0;
            local2.field_54 = 0;
            local2.field_58.address = 0;
            local2.field_5C = 0;
            auto* child_8C2 = local2.field_8C.get();
            local2.field_C.address = child_8C2->field_4->field_0.address;
            local2.field_8.address = addressOf(child_8C2);
            auto* child_8C = child_8C2;
            for (;;) {
                child_4 = child_8C->field_4.get();
                checked::checkIteratorOwner(addressOf(child_8C2), addressOf(child_8C));
                if (local2.field_C.get() == child_4) break;
                checked::checkIteratorNode(addressOf(child_8C2), addressOf(local2.field_C.get()));
                vehicleClass_C = local2.field_C->vehicleClass_C.get();
                nameByValue2 = exe::SceneEnumDecl_FindNameByValue(exe::EnumTable_ReadWord(g_E1867C, 0, kText_LandVehicleclasses), vehicleClass_C);
                child_8 = local2.field_94.field_8.get();
                local2.field_2C = nameByValue2 == 0;
                local.field_C = at<s32>(&local2, 44);
                checked::checkIteratorRange(addressOf(child_8), local2.field_94.field_C);
                local.field_4.address = addressOf(child_8);
                local.field_8 = 0;
                local.field_0.address = addressOf(&local2.field_94);
                value_0 = local2.field_94.field_0;
                if (value_0 != 0) exe::STL_BitIterator_Advance(&local, value_0);
                exe::function_49E150(&local2.field_94, &local2.field_F4, local.field_0, local.field_4, local.field_8, local.field_C);
                if (local2.field_2C == 0) {
                    checked::checkIterator(local2.field_C.address != at<u32>(local2.field_8.address, 4));
                    child_C = local2.field_C.get();
                    orCreate = exe::VehicleVisualClass_GetOrCreate(exe::VehicleClass_GetOrCreate(child_C->vehicleClass_C, 1, 0));
                }
                else {
                    orCreate = 0u;
                }
                child_44 = local2.field_44.get();
                child_48 = local2.field_48.get();
                local2.field_4 = orCreate;
                if (child_44 && u32(s32(addressOf(child_48) - addressOf(child_44)) >> 2) < u32(local2.field_4C - s32(addressOf(child_44)) >> 2)) {
                    child_48->field_0 = orCreate;
                    local2.field_48.address = addressOf(&child_48->field_4);
                }
                else {
                    checked::checkIteratorRange(addressOf(child_44), addressOf(child_48));
                    exe::function_495830(&local2.field_40, &local2.field_CC, &local2.field_40, child_48, &local2.field_4);
                }
                if (local2.field_2C == 0) {
                    orLoad = 0u;
                }
                else {
                    checked::checkIterator(local2.field_C.address != at<u32>(local2.field_8.address, 4));
                    child_C2 = local2.field_C.get();
                    vehicleClass_C2 = child_C2->vehicleClass_C.get();
                    nameByValue = exe::SceneEnumDecl_FindNameByValue(exe::EnumTable_ReadWord(g_E1867C, 0, kText_SoldierTypes), vehicleClass_C2);
                    local2.field_24.construct(pointer<char>(nameByValue));
                    local2.field_10 |= 1;
                    orLoad = exe::SoldierClass_GetOrLoad(&local2.field_24);
                }
                child_34 = local2.field_34.get();
                child_38 = local2.field_38.get();
                local2.field_4 = orLoad;
                if (child_34 && u32(s32(addressOf(child_38) - addressOf(child_34)) >> 2) < u32(local2.field_3C - s32(addressOf(child_34)) >> 2)) {
                    child_38->field_0 = orLoad;
                    local2.field_38.address = addressOf(&child_38->field_4);
                }
                else {
                    checked::checkIteratorRange(addressOf(child_34), addressOf(child_38));
                    exe::function_495980(&local2.field_30, &local2.field_C4, &local2.field_30, child_38, &local2.field_4);
                }
                if (part<u8>(local2.field_10, 0) & 1) {
                    characters = local2.field_24.characters.get();
                    local2.field_10 &= 0xFFFFFFFEu;
                    if (characters) {
                        value6 = local2.field_24.length + 1;
                        singleton = exe::SizedStoragePool_GetSingleton(characters);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value6, 1);
                    }
                }
                checked::checkIterator(local2.field_C.address != at<u32>(local2.field_8.address, 4));
                value_64 = local2.field_64;
                child_68 = local2.field_68.get();
                p = &local2.field_C->field_10;
                if (value_64 != 0 && u32(s32(addressOf(child_68)) - value_64 >> 2) < u32(local2.field_6C - value_64 >> 2)) {
                    child_68->field_0 = *p;
                    local2.field_68.address = addressOf(&child_68->field_4);
                    exe::function_47D090(&local2.field_8);
                    child_8C = local2.field_8C.get();
                    child_8C2 = local2.field_8.get();
                }
                else {
                    checked::checkIteratorRange(value_64, addressOf(child_68));
                    exe::STL_CheckedFloatVector_InsertOne(&local2.field_60, &local2.field_D4, &local2.field_60, child_68, p);
                    exe::function_47D090(&local2.field_8);
                    child_8C = local2.field_8C.get();
                    child_8C2 = local2.field_8.get();
                }
            }
            exe::TrafficWeights_Normalize(&local2.field_60);
            auto* child_0 = local2.field_0.get();
            auto* child_02 = child_0->field_4->field_0.get();
            local2.field_B8.address = addressOf(child_02);
            local2.field_B4.model.address = addressOf(child_0);
            auto* child_03 = child_0;
            for (;;) {
                local2.field_C0.address = child_03->field_4.address;
                checked::checkIteratorOwner(addressOf(child_0), addressOf(child_03));
                if (child_02 == local2.field_C0.get()) break;
                checked::checkIteratorNode(addressOf(child_0), addressOf(child_02));
                exe::STL_CheckedNativeStringVector_Append(&local2.field_7C, &child_02->field_C);
                checked::checkIterator(child_02 != child_0->field_4.get());
                value_54 = local2.field_54;
                child_58 = local2.field_58.get();
                p2 = &child_02->field_14;
                if (value_54 != 0 && u32(s32(addressOf(child_58)) - value_54 >> 2) < u32(local2.field_5C - value_54 >> 2)) {
                    object4 = advance(child_58, 4);
                    at<float>(object4, -4) = *p2;
                    local2.field_58.address = addressOf(object4);
                }
                else {
                    checked::checkIteratorRange(value_54, addressOf(child_58));
                    exe::STL_CheckedFloatVector_InsertOne(&local2.field_50, &local2.field_E4, &local2.field_50, child_58, p2);
                }
                exe::increment_native_soldier_loop_iterator(&local2.field_B4);
                child_02 = local2.field_B8.get();
                child_0 = local2.field_B4.model.get();
                child_03 = local2.field_0.get();
            }
            exe::TrafficWeights_Normalize(&local2.field_50);
            local2.field_18.address = 0;
            local2.field_1C.address = 0;
            local2.field_20 = 0;
            local2.field_0.address = object->field_174;
            exe::function_441F30(&local2.field_14, &local2.field_EC, &local2.field_14, 0, &local2);
            auto* child_18 = local2.field_18.get();
            auto* child_1C = local2.field_1C.get();
            if (child_18 && u32(s32(addressOf(child_1C) - addressOf(child_18)) >> 2) < u32(local2.field_20 - s32(addressOf(child_18)) >> 2)) {
                child_1C->field_0 = 0;
                local2.field_1C.address = addressOf(&child_1C->field_4);
            }
            else {
                checked::checkIteratorRange(addressOf(child_18), addressOf(child_1C));
                exe::function_441F30(&local2.field_14, &local2.field_DC, &local2.field_14, child_1C, &local2.field_90);
            }
            const u32 pickBySeed = exe::WeightedIndex_PickBySeed(exe::function_484660(&local2.field_14), &local2.field_60);
            auto* child_82 = local2.field_94.field_8.get();
            local2.field_4 = pickBySeed;
            checked::checkIteratorRange(addressOf(child_82), local2.field_94.field_C);
            local2.field_AC.address = addressOf(child_82);
            local2.field_B0 = 0u;
            local2.field_A8.address = addressOf(&local2.field_94);
            exe::STL_BitIterator_Advance(&local2.field_A8, pickBySeed);
            auto* child_A8 = local2.field_A8.get();
            auto* child_AC = local2.field_AC.get();
            checked::checkIterator(child_A8 != nullptr);
            checked::checkIterator(child_A8 != nullptr);
            checked::checkIterator(child_AC != nullptr);
            auto* child_83 = child_A8->field_8.get();
            const u32 value_C = child_A8->field_C;
            local2.field_0.address = addressOf(child_83);
            checked::checkIteratorRange(addressOf(child_83), value_C);
            checked::checkIterator((u32(s32(addressOf(child_AC) - addressOf(child_83)) >> 2) << 5) + local2.field_B0 < at<u32>(child_A8, 0));
            auto* child_84 = self->field_28.field_8.get();
            value5 = (value5 & 0xFFFFFFu) | ((child_AC->field_0 & (1u << s32(local2.field_B0 & 0x1Fu))) != 0) * 0x1000000;
            auto* object5 = &self->field_28;
            checked::checkIteratorRange(addressOf(child_84), self->field_28.field_C);
            checked::checkIterator(object5 != nullptr);
            local2.field_74.address = addressOf(child_84);
            local2.field_78 = 0u;
            checked::checkIterator(object5 != nullptr);
            local2.field_70.address = addressOf(object5);
            exe::STL_BitIterator_Advance(&local2.field_70, value4);
            auto* child_70 = local2.field_70.get();
            checked::checkIterator(child_70 != nullptr);
            checked::checkIterator(child_70 != nullptr);
            auto* child_74 = local2.field_74.get();
            if (value5 >> 24 == 0u) {
                checked::checkIterator(child_70 && child_74);
                auto* child_85 = child_70->field_8.get();
                const u32 value_C2 = child_70->field_C;
                local2.field_0.address = addressOf(child_85);
                checked::checkIteratorRange(addressOf(child_85), value_C2);
                checked::checkIterator((u32(s32(addressOf(child_74) - addressOf(child_85)) >> 2) << 5) + local2.field_78 < at<u32>(child_70, 0));
                child_74->field_0 = child_74->field_0 & ~s32(1u << s32(local2.field_78 & 0x1Fu));
            }
            else {
                checked::checkIterator(child_70 && child_74);
                auto* child_86 = child_70->field_8.get();
                const u32 value_C3 = child_70->field_C;
                local2.field_0.address = addressOf(child_86);
                checked::checkIteratorRange(addressOf(child_86), value_C3);
                checked::checkIterator((u32(s32(addressOf(child_74) - addressOf(child_86)) >> 2) << 5) + local2.field_78 < at<u32>(child_70, 0));
                child_74->field_0 = child_74->field_0 | (1u << s32(local2.field_78 & 0x1Fu));
            }
            const s32 value8 = value5 >> 24;
            self->field_3C = u8(self->field_3C & u8(value8));
            const u32 value_4 = local2.field_4;
            s32 child_4422{};
            if (u8(value8) == 0) {
                auto* child_442 = local2.field_44.get();
                checked::checkIndex<4>(&local2.field_40, value_4);
                child_4422 = *advance(child_442, s32(value_4 << 2));
            }
            else {
                child_4422 = 0;
            }
            checked::checkIndex<4>(advance(self, 0x40), value4);
            *advance(self->field_44.get(), s32(u32(value4) << 2)) = child_4422;
            s32 child_3422{};
            if (value5 >> 24 == 0u) {
                child_3422 = 0;
            }
            else {
                auto* child_342 = local2.field_34.get();
                checked::checkIndex<4>(&local2.field_30, value_4);
                child_3422 = *advance(child_342, s32(value_4 << 2));
            }
            auto* object6 = &self->field_50;
            checked::checkIndex<4>(object6, value4);
            *advance(object6->field_4.get(), s32(u32(value4) << 2)) = child_3422;
            auto* child_182 = local2.field_18.get();
            checked::checkIndex<4>(&local2.field_14, 1);
            child_182->field_4 = 1;
            const u32 pickBySeed2 = exe::WeightedIndex_PickBySeed(exe::function_484660(&local2.field_14), &local2.field_50);
            checked::checkIndexShift<3>(&local2.field_7C, pickBySeed2);
            auto* string = advance(local2.field_80.get(), s32(pickBySeed2 << 3));
            auto* object7 = &self->field_60;
            checked::checkIndexShift<3>(object7, value4);
            String* string2 = pointer<String>(u32(object7->field_4) + (u32(value4) << 3));
            string2->assign(*string);
            auto* child_183 = local2.field_18.get();
            if (child_183) exe::free(child_183);
            const s32 value_542 = local2.field_54;
            local2.field_18.address = 0;
            local2.field_1C.address = 0;
            local2.field_20 = 0;
            if (value_542 != 0) exe::free(value_542);
            auto* child_80 = local2.field_80.get();
            local2.field_54 = 0;
            local2.field_58.address = 0;
            local2.field_5C = 0;
            if (child_80) {
                auto* child_842 = local2.field_84.get();
                for (; child_80 != child_842; ++child_80) child_80->destroy();
                exe::free(local2.field_80);
            }
            const s32 value_642 = local2.field_64;
            local2.field_80.address = 0;
            local2.field_84.address = 0;
            local2.field_88 = 0;
            if (value_642 != 0) exe::free(value_642);
            auto* child_343 = local2.field_34.get();
            local2.field_64 = 0;
            local2.field_68.address = 0;
            local2.field_6C = 0;
            if (child_343) exe::free(child_343);
            auto* child_443 = local2.field_44.get();
            local2.field_34.address = 0;
            local2.field_38.address = 0;
            local2.field_3C = 0;
            if (child_443) exe::free(child_443);
            auto* child_87 = local2.field_94.field_8.get();
            local2.field_44.address = 0;
            local2.field_48.address = 0;
            local2.field_4C = 0;
            local2.field_94.field_0 = 0;
            if (child_87) exe::free(child_87);
            ++value4;
        } while (value4 < self->field_24);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipIdleActors_Construct), "auto_ships", "ShipIdleActors_Construct", GAME_MEMBER(ShipIdleActors_Construct)},
};
extern "C" const x32::Fn k3a_004A3610 = GAME_MEMBER(ShipIdleActors_Construct); extern "C" void k3_004A3610(x32::Cpu& c) { k3a_004A3610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
