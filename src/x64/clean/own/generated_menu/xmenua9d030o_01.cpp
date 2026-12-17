// xmenua9d030o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua9d030o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenua9d030o {
namespace {
// A9D030
// to be polished: plain form, because: plain form asked for
void enter_A9D030(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    esp -= 0x1Cu;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0x77), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, edi);
    if (!zero) goto atA9D350;
    if (memory<u8>(esi + 0x85) == 0) goto atA9D350;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x38);
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x2C);
    if (u8(eax) == 0) goto atA9D350;
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x39);  // GuiManager_GetOrCreate
    if (memory<u8>(eax + 0x70) != 0) goto atA9D350;
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::menu::updateWidget, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x51);  // GuiWidget_Update
    if (memory<u8>(esi + 0x148) == 0) goto atA9D0AE;
    { const u32 bits = memory<u32>(esi + 0x168); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x14) = x0.u[0];
    if (carry || zero) goto atA9D0AE;
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 8));
    memory<float>(esi + 0x168) = float(fpu.pop());
atA9D0AE:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x8C);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x8A);
    ebx = esi + 0xFC;
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(ebx + 4);
    if (!zero) goto atA9D0E3;
    memory<u32>(esi + 0x10C) = eax;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x80);
    push(c, 0);
    ecx = esi;
    memory<u32>(esi + 0x108) = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0xB1);
    goto atA9D106;
atA9D0E3:
    edx = esp + 0x14;
    ecx = esi + 0x108;
    push(c, edx);
    memory<u32>(esp + 0x1C) = eax;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, game::exe::fn::other::fn_425630, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0xCB);
    if (u8(eax) == 0) goto atA9D106;
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::firstUsableRow, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0xD6);  // GuiListbox_SelectFirstSelectable
atA9D106:
    eax = memory<u32>(esi + 0x144);
    if (eax == 0) goto atA9D121;
    ecx = esp + 0x13;
    push(c, ecx);
    edx = esp + 0x15;
    ecx = esp + 0x16;
    enter(c, esp, eax, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0xEF);
    goto atA9D134;
atA9D121:
    edx = esp + 0x13;
    push(c, edx);
    edx = esp + 0x15;
    ecx = esp + 0x16;
    enter(c, esp, memory<u32>(game::exe::var::menu::usualInput), game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x104);
atA9D134:
    if (memory<u8>(esp + 0x13) == 0) goto atA9D1DC;
    ecx = memory<u32>(game::exe::var::inputDevices);
    push(c, 0);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::device, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x11E);  // InputBackend_GetDeviceByClassAndIndex_Provisional
    ecx = memory<u32>(game::exe::var::inputDevices);
    push(c, 0);
    push(c, 2);
    edi = eax;
    enter(c, esp, game::exe::fn::menu::device, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x12F);  // InputBackend_GetDeviceByClassAndIndex_Provisional
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x14) = eax;
    if (zero) goto atA9D178;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x2C);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x140);
    if (u8(eax) != 0) goto atA9D191;
    eax = memory<u32>(esp + 0x14);
atA9D178:
    if (eax == 0) goto atA9D233;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x2C);
    enter(c, esp, eax, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x159);
    if (u8(eax) == 0) goto atA9D233;
atA9D191:
    if (memory<u32>(esi + 0x114) == 0) goto atA9D1D0;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x171);  // STL_inst_00425e50
    if (eax == 0) goto atA9D1D0;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x17C);  // STL_inst_00425e50
    if (memory<u8>(eax + 0x77) != 0) goto atA9D1D0;
    ecx = memory<u32>(esi + 0x114);
    edi = memory<u32>(ecx);
    push(c, esi);
    ecx = esi;
    edi += 4;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x195);  // STL_inst_00425e50
    ecx = memory<u32>(esi + 0x114);
    edx = memory<u32>(edi);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x1A0);
atA9D1D0:
    setLow(edx, 1);
    setLow(ecx, 0);
    enter(c, esp, memory<u32>(game::exe::var::menu::afterInput), game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x1AA);
    goto atA9D233;
