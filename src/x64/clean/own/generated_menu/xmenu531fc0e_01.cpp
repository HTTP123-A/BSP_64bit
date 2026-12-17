// xmenu531fc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu531fc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu531fc0e {
namespace {
// 531FC0
Object_1* function_531FC0(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_1>(allocate(80u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* menuPromptRecord = &allocate2->field_8;
    if (menuPromptRecord) exe::MenuPromptRecord_CopyConstruct(menuPromptRecord, arg3);
    return allocate2;
}

// 532360
// to be polished: plain form, because: address of the frame
void enter_532360(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    goto at532360;
at530A60:
    x0 = {};
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEC380));
    word10 = esi;
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0x25D), right = 0, result = u8(left - right); zero = result == 0; }
    eax = 1;
    wordC = x0.u[0];
    word8 = eax;
    if (zero) goto at530AAC;
    ecx = memory<u32>(esi + 0x28);
    fpu.push(memory<float>(ecx + 0x114));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    word8 = 2;
    part<float>(wordC, 0) = float(fpu.pop());
at530AAC:
    if (memory<u8>(esi + 0x25F) == 0) goto at530AD4;
    edx = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(edx + 0x114));
    word8 += eax;
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    part<float>(wordC, 0) = float(fpu.pop());
at530AD4:
    if (memory<u8>(esi + 0x260) == 0) goto at530AFC;
    ecx = memory<u32>(esi + 0x34);
    fpu.push(memory<float>(ecx + 0x114));
    word8 += eax;
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    part<float>(wordC, 0) = float(fpu.pop());
at530AFC:
    if (memory<u8>(esi + 0x25E) == 0) goto at530B24;
    edx = memory<u32>(esi + 0x2C);
    fpu[0] = fpu.div(memory<float>(edx + 0x114), fpu[0]);
    word8 += eax;
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    goto at530B26;
at530B24:
     fpu.drop();
at530B26:
    ecx = memory<u32>(esi + 0x38);
    enter(c, entry - 0x10, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MenuPromptWidgetListener_SetToggle + 0x13E);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    { const u8 left = memory<u8>(esi + 0x25D), right = 0, result = u8(left - right); zero = result == 0; }
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC, 0));
    fpu[0] = fpu.div(fpu[0], part<s32>(word8, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    part<float>(word8, 0) = float(fpu[0]);
    if (zero) goto at530B80;
    word14 = ecx;
    ecx = memory<u32>(esi + 0x28);
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x14, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::hud::BSP_MenuPromptWidgetListener_SetToggle + 0x169);  // GuiWidget_SetLocalX
    eax = memory<u32>(esi + 0x28);
    fpu.push(memory<float>(eax + 0x114));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word8, 0) = float(fpu.pop());
    goto at530B82;
at530B80:
     fpu.drop();
at530B82:
    if (memory<u8>(esi + 0x25F) == 0) goto at530BBE;
    fpu.push(part<float>(word8, 0));
    word14 = ecx;
    ecx = memory<u32>(esi + 0x30);
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x14, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::hud::BSP_MenuPromptWidgetListener_SetToggle + 0x1AB);  // GuiWidget_SetLocalX
    ecx = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(ecx + 0x114));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word8, 0));
    part<float>(word8, 0) = float(fpu.pop());
at530BBE:
    if (memory<u8>(esi + 0x260) == 0) goto at530BFA;
    fpu.push(part<float>(word8, 0));
    word14 = ecx;
    ecx = memory<u32>(esi + 0x34);
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x14, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::hud::BSP_MenuPromptWidgetListener_SetToggle + 0x1E7);  // GuiWidget_SetLocalX
    edx = memory<u32>(esi + 0x34);
    fpu.push(memory<float>(edx + 0x114));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word8, 0));
    part<float>(word8, 0) = float(fpu.pop());
at530BFA:
    if (memory<u8>(esi + 0x25E) == 0) goto at530C13;
    fpu.push(part<float>(word8, 0));
    word14 = ecx;
    ecx = memory<u32>(esi + 0x2C);
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x14, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::hud::BSP_MenuPromptWidgetListener_SetToggle + 0x223);  // GuiWidget_SetLocalX
at530C13:
    esi = word10;
    c.esp = entry + 4; return;
at532360:
    word14 = ebx;
    word18 = ebp;
    word1C = esi;
    esi = ecx;
    setLow(eax, memory<u8>(esi + 5));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    word20 = edi;
    if (zero) goto at532386;
    ecx = memory<u32>(esi + 0x24);
    word24 = 0;
    enter(c, entry - 0x24, game::exe::fn::hud::BSP_GuiListbox_SetListener, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x1A);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x24);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x60);
    word24 = 0;
    enter(c, entry - 0x24, edx, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x26);
at532386:
    if (memory<u8>(esi + 0x25C) != 0) goto at5323A0;
    eax = memory<u32>(game::exe::var::theGame);
    setLow(eax, memory<u8>(eax + 0x634));
    memory<u8>(esi + 0x261) = u8(u8(eax));
