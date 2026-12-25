// xmenu58f5b0m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu58f5b0m_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"
#include "own/menu/briefing_page.h"

namespace game::xmenu58f5b0m {
namespace {
// 58F5B0
// to polish: 80 places without a name, long
void MainMenu_BindObjectiveGroups(MainMenu* self) {
    auto* child_8 = self->field_2CC.field_8.get();
    auto* object = &self->field_2CC;
    checked::checkIteratorRange(object->field_4, addressOf(child_8));
    const s32 value_4 = object->field_4;
    checked::checkIteratorRange(value_4, object->field_8.address);
    struct { String part; u8 rest[92]; } string_{};
    String& string = string_.part;
    exe::function_51AEB0(object, advance(&string, 72), object, value_4, object, child_8);
    auto* child_82 = self->field_2DC.field_8.get();
    auto* object2 = &self->field_2DC;
    checked::checkIteratorRange(object2->field_4, addressOf(child_82));
    const s32 value_42 = object2->field_4;
    checked::checkIteratorRange(value_42, object2->field_8.address);
    exe::function_51AEB0(object2, advance(&string, 72), object2, value_42, object2, child_82);
    auto* selectedMission = exe::MainMenu_GetSelectedMission();
    at<s32>(&string, 12) = addressOf(selectedMission);
    const s32 sideIndex = exe::MissionRecord_SideIndex(selectedMission);
    auto* layer = as<String>(advance(&selectedMission->sides[sideIndex], 4));
    const u32 pages = g_E198AC->field_64 + 300;
    GuiWidget* index2 = layer->length ? (*exe::STL_BriefingPageMap_Index(pages, layer)).get() : nullptr;   // memreview: the look-up of a name that is not there would put an entry without a page into the map
    if (!index2) {
        x32::glog("mission tree: briefingGuiLayer \"%s\" has no page, the usual one is shown", layer->characters ? as<char>(layer->characters.get()) : "");
        index2 = pointer<GuiWidget>(::menu::standInPage(pages));
    }
    self->guiWidget_2C8.address = addressOf(index2);
    callVirtual(index2, 13 /* SetVisible */, {1});
    as<String>(&string.characters)->construct(pointer<char>(kText_BG_01_Group));
    self->field_2EC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C8, &string.characters, 1));
    as<String>(&string.characters)->destroy();
    advance(&string, 16)->construct(pointer<char>(kText__1_pri_objective_Group));
    advance(&string, 24)->construct(pointer<char>(kText__1_pri_Group));
    self->field_64 = 1;
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiWidget_2C8, advance(&string, 16), 0);
    string.length = addressOf(childByName);
    while (childByName) {
        auto* childByName2 = exe::GuiWidget_FindChildByName(self->guiWidget_2C8, advance(&string, 24), 1);
        const s32 value_43 = self->field_2CC.field_4;
        string.characters.address = addressOf(childByName2);
        const u32 value = value_43 != 0 ? u32(s32(self->field_2CC.field_8.address) - value_43 >> 2) : 0u;
        if (value_43 != 0 && value < u32(self->field_2CC.field_C - value_43 >> 2)) {
            auto* child_83 = self->field_2CC.field_8.get();
            child_83->field_0.address = addressOf(childByName);
            self->field_2CC.field_8.address = addressOf(&child_83->field_4);
        }
        else {
            auto* child_84 = self->field_2CC.field_8.get();
            auto* object3 = &self->field_2CC;
            checked::checkIteratorRange(value_43, addressOf(child_84));
            exe::function_51C5F0(object3, advance(&string, 80), object3, child_84, &string);
        }
        const s32 value_44 = self->field_2DC.field_4;
        const u32 value2 = value_44 != 0 ? u32(s32(self->field_2DC.field_8.address) - value_44 >> 2) : 0u;
        if (value_44 != 0 && value2 < u32(self->field_2DC.field_C - value_44 >> 2)) {
            auto* child_85 = self->field_2DC.field_8.get();
            child_85->field_0.address = addressOf(childByName2);
            self->field_2DC.field_8.address = addressOf(&child_85->field_4);
        }
        else {
            auto* child_86 = self->field_2DC.field_8.get();
            auto* object4 = &self->field_2DC;
            checked::checkIteratorRange(value_44, addressOf(child_86));
            exe::function_51C5F0(object4, advance(&string, 88), object4, child_86, &string.characters);
        }
        callVirtual(childByName, 13, {0});
        callVirtual(childByName2, 13, {0});
        ++self->field_64;
        at<s32>(&string, 32) = 0;
        at<s32>(&string, 36) = 0;
        exe::NativeString_Resize(advance(&string, 32), 20, 1);
        const s32 value3 = at<s32>(&string, 36);
        const s32 value4 = at<s32>(&string, 32);
        if (value3 != 0) std::memcpy(pointer<void>(value3), pointer<void>(kText_pri_objective_Group), u32(value4 + 1));
        auto* concat = exe::NativeString_Concat(exe::NativeString_FromInt(advance(&string, 56), self->field_64), advance(&string, 48), advance(&string, 32));
        advance(&string, 16)->assign(*concat);
        advance(&string, 48)->destroy();
        advance(&string, 56)->destroy();
        if (value3 != 0) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, value3, value4 + 1, 1);
        }
        at<s32>(&string, 40) = 0;
        at<s32>(&string, 44) = 0;
        exe::NativeString_Resize(advance(&string, 40), 10, 1);
        const s32 value5 = at<s32>(&string, 44);
        const s32 value6 = at<s32>(&string, 40);
        if (value5 != 0) std::memcpy(pointer<void>(value5), pointer<void>(kText_pri_Group), u32(value6 + 1));
        auto* concat2 = exe::NativeString_Concat(exe::NativeString_FromInt(advance(&string, 72), self->field_64), advance(&string, 64), advance(&string, 40));
        advance(&string, 24)->assign(*concat2);
        advance(&string, 64)->destroy();
        advance(&string, 72)->destroy();
        if (value5 != 0) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value5, value6 + 1, 1);
        }
        childByName = exe::GuiWidget_FindChildByName(self->guiWidget_2C8, advance(&string, 16), 0);
        string.length = addressOf(childByName);
    }
    --self->field_64;
    exe::NativeString_Resize(advance(&string, 16), 21, 0);
    const s32 value7 = at<s32>(&string, 20);
    if (value7 != 0) std::memcpy(pointer<void>(value7), pointer<void>(kText__1_sec_objective_Group), u32(at<s32>(&string, 16)));
    exe::NativeString_Resize(advance(&string, 24), 11, 0);
    const s32 value8 = at<s32>(&string, 28);
    if (value8 != 0) std::memcpy(pointer<void>(value8), pointer<void>(kText__1_sec_Group), u32(at<s32>(&string, 24)));
    self->field_68 = 1;
    auto* childByName3 = exe::GuiWidget_FindChildByName(self->guiWidget_2C8, advance(&string, 16), 0);
    string.length = addressOf(childByName3);
    if (childByName3) {
        for (;;) {
            auto* childByName4 = exe::GuiWidget_FindChildByName(self->guiWidget_2C8, advance(&string, 24), 1);
            const s32 value_45 = self->field_2CC.field_4;
            auto* object5 = &self->field_2CC;
            string.characters.address = addressOf(childByName4);
            const u32 value9 = value_45 != 0 ? u32(s32(object5->field_8.address) - value_45 >> 2) : 0u;
            if (value_45 != 0 && value9 < u32(object5->field_C - value_45 >> 2)) {
                auto* child_87 = object5->field_8.get();
                child_87->field_0.address = addressOf(childByName3);
                object5->field_8.address = addressOf(&child_87->field_4);
            }
            else {
                auto* child_88 = object5->field_8.get();
                checked::checkIteratorRange(value_45, addressOf(child_88));
                exe::function_51C5F0(object5, advance(&string, 88), object5, child_88, &string);
                childByName3 = pointer<char>(string.length);
            }
            const s32 value_46 = self->field_2DC.field_4;
            auto* object6 = &self->field_2DC;
            const u32 value10 = value_46 != 0 ? u32(s32(object6->field_8.address) - value_46 >> 2) : 0u;
            if (value_46 != 0 && value10 < u32(object6->field_C - value_46 >> 2)) {
                auto* child_89 = object6->field_8.get();
                child_89->field_0.address = addressOf(childByName4);
                object6->field_8.address = addressOf(&child_89->field_4);
            }
            else {
                auto* child_810 = object6->field_8.get();
                checked::checkIteratorRange(value_46, addressOf(child_810));
                exe::function_51C5F0(object6, advance(&string, 80), object6, child_810, &string.characters);
                childByName3 = pointer<char>(string.length);
            }
            callVirtual(childByName3, 13, {0});
            callVirtual(childByName4, 13, {0});
            ++self->field_68;
            at<s32>(&string, 40) = 0;
            at<s32>(&string, 44) = 0;
            exe::NativeString_Resize(advance(&string, 40), 20, 1);
            const s32 value11 = at<s32>(&string, 44);
            const s32 value12 = at<s32>(&string, 40);
            if (value11 != 0) std::memcpy(pointer<void>(value11), pointer<void>(kText_sec_objective_Group), u32(value12 + 1));
            auto* concat3 = exe::NativeString_Concat(exe::NativeString_FromInt(advance(&string, 64), self->field_68), advance(&string, 72), advance(&string, 40));
            advance(&string, 16)->assign(*concat3);
            advance(&string, 72)->destroy();
            advance(&string, 64)->destroy();
            if (value11 != 0) {
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, value11, value12 + 1, 1);
            }
            at<s32>(&string, 32) = 0;
            at<s32>(&string, 36) = 0;
            exe::NativeString_Resize(advance(&string, 32), 10, 1);
            const s32 value13 = at<s32>(&string, 36);
            const s32 value14 = at<s32>(&string, 32);
            if (value13 != 0) std::memcpy(pointer<void>(value13), pointer<void>(kText_sec_Group), u32(value14 + 1));
            auto* concat4 = exe::NativeString_Concat(exe::NativeString_FromInt(advance(&string, 48), self->field_68), advance(&string, 56), advance(&string, 32));
            advance(&string, 24)->assign(*concat4);
            advance(&string, 56)->destroy();
            advance(&string, 48)->destroy();
            if (value13 != 0) {
                auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, value13, value14 + 1, 1);
            }
            auto* childByName5 = exe::GuiWidget_FindChildByName(self->guiWidget_2C8, advance(&string, 16), 0);
            string.length = addressOf(childByName5);
            if (!childByName5) break;
            childByName3 = pointer<char>(string.length);
        }
    }
    MissionRecord* missionRecord = pointer<MissionRecord>(at<s32>(&string, 12));
    --self->field_68;
    self->field_6C = 0;
    auto* object7 = &missionRecord->sides[exe::MissionRecord_SideIndex(missionRecord)];
    u32 value15 = 0u;
    for (;;) {
        const s32 value_38 = object7->field_38;
        if (value_38 == 0 || value15 >= u32(object7->field_3C - value_38 >> 3)) break;
        ++self->field_6C;
        ++value15;
    }
    advance(&string, 24)->destroy();
    advance(&string, 16)->destroy();
}

