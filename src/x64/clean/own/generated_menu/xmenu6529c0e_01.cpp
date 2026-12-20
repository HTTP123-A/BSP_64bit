// xmenu6529c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu6529c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu6529c0e {
namespace {
// 6529C0
u8 function_6529C0(Object_1* self) {
    return self->field_66;
}

// 652A20
u8 function_652A20(Object_2* self) {
    return self->field_9;
}

// 652A30
u8 function_652A30(Object_3* self) {
    return self->field_8;
}

// 652A50
void function_652A50(Object_4* self, s32 arg1) {
    self->field_8 = u8(arg1);
}

// 652C80
s32 Hud_UnitIconFrame(Hud* self, Object_6* object, u32, u32, s32 arg4, Object_7* object2) {
    if (u8(arg4) == 0) {
        if (callVirtual<bool>(object, 6, {18})) return 14;
        if (callVirtual<bool>(object, 6, {19})) return 15;
        if (callVirtual<bool>(object, 6, {16})) return 17;
        if (callVirtual<bool>(object, 6, {17})) return 19;
        if (callVirtual<bool>(object, 6, {22}) || callVirtual<bool>(object, 6, {21})) return 16;
        if (callVirtual<bool>(object, 6, {14})) return 13;
        if (callVirtual<bool>(object, 6, {7})) return 4;
        if (callVirtual<bool>(object, 6, {13})) return (object->field_808 != 0 ? 9 : 0) + 12;
        if (callVirtual<bool>(object, 6, {10})) return (object->field_808 != 0) + 7;
        if (callVirtual<bool>(object, 6, {8})) return 5;
        if (callVirtual<bool>(object, 6, {11})) return 9;
        if (callVirtual<bool>(object, 6, {12})) return (object->field_81A != 0 ? -1 : 0) + 11;
        if (!callVirtual<bool>(object, 6, {9})) return 3;
        return (object->field_82C != 0 ? 16 : 0) + 6;
    }
    if (callVirtual<bool>(object2, 23, {24})) {
        if (callVirtual<s32>(object2, 93) == game::exe::var::ship::moveCommand) {
            const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
            if (effectiveGameMode != 4 && effectiveGameMode != 5 && effectiveGameMode != 6 && effectiveGameMode != 7) {
                at<u8>(self, self->field_68 + 108) = 1;
            }
            else {
                self->items_6C[0] = 1;
            }
            if (self->field_1DC == 0) return 33;
        }
        auto* child_35C = object2->field_35C.get();
        if (callVirtual<bool>(child_35C, 6, {18})) return 14;
        if (callVirtual<bool>(child_35C, 6, {19})) return 15;
        if (callVirtual<bool>(child_35C, 6, {16})) return 17;
        if (callVirtual<bool>(child_35C, 6, {17})) return 19;
        if (callVirtual<bool>(child_35C, 6, {22}) || callVirtual<bool>(child_35C, 6, {21})) return 16;
        if (callVirtual<bool>(child_35C, 6, {23})) return 15;
    }
    if (callVirtual<bool>(object2, 23, {14})) return 13;
    if (callVirtual<bool>(object2, 23, {7})) return 4;
    if (callVirtual<bool>(object2, 23, {13})) {
        const s32 value = (object2->field_538->field_808 != 0 ? 9 : 0) + 12;
        return value;
    }
    if (callVirtual<bool>(object2, 23, {10})) return (object2->field_538->field_808 != 0) + 7;
    if (callVirtual<bool>(object2, 23, {8})) return 5;
    if (callVirtual<bool>(object2, 23, {11})) return 9;
    if (callVirtual<bool>(object2, 23, {12})) return (object2->field_538->field_81A != 0 ? -1 : 0) + 11;
    if (!callVirtual<bool>(object2, 23, {9})) return 3;
    const s32 value2 = (object2->field_538->field_82C != 0 ? 16 : 0) + 6;
    return value2;
}

// 653470
s32 function_653470(Object_10* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 5;
    return 0;
}

// 653490
s32 function_653490(Object_11* self, s32 index) {
    checked::checkIterator(self->field_4 != 0 && u32(index) < u32(s32(at<u32>(self, 8) - u32(self->field_4)) >> 5));
    return s32(u32(index) * 32 + self->field_4);
}

// 6534E0
s32 function_6534E0(Object_12* self, s32 arg1) {
    checked::checkIndex<76>(self, arg1);
    return s32(u32(arg1) * 76 + self->field_4);
}

// 656250
s32 LockedRecord_ReadAt50(LockedRecord* self) {
    auto* child_C = self->field_C.get();
    if (child_C) {
        call(imported(kImport_EnterCriticalSection), 0, {child_C});
        ++child_C->field_18;
    }
    const s32 value_50 = self->field_50;
    if (child_C) {
        --child_C->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_C});
    }
    return value_50;
}

