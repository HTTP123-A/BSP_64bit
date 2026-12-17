// xmenuaad9a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenuaad9a0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuaad9a0e {
namespace {
// AAD9A0
void GuiMovie_DescribeProperties(GuiMovie* self, Object_2* object) {
    exe::GuiWidget_DescribeProperties(self, object);
    s32 secondPair = self->secondPair;
    Object_4 local{};
    local.field_0 = 0;
    local.field_4 = game::exe::var::strings::empty;
    TaggedValue taggedValue{};
    taggedValue.tag = 0;
    if (secondPair == 0) secondPair = game::exe::var::data::data_F8BD94;
    taggedValue.value = secondPair;
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_MovieName, taggedValue.tag, taggedValue.value});
    }
}

// AADF40
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_AADF40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    fpu.push(memory<float>(esp + 4));
    push(c, esi);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    esi = ecx;
    enter(c, esp, game::exe::fn::menu::updateWidget, game::exe::fn::menu::GuiMovie_Update + 0x10);  // GuiWidget_Update
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_GuiMovie_BindVideoTextures, game::exe::fn::menu::GuiMovie_Update + 0x17);  // GuiMovie_BindVideoTextures
    ecx = memory<u32>(esi + 0xF0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x2C);
    enter(c, esp, edx, game::exe::fn::menu::GuiMovie_Update + 0x24);
    eax = memory<u32>(esi + 0xF0);
    if (memory<u32>(eax + 4) == 0) goto atAADFA8;
    ecx = eax;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x20);
    enter(c, esp, eax, game::exe::fn::menu::GuiMovie_Update + 0x39);
    if (u8(eax) == 0) goto atAADFA1;
    if (memory<u32>(esi + 0xF8) == 0) goto atAADFA8;
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    enter(c, esp, eax, game::exe::fn::menu::GuiMovie_Update + 0x53);
    edx = memory<u32>(esi + 0xF8);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::menu::GuiMovie_Update + 0x5D);
    esi = pop(c);
    c.esp = esp + 8; return;
atAADFA1:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_UpdateSubtitles, game::exe::fn::menu::GuiMovie_Update + 0x68);  // GuiMovie_UpdateSubtitles
atAADFA8:
    esi = pop(c);
    c.esp = esp + 8; return;
}


// AAE0C0
// to polish: 9 places without a name
String* function_AAE0C0(String* string, String* string2, String* string3) {
    if (string != string2) {
        for (;;) {
            string3->assign(*string);
            auto* string4 = advance(string, 20);
            at<float>(string3, 8) = at<float>(string, 8);
            string3 = advance(string3, 20);
            at<float>(string3, -8) = at<float>(string4, -8);
            at<u8>(string3, -4) = at<u8>(string4, -4);
            at<u8>(string3, -3) = at<u8>(string4, -3);
            if (string4 == string2) break;
            string = string4;
        }
    }
    return string3;
}

// AAE130
// to polish: 15 places without a name
String* function_AAE130(String* string, String* string2, String* string3) {
    if (string != string2) {
        for (;;) {
            string3->assign(*string);
            auto* string4 = advance(string, 36);
            at<float>(string3, 8) = at<float>(string, 8);
            string3 = advance(string3, 36);
            at<float>(string3, -24) = at<float>(string4, -24);
            at<float>(string3, -20) = at<float>(string4, -20);
            at<float>(string3, -16) = at<float>(string4, -16);
            at<s32>(string3, -12) = at<s32>(string4, -12);
            at<u8>(string3, -8) = at<u8>(string4, -8);
            at<float>(string3, -4) = at<float>(string4, -4);
            if (string4 == string2) break;
            string = string4;
        }
    }
    return string3;
}

// AAE230
// to polish: 8 places without a name
String* function_AAE230(String* string, String* string2, String* string3) {
    if (string != string2) {
        do {
            string2 = advance(string2, -20);
            string3 = advance(string3, -20);
            string3->assign(*string2);
            at<float>(string3, 8) = at<float>(string2, 8);
            at<float>(string3, 12) = at<float>(string2, 12);
            at<u8>(string3, 16) = at<u8>(string2, 16);
            at<u8>(string3, 17) = at<u8>(string2, 17);
        } while (string2 != string);
    }
    return string3;
}

// AAE2A0
// to polish: 14 places without a name
String* function_AAE2A0(String* string, String* string2, String* string3) {
    if (string != string2) {
        do {
            string2 = advance(string2, -36);
            string3 = advance(string3, -36);
            string3->assign(*string2);
            at<float>(string3, 8) = at<float>(string2, 8);
            at<float>(string3, 12) = at<float>(string2, 12);
            at<float>(string3, 16) = at<float>(string2, 16);
            at<float>(string3, 20) = at<float>(string2, 20);
            at<s32>(string3, 24) = at<s32>(string2, 24);
            at<u8>(string3, 28) = at<u8>(string2, 28);
            at<float>(string3, 32) = at<float>(string2, 32);
        } while (string2 != string);
    }
    return string3;
}

