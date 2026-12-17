// xnetwork578580e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork578580e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork578580e {
namespace {
// 578580
// to polish: 8 places without a name
void SessionBrowserRow_UpdatePingIcons(SessionBrowserRow* self, float x1) {
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = addressOf(self);
    string.length = -0xE086A8;
    s32 length2 = -0xE086A8;
    auto* object = pointer<Object_3>(game::exe::var::data::data_E0874C);
    s32 value = 0;
    String string2{};
    String string3{};
    Object_4* object2{};
    Object_4* object3{};
    for (;;) {
        const s32 singleton = exe::MultiLobbyOptionRegistry_GetSingleton(0);
        auto* child_0 = object->field_0.get();
        const s32 value2 = addressOf(advance(child_0, 1));
        if (x1 >= at<float>(object, length2 + singleton)) {
            string2.length = 0;
            string2.characters.address = 0;
            auto* object4 = child_0;
            for (;;) {
                object3 = advance(object4, 1);
                if (object4->field_0 == 0) break;
                object4 = object3;
            }
            exe::NativeString_Resize(&string2, s32(addressOf(object3)) - value2, 1);
            auto* characters = string2.characters.get();
            if (characters) std::memcpy(characters, child_0, u32(string2.length + 1));
            callVirtual(exe::GuiWidget_FindChildByName(self, &string2, 1), 13, {1});
            string2.destroy();
            ++value;
        }
        else {
            string3.length = 0;
            string3.characters.address = 0;
            auto* object5 = child_0;
            for (;;) {
                object2 = advance(object5, 1);
                if (object5->field_0 == 0) break;
                object5 = object2;
            }
            exe::NativeString_Resize(&string3, s32(addressOf(object2)) - value2, 1);
            auto* characters2 = string3.characters.get();
            if (characters2) std::memcpy(characters2, child_0, u32(string3.length + 1));
            callVirtual(exe::GuiWidget_FindChildByName(self, &string3, 1), 13, {0});
            string3.destroy();
        }
        object = advance(object, 4);
        if (s32(addressOf(object)) >= s32(game::exe::var::data::data_E08760)) break;
        length2 = string.length;
    }
    const s32 value3 = value >= 2 ? value < 4 : 2;
    auto* object6 = pointer<Object_5>(game::exe::var::data::data_E0874C);
    for (;;) {
        const s32 value_0 = object6->field_0;
        string.construct(pointer<char>(value_0));
        callVirtual(exe::GuiWidget_FindChildByName(at<s32>(&string, 8), &string, 1), 34, {value3, 0, 1.0f});
        string.destroy();
        object6 = advance(object6, 4);
        if (s32(addressOf(object6)) >= s32(game::exe::var::data::data_E08760)) return;
    }
}

// 5787E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_5787E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false, less = false;
    eax = memory<u32>(x32::g_fs);
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::MultiSessionBrowserScreen_OnListboxSelectionChan);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x14u;
    push(c, ebx);
    push(c, ebp);
    ebp = ecx;
    ecx = memory<u32>(ebp + 0x24);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    push(c, esi);
    enter(c, esp, edx, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x27);
    ebx = 0;
    if (u8(eax) != 0) goto at57881F;
    eax = memory<u32>(esp + 0x34);
    push(c, eax);
    ecx = ebp - 8;
    enter(c, esp, game::exe::fn::network::BSP_MultiSessionBrowserScreen_FocusList, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x3A);  // MultiSessionBrowserScreen_FocusList
    goto at57896D;
at57881F:
    if (memory<u8>(ebp + 0xE9) != u8(ebx)) goto at57896D;
    memory<u32>(esp + 0xC) = ebx;
    push(c, edi);
at578830:
    ecx = memory<u32>(esp + 0x10);
    push(c, ecx);
    ecx = memory<u32>(ebp + 0x2C);
    enter(c, esp, game::exe::fn::other::STL_inst_00a9be00, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x5D);  // STL_inst_00a9be00
    ecx = memory<u32>(ebp + 0x2C);
    edi = eax;
    esi = 0;
    enter(c, esp, game::exe::fn::listbox::selectedRow, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x69);  // GuiListbox_GetSelectedIndex
    if (memory<u32>(esp + 0x10) != eax) goto at578854;
    esi = 2;
at578854:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x89);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at578887;
    edx = memory<u32>(esp + 0x14);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::scroll_right_Icon);  // "scroll_right_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0xA4);  // _memcpy
    esp += 0xCu;
