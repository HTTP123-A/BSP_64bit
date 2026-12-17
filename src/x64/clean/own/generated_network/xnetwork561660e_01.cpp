// xnetwork561660e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork561660e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork561660e {
namespace {
// 561660
void LeaderboardsScreen_ShowSelectedBoardName(LeaderboardsScreen* self, s32 extra) {
    auto* upperArrows = self->upperArrows.get();
    s32 selectedIndex{};
    if (upperArrows->field_85 == 0) {
        selectedIndex = part<s32>(self->items_B4, 4);
    }
    else {
        selectedIndex = exe::GuiListbox_GetSelectedIndex(upperArrows);
    }
    s32 global_E19468 = g_E19468;
    if (global_E19468 == 0 || u32(selectedIndex) >= u32(g_E1946C - global_E19468 >> 6)) global_E19468 = g_E19468;
    exe::GuiText_SetLocalisedSource(self->guiText_9C, extra, selectedIndex * 64 + global_E19468 + 20, 1);
    part<float>(self->items_144, 12) = 0.5f;
    part<s32>(self->items_144, 16) = 1;
}

// 5617C0
void LeaderboardRow_Destroy(LeaderboardRow* self) {
    self->field_14.destroy();
    self->field_C.destroy();
    self->field_4.destroy();
}

// 561860
// to polish: block left with break
void LeaderboardsScreen_MoveSelection(LeaderboardsScreen* self, GuiScroller* guiScroller, GuiListbox* guiListbox, GuiWidget* guiWidget, s32 arg4) {
    auto* upperArrows = self->upperArrows.get();
    auto* p = &self->lowerScroller;
    GuiScroller* guiScroller2{};
    if (guiListbox == upperArrows) {
        guiScroller2 = as<GuiScroller>(self->items_B4);
    }
    else {
        p = &self->field_140;
        guiScroller2 = as<GuiScroller>(self->items_144);
    }
    auto* p2 = guiListbox != upperArrows ? as<s32>(advance(self, 328)) : as<s32>(advance(self, 184));
    *p = guiListbox->rowCount;
    guiScroller2->field_0 = 0;
    struct { Object_7 part; u8 rest[4]; } local2_{};
    Object_7& local2 = local2_.part;
    exe::GuiWidget_GetResolvedPosition(guiWidget, &local2);
    auto* size = exe::GuiWidget_GetSize(guiWidget);
    const s32 rowCount = guiListbox->rowCount;
    const float x_4 = size->field_4;
    const float x_1C = guiWidget->field_1C;
    local2.field_0 = local2.field_0 - size->field_0 * guiWidget->pivot;
    local2.field_4 -= x_4 * x_1C;
    if (rowCount > 0) {
        s32 value = 0;
        struct { Object_7 part; u8 rest[4]; } local_{};
        Object_7& local = local_.part;
        do {
            auto* inst = exe::STL_inst(guiListbox, value);
            exe::GuiWidget_GetResolvedPosition(inst, &local);
            auto* size2 = exe::GuiWidget_GetSize(inst);
            const float x_42 = size2->field_4;
            const float x_1C2 = inst->field_1C;
            local.field_0 = local.field_0 - size2->field_0 * inst->pivot;
            local.field_4 -= x_42 * x_1C2;
            const float x_43 = local2.field_4;
            const float x_44 = local.field_4;
            s32 value2{};
            if (x_44 > x_43 && x_43 + x_4 > x_42 + x_44) {
                if (value >= *p) {
                    if (value > guiScroller2->field_0) guiScroller2->field_0 = value;
                    value2 = 1;
                }
                else {
                    *p = value;
                    value2 = 1;
                }
            }
            else {
                value2 = 0;
            }
            callVirtual(inst, 24 /* SetActive */, {value2});
            ++value;
        } while (value < guiListbox->rowCount);
    }
    if (guiScroller->dragging == 0 && guiScroller->field_20 == 0 && u8(arg4) == 0) {
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) != -1) {
            const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox);
            if (selectedIndex < *p) {
                auto* size3 = exe::GuiWidget_GetSize(exe::STL_inst_425E50(guiListbox));
                exe::GuiScroller_ScrollTowardStart(guiScroller, size3->field_4);
                return;
            }
        }
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) != -1) {
            const s32 selectedIndex2 = exe::GuiListbox_GetSelectedIndex(guiListbox);
            if (selectedIndex2 <= guiScroller2->field_0) return;
            auto* size4 = exe::GuiWidget_GetSize(exe::STL_inst_425E50(guiListbox));
            exe::GuiScroller_ScrollTowardEnd(guiScroller, size4->field_4);
        }
        return;
    }
    s32 p3{};
    do {
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) != -1) {
            p3 = *p;
            if (exe::GuiListbox_GetSelectedIndex(guiListbox) < p3) break;
        }
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) == -1) return;
        p3 = guiScroller2->field_0;
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) <= p3) return;
    } while (false);
    if (p3 != -1) {
        exe::GuiListbox_SelectIndexSilently(guiListbox, p3);
        *p2 = p3;
    }
}

