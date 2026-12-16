// xnetwork5d09a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5d09a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork5d09a0e {
namespace {
// 5D09A0
// to polish: 8 places without a name
void MultiChatScreen_FormatMessageRow(GuiText* guiText, Object_2* object, s32 arg3, WideString* wideString, u32) {
    if (object->field_0 == 0) {
        exe::GuiText_SubmitUtf16(guiText, wideString);
    }
    else {
        WideString wideString2{};
        exe::WideString_ConstructFromWide(&wideString2, s32(game::exe::var::rdata::rdata_CF1A84));
        s32 value_4 = object->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_E19530;
        Object_4 local{};
        Object_4 local2{};
        WideString wideString3{};
        exe::GuiText_SubmitUtf16(guiText, exe::WideString_Concat(exe::WideString_Concat(exe::WideString_ConstructFromCString(&wideString3, value_4), &local2, &wideString2), &local, wideString));
        const s32 value_42 = local.field_4;
        if (value_42 != 0) {
            const s32 value = at<s32>(&local, 0) * 2 + 2;
            auto* singleton = exe::SizedStoragePool_GetSingleton(value);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_42, value, 1);
        }
        const s32 value_43 = local2.field_4;
        if (value_43 != 0) {
            const s32 value2 = at<s32>(&local2, 0) * 2 + 2;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(value_43);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value_43, value2, 1);
        }
        const s32 text2 = wideString3.text;
        if (text2 != 0) {
            const s32 value3 = s32(bitsOf(wideString3.length)) * 2 + 2;
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(text2);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, text2, value3, 1);
        }
        const s32 text3 = wideString2.text;
        if (text3 != 0) {
            const s32 length2 = bitsOf(wideString2.length);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(length2);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, text3, length2 * 2 + 2, 1);
        }
    }
    callVirtual(guiText, 20 /* SetColor */, {arg3 * 16 + exe::GlobalConfig_GetSingleton(0) + 520});
}

// 5D0B10
void MultiChatScreen_SendCurrentLine(MultiChatScreen* self) {
    s32 value{};
    s32 value2{};
    if (!g_E198C4 && self->field_8C == 0) {
        value = 0;
        value2 = 8;
    }
    else {
        auto* soundRequestQueue = g_E188A8.get();
        const s32 value_18CC = soundRequestQueue->items_18CC[8].address;
        if (value_18CC < 0 || value_18CC > 7) {
            exe::SoundRequestQueue_GetSingleton(soundRequestQueue)->field_1C = 1;
            return;
        }
        value2 = (soundRequestQueue->items_18CC[value_18CC]->field_28 != 0) + 9;
        value = 1;
    }
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* soundRequestQueue2 = g_E188A8.get();
    auto* object = soundRequestQueue2->items_18CC[s32(soundRequestQueue2->items_18CC[8].address)].get();
    const s32 value_80 = object->field_80;
    const s32 value_84 = object->field_84;
    auto* p = &soundRequestQueue2->field_6A0;
    if (soundRequestQueue2->field_6A0 == 0) p = &soundRequestQueue2->field_68C;
    auto* string2 = &self->field_20;
    exe::Session_SendChat(&soundRequestQueue2->field_1EF0, p, value2, value, string2, &string, value_80, value_84);
    string.destroy();
    exe::NativeString_Resize(string2, 0, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string2->length));
    self->field_28 = 0;
    exe::MultiChatScreen_RefreshModeLabel(self);
}

