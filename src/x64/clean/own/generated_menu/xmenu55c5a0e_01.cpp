// xmenu55c5a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/menu/binding_guard.h"
#include "xmenu55c5a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu55c5a0e {
namespace {
// 55C5A0
// to polish: 48 places without a name, block left with break, long
void ControlBindingScreen_UpdateBindingRowText(ControlBindingScreen* self) {
    struct { String part; u8 rest[16]; } string7_{};
    String& string7 = string7_.part;
    at<s32>(&string7, 20) = addressOf(self);
    auto* singleton = exe::InputSettings_GetSingleton(self);
    const s32 value_16C = self->field_16C;
    at<s32>(&string7, 8) = addressOf(singleton);
    checked::checkIterator(singleton->field_18 != 0 && u32(value_16C) < u32(s32(at<u32>(singleton, 28) - singleton->field_18) >> 3));
    GuiWidget* guiWidget = pointer<GuiWidget>(singleton->field_18 + value_16C * 8);
    struct { String part; u8 rest[4]; } string8_{};
    String& string8 = string8_.part;
    at<s32>(&string8, 8) = addressOf(guiWidget);
    auto* n9C = exe::STL_InputDeviceMap_Index_N9C(&singleton->field_8, guiWidget);
    auto* guiWidget2 = as<GuiWidget>(advance(self->field_20.get(), 332));
    at<s32>(&string7, 16) = addressOf(n9C);
    auto* table = (*guiWidget2->head.get()).get();
    at<s32>(&string7, 12) = addressOf(guiWidget2);
    struct { String part; u8 rest[8]; } string9_{};
    String& string9 = string9_.part;
    at<s32>(&string9, 12) = addressOf(table);
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    String string2{};
    String string3{};
    struct { String part; u8 rest[8]; } string4_{};
    String& string4 = string4_.part;
    String string5{};
    String string6{};
    Object_4 local{};
    String string10{};
    Object_4 local2{};
    String string11{};
    s32 stricmp{};
    Object_4* object{};
    Object_8* object2{};
    Object_10* child_4{};
    Object_10* lowerBound{};
    Object_10* child_42{};
    for (;;) {
        Object_9* object3 = pointer<Object_9>(at<s32>(pointer<u8>(at<s32>(&string7, 20)), 32));
        auto* guiWidget_150 = object3->guiWidget_150.get();
        checked::checkIterator(addressOf(guiWidget2) == addressOf(object3) + 332);
        if (table == guiWidget_150) {
            exe::ControlBindingScreen_ShowConflictText(at<s32>(&string7, 20));
            return;
        }
        checked::checkIterator(addressOf(table) != at<u32>(guiWidget2, 4));
        const s32 global_E086A0 = g_E086A0;
        auto* size = table->size.get();
        at<s32>(&string, 12) = addressOf(size);
        string4.construct(pointer<char>(global_E086A0));
        auto* childByName = exe::GuiWidget_FindChildByName(size, &string4, 0);
        auto* characters = string4.characters.get();
        const bool yes = !childByName;
        if (characters) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string4.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, sizedStoragePool, 1);
        }
        if (!yes) {
            const s32 global_E086A02 = g_E086A0;
            string2.construct(pointer<char>(global_E086A02));
            auto* string12 = as<String>(advance(exe::GuiWidget_FindChildByName(at<s32>(&string, 12), &string2, 1), 244));
            string.length = 0;
            string.characters.address = 0;
            string.assign(*string12);
            string2.destroy();
            do {
                object2 = pointer<Object_8>(at<s32>(&string7, 16));
                child_4 = object2->field_4.get();
                lowerBound = exe::STL_WordVectorMap_LowerBound(object2, &string);
                child_42 = object2->field_4.get();
                local.field_4.address = addressOf(lowerBound);
                local.field_0.address = addressOf(object2);
                if (lowerBound != child_42) {
                    if (string.length == 0) {
                        stricmp = lowerBound->field_C != 0 ? -1 : 0;
                    }
                    else {
                        if (lowerBound->field_C == 0) {
                            object = &local;
                            break;
                        }
                        stricmp = exe::stricmp(string.characters, lowerBound->field_10);
                    }
                    if (stricmp >= 0) {
                        object = &local;
                        break;
                    }
                }
                local2.field_4.address = object2->field_4.address;
                local2.field_0.address = addressOf(object2);
                object = &local2;
            } while (false);
            auto* child_43 = object->field_4.get();
            checked::checkIteratorOwner(object->field_0.address, addressOf(object2));
            if (child_43 != child_4) {
                const s32 global_E086A4 = g_E086A4;
                string5.construct(pointer<char>(global_E086A4));
                GuiWidget* guiWidget4 = pointer<GuiWidget>(at<s32>(&string, 12));
                at<s32>(&string, 8) = addressOf(exe::GuiWidget_FindChildByName(guiWidget4, &string5, 1));
                string5.destroy();
                const s32 global_E086A8 = g_E086A8;
                string3.construct(pointer<char>(global_E086A8));
                auto* childByName2 = exe::GuiWidget_FindChildByName(guiWidget4, &string3, 1);
                auto* characters2 = string3.characters.get();
                at<s32>(&string4, 12) = addressOf(childByName2);
                if (characters2) {
                    SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(string3.length + 1);
                    auto* singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, sizedStoragePool2, 1);
                }
                GuiWidget* guiWidget5 = pointer<GuiWidget>(at<s32>(&string8, 8));
                InputSettings* inputSettings = pointer<InputSettings>(at<s32>(&string7, 8));
                const s32 bindingSlotText = exe::InputSettings_BindingSlotText(inputSettings, &string10, guiWidget5, &string, 0);
                exe::GuiText_SetLocalisedSource(at<s32>(&string, 8), childByName2, bindingSlotText, 1);
                string10.destroy();
                exe::GuiText_SetLocalisedSource(childByName2, childByName2, exe::InputSettings_BindingSlotText(inputSettings, &string11, guiWidget5, &string, 1), 1);
                string11.destroy();
                const s32 value = exe::InputSettings_FindBindingConflict(inputSettings, guiWidget5, &string, 0, 0);
                const s32 global_E086AC = g_E086AC;
                at<u8>(&string4, 8) = u8(value);
                string7.construct(pointer<char>(global_E086AC));
                auto* childByName3 = exe::GuiWidget_FindChildByName(at<s32>(&string, 12), &string7, 1);
                string7.destroy();
                callVirtual(childByName3, 13 /* SetVisible */, {at<s32>(&string4, 8)});
                if (u8(value) != 0) {
                    exe::NativeString_Assign(&string9, kText_Left_Text);
                    at<float>(&string, 8) = at<float>(pointer<u8>(at<s32>(&string, 8)), 276) / 9.6e+02f;
                    const float x = -at<float>(&string, 8);
                    exe::GuiWidget_SetLocalX(exe::GuiWidget_FindChildByName(childByName3, &string9, 1), x);
                    string9.destroy();
                }
                const s32 value2 = exe::InputSettings_FindBindingConflict(at<s32>(&string7, 8), guiWidget5, &string, 1, 0);
                const s32 global_E086B0 = g_E086B0;
                at<u8>(&string4, 8) = u8(value2);
                string6.construct(pointer<char>(global_E086B0));
                auto* childByName4 = exe::GuiWidget_FindChildByName(at<s32>(&string, 12), &string6, 1);
                string6.destroy();
                callVirtual(childByName4, 13 /* SetVisible */, {at<s32>(&string4, 8)});
                if (u8(value2) != 0) {
                    exe::NativeString_Assign(&string8, kText_Left_Text);
                    at<float>(&string4, 12) = at<float>(pointer<u8>(at<s32>(&string4, 12)), 276) / 9.6e+02f;
                    const float x2 = -at<float>(&string4, 12);
                    exe::GuiWidget_SetLocalX(exe::GuiWidget_FindChildByName(childByName4, &string8, 1), x2);
                    string8.destroy();
                }
            }
            string.destroy();
            guiWidget2 = pointer<GuiWidget>(at<s32>(&string7, 12));
        }
        GuiWidget* guiWidget3 = pointer<GuiWidget>(at<s32>(&string9, 12));
        checked::checkIterator(addressOf(guiWidget3) != at<u32>(guiWidget2, 4));
        table = pointer<GuiWidget>(guiWidget3->table);
        at<s32>(&string9, 12) = addressOf(table);
    }
}

