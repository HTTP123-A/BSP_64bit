// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h5f3b50_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5f3b50 {
namespace {
// 5F3B50
// to polish: 28 places without a name
void OptionsScreen_BuildContentPage(OptionsScreen* self, s32 extra) {
    exe::GuiListbox_SetListener(self->listB, 0);
    exe::GuiListbox_ClearRows(self->listB);
    exe::GuiListbox_SetListener(self->list, 0);
    exe::GuiListbox_ClearRows(self->list);
    g_E19650 = 7;
    exe::MainMenuCommandOwner_SetHelpVariant(g_E1930C, 1);
    struct { String part; u8 rest[52]; } string_{};
    String& string = string_.part;
    advance(&string, 8)->construct(pointer<char>(kText_FE_opt_title_dlc));
    exe::FrontEndFrame_SetTitle(advance(&string, 8), extra);
    advance(&string, 8)->destroy();
    const s32 value_8 = g_F8A304->field_8;
    at<s32>(&string, 8) = 0;
    if (value_8 > 0) {
        string.length = 0;
        s32 value_82{};
        s32 value{};
        do {
            auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_9C, 0);
            advance(&string, 16)->construct(pointer<char>(kText_arrow_left_Icon));
            exe::GuiWidget_SetListenerFields(exe::GuiWidget_FindChildByName(cloneSubtree, advance(&string, 16), 1), &self->widgetListener, 0);
            advance(&string, 16)->destroy();
            advance(&string, 24)->construct(pointer<char>(kText_arrow_right_Icon));
            exe::GuiWidget_SetListenerFields(exe::GuiWidget_FindChildByName(cloneSubtree, advance(&string, 24), 1), &self->widgetListener, 0);
            advance(&string, 24)->destroy();
            advance(&string, 32)->construct(pointer<char>(kText_main_Text));
            const s32 value2 = addressOf(advance(g_F8A304->field_4.get(), string.length));
            exe::GuiText_SetEllipsizedSource(exe::GuiWidget_FindChildByName(cloneSubtree, advance(&string, 32), 1), -1, value2, -1.0f, 1);
            advance(&string, 32)->destroy();
            if (g_E188A8->field_61F != 0) cloneSubtree->field_77 = 1;
            exe::GuiListbox_InsertRow(self->list, cloneSubtree, 0, 0);
            if (g_F8A304->field_4->items_12[string.length] != 0) {
                cloneSubtree->field_77 = 1;
                advance(&string, 40)->construct(pointer<char>(kText_arrow_left_Icon));
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree, advance(&string, 40), 1), 13 /* SetVisible */, {0});
                advance(&string, 40)->destroy();
                advance(&string, 48)->construct(pointer<char>(kText_arrow_right_Icon));
                callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree, advance(&string, 48), 1), 13 /* SetVisible */, {0});
                advance(&string, 48)->destroy();
            }
            string.length += 24;
            value = at<s32>(&string, 8) + 1;
            value_82 = g_F8A304->field_8;
            at<s32>(&string, 8) = value;
        } while (value < value_82);
    }
    auto* object = &self->listListener;
    exe::GuiListbox_SetListener(self->list, object);
    callVirtual(self->list.get(), 13 /* SetVisible */, {1});
    exe::GuiListbox_Clear(self->listB);
    callVirtual(self->list.get(), 24 /* SetActive */, {1});
    exe::GuiListbox_SelectIndexSilently(self->list, 0);
    auto* list = self->list.get();
    list->field_12C = 0.003125f;
    list->field_130 = 0.0027777778f;
    list->field_134 = 0.0f;
    exe::OptionsScreen_RefreshHelpLine();
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string);
    string.destroy();
    callVirtual(self->field_254.get(), 13, {1});
    callVirtual(self->field_254.get(), 33, {g_E188A8->field_61F != 0});
    callVirtual(self->field_258.get(), 13, {g_E188A8->field_61F});
    auto* list2 = self->list.get();
    auto* secondPair = list2->secondPair.get();
    checked::checkIteratorOwner(at<u32>(list2, 264), addressOf(advance(list2, 252)));
    s32 value3 = 0;
    if (list2->field_10C.get() != secondPair) {
        checked::checkIteratorNode(at<u32>(list2, 264), list2->field_10C.address);
        value3 = list2->field_10C->field_8;
    }
    callVirtual(object, 2, {value3, self->list});
    if (self->field_251 == 0) {
        self->field_250 = 0;
    }
    else {
        self->field_251 = 0;
    }
    exe::OptionsScreen_RefreshContentRows(self);
}

// ---- functions whose arguments come in registers
void enter_5F3B50(Cpu& c) { enterPrivate(c, 0, [&] { return OptionsScreen_BuildContentPage(incoming<OptionsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_OptionsScreen_BuildContentPage), "auto_menu", "OptionsScreen_BuildContentPage", enter_5F3B50},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005F3B50 = &::game::h5f3b50::enter_5F3B50; extern "C" void k3_005F3B50(x32::Cpu& c) { k3a_005F3B50(c); }   // K3 direct target (batch 6: adapter of this module)
