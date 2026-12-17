// xrender70b9d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrender70b9d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrender70b9d0e {
namespace {
// 70B9D0
// to polish: 2 places without a name
void FlagModel_BuildMaterial(FlagModel* self, Geometry* geometry, s32* to) {
    exe::Geometry_SetVertexStream(geometry, 0, self->field_78);
    exe::Geometry_SetIndexStream(geometry, self->field_7C);
    String string{};
    string.construct(pointer<char>(kText_flag_mshd));
    auto* result = callVirtual<Object_4*>(g_F8D394.get(), 18, {&string});
    string.destroy();
    auto* allocateRawSlot = exe::Material_AllocateRawSlot();
    Material* constructWithEffect{};
    if (!allocateRawSlot) {
        constructWithEffect = nullptr;
    }
    else {
        constructWithEffect = exe::Material_ConstructWithEffect(allocateRawSlot, result);
    }
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    if (*to != 0) {
        auto* result2 = callVirtual<Object_6*>(g_F8D394.get(), 25, {to, 0});
        exe::Material_SetTextureSlot(constructWithEffect, 0, result2);
        if (call<s32>(u32(global_CE2220), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
    }
    auto* allocateStaticSlot = exe::DrawSectionPool_AllocateStaticSlot();
    DrawSection* construct{};
    if (!allocateStaticSlot) {
        construct = nullptr;
    }
    else {
        construct = exe::DrawSection_Construct(allocateStaticSlot);
    }
    exe::DrawSection_SetMaterial(construct, constructWithEffect);
    if (call<s32>(u32(global_CE2220), 0, {&constructWithEffect->references}) == 0) {
        callVirtual(constructWithEffect, 0 /* InvokeDeletingDestructor */);
    }
    construct->primitiveType = 4;
    construct->threshold = 0;
    construct->actualFileTypeIds0109db58 = 0;
    construct->adoptedSubstreams = self->references * 2;
    construct->depth = self->field_80;
    exe::MeshObject_ClearDrawSectionOwners(geometry);
    exe::DrawSection_RebuildVertexLayout(construct, geometry);
    exe::Geometry_AppendDrawSection(geometry, construct);
    if (call<s32>(u32(global_CE2220), 0, {&construct->references}) == 0) callVirtual(construct, 0 /* InvokeDeletingDestructor */);
}

// 711510
// to polish: 21 places without a name, block left with break
void DrawSection_SetNumbering(DrawSection* self, DrawSection* drawSection, u32 arg1) {
    auto* material = drawSection->material.get();
    const s32 textureCount = material->textureCount;
    RefPtr refPtr{};
    refPtr.drawSection_4.address = addressOf(drawSection);
    refPtr.drawSection_10.address = addressOf(self);
    if (s16(textureCount) <= 0 || !material->firstTexture) return;
    auto* logicalTextureBase = s16(material->textureCount) <= 0 ? nullptr : material->firstTexture.get();
    do {
        auto* nameAddress = exe::LogicalTextureBase_GetNameAddress(logicalTextureBase);
        const s32 value_4 = nameAddress->field_4;
        if (value_4 != 0) {
            const s32 strstr = exe::strstr(value_4, kText_num_0);
            if (strstr != 0 && strstr - nameAddress->field_4 != -1) break;
        }
        auto* material2 = drawSection->material.get();
        auto* logicalTextureBase2 = s16(material2->textureCount) <= 0 ? nullptr : material2->firstTexture.get();
        auto* nameAddress2 = exe::LogicalTextureBase_GetNameAddress(logicalTextureBase2);
        const s32 value_42 = nameAddress2->field_4;
        if (value_42 == 0) return;
        const s32 strstr2 = exe::strstr(value_42, kText_shipnumber);
        if (strstr2 == 0 || strstr2 - nameAddress2->field_4 == -1) return;
    } while (false);
    auto* firstStream = drawSection->firstStream.get();
    if (firstStream->field_1C == -1 || firstStream->field_28 == -1 || firstStream->field_34 == -1) return;
    if (arg1 > 999u) arg1 = 999u;
    const s32 value = highProductUnsigned(0x51EB851Fu, arg1) >> 5;
    const s32 value2 = highProductUnsigned(0xCCCCCCCDu, u32(s32(arg1) - value * 100)) >> 3;
    struct { String part; u8 rest[68]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 44) = value2;
    at<s32>(&string2, 48) = s32(arg1) - (value2 + value * 10) * 10;
    exe::NativeString_Assign(&string2, kText_pf43nf43uf44cc_mvfm);
    const u32 result = callVirtual<u32>(g_F8D394.get(), 14, {&string2});
    refPtr.field_0 = result;
    exe::NativeString_DestroyStorage(&string2);
    auto* result2 = callVirtual<Object_12*>(g_F8D394.get(), 23, {drawSection->adoptedSubstreams, 1, result});
    refPtr.field_C.address = addressOf(result2);
    exe::RefPtr_Release(&refPtr);
    auto* result3 = callVirtual<Object_13*>(result2, 4, {0, 0, 0});
    const s32 result4 = callVirtual<s32>(firstStream, 4, {0, 0, 1});
    auto* item = exe::TextureAtlas_FindItem(g_F8C26C, kText_num_0_tga);
    exe::Material_SetTextureSlot(drawSection->material, 0, item->field_8);
    const u32 adoptedSubstreams = refPtr.drawSection_4->adoptedSubstreams;
    refPtr.field_0 = 0u;
    Vec3 place{};
    String string{};
    if (adoptedSubstreams != 0u) {
        Object_15* object = pointer<Object_15>(result4 + 36);
        auto* object2 = as<Object_16>(advance(result3, 20));
        u32 value_0 = 0u;
        s32 value3{};
        bool leave{};
        s32* colour{};
        s32 colour2{};
        for (;;) {
            auto* position = exe::LogicalVertexStream_ReadPosition(firstStream, advance(&string2, 52), value_0);
            result3->field_0 = position->x;
            at<float>(object2, -16) = position->y;
            at<float>(object2, -12) = position->z;
            auto* normal = exe::LogicalVertexStream_ReadNormal(firstStream, advance(&string2, 64), value_0);
            at<float>(object2, -8) = normal->x;
            at<float>(object2, -4) = normal->y;
            object2->field_0 = normal->z;
            if (firstStream->field_2C == 3) {
                const float x_0 = object->field_0;
                place.y = at<float>(object, -4);
                place.z = x_0;
            }
            else {
                auto* uv = exe::LogicalVertexStream_ReadUV(firstStream, advance(&string2, 32), value_0);
                place.y = uv->field_0;
                place.z = uv->field_4;
            }
            do {
                colour = exe::LogicalVertexStream_ReadColour(firstStream, &place, value_0);
                colour2 = *colour;
                object2->field_14 = colour2;
                leave = false;
                if (part<u8>(object2->field_14, 2) < 250) {
                    if (part<u8>(object2->field_14, 1) >= 250) {
                        value3 = at<s32>(&string2, 44);
                        if (value == 0 && value3 == 0) break;
                        leave = true;
                        break;
                    }
                    if (u8(colour2) >= 250) {
                        value3 = at<s32>(&string2, 48);
                        leave = true;
                        break;
                    }
                    value3 = 0;
                }
                else {
                    value3 = value;
                }
                if (value != 0) leave = true;
            } while (false);
            if (!leave) {
                object2->field_4 = 0.0f;
                object2->field_8 = 0.0f;
            }
            else {
                exe::NativeString_Assign(&string, kText_tga);
                auto* fromUnsigned = exe::NativeString_FromUnsigned(advance(&string2, 24), value3);
                exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(advance(&string2, 16), kText_num), advance(&string2, 8), fromUnsigned), &string2, &string);
                advance(&string2, 8)->destroy();
                advance(&string2, 16)->destroy();
                advance(&string2, 24)->destroy();
                string.destroy();
                auto* characters = string2.characters.get();
                if (!characters) characters = pointer<char>(game::exe::var::data::data_E19B4F);
                auto* item2 = exe::TextureAtlas_FindItem(g_F8C26C, characters);
                refPtr.field_8 = item2->field_14;
                const float x_8 = refPtr.field_8;
                object2->field_4 = (item2->field_1C - x_8) * place.y + x_8;
                refPtr.field_8 = item2->field_18;
                auto* characters2 = string2.characters.get();
                const float x_82 = refPtr.field_8;
                object2->field_8 = (item2->field_20 - x_82) * place.z + x_82;
                if (characters2) {
                    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
                    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, sizedStoragePool, 1);
                }
            }
            auto* drawSection_4 = refPtr.drawSection_4.get();
            object2->field_C = place.y;
            result3 = advance(result3, 44);
            object = advance(object, 44);
            object2->field_10 = place.z;
            object2 = advance(object2, 44);
            const u32 value4 = refPtr.field_0 + 1;
            const u32 adoptedSubstreams2 = drawSection_4->adoptedSubstreams;
            refPtr.field_0 = value4;
            if (value4 >= adoptedSubstreams2) break;
            value_0 = refPtr.field_0;
        }
        result2 = refPtr.field_C.get();
    }
    callVirtual(firstStream, 5);
    callVirtual(result2, 5);
    auto* drawSection_10 = refPtr.drawSection_10.get();
    exe::Geometry_SetVertexStream(drawSection_10, 0, result2);
    letGo(result2);
    exe::DrawSection_RebuildVertexLayout(refPtr.drawSection_4, drawSection_10);
}

