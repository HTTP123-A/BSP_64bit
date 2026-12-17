// xrenderbbcba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderbbcba0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderbbcba0e {
namespace {
// BBCBA0
Object_4* CausticsTextureSource_SetColor(CausticsTextureSource* self, Object_3* rgba) {
    self->field_20.field_0 = rgba->field_0;
    self->field_20.field_4 = rgba->field_4;
    self->field_20.field_8 = rgba->field_8;
    auto* child_C = rgba->field_C.get();
    self->field_20.field_C.address = addressOf(child_C);
    return child_C;
}

// BBCC40
u8 CausticsTextureSource_WriteVertexConstants(CausticsTextureSource* self, u32, Object_5* object, u32, s32 arg4, u32) {
    Object_4* child_1E = pointer<Object_4>(object->field_1E);
    if (u8(addressOf(child_1E)) != 255) {
        const float x_30 = self->field_30;
        child_1E = pointer<Object_4>(u8(addressOf(child_1E)) * 16 + arg4 + 4);
        child_1E->field_4 = x_30;
        child_1E->field_0 = x_30;
        child_1E->field_8 = 0.0f;
        child_1E->field_C = 0.0f;
    }
    const s32 value_1F = object->field_1F;
    if (u8(value_1F) != 255) {
        auto* object2 = &self->field_20;
        Object_6* object3 = pointer<Object_6>(u8(value_1F) * 16 + arg4 + 4);
        object3->field_0 = object2->field_0;
        object3->field_4 = object2->field_4;
        object3->field_8 = object2->field_8;
        child_1E = object2->field_C.get();
        object3->field_C.address = addressOf(child_1E);
    }
    return u8(addressOf(child_1E));
}

// BBDF60
void Atmosphere_ReplaceSkyBox(Atmosphere* self, String* string) {
    auto* skyBox_18 = self->skyBox_18.get();
    if (skyBox_18) {
        letGo(skyBox_18);
        self->skyBox_18.address = 0;
    }
    auto* allocate2 = as<SkyBox>(allocate(304u));
    SkyBox* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::SkyBox_Construct(allocate2, self->skyBox18, self, string);
    }
    self->skyBox_18.address = addressOf(construct);
}

// BBF1A0
void SkyBox_SetRotationDegrees(SkyBox* self, float degrees) {
    float local{};
    local = degrees * 3.141592f / 1.8e+02f;
    struct { Matrix part; u8 rest[124]; } matrix_{};
    Matrix& matrix = matrix_.part;
    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildRotationY(advance(&matrix, 64), &local));
    callVirtual(self->field_10->node_C.get(), 13 /* SetWorldMatrix */, {&matrix});
}

// BBF6D0
void SkyBox_DestructBody(SkyBox* self) {
    self->table = kTable_SkyBox;
    auto* object = as<Object_13>(&self->field_34.field_50);
    s32 value = 3;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            letGo(child_0);
            object->field_0.address = 0;
        }
        object = advance(object, 84);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        letGo(child_8);
        self->field_8.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        letGo(child_10);
        self->field_10.address = 0;
    }
    const s32 value_2C = self->field_2C;
    if (value_2C < 0 && value_2C < 1) {
        auto* new_ = exe::operator_new(4);
        auto* p = new_;
        for (s32 i = 0; i < self->field_28; ++i) {
            if (p) p[i] = self->field_24.get()[i];
        }
        exe::free(self->field_24);
        self->field_24.address = addressOf(new_);
        self->field_2C = 1;
    }
    while (self->field_28 > 0) --self->field_28;
    self->field_28 = 0;
    exe::free(self->field_24);
    const s32 value_20 = self->field_20;
    if (value_20 < 0 && value_20 < 1) {
        auto* new_2 = exe::operator_new(4);
        auto* p2 = new_2;
        for (s32 j = 0; j < self->field_1C; ++j) {
            if (p2) p2[j] = self->field_18.get()[j];
        }
        exe::free(self->field_18);
        self->field_18.address = addressOf(new_2);
        self->field_20 = 1;
    }
    while (self->field_1C > 0) --self->field_1C;
    self->field_1C = 0;
    exe::free(self->field_18);
    exe::RefCounted_DestroyBase(self);
}