at578887:
    push(c, 1);
    eax = esp + 0x18;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0xB9);  // GuiWidget_FindChildByName
    fpu.push(1.0);
    edx = memory<u32>(eax);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    ecx = eax;
    eax = memory<u32>(edx + 0x88);
    push(c, esi);
    enter(c, esp, eax, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0xCD);
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = 0xFFFFFFFFu;
    if (zero) goto at5788D4;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0xED);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0xF4);  // SizedStoragePool_ReturnBlock
at5788D4:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x109);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at578907;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_left_Icon);  // "scroll_left_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x124);  // _memcpy
    esp += 0xCu;
at578907:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x34) = 1;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x13D);  // GuiWidget_FindChildByName
    fpu.push(1.0);
    edx = memory<u32>(eax);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    ecx = eax;
    eax = memory<u32>(edx + 0x88);
    push(c, esi);
    enter(c, esp, eax, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x151);
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = 0xFFFFFFFFu;
    if (zero) goto at578958;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x171);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x178);  // SizedStoragePool_ReturnBlock
at578958:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    { const u32 left = eax, right = 9, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x10) = eax;
    if (less) goto at578830;
    edi = pop(c);
at57896D:
    ecx = memory<u32>(esp + 0x34);
    if (ecx != memory<u32>(ebp + 0x28)) goto at5789A7;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x0 = {}; x0.u[0] = bits; }
    esi = ebp - 8;
    ecx = esi;
    memory<u32>(ebp + 0x260) = x0.u[0];
    enter(c, esp, game::exe::fn::network::BSP_MultiSessionBrowserScreen_RefreshRowDetails, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x1B0);  // MultiSessionBrowserScreen_RefreshRowDetails
    edx = memory<u32>(ebp + 0x7C);
    eax = memory<u32>(ebp + 0x28);
    push(c, ebx);
    push(c, edx);
    push(c, eax);
    ebp += 0x1DCu;
    push(c, ebp);
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_MultiSessionBrowserScreen_MoveSelection, game::exe::fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan + 0x1C7);  // MultiSessionBrowserScreen_MoveSelection
at5789A7:
    ecx = memory<u32>(esp + 0x20);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x20u;
    c.esp = esp + 0xC; return;
}

