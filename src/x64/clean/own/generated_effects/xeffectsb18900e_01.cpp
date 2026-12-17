// xeffectsb18900e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb18900e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsb18900e {
namespace {
// B18900
Material* Material_ConstructWithEffect(Material* self, Object_3* object) {
    self->vtable = kTable_LogicalTextureBase;
    self->references = 1;
    self->vtable = kTable_Material;
    self->field_8 = 0;
    self->actualPhysicalTypeIds0109dc30 = 0;
    self->textureCount = 0;
    self->firstTexture = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    exe::LightingRecord_Initialize(&self->colour);
    self->shader.address = 0;
    self->parameterCount = 0;
    self->field_104 = -1;
    self->field_108 = -1;
    self->field_10C = 0;
    self->field_10D = 0;
    auto* shader = self->shader.get();
    if (shader != object) {
        self->shader.address = addressOf(object);
        hold(object);
        if (shader && call<s32>(imported(kImport_InterlockedDecrement), 0, {&shader->field_4}) == 0) callVirtual(shader, 0);
    }
    auto* shader2 = self->shader.get();
    if (shader2) shader2->field_B4 = 1;
    return self;
}

// B18D50
void MaterialEffect_DestroyElevenNameHeaders(MaterialEffect* self) {
    exe::destroyArray(self, 8, 11, kFunction_NativeString_DestroyStorage);
}

// B18D60
MaterialEffectBase* MaterialEffectBase_Construct(MaterialEffectBase* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    auto* object = as<Object_7>(self->items_C);
    self->field_0 = kTable_MaterialEffectBase;
    object->field_2C = 0;
    std::memset(object, 0, 44u);
    auto* object2 = as<Object_8>(self->items_3C);
    exe::function_BF7CD1(object2, 8, 11, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    object2->field_58 = 0;
    std::memset(object2, 0, 88u);
    self->field_A8 = 0;
    self->field_B8.length = 0;
    self->field_B8.characters.address = 0;
    String string{};
    string.construct(pointer<char>(kText_error_tga));
    self->field_98.address = addressOf(callVirtual<Object_9*>(g_F8D394.get(), 25, {&string, 0}));
    string.destroy();
    const s32 global_F8D3A8 = g_F8D3A8;
    self->field_C0 = global_F8D3A8;
    self->field_8 = 0;
    self->field_B4 = 0;
    g_F8D3A8 = global_F8D3A8 + 1;
    return self;
}

// B18E90
s32 function_B18E90(u32, u32, u32, u32, u32, u32) {
    return 0;
}

// B18EB0
void MaterialEffectBase_Destroy(MaterialEffectBase* self) {
    self->field_0 = kTable_MaterialEffectBase;
    auto* child_98 = self->field_98.get();
    if (child_98) {
        letGo(child_98);
        self->field_98.address = 0;
    }
    exe::MaterialEffectBase_ReleaseOwners(self);
    self->field_B8.destroy();
    exe::destroyArray(as<Object_8>(self->items_3C), 8, 11, kFunction_NativeString_DestroyStorage);
    exe::RefCounted_DestroyBase(self);
}

// B18F70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_B18F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = esi;
    word8 = edi;
    edi = arg1;
    esi = ecx + 0xB8;
    if (esi == edi) goto atB18FA4;
    eax = memory<u32>(edi);
    wordC = 1;
    word10 = eax;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_MaterialEffect_AssignName + 0x1C);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB18FA4;
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esi + 4);
    wordC = ecx;
    word10 = edx;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_MaterialEffect_AssignName + 0x31);  // _memcpy
atB18FA4:
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

// B18F70 typed name kept for callers in this unit
void MaterialEffect_AssignName(MaterialEffect* self, String* string) { callVia<u32>(enter_B18F70, ::game::exe::fn::render::BSP_MaterialEffect_AssignName, self, {string}); }   // lane F 17.12: forwards to the plain form at B18F70 (direct), one path; typed text in tools/_retired/laneF_gen