// BBF8A0
// to polish: 75 places without a name, block left with break, long
SkyBox* SkyBox_Construct(SkyBox* self, Object_15* object, Atmosphere* atmosphere, String* string) {
    self->table = kTable_LogicalTextureBase;
    struct { String part; u8 rest[136]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 32) = addressOf(self);
    self->field_4 = 1;
    self->table = kTable_SkyBox;
    self->field_8.address = 0;
    self->atmosphere_C.address = addressOf(atmosphere);
    self->field_10.address = 0;
    self->field_18.address = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24.address = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0.0f;
    auto* object2 = &self->field_34;
    s32 value = 2;
    for (;;) {
        exe::vector_constructor_iterator(object2, 16, 4, kFunction_439750);
        object2->field_50 = 0;
        object2 = advance(object2, 84);
        const s32 value2 = value - 1;
        if (value - 1 < 0) break;
        value = value2;
    }
    auto* child_8 = self->field_8.get();
    if (child_8 != object) {
        self->field_8.address = addressOf(object);
        hold(object);
        if (child_8 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_8->field_4}) == 0) callVirtual(child_8, 0);
    }
    string2.construct(pointer<char>(kText_sky_skybox_mmod));
    auto* defaultFactory = exe::NativeResourceManager_LoadDefaultFactory(exe::ResourceManager_GetSingleton(0), &string2);
    string2.destroy();
    self->field_10.address = addressOf(callVirtual<Object_12*>(defaultFactory, 2, {6, 1.0f}));
    letGo(defaultFactory);
    auto* node_C = self->field_10->node_C.get();
    auto* child_82 = self->field_8.get();
    self->node_14.address = addressOf(node_C);
    at<s32>(&string2, 36) = node_C->firstChild.address;
    exe::Node_PropagateRootRegistration(node_C, child_82, child_82);
    u32 value3 = 0u;
    Object_18* object_18{};
    SizedStoragePool* singleton{};
    Object_18* object_182{};
    s32 value4{};
    s32 value5{};
    Object_18* object_183{};
    s32 value6{};
    do {
        do {
            if (value3 == 0u) {
                advance(&string2, 88)->construct(pointer<char>(kText_A_tga));
                value5 = at<s32>(&string2, 92);
                object_183 = g_F8D394.get();
                self->field_34.field_50 = addressOf(callVirtual<Object_14*>(object_183, 25, {exe::NativeString_Concat(string, advance(&string2, 108), advance(&string2, 88)), 0}));
                advance(&string2, 108)->destroy();
                if (value5 == 0) break;
                value4 = at<s32>(&string2, 88);
            }
            else {
                value6 = value3 - 1;
                if (value3 == 1u) {
                    advance(&string2, 80)->construct(pointer<char>(kText_B_tga));
                    value5 = at<s32>(&string2, 84);
                    object_182 = g_F8D394.get();
                    at<s32>(self, 216) = callVirtual<s32>(object_182, 25, {exe::NativeString_Concat(string, advance(&string2, 116), advance(&string2, 80)), 0});
                    advance(&string2, 116)->destroy();
                    if (value5 == 0) break;
                    value4 = at<s32>(&string2, 80);
                }
                else {
                    if (value6 != 1) break;
                    advance(&string2, 72)->construct(pointer<char>(kText_C_tga));
                    value5 = at<s32>(&string2, 76);
                    object_18 = g_F8D394.get();
                    self->field_12C = callVirtual<s32>(object_18, 25, {exe::NativeString_Concat(string, advance(&string2, 100), advance(&string2, 72)), 0});
                    advance(&string2, 100)->destroy();
                    if (value5 == 0) break;
                    value4 = at<s32>(&string2, 72);
                }
            }
            singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, value5, value4 + 1, 1);
        } while (false);
        auto* object3 = as<Object_20>(advance(self, s32(value3) * 84));
        const s32 result = callVirtual<s32>(object3->field_84.get(), 15);
        string2.length = result;
        float x = float(string2.length);
        if (result < 0) x += 4.2949673e+09f;
        object3->field_74 = x;
        const s32 result2 = callVirtual<s32>(object3->field_84.get(), 16);
        string2.length = result2;
        float x2 = float(string2.length);
        if (result2 < 0) x2 += 4.2949673e+09f;
        ++value3;
        object3->field_78 = x2;
        at<float>(&string2, 96) = 1.0f / object3->field_74;
        const float x3 = at<float>(&string2, 96);
        const float x4 = 1.0f / x2;
        string2.length = bitsOf(at<float>(&string2, 96) * 0.0f);
        const float length2 = floatOf(string2.length);
        object3->field_34 = length2;
        object3->field_3C = 0.0f;
        object3->field_40 = 0.0f;
        string2.length = bitsOf(0.0f * x4);
        const float length3 = floatOf(string2.length);
        object3->field_38 = length3;
        object3->field_44 = x3;
        object3->field_48 = length3;
        object3->field_4C = 0.0f;
        object3->field_50 = 0.0f;
        object3->field_54 = length2;
        object3->field_58 = x4;
        object3->field_5C = 0.0f;
        object3->field_60 = 0.0f;
        object3->field_64 = x3;
        object3->field_68 = x4;
        object3->field_6C = 0.0f;
        object3->field_70 = 0.0f;
    } while (value3 < 3u);
    auto* node_14 = self->node_14.get();
    GeneratedModel* generatedModel = pointer<GeneratedModel>(at<s32>(&string2, 36));
    node_14->boundsState &= 0xFFFFFFFCu;
    generatedModel->boundsFlags &= 0xFFFFFFFCu;
    auto* nextSibling = self->node_14->firstChild->nextSibling.get();
    nextSibling->boundsFlags &= 0xFFFFFFFCu;
    exe::RenderableBounds_Reset_Provisional(exe::GeneratedModel_GetGeometry(nextSibling, 0));
    if (exe::GeneratedModel_HasGeometry(generatedModel) == 0u) return self;
    u32 value7 = 0u;
    Object_23* element{};
    s32 strstr{};
    Material* material_20{};
    Object_23* element2{};
    s32 strstr2{};
    LogicalTextureBase* logicalTextureBase{};
    s32 nameAddress{};
    s32 strstr3{};
    Object_20* object4{};
    s32 length4{};
    Object_23* element3{};
    Object_23* element4{};
    Object_23* element5{};
    s32 value8{};
    Object_23* element6{};
    Object_23* element7{};
    s32 value9{};
    u32 i{};
    Object_23* element8{};
    for (;;) {
        at<float>(&string2, 124) = 0.0f;
        at<float>(&string2, 128) = 0.0f;
        at<float>(&string2, 132) = 0.0f;
        at<float>(&string2, 136) = 1e+10f;
        exe::NativeParticleGeometry_SetBounds(exe::GeneratedModel_GetGeometry(generatedModel, value7), advance(&string2, 124));
        auto* geometry = exe::GeneratedModel_GetGeometry(generatedModel, value7);
        for (i = 0u; i < exe::MeshObject_GetCount58(geometry); ++i) {
            element = exe::MeshObject_GetElement(geometry, i);
            material_20 = element->material_20.get();
            logicalTextureBase = s16(material_20->textureCount) <= 0 ? nullptr : material_20->firstTexture.get();
            nameAddress = exe::LogicalTextureBase_GetNameAddress(logicalTextureBase);
            string2.length = nameAddress;
            at<s32>(&string2, 8) = 0;
            at<s32>(&string2, 12) = 0;
            if (addressOf(advance(&string2, 8)) == u32(nameAddress)) {
                value9 = 0;
            }
            else {
                exe::NativeString_Resize(advance(&string2, 8), pointer<String>(nameAddress)->length, 1);
                length4 = string2.length;
                if (pointer<String>(length4)->length != 0) {
                    std::memcpy(pointer<void>(at<s32>(&string2, 12)), pointer<String>(length4)->characters.get(), u32(at<s32>(&string2, 8)));
                }
                value9 = at<s32>(&string2, 12);
            }
            do {
                if (value9 != 0) {
                    strstr = exe::strstr(value9, kText_skyboxdummy_a);
                    if (strstr == 0 || strstr - value9 == -1) {
                        strstr2 = exe::strstr(value9, kText_skyboxdummy_b);
                        if (strstr2 != 0 && strstr2 - value9 != -1) {
                            value8 = 1;
                            break;
                        }
                        strstr3 = exe::strstr(value9, kText_skyboxdummy_c);
                        if (strstr3 != 0 && strstr3 - value9 != -1) {
                            value8 = 2;
                            break;
                        }
                    }
                }
                value8 = 0;
            } while (false);
            advance(&string2, 40)->construct(pointer<char>(kText_cLuminance));
            element8 = exe::MeshObject_GetElement(geometry, i);
            exe::Material_RegisterFloatParameter(element8->material_20, advance(&string2, 40), at<s32>(&string2, 32) + 48);
            advance(&string2, 40)->destroy();
            advance(&string2, 56)->construct(pointer<char>(kText_cOffset0));
            element2 = exe::MeshObject_GetElement(geometry, i);
            object4 = pointer<Object_20>(value8 * 84 + at<s32>(&string2, 32));
            exe::Material_RegisterFloat4ArrayParameter(element2->material_20, advance(&string2, 56), &object4->field_34, 1);
            advance(&string2, 56)->destroy();
            advance(&string2, 16)->construct(pointer<char>(kText_cOffset1));
            element3 = exe::MeshObject_GetElement(geometry, i);
            exe::Material_RegisterFloat4ArrayParameter(element3->material_20, advance(&string2, 16), &object4->field_44, 1);
            advance(&string2, 16)->destroy();
            advance(&string2, 48)->construct(pointer<char>(kText_cOffset2));
            element5 = exe::MeshObject_GetElement(geometry, i);
            exe::Material_RegisterFloat4ArrayParameter(element5->material_20, advance(&string2, 48), &object4->field_54, 1);
            advance(&string2, 48)->destroy();
            advance(&string2, 64)->construct(pointer<char>(kText_cOffset3));
            element6 = exe::MeshObject_GetElement(geometry, i);
            exe::Material_RegisterFloat4ArrayParameter(element6->material_20, advance(&string2, 64), &object4->field_64, 1);
            advance(&string2, 64)->destroy();
            advance(&string2, 24)->construct(pointer<char>(kText_cTextureSize));
            element7 = exe::MeshObject_GetElement(geometry, i);
            exe::Material_RegisterFloat4ArrayParameter(element7->material_20, advance(&string2, 24), &object4->field_74, 1);
            advance(&string2, 24)->destroy();
            element4 = exe::MeshObject_GetElement(geometry, i);
            exe::Material_SetTextureSlot(element4->material_20, 0, object4->field_84);
            advance(&string2, 8)->destroy();
        }
        ++value7;
        if (value7 >= exe::GeneratedModel_HasGeometry(at<s32>(&string2, 36))) return pointer<SkyBox>(at<s32>(&string2, 32));
        generatedModel = pointer<GeneratedModel>(at<s32>(&string2, 36));
    }
}

