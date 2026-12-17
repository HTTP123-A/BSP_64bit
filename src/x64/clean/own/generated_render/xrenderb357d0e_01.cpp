// xrenderb357d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb357d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb357d0e {
namespace {
// B357D0
void ShaderBuilder_AppendZeroFieldAssignments(ShaderBuilder* self, String* string, Object_4* object) {
    auto* shaderSource = &self->field_4C;
    for (u32 i = 0u; i < object->field_4; ++i) {
        u32 value_4 = object->field_0.get()[i]->field_4;
        if (value_4 == 0u) value_4 = game::exe::var::data::data_108D6F2;
        exe::ShaderSource_AppendFormattedLine(shaderSource, kText_s_s_0, exe::NativeString_DataOrEmpty(string), value_4);
    }
}

// B36800
// to polish: 70 places without a name, block left with break, long
void ShaderBuilder_SelectInterpolatorFields(ShaderBuilder* self, u32* to, u32* to2, PointerArray* pointerArray) {
    auto* allocate2 = as<ShaderField>(allocate(28u));
    String string{};
    s32 constructNamed{};
    u32 value{};
    if (!allocate2) {
        constructNamed = 0;
        value = 0u;
    }
    else {
        exe::NativeString_Assign(&string, kText_ScreenSpacePos);
        constructNamed = exe::ShaderField_ConstructNamed(allocate2, &string, 0, 4, 0, 0, 0);
        value = 1u;
    }
    const s32 capacity = pointerArray->capacity;
    if (pointerArray->count == capacity) {
        s32 value2 = capacity + 5;
        if (value2 <= 10) value2 = 10;
        exe::PointerArray_ReserveMinimumTen(pointerArray, value2);
    }
    s32* p = pointer<s32>(pointerArray->block + pointerArray->count * 4);
    if (p) *p = constructNamed;
    ++pointerArray->count;
    if (value & 1) string.destroy();
    auto* child_70 = self->field_70.get();
    s32 value3{};
    u32 value4{};
    s32 value5{};
    if (child_70->field_E0 == 0u) {
        value5 = 0;
        value3 = 0;
    }
    else {
        u32 value6 = 0u;
        value5 = 0;
        value3 = 0;
        s32 value7{};
        u32 value8{};
        u32 value9{};
        u32 value11{};
        u32 value12{};
        s32 value10{};
        u32 value13{};
        u32 value14{};
        u32 value15{};
        s32 value16{};
        u32 value17{};
        u32 value18{};
        u32 value19{};
        u32 value20{};
        u32 value21{};
        Object_10* child_DC{};
        do {
            bool leave = false;
            bool leave2 = false;
            do {
                value4 &= 0xFFFFFFu;
                if (!to) {
                    if (!to2) {
                        value10 = value6 * 4;
                        value17 = at<s32>(pointer<u8>(at<s32>(child_70->field_DC, value10)), 12);
                        if (value17 == 0u) {
                            value18 = 0u;
                            leave2 = true;
                            break;
                        }
                        value14 = 0u;
                        value18 = 0u;
                        for (;;) {
                            value19 = value14 + 1;
                            value18 = value18 | (1u << s32(value14 & 0x1Fu));
                            if (value19 >= value17) {
                                leave2 = true;
                                break;
                            }
                            value14 = value19;
                        }
                        if (leave2) break;
                    }
                }
                else {
                    value10 = value6 * 4;
                    if (at<s32>(pointer<u8>(at<s32>(child_70->field_DC, value10)), 20) == 2) {
                        value21 = at<s32>(pointer<u8>(at<s32>(child_70->field_DC, value10)), 12);
                        if (value21 == 0u) {
                            value17 = 0u;
                            value18 = 0u;
                        }
                        else {
                            value20 = value21 - 1;
                            value9 = 0u;
                            value17 = 0u;
                            value18 = 0u;
                            do {
                                value12 = s32(value21 - value9) + value5 - 1;
                                value16 = to[s32(value12 >> 2)] & (1u << s32(value12 & 3));
                                if (value16 != 0) {
                                    ++value17;
                                    value4 = (value4 & 0xFFFFFFu) | 0x1000000u;
                                    value18 = value18 | (1u << s32(value20 & 0x1Fu));
                                }
                                ++value9;
                                --value20;
                            } while (value9 < value21);
                        }
                        value5 += s32(value21);
                        break;
                    }
                    if (!to2) {
                        leave = true;
                        break;
                    }
                }
                child_DC = child_70->field_DC.get();
                value10 = value6 * 4;
                if (at<s32>(pointer<u8>(at<s32>(child_DC, value10)), 20) != 1) {
                    leave = true;
                    break;
                }
                value11 = at<s32>(pointer<u8>(at<s32>(child_DC, value10)), 12);
                if (value11 == 0u) {
                    value17 = 0u;
                    value18 = 0u;
                }
                else {
                    value8 = value11 - 1;
                    value13 = 0u;
                    value17 = 0u;
                    value18 = 0u;
                    do {
                        value15 = s32(value11 - value13) + value3 - 1;
                        value7 = to2[s32(value15 >> 2)] & (1u << s32(value15 & 3));
                        if (value7 != 0) {
                            ++value17;
                            value4 = (value4 & 0xFFFFFFu) | 0x1000000u;
                            value18 = value18 | (1u << s32(value8 & 0x1Fu));
                        }
                        ++value13;
                        --value8;
                    } while (value13 < value11);
                }
                value3 += s32(value11);
            } while (false);
            if (!leave && !leave2 && value4 >> 24 == 0u) leave = true;
            if (!leave) {
                auto* allocate3 = as<String>(allocate(28u));
                string.length = addressOf(allocate3);
                if (!allocate3) {
                    allocate3 = nullptr;
                }
                else {
                    auto* child_702 = self->field_70.get();
                    const s32 value22 = at<s32>(pointer<u8>(at<s32>(child_702->field_DC, value10)), 20);
                    const s32 value23 = at<s32>(pointer<u8>(at<s32>(child_702->field_DC, value10)), 24);
                    String* string2 = pointer<String>(at<s32>(child_702->field_DC, value10));
                    const s32 value24 = at<s32>(pointer<u8>(at<s32>(child_702->field_DC, value10)), 8);
                    allocate3->length = 0;
                    allocate3->characters.address = 0;
                    allocate3->assign(*string2);
                    at<s32>(allocate3, 8) = value24;
                    at<s32>(allocate3, 12) = value17;
                    at<s32>(allocate3, 16) = value18;
                    at<s32>(allocate3, 20) = value22;
                    at<s32>(allocate3, 24) = value23;
                }
                const s32 capacity2 = pointerArray->capacity;
                if (pointerArray->count == capacity2) {
                    s32 value25 = capacity2 + 5;
                    if (value25 <= 10) value25 = 10;
                    exe::PointerArray_ReserveMinimumTen(pointerArray, value25);
                }
                Ref<String>* p2 = pointer<Ref<String>>(pointerArray->block + pointerArray->count * 4);
                if (p2) (*p2).address = addressOf(allocate3);
                ++pointerArray->count;
            }
            child_70 = self->field_70.get();
            ++value6;
        } while (value6 < child_70->field_E0);
    }
    auto* child_74 = self->field_74.get();
    u32 value26{};
    s32 value27{};
    Object_12* child_DC2{};
    s32 value28{};
    u32 value29{};
    Object_12* child_DC3{};
    u32 value31{};
    u32 value32{};
    u32 value33{};
    u32 value34{};
    u32 value35{};
    u32 value36{};
    u32 value37{};
    u32 value38{};
    u32 value39{};
    u32 value40{};
    s32 value30{};
    for (u32 i = 0u; i < child_74->field_E0; ++i) {
        bool leave3 = false;
        bool leave4 = false;
        do {
            value4 &= 0xFFFFFFu;
            if (!to) {
                if (!to2) {
                    value30 = i * 4;
                    value33 = at<s32>(pointer<u8>(at<s32>(child_74->field_DC, value30)), 12);
                    if (value33 == 0u) {
                        value34 = 0u;
                        leave4 = true;
                        break;
                    }
                    value37 = 0u;
                    value34 = 0u;
                    for (;;) {
                        value26 = value37 + 1;
                        value34 = value34 | (1u << s32(value37 & 0x1Fu));
                        if (value26 >= value33) {
                            leave4 = true;
                            break;
                        }
                        value37 = value26;
                    }
                    if (leave4) break;
                }
            }
            else {
                value30 = i * 4;
                child_DC2 = child_74->field_DC.get();
                if (at<s32>(pointer<u8>(at<s32>(child_DC2, value30)), 20) == 2) {
                    value31 = at<s32>(pointer<u8>(at<s32>(child_DC2, value30)), 12);
                    if (value31 == 0u) {
                        value33 = 0u;
                        value34 = 0u;
                    }
                    else {
                        value29 = value31 - 1;
                        value36 = 0u;
                        value33 = 0u;
                        value34 = 0u;
                        do {
                            value38 = s32(value31 - value36) + value5 - 1;
                            value27 = to[s32(value38 >> 2)] & (1u << s32(value38 & 3));
                            if (value27 != 0) {
                                ++value33;
                                value4 = (value4 & 0xFFFFFFu) | 0x1000000u;
                                value34 = value34 | (1u << s32(value29 & 0x1Fu));
                            }
                            ++value36;
                            --value29;
                        } while (value36 < value31);
                    }
                    value5 += s32(value31);
                    break;
                }
                if (!to2) {
                    leave3 = true;
                    break;
                }
            }
            value30 = i * 4;
            child_DC3 = child_74->field_DC.get();
            if (at<s32>(pointer<u8>(at<s32>(child_DC3, value30)), 20) != 1) {
                leave3 = true;
                break;
            }
            value35 = at<s32>(pointer<u8>(at<s32>(child_DC3, value30)), 12);
            if (value35 == 0u) {
                value33 = 0u;
                value34 = 0u;
            }
            else {
                value32 = value35 - 1;
                value39 = 0u;
                value33 = 0u;
                value34 = 0u;
                do {
                    value40 = s32(value35 - value39) + value3 - 1;
                    value28 = to2[s32(value40 >> 2)] & (1u << s32(value40 & 3));
                    if (value28 != 0) {
                        ++value33;
                        value4 = (value4 & 0xFFFFFFu) | 0x1000000u;
                        value34 = value34 | (1u << s32(value32 & 0x1Fu));
                    }
                    ++value39;
                    --value32;
                } while (value39 < value35);
            }
            value3 += s32(value35);
        } while (false);
        if (!leave3 && !leave4 && value4 >> 24 == 0u) leave3 = true;
        if (!leave3) {
            auto* allocate4 = as<String>(allocate(28u));
            string.length = addressOf(allocate4);
            if (!allocate4) {
                allocate4 = nullptr;
            }
            else {
                auto* child_742 = self->field_74.get();
                const s32 value41 = at<s32>(pointer<u8>(at<s32>(child_742->field_DC, value30)), 20);
                const s32 value42 = at<s32>(pointer<u8>(at<s32>(child_742->field_DC, value30)), 24);
                String* string3 = pointer<String>(at<s32>(child_742->field_DC, value30));
                const s32 value43 = at<s32>(pointer<u8>(at<s32>(child_742->field_DC, value30)), 8);
                allocate4->length = 0;
                allocate4->characters.address = 0;
                allocate4->assign(*string3);
                at<s32>(allocate4, 8) = value43;
                at<s32>(allocate4, 12) = value33;
                at<s32>(allocate4, 16) = value34;
                at<s32>(allocate4, 20) = value41;
                at<s32>(allocate4, 24) = value42;
            }
            const s32 capacity3 = pointerArray->capacity;
            if (pointerArray->count == capacity3) {
                s32 value44 = capacity3 + 5;
                if (value44 <= 10) value44 = 10;
                exe::PointerArray_ReserveMinimumTen(pointerArray, value44);
            }
            Ref<String>* p3 = pointer<Ref<String>>(pointerArray->block + pointerArray->count * 4);
            if (p3) (*p3).address = addressOf(allocate4);
            ++pointerArray->count;
        }
        child_74 = self->field_74.get();
    }
}

// B36E30
void ShaderBuilder_AppendInterpolatorStruct(ShaderBuilder* self, s32 arg1, s32 arg2, s32 arg3) {
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 24, 1);
    auto* characters = string.characters.get();
    String* length2 = pointer<String>(string.length);
    if (characters) std::memcpy(characters, pointer<void>(kText_struct_sInterpolators), addressOf(advance(length2, 1)));
    auto* shaderSource = &self->field_4C;
    exe::ShaderSource_AppendStringLine(shaderSource, &string);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, advance(length2, 1), 1);
    }
    if (u8(arg1) != 0) exe::ShaderSource_AppendCStringLine(shaderSource, shaderSource, kText_float4_Position_POSITION0);
    const u32 value_58 = self->field_58;
    const s32 value = value_58 + 3;
    const u32 value2 = value + s32((value >> 31) & 3) >> 2;
    char* p = pointer<char>(value_58 & 0x80000003u);
    self->field_7C = value2;
    bool yes = p != nullptr;
    if (s32(addressOf(p)) < 0) {
        p = pointer<char>(((addressOf(p - 1)) | 0xFFFFFFFCu) + 1);
        yes = p != nullptr;
    }
    if (!yes) p = pointer<char>(0x4);
    self->sizedStoragePool_80.address = addressOf(p);
    if (value2 != 0u) {
        u32 value3 = 0u;
        do {
            auto* p2 = value3 != self->field_7C - 1 ? pointer<char>(0x4) : self->sizedStoragePool_80.get();
            exe::ShaderSource_AppendFormattedLine(shaderSource, kText_float_i_TexCoord_i_TEXCOORD_i, p2, value3, value3);
            ++value3;
        } while (value3 < self->field_7C);
    }
    const u32 value_64 = self->field_64;
    const s32 value4 = value_64 + 3;
    const u32 value5 = value4 + s32((value4 >> 31) & 3) >> 2;
    char* p3 = pointer<char>(value_64 & 0x80000003u);
    self->field_84 = value5;
    bool yes2 = p3 != nullptr;
    if (s32(addressOf(p3)) < 0) {
        p3 = pointer<char>(((addressOf(p3 - 1)) | 0xFFFFFFFCu) + 1);
        yes2 = p3 != nullptr;
    }
    if (!yes2) p3 = pointer<char>(0x4);
    self->sizedStoragePool_88.address = addressOf(p3);
    if (value5 != 0u) {
        u32 value6 = 0u;
        do {
            auto* p4 = value6 != self->field_84 - 1 ? pointer<char>(0x4) : self->sizedStoragePool_88.get();
            exe::ShaderSource_AppendFormattedLine(shaderSource, kText_float_i_Color_i_COLOR_i, p4, value6, value6);
            ++value6;
        } while (value6 < self->field_84);
    }
    if (self->field_6C != 255 && u8(arg2) != 0) exe::ShaderSource_AppendCStringLine(shaderSource, shaderSource, kText_float_Fog_FOG);
    if (u8(arg3) != 0 && (self->field_70->field_30 != 0 || self->field_74->field_30 != 0)) {
        exe::ShaderSource_AppendCStringLine(shaderSource, shaderSource, kText_float2_vPos_VPOS);
    }
    exe::ShaderSource_AppendCStringLine(shaderSource, shaderSource, kText_x);
}