// 55CCC0
void ControlBindingScreen_AdjustSetting(ControlBindingScreen* self, s32 arg1) {
    auto* singleton = exe::InputSettings_GetSingleton(self);
    const s32 value_16C = self->field_16C;
    checked::checkIterator(singleton->field_18 != 0 && u32(value_16C) < u32(s32(at<u32>(singleton, 28) - singleton->field_18) >> 3));
    const s32 value = singleton->field_18 + value_16C * 8;
    const s32 n9C = addressOf(exe::STL_InputDeviceMap_Index_N9C(&singleton->field_8, value));
    auto* p = &self->field_184;
    auto* n2C = exe::STL_Tree_MapIndex_StringSensitivity_N2C(n9C + 24, p);
    WeatherFloatMap* weatherFloatMap = pointer<WeatherFloatMap>(n9C + 36);
    auto* orInsert = exe::WeatherFloatMap_LookupOrInsert(weatherFloatMap, p);
    const float orInsert2 = *orInsert;
    const s32 n2C2 = *n2C;
    if (n2C2 == 3 || n2C2 == 4) {
        const bool toggle = as<String>(p)->view() == binding::option;
        const float x = toggle ? (binding::enabled(orInsert2) ? -2.0f : 2.0f) : -0.0f - orInsert2;
        exe::InputConfiguration_SetDeviceAxisValue(singleton, value, p, x);
        auto* guiWidget_70 = self->field_190->guiWidget_70.get();
        const auto label = toggle ? (x > 0 ? "globals.yes" : "globals.no")
                                  : pointer<char>(x > 0 ? kText_FE_opt_normal : kText_FE_opt_inverted);
        OwnedString text(pointer<char>(kText_var_Text));
        OwnedString valueText(label);
        exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(guiWidget_70, &text, 1), 1, valueText.characters, 1);
        self->field_19C = 1;
        return;
    }
    float x2 = float(arg1) * 0.25f + orInsert2;
    if (0.25f > x2) {
        x2 = 0.25f;
    }
    else if (x2 > 2.75f) x2 = 2.75f;
    exe::InputConfiguration_SetDeviceAxisValue(singleton, value, p, x2);
    auto* guiWidget_702 = self->field_190->guiWidget_70.get();
    auto* orInsert3 = exe::WeatherFloatMap_LookupOrInsert(weatherFloatMap, p);
    exe::ControlBindingScreen_SetSliderRow(guiWidget_702, -1 - s32(*orInsert3 * -4.0f));
    self->field_19C = 1;
}