// BD2F40
float RandomThreads_DrawUnsignedFraction(RandomThreads* self) {
    auto* state = exe::RandomThreads_GetState(self);
    if (state->guardEnabled != 0 && state->guardAllowed == 0) g_0 = 3;
    const s32 nextU32 = exe::RandomState_NextU32(state);
    float x = float(nextU32);
    if (nextU32 < 0) x += 4.2949673e+09f;
    return x * 2.3283064e-10f;
}

// BE3380
void Profiler_ClearHistory(Profiler* self) {
    std::memset(pointer<void>(self->field_18), 0, u32((g_E15118 * 5 + 250) * 16));
    std::memset(pointer<void>(self->field_1C), 0, u32((g_E15118 * 5 + 250) * 16));
    std::memset(pointer<void>(self->field_20), 0, u32(g_E15118 * 4 + 200));
}

// BE3780
void ProfilerBase_UnwindDestruct(ProfilerBase* self) {
    g_109DB50 = 0;
    self->field_0 = kText_A;
}

// BE37A0
void Profiler_Destruct(Profiler* self) {
    self->field_0 = kTable_Profiler;
    exe::free(self->field_14);
    exe::free(self->field_18);
    exe::free(self->field_1C);
    exe::free(self->field_20);
    exe::free(self->field_24);
    exe::free(self->field_28);
    g_109DB50 = 0;
    self->field_0 = kText_A;
}