// B37EF0
// to polish: block left with break
void ShaderBuilder_AppendPixelSamplers(ShaderBuilder* self) {
    auto* child_70 = self->field_70.get();
    u32 value{};
    if (child_70->field_C8 == 0u) {
        value = 0u;
    }
    else {
        u32 value2 = 0u;
        value = 0u;
        s32 value_10{};
        s32 value3{};
        ShaderSource* shaderSource{};
        Object_13* object{};
        char* sizedStoragePool_8{};
        do {
            do {
                object = child_70->field_C4.get()[s32(value2)].get();
                if (object->field_C == 0) {
                    value_10 = object->field_10;
                    if (value_10 == 1) {
                        sizedStoragePool_8 = object->sizedStoragePool_8.get();
                        if (!sizedStoragePool_8) sizedStoragePool_8 = pointer<char>(game::exe::var::data::data_108D6F2);
                        value3 = kText_sampler1D_s_register_s_i;
                    }
                    else {
                        if (value_10 == 2) {
                            sizedStoragePool_8 = object->sizedStoragePool_8.get();
                            if (!sizedStoragePool_8) sizedStoragePool_8 = pointer<char>(game::exe::var::data::data_108D6F2);
                            shaderSource = &self->field_4C;
                            value3 = kText_sampler2D_s_register_s_i;
                            exe::ShaderSource_AppendFormattedLine(shaderSource, value3, sizedStoragePool_8, value);
                            ++value;
                            break;
                        }
                        if (value_10 == 4) {
                            sizedStoragePool_8 = object->sizedStoragePool_8.get();
                            if (!sizedStoragePool_8) sizedStoragePool_8 = pointer<char>(game::exe::var::data::data_108D6F2);
                            shaderSource = &self->field_4C;
                            value3 = kText_sampler3D_s_register_s_i;
                            exe::ShaderSource_AppendFormattedLine(shaderSource, value3, sizedStoragePool_8, value);
                            ++value;
                            break;
                        }
                        if (value_10 != 3) {
                            ++value;
                            break;
                        }
                        sizedStoragePool_8 = object->sizedStoragePool_8.get();
                        if (!sizedStoragePool_8) sizedStoragePool_8 = pointer<char>(game::exe::var::data::data_108D6F2);
                        value3 = kText_samplerCUBE_s_register_s_i;
                    }
                    shaderSource = &self->field_4C;
                    exe::ShaderSource_AppendFormattedLine(shaderSource, value3, sizedStoragePool_8, value);
                    ++value;
                }
            } while (false);
            child_70 = self->field_70.get();
            ++value2;
        } while (value2 < child_70->field_C8);
    }
    auto* child_74 = self->field_74.get();
    s32 value4{};
    ShaderSource* shaderSource2{};
    s32 value_102{};
    char* sizedStoragePool_82{};
    Object_14* object2{};
    for (u32 i = 0u; i < child_74->field_C8; ++i) {
        do {
            object2 = child_74->field_C4.get()[i].get();
            if (object2->field_C == 0) {
                value_102 = object2->field_10;
                if (value_102 == 1) {
                    sizedStoragePool_82 = object2->sizedStoragePool_8.get();
                    if (!sizedStoragePool_82) sizedStoragePool_82 = pointer<char>(game::exe::var::data::data_108D6F2);
                    value4 = kText_sampler1D_s_register_s_i;
                }
                else {
                    if (value_102 == 2) {
                        sizedStoragePool_82 = object2->sizedStoragePool_8.get();
                        if (!sizedStoragePool_82) sizedStoragePool_82 = pointer<char>(game::exe::var::data::data_108D6F2);
                        shaderSource2 = &self->field_4C;
                        value4 = kText_sampler2D_s_register_s_i;
                        exe::ShaderSource_AppendFormattedLine(shaderSource2, value4, sizedStoragePool_82, value);
                        ++value;
                        break;
                    }
                    if (value_102 == 4) {
                        sizedStoragePool_82 = object2->sizedStoragePool_8.get();
                        if (!sizedStoragePool_82) sizedStoragePool_82 = pointer<char>(game::exe::var::data::data_108D6F2);
                        shaderSource2 = &self->field_4C;
                        value4 = kText_sampler3D_s_register_s_i;
                        exe::ShaderSource_AppendFormattedLine(shaderSource2, value4, sizedStoragePool_82, value);
                        ++value;
                        break;
                    }
                    if (value_102 != 3) {
                        ++value;
                        break;
                    }
                    sizedStoragePool_82 = object2->sizedStoragePool_8.get();
                    if (!sizedStoragePool_82) sizedStoragePool_82 = pointer<char>(game::exe::var::data::data_108D6F2);
                    value4 = kText_samplerCUBE_s_register_s_i;
                }
                shaderSource2 = &self->field_4C;
                exe::ShaderSource_AppendFormattedLine(shaderSource2, value4, sizedStoragePool_82, value);
                ++value;
            }
        } while (false);
        child_74 = self->field_74.get();
    }
}

