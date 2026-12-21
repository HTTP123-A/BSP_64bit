#include "own/camera_input/lens.h"
// xmenu5012f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5012f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5012f0e {
namespace {
// 501A50
Object_6* TMPL_Rec6C_CopyConstruct(Object_6* self, Object_7* object) {
    const s32 global_CE221C = g_CE221C;
    self->field_0 = 0;
    const s32 value_0 = object->field_0;
    if (value_0 != 0) {
        self->field_0 = value_0;
        call(u32(global_CE221C), 0, {value_0 + 4});
    }
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = 0;
    const s32 value_14 = object->field_14;
    if (value_14 != 0) {
        self->field_14 = value_14;
        call(u32(global_CE221C), 0, {value_14 + 4});
    }
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    auto* string = &self->field_28;
    auto* string2 = &object->field_28;
    self->field_24 = object->field_24;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_30;
    auto* string4 = &object->field_30;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    auto* string5 = &self->field_38;
    auto* string6 = &object->field_38;
    string5->length = 0;
    string5->characters.address = 0;
    string5->assign(*string6);
    self->field_40 = object->field_40;
    self->field_44 = object->field_44;
    self->field_45 = object->field_45;
    self->field_46 = object->field_46;
    auto* string7 = &self->field_4C;
    auto* string8 = &object->field_4C;
    self->field_48 = object->field_48;
    string7->length = 0;
    string7->characters.address = 0;
    string7->assign(*string8);
    auto* string9 = &self->field_54;
    auto* string10 = &object->field_54;
    string9->length = 0;
    string9->characters.address = 0;
    string9->assign(*string10);
    auto* string11 = &self->field_5C;
    auto* string12 = &object->field_5C;
    string11->length = 0;
    string11->characters.address = 0;
    string11->assign(*string12);
    auto* string13 = &self->field_64;
    auto* string14 = &object->field_64;
    string13->length = 0;
    string13->characters.address = 0;
    string13->assign(*string14);
    return self;
}

// 501E10
s32 TMPL_Copy_N6C(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 108;
    const s32 value2 = value * 108 + arg3;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 108) exe::TacticalLibraryEntry_Assign(i + value3, i);
    return value2;
}

