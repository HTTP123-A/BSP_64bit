// xmenu549590_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu549590_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    enter(c, entry - 4, game::exe::fn::hud::BSP_MainMenuCommandOwner_Destruct_0054a990, game::exe::fn::shared::fn_54ABF0 + 0x8);  // MainMenuCommandOwner_Destruct_0054a990
    if ((part<u8>(arg1, 0) & 1) == 0) goto at54AC08;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_54ABF0 + 0x15);  // _free
at54AC08:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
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
    enter(c, entry - 4, game::exe::fn::camera::BSP_HudIdleCameraScreen_Destruct, game::exe::fn::shared::fn_54EFA0 + 0x8);  // HudIdleCameraScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at54EFB8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_54EFA0 + 0x15);  // _free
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
    enter(c, entry - 4, game::exe::fn::other::BSP_LeaderboardsScreen_Destruct, game::exe::fn::shared::fn_5635D0 + 0x8);  // LeaderboardsScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at5635E8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_5635D0 + 0x15);  // _free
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
    const u32 owner = at<u32>(self, 0);
    checked::checkIterator(owner && owner == at<u32>(object, 0));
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
    checked::checkIterator(self->field_0.address != 0);
    const u32 value_4 = self->field_4;
    checked::checkIterator(value_4 < self->field_0->field_8);
    return value_4;
}