atA9D1DC:
    setLow(eax, memory<u8>(esp + 0x11));
    if (u8(eax) == memory<u8>(esp + 0x12)) goto atA9D233;
    ecx = memory<u32>(ebx + 4);
    edx = esp + 0x14;
    memory<u32>(esp + 0x18) = ecx;
    push(c, edx);
    ecx = esi + 0x108;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, game::exe::fn::menu::fn_425A50, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x1D1);
    if (u8(eax) == 0) goto atA9D233;
    if (memory<u8>(esp + 0x11) == 0) goto atA9D210;
    push(c, 1);
    goto atA9D219;
atA9D210:
    if (memory<u8>(esp + 0x12) == 0) goto atA9D233;
    push(c, 0);
atA9D219:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x84);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x1F5);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x80);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x203);
atA9D233:
    if (memory<u8>(esi + 0x11E) == 0) goto atA9D2CD;
    if (memory<u8>(esi + 0x85) == 0) goto atA9D2CD;
    if (memory<u8>(esi + 0x77) != 0) goto atA9D2CD;
    eax = memory<u32>(ebx + 4);
    eax = memory<u32>(eax);
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x18) = eax;
    memory<u32>(esp + 0x1C) = ebx;
atA9D264:
    ecx = memory<u32>(ebx + 4);
    edx = esp + 0x1C;
    memory<u32>(esp + 0x20) = ecx;
    push(c, edx);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::menu::fn_425A50, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x249);
    if (u8(eax) == 0) goto atA9D2CD;
    eax = esi + 0x108;
    push(c, eax);
    ecx = esp + 0x18;
    edi = 0;
    enter(c, esp, game::exe::fn::other::fn_425630, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x25F);
    if (u8(eax) == 0) goto atA9D29A;
    edi = 1;
    goto atA9D2B0;
atA9D29A:
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::network::fn_425AC0, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x273);
    eax = memory<u32>(eax);
    if (memory<u8>(eax + 0x77) == 0) goto atA9D2B0;
    edi = 3;
atA9D2B0:
    eax = memory<u32>(esp + 0x18);
    ecx = memory<u32>(esp + 0x14);
    push(c, edi);
    push(c, eax);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::guiListbox::applyRowState, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x292);  // GuiListbox_ApplyRowState
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::network::fn_519E00, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x29B);
    goto atA9D264;
atA9D2CD:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x2A4);  // STL_inst_00425e50
    { const u8 left = memory<u8>(esi + 0x120), right = 0, result = u8(left - right); zero = result == 0; }
    edi = eax;
    if (zero) goto atA9D31E;
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x2B4);  // GuiManager_GetOrCreate
    ecx = memory<u32>(esi + 0x118);
    edx = esp + 0x1C;
    push(c, edx);
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::guiManager::selectHighlightWidget, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x2C7);  // GuiManager_SelectHighlightWidget
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x2CE);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 8));
    edx = memory<u8>(esi + 0x148);
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::placeHighlight, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x2E5);  // GuiListbox_PositionHighlight
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
atA9D31E:
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x2F3);  // GuiManager_GetOrCreate
    push(c, 0);
    ecx = eax;
    enter(c, esp, game::exe::fn::guiManager::selectHighlightWidget, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x2FC);  // GuiManager_SelectHighlightWidget
    setLow(ecx, (edi != 0) ? 1 : 0);
    esi = eax;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x30D);
    if (edi == 0) goto atA9D350;
    fpu.push(0.0);
    push(c, ecx);
    edx = esi;
    memory<float>(esp) = float(fpu.pop());
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fitHighlight, game::exe::fn::hud::BSP_GuiListbox_UpdateFrame + 0x320);  // GuiWidget_FitRelativeToSource
atA9D350:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

// A9D870
// to be polished: plain form, because: plain form asked for
void enter_A9D870(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word14 = ebx;
    word18 = ebp;
    word1C = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x114);
    ebp = 0;
    word20 = edi;
    word4 = eax;
    memory<u32>(esi + 0x114) = ebp;
    enter(c, entry - 0x20, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x20);  // STL_inst_00425e50
    { const u32 left = memory<u32>(esi + 0x104), right = ebp, result = u32(left - right); zero = result == 0; }
    word8 = eax;
    if (zero) goto atA9D8FE;
    edi = esi + 0xFC;
