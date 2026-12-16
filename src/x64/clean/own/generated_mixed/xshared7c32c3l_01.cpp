// xshared7c32c3l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared7c32c3l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared7c32c3l {
namespace {
// 7C32C3
// to be polished: plain form, because: plain form asked for
void enter_7C32C3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    goto at7C32C3;
at7C32B0:
    ecx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(edi - 0x10);
    esi = memory<u32>(ecx - 0x10);
    ecx -= 0x10u;
    edi -= 0x10u;
    ebx -= 0x10u;
at7C32C3:
    ebp -= 0x10u;
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1C) = ecx;
    if (zero) goto at7C32F8;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ecx) = eax;
    if (zero) goto at7C32DE;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::shared::fn_7C32C3 + 0x1B);
at7C32DE:
    if (esi == 0) goto at7C32F8;
    eax = esi + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::shared::fn_7C32C3 + 0x29);
    if (eax != 0) goto at7C32F8;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_7C32C3 + 0x35);
at7C32F8:
    { const u32 left = edi, right = memory<u32>(esp + 0x14), result = u32(left - right); zero = result == 0; }
    fpu.push(memory<float>(ebx - 8));
    memory<float>(ebp - 8) = float(fpu.pop());
    fpu.push(memory<float>(ebx - 4));
    memory<float>(ebp - 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx));
    memory<float>(ebp) = float(fpu.pop());
    if (!zero) goto at7C32B0;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    eax = memory<u32>(esp + 0x10);
    edi = pop(c);
    c.esp = esp + 4; return;
}

// 7D5D20
// to be polished: plain form, because: plain form asked for
void enter_7D5D20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word690 = memory<u32>(entry - 0x690);
    u32 &word694 = memory<u32>(entry - 0x694), &word698 = memory<u32>(entry - 0x698), &word69C = memory<u32>(entry - 0x69C), &word6A0 = memory<u32>(entry - 0x6A0);
    u32 &word6A4 = memory<u32>(entry - 0x6A4), &word6A8 = memory<u32>(entry - 0x6A8), &word6AC = memory<u32>(entry - 0x6AC), &word6B0 = memory<u32>(entry - 0x6B0);
    u32 &word6B4 = memory<u32>(entry - 0x6B4), &word6B8 = memory<u32>(entry - 0x6B8), &word6BC = memory<u32>(entry - 0x6BC), &word6C0 = memory<u32>(entry - 0x6C0);
    u32 &word6C4 = memory<u32>(entry - 0x6C4), &word6C8 = memory<u32>(entry - 0x6C8), &word6CC = memory<u32>(entry - 0x6CC), &word6D0 = memory<u32>(entry - 0x6D0);
    u32 &word6D4 = memory<u32>(entry - 0x6D4), &word6D8 = memory<u32>(entry - 0x6D8), &word6DC = memory<u32>(entry - 0x6DC), &word6E0 = memory<u32>(entry - 0x6E0);
    u32 &word6E4 = memory<u32>(entry - 0x6E4), &word6E8 = memory<u32>(entry - 0x6E8), &word6EC = memory<u32>(entry - 0x6EC), &word6F0 = memory<u32>(entry - 0x6F0);
    u32 &word6F4 = memory<u32>(entry - 0x6F4), &word6F8 = memory<u32>(entry - 0x6F8), &word6FC = memory<u32>(entry - 0x6FC), &word700 = memory<u32>(entry - 0x700);
    u32 &word704 = memory<u32>(entry - 0x704), &word708 = memory<u32>(entry - 0x708), &word70C = memory<u32>(entry - 0x70C), &word710 = memory<u32>(entry - 0x710);
    u32 &word714 = memory<u32>(entry - 0x714), &word718 = memory<u32>(entry - 0x718), &word71C = memory<u32>(entry - 0x71C), &word720 = memory<u32>(entry - 0x720);
    u32 &word724 = memory<u32>(entry - 0x724), &word728 = memory<u32>(entry - 0x728), &word730 = memory<u32>(entry - 0x730), &word734 = memory<u32>(entry - 0x734);
    u32 &word73C = memory<u32>(entry - 0x73C), &word740 = memory<u32>(entry - 0x740), &word744 = memory<u32>(entry - 0x744), &word748 = memory<u32>(entry - 0x748);
    u32 &word74C = memory<u32>(entry - 0x74C), &word750 = memory<u32>(entry - 0x750), &word754 = memory<u32>(entry - 0x754), &word758 = memory<u32>(entry - 0x758);
    u32 &word75C = memory<u32>(entry - 0x75C), &word760 = memory<u32>(entry - 0x760), &word764 = memory<u32>(entry - 0x764), &word768 = memory<u32>(entry - 0x768);
    u32 &word76C = memory<u32>(entry - 0x76C), &word770 = memory<u32>(entry - 0x770), &word778 = memory<u32>(entry - 0x778);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_Plane_ReadPropertyBag;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    x0 = {};
    word754 = ebx;
    word758 = ebp;
    word75C = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x538);
    word760 = edi;
    edi = 0;
    memory<u32>(esi + 0xC08) = edi;
    memory<u8>(esi + 0xC0C) = u8(0);
    { const u32 bits = memory<u32>(eax + 0x5FC); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at7D5D6E;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at7D5D6E:
    memory<u32>(esi + 0xE84) = x0.u[0];
    memory<u8>(esi + 0xE88) = u8(0);
    enter(c, entry - 0x760, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x62);  // GameTuning_GetSingleton
    { const u32 bits = memory<u32>(eax + 0x88); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    memory<u32>(esi + 0xA2C) = x0.u[0];
    memory<u32>(esi + 0xA20) = x0.u[0];
    enter(c, entry - 0x760, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x83);
    ecx = esi;
    enter(c, entry - 0x760, game::exe::fn::weapons::unit_bind_gun_groups_009575d0, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x8A);  // unit_bind_gun_groups_009575d0
    ecx = esi;
    enter(c, entry - 0x760, game::exe::fn::units::initializeScene, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x91);  // UnitInstance_InitializeSceneBindings
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3804); x2 = {}; x2.u[0] = bits; }
    memory<u8>(esi + 0xC34) = u8(0);
    word6A4 = edi;
    word6A0 = edi;
    word69C = edi;
    part<u8>(word71C, 0) = u8(0);
    word718 = x1.u[0];
    word714 = x1.u[0];
    word710 = x1.u[0];
    word70C = x1.u[0];
    word6E8 = x1.u[0];
    word6F8 = x1.u[0];
    word708 = x1.u[0];
    word6EC = x0.u[0];
    word6F0 = x0.u[0];
    word6F4 = x0.u[0];
    word6FC = x0.u[0];
    word700 = x0.u[0];
    word704 = x0.u[0];
    word6DC = x0.u[0];
    word6E0 = x0.u[0];
    word6E4 = x0.u[0];
    word6D0 = x0.u[0];
    word6D4 = x0.u[0];
    word6D8 = x0.u[0];
    word6C4 = x0.u[0];
    word6C8 = x0.u[0];
    word6CC = x0.u[0];
    word6C0 = edi;
    word6BC = x0.u[0];
    word6B8 = x0.u[0];
    word6B4 = x2.u[0];
    word6B0 = x2.u[0];
    word6A8 = edi;
    word6AC = edi;
    word4 = edi;
    ecx = 0x13u;
    eax = entry - 0x628;
    edx = 1;
