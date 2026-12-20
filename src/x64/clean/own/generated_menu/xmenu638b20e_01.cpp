// xmenu638b20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu638b20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu638b20e {
namespace {
// 638B20
void HudMarker_GetEndpoints(HudMarker* self, Vec3* a, Vec3* b) {
    auto* child_20 = self->field_20.get();
    a->x = child_20->x;
    a->y = child_20->y;
    auto* child_24 = self->field_24.get();
    a->z = child_20->z;
    b->x = child_24->x;
    b->y = child_24->y;
    b->z = child_24->z;
}

// 638C60
void HudMarker_ProjectOffscreenArrow(HudMarker* self, float* x, float* y, float* angle) {
    Object_2 local{};
    exe::Vector3f_TransformAffinePoint(self, &local, exe::Camera_GetViewMatrix(g_E188A8->camera_19FC));
    local.field_10 = local.field_4 * 1.3333334f;
    *angle = float(std::atan2(double(local.field_10), double(local.field_0)));
    const float x2 = g_109CF04->field_D == 0 ? g_E197D8 : g_E197D0;
    float x_0 = local.field_0;
    const float x3 = 0.5f - x2;
    const float x4 = 0.5f - g_E197C8;
    const float x5 = !(x_0 > 0.0f) ? -0.0f - x_0 : x_0;
    const float x_10 = local.field_10;
    if (x5 > 1e-05f) {
        const float x6 = !(x_10 > 0.0f) ? -0.0f - x_10 : x_10;
        const float x7 = !(x_0 > 0.0f) ? -0.0f - x_0 : x_0;
        if (x4 > x6 / x7 * x3) {
            const s32 value = !(0.0f > x_0) ? x_0 > 0.0f : -1;
            *x = float(value) * x3 + 0.5f;
            if (!(x_0 > 0.0f)) x_0 = -0.0f - x_0;
            *y = 0.5f - x3 * local.field_10 / x_0;
            return;
        }
    }
    const float x8 = !(x_10 > 0.0f) ? -0.0f - x_10 : x_10;
    *x = local.field_0 / x8 * x4 + 0.5f;
    if (0.0f > x_10) {
        *y = 0.5f - x4 * -1.0f;
        return;
    }
    const bool yes = x_10 > 0.0f;
    *y = 0.5f - x4 * float(yes);
}

// 6391C0
void HudColourIconSet_Destruct(HudColourIconSet* self) {
    self->vtable = kTable_HudColourIconSet;
    auto* yellow = self->yellow.get();
    if (yellow) {
        callVirtual(yellow, 1, {1});
        self->yellow.address = 0;
    }
    auto* white = self->white.get();
    if (white) {
        callVirtual(white, 1, {1});
        self->white.address = 0;
    }
    auto* coffee = self->coffee.get();
    if (coffee) {
        callVirtual(coffee, 1, {1});
        self->coffee.address = 0;
    }
    auto* red = self->red.get();
    if (red) {
        callVirtual(red, 1, {1});
        self->red.address = 0;
    }
    auto* blue = self->blue.get();
    if (blue) {
        callVirtual(blue, 1, {1});
        self->blue.address = 0;
    }
}

// 639810
bool HudMarker_IsWithinDisplayRange(EntityPose* entityPose) {
    auto* controlledVehicle = exe::Game_GetControlledVehicle();
    if (!controlledVehicle || !entityPose) return false;
    auto* entityPose2 = g_E188D8.get();
    if (entityPose2->worldValid == 0) controlledVehicle = exe::EntityPose_RefreshWorld(entityPose2, controlledVehicle);
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, controlledVehicle);
    Vector3 vector3{};
    vector3.field_0 = entityPose->field_FC - entityPose2->field_FC;
    vector3.field_4 = entityPose->field_100 - entityPose2->field_100;
    vector3.field_8 = entityPose->field_104 - entityPose2->field_104;
    const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
    auto* controlledVehicle2 = exe::Game_GetControlledVehicle();
    if (!controlledVehicle2) return false;
    if (!callVirtual<bool>(controlledVehicle2, 23 /* IsKindOf */, {15}) && !callVirtual<bool>(entityPose, 23, {15}) && !callVirtual<bool>(entityPose, 23, {24}) && !exe::UnitInstance_IsLocalPlayerRole(controlledVehicle2, 3) && !exe::UnitInstance_IsLocalPlayerRole(controlledVehicle2, 2)) {
        if (!exe::UnitInstance_IsLocalPlayerRole(controlledVehicle2, 5)) {
            if (!(controlledVehicle2->field_490 > lengthFloatThreshold)) return false;
        }
        else if (!(controlledVehicle2->field_44C > lengthFloatThreshold)) return false;
    }
    else if (!(controlledVehicle2->field_49C > lengthFloatThreshold * lengthFloatThreshold)) return false;
    return true;
}