// B38080
// to polish: block left with break
void ShaderBuilder_AppendVertexSamplers(ShaderBuilder* self) {
    auto* child_70 = self->field_70.get();
    u32 value{};
    if (child_70->field_C8 == 0u) {
        value = 0u;
    }
    else {
        u32 value2 = 0u;
        value = 0u;
        Object_13* object{};
        s32 value3{};
        ShaderSource* shaderSource{};
        s32 value_10{};
        char* sizedStoragePool_8{};
        do {
            do {
                object = child_70->field_C4.get()[s32(value2)].get();
                if (object->field_C != 0) {
                    value_10 = object->field_10;
                    if (value_10 == 1) {
                        sizedStoragePool_8 = object->sizedStoragePool_8.get();
                        if (!sizedStoragePool_8) sizedStoragePool_8 = pointer<char>(game::exe::var::data::data_108D6F2);
                        value3 = kText_sampler1D_s_register_s_i;
                    }
                    else {
                        if (value_10 == 2) {
                            sizedStoragePool_8 = object->sizedStoragePool_8.get();
                            if (!sizedStoragePool_8) sizedStoragePool_8 = pointer<char>(game::exe::var::data::data_108D6F2);
                            shaderSource = &self->field_4C;
                            value3 = kText_sampler2D_s_register_s_i;
                            exe::ShaderSource_AppendFormattedLine(shaderSource, value3, sizedStoragePool_8, value);
                            ++value;
                            break;
                        }
                        if (value_10 == 4) {
                            sizedStoragePool_8 = object->sizedStoragePool_8.get();
                            if (!sizedStoragePool_8) sizedStoragePool_8 = pointer<char>(game::exe::var::data::data_108D6F2);
                            shaderSource = &self->field_4C;
                            value3 = kText_sampler3D_s_register_s_i;
                            exe::ShaderSource_AppendFormattedLine(shaderSource, value3, sizedStoragePool_8, value);
                            ++value;
                            break;
                        }
                        if (value_10 != 3) {
                            ++value;
                            break;
                        }
                        sizedStoragePool_8 = object->sizedStoragePool_8.get();
                        if (!sizedStoragePool_8) sizedStoragePool_8 = pointer<char>(game::exe::var::data::data_108D6F2);
                        value3 = kText_samplerCUBE_s_register_s_i;
                    }
                    shaderSource = &self->field_4C;
                    exe::ShaderSource_AppendFormattedLine(shaderSource, value3, sizedStoragePool_8, value);
                    ++value;
                }
            } while (false);
            child_70 = self->field_70.get();
            ++value2;
        } while (value2 < child_70->field_C8);
    }
    auto* child_74 = self->field_74.get();
    s32 value_102{};
    char* sizedStoragePool_82{};
    Object_14* object2{};
    s32 value4{};
    ShaderSource* shaderSource2{};
    for (u32 i = 0u; i < child_74->field_C8; ++i) {
        do {
            object2 = child_74->field_C4.get()[i].get();
            if (object2->field_C != 0) {
                value_102 = object2->field_10;
                if (value_102 == 1) {
                    sizedStoragePool_82 = object2->sizedStoragePool_8.get();
                    if (!sizedStoragePool_82) sizedStoragePool_82 = pointer<char>(game::exe::var::data::data_108D6F2);
                    value4 = kText_sampler1D_s_register_s_i;
                }
                else {
                    if (value_102 == 2) {
                        sizedStoragePool_82 = object2->sizedStoragePool_8.get();
                        if (!sizedStoragePool_82) sizedStoragePool_82 = pointer<char>(game::exe::var::data::data_108D6F2);
                        shaderSource2 = &self->field_4C;
                        value4 = kText_sampler2D_s_register_s_i;
                        exe::ShaderSource_AppendFormattedLine(shaderSource2, value4, sizedStoragePool_82, value);
                        ++value;
                        break;
                    }
                    if (value_102 == 4) {
                        sizedStoragePool_82 = object2->sizedStoragePool_8.get();
                        if (!sizedStoragePool_82) sizedStoragePool_82 = pointer<char>(game::exe::var::data::data_108D6F2);
                        shaderSource2 = &self->field_4C;
                        value4 = kText_sampler3D_s_register_s_i;
                        exe::ShaderSource_AppendFormattedLine(shaderSource2, value4, sizedStoragePool_82, value);
                        ++value;
                        break;
                    }
                    if (value_102 != 3) {
                        ++value;
                        break;
                    }
                    sizedStoragePool_82 = object2->sizedStoragePool_8.get();
                    if (!sizedStoragePool_82) sizedStoragePool_82 = pointer<char>(game::exe::var::data::data_108D6F2);
                    value4 = kText_samplerCUBE_s_register_s_i;
                }
                shaderSource2 = &self->field_4C;
                exe::ShaderSource_AppendFormattedLine(shaderSource2, value4, sizedStoragePool_82, value);
                ++value;
            }
        } while (false);
        child_74 = self->field_74.get();
    }
}

