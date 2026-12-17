// xrenderb38c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb38c60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrenderb38c60e {
namespace {
// B38C60
void ShaderBuilder_AppendSystemConstant(ShaderBuilder* self, ShaderConstant* shaderConstant, s32 arg2) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    String string2{};
    char* characters{};
    if (arg2 < 0) {
        characters = nullptr;
    }
    else {
        auto* assign = exe::NativeString_Assign(&string2, kText_register_c);
        if (&string == assign) {
            characters = nullptr;
        }
        else {
            exe::NativeString_Resize(&string, assign->length, 1);
            characters = string.characters.get();
            if (assign->length != 0) std::memcpy(characters, assign->characters.get(), u32(string.length));
        }
        string2.destroy();
        auto* constructSignedDecimal = exe::NativeString_ConstructSignedDecimal(&string2, arg2);
        const s32 value_0 = constructSignedDecimal->field_0;
        if (value_0 != 0) {
            const s32 length2 = string.length;
            exe::NativeString_Resize(&string, value_0 + length2, 1);
            characters = string.characters.get();
            std::memcpy(characters + length2, pointer<void>(constructSignedDecimal->field_4), u32(value_0));
        }
        string2.destroy();
        auto* assign2 = exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE584C));
        const s32 length3 = assign2->length;
        if (length3 != 0) {
            const s32 length4 = string.length;
            exe::NativeString_Resize(&string, length3 + length4, 1);
            characters = string.characters.get();
            std::memcpy(characters + length4, assign2->characters.get(), u32(length3));
        }
        string2.destroy();
    }
    if (exe::ShaderConstant_GetSecondDimension(shaderConstant) <= pointer<char>(0x1)) {
        if (exe::ShaderConstant_GetArrayCount(shaderConstant) <= pointer<char>(0x1)) {
            if (exe::ShaderConstant_GetFirstDimension(shaderConstant) <= pointer<char>(0x1)) {
                auto* p = characters ? characters : pointer<char>(game::exe::var::data::data_108D6F2);
                auto* nameHeader = exe::ShaderConstant_GetNameHeader(shaderConstant);
                auto* sizedStoragePool_4 = nameHeader->sizedStoragePool_4.get();
                if (!sizedStoragePool_4) sizedStoragePool_4 = pointer<char>(game::exe::var::data::data_108D6F2);
                exe::ShaderSource_AppendFormattedLine(&self->field_4C, kText_float_s_s, sizedStoragePool_4, p);
            }
            else {
                auto* p2 = characters ? characters : pointer<char>(game::exe::var::data::data_108D6F2);
                auto* nameHeader2 = exe::ShaderConstant_GetNameHeader(shaderConstant);
                auto* sizedStoragePool_42 = nameHeader2->sizedStoragePool_4.get();
                if (!sizedStoragePool_42) sizedStoragePool_42 = pointer<char>(game::exe::var::data::data_108D6F2);
                exe::ShaderSource_AppendFormattedLine(&self->field_4C, kText_float_i_s_s, exe::ShaderConstant_GetFirstDimension(shaderConstant), sizedStoragePool_42, p2);
            }
        }
        else if (exe::ShaderConstant_GetFirstDimension(shaderConstant) <= pointer<char>(0x1)) {
            auto* p3 = characters ? characters : pointer<char>(game::exe::var::data::data_108D6F2);
            auto* nameHeader3 = exe::ShaderConstant_GetNameHeader(shaderConstant);
            auto* sizedStoragePool_43 = nameHeader3->sizedStoragePool_4.get();
            if (!sizedStoragePool_43) sizedStoragePool_43 = pointer<char>(game::exe::var::data::data_108D6F2);
            exe::ShaderSource_AppendFormattedLine(&self->field_4C, kText_float_s_i_s, sizedStoragePool_43, exe::ShaderConstant_GetArrayCount(shaderConstant), p3);
        }
        else {
            auto* p4 = characters ? characters : pointer<char>(game::exe::var::data::data_108D6F2);
            auto* nameHeader4 = exe::ShaderConstant_GetNameHeader(shaderConstant);
            auto* sizedStoragePool_44 = nameHeader4->sizedStoragePool_4.get();
            if (!sizedStoragePool_44) sizedStoragePool_44 = pointer<char>(game::exe::var::data::data_108D6F2);
            auto* arrayCount = exe::ShaderConstant_GetArrayCount(shaderConstant);
            exe::ShaderSource_AppendFormattedLine(&self->field_4C, kText_float_i_s_i_s, exe::ShaderConstant_GetFirstDimension(shaderConstant), sizedStoragePool_44, arrayCount, p4);
        }
    }
    else if (exe::ShaderConstant_GetArrayCount(shaderConstant) <= pointer<char>(0x1)) {
        auto* p5 = characters ? characters : pointer<char>(game::exe::var::data::data_108D6F2);
        auto* nameHeader5 = exe::ShaderConstant_GetNameHeader(shaderConstant);
        auto* sizedStoragePool_45 = nameHeader5->sizedStoragePool_4.get();
        if (!sizedStoragePool_45) sizedStoragePool_45 = pointer<char>(game::exe::var::data::data_108D6F2);
        auto* secondDimension = exe::ShaderConstant_GetSecondDimension(shaderConstant);
        exe::ShaderSource_AppendFormattedLine(&self->field_4C, kText_float_ix_i_s_s, exe::ShaderConstant_GetFirstDimension(shaderConstant), secondDimension, sizedStoragePool_45, p5);
    }
    else {
        auto* p6 = characters ? characters : pointer<char>(game::exe::var::data::data_108D6F2);
        auto* nameHeader6 = exe::ShaderConstant_GetNameHeader(shaderConstant);
        auto* sizedStoragePool_46 = nameHeader6->sizedStoragePool_4.get();
        if (!sizedStoragePool_46) sizedStoragePool_46 = pointer<char>(game::exe::var::data::data_108D6F2);
        auto* arrayCount2 = exe::ShaderConstant_GetArrayCount(shaderConstant);
        auto* secondDimension2 = exe::ShaderConstant_GetSecondDimension(shaderConstant);
        exe::ShaderSource_AppendFormattedLine(&self->field_4C, kText_float_ix_i_s_i_s, exe::ShaderConstant_GetFirstDimension(shaderConstant), secondDimension2, sizedStoragePool_46, arrayCount2, p6);
    }
    if (characters) {
        char* p7 = pointer<char>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(p7);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p7, 1);
    }
}