// 63A680
HudNameMarker* function_63A680(HudNameMarker* self, u32 arg1) {
    self->field_0 = kTable_HudNameMarker;
    auto* child_4 = self->field_4.get();
    if (child_4) {
        callVirtual(child_4, 1, {1});
        self->field_4.address = 0;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 63AC30
HudBefogoMarker* function_63AC30(HudBefogoMarker* self, u32 arg1) {
    self->field_0 = kTable_HudBefogoMarker;
    auto* child_4 = self->field_4.get();
    if (child_4) {
        callVirtual(child_4, 1, {1});
        self->field_4.address = 0;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 63E1C0
HudNameMarker* HudNameMarker_Construct(HudNameMarker* self, GuiWidget* guiWidget) {
    self->field_0 = kTable_HudNameMarker;
    String string{};
    string.construct(pointer<char>(kText_NameMarker_Text));
    auto* childByName = exe::GuiWidget_FindChildByName(guiWidget, &string, 1);
    string.destroy();
    self->field_4.address = addressOf(exe::GuiWidget_CloneSubtree(childByName, 0));
    return self;
}

// 63E280
void HudMarkersScreen_Register(HudMarkersScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_GUI_markers));
    self->field_8C = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0);
    string.destroy();
    self->heading = 0.0f;
    self->field_24 = 0;
    self->field_7C = 0;
    self->field_80 = 0;
    self->field_84 = 0;
    self->field_20 = 0;
    self->field_28 = 0;
    self->field_30 = 1e+07f;
}

// 63E360
void HudMarkersScreen_Exit(HudMarkersScreen* self) {
    u32 value = 0u;
    for (;;) {
        auto* child_50 = self->field_50.get();
        if (!child_50 || value >= u32(s32(self->field_54.address - addressOf(child_50)) >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x4C), value);
        auto* child_502 = self->field_50.get();
        auto* p = pointer<s32>(addressOf(child_502) + value * 4);
        Object_23* child_0 = pointer<Object_23>(*p);
        if (child_0) {
            callVirtual(child_0, 0, {1});
            *p = 0;
        }
        ++value;
    }
    auto* child_54 = self->field_54.get();
    checked::checkIteratorRange(at<u32>(self, 0x50), addressOf(child_54));
    auto* child_503 = self->field_50.get();
    checked::checkIteratorRange(at<u32>(self, 0x50), at<u32>(self, 0x54));
    if (child_503 != child_54) {
        const s32 value2 = s32(self->field_54.address - addressOf(child_54)) >> 2;
        const s32 value3 = value2 * 4;
        auto* object = advance(child_503, value3);
        if (value2 > 0) exe::memmove_s(child_503, value3, child_54, value3);
        self->field_54.address = addressOf(object);
    }
    u32 value4 = 0u;
    for (;;) {
        const s32 value_60 = self->field_60;
        if (value_60 == 0 || value4 >= u32(self->field_64 - value_60 >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x5C), value4);
        Ref<Object_24>* p2 = pointer<Ref<Object_24>>(self->field_60 + s32(value4 * 4));
        auto* p22 = (*p2).get();
        if (p22) {
            callVirtual(p22, 0, {1});
            (*p2).address = 0;
        }
        ++value4;
    }
    const s32 value_64 = self->field_64;
    checked::checkIteratorRange(at<u32>(self, 0x60), value_64);
    const s32 value_602 = self->field_60;
    checked::checkIteratorRange(at<u32>(self, 0x60), at<u32>(self, 0x64));
    if (value_602 != value_64) {
        const s32 value5 = self->field_64 - value_64 >> 2;
        const s32 value6 = value5 * 4;
        const s32 value7 = value6 + value_602;
        if (value5 > 0) exe::memmove_s(value_602, value6, value_64, value6);
        self->field_64 = value7;
    }
    u32 value8 = 0u;
    for (;;) {
        const s32 value_70 = self->field_70;
        if (value_70 == 0 || value8 >= u32(self->field_74 - value_70 >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x6C), value8);
        Ref<Object_25>* p3 = pointer<Ref<Object_25>>(self->field_70 + s32(value8 * 4));
        auto* p32 = (*p3).get();
        if (p32) {
            callVirtual(p32, 0, {1});
            (*p3).address = 0;
        }
        ++value8;
    }
    const s32 value_74 = self->field_74;
    checked::checkIteratorRange(at<u32>(self, 0x70), value_74);
    const s32 value_702 = self->field_70;
    checked::checkIteratorRange(at<u32>(self, 0x70), at<u32>(self, 0x74));
    if (value_702 != value_74) {
        const s32 value9 = self->field_74 - value_74 >> 2;
        const s32 value10 = value9 * 4;
        const s32 value11 = value10 + value_702;
        if (value9 > 0) exe::memmove_s(value_702, value10, value_74, value10);
        self->field_74 = value11;
    }
    u32 value12 = 0u;
    for (;;) {
        const s32 value_94 = self->field_94;
        if (value_94 == 0 || value12 >= u32(self->field_98 - value_94 >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x90), value12);
        Ref<Object_26>* p4 = pointer<Ref<Object_26>>(self->field_94 + s32(value12 * 4));
        auto* p42 = (*p4).get();
        if (p42) {
            callVirtual(p42, 0, {1});
            (*p4).address = 0;
        }
        ++value12;
    }
    const s32 value_98 = self->field_98;
    checked::checkIteratorRange(at<u32>(self, 0x94), value_98);
    const s32 value_942 = self->field_94;
    checked::checkIteratorRange(at<u32>(self, 0x94), at<u32>(self, 0x98));
    if (value_942 == value_98) return;
    const s32 value13 = self->field_98 - value_98 >> 2;
    const s32 value14 = value13 * 4;
    const s32 value15 = value14 + value_942;
    if (value13 > 0) exe::memmove_s(value_942, value14, value_98, value14);
    self->field_98 = value15;
}

// 63ED00
void function_63ED00() {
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

// 63ED70
void function_63ED70() {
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

// 63EDE0
void function_63EDE0() {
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

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudMarker_GetEndpoints_00638B20), "auto_menu", "HudMarker_GetEndpoints", GAME_MEMBER(HudMarker_GetEndpoints)},
    {EXE_ROW(fn::hud::projectArrow), "auto_menu", "HudMarker_ProjectOffscreenArrow", GAME_REGISTERS(HudMarker_ProjectOffscreenArrow)},
    {EXE_ROW(fn::menu::HudColourIconSet_Destruct), "auto_menu", "HudColourIconSet_Destruct", GAME_MEMBER(HudColourIconSet_Destruct)},
    {EXE_ROW(fn::hud::isNear), "auto_menu", "HudMarker_IsWithinDisplayRange", GAME_STDCALL(HudMarker_IsWithinDisplayRange)},
    {EXE_ROW(fn::menu::function_63A680), "auto_menu", "function_63A680", GAME_MEMBER(function_63A680)},
    {EXE_ROW(fn::menu::function_63AC30), "auto_menu", "function_63AC30", GAME_MEMBER(function_63AC30)},
    {EXE_ROW(fn::hud::BSP_HudNameMarker_Construct), "auto_menu", "HudNameMarker_Construct", GAME_MEMBER(HudNameMarker_Construct)},
    {EXE_ROW(fn::menu::HudMarkersScreen_Register), "auto_menu", "HudMarkersScreen_Register", GAME_MEMBER(HudMarkersScreen_Register)},
    {EXE_ROW(fn::menu::HudMarkersScreen_Exit), "auto_menu", "HudMarkersScreen_Exit", GAME_MEMBER(HudMarkersScreen_Exit)},
    {EXE_ROW(fn::menu::function_63ED00), "auto_menu", "function_63ED00", GAME_STDCALL(function_63ED00)},
    {EXE_ROW(fn::menu::function_63ED70), "auto_menu", "function_63ED70", GAME_STDCALL(function_63ED70)},
    {EXE_ROW(fn::menu::function_63EDE0), "auto_menu", "function_63EDE0", GAME_STDCALL(function_63EDE0)},
};
extern "C" const x32::Fn k3a_0063E1C0 = GAME_MEMBER(HudNameMarker_Construct); extern "C" void k3_0063E1C0(x32::Cpu& c) { k3a_0063E1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00638B20 = GAME_MEMBER(HudMarker_GetEndpoints); extern "C" void k3_00638B20(x32::Cpu& c) { k3a_00638B20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