// BE45F0
s32 ShaderBinaryCache_ReadStringForward(MemoryStream* self, s32 arg1, s32 arg2) {
    callVirtual(self, 18 /* ReadLengthPrefixedString */, {arg1, arg2});
    return arg1;
}

// BEBF00
RenderEntry* RenderEntry_Initialize(RenderEntry* self) {
    self->field_0 = 0.0f;
    self->field_14 = 0.0f;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_18 = 1.0f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::CausticsTextureSource_SetColor), "auto_render", "CausticsTextureSource_SetColor", GAME_MEMBER(CausticsTextureSource_SetColor)},
    {EXE_ROW(fn::render::CausticsTextureSource_WriteVertexConstants), "auto_render", "CausticsTextureSource_WriteVertexConstants", GAME_MEMBER(CausticsTextureSource_WriteVertexConstants)},
    {EXE_ROW(fn::atmosphere::replaceSkyBox), "auto_render", "Atmosphere_ReplaceSkyBox", GAME_MEMBER(Atmosphere_ReplaceSkyBox)},
    {EXE_ROW(fn::ocean::BSP_SkyBox_SetRotationDegrees), "auto_render", "SkyBox_SetRotationDegrees", GAME_MEMBER(SkyBox_SetRotationDegrees)},
    {EXE_ROW(fn::render::SkyBox_DestructBody), "auto_render", "SkyBox_DestructBody", GAME_MEMBER(SkyBox_DestructBody)},
    {EXE_ROW(fn::ocean::BSP_SkyBox_Construct), "auto_render", "SkyBox_Construct", GAME_MEMBER(SkyBox_Construct)},
    {EXE_ROW(fn::effects::randomFraction), "auto_render", "RandomThreads_DrawUnsignedFraction", GAME_MEMBER(RandomThreads_DrawUnsignedFraction)},
    {EXE_ROW(fn::render::Profiler_ClearHistory), "auto_render", "Profiler_ClearHistory", GAME_MEMBER(Profiler_ClearHistory)},
    {EXE_ROW(fn::render::ProfilerBase_UnwindDestruct), "auto_render", "ProfilerBase_UnwindDestruct", GAME_MEMBER(ProfilerBase_UnwindDestruct)},
    {EXE_ROW(fn::render::Profiler_Destruct), "auto_render", "Profiler_Destruct", GAME_MEMBER(Profiler_Destruct)},
    {EXE_ROW(fn::render::ShaderBinaryCache_ReadStringForward), "auto_render", "ShaderBinaryCache_ReadStringForward", GAME_MEMBER(ShaderBinaryCache_ReadStringForward)},
    {EXE_ROW(fn::render::BSP_RenderEntry_Initialize_00bebf00), "auto_render", "RenderEntry_Initialize", GAME_MEMBER(RenderEntry_Initialize)},
};
extern "C" const x32::Fn k3a_00BBF8A0 = GAME_MEMBER(SkyBox_Construct); extern "C" void k3_00BBF8A0(x32::Cpu& c) { k3a_00BBF8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBF1A0 = GAME_MEMBER(SkyBox_SetRotationDegrees); extern "C" void k3_00BBF1A0(x32::Cpu& c) { k3a_00BBF1A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD2F40 = GAME_MEMBER(RandomThreads_DrawUnsignedFraction); extern "C" void k3_00BD2F40(x32::Cpu& c) { k3a_00BD2F40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
