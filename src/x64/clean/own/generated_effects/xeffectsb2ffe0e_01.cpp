// xeffectsb2ffe0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb2ffe0e_calls.h"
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

// B44D60
// to polish: 22 places without a name, block left with break
String* MaterialEffect_BindParameterRegisters(MaterialEffect* self, Object_10* object, String* allocate2, String* string, ShaderDescriptor* shaderDescriptor, s32 arg5, s32 arg6) {
    const s32 value = -180 - s32(addressOf(self));
    auto* object2 = &self->field_C8;
    const s32 value2 = -124 - s32(addressOf(self));
    s32 value3 = 14;
    u32 value4 = 0u;
    s32 stricmp{};
    s32 registerIndex{};
    s32 value5{};
    s32 stricmp2{};
    Object_11* object3{};
    Object_13* nameHeader{};
    Object_12* object4{};
    Object_4* length2{};
    bool leave{};
    Object_4* child_0{};
    ShaderConstant* shaderConstant_0{};
    Object_13* nameHeader2{};
    Object_4* child_02{};
    Object_4* length3{};
    for (;;) {
        MaterialSection* materialSection = pointer<MaterialSection>(at<s32>(object2, 0));
        if (materialSection) {
            auto* child_70 = materialSection->field_70.get();
            auto* shaderConstant_02 = child_70->field_78.shaderConstant_0.get();
            auto* object5 = &child_70->field_78;
            s32 registerIndex2{};
            if (shaderConstant_02 == advance(shaderConstant_02, child_70->field_78.field_4 * 32)) {
                registerIndex2 = -1;
            }
            else {
                bool leave2 = false;
                for (;;) {
                    nameHeader = exe::ShaderConstant_GetNameHeader(shaderConstant_02);
                    length2 = pointer<Object_4>(string->length);
                    child_0 = nameHeader->field_0.get();
                    if (child_0 == length2) {
                        if (!child_0) {
                            stricmp = length2 ? -1 : 0;
                        }
                        else if (!length2) {
                            stricmp = addressOf(advance(length2, 1));
                        }
                        else {
                            stricmp = exe::stricmp(nameHeader->field_4, string->characters);
                        }
                        if (stricmp == 0) break;
                    }
                    shaderConstant_02 = advance(shaderConstant_02, 32);
                    if (shaderConstant_02 == advance(object5->shaderConstant_0.get(), object5->field_4 * 32)) {
                        leave2 = true;
                        break;
                    }
                }
                if (!leave2) {
                    registerIndex2 = exe::ShaderConstant_GetRegisterIndex(shaderConstant_02);
                }
                else {
                    registerIndex2 = -1;
                }
            }
            do {
                object3 = pointer<Object_11>(at<s32>(pointer<u8>(at<s32>(object2, 0)), 116));
                shaderConstant_0 = object3->field_78.shaderConstant_0.get();
                object4 = &object3->field_78;
                if (shaderConstant_0 != advance(shaderConstant_0, object3->field_78.field_4 * 32)) {
                    leave = false;
                    for (;;) {
                        nameHeader2 = exe::ShaderConstant_GetNameHeader(shaderConstant_0);
                        child_02 = nameHeader2->field_0.get();
                        length3 = pointer<Object_4>(string->length);
                        if (child_02 == length3) {
                            if (!child_02) {
                                stricmp2 = length3 ? -1 : 0;
                            }
                            else if (!length3) {
                                stricmp2 = addressOf(advance(length3, 1));
                            }
                            else {
                                stricmp2 = exe::stricmp(nameHeader2->field_4, string->characters);
                            }
                            if (stricmp2 == 0) break;
                        }
                        shaderConstant_0 = advance(shaderConstant_0, 32);
                        if (shaderConstant_0 == advance(object4->shaderConstant_0.get(), object4->field_4 * 32)) {
                            leave = true;
                            break;
                        }
                    }
                    if (!leave) {
                        registerIndex = exe::ShaderConstant_GetRegisterIndex(shaderConstant_0);
                        break;
                    }
                }
                registerIndex = -1;
            } while (false);
            if (registerIndex2 > -1 || registerIndex > -1) {
                if (value4 >> 24 == 0u) {
                    if (!allocate2) {
                        allocate2 = exe::MaterialParameter_Allocate();
                        if (!allocate2) {
                            allocate2 = nullptr;
                        }
                        else {
                            allocate2->length = 0;
                            allocate2->characters.address = 0;
                            auto* string2 = advance(allocate2, 76);
                            s32 value6 = 14;
                            for (;;) {
                                at<s32>(string2, -56) = -1;
                                string2->length = -1;
                                string2 = advance(string2, 4);
                                value5 = value6 - 1;
                                if (value6 == 1) break;
                                value6 = value5;
                            }
                            at<s32>(allocate2, 8) = 0;
                            at<u8>(allocate2, 16) = u8(value5);
                        }
                        at<s32>(object, object->field_100 * 4 + 128) = addressOf(allocate2);
                        ++object->field_100;
                    }
                    allocate2->assign(*string);
                    at<s32>(allocate2, 8) = addressOf(shaderDescriptor);
                    at<s32>(allocate2, 12) = arg5;
                    at<u8>(allocate2, 16) = u8(arg6);
                    value4 = (value4 & 0xFFFFFFu) | 0x1000000u;
                }
                at<s32>(allocate2, value + s32(addressOf(object2))) = registerIndex2;
                at<s32>(allocate2, value2 + s32(addressOf(object2))) = registerIndex;
            }
        }
        object2 += 4;
        const s32 value7 = value3 - 1;
        if (value3 == 1) return allocate2;
        value3 = value7;
    }
}

