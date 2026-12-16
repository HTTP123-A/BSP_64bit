// xmenua9c220o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua9c220o_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenua9c220o {
namespace {
// A9C220
// to be polished: plain form, because: plain form asked for
void enter_A9C220(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    { const u8 left = part<u8>(arg1, 0), right = 0, result = u8(left - right); zero = result == 0; }
    word4 = esi;
    esi = ecx;
    if (!zero) goto atA9C244;
    enter(c, entry - 4, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_RefreshSelection + 0xF);  // STL_inst_00425e50
    if (memory<u32>(esi + 0x110) != eax) goto atA9C244;
    if (memory<u8>(esi + 0x148) == 0) goto atA9C309;
atA9C244:
    { const u32 left = memory<u32>(esi + 0x114), right = 0, result = u32(left - right); zero = result == 0; }
    word8 = edi;
    if (zero) goto atA9C2C1;
    ecx = memory<u32>(esi + 0x108);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = memory<u32>(esi + 0x100);
    eax = esi + 0xFC;
    if (zero) goto atA9C268;
    if (ecx == eax) goto atA9C26D;
atA9C268:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiListbox_RefreshSelection + 0x4D);  // LIBCRT_unmatched_00bf6713
atA9C26D:
    if (memory<u32>(esi + 0x10C) == edi) goto atA9C2B1;
    if (memory<u32>(esi + 0x108) != 0) goto atA9C283;
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiListbox_RefreshSelection + 0x63);  // LIBCRT_unmatched_00bf6713
atA9C283:
    eax = memory<u32>(esi + 0x108);
    ecx = memory<u32>(esi + 0x10C);
    if (ecx != memory<u32>(eax + 4)) goto atA9C299;
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiListbox_RefreshSelection + 0x79);  // LIBCRT_unmatched_00bf6713
atA9C299:
    ecx = memory<u32>(esi + 0x114);
    eax = memory<u32>(esi + 0x10C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(eax + 8);
    edx = memory<u32>(edx + 8);
    wordC = esi;
    word10 = eax;
    goto atA9C2BF;
atA9C2B1:
    ecx = memory<u32>(esi + 0x114);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 8);
    wordC = esi;
    word10 = 0;
atA9C2BF:
    enter(c, entry - 0x10, edx, game::exe::fn::hud::BSP_GuiListbox_RefreshSelection + 0xA1);
atA9C2C1:
    if (memory<u32>(esi + 0x104) <= 0) goto atA9C2FB;
    ecx = memory<u32>(esi + 0x108);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = memory<u32>(esi + 0x100);
    eax = esi + 0xFC;
    if (zero) goto atA9C2E4;
    if (ecx == eax) goto atA9C2E9;
atA9C2E4:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_GuiListbox_RefreshSelection + 0xC9);  // LIBCRT_unmatched_00bf6713
atA9C2E9:
    if (memory<u32>(esi + 0x10C) == edi) goto atA9C2FB;
    setLow(edx, 0);
    setLow(ecx, 1);
    enter(c, entry - 8, memory<u32>(game::exe::var::menu::afterInput), game::exe::fn::hud::BSP_GuiListbox_RefreshSelection + 0xDB);
atA9C2FB:
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_RefreshSelection + 0xE2);  // STL_inst_00425e50
    memory<u32>(esi + 0x110) = eax;
    edi = word8;
atA9C309:
    esi = word4;
    c.esp = entry + 8; return;
}

// A9CA60
// to be polished: plain form, because: plain form asked for
void enter_A9CA60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    push(c, esi);
    esi = ecx;
    if (memory<u8>(esi + 0x14A) == 0) goto atA9CC43;
    if (memory<u8>(esi + 0x77) != 0) goto atA9CC43;
    { const u8 left = memory<u8>(esi + 0x138), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, ebx);
    ebx = memory<u32>(esp + 0xC);
    if (zero) goto atA9CA9D;
    if (ebx == 0) goto atA9CC42;
    if (memory<u8>(ebx + 0x85) == 0) goto atA9CC42;
atA9CA9D:
    ecx = memory<u32>(game::exe::var::inputDevices);
    push(c, edi);
    push(c, 0);
    push(c, 1);
    enter(c, esp, game::exe::fn::menu::device, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x4D);  // InputBackend_GetDeviceByClassAndIndex_Provisional
    edi = eax;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x24);
    push(c, 0xAu);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x5A);
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto atA9CC41;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x20);
    push(c, 0);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x77);
    if (u8(eax) != 0) goto atA9CAE7;
    if (memory<u8>(esi + 0x140) != u8(eax)) goto atA9CC41;