// 561AD0
// to polish: 2 places without a name
void LeaderboardsScreen_SyncSelection(LeaderboardsScreen* self, s32 arg1) {
    if (part<s32>(self->items_144, 16) == 0) {
        const s32 value = u8(arg1);
        if (u8(value) == 0) {
            if (self->lowerList->field_85 != 0) return;
            part<s32>(self->items_B4, 4) = exe::GuiListbox_GetSelectedIndex(self->upperArrows);
            exe::GuiListbox_Clear(self->upperArrows);
            callVirtual(self->lowerList.get(), 24 /* SetActive */, {1});
            exe::GuiListbox_SelectIndex(self->lowerList, part<s32>(self->items_144, 4));
            exe::LeaderboardsScreen_MoveSelection(self, advance(self, 188), self->lowerList, self->lowerArrows, 1);
        }
        else {
            if (self->upperArrows->field_85 != 0) return;
            part<s32>(self->items_144, 4) = exe::GuiListbox_GetSelectedIndex(self->lowerList);
            exe::GuiListbox_Clear(self->lowerList);
            callVirtual(self->upperArrows.get(), 24 /* SetActive */, {1});
            exe::GuiListbox_SelectIndex(self->upperArrows, part<s32>(self->items_B4, 4));
        }
        part<u8>(self->guiListbox_8C, 1) = u8(value);
        self->field_115 = u8(value) == 0;
    }
}

// 561BE0
// to polish: 4 places without a name
void LeaderboardsScreen_RefreshFilterLabel(LeaderboardsScreen* self) {
    auto* upperArrows = self->upperArrows.get();
    if (upperArrows) {
        exe::GuiListbox_ClearRows(upperArrows);
        exe::GuiListbox_SetListener(self->upperArrows, 0);
        struct { Object_9 part; u8 rest[4]; } local_{};
        Object_9& local = local_.part;
        local.field_0 = 0u;
        s32 value = 0;
        String string{};
        do {
            auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_98, 0);
            string.construct(pointer<char>(kText_filter_Text));
            s32 global_E19468 = g_E19468;
            if (global_E19468 == 0 || local.field_0 >= u32(g_E1946C - global_E19468 >> 6)) global_E19468 = g_E19468;
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree, &string, 1), 0, global_E19468 + value + 4, -1.0f, 1);
            string.destroy();
            callVirtual(cloneSubtree, 13 /* SetVisible */, {1});
            exe::GuiWidget_SetListenerFields(cloneSubtree, &self->field_C, 0);
            exe::GuiWidget_SetHitClipRectFromWidget(cloneSubtree, self->guiWidget_90, 0);
            cloneSubtree->field_D8 = 0;
            exe::GuiListbox_InsertRow(self->upperArrows, cloneSubtree, 0, 0);
            ++local.field_0;
            value += 64;
        } while (value < 1152);
        auto* guiScroller = as<GuiScroller>(advance(self, 52));
        exe::GuiScroller_AttachContent(guiScroller, 0);
        auto* size = exe::GuiWidget_GetSize(self->guiWidget_98);
        auto* guiWidget_90 = self->guiWidget_90.get();
        at<double>(&local, 0) = size->field_4 * 18.0 + 0.013888888888888888;
        auto* size2 = exe::GuiWidget_GetSize(guiWidget_90);
        local.field_0 = bitsOf(float(at<double>(&local, 0) - size2->field_4));
        exe::GuiScroller_SetScrollRange(guiScroller, local.field_0);
        exe::GuiListbox_SelectIndex(self->upperArrows, 0);
        callVirtual(self->upperArrows.get(), 24 /* SetActive */, {1});
        self->upperArrows->field_149 = 0;
        exe::GuiListbox_SetListener(self->upperArrows, &self->field_8);
        exe::GuiListbox_SetField124(self->upperArrows, s32(floatBits(0.3875f)), 0);
        auto* p = &self->upperArrows->field_12C;
        p->x = float(0.010416666977107525);
        p->y = float(0.0027777778450399637);
        p->z = float(0.0);
        self->upperArrows->field_138 = 1;
        self->upperArrows->field_14A = 0;
    }
    exe::LeaderboardsScreen_ShowSelectedBoardName(self);
    part<float>(self->items_144, 12) = float(0.0);
    part<s32>(self->items_144, 16) = 1;
    self->field_115 = 0;
}