// B38FF0
// to polish: 2 places without a name
void ShaderBuilder_AppendSystemConstantHeader(ShaderBuilder* self, s32 arg1) {
    auto* listHeader = exe::SystemConstantRegistry_GetListHeader(g_108FE94);
    auto* shaderConstant_0 = listHeader->shaderConstant_0.get();
    if (shaderConstant_0 != advance(shaderConstant_0, listHeader->field_4 * 32)) {
        s32 value = 0;
        do {
            const s32 value2 = u32(value) < g_E13078 && u8(arg1) != 0 ? value : -1;
            exe::ShaderBuilder_AppendSystemConstant(self, shaderConstant_0, value2);
            auto* secondDimension = exe::ShaderConstant_GetSecondDimension(shaderConstant_0);
            auto* arrayCount = exe::ShaderConstant_GetArrayCount(shaderConstant_0);
            shaderConstant_0 = advance(shaderConstant_0, 32);
            value += s32(addressOf(secondDimension)) * s32(addressOf(arrayCount));
        } while (shaderConstant_0 != advance(listHeader->shaderConstant_0.get(), listHeader->field_4 * 32));
    }
}

// B39110
// to polish: block left with break, long
void ShaderBuilder_GenerateVertexSource(ShaderBuilder* self) {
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
        exe::ShaderSource_AppendCStringLine(shaderSource, 0, value);
    } while (false);
    exe::ShaderBuilder_AppendSystemConstantHeader(self, 1);
    auto* sizedStoragePool_EC = self->field_74->sizedStoragePool_EC.get();
    if (!sizedStoragePool_EC) sizedStoragePool_EC = pointer<char>(game::exe::var::data::data_108D6F2);
    auto* sizedStoragePool_EC2 = self->field_70->sizedStoragePool_EC.get();
    if (!sizedStoragePool_EC2) sizedStoragePool_EC2 = pointer<char>(game::exe::var::data::data_108D6F2);
    exe::ShaderSource_AppendFormattedLine(shaderSource, kText_s_s, sizedStoragePool_EC2, sizedStoragePool_EC);
    String string{};
    string.construct(pointer<char>(kText_sVertexIn));
    auto* characters = string.characters.get();
    exe::ShaderBuilder_AppendStructDeclaration(self, 0, &string, &self->field_4, 1, 0);
    if (characters) {
        char* p = pointer<char>(string.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, p, 1);
    }
    string.construct(pointer<char>(kText_sSysValues));
    auto* characters2 = string.characters.get();
    exe::ShaderBuilder_AppendStructDeclaration(self, 0, &string, &self->field_10, 0, 0);
    if (characters2) {
        char* p2 = pointer<char>(string.length + 1);
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, p2, 1);
    }
    string.construct(pointer<char>(kText_sVertexOut));
    auto* characters3 = string.characters.get();
    exe::ShaderBuilder_AppendStructDeclaration(self, 0, &string, &self->field_1C, 0, 0);
    if (characters3) {
        char* p3 = pointer<char>(string.length + 1);
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters3, p3, 1);
    }
    exe::ShaderBuilder_AppendInterpolatorStruct(self, 1, 1, 0);
    exe::ShaderBuilder_AppendVertexSamplers(self);
    if (self->field_74->field_15 != 0) exe::ShaderSource_AppendCStringLine(shaderSource, 0, s32(game::exe::var::rdata::rdata_D5F770));
    exe::ShaderSource_AppendCStringLine(shaderSource, 0, s32(game::exe::var::rdata::rdata_D5F870));
    string.construct(pointer<char>(kText_void_ShaderCode_sVertexIn_IN_inout_sSysV));
    auto* characters4 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters4) {
        char* p4 = pointer<char>(string.length + 1);
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters4, p4, 1);
    }
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CE4D38));
    auto* characters5 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters5) {
        char* p5 = pointer<char>(string.length + 1);
        auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters5, p5, 1);
    }
    exe::ShaderSource_AppendStringLine(shaderSource, &self->field_70->field_F0);
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CE4CD4));
    auto* characters6 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters6) {
        char* p6 = pointer<char>(string.length + 1);
        auto* singleton7 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters6, p6, 1);
    }
    string.construct(pointer<char>(kText_void_EffectCode_inout_sSysValues_SYS_ino));
    auto* characters7 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters7) {
        char* p7 = pointer<char>(string.length + 1);
        auto* singleton8 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters7, p7, 1);
    }
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CE4D38));
    auto* characters8 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters8) {
        char* p8 = pointer<char>(string.length + 1);
        auto* singleton9 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters8, p8, 1);
    }
    exe::ShaderSource_AppendStringLine(shaderSource, &self->field_74->field_F0);
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CE4CD4));
    auto* characters9 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters9) {
        char* p9 = pointer<char>(string.length + 1);
        auto* singleton10 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters9, p9, 1);
    }
    exe::ShaderBuilder_AppendInterpolatorPack(self);
    string.construct(pointer<char>(kText_sInterpolators_main_sVertexIn_IN));
    auto* characters10 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters10) {
        char* p10 = pointer<char>(string.length + 1);
        auto* singleton11 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters10, p10, 1);
    }
    string.construct(pointer<char>(game::exe::var::rdata::rdata_CE4D38));
    auto* characters11 = string.characters.get();
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters11) {
        char* p11 = pointer<char>(string.length + 1);
        auto* singleton12 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, characters11, p11, 1);
    }
    exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_sSysValues_SYS_sVertexOut_OUT);
    string.construct(pointer<char>(kText_SYS));
    auto* characters12 = string.characters.get();
    exe::ShaderBuilder_AppendZeroFieldAssignments(self, &string, &self->field_10);
    if (characters12) {
        char* p12 = pointer<char>(string.length + 1);
        auto* singleton13 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, characters12, p12, 1);
    }
    string.construct(pointer<char>(kText_OUT));
    auto* characters13 = string.characters.get();
    exe::ShaderBuilder_AppendZeroFieldAssignments(self, &string, &self->field_1C);
    if (characters13) {
        char* p13 = pointer<char>(string.length + 1);
        auto* singleton14 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, characters13, p13, 1);
    }
    exe::ShaderBuilder_AppendVertexInputDecode(self);
    exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_ShaderCode_IN_SYS_OUT_EffectCode_SYS_OUT);
    exe::ShaderSource_AppendCStringLine(shaderSource, 0, kText_return_PackInterpolators_OUT);
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 1, 1);
    auto* characters14 = string.characters.get();
    const s32 length2 = string.length;
    if (characters14) std::memcpy(characters14, pointer<void>(game::exe::var::rdata::rdata_CE4CD4), u32(length2 + 1));
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters14) {
        auto* singleton15 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton15, singleton15, characters14, length2 + 1, 1);
    }
}