// 579980
// to polish: 42 places without a name
u32 MultiSessionBrowserScreen_AppendRecordRows(MultiSessionBrowserScreen* self) {
    struct { String part; u8 rest[4]; } string6_{};
    String& string6 = string6_.part;
    at<s32>(&string6, 8) = addressOf(self);
    struct { String part; u8 rest[4]; } string3_{};
    String& string3 = string3_.part;
    at<s32>(&string3, 8) = 0;
    struct { String part; u8 rest[8]; } string4_{};
    String& string4 = string4_.part;
    at<s32>(&string4, 12) = 0;
    SessionBrowserRow* sessionBrowserRow = nullptr;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    String string5{};
    Ref<MultiLobbyOptionRegistry> local{};
    Object_15 local2{};
    String string7{};
    String string8{};
    String string9{};
    String string10{};
    struct { Object_16 part; u8 rest[4]; } local3_{};
    Object_16& local3 = local3_.part;
    for (;;) {
        const u32 value_4 = self->field_2A0.field_4;
        if (value_4 == 0u) return value_4;
        const u32 value = (self->field_2A0.field_8 - s32(value_4)) / 160;
        const u32 value2 = value;
        if (addressOf(sessionBrowserRow) >= value2) return value2;
        const u32 value_42 = self->field_2A0.field_4;
        Object_18* object = pointer<Object_18>(s32(self->field_2A0.field_4) + at<s32>(&string4, 12));
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_E8, 0);
        local2.guiWidget_8.address = addressOf(cloneSubtree);
        string5.construct(pointer<char>(kText_server_Text));
        at<s32>(&string, 8) = addressOf(exe::GuiWidget_FindChildByName(cloneSubtree, &string5, 1));
        string5.destroy();
        string.construct(pointer<char>(kText_mode_Text));
        at<s32>(&string4, 8) = addressOf(exe::GuiWidget_FindChildByName(cloneSubtree, &string, 1));
        string.destroy();
        string2.construct(pointer<char>(kText_players_Text));
        at<s32>(&string2, 8) = addressOf(exe::GuiWidget_FindChildByName(cloneSubtree, &string2, 1));
        string2.destroy();
        string3.construct(pointer<char>(kText_Connection_Group));
        local2.sessionBrowserRow_4.address = addressOf(exe::GuiWidget_FindChildByName(cloneSubtree, &string3, 1));
        string3.destroy();
        auto* object2 = object->field_20 < 8u ? &object->field_C : object->field_C.field_0.get();
        exe::NativeString_ConstructFromWideLowBytes(&string7, object2);
        exe::GuiText_SetLocalisedSource(at<s32>(&string, 8), 0, &string7, 0);
        string7.destroy();
        auto* multiLobbyOptionRegistry_54 = object->multiLobbyOptionRegistry_54.get();
        local.address = addressOf(multiLobbyOptionRegistry_54);
        local2.field_0 = 2;
        auto* result = exe::function_5732C0(exe::function_575E80(exe::MultiLobbyOptionRegistry_GetSingleton(multiLobbyOptionRegistry_54) + 16, &local2), &local);
        const s32 result2 = *result;
        string4.construct(pointer<char>(result2));
        exe::GuiText_SetEllipsizedSource(at<s32>(&string4, 8), 0, &string4, -1.0f, 1);
        string4.destroy();
        string6.length = 0;
        string6.characters.address = 0;
        exe::NativeString_Resize(&string6, 1, 1);
        auto* characters = string6.characters.get();
        const s32 length2 = string6.length;
        if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_CE7898), u32(length2 + 1));
        auto* concat = exe::NativeString_Concat(exe::NativeString_FromInt(&string10, object->field_28), &string9, &string6);
        auto* concatInt = exe::NativeString_ConcatInt(concat, &string8, object->field_2C);
        exe::GuiText_SetLocalisedSource(at<s32>(&string2, 8), 0, concatInt, 0);
        string8.destroy();
        string9.destroy();
        string10.destroy();
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        exe::SessionBrowserRow_SetConnectionIcons(local2.sessionBrowserRow_4, object->field_38);
        auto* frontEnd = g_E188A8.get();
        const u32 value_88 = object->field_88;
        const u32 value_8C = object->field_8C;
        const u32 value3 = frontEnd->field_72C & value_8C;
        if ((frontEnd->field_728 & value_88) == value_88 && value3 == value_8C) {
            local3.field_0 = 0.976471f;
            local3.field_4 = 0.858824f;
            local3.field_8 = 0.6f;
            local3.field_C = 1.0f;
            callVirtual(pointer<void>(at<s32>(&string, 8)), 20, {&local3});
            local3.field_10 = 0.976471f;
            local3.field_14 = 0.858824f;
            local3.field_18 = 0.6f;
            local3.field_1C = 1.0f;
            callVirtual(pointer<void>(at<s32>(&string4, 8)), 20, {&local3.field_10});
            local3.field_20 = 0.976471f;
            local3.field_24 = 0.858824f;
            local3.field_28 = 0.6f;
            local3.field_2C = 1.0f;
            callVirtual(pointer<void>(at<s32>(&string2, 8)), 20, {&local3.field_20});
        }
        else {
            if (!(g_E194A8 & 1)) {
                global<u32>(game::exe::var::data::data_E194A8) |= 1;
                g_E19498 = 1.0f;
                g_E1949C = 0.0f;
                g_E194A0 = 0.0f;
                g_E194A4 = 1.0f;
            }
            callVirtual(pointer<void>(at<s32>(&string, 8)), 20, {game::exe::var::data::data_E19498});
            if (!(g_E194A8 & 1)) {
                global<u32>(game::exe::var::data::data_E194A8) |= 1;
                g_E19498 = 1.0f;
                g_E1949C = 0.0f;
                g_E194A0 = 0.0f;
                g_E194A4 = 1.0f;
            }
            callVirtual(pointer<void>(at<s32>(&string4, 8)), 20, {game::exe::var::data::data_E19498});
            if (!(g_E194A8 & 1)) {
                global<u32>(game::exe::var::data::data_E194A8) |= 1;
                g_E19498 = 1.0f;
                g_E1949C = 0.0f;
                g_E194A0 = 0.0f;
                g_E194A4 = 1.0f;
            }
            callVirtual(pointer<void>(at<s32>(&string2, 8)), 20, {game::exe::var::data::data_E19498});
        }
        auto* guiWidget_8 = local2.guiWidget_8.get();
        exe::GuiListbox_InsertRow(at<s32>(pointer<u8>(at<s32>(&string6, 8)), 48), guiWidget_8, 0, 0);
        ++at<s32>(&string3, 8);
        at<s32>(&string4, 12) += 160;
        self = pointer<MultiSessionBrowserScreen>(at<s32>(&string6, 8));
        guiWidget_8->field_77 = 0;
        sessionBrowserRow = pointer<SessionBrowserRow>(at<s32>(&string3, 8));
    }
}