// 737A50
void Application_RunFrame(Application* self) {
    if (!(g_E1AE98 & 1)) {
        global<u32>(game::exe::var::data::data_E1AE98) |= 1;
        g_E1AE96 = 0;
        g_E1AE95 = 0;
        g_E1AE94 = 0;
        g_E1AE97 = 255;
    }
    const s32 global_109D014 = g_109D014;
    auto* instance = exe::Profiler_GetInstance(self);
    auto* profiler = global<Ref<Profiler>>(game::exe::var::data::data_E1AE94).get();
    instance->field_24.get()[global_109D014].address = addressOf(profiler);
    exe::Profiler_BeginCounter(exe::Profiler_GetInstance(profiler), global_109D014);
    if (self->field_19 != 0) self->field_19 = 0;
    const s32 value_5D4 = g_E188A8->field_5D4;
    if (value_5D4 != 1 && value_5D4 != 2 && value_5D4 != 4 && exe::InputAction_WasPressedThisFrame(14)) self->field_19 = 1;
    callVirtual(g_1090AB0.get(), 2);
    auto* result = callVirtual<Object_22*>(g_1090AB0.get(), 7);
    exe::Game_OnMove(self->game_14, float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8))));
    if (self->field_18 != 0) self->field_18 = 0;
    if (g_E1AE75 != 0) g_109CF04->field_181 = 1;
    exe::VFS_TickProviders(g_109CEEC);
    exe::LoadingQueue_Update(exe::LoadingQueue_GetInstance(0));
    exe::Profiler_EndCounter(exe::Profiler_GetInstance(0), global_109D014);
    exe::Profiler_EndFrame(exe::Profiler_GetInstance(0));
}