at5323A0:
    ebp = 6;
    memory<u32>(esi + 0x258) = ebp;
    goto at5323B0;
at5323B0:
    eax = memory<u32>(esi + 0x258);
    ecx = eax + eax * 8;
    if (memory<u32>(esi + ecx * 8 + 0x68) != 0) goto at5323CD;
    eax += 0xFFFFFFFFu;
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esi + 0x258) = eax;
    if (!less) goto at5323B0;
at5323CD:
    ecx = 0;
    { const u32 left = memory<u32>(esi + 0x258), right = ecx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u8>(esi + 0x25C) = u8(0);
    if (less) goto at53240F;
    edx = esi + 0x68;
at5323E1:
    eax = memory<u32>(edx);
    if (eax == 1) goto at5323F6;
    if (eax == 2) goto at5323F6;
    if (eax == 4) goto at5323F6;
    eax = 0;
    goto at5323FB;
at5323F6:
    eax = 1;
at5323FB:
    memory<u8>(esi + 0x25C) = u8(memory<u8>(esi + 0x25C) | u8(eax));
    ecx += 1;
    edx += 0x48u;
    if (s32(ecx) <= s32(memory<u32>(esi + 0x258))) goto at5323E1;
at53240F:
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(ecx + 0x1FE4) != 0) goto at532478;
    if (memory<u32>(game::exe::var::view) == 0) goto at532478;
    if (memory<u8>(esi + 0x25C) == 0) goto at53245D;
    setLow(ebx, memory<u8>(esi + 0x261));
    word24 = 1;
    word28 = 0;
    memory<u8>(esi + 0x25C) = u8(0);
    ecx = memory<u32>(game::exe::var::theGame);
    word2C = 1;
    enter(c, entry - 0x2C, game::exe::fn::session::setCinematic, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0xEE);  // Game_SetCinematicMode
    memory<u8>(esi + 0x25C) = u8(1);
    memory<u8>(esi + 0x261) = u8(u8(ebx));
    goto at532478;
at53245D:
    eax = memory<u8>(esi + 0x261);
    setLow(edx, memory<u8>(ecx + 0x634));
    if (u8(eax) == u8(edx)) goto at532478;
    word24 = 1;
    word28 = 0;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::session::setCinematic, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x118);  // Game_SetCinematicMode
at532478:
    if (memory<u32>(esi + 0x258) != 0xFFFFFFFFu) goto at53256A;
    if (memory<u32>(esi + 0x280) <= 0) goto at532535;
    eax = memory<u32>(esi + 0x27C);
    edi = memory<u32>(eax);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    ebx = esi + 0x278;
    if (!zero) goto at5324A9;
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x149);  // LIBCRT_unmatched_00bf6713
at5324A9:
    edx = memory<u8>(edi + 0x48);
    edi += 8;
    word24 = edx;
    ebp = (entry - 0x2C);
    eax = edi + 0x38;
    { const u32 left = ebp, right = eax, result = u32(left - right); zero = result == 0; }
    word10 = (entry - 0x2C);
    word2C = 0;
    word28 = 0;
    if (zero) goto at5324F5;
    eax = memory<u32>(eax);
    word30 = 1;
    word34 = eax;
    ecx = ebp;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x17B);  // NativeString_Resize
    if (memory<u32>(edi + 0x38) == 0) goto at5324F5;
    ecx = word2C;
    edx = memory<u32>(edi + 0x3C);
    eax = word28;
    word30 = ecx;
    word34 = edx;
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x192);  // _memcpy
at5324F5:
    ecx = memory<u32>(edi + 0x34);
    fpu.push(memory<float>(edi + 0x30));
    eax = memory<u32>(edi + 0xC);
    word30 = ecx;
    word34 = ecx;
    ecx = memory<u32>(edi + 8);
    part<float>(word34, 0) = float(fpu.pop());
    edx = edi + 0x10;
    word38 = edx;
    edx = memory<u32>(edi + 0x44);
    word3C = 0;
    word40 = eax;
    word44 = ecx;
    word48 = edi;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::menuPromptScreen::raise, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x1BA);  // MenuPromptScreen_Raise
    eax = memory<u32>(ebx + 4);
    eax = memory<u32>(eax);
    word24 = eax;
    word28 = ebx;
    ecx = entry - 0x10;
    word2C = ecx;
    ecx = ebx;
    enter(c, entry - 0x2C, game::exe::fn::menu::fn_531F10, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x1CD);
    edi = word20;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    c.esp = entry + 4; return;
at532535:
    word24 = 0;
    word28 = 0x1Cu;
    enter(c, entry - 0x28, game::exe::fn::input::get, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x1DE);  // InputManager_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::input::setContext, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x1E5);  // InputManager_SetContextLevel
    if (memory<u8>(esi + 5) == 0) goto at532554;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x1C);
    ecx = esi;
    enter(c, entry - 0x20, eax, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x1F4);
