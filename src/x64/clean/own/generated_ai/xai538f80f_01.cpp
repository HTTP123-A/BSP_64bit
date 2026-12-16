// xai538f80f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai538f80f_calls.h"

namespace game::xai538f80f {
namespace {
// 538F80
// to polish: 57 places without a name, long
s32 HudFormationScreen_Register(HudFormationScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    self->field_164 = 0.0f;
    self->field_168 = 0;
    self->field_169 = 0;
    self->field_170 = 296;
    self->field_8C = 0;
    self->field_80 = 1.0f;
    self->field_95 = 0;
    self->field_94 = 0;
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    string2.construct(pointer<char>(kText_GUI_formation));
    self->guiWidget_98.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_GUI_classicons));
    self->guiWidget_9C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), -1, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_GUI_unit));
    self->guiWidget_A0.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), -1, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_GUI_formation_circle));
    self->guiWidget_A4.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), -1, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_GUI_formationOvrly));
    self->guiWidget_A8.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), -1, &string2, 1, 0));
    string2.destroy();
    string2.construct(pointer<char>(kText_ship_plane_agressive_Icon));
    self->guiListbox_D4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_ship_plane_defensive_Icon));
    self->guiListbox_D8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_form_line_Icon));
    self->guiListbox_E0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_form_side_Icon));
    self->guiListbox_E4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_form_gem_Icon));
    self->guiListbox_E8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_all_ship_leave_form_Icon));
    self->guiListbox_DC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_cancel_Icon));
    self->guiListbox_EC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_repair_hl_west_Icon));
    self->guiListbox_FC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_repair_hl_east_Icon));
    self->guiListbox_100.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_repair_hl_north_Icon));
    self->guiListbox_104.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_repair_hl_south_Icon));
    self->guiListbox_108.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_repair_hl_middle_Icon));
    self->guiListbox_10C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_repair_glass_Icon));
    self->guiListbox_F0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_repair_frame_Icon));
    self->guiListbox_F4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_info_Text));
    self->guiListbox_F8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_unit_name_Text));
    self->guiListbox_B8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_FlagJP_Icon));
    self->guiListbox_BC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_FlagUS_Icon));
    self->guiListbox_C0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_unit_payload_Icon));
    self->guiListbox_C4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_unit_HP_damage_Icon));
    self->guiListbox_C8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_unit_HP_healthy_Icon));
    self->guiListbox_CC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_unit_command_Icon));
    self->guiListbox_D0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A0, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_circle_Group));
    self->guiListbox_B0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_A4, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_map_class_Icon));
    self->guiListbox_B4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_9C, &string2, 1));
    string2.destroy();
    callVirtual(self->guiListbox_B4.get(), 13 /* SetVisible */, {0});
    string2.construct(pointer<char>(kText_Jobboldali_Listbox));
    self->guiListbox_AC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_98, &string2, 1));
    string2.destroy();
    exe::GuiListbox_SetListener(self->guiListbox_AC, &self->field_78);
    exe::GuiListbox_SetInputFilter(self->guiListbox_AC, kFunction_HudFormationScreen_ReadNavigationActions);
    callVirtual(self->guiListbox_AC.get(), 24 /* SetActive */, {1});
    self->field_1C = 2.0f;
    auto* simple3dScene = &self->field_8;
    self->field_20 = 1.0f - 0.0f;
    self->field_2C = 2;
    self->field_150 = 0.0f;
    self->field_14C = 0.0f;
    exe::Simple3dScene_Init(simple3dScene);
    auto* camera_10 = self->camera_10.get();
    exe::Camera_SetClearFlags(camera_10, 6);
    auto* singleton = exe::GameSettings_GetSingleton(camera_10);
    const float x_434 = singleton->field_434;
    Object_5 local{};
    local.field_4 = x_434;
    const float x_4 = local.field_4;
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 20) = 5;
    local.field_4 = x_4 + x_4;
    self->field_90 = x_434;
    const float x_42 = local.field_4;
    at<float>(&string, 16) = x_42;
    at<float>(&string, 12) = x_42;
    at<float>(&string, 8) = 2.99e+03f;
    exe::NativeString_Assign(&string, kText_guialphawrite_mshd);
    string2.length = bitsOf(1.0f);
    string2.characters.address = bitsOf(1.0f);
    at<float>(&string2, 8) = 1.0f;
    at<float>(&string2, 12) = 1.0f;
    const s32 length2 = string.length;
    const s32 characters = string.characters.address;
    const s32 value = at<s32>(&string, 8);
    const s32 value2 = at<s32>(&string, 12);
    const s32 value3 = at<s32>(&string, 16);
    const s32 value4 = at<s32>(&string, 20);
    self->field_178 = exe::MapScene_BuildQuad(simple3dScene, 17, string2.length, string2.characters, at<s32>(&string2, 8), at<s32>(&string2, 12), length2, characters, value, value2, value3, value4);
    auto* child_19CC = g_E188A8->field_19CC.get();
    auto* child_34C = child_19CC->field_34C.get();
    float local2{};
    struct { String part; u8 rest[72]; } string3_{};
    String& string3 = string3_.part;
    SizedStoragePool* singleton2{};
    u32 value5{};
    s32 stricmp{};
    u32 value6{};
    s32 characters2{};
    Object_15* nameHeader{};
    s32 length3{};
    u32 value_0{};
    s32 length4{};
    s32 characters3{};
    s32 value7{};
    s32 length5{};
    SizedStoragePool* singleton3{};
    while (child_34C) {
        auto* child_8 = child_34C->field_8.get();
        local.field_8.address = addressOf(child_8);
        const s32 defaultFactory = exe::NativeResourceManager_LoadDefaultFactory(exe::ResourceManager_GetSingleton(0), advance(child_8, 1060));
        at<float>(&string, 20) = 1.0f;
        local.field_4 = floatOf(defaultFactory);
        const s32 result = callVirtual<s32>(pointer<void>(defaultFactory), 2, {6, at<s32>(&string, 20)});
        const s32 value_C = self->field_C;
        auto* node_C = pointer<Object_19>(result)->node_C.get();
        local2 = floatOf(result);
        exe::Node_PropagateRootRegistration(node_C, result, value_C);
        auto* firstChild = node_C->firstChild.get();
        local.node_0.address = addressOf(firstChild);
        while (firstChild) {
            string2.length = 0;
            string2.characters.address = 0;
            exe::NativeString_Resize(&string2, 7, 1);
            characters3 = string2.characters.address;
            length5 = string2.length;
            if (characters3 != 0) std::memcpy(pointer<void>(characters3), pointer<void>(kText_mapzone), u32(length5 + 1));
            nameHeader = exe::Node_GetNameHeader(firstChild);
            value_0 = nameHeader->field_0;
            if (u32(length5) <= value_0) {
                value7 = nameHeader->field_4 - length5 + s32(value_0);
                string3.length = 0;
                string3.characters.address = 0;
                exe::NativeString_Resize(&string3, s32(std::strlen(as<char>(pointer<void>(value7)))), 1);
                characters2 = string3.characters.address;
                length3 = string3.length;
                if (characters2 != 0) std::memcpy(pointer<void>(characters2), pointer<void>(value7), u32(length3 + 1));
                length4 = string2.length;
                if (length4 == length3) {
                    if (length4 == 0) {
                        stricmp = length3 != 0 ? -1 : 0;
                    }
                    else if (length3 == 0) {
                        stricmp = length3 + 1;
                    }
                    else {
                        stricmp = exe::stricmp(string2.characters, characters2);
                    }
                    value5 = (value6 & 0xFFFFFFu) | (stricmp == 0) * 0x1000000;
                }
                else {
                    value5 = value6 & 0xFFFFFFu;
                }
                if (characters2 != 0) {
                    singleton3 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, length3 + 1, 1);
                }
                characters3 = string2.characters.address;
                length5 = string2.length;
                firstChild = local.node_0.get();
                value6 = (value5 & 0xFFFFFFu) | (value5 >> 24) * 0x1000000u;
            }
            else {
                value6 &= 0xFFFFFFu;
            }
            if (characters3 != 0) {
                singleton2 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, length5 + 1, 1);
            }
            if (value6 >> 24 != 0u) {
                at<float>(&string, 16) = 0.0f;
                exe::SceneNode_SetVisibilityFactor(firstChild, at<s32>(&string, 16), 0);
            }
            firstChild = firstChild->next.get();
            local.node_0.address = addressOf(firstChild);
        }
        auto* result2 = callVirtual<Node*>(node_C, 4 /* CloneCurrent10 */, {6, 0});
        auto* child_82 = local.field_8.get();
        const s32 value_C8 = child_82->field_C8;
        local.node_0.address = addressOf(result2);
        Object_18* object{};
        if (value_C8 == 0) {
            auto* entityPose_3C = child_82->entityPose_3C.get();
            if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, result2);
            auto* entityPose_3C2 = child_82->entityPose_3C.get();
            Matrix* multiply4x4{};
            if (!entityPose_3C2) {
                multiply4x4 = &child_82->field_74;
            }
            else {
                multiply4x4 = exe::Matrix_Multiply4x4(&child_82->field_74, advance(&string3, 12), &entityPose_3C2->world);
            }
            object = &child_82->field_CC;
            object->field_0 = multiply4x4->row;
            object->field_4 = multiply4x4->field_4;
            object->field_8 = multiply4x4->field_8;
            object->field_C = multiply4x4->w0;
            object->field_10 = multiply4x4->up;
            object->field_14 = multiply4x4->field_14;
            object->field_18 = multiply4x4->field_18;
            object->field_1C = multiply4x4->w1;
            object->field_20 = multiply4x4->forward;
            object->field_24 = multiply4x4->field_24;
            object->field_28 = multiply4x4->field_28;
            object->field_2C = multiply4x4->w2;
            object->field_30 = multiply4x4->place;
            object->field_34 = multiply4x4->field_34;
            object->field_38 = multiply4x4->field_38;
            object->field_3C = multiply4x4->one;
            child_82->field_C8 = 1;
            child_82->field_10C = 0;
        }
        else {
            object = &child_82->field_CC;
        }
        callVirtual(node_C, 13 /* SetWorldMatrix */, {object});
        auto* simple3dScene2 = &self->field_8;
        exe::MapScene_SetupOceanMaterials(simple3dScene2, node_C, 1);
        exe::MapScene_SetupOceanMaterials(simple3dScene2, result2, 0);
        auto* child_198 = self->field_198.get();
        auto* result3 = exe::function_535880(child_198, child_198->field_4, &local);
        exe::function_537E80(&self->field_194, 1);
        child_198->field_4.address = addressOf(result3);
        (*result3->field_4.get()).address = addressOf(result3);
        exe::Node_SetParent(result2, node_C);
        letGo(pointer<void>(bitsOf(local.field_4)));
        auto* child_1A4 = self->field_1A4.get();
        auto* result4 = exe::function_5357E0(child_1A4, child_1A4->field_4, &local2);
        exe::function_537B80(&self->field_1A0, 1);
        child_1A4->field_4.address = addressOf(result4);
        (*result4->field_4.get()).address = addressOf(result4);
        child_34C = child_34C->field_4.get();
    }
    const float global_E0CF40 = g_E0CF40;
    at<s32>(&string, 20) = 300;
    at<float>(&string, 16) = global_E0CF40;
    at<float>(&string, 12) = global_E0CF40;
    at<float>(&string, 8) = -5e+02f;
    string.construct(pointer<char>(kText_map_texturednonormal_ocean_mshd));
    string2.length = bitsOf(1.0f);
    string2.characters.address = bitsOf(1.0f);
    at<float>(&string2, 8) = 1.0f;
    at<float>(&string2, 12) = 1.0f;
    auto* simple3dScene3 = &self->field_8;
    const s32 length6 = string.length;
    const s32 characters4 = string.characters.address;
    const s32 value8 = at<s32>(&string, 8);
    const s32 value9 = at<s32>(&string, 12);
    const s32 value10 = at<s32>(&string, 16);
    const s32 value11 = at<s32>(&string, 20);
    exe::MapScene_BuildQuad(simple3dScene3, 0, string2.length, string2.characters, at<s32>(&string2, 8), at<s32>(&string2, 12), length6, characters4, value8, value9, value10, value11);
    const float global_E0CF402 = g_E0CF40;
    at<s32>(&string, 20) = 2;
    at<float>(&string, 16) = global_E0CF402;
    at<float>(&string, 12) = global_E0CF402;
    at<float>(&string, 8) = 1e+03f;
    string.construct(pointer<char>(kText_guialphastencildiff_mshd));
    string2.length = bitsOf(0.0f);
    string2.characters.address = bitsOf(0.0f);
    at<float>(&string2, 8) = 0.0f;
    at<float>(&string2, 12) = 0.3f;
    const s32 length7 = string.length;
    const s32 characters5 = string.characters.address;
    const s32 value12 = at<s32>(&string, 8);
    const s32 value13 = at<s32>(&string, 12);
    const s32 value14 = at<s32>(&string, 16);
    const s32 value15 = at<s32>(&string, 20);
    exe::MapScene_BuildQuad(simple3dScene3, 1, string2.length, string2.characters, at<s32>(&string2, 8), at<s32>(&string2, 12), length7, characters5, value12, value13, value14, value15);
    const float x_90 = self->field_90;
    self->field_138 = 0;
    self->field_184 = x_90 * x_90;
    const float x_902 = self->field_90;
    local2 = x_902 + x_902;
    at<float>(&string, 20) = local2;
    exe::HudFormationScreen_BuildQuadModel(self, at<s32>(&string, 20));
    self->field_18C = 2.99e+03f;
    self->field_190 = 1.5e+03f;
    self->field_188 = 1.4e+03f;
    auto* child_174 = self->field_174.get();
    string3.length = bitsOf(0.0f);
    string3.characters.address = bitsOf(1.4e+03f);
    at<float>(&string3, 8) = 0.0f;
    return callVirtual<s32>(child_174, 12, {&string3});
}

// ---- functions whose arguments come in registers
void enter_538F80(Cpu& c) { enterPrivate(c, 0, [&] { return HudFormationScreen_Register(incoming<HudFormationScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ai::BSP_HudFormationScreen_Register), "auto_ai", "HudFormationScreen_Register", enter_538F80},
};
const bool installed = install(rows);
}  // namespace
}