// 747560
void GeneratedModel_RegisterShadowFactor(GeneratedModel* self, float* to) {
    s32* p = pointer<s32>(self->vtable + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(*p), self, {currentType})) {
        const s32 hasGeometry = exe::GeneratedModel_HasGeometry(self);
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        Object_26* element{};
        Object_27* diffuseColor{};
        for (s32 i = 0; i < hasGeometry; ++i) {
            auto* geometry = exe::GeneratedModel_GetGeometry(self, i);
            const s32 count58 = exe::MeshObject_GetCount58(geometry);
            s32 value = 0;
            while (value < count58) {
                element = exe::MeshObject_GetElement(geometry, value);
                string.construct(pointer<char>(kText_cShadowFactor));
                exe::Material_RegisterFloatParameter(element->material_20, &string, to);
                string.destroy();
                diffuseColor = exe::Material_GetDiffuseColor(element->material_20, 0);
                ++value;
                diffuseColor->field_C = *to;
            }
        }
    }
    auto* firstChild = self->firstChild.get();
    while (firstChild) {
        exe::GeneratedModel_RegisterShadowFactor(firstChild, to);
        firstChild = firstChild->nextSibling.get();
    }
}

// 7F9F70
NoseArt* NoseArt_GetTexturePathRet(NoseArt* self, NoseArt* noseArt, s32 arg2) {
    exe::NoseArt_GetTexturePath(noseArt, self->items_E0[arg2]);
    return noseArt;
}