at532554:
    memory<u8>(esi + 4) = u8(0);
    memory<u8>(esi + 5) = u8(0);
    ecx = esi;
    edi = word20;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    { leaveTo(c, entry, game::exe::fn::screen::commitVisibility); return; }  // FrontEndScreen_CommitVisibility
at53256A:
    word24 = 5;
    word28 = 0x1Cu;
    enter(c, entry - 0x28, game::exe::fn::input::get, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x213);  // InputManager_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::input::setContext, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x21A);  // InputManager_SetContextLevel
    ecx = esi;
    memory<u8>(esi + 4) = u8(1);
    memory<u8>(esi + 5) = u8(1);
    enter(c, entry - 0x20, game::exe::fn::screen::commitVisibility, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x229);  // FrontEndScreen_CommitVisibility
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x18);
    ecx = esi;
    enter(c, entry - 0x20, eax, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x232);
    eax = memory<u32>(esi + 0x258);
    ecx = eax + eax * 8;
    edi = esi + ecx * 8 + 0x60;
    ecx = memory<u32>(game::exe::var::timer);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x20);
    eax = entry - 0x10;
    word24 = eax;
    enter(c, entry - 0x24, edx, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x251);
    ecx = memory<u32>(eax);
    memory<u32>(edi + 0x20) = ecx;
    edx = memory<u32>(eax + 4);
    memory<u32>(edi + 0x24) = edx;
    ecx = memory<u32>(eax + 8);
    memory<u32>(edi + 0x28) = ecx;
    edx = memory<u32>(eax + 0xC);
    word24 = 1;
    eax = edi + 0x10;
    memory<u32>(edi + 0x2C) = edx;
    ecx = memory<u32>(esi + 0x1C);
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x276);  // GuiText_SetLocalisedSource
    ecx = memory<u32>(esi + 0x20);
    word24 = 1;
    word28 = edi;
    enter(c, entry - 0x28, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x281);  // GuiText_SetLocalisedSource
    if (memory<u32>(game::exe::var::view) != 0) goto at5325F9;
    ecx = memory<u32>(esi + 0x38);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x84);
    word24 = 0;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x299);
at5325F9:
    eax = memory<u32>(edi + 8);
    if (eax != 1) goto at53260A;
    memory<u8>(esi + 0x260) = u8(0);
    goto at532655;
at53260A:
    if (eax != 2) goto at53262D;
    memory<u8>(esi + 0x25D) = u8(0);
    memory<u8>(esi + 0x25E) = u8(0);
    memory<u8>(esi + 0x25F) = u8(1);
    memory<u8>(esi + 0x260) = u8(0);
    goto at53266A;
at53262D:
    if (eax != 3) goto at532649;
    memory<u8>(esi + 0x25D) = u8(0);
    memory<u8>(esi + 0x25E) = u8(0);
    memory<u8>(esi + 0x260) = u8(0);
    goto at532663;
at532649:
    if (eax != 4) goto at53266A;
    memory<u8>(esi + 0x260) = u8(1);
at532655:
    memory<u8>(esi + 0x25E) = u8(1);
    memory<u8>(esi + 0x25D) = u8(1);
at532663:
    memory<u8>(esi + 0x25F) = u8(0);
at53266A:
    ecx = memory<u32>(esi + 0x28);
    enter(c, entry - 0x20, game::exe::fn::menu::removeButtons, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x312);  // TextContext_ClearGlyphChildren
    ecx = memory<u32>(esi + 0x28);
    word24 = 1;
    word28 = game::exe::var::strings::empty;
    enter(c, entry - 0x28, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x321);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2C);
    enter(c, entry - 0x20, game::exe::fn::menu::removeButtons, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x329);  // TextContext_ClearGlyphChildren
    ecx = memory<u32>(esi + 0x2C);
    word24 = 1;
    word28 = game::exe::var::strings::empty;
    enter(c, entry - 0x28, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x338);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x30);
    enter(c, entry - 0x20, game::exe::fn::menu::removeButtons, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x340);  // TextContext_ClearGlyphChildren
    ecx = memory<u32>(esi + 0x30);
    word24 = 1;
    word28 = game::exe::var::strings::empty;
    enter(c, entry - 0x28, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x34F);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x34);
    enter(c, entry - 0x20, game::exe::fn::menu::removeButtons, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x357);  // TextContext_ClearGlyphChildren
    ecx = memory<u32>(esi + 0x34);
    word24 = 1;
    word28 = game::exe::var::strings::empty;
    enter(c, entry - 0x28, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x366);  // GuiText_SetLocalisedCString
    if (memory<u32>(esi + 0x258) != ebp) goto at532739;
    edi = memory<u32>(esi + 0x264);
    edi += 4;
    edi = edi << 4;
    ecx = memory<u32>(edi + esi + 4);
    edi += esi;
    if (ecx == 0) goto at5326F1;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (eax > 5) goto at5326F6;
