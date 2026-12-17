// xmenu6dbac0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu6dbac0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu6dbac0b {
namespace {
// 6DBAC0
// to be polished: plain form, because: plain form asked for
void enter_6DBAC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_GuiElement_ApplyHighlightPulse;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word38 = ebx;
    setLow(ebx, u8(edx));
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    word3C = esi;
    esi = ecx;
    if (zero) goto at6DBB1F;
    eax = memory<u32>(game::exe::var::theGame);
    fpu.push(memory<float>(eax + 0x64C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(game::exe::var::data::data_E19970));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word34, 0) = float(fpu.pop());
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    word30 = x0.u[0];
    ecx = word30;
    ecx &= 0x7FFFFFFFu;
    word34 = ecx;
    goto at6DBB28;
at6DBB1F:
    x0 = {};
    word34 = x0.u[0];
at6DBB28:
    if (part<u8>(arg2, 0) == 0) goto at6DBB7E;
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x54);
    eax = entry - 0x1C;
    word40 = eax;
    ecx = esi;
    enter(c, entry - 0x40, edx, game::exe::fn::render::BSP_GuiElement_ApplyHighlightPulse + 0x7D);
    if (u8(ebx) == 0) goto at6DBB53;
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
    goto at6DBB55;
at6DBB53:
    fpu.push(1.0);
at6DBB55:
    fpu[0] = fpu.mul(fpu[0], part<float>(arg3, 0));
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x50);
    ecx = entry - 0x1C;
    word40 = ecx;
    part<float>(word10, 0) = float(fpu.pop());
    ecx = esi;
    enter(c, entry - 0x40, edx, game::exe::fn::render::BSP_GuiElement_ApplyHighlightPulse + 0xAB);
    esi = word3C;
    ebx = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
at6DBB7E:
    { const u8 left = part<u8>(arg1, 0), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(part<float>(word34, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF8FC8));
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    memory<float>(esi + 0x94) = float(fpu.pop());
    if (zero) goto at6DBBF5;
    word40 = edi;
    edi = 0;
    word28 = edi;
    word24 = edi;
    word20 = edi;
    edx = entry - 0x2C;
    ecx = esi;
    word4 = edi;
    enter(c, entry - 0x40, game::exe::fn::hud::BSP_GuiElement_CollectDescendants, game::exe::fn::render::BSP_GuiElement_ApplyHighlightPulse + 0xFB);  // GuiElement_CollectDescendants
    esi = edi + 1;
    edi = edi;
at6DBBC0:
    ecx = word28;
    if (ecx == edi) goto at6DBBF4;
    eax = word24;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at6DBBEB;
    eax = memory<u32>(ecx + esi * 4);
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x94) = x0.u[0];
    esi += 1;
    goto at6DBBC0;
at6DBBEB:
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::ship::deleteSlot, game::exe::fn::render::BSP_GuiElement_ApplyHighlightPulse + 0x131);  // _free
at6DBBF4:
    edi = word40;
at6DBBF5:
    ecx = wordC;
    esi = word3C;
    ebx = word38;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}

// 6DE000
// to be polished: plain form, because: plain form asked for
void enter_6DE000(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::fn_6DE000;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    word40 = ebp;
    ebp = arg1;
    word44 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + 4);
    ebx = 0;
    { const u8 left = memory<u8>(eax + 0x1D), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word48 = edi;
    if (!zero) goto at6DE045;
    edx = memory<u32>(ebp);
at6DE032:
    if (memory<u32>(eax + 0xC) >= edx) goto at6DE03C;
    eax = memory<u32>(eax + 8);
    goto at6DE040;
at6DE03C:
    ecx = eax;
    eax = memory<u32>(eax);
at6DE040:
    if (memory<u8>(eax + 0x1D) == u8(ebx)) goto at6DE032;
at6DE045:
    { const u32 left = ecx, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    edi = ecx;
    if (zero) goto at6DE058;
    eax = memory<u32>(ebp);
    if (eax >= memory<u32>(ecx + 0xC)) goto at6DE124;
at6DE058:
    ecx = entry - 0x28;
    enter(c, entry - 0x48, game::exe::fn::other::fn_6D8700, game::exe::fn::mission::fn_6DE000 + 0x61);
    word24 = eax;
    memory<u8>(eax + 0x19) = u8(1);
    eax = word24;
    memory<u32>(eax + 4) = eax;
    eax = word24;
    memory<u32>(eax) = eax;
    eax = word24;
    memory<u32>(eax + 8) = eax;
    word20 = ebx;
    ecx = arg1;
    edx = memory<u32>(ecx);
    eax = entry - 0x28;
    word4C = eax;
    ecx = entry - 0x18;
    word4 = ebx;
    word1C = edx;
    enter(c, entry - 0x4C, game::exe::fn::other::fn_6DC760, game::exe::fn::mission::fn_6DE000 + 0x9D);
    ecx = entry - 0x1C;
    word4C = ecx;
    word50 = edi;
    word54 = esi;
    edx = entry - 0x38;
    word58 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x58, game::exe::fn::other::fn_6DDB40, game::exe::fn::mission::fn_6DE000 + 0xB5);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    eax = word14;
    edx = memory<u32>(eax);
    word4C = eax;
    ecx = entry - 0x18;
    word50 = ecx;
    word54 = edx;
    ebp = ecx;
    word58 = ebp;
    eax = entry - 0x30;
    word5C = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::other::fn_6DB970, game::exe::fn::mission::fn_6DE000 + 0xD8);
    ecx = word14;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::ship::deleteSlot, game::exe::fn::mission::fn_6DE000 + 0xE2);  // _free
    eax = word24;
    word4C = eax;
    ecx = entry - 0x28;
    word50 = ecx;
    word14 = ebx;
    word10 = ebx;
    edx = memory<u32>(eax);
    word54 = edx;
    ebp = ecx;
    word58 = ebp;
    edx = entry - 0x30;
    word5C = edx;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x5C, game::exe::fn::other::fn_6DB970, game::exe::fn::mission::fn_6DE000 + 0x10F);
    eax = word24;
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::ship::deleteSlot, game::exe::fn::mission::fn_6DE000 + 0x119);  // _free
    word24 = ebx;
    word20 = ebx;
at6DE124:
    if (esi != ebx) goto at6DE12D;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::fn_6DE000 + 0x12D);  // LIBCRT_unmatched_00bf6713
at6DE12D:
    if (edi != memory<u32>(esi + 4)) goto at6DE137;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::fn_6DE000 + 0x137);  // LIBCRT_unmatched_00bf6713
at6DE137:
    ecx = wordC;
    eax = edi + 0x10;
    edi = word48;
    esi = word44;
    ebp = word40;
    ebx = word3C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_GuiElement_ApplyHighlightPulse), "auto_menu", "GuiElement_ApplyHighlightPulse", enter_6DBAC0},
    {s32(game::exe::fn::mission::fn_6DE000), "auto_menu", "sub_6DE000", enter_6DE000},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006DBAC0 = &::game::xmenu6dbac0b::enter_6DBAC0; extern "C" void k3_006DBAC0(x32::Cpu& c) { k3a_006DBAC0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_006DE000 = &::game::xmenu6dbac0b::enter_6DE000; extern "C" void k3_006DE000(x32::Cpu& c) { k3a_006DE000(c); }   // K3 direct target (batch 6: adapter of this module)