// B38230
void ShaderBuilder_AppendShadowHelper(ShaderBuilder* self, ShaderSource* shaderSource) {
    auto* shaderSource2 = &self->field_4C;
    exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, s32(game::exe::var::rdata::rdata_D600B0));
    if (self->field_AA == 0) {
        exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, s32(game::exe::var::rdata::rdata_D5FB08));
        exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, s32(game::exe::var::rdata::rdata_CE4CD4));
        return;
    }
    exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, kText_float4_shadowpos_float4_ShadowTC_xy_Shad);
    exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, kText_return_tex2Dproj_ShadowBufferSampler_sha);
    exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, s32(game::exe::var::rdata::rdata_CE4CD4));
}

// B382B0
void ShaderBuilder_AppendMapShadowHelper(ShaderBuilder* self, ShaderSource* shaderSource) {
    auto* shaderSource2 = &self->field_4C;
    exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, kText_float4_GetMapShadow_sampler2D_ShadowBuff);
    if (self->field_AA == 0) {
        exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, s32(game::exe::var::rdata::rdata_D606E8));
        exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, s32(game::exe::var::rdata::rdata_CE4CD4));
        return;
    }
    exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, kText_float4_shadowpos_float4_ShadowTC_xy_Shad);
    exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, kText_return_tex2Dproj_ShadowBufferSampler_sha_);
    exe::ShaderSource_AppendCStringLine(shaderSource2, shaderSource, s32(game::exe::var::rdata::rdata_CE4CD4));
}

