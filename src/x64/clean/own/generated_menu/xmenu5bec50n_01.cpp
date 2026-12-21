// xmenu5bec50n_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/map_edge.h"
#include "xmenu5bec50n_calls.h"

namespace game::xmenu5bec50n {
namespace {
// 5BEC50
// to polish: 47 places without a name, block left with break, long
void HudMinimapScreen_Register(HudMinimapScreen* self) {
    self->nearbyCapturePoint = 0;
    exe::FrontEndScreen_Register(self);
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_GUI_minimap));
    self->guiWidget_1C.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    self->field_168 = 0;
    string.construct(pointer<char>(kText_minimap_islandmap_Icon));
    self->guiWidget_50.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    auto* camera = g_E188A8->camera.get();
    if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
    const float x_124 = camera->field_124;
    const float x_128 = camera->field_128;
    auto* p = &self->field_20;
    p->x = camera->field_120;
    p->y = x_124;
    p->z = x_128;
    string.construct(pointer<char>(kText_cWorldCamPos));
    auto* element = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->guiWidget_50->sceneNode, 0), 0);
    exe::Material_RegisterFloat3Parameter(element->material_20, &string, p);
    string.destroy();
    string.construct(pointer<char>(kText_capture_icon_Group));
    self->guiWidget_60.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_icon_big_item_Icon));
    self->guiWidget_54.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_icon_big_item_hit_Icon));
    self->guiWidget_5C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_icon_big_Icon));
    self->guiWidget_58.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_60.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_bluecapture_Section));
    self->guiWidget_1A8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_redcapture_Section));
    self->guiWidget_1A4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_capturebg_Section));
    self->guiWidget_1AC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_60, &string, 1));
    string.destroy();
    self->field_16C = 0.0f;
    self->field_178 = 0.0f;
    self->field_17C = 0.0f;
    String* string2 = pointer<String>(g_E188A8->mission + 2316);
    string.length = 0;
    string.characters.address = 0;
    s32 length2{};
    if (&string == string2) {
        length2 = 0;
    }
    else {
        exe::NativeString_Resize(&string, string2->length, 1);
        length2 = string.length;
        if (string2->length != 0) std::memcpy(string.characters.get(), string2->characters.get(), u32(length2));
    }
    do {
        s32 reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CE7898), 0x7fffffff);
        if (reverseFindAnyByte == -1) {
            reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CE7894), 0x7fffffff);
            if (reverseFindAnyByte == -1) break;
        }
        auto* substring = exe::NativeString_Substring(&string, advance(&string, 16), reverseFindAnyByte + 1, length2 - reverseFindAnyByte - 5);
        if (&string != substring) {
            exe::NativeString_Resize(&string, substring->length, 1);
            length2 = string.length;
            if (substring->length != 0) std::memcpy(string.characters.get(), substring->characters.get(), u32(length2));
        }
        advance(&string, 16)->destroy();
    } while (false);
    do {
        char* characters{};
        char* characters2{};
        s32 length3{};
        if (u32(length2) <= 20u) {
            auto* substring2 = exe::NativeString_Substring(&string, advance(&string, 16), 0, length2);
            if (&string == substring2) break;
            exe::NativeString_Resize(&string, substring2->length, 1);
            if (substring2->length == 0) break;
            length3 = string.length;
            characters2 = substring2->characters.get();
            characters = string.characters.get();
        }
        else {
            auto* substring3 = exe::NativeString_Substring(&string, advance(&string, 16), 0, 20);
            if (&string == substring3) break;
            exe::NativeString_Resize(&string, substring3->length, 1);
            if (substring3->length == 0) break;
            length3 = string.length;
            characters2 = substring3->characters.get();
            characters = string.characters.get();
        }
        std::memcpy(characters, characters2, u32(length3));
    } while (false);
    advance(&string, 16)->destroy();
    const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    if (effectiveGameMode != 8 && effectiveGameMode != 9) {
        bool leave = false;
        switch (effectiveGameMode) {
        case 0: {
            exe::NativeString_Assign(advance(&string, 16), kText_ICS);
            break;
        }
        case 1: {
            exe::NativeString_Assign(advance(&string, 16), kText_ICM);
            break;
        }
        case 2: {
            exe::NativeString_Assign(advance(&string, 16), kText_ICL);
            break;
        }
        case 3: {
            exe::NativeString_Assign(advance(&string, 16), kText_ICH);
            break;
        }
        case 4: {
            exe::NativeString_Assign(advance(&string, 16), kText_D);
            break;
        }
        case 5: {
            exe::NativeString_Assign(advance(&string, 16), kText_E);
            break;
        }
        case 6: {
            exe::NativeString_Assign(advance(&string, 16), kText_S);
            break;
        }
        case 7: {
            exe::NativeString_Assign(advance(&string, 16), kText_C);
            break;
        }
        default: {
            exe::NativeString_Assign(advance(&string, 16), kText_xxx);
            exe::NativeString_Append(&string, advance(&string, 16));
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 20));
            if (!sizedStoragePool) {
                leave = true;
            }
            else {
                const s32 value = at<s32>(&string, 16) + 1;
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value, 1);
                leave = true;
            }
            break;
        }
        }
        if (!leave) {
            exe::NativeString_Append(&string, advance(&string, 16));
            exe::NativeString_DestroyStorage(advance(&string, 16));
        }
    }
    at<s32>(&string, 8) = 0;
    at<s32>(&string, 12) = 0;
    advance(&string, 16)->construct(pointer<char>(kText_dds));
    SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string, 20));
    auto* concat = exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(advance(&string, 32), kText_interface_textures_gui_radarshots, 0, &string), advance(&string, 24), advance(&string, 16));
    advance(&string, 8)->assign(*concat);
    advance(&string, 24)->destroy();
    advance(&string, 32)->destroy();
    if (sizedStoragePool2) {
        const s32 value2 = at<s32>(&string, 16) + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool2, value2, 1);
    }
    auto* result = callVirtual<Object_10*>(g_F8D394.get(), 25, {advance(&string, 8), 0});
    auto* element2 = exe::MeshObject_GetElement(exe::GeneratedModel_GetGeometry(self->guiWidget_50->sceneNode, 0), 0);
    auto* material_20 = element2->material_20.get();
    exe::Material_SetTextureSlot(material_20, 0, result);
    if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {&result->field_4}) == 0) callVirtual(result, 0);
    advance(&string, 16)->construct(pointer<char>(kText_map_bordergrid_tga));
    auto* result2 = callVirtual<Object_10*>(g_F8D394.get(), 25, {advance(&string, 16), 0});
    advance(&string, 16)->destroy();
    exe::Material_SetTextureSlot(material_20, 1, result2);
    if (result2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&result2->field_4}) == 0) callVirtual(result2, 0);
    auto* game2 = g_E188A8.get();
    const float x_7124 = ::map::edgeOf(game2).north;
    self->field_2C = ::map::edgeOf(game2).west;
    self->field_30 = x_7124;
    auto* game3 = g_E188A8.get();
    const float x_7130 = ::map::edgeOf(game3).south;
    auto* p2 = &self->field_2C;
    self->field_34 = ::map::edgeOf(game3).east;
    self->field_38 = x_7130;
    advance(&string, 16)->construct(pointer<char>(kText_cWorldBorderNWSE));
    exe::Material_RegisterFloat4ArrayParameter(material_20, advance(&string, 16), p2, 1);
    advance(&string, 16)->destroy();
    auto* p3 = &self->field_3C;
    *p3 = 1.0f;
    advance(&string, 16)->construct(pointer<char>(kText_cBorderFlash));
    exe::Material_RegisterFloatParameter(material_20, advance(&string, 16), p3);
    advance(&string, 16)->destroy();
    callVirtual(self, 5);
    advance(&string, 8)->destroy();
    string.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudMinimapScreen_Register), "auto_menu", "HudMinimapScreen_Register", GAME_MEMBER(HudMinimapScreen_Register)},
};
const bool installed = install(rows);
}  // namespace
}