at7D5ED2:
    memory<u32>(eax - 0x14) = edx;
    memory<u32>(eax - 0x24) = x0.u[0];
    memory<u32>(eax - 0x20) = x0.u[0];
    memory<u32>(eax - 0x1C) = edi;
    memory<u32>(eax - 0x18) = edi;
    memory<u32>(eax + 0x10) = x1.u[0];
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax - 0x10) = x1.u[0];
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 8) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(eax - 4) = x0.u[0];
    memory<u32>(eax - 8) = x0.u[0];
    memory<u32>(eax - 0xC) = x0.u[0];
    memory<u32>(eax + 0x1C) = x0.u[0];
    memory<u32>(eax + 0x18) = x0.u[0];
    memory<u32>(eax + 0x14) = x0.u[0];
    memory<u32>(eax + 0x28) = x0.u[0];
    memory<u32>(eax + 0x24) = x0.u[0];
    memory<u32>(eax + 0x20) = x0.u[0];
    eax += 0x50u;
    ecx -= edx;
    if (s32(ecx) >= 0) goto at7D5ED2;
    eax = memory<u32>(esi + 0x360);
    if (eax == edi) goto at7D5F48;
    eax = memory<u32>(eax + 0x160);
    goto at7D5F4A;
at7D5F48:
    eax = 0;
at7D5F4A:
    ebx = memory<u32>(eax + 0x50);
    { const u32 left = ebx, right = memory<u32>(eax + 0x54), result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = eax + 0x4C;
    if (carry || zero) goto at7D5F5A;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x23A);  // LIBCRT_unmatched_00bf6713
at7D5F5A:
    word750 = edi;
    word74C = ebx;
    edi = entry - 0x608;
at7D5F70:
    ecx = esi;
    enter(c, entry - 0x760, game::exe::fn::entity::getVisualClassField160, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x257);  // Entity_GetVisualClassField160
    ebp = eax;
    ebx = memory<u32>(ebp + 0x54);
    ebp += 0x4Cu;
    if (memory<u32>(ebp + 4) <= ebx) goto at7D5F89;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x269);  // LIBCRT_unmatched_00bf6713
at7D5F89:
    eax = word750;
    if (eax == 0) goto at7D5F95;
    if (eax == ebp) goto at7D5F9A;
at7D5F95:
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x27A);  // LIBCRT_unmatched_00bf6713
at7D5F9A:
    if (word74C == ebx) goto at7D60B2;
    if (word750 != 0) goto at7D5FB0;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x290);  // LIBCRT_unmatched_00bf6713
at7D5FB0:
    eax = word74C;
    ecx = word750;
    if (eax < memory<u32>(ecx + 8)) goto at7D5FC2;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x2A2);  // LIBCRT_unmatched_00bf6713
at7D5FC2:
    edx = word74C;
    eax = memory<u32>(edx);
    ecx = memory<u32>(eax + 0x14);
    memory<u32>(edi - 0xC) = ecx;
    edx = memory<u32>(eax + 0x18);
    memory<u32>(edi - 8) = edx;
    ecx = memory<u32>(eax + 0x1C);
    memory<u32>(edi - 4) = ecx;
    edx = memory<u32>(eax + 0x20);
    memory<u32>(edi) = edx;
    ecx = memory<u32>(eax + 0x24);
    memory<u32>(edi + 4) = ecx;
    edx = memory<u32>(eax + 0x28);
    eax = 0x8000u;
    memory<u32>(edi - 0x3C) = eax;
    memory<u32>(edi - 0x38) = eax;
    eax = word6A0;
    { const u32 left = eax, right = word69C, result = u32(left - right); zero = result == 0; }
    memory<u32>(edi + 8) = edx;
    ebp = edi - 0x44;
    if (!zero) goto at7D6074;
    eax = word69C;
    eax = eax + eax + 2;
    ecx = eax * 4;
    word764 = ecx;
    word69C = eax;
    enter(c, entry - 0x764, game::exe::fn::memory::takeBytes, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x308);  // operator_new
    ebx = eax;
    eax = 0;
    if (word6A0 <= eax) goto at7D6059;
    ecx = ebx;
at7D603A:
    if (ecx == 0) goto at7D604A;
    edx = word6A4;
    edx = memory<u32>(edx + eax * 4);
    memory<u32>(ecx) = edx;
at7D604A:
    eax += 1;
    ecx += 4;
    if (eax < word6A0) goto at7D603A;
at7D6059:
    eax = word6A4;
    if (eax == 0) goto at7D606D;
    word764 = eax;
    enter(c, entry - 0x764, game::exe::fn::crt::free, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x34A);  // _free_00bf6989
at7D606D:
    word6A4 = ebx;
at7D6074:
    eax = word6A4;
    ecx = word6A0;
    eax = eax + ecx * 4;
    if (eax == 0) goto at7D608B;
    memory<u32>(eax) = ebp;
at7D608B:
    edx = word74C;
    eax = word750;
    word6A0 += 1;
    edi += 0x50u;
    if (edx < memory<u32>(eax + 8)) goto at7D60A8;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x388);  // LIBCRT_unmatched_00bf6713
at7D60A8:
    word74C += 8;
    goto at7D5F70;
at7D60B2:
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    word6A8 = esi;
    word6AC = game::exe::var::data::data_E0B04C;
    if (zero) goto at7D60D5;
    edi = esi + 0xCC;
    goto at7D611F;
at7D60D5:
    ecx = memory<u32>(esi + 0x3C);
    if (ecx == 0) goto at7D60E1;
    enter(c, entry - 0x760, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x3C1);  // EntityPose_RefreshWorld
at7D60E1:
    eax = memory<u32>(esi + 0x3C);
    if (eax == 0) goto at7D6100;
    eax += 0xCCu;
    word764 = eax;
    ecx = entry - 0x68C;
    word768 = ecx;
    ecx = esi + 0x74;
    enter(c, entry - 0x768, game::exe::fn::ship::multiplied, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x3DE);  // Matrix_Multiply4x4
    goto at7D6103;
at7D6100:
    eax = esi + 0x74;
at7D6103:
    edi = esi + 0xCC;
    word764 = eax;
    ecx = edi;
    enter(c, entry - 0x764, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x3F1);  // Matrix_Copy4x4X87
    memory<u8>(esi + 0xC8) = u8(1);
    memory<u8>(esi + 0x10C) = u8(0);