// B451D0
// to polish: 2 places without a name, block left with break
void MaterialEffect_AttachInstanceGenerator(MaterialEffect* self, DrawSection* drawSection, s32 arg2) {
    String* string = pointer<String>(part<s32>(self->items_0, 196) + 40);
    if (string->length == 0) return;
    Object_18* result{};
    do {
        if (!exe::NativeString_EqualsCStringInsensitive(string, kText_building)) {
            if (!exe::NativeString_EqualsCStringInsensitive(part<s32>(self->items_0, 196) + 40, kText_generic)) return;
            auto* allocate2 = as<ConstructNativeGenericInstanceGenerator>(allocate(28u));
            if (allocate2) {
                result = exe::ConstructNativeGenericInstanceGenerator(allocate2, drawSection, arg2);
                break;
            }
        }
        else {
            auto* allocate3 = as<BuildingInstanceGenerator>(allocate(28u));
            if (allocate3) {
                result = exe::BuildingInstanceGenerator_Construct(allocate3, drawSection, arg2);
                break;
            }
        }
        result = nullptr;
    } while (false);
    if (!result) return;
    auto* allocate4 = as<InstanceGeneratorBinding>(allocate(16u));
    if (!allocate4) {
        allocate4 = nullptr;
    }
    else {
        allocate4->table = kTable_LogicalTextureBase;
        allocate4->field_4 = 1;
        allocate4->table = kTable_DestroyNativeInstanceGeneratorBinding;
        allocate4->field_C = 0;
        allocate4->field_8 = g_108FD30;
        ++g_108FD30;
    }
    exe::InstanceGeneratorBinding_SetGenerator(allocate4, result);
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
    exe::DrawSection_SetInstanceGeneratorBinding(drawSection, allocate4);
    if (allocate4 && call<s32>(u32(global_CE2220), 0, {&allocate4->field_4}) == 0) callVirtual(allocate4, 0);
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
// to polish: 3 places without a name
void MaterialEffect_BuildSecondaryPass(MaterialEffect* self) {
    u32 value = 0u;
    for (;;) {
        if (value == 0u && at<s32>(&self->field_C8, 0) != 0) {
            auto* allocateSlot = exe::MaterialPassPool_AllocateSlot(game::exe::var::render::passes);
            MaterialPass* construct{};
            if (!allocateSlot) {
                construct = nullptr;
            }
            else {
                construct = exe::MaterialPass_Construct(allocateSlot);
            }
            self->field_100.materialPass_0.address = addressOf(construct);
            exe::MaterialPass_CopyStateAndAppendBindings(construct, at<s32>(&self->field_C8, 0));
            exe::MaterialPass_SetRenderState(self->field_100.materialPass_0, 15, 0);
            exe::MaterialPass_SetRenderState(self->field_100.materialPass_0, 27, 1);
            exe::MaterialPass_SetRenderState(self->field_100.materialPass_0, 19, 5);
            exe::MaterialPass_SetRenderState(self->field_100.materialPass_0, 20, 6);
            self->field_100.materialPass_0->target = 1;
        }
        else {
            at<s32>(&self->field_100, s32(value) * 4) = 0;
        }
        ++value;
        if (value >= 14u) return;
    }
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
    {EXE_ROW(fn::effects::MaterialEffect_BindParameterRegisters), "auto_effects", "MaterialEffect_BindParameterRegisters", GAME_MEMBER(MaterialEffect_BindParameterRegisters)},
    {EXE_ROW(fn::scene::attachGenerator), "auto_effects", "MaterialEffect_AttachInstanceGenerator", GAME_MEMBER(MaterialEffect_AttachInstanceGenerator)},
    {EXE_ROW(fn::effects::MaterialEffect_ApplyInstanceGeneratorModesToSect), "auto_effects", "MaterialEffect_ApplyInstanceGeneratorModesToSections", GAME_MEMBER(MaterialEffect_ApplyInstanceGeneratorModesToSections)},
    {EXE_ROW(fn::render::BSP_MaterialEffect_BuildSecondaryPass), "auto_effects", "MaterialEffect_BuildSecondaryPass", GAME_MEMBER(MaterialEffect_BuildSecondaryPass)},
    {EXE_ROW(fn::render::BSP_MaterialEffect_LoadShaderVariants), "auto_effects", "MaterialEffect_LoadShaderVariants", GAME_MEMBER(MaterialEffect_LoadShaderVariants)},
    {EXE_ROW(fn::effects::MaterialEffect_Reload), "auto_effects", "MaterialEffect_Reload", GAME_MEMBER(MaterialEffect_Reload)},
};
extern "C" const x32::Fn k3a_00B407A0 = GAME_MEMBER(MaterialEffect_Construct); extern "C" void k3_00B407A0(x32::Cpu& c) { k3a_00B407A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B41B10 = GAME_MEMBER(MaterialEffect_ReleaseOwnedMembers); extern "C" void k3_00B41B10(x32::Cpu& c) { k3a_00B41B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B45E00 = GAME_MEMBER(MaterialEffect_BuildSecondaryPass); extern "C" void k3_00B45E00(x32::Cpu& c) { k3a_00B45E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B46950 = GAME_MEMBER(MaterialEffect_LoadShaderVariants); extern "C" void k3_00B46950(x32::Cpu& c) { k3a_00B46950(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
