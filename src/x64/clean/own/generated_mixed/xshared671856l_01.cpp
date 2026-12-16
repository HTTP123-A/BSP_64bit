// xshared671856l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared671856l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared671856l {
namespace {
// 671856
// to be polished: plain form, because: plain form asked for
void enter_671856(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    goto at671856;
at671516:
    if (eax == memory<u32>(esp + 0x70)) goto at6718BF;
    ebp = memory<u32>(eax + 8);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::fn_4E79F0, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x150C);
    memory<u32>(esp + 0x2C) = eax;
    memory<u32>(esp + 0x30) = ebx;
    ecx = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ecx + 0x18EC);
    edx = memory<u32>(ecx + edx * 4 + 0x18CC);
    { const u32 left = memory<u32>(edx + 0x28), right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xFC) = u8(0xBu);
    edx = esp + 0x28;
    if (!zero) goto at6715B9;
    edi = ebp + 0x328;
    if (edx == edi) goto at671635;
    ebx = memory<u32>(edi + 4);
    ecx = memory<u32>(ebx);
    memory<u32>(esp + 0xA4) = ecx;
    ecx = memory<u32>(eax);
    memory<u32>(eax) = eax;
    eax = memory<u32>(esp + 0x2C);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = ecx, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x30) = 0;
    if (zero) goto at6715AB;
    ecx = ecx;
at671590:
    edx = memory<u32>(ecx);
    push(c, ecx);
    memory<u32>(esp + 0x18) = edx;
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x157C);  // _free
    ecx = memory<u32>(esp + 0x18);
    eax = memory<u32>(esp + 0x30);
    esp += 4;
    if (ecx != eax) goto at671590;
at6715AB:
    edx = memory<u32>(esp + 0x14);
    push(c, edx);
    edx = memory<u32>(esp + 0xA8);
    goto at671617;
at6715B9:
    edi = ebp + 0x31C;
    if (edx == edi) goto at671635;
    ebx = memory<u32>(edi + 4);
    ecx = memory<u32>(ebx);
    memory<u32>(esp + 0xAC) = ecx;
    ecx = memory<u32>(eax);
    memory<u32>(eax) = eax;
    eax = memory<u32>(esp + 0x2C);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = ecx, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x30) = 0;
    if (zero) goto at67160B;
    ebx = ebx;
at6715F0:
    edx = memory<u32>(ecx);
    push(c, ecx);
    memory<u32>(esp + 0x18) = edx;
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x15DC);  // _free
    ecx = memory<u32>(esp + 0x18);
    eax = memory<u32>(esp + 0x30);
    esp += 4;
    if (ecx != eax) goto at6715F0;
at67160B:
    edx = memory<u32>(esp + 0x14);
    push(c, edx);
    edx = memory<u32>(esp + 0xB0);
at671617:
    eax = memory<u32>(eax);
    push(c, ebx);
    push(c, edi);
    push(c, edx);
    push(c, edi);
    push(c, eax);
    ecx = esp + 0x40;
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::fn_664AF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x1608);
    if (memory<u32>(esp + 0x30) != 0) goto at67165B;
    ecx = memory<u32>(game::exe::var::theGame);
at671635:
    { const u8 left = memory<u8>(esi + 0x204), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(ecx + 0x18EC);
    ecx = memory<u32>(ecx + eax * 4 + 0x18CC);
    if (!zero) goto at671890;
    memory<u8>(esi + 0x204) = u8(1);
    goto at671890;
at67165B:
    if (memory<u32>(ebp + 0x3C) == 0) goto at671890;
    ecx = memory<u32>(ebp + 0x3C);
    memory<u8>(esp + 0x22) = u8(0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x1656);
    if (u8(eax) == 0) goto at6716F6;
    push(c, game::exe::var::text::InferiorFailure);  // "InferiorFailure"
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x1668);  // NativeString_Assign
    ecx = memory<u32>(ebp + 0x3C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x198);
    eax = esp + 0x22;
    push(c, eax);
    push(c, 0);
    eax = esp + 0x58;
    push(c, eax);
    memory<u8>(esp + 0x108) = u8(0xCu);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x1689);
    eax = memory<u32>(esp + 0x54);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xFC) = u8(0xBu);
    if (zero) goto at6716D0;
    ecx = memory<u32>(esp + 0x50);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x16A9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x16B0);  // SizedStoragePool_ReturnBlock