// B19000
// to polish: 12 places without a name, block left with break
void MaterialEffectBase_RefreshTextures(MaterialEffectBase* self) {
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    char* characters{};
    MaterialEffect* materialEffect{};
    String* string2{};
    for (u32 i = 0u; i < u32(s16(part<u16>(self->items_3C, 88))); ++i) {
        string.length = 0;
        string.characters.address = 0;
        if (i >= u32(s16(part<u16>(self->items_3C, 88)))) part<u16>(self->items_3C, 88) = u16(i + 1);
        do {
            exe::RendererLua_ResolveStringOverride(g_F8D434, 0, advance(&string, 8), advance(self, s32(i) * 8 + 60));
            materialEffect = pointer<MaterialEffect>(at<s32>(&string, 8));
            if (!materialEffect) {
                if (i >= u32(s16(part<u16>(self->items_3C, 88)))) part<u16>(self->items_3C, 88) = u16(i + 1);
                string2 = as<String>(advance(self, s32(i) * 8 + 60));
                if (&string == string2) break;
                exe::NativeString_Resize(&string, string2->length, 1);
                if (string2->length == 0) break;
                characters = string2->characters.get();
            }
            else {
                exe::NativeString_Resize(&string, materialEffect, 1);
                if (at<s32>(&string, 8) == 0) break;
                characters = pointer<char>(at<s32>(&string, 12));
            }
            std::memcpy(string.characters.get(), characters, u32(string.length));
        } while (false);
        if (string.length != 0) {
            auto* result = callVirtual<Object_10*>(g_F8D394.get(), 25, {&string, 0});
            if (i >= u32(s16(part<u16>(self->items_C, 44)))) part<u16>(self->items_C, 44) = u16(i + 1);
            Object_10* object = pointer<Object_10>(at<s32>(self, s32(i) * 4 + 12));
            if (object != result) {
                at<s32>(self, s32(i) * 4 + 12) = addressOf(result);
                hold(result);
                if (object && call<s32>(imported(kImport_InterlockedDecrement), 0, {&object->field_4}) == 0) callVirtual(object, 0);
            }
            if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {&result->field_4}) == 0) callVirtual(result, 0);
        }
        advance(&string, 8)->destroy();
        string.destroy();
    }
}

// B1B680
void ParticleClock_Destroy(ParticleClock* self, s32 extra) {
    auto* particleRecordContainer = &self->lifetimeVtable;
    self->vtable = kTable_ParticleClock;
    particleRecordContainer->field_0 = kTable_ParticleClock_;
    exe::ParticleRecordContainer_Destroy(particleRecordContainer, extra);
    g_F8D420 = 0;
    self->vtable = kText_A;
}

// B2E940
// to polish: 2 places without a name
String* MaterialEffectRegistry_ResolveKey(String* string, String* string2, u32) {
    String string4{};
    string4.length = 0;
    string4.characters.address = 0;
    string4.assign(*string2);
    String string3{};
    string3.length = 0;
    string3.characters.address = 0;
    string3.assign(*string2);
    String string5{};
    string5.construct(pointer<char>(kText_shfx));
    auto* characters = string5.characters.get();
    String string6{};
    string6.length = 0;
    string6.characters.address = 0;
    exe::NativeString_Resize(&string6, 5, 1);
    auto* characters2 = string6.characters.get();
    MaterialEffect* length2 = pointer<MaterialEffect>(string6.length);
    if (characters2) std::memcpy(characters2, pointer<void>(kText_mshd), addressOf(advance(length2, 1)));
    exe::String_ReplaceSubstrings(&string3, &string6, &string5, 0x7fffffff);
    if (characters2) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, advance(length2, 1), 1);
    }
    if (characters) {
        const s32 value = string5.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value, 1);
    }
    if (exe::VFS_ResolveExistingName(g_109CEEC, &string3) == 0) {
        exe::VFS_ResolveExistingName(g_109CEEC, &string4);
        string->length = 0;
        string->characters.address = 0;
        string->assign(string4);
    }
    else {
        string->length = 0;
        string->characters.address = 0;
        string->assign(string3);
    }
    string3.destroy();
    string4.destroy();
    return string;
}

// B2EBB0
// to polish: 19 places without a name, block left with break
MaterialEffect* MaterialEffectRegistry_Load(String* string, u32) {
    struct { String part; u8 rest[28]; } string3_{};
    String& string3 = string3_.part;
    at<s32>(&string3, 8) = 0;
    at<s32>(&string3, 12) = 0;
    advance(&string3, 8)->assign(*string);
    string3.length = 0;
    string3.characters.address = 0;
    string3.assign(*string);
    advance(&string3, 16)->construct(pointer<char>(kText_shfx));
    char* p = pointer<char>(at<s32>(&string3, 20));
    String string2{};
    string2.construct(pointer<char>(kText_mshd));
    auto* characters = string2.characters.get();
    exe::String_ReplaceSubstrings(&string3, &string2, advance(&string3, 16), 0x7fffffff);
    if (characters) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    if (p) {
        const s32 value2 = at<s32>(&string3, 16) + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p, value2, 1);
    }
    MaterialEffect* construct{};
    do {
        if (exe::VFS_ResolveExistingName(g_109CEEC, &string3) != 0) {
            auto* allocate2 = as<MaterialEffect>(allocate(376u));
            string2.length = addressOf(allocate2);
            if (!allocate2) {
                construct = nullptr;
            }
            else {
                construct = exe::MaterialEffect_Construct(allocate2);
            }
            exe::MaterialEffect_LoadShaderVariants(construct, &string3);
            exe::MaterialEffect_AssignName(construct, string);
            if (construct) break;
        }
        exe::NativeString_Assign(advance(&string3, 16), s32(game::exe::var::rdata::rdata_CE4390));
        exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(advance(&string3, 24), kText_cannot_find_shader_in_shaderfx, p, string), &string2, advance(&string3, 16));
        advance(&string3, 24)->destroy();
        advance(&string3, 16)->destroy();
        auto* characters2 = string2.characters.get();
        if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_108D5A4);
        call(imported(kImport_OutputDebugStringA), 0, {characters2});
        string2.destroy();
        exe::NativeString_Assign(advance(&string3, 16), kText_error_shfx);
        construct = callVirtual<MaterialEffect*>(g_F8D394.get(), 18, {advance(&string3, 16)});
        advance(&string3, 16)->destroy();
    } while (false);
    string3.destroy();
    advance(&string3, 8)->destroy();
    return construct;
}