// 501EA0
s32 TMPL_CopyBackward_N6C(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 108;
    const s32 value2 = arg3 - value * 108;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 108;
            exe::TacticalLibraryEntry_Assign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 5020A0
void AwardRecord_Destroy(AwardRecord* self) {
    exe::AwardRecord_DestroyActualStorage(&self->field_8);
    as<String>(self)->destroy();
}

// 502110
AwardRecord* AwardRecord_ConstructList(AwardRecord* self) {
    self->text00 = 0;
    self->field_4 = 0;
    auto* awardRecord = as<AwardRecord>(&self->field_8);
    awardRecord->field_4 = exe::function_4870F0();
    awardRecord->field_8 = 0;
    return self;
}

// 502480
// to polish: long
void TacticalLibraryPreview_SetupEnvironment(TacticalLibraryPreview* self) {
    if (self->field_4B8 != 0) return;
    const s32 allocate2 = addressOf(allocate(184u));
    String string2{};
    string2.length = allocate2;
    s32 construct{};
    if (allocate2 == 0) {
        construct = 0;
    }
    else {
        construct = exe::OceanEnvironment_Construct(allocate2, self->field_C, 0);
    }
    self->field_4B8 = construct;
    SceneEnvironmentBlock sceneEnvironmentBlock{};
    exe::SceneEnvironmentBlock_ConstructDefault(&sceneEnvironmentBlock);
    exe::NativeString_Resize(&sceneEnvironmentBlock.field_208, 27, 0);
    const s32 characters = sceneEnvironmentBlock.field_208.characters.address;
    if (characters != 0) {
        std::memcpy(pointer<void>(characters), pointer<void>(kText_hdr_RCS_usn_04_Defend_G_dds), u32(sceneEnvironmentBlock.field_208.length));
    }
    exe::NativeString_Resize(&sceneEnvironmentBlock.field_210, 33, 0);
    const s32 characters2 = sceneEnvironmentBlock.field_210.characters.address;
    if (characters2 != 0) {
        std::memcpy(pointer<void>(characters2), pointer<void>(kText_hdr_RCS_usn_04_Defend_G_ocean_dds), u32(sceneEnvironmentBlock.field_210.length));
    }
    exe::NativeString_Resize(&sceneEnvironmentBlock.field_218, 9, 0);
    const s32 characters3 = sceneEnvironmentBlock.field_218.characters.address;
    if (characters3 != 0) {
        std::memcpy(pointer<void>(characters3), pointer<void>(kText_white_tga), u32(sceneEnvironmentBlock.field_218.length));
    }
    exe::NativeString_Resize(&sceneEnvironmentBlock.field_234, 9, 0);
    const s32 characters4 = sceneEnvironmentBlock.field_234.characters.address;
    if (characters4 != 0) {
        std::memcpy(pointer<void>(characters4), pointer<void>(kText_white_tga), u32(sceneEnvironmentBlock.field_234.length));
    }
    exe::NativeString_Resize(&sceneEnvironmentBlock.field_23C, 9, 0);
    const s32 characters5 = sceneEnvironmentBlock.field_23C.characters.address;
    if (characters5 != 0) {
        std::memcpy(pointer<void>(characters5), pointer<void>(kText_white_tga), u32(sceneEnvironmentBlock.field_23C.length));
    }
    exe::NativeString_Resize(&sceneEnvironmentBlock.field_244, 9, 0);
    const s32 characters6 = sceneEnvironmentBlock.field_244.characters.address;
    if (characters6 != 0) {
        std::memcpy(pointer<void>(characters6), pointer<void>(kText_white_tga), u32(sceneEnvironmentBlock.field_244.length));
    }
    exe::NativeString_Resize(&sceneEnvironmentBlock.field_24C, 9, 0);
    const s32 characters7 = sceneEnvironmentBlock.field_24C.characters.address;
    if (characters7 != 0) {
        std::memcpy(pointer<void>(characters7), pointer<void>(kText_white_tga), u32(sceneEnvironmentBlock.field_24C.length));
    }
    exe::NativeString_Resize(&sceneEnvironmentBlock.field_254, 9, 0);
    const s32 characters8 = sceneEnvironmentBlock.field_254.characters.address;
    if (characters8 != 0) {
        std::memcpy(pointer<void>(characters8), pointer<void>(kText_white_tga), u32(sceneEnvironmentBlock.field_254.length));
    }
    exe::NativeString_Assign(&string2, kText_ReflectionCubeMap);
    exe::WorldParameterTable_SetString(g_F8D434, &string2, &sceneEnvironmentBlock.field_208);
    string2.destroy();
    exe::NativeString_Assign(&string2, kText_StaticShadowTexture);
    exe::WorldParameterTable_SetString(g_F8D434, &string2, &sceneEnvironmentBlock.field_254);
    string2.destroy();
    sceneEnvironmentBlock.field_D4 = optics::menuFogStart;
    sceneEnvironmentBlock.field_D8 = optics::menuFogEnd;
    sceneEnvironmentBlock.field_DC = 0.0f;
    sceneEnvironmentBlock.field_E0 = optics::menuFogHeight;
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    string.length = bitsOf(0.2471f);
    const s32 length2 = string.length;
    string.characters.address = bitsOf(0.3765f);
    const s32 characters9 = string.characters.address;
    at<float>(&string, 8) = 0.5451f;
    TacticalLibraryScreen* tacticalLibraryScreen = pointer<TacticalLibraryScreen>(at<s32>(&string, 8));
    string.length = bitsOf(0.0715f);
    string.characters.address = bitsOf(0.101f);
    at<float>(&string, 8) = 0.1227f;
    sceneEnvironmentBlock.field_80 = length2;
    sceneEnvironmentBlock.field_84 = characters9;
    const s32 length3 = string.length;
    string.length = bitsOf(0.2353f);
    sceneEnvironmentBlock.field_1B0 = 0.5f;
    sceneEnvironmentBlock.tacticalLibraryScreen_88.address = addressOf(tacticalLibraryScreen);
    const s32 characters10 = string.characters.address;
    string.characters.address = bitsOf(0.2392f);
    at<float>(&string, 12) = 1.0f;
    sceneEnvironmentBlock.field_8C = at<s32>(&string, 12);
    TacticalLibraryScreen* tacticalLibraryScreen2 = pointer<TacticalLibraryScreen>(at<s32>(&string, 8));
    at<float>(&string, 8) = 0.1882f;
    sceneEnvironmentBlock.field_90.field_4 = characters10;
    const s32 length4 = string.length;
    string.length = bitsOf(0.069f);
    sceneEnvironmentBlock.field_90.field_0 = length3;
    at<float>(&string, 12) = 1.0f;
    sceneEnvironmentBlock.field_90.tacticalLibraryScreen_8.address = addressOf(tacticalLibraryScreen2);
    const s32 characters11 = string.characters.address;
    string.characters.address = bitsOf(0.0877f);
    sceneEnvironmentBlock.field_90.field_C = at<s32>(&string, 12);
    TacticalLibraryScreen* tacticalLibraryScreen3 = pointer<TacticalLibraryScreen>(at<s32>(&string, 8));
    at<float>(&string, 8) = 0.0988f;
    at<float>(&string, 12) = 1.0f;
    sceneEnvironmentBlock.field_90.field_10 = length4;
    const s32 value = at<s32>(&string, 12);
    sceneEnvironmentBlock.field_A4 = characters11;
    const s32 length5 = string.length;
    string.length = bitsOf(0.0353f);
    sceneEnvironmentBlock.tacticalLibraryScreen_A8.address = addressOf(tacticalLibraryScreen3);
    const s32 characters12 = string.characters.address;
    at<float>(&string, 12) = 1.0f;
    sceneEnvironmentBlock.field_AC = value;
    sceneEnvironmentBlock.field_B0 = length5;
    string.characters.address = bitsOf(0.0588f);
    sceneEnvironmentBlock.field_D0 = optics::menuFogDensity;
    sceneEnvironmentBlock.field_B4 = characters12;
    sceneEnvironmentBlock.tacticalLibraryScreen_B8.address = at<s32>(&string, 8);
    sceneEnvironmentBlock.field_BC = at<s32>(&string, 12);
    at<float>(&string, 8) = 0.102f;
    at<float>(&string, 12) = 1.0f;
    sceneEnvironmentBlock.field_C0 = string.length;
    sceneEnvironmentBlock.field_C4 = string.characters.address;
    auto* camera_10 = self->camera_10.get();
    sceneEnvironmentBlock.tacticalLibraryScreen_C8.address = at<s32>(&string, 8);
    sceneEnvironmentBlock.field_CC = at<s32>(&string, 12);
    exe::SystemFogOwner_SetColor08(optics::fogAddress(camera_10), &sceneEnvironmentBlock.field_80);
    u32 value2 = 0u;
    auto* object = &sceneEnvironmentBlock.field_90;
    do {
        exe::SystemFogOwner_SetDirectionalColor28(optics::fogAddress(self->camera_10.get()), object, value2);
        ++value2;
        object = advance(object, 16);
    } while (value2 < 4u);
    exe::Color_ConvertFloatRgbaToArgb(&string2, &sceneEnvironmentBlock.field_80);
    exe::Camera_SetClearColorWord(self->camera_10, string2.length);
    exe::SystemFogOwner_SetScalar68(optics::fogAddress(self->camera_10.get()), sceneEnvironmentBlock.field_D0);
    exe::SystemFogOwner_SetScalar6C(optics::fogAddress(self->camera_10.get()), sceneEnvironmentBlock.field_D4);
    exe::SystemFogOwner_SetScalar70(optics::fogAddress(self->camera_10.get()), sceneEnvironmentBlock.field_D8);
    exe::SystemFogOwner_SetScalar78(optics::fogAddress(self->camera_10.get()), sceneEnvironmentBlock.field_DC);
    auto* systemFogOwner_184 = static_cast<SystemFogOwner*>(optics::camera(self->camera_10.get()).fog);
    exe::SystemFogOwner_SetScalar74(systemFogOwner_184, sceneEnvironmentBlock.field_E0);
    sceneEnvironmentBlock.field_260 = 5e+02f;
    sceneEnvironmentBlock.field_264 = 2.5e+02f;
    sceneEnvironmentBlock.field_270 = 1.0f;
    sceneEnvironmentBlock.field_274 = 1.0f;
    sceneEnvironmentBlock.field_268 = 2e+01f;
    sceneEnvironmentBlock.field_278 = 1.0f;
    if (sceneEnvironmentBlock.field_280.length != 20) {
        const s32 allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(systemFogOwner_184), 21, 1);
        sceneEnvironmentBlock.field_280.destroy();
        sceneEnvironmentBlock.field_280.characters.address = allocateBlock;
        sceneEnvironmentBlock.field_280.length = 20;
        pointer<char>(allocateBlock)[20] = 0;
    }
    const s32 characters13 = sceneEnvironmentBlock.field_280.characters.address;
    if (characters13 != 0) {
        std::memcpy(pointer<void>(characters13), pointer<void>(kText_oceannormalmap04_tga), u32(sceneEnvironmentBlock.field_280.length));
    }
    if (sceneEnvironmentBlock.field_1C.length != 9) {
        const s32 allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 10, 1);
        sceneEnvironmentBlock.field_1C.destroy();
        sceneEnvironmentBlock.field_1C.characters.address = allocateBlock2;
        sceneEnvironmentBlock.field_1C.length = 9;
        pointer<char>(allocateBlock2)[9] = 0;
    }
    const s32 characters14 = sceneEnvironmentBlock.field_1C.characters.address;
    if (characters14 != 0) {
        std::memcpy(pointer<void>(characters14), pointer<void>(kText_white_tga), u32(sceneEnvironmentBlock.field_1C.length));
    }
    if (sceneEnvironmentBlock.field_24.length != 9) {
        const s32 allocateBlock3 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 10, 1);
        sceneEnvironmentBlock.field_24.destroy();
        sceneEnvironmentBlock.field_24.characters.address = allocateBlock3;
        sceneEnvironmentBlock.field_24.length = 9;
        pointer<char>(allocateBlock3)[9] = 0;
    }
    const s32 characters15 = sceneEnvironmentBlock.field_24.characters.address;
    if (characters15 != 0) {
        std::memcpy(pointer<void>(characters15), pointer<void>(kText_white_tga), u32(sceneEnvironmentBlock.field_24.length));
    }
    sceneEnvironmentBlock.field_10 = 1e+02f;
    sceneEnvironmentBlock.field_18 = 1e+02f;
    sceneEnvironmentBlock.field_14 = 0.02f;
    sceneEnvironmentBlock.field_0 = 1.0f;
    sceneEnvironmentBlock.field_4 = 1.0f;
    sceneEnvironmentBlock.field_8 = 0.0f;
    sceneEnvironmentBlock.field_C = 0;
    sceneEnvironmentBlock.field_154.field_0 = 0.3176f;
    sceneEnvironmentBlock.field_158 = 0.3176f;
    sceneEnvironmentBlock.field_15C = 0.3176f;
    exe::Color_LinearizeRgbGamma22(&sceneEnvironmentBlock.field_154);
    sceneEnvironmentBlock.field_1A0.field_0 = 1.0f;
    sceneEnvironmentBlock.field_1A4 = 1.0f;
    sceneEnvironmentBlock.field_1A8 = 1.0f;
    exe::Color_LinearizeRgbGamma22(&sceneEnvironmentBlock.field_1A0);
    sceneEnvironmentBlock.field_144 = 0.5f;
    sceneEnvironmentBlock.field_150 = 0.5f;
    sceneEnvironmentBlock.field_164.field_0 = 0.5098f;
    sceneEnvironmentBlock.field_148 = 0.01f;
    sceneEnvironmentBlock.field_168 = 0.5725f;
    sceneEnvironmentBlock.field_14C = 5.0f;
    sceneEnvironmentBlock.field_16C = 0.6f;
    exe::Color_LinearizeRgbGamma22(&sceneEnvironmentBlock.field_164);
    sceneEnvironmentBlock.field_174.field_0 = 0.1961f;
    sceneEnvironmentBlock.field_178 = 0.2392f;
    sceneEnvironmentBlock.field_17C = 0.2627f;
    exe::Color_LinearizeRgbGamma22(&sceneEnvironmentBlock.field_174);
    sceneEnvironmentBlock.field_104 = 8.5e+02f;
    sceneEnvironmentBlock.field_108 = 5e+01f;
    sceneEnvironmentBlock.field_10C = -2e+02f;
    sceneEnvironmentBlock.field_110 = -1.9e+02f;
    sceneEnvironmentBlock.field_114 = 2e+01f;
    sceneEnvironmentBlock.field_118.field_0 = 0.0667f;
    sceneEnvironmentBlock.field_11C = 0.0863f;
    sceneEnvironmentBlock.field_120 = 0.1176f;
    sceneEnvironmentBlock.field_124 = 0.7f;
    exe::Color_LinearizeRgbGamma22(&sceneEnvironmentBlock.field_118);
    sceneEnvironmentBlock.field_1B0 = 0.5f;
    sceneEnvironmentBlock.field_1B4 = 2.0f;
    sceneEnvironmentBlock.field_1B8 = 1e+01f;
    sceneEnvironmentBlock.field_1BC = 5e+01f;
    sceneEnvironmentBlock.field_1C0 = 2.3f;
    sceneEnvironmentBlock.field_1C4 = 7e+01f;
    sceneEnvironmentBlock.field_1C8 = 2e+01f;
    sceneEnvironmentBlock.field_1E4.field_0 = 0.0f;
    sceneEnvironmentBlock.field_1E8 = 0.0f;
    sceneEnvironmentBlock.field_1EC = 0.6275f;
    exe::Color_LinearizeRgbGamma22(&sceneEnvironmentBlock.field_1E4);
    const s32 value_44 = sceneEnvironmentBlock.field_44;
    sceneEnvironmentBlock.field_1D4 = 0.2f;
    sceneEnvironmentBlock.field_114 = 0.2f;
    sceneEnvironmentBlock.field_DC = 0.0f;
    sceneEnvironmentBlock.field_E0 = 0.0f;
    sceneEnvironmentBlock.field_E4 = -1.2e+02f;
    sceneEnvironmentBlock.field_4C = 0.4f;
    sceneEnvironmentBlock.field_54 = 25.0f;
    sceneEnvironmentBlock.field_104 = 8.5e+02f;
    sceneEnvironmentBlock.field_58 = 1.3f;
    sceneEnvironmentBlock.field_108 = 0.5f;
    sceneEnvironmentBlock.field_2C = 0.3f;
    sceneEnvironmentBlock.field_1CC = 12.0f;
    sceneEnvironmentBlock.field_10C = -2e+02f;
    sceneEnvironmentBlock.field_30 = 1e+02f;
    sceneEnvironmentBlock.field_1D0 = 1.5f;
    sceneEnvironmentBlock.field_110 = -1.9e+02f;
    sceneEnvironmentBlock.field_34 = 0.6f;
    sceneEnvironmentBlock.field_1D8 = 2.0f;
    sceneEnvironmentBlock.field_1DC = 2.0f;
    sceneEnvironmentBlock.field_D4 = optics::previewFogStart;
    sceneEnvironmentBlock.field_38 = 6e+01f;
    sceneEnvironmentBlock.field_1E0 = 1.0f;
    sceneEnvironmentBlock.field_22C = 1.0f;
    sceneEnvironmentBlock.field_230 = 1.0f;
    sceneEnvironmentBlock.field_D0 = optics::menuFogDensity;
    sceneEnvironmentBlock.field_D8 = optics::menuFogEnd;
    sceneEnvironmentBlock.field_50 = 1.0f;
    sceneEnvironmentBlock.field_5C = 1.0f;
    sceneEnvironmentBlock.field_3C = 3.0f;
    sceneEnvironmentBlock.field_40 = 1.0f;
    if (value_44 == 0) {
        const s32 value_48 = sceneEnvironmentBlock.field_48;
        if (value_48 != 0) std::memcpy(pointer<void>(value_48), pointer<void>(game::exe::var::strings::empty), 0u);
    }
    else {
        const s32 value_482 = sceneEnvironmentBlock.field_48;
        if (value_482 != 0) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(value_482);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_482, value_44 + 1, 1);
        }
        sceneEnvironmentBlock.field_48 = 0;
        sceneEnvironmentBlock.field_44 = 0;
    }
    exe::FUN(self->field_4B8, &sceneEnvironmentBlock);
    String string3{};
    string3.construct(pointer<char>(kText_sky_069));
    if (g_F88A0C != 0) {
        string2.construct(pointer<char>(kText_HDR));
        const s32 characters16 = string2.characters.address;
        auto* concat = exe::NativeString_Concat(&string2, &string, &string3);
        string3.assign(*concat);
        string.destroy();
        if (characters16 != 0) {
            void* p = pointer<void>(string2.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters16, p, 1);
        }
    }
    const s32 allocate3 = addressOf(allocate(64u));
    string2.length = allocate3;
    Atmosphere* construct2{};
    if (allocate3 == 0) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::Atmosphere_Construct(allocate3, self->field_C, &string3);
    }
    self->atmosphere_4BC.address = addressOf(construct2);
    exe::SkyBox_SetRotationDegrees(exe::Atmosphere_GetSkyBox(construct2), 7e+01f);
    exe::SkyBox_SetLuminance(exe::Atmosphere_GetSkyBox(self->atmosphere_4BC), s32(floatBits(0.8f)));
    callVirtual(g_F8D394.get(), 72);
    string3.destroy();
    exe::SceneRecordHeader_Destruct(&sceneEnvironmentBlock);
}