at5326F1:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x396);  // LIBCRT_unmatched_00bf6713
at5326F6:
    ecx = memory<u32>(edi + 4);
    ecx += 0x28u;
    word24 = 1;
    word28 = ecx;
    ecx = memory<u32>(esi + 0x28);
    enter(c, entry - 0x28, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x3A7);  // GuiText_SetLocalisedSource
    edi = memory<u32>(esi + 0x264);
    edi += 4;
    edi = edi << 4;
    ecx = memory<u32>(edi + esi + 4);
    edi += esi;
    if (ecx == 0) goto at532729;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (eax > ebp) goto at53272E;
at532729:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x3CE);  // LIBCRT_unmatched_00bf6713
at53272E:
    edx = memory<u32>(edi + 4);
    word24 = 1;
    edx += 0x30u;
    word28 = edx;
    goto at5327AC;
at532739:
    ebp = memory<u32>(esi + 0x264);
    ebp += 4;
    ebp = ebp << 4;
    eax = memory<u32>(ebp + esi + 4);
    ebp += esi;
    if (eax == 0) goto at532759;
    ecx = memory<u32>(ebp + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 3)); ecx = result; zero = result == 0; }
    if (!zero) goto at53275E;
at532759:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x3FE);  // LIBCRT_unmatched_00bf6713
at53275E:
    edx = memory<u32>(ebp + 4);
    ecx = memory<u32>(esi + 0x28);
    word24 = 1;
    word28 = edx;
    enter(c, entry - 0x28, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x40C);  // GuiText_SetLocalisedSource
    edi = memory<u32>(edi + 8);
    ebp = memory<u32>(esi + 0x264);
    edi -= 4;
    { const u32 old = edi, result = u32(0 - old); edi = result; carry = old != 0; }
    edi = carry ? 0xFFFFFFFFu : 0;
    ebp += 4;
    ebp = ebp << 4;
    eax = memory<u32>(ebp + esi + 4);
    ebp += esi;
    edi &= 0xFFFFFFFDu;
    edi += 4;
    if (eax == 0) goto at53279E;
    ecx = memory<u32>(ebp + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (edi < ecx) goto at5327A3;
at53279E:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x443);  // LIBCRT_unmatched_00bf6713
at5327A3:
    eax = memory<u32>(ebp + 4);
    word24 = 1;
    ecx = eax + edi * 8;
    word28 = ecx;
at5327AC:
    ecx = memory<u32>(esi + 0x2C);
    enter(c, entry - 0x28, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x454);  // GuiText_SetLocalisedSource
    edi = memory<u32>(esi + 0x264);
    edi += 4;
    edi = edi << 4;
    ecx = memory<u32>(edi + esi + 4);
    edi += esi;
    if (ecx == 0) goto at5327D7;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (eax > 2) goto at5327DC;
at5327D7:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x47C);  // LIBCRT_unmatched_00bf6713
at5327DC:
    edx = memory<u32>(edi + 4);
    ecx = memory<u32>(esi + 0x30);
    word24 = 1;
    edx += 0x10u;
    word28 = edx;
    enter(c, entry - 0x28, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x48D);  // GuiText_SetLocalisedSource
    edi = memory<u32>(esi + 0x264);
    edi += 4;
    edi = edi << 4;
    ecx = memory<u32>(edi + esi + 4);
    edi += esi;
    if (ecx == 0) goto at532810;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (eax > 3) goto at532815;
at532810:
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x4B5);  // LIBCRT_unmatched_00bf6713
at532815:
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(esi + 0x34);
    word24 = 1;
    eax += 0x18u;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x4C6);  // GuiText_SetLocalisedSource
    ecx = memory<u32>(esi + 0x28);
    eax = memory<u8>(esi + 0x25D);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    word24 = eax;
    enter(c, entry - 0x24, edx, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x4D8);
    ecx = memory<u32>(esi + 0x2C);
    edx = memory<u8>(esi + 0x25E);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    word24 = edx;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x4EA);
    ecx = memory<u32>(esi + 0x30);
    eax = memory<u8>(esi + 0x25F);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    word24 = eax;
    enter(c, entry - 0x24, edx, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x4FC);
    ecx = memory<u32>(esi + 0x34);
    edx = memory<u8>(esi + 0x260);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    word24 = edx;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x50E);
    if (memory<u32>(esi + 0x264) != 0) goto at5329AC;
    ecx = memory<u32>(esi + 0x24);
    word24 = 0;
    enter(c, entry - 0x24, game::exe::fn::hud::BSP_GuiListbox_SetListener, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x525);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x24);
    enter(c, entry - 0x20, game::exe::fn::hud::BSP_GuiListbox_ClearItems, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x52D);  // GuiListbox_ClearItems
    if (memory<u8>(esi + 0x25D) == 0) goto at5328B1;
    ecx = memory<u32>(esi + 0x28);
    word24 = ecx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::hud::BSP_MenuPromptScreen_PrepareButton, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x541);  // MenuPromptScreen_PrepareButton
    edx = memory<u32>(esi + 0x28);
    ecx = memory<u32>(esi + 0x24);
    word24 = 0;
    word28 = 0;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x551);  // GuiListbox_InsertRow