// 810160
// to polish: 2 places without a name
UnitWake* UnitWake_CopySample24_Provisional(UnitWake* self, UnitWake* unitWake) {
    part<float>(self->items_0, 0) = part<float>(unitWake->items_0, 0);
    part<float>(self->items_0, 4) = part<float>(unitWake->items_0, 4);
    part<float>(self->items_0, 8) = part<float>(unitWake->items_0, 8);
    part<float>(self->items_0, 12) = part<float>(unitWake->items_0, 12);
    part<float>(self->items_0, 16) = part<float>(unitWake->items_0, 16);
    part<float>(self->items_0, 20) = part<float>(unitWake->items_0, 20);
    return self;
}

// 810190
// to polish: 26 places without a name, block left with break
void UnitWake_AppendSample(UnitWake* self, Vec3* to, float x2, float x3) {
    const s32 value = part<s32>(self->items_0, 968);
    auto* vector32 = &self->field_3D0;
    Vector2f vector2f{};
    vector2f.field_C = to->x + self->field_3D0.field_0;
    const s32 value2 = value * 3;
    const float x = vector32->field_4 + to->y;
    Vector3 vector3{};
    vector3.field_C = at<float>(self, value2 * 8 + 8);
    const float x4 = at<float>(self, value2 * 8 + 16);
    vector2f.field_10 = x;
    vector3.field_14 = x4;
    const float x5 = vector32->field_8 + to->z;
    vector3.field_4 = 0.0f;
    vector2f.field_14 = x5;
    vector3.field_0 = vector2f.field_C - vector3.field_C;
    vector3.field_8 = vector2f.field_14 - vector3.field_14;
    const float x_0 = vector3.field_0;
    const float x_8 = vector3.field_8;
    const float x6 = x_0 * x_0 + 0.0f * 0.0f + x_8 * x_8;
    if (!(16.0f > x6)) {
        if (vector32->field_0 != g_F87574 || vector32->field_4 != g_F87578 || vector32->field_8 != g_F8757C) {
            vector2f.field_0 = exe::Vector3_LengthFloatThreshold(vector32);
            const float x_02 = vector2f.field_0;
            const float x7 = std::sqrt(x6) * 0.25f;
            if (x7 >= x_02) {
                vector32->field_0 = g_F87574;
                vector32->field_4 = g_F87578;
                vector32->field_8 = g_F8757C;
            }
            else {
                const float x8 = (x_02 - x7) / x_02;
                vector32->field_0 *= x8;
                vector32->field_4 *= x8;
                vector32->field_8 = x8 * vector32->field_8;
            }
            vector2f.field_0 = to->x + vector32->field_0;
            vector2f.field_4 = vector32->field_4 + to->y;
            vector2f.field_8 = vector32->field_8 + to->z;
            vector2f.field_C = vector2f.field_0;
            vector2f.field_10 = vector2f.field_4;
            vector2f.field_14 = vector2f.field_8;
        }
        s32 value3{};
        s32 value4{};
        s32 value5{};
        do {
            value3 = part<s32>(self->items_0, 968);
            if (value3 > 0) {
                value4 = value3 - 1;
                if (value4 <= 0) {
                    value5 = 39;
                    break;
                }
            }
            else {
                value4 = 39;
            }
            value5 = value4 - 1;
        } while (false);
        const s32 value6 = value3 * 3;
        at<float>(self, value6 * 8 + 8) = vector2f.field_C;
        at<float>(self, value6 * 8 + 12) = vector2f.field_10;
        at<float>(self, value6 * 8 + 16) = vector2f.field_14;
        at<float>(self, (part<s32>(self->items_0, 968) + 1) * 24) = 0.0f;
        at<float>(self, part<s32>(self->items_0, 968) * 24 + 20) = x2;
        at<float>(self, part<s32>(self->items_0, 968) * 24 + 28) = x3;
        const s32 value7 = value4 * 3;
        auto* object = as<Object_32>(advance(self, value7 * 8));
        vector2f.field_0 = at<float>(self, value7 * 8 + 8);
        const s32 value8 = value5 * 3;
        const float x9 = at<float>(self, value8 * 8 + 8);
        vector2f.field_8 = object->field_10;
        auto* object2 = as<Object_32>(advance(self, value8 * 8));
        vector3.field_C = x9;
        vector3.field_14 = object2->field_10;
        vector3.field_18 = vector2f.field_C - vector2f.field_0;
        vector3.field_4 = 0.0f;
        vector3.field_20 = vector2f.field_14 - vector2f.field_8;
        vector3.field_0 = vector3.field_18;
        vector3.field_8 = vector3.field_20;
        const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
        vector2f.field_0 = vector2f.field_14 - vector3.field_14;
        const float x_03 = vector2f.field_0;
        vector2f.field_0 = vector2f.field_C - vector3.field_C;
        vector2f.field_0 = float(std::atan2(double(x_03), double(vector2f.field_0)));
        vector2f.field_0 = 1.5707964f - vector2f.field_0;
        const float x_04 = vector2f.field_0;
        if (0.0f > x_04) vector2f.field_0 = x_04 + 6.2831855f;
        object->field_14 = vector2f.field_0;
        if (object->field_18 > lengthFloatThreshold) {
            self->items_0[972] = 1;
            object->field_18 = lengthFloatThreshold;
        }
        else if (s32(self->items_0[972]) == 0) {
            object->field_18 = lengthFloatThreshold;
        }
        else {
            vector3.field_18 = vector3.field_C - vector2f.field_C;
            vector3.field_20 = vector3.field_14 - vector2f.field_14;
            vector2f.field_0 = vector3.field_18;
            vector2f.field_4 = vector3.field_20;
            vector2f.field_0 = exe::Vector2f_LengthWithCutoff(&vector2f);
            if (55.0f > vector2f.field_0) {
                object2->field_18 = vector2f.field_0;
                object->field_8 = vector2f.field_C;
                object->field_C = vector2f.field_10;
                object->field_10 = vector2f.field_14;
                object->field_18 = 0.0f;
                object->field_14 = x2;
                object->field_1C = x3;
                const s32 value9 = part<s32>(self->items_0, 968);
                const s32 value10 = value9 < 39 ? value9 + 1 : 0;
                exe::UnitWake_CopySample24_Provisional(advance(self, value9 * 24 + 8), advance(self, value10 * 24 + 8));
                part<s32>(self->items_0, 968) = value4;
            }
            else {
                object->field_18 = lengthFloatThreshold;
                self->items_0[972] = 0;
            }
        }
        if (object->field_18 > 5e+01f && s32(self->items_0[972]) == 0) {
            const s32 value11 = part<s32>(self->items_0, 968);
            const s32 value12 = value11 < 39 ? value11 + 1 : 0;
            const float x_C = vector2f.field_C;
            part<s32>(self->items_0, 968) = value12;
            const s32 value13 = value12 * 3;
            at<float>(self, value13 * 8 + 8) = x_C;
            at<float>(self, value13 * 8 + 12) = vector2f.field_10;
            at<float>(self, value13 * 8 + 16) = vector2f.field_14;
            at<float>(self, (part<s32>(self->items_0, 968) + 1) * 24) = 0.0f;
            at<float>(self, part<s32>(self->items_0, 968) * 24 + 20) = x2;
            at<float>(self, part<s32>(self->items_0, 968) * 24 + 28) = x3;
        }
    }
}