// 55D180
// to be polished: plain form, because: plain form asked for
void enter_55D180(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_ControlBindingScreen_OnListboxSelectionChang;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word28 = ebp;
    ebp = arg1;
    { const u32 result = u32(ebp); zero = result == 0; }
    word2C = esi;
    esi = ecx;
    if (zero) goto at55D30E;
    word30 = edi;
    edi = arg2;
    ecx = edi;
    enter(c, entry - 0x30, game::exe::fn::listbox::selectedRow, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x34);  // GuiListbox_GetSelectedIndex
    ecx = memory<u32>(esi + 0x160);
    memory<u32>(esi + ecx * 4 + 0x164) = eax;
    if (memory<u32>(esi + 0x160) != 0) goto at55D26D;
    word34 = game::exe::var::text::help;  // "_help"
    ecx = entry - 0x24;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x5C);  // NativeString_Assign
    edx = entry - 0x24;
    word34 = edx;
    eax = entry - 0x14;
    word38 = eax;
    ecx = ebp + 0xF4;
    word4 = 0;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x79);  // NativeString_Concat
    ecx = memory<u32>(game::exe::var::helpBar);
    word34 = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x34, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x8A);  // MainMenuCommandBar_SetHelpLine
    eax = word10;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at55D22E;
    ecx = word14;
    word34 = 1;
    ecx += 1;
    word38 = ecx;
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0xA7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0xAE);  // SizedStoragePool_ReturnBlock
at55D22E:
    eax = word20;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at55D30D;
    ecx = word24;
    word34 = 1;
    ecx += 1;
    word38 = ecx;
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0xD2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0xD9);  // SizedStoragePool_ReturnBlock
    edi = word30;
    esi = word2C;
    ebp = word28;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
