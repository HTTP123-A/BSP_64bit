// xmenuabf770y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenuabf770y_calls.h"

namespace game::xmenuabf770y {
namespace {
// ABF770
// to polish: 38 places without a name, block left with break, long
s32 GuiSection_EmitGeometry(GuiSection* self) {
    float x_F4 = self->field_F4;
    if (0.0f > x_F4) {
        x_F4 = 0.0f;
    }
    else if (x_F4 > 1.0f) x_F4 = 1.0f;
    self->field_F4 = x_F4;
    self->field_F8 = exe::GuiSection_NormalizeAngle_Provisional(self->field_F8);
    auto* geometry = exe::GeneratedModel_GetGeometry(self->generatedModel_4C, 0);
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    if (exe::Geometry_GetVertexStreamCount(geometry) == 0) {
        exe::NativeString_Assign(advance(&string, 8), kText_SimpleColor_mvfm);
        auto* result = callVirtual<Object_4*>(g_F8D394.get(), 14, {advance(&string, 8)});
        advance(&string, 8)->destroy();
        auto* result2 = callVirtual<Object_5*>(g_F8D394.get(), 23, {146, 1, result});
        exe::Geometry_SetVertexStream(geometry, 0, result2);
        letGo(result2);
        letGo(result);
        auto* result3 = callVirtual<Object_6*>(g_F8D394.get(), 24, {432, 1, 101});
        exe::Geometry_SetIndexStream(geometry, result3);
        letGo(result3);
    }
    auto* vertexStream = exe::Geometry_GetVertexStream(geometry, 0);
    auto* child_60 = geometry->field_60.get();
    const float x_F42 = self->field_F4;
    const s32 value = s32(x_F42 * 72.0f);
    self->field_128 = value;
    if (x_F42 - float(value) / 72.0f > 1e-05 && value < 72) self->field_128 = value + 1;
    bool leave = false;
    s32 value2{};
    s32 value_128{};
    do {
        const float x = x_F42 * 6.2831855f;
        if (self->field_74 == 0) {
            const s32 value_110 = self->field_110;
            if (value_110 != 0) {
                const s32 value3 = value_110 - 1;
                if (value_110 == 1) {
                    callVirtual(vertexStream, 4, {146, 0, 0});
                    const s32 value_1282 = self->field_128;
                    const float x2 = 1.0f - self->field_108;
                    const float x_118 = self->field_118;
                    const float x_100 = self->field_100;
                    const float x3 = self->field_120 - x_118;
                    const float x4 = (self->field_104 - x_100) * x3 / float(value_1282);
                    float x5 = x_118 + x3 * x_100;
                    if (value_1282 + 1 > 0) {
                        float x6 = 0.0f;
                        s32 value4 = 0;
                        s32 value5 = 1;
                        do {
                            float x7{};
                            if (self->field_10C == 0) {
                                x7 = self->field_F8 - x6;
                            }
                            else {
                                x7 = x6 + self->field_F8;
                            }
                            const s32 value6 = value4 * 2;
                            const float clockwise10c = self->clockwise10c;
                            const float x8 = float(std::sin(double(x7))) * 0.5f;
                            auto* p = as<Vec3>(advance(vertexStream->field_8.get(), vertexStream->field_C * value6 + vertexStream->field_10));
                            const float textureMode110 = self->textureMode110;
                            p->z = 0.0f;
                            const float x9 = -float(std::cos(double(x7))) * 0.5f;
                            p->x = clockwise10c * x8 * x2 + clockwise10c * 0.5f;
                            p->y = x2 * textureMode110 * x9 + textureMode110 * 0.5f;
                            const s32 value_34 = vertexStream->field_34;
                            if (value_34 < 0) {
                                const s32 value7 = addressOf(&vertexStream->field_8->items_0[vertexStream->field_C * value6]);
                                at<float>(vertexStream->field_38, value7) = 1.0f;
                                at<float>(vertexStream->field_3C, value7) = 1.0f;
                                at<float>(vertexStream->field_40, value7) = 1.0f;
                                at<float>(vertexStream->field_44, value7) = 1.0f;
                            }
                            else {
                                at<s32>(vertexStream->field_8, vertexStream->field_C * value6 + value_34) = -1;
                            }
                            const float x_124 = self->field_124;
                            auto* object = as<Object_15>(advance(vertexStream->field_8.get(), vertexStream->field_C * value6 + vertexStream->field_28));
                            object->field_0 = x5;
                            object->field_4 = x_124;
                            const float clockwise10c2 = self->clockwise10c;
                            auto* p2 = as<Vec3>(advance(vertexStream->field_8.get(), vertexStream->field_C * value5 + vertexStream->field_10));
                            const float textureMode1102 = self->textureMode110;
                            p2->z = 0.0f;
                            p2->x = x8 * clockwise10c2 + clockwise10c2 * 0.5f;
                            p2->y = 0.5f * textureMode1102 + x9 * textureMode1102;
                            const s32 value_342 = vertexStream->field_34;
                            if (value_342 < 0) {
                                const s32 value8 = addressOf(&vertexStream->field_8->items_0[vertexStream->field_C * value5]);
                                at<float>(vertexStream->field_38, value8) = 1.0f;
                                at<float>(vertexStream->field_3C, value8) = 1.0f;
                                at<float>(vertexStream->field_40, value8) = 1.0f;
                                at<float>(vertexStream->field_44, value8) = 1.0f;
                            }
                            else {
                                at<s32>(vertexStream->field_8, vertexStream->field_C * value5 + value_342) = -1;
                            }
                            const float x_11C = self->field_11C;
                            x6 += 0.08726647f;
                            auto* object2 = as<Object_16>(advance(vertexStream->field_8.get(), vertexStream->field_C * value5 + vertexStream->field_28));
                            object2->field_0 = x5;
                            object2->field_4 = x_11C;
                            if (x6 > x) x6 = x;
                            ++value4;
                            value5 += 2;
                            x5 += x4;
                        } while (value4 < self->field_128 + 1);
                    }
                    callVirtual(vertexStream, 5);
                    auto* result4 = callVirtual<Object_17*>(child_60, 3, {432, 0, 0});
                    for (s32 i = 0; i < self->field_128; ++i) {
                        const s32 value_10C = self->field_10C;
                        const s32 value9 = u16(i * 2);
                        result4->field_0 = u16(value9);
                        Object_18* object3{};
                        if (value_10C == 0) {
                            const s32 value10 = u16(value9 + 3);
                            result4->field_2 = u16(value10);
                            result4->field_4 = u16(value9 + 1);
                            object3 = as<Object_18>(result4->items_6);
                            object3->field_0 = u16(value9);
                            object3->field_2 = u16(value9 + 2);
                            object3->field_4 = u16(value10);
                        }
                        else {
                            result4->field_2 = u16(value9 + 1);
                            const s32 value11 = u16(value9 + 3);
                            result4->field_4 = u16(value11);
                            object3 = as<Object_18>(result4->items_6);
                            object3->field_0 = u16(value9);
                            object3->field_2 = u16(value11);
                            object3->field_4 = u16(value9 + 2);
                        }
                        result4 = as<Object_17>(advance(object3, 6));
                    }
                    callVirtual(child_60, 4);
                    const s32 value_1283 = self->field_128;
                    value_128 = value_1283 * 2;
                    value2 = value_1283 * 2 + 2;
                    leave = true;
                    break;
                }
                if (value3 != 1) break;
            }
            float x10{};
            float x11{};
            float x12{};
            float x13{};
            do {
                x13 = (self->field_124 + self->field_11C) * 0.5f;
                x10 = 0.5f * (self->field_120 + self->field_118);
                callVirtual(vertexStream, 4, {74, 0, 0});
                auto* p3 = as<Vec3>(&vertexStream->field_8->items_0[vertexStream->field_10]);
                x11 = (self->field_11C - self->field_124) * 0.5f;
                x12 = (self->field_120 - self->field_118) * 0.5f;
                const float x14 = self->clockwise10c * 0.5f;
                const float x15 = 0.5f * self->textureMode110;
                p3->z = 0.0f;
                p3->x = x14;
                p3->y = x15;
                const s32 value_1102 = self->field_110;
                float x_1242{};
                if (value_1102 == 0) {
                    x_1242 = self->field_124;
                }
                else {
                    if (value_1102 != 2) break;
                    x_1242 = x13;
                }
                auto* object4 = as<Object_19>(&vertexStream->field_8->items_0[vertexStream->field_28]);
                object4->field_4 = x_1242;
                object4->field_0 = x10;
            } while (false);
            const s32 value_343 = vertexStream->field_34;
            if (value_343 < 0) {
                auto* child_8 = vertexStream->field_8.get();
                at<float>(vertexStream->field_38, s32(addressOf(child_8))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(child_8))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(child_8))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(child_8))) = 1.0f;
            }
            else {
                at<s32>(vertexStream->field_8, value_343) = -1;
            }
            float x16 = 0.0f;
            for (s32 j = 1; j < self->field_128 + 2; ++j) {
                float x17{};
                if (self->field_10C == 0) {
                    x17 = self->field_F8 - x16;
                }
                else {
                    x17 = x16 + self->field_F8;
                }
                auto* object5 = as<Object_10>(advance(vertexStream->field_8.get(), vertexStream->field_C * j + vertexStream->field_10));
                const float x18 = self->clockwise10c * (float(std::sin(double(x17))) * 0.5f + 0.5f);
                const float x19 = self->textureMode110 * (0.5f - float(std::cos(double(x17))) * 0.5f);
                object5->field_8 = 0.0f;
                object5->field_0 = x18;
                object5->field_4 = x19;
                const s32 value_344 = vertexStream->field_34;
                if (value_344 < 0) {
                    auto* object6 = as<Object_10>(&vertexStream->field_8->items_0[vertexStream->field_C * j]);
                    at<float>(vertexStream->field_38, s32(addressOf(object6))) = 1.0f;
                    at<float>(vertexStream->field_3C, s32(addressOf(object6))) = 1.0f;
                    at<float>(vertexStream->field_40, s32(addressOf(object6))) = 1.0f;
                    at<float>(vertexStream->field_44, s32(addressOf(object6))) = 1.0f;
                }
                else {
                    at<s32>(vertexStream->field_8, vertexStream->field_C * j + value_344) = -1;
                }
                const s32 value_1103 = self->field_110;
                if (value_1103 == 0) {
                    const float x_11C2 = self->field_11C;
                    auto* object7 = as<Object_10>(advance(vertexStream->field_8.get(), vertexStream->field_C * j + vertexStream->field_28));
                    object7->field_0 = x10;
                    object7->field_4 = x_11C2;
                }
                else if (value_1103 == 2) {
                    const float x20 = float(std::cos(double(self->field_FC + x17))) * x11 + x13;
                    auto* object8 = as<Object_10>(advance(vertexStream->field_8.get(), vertexStream->field_C * j + vertexStream->field_28));
                    object8->field_0 = float(std::sin(double(self->field_FC + x17))) * x12 + x10;
                    object8->field_4 = x20;
                }
                x16 += 0.08726647f;
                if (x16 > x) x16 = x;
            }
            callVirtual(vertexStream, 5);
            auto* result5 = callVirtual<Object_20*>(child_60, 3, {216, 0, 0});
            for (s32 k = 0; k < self->field_128; ++k) {
                result5->field_0 = 0;
                const s32 value12 = u16(k);
                s32 value13{};
                s32 value14{};
                if (self->field_10C == 0) {
                    value13 = u16(value12 + 2);
                    value14 = u16(value12 + 1);
                }
                else {
                    value13 = u16(value12 + 1);
                    value14 = u16(value12 + 2);
                }
                result5->field_4 = u16(value14);
                result5->field_2 = u16(value13);
                result5 = advance(result5, 6);
            }
            callVirtual(child_60, 4);
            value_128 = self->field_128;
            value2 = value_128 + 2;
            leave = true;
            break;
        }
    } while (false);
    if (!leave) {
        value_128 = 0;
        value2 = 0;
    }
    Material* forEffectName{};
    DrawSection* construct{};
    s32 value15{};
    if (exe::MeshObject_GetCount58(geometry) == 0) {
        auto* allocateStaticSlot = exe::DrawSectionPool_AllocateStaticSlot();
        if (!allocateStaticSlot) {
            construct = nullptr;
        }
        else {
            construct = exe::DrawSection_Construct(allocateStaticSlot);
        }
        advance(&string, 8)->construct(pointer<char>(kText_GuiDefault_mshd));
        forEffectName = exe::Material_CreateForEffectName(advance(&string, 8));
        const s32 value16 = at<s32>(&string, 12);
        if (value16 == 0) {
            value15 = 1;
        }
        else {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 8) + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, value16, sizedStoragePool, 1);
            value15 = 1;
        }
    }
    else {
        construct = exe::MeshObject_GetElement(geometry, 0);
        const s32 global_CE221C = g_CE221C;
        call(u32(global_CE221C), 0, {&construct->references});
        forEffectName = construct->material.get();
        call(u32(global_CE221C), 0, {&forEffectName->references});
        value15 = 0;
    }
    string.construct(pointer<char>(kText_cOverbrightFactor));
    exe::Material_RegisterFloatParameter(forEffectName, &string, &self->field_94);
    string.destroy();
    exe::Material_SetTextureSlot(forEffectName, 0, self->field_114);
    exe::DrawSection_SetMaterial(construct, forEffectName);
    letGo(forEffectName);
    construct->threshold = 0;
    construct->actualFileTypeIds0109db58 = 0;
    construct->depth = value_128;
    construct->primitiveType = 4;
    construct->adoptedSubstreams = value2;
    exe::DrawSection_RebuildVertexLayout(construct, geometry);
    if (u8(value15) != 0) exe::Geometry_AppendDrawSection(geometry, construct);
    letGo(construct);
    exe::GuiWidget_RecomposeLocalTransform(self);
    return callVirtual<s32>(self, 20 /* SetColor */, {&self->field_50});
}