at6716D0:
    { const u8 left = memory<u8>(esp + 0x22), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esp + 0x26) = u8(1);
    if (zero) goto at671890;
    ecx = memory<u32>(ebp + 0x3C);
    memory<u8>(esp + 0x24) = u8(1);
    enter(c, esp, game::exe::fn::entity::health, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x16CD);  // UnitInstance_GetHealth
    memory<float>(esp + 0x68) = float(fpu.pop());
    goto at671890;
at6716F6:
    ecx = memory<u32>(ebp + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x16E2);
    if (u8(eax) == 0) goto at671782;
    push(c, game::exe::var::text::InferiorFailure);  // "InferiorFailure"
    ecx = esp + 0x5C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x16F4);  // NativeString_Assign
    ecx = memory<u32>(ebp + 0x3C);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x198);
    edx = esp + 0x22;
    push(c, edx);
    push(c, 0);
    edx = esp + 0x60;
    push(c, edx);
    memory<u8>(esp + 0x108) = u8(0xDu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x1715);
    eax = memory<u32>(esp + 0x5C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xFC) = u8(0xBu);
    if (zero) goto at67175C;
    ecx = memory<u32>(esp + 0x58);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x1735);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x173C);  // SizedStoragePool_ReturnBlock
at67175C:
    { const u8 left = memory<u8>(esp + 0x22), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esp + 0x23) = u8(1);
    if (zero) goto at671890;
    ecx = memory<u32>(ebp + 0x3C);
    memory<u8>(esp + 0x25) = u8(1);
    enter(c, esp, game::exe::fn::entity::health, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x1759);  // UnitInstance_GetHealth
    memory<float>(esp + 0x60) = float(fpu.pop());
    goto at671890;
at671782:
    ecx = memory<u32>(ebp + 0x3C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x176E);
    if (u8(eax) == 0) goto at671890;
    edx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(ebp + 0x3C);
    edi = memory<u32>(edx + 0x18EC);
    ecx = memory<u32>(eax + 0x54);
    edx = memory<u32>(edx + edi * 4 + 0x18CC);
    if (ecx != memory<u32>(edx + 0x28)) goto at67188B;
    eax = memory<u32>(eax + 0x538);
    ecx = memory<u32>(esi + 0x430);
    edi = esi + 0x42C;
    eax += 0x70u;
    push(c, eax);
    edx = esp + 0x88;
    memory<u32>(esp + 0x84) = ecx;
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::STL_IntMap_Find, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x17C4);  // STL_IntMap_Find
    ebx = eax;
    eax = memory<u32>(ebx);
    if (eax == 0) goto at6717F0;
    if (eax == edi) goto at6717F5;
at6717F0:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x17D5);  // LIBCRT_unmatched_00bf6713
at6717F5:
    eax = memory<u32>(esp + 0x80);
    if (memory<u32>(ebx + 4) != eax) goto at671871;
    x0 = {};
    ecx = memory<u32>(ebp + 0x3C);
    memory<u32>(esp + 0x90) = x0.u[0];
    memory<u32>(esp + 0x94) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x98) = x0.u[0];
    memory<u32>(esp + 0x9C) = x0.u[0];
    eax = memory<u32>(ecx + 0x538);
    eax = memory<u32>(eax + 0xD4);
    ecx = memory<u32>(esi + 0x1CC);
    edx = esp + 0x90;
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiIcon_AddState, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView + 0x1833);  // GuiIcon_AddState
    ecx = memory<u32>(ebp + 0x3C);
at671856:
    ebx = eax;
    eax = memory<u32>(ecx + 0x538);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::shared::fn_671856 + 0x13);  // STL_Map_Subscript_006171B0
    memory<u32>(eax) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    goto at67188B;
at671871:
    edx = memory<u32>(ebp + 0x3C);
    eax = memory<u32>(edx + 0x538);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::shared::fn_671856 + 0x2F);  // STL_Map_Subscript_006171B0
    eax = memory<u32>(eax);
    memory<u32>(esp + 0x1C) = eax;
at67188B:
    memory<u8>(esp + 0x27) = u8(1);
at671890:
    ecx = esp + 0x28;
    memory<u8>(esp + 0xFC) = u8(0xAu);
    enter(c, esp, game::exe::fn::other::fn_4E8150, game::exe::fn::shared::fn_671856 + 0x4B);
    edi = memory<u32>(esp + 0x38);
    if (edi != memory<u32>(esp + 0x70)) goto at6718B0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x5A);  // LIBCRT_unmatched_00bf6713