// 811150
void Unit_WakePointAtDistance(Unit* self, float x1, s32 arg2, s32 arg3, s32 arg4) {
    exe::UnitWake_SampleAtDistance(&self->field_BD0, x1, arg2, arg3, arg4);
}

// 860140
void DebugDraw_ArcInFrame(DebugDraw* self, Object_36* object, float x1, float x2, float x3, s32 arg4) {
    s32 value = s32(std::fabs(x3) / 6.2831855f * float(arg4));
    if (value < 1) value = 1;
    const float x = x3 / float(value);
    if (value > 0) {
        const float x4 = x1 * 0.0f;
        Vector3f vector3f{};
        vector3f.field_8 = x4;
        s32 value2 = 0;
        Vec3 place{};
        Vector3f vector3f2{};
        Vec3 place2{};
        Object_38 local{};
        for (;;) {
            const s32 value3 = value2 + 1;
            const float x5 = float(value2) * x + x2;
            const float x6 = x2 + x * float(value3);
            vector3f2.field_8 = x4;
            vector3f2.field_0 = float(std::sin(double(x5))) * x1;
            vector3f2.field_4 = x1 * float(std::cos(double(x5)));
            vector3f.field_0 = float(std::sin(double(x6))) * x1;
            vector3f.field_4 = x1 * float(std::cos(double(x6)));
            exe::Vector3f_TransformAffinePoint(&vector3f, &place, self);
            local.field_0 = place.x;
            local.field_4 = place.y;
            local.field_8 = place.z;
            exe::Vector3f_TransformAffinePoint(&vector3f2, &place2, self);
            const s32 value_0 = object->field_0;
            const s32 value_4 = object->field_4;
            const s32 value_8 = object->field_8;
            const s32 value_C = object->field_C;
            const s32 value_02 = object->field_0;
            const s32 value_42 = object->field_4;
            const s32 value_82 = object->field_8;
            const s32 value_C2 = object->field_C;
            local.field_C.field_0 = place2.x;
            local.field_C.field_4 = place2.y;
            local.field_C.field_8 = place2.z;
            exe::DebugDraw_LineRgbaFloats(&local.field_C, &local, value_02, value_42, value_82, value_C2, value_0, value_4, value_8, value_C);
            if (value3 >= value) break;
            value2 = value3;
        }
    }
}