// B2FA10
void MaterialEffectCacheEntry_DestroyStorage(MaterialEffectCacheEntry* self) {
    auto* pooledStringList = &self->field_8;
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    as<String>(self)->destroy();
}

// B2FD10
// to polish: 7 places without a name
MaterialEffectCacheEntry* MaterialEffectCacheEntry_CopyConstruct(MaterialEffectCacheEntry* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::PooledStringList_CopyConstruct(&self->field_8, advance(string, 8));
    self->field_14.address = at<s32>(string, 20);
    self->field_18 = at<s32>(string, 24);
    self->field_1C = at<s32>(string, 28);
    self->field_20 = at<s32>(string, 32);
    self->field_24 = at<s32>(string, 36);
    self->field_28 = at<s32>(string, 40);
    return self;
}

// ---- functions whose arguments come in registers
void enter_B1B680(Cpu& c) { enterPrivate(c, 0, [&] { return ParticleClock_Destroy(incoming<ParticleClock*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_Material_ConstructWithEffect), "auto_effects", "Material_ConstructWithEffect", GAME_MEMBER(Material_ConstructWithEffect)},
    {EXE_ROW(fn::effects::MaterialEffect_DestroyElevenNameHeaders), "auto_effects", "MaterialEffect_DestroyElevenNameHeaders", GAME_MEMBER(MaterialEffect_DestroyElevenNameHeaders)},
    {EXE_ROW(fn::render::BSP_MaterialEffectBase_Construct), "auto_effects", "MaterialEffectBase_Construct", GAME_MEMBER(MaterialEffectBase_Construct)},
    {EXE_ROW(fn::effects::function_B18E90), "auto_effects", "function_B18E90", GAME_STDCALL(function_B18E90)},
    {EXE_ROW(fn::render::BSP_MaterialEffectBase_Destroy), "auto_effects", "MaterialEffectBase_Destroy", GAME_MEMBER(MaterialEffectBase_Destroy)},
    {EXE_ROW(fn::render::BSP_MaterialEffect_AssignName), "auto_effects", "MaterialEffect_AssignName", enter_B18F70},
    {EXE_ROW(fn::effects::MaterialEffectBase_RefreshTextures), "auto_effects", "MaterialEffectBase_RefreshTextures", GAME_MEMBER(MaterialEffectBase_RefreshTextures)},
    {s32(game::exe::fn::effects::BSP_ParticleClock_Destroy), "auto_effects", "ParticleClock_Destroy", enter_B1B680},
    {EXE_ROW(fn::effects::MaterialEffectRegistry_ResolveKey), "auto_effects", "MaterialEffectRegistry_ResolveKey", GAME_STDCALL(MaterialEffectRegistry_ResolveKey)},
    {EXE_ROW(fn::effects::MaterialEffectRegistry_Load), "auto_effects", "MaterialEffectRegistry_Load", GAME_STDCALL(MaterialEffectRegistry_Load)},
    {EXE_ROW(fn::render::BSP_MaterialEffectCacheEntry_DestroyStorage), "auto_effects", "MaterialEffectCacheEntry_DestroyStorage", GAME_MEMBER(MaterialEffectCacheEntry_DestroyStorage)},
    {EXE_ROW(fn::render::BSP_MaterialEffectCacheEntry_CopyConstruct), "auto_effects", "MaterialEffectCacheEntry_CopyConstruct", GAME_MEMBER(MaterialEffectCacheEntry_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00B18D60 = GAME_MEMBER(MaterialEffectBase_Construct); extern "C" void k3_00B18D60(x32::Cpu& c) { k3a_00B18D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B18900 = GAME_MEMBER(Material_ConstructWithEffect); extern "C" void k3_00B18900(x32::Cpu& c) { k3a_00B18900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B18EB0 = GAME_MEMBER(MaterialEffectBase_Destroy); extern "C" void k3_00B18EB0(x32::Cpu& c) { k3a_00B18EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B18F70 = enter_B18F70; extern "C" void k3_00B18F70(x32::Cpu& c) { k3a_00B18F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B2FA10 = GAME_MEMBER(MaterialEffectCacheEntry_DestroyStorage); extern "C" void k3_00B2FA10(x32::Cpu& c) { k3a_00B2FA10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B2FD10 = GAME_MEMBER(MaterialEffectCacheEntry_CopyConstruct); extern "C" void k3_00B2FD10(x32::Cpu& c) { k3a_00B2FD10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
