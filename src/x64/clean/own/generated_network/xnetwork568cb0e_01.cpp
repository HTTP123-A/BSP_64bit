// xnetwork568cb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork568cb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout568cb0e {
namespace {
// 568CB0
void MultiSessionBrowserScreen_BackFromResults() {
    callVirtual(g_F8A2FC.get(), 35);
    exe::Session_SetMode(advance(g_E188A8.get(), 7920), 0);
    exe::MultiMenu_PopRequestInterface(g_E198B4);
}

// 568CE0
SessionSearchResult* SessionSearchResult_CopyConstruct(SessionSearchResult* self, Object_3* source) {
    self->sessionId04 = kTable_SessionSearchResult;
    self->field_4 = source->field_4;
    self->key0c = source->field_8;
    self->field_C = source->field_C;
    self->field_10 = source->field_10;
    self->field_14 = source->field_14;
    self->hostAddress1c = source->field_18;
    std::memcpy(&self->field_1C, &source->field_1C, 36u);
    std::memcpy(&self->field_40, &source->field_40, 40u);
    std::memcpy(&self->field_68, &source->field_68, 32u);
    return self;
}

// 568D40
u64 MultiSessionBrowserScreen_GetSelectedXuid(MultiSessionBrowserScreen* self) {
    if (g_E188A8->field_1FE4 != 0) {
        const s32 value_4 = self->field_2A0.field_4;
        auto* object = &self->field_2A0;
        if (value_4 != 0) {
            const s32 value = (object->field_8 - value_4) / 160;
            if (value != 0 && exe::GuiListbox_GetSelectedIndex(self->sessionTab) >= 0) {
                const s32 value_42 = object->field_4;
                u32 value2{};
                if (value_42 == 0) {
                    value2 = 0u;
                }
                else {
                    const u32 value3 = (object->field_8 - value_42) / 160;
                    value2 = value3;
                }
                if (u32(exe::GuiListbox_GetSelectedIndex(self->sessionTab)) < value2) {
                    auto* result = exe::function_5663B0(object, exe::MultiSessionBrowserScreen_GetSelectedSessionIndex(self->sessionTab));
                    return result->field_98;
                }
            }
        }
    }
    return 0ull;
}

// 568DF0
void MultiSessionBrowserScreen_SelectToggle(MultiSessionBrowserScreen* self, s32 arg1) {
    if (arg1 == 0) {
        if (self->field_51 == u8(arg1) && self->field_2C->field_85 == 0) {
            callVirtual(self->field_40.get(), 33, {1});
            self->field_50 = 0;
            self->field_51 = 1;
            callVirtual(self->field_3C.get(), 33, {0});
            callVirtual(self->sessionTab.get(), 24 /* SetActive */, {0});
        }
    }
    else if (arg1 == 1 && self->field_50 == 0 && self->field_2C->field_85 == 0) {
        self->field_51 = 0;
        callVirtual(self->field_40.get(), 33, {0});
        callVirtual(self->field_3C.get(), 33, {1});
        self->field_50 = 1;
        callVirtual(self->sessionTab.get(), 24 /* SetActive */, {0});
    }
}

// 568EB0
void Singleton00F8894C_ClearBase(Singleton00F8894C* self) {
    g_F8894C = 0;
    self->field_0 = kText_A;
}

// 56A870
bool SessionRecord_LessBySortKey(SessionRecord* self, Object_13* object, Object_15* object2) {
    const s32 kind04 = self->kind04;
    switch (kind04) {
    case 0: {
        auto* object3 = object2->field_20 < 8u ? &object2->field_C : object2->field_C.field_0.get();
        auto* object4 = object->field_20 < 8u ? &object->field_C : object->field_C.field_0.get();
        return exe::wcsicmp(object4, object3) < 0;
    }
    case 1: {
        return object->field_54 < object2->field_54;
    }
    case 2: {
        return object2->field_2C < object->field_2C;
    }
    case 3: {
        const u32 value = s32(object2->field_2C) - object2->field_28;
        return value < u32(s32(object->field_2C) - object->field_28);
    }
    case 4: {
        return object2->field_34 < object->field_34;
    }
    case 5: {
        const u32 value2 = s32(object2->field_2C * 16) + object2->field_28;
        const bool yes = value2 < u32(s32(object->field_2C * 16) + object->field_28);
        return yes;
    }
    default: {
        return false;
    }
    }
}

// 56AA70
void MultiSessionBrowserScreen_FocusList(MultiSessionBrowserScreen* self, GuiListbox* guiListbox) {
    exe::InputManager_Update(exe::InputManager_GetSingleton(self), 0);
    auto* sessionTab = self->sessionTab.get();
    if (guiListbox == sessionTab) {
        const s32 value_4 = self->field_2A0.field_4;
        if (value_4 != 0) {
            const s32 value = (self->field_2A0.field_8 - value_4) / 160;
            if (value != 0) {
                callVirtual(sessionTab, 24 /* SetActive */, {1});
                return;
            }
        }
        exe::GuiListbox_Clear(sessionTab);
    }
}

// 56AAD0
void MultiSessionBrowserScreen_ReturnToList(MultiSessionBrowserScreen* self) {
    GuiListbox* sessionTab{};
    if (self->field_50 == 0) {
        if (self->field_51 == 0) return;
        auto* result = exe::function_A9AC50(self->sessionTab);
        if (result->field_8 == 0) return;
        callVirtual(self->field_40.get(), 33, {0});
        sessionTab = self->sessionTab.get();
        self->field_51 = 0;
    }
    else {
        auto* result2 = exe::function_A9AC50(self->sessionTab);
        if (result2->field_8 == 0) return;
        self->field_50 = 0;
        callVirtual(self->field_3C.get(), 33, {0});
        sessionTab = self->sessionTab.get();
    }
    exe::MultiSessionBrowserScreen_FocusList(self, sessionTab);
    callVirtual(self->field_4C.get(), 13, {0});
    callVirtual(self->sessionTab.get(), 13 /* SetVisible */, {1});
}

// 56AC40
void function_56AC40(Object_20* self) {
    exe::function_56A090(self, self->field_4->field_4);
    auto* child_4 = self->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    self->field_8 = 0;
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = self->field_4.get();
    child_43->field_8.address = addressOf(child_43);
}

// 56B610
// to polish: block left with break
void MultiSessionBrowserScreen_MoveSelection(MultiSessionBrowserScreen* self, GuiScroller* guiScroller, GuiListbox* guiListbox, GuiWidget* guiWidget, s32 arg4) {
    self->field_2C4 = guiListbox->rowCount;
    self->field_2C8 = 0;
    struct { Object_26 part; u8 rest[4]; } local2_{};
    Object_26& local2 = local2_.part;
    exe::GuiWidget_GetResolvedPosition(guiWidget, &local2);
    auto* size = exe::GuiWidget_GetSize(guiWidget);
    const s32 rowCount = guiListbox->rowCount;
    const float x_4 = size->field_4;
    const float x_1C = guiWidget->field_1C;
    local2.field_0 = local2.field_0 - size->field_0 * guiWidget->pivot;
    local2.field_4 -= x_4 * x_1C;
    if (rowCount > 0) {
        s32 value = 0;
        struct { Object_26 part; u8 rest[4]; } local_{};
        Object_26& local = local_.part;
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
                if (value >= self->field_2C4) {
                    if (value > self->field_2C8) self->field_2C8 = value;
                    value2 = 1;
                }
                else {
                    self->field_2C4 = value;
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
            if (selectedIndex < self->field_2C4) {
                auto* size3 = exe::GuiWidget_GetSize(exe::STL_inst_425E50(guiListbox));
                exe::GuiScroller_ScrollTowardStart(guiScroller, size3->field_4);
                return;
            }
        }
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) != -1) {
            const s32 selectedIndex2 = exe::GuiListbox_GetSelectedIndex(guiListbox);
            if (selectedIndex2 <= self->field_2C8) return;
            auto* size4 = exe::GuiWidget_GetSize(exe::STL_inst_425E50(guiListbox));
            exe::GuiScroller_ScrollTowardEnd(guiScroller, size4->field_4);
        }
        return;
    }
    s32 value_2C4{};
    do {
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) != -1) {
            value_2C4 = self->field_2C4;
            if (exe::GuiListbox_GetSelectedIndex(guiListbox) < value_2C4) break;
        }
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) == -1) return;
        value_2C4 = self->field_2C8;
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) <= value_2C4) return;
    } while (false);
    if (value_2C4 != -1) {
        exe::GuiListbox_SelectIndexSilently(guiListbox, value_2C4);
        self->field_2CC = value_2C4;
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_BackFromResults), "auto_network", "MultiSessionBrowserScreen_BackFromResults", GAME_STDCALL(MultiSessionBrowserScreen_BackFromResults)},
    {EXE_ROW(fn::network::BSP_SessionSearchResult_CopyConstruct), "auto_network", "SessionSearchResult_CopyConstruct", GAME_MEMBER(SessionSearchResult_CopyConstruct)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_GetSelectedXuid), "auto_network", "MultiSessionBrowserScreen_GetSelectedXuid", GAME_MEMBER(MultiSessionBrowserScreen_GetSelectedXuid)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_SelectToggle), "auto_network", "MultiSessionBrowserScreen_SelectToggle", GAME_MEMBER(MultiSessionBrowserScreen_SelectToggle)},
    {EXE_ROW(fn::network::Singleton00F8894C_ClearBase), "auto_network", "Singleton00F8894C_ClearBase", GAME_MEMBER(Singleton00F8894C_ClearBase)},
    {EXE_ROW(fn::network::BSP_SessionRecord_LessBySortKey), "auto_network", "SessionRecord_LessBySortKey", GAME_MEMBER(SessionRecord_LessBySortKey)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_FocusList), "auto_network", "MultiSessionBrowserScreen_FocusList", GAME_MEMBER(MultiSessionBrowserScreen_FocusList)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_ReturnToList), "auto_network", "MultiSessionBrowserScreen_ReturnToList", GAME_MEMBER(MultiSessionBrowserScreen_ReturnToList)},
    {EXE_ROW(fn::network::fn_56AC40), "auto_network", "function_56AC40", GAME_MEMBER(function_56AC40)},
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_MoveSelection), "auto_network", "MultiSessionBrowserScreen_MoveSelection", GAME_MEMBER(MultiSessionBrowserScreen_MoveSelection)},
};
extern "C" const x32::Fn k3a_00568D40 = GAME_MEMBER(MultiSessionBrowserScreen_GetSelectedXuid); extern "C" void k3_00568D40(x32::Cpu& c) { k3a_00568D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00568CB0 = GAME_STDCALL(MultiSessionBrowserScreen_BackFromResults); extern "C" void k3_00568CB0(x32::Cpu& c) { k3a_00568CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00568DF0 = GAME_MEMBER(MultiSessionBrowserScreen_SelectToggle); extern "C" void k3_00568DF0(x32::Cpu& c) { k3a_00568DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056A870 = GAME_MEMBER(SessionRecord_LessBySortKey); extern "C" void k3_0056A870(x32::Cpu& c) { k3a_0056A870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056AA70 = GAME_MEMBER(MultiSessionBrowserScreen_FocusList); extern "C" void k3_0056AA70(x32::Cpu& c) { k3a_0056AA70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056AAD0 = GAME_MEMBER(MultiSessionBrowserScreen_ReturnToList); extern "C" void k3_0056AAD0(x32::Cpu& c) { k3a_0056AAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056AC40 = GAME_MEMBER(function_56AC40); extern "C" void k3_0056AC40(x32::Cpu& c) { k3a_0056AC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056B610 = GAME_MEMBER(MultiSessionBrowserScreen_MoveSelection); extern "C" void k3_0056B610(x32::Cpu& c) { k3a_0056B610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00568CE0 = GAME_MEMBER(SessionSearchResult_CopyConstruct); extern "C" void k3_00568CE0(x32::Cpu& c) { k3a_00568CE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
