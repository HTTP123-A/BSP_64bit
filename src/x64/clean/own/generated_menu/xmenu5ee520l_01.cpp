// xmenu5ee520l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5ee520l_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5ee520l {
namespace {
// 5EE520
// to be polished: plain form, because: plain form asked for
void enter_5EE520(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_HudObjectivesScreen_RefreshRows);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x5Cu;
    push(c, ebx);
    edx = ecx;
    ecx = memory<u32>(edx + 0x54);
    push(c, ebp);
    ebp = edx + 0x50;
    ebx = 0;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    push(c, esi);
    push(c, edi);
    memory<u32>(esp + 0x18) = edx;
    if (!zero) goto at5EE558;
    eax = 0;
    goto at5EE560;
at5EE558:
    eax = memory<u32>(ebp + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at5EE560:
    esi = memory<u32>(edx + 0x60);
    if (eax <= esi) goto at5EE588;
    if (ecx == ebx) goto at5EE577;
    eax = memory<u32>(ebp + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at5EE57C;
at5EE577:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x5C);  // LIBCRT_unmatched_00bf6713
at5EE57C:
    eax = memory<u32>(ebp + 4);
    ecx = memory<u32>(eax + esi * 4);
    memory<u32>(esp + 0x28) = ecx;
    goto at5EE58C;
at5EE588:
    memory<u32>(esp + 0x28) = ebx;
at5EE58C:
    edi = memory<u32>(ebp + 8);
    { const u32 left = memory<u32>(ebp + 4), right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x1C) = 0xFFFFFFFFu;
    if (carry || zero) goto at5EE5A1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x81);  // LIBCRT_unmatched_00bf6713
at5EE5A1:
    esi = memory<u32>(ebp + 4);
    if (esi <= memory<u32>(ebp + 8)) goto at5EE5AE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x8E);  // LIBCRT_unmatched_00bf6713
at5EE5AE:
    push(c, edi);
    push(c, ebp);
    push(c, esi);
    push(c, ebp);
    edx = esp + 0x44;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::fn_5EDD70, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x9E);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    ecx = memory<u32>(eax + ecx * 4 + 0x21A4);
    enter(c, esp, game::exe::fn::menu::fn_8DA180, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0xB5);
    esi = eax;
    memory<u32>(esp + 0x30) = esi;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x20) = ebx;
at5EE5E3:
    eax = memory<u32>(esi + 4);
    ebx = memory<u32>(eax);
    goto at5EE5F0;
at5EE5F0:
    if (ebx == memory<u32>(esi + 4)) goto at5EE68B;
    edi = memory<u32>(ebx + 8);
    ecx = edi;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, game::exe::fn::script::BSP_Objective_IsShownInHud, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0xE7);  // Objective_IsShownInHud
    if (u8(eax) == 0) goto at5EE67A;
    eax = memory<u32>(esp + 0x20);
    if (memory<u32>(edi + 0x18) != eax) goto at5EE67A;
    edx = memory<u32>(ebp + 4);
    if (edx != 0) goto at5EE61F;
    ecx = 0;
    goto at5EE627;
at5EE61F:
    ecx = memory<u32>(ebp + 8);
    ecx -= edx;
    ecx = u32(s32(ecx) >> 2);
at5EE627:
    if (edx == 0) goto at5EE644;
    eax = memory<u32>(ebp + 0xC);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ecx >= eax) goto at5EE644;
    eax = memory<u32>(ebp + 8);
    memory<u32>(eax) = edi;
    eax += 4;
    memory<u32>(ebp + 8) = eax;
    goto at5EE667;
at5EE644:
    esi = memory<u32>(ebp + 8);
    if (edx <= esi) goto at5EE650;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x130);  // LIBCRT_unmatched_00bf6713
at5EE650:
    ecx = esp + 0x2C;
    push(c, ecx);
    push(c, esi);
    push(c, ebp);
    edx = esp + 0x40;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::fn_5EE3B0, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x143);
    esi = memory<u32>(esp + 0x30);
at5EE667:
    if (edi != memory<u32>(esp + 0x28)) goto at5EE675;
    eax = memory<u32>(esp + 0x24);
    memory<u32>(esp + 0x1C) = eax;