// 5D0C60
// to polish: 14 places without a name
bool MultiChatScreen_RebuildMessageRows(MultiChatScreen* self, GuiWidget* log, GuiWidget* widget) {
    if (self->field_8D == 0) return false;
    const s32 value = self->field_40 - 1;
    Object_15 local{};
    Object_15 local2{};
    Object_15 local3{};
    Object_16 local4{};
    Object_17 local5{};
    Object_17 local6{};
    Object_18* table{};
    Object_15* object{};
    switch (value) {
    case 0: case 1: {
        auto* localPosition = exe::GuiWidget_GetLocalPosition(log);
        local5.field_0 = localPosition->x;
        local5.field_4 = localPosition->y;
        local5.field_8 = localPosition->z;
        exe::function_AA83F0(widget);
        s32 value_0 = at<s32>(pointer<u8>(self->field_80.field_4), 0);
        auto* object2 = &self->field_80;
        for (;;) {
            local4.field_4 = object2->field_4;
            if (value_0 == local4.field_4) break;
            auto* cloneSubtree = exe::GuiWidget_CloneSubtree(log, widget);
            exe::MultiChatScreen_FormatMessageRow(object2, cloneSubtree, value_0 + 16, at<s32>(pointer<Object_19>(value_0), 24), value_0 + 8, 0);
            exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree, &local5);
            callVirtual(cloneSubtree, 13 /* SetVisible */, {self->field_8D});
            const double normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(cloneSubtree);
            local5.field_4 = float(normalizedTextHeight + local5.field_4);
            value_0 = pointer<Object_19>(value_0)->field_0;
        }
        auto* localPosition2 = exe::GuiWidget_GetLocalPosition(log);
        const double y = localPosition2->y;
        auto* size = exe::GuiWidget_GetSize(widget);
        local.field_0 = *size;
        local.field_4 = float(local5.field_4 - y);
        object = &local;
        break;
    }
    case 2: {
        auto* localPosition3 = exe::GuiWidget_GetLocalPosition(log);
        local6.field_0 = localPosition3->x;
        local6.field_4 = localPosition3->y;
        local6.field_8 = localPosition3->z;
        exe::function_AA83F0(widget);
        s32 value_02 = at<s32>(pointer<u8>(self->field_68.field_4), 0);
        auto* object3 = &self->field_68;
        for (;;) {
            local4.field_4 = object3->field_4;
            if (value_02 == local4.field_4) break;
            auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(log, widget);
            exe::MultiChatScreen_FormatMessageRow(object3, cloneSubtree2, value_02 + 20, pointer<Object_19>(value_02)->field_1C, value_02 + 12, 0);
            exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree2, &local6);
            callVirtual(cloneSubtree2, 13 /* SetVisible */, {self->field_8D});
            at<double>(&local5, 0) = local6.field_4;
            const double normalizedTextHeight2 = exe::TextContext_GetNormalizedTextHeight(cloneSubtree2);
            local6.field_4 = float(at<double>(&local5, 0) - normalizedTextHeight2);
            value_02 = pointer<Object_19>(value_02)->field_0;
        }
        auto* localPosition4 = exe::GuiWidget_GetLocalPosition(log);
        const double y2 = localPosition4->y;
        auto* size2 = exe::GuiWidget_GetSize(widget);
        const double size22 = *size2;
        table = pointer<Object_18>(widget->table);
        local2.field_4 = float(y2 - local6.field_4);
        local2.field_0 = float(size22);
        object = &local2;
        call(u32(table->field_58), widget, {object});
        self->field_8D = 0;
        return true;
    }
    case 3: {
        auto* localPosition5 = exe::GuiWidget_GetLocalPosition(log);
        local6.field_0 = localPosition5->x;
        local6.field_4 = localPosition5->y;
        local6.field_8 = localPosition5->z;
        exe::function_AA83F0(widget);
        s32 value_03 = at<s32>(pointer<u8>(self->field_74.field_4), 0);
        auto* object4 = &self->field_74;
        for (;;) {
            local5.field_4 = floatOf(object4->field_4);
            if (value_03 == s32(bitsOf(local5.field_4))) break;
            auto* cloneSubtree3 = exe::GuiWidget_CloneSubtree(log, widget);
            exe::MultiChatScreen_FormatMessageRow(object4, cloneSubtree3, value_03 + 16, at<s32>(pointer<Object_19>(value_03), 24), value_03 + 8, 0);
            exe::GuiWidget_SetLocalPositionAndBounds(cloneSubtree3, &local6);
            callVirtual(cloneSubtree3, 13 /* SetVisible */, {self->field_8D});
            at<double>(&local4, 0) = local6.field_4;
            const double normalizedTextHeight3 = exe::TextContext_GetNormalizedTextHeight(cloneSubtree3);
            local6.field_4 = float(at<double>(&local4, 0) - normalizedTextHeight3);
            value_03 = pointer<Object_19>(value_03)->field_0;
        }
        auto* localPosition6 = exe::GuiWidget_GetLocalPosition(log);
        const double y3 = localPosition6->y;
        auto* size3 = exe::GuiWidget_GetSize(widget);
        local3.field_0 = *size3;
        local3.field_4 = float(y3 - local6.field_4);
        object = &local3;
        break;
    }
    default: {
        self->field_8D = 0;
        return true;
    }
    }
    table = pointer<Object_18>(widget->table);
    call(u32(table->field_58), widget, {object});
    self->field_8D = 0;
    return true;
}