at5328B1:
    if (memory<u8>(esi + 0x25F) == 0) goto at5328D5;
    eax = memory<u32>(esi + 0x30);
    word24 = eax;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::hud::BSP_MenuPromptScreen_PrepareButton, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x565);  // MenuPromptScreen_PrepareButton
    ecx = memory<u32>(esi + 0x30);
    word24 = 0;
    word28 = 0;
    word2C = ecx;
    ecx = memory<u32>(esi + 0x24);
    enter(c, entry - 0x2C, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x575);  // GuiListbox_InsertRow
at5328D5:
    if (memory<u8>(esi + 0x260) == 0) goto at5328F9;
    edx = memory<u32>(esi + 0x34);
    word24 = edx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::hud::BSP_MenuPromptScreen_PrepareButton, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x589);  // MenuPromptScreen_PrepareButton
    eax = memory<u32>(esi + 0x34);
    ecx = memory<u32>(esi + 0x24);
    word24 = 0;
    word28 = 0;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x599);  // GuiListbox_InsertRow
at5328F9:
    if (memory<u8>(esi + 0x25E) == 0) goto at53291D;
    ecx = memory<u32>(esi + 0x2C);
    word24 = ecx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::hud::BSP_MenuPromptScreen_PrepareButton, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x5AD);  // MenuPromptScreen_PrepareButton
    edx = memory<u32>(esi + 0x2C);
    ecx = memory<u32>(esi + 0x24);
    word24 = 0;
    word28 = 0;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x5BD);  // GuiListbox_InsertRow
at53291D:
    ebp = memory<u32>(esi + 0x270);
    { const u32 left = memory<u32>(esi + 0x26C), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = esi + 0x268;
    if (carry || zero) goto at532936;
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x5D6);  // LIBCRT_unmatched_00bf6713
at532936:
    ebx = memory<u32>(edi + 4);
    if (ebx <= memory<u32>(edi + 8)) goto at532943;
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x5E3);  // LIBCRT_unmatched_00bf6713
at532943:
    word24 = ebp;
    word28 = edi;
    word2C = ebx;
    word30 = edi;
    eax = entry - 0x10;
    word34 = eax;
    ecx = edi;
    enter(c, entry - 0x34, game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x5F3);  // STL_CheckedNativeStringVector_EraseRange_004954f0
    eax = memory<u32>(esi + 0x284);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x24);
    if (zero) goto at532973;
    word24 = eax;
    enter(c, entry - 0x24, game::exe::fn::listbox::selectRow, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x607);  // GuiListbox_SelectIndex
    memory<u32>(esi + 0x284) = 0xFFFFFFFFu;
    goto at532987;
at532973:
    enter(c, entry - 0x20, game::exe::fn::other::fn_A9AC50, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x618);
    ecx = memory<u32>(eax + 8);
    ecx -= 1;
    word24 = ecx;
    ecx = memory<u32>(esi + 0x24);
    enter(c, entry - 0x24, game::exe::fn::listbox::selectRow, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x627);  // GuiListbox_SelectIndex
at532987:
    ecx = memory<u32>(esi + 0x24);
    word24 = game::exe::fn::other::BSP_FrontEnd_ReadActions_4C_4D_4A;
    enter(c, entry - 0x24, game::exe::fn::camera::BSP_GuiListbox_SetInputFilter, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x634);  // GuiListbox_SetInputFilter
    ecx = memory<u32>(esi + 0x24);
    edx = esi + 8;
    word24 = edx;
    enter(c, entry - 0x24, game::exe::fn::hud::BSP_GuiListbox_SetListener, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x640);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x24);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x60);
    word24 = 1;
    enter(c, entry - 0x24, edx, game::exe::fn::hud::BSP_MenuPromptScreen_Refresh + 0x64C);
at5329AC:
    edi = word20;
    ecx = esi;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    goto at530A60;
}

// 532CB0
// to polish: 4 places without a name
u8* MenuPromptScreen_WidgetEvent(MenuPromptScreen* self, Object_5* object) {
    auto* result = callVirtual<u8*>(object, 23);
    if (result != pointer<u8>(0x3)) return result;
    callVirtual(object, 19, {1.0f});
    auto* child_F0 = object->field_F0.get();
    if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E18E74);
    if (*child_F0 == 167) {
        if (self->field_250 == 0) return child_F0;
        return exe::MenuPromptScreen_Complete(advance(self, -16), 3);
    }
    auto* child_F02 = object->field_F0.get();
    if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E18E74);
    if (*child_F02 == 162) {
        if (self->field_24F != 0) return exe::MenuPromptScreen_Complete(advance(self, -16), 2);
        if (self->field_24D != 0) return exe::MenuPromptScreen_Complete(advance(self, -16), 1);
    }
    else {
        auto* child_F03 = object->field_F0.get();
        if (!child_F03) child_F03 = pointer<u8>(game::exe::var::data::data_E18E74);
        if (*child_F03 == 163) {
            auto* complete = exe::MenuPromptScreen_Complete(advance(self, -16), 0);
            return complete;
        }
    }
    return child_F02;
}