// 57A680
s32 MultiSessionBrowserScreen_Enter(MultiSessionBrowserScreen* self) {
    exe::MultiSessionBrowserScreen_PrepareEnter(self);
    String string{};
    string.construct(pointer<char>(kText_FE_multi_browser_title));
    exe::FrontEndFrame_Select(10, 0, 0, &string);
    string.destroy();
    const s32 result = callVirtual<s32>(g_F8A2FC.get(), 102);
    const s32 value = u8(result);
    const bool yes = u8(result) == 0;
    exe::STL_inst(self->otherTab, 8)->field_77 = yes;
    callVirtual(exe::STL_inst(self->otherTab, 8), 13 /* SetVisible */, {value});
    self->field_74->field_77 = yes;
    callVirtual(self->field_74.get(), 13, {value});
    if (g_E086C0 != -1) {
        auto* object = as<Object_8>(self->items_19);
        auto* object2 = object;
        s32 value2 = 5;
        for (;;) {
            at<u8>(object2, -9) = 0;
            object2->field_0 = 0;
            object2 = advance(object2, 1);
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
        const s32 global_E086C0 = g_E086C0;
        if (global_E086C0 == 7) {
            self->field_10.field_3 = 1;
            self->items_19[3] = 1;
        }
        else if (global_E086C0 == 4) {
            self->field_10.field_1 = 1;
            self->items_19[1] = 1;
        }
        else if (global_E086C0 == 5) {
            self->field_10.field_2 = 1;
            self->items_19[2] = 1;
        }
        else if (global_E086C0 == 6) {
            self->field_14 = 1;
            self->items_19[4] = 1;
        }
        else if (global_E086C0 <= 3) {
            self->field_10.field_0 = 1;
            object->field_0 = 1;
        }
    }
    callVirtual(self->field_3C.get(), 33, {0});
    self->field_265 = 0;
    self->field_268 = 1e+01f;
    self->field_26C = 0;
    exe::MultiSessionBrowserScreen_SetPage(self, yes, 0);
    auto* frontEnd = g_E188A8.get();
    if (frontEnd->field_1FE4 != 0) {
        const s32 value_9C = frontEnd->field_207C->field_9C;
        if (value_9C == 6 || value_9C == 7) exe::MultiSessionBrowserScreen_SetPage(self, yes, 2);
    }
    callVirtual(self->guiListbox_2C.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiListbox_2C.get(), 24 /* SetActive */, {0});
    self->field_51 = 0;
    self->field_50 = 0;
    callVirtual(self->field_3C.get(), 33, {0});
    callVirtual(self->field_40.get(), 33, {0});
    auto* sessionTab = self->sessionTab.get();
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
    auto* sessionTab2 = self->sessionTab.get();
    s32 result2{};
    Object_30* child_D4{};
    if (sessionTab != sessionTab2) {
        child_D4 = self->field_D4.get();
        result2 = callVirtual<s32>(child_D4, 13, {callVirtual<s32>(g_F8A2FC.get(), 102)});
        self->field_240 = 0.0f;
        return result2;
    }
    const u32 value_4 = self->field_2A0.field_4;
    if (value_4 != 0u) {
        const s32 value4 = (self->field_2A0.field_8 - s32(value_4)) / 160;
        if (value4 != 0) {
            callVirtual(sessionTab2, 24 /* SetActive */, {1});
            child_D4 = self->field_D4.get();
            result2 = callVirtual<s32>(child_D4, 13, {callVirtual<s32>(g_F8A2FC.get(), 102)});
            self->field_240 = 0.0f;
            return result2;
        }
    }
    exe::GuiListbox_Clear(sessionTab2);
    child_D4 = self->field_D4.get();
    result2 = callVirtual<s32>(child_D4, 13, {callVirtual<s32>(g_F8A2FC.get(), 102)});
    self->field_240 = 0.0f;
    return result2;
}

// 57A910
void MultiSessionBrowserScreen_ApplyFilterEdit(MultiSessionBrowserScreen* self) {
    self->field_244 = self->field_250;
    self->field_248 = self->field_254;
    self->field_24C = self->field_258;
    self->field_10.field_1 = u8(self->items_19[1]);
    self->field_10.field_0 = u8(self->items_19[0]);
    self->field_10.field_2 = u8(self->items_19[2]);
    self->field_14 = u8(self->items_19[4]);
    self->field_10.field_3 = u8(self->items_19[3]);
    self->field_15 = self->field_1E;
    self->field_17 = self->filterPanel;
    self->field_16 = self->field_1F;
    self->field_18 = self->field_21;
    exe::MultiSessionBrowserScreen_BuildRows(self, self->field_2B0);
    exe::MultiSessionBrowserScreen_RefreshFilterRows(self);
    const s32 value_244 = self->field_244;
    auto* byteListRecord = &g_E188A8->field_650;
    exe::ByteListRecord_Assign(byteListRecord, value_244, self->field_248, self->field_24C, &self->field_10, 9);
}

// 57AC10
void MultiSessionBrowserScreen_FinishJoin(MultiSessionBrowserScreen* self) {
    if (self->field_288 != 0) {
        self->field_288 = 0;
        callVirtual(g_F8A2FC.get(), 35);
        exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
        exe::MultiMenu_PopRequestInterface(g_E198B4);
    }
    u32 value = 0u;
    s32 value2 = 0;
    Object_31 local{};
    u32 local2[3]{};
    for (;;) {
        auto* result = callVirtual<Object_32*>(g_F8A2FC.get(), 37);
        const s32 value_4 = result->field_4;
        if (value_4 == 0) break;
        const u32 value3 = (result->field_8 - value_4) / 160;
        if (value >= value3) break;
        auto* result2 = callVirtual<Object_33*>(g_F8A2FC.get(), 37);
        const s32 value_42 = result2->field_4;
        SessionRecord* sessionRecord = pointer<SessionRecord>(result2->field_4 + value2);
        auto* child_4 = self->field_278.field_4.get();
        auto* sessionBrowser = &self->field_278;
        local.field_0 = sessionRecord->kind04;
        local.field_8.address = addressOf(child_4);
        auto* sessionById = exe::SessionBrowser_FindSessionById(sessionBrowser, local2, &local);
        if (sessionById->field_4.get() == local.field_8.get() && exe::SessionRecord_IsJoinable(sessionRecord)) {
            const s32 kind04 = sessionRecord->kind04;
            g_E08760 = -1.0f;
            local.field_0 = kind04;
            exe::function_571FD0(&self->field_278, local2, &local);
            exe::MultiSessionBrowserScreen_JoinSession(self, self, sessionRecord, 0);
            return;
        }
        ++value;
        value2 += 160;
    }
    g_E08760 = -1.0f;
    if (exe::InterfaceManager_RequestCount(g_E198B4) > 0) exe::MultiMenu_PopRequestInterface(g_E198B4);
    g_E19610 = 1;
    exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 16);
    g_E188A8->field_2059 = g_F8A2FC->field_4D;
    self->field_28C = 0;
    self->field_270 = 2.5f;
    self->field_274 = -1;
    auto* child_42 = self->field_278.field_4->field_4.get();
    auto* sessionBrowser2 = &self->field_278;
    if (child_42->field_11 == 0) {
        for (;;) {
            exe::function_56A090(sessionBrowser2, child_42->field_8);
            auto* child_0 = child_42->field_0.get();
            exe::free(child_42);
            if (child_0->field_11 != 0) break;
            child_42 = child_0;
        }
    }
    auto* child_43 = sessionBrowser2->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    auto* child_44 = sessionBrowser2->field_4.get();
    sessionBrowser2->filterBytes = 0;
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = sessionBrowser2->field_4.get();
    child_45->field_8.address = addressOf(child_45);
}

