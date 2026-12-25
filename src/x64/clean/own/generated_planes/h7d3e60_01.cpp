// by hand: fix_menu, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h7d3e60_calls.h"
#include "own/scene/points_or_middle.h"

namespace game::h7d3e60 {
namespace {
// 7D3E60
// to polish: long
void PlaneClass_BindModelData_Provisional(PlaneClassBase* self) {
    exe::VehicleClass_BindModelData(self);
    CharacterString characterString{};
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_cockpitview, 11);
    const s32 namedPointGroup = exe::GameResource_LookupNamedPointGroup(part<s32>(self->items_0, 80), &characterString, 0);
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    if (namedPointGroup != 0) {
        auto* inst = exe::STL_inst(namedPointGroup, &characterString.field_24, 0);
        self->field_244 = inst->x;
        self->field_248 = inst->y;
        self->field_24C = inst->z;
    }
    s32 value = 0;
    u32 value2{};
    for (;;) {
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_sight, 5);
        value2 = (value2 & 0xFFFFFFu) | exe::GameResource_ContainsNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value) * 0x1000000;
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        if (value2 >> 24 == 0u) break;
        exe::CharacterString_AssignCounted(&characterString, kText_sight, 5);
        auto* lastNamedPointGroup = exe::GameResource_FindLastNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        auto* child_48 = lastNamedPointGroup->field_48.get();
        if (child_48) {
            const s32 value3 = (lastNamedPointGroup->field_4C - s32(addressOf(child_48))) / 12;
            if (value3 > 2) {
                auto* matrix = advance(&self->items_27C[0], s32(bitsOf(self->items_27C[10].row) << 6));
                matrix->row = 1.0f;
                matrix->field_4 = 0.0f;
                matrix->field_8 = 0.0f;
                matrix->w0 = 0.0f;
                matrix->up = 0.0f;
                matrix->field_14 = 1.0f;
                matrix->field_18 = 0.0f;
                matrix->w1 = 0.0f;
                matrix->forward = 0.0f;
                matrix->field_24 = 0.0f;
                matrix->field_28 = 1.0f;
                matrix->w2 = 0.0f;
                matrix->place = 0.0f;
                matrix->field_34 = 0.0f;
                matrix->field_38 = 0.0f;
                matrix->one = 1.0f;
                checked::checkIndex<12>(advance(lastNamedPointGroup, 68), 0);
                auto* child_483 = lastNamedPointGroup->field_48.get();
                const float x_4 = child_483->field_4;
                const float x_8 = child_483->field_8;
                auto* p = as<Vec3>(&advance(&self->items_27C[0], s32(bitsOf(self->items_27C[10].row) << 6))->place);
                p->x = child_483->field_0;
                p->y = x_4;
                p->z = x_8;
                checked::checkIndex<12>(advance(lastNamedPointGroup, 68), 0);
                auto* child_485 = lastNamedPointGroup->field_48.get();
                characterString.field_C4 = child_485->field_0;
                characterString.field_C8 = child_485->field_4;
                characterString.field_CC = child_485->field_8;
                checked::checkIndex<12>(advance(lastNamedPointGroup, 68), 2);
                auto* child_486 = lastNamedPointGroup->field_48.get();
                const s32 row = bitsOf(self->items_27C[10].row);
                characterString.field_44 = child_486->field_18.x;
                auto* p2 = &child_486->field_18;
                characterString.field_48 = p2->y;
                auto* p3 = as<Vec3>(&advance(&self->items_27C[0], s32(u32(row) << 6))->forward);
                characterString.field_4C = p2->z;
                characterString.field_D0 = characterString.field_44 - characterString.field_C4;
                characterString.field_D4 = characterString.field_48 - characterString.field_C8;
                characterString.field_D8 = characterString.field_4C - characterString.field_CC;
                p3->x = characterString.field_D0;
                p3->y = characterString.field_D4;
                p3->z = characterString.field_D8;
                checked::checkIndex<12>(advance(lastNamedPointGroup, 68), 0);
                auto* child_488 = lastNamedPointGroup->field_48.get();
                characterString.field_60 = child_488->field_0;
                characterString.field_64 = child_488->field_4;
                characterString.field_68 = child_488->field_8;
                checked::checkIndex<12>(advance(lastNamedPointGroup, 68), 1);
                auto* child_489 = lastNamedPointGroup->field_48.get();
                auto* p4 = &child_489->field_C;
                characterString.field_DC = child_489->field_C.x;
                characterString.field_E0 = p4->y;
                characterString.field_E4 = p4->z;
                characterString.field_24 = characterString.field_DC - characterString.field_60;
                characterString.field_28 = characterString.field_E0 - characterString.field_64;
                characterString.field_2C = characterString.field_E4 - characterString.field_68;
                checked::checkIndex<12>(advance(lastNamedPointGroup, 68), 0);
                auto* child_4811 = lastNamedPointGroup->field_48.get();
                characterString.field_38 = child_4811->field_0;
                characterString.field_3C = child_4811->field_4;
                characterString.field_40 = child_4811->field_8;
                checked::checkIndex<12>(advance(lastNamedPointGroup, 68), 2);
                auto* child_4812 = lastNamedPointGroup->field_48.get();
                auto* p5 = &child_4812->field_18;
                characterString.field_54 = child_4812->field_18.x;
                characterString.field_58 = p5->y;
                characterString.field_5C = p5->z;
                characterString.field_6C = characterString.field_54 - characterString.field_38;
                characterString.field_70 = characterString.field_58 - characterString.field_3C;
                characterString.field_74 = characterString.field_5C - characterString.field_40;
                auto* cross2 = exe::Vector3f_Cross(&characterString.field_B8, &characterString.field_6C, &characterString.field_24);
                const float y = cross2->y;
                const float z = cross2->z;
                auto* p6 = as<Vec3>(&advance(&self->items_27C[0], s32(bitsOf(self->items_27C[10].row) << 6))->up);
                p6->x = cross2->x;
                p6->y = y;
                p6->z = z;
                exe::Matrix_OrthonormalizeBasisRows(advance(&self->items_27C[0], s32(bitsOf(self->items_27C[10].row) << 6)));
            }
        }
        ++value;
    }
    exe::CharacterString_AssignCounted(&characterString, kText_groundpoint, 11);
    const s32 namedPointGroup2 = exe::GameResource_LookupNamedPointGroup(part<s32>(self->items_0, 80), &characterString, 0);
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    if (namedPointGroup2 != 0) {
        s32 value4 = 0;
        auto* object = as<Object_10>(&characterString.field_78.field_8);
        do {
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            exe::CharacterString_AssignCounted(&characterString, kText_groundpoint, 11);
            auto* lastNamedPointGroup2 = ::scene::pointsOrMiddle(exe::GameResource_FindLastNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value4), "groundpoint", 1, value4);   // memreview
            if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            checked::checkIndex<12>(advance(lastNamedPointGroup2, 68), 0);
            auto* child_4814 = lastNamedPointGroup2->field_48.get();
            const float x_42 = child_4814->field_4;
            const float x_82 = child_4814->field_8;
            at<float>(object, -8) = child_4814->field_0;
            at<float>(object, -4) = x_42;
            object->field_0 = x_82;
            ++value4;
            object = advance(object, 12);
        } while (value4 < 3);
        const float row2 = characterString.field_78.row;
        characterString.field_20 = characterString.field_78.w0 - row2;
        const float x_43 = characterString.field_78.field_4;
        const float x_83 = characterString.field_78.field_8;
        characterString.field_34 = characterString.field_78.field_14 - x_83;
        characterString.field_1C = characterString.field_78.w1 - x_43;
        characterString.field_50 = characterString.field_78.forward - x_83;
        const float x_1C = characterString.field_1C;
        const float x_34 = characterString.field_34;
        const float x_50 = characterString.field_50;
        const float x = characterString.field_78.up - x_43;
        const float x2 = x_1C * x_34 - x_50 * x;
        const float x_20 = characterString.field_20;
        const float x3 = characterString.field_78.field_18 - row2;
        characterString.field_34 = x_50 * x_20 - x_34 * x3;
        characterString.field_1C = x * x3 - x_1C * x_20;
        const float x_342 = characterString.field_34;
        const float x_1C2 = characterString.field_1C;
        const float x4 = std::sqrt(x_342 * x_342 + x2 * x2 + x_1C2 * x_1C2);
        if (x4 > 0.0f) {
            characterString.field_50 = 1.0f / x4;
        }
        else {
            characterString.field_50 = 0.0f;
        }
        const float x_502 = characterString.field_50;
        characterString.field_20 = characterString.field_34 * x_502;
        characterString.field_1C = x_502 * characterString.field_1C;
        const float x5 = x2 * x_502;
        characterString.field_44 = x5;
        const float x_202 = characterString.field_20;
        characterString.field_48 = x_202;
        const float x_1C3 = characterString.field_1C;
        characterString.field_4C = x_1C3;
        if (0.0f > x_202) {
            characterString.field_44 = x5 * -1.0f;
            characterString.field_48 = x_202 * -1.0f;
            characterString.field_4C = x_1C3 * -1.0f;
        }
        float x6 = std::fmod(float(std::atan2(double(characterString.field_4C), double(characterString.field_48))), 6.2831855f);
        if (-3.1415927f >= x6) {
            x6 += 6.2831855f;
        }
        else if (x6 > 3.1415927f) x6 -= 6.2831855f;
        const float x7 = characterString.field_44 * characterString.field_78.row;
        self->field_200 = x6;
        const float x_44 = characterString.field_78.field_4;
        self->field_1F8 = 1;
        const float x_48 = characterString.field_48;
        const float x8 = -(x_44 * x_48 + x7 + characterString.field_78.field_8 * characterString.field_4C) / x_48;
        self->field_1FC = x8;
    }
    GameResource* gameResource = pointer<GameResource>(part<s32>(self->items_0, 80));
    const s32 value5 = part<s32>(self->items_0, 320);
    characterString.field_20 = gameResource->field_28.field_8;
    self->field_158 = (gameResource->field_28.field_14 + characterString.field_20) * 0.5f;
    exe::function_725B40(&self->field_148, value5);
    for (s32 i = 0; i < part<s32>(self->items_0, 320); ++i) {
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_enginefire, 10);
        auto* lastNamedPointGroup3 = exe::GameResource_FindLastNamedPointGroup(part<s32>(self->items_0, 80), &characterString, i);
        if (lastNamedPointGroup3) {
            checked::checkIndex<12>(advance(lastNamedPointGroup3, 68), 0);
            auto* child_4816 = lastNamedPointGroup3->field_48.get();
            characterString.field_24 = child_4816->field_0;
            characterString.field_28 = child_4816->field_4;
            characterString.field_2C = child_4816->field_8;
        }
        else {                                                             // memreview: the exe read address 48h
            x32::glog("plane class: its model has no point \"enginefire%d\", the fire burns in the middle", i);
            characterString.field_24 = characterString.field_28 = characterString.field_2C = 0.0f;
        }
        exe::MSVC_Vector12_PushBack(&self->field_148, &characterString.field_24);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    }
    characterString.field_1C = 0.0f;
    s32 value6 = 0;
    for (;;) {
        const s32 value_554 = self->field_554;
        if (value_554 == 0 || u32(value6) >= u32(self->field_558 - value_554 >> 4)) break;
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_wave, 4);
        const s32 value7 = value6 + 1;
        auto* lastNamedPointGroup4 = ::scene::pointsOrMiddle(exe::GameResource_FindLastNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value7), "wave");   // memreview
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        checked::checkIndex<12>(advance(lastNamedPointGroup4, 68), 0);
        auto* child_4818 = lastNamedPointGroup4->field_48.get();
        characterString.field_38 = child_4818->field_0;
        characterString.field_3C = child_4818->field_4;
        characterString.field_40 = child_4818->field_8;
        checked::checkIndexShift<4>(advance(self, 0x550), value6);
        const s32 value_1C = bitsOf(characterString.field_1C);
        Vec3* p7 = pointer<Vec3>(value_1C + self->field_554 + 4);
        p7->x = characterString.field_38;
        p7->y = characterString.field_3C;
        p7->z = characterString.field_40;
        characterString.field_1C = floatOf(value_1C + 16);
        value6 = value7;
    }
    s32 value8 = 1;
    for (;;) {
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_shell, 5);
        value2 = (value2 & 0xFFFFFFu) | exe::GameResource_ContainsNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value8) * 0x1000000;
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        if (value2 >> 24 == 0u) break;
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_shell, 5);
        auto* lastNamedPointGroup5 = exe::GameResource_FindLastNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value8);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        characterString.field_78.row = 1.0f;
        characterString.field_78.field_4 = 0.0f;
        characterString.field_78.field_8 = 0.0f;
        characterString.field_78.w0 = 0.0f;
        characterString.field_78.up = 0.0f;
        characterString.field_78.field_14 = 1.0f;
        characterString.field_78.field_18 = 0.0f;
        characterString.field_78.w1 = 0.0f;
        characterString.field_78.forward = 0.0f;
        characterString.field_78.field_24 = 0.0f;
        characterString.field_78.field_28 = 1.0f;
        characterString.field_78.w2 = 0.0f;
        characterString.field_78.place = 0.0f;
        characterString.field_78.field_34 = 0.0f;
        characterString.field_78.field_38 = 0.0f;
        characterString.field_78.one = 1.0f;
        checked::checkIndex<12>(advance(lastNamedPointGroup5, 68), 0);
        auto* child_4820 = lastNamedPointGroup5->field_48.get();
        const float x_45 = child_4820->field_4;
        const float x_84 = child_4820->field_8;
        characterString.field_78.place = child_4820->field_0;
        characterString.field_78.field_34 = x_45;
        characterString.field_78.field_38 = x_84;
        checked::checkIndex<12>(advance(lastNamedPointGroup5, 68), 0);
        auto* child_4822 = lastNamedPointGroup5->field_48.get();
        characterString.field_54 = child_4822->field_0;
        characterString.field_58 = child_4822->field_4;
        characterString.field_5C = child_4822->field_8;
        checked::checkIndex<12>(advance(lastNamedPointGroup5, 68), 2);
        auto* child_4823 = lastNamedPointGroup5->field_48.get();
        auto* p8 = &child_4823->field_18;
        characterString.field_38 = child_4823->field_18.x;
        characterString.field_3C = p8->y;
        characterString.field_40 = p8->z;
        characterString.field_60 = characterString.field_38 - characterString.field_54;
        characterString.field_64 = characterString.field_3C - characterString.field_58;
        characterString.field_68 = characterString.field_40 - characterString.field_5C;
        characterString.field_78.forward = characterString.field_60;
        characterString.field_78.field_24 = characterString.field_64;
        characterString.field_78.field_28 = characterString.field_68;
        checked::checkIndex<12>(advance(lastNamedPointGroup5, 68), 0);
        auto* child_4825 = lastNamedPointGroup5->field_48.get();
        characterString.field_D0 = child_4825->field_0;
        characterString.field_D4 = child_4825->field_4;
        characterString.field_D8 = child_4825->field_8;
        checked::checkIndex<12>(advance(lastNamedPointGroup5, 68), 1);
        auto* child_4826 = lastNamedPointGroup5->field_48.get();
        auto* p9 = &child_4826->field_C;
        characterString.field_DC = child_4826->field_C.x;
        characterString.field_E0 = p9->y;
        characterString.field_E4 = p9->z;
        characterString.field_B8.field_0 = characterString.field_DC - characterString.field_D0;
        characterString.field_BC = characterString.field_E0 - characterString.field_D4;
        characterString.field_C0 = characterString.field_E4 - characterString.field_D8;
        checked::checkIndex<12>(advance(lastNamedPointGroup5, 68), 0);
        auto* child_4828 = lastNamedPointGroup5->field_48.get();
        characterString.field_44 = child_4828->field_0;
        characterString.field_48 = child_4828->field_4;
        characterString.field_4C = child_4828->field_8;
        checked::checkIndex<12>(advance(lastNamedPointGroup5, 68), 2);
        auto* child_4829 = lastNamedPointGroup5->field_48.get();
        auto* p10 = &child_4829->field_18;
        characterString.field_C4 = child_4829->field_18.x;
        characterString.field_C8 = p10->y;
        characterString.field_CC = p10->z;
        characterString.field_6C = characterString.field_C4 - characterString.field_44;
        characterString.field_70 = characterString.field_C8 - characterString.field_48;
        characterString.field_74 = characterString.field_CC - characterString.field_4C;
        const float x_70 = characterString.field_70;
        const float x_C0 = characterString.field_C0;
        const float x_74 = characterString.field_74;
        const float x_BC = characterString.field_BC;
        characterString.field_24 = x_70 * x_C0 - x_74 * x_BC;
        const float x_0 = characterString.field_B8.field_0;
        characterString.field_78.up = characterString.field_24;
        const float x_6C = characterString.field_6C;
        characterString.field_28 = x_74 * x_0 - x_C0 * x_6C;
        characterString.field_2C = x_BC * x_6C - x_70 * x_0;
        characterString.field_78.field_14 = characterString.field_28;
        characterString.field_78.field_18 = characterString.field_2C;
        exe::Matrix_OrthonormalizeBasisRows(&characterString.field_78);
        const s32 value_240 = self->field_240;
        auto* podArray64 = &self->field_238;
        if (self->field_238.field_4 == value_240) {
            s32 value9 = value_240 * 2;
            if (value9 <= 1) value9 = 1;
            exe::PodArray64_Reserve(podArray64, value9);
        }
        const s32 value10 = podArray64->field_4 * 64 + podArray64->field_0;
        if (value10 != 0) std::memcpy(pointer<void>(value10), &characterString.field_78, 64u);
        ++self->field_238.field_4;
        ++value8;
    }
    if (self->field_254 > 0) {
        characterString.field_1C = 0.0f;
        s32 value11 = 0;
        s32 value_254{};
        do {
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            exe::CharacterString_AssignCounted(&characterString, kText_jet, 3);
            ++value11;
            auto* lastNamedPointGroup6 = exe::GameResource_FindLastNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value11);
            if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            characterString.field_78.row = 1.0f;
            characterString.field_78.field_4 = 0.0f;
            characterString.field_78.field_8 = 0.0f;
            characterString.field_78.w0 = 0.0f;
            characterString.field_78.up = 0.0f;
            characterString.field_78.field_14 = 1.0f;
            characterString.field_78.field_18 = 0.0f;
            characterString.field_78.w1 = 0.0f;
            characterString.field_78.forward = 0.0f;
            characterString.field_78.field_24 = 0.0f;
            characterString.field_78.field_28 = 1.0f;
            characterString.field_78.w2 = 0.0f;
            characterString.field_78.place = 0.0f;
            characterString.field_78.field_34 = 0.0f;
            characterString.field_78.field_38 = 0.0f;
            characterString.field_78.one = 1.0f;
            checked::checkIndex<12>(advance(lastNamedPointGroup6, 68), 0);
            auto* child_4831 = lastNamedPointGroup6->field_48.get();
            const float x_46 = child_4831->field_4;
            const float x_85 = child_4831->field_8;
            characterString.field_78.place = child_4831->field_0;
            characterString.field_78.field_34 = x_46;
            characterString.field_78.field_38 = x_85;
            checked::checkIndex<12>(advance(lastNamedPointGroup6, 68), 0);
            auto* child_4833 = lastNamedPointGroup6->field_48.get();
            characterString.field_6C = child_4833->field_0;
            characterString.field_70 = child_4833->field_4;
            characterString.field_74 = child_4833->field_8;
            checked::checkIndex<12>(advance(lastNamedPointGroup6, 68), 2);
            auto* child_4834 = lastNamedPointGroup6->field_48.get();
            auto* p11 = &child_4834->field_18;
            characterString.field_24 = child_4834->field_18.x;
            characterString.field_28 = p11->y;
            characterString.field_2C = p11->z;
            characterString.field_20 = characterString.field_28 - characterString.field_70;
            characterString.field_34 = characterString.field_2C - characterString.field_74;
            characterString.field_78.forward = characterString.field_24 - characterString.field_6C;
            characterString.field_78.field_24 = characterString.field_20;
            characterString.field_78.field_28 = characterString.field_34;
            checked::checkIndex<12>(advance(lastNamedPointGroup6, 68), 0);
            auto* child_4836 = lastNamedPointGroup6->field_48.get();
            characterString.field_38 = child_4836->field_0;
            characterString.field_3C = child_4836->field_4;
            characterString.field_40 = child_4836->field_8;
            checked::checkIndex<12>(advance(lastNamedPointGroup6, 68), 1);
            auto* child_4837 = lastNamedPointGroup6->field_48.get();
            auto* p12 = &child_4837->field_C;
            characterString.field_B8.field_0 = child_4837->field_C.x;
            characterString.field_BC = p12->y;
            characterString.field_C0 = p12->z;
            const float x9 = characterString.field_B8.field_0 - characterString.field_38;
            characterString.field_50 = characterString.field_BC - characterString.field_3C;
            characterString.field_20 = characterString.field_C0 - characterString.field_40;
            checked::checkIndex<12>(advance(lastNamedPointGroup6, 68), 0);
            auto* child_4839 = lastNamedPointGroup6->field_48.get();
            characterString.field_60 = child_4839->field_0;
            characterString.field_64 = child_4839->field_4;
            characterString.field_68 = child_4839->field_8;
            checked::checkIndex<12>(advance(lastNamedPointGroup6, 68), 2);
            auto* child_4840 = lastNamedPointGroup6->field_48.get();
            auto* p13 = &child_4840->field_18;
            characterString.field_54 = child_4840->field_18.x;
            characterString.field_58 = p13->y;
            characterString.field_5C = p13->z;
            characterString.field_34 = characterString.field_5C - characterString.field_68;
            const float x10 = characterString.field_58 - characterString.field_64;
            const float x_203 = characterString.field_20;
            const float x_343 = characterString.field_34;
            const float x_503 = characterString.field_50;
            characterString.field_78.up = x10 * x_203 - x_343 * x_503;
            const float x11 = characterString.field_54 - characterString.field_60;
            characterString.field_78.field_14 = x_343 * x9 - x_203 * x11;
            characterString.field_20 = x_503 * x11 - x10 * x9;
            characterString.field_78.field_18 = characterString.field_20;
            exe::Matrix_OrthonormalizeBasisRows(&characterString.field_78);
            const s32 value_1C2 = bitsOf(characterString.field_1C);
            Object_13* object2 = pointer<Object_13>(self->field_250 + value_1C2 + 4);
            object2->field_0 = characterString.field_78.row;
            object2->field_4 = characterString.field_78.field_4;
            object2->field_8 = characterString.field_78.field_8;
            object2->field_C = characterString.field_78.w0;
            object2->field_10 = characterString.field_78.up;
            object2->field_14 = characterString.field_78.field_14;
            object2->field_18 = characterString.field_78.field_18;
            object2->field_1C = characterString.field_78.w1;
            object2->field_20 = characterString.field_78.forward;
            object2->field_24 = characterString.field_78.field_24;
            object2->field_28 = characterString.field_78.field_28;
            object2->field_2C = characterString.field_78.w2;
            object2->field_30 = characterString.field_78.place;
            object2->field_34 = characterString.field_78.field_34;
            object2->field_38 = characterString.field_78.field_38;
            object2->field_3C = characterString.field_78.one;
            value_254 = self->field_254;
            characterString.field_1C = floatOf(value_1C2 + 68);
        } while (value11 < value_254);
    }
    self->field_5A0 = 0;
    if (self->field_5A4 != 0) {
        s32 value12 = 1;
        for (;;) {
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            exe::CharacterString_AssignCounted(&characterString, kText_wingtip, 7);
            value2 = (value2 & 0xFFFFFFu) | exe::GameResource_ContainsNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value12) * 0x1000000;
            if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
            if (value2 >> 24 == 0u) break;
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            exe::CharacterString_AssignCounted(&characterString, kText_wingtip, 7);
            auto* lastNamedPointGroup7 = exe::GameResource_FindLastNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value12);
            if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            characterString.field_24 = 0.0f;
            const s32 value_5A4 = self->field_5A4;
            if (value_5A4 != 0) {
                characterString.field_24 = floatOf(value_5A4);
                hold(pointer<void>(value_5A4));
            }
            checked::checkIndex<12>(advance(lastNamedPointGroup7, 68), 0);
            auto* child_4842 = lastNamedPointGroup7->field_48.get();
            const float x_47 = child_4842->field_4;
            const float x_86 = child_4842->field_8;
            characterString.field_28 = child_4842->field_0;
            characterString.field_2C = x_47;
            characterString.field_30 = x_86;
            exe::PlaneBowWaveVector_PushBack(&self->field_560, &characterString.field_24);
            const s32 value_24 = bitsOf(characterString.field_24);
            if (value_24 != 0) {
                letGo(pointer<void>(value_24));
                characterString.field_24 = 0.0f;
            }
            ++value12;
        }
        s32 value13 = 1;
        for (;;) {
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            exe::CharacterString_AssignCounted(&characterString, kText_contrail, 8);
            value2 = (value2 & 0xFFFFFFu) | exe::GameResource_ContainsNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value13) * 0x1000000;
            if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
            if (value2 >> 24 == 0u) break;
            if (self->field_5A0 >= 4) {                                    // memreview: the class has four places, behind them their number and the effect
                x32::glog("plane class: its model has more than four points \"contrail\", the rest is left out");
                break;
            }
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            exe::CharacterString_AssignCounted(&characterString, kText_contrail, 8);
            auto* lastNamedPointGroup8 = exe::GameResource_FindLastNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value13);
            if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
            const s32 value_5A0 = self->field_5A0;
            auto* p14 = as<Vec3>(advance(self, (value_5A0 * 3 + 348) * 4));
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            self->field_5A0 = value_5A0 + 1;
            auto* inst2 = exe::STL_inst(lastNamedPointGroup8, &characterString.field_24, 0);
            p14->x = inst2->x;
            ++value13;
            p14->y = inst2->y;
            p14->z = inst2->z;
        }
    }
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_collipos, 8);
    u32 value14 = (value2 & 0xFFFFFFu) | exe::GameResource_ContainsNamedPointGroup(part<s32>(self->items_0, 80), &characterString, 0) * 0x1000000;
    if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    if (value14 >> 24 != 0u) {
        s32 value15 = 0;
        for (;;) {
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            exe::CharacterString_AssignCounted(&characterString, kText_collipos, 8);
            value14 = (value14 & 0xFFFFFFu) | exe::GameResource_ContainsNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value15) * 0x1000000;
            if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
            if (value14 >> 24 == 0u) return;
            characterString.field_18 = 15u;
            characterString.field_14 = 0;
            characterString.field_4 = 0;
            exe::CharacterString_AssignCounted(&characterString, kText_collipos, 8);
            exe::STL_inst(exe::GameResource_FindLastNamedPointGroup(part<s32>(self->items_0, 80), &characterString, value15), &characterString.field_24, 0);
            if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
            exe::MSVC_Vector12_PushBack(&self->field_5B8, &characterString.field_24);
            ++value15;
        }
    }
    GameResource* gameResource2 = pointer<GameResource>(part<s32>(self->items_0, 80));
    auto* object3 = &gameResource2->field_28;
    auto* msvc = &self->field_5B8;
    characterString.field_1C = gameResource2->field_28.field_C - gameResource2->field_28.field_0;
    const float x_10 = object3->field_10;
    characterString.field_24 = 0.0f;
    characterString.field_28 = x_10 * 0.96f;
    characterString.field_2C = 0.96f * object3->field_8;
    exe::MSVC_Vector12_PushBack(msvc, &characterString.field_24);
    characterString.field_28 = 0.0f;
    characterString.field_24 = -characterString.field_1C * 0.49f;
    characterString.field_2C = 0.0f;
    exe::MSVC_Vector12_PushBack(msvc, &characterString.field_24);
    characterString.field_24 = characterString.field_1C * 0.49f;
    characterString.field_28 = 0.0f;
    characterString.field_2C = 0.0f;
    exe::MSVC_Vector12_PushBack(msvc, &characterString.field_24);
    characterString.field_28 = object3->field_4 * 0.96f;
    characterString.field_24 = 0.0f;
    characterString.field_2C = 0.96f * object3->field_14;
    exe::MSVC_Vector12_PushBack(msvc, &characterString.field_24);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneClass_BindModelData_Provisional), "auto_planes", "PlaneClass_BindModelData_Provisional", GAME_MEMBER(PlaneClass_BindModelData_Provisional)},
};
const bool installed = install(rows);
}  // namespace
}