at6718B0:
    ecx = memory<u32>(edi);
    memory<u32>(esp + 0x38) = ecx;
    eax = ecx;
    ebx = 0;
    goto at671516;
at6718BF:
    ecx = memory<u32>(esi + 0x12C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x77);
    ecx = memory<u32>(esi + 0x130);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x85);
    ecx = memory<u32>(esi + 0x134);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x93);
    if (memory<u8>(esp + 0x23) == 0) goto at6719E4;
    if (memory<u8>(esp + 0x26) == 0) goto at671A45;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 3);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0xC2);
    if (memory<u8>(esp + 0x24) == 0) goto at671982;
    ecx = memory<u32>(esi + 0x134);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0xD8);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x134);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF6B0C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, game::exe::fn::shared::fn_671856 + 0x115);  // GuiWidget_SetQuadFloats
    ecx = memory<u32>(esi + 0x134);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7804));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x12C);
at671982:
    if (memory<u8>(esp + 0x25) == 0) goto at671AFB;
    ecx = memory<u32>(esi + 0x130);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x146);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x130);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF6B08));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, game::exe::fn::shared::fn_671856 + 0x183);  // GuiWidget_SetQuadFloats
    ecx = memory<u32>(esi + 0x130);
    goto at671AEA;
at6719E4:
    if (memory<u8>(esp + 0x26) == 0) goto at671A45;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x1AD);
    if (memory<u8>(esp + 0x24) == 0) goto at671AFB;
    ecx = memory<u32>(esi + 0x12C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x1C7);
    fpu.push(1.0);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    goto at671AD6;
at671A45:
    if (memory<u8>(esp + 0x27) == 0) goto at671A7D;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    edx = memory<u32>(ecx);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    if (zero) goto at671A71;
    push(c, eax);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x216);
    goto at671AFB;
at671A71:
    eax = memory<u32>(edx + 0x88);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x225);
    goto at671AFB;
at671A7D:
    if (memory<u8>(esp + 0x23) == 0) goto at671AFB;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 2);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x247);
    if (memory<u8>(esp + 0x25) == 0) goto at671AFB;
    ecx = memory<u32>(esi + 0x12C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x25D);
    fpu.push(1.0);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
at671AD6:
    ecx = memory<u32>(esi + 0x12C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, game::exe::fn::shared::fn_671856 + 0x28E);  // GuiWidget_SetQuadFloats
    ecx = memory<u32>(esi + 0x12C);
at671AEA:
    edx = memory<u32>(ecx);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7804));
    eax = memory<u32>(edx + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x2A5);
at671AFB:
    ecx = esp + 0x6C;
    memory<u32>(esp + 0xFC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::shared::fn_671856 + 0x2B9);
    if (memory<u32>(esi + 0x34C) == 0) goto at671D23;
    eax = memory<u32>(esi + 0x33C);
    edi = memory<u32>(eax);
    ebp = esi + 0x338;
    ebx = ebx;
at671B30:
    { const u32 left = ebp, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(ebp + 4);
    if (zero) goto at671B3C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x2E6);  // LIBCRT_unmatched_00bf6713
at671B3C:
    if (edi == ebx) goto at671B9B;
    if (edi != memory<u32>(ebp + 4)) goto at671B4A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x2F4);  // LIBCRT_unmatched_00bf6713
at671B4A:
    ecx = memory<u32>(edi + 8);
    edx = edi + 0xC;
    memory<u32>(esp + 0x3C) = ecx;
    push(c, edx);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::shared::fn_671856 + 0x308);
    ecx = memory<u32>(edi + 0x18);
    memory<u32>(esp + 0x4C) = ecx;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    memory<u32>(esp + 0x100) = 0xEu;
    enter(c, esp, edx, game::exe::fn::shared::fn_671856 + 0x323);
    ecx = esp + 0x40;
    memory<u32>(esp + 0xFC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::shared::fn_671856 + 0x337);
    if (edi != memory<u32>(ebp + 4)) goto at671B97;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x341);  // LIBCRT_unmatched_00bf6713
at671B97:
    edi = memory<u32>(edi);
    goto at671B30;
at671B9B:
    eax = memory<u32>(esi + 0x348);
    edi = memory<u32>(eax);
    ebp = esi + 0x344;
    esp = esp;