at55D26D:
    eax = memory<u32>(esi + 0x160);
    if (eax != 1) goto at55D2D9;
    word34 = game::exe::var::text::FE_pc_cs_loadcontrollerpreset_help;  // "FE_pc.cs_loadcontrollerpreset_help"
    ecx = entry - 0x1C;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x106);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::helpBar);
    edx = entry - 0x1C;
    word34 = edx;
    word4 = 2;
    enter(c, entry - 0x34, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x11E);  // MainMenuCommandBar_SetHelpLine
    ecx = word18;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at55D30D;
    eax = word1C;
    word34 = 1;
    eax += 1;
    word38 = eax;
    word3C = ecx;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x13E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x145);  // SizedStoragePool_ReturnBlock
    edi = word30;
    esi = word2C;
    ebp = word28;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
at55D2D9:
    if (eax != 2) goto at55D30D;
    if (edi != memory<u32>(esi + 0x18)) goto at55D30D;
    esi += u32(-8);
    ecx = esi;
    enter(c, entry - 0x30, game::exe::fn::camera::BSP_ControlBindingScreen_RefreshSelectedBinding, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x16D);  // ControlBindingScreen_RefreshSelectedBinding
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x60);
    word34 = 1;
    ecx = edi;
    enter(c, entry - 0x34, edx, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x178);
    goto at55D300;
at55D300:
    word34 = 0;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::camera::BSP_ControlBindingScreen_ScrollToSelection, game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang + 0x189);  // ControlBindingScreen_ScrollToSelection
    if (u8(eax) != 0) goto at55D300;
at55D30D:
    edi = word30;
at55D30E:
    ecx = wordC;
    esi = word2C;
    ebp = word28;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// 55F710
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_55F710(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word528 = memory<u32>(entry - 0x528);
    u32 &word52C = memory<u32>(entry - 0x52C), &word530 = memory<u32>(entry - 0x530), &word534 = memory<u32>(entry - 0x534), &word538 = memory<u32>(entry - 0x538);
    u32 &word53C = memory<u32>(entry - 0x53C), &word540 = memory<u32>(entry - 0x540), &word544 = memory<u32>(entry - 0x544), &word550 = memory<u32>(entry - 0x550);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::loadSelectedPreset;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word534 = esi;
    word538 = edi;
    edi = ecx;
    if (memory<u8>(edi + 0x38) == 0) goto at55F87F;
    ecx = memory<u32>(edi + 0x1C);
    enter(c, entry - 0x538, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x31);  // STL_inst_00425e50
    esi = eax + 0xF4;
    eax = entry - 0x530;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    word530 = 0;
    word52C = 0;
    if (zero) goto at55F788;
    eax = memory<u32>(esi);
    word53C = 1;
    word540 = eax;
    ecx = entry - 0x530;
    enter(c, entry - 0x540, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x5D);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto at55F788;
    ecx = word530;
    edx = memory<u32>(esi + 4);
    eax = word52C;
    word53C = ecx;
    word540 = edx;
    word544 = eax;
    enter(c, entry - 0x544, game::exe::fn::other::memcpy, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x75);  // _memcpy
at55F788:
    word4 = 0;
    enter(c, entry - 0x538, game::exe::fn::mission::inputSettings, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x88);  // InputSettings_GetSingleton
    ecx = entry - 0x4FC;
    word53C = ecx;
    ecx = eax + 0x78;
    enter(c, entry - 0x53C, game::exe::fn::lua::globals, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x95);  // LuaStateOwner_GetGlobals
    word53C = game::exe::var::text::ControlPresets;  // "ControlPresets"
    edx = entry - 0x524;
    word540 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x540, game::exe::fn::lua::byName, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0xAE);  // LuaObject_GetByName
    ecx = entry - 0x530;
    word53C = ecx;
    edx = entry - 0x4E8;
    word540 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x540, game::exe::fn::units::valueAtString, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0xC7);  // LuaObject_GetByNativeString_00b68100
    ecx = entry - 0x524;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x538, game::exe::fn::lua::end, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0xD8);  // LuaObject_Destruct
    ecx = entry - 0x4FC;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x538, game::exe::fn::lua::end, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0xE9);  // LuaObject_Destruct
    eax = entry - 0x4E8;
    ecx = (entry - 0x54C);
    word528 = (entry - 0x54C);
    word550 = eax;
    enter(c, entry - 0x550, game::exe::fn::luaObject::copyConstruct, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0xFC);  // LuaObject_CopyConstruct
    ecx = entry - 0x510;
    enter(c, entry - 0x54C, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x105);  // LuaReader_Construct
    word53C = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x53C, game::exe::fn::mission::inputSettings, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x113);  // InputSettings_GetSingleton
    ecx = eax;
    enter(c, entry - 0x53C, game::exe::fn::mission::readKeyboard, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x11A);  // InputSettings_ReadKeyboardArchive
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x538, game::exe::fn::saved::endReader, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x12B);  // LuaReader_DestroyStackInstance
    ecx = entry - 0x4E8;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x538, game::exe::fn::lua::end, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x13C);  // LuaObject_Destruct
    eax = word52C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at55F959;
    ecx = word530;
    word53C = 1;
    ecx += 1;
    word540 = ecx;
    word544 = eax;
    enter(c, entry - 0x544, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x163);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x544, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x16A);  // SizedStoragePool_ReturnBlock
    goto at55F959;
