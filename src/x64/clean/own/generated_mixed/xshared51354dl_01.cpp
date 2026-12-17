// xshared51354dl_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared51354dl_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared51354dl {
namespace {
// 51CDE0
// to be polished: plain form, because: plain form asked for
void enter_51CDE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_BriefingScreen_Enter);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x64u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    push(c, edi);
    ecx = 3;
    enter(c, esp, game::exe::fn::app::BSP_FrontEndFrame_SetSelection, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2E);  // FrontEndFrame_SetSelection
    ecx = memory<u32>(esi + 0x14);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    ebp = 1;
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3E);
    ebx = 0;
    push(c, ebp);
    push(c, 8);
    ecx = esp + 0x20;
    memory<u32>(esi + 0x54) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x57);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at51CE54;
    ecx = memory<u32>(esp + 0x18);
    ecx += ebp;
    push(c, ecx);
    push(c, game::exe::var::text::BRIEFING);  // "BRIEFING"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x71);  // _memcpy
    esp += 0xCu;
at51CE54:
    ecx = esp + 0x18;
    memory<u32>(esp + 0x7C) = ebx;
    enter(c, esp, game::exe::fn::frontEndFrame::setTitle, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x81);  // FrontEndFrame_SetTitle
    ecx = memory<u32>(esp + 0x1C);
    edi |= 0xFFFFFFFFu;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CE86;
    eax = memory<u32>(esp + 0x18);
    push(c, ebp);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA6);  // SizedStoragePool_ReturnBlock
at51CE86:
    edx = esi + 0xD8;
    push(c, edx);
    ecx = esi + 0x12C;
    enter(c, esp, game::exe::fn::other::STL_BriefingPageMap_Index_0051cc90, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB8);  // STL_BriefingPageMap_Index_0051cc90
    eax = memory<u32>(eax);
    memory<u32>(esi + 0x28) = eax;
    if (memory<u8>(game::exe::var::data::allLayersShowOnePage) != 0) goto at51D13E;
    push(c, game::exe::var::text::Duel_Group);  // "Duel_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD8);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x28);
    push(c, ebp);
    eax = esp + 0x3C;
    push(c, eax);
    memory<u32>(esp + 0x84) = ebp;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xED);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xF7);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CEF9;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x112);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x119);  // SizedStoragePool_ReturnBlock
at51CEF9:
    push(c, game::exe::var::text::Escort_Group);  // "Escort_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x127);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 2;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x140);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x14A);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CF4C;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x165);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x16C);  // SizedStoragePool_ReturnBlock
at51CF4C:
    push(c, game::exe::var::text::Siege_Group);  // "Siege_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x17A);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 3;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x193);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x19D);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CF9F;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1B8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1BF);  // SizedStoragePool_ReturnBlock
at51CF9F:
    push(c, game::exe::var::text::Competitive_Group);  // "Competitive_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1CD);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 4;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1E6);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x1F0);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51CFF2;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x20B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x212);  // SizedStoragePool_ReturnBlock
at51CFF2:
    push(c, game::exe::var::text::Island_Capture_Group);  // "Island_Capture_Group"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x220);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esp + 0x84) = 5;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x239);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x243);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51D045;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x25E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x265);  // SizedStoragePool_ReturnBlock
at51D045:
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x270);  // Game_GetEffectiveGameMode
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    ecx = esp + 0x38;
    if (!zero) goto at51D076;
    push(c, game::exe::var::text::Duel_Group);  // "Duel_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x283);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 6;
    push(c, ecx);
    goto at51D0B8;
at51D076:
    if (eax != 5) goto at51D098;
    push(c, game::exe::var::text::Escort_Group);  // "Escort_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2A5);  // NativeString_Assign
    push(c, ebp);
    edx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 7;
    push(c, edx);
    goto at51D0B8;
at51D098:
    if (eax != 6) goto at51D0E7;
    push(c, game::exe::var::text::Siege_Group);  // "Siege_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2C7);  // NativeString_Assign
    push(c, ebp);
    eax = esp + 0x3C;
    memory<u32>(esp + 0x80) = 8;
    push(c, eax);
at51D0B8:
    ecx = memory<u32>(esi + 0x28);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2E0);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x20) = eax;
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51D141;
    ecx = memory<u32>(esp + 0x38);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x2FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x305);  // SizedStoragePool_ReturnBlock
    goto at51D141;
