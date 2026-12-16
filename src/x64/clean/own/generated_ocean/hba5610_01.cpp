// by hand: fix_network, 15.12.2026; the judge: weak
#include "hba5610_calls.h"

namespace game::hba5610 {
namespace {
// BA5610
// to polish: 33 places without a name, block left with break, long
void OceanWaveField_InitializeRenderResources(OceanWaveField* self) {
    if (self->disabled == 0) {
        self->field_FC = 32;
        self->field_100 = 64;
    }
    else {
        self->field_FC = 32;
        self->field_100 = 32;
    }
    struct { String part; u8 rest[104]; } string_{};
    String& string = string_.part;
    do {
        const s32 value_100 = self->field_100;
        at<float>(&string, 8) = 1e+01f;
        at<float>(&string, 12) = 7e+01f;
        at<float>(&string, 16) = 2.5e+02f;
        at<float>(&string, 20) = 3e+02f;
        self->field_2BC = exe::OceanHeightGenerator_Create(self, 32, value_100, advance(&string, 8));
        char* characters{};
        char* p{};
        char* characters2{};
        if (self->disabled == 0) {
            if (self->field_10 == 0) {
                exe::NativeString_Assign(&string, kText_ocean_mshd);
            }
            else {
                exe::NativeString_Assign(&string, kText_ocean_vertexsampler_mshd);
            }
            self->material_12C.address = addressOf(exe::Material_CreateForEffectName(&string));
            characters2 = string.characters.get();
            if (!characters2) break;
            characters = pointer<char>(string.length + 1);
            p = characters;
        }
        else {
            exe::NativeString_Assign(&string, kText_ocean_simple_mshd);
            auto* forEffectName = exe::Material_CreateForEffectName(&string);
            characters = string.characters.get();
            self->material_12C.address = addressOf(forEffectName);
            if (!characters) break;
            p = pointer<char>(string.length + 1);
            characters2 = characters;
        }
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters2, p, 1);
    } while (false);
    exe::Material_SetParameterOwner(self->material_12C, &self->field_4, 0);
    exe::function_B17350(self->material_12C, kFunction_BA5000);
    string.construct(pointer<char>(kText_cFrustumCorners));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_62C, 4);
    string.destroy();
    string.construct(pointer<char>(kText_cNormalMapScales));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_44, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cNormalMapOffset0));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_6C, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cNormalMapOffset1));
    exe::Material_RegisterFloat2Parameter(self->material_12C, &string, &self->field_7C);
    string.destroy();
    string.construct(pointer<char>(kText_cCorner0));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_134, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cCorner1));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_144, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cCorner2));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_154, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cCorner3));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_164, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cRefractionMat));
    exe::Material_RegisterMatrixParameter(self->material_12C, &string, &self->field_50C);
    string.destroy();
    string.construct(pointer<char>(kText_cReflectionMat));
    exe::Material_RegisterMatrixParameter(self->material_12C, &string, &self->field_54C);
    string.destroy();
    string.construct(pointer<char>(kText_cLerpFactor));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_58C, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cSkyReflectionData));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_350, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cLocalReflectionTintColor));
    exe::Material_RegisterFloat4Parameter(self->material_12C, &string, &self->field_36C);
    string.destroy();
    string.construct(pointer<char>(kText_cReflectionTintColor));
    exe::Material_RegisterFloat4Parameter(self->material_12C, &string, &self->field_37C);
    string.destroy();
    string.construct(pointer<char>(kText_cRefractionTintColor));
    exe::Material_RegisterFloat4Parameter(self->material_12C, &string, &self->field_38C);
    string.destroy();
    string.construct(pointer<char>(kText_cUnderWaterColor));
    exe::Material_RegisterFloat4Parameter(self->material_12C, &string, &self->field_3AC);
    string.destroy();
    string.construct(pointer<char>(kText_cFresnelParams));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_5C0, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cSzorzok));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_34, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cDepthSampleOffsets));
    exe::Material_RegisterFloat4ArrayParameter(self->material_12C, &string, &self->field_2C0, 9);
    string.destroy();
    string.construct(pointer<char>(kText_cSprayTint));
    void* p2 = &self->field_3DC;
    exe::Material_RegisterFloat4Parameter(self->material_12C, &string, p2);
    string.destroy();
    string.construct(pointer<char>(kText_cFunnyMatrix));
    exe::Material_RegisterMatrixParameter(self->material_12C, &string, &self->field_234);
    string.destroy();
    do {
        exe::Material_SetTextureSlot(self->material_12C, 0, self->field_E4);
        char* characters3{};
        char* characters4{};
        char* p3{};
        if (self->field_10 == 0) {
            exe::NativeString_Assign(&string, kText_oceanunderwater_mshd);
            self->material_130.address = addressOf(exe::Material_CreateForEffectName(&string));
            characters3 = string.characters.get();
            if (!characters3) break;
            characters4 = pointer<char>(string.length + 1);
            p3 = characters4;
        }
        else {
            exe::NativeString_Assign(&string, kText_oceanunderwater_vertexsampler_mshd);
            auto* forEffectName2 = exe::Material_CreateForEffectName(&string);
            characters4 = string.characters.get();
            self->material_130.address = addressOf(forEffectName2);
            if (!characters4) break;
            p3 = pointer<char>(string.length + 1);
            characters3 = characters4;
        }
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters4), characters3, p3, 1);
    } while (false);
    exe::Material_SetParameterOwner(self->material_130, &self->field_4, 0);
    exe::function_B17350(self->material_130, kFunction_BA5000);
    string.construct(pointer<char>(kText_cNormalMapScales));
    exe::Material_RegisterFloat4ArrayParameter(self->material_130, &string, &self->field_44, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cNormalMapOffset0));
    exe::Material_RegisterFloat4ArrayParameter(self->material_130, &string, &self->field_6C, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cNormalMapOffset1));
    exe::Material_RegisterFloat2Parameter(self->material_130, &string, &self->field_7C);
    string.destroy();
    string.construct(pointer<char>(kText_cCorner0));
    exe::Material_RegisterFloat4ArrayParameter(self->material_130, &string, &self->field_134, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cCorner1));
    exe::Material_RegisterFloat4ArrayParameter(self->material_130, &string, &self->field_144, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cCorner2));
    exe::Material_RegisterFloat4ArrayParameter(self->material_130, &string, &self->field_154, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cCorner3));
    exe::Material_RegisterFloat4ArrayParameter(self->material_130, &string, &self->field_164, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cRefractionMat));
    exe::Material_RegisterMatrixParameter(self->material_130, &string, &self->field_50C);
    string.destroy();
    string.construct(pointer<char>(kText_cReflectionMat));
    exe::Material_RegisterMatrixParameter(self->material_130, &string, &self->field_54C);
    string.destroy();
    string.construct(pointer<char>(kText_cUWRefractionTintColor));
    exe::Material_RegisterFloat4Parameter(self->material_130, &string, &self->field_39C);
    string.destroy();
    string.construct(pointer<char>(kText_cUWGlow));
    exe::Material_RegisterFloat3Parameter(self->material_130, &string, &self->field_360);
    string.destroy();
    string.construct(pointer<char>(kText_cFresnelParams));
    exe::Material_RegisterFloat4ArrayParameter(self->material_130, &string, &self->field_5C0, 1);
    string.destroy();
    string.construct(pointer<char>(kText_cSprayTint));
    exe::Material_RegisterFloat4Parameter(self->material_130, &string, p2);
    string.destroy();
    if (!exe::TaggedLeaf_ReadByte0010(self)) {
        exe::NativeString_Assign(&string, kText_projocean_mvfm);
        auto* result = callVirtual<Object_5*>(g_F8D394.get(), 14, {&string});
        string.destroy();
        exe::NativeString_Assign(advance(&string, 8), kText_oceanheightmap_mvfm);
        auto* result2 = callVirtual<Object_6*>(g_F8D394.get(), 14, {advance(&string, 8)});
        advance(&string, 8)->destroy();
        at<s32>(&string, 24) = addressOf(result);
        at<s32>(&string, 28) = addressOf(result2);
        at<s32>(&string, 40) = 2;
        self->field_128 = callVirtual<s32>(g_F8D394.get(), 16, {advance(&string, 24)});
        letGo(result);
        letGo(result2);
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_projocean_mvfm);
        self->field_128 = callVirtual<s32>(g_F8D394.get(), 13, {advance(&string, 8)});
        advance(&string, 8)->destroy();
    }
    auto* generatedModel_11C = self->generatedModel_11C.get();
    at<float>(&string, 44) = 1.0f;
    at<float>(&string, 48) = 0.0f;
    at<float>(&string, 52) = 0.0f;
    at<float>(&string, 56) = 0.0f;
    at<float>(&string, 60) = 0.0f;
    at<float>(&string, 64) = 1.0f;
    at<float>(&string, 68) = 0.0f;
    at<float>(&string, 72) = 0.0f;
    at<float>(&string, 76) = 0.0f;
    at<float>(&string, 80) = 0.0f;
    at<float>(&string, 84) = 1.0f;
    at<float>(&string, 88) = 0.0f;
    at<float>(&string, 92) = 0.0f;
    at<float>(&string, 96) = 0.0f;
    at<float>(&string, 100) = 0.0f;
    at<float>(&string, 104) = 1.0f;
    callVirtual(generatedModel_11C, 14 /* SetLocalMatrix */, {advance(&string, 44)});
    auto* allocationContextEntry = exe::MeshObject_AllocationContextEntry();
    string.length = addressOf(allocationContextEntry);
    Object_9* construct{};
    if (!allocationContextEntry) {
        construct = nullptr;
    }
    else {
        construct = exe::MeshObject_Construct(allocationContextEntry);
    }
    exe::GeneratedModel_SetGeometry(self->generatedModel_11C, 0, construct, -1.0f, -1.0f);
    if (construct && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(construct, 4)}) == 0) callVirtual(construct, 0);
    exe::OceanWaveField_BuildProjectedGridMesh(self);
    auto* object_10 = g_F8D394.get();
    u32 value = 64u;
    s32 value2 = 0;
    do {
        value = value >> 1;
        ++value2;
    } while (value != 0u);
    self->field_274 = callVirtual<s32>(object_10, 34, {64, 64, value2, 113, 1});
    auto* object_102 = g_F8D394.get();
    u32 value3 = 64u;
    s32 value4 = 0;
    do {
        value3 = value3 >> 1;
        ++value4;
    } while (value3 != 0u);
    self->field_278 = callVirtual<s32>(object_102, 34, {64, 64, value4, 113, 1});
    auto* oceanVector12 = &self->field_2B0;
    exe::OceanVector12_Resize(oceanVector12, exe::NativeTaggedB3_read_dword_14(self->field_274));
    const s32 value5 = 0;
    for (u32 i = 0u; i < exe::NativeTaggedB3_read_dword_14(self->field_274); ++i) {
        const s32 value6 = 64 >> s32(i & 0x1Fu);
        exe::OceanCellGrid_Resize(oceanVector12->field_0 + s32(i * 12), value6, value6);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::fieldPictures), "auto_ocean", "OceanWaveField_InitializeRenderResources", GAME_MEMBER(OceanWaveField_InitializeRenderResources)},
};
const bool installed = install(rows);
}  // namespace
}