// 860340
s32 debug_draw_basis_arc(BSP* self, Vec3* to, Vec3* to2, float x2, float x3, Object_40* object, s32 arg5) {
    s32 value = s32(x3 / 6.2831855f * float(arg5));
    if (value < 1) value = 1;
    Object_38 local{};
    local.field_20 = x3 / float(value);
    if (value <= 0) return 0;
    s32 value2 = 0;
    for (;;) {
        const s32 value3 = value2 + 1;
        const float x_20 = local.field_20;
        local.field_18 = float(value2) * x_20 + x2;
        local.field_30 = x2 + x_20 * float(value3);
        local.field_1C = float(std::sin(double(local.field_18)));
        local.field_28 = float(std::cos(double(local.field_18)));
        const float x_28 = local.field_28;
        local.field_64 = to2->x * x_28;
        local.field_68 = to2->y * x_28;
        local.field_6C = x_28 * to2->z;
        const float x_1C = local.field_1C;
        local.field_34 = to->x * x_1C;
        local.field_38 = to->y * x_1C;
        local.field_3C = x_1C * to->z;
        local.field_4C = self->model + local.field_34;
        local.field_50 = self->order + local.field_38;
        local.field_54 = self->field_8 + local.field_3C;
        local.field_C.field_0 = local.field_4C + local.field_64;
        local.field_C.field_4 = local.field_50 + local.field_68;
        local.field_C.field_8 = local.field_54 + local.field_6C;
        local.field_2C = float(std::sin(double(local.field_30)));
        local.field_24 = float(std::cos(double(local.field_30)));
        const float x_24 = local.field_24;
        local.field_70 = to2->x * x_24;
        local.field_74 = to2->y * x_24;
        local.field_78 = x_24 * to2->z;
        const float x_2C = local.field_2C;
        local.field_40 = to->x * x_2C;
        local.field_44 = to->y * x_2C;
        local.field_48 = x_2C * to->z;
        local.field_58 = self->model + local.field_40;
        const s32 value_0 = object->field_0;
        const s32 value_4 = object->field_4;
        local.field_5C = self->order + local.field_44;
        const s32 value_8 = object->field_8;
        const s32 value_C = object->field_C;
        local.field_60 = self->field_8 + local.field_48;
        const s32 value_02 = object->field_0;
        const s32 value_42 = object->field_4;
        local.field_0 = local.field_58 + local.field_70;
        const s32 value_82 = object->field_8;
        const s32 value_C2 = object->field_C;
        local.field_4 = local.field_5C + local.field_74;
        local.field_8 = local.field_60 + local.field_78;
        exe::DebugDraw_LineRgbaFloats(&local.field_C, &local, value_02, value_42, value_82, value_C2, value_0, value_4, value_8, value_C);
        if (value3 >= value) return value3;
        value2 = value3;
    }
}

