// xmenu549590_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu549590_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu549590 {
namespace {
// 549590
void MainMenuCommandOwner_ListenerNoOp1C() {

}

// 54A970
bool MainMenuCommandOwner_Virtual04False() {
    return false;
}

// 54ABF0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_54ABF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x54A990u, 0x54ABF8u);  // MainMenuCommandOwner_Destruct_0054a990
    if ((part<u8>(arg1, 0) & 1) == 0) goto at54AC08;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x54AC05u);  // _free
at54AC08:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 54D440
PointerSlot* PointerSlot_ConstructNull(PointerSlot* self) {
    self->field_0 = 0;
    return self;
}

// 54D670
bool HudHintsScreen_Virtual04True() {
    return true;
}

// 54E370
s32 HudHintsScreen_CollectChildren(HudHintsScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->page);
}

// 54ED10
s32 function_54ED10(Object_3* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_8 - value_4;
    const s32 value2 = value / 28;
    return value2;
}

// 54EFA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_54EFA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x54EC90u, 0x54EFA8u);  // HudIdleCameraScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at54EFB8;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x54EFB5u);  // _free
at54EFB8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 551B90
void ControlBindingScreen_Exit() {

}

// 551BB0
void ControlBindingScreen_ListenerNoOp1C() {

}

// 554600
void GuiRect_DrawOutline(GuiRect* self, Object_5* object, s32 arg1) {
    Color color2{};
    color2.field_0 = arg1;
    const s32 value_0 = color2.field_0;
    auto* object_8 = g_F8D394.get();
    Object_7 local{};
    local.field_0 = object->field_0 - 0.5f;
    local.field_4 = object->field_4 - 0.5f;
    local.field_8 = self->rect - 0.5f;
    local.field_C = self->y - 0.5f;
    auto* convertFloatRgbaToArgb = exe::Color_ConvertFloatRgbaToArgb(&color2, value_0);
    Color color{};
    auto* convertFloatRgbaToArgb2 = exe::Color_ConvertFloatRgbaToArgb(&color, value_0);
    callVirtual(object_8, 48, {&local.field_8, &local, *convertFloatRgbaToArgb2, *convertFloatRgbaToArgb});
}

// 5610D0
void LeaderboardsScreen_OnListboxActivateNoOp(u32, u32) {

}

// 5635D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_5635D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x563440u, 0x5635D8u);  // LeaderboardsScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5635E8;
    word8 = esi;
    enter(c, entry - 8, 0xBF65ACu, 0x5635E5u);  // _free
at5635E8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 565FA0
s32 HudLimboScreen_CollectChildren(HudLimboScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->page);
}

// 5662D0
void function_5662D0(u32, u32) {

}