at7D611F:
    word764 = edi;
    ecx = entry - 0x708;
    enter(c, entry - 0x764, game::exe::fn::planes::makePhysicsPose, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x409);
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x18);
    eax = entry - 0x71C;
    word764 = eax;
    enter(c, entry - 0x764, game::exe::fn::other::Dyn_World_CreateBody, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x41C);  // Dyn_World_CreateBody
    x0 = {};
    memory<u32>(esi + 0x804) = eax;
    eax = memory<u32>(esi + 0x538);
    memory<u32>(esi + 0xAA0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = esi + 0xAB0;
    memory<u32>(esi + 0xABC) = eax;
    memory<u32>(esi + 0xBC4) = x0.u[0];
    enter(c, entry - 0x760, game::exe::fn::planes::resetMotion, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x454);  // PlaneFlightController_ResetMotion
    ecx = esi;
    enter(c, entry - 0x760, game::exe::fn::models::BSP_Plane_ScanModelPartRecords, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x45B);  // Plane_ScanModelPartRecords
    ecx = esi;
    enter(c, entry - 0x760, game::exe::fn::planes::BSP_Plane_CreateBowWaveEffects, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x462);  // Plane_CreateBowWaveEffects
    word764 = 0x80u;
    memory<u8>(esi + 0xA9C) = u8(0);
    enter(c, entry - 0x764, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x473);  // operator_new_00bf681b
    word750 = eax;
    ebx = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at7D61B2;
    word764 = esi;
    ecx = eax;
    enter(c, entry - 0x764, game::exe::fn::models::BSP_PlaneActuatorBlock_Construct, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x490);  // PlaneActuatorBlock_Construct
    goto at7D61B4;
at7D61B2:
    eax = 0;
at7D61B4:
    memory<u32>(esi + 0xDEC) = eax;
    memory<u32>(esi + 0xC50) = ebx;
    ecx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(ecx + 0x1FE4);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at7D61DD;
    if (eax != 1) goto at7D6225;
at7D61DD:
    eax = memory<u32>(esi + 0x54);
    ecx = memory<u32>(ecx + 0x5FC);
    if (eax == memory<u32>(ecx + 0x908)) goto at7D6225;
    word764 = 0xCCu;
    enter(c, entry - 0x764, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x4D8);  // operator_new_00bf681b
    word750 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at7D6215;
    word764 = esi;
    ecx = eax;
    enter(c, entry - 0x764, game::exe::fn::planes::BSP_PlaneNeighbours_Construct, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x4F3);  // PlaneNeighbours_Construct
    goto at7D6217;
at7D6215:
    eax = 0;
at7D6217:
    part<u8>(word4, 0) = u8(0);
    memory<u32>(esi + 0xC50) = eax;
at7D6225:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D34));
    part<float>(word764, 0) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    memory<u8>(esi + 0xDF0) = u8(0);
    part<float>(word768, 0) = float(fpu.pop());
    enter(c, entry - 0x768, game::exe::fn::random::between, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x52C);  // Random_UniformFloatRange
    x0 = {};
    memory<float>(esi + 0xC44) = float(fpu.pop());
    eax = memory<u32>(esi + 0x538);
    memory<u32>(esi + 0xC20) = ebx;
    memory<u32>(esi + 0xBF4) = ebx;
    memory<u8>(esi + 0xBF8) = u8(0);
    memory<u8>(esi + 0xC02) = u8(0);
    memory<u32>(esi + 0xBFC) = x0.u[0];
    eax = memory<u32>(eax + 0x210);
    edi = esi + 0x7C4;
    memory<u32>(esi + 0x730) = eax;
    ecx = memory<u32>(edi + 0x14);
    if (ecx == esi) goto at7D62AD;
    if (ecx == ebx) goto at7D62A1;
    edx = edi;
    enter(c, entry - 0x760, game::exe::fn::entity::watchEnds, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x581);  // Observer_UnregisterPair
at7D62A1:
    edx = edi;
    ecx = esi;
    memory<u32>(edi + 0x14) = esi;
    enter(c, entry - 0x760, game::exe::fn::entity::watch, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x58D);  // Observer_RegisterPair
at7D62AD:
    setWord(edx, memory<u16>(esi + 0x174));
    memory<u16>(edi + 0x18) = u16(u16(edx));
    eax = memory<u32>(esi + 0x170);
    edx = memory<u32>(eax);
    ecx = esi + 0x170;
    enter(c, entry - 0x760, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x5A8);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x740) = eax;
    eax = memory<u32>(esi + 0x54);
    memory<u32>(esi + 0x744) = eax;
    edi = esi + 0xBCC;
    memory<u32>(edi + 8) = x0.u[0];
    memory<u32>(edi + 4) = x0.u[0];
    memory<u32>(edi) = x0.u[0];
    memory<u32>(edi + 0x18) = x0.u[0];
    memory<u32>(edi + 0x14) = x0.u[0];
    memory<u32>(edi + 0x10) = x0.u[0];
    memory<u32>(edi + 0xC) = x0.u[0];
    x0 = {};
    ebx = esi + 0xBE8;
    word764 = 0;
    ecx = esi + 0xC98;
    word768 = esi;
    memory<u32>(ebx + 8) = x0.u[0];
    memory<u32>(ebx + 4) = x0.u[0];
    memory<u32>(ebx) = x0.u[0];
    enter(c, entry - 0x768, game::exe::fn::planes::BSP_PlaneFxComponent_LoadFromClass, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x60C);  // PlaneFxComponent_LoadFromClass
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 4);
    ebp = 1;
    ecx -= ebp;
    if (ecx == 0) goto at7D6441;
    ecx -= ebp;
    if (ecx != 0) goto at7D6639;
    ebp = memory<u32>(eax + 8);
    if (memory<u8>(ebp + 0x12A) == u8(ecx)) goto at7D635F;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3850); x0 = {}; x0.u[0] = bits; }
    goto at7D6367;
at7D635F:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
at7D6367:
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x40);
    memory<u32>(esi + 0xAA0) = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x114); x0 = {}; x0.u[0] = bits; }
    word698 = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x118); x0 = {}; x0.u[0] = bits; }
    eax = entry - 0x698;
    word694 = x0.u[0];
    { const u32 bits = memory<u32>(ebp + 0x11C); x0 = {}; x0.u[0] = bits; }
    word764 = eax;
    ecx = esi;
    word690 = x0.u[0];
    enter(c, entry - 0x764, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x693);
    eax = memory<u8>(ebp + 0x128);
    edx = memory<u32>(esi);
    memory<u32>(esi + 0xAAC) = eax;
    ecx = memory<u8>(ebp + 0xC4);
    memory<u32>(esi + 0x58) = ecx;
    eax = memory<u32>(ebp + 0xB8);
    word764 = eax;
    eax = memory<u32>(edx + 0x128);
    ecx = esi;
    enter(c, entry - 0x764, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x6BD);
    eax = memory<u8>(ebp + 0x129);
    { const u32 left = eax, right = 7, result = u32(left - right); zero = result == 0; }
    x0 = {};
    memory<u32>(esi + 0x900) = eax;
    memory<u8>(esi + 0x904) = u8(0);
    memory<u8>(esi + 0x910) = u8(0);
    memory<u32>(esi + 0x90C) = x0.u[0];
    if (!zero) goto at7D6410;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFDEB0); x0 = {}; x0.u[0] = bits; }