// B3A600
void ShaderBinaryCache_CreatePublished() {
    auto* allocate2 = as<ShaderBinaryCache>(allocate(16u));
    if (!allocate2) {
        g_108D6EC.address = 0;
        return;
    }
    g_108D6EC.address = addressOf(exe::ShaderBinaryCache_Construct(allocate2));
}

// B3A660
void NativeShaderConstantArray_Append8_Provisional(Object_11* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 + 8;
        if (value <= 16) value = 16;
        exe::NativeShaderConstantArray_Reserve16_Provisional(self, value);
    }
    const s32 value2 = self->field_4 * 32 + self->field_0;
    if (value2 != 0) exe::NativeShaderConstantRecord_CopyConstruct_Provisional(value2, arg1);
    ++self->field_4;
}

// B3A750
void ShaderMetadata_AppendMaterialConstant(ShaderMetadata* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    struct { Object_13 part; u8 rest[4]; } local_{};
    Object_13& local = local_.part;
    exe::NativeShaderConstantArray_Append8_Provisional(&self->field_78, extra, exe::NativeShaderConstantRecord_ConstructValues_Provisional(&local, arg1, arg2, arg3, 55, arg4, arg5, arg6));
    local.field_14.destroy();
}

// B3A7E0
// to polish: long
void ShaderBuilder_DestroyNativeStorage(ShaderBuilder* self) {
    self->vtable00 = kTable_ShaderBuilder;
    for (u32 i = 0u; i < u32(self->field_44); ++i) {
        auto* child_40 = self->field_40.get();
        Object_15* child_0 = pointer<Object_15>(child_40->items_0[i]);
        auto* p = &child_40->items_0[i];
        if (child_0) {
            callVirtual(child_0, 0, {1});
            *p = 0;
        }
    }
    for (u32 j = 0u; j < u32(self->field_8); ++j) {
        auto* child_4 = self->field_4.get();
        String* child_02 = pointer<String>(child_4->items_0[j]);
        auto* p2 = &child_4->items_0[j];
        if (child_02) {
            child_02->destroy();
            exe::free(child_02);
            *p2 = 0;
        }
    }
    for (u32 k = 0u; k < u32(self->field_14); ++k) {
        auto* child_10 = self->field_10.get();
        String* child_03 = pointer<String>(child_10->items_0[k]);
        auto* p3 = &child_10->items_0[k];
        if (child_03) {
            child_03->destroy();
            exe::free(child_03);
            *p3 = 0;
        }
    }
    for (u32 m = 0u; m < u32(self->field_2C); ++m) {
        auto* child_28 = self->field_28.get();
        String* child_04 = pointer<String>(child_28->items_0[m]);
        auto* p4 = &child_28->items_0[m];
        if (child_04) {
            child_04->destroy();
            exe::free(child_04);
            *p4 = 0;
        }
    }
    for (u32 n = 0u; n < u32(self->field_20); ++n) {
        auto* child_1C = self->field_1C.get();
        String* child_05 = pointer<String>(child_1C->items_0[n]);
        auto* p5 = &child_1C->items_0[n];
        if (child_05) {
            child_05->destroy();
            exe::free(child_05);
            *p5 = 0;
        }
    }
    for (u32 index = 0u; index < u32(self->field_38); ++index) {
        auto* child_34 = self->field_34.get();
        String* child_06 = pointer<String>(child_34->items_0[index]);
        auto* p6 = &child_34->items_0[index];
        if (child_06) {
            child_06->destroy();
            exe::free(child_06);
            *p6 = 0;
        }
    }
    self->field_9C.destroy();
    const s32 value_68 = self->field_68;
    if (value_68 < 0 && value_68 < 1) {
        auto* new_ = exe::operator_new(2);
        auto* object = new_;
        for (s32 index2 = 0; index2 < self->field_64; ++index2) {
            if (object) at<u16>(object, index2 * 2) = at<u16>(self->field_60, index2 * 2);
        }
        exe::free_BF6989(self->field_60);
        self->field_60.address = addressOf(new_);
        self->field_68 = 1;
    }
    const s32 value_64 = self->field_64;
    if (value_64 < 0) {
        s32 value = value_64 * 2;
        do {
            auto* object2 = as<Object_20>(&self->field_60->items_0[value]);
            if (object2) {
                object2->field_0 = 255;
                object2->field_1 = 255;
            }
            value += 2;
        } while (value < 0);
    }
    while (self->field_64 > 0) --self->field_64;
    self->field_64 = 0;
    exe::free_BF6989(self->field_60);
    const s32 value_5C = self->field_5C;
    if (value_5C < 0 && value_5C < 1) {
        auto* new_2 = as<Object_21>(exe::operator_new(2));
        auto* object3 = new_2;
        for (s32 index3 = 0; index3 < self->field_58; ++index3) {
            if (object3) at<u16>(object3, index3 * 2) = at<u16>(self->field_54, index3 * 2);
        }
        exe::free_BF6989(self->field_54);
        self->field_54.address = addressOf(new_2);
        self->field_5C = 1;
    }
    const s32 value_58 = self->field_58;
    if (value_58 < 0) {
        s32 value2 = value_58 * 2;
        do {
            auto* object4 = as<Object_22>(&self->field_54->items_0[value2]);
            if (object4) {
                object4->field_0 = 255;
                object4->field_1 = 255;
            }
            value2 += 2;
        } while (value2 < 0);
    }
    while (self->field_58 > 0) --self->field_58;
    self->field_58 = 0;
    exe::free_BF6989(self->field_54);
    as<String>(&self->field_4C)->destroy();
    const s32 value_48 = self->field_48;
    if (value_48 < 0 && value_48 < 6) {
        auto* new_3 = as<Object_14>(exe::operator_new(24));
        auto* object5 = new_3;
        for (s32 index4 = 0; index4 < self->field_44; ++index4) {
            if (object5) object5->items_0[index4] = self->field_40->items_0[index4];
        }
        exe::free_BF6989(self->field_40);
        self->field_40.address = addressOf(new_3);
        self->field_48 = 6;
    }
    const s32 value_44 = self->field_44;
    if (value_44 < 0) {
        s32 value3 = value_44 * 4;
        do {
            auto* p7 = as<s32>(advance(self->field_40.get(), value3));
            if (p7) *p7 = 0;
            value3 += 4;
        } while (value3 < 0);
    }
    while (self->field_44 > 0) --self->field_44;
    self->field_44 = 0;
    exe::free_BF6989(self->field_40);
    const s32 value_3C = self->field_3C;
    if (value_3C < 0 && value_3C < 10) {
        auto* new_4 = as<Object_18>(exe::operator_new(40));
        auto* object6 = new_4;
        for (s32 index5 = 0; index5 < self->field_38; ++index5) {
            if (object6) object6->items_0[index5] = self->field_34->items_0[index5];
        }
        exe::free_BF6989(self->field_34);
        self->field_34.address = addressOf(new_4);
        self->field_3C = 10;
    }
    const s32 value_38 = self->field_38;
    if (value_38 < 0) {
        s32 value4 = value_38 * 4;
        do {
            auto* p8 = as<s32>(advance(self->field_34.get(), value4));
            if (p8) *p8 = 0;
            value4 += 4;
        } while (value4 < 0);
    }
    while (self->field_38 > 0) --self->field_38;
    self->field_38 = 0;
    exe::free_BF6989(self->field_34);
    const s32 value_30 = self->field_30;
    if (value_30 < 0 && value_30 < 10) {
        auto* new_5 = as<Object_17>(exe::operator_new(40));
        auto* object7 = new_5;
        for (s32 index6 = 0; index6 < self->field_2C; ++index6) {
            if (object7) object7->items_0[index6] = self->field_28->items_0[index6];
        }
        exe::free_BF6989(self->field_28);
        self->field_28.address = addressOf(new_5);
        self->field_30 = 10;
    }
    const s32 value_2C = self->field_2C;
    if (value_2C < 0) {
        s32 value5 = value_2C * 4;
        do {
            auto* p9 = as<s32>(advance(self->field_28.get(), value5));
            if (p9) *p9 = 0;
            value5 += 4;
        } while (value5 < 0);
    }
    while (self->field_2C > 0) --self->field_2C;
    self->field_2C = 0;
    exe::free_BF6989(self->field_28);
    const s32 value_24 = self->field_24;
    if (value_24 < 0 && value_24 < 10) {
        auto* new_6 = as<Object_16>(exe::operator_new(40));
        auto* object8 = new_6;
        for (s32 index7 = 0; index7 < self->field_20; ++index7) {
            if (object8) object8->items_0[index7] = self->field_1C->items_0[index7];
        }
        exe::free_BF6989(self->field_1C);
        self->field_1C.address = addressOf(new_6);
        self->field_24 = 10;
    }
    const s32 value_20 = self->field_20;
    if (value_20 < 0) {
        s32 value6 = value_20 * 4;
        do {
            auto* p10 = as<s32>(advance(self->field_1C.get(), value6));
            if (p10) *p10 = 0;
            value6 += 4;
        } while (value6 < 0);
    }
    while (self->field_20 > 0) --self->field_20;
    self->field_20 = 0;
    exe::free_BF6989(self->field_1C);
    const s32 value_18 = self->field_18;
    if (value_18 < 0 && value_18 < 10) {
        auto* new_7 = as<Object_16>(exe::operator_new(40));
        auto* object9 = new_7;
        for (s32 index8 = 0; index8 < self->field_14; ++index8) {
            if (object9) object9->items_0[index8] = self->field_10->items_0[index8];
        }
        exe::free_BF6989(self->field_10);
        self->field_10.address = addressOf(new_7);
        self->field_18 = 10;
    }
    const s32 value_14 = self->field_14;
    if (value_14 < 0) {
        s32 value7 = value_14 * 4;
        do {
            auto* p11 = as<s32>(advance(self->field_10.get(), value7));
            if (p11) *p11 = 0;
            value7 += 4;
        } while (value7 < 0);
    }
    while (self->field_14 > 0) --self->field_14;
    self->field_14 = 0;
    exe::free_BF6989(self->field_10);
    const s32 value_C = self->field_C;
    if (value_C < 0 && value_C < 10) {
        auto* new_8 = as<Object_16>(exe::operator_new(40));
        auto* object10 = new_8;
        for (s32 index9 = 0; index9 < self->field_8; ++index9) {
            if (object10) object10->items_0[index9] = self->field_4->items_0[index9];
        }
        exe::free_BF6989(self->field_4);
        self->field_4.address = addressOf(new_8);
        self->field_C = 10;
    }
    const s32 value_8 = self->field_8;
    if (value_8 < 0) {
        s32 value8 = value_8 * 4;
        do {
            auto* p12 = as<s32>(advance(self->field_4.get(), value8));
            if (p12) *p12 = 0;
            value8 += 4;
        } while (value8 < 0);
    }
    while (self->field_8 > 0) --self->field_8;
    self->field_8 = 0;
    exe::free_BF6989(self->field_4);
}