atA9CAE7:
    if (memory<u8>(esi + 0x148) == 0) goto atA9CB58;
    if (ebx != memory<u32>(esi + 0x15C)) goto atA9CB14;
    if (u8(eax) == 0) goto atA9CC41;
    x0 = {};
    if (!(x0.f[0] >= memory<float>(esi + 0x168))) goto atA9CC41;
    push(c, 0);
    goto atA9CB36;
atA9CB14:
    if (ebx != memory<u32>(esi + 0x160)) goto atA9CB58;
    if (u8(eax) == 0) goto atA9CC41;
    x0 = {};
    if (!(x0.f[0] >= memory<float>(esi + 0x168))) goto atA9CC41;
    push(c, 1);
atA9CB36:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x84);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0xE2);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D5BBA0); x0 = {}; x0.u[0] = bits; }
    edi = pop(c);
    ebx = pop(c);
    memory<u32>(esi + 0x168) = x0.u[0];
    esi = pop(c);
    c.esp = esp + 8; return;
atA9CB58:
    ecx = esp + 0x10;
    enter(c, esp, memory<u32>(game::exe::var::data::data_F8BC84), game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x102);
    if (memory<u8>(esp + 0x10) == 0) goto atA9CBD1;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x110);  // STL_inst_00425e50
    if (eax == ebx) goto atA9CB8A;
    push(c, ebx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_SelectRow, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x11C);  // GuiListbox_SelectRow
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x80);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x12A);
atA9CB8A:
    if (memory<u32>(esi + 0x114) == 0) goto atA9CBC7;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x13A);  // STL_inst_00425e50
    if (eax == 0) goto atA9CBC7;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x145);  // STL_inst_00425e50
    if (memory<u8>(eax + 0x77) != 0) goto atA9CBC7;
    eax = memory<u32>(esi + 0x114);
    edi = memory<u32>(eax);
    push(c, esi);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x15B);  // STL_inst_00425e50
    ecx = memory<u32>(esi + 0x114);
    edx = memory<u32>(edi + 4);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x167);
atA9CBC7:
    setLow(edx, 1);
    setLow(ecx, 0);
    enter(c, esp, memory<u32>(game::exe::var::menu::afterInput), game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x171);
atA9CBD1:
    if (memory<u8>(esi + 0x141) == 0) goto atA9CC41;
    ecx = memory<u32>(game::exe::var::inputDevices);
    push(c, 0);
    push(c, 1);
    enter(c, esp, game::exe::fn::menu::device, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x189);  // InputBackend_GetDeviceByClassAndIndex_Provisional
    if (eax == 0) goto atA9CC41;
    push(c, 1);
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_IsRowActivatable, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x196);  // GuiListbox_IsRowActivatable
    if (u8(eax) == 0) goto atA9CC41;
    if (memory<u32>(esi + 0x114) == 0) goto atA9CC37;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x1AA);  // STL_inst_00425e50
    if (eax == 0) goto atA9CC37;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x1B5);  // STL_inst_00425e50
    if (memory<u8>(eax + 0x77) != 0) goto atA9CC37;
    eax = memory<u32>(esi + 0x114);
    edi = memory<u32>(eax);
    push(c, esi);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00425e50, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x1CB);  // STL_inst_00425e50
    ecx = memory<u32>(esi + 0x114);
    edx = memory<u32>(edi + 0x10);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x1D7);
atA9CC37:
    setLow(edx, 1);
    setLow(ecx, 0);
    enter(c, esp, memory<u32>(game::exe::var::menu::afterInput), game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity + 0x1E1);
atA9CC41:
    edi = pop(c);
atA9CC42:
    ebx = pop(c);
atA9CC43:
    esi = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_GuiListbox_RefreshSelection), "auto_menu", "GuiListbox_RefreshSelection", enter_A9C220},
    {s32(game::exe::fn::hud::BSP_GuiListbox_HandlePointerActivity), "auto_menu", "GuiListbox_HandlePointerActivity", enter_A9CA60},
};
const bool installed = install(rows);
}  // namespace
}