at7D6410:
    word764 = 1;
    ecx = esi;
    memory<u32>(esi + 0x908) = x0.u[0];
    enter(c, entry - 0x764, game::exe::fn::planes::stateChanged, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x701);  // Plane_NotifyFlightState
    ebp = memory<u32>(ebp + 0x12C);
    if (s32(ebp) < 0) goto at7D6639;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x1BC);
    word764 = ebp;
    ecx = esi;
    enter(c, entry - 0x764, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x71C);
    goto at7D6639;
at7D6441:
    eax = memory<u32>(eax + 8);
    word764 = game::exe::var::text::ShipYardLaunch;  // "ShipYardLaunch"
    ecx = eax;
    enter(c, entry - 0x764, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x730);  // ScenePropertyBag_Find
    if (eax == 0) goto at7D6474;
    if (memory<u8>(eax + 0xC) == 0) goto at7D6464;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3850); x0 = {}; x0.u[0] = bits; }
    goto at7D646C;
at7D6464:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
at7D646C:
    memory<u32>(esi + 0xAA0) = x0.u[0];
at7D6474:
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    word764 = game::exe::var::text::Velocity;  // "Velocity"
    enter(c, entry - 0x764, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x767);  // ScenePropertyBag_Find
    if (eax == 0) goto at7D64EA;
    if (memory<u32>(eax + 4) != ebp) goto at7D64EA;
    fpu.push(memory<float>(eax + 0xC));
    eax = memory<u32>(esi + 0x538);
    part<float>(word750, 0) = float(fpu.pop());
    fpu.push(part<float>(word750, 0));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D06588));
    part<float>(word734, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18C));
    part<float>(word750, 0) = float(fpu.pop());
    fpu.push(part<float>(word734, 0));
    fpu.push(part<float>(word750, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7D64CB;
    { const u32 bits = word734; x0 = {}; x0.u[0] = bits; }
    goto at7D64D1;
at7D64CB:
    { const u32 bits = word750; x0 = {}; x0.u[0] = bits; }
at7D64D1:
    word750 = x0.u[0];
    fpu.push(part<float>(word750, 0));
    word764 = ecx;
    ecx = esi + 0xAB0;
    part<float>(word764, 0) = float(fpu.pop());
    enter(c, entry - 0x764, game::exe::fn::render::BSP_PlaneFlightController_SetForwardSpeed, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x7CA);  // PlaneFlightController_SetForwardSpeed
at7D64EA:
    edx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(edx + 8);
    word764 = game::exe::var::planes::nameVelocity;  // "VelocitySI"
    enter(c, entry - 0x764, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x7DD);  // ScenePropertyBag_Find
    if (eax == 0) goto at7D6552;
    if (memory<u32>(eax + 4) != ebp) goto at7D6552;
    fpu.push(memory<float>(eax + 0xC));
    eax = memory<u32>(esi + 0x538);
    part<float>(word750, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18C));
    part<float>(word734, 0) = float(fpu.pop());
    fpu.push(part<float>(word750, 0));
    fpu.push(part<float>(word734, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7D6533;
    { const u32 bits = word750; x0 = {}; x0.u[0] = bits; }
    goto at7D6539;
at7D6533:
    { const u32 bits = word734; x0 = {}; x0.u[0] = bits; }
at7D6539:
    word750 = x0.u[0];
    fpu.push(part<float>(word750, 0));
    word764 = ecx;
    ecx = esi + 0xAB0;
    part<float>(word764, 0) = float(fpu.pop());
    enter(c, entry - 0x764, game::exe::fn::render::BSP_PlaneFlightController_SetForwardSpeed, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x832);  // PlaneFlightController_SetForwardSpeed
at7D6552:
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    word764 = game::exe::var::text::Vel3D;  // "Vel3D"
    enter(c, entry - 0x764, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x845);  // ScenePropertyBag_Find
    if (eax == 0) goto at7D65A0;
    if (memory<u32>(eax + 4) != 7) goto at7D65A0;
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x10); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x14); x2 = {}; x2.u[0] = bits; }
    ecx = entry - 0x748;
    word764 = ecx;
    ecx = esi + 0xAB0;
    word748 = x0.u[0];
    word744 = x1.u[0];
    word740 = x2.u[0];
    enter(c, entry - 0x764, game::exe::fn::render::BSP_PlaneFlightController_SetWorldVelocity, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x880);  // PlaneFlightController_SetWorldVelocity
at7D65A0:
    ebp = memory<u32>(esi);
    ecx = esi;
    ebp += 0x128u;
    enter(c, entry - 0x760, game::exe::fn::other::BSP_PropertyBag_GetSkill, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x88F);  // PropertyBag_GetSkill
    edx = memory<u32>(ebp);
    word764 = eax;
    ecx = esi;
    enter(c, entry - 0x764, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x897);
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    word764 = game::exe::var::planes::nameState;  // "State"
    enter(c, entry - 0x764, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x8AA);  // ScenePropertyBag_Find
    if (eax == 0) goto at7D65FD;
    if (memory<u32>(eax + 4) != 0) goto at7D65FD;
    eax = memory<u32>(eax + 0xC);
    { const u32 left = eax, right = 7, result = u32(left - right); zero = result == 0; }
    x0 = {};
    memory<u32>(esi + 0x900) = eax;
    memory<u8>(esi + 0x904) = u8(0);
    memory<u8>(esi + 0x910) = u8(0);
    memory<u32>(esi + 0x90C) = x0.u[0];
    if (!zero) goto at7D6628;
    goto at7D6620;
at7D65FD:
    x0 = {};
    memory<u32>(esi + 0x900) = 7;
    memory<u8>(esi + 0x904) = u8(0);
    memory<u8>(esi + 0x910) = u8(0);
    memory<u32>(esi + 0x90C) = x0.u[0];
at7D6620:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFDEB0); x0 = {}; x0.u[0] = bits; }
at7D6628:
    word764 = 1;
    ecx = esi;
    memory<u32>(esi + 0x908) = x0.u[0];
    enter(c, entry - 0x764, game::exe::fn::planes::stateChanged, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x919);  // Plane_NotifyFlightState
at7D6639:
    eax = memory<u32>(esi + 0xC0);
    ebp = 0;
    if (eax == ebp) goto at7D673C;
    eax = memory<u32>(eax + 4);
    eax -= 1;
    if (eax != 0) goto at7D673C;
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(ecx + 0x1FE4) == 2) goto at7D6710;
    ecx = esi;
    enter(c, entry - 0x760, game::exe::fn::weapons::BSP_Plane_HasChildGunOfSubtype156, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x94F);  // Plane_HasChildGunOfSubtype156
    if (u8(eax) == 0) goto at7D66C2;
    word764 = 0x558u;
    enter(c, entry - 0x764, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x95D);  // operator_new_00bf681b
    word750 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at7D6699;
    ecx = eax;
    enter(c, entry - 0x760, game::exe::fn::units::gunners, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x977);  // UnitGunneryAi_Construct
    goto at7D669B;