// B3B140
void ShaderBinaryCache_ReleasePublished() {
    auto* shaderBinaryCache = g_108D6EC.get();
    if (shaderBinaryCache) {
        exe::ShaderBinaryCache_Destroy(shaderBinaryCache);
        exe::free(shaderBinaryCache);
        g_108D6EC.address = 0;
    }
}

// B3B1E0
void NativeShaderReflectionOwner_Destroy_Provisional(RefCounted* self) {
    auto* p = as<s32>(advance(self, 120));
    exe::NativeShaderConstantArray_Resize_Provisional(p, 0);
    exe::free_BF6989(*p);
    exe::RefCounted_DestroyBase(self);
}

// B3B280
// to polish: block left with break
void ShaderBuilder_AddDescriptorSamplers(ShaderBuilder* self, MaterialPass* materialPass, Object_25* object) {
    s32 value{};
    void* p{};
    s32 value_94{};
    s32 value_14{};
    Object_27* vtable{};
    s32 singleton{};
    ParticleClock* particleClock_C4{};
    s32 value_20{};
    Object_30* options{};
    u32 j{};
    for (u32 i = 0u; i < object->field_C8; ++i) {
        do {
            particleClock_C4 = object->particleClock_C4.get();
            vtable = particleClock_C4->vtable[i].get();
            value_14 = vtable->field_14;
            if (value_14 == 0) {
                value_20 = vtable->field_20;
            }
            else {
                if (value_14 == 1) {
                    singleton = exe::ParticleClock_GetSingleton(particleClock_C4);
                    p = &vtable->field_18;
                    options = exe::load_native_sampler_with_default_options(singleton, p);
                    if (!options) break;
                    exe::MaterialPass_AppendBinding(materialPass, self->field_8C, options, p);
                    materialPass->field_80 = 1;
                    if (call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(options, 4)}) != 0) {
                        ++self->field_8C;
                        break;
                    }
                    callVirtual(options, 0);
                    ++self->field_8C;
                    break;
                }
                if (value_14 != 3) break;
                exe::MaterialEffect_SetTextureName(self->materialEffect_78, vtable->field_20, &vtable->field_18);
                value_20 = -1 - vtable->field_20;
            }
            exe::MaterialPass_AppendTextureReference(materialPass, value_20, vtable->field_C);
            ++self->field_8C;
        } while (false);
        auto* child_24 = vtable->field_24.get();
        for (j = 0u; j < child_24->field_4; ++j) {
            if (vtable->field_C == 0) {
                value_94 = self->field_94;
            }
            else {
                value_94 = self->field_90 + 16;
            }
            value = at<s32>(child_24->field_0, s32(j) * 8);
            exe::MaterialPass_SetSamplerState(materialPass, value_94, value, at<s32>(child_24->field_0, s32(j) * 8 + 4));
            child_24 = vtable->field_24.get();
        }
        if (vtable->field_C == 0) {
            ++self->field_94;
        }
        else {
            ++self->field_90;
        }
    }
}

