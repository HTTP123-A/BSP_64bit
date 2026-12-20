// xmenua9ba90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenua9ba90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenua9ba90e {
namespace {
// A9BA90
void GuiListbox_ApplyRowState(s32 arg1, Object_1* object, s32 arg3) {
    checked::checkIteratorNode(arg1, addressOf(object));
    auto* child_8 = object->field_8.get();
    if (callVirtual<s32>(child_8, 23) != 2) {
        exe::GuiListbox_ApplyWidgetState(child_8, arg3);
        return;
    }
    auto* object2 = &child_8->field_64;
    auto* child_0 = child_8->field_64.field_4->field_0.get();
    for (;;) {
        auto* child_4 = object2->field_4.get();
        checked::checkIterator(addressOf(object2) == addressOf(object2));
        if (child_0 == child_4) return;
        checked::checkIterator(addressOf(child_0) != at<u32>(object2, 4));
        exe::GuiListbox_ApplyWidgetState(child_0->field_8, arg3);
        checked::checkIterator(addressOf(child_0) != at<u32>(object2, 4));
        child_0 = child_0->field_0.get();
    }
}

// A9BB70
bool GuiListbox_LayoutItem(GuiListbox* self, GuiWidget* row, s32 flag) {
    Object_8 local{};
    if (callVirtual<s32>(row, 23 /* GetTypeId */) == 3) {
        if (u8(flag) != 0) {
            row->field_1F0 = 0;
            const float x = part<float>(self->items, 40);
            if (x != 0.0f) {
                auto* size = exe::GuiWidget_GetSize(row);
                const float x_4 = size->field_4;
                local.field_0 = x;
                local.field_4 = x_4;
                callVirtual(row, 22 /* SetSize */, {&local});
                if (row->secondPair == 0) {
                    row->hitOffset = -0.009375f;
                    row->field_34 = 0.0f;
                }
            }
        }
    }
    else {
        auto* object = &row->children;
        auto* child_0 = row->children.field_4->field_0.get();
        GuiWidget* guiWidget_8{};
        for (;;) {
            auto* child_4 = object->field_4.get();
            checked::checkIterator(addressOf(object) == addressOf(object));
            if (child_0 == child_4) return false;
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            guiWidget_8 = child_0->guiWidget_8.get();
            if (callVirtual<s32>(guiWidget_8, 23 /* GetTypeId */) == 3) break;
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            child_0 = child_0->field_0.get();
        }
        if (u8(flag) != 0) {
            guiWidget_8->field_1F0 = 0;
            const float x2 = part<float>(self->items, 40);
            if (x2 != 0.0f) {
                auto* size2 = exe::GuiWidget_GetSize(guiWidget_8);
                const float x_42 = size2->field_4;
                local.field_0 = x2;
                local.field_4 = x_42;
                callVirtual(guiWidget_8, 22 /* SetSize */, {&local});
                if (guiWidget_8->secondPair == 0) {
                    guiWidget_8->hitOffset = -0.009375f;
                    guiWidget_8->field_34 = 0.0f;
                }
            }
        }
    }
    return true;
}

// A9BEC0
// to polish: 3 places without a name
void GuiListbox_ClearRows(GuiListbox* self) {
    const s32 value = part<s32>(self->items, 24);
    part<s32>(self->items, 24) = 0;
    Object_11* child_0 = pointer<Object_11>(at<s32>(pointer<u8>(part<s32>(self->items, 4)), 0));
    auto* guiWidget = as<GuiWidget>(self->items);
    for (;;) {
        auto* head = guiWidget->head.get();
        checked::checkIterator(addressOf(guiWidget) == addressOf(guiWidget));
        if (child_0 == head) break;
        checked::checkIterator(addressOf(child_0) != at<u32>(guiWidget, 4));
        auto* guiWidget_8 = child_0->guiWidget_8.get();
        if (guiWidget_8) callVirtual(guiWidget_8, 1 /* Provisional */, {1});
        checked::checkIterator(addressOf(child_0) != at<u32>(guiWidget, 4));
        child_0 = child_0->field_0.get();
    }
    auto* head2 = guiWidget->head.get();
    auto* child_02 = head2->field_0.get();
    head2->field_0.address = addressOf(head2);
    auto* head3 = guiWidget->head.get();
    head3->field_4.address = addressOf(head3);
    guiWidget->size = 0;
    if (child_02 != guiWidget->head.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == guiWidget->head.get()) break;
            child_02 = child_03;
        }
    }
    part<s32>(self->items, 16) = guiWidget->head.address;
    part<s32>(self->items, 24) = value;
    part<s32>(self->items, 12) = addressOf(guiWidget);
    part<s32>(self->items, 20) = 0;
    callVirtual(self, 32 /* RefreshSelection */, {0});
}

