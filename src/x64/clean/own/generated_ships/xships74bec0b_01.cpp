// xships74bec0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships74bec0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xships74bec0b {
namespace {
// 74BEC0
// to be polished: plain form, because: plain form asked for
void enter_74BEC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_LandingShip_InitAll);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x8Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = ecx;
    enter(c, esp, game::exe::fn::ship::init, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x2C);  // UnitInstance_SEntityInit
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3958); x0 = {}; x0.u[0] = bits; }
    memory<u8>(ebp + 0x118A) = u8(0);
    memory<u8>(ebp + 0x1189) = u8(0);
    memory<u8>(ebp + 0x1188) = u8(0);
    memory<u8>(ebp + 0x118B) = u8(0);
    memory<u8>(ebp + 0x118C) = u8(0);
    memory<u32>(ebp + 0x1190) = x0.u[0];
    memory<u32>(esp + 0x1C) = 1;
at74BF27:
    push(c, 1);
    edi = 0;
    push(c, 5);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = edi;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x7E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == edi) goto at74BF5C;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::rampa);  // "rampa"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x99);  // _memcpy
    esp += 0xCu;
at74BF5C:
    edx = memory<u32>(esp + 0x1C);
    push(c, edx);
    ecx = esp + 0x18;
    memory<u32>(esp + 0xA8) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AppendInt, game::exe::fn::planes::BSP_LandingShip_InitAll + 0xB1);  // NativeString_AppendInt
    esi = memory<u32>(esp + 0x18);
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto at74BF80;
    eax = game::exe::var::data::data_E1AEC2;
at74BF80:
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::entity::getVisualClassField160, game::exe::fn::planes::BSP_LandingShip_InitAll + 0xC8);  // Entity_GetVisualClassField160
    ecx = eax;
    enter(c, esp, game::exe::fn::node::find, game::exe::fn::planes::BSP_LandingShip_InitAll + 0xCF);  // Model_FindNoteNode
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x48) = eax;
    if (zero) goto at74C0A7;
    eax = memory<u32>(esp + 0x1C);
    esp -= 0x4Cu;
    edi = esp;
    ecx = 0x13u;
    esi = esp + 0x98;
    ebx = ebp + 0x1194;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::ships::fn_74BA20, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x100);
    esi = memory<u32>(ebx + 8);
    if (memory<u32>(ebx + 4) <= esi) goto at74BFCD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x10D);  // LIBCRT_unmatched_00bf6713
at74BFCD:
    eax = esi - 0x4C;
    { const u32 left = eax, right = memory<u32>(ebx + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x24) = esi;
    if (!carry && !zero) goto at74BFDE;
    if (eax >= memory<u32>(ebx + 4)) goto at74BFE3;
at74BFDE:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x123);  // LIBCRT_unmatched_00bf6713
at74BFE3:
    esi += u32(-76);
    if (esi < memory<u32>(ebx + 8)) goto at74BFF0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x130);  // LIBCRT_unmatched_00bf6713