// 503250
void TacticalLibraryScreen_RefreshUnlockRows(TacticalLibraryScreen* self, s32 arg1) {
    auto* listbox = self->listbox.get();
    String string{};
    String string2{};
    String string3{};
    s32* p{};
    for (s32 i = 0; i < listbox->rowCount; ++i) {
        auto* inst = exe::STL_inst(listbox, i);
        auto* result = callVirtual<Object_17*>(inst, 10 /* GetCurrentNodeName */);
        s32 value_4 = result->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
        const s32 result2 = exe::function_BF8417(value_4);
        if (result2 != -1 && result2 != 99999) {
            const s32 view = self->view;
            if (view == 5) {
                checked::checkIndex<44>(advance(self, 0x45C), result2);
                p = pointer<s32>(result2 * 44 + self->field_460);
            }
            else if (view == 6) {
                checked::checkIndex<44>(advance(self, 0x46C), result2);
                p = pointer<s32>(result2 * 44 + self->field_470);
            }
            s32 p2{};
            if (inst == exe::function_A9CA00(self->listbox)) {
                p2 = arg1;
            }
            else {
                p2 = *p;
            }
            exe::TacticalLibrary_FindEntryById(self, p2);
            string.length = 0;
            string.characters.address = 0;
            if (self->view == 6 && p2 == -1) {
                exe::NativeString_AssignCString(&string, kText_FE_unitlib_nounlock);
            }
            else {
                exe::VehicleClassLua_GetNameOrNoUnlock(p2, &string);
            }
            if (self->view == 5 && p2 != *p) {
                auto* constructPrefixedHeader = exe::NativeString_ConstructPrefixedHeader(&string3, kText_x, inst, &string);
                string.assign(*constructPrefixedHeader);
                string3.destroy();
            }
            string2.construct(pointer<char>(kText_MenuItem_Text));
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(inst, &string2, 1), inst, &string, -1.0f, 1);
            string2.destroy();
            string.destroy();
        }
        listbox = self->listbox.get();
    }
}