at55F87F:
    ecx = entry - 0x4D4;
    enter(c, entry - 0x538, game::exe::fn::mission::constructScripts, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x178);  // LuaStateOwner_Construct
    word53C = 1;
    ecx = entry - 0x4D4;
    word4 = 7;
    enter(c, entry - 0x53C, game::exe::fn::mission::openScripts, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x18E);  // LuaStateOwner_Open
    word53C = 1;
    ecx = edi + 0x3C;
    word540 = ecx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x540, game::exe::fn::mission::runFile, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x19D);  // LuaStateOwner_RunScriptWithOverrides
    edx = entry - 0x510;
    word53C = edx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x53C, game::exe::fn::lua::globals, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x1AB);  // LuaStateOwner_GetGlobals
    word53C = game::exe::var::text::Preset;  // "Preset"
    ecx = entry - 0x524;
    word540 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x540, game::exe::fn::lua::byName, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x1C4);  // LuaObject_GetByName
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x538, game::exe::fn::lua::end, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x1D5);  // LuaObject_Destruct
    ecx = entry - 0x524;
    enter(c, entry - 0x538, game::exe::fn::planes::luaIsNil, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x1DE);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at55F934;
    edx = entry - 0x524;
    ecx = (entry - 0x54C);
    word528 = (entry - 0x54C);
    word550 = edx;
    enter(c, entry - 0x550, game::exe::fn::luaObject::copyConstruct, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x1F5);  // LuaObject_CopyConstruct
    ecx = entry - 0x4FC;
    enter(c, entry - 0x54C, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x1FE);  // LuaReader_Construct
    word53C = eax;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x53C, game::exe::fn::mission::inputSettings, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x20C);  // InputSettings_GetSingleton
    ecx = eax;
    enter(c, entry - 0x53C, game::exe::fn::mission::readKeyboard, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x213);  // InputSettings_ReadKeyboardArchive
    ecx = entry - 0x4FC;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x538, game::exe::fn::saved::endReader, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x224);  // LuaReader_DestroyStackInstance
at55F934:
    ecx = entry - 0x524;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x538, game::exe::fn::lua::end, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x235);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x538, game::exe::fn::mission::endScripts, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x249);  // LuaStateOwner_Close_00b669a0
at55F959:
    word53C = 0;
    ecx = edi;
    enter(c, entry - 0x53C, game::exe::fn::controlBindingScreen::refreshPage, game::exe::fn::controlBindingScreen::loadSelectedPreset + 0x252);  // ControlBindingScreen_RefreshPage
    ecx = wordC;
    edi = word538;
    memory<u32>(x32::g_fs) = ecx;
    esi = word534;
    c.esp = entry + 4; return;
}

// 55FA80
void ControlBindingScreen_Enter(ControlBindingScreen* self) {
    String string2{};
    if (g_E188A8->field_61F == 0) {
        exe::NativeString_Assign(&string2, kText_Main_Listbox);
        self->guiWidget_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string2, 1));
        string2.destroy();
        exe::NativeString_Assign(&string2, kText_Ingame_Main_Listbox);
    }
    else {
        exe::NativeString_Assign(&string2, kText_Ingame_Main_Listbox);
        self->guiWidget_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string2, 1));
        string2.destroy();
        exe::NativeString_Assign(&string2, kText_Main_Listbox);
    }
    callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_14, &string2, 1), 13 /* SetVisible */, {0});
    string2.destroy();
    String string{};
    string.construct(pointer<char>(kText_MainListbox_Text));
    self->guiWidget_24.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    exe::GuiListbox_SetListener(self->guiWidget_1C, &self->field_8);
    callVirtual(self->guiWidget_1C.get(), 13 /* SetVisible */, {1});
    exe::ControlBindingScreen_RefreshPage(self, 0);
    self->field_10 = 0.25f;
    self->field_E4 = 0;
    self->field_38 = 1;
    const s32 length2 = self->field_3C.length;
    auto* string3 = &self->field_3C;
    if (length2 != 0) {
        auto* characters = string3->characters.get();
        const s32 value = u32(length2) < 0x7FFFFFFFu ? length2 : 0x7fffffff;
        exe::memmove(characters, characters + value, length2 - value);
        exe::NativeString_Resize(string3, string3->length - value, 1);
    }
}