at51D0E7:
    if (eax != 7) goto at51D109;
    push(c, game::exe::var::text::Competitive_Group);  // "Competitive_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x316);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 9;
    push(c, ecx);
    goto at51D124;
at51D109:
    push(c, game::exe::var::text::Island_Capture_Group);  // "Island_Capture_Group"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x333);  // NativeString_Assign
    push(c, ebp);
    edx = esp + 0x3C;
    memory<u32>(esp + 0x80) = 0xAu;
    push(c, edx);
at51D124:
    ecx = memory<u32>(esi + 0x28);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x34C);  // GuiWidget_FindChildByName
    ecx = esp + 0x38;
    memory<u32>(esi + 0x20) = eax;
    memory<u32>(esp + 0x7C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x35C);  // NativeString_DestroyStorage
    goto at51D141;
at51D13E:
    memory<u32>(esi + 0x20) = eax;
at51D141:
    push(c, ebp);
    push(c, 0xBu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x375);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at51D173;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::BG_01_Group);  // "BG_01_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x390);  // _memcpy
    esp += 0xCu;
at51D173:
    ecx = memory<u32>(esi + 0x20);
    push(c, ebp);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x84) = 0xBu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3AC);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x24) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at51D1B1;
    ecx = memory<u32>(esp + 0x18);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3D1);  // SizedStoragePool_ReturnBlock
at51D1B1:
    ecx = memory<u32>(esi + 0x28);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3DC);
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3E7);
    fpu.push(1.0);
    eax = memory<u32>(esi + 0x20);
    ecx = memory<u32>(eax + 0x4C);
    push(c, ebp);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x3F9);  // SceneNode_SetVisibilityFactor
    push(c, ebp);
    push(c, 0x15u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x40D);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at51D20B;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::n1_pri_objective_Group);  // "1_pri_objective_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x428);  // _memcpy
    esp += 0xCu;
at51D20B:
    push(c, ebp);
    push(c, 0xBu);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x84) = 0xCu;
    memory<u32>(esp + 0x30) = ebx;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x44A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebx) goto at51D248;
    edx = memory<u32>(esp + 0x28);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::n1_pri_Group);  // "1_pri_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x465);  // _memcpy
    esp += 0xCu;
at51D248:
    ecx = memory<u32>(esi + 0x20);
    push(c, ebx);
    eax = esp + 0x24;
    push(c, eax);
    memory<u8>(esp + 0x84) = u8(0xDu);
    memory<u32>(esi + 0x4C) = ebp;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x481);  // GuiWidget_FindChildByName
    ebp = eax;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10) = ebp;
    if (zero) goto at51D557;
at51D270:
    push(c, 1);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x49F);  // GuiWidget_FindChildByName
    ebx = eax;
    eax = memory<u32>(esi + 0x30);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x18) = ebx;
    if (!zero) goto at51D290;
    edx = 0;
    goto at51D298;
at51D290:
    edx = memory<u32>(esi + 0x34);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at51D298:
    if (eax == 0) goto at51D2B5;
    ecx = memory<u32>(esi + 0x38);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at51D2B5;
    eax = memory<u32>(esi + 0x34);
    memory<u32>(eax) = ebp;
    eax += 4;
    memory<u32>(esi + 0x34) = eax;
    goto at51D2D5;
at51D2B5:
    edi = memory<u32>(esi + 0x34);
    if (eax <= edi) goto at51D2C1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x4E1);  // LIBCRT_unmatched_00bf6713
at51D2C1:
    edx = esp + 0x10;
    push(c, edx);
    push(c, edi);
    ecx = esi + 0x2C;
    push(c, ecx);
    eax = esp + 0x6C;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_51C5F0, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x4F5);
at51D2D5:
    edx = memory<u32>(esi + 0x40);
    if (edx != 0) goto at51D2E0;
    ecx = 0;
    goto at51D2E8;
at51D2E0:
    ecx = memory<u32>(esi + 0x44);
    ecx -= edx;
    ecx = u32(s32(ecx) >> 2);
at51D2E8:
    if (edx == 0) goto at51D305;
    eax = memory<u32>(esi + 0x48);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ecx >= eax) goto at51D305;
    eax = memory<u32>(esi + 0x44);
    memory<u32>(eax) = ebx;
    eax += 4;
    memory<u32>(esi + 0x44) = eax;
    goto at51D325;