// 656440
s32 function_656440(Object_15* self) {
    const s32 value_794 = self->field_794;
    if (value_794 == 0) return value_794;
    const s32 value = (self->field_798 - value_794) / 76;
    return value;
}

// 6567D0
void HudSupportManagerScreen_LayoutWidget1C0(HudSupportManagerScreen* self) {
    callVirtual(self->guiWidget_1C0.get(), 13 /* SetVisible */, {1});
    auto* size = exe::GuiWidget_GetSize(self->guiWidget_1C0);
    auto* guiWidget_1C0 = self->guiWidget_1C0.get();
    struct { Object_17 part; u8 rest[4]; } local_{};
    Object_17& local = local_.part;
    local.field_18 = size->field_0;
    local.field_1C = size->field_4;
    auto* localPosition = exe::GuiWidget_GetLocalPosition(guiWidget_1C0);
    auto* guiWidget_1C02 = self->guiWidget_1C0.get();
    const float x = localPosition->x;
    local.field_C = guiWidget_1C02->pivot;
    local.field_0 = x;
    const float y = localPosition->y;
    local.field_10 = guiWidget_1C02->field_1C;
    local.field_4 = y;
    auto* guiWidget_1C8 = self->guiWidget_1C8.get();
    local.field_8 = localPosition->z;
    Vec3 place{};
    place.x = local.field_C * local.field_18;
    place.y = local.field_10 * local.field_1C;
    local.field_18 = local.field_0 - place.x;
    local.field_1C = local.field_4 - place.y;
    const float x_114 = guiWidget_1C8->field_114;
    Vec3 place2{};
    place2.x = local.field_18 - guiWidget_1C8->field_10C * 0.6f;
    place2.y = local.field_1C - 0.6f * x_114;
    place2.z = local.field_8 - 1.0f;
    exe::GuiWidget_GetSize(guiWidget_1C02);
    exe::GuiWidget_GetSize(self->guiWidget_1C0);
    exe::GuiWidget_SetLocalPositionAndBounds(self->guiWidget_1C8, &place2);
    auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_1C0);
    auto* guiWidget_1C82 = self->guiWidget_1C8.get();
    const float x_4 = size2->field_4;
    const float x_1142 = guiWidget_1C82->field_114;
    const float x_118 = guiWidget_1C82->field_118;
    auto* size3 = exe::GuiWidget_GetSize(self->guiWidget_1C0);
    auto* guiWidget_1C83 = self->guiWidget_1C8.get();
    const float x2 = guiWidget_1C83->field_10C * 0.6f + size3->field_0 + guiWidget_1C83->field_110 * 0.6f;
    local.field_0 = x2;
    local.field_4 = 0.6f * x_118 + x_1142 * 0.6f + x_4;
    callVirtual(guiWidget_1C83, 22 /* SetSize */, {&local});
    auto* guiWidget_1B0 = self->guiWidget_1B0.get();
    place.x = self->field_1B4 - 0.035f;
    place.y = self->field_1B8 - 0.025f;
    place.z = self->field_1BC + 0.0f;
    exe::GuiWidget_SetResolvedPosition(guiWidget_1B0, &place);
}

