// xrender98db80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xrender98db80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrender98db80e {
namespace {
// 98DB80
Facet_locale_std* function_98DB80(Facet_locale_std* self, u32 arg1) {
    self->field_0 = kTable_facet_locale_std;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 98DD80
Ref<Object_3>* function_98DD80(Object_2* self, Ref<Object_3>* outLocale) {
    Ref<Ref<Object_3>> local{};
    local.address = addressOf(outLocale);
    auto* object = (*self->field_24.get()).get();
    auto* local2 = local.get();
    (*local2).address = addressOf(object);
    exe::function_BF5993(&local, 0);
    const s32 value_4 = object->field_4;
    if (u32(value_4) < 0xFFFFFFFFu) object->field_4 = value_4 + 1;
    exe::function_BF59B4(&local);
    return local2;
}

// 98F3B0
// to polish: block left with break
s32 function_98F3B0(Object_4* self) {
    s32 value_0{};
    do {
        if (*self->field_20.get()) {
            if (*self->field_30.get() > 1) {
                auto* child_30 = self->field_30.get();
                --*child_30;
                auto* child_203 = self->field_20.get();
                (*child_203).address = addressOf(&(*child_203)->field_1);
                return (*self->field_20.get())->field_0;
            }
            auto* child_302 = self->field_30.get();
            if (*child_302 > 0) {
                --*child_302;
                auto* child_20 = self->field_20.get();
                auto* child_202 = (*child_20).get();
                (*child_20).address = addressOf(&child_202->field_1);
                value_0 = child_202->field_0;
                break;
            }
        }
        value_0 = callVirtual<s32>(self, 5);
    } while (false);
    if (value_0 == -1) return value_0;
    auto* child_204 = self->field_20.get();
    if (*child_204 && *self->field_30.get() > 0) return (*child_204)->field_0;
    return callVirtual<s32>(self, 4);
}

// 98FB50
// to polish: 4 places without a name
void function_98FB50(Object_6* self) {
    exe::function_BF5BFD(self);
    if (self->field_70 >= 16u) exe::free(at<s32>(self, 92));
    self->field_70 = 15u;
    self->field_6C = 0;
    self->field_5C = 0;
    if (self->field_54 >= 16u) exe::free(at<s32>(self, 64));
    self->field_54 = 15u;
    self->field_50 = 0;
    self->field_40 = 0;
    if (self->field_38 >= 16u) exe::free(at<s32>(self, 36));
    self->field_38 = 15u;
    self->field_34 = 0;
    self->field_24 = 0;
    if (self->field_1C >= 16u) exe::free(at<s32>(self, 8));
    self->field_1C = 15u;
    self->field_18 = 0;
    self->field_8 = 0;
    exe::function_BF59B4(self);
}

// 990B60
Object_6* std_Locinfo_ctor(Object_6* self, Vtable_D1D46C* vtable_D1D46C) {
    exe::function_BF5993(self, 0);
    self->field_1C = 15u;
    self->field_18 = 0;
    self->field_8 = 0;
    self->field_38 = 15u;
    self->field_34 = 0;
    self->field_24 = 0;
    self->field_54 = 15u;
    self->field_50 = 0;
    self->field_40 = 0;
    self->field_70 = 15u;
    self->field_6C = 0;
    self->field_5C = 0;
    CharacterString characterString{};
    if (!vtable_D1D46C) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_bad_locale_name, 15);
        exe::std_runtime_error_ctor(&characterString.field_1C, &characterString);
        exe::throwException(&characterString.field_1C, s32(game::exe::var::rdata::rdata_DE16A4));
        vtable_D1D46C = &characterString.field_1C;
    }
    exe::function_BF5D5C(self, vtable_D1D46C);
    return self;
}

// 990C20
Vtable_D1D46C* std_runtime_error_copy_ctor(Vtable_D1D46C* self, s32 arg1) {
    exe::exception(self, arg1);
    auto* legacySboString = &self->field_C;
    self->field_0 = kTable_vtable_D1D46C;
    legacySboString->field_18 = 15;
    legacySboString->field_14 = 0;
    legacySboString->field_4 = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, arg1 + 12, 0, -1);
    return self;
}