at51D305:
    edi = memory<u32>(esi + 0x44);
    if (edx <= edi) goto at51D311;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x531);  // LIBCRT_unmatched_00bf6713
at51D311:
    ecx = esp + 0x18;
    push(c, ecx);
    push(c, edi);
    ecx = esi + 0x3C;
    push(c, ecx);
    edx = esp + 0x74;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::fn_51C5F0, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x545);
at51D325:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x551);
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x55C);
    memory<u32>(esi + 0x4C) += 1;
    push(c, 1);
    edi = 0;
    push(c, 0x14u);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x577);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x34);
    { const u32 left = ebx, right = edi, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x30);
    if (zero) goto at51D375;
    eax = ebp + 1;
    push(c, eax);
    push(c, game::exe::var::text::pri_objective_Group);  // "_pri_objective_Group"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x592);  // _memcpy
    esp += 0xCu;
at51D375:
    ecx = memory<u32>(esi + 0x4C);
    push(c, ecx);
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x80) = u8(0xEu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x5AA);  // NativeString_FromInt
    edx = esp + 0x30;
    push(c, edx);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x5C3);  // NativeString_Concat
    edi = eax;
    edx = esp + 0x20;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x10u);
    if (zero) goto at51D3D9;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x5DE);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D3D9;
    eax = memory<u32>(esp + 0x20);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x24);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x5F6);  // _memcpy
    esp += 0xCu;
at51D3D9:
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xFu);
    if (zero) goto at51D3FD;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x616);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x61D);  // SizedStoragePool_ReturnBlock
at51D3FD:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xEu);
    if (zero) goto at51D421;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x63A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x641);  // SizedStoragePool_ReturnBlock
at51D421:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D43D;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x656);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x65D);  // SizedStoragePool_ReturnBlock
at51D43D:
    eax = 0;
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x44) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x674);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ebx); zero = result == 0; }
    ebp = memory<u32>(esp + 0x38);
    if (zero) goto at51D472;
    eax = ebp + 1;
    push(c, eax);
    push(c, game::exe::var::text::pri_Group);  // "_pri_Group"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x68F);  // _memcpy
    esp += 0xCu;
at51D472:
    ecx = memory<u32>(esi + 0x4C);
    push(c, ecx);
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x80) = u8(0x11u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x6A7);  // NativeString_FromInt
    edx = esp + 0x38;
    push(c, edx);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0x12u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x6C0);  // NativeString_Concat
    edi = eax;
    edx = esp + 0x28;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x13u);
    if (zero) goto at51D4D6;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x6DB);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D4D6;
    eax = memory<u32>(esp + 0x28);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x2C);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x6F3);  // _memcpy
    esp += 0xCu;
at51D4D6:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x12u);
    if (zero) goto at51D4FA;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x713);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x71A);  // SizedStoragePool_ReturnBlock
at51D4FA:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x11u);
    if (zero) goto at51D51E;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x737);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x73E);  // SizedStoragePool_ReturnBlock
at51D51E:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D53A;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x753);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x75A);  // SizedStoragePool_ReturnBlock
at51D53A:
    ecx = memory<u32>(esi + 0x20);
    push(c, 0);
    eax = esp + 0x24;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x769);  // GuiWidget_FindChildByName
    ebp = eax;
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0x10) = ebp;
    if (!zero) goto at51D270;
at51D557:
    memory<u32>(esi + 0x4C) += 0xFFFFFFFFu;
    ebx = 0;
    push(c, ebx);
    push(c, 0x15u);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x789);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at51D584;
    ecx = memory<u32>(esp + 0x20);
    push(c, ecx);
    push(c, game::exe::var::text::n1_sec_objective_Group);  // "1_sec_objective_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7A1);  // _memcpy
    esp += 0xCu;
at51D584:
    push(c, ebx);
    push(c, 0xBu);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7B0);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebx) goto at51D5AB;
    edx = memory<u32>(esp + 0x28);
    push(c, edx);
    push(c, game::exe::var::text::n1_sec_Group);  // "1_sec_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7C8);  // _memcpy
    esp += 0xCu;
at51D5AB:
    ecx = memory<u32>(esi + 0x20);
    push(c, ebx);
    eax = esp + 0x24;
    push(c, eax);
    memory<u32>(esi + 0x50) = 1;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7E0);  // GuiWidget_FindChildByName
    edi = eax;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10) = edi;
    if (zero) goto at51D8BF;
