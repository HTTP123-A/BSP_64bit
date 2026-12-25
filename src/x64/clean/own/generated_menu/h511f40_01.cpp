// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h511f40_calls.h"
#include "own/scene/table_places.h"

namespace menu::order_of_battle { void afterOpen(std::uint32_t screen); void afterUnlocks(std::uint32_t screen); }   // own/menu/order_of_battle.cpp (unitsel 23.12)

namespace game::h511f40 {
namespace {
// 511F40
// to polish: 289 places without a name, block left with break, long
void TacticalLibraryScreen_Enter(TacticalLibraryScreen* self) {
    struct { String part; u8 rest[424]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 36) = 0;
    exe::Renderer_SetObservedSynchronizationMode(1);
    exe::TacticalLibraryScreen_ResetOrderState(self);
    self->field_560 = 1;
    self->field_3C0 = 0;
    callVirtual(self->field_12C.get(), 13, {0});
    callVirtual(self->field_128.get(), 13, {0});
    callVirtual(self->field_130.get(), 13, {0});
    if (self->view == 4) {
        s32 value{};
        if (exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_luaLoadControlFunctionNames, 0, 0, 2) == 0) {
            value = kText_luaLoadControlFunctionNames_lua_parancs;
        }
        else {
            value = kText_Nem_sikerult_vegrehajtani_a_luaLoadContr;
        }
        exe::function_4254B0(value);
    }
    if (self->view != 7) {
        const s32 value_A0 = self->field_A0;
        if (value_A0 != 2) {
            auto* child_9C = self->field_9C.get();
            if (child_9C) {
                if (self->field_A4 == 0) {
                    self->view = 5;
                    exe::TacticalLibraryScreen_OpenEntryAsOrderOfBattle(self, child_9C, value_A0);
                    ::menu::order_of_battle::afterOpen(addressOf(self));   // unitsel: the upgrades a row may offer (carrier, side)
                }
                else {
                    self->view = 6;
                    exe::TacticalLibraryScreen_OpenEntryAsUnlocks(self, child_9C, value_A0, 0);
                    ::menu::order_of_battle::afterUnlocks(addressOf(self));   // memreview: at most 40 records
                }
            }
        }
    }
    callVirtual(pointer<void>(self->field_BC), 13, {0});
    callVirtual(pointer<void>(self->field_C0), 13, {0});
    if (self->view == 5) {
        self->listbox = self->field_BC;
    }
    else {
        self->listbox = self->field_C0;
    }
    advance(&string, 8)->construct(pointer<char>(kText_Item_Group));
    self->rowTemplate.address = addressOf(exe::GuiWidget_FindChildByName(self->listbox, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    callVirtual(self->rowTemplate.get(), 13 /* SetVisible */, {0});
    advance(&string, 8)->construct(pointer<char>(kText_MainListbox_Text));
    self->contacts.address = addressOf(exe::GuiWidget_FindChildByName(self->field_C4, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    callVirtual(self->contacts.get(), 13 /* SetVisible */, {0});
    const s32 view = self->view;
    if (view != 7) {
        const s32 listbox = self->listbox;
        pointer<GuiWidget>(listbox)->field_12C = 0.0f;
        const float x = view != 5 ? -0.022f : -0.018f;
        pointer<GuiWidget>(listbox)->field_130 = x;
        pointer<GuiWidget>(listbox)->field_134 = -509.0f;
    }
    exe::GuiListbox_ClearRows(self->listbox);
    callVirtual(pointer<void>(self->listbox), 24, {1});
    advance(&string, 8)->construct(pointer<char>(kText_Item_Group));
    self->rowTemplate.address = addressOf(exe::GuiWidget_FindChildByName(self->listbox, advance(&string, 8), 1));
    advance(&string, 8)->destroy();
    exe::GuiListbox_SetListener(self->listbox, &self->field_64);
    callVirtual(pointer<void>(self->listbox), 24, {1});
    exe::GuiListbox_SelectIndex(self->listbox, 0);
    callVirtual(pointer<void>(self->listbox), 32, {1});
    callVirtual(pointer<void>(self->field_C4), 13, {0});
    pointer<u8>(self->field_C4)[119] = 1;
    pointer<u8>(self->listbox)[119] = 0;
    callVirtual(pointer<void>(self->listbox), 13, {1});
    const s32 view2 = self->view;
    if (view2 == 5) {
        exe::TacticalLibraryScreen_ShowOrderOfBattlePage(self, 5);
    }
    else if (view2 != 7) {
        exe::NativeString_Assign(advance(&string, 48), kText_globals_back);
        exe::NativeString_Assign(advance(&string, 40), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 56), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 64), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string, kText_globals_select);
        auto* mainMenuCommandBar = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, &string, 0, 0, advance(&string, 64), 1, 0, advance(&string, 56), 1, 0, advance(&string, 40), 1, -93, advance(&string, 48), 2);
        string.destroy();
        advance(&string, 64)->destroy();
        advance(&string, 56)->destroy();
        advance(&string, 40)->destroy();
        advance(&string, 48)->destroy();
    }
    callVirtual(self->guiWidget_4EC.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_4F0.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_4F4.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_4F8.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_500.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_504.get(), 13 /* SetVisible */, {0});
    void* p = &self->widgetHandler;
    auto* object = &self->field_278;
    s32 value2 = 40;
    s32 value3{};
    for (;;) {
        at<s32>(object, -160) = exe::GuiWidget_CloneSubtree(self->guiWidget_56C, 0);
        object->field_0 = exe::GuiWidget_CloneSubtree(self->guiWidget_570, 0);
        callVirtual(pointer<void>(at<s32>(object, -160)), 13, {0});
        callVirtual(pointer<void>(object->field_0), 13, {0});
        at<s32>(pointer<u8>(at<s32>(object, -160)), 224) = 1;
        at<s32>(pointer<u8>(object->field_0), 224) = 1;
        exe::GuiWidget_SetListenerFields(at<s32>(object, -160), p, 0);
        exe::GuiWidget_SetListenerFields(object->field_0, p, 0);
        object = advance(object, 4);
        value3 = value2 - 1;
        if (value2 == 1) break;
        value2 = value3;
    }
    advance(&string, 8)->construct(pointer<char>(kText_INFO_box_Group));
    callVirtual(exe::GuiWidget_FindChildByName(self->pages, advance(&string, 8), 1), 13 /* SetVisible */, {1});
    advance(&string, 8)->destroy();
    const s32 view3 = self->view;
    bool leave = false;
    s32 length2{};
    char* characters{};
    switch (view3) {
    case 0: {
        exe::TacticalLibraryScreen_BuildMapEntries(self);
        at<s32>(&string, 16) = self->guiWidget_4F4.address;
        exe::NativeString_Assign(advance(&string, 272), kText_FE_taclib_personalachievements_title);
        exe::FrontEndFrame_Select(-1, 0, 0, advance(&string, 272));
        advance(&string, 272)->destroy();
        exe::NativeString_Assign(advance(&string, 144), kText_FE_taclib_personalachievements_help);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 144));
        advance(&string, 144)->destroy();
        exe::TacticalLibraryScreen_BuildAchievementsList(self);
        exe::NativeString_Assign(advance(&string, 352), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 176), kText_globals_back);
        exe::NativeString_Assign(advance(&string, 288), kText_globals_navigate);
        exe::NativeString_Assign(advance(&string, 160), kText_globals_scroll_menu);
        exe::NativeString_Assign(advance(&string, 396), s32(game::exe::var::strings::empty));
        auto* mainMenuCommandBar2 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar2, 0, advance(&string, 396), 1, -78, advance(&string, 160), 0, -77, advance(&string, 288), 1, -93, advance(&string, 176), 2, 0, advance(&string, 352), 1);
        advance(&string, 396)->destroy();
        advance(&string, 160)->destroy();
        advance(&string, 288)->destroy();
        advance(&string, 176)->destroy();
        characters = pointer<char>(at<s32>(&string, 356));
        if (!characters) {
            leave = true;
            break;
        }
        length2 = at<s32>(&string, 352);
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
        leave = true;
        break;
    }
    case 1: {
        at<s32>(&string, 16) = self->guiWidget_4F8.address;
        exe::NativeString_Assign(advance(&string, 80), kText_FE_taclib_powerups_title);
        exe::FrontEndFrame_Select(-1, 0, 0, advance(&string, 80));
        advance(&string, 80)->destroy();
        exe::NativeString_Assign(advance(&string, 388), kText_FE_taclib_powerups_help);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 388));
        advance(&string, 388)->destroy();
        exe::TacticalLibraryScreen_BuildPowerUpList(self);
        exe::NativeString_Assign(advance(&string, 88), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 372), kText_globals_back);
        exe::NativeString_Assign(advance(&string, 240), kText_globals_navigate);
        exe::NativeString_Assign(advance(&string, 320), kText_globals_scroll_menu);
        exe::NativeString_Assign(advance(&string, 224), s32(game::exe::var::strings::empty));
        auto* mainMenuCommandBar3 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar3, 0, advance(&string, 224), 1, -78, advance(&string, 320), 0, -77, advance(&string, 240), 1, -93, advance(&string, 372), 2, 0, advance(&string, 88), 1);
        advance(&string, 224)->destroy();
        advance(&string, 320)->destroy();
        advance(&string, 240)->destroy();
        advance(&string, 372)->destroy();
        characters = pointer<char>(at<s32>(&string, 92));
        if (!characters) {
            leave = true;
            break;
        }
        length2 = at<s32>(&string, 88);
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
        leave = true;
        break;
    }
    case 2: {
        at<s32>(&string, 16) = self->guiWidget_4EC.address;
        exe::NativeString_Assign(advance(&string, 104), kText_FE_taclib_unitsweapons_title);
        exe::FrontEndFrame_Select(-1, 0, 0, advance(&string, 104));
        advance(&string, 104)->destroy();
        exe::NativeString_Assign(advance(&string, 120), kText_FE_taclib_unitsweapons_help);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 120));
        advance(&string, 120)->destroy();
        exe::TacticalLibraryScreen_BuildUnitsWeaponsList(self);
        exe::TacticalLibraryPreview_SetupEnvironment(self);
        exe::NativeString_Assign(advance(&string, 200), kText_globals_back);
        exe::NativeString_Assign(advance(&string, 184), kText_globals_scroll_menu);
        exe::NativeString_Assign(advance(&string, 168), kText_globals_navigate);
        exe::NativeString_Assign(advance(&string, 152), kText_globals_3dview);
        exe::NativeString_Assign(advance(&string, 136), s32(game::exe::var::strings::empty));
        auto* mainMenuCommandBar4 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar4, 0, advance(&string, 136), 0, -89, advance(&string, 152), 1, -77, advance(&string, 168), 1, -78, advance(&string, 184), 1, -93, advance(&string, 200), 2);
        advance(&string, 136)->destroy();
        advance(&string, 152)->destroy();
        advance(&string, 168)->destroy();
        advance(&string, 184)->destroy();
        characters = pointer<char>(at<s32>(&string, 204));
        if (!characters) {
            leave = true;
            break;
        }
        length2 = at<s32>(&string, 200);
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
        leave = true;
        break;
    }
    case 3: {
        exe::TacticalLibraryScreen_BuildEntryIndex(self);
        at<s32>(&string, 16) = self->guiWidget_4F0.address;
        exe::NativeString_Assign(advance(&string, 208), kText_FE_taclib_movies_title);
        exe::FrontEndFrame_Select(-1, 0, 0, advance(&string, 208));
        advance(&string, 208)->destroy();
        exe::NativeString_Assign(advance(&string, 380), kText_FE_taclib_movies_help);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 380));
        advance(&string, 380)->destroy();
        exe::TacticalLibraryScreen_BuildMovieList(self);
        exe::NativeString_Assign(advance(&string, 128), kText_globals_back);
        exe::NativeString_Assign(advance(&string, 336), kText_globals_scroll_menu);
        exe::NativeString_Assign(advance(&string, 112), kText_globals_navigate);
        exe::NativeString_Assign(advance(&string, 256), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 96), kText_globals_playmovie);
        auto* mainMenuCommandBar5 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar5, -94, advance(&string, 96), 0, 0, advance(&string, 256), 1, -77, advance(&string, 112), 1, -78, advance(&string, 336), 1, -93, advance(&string, 128), 2);
        advance(&string, 96)->destroy();
        advance(&string, 256)->destroy();
        advance(&string, 112)->destroy();
        advance(&string, 336)->destroy();
        characters = pointer<char>(at<s32>(&string, 132));
        if (!characters) {
            leave = true;
            break;
        }
        length2 = at<s32>(&string, 128);
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
        leave = true;
        break;
    }
    case 4: {
        at<s32>(&string, 16) = self->guiWidget_500.address;
        exe::NativeString_Assign(advance(&string, 192), kText_FE_taclib_navalacademy_title);
        exe::FrontEndFrame_Select(-1, 0, 0, advance(&string, 192));
        advance(&string, 192)->destroy();
        exe::NativeString_Assign(advance(&string, 304), kText_FE_taclib_navalacademy_help);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 304));
        advance(&string, 304)->destroy();
        if (!self->field_9C) {
            u32 value4 = 0u;
            s32 value5 = 0;
            for (;;) {
                auto* child_4 = self->field_404.field_4.get();
                if (!child_4) break;
                const u32 value6 = (self->field_404.field_8 - s32(addressOf(child_4))) / 108;
                if (value4 >= value6) break;
                auto* child_42 = self->field_404.field_4.get();
                at<u8>(&self->field_404.field_4->items_0, value5 + 68) = 1;
                ++value4;
                value5 += 108;
            }
        }
        else {
            at<s32>(&string, 8) = 0;
            auto* object2 = &self->field_404;
            u32 value7 = 0u;
            s32 value8 = 0;
            for (;;) {
                auto* child_43 = object2->field_4.get();
                if (!child_43) break;
                const u32 value9 = (object2->field_8 - s32(addressOf(child_43))) / 108;
                if (value7 >= value9) break;
                auto* child_44 = object2->field_4.get();
                at<u8>(&object2->field_4->items_0, value8 + 68) = 0;
                ++value7;
                value8 += 108;
            }
            u32 value10 = 0u;
            for (;;) {
                auto* child_9C2 = self->field_9C.get();
                auto* child_8C = child_9C2->field_8C.get();
                if (!child_8C || value10 >= u32(child_9C2->field_90 - s32(addressOf(child_8C)) >> 2)) break;
                const s32 indexById = exe::TacticalLibraryEntries_FindIndexById(object2, child_9C2->field_8C.get()[s32(value10)]);
                ++value10;
                if (!::scene::isAcademyPage(indexById, child_9C2->field_8C.get()[s32(value10 - 1)])) continue;   // memreview
                auto* object3 = &object2->field_4->items_0[indexById];
                object3->field_44 = 1;
                at<s32>(&string, 8) = object3->field_40;
            }
            self->field_3C0 = at<s32>(&string, 8);
        }
        exe::TacticalLibraryScreen_BuildAcademyList(self);
        string.construct(pointer<char>(game::exe::var::strings::empty));
        advance(&string, 64)->construct(pointer<char>(kText_globals_back));
        advance(&string, 56)->construct(pointer<char>(kText_globals_navigate));
        advance(&string, 40)->construct(pointer<char>(kText_globals_scroll_menu));
        advance(&string, 48)->construct(pointer<char>(game::exe::var::strings::empty));
        auto* mainMenuCommandBar6 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar6, 0, advance(&string, 48), 1, -78, advance(&string, 40), 0, -77, advance(&string, 56), 1, -93, advance(&string, 64), 2, 0, &string, 1);
        advance(&string, 48)->destroy();
        advance(&string, 40)->destroy();
        advance(&string, 56)->destroy();
        advance(&string, 64)->destroy();
        characters = string.characters.get();
        if (!characters) {
            leave = true;
            break;
        }
        length2 = string.length;
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
        leave = true;
        break;
    }
    case 5: {
        at<s32>(&string, 16) = self->guiWidget_4EC.address;
        self->field_560 = 0;
        exe::NativeString_Assign(advance(&string, 216), kText_FE_taclib_orderofbattle_title);
        exe::FrontEndFrame_Select(-1, 0, 0, advance(&string, 216));
        advance(&string, 216)->destroy();
        exe::NativeString_Assign(advance(&string, 232), kText_FE_taclib_orderofbattle_help);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 232));
        advance(&string, 232)->destroy();
        exe::TacticalLibraryScreen_BuildOrderOfBattleList(self);
        exe::VehicleClassRegistry_ResetIndexTables(exe::VehicleClassRegistry_GetSingleton(0));
        exe::TacticalLibraryPreview_SetupEnvironment(self);
        exe::TacticalLibraryScreen_ShowOrderOfBattlePage(self, value3);
        leave = true;
        break;
    }
    case 6: {
        exe::TacticalLibraryScreen_LoadDownloadableClasses(self);
        at<s32>(&string, 16) = self->guiWidget_4EC.address;
        self->field_560 = 0;
        exe::NativeString_Assign(advance(&string, 248), kText_FE_taclib_unlocks_help);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 248));
        advance(&string, 248)->destroy();
        exe::TacticalLibraryScreen_BuildUnlocksList(self);
        exe::TacticalLibraryPreview_SetupEnvironment(self);
        exe::TacticalLibraryScreen_ShowUnlocksPage(self, value3);
        leave = true;
        break;
    }
    case 7: {
        self->field_560 = 0;
        break;
    }
    case 8: {
        at<s32>(&string, 16) = self->guiWidget_504.address;
        exe::NativeString_Assign(advance(&string, 264), kText_FE_taclib_noseart_title);
        exe::FrontEndFrame_Select(-1, 0, 0, advance(&string, 264));
        advance(&string, 264)->destroy();
        exe::NativeString_Assign(advance(&string, 280), kText_FE_taclib_noseart_help);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 280));
        advance(&string, 280)->destroy();
        exe::TacticalLibraryScreen_BuildNoseArtList(self);
        exe::NativeString_Assign(advance(&string, 296), kText_INFO_box_Group);
        callVirtual(exe::GuiWidget_FindChildByName(self->pages, advance(&string, 296), 1), 13 /* SetVisible */, {0});
        advance(&string, 296)->destroy();
        exe::NativeString_Assign(advance(&string, 24), kText_globals_cancel);
        exe::NativeString_Assign(advance(&string, 360), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 344), kText_globals_navigate);
        exe::NativeString_Assign(advance(&string, 328), s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(advance(&string, 312), kText_globals_select);
        auto* mainMenuCommandBar7 = g_E1930C.get();
        exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar7, -94, advance(&string, 312), 0, 0, advance(&string, 328), 1, -77, advance(&string, 344), 1, 0, advance(&string, 360), 1, -93, advance(&string, 24), 2);
        advance(&string, 312)->destroy();
        advance(&string, 328)->destroy();
        advance(&string, 344)->destroy();
        advance(&string, 360)->destroy();
        characters = pointer<char>(at<s32>(&string, 28));
        if (!characters) {
            leave = true;
            break;
        }
        length2 = at<s32>(&string, 24);
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
        leave = true;
        break;
    }
    }
    if (!leave) at<s32>(&string, 16) = 0;
    if (self->field_560 == 0) {
        callVirtual(pointer<void>(self->buttons), 13, {0});
        exe::GuiWidget_SetListenerFields(self->buttons, 0, 0);
        callVirtual(pointer<void>(self->field_578), 13, {0});
        exe::GuiWidget_SetListenerFields(self->field_578, 0, 0);
    }
    GuiWidget* guiWidget = pointer<GuiWidget>(at<s32>(&string, 16));
    if (guiWidget) {
        self->field_508 = exe::GuiWidget_CloneSubtree(guiWidget, 0);
        self->field_50C = exe::GuiWidget_CloneSubtree(guiWidget, 0);
        self->field_510 = exe::GuiWidget_CloneSubtree(guiWidget, 0);
        callVirtual(pointer<void>(self->field_508), 13, {1});
        callVirtual(pointer<void>(self->field_50C), 13, {1});
        callVirtual(pointer<void>(self->field_510), 13, {1});
        const s32 value_508 = self->field_508;
        at<float>(&string, 24) = 0.5f;
        at<float>(&string, 28) = 0.5f;
        callVirtual(pointer<void>(value_508), 18, {advance(&string, 24)});
        const s32 value_50C = self->field_50C;
        at<float>(&string, 24) = 1.0f;
        at<float>(&string, 28) = 1.0f;
        callVirtual(pointer<void>(value_50C), 18, {advance(&string, 24)});
        const s32 value_510 = self->field_510;
        at<float>(&string, 24) = 0.5f;
        at<float>(&string, 28) = 0.5f;
        callVirtual(pointer<void>(value_510), 18, {advance(&string, 24)});
        self->field_43C = 0.46f;
        auto* localPosition = exe::GuiWidget_GetLocalPosition(self->field_50C);
        const float localPosition2 = *localPosition;
        at<float>(&string, 8) = localPosition2;
        const float x2 = at<float>(&string, 8) - self->field_43C;
        const s32 value_5082 = self->field_508;
        self->field_440 = localPosition2;
        at<float>(&string, 8) = x2;
        exe::GuiWidget_SetLocalX(value_5082, at<s32>(&string, 8));
        exe::GuiWidget_SetLocalX(self->field_50C, self->field_440);
        const s32 value_5102 = self->field_510;
        at<float>(&string, 8) = self->field_440 + self->field_43C;
        exe::GuiWidget_SetLocalX(value_5102, at<s32>(&string, 8));
        string.construct(pointer<char>(kText_pic_BG_Icon));
        self->guiWidget_580.address = addressOf(exe::GuiWidget_FindChildByName(self->field_508, &string, 1));
        string.destroy();
        string.construct(pointer<char>(kText_pic_BG_Icon));
        self->guiWidget_58C.address = addressOf(exe::GuiWidget_FindChildByName(self->field_50C, &string, 1));
        string.destroy();
        string.construct(pointer<char>(kText_pic_BG_Icon));
        self->guiWidget_598.address = addressOf(exe::GuiWidget_FindChildByName(self->field_510, &string, 1));
        string.destroy();
        string.construct(pointer<char>(kText_icon_big_BG_Icon));
        self->guiWidget_57C.address = addressOf(exe::GuiWidget_FindChildByName(self->field_508, &string, 1));
        string.destroy();
        string.construct(pointer<char>(kText_icon_big_BG_Icon));
        self->guiWidget_588.address = addressOf(exe::GuiWidget_FindChildByName(self->field_50C, &string, 1));
        string.destroy();
        string.construct(pointer<char>(kText_icon_big_BG_Icon));
        self->guiWidget_594.address = addressOf(exe::GuiWidget_FindChildByName(self->field_510, &string, 1));
        string.destroy();
        string.construct(pointer<char>(kText_icon_big_BG2_Icon));
        auto* childByName = exe::GuiWidget_FindChildByName(self->field_508, &string, 0);
        auto* characters2 = string.characters.get();
        self->guiWidget_584.address = addressOf(childByName);
        if (characters2) {
            char* p2 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters2), characters2, p2, 1);
        }
        string.construct(pointer<char>(kText_icon_big_BG2_Icon));
        auto* childByName2 = exe::GuiWidget_FindChildByName(self->field_50C, &string, 0);
        auto* characters3 = string.characters.get();
        self->guiWidget_590.address = addressOf(childByName2);
        if (characters3) {
            char* p3 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters3), characters3, p3, 1);
        }
        string.construct(pointer<char>(kText_icon_big_BG2_Icon));
        auto* childByName3 = exe::GuiWidget_FindChildByName(self->field_510, &string, 0);
        auto* characters4 = string.characters.get();
        self->guiWidget_59C.address = addressOf(childByName3);
        if (characters4) {
            char* p4 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters4), characters4, p4, 1);
        }
        string.construct(pointer<char>(kText_keret_Framebox));
        auto* childByName4 = exe::GuiWidget_FindChildByName(self->field_508, &string, 0);
        string.destroy();
        if (childByName4) {
            string.construct(pointer<char>(kText_keret_Framebox));
            self->guiWidget_5A0.address = addressOf(exe::GuiWidget_FindChildByName(self->field_508, &string, 1));
            string.destroy();
            callVirtual(self->guiWidget_5A0.get(), 13 /* SetVisible */, {1});
            string.construct(pointer<char>(kText_keret_Framebox));
            self->guiWidget_5A4.address = addressOf(exe::GuiWidget_FindChildByName(self->field_50C, &string, 1));
            string.destroy();
            callVirtual(self->guiWidget_5A4.get(), 13 /* SetVisible */, {1});
            string.construct(pointer<char>(kText_keret_Framebox));
            self->guiWidget_5A8.address = addressOf(exe::GuiWidget_FindChildByName(self->field_510, &string, 1));
            string.destroy();
            callVirtual(self->guiWidget_5A8.get(), 13 /* SetVisible */, {1});
        }
        bool leave2 = false;
        s32 length3{};
        char* characters5{};
        do {
            const s32 view4 = self->view;
            self->guiWidget_540.address = 0;
            self->guiWidget_544.address = 0;
            self->guiWidget_548.address = 0;
            self->guiWidget_54C.address = 0;
            self->guiWidget_550.address = 0;
            self->guiWidget_554.address = 0;
            if (view4 == 0) {
                string.construct(pointer<char>(kText_lock_Icon));
                self->guiWidget_540.address = addressOf(exe::GuiWidget_FindChildByName(self->field_508, &string, 1));
                string.destroy();
                string.construct(pointer<char>(kText_lock_Icon));
                self->guiWidget_544.address = addressOf(exe::GuiWidget_FindChildByName(self->field_50C, &string, 1));
                string.destroy();
                string.construct(pointer<char>(kText_lock_Icon));
                self->guiWidget_548.address = addressOf(exe::GuiWidget_FindChildByName(self->field_510, &string, 1));
            }
            else {
                if (view4 != 4) {
                    if (view4 != 3) {
                        leave2 = true;
                        break;
                    }
                    exe::NativeString_Assign(advance(&string, 24), kText_pic_Hide_Icon);
                    self->guiWidget_54C.address = addressOf(exe::GuiWidget_FindChildByName(self->field_508, advance(&string, 24), 1));
                    advance(&string, 24)->destroy();
                    exe::NativeString_Assign(advance(&string, 24), kText_pic_Hide_Icon);
                    self->guiWidget_550.address = addressOf(exe::GuiWidget_FindChildByName(self->field_50C, advance(&string, 24), 1));
                    advance(&string, 24)->destroy();
                    exe::NativeString_Assign(advance(&string, 24), kText_pic_Hide_Icon);
                    self->guiWidget_554.address = addressOf(exe::GuiWidget_FindChildByName(self->field_510, advance(&string, 24), 1));
                    characters5 = pointer<char>(at<s32>(&string, 28));
                    if (!characters5) {
                        leave2 = true;
                        break;
                    }
                    length3 = at<s32>(&string, 24);
                    break;
                }
                string.construct(pointer<char>(kText_video_Movie));
                self->guiWidget_51C.address = addressOf(exe::GuiWidget_FindChildByName(self->field_508, &string, 1));
                string.destroy();
                self->guiWidget_51C->firstPair = 0;
                string.construct(pointer<char>(kText_pic_BG_Icon));
                self->field_528 = exe::GuiWidget_CloneSubtree(exe::GuiWidget_FindChildByName(self->field_508, &string, 1), 0);
                string.destroy();
                string.construct(pointer<char>(kText_video_Movie));
                self->guiWidget_520.address = addressOf(exe::GuiWidget_FindChildByName(self->field_50C, &string, 1));
                string.destroy();
                self->guiWidget_520->firstPair = 0;
                string.construct(pointer<char>(kText_pic_BG_Icon));
                self->field_52C = exe::GuiWidget_CloneSubtree(exe::GuiWidget_FindChildByName(self->field_50C, &string, 1), 0);
                string.destroy();
                string.construct(pointer<char>(kText_video_Movie));
                self->guiWidget_524.address = addressOf(exe::GuiWidget_FindChildByName(self->field_510, &string, 1));
                string.destroy();
                self->guiWidget_524->firstPair = 0;
                string.construct(pointer<char>(kText_pic_BG_Icon));
                self->field_530 = exe::GuiWidget_CloneSubtree(exe::GuiWidget_FindChildByName(self->field_510, &string, 1), 0);
            }
            characters5 = string.characters.get();
            if (!characters5) {
                leave2 = true;
                break;
            }
            length3 = string.length;
        } while (false);
        if (!leave2) {
            char* p5 = pointer<char>(length3 + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p5), characters5, p5, 1);
        }
    }
    const s32 view5 = self->view;
    bool leave3 = false;
    Object_3* object4{};
    s32 value11{};
    void* p6{};
    switch (view5) {
    case 0: {
        value11 = 0;
        object4 = &self->field_3D4;
        break;
    }
    case 1: {
        value11 = 0;
        p6 = &self->field_444;
        object4 = &self->entries;
        exe::TacticalLibraryScreen_ClearList(self, object4, p6);
        leave3 = true;
        break;
    }
    case 2: {
        value11 = 0;
        object4 = &self->field_3F4;
        break;
    }
    case 3: {
        value11 = 0;
        p6 = &self->field_444;
        object4 = &self->field_3C4;
        exe::TacticalLibraryScreen_ClearList(self, object4, p6);
        leave3 = true;
        break;
    }
    case 4: {
        value11 = 0;
        p6 = &self->field_444;
        object4 = &self->field_404;
        exe::TacticalLibraryScreen_ClearList(self, object4, p6);
        leave3 = true;
        break;
    }
    case 5: case 6: {
        value11 = 0;
        p6 = &self->field_444;
        object4 = &self->field_3F4;
        exe::TacticalLibraryScreen_ClearList(self, object4, p6);
        leave3 = true;
        break;
    }
    case 8: {
        value11 = 0;
        object4 = &self->noseArt;
        break;
    }
    default: {
        value11 = 0;
        leave3 = true;
        break;
    }
    }
    if (!leave3) {
        p6 = &self->field_444;
        exe::TacticalLibraryScreen_ClearList(self, object4, p6);
    }
    s32 value_3C0 = self->field_3C0;
    if (value_3C0 == value11) value_3C0 = value11;
    exe::TacticalLibraryScreen_SelectOrderOfBattleSide(self, value_3C0);
    const s32 view6 = self->view;
    if (view6 == 8) {
        exe::TacticalLibraryScreen_SelectInitialEntry();
    }
    else if (view6 == 6) exe::TacticalLibraryScreen_SetMapsAvailable(self, 1);
    do {
        if (self->field_508 != value11) {
            string.length = value11;
            string.characters.address = value11;
            exe::NativeString_Resize(&string, 14, 1);
            auto* characters6 = string.characters.get();
            if (addressOf(characters6) != u32(value11)) std::memcpy(characters6, pointer<void>(kText_keret_Framebox), u32(string.length + 1));
            const s32 value_5083 = self->field_508;
            at<s32>(&string, 36) = 1;
            auto* childByName5 = exe::GuiWidget_FindChildByName(value_5083, &string, value11);
            at<u8>(&string, 23) = 1;
            if (childByName5) break;
        }
        at<u8>(&string, 23) = 0;
    } while (false);
    if (at<u8>(&string, 36) & 1) {
        auto* characters7 = string.characters.get();
        if (addressOf(characters7) != u32(value11)) {
            char* p7 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters7), characters7, p7, 1);
        }
    }
    if (at<u8>(&string, 23) != 0) {
        string.length = value11;
        string.characters.address = value11;
        exe::NativeString_Resize(&string, 14, 1);
        auto* characters8 = string.characters.get();
        if (addressOf(characters8) != u32(value11)) std::memcpy(characters8, pointer<void>(kText_keret_Framebox), u32(string.length + 1));
        self->guiWidget_5A0.address = addressOf(exe::GuiWidget_FindChildByName(self->field_508, &string, 1));
        auto* characters9 = string.characters.get();
        if (addressOf(characters9) != u32(value11)) {
            char* p8 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p8), characters9, p8, 1);
        }
        auto* guiWidget_5A0 = self->guiWidget_5A0.get();
        s32* p9 = pointer<s32>(at<s32>(guiWidget_5A0, 0) + 88);
        const s32 size = exe::GuiWidget_GetSize(guiWidget_5A0);
        call(u32(*p9), self->guiWidget_5A0, {size});
        string.length = value11;
        string.characters.address = value11;
        exe::NativeString_Resize(&string, 16, 1);
        auto* characters10 = string.characters.get();
        if (addressOf(characters10) != u32(value11)) {
            std::memcpy(characters10, pointer<void>(kText_icon_big_BG_Icon), u32(string.length + 1));
        }
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(self->field_508, &string, value11), advance(&string, 360));
        auto* guiWidget_5A02 = self->guiWidget_5A0.get();
        at<float>(&string, 36) = resolvedPosition->x + 0.0f;
        at<float>(&string, 8) = 0.0f + resolvedPosition->y;
        at<float>(&string, 16) = resolvedPosition->z + 1.0f;
        at<float>(&string, 24) = at<float>(&string, 36);
        at<float>(&string, 28) = at<float>(&string, 8);
        at<float>(&string, 32) = at<float>(&string, 16);
        exe::GuiWidget_SetResolvedPosition(guiWidget_5A02, advance(&string, 24));
        auto* characters11 = string.characters.get();
        if (addressOf(characters11) != u32(value11)) {
            char* p10 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p10), characters11, p10, 1);
        }
        callVirtual(self->guiWidget_5A0.get(), 13 /* SetVisible */, {1});
        string.length = value11;
        string.characters.address = value11;
        exe::NativeString_Resize(&string, 14, 1);
        auto* characters12 = string.characters.get();
        if (addressOf(characters12) != u32(value11)) {
            std::memcpy(characters12, pointer<void>(kText_keret_Framebox), u32(string.length + 1));
        }
        self->guiWidget_5A4.address = addressOf(exe::GuiWidget_FindChildByName(self->field_50C, &string, 1));
        auto* characters13 = string.characters.get();
        if (addressOf(characters13) != u32(value11)) {
            char* p11 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p11), characters13, p11, 1);
        }
        auto* guiWidget_5A4 = self->guiWidget_5A4.get();
        s32* p12 = pointer<s32>(at<s32>(guiWidget_5A4, 0) + 88);
        const s32 size2 = exe::GuiWidget_GetSize(guiWidget_5A4);
        call(u32(*p12), self->guiWidget_5A4, {size2});
        string.length = value11;
        string.characters.address = value11;
        exe::NativeString_Resize(&string, 16, 1);
        auto* characters14 = string.characters.get();
        if (addressOf(characters14) != u32(value11)) {
            std::memcpy(characters14, pointer<void>(kText_icon_big_BG_Icon), u32(string.length + 1));
        }
        auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(self->field_50C, &string, value11), advance(&string, 360));
        auto* guiWidget_5A42 = self->guiWidget_5A4.get();
        at<float>(&string, 36) = resolvedPosition2->x + 0.0f;
        at<float>(&string, 8) = 0.0f + resolvedPosition2->y;
        at<float>(&string, 16) = resolvedPosition2->z + 1.0f;
        at<float>(&string, 24) = at<float>(&string, 36);
        at<float>(&string, 28) = at<float>(&string, 8);
        at<float>(&string, 32) = at<float>(&string, 16);
        exe::GuiWidget_SetResolvedPosition(guiWidget_5A42, advance(&string, 24));
        auto* characters15 = string.characters.get();
        if (addressOf(characters15) != u32(value11)) {
            char* p13 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p13), characters15, p13, 1);
        }
        callVirtual(self->guiWidget_5A4.get(), 13 /* SetVisible */, {1});
        string.length = value11;
        string.characters.address = value11;
        exe::NativeString_Resize(&string, 14, 1);
        auto* characters16 = string.characters.get();
        if (addressOf(characters16) != u32(value11)) {
            std::memcpy(characters16, pointer<void>(kText_keret_Framebox), u32(string.length + 1));
        }
        self->guiWidget_5A8.address = addressOf(exe::GuiWidget_FindChildByName(self->field_510, &string, 1));
        auto* characters17 = string.characters.get();
        if (addressOf(characters17) != u32(value11)) {
            char* p14 = pointer<char>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p14), characters17, p14, 1);
        }
        auto* guiWidget_5A8 = self->guiWidget_5A8.get();
        s32* p15 = pointer<s32>(at<s32>(guiWidget_5A8, 0) + 88);
        const s32 size3 = exe::GuiWidget_GetSize(guiWidget_5A8);
        call(u32(*p15), self->guiWidget_5A8, {size3});
        at<s32>(&string, 72) = value11;
        at<s32>(&string, 76) = value11;
        exe::NativeString_Resize(advance(&string, 72), 16, 1);
        const s32 value12 = at<s32>(&string, 76);
        if (value12 != value11) std::memcpy(pointer<void>(value12), pointer<void>(kText_icon_big_BG_Icon), u32(at<s32>(&string, 72) + 1));
        auto* resolvedPosition3 = exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(self->field_510, advance(&string, 72), value11), advance(&string, 416));
        auto* guiWidget_5A82 = self->guiWidget_5A8.get();
        at<float>(&string, 36) = resolvedPosition3->x + 0.0f;
        at<float>(&string, 8) = 0.0f + resolvedPosition3->y;
        at<float>(&string, 16) = resolvedPosition3->z + 1.0f;
        at<float>(&string, 404) = at<float>(&string, 36);
        at<float>(&string, 408) = at<float>(&string, 8);
        at<float>(&string, 412) = at<float>(&string, 16);
        exe::GuiWidget_SetResolvedPosition(guiWidget_5A82, advance(&string, 404));
        const s32 value13 = at<s32>(&string, 76);
        if (value13 != value11) {
            char* p16 = pointer<char>(at<s32>(&string, 72) + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p16), value13, p16, 1);
        }
        callVirtual(self->guiWidget_5A8.get(), 13 /* SetVisible */, {1});
    }
    self->field_5B4 = -1.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_Enter), "auto_menu", "TacticalLibraryScreen_Enter", GAME_MEMBER(TacticalLibraryScreen_Enter)},
};
const bool installed = install(rows);
}  // namespace
}
