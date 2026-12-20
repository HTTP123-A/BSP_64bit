// xships845c10m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships845c10m_calls.h"

namespace game::xships845c10m {
namespace {
// 845C10
s32 Shipyard_DescribeState(Shipyard* self, Object_3* object) {
    exe::VehicleUnit_LoadArchiveCommon(self, object);
    callVirtual(object, 1, {0, kText_shipyard});
    callVirtual(object, 1, {0, kText_stockVec});
    auto* child_4 = self->field_770.field_4.get();
    auto* object2 = &self->field_770;
    s32 value = 0;
    Object_4 local{};
    String string{};
    struct { Object_6 part; u8 rest[8]; } local2_{};
    Object_6& local2 = local2_.part;
    char* p{};
    s32 value_102{};
    s32 value2{};
    SizedStoragePool* sizedStoragePool{};
    Object_9* object3{};
    SizedStoragePool* singleton{};
    u32 value3{};
    char* characters{};
    Object_10* object4{};
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object2, 8));
    for (;;) {
        auto* child_8 = object2->field_8.get();
        checked::checkIteratorRange(at<u32>(object2, 4), addressOf(child_8));
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_4 == child_8) break;
        checked::checkIterator(addressOf(child_4) < at<u32>(object2, 8));
        callVirtual(object, 1, {1, value});
        auto* child_42 = child_4->field_4.get();
        const s32 value4 = !child_42 ? -1 : child_42->field_70;
        callVirtual(object, 3, {0, kText_classID, 1, value4});
        callVirtual(object, 3, {0, kText_num, 1, child_4->field_8});
        s32 value_103 = child_4->field_10;
        if (value_103 != 0) {
            const s32 value5 = child_4->field_14 - value_103;
            const s32 value6 = value5 / 28;
            value_103 = value6;
        }
        callVirtual(object, 3, {0, kText_nameVecSize, 1, value_103});
        u32 value7 = 0u;
        s32 value8 = 0;
        for (;;) {
            value_102 = child_4->field_10;
            if (value_102 == 0) break;
            value2 = child_4->field_14 - value_102;
            value3 = value2 / 28;
            if (value7 >= value3) break;
            exe::FormatToBuffer16(&local2, kText_nameVec_d, value7);
            checked::checkIndex<28>(advance(child_4, 12), value7);
            object3 = pointer<Object_9>(child_4->field_10 + value8);
            object4 = object3->field_18 < 16u ? &object3->field_4 : object3->field_4.field_0.get();
            string.construct(as<char>(object4));
            characters = string.characters.get();
            local.field_0 = 0;
            p = characters ? characters : pointer<char>(game::exe::var::data::data_F87541);
            local.field_4.address = addressOf(p);
            callVirtual(object, 3, {0, &local2, local.field_0, local.field_4});
            if (characters) {
                sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
                singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
            }
            ++value7;
            value8 += 28;
        }
        callVirtual(object, 3, {0, kText_nameIdx, 1, child_4->field_1C});
        callVirtual(object, 2);
        object2 = &self->field_770;
        checked::checkIterator(addressOf(child_4) < at<u32>(object2, 8));
        child_4 = advance(child_4, 32);
        ++value;
    }
    callVirtual(object, 2);
    callVirtual(object, 1, {0, kText_hangarVec});
    u32 value9 = 0u;
    s32 value10 = 0;
    for (;;) {
        const s32 value_784 = self->field_784;
        if (value_784 == 0 || value9 >= u32(self->field_788 - value_784 >> 4)) break;
        checked::checkIndexShift<4>(advance(self, 0x780), value9);
        Object_12* object5 = pointer<Object_12>(self->field_784 + value10);
        callVirtual(object, 1, {1, value9});
        callVirtual(object, 3, {0, kText_object, 4, object5->field_4});
        callVirtual(object, 3, {0, kText_path, 4, object5->field_8});
        callVirtual(object, 3, {0, kText_entity, 4, object5->field_C});
        callVirtual(object, 2);
        ++value9;
        value10 += 16;
    }
    callVirtual(object, 2);
    callVirtual(object, 1, {0, kText_slotVec});
    u32 value11 = 0u;
    s32 value12 = 0;
    s32 value_7842{};
    for (;;) {
        const s32 value_794 = self->field_794;
        if (value_794 == 0) break;
        const u32 value13 = (self->field_798 - value_794) / 76;
        if (value11 >= value13) break;
        checked::checkIndex<76>(advance(self, 0x790), value11);
        Object_13* object6 = pointer<Object_13>(self->field_794 + value12);
        callVirtual(object, 1, {1, value11});
        callVirtual(object, 3, {0, kText_state, 1, object6->field_4});
        auto* child_82 = object6->field_8.get();
        const s32 value14 = !child_82 ? -1 : child_82->field_70;
        callVirtual(object, 3, {0, kText_classID, 1, value14});
        callVirtual(object, 3, {0, kText_equIdx, 1, object6->field_C});
        char* p2 = nullptr;
        s32 value15 = 0;
        auto* p3 = pointer<char>(0xFFFFFFFF);
        for (;;) {
            value_7842 = self->field_784;
            if (value_7842 == 0 || addressOf(p2) >= u32(self->field_788 - value_7842 >> 4)) break;
            checked::checkIndexShift<4>(advance(self, 0x780), addressOf(p2));
            if (object6->field_2C == self->field_784 + value15) p3 = p2;
            p2 = advance(p2, 1);
            value15 += 16;
        }
        string.characters.address = addressOf(p3);
        local2.field_0 = 1;
        local2.field_4 = -1;
        string.length = 1;
        if (!exe::TaggedValue_Equals(&string, &local2)) callVirtual(object, 3, {0, kText_hangarIndex, string.length, string.characters});
        callVirtual(object, 3, {0, kText_entity, 4, object6->field_30});
        callVirtual(object, 2);
        ++value11;
        value12 += 76;
    }
    callVirtual(object, 2);
    auto* weaponDirector_7A0 = self->weaponDirector_7A0.get();
    callVirtual(object, 1, {0, kText_gameUnit});
    exe::WeaponDirector_VisitProperties(weaponDirector_7A0, object);
    callVirtual(object, 2);
    return callVirtual<s32>(object, 2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::Shipyard_DescribeState), "auto_ships", "Shipyard_DescribeState", GAME_MEMBER(Shipyard_DescribeState)},
};
const bool installed = install(rows);
}  // namespace
}