at5EE675:
    memory<u32>(esp + 0x24) += 1;
at5EE67A:
    if (ebx != memory<u32>(esi + 4)) goto at5EE684;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x164);  // LIBCRT_unmatched_00bf6713
at5EE684:
    ebx = memory<u32>(ebx);
    goto at5EE5F0;
at5EE68B:
    eax = memory<u32>(esp + 0x20);
    eax += 1;
    { const u32 left = eax, right = 1, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x20) = eax;
    if (less || zero) goto at5EE5E3;
    eax = memory<u32>(esp + 0x1C);
    ecx = eax;
    ecx -= 0xFFFFFFFFu;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    ecx &= eax;
    eax = memory<u32>(esp + 0x18);
    memory<u32>(eax + 0x60) = ecx;
    ecx = memory<u32>(eax + 0x34);
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_ClearRows, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x19D);  // GuiListbox_ClearRows
    edi = memory<u32>(esp + 0x18);
    ebx = 0;
    edi += 0x40u;
at5EE6C6:
    ecx = memory<u32>(edi + 4);
    if (ecx == 0) goto at5EE70F;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx >= eax) goto at5EE70F;
    if (ecx == 0) goto at5EE6E9;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at5EE6EE;
at5EE6E9:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x1CE);  // LIBCRT_unmatched_00bf6713
at5EE6EE:
    edx = memory<u32>(edi + 4);
    ecx = memory<u32>(edx + ebx * 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = edx + ebx * 4;
    if (zero) goto at5EE70A;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x1E4);
    memory<u32>(esi) = 0;
at5EE70A:
    ebx += 1;
    goto at5EE6C6;
at5EE70F:
    esi = memory<u32>(edi + 8);
    if (ecx <= esi) goto at5EE71B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x1FB);  // LIBCRT_unmatched_00bf6713
at5EE71B:
    ebx = memory<u32>(edi + 4);
    if (ebx <= memory<u32>(edi + 8)) goto at5EE728;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x208);  // LIBCRT_unmatched_00bf6713
at5EE728:
    if (ebx == esi) goto at5EE759;
    eax = memory<u32>(edi + 8);
    eax -= esi;
    eax = u32(s32(eax) >> 2);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax * 4;
    edx = ecx + ebx;
    memory<u32>(esp + 0x30) = edx;
    if (less || zero) goto at5EE752;
    push(c, ecx);
    push(c, esi);
    push(c, ecx);
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memmove_s, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x22F);  // _memmove_s
    esp += 0x10u;
at5EE752:
    eax = memory<u32>(esp + 0x30);
    memory<u32>(edi + 8) = eax;
at5EE759:
    ecx = memory<u32>(ebp + 4);
    if (ecx != 0) goto at5EE766;
    memory<u32>(esp + 0x24) = ecx;
    goto at5EE772;
at5EE766:
    eax = memory<u32>(ebp + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    memory<u32>(esp + 0x24) = eax;
at5EE772:
    { const u32 left = memory<u32>(esp + 0x24), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    esi = memory<u32>(esp + 0x18);
    setLow(eax, (!less && !zero) ? 1 : 0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esi + 0x64) = u8(u8(eax));
    if (zero) goto at5EE9DA;
    ecx = memory<u32>(esi + 0x2C);
    fpu.push(memory<float>(ecx + 0x114));
    edx = esp + 0x44;
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    push(c, edx);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x286);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x30));
    ecx = memory<u32>(esi + 0x2C);
    eax = esp + 0x44;
    push(c, eax);
    memory<float>(esp + 0x20) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x29D);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ebx = 0;
    { const u32 left = memory<u32>(esp + 0x24), right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    memory<u8>(esp + 0x17) = u8(1);
    memory<u32>(esp + 0x20) = 1;
    memory<float>(esp + 0x2C) = float(fpu.pop());
    memory<u32>(esp + 0x28) = ebx;
    if (less || zero) goto at5EE9BF;
    goto at5EE7F8;
at5EE7F0:
    ebx = memory<u32>(esp + 0x28);
    esi = memory<u32>(esp + 0x18);
at5EE7F8:
    if (memory<u8>(esp + 0x17) == 0) goto at5EE857;
    ecx = memory<u32>(ebp + 4);
    if (ecx == 0) goto at5EE812;
    eax = memory<u32>(ebp + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at5EE817;
at5EE812:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x2F7);  // LIBCRT_unmatched_00bf6713
at5EE817:
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ecx + ebx * 4);
    if (memory<u32>(edx + 0x18) != 1) goto at5EE857;
    ecx = memory<u32>(esi + 0x30);
    fpu.push(memory<float>(ecx + 0x114));
    eax = esp + 0x5C;
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    push(c, eax);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x320);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x30));
    memory<u32>(esp + 0x20) = 1;
    memory<u8>(esp + 0x17) = u8(0);
    memory<float>(esp + 0x1C) = float(fpu.pop());