at671BB0:
    { const u32 left = ebp, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(ebp + 4);
    if (zero) goto at671BBC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x366);  // LIBCRT_unmatched_00bf6713
at671BBC:
    if (edi == ebx) goto at671C75;
    if (edi != memory<u32>(ebp + 4)) goto at671BCE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x378);  // LIBCRT_unmatched_00bf6713
at671BCE:
    eax = memory<u32>(edi + 8);
    ecx = edi + 0xC;
    push(c, ecx);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x40) = eax;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::shared::fn_671856 + 0x38C);
    ecx = memory<u32>(edi + 0x18);
    memory<u32>(esp + 0x4C) = ecx;
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 1);
    memory<u32>(esp + 0x108) = 0xFu;
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x3B2);
    ebx |= 0xFFFFFFFFu;
    ecx = esp + 0x40;
    memory<u32>(esp + 0xFC) = ebx;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::shared::fn_671856 + 0x3C5);
    if (edi != memory<u32>(ebp + 4)) goto at671C25;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x3CF);  // LIBCRT_unmatched_00bf6713
at671C25:
    ecx = memory<u32>(edi + 8);
    edx = edi + 0xC;
    memory<u32>(esp + 0x3C) = ecx;
    push(c, edx);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::shared::fn_671856 + 0x3E3);
    ecx = memory<u32>(edi + 0x18);
    memory<u32>(esp + 0x4C) = ecx;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    memory<u32>(esp + 0x100) = 0x10u;
    enter(c, esp, edx, game::exe::fn::shared::fn_671856 + 0x3FE);
    ecx = esp + 0x40;
    memory<u32>(esp + 0xFC) = ebx;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::shared::fn_671856 + 0x40E);
    if (edi != memory<u32>(ebp + 4)) goto at671C6E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x418);  // LIBCRT_unmatched_00bf6713
at671C6E:
    edi = memory<u32>(edi);
    goto at671BB0;
at671C75:
    if (memory<u32>(esi + 0x350) != 0) goto at671C83;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x42D);  // LIBCRT_unmatched_00bf6713
at671C83:
    eax = memory<u32>(esi + 0x350);
    ecx = memory<u32>(esi + 0x354);
    if (ecx != memory<u32>(eax + 4)) goto at671C99;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_671856 + 0x443);  // LIBCRT_unmatched_00bf6713
at671C99:
    edi = memory<u32>(esi + 0x354);
    edx = memory<u32>(edi + 8);
    edi += 8;
    eax = edi + 4;
    push(c, eax);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x40) = edx;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::shared::fn_671856 + 0x460);
    edi = memory<u32>(edi + 0x10);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::shared::fn_671856 + 0x470);
    fpu.push(1.0);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x486);
    ecx = esp + 0x84;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_671856 + 0x495);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(esp + 0x84); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x88); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x28;
    memory<u32>(esp + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x2D0); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_671856 + 0x4CD);  // GuiWidget_SetResolvedPosition
at671D23:
    eax = memory<u32>(esi + 0x30C);
    esi = memory<u32>(esi + eax * 4 + 0xCC);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_671856 + 0x4E5);
    ecx = memory<u32>(esp + 0xF4);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 6E776F
// to be polished: plain form, because: plain form asked for
void enter_6E776F(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    memory<float>(eax + 0xA4) = float(fpu.pop());
    push(c, esi);
    fpu.push(memory<float>(ecx + 0x1D4));
    memory<float>(eax + 0xA8) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x1D8));
    memory<float>(eax + 0xAC) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x178));
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x17C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x180));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xA4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 4));
    memory<float>(eax + 0xA4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xA8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    memory<float>(eax + 0xA8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xAC));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xC));
    memory<float>(eax + 0xAC) = float(fpu.pop());
    esi = memory<u32>(eax + 0x48);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(eax + 0xC8) = u8(0);
    memory<u8>(eax + 0x10C) = u8(0);
    if (zero) goto at6E780E;
    ecx = ecx;
at6E7800:
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::forgetWorld, game::exe::fn::shared::fn_6E776F + 0x98);  // SceneNode_InvalidateSubtreePose
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at6E7800;
at6E780E:
    esi = pop(c);
    esp += 0xCu;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_671856), "auto_mixed", "sub_671856", enter_671856},
    {s32(game::exe::fn::shared::fn_6E776F), "auto_mixed", "sub_6E776F", enter_6E776F},
};
const bool installed = install(rows);
}  // namespace
}
