// xeffectsb01350y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb01350y_calls.h"

namespace game::xeffectsb01350y {
namespace {
// B01350
// to polish: 10 places without a name
bool ParticleType_LoadTexture(ParticleType* self, s32 extra, ParticleTexture* particleTexture) {
    if (particleTexture) {
        auto* particleTexture3 = advance(particleTexture, 1);
        auto* particleTexture4 = particleTexture;
        ParticleTexture* particleTexture5{};
        for (;;) {
            particleTexture5 = advance(particleTexture4, 1);
            if (particleTexture4->field_0 == 0) break;
            particleTexture4 = particleTexture5;
        }
        if (particleTexture5 != particleTexture3) {
            auto* particleTypeRecords = &self->field_68;
            exe::ParticleTypeRecords_Clear(particleTypeRecords);
            auto* item = exe::TextureAtlas_FindItem(g_F8C26C, particleTexture);
            struct { String part; u8 rest[28]; } string_{};
            String& string = string_.part;
            if (!item) {
                exe::NativeString_Assign(&string, particleTexture);
                auto* result = callVirtual<Object_7*>(g_F8D394.get(), 25, {&string, 0});
                string.destroy();
                at<float>(&string, 8) = 0.0f;
                at<float>(&string, 12) = 0.0f;
                at<float>(&string, 16) = 1.0f;
                at<float>(&string, 20) = 1.0f;
                exe::function_C2DFCE(advance(&string, 24), advance(&string, 8), 4);
                exe::ParticleTypeRecords_Append(particleTypeRecords, advance(&string, 8));
                letGo(result);
            }
            else {
                exe::ParticleTypeRecords_Append(particleTypeRecords, exe::ParticleUvRecord_Construct(advance(&string, 8), &item->field_14, &item->field_1C));
            }
            const s32 countFrames = exe::ParticleTexture_CountFrames(particleTexture, extra);
            if (countFrames > 1) {
                exe::ParticleTypeRecords_Reserve(particleTypeRecords, countFrames);
                s32 value = 1;
                ParticleTexture particleTexture2{};
                struct { ParticleUvRecord part; u8 rest[8]; } particleUvRecord_{};
                ParticleUvRecord& particleUvRecord = particleUvRecord_.part;
                bool leave{};
                for (;;) {
                    exe::ParticleTexture_ConstructFrameName(&particleTexture2, particleTexture, value);
                    auto* particleTexture_4 = particleTexture2.particleTexture_4.get();
                    if (!particleTexture_4) particleTexture_4 = pointer<ParticleTexture>(game::exe::var::data::data_F8D37C);
                    auto* item2 = exe::TextureAtlas_FindItem(g_F8C26C, particleTexture_4);
                    leave = false;
                    if (!item2) break;
                    particleUvRecord.field_0 = item2->field_14;
                    particleUvRecord.field_4 = item2->field_18;
                    particleUvRecord.field_8 = item2->field_1C;
                    particleUvRecord.field_C = item2->field_20;
                    exe::function_C2DFCE(&particleUvRecord.field_10, &particleUvRecord, 4);
                    exe::ParticleTypeRecords_Append(particleTypeRecords, &particleUvRecord);
                    as<String>(&particleTexture2)->destroy();
                    ++value;
                    if (value >= countFrames) {
                        leave = true;
                        break;
                    }
                }
                if (!leave) as<String>(&particleTexture2)->destroy();
            }
            s32 value_54 = self->field_54;
            const s32 value2 = self->field_6C - 1;
            if (value_54 >= value2) value_54 = value2;
            self->field_54 = value_54;
            s32 value_50 = self->field_50;
            if (value_54 < value_50) value_50 = value_54;
            self->field_50 = value_50;
            return true;
        }
    }
    return false;
}

// B2C2D0
// to polish: block left with break, long
Object_13* TextureManager_LoadFromFile(String* string, s32 arg2) {
    struct { Object_8 part; u8 rest[4]; } local_{};
    Object_8& local = local_.part;
    local.field_18 = 0;
    local.field_1C.length = 0;
    local.field_1C.characters.address = 0;
    local.field_1C.assign(*string);
    auto* result = callVirtual<Stream*>(g_109CEEC.get(), 1, {&local.field_1C, 2});
    bool yes{};
    char* characters{};
    if (!callVirtual<bool>(result, 6)) {
        callVirtual(result, 1, {1});
        characters = local.field_1C.characters.get();
        yes = !characters;
    }
    else {
        auto* convertToMemory = exe::Stream_ConvertToMemory(result);
        local.field_C.address = addressOf(convertToMemory);
        letGo(result);
        bool leave = false;
        do {
            local.field_0 = 0;
            local.field_8.address = 0;
            auto* d3D9Texture_1A10 = g_F8D394->d3D9Texture_1A10.get();
            local.d3D9Texture_10.address = addressOf(d3D9Texture_1A10);
            const s32 result2 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
            exe::function_C2DFEC(exe::MemoryStream_GetData(convertToMemory), result2, &local.field_34);
            const s32 value_48 = local.field_48;
            s32 value_40 = local.field_40;
            if (value_48 == 3) {
                local.field_4 = -1;
                local.field_18 = local.field_34;
                local.field_14 = local.field_38;
                if (g_108D6DC != 0) {
                    auto* renderer = g_F8D394.get();
                    local.renderer_28.address = addressOf(renderer);
                    local.field_24 = exe::Renderer_EnterOptionalGuard(renderer);
                }
                s32 value{};
                do {
                    if (u32(local.field_40) > 1u && g_F8D394->field_1D84 != 0u) {
                        u32 value2{};
                        do {
                            exe::NativeString_Assign(&local.field_2C, kText_detail_dds);
                            if (!exe::NativeString_NotEqualCaseInsensitive(string, &local.field_2C)) {
                                value2 = 0u;
                            }
                            else {
                                auto* characters2 = string->characters.get();
                                if (characters2) {
                                    const s32 strstr = exe::strstr(characters2, kText_noseart);
                                    if (strstr != 0 && strstr - s32(string->characters.address) != -1) {
                                        value2 = 0u;
                                        break;
                                    }
                                }
                                auto* characters3 = string->characters.get();
                                if (characters3) {
                                    const s32 strstr2 = exe::strstr(characters3, kText_interface_textures_gui_units);
                                    if (strstr2 != 0 && strstr2 - s32(string->characters.address) != -1) {
                                        value2 = 0u;
                                        break;
                                    }
                                }
                                value2 = 0x1000000u;
                            }
                        } while (false);
                        exe::NativeString_DestroyStorage(&local.field_2C);
                        if (value2 >> 24 != 0u) {
                            const u32 value_1D84 = g_F8D394->field_1D84;
                            const s32 value3 = u32(local.field_34) >> s32(value_1D84 & 0x1Fu);
                            local.field_4 = value3;
                            if (value3 <= 1) local.field_4 = 1;
                            value = u32(local.field_38) >> s32(value_1D84 & 0x1Fu);
                            if (value <= 1) value = 1;
                            value_40 -= s32(value_1D84);
                            local.field_18 = local.field_4;
                            local.field_14 = value;
                            if (value_40 > 1) break;
                            value_40 = 1;
                            break;
                        }
                    }
                    value = -1;
                } while (false);
                const s32 value4 = local.field_44 != 20 ? 0 : 21;
                const s32 value_4 = local.field_4;
                const s32 result3 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
                const s32 data = exe::MemoryStream_GetData(convertToMemory);
                const s32 result4 = exe::function_C2DFE6(local.d3D9Texture_10, data, result3, value_4, value, value_40, 0, value4, 1, 0x70004, -1, 0, 0, 0, &local);
                if (local.field_0 == 0) {
                    if (result4 == 0 || result4 == -0x7789FE84 || result4 == -0x7FF8FFF2) break;
                    exe::D3D9Renderer_RecreateDevice(g_F8D394);
                    const s32 value_42 = local.field_4;
                    const s32 result5 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
                    const s32 data2 = exe::MemoryStream_GetData(convertToMemory);
                    exe::function_C2DFE6(local.d3D9Texture_10, data2, result5, value_42, value, value_40, 0, value4, 1, 0x70004, -1, 0, 0, 0, &local);
                    if (local.field_0 == 0) break;
                }
                auto* allocateCanonicalSlot = exe::D3D9Texture2DPool_AllocateCanonicalSlot();
                local.d3D9Texture_10.address = addressOf(allocateCanonicalSlot);
                Object_13* constructFromLoaded2D{};
                if (!allocateCanonicalSlot) {
                    constructFromLoaded2D = nullptr;
                }
                else {
                    constructFromLoaded2D = exe::D3D9Texture_ConstructFromLoaded2D(allocateCanonicalSlot, string, local.field_0, local.field_18, local.field_14, 0);
                }
                exe::ReferenceSlot_Assign(advance(constructFromLoaded2D, 76), &local.field_C);
                constructFromLoaded2D->field_3C = value_40;
                if (arg2 != 0) call(u32(arg2), constructFromLoaded2D);
                local.field_8.address = addressOf(constructFromLoaded2D);
                constructFromLoaded2D->field_24 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
            }
            else {
                Object_13* constructNamed{};
                ReferenceSlot* referenceSlot{};
                if (value_48 == 5) {
                    if (g_108D6DC != 0) {
                        auto* renderer2 = g_F8D394.get();
                        local.renderer_28.address = addressOf(renderer2);
                        local.field_24 = exe::Renderer_EnterOptionalGuard(renderer2);
                    }
                    const s32 result6 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
                    const s32 result7 = exe::function_C2DFE0(d3D9Texture_1A10, exe::MemoryStream_GetData(convertToMemory), result6, &local);
                    if (local.field_0 == 0) {
                        if (result7 == 0 || result7 == -0x7789FE84 || result7 == -0x7FF8FFF2) break;
                        exe::D3D9Renderer_RecreateDevice(g_F8D394);
                        const s32 result8 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
                        exe::function_C2DFE0(d3D9Texture_1A10, exe::MemoryStream_GetData(convertToMemory), result8, &local);
                        if (local.field_0 == 0) break;
                    }
                    auto* allocate2 = exe::CubeTexturePool_Allocate();
                    if (!allocate2) {
                        referenceSlot = pointer<ReferenceSlot>(0x2C);
                        constructNamed = nullptr;
                    }
                    else {
                        constructNamed = exe::CubeTexture_ConstructNamed(allocate2, string, local.field_0, 0);
                        referenceSlot = as<ReferenceSlot>(advance(constructNamed, 44));
                    }
                }
                else {
                    if (value_48 != 4) {
                        leave = true;
                        break;
                    }
                    if (g_108D6DC != 0) {
                        auto* renderer3 = g_F8D394.get();
                        local.renderer_28.address = addressOf(renderer3);
                        local.field_24 = exe::Renderer_EnterOptionalGuard(renderer3);
                    }
                    const s32 result9 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
                    const s32 result10 = exe::function_C2DFDA(d3D9Texture_1A10, exe::MemoryStream_GetData(convertToMemory), result9, &local);
                    if (local.field_0 == 0) {
                        if (result10 == 0 || result10 == -0x7789FE84 || result10 == -0x7FF8FFF2) break;
                        exe::D3D9Renderer_RecreateDevice(g_F8D394);
                        const s32 result11 = callVirtual<s32>(convertToMemory, 12 /* GetSize */);
                        exe::function_C2DFDA(d3D9Texture_1A10, exe::MemoryStream_GetData(convertToMemory), result11, &local);
                        if (local.field_0 == 0) break;
                    }
                    auto* allocateActualPoolSlot = exe::NativeVolumeTexture_AllocateActualPoolSlot();
                    if (!allocateActualPoolSlot) {
                        constructNamed = nullptr;
                    }
                    else {
                        constructNamed = exe::VolumeTexture_ConstructNamed(allocateActualPoolSlot, string, local.field_0, 0);
                    }
                    referenceSlot = as<ReferenceSlot>(advance(constructNamed, 48));
                }
                exe::ReferenceSlot_Assign(referenceSlot, &local.field_C);
                local.field_8.address = addressOf(constructNamed);
            }
        } while (false);
        if (!leave && g_108D6DC != 0) {
            const s32 value5 = at<s32>(&local, 36);
            exe::Renderer_LeaveOptionalGuard(local.renderer_28, value5);
        }
        letGo(convertToMemory);
        characters = local.field_1C.characters.get();
        if (local.field_0 != 0) {
            if (characters) {
                const s32 value6 = local.field_1C.length + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value6, 1);
            }
            return local.field_8.get();
        }
        yes = !characters;
    }
    if (!yes) {
        const s32 value7 = local.field_1C.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value7, 1);
    }
    return nullptr;
}

// ---- functions whose arguments come in registers
void enter_B01350(Cpu& c) { enterPrivate(c, 1, [&] { return ParticleType_LoadTexture(incoming<ParticleType*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<ParticleTexture*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_ParticleType_LoadTexture), "auto_effects", "ParticleType_LoadTexture", enter_B01350},
    {EXE_ROW(fn::effects::TextureManager_LoadFromFile), "auto_effects", "TextureManager_LoadFromFile", GAME_STDCALL(TextureManager_LoadFromFile)},
};
const bool installed = install(rows);
}  // namespace
}
