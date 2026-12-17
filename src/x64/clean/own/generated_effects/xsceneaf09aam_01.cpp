// xsceneaf09aam_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaf09aam_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsceneaf09aam {
namespace {
// B45EE0
// to polish: 158 places without a name, block left with break, long
bool MaterialEffect_LoadDescriptorAndModePrograms(MaterialEffect* self, String* string, s32 arg2, s32 arg3) {
    struct { String part; u8 rest[80]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 16) = addressOf(self);
    const s32 value = arg3 == 0 ? g_F8BBF0->field_E : u8(arg2);
    auto* allocate2 = as<ShaderDescriptor>(allocate(272u));
    at<s32>(&string2, 24) = addressOf(allocate2);
    ShaderDescriptor* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::ShaderDescriptor_Construct(allocate2);
    }
    part<s32>(self->items_0, 196) = addressOf(construct);
    exe::ShaderDescriptor_ReadShaderTable(construct, string, 3);
    ShaderDescriptor* shaderDescriptor = pointer<ShaderDescriptor>(part<s32>(self->items_0, 196));
    part<s32>(self->items_0, 176) = part<s32>(shaderDescriptor->table, 8);
    part<s32>(self->items_0, 172) = part<s32>(shaderDescriptor->table, 4);
    at<s32>(&string2, 36) = 0;
    at<s32>(&string2, 40) = 0;
    advance(&string2, 36)->assign(*string);
    const s32 reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(advance(&string2, 36), s32(game::exe::var::strings::dot), 0x7fffffff);
    if (reverseFindAnyByte != -1) {
        auto* substring = exe::NativeString_Substring(advance(&string2, 36), advance(&string2, 52), 0, reverseFindAnyByte);
        advance(&string2, 36)->assign(*substring);
        advance(&string2, 52)->destroy();
    }
    at<s32>(&string2, 8) = 0;
    string2.length = addressOf(&self->field_C8);
    bool leave = false;
    ShaderDescriptor* construct2{};
    ShaderDescriptor* shaderDescriptor2{};
    for (;;) {
        MaterialEffect* materialEffect = pointer<MaterialEffect>(at<s32>(&string2, 16));
        ShaderDescriptor* shaderDescriptor3 = pointer<ShaderDescriptor>(at<s32>(&string2, 8));
        if (at<s32>(pointer<u8>(part<s32>(materialEffect->items_0, 196)), s32(addressOf(shaderDescriptor3)) * 8 + 72) == 0) {
            at<s32>(pointer<u8>(string2.length), 0) = 0;
        }
        else {
            auto* allocate3 = as<ShaderDescriptor>(allocate(272u));
            at<s32>(&string2, 24) = addressOf(allocate3);
            if (!allocate3) {
                at<s32>(&string2, 24) = 0;
                construct2 = nullptr;
            }
            else {
                construct2 = exe::ShaderDescriptor_Construct(allocate3);
                at<s32>(&string2, 24) = addressOf(construct2);
            }
            String* string3 = pointer<String>(part<s32>(materialEffect->items_0, 196) + s32(addressOf(shaderDescriptor3)) * 8 + 72);
            at<s32>(&string2, 44) = 0;
            at<s32>(&string2, 48) = 0;
            advance(&string2, 44)->assign(*string3);
            exe::VFS_ResolveExistingName(g_109CEEC, advance(&string2, 44));
            exe::ShaderDescriptor_ReadShaderTable(construct2, advance(&string2, 44), 3);
            void* p = pointer<void>(at<s32>(&string2, 36));
            construct2->shaderDescriptor_10C.address = addressOf(shaderDescriptor3);
            at<s32>(&string2, 28) = 0;
            at<s32>(&string2, 32) = 0;
            exe::NativeString_Resize(advance(&string2, 28), p, 1);
            if (p) std::memcpy(pointer<void>(at<s32>(&string2, 32)), pointer<void>(at<s32>(&string2, 40)), u32(at<s32>(&string2, 28)));
            auto* concat = exe::NativeString_Concat(advance(&string2, 28), advance(&string2, 60), exe::NativeString_FromUnsigned(advance(&string2, 68), shaderDescriptor3));
            advance(&string2, 28)->assign(*concat);
            advance(&string2, 60)->destroy();
            advance(&string2, 68)->destroy();
            auto* shaderDescriptor4 = u8(value) != 0 ? pointer<ShaderDescriptor>(game::exe::var::rdata::rdata_D61C84) : pointer<ShaderDescriptor>(game::exe::var::rdata::rdata_CFAD04);
            at<s32>(&string2, 20) = addressOf(shaderDescriptor4);
            at<s32>(&string2, 52) = 0;
            at<s32>(&string2, 56) = 0;
            const s32 value2 = addressOf(advance(shaderDescriptor4, 1));
            for (;;) {
                shaderDescriptor2 = advance(shaderDescriptor4, 1);
                if (s32(shaderDescriptor4->table[0]) == 0) break;
                shaderDescriptor4 = shaderDescriptor2;
            }
            exe::NativeString_Resize(advance(&string2, 52), s32(addressOf(shaderDescriptor2)) - value2, 1);
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string2, 56));
            const s32 value3 = at<s32>(&string2, 52);
            if (sizedStoragePool) std::memcpy(sizedStoragePool, pointer<void>(at<s32>(&string2, 20)), u32(value3 + 1));
            if (value3 != 0) {
                ShaderDescriptor* shaderDescriptor5 = pointer<ShaderDescriptor>(at<s32>(&string2, 28));
                at<s32>(&string2, 20) = addressOf(shaderDescriptor5);
                exe::NativeString_Resize(advance(&string2, 28), &shaderDescriptor5->table[value3], 1);
                std::memcpy(pointer<void>(at<s32>(&string2, 32) + at<s32>(&string2, 20)), sizedStoragePool, u32(value3));
            }
            if (sizedStoragePool) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3 + 1, 1);
            }
            auto* fromUnsigned = exe::NativeString_FromUnsigned(advance(&string2, 76), 3);
            Object_2* length2 = pointer<Object_2>(fromUnsigned->length);
            if (length2) {
                ShaderDescriptor* shaderDescriptor6 = pointer<ShaderDescriptor>(at<s32>(&string2, 28));
                exe::NativeString_Resize(advance(&string2, 28), &length2->items_0[s32(addressOf(shaderDescriptor6))], 1);
                std::memcpy(&shaderDescriptor6->table[at<s32>(&string2, 32)], fromUnsigned->characters.get(), addressOf(length2));
                construct2 = pointer<ShaderDescriptor>(at<s32>(&string2, 24));
            }
            advance(&string2, 76)->destroy();
            MaterialEffect* materialEffect2 = pointer<MaterialEffect>(at<s32>(&string2, 16));
            ShaderDescriptor* shaderDescriptor7 = pointer<ShaderDescriptor>(part<s32>(materialEffect2->items_0, 196));
            const s32 table = construct2->table[69];
            auto* materialProgram = exe::ShaderBuilder_CreateMaterialProgram(materialEffect2, shaderDescriptor7, construct2, table, construct2->field_108, shaderDescriptor7->table[68], advance(&string2, 28), value, 3);
            if (!materialProgram) break;
            at<s32>(pointer<u8>(string2.length), 0) = addressOf(materialProgram);
            exe::MaterialPass_SetEffectOwner(materialProgram, materialEffect2);
            callVirtual(construct2, 0 /* ScalarDelete */, {1});
            advance(&string2, 28)->destroy();
            advance(&string2, 44)->destroy();
        }
        string2.length += 4;
        ShaderDescriptor* shaderDescriptor8 = pointer<ShaderDescriptor>(at<s32>(&string2, 8) + 1);
        at<s32>(&string2, 8) = addressOf(shaderDescriptor8);
        if (shaderDescriptor8 >= pointer<ShaderDescriptor>(0xE)) {
            leave = true;
            break;
        }
    }
    s32 value4{};
    SizedStoragePool* sizedStoragePool2{};
    bool leave2{};
    do {
        leave2 = false;
        if (leave) {
            MaterialEffect* materialEffect3 = pointer<MaterialEffect>(at<s32>(&string2, 16));
            exe::MaterialEffect_BuildSecondaryPass(materialEffect3);
            auto* object = &materialEffect3->field_100;
            s32 value5 = 14;
            for (;;) {
                Object_9* object2 = pointer<Object_9>(at<s32>(object, -56));
                if (object2) callVirtual(object2, 3);
                auto* child_0 = object->field_0.get();
                if (child_0) callVirtual(child_0, 3);
                object = advance(object, 4);
                const s32 value6 = value5 - 1;
                if (value5 == 1) break;
                value5 = value6;
            }
            MaterialPass* materialPass = pointer<MaterialPass>(at<s32>(&materialEffect3->field_C8, 0));
            if (materialPass) exe::MaterialEffect_RetainFinalizedPass(materialEffect3, materialPass);
            if (pointer<u8>(part<s32>(materialEffect3->items_0, 196))[20] != 0) {
                auto* allocate4 = as<ShaderDescriptor>(allocate(272u));
                at<s32>(&string2, 24) = addressOf(allocate4);
                ShaderDescriptor* construct3{};
                if (!allocate4) {
                    at<s32>(&string2, 20) = 0;
                    construct3 = nullptr;
                }
                else {
                    construct3 = exe::ShaderDescriptor_Construct(allocate4);
                    at<s32>(&string2, 20) = addressOf(construct3);
                }
                advance(&string2, 52)->construct(pointer<char>(kText_shadow_passtrough_shfx));
                exe::VFS_ResolveExistingName(g_109CEEC, advance(&string2, 52));
                exe::ShaderDescriptor_ReadShaderTable(construct3, advance(&string2, 52), 3);
                construct3->shaderDescriptor_10C.address = addressOf(pointer<ShaderDescriptor>(0x2));
                String* string4 = pointer<String>(part<s32>(materialEffect3->items_0, 196) + 256);
                string2.length = 0;
                string2.characters.address = 0;
                string2.assign(*string4);
                exe::VFS_ResolveExistingName(g_109CEEC, &string2);
                auto* allocate5 = as<ShaderDescriptor>(allocate(272u));
                at<s32>(&string2, 24) = addressOf(allocate5);
                ShaderDescriptor* construct4{};
                if (!allocate5) {
                    construct4 = nullptr;
                }
                else {
                    construct4 = exe::ShaderDescriptor_Construct(allocate5);
                }
                exe::ShaderDescriptor_ReadShaderTable(construct4, &string2, 3);
                construct4->shaderDescriptor_10C.address = addressOf(pointer<ShaderDescriptor>(0x2));
                at<s32>(pointer<u8>(part<s32>(materialEffect3->items_0, 196)), 36) = part<s32>(construct4->table, 32);
                advance(&string2, 44)->construct(pointer<char>(kText_sha));
                SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(&string2, 48));
                exe::NativeString_Concat(advance(&string2, 36), advance(&string2, 8), advance(&string2, 44));
                if (sizedStoragePool3) {
                    const s32 value7 = at<s32>(&string2, 44) + 1;
                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool3, value7, 1);
                }
                auto* shaderDescriptor9 = u8(value) != 0 ? pointer<ShaderDescriptor>(game::exe::var::rdata::rdata_D61C84) : pointer<ShaderDescriptor>(game::exe::var::rdata::rdata_CFAD04);
                at<s32>(&string2, 24) = addressOf(shaderDescriptor9);
                at<s32>(&string2, 44) = 0;
                at<s32>(&string2, 48) = 0;
                auto* shaderDescriptor10 = advance(shaderDescriptor9, 1);
                ShaderDescriptor* shaderDescriptor11{};
                for (;;) {
                    shaderDescriptor11 = advance(shaderDescriptor9, 1);
                    if (s32(shaderDescriptor9->table[0]) == 0) break;
                    shaderDescriptor9 = shaderDescriptor11;
                }
                exe::NativeString_Resize(advance(&string2, 44), s32(addressOf(shaderDescriptor11) - addressOf(shaderDescriptor10)), 1);
                SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(at<s32>(&string2, 48));
                if (sizedStoragePool4) std::memcpy(sizedStoragePool4, pointer<void>(at<s32>(&string2, 24)), u32(at<s32>(&string2, 44) + 1));
                if (at<s32>(&string2, 44) != 0) {
                    ShaderDescriptor* shaderDescriptor12 = pointer<ShaderDescriptor>(at<s32>(&string2, 8));
                    at<s32>(&string2, 24) = addressOf(shaderDescriptor12);
                    exe::NativeString_Resize(advance(&string2, 8), &shaderDescriptor12->table[at<s32>(&string2, 44)], 1);
                    std::memcpy(pointer<void>(at<s32>(&string2, 12) + at<s32>(&string2, 24)), sizedStoragePool4, u32(at<s32>(&string2, 44)));
                }
                if (sizedStoragePool4) {
                    const s32 value8 = at<s32>(&string2, 44) + 1;
                    auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, sizedStoragePool4, value8, 1);
                }
                auto* fromUnsigned2 = exe::NativeString_FromUnsigned(advance(&string2, 76), 3);
                at<s32>(&string2, 24) = addressOf(fromUnsigned2);
                Object_2* length3 = pointer<Object_2>(fromUnsigned2->length);
                if (length3) {
                    ShaderDescriptor* shaderDescriptor13 = pointer<ShaderDescriptor>(at<s32>(&string2, 8));
                    at<s32>(&string2, 16) = addressOf(shaderDescriptor13);
                    exe::NativeString_Resize(advance(&string2, 8), &length3->items_0[s32(addressOf(shaderDescriptor13))], 1);
                    std::memcpy(pointer<void>(at<s32>(&string2, 12) + at<s32>(&string2, 16)), pointer<void>(at<s32>(pointer<u8>(at<s32>(&string2, 24)), 4)), addressOf(length3));
                }
                advance(&string2, 76)->destroy();
                ShaderDescriptor* shaderDescriptor14 = pointer<ShaderDescriptor>(at<s32>(&string2, 20));
                auto* materialProgram2 = exe::ShaderBuilder_CreateMaterialProgram(materialEffect3, construct4, shaderDescriptor14, 1, shaderDescriptor14->field_108, 0, advance(&string2, 8), value, 3);
                materialEffect3->materialPass_138.address = addressOf(materialProgram2);
                if (!materialProgram2) {
                    callVirtual(shaderDescriptor14, 0 /* ScalarDelete */, {1});
                    callVirtual(construct4, 0 /* ScalarDelete */, {1});
                    advance(&string2, 8)->destroy();
                    string2.destroy();
                    sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string2, 56));
                    if (!sizedStoragePool2) {
                        leave2 = true;
                        break;
                    }
                    value4 = at<s32>(&string2, 52);
                    break;
                }
                callVirtual(materialProgram2, 3 /* FinalizeCanonicalStates */);
                exe::MaterialPass_SetEffectOwner(materialEffect3->materialPass_138, materialEffect3);
                materialEffect3->materialPass_D0.address = materialEffect3->materialPass_138.address;
                hold(materialEffect3->materialPass_138.get());
                callVirtual(shaderDescriptor14, 0 /* ScalarDelete */, {1});
                callVirtual(construct4, 0 /* ScalarDelete */, {1});
                advance(&string2, 8)->destroy();
                string2.destroy();
                advance(&string2, 52)->destroy();
            }
            advance(&string2, 36)->destroy();
            return true;
        }
        callVirtual(construct2, 0 /* ScalarDelete */, {1});
        advance(&string2, 28)->destroy();
        sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string2, 48));
        if (!sizedStoragePool2) {
            leave2 = true;
        }
        else {
            value4 = at<s32>(&string2, 44);
        }
    } while (false);
    if (!leave2) {
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, sizedStoragePool2, value4 + 1, 1);
    }
    advance(&string2, 36)->destroy();
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_MaterialEffect_LoadDescriptorAndModePrograms), "auto_effects", "MaterialEffect_LoadDescriptorAndModePrograms", GAME_MEMBER(MaterialEffect_LoadDescriptorAndModePrograms)},
};
extern "C" const x32::Fn k3a_00B45EE0 = GAME_MEMBER(MaterialEffect_LoadDescriptorAndModePrograms); extern "C" void k3_00B45EE0(x32::Cpu& c) { k3a_00B45EE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