// AAE3F0
// to polish: 7 places without a name
GuiStringRecord24* GuiStringRecord24_CopyConstruct(GuiStringRecord24* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<float>(string, 8);
    self->field_C = at<float>(string, 12);
    self->field_10 = at<float>(string, 16);
    self->field_14 = at<float>(string, 20);
    self->field_18 = at<s32>(string, 24);
    self->field_1C = at<u8>(string, 28);
    self->field_20 = at<float>(string, 32);
    return self;
}

// AAE520
// to polish: 8 places without a name
void function_AAE520(String* string, String* string2, String* string3) {
    while (string != string2) {
        string->assign(*string3);
        string = advance(string, 20);
        at<float>(string, -12) = at<float>(string3, 8);
        at<float>(string, -8) = at<float>(string3, 12);
        at<u8>(string, -4) = at<u8>(string3, 16);
        at<u8>(string, -3) = at<u8>(string3, 17);
    }
}

// AAE580
// to polish: 14 places without a name
void function_AAE580(String* string, String* string2, String* string3) {
    while (string != string2) {
        string->assign(*string3);
        string = advance(string, 36);
        at<float>(string, -28) = at<float>(string3, 8);
        at<float>(string, -24) = at<float>(string3, 12);
        at<float>(string, -20) = at<float>(string3, 16);
        at<float>(string, -16) = at<float>(string3, 20);
        at<s32>(string, -12) = at<s32>(string3, 24);
        at<u8>(string, -8) = at<u8>(string3, 28);
        at<float>(string, -4) = at<float>(string3, 32);
    }
}

// AAE5F0
s32 function_AAE5F0(String* string, String* string2, String* string3) {
    exe::function_AAE230(string, string2, string3);
    const s32 value = s32(addressOf(string2) - addressOf(string)) / 20;
    return s32(addressOf(string3)) - value * 20;
}

// AAE650
s32 function_AAE650(String* string, String* string2, String* string3) {
    exe::function_AAE2A0(string, string2, string3);
    const s32 value = s32(addressOf(string2) - addressOf(string)) / 36;
    return s32(addressOf(string3)) - value * 36;
}

// AAEB60
void function_AAEB60() {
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
    {EXE_ROW(fn::menu::GuiMovie_DescribeProperties), "auto_menu", "GuiMovie_DescribeProperties", GAME_MEMBER(GuiMovie_DescribeProperties)},
    {EXE_ROW(fn::menu::GuiMovie_Update), "auto_menu", "GuiMovie_Update", enter_AADF40},
    {EXE_ROW(fn::menu::fn_AAE0C0), "auto_menu", "function_AAE0C0", GAME_CDECL(function_AAE0C0)},
    {EXE_ROW(fn::menu::fn_AAE130), "auto_menu", "function_AAE130", GAME_CDECL(function_AAE130)},
    {EXE_ROW(fn::menu::fn_AAE230), "auto_menu", "function_AAE230", GAME_CDECL(function_AAE230)},
    {EXE_ROW(fn::menu::fn_AAE2A0), "auto_menu", "function_AAE2A0", GAME_CDECL(function_AAE2A0)},
    {EXE_ROW(fn::hud::BSP_GuiStringRecord24_CopyConstruct), "auto_menu", "GuiStringRecord24_CopyConstruct", GAME_MEMBER(GuiStringRecord24_CopyConstruct)},
    {EXE_ROW(fn::menu::fn_AAE520), "auto_menu", "function_AAE520", GAME_CDECL(function_AAE520)},
    {EXE_ROW(fn::menu::fn_AAE580), "auto_menu", "function_AAE580", GAME_CDECL(function_AAE580)},
    {EXE_ROW(fn::menu::function_AAE5F0), "auto_menu", "function_AAE5F0", GAME_CDECL(function_AAE5F0)},
    {EXE_ROW(fn::menu::function_AAE650), "auto_menu", "function_AAE650", GAME_CDECL(function_AAE650)},
    {EXE_ROW(fn::menu::fn_AAEB60), "auto_menu", "function_AAEB60", GAME_STDCALL(function_AAEB60)},
};
extern "C" const x32::Fn k3a_00AAE0C0 = GAME_CDECL(function_AAE0C0); extern "C" void k3_00AAE0C0(x32::Cpu& c) { k3a_00AAE0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAE130 = GAME_CDECL(function_AAE130); extern "C" void k3_00AAE130(x32::Cpu& c) { k3a_00AAE130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAE230 = GAME_CDECL(function_AAE230); extern "C" void k3_00AAE230(x32::Cpu& c) { k3a_00AAE230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAE2A0 = GAME_CDECL(function_AAE2A0); extern "C" void k3_00AAE2A0(x32::Cpu& c) { k3a_00AAE2A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAE3F0 = GAME_MEMBER(GuiStringRecord24_CopyConstruct); extern "C" void k3_00AAE3F0(x32::Cpu& c) { k3a_00AAE3F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAE520 = GAME_CDECL(function_AAE520); extern "C" void k3_00AAE520(x32::Cpu& c) { k3a_00AAE520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAE580 = GAME_CDECL(function_AAE580); extern "C" void k3_00AAE580(x32::Cpu& c) { k3a_00AAE580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AAEB60 = GAME_STDCALL(function_AAEB60); extern "C" void k3_00AAEB60(x32::Cpu& c) { k3a_00AAEB60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