at74BFF0:
    ecx = memory<u32>(esp + 0x48);
    memory<u32>(esi) = ecx;
    enter(c, esp, game::exe::fn::ship::movePeriscope, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x13B);  // Node_GetLocalMatrix
    fpu.push(memory<float>(eax));
    memory<float>(esi + 4) = float(fpu.pop());
    x0 = {};
    fpu.push(memory<float>(eax + 4));
    memory<u32>(esp + 0x1C) += 1;
    memory<float>(esi + 8) = float(fpu.pop());
    memory<u32>(esp + 0xA4) = 0xFFFFFFFFu;
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(esi + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(esi + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(esi + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(esi + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(esi + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(esi + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(esi + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(esi + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(esi + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(esi + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(esi + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(esi + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    eax = memory<u32>(esp + 0x18);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<float>(esi + 0x40) = float(fpu.pop());
    memory<u32>(esi + 0x44) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3CCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x48) = x0.u[0];
    if (zero) goto at74BF27;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x1DB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x1E2);  // SizedStoragePool_ReturnBlock
    goto at74BF27;
at74C0A7:
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = 0xFFFFFFFFu;
    if (zero) goto at74C0CD;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x206);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x20D);  // SizedStoragePool_ReturnBlock
at74C0CD:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4ADC); x1 = {}; x1.u[0] = bits; }
    push(c, 0xAu);
    memory<u32>(ebp + 0x11A4) = x0.u[0];
    memory<u32>(ebp + 0x11AC) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3958); x0 = {}; x0.u[0] = bits; }
    ebx = 0xFu;
    push(c, game::exe::var::text::soldierbox);  // "soldierbox"
    ecx = esp + 0x34;
    memory<u32>(ebp + 0x11A8) = x1.u[0];
    memory<u32>(ebp + 0x11B0) = x0.u[0];
    memory<u32>(esp + 0x4C) = ebx;
    memory<u32>(esp + 0x48) = edi;
    memory<u8>(esp + 0x38) = u8(0);
    enter(c, esp, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x262);  // CharacterString_AssignCounted
    eax = memory<u32>(ebp + 0x538);
    eax = memory<u32>(eax + 0x50);
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0xAC) = 1;
    enter(c, esp, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x284);  // GameResource_LookupNamedPointGroup
    { const u32 left = memory<u32>(esp + 0x44), right = 0x10u, result = u32(left - right); carry = left < right; }
    esi = eax;
    memory<u32>(esp + 0xA4) = 0xFFFFFFFFu;
    if (carry) goto at74C165;
    eax = memory<u32>(esp + 0x30);
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x2A2);  // _free
    esp += 4;
at74C165:
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x44) = ebx;
    memory<u32>(esp + 0x40) = edi;
    memory<u8>(esp + 0x30) = u8(0);
    if (zero) goto at74C185;
    push(c, edi);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00484270, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x2C3);  // STL_inst_00484270
    goto at74C19E;
at74C185:
    x0 = {};
    memory<u32>(esp + 0x20) = x0.u[0];
    memory<u32>(esp + 0x24) = x0.u[0];
    memory<u32>(esp + 0x28) = x0.u[0];
    eax = esp + 0x20;
at74C19E:
    fpu.push(memory<float>(eax));
    push(c, 0xAu);
    memory<float>(ebp + 0x1214) = float(fpu.pop());
    push(c, game::exe::var::text::soldierbox);  // "soldierbox"
    fpu.push(memory<float>(eax + 4));
    ecx = esp + 0x34;
    memory<float>(ebp + 0x1218) = float(fpu.pop());
    memory<u32>(esp + 0x4C) = ebx;
    fpu.push(memory<float>(eax + 8));
    memory<u32>(esp + 0x48) = edi;
    memory<float>(ebp + 0x121C) = float(fpu.pop());
    memory<u8>(esp + 0x38) = u8(0);
    enter(c, esp, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x315);  // CharacterString_AssignCounted
    edx = memory<u32>(ebp + 0x538);
    ecx = memory<u32>(edx + 0x50);
    push(c, 2);
    eax = esp + 0x30;
    push(c, eax);
    memory<u32>(esp + 0xAC) = 2;
    enter(c, esp, game::exe::fn::files::BSP_GameResource_LookupNamedPointGroup, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x335);  // GameResource_LookupNamedPointGroup
    { const u32 left = memory<u32>(esp + 0x44), right = 0x10u, result = u32(left - right); carry = left < right; }
    esi = eax;
    if (carry) goto at74C20B;
    ecx = memory<u32>(esp + 0x30);
    push(c, ecx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x348);  // _free
    esp += 4;
at74C20B:
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x44) = ebx;
    memory<u32>(esp + 0x40) = edi;
    memory<u8>(esp + 0x30) = u8(0);
    if (zero) goto at74C22B;
    push(c, edi);
    edx = esp + 0x24;
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_inst_00484270, game::exe::fn::planes::BSP_LandingShip_InitAll + 0x369);  // STL_inst_00484270
    goto at74C244;
at74C22B:
    x0 = {};
    memory<u32>(esp + 0x20) = x0.u[0];
    memory<u32>(esp + 0x24) = x0.u[0];
    memory<u32>(esp + 0x28) = x0.u[0];
    eax = esp + 0x20;
at74C244:
    fpu.push(memory<float>(eax));
    ecx = memory<u32>(esp + 0x9C);
    memory<float>(ebp + 0x1220) = float(fpu.pop());
    edi = pop(c);
    fpu.push(memory<float>(eax + 4));
    esi = pop(c);
    memory<float>(ebp + 0x1224) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0x1228) = float(fpu.pop());
    memory<u32>(x32::g_fs) = ecx;
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_LandingShip_InitAll), "auto_ships", "LandingShip_InitAll", enter_74BEC0},
};
const bool installed = install(rows);
}  // namespace
}