at7D6699:
    eax = 0;
at7D669B:
    memory<u32>(esi + 0x6DC) = eax;
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 4);
    ecx = esi + 0x310;
    word764 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x764, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x999);
    ecx = esi;
    enter(c, entry - 0x760, game::exe::fn::weapons::BSP_Plane_CreateChildGunAiBots, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x9A0);  // Plane_CreateChildGunAiBots
    goto at7D66C8;
at7D66C2:
    memory<u32>(esi + 0x6DC) = ebp;
at7D66C8:
    word764 = 0xBCu;
    enter(c, entry - 0x764, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x9B2);  // operator_new_00bf681b
    word750 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto at7D66EE;
    ecx = eax;
    enter(c, entry - 0x760, game::exe::fn::planes::BSP_PilotBot_Construct, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x9CC);  // PilotBot_Construct
    goto at7D66F0;
at7D66EE:
    eax = 0;
at7D66F0:
    memory<u32>(esi + 0xDF4) = eax;
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 4);
    ecx = esi + 0x310;
    word764 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x764, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x9EE);
    goto at7D671C;
at7D6710:
    memory<u32>(esi + 0x6DC) = ebp;
    memory<u32>(esi + 0xDF4) = ebp;
at7D671C:
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    word764 = game::exe::var::text::SubType;  // "SubType"
    enter(c, entry - 0x764, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xA0F);  // ScenePropertyBag_Find
    if (eax == ebp) goto at7D673C;
    eax = memory<u32>(eax + 0xC);
    memory<u32>(esi + 0xAAC) = eax;
at7D673C:
    ecx = esi;
    enter(c, entry - 0x760, game::exe::fn::planes::BSP_Plane_ComputePilotFires, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xA23);  // Plane_ComputePilotFires
    ecx = esi + 0x74;
    enter(c, entry - 0x760, game::exe::fn::math::makeSquare, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xA2B);  // Matrix_OrthonormalizeBasisRows
    ebp = memory<u32>(esi + 0x48);
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u8>(esi + 0xC8) = u8(0);
    memory<u8>(esi + 0x10C) = u8(0);
    if (zero) goto at7D676E;
at7D6760:
    ecx = ebp;
    enter(c, entry - 0x760, game::exe::fn::entity::forgetWorld, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xA47);  // SceneNode_InvalidateSubtreePose
    ebp = memory<u32>(ebp + 0x44);
    if (ebp != 0) goto at7D6760;
at7D676E:
    edx = memory<u32>(esi + 0x310);
    eax = memory<u32>(edx + 0xC);
    ecx = esi + 0x310;
    enter(c, entry - 0x760, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xA5F);
    eax = memory<u32>(esi + 0xC0);
    if (eax == 0) goto at7D7383;
    if (memory<u32>(eax + 4) != 3) goto at7D7383;
    ecx = (entry - 0x774);
    word750 = (entry - 0x774);
    word778 = ecx;
    ecx = esi;
    enter(c, entry - 0x778, game::exe::fn::saved::data, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xA88);  // SEntity_GetSavedEntityLuaData
    ecx = entry - 0x748;
    enter(c, entry - 0x774, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xA91);  // LuaReader_Construct
    eax = (entry - 0x768);
    ecx = entry - 0x748;
    part<u8>(word4, 0) = u8(5);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::plane;  // "_plane"
    enter(c, entry - 0x768, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xAB8);  // LuaReader_EnterKey
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 1;
    edx = esi + 0xC54;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::originalEquipmentIndex;  // "originalEquipmentIndex"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xAEF);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 1;
    ecx = esi + 0xC58;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::forcedDrop;  // "forcedDrop"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xB26);  // LuaReader_ReadField
    eax = (entry - 0x768);
    ecx = entry - 0x748;
    word750 = (entry - 0x768);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bulletBase;  // "_bulletBase"
    enter(c, entry - 0x768, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xB45);  // LuaReader_EnterKey
    edx = entry - 0x748;
    word764 = edx;
    ecx = esi + 0x72C;
    enter(c, entry - 0x764, game::exe::fn::weapons::BSP_BulletBase_ReadState, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xB55);  // BulletBase_ReadState
    ecx = entry - 0x748;
    enter(c, entry - 0x760, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xB5E);  // LuaReader_LeaveKeyThunk
    eax = (entry - 0x768);
    ecx = entry - 0x748;
    word750 = (entry - 0x768);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::squadron;  // "squadron"
    enter(c, entry - 0x768, game::exe::fn::script::BSP_LuaReader_HasKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xB7D);  // LuaReader_HasKey
    if (u8(eax) == 0) goto at7D694B;
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    edx = game::exe::var::text::squadron;  // "squadron"
    ecx = 0;
    ebp = entry - 0x750;
    word76C = edx;
    memory<u32>(eax) = 4;
    memory<u32>(eax + 4) = ebp;
    eax = word748;
    edx = memory<u32>(eax + 0x10);
    word770 = ecx;
    ecx = entry - 0x748;
    enter(c, entry - 0x770, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xBB1);
    eax = word750;
    memory<u32>(esi + 0x9D4) = eax;
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 1;
    ecx = esi + 0x9D0;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::formationIndex;  // "formationIndex"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xBF2);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 1;
    edx = esi + 0x9D8;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::squadronIndex;  // "squadronIndex"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xC29);  // LuaReader_ReadField
    goto at7D6955;
at7D694B:
    memory<u32>(esi + 0x9D4) = 0;