// 860710
// to be polished: plain form, because: plain form asked for
void enter_860710(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    fpu.push(part<float>(arg1, 0));
    word50 = ebx;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    word54 = esi;
    eax = 0;
    word58 = edi;
    part<float>(word44, 0) = float(fpu.pop());
    esi = edx;
    fpu.push(part<float>(word44, 0));
    edi = ecx;
    part<float>(word2C, 0) = float(fpu.pop());
    word4C = eax;
    goto at860740;
at860740:
    fpu.push(part<s32>(word4C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF6108));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    { const u32 bits = word44; x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(arg1, 0));
    ebx = eax + 1;
    { const double copy = fpu[0]; fpu.push(copy); }
    word34 = ebx;
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    word20 = x0.u[0];
    std::swap(fpu[0], fpu[1]);
    part<float>(word24, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word40, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<s32>(word34, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF6108));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    ecx = memory<u32>(esi);
    fpu.push(part<float>(arg1, 0));
    edx = memory<u32>(esi + 4);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    eax = (entry - 0x68);
    std::swap(fpu[0], fpu[1]);
    memory<u32>(eax) = ecx;
    ecx = memory<u32>(esi + 8);
    part<float>(word30, 0) = float(fpu.pop());
    memory<u32>(eax + 4) = edx;
    edx = memory<u32>(esi + 0xC);
    fpu[0] = fpu.mul(fpu[0], part<float>(word38, 0));
    memory<u32>(eax + 8) = ecx;
    ecx = memory<u32>(esi);
    memory<u32>(eax + 0xC) = edx;
    part<float>(word28, 0) = float(fpu.pop());
    edx = memory<u32>(esi + 4);
    fpu.push(memory<float>(edi));
    part<float>(word34, 0) = float(fpu.pop());
    eax = (entry - 0x78);
    fpu.push(part<float>(word34, 0));
    memory<u32>(eax) = ecx;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], part<float>(word30, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], part<float>(word2C, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], part<float>(word28, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word20, 0));
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word1C, 0));
    part<float>(word4, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 8);
    memory<u32>(eax + 4) = edx;
    edx = memory<u32>(esi + 0xC);
    memory<u32>(eax + 8) = ecx;
    memory<u32>(eax + 0xC) = edx;
    edx = entry - 0x18;
    ecx = entry - 0xC;
    enter(c, entry - 0x78, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, game::exe::fn::render::BSP_DebugDraw_Circle64 + 0x184);  // DebugDraw_LineRgbaFloats
    eax = ebx;
    { const u32 left = eax, right = 0x40u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word4C = eax;
    if (less) goto at860740;
    edi = word58;
    esi = word54;
    ebx = word50;
    c.esp = entry + 8; return;
}