// 5D1000
void MultiChatScreen_SetTeamOnly(MultiChatScreen* self, s32 arg1) {
    self->field_8C = u8(arg1);
    exe::MultiChatScreen_RefreshModeLabel(self);
    exe::SoundRequestQueue_GetSingleton(0)->field_1A = 1;
}

// 5D1020
void MultiChatScreen_ClampInputLength(MultiChatScreen* self) {
    const s32 length2 = self->part84.length;
    auto* string3 = &self->part84;
    String string{};
    string.length = 60;
    if (u32(length2) > 60u) {
        String string2{};
        auto* substring = exe::NativeString_Substring(string3, &string2, 0, 60);
        string3->assign(*substring);
        string2.destroy();
        auto* string4 = &self->field_20;
        auto* string5 = self->field_20.length > 60 ? &string : string4;
        string4->length = string5->length;
    }
    exe::MultiChatScreen_RefreshModeLabel(advance(self, -8));
}

// 5D10F0
// to be polished: plain form, because: plain form asked for
void enter_5D10F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    wordC = ebx;
    word10 = ebp;
    word14 = esi;
    word18 = edi;
    ebx = 0;
    word1C = 1;
    ebp = ecx;
    word20 = ebx;
    ecx = entry - 8;
    word8 = ebx;
    word4 = ebx;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_MultiChatScreen_SubmitInput + 0x1F);  // NativeString_Resize
    esi = word4;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = word8;
    if (zero) goto at5D112D;
    eax = edi + 1;
    word1C = eax;
    word20 = game::exe::var::strings::empty;
    word24 = esi;
    enter(c, entry - 0x24, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_MultiChatScreen_SubmitInput + 0x3A);  // _memcpy
at5D112D:
    if (memory<u32>(ebp + 0x18) != ebx) goto at5D113A;
    eax = edi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at5D1152;
at5D113A:
    if (edi != ebx) goto at5D1145;
    eax = 1;
    goto at5D1152;
at5D1145:
    ecx = memory<u32>(ebp + 0x1C);
    word1C = esi;
    word20 = ecx;
    enter(c, entry - 0x20, game::exe::fn::other::stricmp, game::exe::fn::camera::BSP_MultiChatScreen_SubmitInput + 0x5F);  // __stricmp
at5D1152:
    setLow(ebx, (eax != ebx) ? 1 : 0);
    if (esi == 0) goto at5D116E;
    word1C = 1;
    edi += 1;
    word20 = edi;
    word24 = esi;
    enter(c, entry - 0x24, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_MultiChatScreen_SubmitInput + 0x77);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_MultiChatScreen_SubmitInput + 0x7E);  // SizedStoragePool_ReturnBlock
at5D116E:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    edi = word18;
    esi = word14;
    if (zero) goto at5D1181;
    ecx = ebp - 8;
    ebp = word10;
    ebx = wordC;
    { leaveTo(c, entry, game::exe::fn::other::BSP_MultiChatScreen_SendCurrentLine); return; }  // MultiChatScreen_SendCurrentLine
at5D1181:
    ebp = word10;
    ebx = wordC;
    c.esp = entry + 4; return;
}