at7D6955:
    eax = (entry - 0x768);
    ecx = entry - 0x748;
    word750 = (entry - 0x768);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::control;  // "control"
    enter(c, entry - 0x768, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xC54);  // LuaReader_EnterKey
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0x9F0;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pwrInput;  // "pwrInput"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xC8B);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    edx = esi + 0x9E4;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::yawInput;  // "yawInput"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xCC2);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0x9EC;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rollInput;  // "rollInput"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xCF9);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    edx = esi + 0x9E8;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pitchInput;  // "pitchInput"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xD30);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0x9F4;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::airBrakeInput;  // "airBrakeInput"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xD67);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    edx = esi + 0x9FA;
    memory<u32>(eax) = 3;
    memory<u32>(eax + 4) = edx;
    word750 = (entry - 0x770);
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::gunFire;  // "gunFire"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xD9E);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 3;
    ecx = esi + 0x9F9;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::turboInput;  // "turboInput"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xDD5);  // LuaReader_ReadField
    ecx = entry - 0x748;
    enter(c, entry - 0x760, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xDDE);  // LuaReader_LeaveKeyThunk
    edx = word748;
    ecx = game::exe::var::text::dynamics;  // "dynamics"
    eax = 0;
    word764 = ecx;
    word768 = eax;
    eax = memory<u32>(edx + 4);
    ecx = entry - 0x748;
    enter(c, entry - 0x768, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xDF4);
    ecx = entry - 0x748;
    word764 = ecx;
    ecx = esi + 0xAB0;
    enter(c, entry - 0x764, game::exe::fn::render::BSP_PlaneFlightController_LoadFromArchive, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xE04);  // PlaneFlightController_LoadFromArchive
    edx = word748;
    eax = memory<u32>(edx + 8);
    ecx = entry - 0x748;
    enter(c, entry - 0x760, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xE11);
    eax = (entry - 0x768);
    ecx = entry - 0x748;
    word750 = (entry - 0x768);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::ctrlParams;  // "ctrlParams"
    enter(c, entry - 0x768, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xE30);  // LuaReader_EnterKey
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0xBB8;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rollF;  // "rollF"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xE67);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    edx = esi + 0xBB0;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::yawF;  // "yawF"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xE9E);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0xBC0;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::airBrakeF;  // "airBrakeF"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xED5);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    edx = esi + 0xBBC;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pwrF;  // "pwrF"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xF0C);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0xBB4;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pitchF;  // "pitchF"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xF43);  // LuaReader_ReadField
    ecx = entry - 0x748;
    enter(c, entry - 0x760, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xF4C);  // LuaReader_LeaveKeyThunk
    eax = (entry - 0x768);
    ecx = entry - 0x748;
    word750 = (entry - 0x768);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::controlFactors;  // "controlFactors"
    enter(c, entry - 0x768, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xF6B);  // LuaReader_EnterKey
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = edi;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rollFactor;  // "rollFactor"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xF9C);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    edx = esi + 0xBD0;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pitchFactor;  // "pitchFactor"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0xFD3);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0xBD4;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pwrFactor;  // "pwrFactor"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x100A);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    edx = esi + 0xBD8;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = edx;
    word750 = (entry - 0x770);
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::engFactor0;  // "engFactor0"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1041);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0xBDC;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::engFactor1;  // "engFactor1"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1078);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    edx = esi + 0xBE0;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::engFactor2;  // "engFactor2"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x10AF);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0xBE4;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::engFactor3;  // "engFactor3"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x10E6);  // LuaReader_ReadField
    ecx = entry - 0x748;
    enter(c, entry - 0x760, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x10EF);  // LuaReader_LeaveKeyThunk
    eax = (entry - 0x768);
    ecx = entry - 0x748;
    word750 = (entry - 0x768);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::controlShake;  // "controlShake"
    enter(c, entry - 0x768, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x110E);  // LuaReader_EnterKey
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = ebx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rollShake;  // "rollShake"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x113F);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    edx = esi + 0xBEC;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pitchShake;  // "pitchShake"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1176);  // LuaReader_ReadField
    word750 = (entry - 0x768);
    eax = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0xBF0;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pwrShake;  // "pwrShake"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x11AD);  // LuaReader_ReadField
    ecx = entry - 0x748;
    enter(c, entry - 0x760, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x11B6);  // LuaReader_LeaveKeyThunk
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    word764 = ecx;
    ecx = esi;
    part<float>(word764, 0) = float(fpu.pop());
    enter(c, entry - 0x764, game::exe::fn::planes::lookForSite, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x11C7);  // Plane_LandingSiteProbe
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 3;
    edx = esi + 0xC25;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bombing;  // "bombing"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x11FE);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    ecx = esi + 0xC28;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bombDelay;  // "bombDelay"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1235);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 3;
    ecx = esi + 0xC0C;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::playerControllable;  // "playerControllable"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x126C);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 1;
    ecx = esi + 0xC20;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::numBombsTriggered;  // "numBombsTriggered"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x12A3);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 3;
    edx = esi + 0xC35;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::lastGunState;  // "lastGunState"
    ecx = entry - 0x748;
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x12DA);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 3;
    ecx = entry - 0x72D;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::shootingListIn;  // "shootingListIn"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x130F);  // LuaReader_ReadField
    if (part<u8>(word730, 3) == 0) goto at7D703D;
    ecx = esi;
    enter(c, entry - 0x760, game::exe::fn::planes::beginFire, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x131D);  // Plane_RegisterFiringGuns
at7D703D:
    eax = (entry - 0x768);
    ecx = entry - 0x748;
    word750 = (entry - 0x768);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::failures;  // "failures"
    enter(c, entry - 0x768, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x133C);  // LuaReader_EnterKey
    edi = 0;
    edi = edi;
at7D7060:
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 3;
    edx = edi + esi + 0xC36;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1374);  // LuaReader_ReadField
    edi += 1;
    if (s32(edi) < 4) goto at7D7060;
    ecx = entry - 0x748;
    enter(c, entry - 0x760, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1385);  // LuaReader_LeaveKeyThunk
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 3;
    ecx = esi + 0xC3A;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::someFailure;  // "someFailure"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x13BC);  // LuaReader_ReadField
    eax = (entry - 0x768);
    edx = game::exe::var::text::planestate;  // "planestate"
    ecx = 0;
    memory<u32>(eax) = 1;
    edi = entry - 0x750;
    memory<u32>(eax + 4) = edi;
    word76C = edx;
    edx = word748;
    eax = memory<u32>(edx + 0x10);
    word770 = ecx;
    ecx = entry - 0x748;
    enter(c, entry - 0x770, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x13E4);
    eax = word750;
    { const u32 left = eax, right = 7, result = u32(left - right); zero = result == 0; }
    x0 = {};
    edi = esi + 0x904;
    ebp = esi + 0x90C;
    memory<u32>(esi + 0x900) = eax;
    memory<u8>(edi) = u8(0);
    memory<u8>(esi + 0x910) = u8(0);
    memory<u32>(ebp) = x0.u[0];
    ebx = esi + 0x908;
    if (!zero) goto at7D713F;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFDEB0); x0 = {}; x0.u[0] = bits; }
at7D713F:
    word764 = 1;
    ecx = esi;
    memory<u32>(ebx) = x0.u[0];
    enter(c, entry - 0x764, game::exe::fn::planes::stateChanged, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x142C);  // Plane_NotifyFlightState
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = ebx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::planeflown;  // "planeflown"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x145D);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 3;
    memory<u32>(eax + 4) = edi;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::planelanded;  // "planelanded"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x148E);  // LuaReader_ReadField
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = ebp;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::planewaterfill;  // "planewaterfill"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x14BF);  // LuaReader_ReadField
    word764 = 0xBCu;
    enter(c, entry - 0x764, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x14C9);  // operator_new_00bf681b
    word750 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at7D7205;
    ecx = eax;
    enter(c, entry - 0x760, game::exe::fn::planes::BSP_PilotBot_Construct, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x14E3);  // PilotBot_Construct
    goto at7D7207;
at7D7205:
    eax = 0;