// 561E50
// to polish: 3 places without a name
void LeaderboardsScreen_OnListboxSelectionChanged(LeaderboardsScreen* self, u32, GuiListbox* guiListbox) {
    auto* guiListbox_8C = self->guiListbox_8C.get();
    if (guiListbox != guiListbox_8C) {
        exe::LeaderboardsScreen_MoveSelection(advance(self, -8), as<GuiScroller>(self->items_B4), at<s32>(self, 276), self->guiWidget_110, 0);
        return;
    }
    auto* leaderboardsScreen = advance(self, -8);
    exe::LeaderboardsScreen_MoveSelection(leaderboardsScreen, as<GuiScroller>(self->items_2C), guiListbox_8C, self->guiWidget_88, 0);
    exe::LeaderboardsScreen_ShowSelectedBoardName(leaderboardsScreen);
}

// 562490
LeaderboardRow* LeaderboardRow_CopyConstruct(LeaderboardRow* self, Object_11* object) {
    auto* string = &self->field_4;
    auto* string2 = as<String>(advance(object, 4));
    self->field_0 = object->field_0;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_C;
    auto* string4 = &object->field_C;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    auto* string5 = &self->field_14;
    auto* string6 = &object->field_14;
    string5->length = 0;
    string5->characters.address = 0;
    string5->assign(*string6);
    self->field_1C = object->field_1C;
    std::memcpy(&self->field_20, &object->field_20, 32u);
    return self;
}

// 5625A0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_5625A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    word10 = edi;
    edi = arg1;
    eax = memory<u32>(edi);
    esi = ecx;
    ebx = edi + 4;
    ebp = esi + 4;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (zero) goto at5625DD;
    ecx = memory<u32>(ebx);
    word14 = 1;
    word18 = ecx;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_LeaderboardRow_Assign + 0x24);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at5625DD;
    edx = memory<u32>(ebp);
    eax = memory<u32>(ebx + 4);
    ecx = memory<u32>(ebp + 4);
    word14 = edx;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_LeaderboardRow_Assign + 0x3A);  // _memcpy
at5625DD:
    ebx = edi + 0xC;
    ebp = esi + 0xC;
    if (ebp == ebx) goto at56260C;
    edx = memory<u32>(ebx);
    word14 = 1;
    word18 = edx;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_LeaderboardRow_Assign + 0x53);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at56260C;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(ebp + 4);
    word14 = eax;
    word18 = ecx;
    word1C = edx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_LeaderboardRow_Assign + 0x69);  // _memcpy
