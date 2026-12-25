// xeffectsb2ffe0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb2ffe0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsb2ffe0e {
namespace {
// B2FFE0
void MaterialEffectRecords_Reserve(MaterialEffectRecords* self, s32 arg1) {
    if (arg1 < 64) arg1 = 64;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 44);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 44;
        MaterialEffectCacheEntry* materialEffectCacheEntry = pointer<MaterialEffectCacheEntry>(value + new_);
        if (materialEffectCacheEntry) exe::MaterialEffectCacheEntry_CopyConstruct(materialEffectCacheEntry, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::MaterialEffectCacheEntry_DestroyStorage(self->field_0 + j * 44);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// B407A0
MaterialEffect* MaterialEffect_Construct(MaterialEffect* self) {
    exe::MaterialEffectBase_Construct(self);
    part<s32>(self->items_0, 196) = 0;
    self->materialPass_138.address = 0;
    self->field_13C = 0;
    part<s32>(self->items_0, 0) = kTable_MaterialEffect;
    self->field_140 = 0;
    self->field_144 = 0;
    self->field_148 = 0;
    self->field_14C = 0;
    self->field_150 = 0;
    self->field_154 = 0;
    self->field_158 = 0;
    self->field_15C = 0;
    self->field_160 = 0;
    self->field_164 = 0;
    self->field_168 = 0;
    self->field_16C = 0;
    self->field_170 = 0;
    self->field_174 = 0;
    return self;
}

// B41B10
// to polish: 3 places without a name
void MaterialEffect_ReleaseOwnedMembers(MaterialEffect* self) {
    ShaderDescriptor* shaderDescriptor = pointer<ShaderDescriptor>(part<s32>(self->items_0, 196));
    if (shaderDescriptor) {
        callVirtual(shaderDescriptor, 0 /* ScalarDelete */, {1});
        part<s32>(self->items_0, 196) = 0;
    }
    auto* object = &self->field_C8;
    s32 value = 14;
    for (;;) {
        MaterialSection* materialSection = pointer<MaterialSection>(at<s32>(object, 0));
        if (materialSection) {
            letGo(materialSection);
            at<s32>(object, 0) = 0;
        }
        object += 4;
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* object2 = &self->field_100;
    s32 value3 = 14;
    for (;;) {
        auto* materialPass_0 = object2->materialPass_0.get();
        if (materialPass_0) {
            letGo(materialPass_0);
            object2->materialPass_0.address = 0;
        }
        object2 = advance(object2, 4);
        const s32 value4 = value3 - 1;
        if (value3 == 1) break;
        value3 = value4;
    }
    auto* materialPass_138 = self->materialPass_138.get();
    if (materialPass_138) {
        letGo(materialPass_138);
        self->materialPass_138.address = 0;
    }
}

// B41F80
void MaterialEffect_Destroy(MaterialEffect* self) {
    part<s32>(self->items_0, 0) = kTable_MaterialEffect;
    exe::MaterialEffect_ReleaseOwnedMembers(self);
    exe::MaterialEffectBase_Destroy(self);
}

// B45330
// to polish: 2 places without a name
void MaterialEffect_ApplyInstanceGeneratorModesToSections(MaterialEffect* self) {
    if (s32(self->items_0[180]) != 0) {
        auto* object = &self->field_C8;
        s32 value = 14;
        for (;;) {
            MaterialSection* materialSection = pointer<MaterialSection>(at<s32>(object, 0));
            if (materialSection) exe::MaterialSection_ApplyInstanceGeneratorModes(materialSection);
            object += 4;
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
}

// B45E00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B45E00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MaterialEffect_BuildSecondaryPass;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebp;
    word18 = esi;
    word1C = edi;
    ebp = 0;
    esi = ecx;
    edi = 0;
atB45E20:
    if (edi != ebp) goto atB45EBB;
    if (memory<u32>(esi + 0xC8) == ebp) goto atB45EBB;
    ecx = game::exe::var::render::passes;
    enter(c, entry - 0x1C, game::exe::fn::render::BSP_MaterialPassPool_AllocateSlot, game::exe::fn::render::BSP_MaterialEffect_BuildSecondaryPass + 0x3E);  // MaterialPassPool_AllocateSlot
    word10 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB45E53;
    ecx = eax;
    enter(c, entry - 0x1C, game::exe::fn::render::BSP_MaterialPass_Construct, game::exe::fn::render::BSP_MaterialEffect_BuildSecondaryPass + 0x51);  // MaterialPass_Construct
    goto atB45E55;
atB45E53:
    eax = 0;
atB45E55:
    ecx = memory<u32>(esi + 0xC8);
    word20 = ecx;
    ecx = eax;
    word4 = 0xFFFFFFFFu;
    memory<u32>(esi + 0x100) = eax;
    enter(c, entry - 0x20, game::exe::fn::render::BSP_MaterialPass_CopyStateAndAppendBindings, game::exe::fn::render::BSP_MaterialEffect_BuildSecondaryPass + 0x71);  // MaterialPass_CopyStateAndAppendBindings
    ecx = memory<u32>(esi + 0x100);
    word20 = ebp;
    word24 = 0xFu;
    enter(c, entry - 0x24, game::exe::fn::render::BSP_MaterialPass_SetRenderState, game::exe::fn::render::BSP_MaterialEffect_BuildSecondaryPass + 0x7F);  // MaterialPass_SetRenderState
    ecx = memory<u32>(esi + 0x100);
    word20 = 1;
    word24 = 0x1Bu;
    enter(c, entry - 0x24, game::exe::fn::render::BSP_MaterialPass_SetRenderState, game::exe::fn::render::BSP_MaterialEffect_BuildSecondaryPass + 0x8E);  // MaterialPass_SetRenderState
    ecx = memory<u32>(esi + 0x100);
    word20 = 5;
    word24 = 0x13u;
    enter(c, entry - 0x24, game::exe::fn::render::BSP_MaterialPass_SetRenderState, game::exe::fn::render::BSP_MaterialEffect_BuildSecondaryPass + 0x9D);  // MaterialPass_SetRenderState
    ecx = memory<u32>(esi + 0x100);
    word20 = 6;
    word24 = 0x14u;
    enter(c, entry - 0x24, game::exe::fn::render::BSP_MaterialPass_SetRenderState, game::exe::fn::render::BSP_MaterialEffect_BuildSecondaryPass + 0xAC);  // MaterialPass_SetRenderState
    edx = memory<u32>(esi + 0x100);
    memory<u32>(edx + 8) = 1;
    goto atB45EC2;
atB45EBB:
    memory<u32>(esi + edi * 4 + 0x100) = ebp;
atB45EC2:
    edi += 1;
    if (edi < 0xEu) goto atB45E20;
    ecx = wordC;
    edi = word1C;
    esi = word18;
    ebp = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// B46950
u8 MaterialEffect_LoadShaderVariants(MaterialEffect* self, String* string) {
    if (g_108D6F0 == 0) return exe::MaterialEffect_LoadDescriptorAndModePrograms(self, string, 0, 0);
    exe::MaterialEffect_LoadDescriptorAndModePrograms(self, string, 0, 3);
    exe::MaterialEffect_ReleaseOwnedMembers(self);
    exe::MaterialEffectBase_ReleaseOwners(self);
    exe::MaterialEffect_LoadDescriptorAndModePrograms(self, string, 1, 3);
    return 1;
}

// B469A0
void MaterialEffect_Reload(MaterialEffect* self) {
    if (g_108D6F1 != 0) {
        auto* name = exe::Effect_GetName(self);
        auto* characters = name->characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_108FD34);
        exe::function_4254B0(characters, kText_reloading_shader_s, characters);
        exe::MaterialEffect_ReleaseOwnedMembers(self);
        exe::MaterialEffectBase_ReleaseOwners(self);
        if (exe::MaterialEffect_LoadShaderVariants(self, exe::Effect_GetName(self)) == 0) {
            exe::MaterialEffect_ReleaseOwnedMembers(self);
            exe::MaterialEffectBase_ReleaseOwners(self);
            String string{};
            exe::NativeString_Assign(&string, kText_shaderfx_common_error_shfx);
            exe::MaterialEffect_LoadShaderVariants(self, &string);
            string.destroy();
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::MaterialEffectRecords_Reserve), "auto_effects", "MaterialEffectRecords_Reserve", GAME_MEMBER(MaterialEffectRecords_Reserve)},
    {EXE_ROW(fn::render::BSP_MaterialEffect_Construct), "auto_effects", "MaterialEffect_Construct", GAME_MEMBER(MaterialEffect_Construct)},
    {EXE_ROW(fn::render::BSP_MaterialEffect_ReleaseOwnedMembers), "auto_effects", "MaterialEffect_ReleaseOwnedMembers", GAME_MEMBER(MaterialEffect_ReleaseOwnedMembers)},
    {EXE_ROW(fn::effects::MaterialEffect_Destroy), "auto_effects", "MaterialEffect_Destroy", GAME_MEMBER(MaterialEffect_Destroy)},
    {EXE_ROW(fn::effects::MaterialEffect_ApplyInstanceGeneratorModesToSect), "auto_effects", "MaterialEffect_ApplyInstanceGeneratorModesToSections", GAME_MEMBER(MaterialEffect_ApplyInstanceGeneratorModesToSections)},
    {EXE_ROW(fn::render::BSP_MaterialEffect_BuildSecondaryPass), "auto_effects", "MaterialEffect_BuildSecondaryPass", enter_B45E00},
    {EXE_ROW(fn::render::BSP_MaterialEffect_LoadShaderVariants), "auto_effects", "MaterialEffect_LoadShaderVariants", GAME_MEMBER(MaterialEffect_LoadShaderVariants)},
    {EXE_ROW(fn::effects::MaterialEffect_Reload), "auto_effects", "MaterialEffect_Reload", GAME_MEMBER(MaterialEffect_Reload)},
};
extern "C" const x32::Fn k3a_00B407A0 = GAME_MEMBER(MaterialEffect_Construct); extern "C" void k3_00B407A0(x32::Cpu& c) { k3a_00B407A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B41B10 = GAME_MEMBER(MaterialEffect_ReleaseOwnedMembers); extern "C" void k3_00B41B10(x32::Cpu& c) { k3a_00B41B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B45E00 = enter_B45E00; extern "C" void k3_00B45E00(x32::Cpu& c) { k3a_00B45E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B46950 = GAME_MEMBER(MaterialEffect_LoadShaderVariants); extern "C" void k3_00B46950(x32::Cpu& c) { k3a_00B46950(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