at7D7207:
    memory<u32>(esi + 0xDF4) = eax;
    edx = memory<u32>(eax);
    ecx = esi + 0x310;
    word764 = ecx;
    ecx = eax;
    eax = memory<u32>(edx + 4);
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x764, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1505);
    fpu.push(0.0);
    word764 = ecx;
    part<float>(word764, 0) = float(fpu.pop());
    ecx = esi;
    enter(c, entry - 0x764, game::exe::fn::planes::updateAngles, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1512);  // Plane_UpdatePoseDerivedState
    eax = (entry - 0x768);
    edx = game::exe::var::text::gearsState;  // "gearsState"
    ecx = 0;
    memory<u32>(eax) = 1;
    edi = entry - 0x750;
    memory<u32>(eax + 4) = edi;
    word76C = edx;
    edx = word748;
    eax = memory<u32>(edx + 0x10);
    word770 = ecx;
    ecx = entry - 0x748;
    enter(c, entry - 0x770, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x153A);
    ecx = word750;
    word750 = (entry - 0x76C);
    edx = (entry - 0x76C);
    memory<u32>(esi + 0xC08) = ecx;
    eax = (entry - 0x774);
    word750 = (entry - 0x774);
    word778 = edx;
    ecx = entry - 0x748;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::partAnims;  // "partAnims"
    enter(c, entry - 0x778, game::exe::fn::files::BSP_ArchiveReaderRef_Open, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x156D);  // ArchiveReaderRef_Open
    ecx = memory<u32>(esi + 0xDEC);
    enter(c, entry - 0x76C, game::exe::fn::models::BSP_ActuatorBlock_LoadFromArchive, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1578);  // ActuatorBlock_LoadFromArchive
    eax = (entry - 0x768);
    edx = game::exe::var::text::aiBayDoorState;  // "aiBayDoorState"
    ecx = 0;
    edi = entry - 0x750;
    word76C = edx;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    eax = word748;
    edx = memory<u32>(eax + 0x10);
    word770 = ecx;
    ecx = entry - 0x748;
    enter(c, entry - 0x770, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x15A0);
    eax = word750;
    memory<u32>(esi + 0xDF8) = eax;
    eax = (entry - 0x768);
    word750 = (entry - 0x768);
    memory<u32>(eax) = 3;
    ecx = esi + 0xDF0;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x770);
    ecx = entry - 0x748;
    word750 = (entry - 0x770);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bayDoorTrgState;  // "bayDoorTrgState"
    enter(c, entry - 0x770, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x15E1);  // LuaReader_ReadField
    ecx = (entry - 0x76C);
    word750 = (entry - 0x76C);
    eax = (entry - 0x774);
    word750 = (entry - 0x774);
    word778 = ecx;
    ecx = entry - 0x748;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rotorManager;  // "rotorManager"
    enter(c, entry - 0x778, game::exe::fn::files::BSP_ArchiveReaderRef_Open, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x160A);  // ArchiveReaderRef_Open
    ecx = esi + 0xC98;
    enter(c, entry - 0x76C, game::exe::fn::planes::BSP_PlaneStateBlock_LoadFromArchive, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1615);  // PlaneStateBlock_LoadFromArchive
    ecx = entry - 0x748;
    enter(c, entry - 0x760, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x161E);  // LuaReader_LeaveKeyThunk
    word748 = game::exe::vtable::LuaReader;
    eax = word740;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto at7D737B;
    ebx = word73C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = eax;
    if (zero) goto at7D7372;
at7D7360:
    ecx = edi;
    enter(c, entry - 0x760, game::exe::fn::lua::end, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1647);  // LuaObject_Destruct
    edi += 0x14u;
    if (edi != ebx) goto at7D7360;
    eax = word740;
at7D7372:
    word764 = eax;
    enter(c, entry - 0x764, game::exe::fn::ship::deleteSlot, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1658);  // _free
at7D737B:
    part<u8>(word4, 0) = u8(0);
at7D7383:
    word764 = 0x20u;
    enter(c, entry - 0x764, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x166A);  // operator_new_00bf681b
    word750 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at7D73A7;
    word764 = esi;
    ecx = eax;
    enter(c, entry - 0x764, game::exe::fn::planes::BSP_PlaneRecord_InitZero_007e2510, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1685);  // PlaneRecord_InitZero_007e2510
    goto at7D73A9;
at7D73A7:
    eax = 0;
at7D73A9:
    ecx = esi;
    part<u8>(word4, 0) = u8(0);
    memory<u32>(esi + 0xE80) = eax;
    enter(c, entry - 0x760, game::exe::fn::planes::publishStep, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x169E);  // Plane_PublishStepRecord
    eax = memory<u32>(esi + 0x360);
    if (eax == 0) goto at7D73D0;
    eax = memory<u32>(eax + 0x160);
    goto at7D73D2;
at7D73D0:
    eax = 0;
at7D73D2:
    word764 = game::exe::var::text::belsocockpit;  // "belsocockpit"
    ecx = eax;
    enter(c, entry - 0x764, game::exe::fn::node::find, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x16BE);  // Model_FindNoteNode
    memory<u32>(esi + 0x808) = eax;
    eax = memory<u32>(esi + 0x360);
    if (eax == 0) goto at7D73F6;
    eax = memory<u32>(eax + 0x160);
    goto at7D73F8;
at7D73F6:
    eax = 0;
at7D73F8:
    word764 = game::exe::var::text::kulsocockpit;  // "kulsocockpit"
    ecx = eax;
    enter(c, entry - 0x764, game::exe::fn::node::find, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x16E4);  // Model_FindNoteNode
    edi = memory<u32>(esi + 0x808);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esi + 0x80C) = eax;
    if (zero) goto at7D744B;
    fpu.push(0.0);
    word764 = 0;
    word768 = ecx;
    part<float>(word768, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x768, game::exe::fn::node::setVisibility, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1703);  // SceneNode_SetVisibilityFactor
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4BC8); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x2C);
    eax = entry - 0x748;
    word764 = eax;
    ecx = edi;
    word748 = x0.u[0];
    word744 = x0.u[0];
    word740 = x0.u[0];
    enter(c, entry - 0x764, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x172B);
at7D744B:
    ecx = memory<u32>(esi + 0x80C);
    if (ecx == 0) goto at7D7462;
    fpu.push(1.0);
    word764 = 0;
    word768 = ecx;
    part<float>(word768, 0) = float(fpu.pop());
    enter(c, entry - 0x768, game::exe::fn::node::setVisibility, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1742);  // SceneNode_SetVisibilityFactor
at7D7462:
    eax = memory<u32>(esi + 0x538);
    edi = memory<u32>(eax + 0x564);
    eax += 0x560u;
    { const u32 left = edi, right = memory<u32>(eax + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word734 = eax;
    if (carry || zero) goto at7D7481;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1761);  // LIBCRT_unmatched_00bf6713
at7D7481:
    ebx = memory<u32>(esi + 0x538);
    ebp = memory<u32>(ebx + 0x568);
    ebx += 0x560u;
    if (memory<u32>(ebx + 4) <= ebp) goto at7D749D;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x177D);  // LIBCRT_unmatched_00bf6713
