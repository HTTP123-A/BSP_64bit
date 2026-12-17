// by hand: fix_scene, 15.12.2026; the judge: proven
#include "unit_instance_spawn_sinking_wreck_debris_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_unit_instance_spawn_sinking_wreck_debris {
namespace {
// 935540
// to polish: block left with break, long
void UnitInstance_SpawnSinkingWreckDebris(UnitInstance* self, Object_2* object, u32, float x2, float x3, float x4) {
    if (self != pointer<UnitInstance>(14) && self != pointer<UnitInstance>(8)) {
        auto* singleton = exe::GameSettings_GetSingleton(self);
        const s32 value = s32(singleton->field_684 * float(s32(x4)));
        struct { Matrix part; u8 rest[124]; } matrix_{};
        Matrix& matrix = matrix_.part;
        matrix.field_58 = value;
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
        if (value > 0) {
            matrix.field_50 = -0.0f - x2;
            matrix.field_40 = -0.0f - x3;
            matrix.field_5C = (x4 + x4) / 3.0f;
            matrix.field_54 = x4 * -2.0f / 3.0f;
            s32 value2 = 0;
            s32 value3{};
            Object_6* item{};
            s32* p{};
            s32 type54Token{};
            bool leave{};
            ResourceInstance* result{};
            float* child_674{};
            u32 value4{};
            do {
                matrix.field_64 = 0.0f;
                matrix.field_68 = 0.0f;
                matrix.field_6C = 0.0f;
                matrix.field_70 = 0.0f;
                matrix.field_74 = 0.0f;
                matrix.field_78 = 0.0f;
                matrix.field_7C = 0.0f;
                matrix.field_84 = 0.0f;
                matrix.field_88 = 0.0f;
                matrix.field_8C = 0.0f;
                matrix.field_90 = -5e+01f;
                matrix.field_B0 = 15u;
                matrix.field_AC = 0;
                matrix.field_9C = 0;
                matrix.field_60.address = 0;
                matrix.field_80.address = 0;
                matrix.field_94 = 0;
                matrix.field_B4 = 3.4028235e+38f;
                const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1.0f);
                u32 value5 = 0u;
                for (;;) {
                    child_674 = singleton->field_674.get();
                    value3 = child_674 ? singleton->field_678 - s32(addressOf(child_674)) >> 2 : 0;
                    if (value5 >= u32(value3 - 1) || singleton->field_674.get()[s32(value5)] > uniformFloatRange) break;
                    ++value5;
                }
                do {
                    result = callVirtual<ResourceInstance*>(singleton->field_664.get()[s32(value5)].get(), 2, {0, 1.0f});
                    matrix.field_60.address = addressOf(callVirtual<Node*>(result->unused.get(), 4, {6, 0}));
                    matrix.field_C8 = 4;
                    matrix.field_B8 = 0.0f;
                    matrix.field_BC = 0.0f;
                    matrix.field_C0 = 0;
                    matrix.field_C4 = 0;
                    matrix.field_CC.address = 0;
                    matrix.field_F0 = 1.0f;
                    matrix.field_E0 = 1.0f;
                    matrix.field_D0 = 1.0f;
                    matrix.field_EC = 0.0f;
                    matrix.field_E8 = 0.0f;
                    matrix.field_E4 = 0.0f;
                    matrix.field_DC = 0.0f;
                    matrix.field_D8 = 0.0f;
                    matrix.field_D4 = 0.0f;
                    matrix.field_FC = 0.0f;
                    matrix.field_F8 = 0.0f;
                    matrix.field_F4 = 0.0f;
                    if (exe::ResourceInstance_GetItemCount(result) == 0u) {
                        if (call<s32>(imported(game::exe::var::imports::interlockedDecrement), 0, {&result->users}) != 0) break;
                    }
                    else {
                        value4 = 0u;
                        leave = false;
                        do {
                            item = exe::ResourceInstance_GetItem(result, value4);
                            p = pointer<s32>(item->field_0 + 12);
                            type54Token = exe::GameResource_Type54Token();
                            if (call<bool>(u32(*p), item, {type54Token})) {
                                leave = true;
                                break;
                            }
                            ++value4;
                        } while (value4 < exe::ResourceInstance_GetItemCount(result));
                        if (!leave) {
                            if (call<s32>(imported(game::exe::var::imports::interlockedDecrement), 0, {&result->users}) != 0) break;
                        }
                        else {
                            matrix.field_CC.address = addressOf(&item->field_C);
                            matrix.field_80.address = addressOf(&matrix.field_B8);
                            matrix.field_BC = 0.1f;
                            matrix.field_44 = item->field_14;
                            matrix.field_48 = item->field_18;
                            matrix.field_4C = item->field_1C;
                            matrix.field_84 = matrix.field_44;
                            matrix.field_88 = matrix.field_48;
                            matrix.field_8C = matrix.field_4C;
                            if (call<s32>(imported(game::exe::var::imports::interlockedDecrement), 0, {&result->users}) != 0) break;
                        }
                    }
                    callVirtual(result, 0 /* InvokeDeletingDestructor */);
                } while (false);
                exe::Node_PropagateRootRegistration(matrix.field_60, g_E188A8->field_19EC);
                const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, -0.104719758f, 0.104719758f);
                const float uniformFloatRange3 = exe::Random_UniformFloatRange(1, 0, 6.28318548f);
                exe::Matrix_SetRotationFromEuler(&matrix, exe::Random_UniformFloatRange(1, -0.104719758f, 0.104719758f), uniformFloatRange3, uniformFloatRange2);
                matrix.place = object->field_30;
                matrix.field_34 = object->field_34;
                matrix.field_38 = object->field_38;
                const float uniformFloatRange4 = exe::Random_UniformFloatRange(1, matrix.field_50, x2);
                const float x = uniformFloatRange4 * object->field_4;
                const float x5 = uniformFloatRange4 * object->field_8;
                matrix.place = matrix.place + object->field_0 * uniformFloatRange4;
                matrix.field_34 += x;
                matrix.field_38 += x5;
                const float uniformFloatRange5 = exe::Random_UniformFloatRange(1, matrix.field_40, x3);
                const float x6 = object->field_14 * uniformFloatRange5;
                const float x7 = uniformFloatRange5 * object->field_18;
                matrix.place = matrix.place + object->field_10 * uniformFloatRange5;
                matrix.field_34 += x6;
                matrix.field_38 += x7;
                const float uniformFloatRange6 = exe::Random_UniformFloatRange(1, matrix.field_54, matrix.field_5C);
                const float x8 = uniformFloatRange6 * object->field_24;
                const float x9 = uniformFloatRange6 * object->field_28;
                matrix.place = matrix.place + uniformFloatRange6 * object->field_20;
                matrix.field_34 += x8;
                matrix.field_38 += x9;
                if (matrix.field_34 > -2.0f) matrix.field_34 = -2.0f;
                callVirtual(matrix.field_60.get(), 13 /* SetWorldMatrix */, {&matrix});
                exe::SceneNode_SetVisibilityFactor(matrix.field_60, 1.0f, 0);
                const float uniformFloatRange7 = exe::Random_UniformFloatRange(1, 0, 2e+01f);
                ++value2;
                matrix.field_64 = uniformFloatRange7 + 6e+01f;
                exe::sprintf(&matrix.field_100, game::exe::var::text::wreck_d, value2);
                exe::CharacterString_AssignCounted(&matrix.field_98, &matrix.field_100, s32(std::strlen(as<char>(&matrix.field_100))));
                matrix.field_B4 = g_E0CF3C;
                exe::GameDynamicsList_Add(g_E188A8->gameDynamicsList_30, &matrix.field_60, 1);
                if (matrix.field_B0 >= 16u) exe::free(at<s32>(&matrix, 156));
            } while (value2 < matrix.field_58);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_UnitInstance_SpawnSinkingWreckDebris), "effects_unit_instance_spawn_sinking_wreck_debris", "UnitInstance_SpawnSinkingWreckDebris", GAME_REGISTERS(UnitInstance_SpawnSinkingWreckDebris)},
};
extern "C" const x32::Fn k3a_00935540 = GAME_REGISTERS(UnitInstance_SpawnSinkingWreckDebris); extern "C" void k3_00935540(x32::Cpu& c) { k3a_00935540(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
