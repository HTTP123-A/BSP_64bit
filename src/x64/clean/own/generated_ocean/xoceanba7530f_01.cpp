// xoceanba7530f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanba7530f_calls.h"

namespace game::xoceanba7530f {
namespace {
// BA7530
// to polish: 196 places without a name, long
void OceanHeightGenerator_InitializePasses(OceanHeightGenerator* self, s32 arg1, s32 arg2) {
    const s32 allocate2 = addressOf(allocate(36u));
    struct { String part; u8 rest[16]; } string2_{};
    String& string2 = string2_.part;
    string2.length = allocate2;
    String string{};
    s32 construct{};
    u32 value{};
    if (allocate2 == 0) {
        value = 0u;
        construct = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_oceanheightmapscene);
        construct = exe::NativeScene_Construct(allocate2, &string);
        value = 1u;
    }
    self->field_30 = construct;
    if (value & 1) {
        const s32 characters = string.characters.address;
        value &= 0xFFFEu;
        if (characters != 0) {
            void* p = pointer<void>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    const s32 allocateStaticRawSlot = exe::CameraPool_AllocateStaticRawSlot();
    string2.length = allocateStaticRawSlot;
    Camera* construct2{};
    if (allocateStaticRawSlot == 0) {
        construct2 = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, kText_OceanHeigtmapGen);
        value = u16(value | 2);
        construct2 = exe::Camera_Construct(allocateStaticRawSlot, &string);
    }
    self->camera_34.address = addressOf(construct2);
    if (value & 2) {
        const s32 characters2 = string.characters.address;
        value &= 0xFFFDu;
        if (characters2 != 0) {
            void* p2 = pointer<void>(string.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
        }
    }
    exe::Camera_SetClearFlags(self->camera_34, 0);
    exe::Camera_SetRenderModeAndMask(self->camera_34, 0);
    const s32 allocate3 = addressOf(allocate(52u));
    string2.length = allocate3;
    Viewport* construct3{};
    if (allocate3 == 0) {
        construct3 = nullptr;
    }
    else {
        construct3 = exe::Viewport_Construct(allocate3);
    }
    const s32 global_E14454 = g_E14454;
    at<s32>(&string2, 12) = global_E14454 * arg2;
    at<s32>(&string2, 8) = global_E14454 * arg1;
    exe::Viewport_SetDimensions(construct3, advance(&string2, 8));
    exe::Camera_SetViewport(self->camera_34, construct3);
    if (construct3 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&construct3->users}) == 0) {
        callVirtual(construct3, 0 /* InvokeDeletingDestructor */);
    }
    string2.construct(pointer<char>(kText_oceanheightmapgen_mvfm));
    auto* result = callVirtual<Object_6*>(g_F8D394.get(), 14, {&string2});
    string2.destroy();
    auto* result2 = callVirtual<Object_7*>(g_F8D394.get(), 23, {4, 1, result});
    letGo(result);
    auto* result3 = callVirtual<Object_8*>(result2, 4, {0, 0, 0});
    at<float>(&string2, 8) = -1.0f;
    result3->field_0 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = -1.0f;
    result3->field_4 = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    result3->field_8 = at<s32>(&string2, 16);
    at<float>(&string2, 20) = 1.0f;
    result3->field_C = at<s32>(&string2, 20);
    at<float>(&string2, 8) = -1.0f;
    result3->field_18 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = 1.0f;
    result3->field_1C = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    result3->field_20 = at<s32>(&string2, 16);
    at<float>(&string2, 20) = 1.0f;
    result3->field_24 = at<s32>(&string2, 20);
    at<float>(&string2, 8) = 1.0f;
    result3->field_30 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = -1.0f;
    result3->field_34 = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    result3->field_38 = at<s32>(&string2, 16);
    at<float>(&string2, 20) = 1.0f;
    result3->field_3C = at<s32>(&string2, 20);
    at<float>(&string2, 8) = 1.0f;
    result3->field_48 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = 1.0f;
    result3->field_4C = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    at<float>(&string2, 20) = 1.0f;
    const s32 value2 = at<s32>(&string2, 20);
    result3->field_50 = at<s32>(&string2, 16);
    result3->field_54 = value2;
    result3->field_10 = 0.0f;
    result3->field_14 = 1.0f;
    result3->field_28 = 0.0f;
    result3->field_2C = 0.0f;
    result3->field_40 = 1.0f;
    result3->field_44 = 1.0f;
    result3->field_58 = 1.0f;
    result3->field_5C = 0.0f;
    callVirtual(result2, 5);
    const s32 allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    string2.length = allocationContextEntry;
    Geometry* construct4{};
    if (allocationContextEntry == 0) {
        construct4 = nullptr;
    }
    else {
        construct4 = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::Geometry_SetVertexStream(construct4, 0, result2);
    letGo(result2);
    string2.construct(pointer<char>(kText_oceanheightmapgen_mshd));
    auto* forEffectName = exe::Material_CreateForEffectName(&string2);
    const s32 characters3 = string2.characters.address;
    self->material_3C.address = addressOf(forEffectName);
    if (characters3 != 0) {
        void* p3 = pointer<void>(string2.length + 1);
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, p3, 1);
    }
    exe::Material_SetParameterOwner(self->material_3C, self, 0);
    string2.construct(pointer<char>(kText_cCorner0));
    exe::Material_RegisterFloat4ArrayParameter(self->material_3C, &string2, as<Object_2>(self->items_C0), 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_cCorner1));
    exe::Material_RegisterFloat4ArrayParameter(self->material_3C, &string2, as<Object_2>(self->items_D0), 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_cCorner2));
    exe::Material_RegisterFloat4ArrayParameter(self->material_3C, &string2, as<Object_2>(self->items_E0), 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_cCorner3));
    exe::Material_RegisterFloat4ArrayParameter(self->material_3C, &string2, as<Object_2>(self->items_F0), 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_cLayerScale));
    exe::Material_RegisterFloatParameter(self->material_3C, &string2, &self->field_9C);
    string2.destroy();
    string2.construct(pointer<char>(kText_cWaveScale));
    exe::Material_RegisterFloat3Parameter(self->material_3C, &string2, &self->field_100);
    string2.destroy();
    string2.construct(pointer<char>(kText_cEyePos));
    exe::Material_RegisterFloat3Parameter(self->material_3C, &string2, &self->field_10C);
    string2.destroy();
    auto* create = exe::DrawSection_Create();
    create->primitiveType = 5;
    create->threshold = 0;
    create->adoptedSubstreams = 4;
    create->actualFileTypeIds0109db58 = 0;
    create->depth = 2;
    exe::DrawSection_SetMaterial(create, self->material_3C);
    exe::DrawSection_RebuildVertexLayout(create, construct4);
    exe::Geometry_AppendDrawSection(construct4, create);
    const s32 allocateCanonicalSlot = exe::NativeModelPool_AllocateCanonicalSlot();
    string2.length = allocateCanonicalSlot;
    GeneratedModel* construct5{};
    if (allocateCanonicalSlot == 0) {
        construct5 = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, kText_OceanHeightmapgen);
        value = u16(value | 4);
        construct5 = exe::GeneratedModel_Construct(allocateCanonicalSlot, &string);
    }
    self->waveScale100.address = addressOf(construct5);
    if (value & 4) {
        const s32 characters4 = string.characters.address;
        value &= 0xFFFBu;
        if (characters4 != 0) {
            void* p4 = pointer<void>(string.length + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(characters4);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters4, p4, 1);
        }
    }
    const s32 setGeometry = exe::GeneratedModel_SetGeometry(self->waveScale100, 0, construct4, -1.0f, -1.0f);
    exe::Node_PropagateRootRegistration(self->waveScale100, setGeometry, self->field_30);
    letGo(create);
    letGo(construct4);
    const s32 allocate4 = addressOf(allocate(36u));
    string2.length = allocate4;
    s32 construct6{};
    if (allocate4 == 0) {
        construct6 = 0;
    }
    else {
        exe::NativeString_Assign(&string, kText_oceannormalgenscene);
        value = u16(value | 8);
        construct6 = exe::NativeScene_Construct(allocate4, &string);
    }
    self->currentIndex84 = construct6;
    if (value & 8) {
        const s32 characters5 = string.characters.address;
        value &= 0xFFF7u;
        if (characters5 != 0) {
            void* p5 = pointer<void>(string.length + 1);
            auto* singleton5 = exe::SizedStoragePool_GetSingleton(characters5);
            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters5, p5, 1);
        }
    }
    const s32 allocateStaticRawSlot2 = exe::CameraPool_AllocateStaticRawSlot();
    string2.length = allocateStaticRawSlot2;
    Camera* construct7{};
    if (allocateStaticRawSlot2 == 0) {
        construct7 = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, kText_OceanNormalgenCamera);
        value = u16(value | 0x10u);
        construct7 = exe::Camera_Construct(allocateStaticRawSlot2, &string);
    }
    self->camera_24.address = addressOf(construct7);
    if (value & 0x10u) {
        const s32 characters6 = string.characters.address;
        value &= 0xFFEFu;
        if (characters6 != 0) {
            void* p6 = pointer<void>(string.length + 1);
            auto* singleton6 = exe::SizedStoragePool_GetSingleton(characters6);
            exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters6, p6, 1);
        }
    }
    exe::Camera_SetClearFlags(self->camera_24, 7);
    const s32 allocate5 = addressOf(allocate(52u));
    string2.length = allocate5;
    Viewport* construct8{};
    if (allocate5 == 0) {
        construct8 = nullptr;
    }
    else {
        construct8 = exe::Viewport_Construct(allocate5);
    }
    const s32 global_E144542 = g_E14454;
    at<s32>(&string2, 8) = global_E144542 * arg1;
    at<s32>(&string2, 12) = global_E144542 * arg2;
    exe::Viewport_SetDimensions(construct8, advance(&string2, 8));
    exe::Camera_SetViewport(self->camera_24, construct8);
    if (construct8 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&construct8->users}) == 0) {
        callVirtual(construct8, 0 /* InvokeDeletingDestructor */);
    }
    string2.construct(pointer<char>(kText_oceannormalmapgen_mvfm));
    auto* result4 = callVirtual<Object_13*>(g_F8D394.get(), 14, {&string2});
    string2.destroy();
    auto* result5 = callVirtual<Object_7*>(g_F8D394.get(), 23, {4, 1, result4});
    letGo(result4);
    auto* result6 = callVirtual<Object_14*>(result5, 4, {0, 0, 0});
    const s32 global_E144543 = g_E14454;
    const s32 value3 = global_E144543 * arg1;
    string2.length = value3;
    float x = float(string2.length);
    if (value3 < 0) x += 4.2949673e+09f;
    const s32 value4 = global_E144543 * arg2;
    string.length = value4;
    string2.length = bitsOf(1.0f / x);
    float x2 = float(string.length);
    if (value4 < 0) x2 += 4.2949673e+09f;
    at<float>(&string2, 8) = -1.0f;
    const s32 value5 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = -1.0f;
    const s32 value6 = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    at<float>(&string2, 20) = 1.0f;
    string2.characters.address = bitsOf(1.0f);
    at<float>(&string2, 8) = -1.0f;
    at<float>(&string2, 12) = 1.0f;
    string.length = bitsOf(1.0f / x2);
    const float length2 = floatOf(string2.length);
    self->field_B8 = length2;
    const float length3 = floatOf(string.length);
    string2.length = bitsOf(0.0f);
    self->field_BC = length3;
    result6->field_0 = value5;
    const s32 value7 = at<s32>(&string2, 16);
    result6->field_4 = value6;
    const s32 value8 = at<s32>(&string2, 20);
    result6->field_8 = value7;
    result6->field_10 = string2.length;
    result6->field_C = value8;
    const float x3 = 0.0f - length2;
    result6->field_14 = string2.characters.address;
    string2.length = bitsOf(x3);
    result6->field_18 = string2.length;
    string2.characters.address = bitsOf(1.0f);
    result6->field_1C = string2.characters.address;
    string.length = bitsOf(length2 + 0.0f);
    string2.characters.address = bitsOf(1.0f);
    const s32 characters7 = string2.characters.address;
    string2.length = string.length;
    result6->field_20 = string2.length;
    result6->field_24 = characters7;
    at<float>(&string2, 16) = 0.5f;
    at<float>(&string2, 20) = 1.0f;
    string2.length = bitsOf(1.0f - length3);
    const float length4 = floatOf(string2.length);
    string2.length = bitsOf(0.0f);
    const s32 length5 = string2.length;
    string2.characters.address = bitsOf(length4);
    const s32 characters8 = string2.characters.address;
    string2.length = bitsOf(length3 + 1.0f);
    const float length6 = floatOf(string2.length);
    result6->field_28 = length5;
    string2.length = bitsOf(0.0f);
    const s32 length7 = string2.length;
    result6->field_2C = characters8;
    string2.characters.address = bitsOf(length6);
    const s32 characters9 = string2.characters.address;
    result6->field_30 = length7;
    result6->field_38 = at<s32>(&string2, 8);
    const s32 value9 = at<s32>(&string2, 16);
    result6->field_34 = characters9;
    result6->field_3C = at<s32>(&string2, 12);
    result6->field_40 = value9;
    result6->field_44 = at<s32>(&string2, 20);
    string2.length = bitsOf(0.0f);
    result6->field_48 = string2.length;
    string2.length = bitsOf(x3);
    const float length8 = floatOf(string.length);
    result6->field_50 = string2.length;
    string2.characters.address = bitsOf(0.0f);
    result6->field_4C = string2.characters.address;
    string2.length = bitsOf(length8);
    const s32 length9 = string2.length;
    string2.length = bitsOf(0.0f - length3);
    const float length10 = floatOf(string2.length);
    result6->field_58 = length9;
    string2.characters.address = bitsOf(0.0f);
    result6->field_54 = string2.characters.address;
    string2.characters.address = bitsOf(0.0f);
    result6->field_5C = string2.characters.address;
    string2.length = bitsOf(0.0f);
    const s32 length11 = string2.length;
    string2.length = bitsOf(length3 + 0.0f);
    const float length12 = floatOf(string2.length);
    result6->field_60 = length11;
    string2.characters.address = bitsOf(length10);
    result6->field_64 = string2.characters.address;
    string.length = bitsOf(0.0f);
    result6->field_68 = string.length;
    string.characters.address = bitsOf(length12);
    result6->field_6C = string.characters.address;
    at<float>(&string2, 8) = 1.0f;
    result6->field_70 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = -1.0f;
    result6->field_74 = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    result6->field_78 = at<s32>(&string2, 16);
    string.length = bitsOf(1.0f);
    const s32 length13 = string.length;
    string.length = bitsOf(1.0f - length2);
    at<float>(&string2, 20) = 1.0f;
    const s32 length14 = string.length;
    result6->field_7C = at<s32>(&string2, 20);
    result6->field_80 = length13;
    string.characters.address = bitsOf(1.0f);
    const float x4 = 1.0f + length2;
    result6->field_84 = string.characters.address;
    at<float>(&string2, 8) = x4;
    result6->field_88 = length14;
    const s32 value10 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = 1.0f;
    result6->field_8C = 0x3f800000;
    const s32 value11 = at<s32>(&string2, 12);
    result6->field_90 = value10;
    at<float>(&string2, 8) = 1.0f;
    const s32 value12 = at<s32>(&string2, 8);
    result6->field_94 = value11;
    at<float>(&string2, 12) = length4;
    const s32 value13 = at<s32>(&string2, 12);
    const float length15 = floatOf(string.length);
    result6->field_98 = value12;
    result6->field_9C = value13;
    at<float>(&string2, 8) = 1.0f;
    result6->field_A0 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = length6;
    result6->field_A4 = at<s32>(&string2, 12);
    at<float>(&string2, 8) = 1.0f;
    result6->field_A8 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = 1.0f;
    result6->field_AC = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    result6->field_B0 = at<s32>(&string2, 16);
    at<float>(&string2, 20) = 1.0f;
    result6->field_B4 = at<s32>(&string2, 20);
    at<float>(&string2, 12) = 0.0f;
    result6->field_BC = at<s32>(&string2, 12);
    at<float>(&string2, 8) = 1.0f;
    result6->field_B8 = at<s32>(&string2, 8);
    at<float>(&string2, 8) = length15;
    at<float>(&string2, 12) = 0.0f;
    const s32 value14 = at<s32>(&string2, 12);
    result6->field_C0 = at<s32>(&string2, 8);
    result6->field_C4 = value14;
    at<float>(&string2, 12) = 0.0f;
    const s32 value15 = at<s32>(&string2, 12);
    at<float>(&string2, 8) = x4;
    result6->field_C8 = at<s32>(&string2, 8);
    result6->field_CC = value15;
    at<float>(&string2, 8) = 1.0f;
    at<float>(&string2, 12) = length10;
    const s32 value16 = at<s32>(&string2, 12);
    result6->field_D0 = at<s32>(&string2, 8);
    result6->field_D4 = value16;
    at<float>(&string2, 8) = 1.0f;
    at<float>(&string2, 12) = length12;
    const s32 value17 = at<s32>(&string2, 12);
    result6->field_D8 = at<s32>(&string2, 8);
    result6->field_DC = value17;
    callVirtual(result5, 5);
    const s32 allocationContextEntry2 = exe::MeshObject_AllocationContextEntry();
    string2.length = allocationContextEntry2;
    Geometry* construct9{};
    if (allocationContextEntry2 == 0) {
        construct9 = nullptr;
    }
    else {
        construct9 = exe::MeshObject_Construct(allocationContextEntry2);
    }
    exe::Geometry_SetVertexStream(construct9, 0, result5);
    letGo(result5);
    string2.construct(pointer<char>(kText_oceannormalgen_mshd));
    auto* forEffectName2 = exe::Material_CreateForEffectName(&string2);
    const s32 characters10 = string2.characters.address;
    self->material_28.address = addressOf(forEffectName2);
    if (characters10 != 0) {
        void* p7 = pointer<void>(string2.length + 1);
        auto* singleton7 = exe::SizedStoragePool_GetSingleton(characters10);
        exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters10, p7, 1);
    }
    exe::Material_SetParameterOwner(self->material_28, self, 0);
    Object_2* object = pointer<Object_2>(self->field_88 + 308);
    string2.construct(pointer<char>(kText_cCorner0));
    exe::Material_RegisterFloat4ArrayParameter(self->material_28, &string2, object, 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_cCorner1));
    exe::Material_RegisterFloat4ArrayParameter(self->material_28, &string2, advance(object, 16), 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_cCorner2));
    exe::Material_RegisterFloat4ArrayParameter(self->material_28, &string2, advance(object, 32), 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_cCorner3));
    exe::Material_RegisterFloat4ArrayParameter(self->material_28, &string2, advance(object, 48), 1);
    string2.destroy();
    string2.construct(pointer<char>(kText_cInvMapSize));
    exe::Material_RegisterFloat2Parameter(self->material_28, &string2, &self->field_B8);
    string2.destroy();
    auto* create2 = exe::DrawSection_Create();
    create2->primitiveType = 5;
    create2->threshold = 0;
    create2->adoptedSubstreams = 4;
    create2->actualFileTypeIds0109db58 = 0;
    create2->depth = 2;
    exe::DrawSection_SetMaterial(create2, self->material_28);
    exe::DrawSection_RebuildVertexLayout(create2, construct9);
    exe::Geometry_AppendDrawSection(construct9, create2);
    const s32 allocateCanonicalSlot2 = exe::NativeModelPool_AllocateCanonicalSlot();
    string2.length = allocateCanonicalSlot2;
    GeneratedModel* construct10{};
    if (allocateCanonicalSlot2 == 0) {
        construct10 = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string2, 8), kText_OceanNormalGen);
        value = u16(value | 0x20u);
        construct10 = exe::GeneratedModel_Construct(allocateCanonicalSlot2, advance(&string2, 8));
    }
    self->tapWeightsA0.address = addressOf(construct10);
    if (value & 0x20u) {
        const s32 value18 = at<s32>(&string2, 12);
        value &= 0xFFDFu;
        if (value18 != 0) {
            void* p8 = pointer<void>(at<s32>(&string2, 8) + 1);
            auto* singleton8 = exe::SizedStoragePool_GetSingleton(value18);
            exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, value18, p8, 1);
        }
    }
    const s32 setGeometry2 = exe::GeneratedModel_SetGeometry(self->tapWeightsA0, 0, construct9, -1.0f, -1.0f);
    exe::Node_PropagateRootRegistration(self->tapWeightsA0, setGeometry2, self->currentIndex84);
    letGo(create2);
    letGo(construct9);
    const s32 allocate6 = addressOf(allocate(36u));
    string2.length = allocate6;
    s32 construct11{};
    if (allocate6 == 0) {
        construct11 = 0;
    }
    else {
        exe::NativeString_Assign(advance(&string2, 8), kText_oceanHeightScalescene);
        value = u16(value | 0x40u);
        construct11 = exe::NativeScene_Construct(allocate6, advance(&string2, 8));
    }
    self->field_4C = construct11;
    if (value & 0x40u) {
        const s32 value19 = at<s32>(&string2, 12);
        value &= 0xFFBFu;
        if (value19 != 0) {
            void* p9 = pointer<void>(at<s32>(&string2, 8) + 1);
            auto* singleton9 = exe::SizedStoragePool_GetSingleton(value19);
            exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, value19, p9, 1);
        }
    }
    const s32 allocateStaticRawSlot3 = exe::CameraPool_AllocateStaticRawSlot();
    string2.length = allocateStaticRawSlot3;
    Camera* construct12{};
    if (allocateStaticRawSlot3 == 0) {
        construct12 = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string2, 8), kText_OceanHeightScaleCam);
        value = u16(value | 0x80u);
        construct12 = exe::Camera_Construct(allocateStaticRawSlot3, advance(&string2, 8));
    }
    self->camera_54.address = addressOf(construct12);
    if (value & 0x80u) {
        const s32 value20 = at<s32>(&string2, 12);
        value &= 0xFF7Fu;
        if (value20 != 0) {
            void* p10 = pointer<void>(at<s32>(&string2, 8) + 1);
            auto* singleton10 = exe::SizedStoragePool_GetSingleton(value20);
            exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, value20, p10, 1);
        }
    }
    exe::Camera_SetClearFlags(self->camera_54, 0);
    const s32 allocate7 = addressOf(allocate(52u));
    string2.length = allocate7;
    Viewport* construct13{};
    if (allocate7 == 0) {
        construct13 = nullptr;
    }
    else {
        construct13 = exe::Viewport_Construct(allocate7);
    }
    at<s32>(&string2, 12) = arg2;
    at<s32>(&string2, 8) = arg1;
    exe::Viewport_SetDimensions(construct13, advance(&string2, 8));
    exe::Camera_SetViewport(self->camera_54, construct13);
    if (construct13 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&construct13->users}) == 0) {
        callVirtual(construct13, 0 /* InvokeDeletingDestructor */);
    }
    string2.construct(pointer<char>(kText_oceanheightmapgen_mvfm));
    auto* result7 = callVirtual<Object_15*>(g_F8D394.get(), 14, {&string2});
    string2.destroy();
    auto* result8 = callVirtual<Object_7*>(g_F8D394.get(), 23, {4, 1, result7});
    letGo(result7);
    auto* result9 = callVirtual<Object_16*>(result8, 4, {0, 0, 0});
    at<float>(&string2, 8) = -1.0f;
    result9->field_0 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = -1.0f;
    result9->field_4 = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    result9->field_8 = at<s32>(&string2, 16);
    at<float>(&string2, 20) = 1.0f;
    result9->field_C = at<s32>(&string2, 20);
    at<float>(&string2, 8) = -1.0f;
    result9->field_18 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = 1.0f;
    result9->field_1C = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    result9->field_20 = at<s32>(&string2, 16);
    at<float>(&string2, 20) = 1.0f;
    result9->field_24 = at<s32>(&string2, 20);
    at<float>(&string2, 8) = 1.0f;
    result9->field_30 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = -1.0f;
    result9->field_34 = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    result9->field_38 = at<s32>(&string2, 16);
    at<float>(&string2, 20) = 1.0f;
    result9->field_3C = at<s32>(&string2, 20);
    at<float>(&string2, 8) = 1.0f;
    result9->field_48 = at<s32>(&string2, 8);
    at<float>(&string2, 12) = 1.0f;
    result9->field_4C = at<s32>(&string2, 12);
    at<float>(&string2, 16) = 0.5f;
    at<float>(&string2, 20) = 1.0f;
    const s32 value21 = at<s32>(&string2, 20);
    result9->field_50 = at<s32>(&string2, 16);
    result9->field_54 = value21;
    result9->field_10 = 0.0f;
    result9->field_14 = 1.0f;
    result9->field_28 = 0.0f;
    result9->field_2C = 0.0f;
    result9->field_40 = 1.0f;
    result9->field_44 = 1.0f;
    result9->field_58 = 1.0f;
    result9->field_5C = 0.0f;
    callVirtual(result8, 5);
    const s32 allocationContextEntry3 = exe::MeshObject_AllocationContextEntry();
    Geometry* construct14{};
    if (allocationContextEntry3 == 0) {
        construct14 = nullptr;
    }
    else {
        construct14 = exe::MeshObject_Construct(allocationContextEntry3);
    }
    exe::Geometry_SetVertexStream(construct14, 0, result8);
    letGo(result8);
    string2.construct(pointer<char>(kText_oceanheightscale_mshd));
    auto* forEffectName3 = exe::Material_CreateForEffectName(&string2);
    const s32 characters11 = string2.characters.address;
    self->material_58.address = addressOf(forEffectName3);
    if (characters11 != 0) {
        void* p11 = pointer<void>(string2.length + 1);
        auto* singleton11 = exe::SizedStoragePool_GetSingleton(characters11);
        exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters11, p11, 1);
    }
    exe::Material_SetParameterOwner(self->material_58, self, 0);
    auto* create3 = exe::DrawSection_Create();
    create3->primitiveType = 5;
    create3->threshold = 0;
    create3->adoptedSubstreams = 4;
    create3->actualFileTypeIds0109db58 = 0;
    create3->depth = 2;
    exe::DrawSection_SetMaterial(create3, self->material_58);
    exe::DrawSection_RebuildVertexLayout(create3, construct14);
    exe::Geometry_AppendDrawSection(construct14, create3);
    GeneratedModel* allocateCanonicalSlot3 = pointer<GeneratedModel>(exe::NativeModelPool_AllocateCanonicalSlot());
    GeneratedModel* construct15{};
    if (!allocateCanonicalSlot3) {
        construct15 = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string2, 8), kText_OceanHeightScale);
        value = u16(value | 0x100u);
        construct15 = exe::GeneratedModel_Construct(allocateCanonicalSlot3, advance(&string2, 8));
    }
    self->generatedModel_50.address = addressOf(construct15);
    if (value & 0x100u) {
        const s32 value22 = at<s32>(&string2, 12);
        value &= 0xFEFFu;
        if (value22 != 0) {
            void* p12 = pointer<void>(at<s32>(&string2, 8) + 1);
            auto* singleton12 = exe::SizedStoragePool_GetSingleton(value22);
            exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, value22, p12, 1);
        }
    }
    const s32 setGeometry3 = exe::GeneratedModel_SetGeometry(self->generatedModel_50, 0, construct14, -1.0f, -1.0f);
    exe::Node_PropagateRootRegistration(self->generatedModel_50, setGeometry3, self->field_4C);
    letGo(create3);
    letGo(construct14);
    const s32 allocate8 = addressOf(allocate(36u));
    s32 construct16{};
    if (allocate8 == 0) {
        construct16 = 0;
    }
    else {
        exe::NativeString_Assign(advance(&string2, 8), kText_wave_damp_scene);
        value = u16(value | 0x200u);
        construct16 = exe::NativeScene_Construct(allocate8, advance(&string2, 8));
    }
    self->field_8 = construct16;
    if (value & 0x200u) {
        const s32 value23 = at<s32>(&string2, 12);
        value &= 0xFDFFu;
        if (value23 != 0) {
            void* p13 = pointer<void>(at<s32>(&string2, 8) + 1);
            auto* singleton13 = exe::SizedStoragePool_GetSingleton(value23);
            exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, value23, p13, 1);
        }
    }
    const s32 allocateStaticRawSlot4 = exe::CameraPool_AllocateStaticRawSlot();
    Camera* construct17{};
    if (allocateStaticRawSlot4 == 0) {
        construct17 = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string2, 8), kText_wave_damp_camera);
        value = u16(value | 0x400u);
        construct17 = exe::Camera_Construct(allocateStaticRawSlot4, advance(&string2, 8));
    }
    self->camera_C.address = addressOf(construct17);
    if (value & 0x400u) advance(&string2, 8)->destroy();
    const s32 value24 = (((((((allocateStaticRawSlot4 & 0xFF00FFFFu) | 0xFF0000u) & 0xFFFF00FFu) | 0xFF00u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu) | 0xFF000000u;
    exe::Camera_SetClearColorWord(self->camera_C, value24);
    exe::Camera_SetClearFlags(self->camera_C, 1);
    auto* allocate9 = as<Viewport>(allocate(52u));
    Viewport* construct18{};
    if (!allocate9) {
        construct18 = nullptr;
    }
    else {
        construct18 = exe::Viewport_Construct(allocate9);
    }
    at<s32>(&string2, 8) = 128;
    at<s32>(&string2, 12) = 128;
    exe::Viewport_SetDimensions(construct18, advance(&string2, 8));
    exe::Camera_SetViewport(self->camera_C, construct18);
    auto* allocate10 = as<FrameTargets>(allocate(64u));
    FrameTargets* construct19{};
    if (!allocate10) {
        construct19 = nullptr;
    }
    else {
        construct19 = exe::FrameTargets_Construct(allocate10);
    }
    self->writeIndex80.address = addressOf(construct19);
    exe::FrameTargets_SetColorSurface(construct19, 0, self->field_14);
    if (construct18 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&construct18->users}) == 0) {
        callVirtual(construct18, 0 /* InvokeDeletingDestructor */);
    }
    self->field_80 = 0;
    self->field_84 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::fillPasses), "auto_ocean", "OceanHeightGenerator_InitializePasses", GAME_MEMBER(OceanHeightGenerator_InitializePasses)},
};
const bool installed = install(rows);
}  // namespace
}