// A9C0A0
// to polish: 2 places without a name
void GuiListbox_LayoutRows(GuiListbox* self) {
    if (s32(self->items[32]) == 0) {
        auto* guiWidget = as<GuiWidget>(self->items);
        Object_11* child_0 = pointer<Object_11>(at<s32>(pointer<u8>(part<s32>(self->items, 4)), 0));
        float x = 0.0f;
        for (;;) {
            auto* head = guiWidget->head.get();
            checked::checkIterator(addressOf(guiWidget) == addressOf(guiWidget));
            if (child_0 == head) break;
            float x2{};
            if (s32(self->items[35]) == 0) {
                checked::checkIterator(addressOf(child_0) != at<u32>(guiWidget, 4));
                exe::GuiWidget_SetLocalXYAndBounds(child_0->guiWidget_8, 0, x);
                checked::checkIterator(addressOf(child_0) != at<u32>(guiWidget, 4));
                auto* size = exe::GuiWidget_GetSize(child_0->guiWidget_8);
                x2 = size->field_4 + part<float>(self->items, 64);
            }
            else {
                checked::checkIterator(addressOf(child_0) != at<u32>(guiWidget, 4));
                exe::GuiWidget_SetLocalXYAndBounds(child_0->guiWidget_8, x, 0);
                checked::checkIterator(addressOf(child_0) != at<u32>(guiWidget, 4));
                x2 = child_0->guiWidget_8->field_114 / 9.6e+02f + 0.02f;
            }
            x = x2 + x;
            checked::checkIterator(addressOf(child_0) != at<u32>(guiWidget, 4));
            child_0 = child_0->field_0.get();
        }
        if (s32(self->items[33]) != 0) {
            auto* child_02 = guiWidget->head->field_0.get();
            float x3 = -x * 0.5f;
            for (;;) {
                auto* head2 = guiWidget->head.get();
                checked::checkIterator(addressOf(guiWidget) == addressOf(guiWidget));
                if (child_02 == head2) break;
                checked::checkIterator(addressOf(child_02) != at<u32>(guiWidget, 4));
                exe::GuiWidget_SetLocalY(child_02->guiWidget_8, x3);
                checked::checkIterator(addressOf(child_02) != at<u32>(guiWidget, 4));
                auto* size2 = exe::GuiWidget_GetSize(child_02->guiWidget_8);
                x3 = size2->field_4 + part<float>(self->items, 64) + x3;
                checked::checkIterator(addressOf(child_02) != at<u32>(guiWidget, 4));
                child_02 = child_02->field_0.get();
            }
        }
    }
}

// A9CF30
// to polish: 3 places without a name
void GuiListbox_ResetHighlight(GuiListbox* self, s32 arg1, s32 arg2) {
    part<float>(self->items, 40) = 0.0f;
    if (u8(arg1) == 0) return;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    auto* selectHighlightWidget = exe::GuiManager_SelectHighlightWidget(orCreate, part<s32>(self->items, 28));
    Object_11* child_0 = pointer<Object_11>(at<s32>(pointer<u8>(part<s32>(self->items, 4)), 0));
    auto* guiWidget = as<GuiWidget>(self->items);
    for (;;) {
        auto* head = guiWidget->head.get();
        checked::checkIteratorOwner(addressOf(guiWidget), addressOf(guiWidget));
        if (child_0 == head) {
            exe::GuiListbox_SetField124(self, part<s32>(self->items, 40), arg2);
            return;
        }
        checked::checkIteratorNode(addressOf(guiWidget), addressOf(child_0));
        exe::GuiWidget_FitRelativeToSource(child_0->guiWidget_8, selectHighlightWidget, 0);
        auto* size = exe::GuiWidget_GetSize(selectHighlightWidget);
        if (size->field_0 > part<float>(self->items, 40)) {
            auto* size2 = exe::GuiWidget_GetSize(selectHighlightWidget);
            part<float>(self->items, 40) = size2->field_0;
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(guiWidget, 4));
        child_0 = child_0->field_0.get();
    }
}

