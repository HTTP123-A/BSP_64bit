// xmenu549c30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu549c30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu549c30e {
namespace {
// 549C30
// to polish: block left with break
Object_17* MainMenuCommandBarListener_Entry0C(MainMenuCommandOwner* self, Object_4* child_0) {
    const s32 result = callVirtual<s32>(child_0, 23);
    if (result == 18) {
        auto* object = &self->field_2C;
        s32 value = result - 13;
        for (;;) {
            if (child_0 == object->field_50.get()) {
                callVirtual(child_0, 33, {0});
                child_0 = object->field_0.get();
            }
            object = advance(object, 4);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
    do {
        auto* object_5 = g_E198AC.get();
        if (object_5) {
            Object_6* object2{};
            if (object_5->field_58) {
                auto* child_58 = object_5->field_58.get();
                if (child_58->field_4 != 0) {
                    object2 = &child_58->field_40;
                    callVirtual(object2, 3, {child_0});
                    break;
                }
            }
            if (object_5->field_70) {
                auto* child_70 = object_5->field_70.get();
                if (child_70->field_4 != 0) {
                    object2 = &child_70->field_68;
                    callVirtual(object2, 3, {child_0});
                    break;
                }
            }
            if (object_5->field_6C) {
                auto* child_6C = object_5->field_6C.get();
                if (child_6C->field_4 != 0) {
                    object2 = &child_6C->field_C;
                    callVirtual(object2, 3, {child_0});
                    break;
                }
            }
            if (object_5->field_60) {
                auto* child_60 = object_5->field_60.get();
                if (child_60->field_4 != 0) {
                    object2 = &child_60->field_C;
                    callVirtual(object2, 3, {child_0});
                    break;
                }
            }
            if (object_5->field_68) {
                auto* child_68 = object_5->field_68.get();
                if (child_68->field_4 != 0) {
                    object2 = &child_68->field_8;
                    callVirtual(object2, 3, {child_0});
                }
            }
        }
    } while (false);
    do {
        auto* object_12 = g_E198B4.get();
        if (object_12) {
            Object_13* child_40{};
            if (object_12->field_40) {
                child_40 = object_12->field_40.get();
                if (child_40->field_4 != 0) {
                    call(u32(child_40->field_C->field_C), &child_40->field_C, {child_0});
                    break;
                }
            }
            if (object_12->field_44) {
                child_40 = object_12->field_44.get();
                if (child_40->field_4 != 0) {
                    call(u32(child_40->field_C->field_C), &child_40->field_C, {child_0});
                    break;
                }
            }
            if (object_12->field_48) {
                child_40 = object_12->field_48.get();
                if (child_40->field_4 != 0) call(u32(child_40->field_C->field_C), &child_40->field_C, {child_0});
            }
        }
    } while (false);
    Object_15* child_402{};
    Object_17* result2{};
    do {
        auto* object_16 = g_E198B8.get();
        if (object_16) {
            if (object_16->field_40) {
                child_402 = object_16->field_40.get();
                if (child_402->field_4 != 0) {
                    result2 = call<Object_17*>(u32(child_402->field_C->field_C), &child_402->field_C, {child_0});
                    return result2;
                }
            }
            Object_15* child_48{};
            if (object_16->field_48) {
                child_48 = object_16->field_48.get();
                if (child_48->field_4 != 0) {
                    call(u32(child_48->field_C->field_C), &child_48->field_C, {child_0});
                    break;
                }
            }
            if (object_16->field_44) {
                child_48 = object_16->field_44.get();
                if (child_48->field_4 != 0) call(u32(child_48->field_C->field_C), &child_48->field_C, {child_0});
            }
        }
    } while (false);
    auto* object_17 = g_E198C4.get();
    if (object_17) {
        if (object_17->field_E4) {
            child_402 = object_17->field_E4.get();
            if (child_402->field_4 != 0) {
                result2 = call<Object_17*>(u32(child_402->field_C->field_C), &child_402->field_C, {child_0});
                return result2;
            }
        }
        if (object_17->field_E0) {
            child_402 = object_17->field_E0.get();
            if (child_402->field_4 != 0) {
                result2 = call<Object_17*>(u32(child_402->field_C->field_C), &child_402->field_C, {child_0});
                return result2;
            }
        }
        if (object_17->field_D8) {
            child_402 = object_17->field_D8.get();
            if (child_402->field_4 != 0) {
                result2 = call<Object_17*>(u32(child_402->field_C->field_C), &child_402->field_C, {child_0});
                return result2;
            }
        }
    }
    return object_17;
}

// 549DD0
// to polish: block left with break, long
Object_17* MainMenuCommandOwner_OnWidgetHover(MainMenuCommandOwner* self, Object_4* child_0, s32 arg2) {
    if (callVirtual<s32>(child_0, 23) == 18) {
        if (u8(arg2) == 0) {
            auto* object2 = as<Object_19>(&self->field_2C.field_50);
            s32 value = 5;
            for (;;) {
                callVirtual(object2->field_0.get(), 33, {0});
                object2 = advance(object2, 4);
                const s32 value2 = value - 1;
                if (value == 1) break;
                value = value2;
            }
        }
        else {
            auto* object = &self->field_2C;
            s32 value3 = 5;
            for (;;) {
                if (child_0 == object->field_50.get()) {
                    callVirtual(child_0, 33, {2});
                    child_0 = object->field_0.get();
                }
                object = advance(object, 4);
                const s32 value4 = value3 - 1;
                if (value3 == 1) break;
                value3 = value4;
            }
        }
    }
    do {
        auto* object_5 = g_E198AC.get();
        if (object_5) {
            Object_6* object3{};
            if (object_5->field_58) {
                auto* child_58 = object_5->field_58.get();
                if (child_58->field_4 != 0) {
                    object3 = &child_58->field_40;
                    callVirtual(object3, 6, {child_0, arg2});
                    break;
                }
            }
            if (object_5->field_70) {
                auto* child_70 = object_5->field_70.get();
                if (child_70->field_4 != 0) {
                    object3 = &child_70->field_68;
                    callVirtual(object3, 6, {child_0, arg2});
                    break;
                }
            }
            if (object_5->field_6C) {
                auto* child_6C = object_5->field_6C.get();
                if (child_6C->field_4 != 0) {
                    object3 = &child_6C->field_C;
                    callVirtual(object3, 6, {child_0, arg2});
                    break;
                }
            }
            if (object_5->field_60) {
                auto* child_60 = object_5->field_60.get();
                if (child_60->field_4 != 0) {
                    object3 = &child_60->field_C;
                    callVirtual(object3, 6, {child_0, arg2});
                    break;
                }
            }
            if (object_5->field_68) {
                auto* child_68 = object_5->field_68.get();
                if (child_68->field_4 != 0) {
                    object3 = &child_68->field_8;
                    callVirtual(object3, 6, {child_0, arg2});
                }
            }
        }
    } while (false);
    do {
        auto* object_12 = g_E198B4.get();
        if (object_12) {
            Object_13* child_40{};
            if (object_12->field_40) {
                child_40 = object_12->field_40.get();
                if (child_40->field_4 != 0) {
                    call(u32(child_40->field_C->field_18), &child_40->field_C, {child_0, arg2});
                    break;
                }
            }
            if (object_12->field_44) {
                child_40 = object_12->field_44.get();
                if (child_40->field_4 != 0) {
                    call(u32(child_40->field_C->field_18), &child_40->field_C, {child_0, arg2});
                    break;
                }
            }
            if (object_12->field_48) {
                child_40 = object_12->field_48.get();
                if (child_40->field_4 != 0) {
                    call(u32(child_40->field_C->field_18), &child_40->field_C, {child_0, arg2});
                    break;
                }
            }
            if (object_12->field_4C) {
                child_40 = object_12->field_4C.get();
                if (child_40->field_4 != 0) call(u32(child_40->field_C->field_18), &child_40->field_C, {child_0, arg2});
            }
        }
    } while (false);
    do {
        auto* object_16 = g_E198B8.get();
        if (object_16) {
            Object_15* child_402{};
            if (object_16->field_40) {
                child_402 = object_16->field_40.get();
                if (child_402->field_4 != 0) {
                    call(u32(child_402->field_C->field_18), &child_402->field_C, {child_0, arg2});
                    break;
                }
            }
            if (object_16->field_48) {
                child_402 = object_16->field_48.get();
                if (child_402->field_4 != 0) {
                    call(u32(child_402->field_C->field_18), &child_402->field_C, {child_0, arg2});
                    break;
                }
            }
            if (object_16->field_44) {
                child_402 = object_16->field_44.get();
                if (child_402->field_4 != 0) call(u32(child_402->field_C->field_18), &child_402->field_C, {child_0, arg2});
            }
        }
    } while (false);
    auto* object_17 = g_E198C4.get();
    if (object_17) {
        Object_15* child_E4{};
        Object_17* result{};
        if (object_17->field_E4) {
            child_E4 = object_17->field_E4.get();
            if (child_E4->field_4 != 0) {
                result = call<Object_17*>(u32(child_E4->field_C->field_18), &child_E4->field_C, {child_0, arg2});
                return result;
            }
        }
        if (object_17->field_E0) {
            child_E4 = object_17->field_E0.get();
            if (child_E4->field_4 != 0) {
                result = call<Object_17*>(u32(child_E4->field_C->field_18), &child_E4->field_C, {child_0, arg2});
                return result;
            }
        }
        if (object_17->field_D8) {
            child_E4 = object_17->field_D8.get();
            if (child_E4->field_4 != 0) {
                result = call<Object_17*>(u32(child_E4->field_C->field_18), &child_E4->field_C, {child_0, arg2});
                return result;
            }
        }
    }
    return object_17;
}

// 54A570
Object_20* function_54A570(Object_20* object, Object_20* object2, Object_21* object3) {
    for (; object != object2; object = advance(object, 1)) object->field_0 = object3->field_0;
    return object;
}

// 54A590
s32 function_54A590(Object_20* object, Object_20* object2, Object_20* object3) {
    const s32 value = s32(addressOf(object2) - addressOf(object));
    const s32 value2 = s32(addressOf(object3)) - value;
    if (value > 0) exe::memmove_s(value2, value, object, value);
    return value2;
}

// 54A8D0
MainMenuCommandOwner* MainMenuCommandOwner_Construct(MainMenuCommandOwner* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8.field_0 = kTable_EntityWarning;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = kTable_BriefingScreen;
    self->field_0 = kTable_MainMenuCommandOwner;
    self->field_8.field_0 = kTable_MainMenuCommandOwner_;
    self->field_1C = kTable_MainMenuCommandOwner__;
    exe::function_BF7CD1(advance(&self->field_2C, 48), 8, 5, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    return self;
}

// 54A990
void MainMenuCommandOwner_Destruct(MainMenuCommandOwner* self) {
    auto* callbackOwner = &self->field_8;
    self->field_0 = kTable_MainMenuCommandOwner;
    callbackOwner->field_0 = kTable_MainMenuCommandOwner_;
    self->field_1C = kTable_MainMenuCommandOwner__;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_24);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_28);
    exe::destroyArray(advance(&self->field_2C, 48), 8, 5, kFunction_NativeString_DestroyStorage);
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

// 54AB90
Object_20* function_54AB90(Object_20* object, Object_20* object2, Object_20* object3) {
    const s32 value = s32(addressOf(object2) - addressOf(object));
    auto* object4 = advance(object3, value);
    if (object2 != object) exe::memmove_s(object3, value, object, value);
    return object4;
}

// 54AC10
String* NativeString_ConcatChar(String* self, String* string, s32 arg2) {
    string->length = 0;
    string->characters.address = 0;
    string->assign(*self);
    exe::NativeString_AppendByte(string, arg2);
    return string;
}

// 54ACA0
Object_20* function_54ACA0(Object_20* object, u32 arg2, Object_21* object2) {
    auto* object3 = object;
    for (u32 i = arg2; i != 0u; --i) {
        object3->field_0 = object2->field_0;
        object3 = advance(object3, 1);
    }
    return advance(object, s32(arg2));
}

// 54ADD0
void function_54ADD0() {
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

// 54B080
void TMPL_DwordVector_InsertN(Object_27* self, u32, s32 arg2, u32 arg3, Object_28* object) {
    Object_29 local{};
    local.field_0.address = addressOf(object);
    local.field_0.address = local.field_0->field_0.address;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_54ADD0();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::function_54AD00(self, value5, value_8, value_8);
            exe::function_54A810(arg2, value5, value_8);
            exe::function_54A5C0(arg2, value4 + arg2, &local);
            return;
        }
        const s32 value6 = arg3 * 4;
        exe::function_54AD00(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::function_54AB10(self, value_82, s32(arg3) - (value_82 - arg2 >> 2), &local);
        self->field_8 += value6;
        exe::function_54A5C0(arg2, self->field_8 - value6, &local);
        return;
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(4)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result = exe::function_549850(bad_alloc_std);
    const s32 result2 = exe::function_54AB10(self, exe::function_54A430(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
    const s32 value_83 = self->field_8;
    part<u8>(local.field_0, 0) = 0;
    exe::function_54A430(arg2, value_83, result2, self, arg3, local.field_0);
    const s32 value_42 = self->field_4;
    const s32 value10 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    self->field_8 = result + value11 * 4;
    self->field_4 = result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MainMenuCommandBarListener_Entry0C), "auto_menu", "MainMenuCommandBarListener_Entry0C", GAME_MEMBER(MainMenuCommandBarListener_Entry0C)},
    {EXE_ROW(fn::menu::MainMenuCommandOwner_OnWidgetHover), "auto_menu", "MainMenuCommandOwner_OnWidgetHover", GAME_MEMBER(MainMenuCommandOwner_OnWidgetHover)},
    {EXE_ROW(fn::menu::fn_54A570), "auto_menu", "function_54A570", GAME_CDECL(function_54A570)},
    {EXE_ROW(fn::menu::fn_54A590), "auto_menu", "function_54A590", GAME_CDECL(function_54A590)},
    {EXE_ROW(fn::hud::BSP_MainMenuCommandOwner_Construct), "auto_menu", "MainMenuCommandOwner_Construct", GAME_MEMBER(MainMenuCommandOwner_Construct)},
    {EXE_ROW(fn::hud::BSP_MainMenuCommandOwner_Destruct_0054a990), "auto_menu", "MainMenuCommandOwner_Destruct", GAME_MEMBER(MainMenuCommandOwner_Destruct)},
    {EXE_ROW(fn::menu::fn_54AB90), "auto_menu", "function_54AB90", GAME_STDCALL(function_54AB90)},
    {EXE_ROW(fn::other::BSP_NativeString_ConcatChar_0054ac10), "auto_menu", "NativeString_ConcatChar", GAME_MEMBER(NativeString_ConcatChar)},
    {EXE_ROW(fn::menu::fn_54ACA0), "auto_menu", "function_54ACA0", GAME_STDCALL(function_54ACA0)},
    {EXE_ROW(fn::menu::fn_54ADD0), "auto_menu", "function_54ADD0", GAME_STDCALL(function_54ADD0)},
    {EXE_ROW(fn::menu::TMPL_DwordVector_InsertN), "auto_menu", "TMPL_DwordVector_InsertN", GAME_MEMBER(TMPL_DwordVector_InsertN)},
};
extern "C" const x32::Fn k3a_0054A590 = GAME_CDECL(function_54A590); extern "C" void k3_0054A590(x32::Cpu& c) { k3a_0054A590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054A8D0 = GAME_MEMBER(MainMenuCommandOwner_Construct); extern "C" void k3_0054A8D0(x32::Cpu& c) { k3a_0054A8D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054AB90 = GAME_STDCALL(function_54AB90); extern "C" void k3_0054AB90(x32::Cpu& c) { k3a_0054AB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054AC10 = GAME_MEMBER(NativeString_ConcatChar); extern "C" void k3_0054AC10(x32::Cpu& c) { k3a_0054AC10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054ADD0 = GAME_STDCALL(function_54ADD0); extern "C" void k3_0054ADD0(x32::Cpu& c) { k3a_0054ADD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054A570 = GAME_CDECL(function_54A570); extern "C" void k3_0054A570(x32::Cpu& c) { k3a_0054A570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054ACA0 = GAME_STDCALL(function_54ACA0); extern "C" void k3_0054ACA0(x32::Cpu& c) { k3a_0054ACA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