at5EE857:
    ecx = memory<u32>(esi + 0x38);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x341);  // GuiWidget_CloneSubtree
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x44) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    esi = eax;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF2D60); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x34) = esi;
    memory<u32>(esp + 0x50) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x379);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esp + 0x20);
    push(c, edx);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x387);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0x7C) = 0;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x399);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x38);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x74) = 0xFFFFFFFFu;
    if (zero) goto at5EE8E0;
    ecx = memory<u32>(esp + 0x34);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x3B9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x3C0);  // SizedStoragePool_ReturnBlock
at5EE8E0:
    edx = memory<u32>(edi + 4);
    if (edx != 0) goto at5EE8EB;
    ecx = 0;
    goto at5EE8F3;
at5EE8EB:
    ecx = memory<u32>(edi + 8);
    ecx -= edx;
    ecx = u32(s32(ecx) >> 2);
at5EE8F3:
    if (edx == 0) goto at5EE910;
    eax = memory<u32>(edi + 0xC);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ecx >= eax) goto at5EE910;
    eax = memory<u32>(edi + 8);
    memory<u32>(eax) = esi;
    eax += 4;
    memory<u32>(edi + 8) = eax;
    goto at5EE92F;
at5EE910:
    esi = memory<u32>(edi + 8);
    if (edx <= esi) goto at5EE91C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x3FC);  // LIBCRT_unmatched_00bf6713
at5EE91C:
    eax = esp + 0x30;
    push(c, eax);
    push(c, esi);
    push(c, edi);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_5DABA0, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x40F);
at5EE92F:
    ebx = memory<u32>(esp + 0x18);
    ecx = memory<u32>(ebx + 0x38);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x41D);  // GuiWidget_CloneSubtree
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x50) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    esi = eax;
    edx = esp + 0x50;
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF2D60); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x5C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x451);  // GuiWidget_SetResolvedPosition
    push(c, 0);
    push(c, game::exe::var::strings::empty);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x45F);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(ebx + 0x34);
    push(c, 0);
    push(c, 0);
    push(c, esi);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x46C);  // GuiListbox_InsertRow
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x473);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF2D58));
    eax = memory<u32>(esp + 0x28);
    memory<u32>(esp + 0x20) += 1;
    eax += 1;
    { const u32 left = eax, right = memory<u32>(esp + 0x24), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C));
    memory<u32>(esp + 0x28) = eax;
    memory<float>(esp + 0x1C) = float(fpu.pop());
    if (less) goto at5EE7F0;
    esi = ebx;
at5EE9BF:
    eax = memory<u32>(esi + 0x60);
    ecx = memory<u32>(esi + 0x34);
    push(c, eax);
    enter(c, esp, game::exe::fn::listbox::selectRow, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x4AB);  // GuiListbox_SelectIndex
    ecx = memory<u32>(esi + 0x34);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x80);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows + 0x4BA);
at5EE9DA:
    ecx = memory<u32>(esp + 0x6C);
    memory<u8>(esi + 0x65) = u8(1);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 6169F0