// A9D360
// to polish: 3 places without a name
void GuiListbox_ScrollToItem(GuiListbox* self, s32 arg1, float x2, s32 arg3) {
    if (s32(self->items[33]) == 0 && u8(arg3) == 0) {
        exe::GuiListbox_ScrollBy(self, part<s32>(self->items, 8) - arg1);
        return;
    }
    if (!(x2 > 0.001f)) {
        Object_11* object = pointer<Object_11>(part<s32>(self->items, 4));
        auto* child_0 = object->field_0.get();
        checked::checkIterator(child_0 != object);
        auto* size = exe::GuiWidget_GetSize(child_0->guiWidget_8);
        x2 = size->field_4 * 0.25f;
    }
    Object_11* child_02 = pointer<Object_11>(at<s32>(pointer<u8>(part<s32>(self->items, 4)), 0));
    auto* guiWidget = as<GuiWidget>(self->items);
    s32 value = 0;
    for (;;) {
        auto* head = guiWidget->head.get();
        checked::checkIteratorOwner(addressOf(guiWidget), addressOf(guiWidget));
        if (child_02 == head) return;
        checked::checkIteratorNode(addressOf(guiWidget), addressOf(child_02));
        auto* guiWidget_8 = child_02->guiWidget_8.get();
        const float x = value >= arg1 ? x2 : -0.0f - x2;
        auto* localPosition = exe::GuiWidget_GetLocalPosition(guiWidget_8);
        exe::GuiWidget_SetLocalY(guiWidget_8, localPosition->field_4 + x);
        checked::checkIterator(addressOf(child_02) != at<u32>(guiWidget, 4));
        child_02 = child_02->field_0.get();
        ++value;
    }
}

// A9D6C0
Object_14* function_A9D6C0(GuiWidget* self, Object_14* object, s32 arg2, Object_11* object2, Object_15* object3) {
    auto* listAllocateNode = exe::GuiWidget_ListAllocateNode(object2, object2->field_4, object3);
    exe::STL_xlen_throw(self, 1);
    object2->field_4.address = addressOf(listAllocateNode);
    listAllocateNode->field_4->field_0.address = addressOf(listAllocateNode);
    checked::checkIterator(arg2 != 0);
    auto* child_4 = object2->field_4.get();
    checked::checkIterator(addressOf(child_4) != at<u32>(arg2, 4));
    object->field_4.address = addressOf(child_4);
    object->field_0 = arg2;
    return object;
}

// A9D750
void GuiListbox_InsertRow(GuiListbox* self, Object_16* row, Object_17* where, s32 after) {
    Object_15& local2 = argumentObject<Object_15>(1);
    auto* child_0 = local2.field_0.get();
    callVirtual(child_0, 13, {1});
    auto* child_4 = local2.field_4.get();
    Object_17 local{};
    GuiWidget* guiWidget{};
    if (!child_4) {
        exe::GuiWidget_AttachChild(self, child_0, child_4);
        Object_11* object = pointer<Object_11>(part<s32>(self->items, 4));
        guiWidget = as<GuiWidget>(self->items);
        auto* listAllocateNode = exe::GuiWidget_ListAllocateNode(object, object->field_4, &local2);
        exe::STL_xlen_throw(guiWidget, 1);
        object->field_4.address = addressOf(listAllocateNode);
        listAllocateNode->field_4->field_0.address = addressOf(listAllocateNode);
    }
    else {
        s32 value_0 = child_4->field_0;
        auto* child_42 = child_4->field_4.get();
        local.field_0 = value_0;
        local.field_4.address = addressOf(child_42);
        if (local2.field_8 != 0) {
            checked::checkIteratorNode(value_0, addressOf(child_42));
            local.field_4.address = local.field_4->field_0.address;
        }
        exe::GuiWidget_AttachChild(self, child_0, &local);
        guiWidget = as<GuiWidget>(self->items);
        exe::function_A9D6C0(guiWidget, &local.field_8, local.field_0, local.field_4, &local2);
    }
    if (part<s32>(self->items, 8) == 1) {
        auto* head = guiWidget->head.get();
        auto* child_02 = head->field_0.get();
        checked::checkIterator(child_02 != head);
        auto* head2 = guiWidget->head.get();
        if (child_02->guiWidget_8->field_77 == 0) head2 = head2->field_0.get();
        part<s32>(self->items, 16) = addressOf(head2);
        part<s32>(self->items, 12) = addressOf(guiWidget);
        callVirtual(self, 32 /* RefreshSelection */, {0});
    }
    callVirtual(self, 31 /* LayoutRows */);
}

