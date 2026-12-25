// xmenu4cedc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu4cedc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu4cedc0e {
namespace {
// 4CEDC0
void function_4CEDC0() {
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

// 4D35D0
Object_5* function_4D35D0(Object_5* self, Object_6* object) {
    const s32 value_4 = object->field_4;
    auto* bad_alloc_std = value_4 != 0 ? pointer<Bad_alloc_std>(object->field_8 - value_4 >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_4CEDC0();
    const s32 result = exe::function_4B85F0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(at<u32>(object, 4), value_8);
    const s32 value_42 = object->field_4;
    checked::checkIteratorRange(value_42, at<u32>(object, 8));
    const s32 value_43 = self->field_4;
    const s32 value = value_8 - value_42 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + value_43;
    if (value != 0) exe::memmove_s(value_43, value2, value_42, value2);
    self->field_8 = value3;
    return self;
}

// 4D63D0
void function_4D63D0(Object_8* self, s32 arg1) {
    s32 local{};
    local = arg1;
    auto* child_7170 = self->field_7170.get();
    auto* result = exe::function_4C23A0(child_7170, child_7170->field_4, &local);
    exe::function_4CF4F0(&self->field_716C, 1);
    child_7170->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
}

// 4D69D0
void* function_4D69D0(Object_12* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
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
    struct { Object_13 part; u8 rest[4]; } local_{};
    Object_13& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0.0f;
        auto* result = exe::function_4D3F50(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 4D7020
// to polish: block left with break, long
Object_17* function_4D7020(Out_of_range_std* self, Object_17* object, s32 arg2, Object_3* object2) {
    Object_18& local = argumentObject<Object_18>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_13D != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_3* child_8{};
    Object_3* child_43{};
    do {
        exe::function_4B7D60(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_13D == 0) {
            if (child_4->field_8->field_13D == 0) {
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
                        if (child_8->field_13D == 0) child_8->field_4.address = addressOf(child_43);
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
                    const s32 value_13C = child_42->field_13C;
                    child_42->field_13C = child_4->field_13C;
                    child_4->field_13C = u8(value_13C);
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
        if (child_8->field_13D == 0) child_8->field_4.address = addressOf(child_43);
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
            Object_3* result{};
            if (child_8->field_13D == 0) {
                result = exe::function_4B7AA0(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_13D == 0) {
                child_48->field_8.address = addressOf(exe::function_4B7A80(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_13C == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_13C = 1;
        }
        else {
            bool leave = false;
            Object_3* child_82{};
            Object_3* child_02{};
            Object_3* child_03{};
            while (child_8->field_13C == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_13C == 0) {
                            child_02->field_13C = 1;
                            child_43->field_13C = 0;
                            exe::function_4B7A20(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_13D != 0) break;
                        child_03 = child_02->field_0.get();
                        if (child_03->field_13C != 1 || child_02->field_8->field_13C != 1) {
                            if (child_02->field_8->field_13C == 1) {
                                child_03->field_13C = 1;
                                child_02->field_13C = 0;
                                exe::function_4B7AC0(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_13C = child_43->field_13C;
                            child_43->field_13C = 1;
                            child_02->field_8->field_13C = 1;
                            exe::function_4B7A20(self, child_43);
                            child_8->field_13C = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_13C == 0) {
                            child_02->field_13C = 1;
                            child_43->field_13C = 0;
                            exe::function_4B7AC0(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_13D != 0) break;
                        child_82 = child_02->field_8.get();
                        if (child_82->field_13C != 1 || child_02->field_0->field_13C != 1) {
                            if (child_02->field_0->field_13C == 1) {
                                child_82->field_13C = 1;
                                child_02->field_13C = 0;
                                exe::function_4B7A20(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_13C = child_43->field_13C;
                            child_43->field_13C = 1;
                            child_02->field_0->field_13C = 1;
                            exe::function_4B7AC0(self, child_43);
                            child_8->field_13C = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_13C = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_13C = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_13C = 1;
        }
    }
    exe::LocalisedEntryVector_Destruct(&child_4->field_C);
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 4D7370
void function_4D7370(s32 value, Object_20* object) {
    if (object->field_13D == 0) {
        for (;;) {
            exe::function_4D7370(value, object->field_8);
            auto* child_0 = object->field_0.get();
            auto* string = &object->field_C;
            exe::HintDefinition_Destruct(advance(string, 8));
            string->destroy();
            exe::free(object);
            if (child_0->field_13D != 0) break;
            object = child_0;
        }
    }
}

// 4DA650
void FrontEnd_DestroyManagers(FrontEnd* self) {
    exe::Game_SetSystemPause(self, 0);
    auto* object_23 = g_E198AC.get();
    if (object_23) {
        callVirtual(object_23, 0, {1});
        g_E198AC.address = 0;
    }
    auto* multiMenu = g_E198B4.get();
    if (multiMenu) {
        callVirtual(multiMenu, 0, {1});
        g_E198B4.address = 0;
    }
    auto* object_25 = g_E198B8.get();
    if (object_25) {
        callVirtual(object_25, 0, {1});
        g_E198B8.address = 0;
    }
    auto* object_26 = g_E198C4.get();
    if (object_26) {
        callVirtual(object_26, 0, {1});
        g_E198C4.address = 0;
    }
}

// 4DB030
void Game_TogglePauseMenu(Game* self) {
    const u32 update = exe::InputManager_Update(exe::InputManager_GetSingleton(self), 0);
    if (self->sessionMode != 0) {
        if (self->paused != 0) exe::Game_SetCinematicMode(self, (update & 0xFFFFFF00u) | (self->field_634 == 0), 0, 1);
        auto* multiMenu = g_E198B4.get();
        if (multiMenu->field_3C != 0) {
            g_E198C4->field_DC->field_4 = 0;
            exe::MultiMenu_ClosePauseInterface(g_E198B4);
            exe::Game_SetSystemPause(self, 0);
            return;
        }
        if (self->field_635 == 0) {
            exe::MultiMenu_OpenPauseInterface(multiMenu);
            exe::Game_SetSystemPause(self, 1);
            return;
        }
        g_E198C4->field_DC->field_4 = 1;
        exe::Game_SetSystemPause(self, 1);
        return;
    }
    exe::Game_SetCinematicMode(self, self->field_634 == 0, 0, 1);
    auto* object_26 = g_E198C4.get();
    if (self->field_634 == 0) {
        auto* child_A8 = object_26->field_A8.get();
        if (child_A8->field_8 == 0 || child_A8->field_9 != 0) {
            object_26->field_DC->field_4 = 0;
            exe::HudPauseScreen_Resume(g_E198C4->hudPauseScreen_D8);
            exe::Game_SetSystemPause(self, 0);
            auto* child_A82 = g_E198C4->field_A8.get();
            if (child_A82->field_9 != 0) child_A82->field_9 = 0;
            return;
        }
    }
    if (self->field_635 == 0) {
        exe::HudPauseScreen_Open(object_26->hudPauseScreen_D8);
    }
    else {
        object_26->field_DC->field_4 = 1;
    }
    exe::Game_SetSystemPause(self, 1);
    g_E198C4->field_A8->field_9 = 1;
}

// 4DCDB0
void function_4DCDB0(s32 value, Object_31* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::function_4DCDB0(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::PooledStringList_Destruct(&object->field_C);
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

// 4E18E0
AwardTracker* AwardTracker_Construct(AwardTracker* self) {
    self->vtable = kTable_AwardTracker;
    self->blockCount = 0;
    self->offset = 0;
    self->size = 0;
    self->field_14 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    auto* object = &self->field_30;
    auto* result = exe::function_4C2A80();
    object->field_4.address = addressOf(result);
    result->field_13D = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_3C;
    auto* allocateBlankNode = exe::STL_StringFloatMap_AllocateBlankNode();
    object2->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_19 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->field_48;
    object3->field_4 = exe::PooledStringList_AllocateSentinel();
    object3->field_8 = 0;
    auto* object4 = &self->field_54;
    object4->field_4 = exe::PooledStringList_AllocateSentinel();
    object4->field_8 = 0;
    self->activeHint = 0;
    self->field_64 = 0;
    self->field_6C = 0;
    self->field_70 = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    auto* object5 = &self->field_7C;
    auto* result2 = exe::function_4C2AD0();
    object5->field_4.address = addressOf(result2);
    result2->field_21 = 1;
    auto* child_47 = object5->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object5->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object5->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object5->field_8 = 0;
    auto* object6 = &self->field_88;
    auto* result3 = exe::function_4C2AD0();
    object6->field_4.address = addressOf(result3);
    result3->field_21 = 1;
    auto* child_410 = object6->field_4.get();
    child_410->field_4.address = addressOf(child_410);
    auto* child_411 = object6->field_4.get();
    child_411->field_0.address = addressOf(child_411);
    auto* child_412 = object6->field_4.get();
    child_412->field_8.address = addressOf(child_412);
    object6->field_8 = 0;
    auto* object7 = &self->field_94;
    auto* result4 = exe::function_4C2AD0();
    object7->field_4.address = addressOf(result4);
    result4->field_21 = 1;
    auto* child_413 = object7->field_4.get();
    child_413->field_4.address = addressOf(child_413);
    auto* child_414 = object7->field_4.get();
    child_414->field_0.address = addressOf(child_414);
    auto* child_415 = object7->field_4.get();
    child_415->field_8.address = addressOf(child_415);
    object7->field_8 = 0;
    return self;
}

// 4E6A10
s32 MovieCamLookat_IsKindOf(MovieCamLookat* self, s32 arg1) {
    if (arg1 != 67 && arg1 != 1 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

// 4E7930
s32 MovieCamPos_RegisterInWorldLists(MovieCamPos* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    return exe::UnitList_PushBack(self->field_30 + 816, self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_4CEDC0), "auto_menu", "function_4CEDC0", GAME_STDCALL(function_4CEDC0)},
    {EXE_ROW(fn::menu::copyPageList), "auto_menu", "function_4D35D0", GAME_MEMBER(function_4D35D0)},
    {EXE_ROW(fn::menu::fn_4D63D0), "auto_menu", "function_4D63D0", GAME_MEMBER(function_4D63D0)},
    {EXE_ROW(fn::menu::function_4D69D0), "auto_menu", "function_4D69D0", GAME_MEMBER(function_4D69D0)},
    {EXE_ROW(fn::menu::function_4D7020), "auto_menu", "function_4D7020", GAME_MEMBER(function_4D7020)},
    {EXE_ROW(fn::menu::fn_4D7370), "auto_menu", "function_4D7370", GAME_MEMBER(function_4D7370)},
    {EXE_ROW(fn::other::BSP_FrontEnd_DestroyManagers), "auto_menu", "FrontEnd_DestroyManagers", GAME_MEMBER(FrontEnd_DestroyManagers)},
    {EXE_ROW(fn::hud::BSP_Game_TogglePauseMenu), "auto_menu", "Game_TogglePauseMenu", GAME_MEMBER(Game_TogglePauseMenu)},
    {EXE_ROW(fn::menu::fn_4DCDB0), "auto_menu", "function_4DCDB0", GAME_MEMBER(function_4DCDB0)},
    {EXE_ROW(fn::menu::AwardTracker_Construct), "auto_menu", "AwardTracker_Construct", GAME_MEMBER(AwardTracker_Construct)},
    {EXE_ROW(fn::menu::MovieCamLookat_IsKindOf), "auto_menu", "MovieCamLookat_IsKindOf", GAME_MEMBER(MovieCamLookat_IsKindOf)},
    {EXE_ROW(fn::menu::MovieCamPos_RegisterInWorldLists), "auto_menu", "MovieCamPos_RegisterInWorldLists", GAME_MEMBER(MovieCamPos_RegisterInWorldLists)},
};
extern "C" const x32::Fn k3a_004CEDC0 = GAME_STDCALL(function_4CEDC0); extern "C" void k3_004CEDC0(x32::Cpu& c) { k3a_004CEDC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D35D0 = GAME_MEMBER(function_4D35D0); extern "C" void k3_004D35D0(x32::Cpu& c) { k3a_004D35D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D63D0 = GAME_MEMBER(function_4D63D0); extern "C" void k3_004D63D0(x32::Cpu& c) { k3a_004D63D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D7370 = GAME_MEMBER(function_4D7370); extern "C" void k3_004D7370(x32::Cpu& c) { k3a_004D7370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DA650 = GAME_MEMBER(FrontEnd_DestroyManagers); extern "C" void k3_004DA650(x32::Cpu& c) { k3a_004DA650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DB030 = GAME_MEMBER(Game_TogglePauseMenu); extern "C" void k3_004DB030(x32::Cpu& c) { k3a_004DB030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DCDB0 = GAME_MEMBER(function_4DCDB0); extern "C" void k3_004DCDB0(x32::Cpu& c) { k3a_004DCDB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