// 533120
MenuPromptScreen* MenuPromptScreen_Construct(MenuPromptScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->widgetListenerVtable = kTable_BriefingScreen;
    self->listListenerVtable = kTable_MenuPromptScreen;
    self->listener = kTable_BriefingScreen_;
    void* p = &self->stringVectors;
    self->vtable = kTable_MenuPromptScreen_;
    self->widgetListenerVtable = kText__0_S;
    self->listListenerVtable = kText_S;
    self->listener = kTable_MenuPromptScreen__;
    self->wanted = 1;
    exe::function_BF7CD1(p, 16, 2, kFunction_4322C0, kFunction_NativeStringVector_DestroyStorage);
    exe::function_BF7CD1(&self->slots, 72, 7, kFunction_MenuPromptRecord_Construct, kFunction_MenuPromptRecord_Destroy);
    self->field_26C = 0;
    self->field_270 = 0;
    self->field_274 = 0;
    auto* object = &self->queue;
    object->field_4 = exe::function_530E30();
    object->field_8 = 0;
    String string{};
    string.construct(pointer<char>(kText_globals_yes));
    auto* characters = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string.construct(pointer<char>(kText_globals_no));
    auto* characters2 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters2) {
        const s32 value2 = string.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value2, 1);
    }
    string.construct(pointer<char>(kText_globals_accept));
    auto* characters3 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters3) {
        const s32 value3 = string.length + 1;
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value3, 1);
    }
    string.construct(pointer<char>(kText_globals_restartmission));
    auto* characters4 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters4) {
        const s32 value4 = string.length + 1;
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters4, value4, 1);
    }
    string.construct(pointer<char>(kText_globals_exittomenu));
    auto* characters5 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters5) {
        const s32 value5 = string.length + 1;
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters5, value5, 1);
    }
    string.construct(pointer<char>(kText_globals_exitgame));
    auto* characters6 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters6) {
        const s32 value6 = string.length + 1;
        auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters6, value6, 1);
    }
    string.construct(pointer<char>(kText_globals_back));
    auto* characters7 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters7) {
        const s32 value7 = string.length + 1;
        auto* singleton7 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters7, value7, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_yes));
    auto* characters8 = string.characters.get();
    void* p2 = &self->field_50;
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters8) {
        const s32 value8 = string.length + 1;
        auto* singleton8 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters8, value8, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_no));
    auto* characters9 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters9) {
        const s32 value9 = string.length + 1;
        auto* singleton9 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters9, value9, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_accept));
    auto* characters10 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters10) {
        const s32 value10 = string.length + 1;
        auto* singleton10 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters10, value10, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_restartmission));
    auto* characters11 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters11) {
        const s32 value11 = string.length + 1;
        auto* singleton11 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters11, value11, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_exittomenu));
    auto* characters12 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters12) {
        const s32 value12 = string.length + 1;
        auto* singleton12 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, characters12, value12, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_exitgame));
    auto* characters13 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters13) {
        const s32 value13 = string.length + 1;
        auto* singleton13 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, characters13, value13, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_back));
    auto* characters14 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters14) {
        const s32 value14 = string.length + 1;
        auto* singleton14 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, characters14, value14, 1);
    }
    self->field_284 = -1;
    self->field_288 = 0;
    return self;
}

// 53C740
void FrameStatsScreen_Register(FrameStatsScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_Fps));
    self->minFps18.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_PG_1p_Text));
    self->guiText_20.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_1_Text));
    self->guiText_24.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_1s_Text));
    self->guiText_28.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_2p_Text));
    self->guiText_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_2_Text));
    self->guiText_30.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_2s_Text));
    self->guiText_34.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_3p_Text));
    self->guiText_38.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_3_Text));
    self->guiText_3C.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_3s_Text));
    self->guiText_40.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_4p_Text));
    self->guiText_44.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_4_Text));
    self->guiText_48.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_4s_Text));
    self->guiText_4C.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_5p_Text));
    self->guiText_50.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_5_Text));
    self->guiText_54.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_5s_Text));
    self->guiText_58.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_6p_Text));
    self->guiText_5C.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_6_Text));
    self->guiText_60.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_PG_6s_Text));
    self->guiText_64.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Fps_Text));
    self->maxFps1c.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_MinFps_Text));
    self->guiText_18.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_MaxFps_Text));
    self->guiText_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Warning_Text));
    self->groups20.address = addressOf(exe::GuiWidget_FindChildByName(self->minFps18, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_Fingerprint_Text));
    const s32 data = exe::FingerprintPayload_GetData(exe::FingerprintPayload_GetSingleton(0));
    exe::GuiText_SetLocalisedCString(exe::GuiWidget_FindChildByName(self->minFps18, &string2, 1), -1, data, 1);
    string2.destroy();
}

