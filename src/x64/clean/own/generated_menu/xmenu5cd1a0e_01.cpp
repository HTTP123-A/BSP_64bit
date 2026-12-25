// xmenu5cd1a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5cd1a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5cd1a0e {
namespace {
// 5CDC50
void HudScreen38_ClearCameraMover() {
    exe::Game_SetCameraMover(g_E188A8, 0);
    Object_8 local{};
    local.field_8 = 0;
    local.field_C = 0;
    local.field_10 = 0;
    local.field_0 = 54;
    exe::function_442190(&local.field_4, &local);
    local.field_0 = 55;
    exe::function_442190(&local.field_4, &local);
    local.field_0 = 56;
    exe::function_442190(&local.field_4, &local);
    local.field_0 = 83;
    exe::function_442190(&local.field_4, &local);
    local.field_0 = 51;
    exe::function_442190(&local.field_4, &local);
    local.field_0 = 85;
    exe::function_442190(&local.field_4, &local);
    local.field_0 = 71;
    exe::function_442190(&local.field_4, &local);
    local.field_0 = 90;
    exe::function_442190(&local.field_4, &local);
    exe::GuiScreens_ParkWidgets(&local.field_4, 1);
    const s32 value_8 = local.field_8;
    if (value_8 != 0) exe::free(value_8);
}

// 5CDFF0
// to polish: block left with break, long
Object_12* function_5CDFF0(Out_of_range_std* self, Object_12* object, s32 arg2, Object_13* object2) {
    Object_16& local = argumentObject<Object_16>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_21 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_13* child_43{};
    Object_13* child_8{};
    do {
        exe::function_5CB690(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_21 == 0) {
            if (child_4->field_8->field_21 == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_20 = child_42->field_20;
                    child_42->field_20 = child_4->field_20;
                    child_4->field_20 = u8(value_20);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_21 == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_13* result{};
            if (child_8->field_21 == 0) {
                result = exe::function_5CB540(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_21 == 0) {
                child_48->field_8.address = addressOf(exe::function_5CB520(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_20 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_20 = 1;
        }
        else {
            bool leave = false;
            Object_13* child_02{};
            while (child_8->field_20 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_5CB4D0(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_0->field_20 != 1 || child_02->field_8->field_20 != 1) {
                            if (child_02->field_8->field_20 == 1) {
                                child_02->field_0->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_5CB560(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_8->field_20 = 1;
                            exe::function_5CB4D0(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_20 == 0) {
                            child_02->field_20 = 1;
                            child_43->field_20 = 0;
                            exe::function_5CB560(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_21 != 0) break;
                        if (child_02->field_8->field_20 != 1 || child_02->field_0->field_20 != 1) {
                            if (child_02->field_0->field_20 == 1) {
                                child_02->field_8->field_20 = 1;
                                child_02->field_20 = 0;
                                exe::function_5CB4D0(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_20 = child_43->field_20;
                            child_43->field_20 = 1;
                            child_02->field_0->field_20 = 1;
                            exe::function_5CB560(self, child_43);
                            child_8->field_20 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_20 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_20 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_20 = 1;
        }
    }
    const s32 value_14 = child_4->field_14;
    if (value_14 != 0) exe::free(value_14);
    child_4->field_14 = 0;
    child_4->field_18 = 0;
    child_4->field_1C = 0;
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 5CE2C0
void function_5CE2C0(s32 value, Object_18* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::function_5CE2C0(value, object->field_8);
            const s32 value_14 = object->field_14;
            auto* child_0 = object->field_0.get();
            if (value_14 != 0) exe::free(value_14);
            object->field_14 = 0;
            object->field_18 = 0;
            object->field_1C = 0;
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

// 5CE4D0
void HudMovieCameraDebugScreen_Destruct(HudMovieCameraDebugScreen* self) {
    auto* callbackOwner = &self->nil;
    self->off = kTable_HudMovieCameraDebugScreen;
    callbackOwner->field_0 = kTable_HudMovieCameraDebugScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_1C);
    auto* child_4 = self->field_70.field_4.get();
    auto* object = &self->field_70;
    u32 local[2]{};
    exe::function_5CE340(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_64.field_4.get();
    auto* object2 = &self->field_64;
    exe::function_5CD710(object2, local, object2, child_42->field_0, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

// 5CE610
HudMovieCameraDebugScreen* HudMovieCameraDebugScreen_Construct(HudMovieCameraDebugScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->nil.field_0 = kTable_EntityWarning;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    auto* object = &self->field_64;
    self->off = kTable_HudMovieCameraDebugScreen;
    self->nil.field_0 = kTable_HudMovieCameraDebugScreen_;
    auto* result = exe::function_5CC2E0();
    object->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_70;
    auto* result2 = exe::function_5CC330();
    object2->field_4.address = addressOf(result2);
    result2->field_21 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    self->field_30 = 0;
    return self;
}

// 5D2010
void MultiErrorScreen_Dismiss() {
    auto* multiMenu = g_E198B4.get();
    while (multiMenu->board == 27) {
        exe::MultiMenu_PopRequestInterface(multiMenu);
        multiMenu = g_E198B4.get();
    }
    if (callVirtual<bool>(g_F8A2FC.get(), 5)) {
        auto* xenonSystemManager = g_F8ABE8.get();
        if (exe::XenonSystemManager_HasSelectedUser(xenonSystemManager) && exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) == 2) {
            return;
        }
    }
    if (g_E198C4) exe::Game_RequestState(g_E188A8, 16);
    exe::MultiMenu_PopRequestInterfaceUpTo(g_E198B4, 15);
    exe::Game_RequestState(g_E188A8, 9);
    exe::Game_RequestState(g_E188A8, 4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudScreen38_ClearCameraMover), "auto_menu", "HudScreen38_ClearCameraMover", GAME_STDCALL(HudScreen38_ClearCameraMover)},
    {EXE_ROW(fn::menu::function_5CDFF0), "auto_menu", "function_5CDFF0", GAME_MEMBER(function_5CDFF0)},
    {EXE_ROW(fn::menu::fn_5CE2C0), "auto_menu", "function_5CE2C0", GAME_MEMBER(function_5CE2C0)},
    {EXE_ROW(fn::camera::BSP_HudMovieCameraDebugScreen_Destruct), "auto_menu", "HudMovieCameraDebugScreen_Destruct", GAME_MEMBER(HudMovieCameraDebugScreen_Destruct)},
    {EXE_ROW(fn::camera::BSP_HudMovieCameraDebugScreen_Construct), "auto_menu", "HudMovieCameraDebugScreen_Construct", GAME_MEMBER(HudMovieCameraDebugScreen_Construct)},
    {EXE_ROW(fn::other::BSP_MultiErrorScreen_Dismiss), "auto_menu", "MultiErrorScreen_Dismiss", GAME_STDCALL(MultiErrorScreen_Dismiss)},
};
extern "C" const x32::Fn k3a_005CE2C0 = GAME_MEMBER(function_5CE2C0); extern "C" void k3_005CE2C0(x32::Cpu& c) { k3a_005CE2C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CE610 = GAME_MEMBER(HudMovieCameraDebugScreen_Construct); extern "C" void k3_005CE610(x32::Cpu& c) { k3a_005CE610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D2010 = GAME_STDCALL(MultiErrorScreen_Dismiss); extern "C" void k3_005D2010(x32::Cpu& c) { k3a_005D2010(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
