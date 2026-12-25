// xships82fe30f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships82fe30f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/scene/points_or_middle.h"

namespace game::xships82fe30f {
namespace {
// 82FE30
// to polish: block left with break, long
void ShipClass_BindModelData_Provisional(ShipClass* self) {
    exe::VehicleClass_BindModelData(self);
    exe::ShipClass_AppendModelType54Pointers_Provisional(self);
    CharacterString characterString{};
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_deckline, 8);
    CharacterString characterString2{};
    characterString2.field_18 = 15u;
    characterString2.field_14 = 0;
    characterString2.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString2, kText_bottomline, 10);
    const s32 lastNamedPointGroup = ::scene::pointsOrMiddle(exe::GameResource_FindLastNamedPointGroup(self->damageToDeath, &characterString, 0), "deckline");   // memreview
    const s32 lastNamedPointGroup2 = ::scene::pointsOrMiddle(exe::GameResource_FindLastNamedPointGroup(self->damageToDeath, &characterString2, 0), "bottomline");   // memreview
    OnGameStack<Object_10, 64> local_;
    Object_10& local = *local_.get();
    local.field_3C = bitsOf(self->field_71C);
    exe::ShipClass_BuildBuoyancyElements(self, lastNamedPointGroup2 + 68, lastNamedPointGroup + 68, local.field_3C);
    if (characterString2.field_18 >= 16u) exe::free(at<s32>(&characterString2, 4));
    characterString2.field_18 = 15u;
    characterString2.field_14 = 0;
    characterString2.field_4 = 0;
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    characterString2.field_18 = 15u;
    characterString2.field_14 = 0;
    characterString2.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString2, kText_debarkation, 11);
    auto* namedPointGroup = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString2, 0);
    if (characterString2.field_18 >= 16u) exe::free(at<s32>(&characterString2, 4));
    characterString2.field_18 = 15u;
    characterString2.field_14 = 0;
    characterString2.field_4 = 0;
    Object_12 local3{};
    Vector3f vector3f{};
    if (!namedPointGroup) {
        auto* object = &self->field_584;
        exe::STL_CheckedVector12_Resize(object, 12, local.field_34, local.field_38, local.field_3C);
        characterString.field_20 = self->field_A4 * 0.5f;
        characterString.field_1C = self->field_A8 * 0.5f;
        characterString.field_24 = 0.5f * self->length;
        float x_0{};
        float x{};
        do {
            checked::checkIndex<12>(object, 0);
            auto* child_42 = object->field_4.get();
            x = -0.0f - characterString.field_20;
            const float x2 = -0.0f - characterString.field_1C;
            x_0 = -0.0f - characterString.field_24;
            part<float>(child_42->items_0, 0) = x;
            part<float>(child_42->items_0, 4) = x2;
            part<float>(child_42->items_0, 8) = x_0;
            local3.field_0 = x2;
            vector3f.field_0 = x_0;
            checked::checkIndex<12>(object, 1);
        } while (false);
        do {
            const float x_02 = local3.field_0;
            auto* p = &object->field_4->field_C;
            p->x = characterString.field_20;
            p->y = x_02;
            p->z = x_0;
            checked::checkIndex<12>(object, 2);
        } while (false);
        do {
            auto* p2 = &object->field_4->field_18;
            p2->x = x;
            p2->y = characterString.field_1C;
            p2->z = x_0;
            checked::checkIndex<12>(object, 3);
        } while (false);
        auto* p3 = &object->field_4->field_24;
        p3->x = characterString.field_20;
        p3->y = characterString.field_1C;
        p3->z = x_0;
        checked::checkIndex<12>(object, 4);
        const float x_03 = local3.field_0;
        auto* p4 = &object->field_4->field_30;
        p4->x = x;
        const float x_24 = characterString.field_24;
        p4->y = x_03;
        p4->z = x_24;
        checked::checkIndex<12>(object, 5);
        const float x_20 = characterString.field_20;
        auto* p5 = &object->field_4->field_3C;
        p5->y = local3.field_0;
        const float x_242 = characterString.field_24;
        p5->x = x_20;
        p5->z = x_242;
        checked::checkIndex<12>(object, 6);
        auto* p6 = &object->field_4->field_48;
        p6->x = x;
        p6->y = characterString.field_1C;
        p6->z = characterString.field_24;
        checked::checkIndex<12>(object, 7);
        auto* p7 = &object->field_4->field_54;
        p7->x = characterString.field_20;
        p7->y = characterString.field_1C;
        p7->z = characterString.field_24;
        checked::checkIndex<12>(object, 8);
        const float x_04 = local3.field_0;
        auto* p8 = &object->field_4->field_60;
        p8->x = x;
        p8->y = x_04;
        p8->z = 0.0f;
        checked::checkIndex<12>(object, 9);
        const float x_202 = characterString.field_20;
        auto* p9 = &object->field_4->field_6C;
        p9->y = local3.field_0;
        p9->x = x_202;
        p9->z = 0.0f;
        checked::checkIndex<12>(object, 10);
        auto* p10 = &object->field_4->field_78;
        p10->x = x;
        p10->y = characterString.field_1C;
        p10->z = 0.0f;
        checked::checkIndex<12>(object, 11);
        auto* p11 = &object->field_4->field_84;
        p11->x = characterString.field_20;
        p11->y = characterString.field_1C;
        p11->z = 0.0f;
    }
    else {
        auto* child_482 = namedPointGroup->field_48.get();
        s32 value4{};
        if (!child_482) {
            value4 = 0;
        }
        else {
            const s32 value5 = (namedPointGroup->field_4C - s32(addressOf(child_482))) / 12;
            value4 = value5;
        }
        auto* object2 = &self->field_584;
        exe::STL_CheckedVector12_Resize(object2, value4, local.field_34, local.field_38, local.field_3C);
        if (value4 > 0) {
            local3.field_0 = 0.0f;
            s32 value6 = 0;
            do {
                checked::checkIndex<12>(advance(namedPointGroup, 0x44), value6);
                auto* p12 = as<Vec3>(advance(namedPointGroup->field_48.get(), s32(bitsOf(local3.field_0))));
                vector3f.field_0 = p12->x;
                vector3f.field_4 = p12->y;
                vector3f.field_8 = p12->z;
                checked::checkIndex<12>(object2, value6);
                const s32 value_0 = bitsOf(local3.field_0);
                auto* p13 = as<Vec3>(advance(object2->field_4.get(), value_0));
                p13->x = vector3f.field_0;
                ++value6;
                p13->y = vector3f.field_4;
                p13->z = vector3f.field_8;
                local3.field_0 = floatOf(value_0 + 12);
            } while (value6 < value4);
        }
    }
    characterString2.field_18 = 15u;
    characterString2.field_14 = 0;
    characterString2.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString2, kText_orrhullam, 9);
    auto* namedPointGroup2 = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString2, 1);
    if (characterString2.field_18 >= 16u) exe::free(at<s32>(&characterString2, 4));
    characterString2.field_18 = 15u;
    characterString2.field_14 = 0;
    characterString2.field_4 = 0;
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_orrhullam, 9);
    auto* namedPointGroup3 = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString, 2);
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    auto* matrix2 = &self->field_5B0;
    matrix2->row = 1.0f;
    matrix2->field_4 = 0.0f;
    matrix2->field_8 = 0.0f;
    matrix2->w0 = 0.0f;
    matrix2->up = 0.0f;
    matrix2->field_14 = 1.0f;
    matrix2->field_18 = 0.0f;
    matrix2->w1 = 0.0f;
    matrix2->forward = 0.0f;
    matrix2->field_24 = 0.0f;
    matrix2->field_28 = 1.0f;
    matrix2->w2 = 0.0f;
    matrix2->place = 0.0f;
    matrix2->field_34 = 0.0f;
    matrix2->field_38 = 0.0f;
    matrix2->one = 1.0f;
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    at<float>(&self->field_5B0.field_40, 0) = 1.0f;
    at<float>(&self->field_5B0, 68) = 0.0f;
    self->field_5B0.field_48 = 0.0f;
    self->field_5B0.field_4C.field_0 = 0.0f;
    self->field_5B0.field_4C.field_4 = 0.0f;
    self->field_5B0.field_4C.field_8 = 1.0f;
    self->field_5B0.field_58 = 0.0f;
    self->field_5B0.field_5C = 0.0f;
    at<float>(&self->field_5B0, 96) = 0.0f;
    at<float>(&self->field_5B0.field_64, 0) = 0.0f;
    at<float>(&self->field_5B0, 104) = 1.0f;
    at<float>(&self->field_5B0, 108) = 0.0f;
    at<float>(&self->field_5B0.field_70, 0) = 0.0f;
    at<float>(&self->field_5B0, 116) = 0.0f;
    at<float>(&self->field_5B0, 120) = 0.0f;
    at<float>(&self->field_5B0.field_7C, 0) = 1.0f;
    Object_12 local2{};
    Vec3 place{};
    if (namedPointGroup2) {
        checked::checkIndex<12>(advance(namedPointGroup2, 0x44), 0);
        auto* child_485 = namedPointGroup2->field_48.get();
        const float x_4 = child_485->field_4;
        const float x_8 = child_485->field_8;
        self->field_5B0.place = child_485->field_0;
        self->field_5B0.field_34 = x_4;
        self->field_5B0.field_38 = x_8;
        checked::checkIndex<12>(advance(namedPointGroup2, 0x44), 0);
        auto* child_487 = namedPointGroup2->field_48.get();
        local2.field_0 = child_487->field_0;
        local2.field_4 = child_487->field_4;
        local2.field_8 = child_487->field_8;
        checked::checkIndex<12>(advance(namedPointGroup2, 0x44), 2);
        auto* child_488 = namedPointGroup2->field_48.get();
        auto* p14 = &child_488->field_18;
        local3.field_0 = child_488->field_18.x;
        local3.field_4 = p14->y;
        local3.field_8 = p14->z;
        vector3f.field_0 = local3.field_0 - local2.field_0;
        const float x3 = local3.field_4 - local2.field_4;
        local3.field_0 = local3.field_8 - local2.field_8;
        self->field_5B0.up = vector3f.field_0;
        self->field_5B0.field_14 = x3;
        self->field_5B0.field_18 = local3.field_0;
        checked::checkIndex<12>(advance(namedPointGroup2, 0x44), 0);
        auto* child_4810 = namedPointGroup2->field_48.get();
        local3.field_0 = child_4810->field_0;
        local3.field_4 = child_4810->field_4;
        local3.field_8 = child_4810->field_8;
        checked::checkIndex<12>(advance(namedPointGroup2, 0x44), 1);
        auto* child_4811 = namedPointGroup2->field_48.get();
        auto* p15 = &child_4811->field_C;
        local2.field_0 = child_4811->field_C.x;
        local2.field_4 = p15->y;
        local2.field_8 = p15->z;
        vector3f.field_0 = local2.field_0 - local3.field_0;
        local3.field_0 = local2.field_8 - local3.field_8;
        place.x = vector3f.field_0;
        place.y = local2.field_4 - local3.field_4;
        place.z = local3.field_0;
        checked::checkIndex<12>(advance(namedPointGroup2, 0x44), 0);
        auto* child_4813 = namedPointGroup2->field_48.get();
        local3.field_0 = child_4813->field_0;
        local3.field_4 = child_4813->field_4;
        local3.field_8 = child_4813->field_8;
        checked::checkIndex<12>(advance(namedPointGroup2, 0x44), 2);
        auto* child_4814 = namedPointGroup2->field_48.get();
        auto* p16 = &child_4814->field_18;
        local2.field_0 = child_4814->field_18.x;
        local2.field_4 = p16->y;
        local2.field_8 = p16->z;
        vector3f.field_0 = local2.field_0 - local3.field_0;
        local3.field_0 = local2.field_8 - local3.field_8;
        local2.field_0 = vector3f.field_0;
        local2.field_4 -= local3.field_4;
        local2.field_8 = local3.field_0;
        auto* cross2 = exe::Vector3f_Cross(&vector3f, &local2, &place);
        const float y = cross2->y;
        const float z = cross2->z;
        self->field_5B0.forward = cross2->x;
        self->field_5B0.field_24 = y;
        self->field_5B0.field_28 = z;
        exe::Matrix_OrthonormalizeBasisRows(matrix2);
    }
    if (namedPointGroup3) {
        checked::checkIndex<12>(advance(namedPointGroup3, 0x44), 0);
        auto* child_4816 = namedPointGroup3->field_48.get();
        const float x_42 = child_4816->field_4;
        const float x_82 = child_4816->field_8;
        at<float>(&self->field_5B0.field_70, 0) = child_4816->field_0;
        at<float>(&self->field_5B0, 116) = x_42;
        at<float>(&self->field_5B0, 120) = x_82;
        checked::checkIndex<12>(advance(namedPointGroup3, 0x44), 0);
        auto* child_4818 = namedPointGroup3->field_48.get();
        local3.field_0 = child_4818->field_0;
        local3.field_4 = child_4818->field_4;
        local3.field_8 = child_4818->field_8;
        checked::checkIndex<12>(advance(namedPointGroup3, 0x44), 2);
        auto* child_4819 = namedPointGroup3->field_48.get();
        auto* p17 = &child_4819->field_18;
        local2.field_0 = child_4819->field_18.x;
        local2.field_4 = p17->y;
        local2.field_8 = p17->z;
        vector3f.field_0 = local2.field_0 - local3.field_0;
        const float x4 = local2.field_4 - local3.field_4;
        local3.field_0 = local2.field_8 - local3.field_8;
        self->field_5B0.field_4C.field_4 = vector3f.field_0;
        self->field_5B0.field_4C.field_8 = x4;
        self->field_5B0.field_58 = local3.field_0;
        checked::checkIndex<12>(advance(namedPointGroup3, 0x44), 0);
        auto* child_4821 = namedPointGroup3->field_48.get();
        local3.field_0 = child_4821->field_0;
        local3.field_4 = child_4821->field_4;
        local3.field_8 = child_4821->field_8;
        checked::checkIndex<12>(advance(namedPointGroup3, 0x44), 1);
        auto* child_4822 = namedPointGroup3->field_48.get();
        auto* p18 = &child_4822->field_C;
        local2.field_0 = child_4822->field_C.x;
        local2.field_4 = p18->y;
        local2.field_8 = p18->z;
        vector3f.field_0 = local2.field_0 - local3.field_0;
        local3.field_0 = local2.field_8 - local3.field_8;
        place.x = vector3f.field_0;
        place.y = local2.field_4 - local3.field_4;
        place.z = local3.field_0;
        checked::checkIndex<12>(advance(namedPointGroup3, 0x44), 0);
        auto* child_4824 = namedPointGroup3->field_48.get();
        local3.field_0 = child_4824->field_0;
        local3.field_4 = child_4824->field_4;
        local3.field_8 = child_4824->field_8;
        checked::checkIndex<12>(advance(namedPointGroup3, 0x44), 2);
        auto* child_4825 = namedPointGroup3->field_48.get();
        auto* p19 = &child_4825->field_18;
        local2.field_0 = child_4825->field_18.x;
        local2.field_4 = p19->y;
        local2.field_8 = p19->z;
        vector3f.field_0 = local2.field_0 - local3.field_0;
        local3.field_0 = local2.field_8 - local3.field_8;
        local2.field_0 = vector3f.field_0;
        local2.field_4 -= local3.field_4;
        local2.field_8 = local3.field_0;
        auto* cross3 = exe::Vector3f_Cross(&vector3f, &local2, &place);
        const float y2 = cross3->y;
        const float z2 = cross3->z;
        at<float>(&self->field_5B0, 96) = cross3->x;
        at<float>(&self->field_5B0.field_64, 0) = y2;
        at<float>(&self->field_5B0, 104) = z2;
        exe::Matrix_OrthonormalizeBasisRows(&self->field_5B0.field_40);
    }
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_wave, 4);
    auto* namedPointGroup4 = ::scene::pointsOrMiddle(exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString, 0), "wave", 2);   // memreview
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    checked::checkIndex<12>(advance(namedPointGroup4, 0x44), 0);
    auto* child_4827 = namedPointGroup4->field_48.get();
    const float x_43 = child_4827->field_4;
    const float x_83 = child_4827->field_8;
    self->field_594 = child_4827->field_0;
    self->field_598 = x_43;
    self->field_59C = x_83;
    checked::checkIndex<12>(advance(namedPointGroup4, 0x44), 1);
    auto* child_4829 = namedPointGroup4->field_48.get();
    const float y3 = child_4829->field_C.y;
    const float z3 = child_4829->field_C.z;
    self->field_5A0 = child_4829->field_C.x;
    self->field_5A4 = y3;
    self->field_5A8 = z3;
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_shipcenter, 10);
    auto* namedPointGroup5 = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString, 0);
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    float x_05{};
    if (!namedPointGroup5) {
        self->field_57C = 0.0f;
        self->field_580 = 0.0f;
        x_05 = 0.0f;
    }
    else {
        checked::checkIndex<12>(advance(namedPointGroup5, 0x44), 0);
        auto* child_4830 = namedPointGroup5->field_48.get();
        x_05 = child_4830->field_0;
        const float x_84 = child_4830->field_8;
        self->field_57C = child_4830->field_4;
        self->field_580 = x_84;
    }
    self->field_578 = x_05;
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_wave_stern, 10);
    auto* namedPointGroup6 = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString, 0);
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    float x5{};
    if (!namedPointGroup6) {
        at<float>(&self->field_5B0.field_88, 0) = 0.0f;
        at<float>(self, 1596) = 0.0f;
        at<float>(self, 1600) = 0.0f;
        at<float>(self, 1608) = 0.0f;
        at<float>(self, 1612) = 0.0f;
        x5 = 0.0f;
    }
    else {
        checked::checkIndex<12>(advance(namedPointGroup6, 0x44), 0);
        auto* child_4834 = namedPointGroup6->field_48.get();
        const float x_44 = child_4834->field_4;
        const float x_85 = child_4834->field_8;
        at<float>(&self->field_5B0.field_88, 0) = child_4834->field_0;
        at<float>(self, 1596) = x_44;
        at<float>(self, 1600) = x_85;
        checked::checkIndex<12>(advance(namedPointGroup6, 0x44), 1);
        auto* child_4832 = namedPointGroup6->field_48.get();
        x5 = child_4832->field_C.x;
        const float z4 = child_4832->field_C.z;
        at<float>(self, 1608) = child_4832->field_C.y;
        at<float>(self, 1612) = z4;
    }
    at<float>(self, 1604) = x5;
    s32 value7 = 1;
    for (;;) {
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_kemeny, 6);
        auto* namedPointGroup7 = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString, value7);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        if (!namedPointGroup7) break;
        checked::checkIndex<12>(advance(namedPointGroup7, 0x44), 0);
        auto* child_4837 = namedPointGroup7->field_48.get();
        const s32 value_680 = self->field_680;
        const s32 value_4 = self->field_678.field_4;
        local2.field_0 = child_4837->field_0;
        local2.field_4 = child_4837->field_4;
        auto* shipIndexedPointArray = &self->field_678;
        local2.field_8 = child_4837->field_8;
        if (value_4 == value_680) {
            s32 value8 = value_680 * 2;
            if (value8 <= 1) value8 = 1;
            exe::ShipIndexedPointArray_ReserveCapacity(shipIndexedPointArray, value8);
        }
        Object_17* object3 = pointer<Object_17>(shipIndexedPointArray->field_4 * 16 + shipIndexedPointArray->field_0);
        if (object3) {
            object3->field_0 = local2.field_0;
            object3->field_4 = local2.field_4;
            object3->field_8 = local2.field_8;
            object3->field_C = value7;
        }
        ++shipIndexedPointArray->field_4;
        ++value7;
    }
    s32 value9 = 1;
    for (;;) {
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_farviz, 6);
        auto* namedPointGroup8 = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString, value9);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        if (!namedPointGroup8) break;
        checked::checkIndex<12>(advance(namedPointGroup8, 0x44), 0);
        auto* child_4839 = namedPointGroup8->field_48.get();
        const s32 value_658 = self->field_658;
        const s32 value_42 = self->field_650.field_4;
        local2.field_0 = child_4839->field_0;
        local2.field_4 = child_4839->field_4;
        auto* pointsArray = &self->field_650;
        local2.field_8 = child_4839->field_8;
        if (value_42 == value_658) {
            s32 value10 = value_658 * 2;
            if (value10 <= 1) value10 = 1;
            exe::PointsArray_ReserveCapacity(pointsArray, value10);
        }
        Vec3* p20 = pointer<Vec3>(pointsArray->field_0 + pointsArray->field_4 * 12);
        if (p20) {
            p20->x = local2.field_0;
            p20->y = local2.field_4;
            p20->z = local2.field_8;
        }
        ++pointsArray->field_4;
        ++value9;
    }
    s32 value11 = 1;
    for (;;) {
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_explosion, 9);
        auto* namedPointGroup9 = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString, value11);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        if (!namedPointGroup9) break;
        checked::checkIndex<12>(advance(namedPointGroup9, 0x44), 0);
        auto* child_4841 = namedPointGroup9->field_48.get();
        const s32 value_68C = self->field_68C;
        const s32 value_43 = self->field_684.field_4;
        local2.field_0 = child_4841->field_0;
        local2.field_4 = child_4841->field_4;
        auto* pointsArray2 = &self->field_684;
        local2.field_8 = child_4841->field_8;
        if (value_43 == value_68C) {
            s32 value12 = value_68C * 2;
            if (value12 <= 1) value12 = 1;
            exe::PointsArray_ReserveCapacity(pointsArray2, value12);
        }
        Vec3* p21 = pointer<Vec3>(pointsArray2->field_0 + pointsArray2->field_4 * 12);
        if (p21) {
            p21->x = local2.field_0;
            p21->y = local2.field_4;
            p21->z = local2.field_8;
        }
        ++pointsArray2->field_4;
        ++value11;
    }
    vector3f.field_0 = 0.0f;
    s32 value13 = 1;
    s32 i{};
    for (;;) {
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_path, 4);
        auto* namedPointGroup10 = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString, value13);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        if (!namedPointGroup10) break;
        auto* child_4842 = namedPointGroup10->field_48.get();
        if (!child_4842) break;
        const s32 value14 = (namedPointGroup10->field_4C - s32(addressOf(child_4842))) / 12;
        if (value14 < 2) break;
        local3.field_0 = floatOf(addressOf(&local.field_30));
        auto* object4 = &self->field_6CC;
        exe::function_82E990(object4, value13, local.field_30, 0, 0, 0);
        const s32 value_8 = object4->field_8;
        checked::checkIteratorRange(at<u32>(object4, 4), value_8);
        local3.field_4 = floatOf(value_8);
        checked::checkIteratorPoint(object4, u32(value_8) - 16);
        MSVC* msvc = pointer<MSVC>(u32(value_8) - 16);
        checked::checkIterator(addressOf(msvc) < at<u32>(object4, 8));
        for (i = 0; i < exe::PointGroup_CountPoints(namedPointGroup10); ++i) {
            exe::MSVC_Vector12_PushBack(msvc, exe::STL_inst(namedPointGroup10, &place, i));
        }
        vector3f.field_0 = floatOf(s32(bitsOf(vector3f.field_0)) + 1);
        ++value13;
    }
    if (bitsOf(vector3f.field_0) == 0u) {
        const s32 value_6E4 = self->field_6E4;
        auto* object5 = &self->field_6DC;
        checked::checkIteratorRange(object5->field_4, value_6E4);
        const s32 value_44 = object5->field_4;
        checked::checkIteratorRange(value_44, at<u32>(object5, 8));
        exe::function_82F4E0(object5, &vector3f, object5, value_44, object5, value_6E4);
    }
    s32 value15 = 1;
    struct { Matrix part; u8 rest[8]; } matrix_{};
    Matrix& matrix = matrix_.part;
    for (;;) {
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_idle, 4);
        auto* namedPointGroup11 = exe::GameResource_LookupNamedPointGroup(self->damageToDeath, &characterString, value15);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        if (!namedPointGroup11) break;
        auto* child_4843 = namedPointGroup11->field_48.get();
        if (!child_4843) break;
        const s32 value16 = (namedPointGroup11->field_4C - s32(addressOf(child_4843))) / 12;
        if (value16 < 2) break;
        matrix.row = 1.0f;
        matrix.field_4 = 0.0f;
        matrix.field_8 = 0.0f;
        matrix.w0 = 0.0f;
        matrix.up = 0.0f;
        matrix.field_14 = 1.0f;
        matrix.field_18 = 0.0f;
        matrix.w1 = 0.0f;
        matrix.forward = 0.0f;
        matrix.field_24 = 0.0f;
        matrix.field_28 = 1.0f;
        matrix.w2 = 0.0f;
        matrix.place = 0.0f;
        matrix.field_34 = 0.0f;
        matrix.field_38 = 0.0f;
        matrix.one = 1.0f;
        checked::checkIndex<12>(advance(namedPointGroup11, 0x44), 0);
        auto* child_4845 = namedPointGroup11->field_48.get();
        const float x_45 = child_4845->field_4;
        const float x_86 = child_4845->field_8;
        matrix.place = child_4845->field_0;
        matrix.field_34 = x_45;
        matrix.field_38 = x_86;
        Vec3* inst = pointer<Vec3>(exe::STL_inst(namedPointGroup11, &matrix.field_40, 0));
        Vec3* inst2 = pointer<Vec3>(exe::STL_inst(namedPointGroup11, &matrix.field_58, 2));
        local2.field_0 = inst2->x - inst->x;
        local2.field_4 = inst2->y - inst->y;
        local2.field_8 = inst2->z - inst->z;
        matrix.forward = local2.field_0;
        matrix.field_24 = local2.field_4;
        matrix.field_28 = local2.field_8;
        Vec3* inst3 = pointer<Vec3>(exe::STL_inst(namedPointGroup11, &matrix.field_70, 0));
        Vec3* inst4 = pointer<Vec3>(exe::STL_inst(namedPointGroup11, &matrix.field_88, 1));
        place.x = inst4->x - inst3->x;
        place.y = inst4->y - inst3->y;
        place.z = inst4->z - inst3->z;
        Vec3* inst5 = pointer<Vec3>(exe::STL_inst(namedPointGroup11, &matrix.field_7C, 0));
        Vec3* inst6 = pointer<Vec3>(exe::STL_inst(namedPointGroup11, &matrix.field_64, 2));
        local3.field_0 = inst6->x - inst5->x;
        local3.field_4 = inst6->y - inst5->y;
        local3.field_8 = inst6->z - inst5->z;
        auto* cross4 = exe::Vector3f_Cross(&matrix.field_4C, &local3, &place);
        const float y4 = cross4->y;
        const float z5 = cross4->z;
        matrix.up = cross4->x;
        matrix.field_14 = y4;
        matrix.field_18 = z5;
        exe::Matrix_OrthonormalizeBasisRows(&matrix);
        exe::function_82CA40(&self->field_6EC, &matrix);
        ++value15;
    }
    const s32 value_45 = self->field_6EC.field_4;
    auto* object6 = &self->field_6EC;
    const u32 value17 = value_45 != 0 ? u32(object6->field_8 - value_45 >> 6) : 0u;
    const s32 value_700 = self->field_700;
    auto* shipClass = advance(self, 1788);
    if (value_700 != 0) {
        const s32 value18 = shipClass->maxSpeed - value_700;
        const u32 value19 = value18 / 28;
        if (value17 < value19) {
            const s32 value_46 = object6->field_4;
            const s32 value20 = value_46 != 0 ? object6->field_8 - value_46 >> 6 : 0;
            exe::ShipIdleRecord_Construct(&local.field_24);
            local.field_20 = value20;
            exe::ShipClass_ResizeIdleRecords_placed(shipClass, &local.field_20);
            return;
        }
    }
    const s32 maxRotAngleChangeRatio = shipClass->maxRotAngleChangeRatio;
    u32 value21{};
    if (maxRotAngleChangeRatio == 0) {
        value21 = 0u;
    }
    else {
        const s32 value22 = shipClass->maxSpeed - maxRotAngleChangeRatio;
        const u32 value23 = value22 / 28;
        value21 = value23;
    }
    const s32 value_47 = object6->field_4;
    if (value_47 != 0 && value21 < u32(object6->field_8 - value_47 >> 6)) {
        const s32 maxRotAngleChangeRatio2 = shipClass->maxRotAngleChangeRatio;
        s32 value24{};
        if (maxRotAngleChangeRatio2 == 0) {
            value24 = 0;
        }
        else {
            const s32 value25 = shipClass->maxSpeed - maxRotAngleChangeRatio2;
            const s32 value26 = value25 / 28;
            value24 = value26;
        }
        std::memcpy(&local, &matrix, 64u);
        exe::function_82C560_placed(object6, value24, &local);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_ShipClass_BindModelData_Provisional), "auto_ships", "ShipClass_BindModelData_Provisional", GAME_MEMBER(ShipClass_BindModelData_Provisional)},
};
extern "C" const x32::Fn k3a_0082FE30 = GAME_MEMBER(ShipClass_BindModelData_Provisional); extern "C" void k3_0082FE30(x32::Cpu& c) { k3a_0082FE30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