// 5D11F0
void MultiChatScreen_SetChatMode(MultiChatScreen* self, s32 mode) {
    s32 local2{};
    local2 = mode;
    const s32 value_40 = self->field_40;
    const s32 local22 = local2;
    if (value_40 == local22) return;
    Object_20 local{};
    if (value_40 == 4) {
        local.field_4 = 0;
        local.field_8 = 0;
        local.field_C = 0;
        local2 = 40;
        exe::function_442190(&local, &local2);
        local2 = 85;
        exe::function_442190(&local, &local2);
        local2 = 87;
        exe::function_442190(&local, &local2);
        local2 = 93;
        exe::function_442190(&local, &local2);
        local2 = 21;
        exe::function_442190(&local, &local2);
        exe::GuiScreens_ParkWidgets(&local, 0);
        const s32 value_4 = local.field_4;
        if (value_4 != 0) exe::free(value_4);
    }
    else if (local22 == 4) {
        local.field_4 = 0;
        local.field_8 = 0;
        local.field_C = 0;
        local2 = 40;
        exe::function_442190(&local, &local2);
        local2 = 85;
        exe::function_442190(&local, &local2);
        local2 = 87;
        exe::function_442190(&local, &local2);
        local2 = 93;
        exe::function_442190(&local, &local2);
        local2 = 21;
        exe::function_442190(&local, &local2);
        exe::GuiScreens_ParkWidgets(&local, 1);
        const s32 value_42 = local.field_4;
        if (value_42 != 0) exe::free(value_42);
        local.field_4 = 0;
        local.field_8 = 0;
        local.field_C = 0;
    }
    self->field_40 = local22;
    const u32 result = callVirtual<u32>(self->guiWidget_44.get(), 13 /* SetVisible */, {local22 == 4});
    const u32 result2 = callVirtual<u32>(self->guiWidget_48.get(), 13 /* SetVisible */, {(result & 0xFFFFFF00u) | (local22 == 3)});
    const s32 value = local22 != 2 && local22 != 1 ? s32(result2 & 0xFFFFFF00u) : 1;
    callVirtual(self->guiWidget_4C.get(), 13 /* SetVisible */, {value});
    if (local22 == 4 || local22 == 3) self->field_8D = 1;
    s32 value2{};
    if (local22 != 2 && local22 != 4) {
        self->field_64 = 0;
        exe::TextEditor_SetActive(&self->part6c, 0, self->guiWidget_5C);
        value2 = 0;
    }
    else {
        self->field_64 = 1;
        if (g_E198C4) {
            auto* multiMenu = g_E198B4.get();
            if (multiMenu->field_3C != 0) exe::MultiMenu_ClosePauseInterface(multiMenu);
        }
        exe::TextEditor_SetActive(&self->part6c, 1, self->guiWidget_5C);
        exe::MultiChatScreen_RefreshModeLabel(self);
        value2 = 1;
    }
    callVirtual(self->guiWidget_60.get(), 13 /* SetVisible */, {value2});
}

// 5D1460
// to polish: 2 places without a name
bool MultiChatScreen_OnKey(MultiChatScreen* self, s32 arg1, s32 arg2) {
    if (u8(arg2) == 0) {
        if (u8(arg1) == 9) {
            exe::MultiChatScreen_SetChatMode(advance(self, -8), (g_E198C4.address != 0) * 2 + 1);
            return true;
        }
    }
    else if (u8(arg1) == 38 && !g_E198C4) {
        exe::MultiChatScreen_SetChatMode(advance(self, -8), 1);
        return true;
    }
    return false;
}

// 5D14B0
void MultiChatScreen_OnOpenRequest(MultiChatScreen* self) {
    exe::MultiChatScreen_SetChatMode(advance(self, -8), (g_E198C4.address != 0) * 2 + 1);
}

// 5D14D0
Object_12* MultiChatScreen_LoadLayout(MultiChatScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_ChatModeOn_Group));
    self->guiWidget_44.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_3C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_SendMessage_Text));
    self->guiWidget_5C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_44, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_MessageTemplate_Text));
    self->guiWidget_54.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_44, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_54.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_ChatModeOff_Group));
    self->guiWidget_48.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_3C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_MessageTemplate_Text));
    self->guiWidget_50.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_48, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_50.get(), 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_Lobby_Group));
    self->guiWidget_4C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_3C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_SendMessage_Text));
    self->guiWidget_60.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_4C, &string, 1));
    string.destroy();
    auto* string2 = &self->field_20;
    exe::NativeString_Resize(string2, 0, 0);
    auto* characters = string2->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string2->length));
    self->field_40 = 0;
    callVirtual(self->guiWidget_44.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_48.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_4C.get(), 13 /* SetVisible */, {0});
    self->field_64 = 0;
    exe::TextEditor_SetActive(&self->part6c, 0, self->guiWidget_5C);
    callVirtual(self->guiWidget_60.get(), 13 /* SetVisible */, {0});
    exe::MultiChatScreen_RefreshModeLabel(self);
    auto* singleton = exe::SoundRequestQueue_GetSingleton(0);
    singleton->field_1A = 1;
    return singleton;
}