// 568380
SessionSearchResult* CG_scalar_deleting_dtor(SessionSearchResult* self, u32 arg1) {
    self->sessionId04 = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 568F00
bool function_568F00(Object_11* self, Object_12* object) {
    return self->field_4 != object->field_4;
}

// 569E40
float Math_RemapLinear(Math* self, float* to, float* to2, float* to3, float* to4) {
    const float x_0 = self->field_0;
    const float to32 = *to3;
    const float x = to32 + (*to4 - to32) * (*to2 - x_0) / (*to - x_0);
    return x;
}

// 569FF0
u32 function_569FF0(Object_14* self) {
    const u32 value_4 = self->field_4;
    if (value_4 < self->field_0->field_8) return value_4;
    return self->field_4;
}

// 56AB80
Object_17* function_56AB80(Object_16* self, Object_17* object) {
    const s32 value_4 = self->field_4;
    object->field_0.address = 0;
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 56AC70
Object_19* function_56AC70(Object_18* self, Object_19* object) {
    const s32 value_4 = self->field_4;
    object->field_0.address = 0;
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 56ACA0
Object_21* function_56ACA0(Object_20* self, Object_21* object) {
    const s32 value_8 = self->field_8;
    object->field_0.address = 0;
    object->field_0.address = addressOf(self);
    object->field_4 = value_8;
    return object;
}

// 56B930
Object_23* function_56B930(Object_22* self, Object_23* object, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_24 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_24 local2{};
    Object_24* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 56BCD0
// to polish: 5 places without a name
s32 STL_WString_EraseRange(Object_26* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const u32 value_18 = self->field_18;
    auto* object = value_18 < 8u ? &self->field_4 : pointer<Object_27>(at<s32>(&self->field_4, 0));
    if (object) {
        auto* object2 = &self->field_4;
        auto* object3 = value_18 < 8u ? object2 : pointer<Object_27>(at<s32>(object2, 0));
        if (object3 <= object && value_18 >= 8u) object2 = pointer<Object_27>(at<s32>(object2, 0));
    }
    const s32 value = arg3 != 0 ? arg3 - s32(addressOf(object)) >> 1 : 0;
    if (arg5 != 0) arg5 = arg5 - arg3 >> 1;
    exe::STL_WString_Erase(self, value, arg5);
    auto* object4 = self->field_18 < 8u ? &self->field_4 : pointer<Object_27>(at<s32>(&self->field_4, 0));
    exe::function_569F30(arg1, object4 + value, self);
    return arg1;
}

// 56F280
// to polish: 6 places without a name
void STL_WString_Clear(Object_28* self) {
    const u32 value_18 = self->field_18;
    auto* object = &self->field_4;
    auto* object2 = value_18 < 8u ? object : pointer<Object_29>(at<s32>(object, 0));
    const s32 value = self->field_14 * 2;
    void* p = as<void>(&object2->items_0[value]);
    if (p) auto* object3 = value_18 < 8u ? object : pointer<Object_29>(at<s32>(object, 0));
    const u32 value_182 = self->field_18;
    auto* object4 = value_182 < 8u ? object : pointer<Object_29>(at<s32>(object, 0));
    if (object4) {
        auto* object5 = value_182 < 8u ? object : pointer<Object_29>(at<s32>(object, 0));
        if (object5 <= object4 && value_182 >= 8u) object = pointer<Object_29>(at<s32>(object, 0));
    }
    u32 local[2]{};
    exe::STL_WString_EraseRange(self, local, self, object4, self, p);
}

x32::Rep rows[] = {
    {0x549590, "lanec_menu", "MainMenuCommandOwner_ListenerNoOp1C", GAME_STDCALL(MainMenuCommandOwner_ListenerNoOp1C)},
    {0x54A970, "lanec_menu", "MainMenuCommandOwner_Virtual04False", GAME_STDCALL(MainMenuCommandOwner_Virtual04False)},
    {0x54ABF0, "lanec_menu", "sub_54ABF0", enter_54ABF0},
    {0x54D440, "lanec_menu", "PointerSlot_ConstructNull", GAME_MEMBER(PointerSlot_ConstructNull)},
    {0x54D670, "lanec_menu", "HudHintsScreen_Virtual04True", GAME_STDCALL(HudHintsScreen_Virtual04True)},
    {0x54E370, "lanec_menu", "HudHintsScreen_CollectChildren", GAME_MEMBER(HudHintsScreen_CollectChildren)},
    {0x54ED10, "lanec_menu", "function_54ED10", GAME_MEMBER(function_54ED10)},
    {0x54EFA0, "lanec_menu", "sub_54EFA0", enter_54EFA0},
    {0x551B90, "lanec_menu", "ControlBindingScreen_Exit", GAME_STDCALL(ControlBindingScreen_Exit)},
    {0x551BB0, "lanec_menu", "ControlBindingScreen_ListenerNoOp1C", GAME_STDCALL(ControlBindingScreen_ListenerNoOp1C)},
    {0x554600, "lanec_menu", "GuiRect_DrawOutline", GAME_REGISTERS(GuiRect_DrawOutline)},
    {0x5610D0, "lanec_menu", "LeaderboardsScreen_OnListboxActivateNoOp", GAME_STDCALL(LeaderboardsScreen_OnListboxActivateNoOp)},
    {0x5635D0, "lanec_menu", "sub_5635D0", enter_5635D0},
    {0x565FA0, "lanec_menu", "HudLimboScreen_CollectChildren", GAME_MEMBER(HudLimboScreen_CollectChildren)},
    {0x5662D0, "lanec_menu", "function_5662D0", GAME_STDCALL(function_5662D0)},
    {0x568380, "lanec_menu", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {0x568F00, "lanec_menu", "function_568F00", GAME_MEMBER(function_568F00)},
    {0x569E40, "lanec_menu", "Math_RemapLinear", GAME_REGISTERS(Math_RemapLinear)},
    {0x569FF0, "lanec_menu", "function_569FF0", GAME_MEMBER(function_569FF0)},
    {0x56AB80, "lanec_menu", "function_56AB80", GAME_MEMBER(function_56AB80)},
    {0x56AC70, "lanec_menu", "function_56AC70", GAME_MEMBER(function_56AC70)},
    {0x56ACA0, "lanec_menu", "function_56ACA0", GAME_MEMBER(function_56ACA0)},
    {0x56B930, "lanec_menu", "function_56B930", GAME_MEMBER(function_56B930)},
    {0x56BCD0, "lanec_menu", "STL_WString_EraseRange", GAME_MEMBER(STL_WString_EraseRange)},
    {0x56F280, "lanec_menu", "STL_WString_Clear", GAME_MEMBER(STL_WString_Clear)},
};
const bool installed = install(rows);
}  // namespace
}