at56260C:
    ebx = edi + 0x14;
    ebp = esi + 0x14;
    if (ebp == ebx) goto at56263B;
    eax = memory<u32>(ebx);
    word14 = 1;
    word18 = eax;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_LeaderboardRow_Assign + 0x82);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at56263B;
    ecx = memory<u32>(ebp);
    edx = memory<u32>(ebx + 4);
    eax = memory<u32>(ebp + 4);
    word14 = ecx;
    word18 = edx;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_LeaderboardRow_Assign + 0x98);  // _memcpy
at56263B:
    ecx = memory<u32>(edi + 0x1C);
    memory<u32>(esi + 0x1C) = ecx;
    edx = memory<u32>(edi + 0x20);
    memory<u32>(esi + 0x20) = edx;
    eax = memory<u32>(edi + 0x24);
    memory<u32>(esi + 0x24) = eax;
    ecx = memory<u32>(edi + 0x28);
    memory<u32>(esi + 0x28) = ecx;
    edx = memory<u32>(edi + 0x2C);
    memory<u32>(esi + 0x2C) = edx;
    eax = memory<u32>(edi + 0x30);
    memory<u32>(esi + 0x30) = eax;
    ecx = memory<u32>(edi + 0x34);
    memory<u32>(esi + 0x34) = ecx;
    edx = memory<u32>(edi + 0x38);
    memory<u32>(esi + 0x38) = edx;
    eax = memory<u32>(edi + 0x3C);
    edi = word10;
    memory<u32>(esi + 0x3C) = eax;
    eax = esi;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// 5625A0 typed name kept for callers in this unit
LeaderboardRow* LeaderboardRow_Assign(LeaderboardRow* self, Object_12* from) { return callVia<LeaderboardRow*>(enter_5625A0, ::game::exe::fn::other::BSP_LeaderboardRow_Assign, self, {from}); }   // lane F 17.12: forwards to the plain form at 5625A0 (direct), one path; typed text in tools/_retired/laneF_gen

// 562750
// to polish: 4 places without a name
void LeaderboardsScreen_Enter(LeaderboardsScreen* self) {
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    string2.construct(pointer<char>(kText_FE_main_leaderboards_title));
    exe::FrontEndFrame_Select(0, 0, 0, &string2);
    string2.destroy();
    exe::FrontEndFrame_SetFlag(2, 0);
    string2.construct(pointer<char>(game::exe::var::strings::empty));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string2);
    string2.destroy();
    auto* string3 = as<String>(advance(self->guiText_13C.get(), 244));
    String string{};
    string.length = 0;
    string.characters.address = 0;
    string.assign(*string3);
    exe::GuiText_SetLocalisedCString(self->guiText_13C, 0, s32(game::exe::var::strings::empty), 1);
    exe::GuiText_SetEllipsizedSource(self->guiText_13C, 0, &string, -1.0f, 1);
    exe::NativeString_Assign(advance(&string2, 8), table_E086B4[g_E19430]);
    exe::GuiText_SetEllipsizedSource(self->guiText_134, 0, advance(&string2, 8), -1.0f, 1);
    advance(&string2, 8)->destroy();
    self->field_20 = 0;
    exe::LeaderboardsScreen_RefreshFilterLabel(self);
    auto* characters = string.characters.get();
    self->items_144[20] = 0;
    self->items_144[28] = 0;
    part<s32>(self->items_144, 8) = 0;
    part<s32>(self->items_144, 32) = 0;
    self->items_144[36] = 0;
    part<float>(self->items_144, 24) = 0.0f;
    part<s32>(self->items_2C, 0) = 1;
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
}

// 562BA0
void function_562BA0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 562C10
s32 function_562C10(Object_12* object, Object_12* object2, s32 arg3) {
    const s32 value = (s32(addressOf(object2) - addressOf(object)) >> 6) * 64 + arg3;
    const s32 value2 = arg3 - s32(addressOf(object));
    for (; object != object2; ++object) exe::LeaderboardRow_Assign(advance(object, value2), object);
    return value;
}

// 562C50
void function_562C50(LeaderboardRow* leaderboardRow, LeaderboardRow* leaderboardRow2, Object_12* object) {
    for (; leaderboardRow != leaderboardRow2; ++leaderboardRow) exe::LeaderboardRow_Assign(leaderboardRow, object);
}