// 5D18A0
// to polish: block left with break, long
void MultiChatScreen_Update(MultiChatScreen* self, u32) {
    bool leave = false;
    Object_22 local{};
    float x_21EC{};
    GuiWidget* guiWidget_5C{};
    do {
        x_21EC = g_E188A8->field_21EC;
        if (!g_E198C4) {
            do {
                auto* multiMenu = g_E198B4.get();
                if (multiMenu && multiMenu->field_3C != 0) {
                    if (multiMenu->field_4 == 20) {
                        if (self->field_40 == 2) {
                            leave = true;
                            break;
                        }
                        exe::MultiChatScreen_SetChatMode(self, 1);
                        leave = true;
                        break;
                    }
                    const s32 value_40 = self->field_40;
                    if (value_40 == 0) {
                        leave = true;
                        break;
                    }
                    if (value_40 != 4) break;
                }
                else {
                    const s32 value_402 = self->field_40;
                    if (value_402 == 0) {
                        leave = true;
                        break;
                    }
                    if (value_402 != 4) break;
                }
                local.field_20.field_4 = 0;
                local.field_20.field_8 = 0;
                local.field_20.field_C = 0;
                local.field_0.address = addressOf(pointer<void>(0x28));
                exe::function_442190(&local.field_20, &local);
                local.field_0.address = addressOf(pointer<void>(0x55));
                exe::function_442190(&local.field_20, &local);
                local.field_0.address = addressOf(pointer<void>(0x57));
                exe::function_442190(&local.field_20, &local);
                local.field_0.address = addressOf(pointer<void>(0x5D));
                exe::function_442190(&local.field_20, &local);
                local.field_0.address = addressOf(pointer<void>(0x15));
                exe::function_442190(&local.field_20, &local);
                exe::GuiScreens_ParkWidgets(&local.field_20, 0);
                const s32 value_4 = local.field_20.field_4;
                if (value_4 != 0) exe::free(value_4);
            } while (false);
            if (leave) break;
            self->field_40 = 0;
            callVirtual(self->guiWidget_44.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiWidget_48.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiWidget_4C.get(), 13 /* SetVisible */, {0});
        }
        else {
            const bool wasPressedThisFrame = exe::InputAction_WasPressedThisFrame(249);
            auto* soundRequestQueue = g_E188A8.get();
            if (wasPressedThisFrame && soundRequestQueue->field_218C == 0) {
                auto* inGameInterfaceManager = g_E198C4.get();
                if (inGameInterfaceManager->field_E4->field_5 == 0 && !exe::InGameInterfaceManager_TransitionPending(inGameInterfaceManager)) {
                    auto* provisional = exe::InputBackend_GetDeviceByClassAndIndex_Provisional(g_F8BBF4, 0, 0);
                    if (callVirtual<bool>(provisional, 8, {15}) && (callVirtual<bool>(provisional, 8, {184}) || callVirtual<bool>(provisional, 8, {56}))) {
                        leave = true;
                        break;
                    }
                    exe::MultiChatScreen_SetChatMode(self, (self->field_64 != 0 ? -1 : 0) + 4);
                    leave = true;
                    break;
                }
            }
            bool leave2 = false;
            bool leave3 = false;
            do {
                if (self->field_64 != 0) {
                    if (g_E198B4->field_3C != 0) {
                        const s32 value_403 = self->field_40;
                        if (value_403 == 3) {
                            leave = true;
                            break;
                        }
                        if (value_403 == 4) {
                            local.field_20.field_4 = 0;
                            local.field_20.field_8 = 0;
                            local.field_20.field_C = 0;
                            local.field_0.address = addressOf(pointer<void>(0x28));
                            exe::function_442190(&local.field_20, &local);
                            local.field_0.address = addressOf(pointer<void>(0x55));
                            exe::function_442190(&local.field_20, &local);
                            local.field_0.address = addressOf(pointer<void>(0x57));
                            exe::function_442190(&local.field_20, &local);
                            local.field_0.address = addressOf(pointer<void>(0x5D));
                            exe::function_442190(&local.field_20, &local);
                            local.field_0.address = addressOf(pointer<void>(0x15));
                            exe::function_442190(&local.field_20, &local);
                            exe::GuiScreens_ParkWidgets(&local.field_20, 0);
                            const s32 value_42 = local.field_20.field_4;
                            if (value_42 != 0) exe::free(value_42);
                        }
                        self->field_40 = 3;
                        callVirtual(self->guiWidget_44.get(), 13 /* SetVisible */, {0});
                        callVirtual(self->guiWidget_48.get(), 13 /* SetVisible */, {1});
                        callVirtual(self->guiWidget_4C.get(), 13 /* SetVisible */, {0});
                        guiWidget_5C = self->guiWidget_5C.get();
                        self->field_8D = 1;
                        leave2 = true;
                        break;
                    }
                    if (exe::FrontEnd_ActionEdgeOrRepeat(soundRequestQueue, 75)) {
                        const s32 value_404 = self->field_40;
                        if (value_404 == 3) {
                            leave = true;
                            break;
                        }
                        if (value_404 == 4) break;
                        leave3 = true;
                        break;
                    }
                }
                const s32 value_405 = self->field_40;
                if ((value_405 != 2 && value_405 != 1) || value_405 == 3) {
                    leave = true;
                    break;
                }
                if (value_405 != 4) {
                    leave3 = true;
                    break;
                }
            } while (false);
            if (!leave && !leave3 && !leave2) {
                local.field_20.field_4 = 0;
                local.field_20.field_8 = 0;
                local.field_20.field_C = 0;
                local.field_0.address = addressOf(pointer<void>(0x28));
                exe::function_442190(&local.field_20, &local);
                local.field_0.address = addressOf(pointer<void>(0x55));
                exe::function_442190(&local.field_20, &local);
                local.field_0.address = addressOf(pointer<void>(0x57));
                exe::function_442190(&local.field_20, &local);
                local.field_0.address = addressOf(pointer<void>(0x5D));
                exe::function_442190(&local.field_20, &local);
                local.field_0.address = addressOf(pointer<void>(0x15));
                exe::function_442190(&local.field_20, &local);
                exe::GuiScreens_ParkWidgets(&local.field_20, 0);
                const s32 value_43 = local.field_20.field_4;
                if (value_43 != 0) exe::free(value_43);
            }
            if (leave) break;
            if (leave2) break;
            self->field_40 = 3;
            callVirtual(self->guiWidget_44.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiWidget_48.get(), 13 /* SetVisible */, {1});
            callVirtual(self->guiWidget_4C.get(), 13 /* SetVisible */, {0});
            self->field_8D = 1;
        }
        guiWidget_5C = self->guiWidget_5C.get();
    } while (false);
    if (!leave) {
        self->field_64 = 0;
        exe::TextEditor_SetActive(&self->part6c, 0, guiWidget_5C);
        callVirtual(self->guiWidget_60.get(), 13 /* SetVisible */, {0});
    }
    if (self->field_64 != 0) exe::TextOwner_DispatchQueuedEvents(&self->part6c, x_21EC);
    do {
        const s32 value_406 = self->field_40;
        GuiWidget* guiWidget_44{};
        GuiWidget* guiWidget_54{};
        if (value_406 == 4) {
            guiWidget_44 = self->guiWidget_44.get();
            guiWidget_54 = self->guiWidget_54.get();
        }
        else {
            if (value_406 != 3) break;
            guiWidget_44 = self->guiWidget_48.get();
            guiWidget_54 = self->guiWidget_50.get();
        }
        exe::MultiChatScreen_RebuildMessageRows(self, guiWidget_54, guiWidget_44);
    } while (false);
    if (g_E198C4) {
        const s32 value_407 = self->field_40;
        if (value_407 != 4 && value_407 == 3 && self->field_70 != 0) {
            auto* guiWidget_48 = self->guiWidget_48.get();
            local.field_4.address = (*guiWidget_48->field_68.get()).address;
            local.field_0.address = addressOf(&guiWidget_48->children);
            exe::function_519E00(&local);
            s32 value_0 = at<s32>(pointer<u8>(self->field_68.field_4), 0);
            auto* object = &self->field_68;
            local.field_8.address = addressOf(object);
            for (;;) {
                const s32 value_44 = object->field_4;
                local.field_C = value_0;
                if (value_0 == value_44) break;
                pointer<Object_19>(value_0)->field_8.length -= x_21EC;
                if (pointer<Object_19>(value_0)->field_8.length >= 0.0f && 1.0f > pointer<Object_19>(value_0)->field_8.length) {
                    auto* result = exe::function_425AC0(&local);
                    auto* result2 = (*result).get();
                    callVirtual(result2, 21, {&local.field_10});
                    auto* result3 = exe::function_5CF010(&local.field_8);
                    local.field_1C = *result3;
                    callVirtual(result2, 20, {&local.field_10});
                }
                local.field_4.address = local.field_4->field_0.address;
                value_0 = pointer<Object_19>(value_0)->field_0;
            }
            auto* guiWidget_482 = self->guiWidget_48.get();
            auto* child_68 = guiWidget_482->field_68.get();
            auto* child_682 = (*child_68).get();
            local.field_0.address = addressOf(&guiWidget_482->children);
            local.field_4.address = addressOf(child_682);
            auto* child_0 = child_682->field_0.get();
            s32 value_45 = at<s32>(pointer<u8>(object->field_4), 0);
            local.field_8.address = addressOf(object);
            for (;;) {
                local.field_14 = object->field_4;
                if (value_45 == local.field_14) break;
                if (0.0f > pointer<Object_19>(value_45)->field_8.length) {
                    auto* erase = exe::STL_ChatOverlayList_Erase(object, &local.field_20, local.field_8, value_45);
                    value_45 = erase->field_4;
                    local.field_8.address = erase->field_0.address;
                    auto* child_8 = child_0->field_8.get();
                    child_0 = child_0->field_0.get();
                    exe::GuiWidget_DetachChild(self->guiWidget_48, child_8);
                    if (child_8) callVirtual(child_8, 1, {1});
                }
                else {
                    value_45 = pointer<Object_19>(value_45)->field_0;
                    child_0 = child_0->field_0.get();
                }
            }
        }
    }
}