// 658620
s32 HudSupportManagerScreen_RecordIconFrame(HudSupportManagerScreen* self, Object_20* record) {
    const s32 value_2C = record->field_2C;
    if (value_2C == 5 && self->field_1DC == 0) return 32;
    auto* child_28 = record->field_28.get();
    if ((child_28 && (value_2C == 3 || value_2C == 4) && callVirtual<s32>(child_28, 93) == game::exe::var::ship::moveCommand && self->field_1DC == 0) || (record->field_2C == 1 && self->field_1DC == 0)) {
        return 33;
    }
    ++self->field_298;
    if (callVirtual<bool>(record->field_4.get(), 6, {18})) return 14;
    if (callVirtual<bool>(record->field_4.get(), 6, {19}) || callVirtual<bool>(record->field_4.get(), 6, {23})) return 15;
    if (!callVirtual<bool>(record->field_4.get(), 6, {16})) return (callVirtual<bool>(record->field_4.get(), 6, {17}) ? 2 : 0) + 17;
    return 17;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_6529C0), "auto_menu", "function_6529C0", GAME_MEMBER(function_6529C0)},
    {EXE_ROW(fn::menu::fn_652A20), "auto_menu", "function_652A20", GAME_MEMBER(function_652A20)},
    {EXE_ROW(fn::menu::fn_652A30), "auto_menu", "function_652A30", GAME_MEMBER(function_652A30)},
    {EXE_ROW(fn::menu::fn_652A50), "auto_menu", "function_652A50", GAME_MEMBER(function_652A50)},
    {EXE_ROW(fn::hud::BSP_Hud_UnitIconFrame_00652C80), "auto_menu", "Hud_UnitIconFrame", GAME_MEMBER(Hud_UnitIconFrame)},
    {EXE_ROW(fn::menu::function_653470), "auto_menu", "function_653470", GAME_MEMBER(function_653470)},
    {EXE_ROW(fn::menu::fn_653490), "auto_menu", "function_653490", GAME_MEMBER(function_653490)},
    {EXE_ROW(fn::menu::fn_6534E0), "auto_menu", "function_6534E0", GAME_MEMBER(function_6534E0)},
    {EXE_ROW(fn::other::BSP_LockedRecord_ReadAt50), "auto_menu", "LockedRecord_ReadAt50", GAME_MEMBER(LockedRecord_ReadAt50)},
    {EXE_ROW(fn::menu::fn_656440), "auto_menu", "function_656440", GAME_MEMBER(function_656440)},
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_LayoutWidget1C0), "auto_menu", "HudSupportManagerScreen_LayoutWidget1C0", GAME_MEMBER(HudSupportManagerScreen_LayoutWidget1C0)},
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_RecordIconFrame), "auto_menu", "HudSupportManagerScreen_RecordIconFrame", GAME_MEMBER(HudSupportManagerScreen_RecordIconFrame)},
};
extern "C" const x32::Fn k3a_00652C80 = GAME_MEMBER(Hud_UnitIconFrame); extern "C" void k3_00652C80(x32::Cpu& c) { k3a_00652C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00653490 = GAME_MEMBER(function_653490); extern "C" void k3_00653490(x32::Cpu& c) { k3a_00653490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006534E0 = GAME_MEMBER(function_6534E0); extern "C" void k3_006534E0(x32::Cpu& c) { k3a_006534E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006567D0 = GAME_MEMBER(HudSupportManagerScreen_LayoutWidget1C0); extern "C" void k3_006567D0(x32::Cpu& c) { k3a_006567D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00658620 = GAME_MEMBER(HudSupportManagerScreen_RecordIconFrame); extern "C" void k3_00658620(x32::Cpu& c) { k3a_00658620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00652A50 = GAME_MEMBER(function_652A50); extern "C" void k3_00652A50(x32::Cpu& c) { k3a_00652A50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