// 56AB80
Object_17* function_56AB80(Object_16* self, Object_17* object) {
    const s32 value_4 = self->field_4;
    const u32 value_8 = at<u32>(self, 8);
    object->field_0.address = 0;
    checked::checkIteratorRange(value_4, value_8);
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 56AC70
Object_19* function_56AC70(Object_18* self, Object_19* object) {
    const s32 value_4 = self->field_4;
    const u32 value_8 = at<u32>(self, 8);
    object->field_0.address = 0;
    checked::checkIteratorRange(value_4, value_8);
    object->field_0.address = addressOf(self);
    object->field_4 = value_4;
    return object;
}

// 56ACA0
Object_21* function_56ACA0(Object_20* self, Object_21* object) {
    const s32 value_8 = self->field_8;
    const u32 value_4 = at<u32>(self, 4);
    object->field_0.address = 0;
    checked::checkIteratorRange(value_4, value_8);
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
    const auto data = [&] { return value_18 < 8u ? addressOf(&self->field_4) : at<u32>(self, 4); };
    checked::checkIterator(object && data() <= addressOf(object) && addressOf(object) <= data() + at<u32>(self, 0x14) * 2);
    if (arg3 != 0 && arg2 != -2) checked::checkIteratorOwner(arg2, addressOf(self));
    const s32 value = arg3 != 0 ? arg3 - s32(addressOf(object)) >> 1 : 0;
    if (arg5 != 0 && arg4 != -2) checked::checkIteratorOwner(arg4, arg2);
    if (arg5 != 0) arg5 = arg5 - arg3 >> 1;
    exe::STL_WString_Erase(self, value, arg5);
    auto* object4 = self->field_18 < 8u ? &self->field_4 : pointer<Object_27>(at<s32>(&self->field_4, 0));
    exe::function_569F30(arg1, advance(object4, s32(u32(value) * 2)), self);
    return arg1;
}

// 56F280
// to polish: 6 places without a name
void STL_WString_Clear(Object_28* self) {
    const u32 value_18 = self->field_18;
    auto* object = &self->field_4;
    auto* object2 = value_18 < 8u ? object : pointer<Object_29>(at<s32>(object, 0));
    const u32 value = u32(self->field_14) * 2;
    void* p = advance(object2, s32(value));
    const auto data = [&](u32 capacity) { return capacity < 8u ? addressOf(object) : at<u32>(object, 0); };
    checked::checkIterator(p && data(value_18) <= addressOf(p) && addressOf(p) <= data(value_18) + value);
    const u32 value_182 = self->field_18;
    auto* object4 = value_182 < 8u ? object : pointer<Object_29>(at<s32>(object, 0));
    checked::checkIterator(object4 && data(value_182) <= addressOf(object4) && addressOf(object4) <= data(value_182) + u32(self->field_14) * 2);
    u32 local[2]{};
    exe::STL_WString_EraseRange(self, local, self, object4, self, p);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MainMenuCommandOwner_ListenerNoOp1C), "lanec_menu", "MainMenuCommandOwner_ListenerNoOp1C", GAME_STDCALL(MainMenuCommandOwner_ListenerNoOp1C)},
    {EXE_ROW(fn::menu::MainMenuCommandOwner_Virtual04False), "lanec_menu", "MainMenuCommandOwner_Virtual04False", GAME_STDCALL(MainMenuCommandOwner_Virtual04False)},
    {s32(game::exe::fn::shared::fn_54ABF0), "lanec_menu", "sub_54ABF0", enter_54ABF0},
    {EXE_ROW(fn::menu::HudHintsScreen_Virtual04True), "lanec_menu", "HudHintsScreen_Virtual04True", GAME_STDCALL(HudHintsScreen_Virtual04True)},
    {EXE_ROW(fn::menu::HudHintsScreen_CollectChildren), "lanec_menu", "HudHintsScreen_CollectChildren", GAME_MEMBER(HudHintsScreen_CollectChildren)},
    {EXE_ROW(fn::camera_and_input::fn_54ED10), "lanec_menu", "function_54ED10", GAME_MEMBER(function_54ED10)},
    {s32(game::exe::fn::shared::fn_54EFA0), "lanec_menu", "sub_54EFA0", enter_54EFA0},
    {EXE_ROW(fn::menu::ControlBindingScreen_Exit), "lanec_menu", "ControlBindingScreen_Exit", GAME_STDCALL(ControlBindingScreen_Exit)},
    {EXE_ROW(fn::menu::ControlBindingScreen_ListenerNoOp1C), "lanec_menu", "ControlBindingScreen_ListenerNoOp1C", GAME_STDCALL(ControlBindingScreen_ListenerNoOp1C)},
    {EXE_ROW(fn::menu::GuiRect_DrawOutline), "lanec_menu", "GuiRect_DrawOutline", GAME_REGISTERS(GuiRect_DrawOutline)},
    {EXE_ROW(fn::menu::LeaderboardsScreen_OnListboxActivateNoOp), "lanec_menu", "LeaderboardsScreen_OnListboxActivateNoOp", GAME_STDCALL(LeaderboardsScreen_OnListboxActivateNoOp)},
    {s32(game::exe::fn::shared::fn_5635D0), "lanec_menu", "sub_5635D0", enter_5635D0},
    {EXE_ROW(fn::menu::HudLimboScreen_CollectChildren), "lanec_menu", "HudLimboScreen_CollectChildren", GAME_MEMBER(HudLimboScreen_CollectChildren)},
    {EXE_ROW(fn::menu::function_5662D0), "lanec_menu", "function_5662D0", GAME_STDCALL(function_5662D0)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_568380), "lanec_menu", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::network::fn_568F00), "lanec_menu", "function_568F00", GAME_MEMBER(function_568F00)},
    {EXE_ROW(fn::menu::Math_RemapLinear), "lanec_menu", "Math_RemapLinear", GAME_REGISTERS(Math_RemapLinear)},
    {EXE_ROW(fn::network::fn_569FF0), "lanec_menu", "function_569FF0", GAME_MEMBER(function_569FF0)},
    {EXE_ROW(fn::network::fn_56AB80), "lanec_menu", "function_56AB80", GAME_MEMBER(function_56AB80)},
    {EXE_ROW(fn::network::fn_56AC70), "lanec_menu", "function_56AC70", GAME_MEMBER(function_56AC70)},
    {EXE_ROW(fn::network::fn_56ACA0), "lanec_menu", "function_56ACA0", GAME_MEMBER(function_56ACA0)},
    {EXE_ROW(fn::network::fn_56B930), "lanec_menu", "function_56B930", GAME_MEMBER(function_56B930)},
    {EXE_ROW(fn::other::STL_WString_EraseRange_0056bcd0), "lanec_menu", "STL_WString_EraseRange", GAME_MEMBER(STL_WString_EraseRange)},
    {EXE_ROW(fn::other::STL_WString_Clear_0056f280), "lanec_menu", "STL_WString_Clear", GAME_MEMBER(STL_WString_Clear)},
};
extern "C" const x32::Fn k3a_0054ED10 = GAME_MEMBER(function_54ED10); extern "C" void k3_0054ED10(x32::Cpu& c) { k3a_0054ED10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00568F00 = GAME_MEMBER(function_568F00); extern "C" void k3_00568F00(x32::Cpu& c) { k3a_00568F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00569FF0 = GAME_MEMBER(function_569FF0); extern "C" void k3_00569FF0(x32::Cpu& c) { k3a_00569FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056AB80 = GAME_MEMBER(function_56AB80); extern "C" void k3_0056AB80(x32::Cpu& c) { k3a_0056AB80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056AC70 = GAME_MEMBER(function_56AC70); extern "C" void k3_0056AC70(x32::Cpu& c) { k3a_0056AC70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056ACA0 = GAME_MEMBER(function_56ACA0); extern "C" void k3_0056ACA0(x32::Cpu& c) { k3a_0056ACA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056B930 = GAME_MEMBER(function_56B930); extern "C" void k3_0056B930(x32::Cpu& c) { k3a_0056B930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056BCD0 = GAME_MEMBER(STL_WString_EraseRange); extern "C" void k3_0056BCD0(x32::Cpu& c) { k3a_0056BCD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0056F280 = GAME_MEMBER(STL_WString_Clear); extern "C" void k3_0056F280(x32::Cpu& c) { k3a_0056F280(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