// 5D3410
void PromptResult_LeaveMultiMenu(PromptResult* self) {
    if (self == pointer<PromptResult>(0x1)) {
        exe::MultiMenu_PopRequestInterface(g_E198B4);
        exe::Game_EndScene(g_E188A8, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MultiChatScreen_FormatMessageRow), "auto_network", "MultiChatScreen_FormatMessageRow", GAME_STDCALL(MultiChatScreen_FormatMessageRow)},
    {EXE_ROW(fn::other::BSP_MultiChatScreen_SendCurrentLine), "auto_network", "MultiChatScreen_SendCurrentLine", GAME_MEMBER(MultiChatScreen_SendCurrentLine)},
    {EXE_ROW(fn::other::BSP_MultiChatScreen_RebuildMessageRows), "auto_network", "MultiChatScreen_RebuildMessageRows", GAME_MEMBER(MultiChatScreen_RebuildMessageRows)},
    {EXE_ROW(fn::other::BSP_MultiChatScreen_SetTeamOnly), "auto_network", "MultiChatScreen_SetTeamOnly", GAME_MEMBER(MultiChatScreen_SetTeamOnly)},
    {EXE_ROW(fn::network::MultiChatScreen_ClampInputLength), "auto_network", "MultiChatScreen_ClampInputLength", GAME_MEMBER(MultiChatScreen_ClampInputLength)},
    {s32(game::exe::fn::camera::BSP_MultiChatScreen_SubmitInput), "auto_network", "MultiChatScreen_SubmitInput", enter_5D10F0},
    {EXE_ROW(fn::other::BSP_MultiChatScreen_SetChatMode), "auto_network", "MultiChatScreen_SetChatMode", GAME_MEMBER(MultiChatScreen_SetChatMode)},
    {EXE_ROW(fn::network::MultiChatScreen_OnKey), "auto_network", "MultiChatScreen_OnKey", GAME_MEMBER(MultiChatScreen_OnKey)},
    {EXE_ROW(fn::network::MultiChatScreen_OnOpenRequest), "auto_network", "MultiChatScreen_OnOpenRequest", GAME_MEMBER(MultiChatScreen_OnOpenRequest)},
    {EXE_ROW(fn::network::MultiChatScreen_LoadLayout), "auto_network", "MultiChatScreen_LoadLayout", GAME_MEMBER(MultiChatScreen_LoadLayout)},
    {EXE_ROW(fn::network::MultiChatScreen_Update), "auto_network", "MultiChatScreen_Update", GAME_MEMBER(MultiChatScreen_Update)},
    {EXE_ROW(fn::hud::BSP_PromptResult_LeaveMultiMenu), "auto_network", "PromptResult_LeaveMultiMenu", GAME_MEMBER(PromptResult_LeaveMultiMenu)},
};
extern "C" const x32::Fn k3a_005D0C60 = GAME_MEMBER(MultiChatScreen_RebuildMessageRows); extern "C" void k3_005D0C60(x32::Cpu& c) { k3a_005D0C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D1000 = GAME_MEMBER(MultiChatScreen_SetTeamOnly); extern "C" void k3_005D1000(x32::Cpu& c) { k3a_005D1000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D11F0 = GAME_MEMBER(MultiChatScreen_SetChatMode); extern "C" void k3_005D11F0(x32::Cpu& c) { k3a_005D11F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
