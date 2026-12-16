// by hand: fix_scene, 15.12.2026; the judge: weak
#include "hae2450_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hae2450 {
namespace {
// AE2450
// to polish: 36 places without a name
void BushGroup_Initialise(BushGroup* self, Object_3* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    String& string2 = argumentObject<String>(3);
    String& string3 = argumentObject<String>(5);
    auto* string4 = &self->field_4;
    self->field_40 = 1;
    self->field_14 = arg2;
    if (string4 != &string2) {
        const s32 length2 = string2.length;
        exe::NativeString_Resize(string4, length2, 1);
        if (length2 != 0) std::memcpy(string4->characters.get(), string2.characters.get(), u32(string4->length));
    }
    auto* string5 = &self->field_C;
    string5->assign(string3);
    struct { String part; u8 rest[84]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_normal_tga));
    const s32 characters = string.characters.address;
    exe::NativeString_Concat(exe::NativeString_Substring(string4, advance(&string, 28), 0, string4->length - 4), advance(&string, 20), &string);
    advance(&string, 28)->destroy();
    if (characters != 0) {
        const s32 value = string.length + 1;
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 11, 1);
    const s32 characters2 = string.characters.address;
    const s32 length3 = string.length;
    if (characters2 != 0) std::memcpy(pointer<void>(characters2), pointer<void>(kText_normal_tga), u32(length3 + 1));
    exe::NativeString_Concat(exe::NativeString_Substring(&self->field_C, advance(&string, 36), 0, self->field_C.length - 4), advance(&string, 12), &string);
    advance(&string, 36)->destroy();
    if (characters2 != 0) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters2, length3 + 1, 1);
    string.construct(pointer<char>(kText_pf44nss2uf42uf44cc_mvfm));
    auto* result = callVirtual<Object_4*>(g_F8D394.get(), 14, {&string});
    string.destroy();
    const s32 value2 = arg2 * 6;
    auto* result2 = callVirtual<Object_5*>(g_F8D394.get(), 23, {value2, 1, result});
    self->field_28.address = addressOf(result2);
    callVirtual(object, 9, {callVirtual<s32>(result2, 4, {value2, 0, 0}), arg2 * 288, 0});
    callVirtual(self->field_28.get(), 5);
    at<s32>(&string, 48) = addressOf(result);
    at<s32>(&string, 64) = 1;
    self->field_50 = callVirtual<s32>(g_F8D394.get(), 16, {advance(&string, 48)});
    if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    if (!self->generatedModel_20) {
        auto* allocate2 = exe::BushGroupModelPool_Allocate(game::exe::var::bushGroupModelPool::pool);
        u32 value3{};
        if (!allocate2) {
            value3 = 0u;
            allocate2 = nullptr;
        }
        else {
            exe::NativeString_Assign(&string, kText_BushGroup);
            exe::GeneratedModel_Construct(allocate2, &string);
            allocate2->vtable = kTable_BushGroupModel;
            value3 = 1u;
        }
        self->generatedModel_20.address = addressOf(allocate2);
        if (value3 & 1) string.destroy();
        auto* generatedModel_20 = self->generatedModel_20.get();
        generatedModel_20->boundsFlags &= 0xFFFFFFFCu;
        const s32 result3 = callVirtual<s32>(self->field_0.get(), 16);
        exe::Node_SetParent(self->generatedModel_20, result3);
        auto* result4 = callVirtual<Object_7*>(self->field_0.get(), 16);
        exe::Node_PropagateRootRegistration(self->generatedModel_20, result4->field_A4);
        self->generatedModel_20->poolChunk.address = addressOf(self);
        exe::NativeString_Assign(&string, kText_bush_lores_mshd);
        self->material_3C.address = addressOf(exe::Material_CreateForEffectName(&string));
        string.destroy();
        exe::NativeString_Assign(&string, kText_bush_mshd);
        auto* forEffectName = exe::Material_CreateForEffectName(&string);
        const s32 characters3 = string.characters.address;
        self->material_38.address = addressOf(forEffectName);
        if (characters3 != 0) {
            const s32 value4 = string.length + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters3), characters3, value4, 1);
        }
        s32 characters4 = self->field_C.characters.address;
        if (characters4 == 0) characters4 = game::exe::var::data::data_F8C224;
        exe::TextureAtlas_FindItem(g_F8C26C, characters4);
        s32 characters5 = self->field_4.characters.address;
        if (characters5 == 0) characters5 = game::exe::var::data::data_F8C224;
        exe::TextureAtlas_FindItem(g_F8C26C, characters5);
        s32 value5 = at<s32>(&string, 16);
        if (value5 == 0) value5 = game::exe::var::data::data_F8C224;
        exe::TextureAtlas_FindItem(g_F8C26C, value5);
        s32 value6 = at<s32>(&string, 24);
        if (value6 == 0) value6 = game::exe::var::data::data_F8C224;
        exe::TextureAtlas_FindItem(g_F8C26C, value6);
        const s32 bushTexture = exe::FoliageSystem_GetBushTexture(g_F8C210);
        exe::Material_SetTextureSlot(self->material_3C, 0, bushTexture);
        const s32 bushNormalTexture = exe::FoliageSystem_GetBushNormalTexture(g_F8C210);
        exe::Material_SetTextureSlot(self->material_3C, 1, bushNormalTexture);
        const s32 mapTexture = exe::NativeShadowTextureOwner_GetMapTexture(g_F8D39C);
        exe::Material_SetTextureSlot(self->material_3C, 2, mapTexture);
        const s32 bushTexture2 = exe::FoliageSystem_GetBushTexture(g_F8C210);
        exe::Material_SetTextureSlot(self->material_38, 0, bushTexture2);
        const s32 bushNormalTexture2 = exe::FoliageSystem_GetBushNormalTexture(g_F8C210);
        exe::Material_SetTextureSlot(self->material_38, 1, bushNormalTexture2);
    }
    callVirtual(self->field_0.get(), 3, {advance(&string, 68)});
    const float x = at<float>(&string, 68);
    const float x2 = at<float>(&string, 80);
    const float x3 = at<float>(&string, 84);
    const float x4 = at<float>(&string, 72);
    const float x5 = at<float>(&string, 88);
    const float x6 = at<float>(&string, 76);
    at<float>(&string, 48) = (x + x2) * 0.5f;
    at<float>(&string, 52) = (x3 + x4) * 0.5f;
    at<float>(&string, 56) = (x5 + x6) * 0.5f;
    string.length = bitsOf((x2 - x) * 0.5f);
    string.characters.address = bitsOf((x3 - x4) * 0.5f);
    at<float>(&string, 8) = 0.5f * (x5 - x6);
    auto* allocate3 = as<BushQuadNode>(allocate(56u));
    s32 read{};
    if (!allocate3) {
        read = 0;
    }
    else {
        auto* result5 = callVirtual<Transform*>(self->field_0.get(), 16);
        if (!(result5->flags & 2)) exe::Transform_RefreshWorldMatrix(result5);
        at<float>(&string, 40) = result5->field_124;
        read = exe::BushQuadNode_Read(allocate3, object, advance(&string, 48), &string, at<s32>(&string, 40));
    }
    self->field_18 = read;
    advance(&string, 12)->destroy();
    advance(&string, 20)->destroy();
    string2.destroy();
    string3.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_BushGroup_Initialise), "auto_scene", "BushGroup_Initialise", GAME_MEMBER(BushGroup_Initialise)},
};
extern "C" const x32::Fn k3a_00AE2450 = GAME_MEMBER(BushGroup_Initialise); extern "C" void k3_00AE2450(x32::Cpu& c) { k3a_00AE2450(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