// 59F9B0
void HudMapScreen_HideUnusedArrowWidgets(HudMapScreen* self) {
    s32 value_548 = self->field_548;
    s32 value{};
    for (;;) {
        auto* iconArray = self->iconArray.get();
        ++value_548;
        const s32 value2 = !iconArray ? 0 : iconArray->field_4;
        if (value_548 >= value2) {
            self->field_548 = -1;
            return;
        }
        auto* object = self->iconArray->field_0.get()[value_548].get();
        callVirtual(object->field_4.get(), 13, {0});
        auto* object2 = &object->field_8;
        s32 value3 = 8;
        for (;;) {
            callVirtual(object2->field_0.get(), 13, {0});
            object2 = advance(object2, 4);
            value = value3 - 1;
            if (value3 == 1) break;
            value3 = value;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MainMenu_BindObjectiveGroups), "auto_menu", "MainMenu_BindObjectiveGroups", GAME_MEMBER(MainMenu_BindObjectiveGroups)},
    {EXE_ROW(fn::hud::BSP_HudMapScreen_HideUnusedArrowWidgets), "auto_menu", "HudMapScreen_HideUnusedArrowWidgets", GAME_MEMBER(HudMapScreen_HideUnusedArrowWidgets)},
};
extern "C" const x32::Fn k3a_0059F9B0 = GAME_MEMBER(HudMapScreen_HideUnusedArrowWidgets); extern "C" void k3_0059F9B0(x32::Cpu& c) { k3a_0059F9B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