// 560210
// to polish: 3 places without a name
void ControlBindingScreen_ConfirmOrNextDevice(ControlBindingScreen* self) {
    if (self->field_19C == 0) {
        exe::InputSettings_CopyShadowToPrimary(exe::InputSettings_GetSingleton(self));
        ++self->field_16C;
        exe::ControlBindingScreen_RefreshPage(self, 0);
        return;
    }
    String string2{};
    const s32 assign = exe::NativeString_Assign(&string2, kText_FE_opt_cancel);
    exe::STL_CheckedNativeStringVector_Append(advance(exe::MenuPromptScreen_GetSingleton(0), 616), assign);
    string2.destroy();
    const s32 assign2 = exe::NativeString_Assign(&string2, kText_FE_opt_discard);
    exe::STL_CheckedNativeStringVector_Append(advance(exe::MenuPromptScreen_GetSingleton(0), 616), assign2);
    string2.destroy();
    const s32 assign3 = exe::NativeString_Assign(&string2, kText_globals_accept);
    exe::STL_CheckedNativeStringVector_Append(advance(exe::MenuPromptScreen_GetSingleton(0), 616), assign3);
    string2.destroy();
    exe::MenuPromptScreen_GetSingleton(0)->field_284 = 0;
    String string4{};
    exe::NativeString_Assign(&string4, s32(game::exe::var::strings::empty));
    String string3{};
    exe::NativeString_Assign(&string3, kText_FE_opt_acceptchanges);
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton, 0, &string3, 4, kFunction_ControlBindingScreen_OnRevertPromptResult, 0, &string4, 0, 0, string.length, string.characters, 1);
    string3.destroy();
    string4.destroy();
}