// 57AE50
void MultiSessionBrowserScreen_JoinSelected(MultiSessionBrowserScreen* self) {
    if (g_E188A8->field_1FE4 != 0) {
        const u32 value_4 = self->field_2A0.field_4;
        auto* object = &self->field_2A0;
        if (value_4 != 0u) {
            const s32 value = (object->field_8 - s32(value_4)) / 160;
            if (value != 0 && exe::GuiListbox_GetSelectedIndex(self->sessionTab) >= 0) {
                const u32 value_42 = object->field_4;
                u32 value2{};
                if (value_42 == 0u) {
                    value2 = 0u;
                }
                else {
                    const u32 value3 = (object->field_8 - s32(value_42)) / 160;
                    value2 = value3;
                }
                if (u32(exe::GuiListbox_GetSelectedIndex(self->sessionTab)) < value2) {
                    exe::MultiSessionBrowserScreen_JoinSession(self, self, exe::function_5663B0(object, exe::MultiSessionBrowserScreen_GetSelectedSessionIndex(self->sessionTab)), 0);
                }
            }
        }
    }
}

// 57AEF0
void MultiSessionBrowserScreen_OnListboxActivate(MultiSessionBrowserScreen* self, u32, GuiListbox* host) {
    const s32 value_284 = bitsOf(self->field_284);
    if (value_284 != 0 && value_284 == 1 && self->sessionPanel->field_85 == 0 && host == self->filterList.get()) {
        exe::MultiSessionBrowserScreen_JoinSelected(advance(self, -8));
    }
}