at51D5CE:
    push(c, 1);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x7FD);  // GuiWidget_FindChildByName
    edx = memory<u32>(edi);
    ebp = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    memory<u32>(esp + 0x1C) = ebp;
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x80E);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x81A);
    eax = memory<u32>(esi + 0x30);
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = esi + 0x2C;
    if (!zero) goto at51D608;
    edx = 0;
    goto at51D610;
at51D608:
    edx = memory<u32>(ebx + 8);
    edx -= eax;
    edx = u32(s32(edx) >> 2);
at51D610:
    if (eax == 0) goto at51D62D;
    ecx = memory<u32>(ebx + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (edx >= ecx) goto at51D62D;
    eax = memory<u32>(ebx + 8);
    memory<u32>(eax) = edi;
    eax += 4;
    memory<u32>(ebx + 8) = eax;
    goto at51D64C;
at51D62D:
    edi = memory<u32>(ebx + 8);
    if (eax <= edi) goto at51D639;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x859);  // LIBCRT_unmatched_00bf6713
at51D639:
    ecx = esp + 0x10;
    push(c, ecx);
    push(c, edi);
    push(c, ebx);
    edx = esp + 0x74;
    push(c, edx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::fn_51C5F0, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x86C);
at51D64C:
    edx = memory<u32>(esi + 0x40);
    { const u32 result = u32(edx); zero = result == 0; }
    ebx = esi + 0x3C;
    if (!zero) goto at51D65A;
    ecx = 0;
    goto at51D662;
at51D65A:
    ecx = memory<u32>(ebx + 8);
    ecx -= edx;
    ecx = u32(s32(ecx) >> 2);
at51D662:
    if (edx == 0) goto at51D67F;
    eax = memory<u32>(ebx + 0xC);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ecx >= eax) goto at51D67F;
    eax = memory<u32>(ebx + 8);
    memory<u32>(eax) = ebp;
    eax += 4;
    memory<u32>(ebx + 8) = eax;
    goto at51D69E;
at51D67F:
    edi = memory<u32>(ebx + 8);
    if (edx <= edi) goto at51D68B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x8AB);  // LIBCRT_unmatched_00bf6713
at51D68B:
    eax = esp + 0x18;
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::fn_51C5F0, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x8BE);
at51D69E:
    memory<u32>(esi + 0x50) += 1;
    push(c, 1);
    edi = 0;
    push(c, 0x14u);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = edi;
    memory<u32>(esp + 0x44) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x8D9);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x3C);
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x38);
    if (zero) goto at51D6D7;
    edx = ebx + 1;
    push(c, edx);
    push(c, game::exe::var::text::sec_objective_Group);  // "_sec_objective_Group"
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x8F4);  // _memcpy
    esp += 0xCu;
at51D6D7:
    eax = memory<u32>(esi + 0x50);
    push(c, eax);
    ecx = esp + 0x54;
    memory<u8>(esp + 0x80) = u8(0x14u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x90C);  // NativeString_FromInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x5C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0x15u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x925);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x20;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x16u);
    if (zero) goto at51D73D;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x942);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D73D;
    ecx = memory<u32>(esp + 0x20);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x24);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x95A);  // _memcpy
    esp += 0xCu;
at51D73D:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x15u);
    if (zero) goto at51D761;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x97A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x981);  // SizedStoragePool_ReturnBlock
at51D761:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x14u);
    if (zero) goto at51D785;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x99E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9A5);  // SizedStoragePool_ReturnBlock
at51D785:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D7A1;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9BA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9C1);  // SizedStoragePool_ReturnBlock
at51D7A1:
    push(c, 1);
    edi = 0;
    push(c, 0xAu);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9D8);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x34);
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x30);
    if (zero) goto at51D7D6;
    ecx = ebx + 1;
    push(c, ecx);
    push(c, game::exe::var::text::sec_Group);  // "_sec_Group"
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0x9F3);  // _memcpy
    esp += 0xCu;