// 990C90
StdCtypeChar* std_ctype_char_ctor(StdCtypeChar* self, s32 arg1, s32 arg2, s32 arg3) {
    self->field_4 = arg3;
    self->table = kTable_StdCtypeChar;
    Object_6 local2{};
    exe::std_Locinfo_ctor(&local2, s32(game::exe::var::rdata::rdata_D08204));
    u32 local[4]{};
    auto* getctype = exe::Getctype(local);
    self->field_8 = getctype->field_0;
    self->field_C = getctype->field_4;
    self->field_10 = getctype->field_8;
    self->field_14 = getctype->field_C;
    exe::function_98FB50(&local2);
    if (arg1 != 0) {
        const s32 value_14 = self->field_14;
        if (value_14 <= 0) {
            if (value_14 < 0) exe::free_BF6989(self->field_10);
        }
        else {
            release(pointer<void>(self->field_10));
        }
        self->field_10 = arg1;
        self->field_14 = u8(arg2) != 0 ? -1 : 0;
    }
    return self;
}

// 990DB0
// to be polished: plain form, because: plain form asked for
void enter_990DB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = part<u8>(arg1, 0);
    ecx += 8;
    word4 = ecx;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::other::fn_BF5F87, game::exe::fn::other::std_ctype_char_do_toupper_00990db0 + 0xF);
    c.esp = entry + 8; return;
}

// 990E00
u8 function_990E00(s32 ch) {
    return u8(ch);
}

// 990E10
s32 StdCtypeChar_RangeDispatch(StdCtypeChar* self, s32 arg1, s32 arg2, s32 arg3) {
    return callVirtual<s32>(self, 7, {arg1, arg2, arg3, arg2 - arg1});
}

// 990E40
s32 function_990E40(s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value = s32(u32(arg2) - u32(arg1));
    checked::checkIterator(u32(arg4) >= u32(value));
    exe::function_BF672C(arg3, arg4, arg1, value);
    return arg2;
}

// 990E80
u8 function_990E80(s32 ch, u32) {
    return u8(ch);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::function_98DB80), "auto_render", "function_98DB80", GAME_MEMBER(function_98DB80)},
    {EXE_ROW(fn::render::fn_98DD80), "auto_render", "function_98DD80", GAME_MEMBER(function_98DD80)},
    {EXE_ROW(fn::render::fn_98F3B0), "auto_render", "function_98F3B0", GAME_MEMBER(function_98F3B0)},
    {EXE_ROW(fn::render::fn_98FB50), "auto_render", "function_98FB50", GAME_MEMBER(function_98FB50)},
    {EXE_ROW(fn::other::std_Locinfo_ctor_00990b60), "auto_render", "std_Locinfo_ctor", GAME_MEMBER(std_Locinfo_ctor)},
    {EXE_ROW(fn::other::std_runtime_error_copy_ctor_00990c20), "auto_render", "std_runtime_error_copy_ctor", GAME_MEMBER(std_runtime_error_copy_ctor)},
    {EXE_ROW(fn::other::std_ctype_char_ctor_00990c90), "auto_render", "std_ctype_char_ctor", GAME_MEMBER(std_ctype_char_ctor)},
    {s32(game::exe::fn::other::std_ctype_char_do_toupper_00990db0), "auto_render", "std_ctype_char_do_toupper", enter_990DB0},
    {EXE_ROW(fn::render::function_990E00), "auto_render", "function_990E00", GAME_STDCALL(function_990E00)},
    {EXE_ROW(fn::render::StdCtypeChar_RangeDispatch), "auto_render", "StdCtypeChar_RangeDispatch", GAME_MEMBER(StdCtypeChar_RangeDispatch)},
    {EXE_ROW(fn::render::function_990E40), "auto_render", "function_990E40", GAME_STDCALL(function_990E40)},
    {EXE_ROW(fn::render::function_990E80), "auto_render", "function_990E80", GAME_STDCALL(function_990E80)},
};
extern "C" const x32::Fn k3a_0098DD80 = GAME_MEMBER(function_98DD80); extern "C" void k3_0098DD80(x32::Cpu& c) { k3a_0098DD80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098F3B0 = GAME_MEMBER(function_98F3B0); extern "C" void k3_0098F3B0(x32::Cpu& c) { k3a_0098F3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098FB50 = GAME_MEMBER(function_98FB50); extern "C" void k3_0098FB50(x32::Cpu& c) { k3a_0098FB50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00990B60 = GAME_MEMBER(std_Locinfo_ctor); extern "C" void k3_00990B60(x32::Cpu& c) { k3a_00990B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00990C20 = GAME_MEMBER(std_runtime_error_copy_ctor); extern "C" void k3_00990C20(x32::Cpu& c) { k3a_00990C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00990C90 = GAME_MEMBER(std_ctype_char_ctor); extern "C" void k3_00990C90(x32::Cpu& c) { k3a_00990C90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
