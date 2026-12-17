// xrenderb39880f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb39880f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb39880f {
namespace {
// B39880
// to polish: block left with break, long
void ShaderBuilder_GeneratePixelSource(ShaderBuilder* self, s32 extra, void* to, s32 arg2) {
    const s32 value_0 = self->field_4C.field_0;
    auto* shaderSource = &self->field_4C;
    if (value_0 != 0) {
        auto* sizedStoragePool_4 = shaderSource->sizedStoragePool_4.get();
        if (sizedStoragePool_4) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value_0 + 1, 1);
        }
        shaderSource->sizedStoragePool_4.address = 0;
        shaderSource->field_0 = 0;
    }
    do {
        const s32 value_10C = self->field_74->field_10C;
        s32 value{};
        if (value_10C == 0) {
            value = kText_define_RM_NORMAL_1;
        }
        else if (value_10C == 3) {
            value = kText_define_RM_UNDERWATER_1;
        }
        else if (value_10C == 7) {
            value = kText_define_RM_MAP_1;
        }
        else if (value_10C == 6) {
            value = kText_define_RM_DRAW_SHADOW_1;
        }
        else if (value_10C == 1) {
            value = kText_define_RM_REFLECTION_1;
        }
        else {
            if (value_10C != 4) break;
            value = kText_define_RM_REFRACTION_1;
        }
        exe::ShaderSource_AppendCStringLine(shaderSource, extra, value);
    } while (false);
    exe::ShaderBuilder_AppendSystemConstantHeader(self, 1);
    s32 value_EC = self->field_74->field_EC;
    if (value_EC == 0) value_EC = game::exe::var::data::data_108D6F2;
    s32 value_EC2 = self->field_70->field_EC;
    if (value_EC2 == 0) value_EC2 = game::exe::var::data::data_108D6F2;
    exe::ShaderSource_AppendFormattedLine(shaderSource, kText_s_s, value_EC2, value_EC);
    exe::ShaderBuilder_AppendInterpolatorStruct(self, 0, self->field_98 == 0, 1);
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 8, 1);
    auto* characters = string2.characters.get();
    const s32 length2 = string2.length;
    if (characters) std::memcpy(characters, pointer<void>(kText_sPixelIn), u32(length2 + 1));
    exe::ShaderBuilder_AppendStructDeclaration(self, 1, &string2, to, 0, 1);
    if (characters) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, length2 + 1, 1);
    }
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 10, 1);
    auto* characters2 = string2.characters.get();
    const s32 length3 = string2.length;
    if (characters2) std::memcpy(characters2, pointer<void>(kText_sSysValues), u32(length3 + 1));
    exe::ShaderBuilder_AppendStructDeclaration(self, 0, &string2, &self->field_34, 0, 0);
    if (characters2) {
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, length3 + 1, 1);
    }
    exe::ShaderBuilder_AppendPixelSamplers(self);
    if (self->field_74->field_15 != 0) {
        exe::ShaderBuilder_AppendShadowHelper(self);
        exe::ShaderBuilder_AppendMapShadowHelper(self);
    }
    exe::ShaderSource_AppendCStringLine(shaderSource, length3, s32(game::exe::var::rdata::rdata_D60448));
    exe::ShaderSource_AppendCStringLine(shaderSource, length3, s32(game::exe::var::rdata::rdata_D60258));
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 51, 1);
    auto* characters3 = string2.characters.get();
    const s32 length4 = string2.length;
    if (characters3) std::memcpy(characters3, pointer<void>(kText_void_ShaderCode_sPixelIn_IN_inout_sSysVa), u32(length4 + 1));
    exe::ShaderSource_AppendStringLine(shaderSource, &string2);
    if (characters3) {
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters3, length4 + 1, 1);
    }
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 1, 1);
    auto* characters4 = string2.characters.get();
    const s32 length5 = string2.length;
    if (characters4) std::memcpy(characters4, pointer<void>(game::exe::var::rdata::rdata_CE4D38), u32(length5 + 1));
    exe::ShaderSource_AppendStringLine(shaderSource, &string2);
    if (characters4) {
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters4, length5 + 1, 1);
    }
    exe::ShaderSource_AppendStringLine(shaderSource, &self->field_70->field_F8);
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 1, 1);
    auto* characters5 = string2.characters.get();
    const s32 length6 = string2.length;
    if (characters5) std::memcpy(characters5, pointer<void>(game::exe::var::rdata::rdata_CE4CD4), u32(length6 + 1));
    exe::ShaderSource_AppendStringLine(shaderSource, &string2);
    if (characters5) {
        auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters5, length6 + 1, 1);
    }
    String string{};
    String string3{};
    String string4{};
    String string5{};
    do {
        char* characters6{};
        s32 length7{};
        if (self->field_A8 == 0) {
            exe::NativeString_Assign(&string2, kText_x);
            auto* fromUnsigned = exe::NativeString_FromUnsigned(&string, self->field_A4);
            exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&string3, kText_void_EffectCode_sPixelIn_IN_inout_sSysVa), &string4, fromUnsigned), &string5, &string2));
            string5.destroy();
            string4.destroy();
            string3.destroy();
            characters6 = string.characters.get();
            if (!characters6) break;
            length7 = string.length;
        }
        else {
            exe::NativeString_Assign(&string2, kText_out_float_Depth);
            auto* fromUnsigned2 = exe::NativeString_FromUnsigned(&string5, self->field_A4);
            exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&string4, kText_void_EffectCode_sPixelIn_IN_inout_sSysVa), &string3, fromUnsigned2), &string, &string2));
            string.destroy();
            string3.destroy();
            string4.destroy();
            characters6 = string5.characters.get();
            if (!characters6) break;
            length7 = string5.length;
        }
        auto* singleton7 = exe::SizedStoragePool_GetSingleton(characters6);
        exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters6, length7 + 1, 1);
    } while (false);
    string2.destroy();
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CE4D38));
    auto* characters7 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters7) {
        const s32 value2 = string.length + 1;
        auto* singleton8 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters7, value2, 1);
    }
    exe::ShaderSource_AppendStringLine(shaderSource, &self->field_74->field_F8);
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CE4CD4));
    auto* characters8 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters8) {
        const s32 value3 = string.length + 1;
        auto* singleton9 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters8, value3, 1);
    }
    do {
        exe::ShaderBuilder_AppendInterpolatorUnpack(self, arg2);
        const u32 value_A4 = self->field_A4;
        String* assign{};
        if (value_A4 == 1u) {
            if (self->field_A8 == 0) {
                exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Assign(&string5, kText_void_main_sInterpolators_INT_out_float4));
                string5.destroy();
                assign = exe::NativeString_Assign(&string5, kText_Color0_0);
            }
            else {
                exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Assign(&string5, kText_void_main_sInterpolators_INT_out_float4_));
                string5.destroy();
                assign = exe::NativeString_Assign(&string5, kText_Color0_0_Depth_0);
            }
        }
        else if (value_A4 == 2u) {
            if (self->field_A8 == 0) {
                exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Assign(&string5, kText_void_main_sInterpolators_INT_out_float4__));
                string5.destroy();
                assign = exe::NativeString_Assign(&string5, kText_Color0_0_Color1_0);
            }
            else {
                exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Assign(&string5, kText_void_main_sInterpolators_INT_out_float4___));
                string5.destroy();
                assign = exe::NativeString_Assign(&string5, kText_Color0_0_Color1_0_Depth_0);
            }
        }
        else {
            if (value_A4 != 3u) {
                if (value_A4 != 4u) break;
                String* assign2{};
                if (self->field_A8 == 0) {
                    exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Assign(&string5, kText_void_main_sInterpolators_INT_out_float4____));
                    exe::NativeString_DestroyStorage(&string5);
                    assign2 = exe::NativeString_Assign(&string5, kText_Color0_0_Color1_0_Color2_0_Color3_0);
                }
                else {
                    exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Assign(&string5, kText_void_main_sInterpolators_INT_out_float4_____));
                    exe::NativeString_DestroyStorage(&string5);
                    assign2 = exe::NativeString_Assign(&string5, kText_Color0_0_Color1_0_Color2_0_Color3_0_Dept);
                }
                exe::ShaderSource_AppendStringLine(shaderSource, assign2);
                exe::NativeString_DestroyStorage(&string5);
                break;
            }
            if (self->field_A8 == 0) {
                exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Assign(&string5, kText_void_main_sInterpolators_INT_out_float4______));
                string5.destroy();
                assign = exe::NativeString_Assign(&string5, kText_Color0_0_Color1_0_Color2_0);
            }
            else {
                exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Assign(&string5, kText_void_main_sInterpolators_INT_out_float4_______));
                string5.destroy();
                assign = exe::NativeString_Assign(&string5, kText_Color0_0_Color1_0_Color2_0_Depth_0);
            }
        }
        exe::ShaderSource_AppendStringLine(shaderSource, assign);
        string5.destroy();
    } while (false);
    string.construct(pointer<char>(kText_x_));
    auto* fromUnsigned3 = exe::NativeString_FromUnsigned(&string3, self->field_A4);
    string2.construct(pointer<char>(kText_sPixelIn_IN_UnpackInterpolators_INT_sSys));
    auto* characters9 = string2.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, exe::NativeString_Concat(exe::NativeString_Concat(&string2, &string4, fromUnsigned3), &string5, &string));
    string5.destroy();
    string4.destroy();
    if (characters9) {
        const s32 value4 = string2.length + 1;
        auto* singleton10 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters9, value4, 1);
    }
    string3.destroy();
    string.destroy();
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 3, 1);
    auto* characters10 = string2.characters.get();
    const s32 length8 = string2.length;
    if (characters10) std::memcpy(characters10, pointer<void>(kText_SYS), u32(length8 + 1));
    exe::ShaderBuilder_AppendZeroFieldAssignments(self, &string2, &self->field_34);
    if (characters10) {
        auto* singleton11 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters10, length8 + 1, 1);
    }
    const s32 value5 = self->field_A8 == 0 ? kText_ShaderCode_IN_SYS_EffectCode_IN_SYS_Fina : kText_ShaderCode_IN_SYS_EffectCode_IN_SYS_Fina_;
    exe::ShaderSource_AppendCStringLine(shaderSource, length8, value5);
    const s32 value_10C2 = self->field_74->field_10C;
    if (value_10C2 == 3 || value_10C2 == 9 || value_10C2 == 11) {
        exe::ShaderSource_AppendCStringLine(shaderSource, length8, kText_FinalColors_0_xyz_min_pow_FinalColors_0);
    }
    const s32 value_10C3 = self->field_74->field_10C;
    if ((value_10C3 == 0 || value_10C3 == 12 || value_10C3 == 8 || value_10C3 == 10) && self->field_70->field_1D == 0) {
        exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_if_cElapsedTime_1_0_5_FinalColors_0_xyz);
    }
    do {
        s32 value6{};
        if (self->field_6C != 255 && self->field_98 == 0) {
            if (self->field_A9 == 0) {
                exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color0_FinalColors_0);
                exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color0_rgb_lerp_cFogDirColor_Color0_rgb);
                if (self->field_74->field_31 == 0) break;
                value6 = kText_Color0_a_SYS_DiffuseColor_a;
            }
            else {
                exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color0_FinalColors_0);
                exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color0_rgb_lerp_cFogDirColor_Color0_rgb);
                if (self->field_74->field_31 == 0) break;
                value6 = kText_Color0_a_SYS_DiffuseColor_a_saturate_cVi;
            }
        }
        else {
            if (self->field_A9 == 0) {
                exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color0_FinalColors_0);
                if (self->field_74->field_31 != 0) exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color0_a_SYS_DiffuseColor_a);
            }
            else {
                exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color0_FinalColors_0);
                if (self->field_74->field_31 != 0) {
                    exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color0_a_SYS_DiffuseColor_a_saturate_cVi);
                }
            }
            const bool yes = self->field_70->field_32 == 0;
            if (yes) break;
            value6 = kText_Color0_rgb_Color0_a;
        }
        exe::ShaderSource_AppendCStringLine(shaderSource, 0, value6);
    } while (false);
    if (self->field_A4 >= 2u) exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color1_FinalColors_1);
    if (self->field_A4 >= 3u) exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color2_FinalColors_2);
    if (self->field_A4 >= 4u) exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_Color3_FinalColors_3);
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 2, 1);
    auto* characters11 = string2.characters.get();
    const s32 length9 = string2.length;
    if (characters11) std::memcpy(characters11, pointer<void>(kText_x__), u32(length9 + 1));
    exe::ShaderSource_AppendStringLine(shaderSource, &string2);
    if (characters11) {
        auto* singleton12 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, characters11, length9 + 1, 1);
    }
}

// ---- functions whose arguments come in registers
void enter_B39880(Cpu& c) { enterPrivate(c, 2, [&] { return ShaderBuilder_GeneratePixelSource(incoming<ShaderBuilder*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<void*>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_ShaderBuilder_GeneratePixelSource), "auto_render", "ShaderBuilder_GeneratePixelSource", enter_B39880},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B39880 = &::game::xrenderb39880f::enter_B39880; extern "C" void k3_00B39880(x32::Cpu& c) { k3a_00B39880(c); }   // K3 direct target (batch 6: adapter of this module)