// 560BF0
// to polish: 8 places without a name
void ControlBindingScreen_HandleGuiEvent(ControlBindingScreen* self, s32 extra, Object_19* object) {
    if (self->field_15C == 3 || callVirtual<s32>(object, 23) == 16) return;
    if (callVirtual<s32>(object, 23) == 6) {
        auto* child_70 = object->field_70.get();
        if (child_70 != self->field_1F0.get()) {
            const s32 value_D8 = child_70->field_D8;
            if (value_D8 == 0) return;
            auto* orCreate = exe::GuiManager_GetOrCreate(0);
            const bool yes = orCreate->pointer > 0.625f;
            auto* controlBindingScreen = advance(self, -12);
            self->field_174 = yes;
            exe::ControlBindingScreen_RefreshSelectedBinding(controlBindingScreen);
            exe::GuiListbox_SelectIndex(self->guiWidget_14, u16(value_D8));
            if (s16(callVirtual<s32>(object, 38)) > 1) {
                if (exe::NativeString_HasPrefixAt(callVirtual<String*>(object, 10), kText_arrow_left_Icon, 0)) {
                    exe::ControlBindingScreen_AdjustSetting(controlBindingScreen, -1);
                    return;
                }
                if (!exe::NativeString_HasPrefixAt(callVirtual<String*>(object, 10), kText_arrow_right_Icon, 0)) return;
                exe::ControlBindingScreen_AdjustSetting(controlBindingScreen, 1);
            }
            return;
        }
    }
    if (callVirtual<s32>(object, 23) == 2) {
        const u32 value_D82 = object->field_D8;
        if (value_D82 == 0u) return;
        auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
        const bool yes2 = orCreate2->pointer > 0.625f;
        self->field_174 = yes2;
        exe::ControlBindingScreen_RefreshSelectedBinding(advance(self, -12));
        exe::GuiListbox_SelectIndex(self->guiWidget_14, u16(value_D82));
        return;
    }
    if (callVirtual<s32>(object, 23) != 3) {
        if (object == self->field_1F8.get()) {
            exe::GuiScroller_SetAutoScroll(&self->field_194, 2, s32(floatBits(0.004f)), 1);
        }
        else if (object == self->field_1F4.get()) {
            exe::GuiScroller_SetAutoScroll(&self->field_194, 1, s32(floatBits(0.004f)), 1);
        }
        else if (object == self->field_200.get()) exe::GuiScroller_BeginThumbDrag(&self->field_194);
        if (callVirtual<s32>(object, 23) == 6) {
            callVirtual(object, 34, {2, 0, 1.0f});
            return;
        }
        if (callVirtual<s32>(object, 23) == 18) callVirtual(object, 33, {2});
        return;
    }
    callVirtual(object, 19, {1.0f});
    auto* child_F0 = object->field_F0.get();
    if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E1942C);
    if (*child_F0 == 167) return;
    auto* child_F02 = object->field_F0.get();
    if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E1942C);
    if (*child_F02 == 162) {
        const s32 value_15C = self->field_15C;
        if (value_15C == 0 || value_15C == 1) {
            const s32 value_10 = bitsOf(self->field_10);
            callVirtual(advance(self, -4), 1 /* IsSelfManaged */, {exe::STL_inst(value_10), value_10});
        }
        return;
    }
    auto* child_F03 = object->field_F0.get();
    if (!child_F03) child_F03 = pointer<u8>(game::exe::var::data::data_E1942C);
    if (*child_F03 != 163) {
        const u32 value_D83 = object->field_D8;
        if (value_D83 == 0u) return;
        const s32 value = value_D83 & 0xFF000000u;
        if (value == -0x2000000) {
            self->field_174 = 0;
        }
        else if (value == -0x1000000) self->field_174 = 1;
        auto* controlBindingScreen2 = advance(self, -12);
        exe::ControlBindingScreen_RefreshSelectedBinding(controlBindingScreen2);
        exe::GuiListbox_SelectIndex(self->guiWidget_14, u16(value_D83));
        const s32 value2 = self->field_180 == 0 ? self->field_184 : 0;
        exe::ControlBindingScreen_PositionMarker(controlBindingScreen2, value2);
        exe::ControlBindingScreen_RefreshPage(controlBindingScreen2, 3);
        return;
    }
    const s32 value_15C2 = self->field_15C;
    if (value_15C2 != 0) {
        if (value_15C2 == 1) {
            exe::ControlBindingScreen_RefreshPage(advance(self, -12), 0);
            return;
        }
        if (value_15C2 == 2) exe::ControlBindingScreen_ConfirmOrNextDevice(advance(self, -12), extra);
        return;
    }
    g_E19650 = 0;
    exe::FrontEndManager_PushInterfaceRequest(g_E198B8, 12, 0);
    if (g_F88A30 == 0) exe::InputConfiguration_Load(&g_E188A8->field_3C, extra);
    self->field_160 = 0;
    self->field_164 = 0;
    self->field_168 = 0;
    self->field_16C = 0;
    self->field_170 = 0;
    callVirtual(self->field_204.get(), 13, {0});
}

// 565D80
void HudLimboScreen_PollRespawnInput(s32 extra) {
    if (g_E188A8->field_5D4 != 12 && (exe::InputAction_WasPressedThisFrame(225) || exe::InputAction_WasPressedThisFrame(141) || exe::InputAction_WasPressedThisFrame(140) || exe::InputAction_WasPressedThisFrame(142) || exe::InputAction_WasPressedThisFrame(143))) {
        exe::InGameHudRoot_ForceSelectUnit(g_E198C4->inGameHudRoot_40, extra);
    }
}

// 565EE0
void HudLimboScreen_Register(HudLimboScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_limbo));
    self->page.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
}

// 566080
void HudLimboScreen_Enter(HudLimboScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_Message_Text));
    self->stateText.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_Continue_Text));
    self->samples.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string2, 1));
    string2.destroy();
    callVirtual(self->samples.get(), 13 /* SetVisible */, {0});
    exe::HudLimboScreen_SetState(self, self->state);
    self->swap = 6.0f;
    exe::GamepadForce_ClearAllChannels();
}

// 568220
s32 GuiColour_StaticRed() {
    if (g_E194A8 & 1) return s32(game::exe::var::data::data_E19498);
    global<u32>(game::exe::var::data::data_E194A8) |= 1;
    g_E19498 = 1.0f;
    g_E1949C = 0.0f;
    g_E194A0 = 0.0f;
    g_E194A4 = 1.0f;
    return s32(game::exe::var::data::data_E19498);
}