atA9D8A2:
    ecx = memory<u32>(edi + 4);
    ebx = memory<u32>(ecx);
    if (ebx != ecx) goto atA9D8B0;
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x40);  // LIBCRT_unmatched_00bf6713
atA9D8B0:
    ecx = memory<u32>(ebx + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    word24 = ebp;
    word10 = ecx;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x4F);
    ecx = entry - 0x10;
    word24 = ecx;
    ecx = edi;
    enter(c, entry - 0x24, game::exe::fn::hud::BSP_GuiWidget_ListRemoveMatchingValues, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x5B);  // GuiWidget_ListRemoveMatchingValues
    eax = memory<u32>(edi + 4);
    edx = memory<u32>(esi);
    memory<u32>(esi + 0x10C) = eax;
    eax = memory<u32>(edx + 0x80);
    word24 = ebp;
    ecx = esi;
    memory<u32>(esi + 0x108) = edi;
    memory<u32>(esi + 0x110) = ebp;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x7D);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x7C);
    ecx = esi;
    enter(c, entry - 0x20, eax, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x86);
    if (memory<u32>(esi + 0x104) != ebp) goto atA9D8A2;
atA9D8FE:
    { const u32 left = memory<u32>(esi + 0x164), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = memory<u32>(esi + 0x150);
    edi = memory<u32>(ecx);
    ebx = esi + 0x14C;
    if (less || zero) goto atA9D92B;
atA9D914:
    if (edi != memory<u32>(ebx + 4)) goto atA9D91E;
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0xAE);  // LIBCRT_unmatched_00bf6713
atA9D91E:
    edi = memory<u32>(edi);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x164))) goto atA9D914;
atA9D92B:
    ebp = 0;
    if (s32(memory<u32>(esi + 0x158)) <= s32(ebp)) goto atA9D97B;
atA9D935:
    { const u32 left = ebx, right = ebx, result = u32(left - right); zero = result == 0; }
    edx = memory<u32>(ebx + 4);
    wordC = edx;
    if (zero) goto atA9D945;
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0xD5);  // LIBCRT_unmatched_00bf6713
atA9D945:
    if (edi == wordC) goto atA9D97B;
    if (edi != memory<u32>(ebx + 4)) goto atA9D955;
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0xE5);  // LIBCRT_unmatched_00bf6713
atA9D955:
    eax = memory<u32>(edi + 8);
    word24 = 0;
    word28 = 0;
    word2C = eax;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0xF4);  // GuiListbox_InsertRow
    if (edi != memory<u32>(ebx + 4)) goto atA9D96E;
    enter(c, entry - 0x20, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0xFE);  // LIBCRT_unmatched_00bf6713
atA9D96E:
    edi = memory<u32>(edi);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x158))) goto atA9D935;
atA9D97B:
    eax = word8;
    if (eax == 0) goto atA9D98B;
    word24 = eax;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::hud::BSP_GuiListbox_SelectRow, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x11B);  // GuiListbox_SelectRow
atA9D98B:
    ecx = word4;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x80);
    memory<u32>(esi + 0x114) = ecx;
    word24 = 0;
    ecx = esi;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x133);
    ecx = memory<u32>(esi + 0x15C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    word24 = 1;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x142);
    esi = memory<u32>(esi + 0x160);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    word24 = 1;
    ecx = esi;
    enter(c, entry - 0x24, eax, game::exe::fn::hud::BSP_GuiListbox_RebuildPage + 0x153);
    edi = word20;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_GuiListbox_UpdateFrame), "auto_menu", "GuiListbox_UpdateFrame", enter_A9D030},
    {s32(game::exe::fn::hud::BSP_GuiListbox_RebuildPage), "auto_menu", "GuiListbox_RebuildPage", enter_A9D870},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A9D870 = &::game::xmenua9d030o::enter_A9D870; extern "C" void k3_00A9D870(x32::Cpu& c) { k3a_00A9D870(c); }   // K3 direct target (batch 6: adapter of this module)
