// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h5a9770_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5a9770 {
namespace {
// 5A9770
// to polish: long
void HudMapScreen_AcquireConeModel(HudMapScreen* self, Matrix* matrix, float x2, float x3, float x4, float x5, float x6, s32 arg7) {
    auto* child_4 = self->field_4DC.field_4.get();
    auto* object = &self->field_4DC;
    struct { Object_4 part; u8 rest[60]; } local_{};
    Object_4& local = local_.part;
    if (!child_4 || s32(object->field_8.address - addressOf(child_4)) >> 2 == 0) {
        local.field_0 = floatOf(exe::HudMap_CreateConeModel(s32(floatBits(5e+03f)), x6));
        exe::STL_CheckedDwordVector_Append(object, &local);
    }
    for (;;) {
        auto* child_42 = object->field_4.get();
        if (child_42 && self->field_4EC < u32(s32(object->field_8.address - addressOf(child_42)) >> 2)) break;
        checked::checkIndex<4>(object, 0);
        const s32 result = callVirtual<s32>((*object->field_4.get()).get(), 4, {6, 0});
        auto* child_43 = object->field_4.get();
        local.field_0 = floatOf(result);
        const u32 value = child_43 ? u32(s32(object->field_8.address - addressOf(child_43)) >> 2) : 0u;
        if (child_43 && value < u32(object->field_C - s32(addressOf(child_43)) >> 2)) {
            auto* child_8 = object->field_8.get();
            child_8->field_0 = result;
            object->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = object->field_8.get();
            checked::checkIteratorRange(addressOf(child_43), addressOf(child_82));
            exe::STL_CheckedDwordVector_InsertOne(object, &local.field_44, object, child_82, &local);
        }
    }
    const u32 value_4EC = self->field_4EC;
    checked::checkIndex<4>(object, value_4EC);
    auto* generatedModel = as<GeneratedModel>(object->field_4.get()[s32(value_4EC)].get());
    struct { Matrix part; u8 rest[60]; } matrix2_{};
    Matrix& matrix2 = matrix2_.part;
    struct { Matrix part; u8 rest[60]; } matrix3_{};
    Matrix& matrix3 = matrix3_.part;
    if (arg7 == 11) {
        local.field_4C = x5 * 2.5e+05f;
        local.field_C8 = local.field_4C;
        local.field_94 = 0.0f;
        local.field_98 = 0.0f;
        local.field_9C = 0.0f;
        local.field_A0 = 0.0f;
        local.field_0 = x4 * 6.0f + 1.0f;
        local.field_50.row = local.field_0;
        local.field_4C = local.field_0;
        const float x_4C = local.field_4C;
        local.field_A8 = 0.0f;
        local.field_AC = 0.0f;
        local.field_B0 = 0.0f;
        local.field_B4 = 0.0f;
        local.field_BC = 0.0f;
        local.field_C0 = 0.0f;
        local.field_4C = 2.5e+05f * -x5;
        local.field_C4 = 0.0f;
        local.field_54 = 0.0f;
        local.field_58 = 0.0f;
        local.field_5C = 0.0f;
        local.field_60 = 0.0f;
        local.field_68 = 0.0f;
        local.field_6C = 0.0f;
        local.field_70 = 0.0f;
        local.field_74 = 0.0f;
        local.field_7C = 0.0f;
        local.field_80 = 0.0f;
        local.field_84 = 0.0f;
        local.field_88 = 0.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 0.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 0.0f;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 0.0f;
        local.field_90.row = 1.0f;
        local.field_A4 = 1.0f;
        local.field_B8 = 1.0f;
        local.field_CC = 1.0f;
        local.field_64 = 1.0f;
        local.field_78 = x_4C;
        local.field_8C = 1.0f;
        local.field_4.row = 1.0f;
        local.field_18 = 1.0f;
        local.field_2C = 1.0f;
        local.field_3C = local.field_4C;
        local.field_40 = 1.0f;
        exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&local.field_4, &matrix2, &local.field_50), &local.field_D0, &local.field_90);
        local.field_0 = -0.0f - x2;
        local.field_4.row = x3;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 0.0f;
        local.field_18 = 1.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 0.0f;
        local.field_2C = x3;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 0.0f;
        local.field_3C = 0.0f;
        local.field_40 = 1.0f;
        exe::Matrix_Multiply4x4(&local.field_4, &local.field_50, exe::Matrix_BuildRotationY(&matrix2, &local));
        local.field_4.row = 1.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 0.0f;
        local.field_18 = 1.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 0.0f;
        local.field_2C = 1.0f;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 3.11e+03f;
        local.field_3C = 0.0f;
        local.field_40 = 1.0f;
        callVirtual(generatedModel, 14 /* SetLocalMatrix */, {exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&local.field_D0, &matrix3, &local.field_50), &local.field_90, matrix), &matrix2, &local.field_4)});
    }
    else {
        local.field_0 = -0.0f - x2;
        local.field_4.row = x3;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 0.0f;
        local.field_18 = 1.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 0.0f;
        local.field_2C = x3;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 0.0f;
        local.field_3C = 0.0f;
        local.field_40 = 1.0f;
        exe::Matrix_Multiply4x4(&local.field_4, &local.field_D0, exe::Matrix_BuildRotationY(&matrix3, &local));
        const s32 value2 = (arg7 * 5 + 1500) * 2;
        local.field_0 = floatOf(value2);
        float x = float(s32(bitsOf(local.field_0)));
        if (value2 < 0) x += 4.2949673e+09f;
        local.field_48 = x;
        local.field_4.row = 1.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 0.0f;
        local.field_18 = 1.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 0.0f;
        local.field_2C = 1.0f;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = local.field_48;
        local.field_3C = 0.0f;
        local.field_40 = 1.0f;
        callVirtual(generatedModel, 14 /* SetLocalMatrix */, {exe::Matrix_Multiply4x4(exe::Matrix_Multiply4x4(&local.field_D0, &matrix2, matrix), &matrix3, &local.field_4)});
    }
    auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(generatedModel, 0), 0);
    exe::Material_SetAlphaRef(element->material_20, arg7);
    exe::Node_PropagateRootRegistration(generatedModel, self->scene);
    ++self->field_4EC;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_HudMapScreen_AcquireConeModel), "auto_menu", "HudMapScreen_AcquireConeModel", GAME_MEMBER(HudMapScreen_AcquireConeModel)},
};
extern "C" const x32::Fn k3a_005A9770 = GAME_MEMBER(HudMapScreen_AcquireConeModel); extern "C" void k3_005A9770(x32::Cpu& c) { k3a_005A9770(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