// 53D290
void function_53D290(Object_13* self, s32 arg1) {
    self->field_28 = arg1;
}

// 53D5B0
s32 function_53D5B0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 48u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 48)));
}

// 53DD90
// to be polished: plain form, because: plain form asked for
void enter_53DD90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_HudFreeCameraScreen_Enter;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word54 = ebx;
    word58 = esi;
    esi = ecx;
    ebx = 0;
    { const u32 left = memory<u32>(esi + 0x24), right = ebx, result = u32(left - right); zero = result == 0; }
    word5C = edi;
    if (!zero) goto at53DE85;
    word60 = 0x384u;
    enter(c, entry - 0x60, game::exe::fn::memory::takeBytes, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0x32);  // operator_new
    word64 = 0x384u;
    edi = eax;
    word68 = ebx;
    word6C = edi;
    enter(c, entry - 0x6C, game::exe::fn::other::memset, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0x40);  // _memset
    word50 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at53DDE8;
    ecx = edi;
    enter(c, entry - 0x5C, game::exe::fn::camera::BSP_CameraMover_ConstructBase, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0x56);  // CameraMover_ConstructBase
    goto at53DDEA;
at53DDE8:
    eax = 0;
at53DDEA:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x24) = eax;
    edx = memory<u32>(game::exe::var::theGame);
    ecx = entry - 0x4C;
    word60 = ecx;
    word4C = x1.u[0];
    word48 = x0.u[0];
    word44 = x0.u[0];
    word40 = x0.u[0];
    word3C = x0.u[0];
    word38 = x1.u[0];
    word34 = x0.u[0];
    word30 = x0.u[0];
    word2C = x0.u[0];
    word28 = x0.u[0];
    word24 = x1.u[0];
    word20 = x0.u[0];
    word1C = x0.u[0];
    word18 = x0.u[0];
    word14 = x0.u[0];
    word10 = x1.u[0];
    ecx = memory<u32>(edx + 0x19CC);
    word64 = ecx;
    word68 = ebx;
    ecx = eax;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x68, game::exe::fn::entity::enterScene, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0xEA);  // EntityPlaceAndCommit
    ecx = memory<u32>(esi + 0x24);
    edx = esi + 8;
    enter(c, entry - 0x5C, game::exe::fn::entity::watch, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0xF5);  // Observer_RegisterPair
at53DE85:
    if (memory<u8>(game::exe::var::data::data_E192A9) == u8(ebx)) goto at53DE9A;
    memory<u8>(game::exe::var::data::data_E192A9) = u8(u8(ebx));
    word60 = game::exe::var::data::data_E192B0;
    goto at53DEBA;
at53DE9A:
    edx = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(edx + 0x19FC);
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto at53DEB3;
    ecx = edi;
    enter(c, entry - 0x5C, game::exe::fn::node::refreshWorld, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0x123);  // Transform_RefreshWorldMatrix
at53DEB3:
    edi += 0xF0u;
    word60 = edi;
at53DEBA:
    ecx = memory<u32>(esi + 0x24);
    ecx += 0x74u;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0x135);  // Matrix_Copy4x4X87
    eax = esi + 0x5C;
    word60 = eax;
    ecx = esi + 0x58;
    word64 = ecx;
    ecx = memory<u32>(esi + 0x24);
    edx = esi + 0x54;
    ecx += 0x74u;
    enter(c, entry - 0x64, game::exe::fn::matrix::extractNormalizedBasisAngles, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0x14B);  // Matrix_ExtractNormalizedBasisAngles
    eax = memory<u32>(esi + 0x24);
    edi = memory<u32>(eax + 0x48);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(eax + 0xC8) = u8(u8(ebx));
    memory<u8>(eax + 0x10C) = u8(u8(ebx));
    if (zero) goto at53DEFF;
at53DEF1:
    ecx = edi;
    enter(c, entry - 0x5C, game::exe::fn::entity::forgetWorld, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0x168);  // SceneNode_InvalidateSubtreePose
    edi = memory<u32>(edi + 0x44);
    if (edi != ebx) goto at53DEF1;