// 57B530
void MultiSessionBrowserScreen_PollSessionList(MultiSessionBrowserScreen* self) {
    auto* result = callVirtual<Object_39*>(g_F8A2FC.get(), 37);
    if (g_E08701 != 0) {
        g_E08701 = 0;
        const s32 value_4 = result->field_4;
        if (value_4 != 0) {
            const s32 value = (result->field_8 - value_4) / 160;
            if (value != 0) {
                exe::MultiSessionBrowserScreen_JoinSession(self, 0, exe::function_566370(result, 0), 0);
                return;
            }
        }
    }
    if (g_E08700 == 0) {
        if (g_E08702 != 0) g_E08702 = 0;
        exe::MultiSessionBrowserScreen_SetPage(self, 0, 1);
        return;
    }
    self->field_274 = -1;
    auto* sessionBrowser = &self->field_278;
    exe::function_56A090(sessionBrowser, self->field_278.field_4->field_4);
    auto* child_4 = sessionBrowser->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = sessionBrowser->field_4.get();
    sessionBrowser->filterBytes = 0;
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = sessionBrowser->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    self->field_288 = 0;
    exe::MultiSessionBrowserScreen_FinishJoin(self);
}

// 57B600
// to polish: block left with break, long
void MultiSessionBrowserScreen_Update(MultiSessionBrowserScreen* self, s32 arg1) {
    Math math{};
    math.field_0 = floatOf(arg1);
    u32 value{};
    s32 value2{};
    bool leave{};
    do {
        exe::MultiSessionBrowserScreen_LayoutFilterRows(self);
        value = u8(callVirtual<s32>(g_F8A2FC.get(), 103)) * 0x1000000;
        const u32 value_4 = self->field_2A0.field_4;
        leave = false;
        if (value_4 != 0u) {
            const s32 value3 = (self->field_2A0.field_8 - s32(value_4)) / 160;
            if (value3 != 0) break;
        }
        if (!callVirtual<bool>(self->guiListbox_2C.get(), 14 /* IsVisible */) && self->field_28C != 0) {
            callVirtual(self->field_4C.get(), 13, {1});
            value2 = 0;
            leave = true;
        }
    } while (false);
    do {
        if (!leave) {
            const u32 value_42 = self->field_2A0.field_4;
            if (value_42 != 0u) {
                const s32 value4 = (self->field_2A0.field_8 - s32(value_42)) / 160;
                if (value4 != 0 && !callVirtual<bool>(self->guiListbox_2C.get(), 14 /* IsVisible */) && self->field_28C == 1) {
                    callVirtual(self->field_4C.get(), 13, {0});
                    callVirtual(self->sessionTab.get(), 13 /* SetVisible */, {1});
                    callVirtual(self->field_88.get(), 13, {1});
                    if (self->field_22C == 0 && self->field_204 == 0) self->field_268 -= math.field_0;
                    self->field_265 = 0;
                    if (!(0.0f > self->field_268)) break;
                    self->field_26C = exe::STL_inst_425E50(self->sessionTab);
                    self->field_268 = 1e+01f;
                    self->field_265 = 1;
                    exe::MultiSessionBrowserScreen_SetPage(self, 0, 0);
                    return;
                }
            }
            if (self->field_28C == 0) break;
            callVirtual(self->field_4C.get(), 13, {0});
            value2 = 1;
        }
        callVirtual(self->sessionTab.get(), 13 /* SetVisible */, {value2});
        self->field_265 = 0;
        self->field_268 = 1e+01f;
        self->field_26C = 0;
    } while (false);
    exe::MultiSessionBrowserScreen_RefreshFilterRows(self);
    exe::MultiSessionBrowserScreen_UpdateCommandBar(self);
    if (!callVirtual<bool>(self->guiListbox_2C.get(), 14 /* IsVisible */)) {
        if (self->field_51 == 0) {
            if (self->field_50 == 0) {
                if (self->sessionTab->field_85 != 0) {
                    auto* guiScroller = &self->field_1E4;
                    exe::GuiScroller_Update(guiScroller, 1);
                    if (self->field_22C != 0 || self->field_204 != 0) {
                        const s32 value_2CC = self->field_2CC;
                        exe::MultiSessionBrowserScreen_MoveSelection(self, guiScroller, self->sessionTab, self->field_84, 0);
                        if (self->field_2CC != value_2CC) self->field_268 = 1e+01f;
                    }
                }
            }
            else {
                exe::GuiScroller_Update(&self->field_12C, 1);
            }
        }
        else {
            exe::GuiScroller_Update(&self->field_188, 1);
        }
    }
    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74) && self->field_50 != 0) {
        s32 value5{};
        GuiListbox* sessionTab{};
        s32 value6{};
        if (!callVirtual<bool>(self->guiListbox_2C.get(), 14 /* IsVisible */)) {
            exe::MultiSessionBrowserScreen_BeginFilterEdit(self);
            callVirtual(self->guiListbox_2C.get(), 13 /* SetVisible */, {1});
            callVirtual(self->guiListbox_2C.get(), 24 /* SetActive */, {1});
            callVirtual(self->otherTab.get(), 24 /* SetActive */, {1});
            callVirtual(self->field_4C.get(), 13, {0});
            sessionTab = self->sessionTab.get();
            value6 = at<s32>(pointer<u8>(sessionTab->table), 52);
            value5 = 1;
        }
        else {
            exe::MultiSessionBrowserScreen_ApplyFilterEdit(self);
            callVirtual(self->guiListbox_2C.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiListbox_2C.get(), 24 /* SetActive */, {0});
            sessionTab = self->otherTab.get();
            value6 = at<s32>(pointer<u8>(sessionTab->table), 96);
            value5 = 0;
        }
        call(u32(value6), sessionTab, {value5});
    }
    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
        if (callVirtual<bool>(self->guiListbox_2C.get(), 14 /* IsVisible */)) {
            exe::MultiSessionBrowserScreen_BeginFilterEdit(self);
            callVirtual(self->guiListbox_2C.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiListbox_2C.get(), 24 /* SetActive */, {0});
            callVirtual(self->otherTab.get(), 24 /* SetActive */, {0});
            return;
        }
        const s32 value_28C = self->field_28C;
        if (value_28C == 1) {
            exe::MultiSessionBrowserScreen_BackFromResults();
            return;
        }
        if (value_28C == 2) {
            self->field_284 = 12.0f;
            if (g_E08700 == 0) return;
            self->field_288 = 1;
        }
        return;
    }
    const s32 value_28C2 = self->field_28C;
    if (value_28C2 == 0) {
        if (value >> 24 != 0u) {
            math.field_0 = self->field_270 - g_E188A8->field_21EC;
            const float x_0 = math.field_0;
            self->field_270 = x_0;
            if (0.0f >= x_0) callVirtual(g_F8A2FC.get(), 35);
        }
        if (!callVirtual<bool>(g_F8A2FC.get(), 36)) exe::MultiSessionBrowserScreen_PollSessionList(self);
        return;
    }
    if (value_28C2 == 1) {
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 80) && self->guiListbox_2C->field_85 == 0) {
            exe::MultiSessionBrowserScreen_SetPage(self, 0, 0);
            return;
        }
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 79) && self->sessionTab->field_85 != 0 && callVirtual<bool>(g_F8A2FC.get(), 102)) {
            auto* xenonSystemManager = g_F8ABE8.get();
            const u64 selectedXuid = exe::MultiSessionBrowserScreen_GetSelectedXuid(self);
            exe::function_A4D440(exe::XenonSystemManager_GetActiveUserSlot(xenonSystemManager), u32(selectedXuid), u32(selectedXuid >> 32));
            return;
        }
        if (self->sessionTab->field_85 == 0 && exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 70)) {
            exe::MultiSessionBrowserScreen_SelectToggle(self, 0);
            return;
        }
        if (self->sessionTab->field_85 == 0 && exe::InputAction_WasPressedThisFrame(71)) {
            if (self->field_50 != 0 || self->guiListbox_2C->field_85 != 0) return;
            self->field_51 = 0;
            callVirtual(self->field_40.get(), 33, {0});
            callVirtual(self->field_3C.get(), 33, {1});
            self->field_50 = 1;
            callVirtual(self->sessionTab.get(), 24 /* SetActive */, {0});
            return;
        }
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 76)) {
            if (self->guiListbox_2C->field_85 == 0) {
                exe::MultiSessionBrowserScreen_ReturnToList(self);
                return;
            }
            exe::MultiSessionBrowserScreen_FilterValueDown(self, 0);
            return;
        }
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77)) {
            if (self->guiListbox_2C->field_85 != 0) {
                exe::MultiSessionBrowserScreen_FilterValueUp(self, 0);
                return;
            }
            if (self->sessionTab->field_85 != 0) {
                callVirtual(self->field_40.get(), 33, {1});
                self->field_51 = 1;
                callVirtual(self->sessionTab.get(), 24 /* SetActive */, {0});
            }
        }
        return;
    }
    if (value_28C2 != 2) return;
    float local{};
    local = 0.1f;
    const float minFloatByRef = exe::Math_MinFloatByRef(&math, &local);
    math.field_0 = minFloatByRef + self->field_284;
    const float x_02 = math.field_0;
    self->field_284 = math.field_0;
    if (x_02 >= 12.0f) {
        if (g_E08700 == 0) {
            exe::MultiMenu_LeaveToMainInterface(g_E198B4);
            if (!exe::InputManager_IsActionHeld(75)) {
                exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 27);
                exe::MultiErrorScreen_SetErrorCode(g_E198B4->multiErrorScreen_50, 4);
            }
            self->field_28C = 0;
            return;
        }
    }
    else {
        auto* frontEnd = g_E188A8.get();
        auto* child_207C = frontEnd->field_207C.get();
        const s32 value_9C = child_207C->field_9C;
        if (value_9C != 5) {
            if (value_9C == 7) {
                s32 value7 = frontEnd->field_750 == 0 ? 0 : value_9C - 6;
                if (frontEnd->field_868 != 0) ++value7;
                if (frontEnd->field_980 != 0) ++value7;
                if (frontEnd->field_A98 != 0) ++value7;
                if (frontEnd->field_BB0 != 0) ++value7;
                if (frontEnd->field_CC8 != 0) ++value7;
                if (frontEnd->field_DE0 != 0) ++value7;
                if (frontEnd->field_EF8 != 0) ++value7;
                if (value7 > 1 && frontEnd->field_18C8 >= 0 && exe::Game_HasLocalPlayerSlot(frontEnd)) {
                    exe::MultiMenu_PopRequestInterface(g_E198B4);
                    exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 20);
                    self->field_28C = 0;
                    self->field_270 = 2.5f;
                    return;
                }
            }
            if (value_9C == 6 && exe::cNetworkClient_PollCreateResult(&child_207C->field_C8) == 535) {
                exe::function_76A7A0(&g_E188A8->field_1EF0, self->sessionPanel);
                exe::MultiSessionBrowserScreen_SetPage(self, 0, 2);
            }
            return;
        }
        if (g_E08700 == 0) {
            exe::MultiMenu_LeaveToMainInterface(g_E198B4);
            exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 27);
            exe::MultiErrorScreen_SetErrorCode(g_E198B4->multiErrorScreen_50, 4);
            return;
        }
    }
    exe::MultiSessionBrowserScreen_FinishJoin(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_SessionBrowserRow_UpdatePingIcons), "auto_network", "SessionBrowserRow_UpdatePingIcons", GAME_MEMBER(SessionBrowserRow_UpdatePingIcons)},
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_OnListboxSelectionChan), "auto_network", "MultiSessionBrowserScreen_OnListboxSelectionChanged", enter_5787E0},
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_AppendRecordRows), "auto_network", "MultiSessionBrowserScreen_AppendRecordRows", GAME_MEMBER(MultiSessionBrowserScreen_AppendRecordRows)},
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_Enter), "auto_network", "MultiSessionBrowserScreen_Enter", GAME_MEMBER(MultiSessionBrowserScreen_Enter)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_ApplyFilterEdit), "auto_network", "MultiSessionBrowserScreen_ApplyFilterEdit", GAME_MEMBER(MultiSessionBrowserScreen_ApplyFilterEdit)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_FinishJoin), "auto_network", "MultiSessionBrowserScreen_FinishJoin", GAME_MEMBER(MultiSessionBrowserScreen_FinishJoin)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_JoinSelected), "auto_network", "MultiSessionBrowserScreen_JoinSelected", GAME_MEMBER(MultiSessionBrowserScreen_JoinSelected)},
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_OnListboxActivate), "auto_network", "MultiSessionBrowserScreen_OnListboxActivate", GAME_MEMBER(MultiSessionBrowserScreen_OnListboxActivate)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_PollSessionList), "auto_network", "MultiSessionBrowserScreen_PollSessionList", GAME_MEMBER(MultiSessionBrowserScreen_PollSessionList)},
    {EXE_ROW(fn::network::MultiSessionBrowserScreen_Update), "auto_network", "MultiSessionBrowserScreen_Update", GAME_MEMBER(MultiSessionBrowserScreen_Update)},
};
extern "C" const x32::Fn k3a_0057AC10 = GAME_MEMBER(MultiSessionBrowserScreen_FinishJoin); extern "C" void k3_0057AC10(x32::Cpu& c) { k3a_0057AC10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057AE50 = GAME_MEMBER(MultiSessionBrowserScreen_JoinSelected); extern "C" void k3_0057AE50(x32::Cpu& c) { k3a_0057AE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00578580 = GAME_MEMBER(SessionBrowserRow_UpdatePingIcons); extern "C" void k3_00578580(x32::Cpu& c) { k3a_00578580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057A910 = GAME_MEMBER(MultiSessionBrowserScreen_ApplyFilterEdit); extern "C" void k3_0057A910(x32::Cpu& c) { k3a_0057A910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0057B530 = GAME_MEMBER(MultiSessionBrowserScreen_PollSessionList); extern "C" void k3_0057B530(x32::Cpu& c) { k3a_0057B530(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