// 8608B0
void DebugDraw_CircleWithHeading(DebugDraw* self, float x1, s32 arg2, s32 arg3, s32 arg4) {
    Object_38& local = argumentObject<Object_38>(2);
    if (!(g_F875B8 & 1)) {
        global<u32>(game::exe::var::data::data_F875B8) |= 1;
        g_F875AC = 0.5f;
        g_F875A8 = 1.0f;
        g_F875B0 = 0.0f;
        g_F875B4 = 1.0f;
    }
    exe::DebugDraw_Circle64(self, game::exe::var::data::data_F875A8, x1);
    const float x = self->field_0 - local.field_0;
    Geometry geometry{};
    geometry.field_4 = 0.0f;
    geometry.field_0 = x;
    geometry.field_8 = self->field_8 - local.field_8;
    local.field_0 = std::fabs(geometry.field_0);
    if (0.0001f > local.field_0) {
        local.field_0 = 0.0f;
        if (0.0001f > local.field_0) {
            local.field_0 = std::fabs(geometry.field_8);
            if (0.0001f > local.field_0) return;
        }
    }
    exe::Geometry_NormalizeVectorWithFloor(&geometry);
    const u32 value = global<u32>(game::exe::var::data::data_F875B8);
    geometry.field_0 *= x1;
    geometry.field_4 *= x1;
    geometry.field_8 = x1 * geometry.field_8;
    if (!(value & 1)) {
        const u32 value2 = value | 1;
        g_F875AC = 0.5f;
        global<u32>(game::exe::var::data::data_F875B8) = value2;
        g_F875A8 = 1.0f;
        g_F875B0 = 0.0f;
        g_F875B4 = 1.0f;
        if (!(value2 & 1)) {
            g_F875AC = 0.5f;
            global<u32>(game::exe::var::data::data_F875B8) = value2 | 1;
            g_F875A8 = 1.0f;
            g_F875B0 = 0.0f;
            g_F875B4 = 1.0f;
        }
    }
    const s32 value3 = global<s32>(game::exe::var::data::data_F875A8);
    const s32 value4 = global<s32>(game::exe::var::data::data_F875AC);
    const s32 value5 = global<s32>(game::exe::var::data::data_F875B0);
    const s32 value6 = global<s32>(game::exe::var::data::data_F875B4);
    local.field_0 = self->field_0 - geometry.field_0;
    local.field_4 = self->field_4 - geometry.field_4;
    local.field_8 = self->field_8 - geometry.field_8;
    exe::DebugDraw_LineRgbaFloats(self, &local, value3, value4, value5, value6, value3, value4, value5, value6);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_FlagModel_BuildMaterial), "auto_render", "FlagModel_BuildMaterial", GAME_MEMBER(FlagModel_BuildMaterial)},
    {EXE_ROW(fn::render::BSP_DrawSection_SetNumbering), "auto_render", "DrawSection_SetNumbering", GAME_REGISTERS(DrawSection_SetNumbering)},
    {EXE_ROW(fn::render::Application_RunFrame), "auto_render", "Application_RunFrame", GAME_MEMBER(Application_RunFrame)},
    {EXE_ROW(fn::generatedModel::registerShadowFactor), "auto_render", "GeneratedModel_RegisterShadowFactor", GAME_REGISTERS(GeneratedModel_RegisterShadowFactor)},
    {EXE_ROW(fn::render::BSP_NoseArt_GetTexturePathRet), "auto_render", "NoseArt_GetTexturePathRet", GAME_MEMBER(NoseArt_GetTexturePathRet)},
    {EXE_ROW(fn::ocean::BSP_UnitWake_CopySample24_Provisional), "auto_render", "UnitWake_CopySample24_Provisional", GAME_MEMBER(UnitWake_CopySample24_Provisional)},
    {EXE_ROW(fn::unitWake::appendSample), "auto_render", "UnitWake_AppendSample", GAME_MEMBER(UnitWake_AppendSample)},
    {EXE_ROW(fn::ocean::BSP_Unit_WakePointAtDistance), "auto_render", "Unit_WakePointAtDistance", GAME_MEMBER(Unit_WakePointAtDistance)},
    {EXE_ROW(fn::render::DebugDraw_ArcInFrame), "auto_render", "DebugDraw_ArcInFrame", GAME_REGISTERS(DebugDraw_ArcInFrame)},
    {EXE_ROW(fn::render::debug_draw_basis_arc), "auto_render", "debug_draw_basis_arc", GAME_REGISTERS(debug_draw_basis_arc)},
    {s32(game::exe::fn::render::BSP_DebugDraw_Circle64), "auto_render", "DebugDraw_Circle64", enter_860710},
    {EXE_ROW(fn::render::BSP_DebugDraw_CircleWithHeading), "auto_render", "DebugDraw_CircleWithHeading", GAME_MEMBER(DebugDraw_CircleWithHeading)},
};
extern "C" const x32::Fn k3a_00810160 = GAME_MEMBER(UnitWake_CopySample24_Provisional); extern "C" void k3_00810160(x32::Cpu& c) { k3a_00810160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00810190 = GAME_MEMBER(UnitWake_AppendSample); extern "C" void k3_00810190(x32::Cpu& c) { k3a_00810190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00811150 = GAME_MEMBER(Unit_WakePointAtDistance); extern "C" void k3_00811150(x32::Cpu& c) { k3a_00811150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008608B0 = GAME_MEMBER(DebugDraw_CircleWithHeading); extern "C" void k3_008608B0(x32::Cpu& c) { k3a_008608B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070B9D0 = GAME_MEMBER(FlagModel_BuildMaterial); extern "C" void k3_0070B9D0(x32::Cpu& c) { k3a_0070B9D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00711510 = GAME_REGISTERS(DrawSection_SetNumbering); extern "C" void k3_00711510(x32::Cpu& c) { k3a_00711510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00747560 = GAME_REGISTERS(GeneratedModel_RegisterShadowFactor); extern "C" void k3_00747560(x32::Cpu& c) { k3a_00747560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F9F70 = GAME_MEMBER(NoseArt_GetTexturePathRet); extern "C" void k3_007F9F70(x32::Cpu& c) { k3a_007F9F70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