at53DEFF:
    edx = memory<u32>(esi + 0x24);
    ecx = memory<u32>(game::exe::var::theGame);
    word60 = edx;
    enter(c, entry - 0x60, game::exe::fn::camera::BSP_Game_SetCameraMover, game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter + 0x17E);  // Game_SetCameraMover
    x0 = {};
    ecx = wordC;
    edi = word5C;
    memory<u32>(esi + 0x38) = x0.u[0];
    memory<u32>(esi + 0x3C) = x0.u[0];
    memory<u32>(esi + 0x40) = x0.u[0];
    memory<u32>(esi + 0x44) = x0.u[0];
    memory<u32>(esi + 0x48) = x0.u[0];
    esi = word58;
    ebx = word54;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 53E300
Object_16* TMPL_Rec30_CopyConstruct(Object_16* self, Object_17* object) {
    auto* string = as<String>(advance(self, 28));
    self->field_0 = object->field_0;
    auto* string2 = &object->field_1C;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    const s32 global_CE221C = g_CE221C;
    self->field_24 = 0;
    const s32 value_24 = object->field_24;
    if (value_24 != 0) {
        self->field_24 = value_24;
        call(u32(global_CE221C), 0, {value_24 + 4});
    }
    self->field_28 = 0;
    const s32 value_28 = object->field_28;
    if (value_28 != 0) {
        self->field_28 = value_28;
        call(u32(global_CE221C), 0, {value_28 + 4});
    }
    self->field_2C = 0;
    const s32 value_2C = object->field_2C;
    if (value_2C != 0) {
        self->field_2C = value_2C;
        call(u32(global_CE221C), 0, {value_2C + 4});
    }
    return self;
}

// 53E6F0
s32 TMPL_CopyBackward_N30(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 48;
    const s32 value2 = arg3 - value * 48;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 48;
            exe::TMPL_Rec30_Assign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 53E7E0
void function_53E7E0() {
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

// 53E9D0
void function_53E9D0(s32 i, s32 arg2, s32 arg3) {
    for (; i != arg2; i += 48) exe::TMPL_Rec30_Assign(i, arg3);
}

// ---- functions whose arguments come in registers
void enter_53C740(Cpu& c) { enterPrivate(c, 0, [&] { return FrameStatsScreen_Register(incoming<FrameStatsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_531FC0), "auto_menu", "function_531FC0", GAME_STDCALL(function_531FC0)},
    {s32(game::exe::fn::hud::BSP_MenuPromptScreen_Refresh), "auto_menu", "MenuPromptScreen_Refresh", enter_532360},
    {EXE_ROW(fn::menu::MenuPromptScreen_WidgetEvent), "auto_menu", "MenuPromptScreen_WidgetEvent", GAME_MEMBER(MenuPromptScreen_WidgetEvent)},
    {EXE_ROW(fn::menu::MenuPromptScreen_Construct), "auto_menu", "MenuPromptScreen_Construct", GAME_MEMBER(MenuPromptScreen_Construct)},
    {s32(game::exe::fn::app::BSP_FrameStatsScreen_Register), "auto_menu", "FrameStatsScreen_Register", enter_53C740},
    {EXE_ROW(fn::menu::fn_53D290), "auto_menu", "function_53D290", GAME_MEMBER(function_53D290)},
    {EXE_ROW(fn::menu::fn_53D5B0), "auto_menu", "function_53D5B0", GAME_MEMBER(function_53D5B0)},
    {s32(game::exe::fn::camera::BSP_HudFreeCameraScreen_Enter), "auto_menu", "HudFreeCameraScreen_Enter", enter_53DD90},
    {EXE_ROW(fn::other::TMPL_Rec30_CopyConstruct_0053e300), "auto_menu", "TMPL_Rec30_CopyConstruct", GAME_MEMBER(TMPL_Rec30_CopyConstruct)},
    {EXE_ROW(fn::menu::TMPL_CopyBackward_N30), "auto_menu", "TMPL_CopyBackward_N30", GAME_CDECL(TMPL_CopyBackward_N30)},
    {EXE_ROW(fn::menu::fn_53E7E0), "auto_menu", "function_53E7E0", GAME_STDCALL(function_53E7E0)},
    {EXE_ROW(fn::menu::fn_53E9D0), "auto_menu", "function_53E9D0", GAME_CDECL(function_53E9D0)},
};
extern "C" const x32::Fn k3a_0053D5B0 = GAME_MEMBER(function_53D5B0); extern "C" void k3_0053D5B0(x32::Cpu& c) { k3a_0053D5B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053E300 = GAME_MEMBER(TMPL_Rec30_CopyConstruct); extern "C" void k3_0053E300(x32::Cpu& c) { k3a_0053E300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053E7E0 = GAME_STDCALL(function_53E7E0); extern "C" void k3_0053E7E0(x32::Cpu& c) { k3a_0053E7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0053E9D0 = GAME_CDECL(function_53E9D0); extern "C" void k3_0053E9D0(x32::Cpu& c) { k3a_0053E9D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00532360 = &::game::xmenu531fc0e::enter_532360; extern "C" void k3_00532360(x32::Cpu& c) { k3a_00532360(c); }   // K3 direct target (batch 6: adapter of this module)