at51D7D6:
    edx = memory<u32>(esi + 0x4C);
    push(c, edx);
    ecx = esp + 0x44;
    memory<u8>(esp + 0x80) = u8(0x17u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA0B);  // NativeString_FromInt
    ecx = esp + 0x30;
    push(c, ecx);
    edx = esp + 0x4C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x84) = u8(0x18u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA24);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x28;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x19u);
    if (zero) goto at51D83C;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA41);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at51D83C;
    ecx = memory<u32>(esp + 0x28);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x2C);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA59);  // _memcpy
    esp += 0xCu;
at51D83C:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x18u);
    if (zero) goto at51D860;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA79);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA80);  // SizedStoragePool_ReturnBlock
at51D860:
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x17u);
    if (zero) goto at51D884;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xA9D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAA4);  // SizedStoragePool_ReturnBlock
at51D884:
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D8A0;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAB9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAC0);  // SizedStoragePool_ReturnBlock
at51D8A0:
    push(c, 0);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xACF);  // GuiWidget_FindChildByName
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x10) = edi;
    if (!zero) goto at51D5CE;
    ebx = 0;
at51D8BF:
    ecx = memory<u32>(esi + 0x18);
    memory<u32>(esi + 0x50) += 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_ClearRows, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAEB);  // GuiListbox_ClearRows
    ecx = memory<u32>(esi + 0x18);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xAF7);
    ebp = 0;
    if (s32(memory<u32>(esi + 0x4C)) <= s32(ebx)) goto at51DAF1;
at51D8E2:
    ecx = memory<u32>(esi + 0x1C);
    push(c, ebx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB0B);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB18);  // GuiListbox_InsertRow
    push(c, 1);
    push(c, game::exe::var::text::PRIMARY_OBJECTIVE);  // "PRIMARY OBJECTIVE"
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB26);  // GuiText_SetLocalisedCString
    if (ebp != ebx) goto at51D9EA;
    eax = memory<u32>(esi + 0x30);
    if (eax == ebx) goto at51D91F;
    ecx = memory<u32>(esi + 0x34);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at51D924;
at51D91F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB44);  // LIBCRT_unmatched_00bf6713
at51D924:
    edx = memory<u32>(esi + 0x30);
    fpu.push(1.0);
    eax = memory<u32>(edx);
    ecx = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB59);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB6E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == ebx) goto at51D96C;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Text);  // "Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xB89);  // _memcpy
    esp += 0xCu;
at51D96C:
    eax = memory<u32>(esi + 0x30);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x1Au);
    if (zero) goto at51D982;
    edx = memory<u32>(esi + 0x34);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at51D987;
at51D982:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBA7);  // LIBCRT_unmatched_00bf6713
at51D987:
    eax = memory<u32>(esi + 0x30);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBB6);  // GuiWidget_FindChildByNameSuffix
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBC1);
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51D9C5;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBDE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBE5);  // SizedStoragePool_ReturnBlock
at51D9C5:
    eax = memory<u32>(esi + 0x40);
    if (eax == ebx) goto at51D9D6;
    ecx = memory<u32>(esi + 0x44);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at51D9DB;
at51D9D6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xBFB);  // LIBCRT_unmatched_00bf6713
at51D9DB:
    edx = memory<u32>(esi + 0x40);
    fpu.push(1.0);
    eax = memory<u32>(edx);
    ecx = memory<u32>(eax + 0x4C);
    goto at51DADA;
at51D9EA:
    ecx = memory<u32>(esi + 0x30);
    if (ecx == ebx) goto at51D9FD;
    eax = memory<u32>(esi + 0x34);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at51DA02;
at51D9FD:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC22);  // LIBCRT_unmatched_00bf6713
at51DA02:
    ecx = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    edi = ebp * 4;
    edx = memory<u32>(edi + ecx);
    ecx = memory<u32>(edx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC43);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC58);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at51DA56;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Text);  // "Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC73);  // _memcpy
    esp += 0xCu;
at51DA56:
    ecx = memory<u32>(esi + 0x30);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x1Bu);
    if (zero) goto at51DA6E;
    eax = memory<u32>(esi + 0x34);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at51DA73;
at51DA6E:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xC93);  // LIBCRT_unmatched_00bf6713
at51DA73:
    eax = memory<u32>(esi + 0x30);
    ecx = memory<u32>(eax + edi);
    eax += edi;
    edx = esp + 0x30;
    push(c, edx);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCA5);  // GuiWidget_FindChildByNameSuffix
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCAF);
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51DAB3;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCCC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCD3);  // SizedStoragePool_ReturnBlock
at51DAB3:
    ecx = memory<u32>(esi + 0x40);
    if (ecx == ebx) goto at51DAC6;
    eax = memory<u32>(esi + 0x44);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at51DACB;