// B38310
Object_15* NativeShaderConstantRecord_CopyConstruct_Provisional(Object_15* self, Object_16* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    auto* string = &self->field_14;
    auto* string2 = &object->field_14;
    self->field_10 = object->field_10;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_1C = object->field_1C;
    return self;
}

// B38390
// to polish: 5 places without a name
void NativeShaderConstantArray_Reserve16_Provisional(Object_17* self, s32 arg1) {
    if (arg1 < 16) arg1 = 16;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 32);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 32;
        auto* object = as<Object_15>(advance(new_, value));
        if (object) exe::NativeShaderConstantRecord_CopyConstruct_Provisional(object, advance(self->field_0.get(), value));
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        char* p = pointer<char>(at<s32>(child_0, j * 32 + 24));
        auto* p2 = as<s32>(advance(child_0, j * 32 + 20));
        if (p) {
            void* p3 = pointer<void>(*p2 + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(p);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, p3, 1);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B385B0
// to polish: 10 places without a name, block left with break, long
String* ShaderField_FormatDeclaration(ShaderField* self, String* string, s32 arg2) {
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    do {
        at<s32>(&string2, 8) = 0;
        string2.length = addressOf(self);
        string->length = 0;
        string->characters.address = 0;
        const s32 scalarType = self->scalarType;
        at<s32>(&string2, 8) = 1;
        s32 value{};
        if (scalarType == 0) {
            value = kText_float;
        }
        else {
            if (scalarType != 1) break;
            value = kText_int;
        }
        exe::NativeString_AssignCString(string, value);
    } while (false);
    String string3{};
    String string4{};
    String string5{};
    if (self->componentCount <= 1u) {
        auto* assign = exe::NativeString_Assign(&string5, kText_x_);
        const s32 value_0 = assign->field_0;
        if (value_0 != 0) {
            String* length2 = pointer<String>(string->length);
            exe::NativeString_Resize(string, advance(length2, value_0), 1);
            std::memcpy(string->characters.get() + s32(addressOf(length2)), pointer<void>(assign->field_4), u32(value_0));
        }
        string5.destroy();
        self = pointer<ShaderField>(string2.length);
    }
    else {
        auto* assign2 = exe::NativeString_Assign(&string5, kText_x_);
        auto* concat = exe::NativeString_Concat(exe::NativeString_FromUnsigned(&string4, self->componentCount), &string3, assign2);
        const s32 value_02 = concat->field_0;
        if (value_02 != 0) {
            String* length3 = pointer<String>(string->length);
            exe::NativeString_Resize(string, advance(length3, value_02), 1);
            std::memcpy(string->characters.get() + s32(addressOf(length3)), pointer<void>(concat->field_4), u32(value_02));
            self = pointer<ShaderField>(string2.length);
        }
        string3.destroy();
        string4.destroy();
        string5.destroy();
    }
    const s32 name = self->name;
    if (name != 0) {
        String* length4 = pointer<String>(string->length);
        exe::NativeString_Resize(string, advance(length4, name), 1);
        std::memcpy(string->characters.get() + s32(addressOf(length4)), pointer<void>(self->field_4), u32(name));
    }
    do {
        if (u8(arg2) != 0) {
            auto* assign3 = exe::NativeString_Assign(&string5, kText_x__);
            const s32 value_03 = assign3->field_0;
            if (value_03 != 0) {
                String* length5 = pointer<String>(string->length);
                exe::NativeString_Resize(string, advance(length5, value_03), 1);
                std::memcpy(string->characters.get() + s32(addressOf(length5)), pointer<void>(assign3->field_4), u32(value_03));
            }
            string5.destroy();
            ShaderField* length6 = pointer<ShaderField>(string2.length);
            const s32 semantic = length6->semantic;
            bool leave = false;
            bool leave2 = false;
            String* fromUnsigned{};
            String* length7{};
            void* p{};
            char* characters{};
            char* singleton{};
            switch (semantic) {
            case 0: {
                exe::NativeString_Assign(&string5, kText_POSITION);
                break;
            }
            case 1: {
                exe::NativeString_Assign(&string5, kText_COLOR);
                break;
            }
            case 2: {
                exe::NativeString_Assign(&string5, kText_TEXCOORD);
                break;
            }
            case 3: {
                exe::NativeString_Assign(&string5, kText_NORMAL);
                break;
            }
            case 4: {
                exe::NativeString_Assign(&string5, kText_BINORMAL);
                break;
            }
            case 5: {
                exe::NativeString_Assign(&string5, kText_TANGENT);
                break;
            }
            case 6: {
                exe::NativeString_Assign(&string5, kText_BLENDINDICES);
                break;
            }
            case 7: {
                exe::NativeString_Assign(&string5, kText_BLENDWEIGHT);
                break;
            }
            case 8: {
                exe::NativeString_Assign(&string5, kText_FOG);
                break;
            }
            case 9: {
                exe::NativeString_Assign(&string5, kText_INDEX);
                break;
            }
            case 10: {
                exe::NativeString_Assign(&string5, kText_VPOS);
                break;
            }
            default: {
                fromUnsigned = exe::NativeString_FromUnsigned(&string5, length6->semanticIndex);
                length7 = pointer<String>(fromUnsigned->length);
                if (!length7) {
                    characters = string5.characters.get();
                    if (!characters) {
                        leave = true;
                    }
                    else {
                        p = pointer<void>(string5.length + 1);
                        singleton = exe::SizedStoragePool_GetSingleton(characters);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
                        leave = true;
                    }
                }
                else {
                    leave2 = true;
                }
                break;
            }
            }
            if (!leave2) {
                bool leave3 = false;
                while (!leave) {
                    exe::NativeString_Append(string, &string5);
                    exe::NativeString_DestroyStorage(&string5);
                    fromUnsigned = exe::NativeString_FromUnsigned(&string5, length6->semanticIndex);
                    length7 = pointer<String>(fromUnsigned->length);
                    if (length7) {
                        leave3 = true;
                        break;
                    }
                    characters = string5.characters.get();
                    if (!characters) break;
                    p = pointer<void>(string5.length + 1);
                    singleton = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
                    leave = true;
                }
                if (!leave3) break;
            }
            bool leave4{};
            do {
                String* length8 = pointer<String>(string->length);
                exe::NativeString_Resize(string, advance(length7, s32(addressOf(length8))), 1);
                std::memcpy(string->characters.get() + s32(addressOf(length8)), fromUnsigned->characters.get(), addressOf(length7));
                characters = string5.characters.get();
                if (!characters) {
                    leave = true;
                }
                else {
                    p = pointer<void>(string5.length + 1);
                    singleton = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
                    leave = true;
                }
                leave4 = false;
                while (!leave) {
                    exe::NativeString_Append(string, &string5);
                    exe::NativeString_DestroyStorage(&string5);
                    fromUnsigned = exe::NativeString_FromUnsigned(&string5, length6->semanticIndex);
                    length7 = pointer<String>(fromUnsigned->length);
                    if (length7) {
                        leave4 = true;
                        break;
                    }
                    characters = string5.characters.get();
                    if (!characters) break;
                    p = pointer<void>(string5.length + 1);
                    singleton = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
                    leave = true;
                }
            } while (leave4);
        }
    } while (false);
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 1, 1);
    auto* characters2 = string2.characters.get();
    String* length9 = pointer<String>(string2.length);
    if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::rdata::rdata_CE5698), addressOf(advance(length9, 1)));
    if (length9) {
        String* length10 = pointer<String>(string->length);
        exe::NativeString_Resize(string, advance(length10, s32(addressOf(length9))), 1);
        std::memcpy(string->characters.get() + s32(addressOf(length10)), characters2, addressOf(length9));
    }
    if (characters2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, advance(length9, 1), 1);
    }
    return string;
}

