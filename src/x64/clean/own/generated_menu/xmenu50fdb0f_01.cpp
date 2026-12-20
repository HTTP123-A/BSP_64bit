// xmenu50fdb0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu50fdb0f_calls.h"

namespace game::xmenu50fdb0f {
namespace {
// 50FDB0
// to polish: 96 places without a name, long
void TacticalLibraryScreen_Register(TacticalLibraryScreen* self) {
    struct { String part; u8 rest[216]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 36) = addressOf(self);
    exe::FrontEndScreen_Register(self);
    string.construct(pointer<char>(kText_FE_tactical));
    self->pages = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), self, &string, 1, 0);
    string.destroy();
    string.construct(pointer<char>(kText_FE_tactical_text));
    self->field_4E0 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), self, &string, 1, 0);
    string.destroy();
    string.construct(pointer<char>(kText_FE_tactical_listbox));
    self->field_4E4 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), self, &string, 1, 0);
    string.destroy();
    string.construct(pointer<char>(kText_colourremap_tga));
    self->models = callVirtual<s32>(g_F8D394.get(), 25, {&string, 0});
    string.destroy();
    string.construct(pointer<char>(kText_oceannormalmap04_tga));
    self->field_70 = callVirtual<s32>(g_F8D394.get(), 25, {&string, 0});
    string.destroy();
    string.construct(pointer<char>(kText_hdr_rcs_usn_04_defend_g_ocean_tga));
    self->field_74 = callVirtual<s32>(g_F8D394.get(), 25, {&string, 0});
    string.destroy();
    string.construct(pointer<char>(kText_hdr_RCS_usn_04_Defend_G_tga));
    self->field_78 = callVirtual<s32>(g_F8D394.get(), 25, {&string, 0});
    string.destroy();
    callVirtual(self, 5 /* Empty14 */);
    self->field_4C8 = 1;
    self->unlockClass = -1;
    self->unlockIndex = 0;
    self->view = 3;
    self->field_9C = 0;
    self->field_A0 = 2;
    self->field_540 = 0;
    self->field_544 = 0;
    self->field_548 = 0;
    self->field_54C = 0;
    self->field_550 = 0;
    self->field_554 = 0;
    auto* allocate2 = as<Object_5>(allocate(108u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_4 = 0.0f;
        allocate2->field_8 = 0.0f;
        allocate2->field_C = 1.0f;
        allocate2->field_10 = 1.0f;
        allocate2->field_0.address = 0;
        allocate2->field_14 = 0;
        allocate2->field_18 = 0.0f;
        allocate2->field_1C = 0.0f;
        allocate2->field_20 = 1.0f;
        allocate2->field_24 = 1.0f;
        allocate2->field_28.length = 0;
        allocate2->field_28.characters.address = 0;
        allocate2->field_30 = 0;
        allocate2->field_34 = 0;
        allocate2->field_38 = 0;
        allocate2->field_3C = 0;
        allocate2->field_4C.length = 0;
        allocate2->field_4C.characters.address = 0;
        allocate2->field_54.length = 0;
        allocate2->field_54.characters.address = 0;
        allocate2->field_5C.length = 0;
        allocate2->field_5C.characters.address = 0;
        allocate2->field_64.length = 0;
        allocate2->field_64.characters.address = 0;
    }
    auto* string2 = &allocate2->field_28;
    self->entry.address = addressOf(allocate2);
    exe::NativeString_Resize(string2, 19, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_FE_unitlib_nounlock), u32(string2->length));
    self->entry->field_48 = -1;
    string.construct(pointer<char>(kText_fe_lobby_unlock_disabled_tga));
    exe::GuiManager_GetOrCreate(0);
    auto* result = exe::GUI_ResolveTextureAndAtlasUV(&string, &self->entry->field_4, advance(&string, 56), 1.0f);
    auto* entry = self->entry.get();
    auto* child_0 = entry->field_0.get();
    if (child_0) {
        letGo(child_0);
        entry->field_0.address = 0;
    }
    entry->field_0.address = addressOf(result);
    string.destroy();
    self->entry->field_40 = -1;
    self->entry->field_44 = 1;
    self->entry->field_46 = 1;
    auto* string3 = &self->entry->field_4C;
    exe::NativeString_Resize(string3, 20, 0);
    auto* characters2 = string3->characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(kText_FE_unitlib_nounit_d1), u32(string3->length));
    auto* string4 = &self->entry->field_54;
    exe::NativeString_Resize(string4, 20, 0);
    auto* characters3 = string4->characters.get();
    if (characters3) std::memcpy(characters3, pointer<void>(kText_FE_unitlib_nounit_d2), u32(string4->length));
    auto* string5 = &self->entry->field_5C;
    exe::NativeString_Resize(string5, 20, 0);
    auto* characters4 = string5->characters.get();
    if (characters4) std::memcpy(characters4, pointer<void>(kText_FE_unitlib_nounit_d3), u32(string5->length));
    auto* string6 = &self->entry->field_64;
    exe::NativeString_Resize(string6, 1, 0);
    auto* characters5 = string6->characters.get();
    if (characters5) std::memcpy(characters5, pointer<void>(game::exe::var::rdata::rdata_CE3A90), u32(string6->length));
    at<s32>(&string, 8) = 0;
    for (;;) {
        auto* object_7 = g_E19900.get();
        const s32 value_4 = object_7->field_4;
        if (value_4 == 0 || u32(at<s32>(&string, 8)) >= u32(object_7->field_8 - value_4 >> 3)) break;
        at<s32>(&string, 112) = 0;
        at<float>(&string, 116) = 0.0f;
        at<float>(&string, 120) = 0.0f;
        at<float>(&string, 124) = 1.0f;
        at<float>(&string, 128) = 1.0f;
        at<s32>(&string, 132) = 0;
        at<float>(&string, 136) = 0.0f;
        at<float>(&string, 140) = 0.0f;
        at<float>(&string, 144) = 1.0f;
        at<float>(&string, 148) = 1.0f;
        at<s32>(&string, 152) = 0;
        at<s32>(&string, 156) = 0;
        at<s32>(&string, 160) = 0;
        at<s32>(&string, 164) = 0;
        at<s32>(&string, 168) = 0;
        at<s32>(&string, 172) = 0;
        at<s32>(&string, 188) = 0;
        at<s32>(&string, 192) = 0;
        at<s32>(&string, 196) = 0;
        at<s32>(&string, 200) = 0;
        at<s32>(&string, 204) = 0;
        at<s32>(&string, 208) = 0;
        at<s32>(&string, 212) = 0;
        at<s32>(&string, 216) = 0;
        auto* object = &self->field_3D4;
        exe::function_50AD00(object, advance(&string, 112));
        exe::TacticalLibraryEntry_Destruct(advance(&string, 112));
        auto* child_8 = object->field_8.get();
        checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
        at<s32>(&string, 16) = addressOf(child_8);
        checked::checkIteratorPoint(object, addressOf(child_8) - 108u);
        auto* object2 = advance(child_8, -108);
        at<s32>(&string, 16) = addressOf(object2);
        checked::checkIterator(addressOf(object2) < at<u32>(object, 8));
        string.construct(pointer<char>(game::exe::var::strings::empty));
        auto* characters6 = string.characters.get();
        auto* object_72 = g_E19900.get();
        auto* p = &object_72->field_4;
        checked::checkIterator(at<u32>(object_72, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_72, 8) - at<u32>(object_72, 4)) >> 3));
        auto* record = exe::AwardTable_FindRecord(&object_72->field_10, *p + at<s32>(&string, 8) * 8);
        const s32 value_0 = record->field_14.field_0;
        auto* object3 = &record->field_14;
        if (value_0 != 0) {
            const s32 length2 = string.length;
            exe::NativeString_Resize(&string, value_0 + length2, 1);
            characters6 = string.characters.get();
            std::memcpy(characters6 + length2, pointer<void>(object3->field_4), u32(value_0));
        }
        if (!characters6) characters6 = pointer<char>(game::exe::var::data::emptyText);
        advance(&string, 20)->construct(characters6);
        exe::GuiManager_GetOrCreate(0);
        Object_9* object4 = pointer<Object_9>(at<s32>(&string, 16));
        auto* result2 = exe::GUI_ResolveTextureAndAtlasUV(advance(&string, 20), advance(object4, 24), advance(&string, 56), 1.0f);
        auto* child_14 = object4->field_14.get();
        if (child_14) {
            letGo(child_14);
            object4->field_14.address = 0;
        }
        char* p2 = pointer<char>(at<s32>(&string, 24));
        object4->field_14.address = addressOf(result2);
        if (p2) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 20) + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, p2, sizedStoragePool, 1);
        }
        advance(&string, 28)->construct(pointer<char>(kText_common_whiteGui_tga));
        exe::GuiManager_GetOrCreate(0);
        auto* result3 = exe::GUI_ResolveTextureAndAtlasUV(advance(&string, 28), &object4->field_4, advance(&string, 56), 1.0f);
        auto* child_02 = object4->field_0.get();
        if (child_02) {
            letGo(child_02);
            object4->field_0.address = 0;
        }
        char* p3 = pointer<char>(at<s32>(&string, 32));
        object4->field_0.address = addressOf(result3);
        if (p3) {
            SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string, 28) + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p3, sizedStoragePool2, 1);
        }
        object4->field_40 = 6;
        auto* object_73 = g_E19900.get();
        auto* p4 = &object_73->field_4;
        checked::checkIterator(at<u32>(object_73, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_73, 8) - at<u32>(object_73, 4)) >> 3));
        const s32 value = at<s32>(&string, 8) * 8;
        auto* substring = exe::NativeString_Substring(*p4 + value, advance(&string, 40), 0, 5);
        const s32 value_43 = substring->field_4;
        bool yes{};
        if (value_43 == 0) {
            yes = false;
        }
        else {
            yes = exe::stricmp(value_43, kText_RANK) == 0;
        }
        advance(&string, 40)->destroy();
        if (yes) at<s32>(pointer<u8>(at<s32>(&string, 16)), 64) = 0;
        auto* object_74 = g_E19900.get();
        auto* p5 = &object_74->field_4;
        checked::checkIterator(at<u32>(object_74, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_74, 8) - at<u32>(object_74, 4)) >> 3));
        auto* substring2 = exe::NativeString_Substring(*p5 + value, advance(&string, 88), 0, 3);
        const s32 value_44 = substring2->field_4;
        bool yes2{};
        if (value_44 == 0) {
            yes2 = false;
        }
        else {
            yes2 = exe::stricmp(value_44, kText_CA) == 0;
        }
        advance(&string, 88)->destroy();
        if (yes2) at<s32>(pointer<u8>(at<s32>(&string, 16)), 64) = 1;
        auto* object_75 = g_E19900.get();
        auto* p6 = &object_75->field_4;
        checked::checkIterator(at<u32>(object_75, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_75, 8) - at<u32>(object_75, 4)) >> 3));
        auto* substring3 = exe::NativeString_Substring(*p6 + value, advance(&string, 72), 0, 3);
        const s32 value_45 = substring3->field_4;
        bool yes3{};
        if (value_45 == 0) {
            yes3 = false;
        }
        else {
            yes3 = exe::stricmp(value_45, kText_MA) == 0;
        }
        advance(&string, 72)->destroy();
        if (yes3) at<s32>(pointer<u8>(at<s32>(&string, 16)), 64) = 2;
        auto* object_76 = g_E19900.get();
        auto* p7 = &object_76->field_4;
        checked::checkIterator(at<u32>(object_76, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_76, 8) - at<u32>(object_76, 4)) >> 3));
        auto* substring4 = exe::NativeString_Substring(*p7 + value, advance(&string, 104), 0, 3);
        const s32 value_46 = substring4->field_4;
        bool yes4{};
        if (value_46 == 0) {
            yes4 = false;
        }
        else {
            yes4 = exe::stricmp(value_46, kText_AO) == 0;
        }
        advance(&string, 104)->destroy();
        if (yes4) at<s32>(pointer<u8>(at<s32>(&string, 16)), 64) = 2;
        auto* object_77 = g_E19900.get();
        auto* p8 = &object_77->field_4;
        checked::checkIterator(at<u32>(object_77, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_77, 8) - at<u32>(object_77, 4)) >> 3));
        auto* substring5 = exe::NativeString_Substring(*p8 + value, advance(&string, 48), 0, 4);
        const s32 value_47 = substring5->field_4;
        bool yes5{};
        if (value_47 == 0) {
            yes5 = false;
        }
        else {
            yes5 = exe::stricmp(value_47, kText_RUA) == 0;
        }
        advance(&string, 48)->destroy();
        if (yes5) at<s32>(pointer<u8>(at<s32>(&string, 16)), 64) = 3;
        auto* object_78 = g_E19900.get();
        auto* p9 = &object_78->field_4;
        checked::checkIterator(at<u32>(object_78, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_78, 8) - at<u32>(object_78, 4)) >> 3));
        auto* substring6 = exe::NativeString_Substring(*p9 + value, advance(&string, 64), 0, 3);
        const s32 value_48 = substring6->field_4;
        bool yes6{};
        if (value_48 == 0) {
            yes6 = false;
        }
        else {
            yes6 = exe::stricmp(value_48, kText_GA) == 0;
        }
        advance(&string, 64)->destroy();
        if (yes6) at<s32>(pointer<u8>(at<s32>(&string, 16)), 64) = 4;
        auto* object_79 = g_E19900.get();
        auto* p10 = &object_79->field_4;
        checked::checkIterator(at<u32>(object_79, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_79, 8) - at<u32>(object_79, 4)) >> 3));
        auto* substring7 = exe::NativeString_Substring(*p10 + value, advance(&string, 80), 0, 3);
        const s32 value_49 = substring7->field_4;
        bool yes7{};
        if (value_49 == 0) {
            yes7 = false;
        }
        else {
            yes7 = exe::stricmp(value_49, kText_SA) == 0;
        }
        advance(&string, 80)->destroy();
        if (yes7) at<s32>(pointer<u8>(at<s32>(&string, 16)), 64) = 5;
        auto* object_710 = g_E19900.get();
        auto* p11 = &object_710->field_4;
        checked::checkIterator(at<u32>(object_710, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_710, 8) - at<u32>(object_710, 4)) >> 3));
        auto* substring8 = exe::NativeString_Substring(*p11 + value, advance(&string, 96), 0, 1);
        const s32 value_410 = substring8->field_4;
        bool yes8{};
        if (value_410 == 0) {
            yes8 = false;
        }
        else {
            yes8 = exe::stricmp(value_410, s32(game::exe::var::rdata::rdata_CE60E4)) == 0;
        }
        advance(&string, 96)->destroy();
        Object_9* object5 = pointer<Object_9>(at<s32>(&string, 16));
        if (!yes8) {
            object5->field_44 = 1;
        }
        else {
            object5->field_40 = 7;
            object5->field_44 = 0;
        }
        auto* object_711 = g_E19900.get();
        auto* p12 = &object_711->field_4;
        checked::checkIterator(at<u32>(object_711, 4) && u32(at<s32>(&string, 8)) < u32(s32(at<u32>(object_711, 8) - at<u32>(object_711, 4)) >> 3));
        String* string7 = pointer<String>(*p12 + at<s32>(&string, 8) * 8);
        auto* string8 = &object5->field_28;
        string8->assign(*string7);
        auto* characters7 = string.characters.get();
        object5->field_45 = 1;
        if (characters7) {
            SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters7, sizedStoragePool3, 1);
        }
        ++at<s32>(&string, 8);
        self = pointer<TacticalLibraryScreen>(at<s32>(&string, 36));
    }
    exe::TacticalLibraryScreen_LoadUnitLib(self);
    exe::TacticalLibraryScreen_LoadClassTables(self);
    exe::TacticalLibraryScreen_LoadPowerUpLib(self);
    exe::TacticalLibraryScreen_LoadMovieList(self);
    exe::TacticalLibraryScreen_LoadTutorialLib(self);
    exe::TacticalLibraryScreen_LoadNoseArt(self);
    exe::TacticalLibraryPreview_SetupEnvironment(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::TacticalLibraryScreen_Register), "auto_menu", "TacticalLibraryScreen_Register", GAME_MEMBER(TacticalLibraryScreen_Register)},
};
const bool installed = install(rows);
}  // namespace
}