// ---- functions whose arguments come in registers
void enter_561660(Cpu& c) { enterPrivate(c, 0, [&] { return LeaderboardsScreen_ShowSelectedBoardName(incoming<LeaderboardsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_LeaderboardsScreen_ShowSelectedBoardName), "auto_network", "LeaderboardsScreen_ShowSelectedBoardName", enter_561660},
    {EXE_ROW(fn::other::BSP_LeaderboardRow_Destroy), "auto_network", "LeaderboardRow_Destroy", GAME_MEMBER(LeaderboardRow_Destroy)},
    {EXE_ROW(fn::other::BSP_LeaderboardsScreen_MoveSelection), "auto_network", "LeaderboardsScreen_MoveSelection", GAME_MEMBER(LeaderboardsScreen_MoveSelection)},
    {EXE_ROW(fn::other::BSP_LeaderboardsScreen_SyncSelection), "auto_network", "LeaderboardsScreen_SyncSelection", GAME_MEMBER(LeaderboardsScreen_SyncSelection)},
    {EXE_ROW(fn::other::BSP_LeaderboardsScreen_RefreshFilterLabel), "auto_network", "LeaderboardsScreen_RefreshFilterLabel", GAME_MEMBER(LeaderboardsScreen_RefreshFilterLabel)},
    {EXE_ROW(fn::network::LeaderboardsScreen_OnListboxSelectionChanged), "auto_network", "LeaderboardsScreen_OnListboxSelectionChanged", GAME_MEMBER(LeaderboardsScreen_OnListboxSelectionChanged)},
    {EXE_ROW(fn::other::BSP_LeaderboardRow_CopyConstruct), "auto_network", "LeaderboardRow_CopyConstruct", GAME_MEMBER(LeaderboardRow_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_LeaderboardRow_Assign), "auto_network", "LeaderboardRow_Assign", enter_5625A0},
    {EXE_ROW(fn::network::LeaderboardsScreen_Enter), "auto_network", "LeaderboardsScreen_Enter", GAME_MEMBER(LeaderboardsScreen_Enter)},
    {EXE_ROW(fn::network::fn_562BA0), "auto_network", "function_562BA0", GAME_STDCALL(function_562BA0)},
    {EXE_ROW(fn::network::fn_562C10), "auto_network", "function_562C10", GAME_CDECL(function_562C10)},
    {EXE_ROW(fn::network::fn_562C50), "auto_network", "function_562C50", GAME_CDECL(function_562C50)},
};
extern "C" const x32::Fn k3a_005617C0 = GAME_MEMBER(LeaderboardRow_Destroy); extern "C" void k3_005617C0(x32::Cpu& c) { k3a_005617C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00561860 = GAME_MEMBER(LeaderboardsScreen_MoveSelection); extern "C" void k3_00561860(x32::Cpu& c) { k3a_00561860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00561AD0 = GAME_MEMBER(LeaderboardsScreen_SyncSelection); extern "C" void k3_00561AD0(x32::Cpu& c) { k3a_00561AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00561BE0 = GAME_MEMBER(LeaderboardsScreen_RefreshFilterLabel); extern "C" void k3_00561BE0(x32::Cpu& c) { k3a_00561BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562490 = GAME_MEMBER(LeaderboardRow_CopyConstruct); extern "C" void k3_00562490(x32::Cpu& c) { k3a_00562490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005625A0 = enter_5625A0; extern "C" void k3_005625A0(x32::Cpu& c) { k3a_005625A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562BA0 = GAME_STDCALL(function_562BA0); extern "C" void k3_00562BA0(x32::Cpu& c) { k3a_00562BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562C10 = GAME_CDECL(function_562C10); extern "C" void k3_00562C10(x32::Cpu& c) { k3a_00562C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562C50 = GAME_CDECL(function_562C50); extern "C" void k3_00562C50(x32::Cpu& c) { k3a_00562C50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00561660 = &::game::xnetwork561660e::enter_561660; extern "C" void k3_00561660(x32::Cpu& c) { k3a_00561660(c); }   // K3 direct target (batch 6: adapter of this module)