at51DAC6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xCEB);  // LIBCRT_unmatched_00bf6713
at51DACB:
    ecx = memory<u32>(esi + 0x40);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    edx = memory<u32>(ecx + edi);
    ecx = memory<u32>(edx + 0x4C);
at51DADA:
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD05);  // SceneNode_SetVisibilityFactor
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x4C))) goto at51D8E2;
at51DAF1:
    ebp = 0;
    if (s32(memory<u32>(esi + 0x50)) <= s32(ebx)) goto at51DC33;
    esp = esp;
at51DB00:
    ecx = memory<u32>(esi + 0x1C);
    push(c, ebx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD29);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD36);  // GuiListbox_InsertRow
    push(c, 1);
    push(c, game::exe::var::text::SECONDARY_OBJECTIVE);  // "SECONDARY OBJECTIVE"
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD44);  // GuiText_SetLocalisedCString
    edi = memory<u32>(esi + 0x4C);
    ecx = memory<u32>(esi + 0x30);
    edi += ebp;
    if (ecx == ebx) goto at51DB3C;
    eax = memory<u32>(esi + 0x34);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at51DB41;
at51DB3C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD61);  // LIBCRT_unmatched_00bf6713
at51DB41:
    eax = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    ecx = memory<u32>(eax + edi * 4);
    ecx = memory<u32>(ecx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD7B);  // SceneNode_SetVisibilityFactor
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xD90);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at51DB8E;
    edx = memory<u32>(esp + 0x30);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::Text);  // "Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xDAB);  // _memcpy
    esp += 0xCu;
at51DB8E:
    edi = memory<u32>(esi + 0x4C);
    ecx = memory<u32>(esi + 0x30);
    edi += ebp;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0x1Cu);
    if (zero) goto at51DBAB;
    eax = memory<u32>(esi + 0x34);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at51DBB0;
at51DBAB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xDD0);  // LIBCRT_unmatched_00bf6713
at51DBB0:
    eax = memory<u32>(esi + 0x30);
    ecx = esp + 0x30;
    eax = eax + edi * 4;
    push(c, ecx);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_FindChildByNameSuffix, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xDE2);  // GuiWidget_FindChildByNameSuffix
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xDEC);
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xDu);
    if (zero) goto at51DBF0;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE09);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE10);  // SizedStoragePool_ReturnBlock
at51DBF0:
    edi = memory<u32>(esi + 0x4C);
    ecx = memory<u32>(esi + 0x40);
    edi += ebp;
    if (ecx == ebx) goto at51DC08;
    eax = memory<u32>(esi + 0x44);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at51DC0D;
at51DC08:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE2D);  // LIBCRT_unmatched_00bf6713
at51DC0D:
    ecx = memory<u32>(esi + 0x40);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    edx = memory<u32>(ecx + edi * 4);
    ecx = memory<u32>(edx + 0x4C);
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE47);  // SceneNode_SetVisibilityFactor
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x50))) goto at51DB00;
at51DC33:
    ecx = memory<u32>(esi + 0x1C);
    push(c, ebx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE5C);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE69);  // GuiListbox_InsertRow
    push(c, 1);
    push(c, game::exe::var::text::BACK);  // "BACK"
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE77);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x18);
    push(c, 1);
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_ScrollBy, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE81);  // GuiListbox_ScrollBy
    ecx = memory<u32>(esi + 0x18);
    push(c, ebx);
    enter(c, esp, game::exe::fn::listbox::selectRow, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE8A);  // GuiListbox_SelectIndex
    ecx = memory<u32>(esi + 0x18);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x80);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xE99);
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xCu);
    if (zero) goto at51DC9D;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xEB6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xEBD);  // SizedStoragePool_ReturnBlock
at51DC9D:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x7C) = 0xFFFFFFFFu;
    if (zero) goto at51DCC4;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xEDD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_BriefingScreen_Enter + 0xEE4);  // SizedStoragePool_ReturnBlock
at51DCC4:
    ecx = memory<u32>(esp + 0x74);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_BriefingScreen_Enter), "auto_mixed", "BriefingScreen_Enter", enter_51CDE0},
};
const bool installed = install(rows);
}  // namespace
}