// B38A70
ShaderBinaryCache* ShaderBinaryCache_Construct(ShaderBinaryCache* self) {
    self->field_4 = 0;
    self->field_8.address = 0;
    self->field_C = 0;
    if (g_108D6F1 != 0) return self;
    String string{};
    exe::NativeString_Assign(&string, kText_shaderfx_shaders_bin);
    self->field_8.address = addressOf(callVirtual<Object_21*>(g_109CEEC.get(), 1, {&string, (g_108D6F0 != 0 ? 3 : 0) + 2}));
    string.destroy();
    if (g_108D6F0 == 0) {
        exe::ShaderBinaryCache_LoadRecords(self);
        return self;
    }
    callVirtual(self->field_8.get(), 21, {0, 0});
    return self;
}

// B38B50
void ShaderBuilder_AppendStructDeclaration(ShaderBuilder* self, u32 i, Object_22* object, Object_23* object2, s32 arg4, s32 arg5) {
    auto* sizedStoragePool_4 = object->sizedStoragePool_4.get();
    if (!sizedStoragePool_4) sizedStoragePool_4 = pointer<char>(game::exe::var::data::data_108D6F2);
    auto* shaderSource = &self->field_4C;
    exe::ShaderSource_AppendFormattedLine(shaderSource, kText_struct_s, sizedStoragePool_4);
    String string{};
    for (; i < object2->field_4; ++i) {
        auto* formatDeclaration = exe::ShaderField_FormatDeclaration(object2->field_0.get()[i], &string, arg4);
        auto* characters = formatDeclaration->characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_108D6F2);
        exe::ShaderSource_AppendFormattedLine(shaderSource, kText_s, characters);
        string.destroy();
    }
    if (u8(arg5) != 0 && (self->field_70->field_30 != 0 || self->field_74->field_30 != 0)) {
        exe::ShaderSource_AppendFormattedLine(shaderSource, kText_float2_vPos);
    }
    exe::ShaderSource_AppendCStringLine(shaderSource, self, kText_x);
}

