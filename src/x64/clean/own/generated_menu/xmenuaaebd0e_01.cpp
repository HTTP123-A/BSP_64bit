// xmenuaaebd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuaaebd0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuaaebd0e {
namespace {
// AAEBD0
void function_AAEBD0() {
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

// AAEC40
s32 function_AAEC40(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_AAE0C0(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 + value * 20;
}

// AAECA0
s32 function_AAECA0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_AAE130(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 36;
    return arg3 + value * 36;
}

// AAEE60
// to polish: 8 places without a name
String* function_AAEE60(String* self, String* string, String* string2, u32, u32, u32) {
    for (;;) {
        if (self == string) return string2;
        if (string2) {
            string2->length = 0;
            string2->characters.address = 0;
            string2->assign(*self);
            at<float>(string2, 8) = at<float>(self, 8);
            at<float>(string2, 12) = at<float>(self, 12);
            at<u8>(string2, 16) = at<u8>(self, 16);
            at<u8>(string2, 17) = at<u8>(self, 17);
        }
        string2 = advance(string2, 20);
        self = advance(self, 20);
    }
}

// AAF160
// to polish: 8 places without a name
void function_AAF160(String* self, u32 extra, String* string, u32, u32, u32) {
    for (;;) {
        if (extra == 0u) return;
        if (self) {
            self->length = 0;
            self->characters.address = 0;
            self->assign(*string);
            at<float>(self, 8) = at<float>(string, 8);
            at<float>(self, 12) = at<float>(string, 12);
            at<u8>(self, 16) = at<u8>(string, 16);
            at<u8>(self, 17) = at<u8>(string, 17);
        }
        --extra;
        self = advance(self, 20);
    }
}

// AAF4A0
String* function_AAF4A0(Object_4* self, String* string, u32 arg2, String* string2) {
    exe::function_AAF160(string, arg2, string2, self, string2, addressOf(self) & 0xFFFFFF00u);
    return advance(string, s32(arg2) * 20);
}

// AAF4E0
s32 function_AAF4E0(Object_5* self, s32 arg1, u32 arg2, GuiStringRecord24* guiStringRecord24) {
    exe::function_AAF240(arg1, arg2, guiStringRecord24, self, guiStringRecord24, addressOf(self) & 0xFFFFFF00u);
    return arg1 + s32(arg2 * 36);
}

// AAF580
Object_8* function_AAF580(Object_7* self, Object_8* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 result = exe::function_AAEC40(arg5, self->field_8, arg3);
        exe::STL_inst(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// AAF620
Object_10* function_AAF620(Object_9* self, Object_10* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 result = exe::function_AAECA0(arg5, self->field_8, arg3);
        exe::STL_inst_AAF120(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// AAF820
// to polish: 7 places without a name
void function_AAF820(Object_4* self, u32, String* string, u32 arg3, s32 arg4) {
    GuiStringRecord14 guiStringRecord14{};
    guiStringRecord14.field_18.address = addressOf(self);
    exe::GuiStringRecord14_CopyConstruct(&guiStringRecord14, arg4);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_C.address - addressOf(child_4)) / 20;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!child_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 20;
            value3 = value4;
        }
        if (u32(s32(maxItems(20)) - value3) < arg3) exe::function_AAEB60();
        s32 value5{};
        if (!child_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 20;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            const u32 value7 = s32(addressOf(child_8) - addressOf(string)) / 20;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 20;
                String* string2 = pointer<String>(s32(addressOf(child_8)) - value8);
                self->field_8.address = addressOf(exe::function_AAF6C0(self, string2, child_8, child_8));
                exe::function_AAF080(string, string2, child_8);
                exe::function_AAE520(string, advance(string, value8), &guiStringRecord14);
            }
            else {
                const s32 value9 = arg3 * 20;
                exe::function_AAF6C0(self, string, child_8, advance(string, value9));
                auto* child_82 = self->field_8.get();
                const s32 value10 = s32(addressOf(child_82) - addressOf(string)) / 20;
                exe::function_AAF4A0(self, child_82, s32(arg3) - value10, &guiStringRecord14);
                self->field_8.address = addressOf(advance(self->field_8.get(), value9));
                exe::function_AAE520(string, s32(self->field_8.address) - value9, &guiStringRecord14);
            }
        }
        else {
            const s32 value11 = value >> 1;
            u32 value12 = u32(s32(maxItems(20)) - value11) >= value ? u32(s32(value) + value11) : 0u;
            s32 value13{};
            if (!child_4) {
                value13 = 0;
            }
            else {
                const s32 value14 = s32(self->field_8.address - addressOf(child_4)) / 20;
                value13 = value14;
            }
            if (value12 < u32(value13 + s32(arg3))) value12 = exe::STL_Vector14hElements_Size(self) + s32(arg3);
            auto* allocate14hElements = exe::STL_Allocate14hElements(value12);
            auto* child_42 = self->field_4.get();
            guiStringRecord14.field_14 = 0;
            auto* result = exe::function_AAF4A0(self, exe::function_AAEE60(child_42, string, allocate14hElements, self, allocate14hElements, at<s32>(&guiStringRecord14, 20)), arg3, &guiStringRecord14);
            auto* child_83 = self->field_8.get();
            guiStringRecord14.field_14 = 0;
            exe::function_AAEE60(string, child_83, result, self, result, at<s32>(&guiStringRecord14, 20));
            auto* child_43 = self->field_4.get();
            s32 value15{};
            if (!child_43) {
                value15 = 0;
            }
            else {
                const s32 value16 = s32(self->field_8.address - addressOf(child_43)) / 20;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (child_43) {
                exe::STL_inst(child_43, self->field_8, self, result);
                exe::free(self->field_4);
            }
            self->field_C.address = addressOf(advance(allocate14hElements, s32(value12) * 20));
            self->field_8.address = addressOf(advance(allocate14hElements, value17 * 20));
            self->field_4.address = addressOf(allocate14hElements);
        }
    }
    as<String>(&guiStringRecord14)->destroy();
}

// AAFB20
void function_AAFB20(Object_5* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    GuiStringRecord24 guiStringRecord24{};
    guiStringRecord24.field_28.address = addressOf(self);
    exe::GuiStringRecord24_CopyConstruct(&guiStringRecord24, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 36;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 36;
            value3 = value4;
        }
        if (u32(s32(maxItems(36)) - value3) < arg3) exe::function_AAEBD0();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 36;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 36;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 36;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_AAF6F0(self, value9, value_8, value_8);
                exe::function_AAF0B0(arg2, value9, value_8);
                exe::function_AAE580(arg2, value8 + arg2, &guiStringRecord24);
            }
            else {
                const s32 value10 = arg3 * 36;
                exe::function_AAF6F0(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 36;
                exe::function_AAF4E0(self, value_82, s32(arg3) - value11, &guiStringRecord24);
                self->field_8 += value10;
                exe::function_AAE580(arg2, self->field_8 - value10, &guiStringRecord24);
            }
        }
        else {
            const s32 value12 = value >> 1;
            u32 value13 = u32(s32(maxItems(36)) - value12) >= value ? u32(s32(value) + value12) : 0u;
            s32 value14{};
            if (value_4 == 0) {
                value14 = 0;
            }
            else {
                const s32 value15 = (self->field_8 - value_4) / 36;
                value14 = value15;
            }
            if (value13 < u32(value14 + s32(arg3))) value13 = exe::STL_Vector24hElements_Size(self) + s32(arg3);
            const s32 allocate24hElements = exe::STL_Allocate24hElements(value13);
            const s32 value_42 = self->field_4;
            guiStringRecord24.field_24 = 0;
            const s32 result = exe::function_AAF4E0(self, exe::function_AAEF40(value_42, arg2, allocate24hElements, self, allocate24hElements, at<s32>(&guiStringRecord24, 36)), arg3, &guiStringRecord24);
            const s32 value_83 = self->field_8;
            guiStringRecord24.field_24 = 0;
            exe::function_AAEF40(arg2, value_83, result, self, result, at<s32>(&guiStringRecord24, 36));
            const s32 value_43 = self->field_4;
            s32 value16{};
            if (value_43 == 0) {
                value16 = 0;
            }
            else {
                const s32 value17 = (self->field_8 - value_43) / 36;
                value16 = value17;
            }
            const s32 value18 = s32(arg3) + value16;
            if (value_43 != 0) {
                exe::STL_inst_AAF120(value_43, self->field_8, self, result);
                exe::free(self->field_4);
            }
            self->field_C = allocate24hElements + s32(value13 * 36);
            self->field_8 = allocate24hElements + value18 * 36;
            self->field_4 = allocate24hElements;
        }
    }
    as<String>(&guiStringRecord24)->destroy();
}

// AAFE20
GuiMovie* GuiMovie_Construct(GuiMovie* self) {
    exe::UIContext_Construct(self, 10);
    self->local = kTable_GuiMovie;
    self->field_EC = 0;
    self->source = 0;
    self->field_F8 = 0;
    self->button = 0;
    self->secondPair = 0;
    self->subtitlesRunning = 0;
    self->field_105 = 0;
    self->subtitleText = 0;
    self->vector10c = 0;
    self->field_114 = 0;
    self->field_118 = 0;
    self->vector11c = 0;
    self->field_128 = 0;
    self->field_12C = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_AAEBD0), "auto_menu", "function_AAEBD0", GAME_STDCALL(function_AAEBD0)},
    {EXE_ROW(fn::menu::fn_AAEC40), "auto_menu", "function_AAEC40", GAME_CDECL(function_AAEC40)},
    {EXE_ROW(fn::menu::fn_AAECA0), "auto_menu", "function_AAECA0", GAME_CDECL(function_AAECA0)},
    {EXE_ROW(fn::menu::fn_AAEE60), "auto_menu", "function_AAEE60", GAME_REGISTERS(function_AAEE60)},
    {EXE_ROW(fn::menu::fn_AAF160), "auto_menu", "function_AAF160", GAME_REGISTERS(function_AAF160)},
    {EXE_ROW(fn::menu::fn_AAF4A0), "auto_menu", "function_AAF4A0", GAME_MEMBER(function_AAF4A0)},
    {EXE_ROW(fn::menu::fn_AAF4E0), "auto_menu", "function_AAF4E0", GAME_MEMBER(function_AAF4E0)},
    {EXE_ROW(fn::menu::fn_AAF580), "auto_menu", "function_AAF580", GAME_MEMBER(function_AAF580)},
    {EXE_ROW(fn::menu::fn_AAF620), "auto_menu", "function_AAF620", GAME_MEMBER(function_AAF620)},
    {EXE_ROW(fn::menu::fn_AAF820), "auto_menu", "function_AAF820", GAME_MEMBER(function_AAF820)},
    {EXE_ROW(fn::menu::fn_AAFB20), "auto_menu", "function_AAFB20", GAME_MEMBER(function_AAFB20)},
    {EXE_ROW(fn::menu::GuiMovie_Construct), "auto_menu", "GuiMovie_Construct", GAME_MEMBER(GuiMovie_Construct)},
};
extern "C" const x32::Fn k3a_00AAEBD0 = GAME_STDCALL(function_AAEBD0); extern "C" void k3_00AAEBD0(x32::Cpu& c) { k3a_00AAEBD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAEC40 = GAME_CDECL(function_AAEC40); extern "C" void k3_00AAEC40(x32::Cpu& c) { k3a_00AAEC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAECA0 = GAME_CDECL(function_AAECA0); extern "C" void k3_00AAECA0(x32::Cpu& c) { k3a_00AAECA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAEE60 = GAME_REGISTERS(function_AAEE60); extern "C" void k3_00AAEE60(x32::Cpu& c) { k3a_00AAEE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAF160 = GAME_REGISTERS(function_AAF160); extern "C" void k3_00AAF160(x32::Cpu& c) { k3a_00AAF160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAF4A0 = GAME_MEMBER(function_AAF4A0); extern "C" void k3_00AAF4A0(x32::Cpu& c) { k3a_00AAF4A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAF4E0 = GAME_MEMBER(function_AAF4E0); extern "C" void k3_00AAF4E0(x32::Cpu& c) { k3a_00AAF4E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAF580 = GAME_MEMBER(function_AAF580); extern "C" void k3_00AAF580(x32::Cpu& c) { k3a_00AAF580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAF620 = GAME_MEMBER(function_AAF620); extern "C" void k3_00AAF620(x32::Cpu& c) { k3a_00AAF620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAF820 = GAME_MEMBER(function_AAF820); extern "C" void k3_00AAF820(x32::Cpu& c) { k3a_00AAF820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAFB20 = GAME_MEMBER(function_AAFB20); extern "C" void k3_00AAFB20(x32::Cpu& c) { k3a_00AAFB20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