// A9D9D0
void PointerList_AssignRange(PointerList* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::STL_List_InsertRange(self, self, self->field_4->field_0, arg1, arg2, arg3, arg4, arg3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::guiListbox::applyRowState), "auto_menu", "GuiListbox_ApplyRowState", GAME_STDCALL(GuiListbox_ApplyRowState)},
    {EXE_ROW(fn::guiListbox::layoutItem), "auto_menu", "GuiListbox_LayoutItem", GAME_MEMBER(GuiListbox_LayoutItem)},
    {EXE_ROW(fn::hud::BSP_GuiListbox_ClearRows), "auto_menu", "GuiListbox_ClearRows", GAME_MEMBER(GuiListbox_ClearRows)},
    {EXE_ROW(fn::menu::GuiListbox_LayoutRows), "auto_menu", "GuiListbox_LayoutRows", GAME_MEMBER(GuiListbox_LayoutRows)},
    {EXE_ROW(fn::render::BSP_GuiListbox_ResetHighlight), "auto_menu", "GuiListbox_ResetHighlight", GAME_MEMBER(GuiListbox_ResetHighlight)},
    {EXE_ROW(fn::hud::BSP_GuiListbox_ScrollToItem), "auto_menu", "GuiListbox_ScrollToItem", GAME_MEMBER(GuiListbox_ScrollToItem)},
    {EXE_ROW(fn::menu::fn_A9D6C0), "auto_menu", "function_A9D6C0", GAME_MEMBER(function_A9D6C0)},
    {EXE_ROW(fn::guiListbox::insertRow), "auto_menu", "GuiListbox_InsertRow", GAME_MEMBER(GuiListbox_InsertRow)},
    {EXE_ROW(fn::menu::PointerList_AssignRange), "auto_menu", "PointerList_AssignRange", GAME_MEMBER(PointerList_AssignRange)},
};
extern "C" const x32::Fn k3a_00A9CF30 = GAME_MEMBER(GuiListbox_ResetHighlight); extern "C" void k3_00A9CF30(x32::Cpu& c) { k3a_00A9CF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9BA90 = GAME_STDCALL(GuiListbox_ApplyRowState); extern "C" void k3_00A9BA90(x32::Cpu& c) { k3a_00A9BA90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9BB70 = GAME_MEMBER(GuiListbox_LayoutItem); extern "C" void k3_00A9BB70(x32::Cpu& c) { k3a_00A9BB70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9BEC0 = GAME_MEMBER(GuiListbox_ClearRows); extern "C" void k3_00A9BEC0(x32::Cpu& c) { k3a_00A9BEC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9D360 = GAME_MEMBER(GuiListbox_ScrollToItem); extern "C" void k3_00A9D360(x32::Cpu& c) { k3a_00A9D360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9D6C0 = GAME_MEMBER(function_A9D6C0); extern "C" void k3_00A9D6C0(x32::Cpu& c) { k3a_00A9D6C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9D750 = GAME_MEMBER(GuiListbox_InsertRow); extern "C" void k3_00A9D750(x32::Cpu& c) { k3a_00A9D750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