// to be polished: plain form, because: plain form asked for
void enter_6169F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    esp -= 0xCu;
    eax = memory<u32>(game::exe::var::view);
    eax = memory<u32>(eax + 0xC4);
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(eax + 0x64);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x1F);
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0xA8);
    enter(c, esp, game::exe::fn::hudHintsScreen::dismiss, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x30);  // HudHintsScreen_Dismiss
    ecx = memory<u32>(esi + 0x24);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x3C);
    ecx = memory<u32>(esi + 0xD4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x4B);
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0xBC);
    ecx = memory<u32>(edx + 0xF0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x66);
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xBC);
    ecx = memory<u32>(ecx + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x80);
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0xBC);
    ecx = memory<u32>(edx + 0x1CC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x9B);
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xC0);
    ecx = memory<u32>(ecx + 0xB8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0xB5);
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0xBC);
    ecx = memory<u32>(edx + 0x12C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0xD0);
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xBC);
    ecx = memory<u32>(ecx + 0x130);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0xEA);
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0xBC);
    ecx = memory<u32>(edx + 0x134);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x105);
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xBC);
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayCloseSound, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x115);  // SupportManager_PlayCloseSound
    ecx = memory<u32>(esi + 0xB0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x124);
    ecx = esp + 0xC;
    push(c, ecx);
    ecx = memory<u32>(esi + 0xE8);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x134);  // GuiWidget_GetResolvedPosition
    ecx = memory<u32>(esi + 0xE4);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x140);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xE8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x14F);
    ecx = memory<u32>(esi + 0xEC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x15E);
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0xBC);
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_HasAvailableEntries, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x16F);  // HudSupportManagerScreen_HasAvailableEntries
    fpu.push(memory<float>(esi + 0xF4));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    { const u32 bits = memory<u32>(esi + 0xF8); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0xB0);
    memory<u32>(esp + 0x10) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    if (!zero) goto at616B98;
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
    edx = esp + 0xC;
    push(c, edx);
    goto at616BA3;
at616B98:
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    eax = esp + 0xC;
    push(c, eax);
at616BA3:
    memory<float>(esp + 0x10) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x1BC);  // GuiWidget_SetResolvedPosition
    edi = esi + 0x58;
    ebx = 4;
at616BB4:
    ecx = memory<u32>(edi - 0x30);
    if (ecx == 0) goto at616BC4;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x1D4);
at616BC4:
    ecx = memory<u32>(edi);
    if (ecx == 0) goto at616BD3;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x1E3);
at616BD3:
    edi += 4;
    ebx -= 1;
    if (ebx != 0) goto at616BB4;
    ecx = memory<u32>(esi + 0x1B8);
    edx = memory<u32>(ecx + 4);
    edi = esi + 0x1B4;
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_615C90, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x202);
    eax = memory<u32>(edi + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(edi + 4);
    memory<u32>(edi + 8) = ebx;
    memory<u32>(eax) = eax;
    edi = memory<u32>(edi + 4);
    memory<u32>(edi + 8) = edi;
    eax = memory<u32>(esi + 0x1D0);
    ecx = memory<u32>(eax + 4);
    esi += 0x1CCu;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_615C90, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x22D);
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esi + 4);
    memory<u32>(esi + 8) = ebx;
    memory<u32>(eax) = eax;
    esi = memory<u32>(esi + 4);
    memory<u32>(esi + 8) = esi;
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0xBC);
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x252);  // HudSupportManager_RebindSlots
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xC8);
    enter(c, esp, game::exe::fn::hud::BSP_HudCounters_RestoreHiddenA5, game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit + 0x262);  // HudCounters_RestoreHiddenA5
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0xC8);
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0xCu;
    { leaveTo(c, esp, game::exe::fn::hud::BSP_HudCounters_Relayout); return; }  // HudCounters_Relayout
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_HudObjectivesScreen_RefreshRows), "auto_menu", "HudObjectivesScreen_RefreshRows", enter_5EE520},
    {s32(game::exe::fn::hud::BSP_HudPowerupManagerScreen_Exit), "auto_menu", "HudPowerupManagerScreen_Exit", enter_6169F0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005EE520 = &::game::xmenu5ee520l::enter_5EE520; extern "C" void k3_005EE520(x32::Cpu& c) { k3a_005EE520(c); }   // K3 direct target (batch 6: adapter of this module)