// 57BEC0
void LoadingScreen_ReportProgress(float fraction) {
    auto* object_24 = g_E194B4.get();
    if (object_24) {
        float x_30 = object_24->field_30;
        if (!(x_30 > fraction)) x_30 = fraction;
        object_24->field_30 = x_30;
        const s32 value = s32(fraction * 128.0f);
        const s32 value_2C = object_24->field_2C;
        if (value_2C <= value && value_2C != value) object_24->field_2C = value;
    }
}

// ---- functions whose arguments come in registers
void enter_560BF0(Cpu& c) { enterPrivate(c, 1, [&] { return ControlBindingScreen_HandleGuiEvent(incoming<ControlBindingScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<Object_19*>(c, 0)); }); }
void enter_565D80(Cpu& c) { enterPrivate(c, 0, [&] { return HudLimboScreen_PollRespawnInput(incoming<s32>(c.edi)); }); }
void enter_565EE0(Cpu& c) { enterPrivate(c, 0, [&] { return HudLimboScreen_Register(incoming<HudLimboScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::ControlBindingScreen_UpdateBindingRowText), "auto_menu", "ControlBindingScreen_UpdateBindingRowText", GAME_MEMBER(ControlBindingScreen_UpdateBindingRowText)},
    {EXE_ROW(fn::controlBindingScreen::adjustSetting), "auto_menu", "ControlBindingScreen_AdjustSetting", GAME_MEMBER(ControlBindingScreen_AdjustSetting)},
    {s32(game::exe::fn::camera::BSP_ControlBindingScreen_OnListboxSelectionChang), "auto_menu", "ControlBindingScreen_OnListboxSelectionChanged", enter_55D180},
    {EXE_ROW(fn::controlBindingScreen::loadSelectedPreset), "auto_menu", "ControlBindingScreen_LoadSelectedPreset", enter_55F710},
    {EXE_ROW(fn::menu::ControlBindingScreen_Enter), "auto_menu", "ControlBindingScreen_Enter", GAME_MEMBER(ControlBindingScreen_Enter)},
    {EXE_ROW(fn::camera::BSP_ControlBindingScreen_ConfirmOrNextDevice), "auto_menu", "ControlBindingScreen_ConfirmOrNextDevice", GAME_MEMBER(ControlBindingScreen_ConfirmOrNextDevice)},
    {s32(game::exe::fn::camera::BSP_ControlBindingScreen_HandleGuiEvent), "auto_menu", "ControlBindingScreen_HandleGuiEvent", enter_560BF0},
    {s32(game::exe::fn::limbo::askReturnKey), "auto_menu", "HudLimboScreen_PollRespawnInput", enter_565D80},
    {s32(game::exe::fn::hud::BSP_HudLimboScreen_Register), "auto_menu", "HudLimboScreen_Register", enter_565EE0},
    {EXE_ROW(fn::menu::HudLimboScreen_Enter), "auto_menu", "HudLimboScreen_Enter", GAME_MEMBER(HudLimboScreen_Enter)},
    {EXE_ROW(fn::hud::BSP_GuiColour_StaticRed), "auto_menu", "GuiColour_StaticRed", GAME_STDCALL(GuiColour_StaticRed)},
    {EXE_ROW(fn::other::BSP_LoadingScreen_ReportProgress), "auto_menu", "LoadingScreen_ReportProgress", GAME_STDCALL(LoadingScreen_ReportProgress)},
};
extern "C" const x32::Fn k3a_0055CCC0 = GAME_MEMBER(ControlBindingScreen_AdjustSetting); extern "C" void k3_0055CCC0(x32::Cpu& c) { k3a_0055CCC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055F710 = enter_55F710; extern "C" void k3_0055F710(x32::Cpu& c) { k3a_0055F710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00568220 = GAME_STDCALL(GuiColour_StaticRed); extern "C" void k3_00568220(x32::Cpu& c) { k3a_00568220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057BEC0 = GAME_STDCALL(LoadingScreen_ReportProgress); extern "C" void k3_0057BEC0(x32::Cpu& c) { k3a_0057BEC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00565D80 = &::game::xmenu55c5a0e::enter_565D80; extern "C" void k3_00565D80(x32::Cpu& c) { k3a_00565D80(c); }   // K3 direct target (batch 6: adapter of this module)