// 504870
void TMPL_RefPtrArray_PushBack(Object_18* self, Ref<Object_19>* to) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::TMPL_RefPtrArray_Reserve(self, value);
    }
    auto* p = as<Ref<Object_19>>(self->field_0.get() + self->field_4);
    if (p) {
        (*p).address = 0;
        auto* to2 = (*to).get();
        if (to2) {
            (*p).address = addressOf(to2);
            hold(to2);
        }
    }
    ++self->field_4;
}

// 504A20
void function_504A20(TacticalLibraryEntry* tacticalLibraryEntry, TacticalLibraryEntry* tacticalLibraryEntry2, s32 arg3) {
    for (; tacticalLibraryEntry != tacticalLibraryEntry2; tacticalLibraryEntry += 27) {
        exe::TacticalLibraryEntry_Assign(tacticalLibraryEntry, arg3);
    }
}

// 504AF0
void TMPL_Rec2C_Destroy(Object_22* object) {
    const s32 value_1C = object->field_1C;
    if (value_1C != 0) exe::free(value_1C);
    object->field_1C = 0;
    object->field_20 = 0;
    object->field_24 = 0;
    object->field_10.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::TMPL_Rec6C_CopyConstruct_00501a50), "auto_menu", "TMPL_Rec6C_CopyConstruct", GAME_MEMBER(TMPL_Rec6C_CopyConstruct)},
    {EXE_ROW(fn::other::TMPL_Copy_N6C_00501e10), "auto_menu", "TMPL_Copy_N6C", GAME_CDECL(TMPL_Copy_N6C)},
    {EXE_ROW(fn::menu::TMPL_CopyBackward_N6C), "auto_menu", "TMPL_CopyBackward_N6C", GAME_CDECL(TMPL_CopyBackward_N6C)},
    {EXE_ROW(fn::other::BSP_AwardRecord_Destroy), "auto_menu", "AwardRecord_Destroy", GAME_MEMBER(AwardRecord_Destroy)},
    {EXE_ROW(fn::other::BSP_AwardRecord_ConstructList), "auto_menu", "AwardRecord_ConstructList", GAME_MEMBER(AwardRecord_ConstructList)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryPreview_SetupEnvironment), "auto_menu", "TacticalLibraryPreview_SetupEnvironment", GAME_MEMBER(TacticalLibraryPreview_SetupEnvironment)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_RefreshUnlockRows), "auto_menu", "TacticalLibraryScreen_RefreshUnlockRows", GAME_MEMBER(TacticalLibraryScreen_RefreshUnlockRows)},
    {EXE_ROW(fn::other::TMPL_RefPtrArray_PushBack_00504870), "auto_menu", "TMPL_RefPtrArray_PushBack", GAME_MEMBER(TMPL_RefPtrArray_PushBack)},
    {EXE_ROW(fn::menu::fn_504A20), "auto_menu", "function_504A20", GAME_CDECL(function_504A20)},
    {EXE_ROW(fn::menu::TMPL_Rec2C_Destroy), "auto_menu", "TMPL_Rec2C_Destroy", GAME_STDCALL(TMPL_Rec2C_Destroy)},
};
extern "C" const x32::Fn k3a_00502480 = GAME_MEMBER(TacticalLibraryPreview_SetupEnvironment); extern "C" void k3_00502480(x32::Cpu& c) { k3a_00502480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00501A50 = GAME_MEMBER(TMPL_Rec6C_CopyConstruct); extern "C" void k3_00501A50(x32::Cpu& c) { k3a_00501A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00501E10 = GAME_CDECL(TMPL_Copy_N6C); extern "C" void k3_00501E10(x32::Cpu& c) { k3a_00501E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005020A0 = GAME_MEMBER(AwardRecord_Destroy); extern "C" void k3_005020A0(x32::Cpu& c) { k3a_005020A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00502110 = GAME_MEMBER(AwardRecord_ConstructList); extern "C" void k3_00502110(x32::Cpu& c) { k3a_00502110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00504A20 = GAME_CDECL(function_504A20); extern "C" void k3_00504A20(x32::Cpu& c) { k3a_00504A20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