// ---- functions whose arguments come in registers
void enter_B38230(Cpu& c) { enterPrivate(c, 0, [&] { return ShaderBuilder_AppendShadowHelper(incoming<ShaderBuilder*>(c.ecx), incoming<ShaderSource*>(c.ebx)); }); }
void enter_B382B0(Cpu& c) { enterPrivate(c, 0, [&] { return ShaderBuilder_AppendMapShadowHelper(incoming<ShaderBuilder*>(c.ecx), incoming<ShaderSource*>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendZeroFieldAssignments), "auto_render", "ShaderBuilder_AppendZeroFieldAssignments", GAME_MEMBER(ShaderBuilder_AppendZeroFieldAssignments)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_SelectInterpolatorFields), "auto_render", "ShaderBuilder_SelectInterpolatorFields", GAME_MEMBER(ShaderBuilder_SelectInterpolatorFields)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendInterpolatorStruct), "auto_render", "ShaderBuilder_AppendInterpolatorStruct", GAME_MEMBER(ShaderBuilder_AppendInterpolatorStruct)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendPixelSamplers), "auto_render", "ShaderBuilder_AppendPixelSamplers", GAME_MEMBER(ShaderBuilder_AppendPixelSamplers)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendVertexSamplers), "auto_render", "ShaderBuilder_AppendVertexSamplers", GAME_MEMBER(ShaderBuilder_AppendVertexSamplers)},
    {s32(game::exe::fn::render::BSP_ShaderBuilder_AppendShadowHelper), "auto_render", "ShaderBuilder_AppendShadowHelper", enter_B38230},
    {s32(game::exe::fn::render::BSP_ShaderBuilder_AppendMapShadowHelper), "auto_render", "ShaderBuilder_AppendMapShadowHelper", enter_B382B0},
    {EXE_ROW(fn::render::BSP_NativeShaderConstantRecord_CopyConstruct_Pro), "auto_render", "NativeShaderConstantRecord_CopyConstruct_Provisional", GAME_MEMBER(NativeShaderConstantRecord_CopyConstruct_Provisional)},
    {EXE_ROW(fn::render::BSP_NativeShaderConstantArray_Reserve16_Provisio), "auto_render", "NativeShaderConstantArray_Reserve16_Provisional", GAME_MEMBER(NativeShaderConstantArray_Reserve16_Provisional)},
    {EXE_ROW(fn::render::BSP_ShaderField_FormatDeclaration), "auto_render", "ShaderField_FormatDeclaration", GAME_MEMBER(ShaderField_FormatDeclaration)},
    {EXE_ROW(fn::render::BSP_ShaderBinaryCache_Construct), "auto_render", "ShaderBinaryCache_Construct", GAME_MEMBER(ShaderBinaryCache_Construct)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendStructDeclaration), "auto_render", "ShaderBuilder_AppendStructDeclaration", GAME_MEMBER(ShaderBuilder_AppendStructDeclaration)},
};
extern "C" const x32::Fn k3a_00B37EF0 = GAME_MEMBER(ShaderBuilder_AppendPixelSamplers); extern "C" void k3_00B37EF0(x32::Cpu& c) { k3a_00B37EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B38080 = GAME_MEMBER(ShaderBuilder_AppendVertexSamplers); extern "C" void k3_00B38080(x32::Cpu& c) { k3a_00B38080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B385B0 = GAME_MEMBER(ShaderField_FormatDeclaration); extern "C" void k3_00B385B0(x32::Cpu& c) { k3a_00B385B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B357D0 = GAME_MEMBER(ShaderBuilder_AppendZeroFieldAssignments); extern "C" void k3_00B357D0(x32::Cpu& c) { k3a_00B357D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B36800 = GAME_MEMBER(ShaderBuilder_SelectInterpolatorFields); extern "C" void k3_00B36800(x32::Cpu& c) { k3a_00B36800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B36E30 = GAME_MEMBER(ShaderBuilder_AppendInterpolatorStruct); extern "C" void k3_00B36E30(x32::Cpu& c) { k3a_00B36E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B38310 = GAME_MEMBER(NativeShaderConstantRecord_CopyConstruct_Provisional); extern "C" void k3_00B38310(x32::Cpu& c) { k3a_00B38310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B38390 = GAME_MEMBER(NativeShaderConstantArray_Reserve16_Provisional); extern "C" void k3_00B38390(x32::Cpu& c) { k3a_00B38390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B38A70 = GAME_MEMBER(ShaderBinaryCache_Construct); extern "C" void k3_00B38A70(x32::Cpu& c) { k3a_00B38A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B38B50 = GAME_MEMBER(ShaderBuilder_AppendStructDeclaration); extern "C" void k3_00B38B50(x32::Cpu& c) { k3a_00B38B50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B38230 = &::game::xrenderb357d0e::enter_B38230; extern "C" void k3_00B38230(x32::Cpu& c) { k3a_00B38230(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B382B0 = &::game::xrenderb357d0e::enter_B382B0; extern "C" void k3_00B382B0(x32::Cpu& c) { k3a_00B382B0(c); }   // K3 direct target (batch 6: adapter of this module)