at7D749D:
    if (word734 == ebx) goto at7D74A8;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1788);  // LIBCRT_unmatched_00bf6713
at7D74A8:
    if (edi == ebp) goto at7D7543;
    eax = word734;
    { const u32 left = edi, right = memory<u32>(eax + 8), result = u32(left - right); carry = left < right; }
    part<u8>(word4, 0) = u8(9);
    word748 = 0;
    if (carry) goto at7D74CE;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x17AE);  // LIBCRT_unmatched_00bf6713
at7D74CE:
    { const u32 bits = memory<u32>(edi + 4); x0 = {}; x0.u[0] = bits; }
    word744 = x0.u[0];
    { const u32 bits = memory<u32>(edi + 8); x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x748;
    word740 = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0xC); x0 = {}; x0.u[0] = bits; }
    word764 = ecx;
    ecx = esi + 0xA4C;
    word73C = x0.u[0];
    enter(c, entry - 0x764, game::exe::fn::other::fn_7D1DC0, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x17DF);
    ebx = word748;
    { const u32 result = u32(ebx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at7D752D;
    edx = ebx + 4;
    word764 = edx;
    enter(c, entry - 0x764, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x17F9);
    if (eax != 0) goto at7D7525;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0x760, edx, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1805);
at7D7525:
    word748 = 0;
at7D752D:
    eax = word734;
    if (edi < memory<u32>(eax + 8)) goto at7D753B;
    enter(c, entry - 0x760, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x181B);  // LIBCRT_unmatched_00bf6713
at7D753B:
    edi += 0x10u;
    goto at7D7481;
at7D7543:
    eax = memory<u32>(esi + 0x538);
    ebx = 0;
    if (s32(memory<u32>(eax + 0x5A0)) <= s32(ebx)) goto at7D75C1;
    ebp = 0x570u;
    edi = esi + 0xA5C;
    edi = edi;
at7D7560:
    eax = memory<u32>(edi);
    { const u32 result = u32(eax); zero = result == 0; }
    word750 = eax;
    if (zero) goto at7D758A;
    ecx = eax;
    ecx += 4;
    word764 = ecx;
    enter(c, entry - 0x764, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1856);
    if (eax != 0) goto at7D7584;
    ecx = word750;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    enter(c, entry - 0x760, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1864);
at7D7584:
    memory<u32>(edi) = 0;
at7D758A:
    memory<u32>(edi) = 0;
    eax = memory<u32>(esi + 0x538);
    fpu.push(memory<float>(eax + ebp));
    ebx += 1;
    memory<float>(edi + 4) = float(fpu.pop());
    ebp += 0xCu;
    fpu.push(memory<float>(eax + ebp - 8));
    edi += 0x10u;
    memory<float>(edi - 8) = float(fpu.pop());
    fpu.push(memory<float>(eax + ebp - 4));
    memory<float>(edi - 4) = float(fpu.pop());
    eax = memory<u32>(esi + 0x538);
    if (s32(ebx) < s32(memory<u32>(eax + 0x5A0))) goto at7D7560;
at7D75C1:
    edi = memory<u32>(esi + 0x48);
    ebp = 0;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = ebp + 0xA;
    if (zero) goto at7D7629;
    ecx = ecx;
at7D75D0:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word764 = 0x20u;
    ecx = edi;
    enter(c, entry - 0x764, eax, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x18BB);
    if (u8(eax) == 0) goto at7D761A;
    ecx = memory<u32>(edi + 0x3F4);
    if (memory<u32>(ecx + 0x80) != ebx) goto at7D761A;
    edx = memory<u32>(edi + 0x3F8);
    eax = memory<u32>(edx + 0x34);
    eax = memory<u32>(eax + 8);
    if (eax == ebp) goto at7D761A;
    if (eax == 9) goto at7D7623;
    if (eax == 0xBu) goto at7D7623;
    if (eax == 0xDu) goto at7D7623;
    if (eax == 0xFu) goto at7D7623;
    if (eax == 0x12u) goto at7D7623;
    if (eax == ebx) goto at7D7623;
at7D761A:
    edi = memory<u32>(edi + 0x44);
    if (edi != ebp) goto at7D75D0;
    goto at7D7629;
at7D7623:
    memory<u32>(esi + 0x970) = eax;
at7D7629:
    word728 = ebp;
    word724 = ebp;
    word720 = ebp;
    word764 = 1;
    word768 = 0xEu;
    ecx = entry - 0x750;
    part<u8>(word4, 0) = u8(u8(ebx));
    word750 = ebp;
    word74C = ebp;
    enter(c, entry - 0x768, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1931);  // NativeString_Resize
    eax = word74C;
    if (eax == ebp) goto at7D766F;
    ecx = word750;
    ecx += 1;
    word764 = ecx;
    word768 = game::exe::var::text::szarny_letorik;  // "szarny letorik"
    word76C = eax;
    enter(c, entry - 0x76C, game::exe::fn::other::memcpy, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x194C);  // _memcpy
at7D766F:
    ecx = memory<u32>(esi + 0x4A4);
    edx = entry - 0x750;
    word764 = edx;
    eax = entry - 0x72C;
    word768 = eax;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x768, game::exe::fn::other::BSP_Node_CollectDescendantsMatching, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x196C);  // Node_CollectDescendantsMatching
    eax = word74C;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at7D76B2;
    ecx = word750;
    word764 = 1;
    ecx += 1;
    word768 = ecx;
    word76C = eax;
    enter(c, entry - 0x76C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x198B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x76C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x1992);  // SizedStoragePool_ReturnBlock
at7D76B2:
    esi = 0;
at7D76B4:
    ecx = word728;
    if (ecx == ebp) goto at7D76E6;
    eax = word724;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at7D76DD;
    fpu.push(0.0);
    word764 = ebp;
    word768 = ecx;
    part<float>(word768, 0) = float(fpu.pop());
    ecx = memory<u32>(ecx + esi * 4);
    enter(c, entry - 0x768, game::exe::fn::node::setVisibility, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x19B8);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at7D76B4;
at7D76DD:
    word764 = ecx;
    enter(c, entry - 0x764, game::exe::fn::ship::deleteSlot, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x19C3);  // _free
at7D76E6:
    eax = word6A4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word728 = ebp;
    word724 = ebp;
    word720 = ebp;
    if (zero) goto at7D7706;
    word764 = eax;
    enter(c, entry - 0x764, game::exe::fn::crt::free, game::exe::fn::planes::BSP_Plane_ReadPropertyBag + 0x19E3);  // _free_00bf6989
at7D7706:
    ecx = wordC;
    edi = word760;
    esi = word75C;
    ebp = word758;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word754;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_7C32C3), "auto_mixed", "sub_7C32C3", enter_7C32C3},
    {s32(game::exe::fn::planes::BSP_Plane_ReadPropertyBag), "auto_mixed", "Plane_ReadPropertyBag", enter_7D5D20},
};
const bool installed = install(rows);
}  // namespace
}