// B3C3A0
s32 ShaderBuilder_CreateMaterialProgram(ShaderBuilder* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, String* string, s32 arg6, u32 arg7) {
    ShaderBuilder shaderBuilder{};
    exe::ShaderBuilder_ConstructNativeStorage(&shaderBuilder);
    shaderBuilder.field_9C.assign(*string);
    shaderBuilder.field_A9 = u8(arg4);
    shaderBuilder.field_AC = arg7;
    shaderBuilder.field_A4 = arg3;
    shaderBuilder.field_A8 = u8(arg2);
    shaderBuilder.field_AA = u8(arg6);
    shaderBuilder.field_98 = arg7 < 3u;
    const s32 compileMaterialPass = exe::ShaderBuilder_CompileMaterialPass(&shaderBuilder, self, extra, arg1);
    exe::ShaderBuilder_DestroyNativeStorage(&shaderBuilder);
    return compileMaterialPass;
}

// ---- functions whose arguments come in registers
void enter_B3A750(Cpu& c) { enterPrivate(c, 6, [&] { return ShaderMetadata_AppendMaterialConstant(incoming<ShaderMetadata*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3), incomingArgument<s32>(c, 4), incomingArgument<s32>(c, 5)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendSystemConstant), "auto_render", "ShaderBuilder_AppendSystemConstant", GAME_MEMBER(ShaderBuilder_AppendSystemConstant)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendSystemConstantHeader), "auto_render", "ShaderBuilder_AppendSystemConstantHeader", GAME_MEMBER(ShaderBuilder_AppendSystemConstantHeader)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_GenerateVertexSource), "auto_render", "ShaderBuilder_GenerateVertexSource", GAME_MEMBER(ShaderBuilder_GenerateVertexSource)},
    {EXE_ROW(fn::render::BSP_ShaderBinaryCache_CreatePublished), "auto_render", "ShaderBinaryCache_CreatePublished", GAME_STDCALL(ShaderBinaryCache_CreatePublished)},
    {EXE_ROW(fn::render::BSP_NativeShaderConstantArray_Append8_Provisiona), "auto_render", "NativeShaderConstantArray_Append8_Provisional", GAME_MEMBER(NativeShaderConstantArray_Append8_Provisional)},
    {s32(game::exe::fn::render::BSP_ShaderMetadata_AppendMaterialConstant), "auto_render", "ShaderMetadata_AppendMaterialConstant", enter_B3A750},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_DestroyNativeStorage), "auto_render", "ShaderBuilder_DestroyNativeStorage", GAME_MEMBER(ShaderBuilder_DestroyNativeStorage)},
    {EXE_ROW(fn::render::BSP_ShaderBinaryCache_ReleasePublished), "auto_render", "ShaderBinaryCache_ReleasePublished", GAME_STDCALL(ShaderBinaryCache_ReleasePublished)},
    {EXE_ROW(fn::render::NativeShaderReflectionOwner_Destroy_Provisional), "auto_render", "NativeShaderReflectionOwner_Destroy_Provisional", GAME_MEMBER(NativeShaderReflectionOwner_Destroy_Provisional)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AddDescriptorSamplers), "auto_render", "ShaderBuilder_AddDescriptorSamplers", GAME_MEMBER(ShaderBuilder_AddDescriptorSamplers)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_CreateMaterialProgram), "auto_render", "ShaderBuilder_CreateMaterialProgram", GAME_REGISTERS(ShaderBuilder_CreateMaterialProgram)},
};
extern "C" const x32::Fn k3a_00B38FF0 = GAME_MEMBER(ShaderBuilder_AppendSystemConstantHeader); extern "C" void k3_00B38FF0(x32::Cpu& c) { k3a_00B38FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3A7E0 = GAME_MEMBER(ShaderBuilder_DestroyNativeStorage); extern "C" void k3_00B3A7E0(x32::Cpu& c) { k3a_00B3A7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3B280 = GAME_MEMBER(ShaderBuilder_AddDescriptorSamplers); extern "C" void k3_00B3B280(x32::Cpu& c) { k3a_00B3B280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B38C60 = GAME_MEMBER(ShaderBuilder_AppendSystemConstant); extern "C" void k3_00B38C60(x32::Cpu& c) { k3a_00B38C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B39110 = GAME_MEMBER(ShaderBuilder_GenerateVertexSource); extern "C" void k3_00B39110(x32::Cpu& c) { k3a_00B39110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3A600 = GAME_STDCALL(ShaderBinaryCache_CreatePublished); extern "C" void k3_00B3A600(x32::Cpu& c) { k3a_00B3A600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3B140 = GAME_STDCALL(ShaderBinaryCache_ReleasePublished); extern "C" void k3_00B3B140(x32::Cpu& c) { k3a_00B3B140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B3C3A0 = GAME_REGISTERS(ShaderBuilder_CreateMaterialProgram); extern "C" void k3_00B3C3A0(x32::Cpu& c) { k3a_00B3C3A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