// AD0D80
// to polish: 71 places without a name, block left with break, long
s32 GuiFrameBox_RebuildGeometry(GuiFrameBox* self, s32 arg1) {
    self->stateIndex = u16(arg1);
    auto* geometry = exe::GeneratedModel_GetGeometry(self->sceneNode, 0);
    struct { String part; u8 rest[28]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 16) = addressOf(geometry);
    if (exe::Geometry_GetVertexStreamCount(geometry) == 0) {
        exe::NativeString_Assign(advance(&string, 8), kText_SimpleColor_mvfm);
        auto* result = callVirtual<Object_25*>(g_F8D394.get(), 14, {advance(&string, 8)});
        advance(&string, 8)->destroy();
        auto* result2 = callVirtual<Object_5*>(g_F8D394.get(), 23, {54, 1, result});
        exe::Geometry_SetVertexStream(geometry, 0, result2);
        letGo(result2);
        letGo(result);
    }
    Object_7* vertexStream{};
    s32 value{};
    Material* forEffectName{};
    do {
        vertexStream = exe::Geometry_GetVertexStream(geometry, 0);
        callVirtual(vertexStream, 4, {54, 0, 0});
        if (exe::MeshObject_GetCount58(geometry) == 0) {
            at<s32>(&string, 8) = addressOf(exe::DrawSection_Create());
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* string2 = &self->field_104;
            const s32 value2 = exe::NativeString_NotEqualCaseInsensitive(string2, &string);
            string.destroy();
            if (u8(value2) == 0) {
                s32 value3{};
                s32 value4{};
                if (self->secondPair == 0) {
                    exe::NativeString_Assign(advance(&string, 20), kText_guifade_mshd);
                    forEffectName = exe::Material_CreateForEffectName(advance(&string, 20));
                    value4 = at<s32>(&string, 24);
                    if (value4 == 0) {
                        value = 1;
                        break;
                    }
                    value3 = at<s32>(&string, 20);
                }
                else {
                    exe::NativeString_Assign(advance(&string, 28), kText_GuiDefault_mshd);
                    forEffectName = exe::Material_CreateForEffectName(advance(&string, 28));
                    value4 = at<s32>(&string, 32);
                    if (value4 == 0) {
                        value = 1;
                        break;
                    }
                    value3 = at<s32>(&string, 28);
                }
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(value3 + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, value4, sizedStoragePool, 1);
                value = 1;
            }
            else {
                forEffectName = exe::Material_CreateForEffectName(string2);
                value = 1;
            }
        }
        else {
            auto* element = exe::MeshObject_GetElement(geometry, 0);
            const s32 global_CE221C = g_CE221C;
            at<s32>(&string, 8) = addressOf(element);
            call(u32(global_CE221C), 0, {&element->references});
            forEffectName = element->material.get();
            call(u32(global_CE221C), 0, {&forEffectName->references});
            value = 0;
        }
    } while (false);
    string.construct(pointer<char>(kText_cOverbrightFactor));
    exe::Material_RegisterFloatParameter(forEffectName, &string, &self->field_94);
    string.destroy();
    string.construct(pointer<char>(kText_cLowColor));
    exe::Material_RegisterFloat4Parameter(forEffectName, &string, &self->field_A4);
    string.destroy();
    string.construct(pointer<char>(kText_cHighColor));
    exe::Material_RegisterFloat4Parameter(forEffectName, &string, &self->field_B4);
    string.destroy();
    string.construct(pointer<char>(kText_cBlendFactor));
    exe::Material_RegisterFloatParameter(forEffectName, &string, &self->field_C4);
    string.destroy();
    exe::UIContext_RegisterClipParameters(self, forEffectName);
    exe::Material_SetParameterOwner(forEffectName, self, 1);
    DrawSection* drawSection = pointer<DrawSection>(at<s32>(&string, 8));
    drawSection->primitiveType = 4;
    drawSection->threshold = 0;
    drawSection->actualFileTypeIds0109db58 = 0;
    drawSection->adoptedSubstreams = 54;
    drawSection->depth = 18;
    if (self->secondPair == 0) {
        exe::Material_SetTextureSlot(forEffectName, 0, 0);
    }
    else {
        const s32 firstPair = self->firstPair;
        const s32 value5 = s16(self->stateIndex);
        Object_26* object = pointer<Object_26>(value5 * 44 + self->firstPair);
        exe::Material_SetTextureSlot(forEffectName, 0, object->field_0);
        self->size = object->field_14;
        self->field_24 = object->field_18;
        self->pivot = object->field_C;
        self->field_1C = object->field_10;
    }
    const s32 value_74 = self->field_74;
    part<u8>(string.length, 2) = 255;
    part<u8>(string.length, 1) = 255;
    part<u8>(string.length, 0) = 255;
    part<u8>(string.length, 3) = 255;
    if (value_74 == 0) {
        if (self->secondPair == 0) {
            callVirtual(self, 31 /* WriteNineSliceGeometry */, {vertexStream, &self->size});
        }
        else {
            Object_27* object2 = pointer<Object_27>(exe::STL_Vector_FrameBoxState_At(&self->states, s16(self->stateIndex)) + 20);
            self->pivot = at<float>(object2, -8);
            self->field_1C = at<float>(object2, -4);
            self->size = object2->field_0;
            self->field_24 = object2->field_4;
            callVirtual(self, 31 /* WriteNineSliceGeometry */, {vertexStream, object2});
        }
        const s32 length2 = string.length;
        s32 value6 = 2;
        do {
            const s32 value_34 = vertexStream->field_34;
            if (value_34 < 0) {
                auto* object3 = as<Object_10>(&vertexStream->field_8->items_0[(value6 - 2) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object3))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object3))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object3))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object3))) = 1.0f;
            }
            else {
                auto* object4 = as<Object_10>(&vertexStream->field_8->items_0[(value6 - 2) * vertexStream->field_C]);
                at<s32>(object4, value_34) = length2;
            }
            const s32 value_342 = vertexStream->field_34;
            if (value_342 < 0) {
                auto* object5 = as<Object_10>(&vertexStream->field_8->items_0[(value6 - 1) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object5))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object5))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object5))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object5))) = 1.0f;
            }
            else {
                auto* object6 = as<Object_10>(&vertexStream->field_8->items_0[(value6 - 1) * vertexStream->field_C]);
                at<s32>(object6, value_342) = length2;
            }
            const s32 value_343 = vertexStream->field_34;
            if (value_343 < 0) {
                auto* object7 = as<Object_10>(&vertexStream->field_8->items_0[vertexStream->field_C * value6]);
                at<float>(vertexStream->field_38, s32(addressOf(object7))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object7))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object7))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object7))) = 1.0f;
            }
            else {
                at<s32>(vertexStream->field_8, vertexStream->field_C * value6 + value_343) = length2;
            }
            const s32 value_344 = vertexStream->field_34;
            if (value_344 < 0) {
                auto* object8 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 1) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object8))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object8))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object8))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object8))) = 1.0f;
            }
            else {
                auto* object9 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 1) * vertexStream->field_C]);
                at<s32>(object9, value_344) = length2;
            }
            const s32 value_345 = vertexStream->field_34;
            if (value_345 < 0) {
                auto* object10 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 2) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object10))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object10))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object10))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object10))) = 1.0f;
            }
            else {
                auto* object11 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 2) * vertexStream->field_C]);
                at<s32>(object11, value_345) = length2;
            }
            const s32 value_346 = vertexStream->field_34;
            if (value_346 < 0) {
                auto* object12 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 3) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object12))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object12))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object12))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object12))) = 1.0f;
            }
            else {
                auto* object13 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 3) * vertexStream->field_C]);
                at<s32>(object13, value_346) = length2;
            }
            const s32 value_347 = vertexStream->field_34;
            if (value_347 < 0) {
                auto* object14 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 4) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object14))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object14))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object14))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object14))) = 1.0f;
            }
            else {
                auto* object15 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 4) * vertexStream->field_C]);
                at<s32>(object15, value_347) = length2;
            }
            const s32 value_348 = vertexStream->field_34;
            if (value_348 < 0) {
                auto* object16 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 5) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object16))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object16))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object16))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object16))) = 1.0f;
            }
            else {
                auto* object17 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 5) * vertexStream->field_C]);
                at<s32>(object17, value_348) = length2;
            }
            const s32 value_349 = vertexStream->field_34;
            if (value_349 < 0) {
                auto* object18 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 6) * vertexStream->field_C]);
                at<float>(vertexStream->field_38, s32(addressOf(object18))) = 1.0f;
                at<float>(vertexStream->field_3C, s32(addressOf(object18))) = 1.0f;
                at<float>(vertexStream->field_40, s32(addressOf(object18))) = 1.0f;
                at<float>(vertexStream->field_44, s32(addressOf(object18))) = 1.0f;
            }
            else {
                auto* object19 = as<Object_10>(&vertexStream->field_8->items_0[(value6 + 6) * vertexStream->field_C]);
                at<s32>(object19, value_349) = length2;
            }
            value6 += 9;
        } while (value6 - 2 < 54);
    }
    callVirtual(vertexStream, 5);
    exe::GuiWidget_RecomposeLocalTransform(self);
    DrawSection* drawSection2 = pointer<DrawSection>(at<s32>(&string, 8));
    exe::DrawSection_SetMaterial(drawSection2, forEffectName);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&forEffectName->references}) == 0) {
        callVirtual(forEffectName, 0 /* InvokeDeletingDestructor */);
    }
    Geometry* geometry2 = pointer<Geometry>(at<s32>(&string, 16));
    exe::DrawSection_RebuildVertexLayout(drawSection2, geometry2);
    if (u8(value) != 0) exe::Geometry_AppendDrawSection(geometry2, drawSection2);
    if (call<s32>(u32(global_CE2220), 0, {&drawSection2->references}) == 0) {
        callVirtual(drawSection2, 0 /* InvokeDeletingDestructor */);
    }
    return callVirtual<s32>(self, 20 /* SetColor */, {&self->colour});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiSection_EmitGeometry), "auto_menu", "GuiSection_EmitGeometry", GAME_MEMBER(GuiSection_EmitGeometry)},
    {EXE_ROW(fn::menu::GuiFrameBox_RebuildGeometry), "auto_menu", "GuiFrameBox_RebuildGeometry", GAME_MEMBER(GuiFrameBox_RebuildGeometry)},
};
const bool installed = install(rows);
}  // namespace
}
