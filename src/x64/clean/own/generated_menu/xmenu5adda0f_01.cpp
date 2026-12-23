// xmenu5adda0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../weapons/scale_fire.h"
#include "own/ships/lever_rates.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xmenu5adda0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5adda0f {
namespace {
// 5ADDA0
// to be polished: plain form, because: x87 result unknown
void enter_5ADDA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false, less = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_HudMapScreen_UpdateUnitIcon);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x188u;
    push(c, ebp);
    push(c, edi);
    edi = 0;
    memory<u32>(esp + 0x10) = edi;
    eax = memory<u32>(game::exe::var::theGame);
    { const u32 left = memory<u32>(eax + 0x1FE4), right = edi, result = u32(left - right); zero = result == 0; }
    ebp = ecx;
    memory<u32>(esp + 0x1C) = ebp;
    if (zero) goto at5ADDDF;
    if (memory<u8>(eax + 0x218C) == 0) goto at5ADDF9;
at5ADDDF:
    if (memory<u8>(eax + 0x61F) != 0) goto at5B2575;
    if (memory<u8>(eax + 0x620) != 0) goto at5B2575;
at5ADDF9:
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(esp + 0x1A8);
    ebx = memory<u32>(esi + 4);
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0xC4);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = ebx;
    memory<u32>(esp + 0x68) = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x7A);
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) == edi) goto at5AE15C;
    if (memory<u8>(ebx + 0x5C) == 0) goto at5ADE8C;
    if (memory<u8>(ebx + 0x5D) != 0) goto at5ADE8C;
    if (memory<u8>(ebx + 0x60) != 0) goto at5ADE8C;
    if (memory<u8>(ebx + 0x5E) != 0) goto at5ADE8C;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x18u);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xAE);
    if (u8(eax) == 0) goto at5ADE5A;
    edi = memory<u32>(ebx + 0x3D0);
    goto at5ADE6D;
at5ADE5A:
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 1);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xC5);
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= ebx;
    edi = eax;
at5ADE6D:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xD8);
    if (u8(eax) == 0) goto at5ADE8C;
    eax = memory<u32>(edi + 0x9D4);
    if (memory<u32>(eax + 0x3D0) == edi) goto at5ADE8C;
    edi = 0;
at5ADE8C:
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    eax = memory<u32>(eax + 0x28);
    edx = ebx;
    ecx = eax;
    enter(c, esp, game::exe::fn::side::relation, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x10A);  // Recon_RelationIfIdentified
    memory<u8>(esp + 0x15) = u8((eax != 3) ? 1 : 0);
    if (edi == 0) goto at5AE12E;
    eax = memory<u32>(edi + 0x1AC);
    if (eax == 8) goto at5AE12E;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::isComputerPlayer, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x131);  // PartySlot_IsAiHeld
    if (u8(eax) != 0) goto at5AE12E;
    edx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(edx + 0x18EC);
    if (s32(eax) < 0) goto at5ADEFA;
    if (s32(eax) > 7) goto at5ADEFA;
    if (memory<u32>(edi + 0x1AC) == eax) goto at5AE12E;
at5ADEFA:
    if (memory<u8>(esp + 0x15) == 0) goto at5AE12E;
    if (memory<u32>(esi + 0x18) != 0) goto at5ADF26;
    ecx = memory<u32>(ebp + 0x98);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x178);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x18) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x186);
at5ADF26:
    eax = memory<u32>(edi + 0x1AC);
    ecx = memory<u32>(game::exe::var::theGame);
    ebp = memory<u32>(ecx + eax * 4 + 0x18CC);
    ecx = memory<u32>(esi + 0x18);
    eax = ebp + 0x58;
    setLow(edx, (eax == game::exe::var::text::globals_newplayer) ? 1 : 0);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1AE);  // GuiText_SetLocalisedCString
    fpu.push(memory<float>(esp + 0x74));
    push(c, ecx);
    ecx = memory<u32>(esp + 0x28);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudMap_WorldToMapX, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1BF);  // HudMap_WorldToMapX
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    push(c, ecx);
    ecx = memory<u32>(esp + 0x28);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x80));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudMap_WorldToMapY, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1DD);  // HudMap_WorldToMapY
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFFFC); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    ecx = memory<u32>(esi + 0x18);
    memory<float>(esp + 0x28) = float(fpu.pop());
    eax = esp + 0x28;
    fpu.push(memory<float>(esp + 0x18));
    push(c, eax);
    memory<float>(esp + 0x30) = float(fpu.pop());
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x20C);  // GuiWidget_SetLocalPositionAndBounds
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::other::BSP_Game_HasLocalPlayerSlot, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x217);  // Game_HasLocalPlayerSlot
    if (u8(eax) != 0) goto at5ADFD2;
    ecx = memory<u32>(esi + 0x18);
    edx = memory<u32>(ecx);
    edx += 0x50u;
    enter(c, esp, game::exe::fn::other::BSP_Color_StaticWhite_0059adc0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x228);  // Color_StaticWhite_0059adc0
    ecx = memory<u32>(esi + 0x18);
    edx = memory<u32>(edx);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x230);
    goto at5ADFF9;
at5ADFD2:
    if (memory<u32>(edi + 0x54) != 0) goto at5ADFE4;
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x23D);  // GlobalConfig_GetSingleton
    eax += 0x108u;
    goto at5ADFEE;
at5ADFE4:
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x249);  // GlobalConfig_GetSingleton
    eax += 0x128u;
at5ADFEE:
    ecx = memory<u32>(esi + 0x18);
    edx = memory<u32>(ecx);
    push(c, eax);
    eax = memory<u32>(edx + 0x50);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x259);
at5ADFF9:
    ecx = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ecx + 0x18EC);
    eax = memory<u32>(ebp + 0x28);
    ecx = memory<u32>(ecx + edx * 4 + 0x18CC);
    if (eax != memory<u32>(ecx + 0x28)) goto at5AE120;
    if (memory<u8>(ebp + 0x89) == 0) goto at5AE120;
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_PlayerRecord_IsTalking, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x28C);  // PlayerRecord_IsTalking
    if (u8(eax) == 0) goto at5AE120;
    eax = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ebp + 0x80);
    ecx = memory<u32>(eax + 0x18EC);
    ecx = memory<u32>(eax + ecx * 4 + 0x18CC);
    ebp = memory<u32>(ebp + 0x84);
    edi = memory<u32>(ecx + 0x80);
    ecx = memory<u32>(ecx + 0x84);
    push(c, ebp);
    push(c, edx);
    push(c, ecx);
    push(c, edi);
    ecx = eax + 0x2080;
    enter(c, esp, game::exe::fn::sound::BSP_VoiceMuteTable_IsMutedOneWay, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2CD);  // VoiceMuteTable_IsMutedOneWay
    if (u8(eax) != 0) goto at5AE120;
    { const u32 left = memory<u32>(esi + 0x1C), right = 0, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x24);
    if (!zero) goto at5AE09A;
    ecx = memory<u32>(edi + 0x9C);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2EC);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x1C) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2FA);
at5AE09A:
    fpu.push(memory<float>(esp + 0x74));
    push(c, ecx);
    ecx = edi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudMap_WorldToMapX, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x309);  // HudMap_WorldToMapX
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    push(c, ecx);
    ecx = edi;
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x80));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudMap_WorldToMapY, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x325);  // HudMap_WorldToMapY
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A358));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFFFC); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1C);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0x34) = x0.u[0];
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x35A);  // GuiWidget_SetLocalPositionAndBounds
    fpu.push(memory<float>(edi + 0x5CC));
    push(c, ecx);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    ecx = memory<u32>(esi + 0x1C);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetUniformScale, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x37A);  // GuiWidget_SetUniformScale
    ebp = memory<u32>(esp + 0x24);
    goto at5AE15C;
at5AE120:
    ecx = esi + 0x1C;
    enter(c, esp, game::exe::fn::menu::fn_4F9950, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x388);
    ebp = memory<u32>(esp + 0x24);
    goto at5AE15C;
at5AE12E:
    ecx = memory<u32>(esi + 0x18);
    if (ecx == 0) goto at5AE145;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x39E);
    memory<u32>(esi + 0x18) = 0;
at5AE145:
    ecx = memory<u32>(esi + 0x1C);
    if (ecx == 0) goto at5AE15C;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3B5);
    memory<u32>(esi + 0x1C) = 0;
at5AE15C:
    { const u32 left = memory<u32>(esi + 0x124), right = 0, result = u32(left - right); zero = result == 0; }
    x0 = {};
    memory<u8>(esp + 0x16) = u8(0);
    if (zero) goto at5AEA42;
    if (memory<u32>(esi + 0x128) == 0) goto at5AE190;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE380C); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = memory<float>(ebp + 0x5D8); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(esp + 0x14) = u8(1);
    if (!carry && !zero) goto at5AE195;
at5AE190:
    memory<u8>(esp + 0x14) = u8(0);
at5AE195:
    if (memory<u8>(esi + 0x2E) == 0) goto at5AE1EE;
    if (memory<u8>(ebx + 0xC8) != 0) goto at5AE1AE;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x40B);  // EntityPose_RefreshWorld
    x0 = {};
at5AE1AE:
    { const u32 bits = memory<u32>(ebp + 0x5E4); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x10) = x1.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    edi = ebx + 0xCC;
    push(c, edi);
    ecx = esp + 0x15C;
    memory<float>(esp + 0x14) = float(fpu.pop());
    x2 = x1;
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0xE0) = x2.u[0];
    memory<float>(esp + 0xCC) = float(fpu.pop());
    push(c, ecx);
    goto at5AE230;
at5AE1EE:
    if (memory<u8>(ebx + 0xC8) != 0) goto at5AE201;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x45E);  // EntityPose_RefreshWorld
    x0 = {};
at5AE201:
    { const u32 bits = memory<u32>(ebp + 0x5E4); x1 = {}; x1.u[0] = bits; }
    edi = ebx + 0xCC;
    push(c, edi);
    edx = esp + 0x15C;
    x2 = x1;
    x3 = x1;
    memory<u32>(esp + 0xCC) = x2.u[0];
    memory<u32>(esp + 0xE0) = x3.u[0];
    push(c, edx);
at5AE230:
    memory<u32>(esp + 0xD4) = x0.u[0];
    memory<u32>(esp + 0xD8) = x0.u[0];
    memory<u32>(esp + 0xDC) = x0.u[0];
    memory<u32>(esp + 0xE0) = x0.u[0];
    memory<u32>(esp + 0xE8) = x0.u[0];
    memory<u32>(esp + 0xEC) = x0.u[0];
    memory<u32>(esp + 0xF0) = x0.u[0];
    memory<u32>(esp + 0xF4) = x0.u[0];
    memory<u32>(esp + 0xFC) = x0.u[0];
    memory<u32>(esp + 0x100) = x0.u[0];
    memory<u32>(esp + 0x104) = x0.u[0];
    memory<u32>(esp + 0x108) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xD0;
    memory<u32>(esp + 0xF8) = x1.u[0];
    memory<u32>(esp + 0x10C) = x0.u[0];
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x522);  // Matrix_Multiply4x4
    push(c, eax);
    ecx = esp + 0x11C;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x52F);  // Matrix_Copy4x4X87
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0xC4);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x540);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x124);
    memory<u32>(esp + 0x148) = x0.u[0];
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x14C) = float(fpu.pop());
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x14C));
    memory<u32>(esp + 0x150) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF00F8));
    edx = esp + 0x118;
    push(c, edx);
    memory<float>(esp + 0x150) = float(fpu.pop());
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x58E);
    if (memory<u8>(esp + 0x14) == 0) goto at5AE4FF;
    if (memory<u8>(ebx + 0xC8) != 0) goto at5AE349;
    ecx = ebx;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x5A9);  // EntityPose_RefreshWorld
at5AE349:
    push(c, edi);
    ecx = esp + 0x11C;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x5B6);  // Matrix_Copy4x4X87
    fpu.push(memory<float>(esp + 0x138));
    fpu.push(memory<float>(esp + 0x140));
    x0 = {};
    { const double copy = fpu[1]; fpu.push(copy); }
    memory<u32>(esp + 0x13C) = x0.u[0];
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A268));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5AE3C5;
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87598); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x138) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8759C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x13C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F875A0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x140) = x0.u[0];
at5AE3C5:
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8758C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x128) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87590); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x12C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87594); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x118;
    memory<u32>(esp + 0x130) = x0.u[0];
    enter(c, esp, game::exe::fn::math::makeSquare, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x664);  // Matrix_OrthonormalizeBasisRows
    { const u32 bits = memory<u32>(ebp + 0x5E4); x0 = {}; x0.u[0] = bits; }
    x1 = x0;
    x2 = x0;
    memory<u32>(esp + 0xC8) = x0.u[0];
    x0 = {};
    ecx = esp + 0x118;
    push(c, ecx);
    edx = esp + 0x15C;
    memory<u32>(esp + 0xD0) = x0.u[0];
    memory<u32>(esp + 0xD4) = x0.u[0];
    memory<u32>(esp + 0xD8) = x0.u[0];
    memory<u32>(esp + 0xDC) = x0.u[0];
    memory<u32>(esp + 0xE4) = x0.u[0];
    memory<u32>(esp + 0xE8) = x0.u[0];
    memory<u32>(esp + 0xEC) = x0.u[0];
    memory<u32>(esp + 0xF0) = x0.u[0];
    memory<u32>(esp + 0xF8) = x0.u[0];
    memory<u32>(esp + 0xFC) = x0.u[0];
    memory<u32>(esp + 0x100) = x0.u[0];
    memory<u32>(esp + 0x104) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esp + 0xD0;
    memory<u32>(esp + 0xE4) = x1.u[0];
    memory<u32>(esp + 0xF8) = x2.u[0];
    memory<u32>(esp + 0x10C) = x0.u[0];
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x729);  // Matrix_Multiply4x4
    push(c, eax);
    ecx = esp + 0x11C;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x736);  // Matrix_Copy4x4X87
    fpu.push(memory<float>(esp + 0x14C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF00F8));
    ecx = memory<u32>(esi + 0x128);
    edx = esp + 0x118;
    push(c, edx);
    memory<float>(esp + 0x150) = float(fpu.pop());
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x75F);
at5AE4FF:
    { const u32 bits = memory<u32>(ebp + 0x5AC); x2 = {}; x2.u[0] = bits; }
    x1 = {};
    { const double left = x2.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x10) = x0.u[0];
    if (carry || zero) goto at5AE541;
    setLow(eax, memory<u8>(esi + 8));
    if (memory<u8>(esi + 9) == u8(eax)) goto at5AE541;
    if (u8(eax) == 0) goto at5AE533;
    { const u32 bits = memory<u32>(ebp + 0x5D4); x0 = {}; x0.u[0] = bits; }
    goto at5AE53B;
at5AE533:
    { const u32 bits = memory<u32>(ebp + 0x5D0); x0 = {}; x0.u[0] = bits; }
at5AE53B:
    memory<u32>(esp + 0x10) = x0.u[0];
at5AE541:
    if (memory<u32>(esi + 0x128) == 0) goto at5AE59B;
    if (memory<u8>(esp + 0x14) == 0) goto at5AE559;
    memory<u32>(esp + 0x18) = x1.u[0];
    goto at5AE55F;
at5AE559:
    memory<u32>(esp + 0x18) = x0.u[0];
at5AE55F:
    fpu.push(memory<float>(esp + 0x18));
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x124);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x7D4);  // SceneNode_SetVisibilityFactor
    if (memory<u8>(esp + 0x14) == 0) goto at5AE583;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    goto at5AE586;
at5AE583:
    x0 = {};
at5AE586:
    push(c, 0);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu.push(memory<float>(esp + 0x14));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x128);
    goto at5AE5A8;
at5AE59B:
    fpu.push(memory<float>(esp + 0x10));
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x124);
at5AE5A8:
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x810);  // SceneNode_SetVisibilityFactor
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x815);  // GlobalConfig_GetSingleton
    edx = memory<u32>(ebx);
    edi = eax;
    eax = memory<u32>(edx + 0x140);
    ecx = ebx;
    edi += 0x108u;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x829);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x10) = eax;
    if (zero) goto at5AE5EE;
    if (eax != memory<u32>(game::exe::var::playerObject)) goto at5AE5EE;
    edi += 0x50u;
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_SetColor, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x844);  // HudMapIcon_SetColor
    memory<u8>(esp + 0x16) = u8(1);
    goto at5AE9BF;
at5AE5EE:
    if (memory<u8>(ebx + 0x5C) == 0) goto at5AE606;
    if (memory<u8>(ebx + 0x5D) != 0) goto at5AE606;
    if (memory<u8>(ebx + 0x60) != 0) goto at5AE606;
    if (memory<u8>(ebx + 0x5E) == 0) goto at5AE612;
at5AE606:
    edi += 0x90u;
    push(c, edi);
    goto at5AE9B8;
at5AE612:
    eax = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + edx * 4 + 0x18CC);
    ecx = memory<u32>(ebx + 0x54);
    ebp = memory<u32>(eax + 0x28);
    memory<u32>(esp + 0x20) = ecx;
    edx = ebx;
    ecx = ebp;
    enter(c, esp, game::exe::fn::side::relation, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x897);  // Recon_RelationIfIdentified
    if (eax != 3) goto at5AE644;
    memory<u32>(esp + 0x20) = 2;
at5AE644:
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x1Cu);
    ecx = ebx;
    memory<u8>(esp + 0x1B) = u8(0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x8B4);
    if (u8(eax) == 0) goto at5AE6DC;
    ecx = ebx;
    enter(c, esp, game::exe::fn::commandBuilding::captureRingFill, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x8C3);  // CommandBuilding_CaptureRingFill
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at5AE6DC;
    eax = memory<u32>(ebx + 0x7AC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x17) = u8(1);
    if (!zero) goto at5AE69D;
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(edi + 8);
    memory<u32>(esp + 0x54) = eax;
    eax = memory<u32>(edi + 0xC);
    memory<u32>(esp + 0x58) = ecx;
    memory<u32>(esp + 0x5C) = edx;
    memory<u32>(esp + 0x60) = eax;
    goto at5AE6DC;
at5AE69D:
    if (eax != 1) goto at5AE6C0;
    ecx = memory<u32>(edi + 0x20);
    edx = memory<u32>(edi + 0x24);
    eax = memory<u32>(edi + 0x28);
    memory<u32>(esp + 0x54) = ecx;
    ecx = memory<u32>(edi + 0x2C);
    memory<u32>(esp + 0x58) = edx;
    memory<u32>(esp + 0x5C) = eax;
    memory<u32>(esp + 0x60) = ecx;
    goto at5AE6DC;
at5AE6C0:
    edx = memory<u32>(edi + 0x40);
    eax = memory<u32>(edi + 0x44);
    ecx = memory<u32>(edi + 0x48);
    memory<u32>(esp + 0x54) = edx;
    edx = memory<u32>(edi + 0x4C);
    memory<u32>(esp + 0x58) = eax;
    memory<u32>(esp + 0x5C) = ecx;
    memory<u32>(esp + 0x60) = edx;
at5AE6DC:
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x46u);
    ecx = ebx;
    memory<u8>(esp + 0x18) = u8(0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x94C);
    if (u8(eax) != 0) goto at5AE703;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x95B);
    if (u8(eax) == 0) goto at5AE794;
at5AE703:
    push(c, game::exe::var::text::InferiorFailure);  // "InferiorFailure"
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x971);  // NativeString_Assign
    eax = memory<u32>(ebx);
    eax = memory<u32>(eax + 0x198);
    ecx = esp + 0x14;
    push(c, ecx);
    push(c, 0);
    edx = esp + 0x3C;
    push(c, edx);
    ecx = ebx;
    memory<u32>(esp + 0x1AC) = 0;
    memory<u32>(esp + 0x24) = 1;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x99C);
    if (u8(eax) == 0) goto at5AE74C;
    { const u8 left = memory<u8>(esp + 0x14), right = 1, result = u8(left - right); zero = result == 0; }
    memory<u8>(esp + 0x15) = u8(1);
    if (zero) goto at5AE751;
at5AE74C:
    memory<u8>(esp + 0x15) = u8(0);
at5AE751:
    ecx = esp + 0x34;
    memory<u32>(esp + 0x1A0) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x9C5);  // NativeString_DestroyStorage
    if (memory<u8>(esp + 0x15) == 0) goto at5AE794;
    ecx = memory<u32>(edi + 0x40);
    edx = memory<u32>(edi + 0x44);
    eax = memory<u32>(edi + 0x48);
    memory<u32>(esp + 0x80) = ecx;
    ecx = memory<u32>(edi + 0x4C);
    memory<u32>(esp + 0x84) = edx;
    memory<u32>(esp + 0x88) = eax;
    memory<u32>(esp + 0x8C) = ecx;
at5AE794:
    if (memory<u32>(esp + 0x20) != 2) goto at5AE7C8;
    edx = memory<u32>(edi + 0x40);
    eax = memory<u32>(edi + 0x44);
    ecx = memory<u32>(edi + 0x48);
    memory<u32>(esp + 0x80) = edx;
    edx = memory<u32>(edi + 0x4C);
    memory<u32>(esp + 0x84) = eax;
    memory<u32>(esp + 0x88) = ecx;
    memory<u32>(esp + 0x8C) = edx;
    goto at5AE896;
at5AE7C8:
    if (memory<u32>(esp + 0x10) == 0) goto at5AE896;
    if (memory<u8>(esp + 0x14) != 0) goto at5AE896;
    if (memory<u32>(esp + 0x20) != ebp) goto at5AE7F7;
    ecx = memory<u32>(esp + 0x10);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::unit::isSelectableForCurrentPlayer, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xA4F);  // Unit_IsSelectableForCurrentPlayer
    if (u8(eax) == 0) goto at5AE7F7;
    setLow(eax, 1);
    goto at5AE7F9;
at5AE7F7:
    setLow(eax, 0);
at5AE7F9:
    ecx = memory<u32>(esp + 0x20);
    if (ecx != 0) goto at5AE835;
    if (ebp != 0) goto at5AE86F;
    if (u8(eax) != 0) goto at5AE80C;
    edi += 0x10u;
at5AE80C:
    ecx = memory<u32>(edi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(edi + 8);
    memory<u32>(esp + 0x80) = ecx;
    ecx = memory<u32>(edi + 0xC);
    memory<u32>(esp + 0x84) = edx;
    memory<u32>(esp + 0x88) = eax;
    memory<u32>(esp + 0x8C) = ecx;
    goto at5AE896;
at5AE835:
    if (ecx == ebp) goto at5AE863;
    edx = memory<u32>(edi + 0x20);
    eax = memory<u32>(edi + 0x24);
    ecx = memory<u32>(edi + 0x28);
    memory<u32>(esp + 0x80) = edx;
    edx = memory<u32>(edi + 0x2C);
    memory<u32>(esp + 0x84) = eax;
    memory<u32>(esp + 0x88) = ecx;
    memory<u32>(esp + 0x8C) = edx;
    goto at5AE896;
at5AE863:
    if (u8(eax) == 0) goto at5AE86C;
    edi += 0x20u;
    goto at5AE86F;
at5AE86C:
    edi += 0x30u;
at5AE86F:
    eax = memory<u32>(edi);
    edx = memory<u32>(edi + 8);
    ecx = memory<u32>(edi + 4);
    memory<u32>(esp + 0x80) = eax;
    eax = memory<u32>(edi + 0xC);
    memory<u32>(esp + 0x8C) = eax;
    memory<u32>(esp + 0x88) = edx;
    memory<u32>(esp + 0x84) = ecx;
at5AE896:
    if (memory<u8>(esp + 0x17) == 0) goto at5AE9B0;
    edx = ebx;
    ecx = ebp;
    enter(c, esp, game::exe::fn::side::relation, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xB0A);  // Recon_RelationIfIdentified
    if (eax == 3) goto at5AE9B0;
    { const u32 left = memory<u32>(esp + 0x20), right = 2, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (!zero) goto at5AE91E;
    memory<u32>(esp + 0xA0) = x0.u[0];
    ecx = memory<u32>(esp + 0xA0);
    memory<u32>(esp + 0xA4) = x0.u[0];
    edx = memory<u32>(esp + 0xA4);
    memory<u32>(esp + 0xA8) = x0.u[0];
    eax = memory<u32>(esp + 0xA8);
    memory<u32>(esp + 0xAC) = x0.u[0];
    memory<u32>(esp + 0x80) = ecx;
    ecx = memory<u32>(esp + 0xAC);
    memory<u32>(esp + 0x84) = edx;
    memory<u32>(esp + 0x88) = eax;
    memory<u32>(esp + 0x8C) = ecx;
at5AE91E:
    fpu.push(memory<float>(esp + 0x80));
    edx = memory<u32>(esp + 0x24);
    { const double copy = fpu[0]; fpu.push(copy); }
    eax = esp + 0x54;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x54));
    memory<u32>(esp + 0x60) = x0.u[0];
    push(c, eax);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x8C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x88));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x5C));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x84));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<float>(esp + 0x60) = float(fpu.pop());
    goto at5AE9B8;
at5AE9B0:
    ecx = esp + 0x80;
    push(c, ecx);
at5AE9B8:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_SetColor, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xC1F);  // HudMapIcon_SetColor
at5AE9BF:
    edx = memory<u32>(ebx);
    x0 = {};
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    ecx = ebx;
    memory<u32>(esp + 0x14) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xC33);
    if (u8(eax) == 0) goto at5AEA0E;
    { const u32 bits = std::bit_cast<u32>(::ships::controlsOf(ebx).throttle); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x10) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = x0.u[0];
    x0 = {};
    push(c, ecx);
    edx = esp + 0x48;
    ecx = esp + 0x14;
    memory<u32>(esp + 0x48) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xC6E);  // Math_ClampInPlace
at5AEA0E:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u32>(esi + 0x13C);
    { const u32 result = u32(ecx); zero = result == 0; }
    edx = memory<u32>(eax + 0x4B0);
    eax = memory<u32>(eax + edx * 4 + 0x4A4);
    if (zero) goto at5AEA3F;
    push(c, eax);
    push(c, 0);
    enter(c, esp, game::exe::fn::material::setTextureSlot, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xC91);  // Material_SetTextureSlot
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x140) = x0.u[0];
at5AEA3F:
    x0 = {};
at5AEA42:
    ebp = 0;
    memory<u32>(esp + 0x10) = ebp;
    edi = esi + 0x48;
    goto at5AEA50;
at5AEA50:
    if (memory<u32>(edi) == 0) goto at5AEBB5;
    fpu.push(memory<float>(esi + 0x74));
    ecx = memory<u32>(edi);
    fpu.push(memory<float>(game::exe::var::gameTime));
    fpu.push(memory<s32>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at5AEBA9;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xCE3);
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0xC4);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xCF4);
    fpu.push(memory<float>(eax + 8));
    eax = memory<u32>(esp + 0x24);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x550));
    ecx = esp + 0xA0;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x10));
    push(c, ecx);
    ecx = ebx;
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x34));
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0xC4);
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xD2A);
    fpu.push(memory<float>(eax));
    eax = memory<u32>(esp + 0x24);
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF0B70); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x10));
    ecx = memory<u32>(edi);
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x54C));
    memory<u32>(esp + 0x30) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x30));
    eax = esp + 0x28;
    push(c, eax);
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xD6D);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(edi);
    fpu.push(memory<float>(ecx + 0x28));
    eax = esp + 0x4C;
    memory<float>(esp + 0x34) = float(fpu.pop());
    push(c, eax);
    fpu.push(memory<float>(ecx + 0x2C));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CF0B68));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x48);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xDB3);
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x54);
    edx = esp + 0x108;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xDC4);
    fpu.push(memory<float>(eax + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A390));
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    memory<float>(esp + 0x10) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xDE2);
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at5AEBB2;
    ecx = memory<u32>(edi);
    if (ecx == 0) goto at5AEBB2;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xE01);
    memory<u32>(edi) = 0;
    goto at5AEBB2;
at5AEBA9:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xE12);
at5AEBB2:
    x0 = {};
at5AEBB5:
    ebp += 1;
    edi += 4;
    { const u32 left = ebp, right = 7, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x10) = ebp;
    if (less) goto at5AEA50;
    setLow(ecx, memory<u8>(esi + 0x2A));
    memory<u8>(esi + 0x2B) = u8(u8(ecx));
    ecx = memory<u32>(esp + 0x24);
    fpu.push(memory<float>(ecx + 0x550));
    edx = esp + 0x68;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    push(c, edx);
    memory<u32>(esp + 0x74) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 0x54C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x70) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudMap_IsPointInsideMapArea, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xE78);  // HudMap_IsPointInsideMapArea
    memory<u8>(esi + 0x2A) = u8(u8(eax));
    if (memory<u8>(game::exe::var::data::data_E19515) == 0) goto at5AED58;
    if (memory<u8>(esp + 0x16) == 0) goto at5AED58;
    { const u32 bits = memory<u32>(game::exe::var::gameTime); x0 = {}; x0.u[0] = bits; }
    memory<u8>(game::exe::var::data::data_E19515) = u8(0);
    memory<u32>(esi + 0x70) = x0.u[0];
    edi = esi + 0x64;
    memory<u32>(esp + 0x18) = 3;
at5AEC52:
    if (memory<u32>(edi) == 0) goto at5AEC6C;
    ecx = memory<u32>(edi);
    if (ecx == 0) goto at5AEC6C;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xEC6);
    memory<u32>(edi) = 0;
at5AEC6C:
    { const u8 left = memory<u8>(esi + 0x2A), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, 0);
    if (zero) goto at5AEC8A;
    eax = memory<u32>(esp + 0x28);
    ecx = memory<u32>(eax + 0xA4);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xEE3);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    goto at5AED36;
at5AEC8A:
    ecx = memory<u32>(esp + 0x28);
    ecx = memory<u32>(ecx + 0xE8);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xEF9);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esp + 0x24);
    ebp = eax;
    memory<u32>(edi) = ebp;
    fpu.push(memory<float>(ecx + 0x550));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE781C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x10;
    push(c, edx);
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x34));
    eax = esp + 0x2C;
    push(c, eax);
    edx = esp + 0x7C;
    push(c, edx);
    memory<u32>(esp + 0x3C) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x80));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 0x54C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_WorldToClampedMapPoint, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xF62);  // HudMapScreen_WorldToClampedMapPoint
    fpu.push(memory<float>(esp + 0x10));
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xF74);
    fpu.push(1.0);
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xF8A);
    ecx = memory<u32>(edi);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xF96);  // GuiWidget_SetResolvedPosition
at5AED36:
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xF9B);  // GlobalConfig_GetSingleton
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax += 0x158u;
    push(c, eax);
    eax = memory<u32>(edx + 0x50);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0xFAA);
    edi += 4;
    { const u32 left = memory<u32>(esp + 0x18), right = 1, result = u32(left - right); memory<u32>(esp + 0x18) = result; zero = result == 0; }
    if (!zero) goto at5AEC52;
at5AED58:
    ebp = memory<u32>(esp + 0x24);
    memory<u32>(esp + 0x10) = 0;
    edi = esi + 0x64;
at5AED67:
    if (memory<u32>(edi) == 0) goto at5AEEDB;
    if (memory<u8>(esp + 0x16) == 0) goto at5AEEC6;
    if (memory<u8>(esi + 0x2A) != 0) goto at5AED8B;
    if (memory<u8>(esi + 0x2B) != 0) goto at5AEEC6;
at5AED8B:
    fpu.push(memory<float>(esi + 0x70));
    ecx = memory<u32>(edi);
    fpu.push(memory<float>(game::exe::var::gameTime));
    edx = memory<u32>(ecx);
    fpu.push(memory<s32>(esp + 0x10));
    eax = memory<u32>(edx + 0x34);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC8));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at5AEF40;
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1015);
    if (memory<u8>(esi + 0x2A) == 0) goto at5AEE41;
    edx = memory<u32>(ebx);
    edx = memory<u32>(edx + 0xC4);
    eax = esp + 0x54;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1030);
    fpu.push(memory<float>(eax + 8));
    memory<float>(esp + 0x18) = float(fpu.pop());
    eax = memory<u32>(ebx);
    fpu.push(memory<float>(ebp + 0x550));
    edx = memory<u32>(eax + 0xC4);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x18));
    ecx = esp + 0xA0;
    push(c, ecx);
    ecx = ebx;
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x48) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1062);
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF0B70); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x18) = float(fpu.pop());
    ecx = memory<u32>(edi);
    fpu.push(memory<float>(esp + 0x18));
    eax = esp + 0x28;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x54C));
    push(c, eax);
    memory<u32>(esp + 0x34) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<float>(esp + 0x30) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x10A1);  // GuiWidget_SetResolvedPosition
at5AEE41:
    ecx = memory<u32>(edi);
    fpu.push(memory<float>(ecx + 0x28));
    eax = esp + 0x4C;
    memory<float>(esp + 0x34) = float(fpu.pop());
    push(c, eax);
    fpu.push(memory<float>(ecx + 0x2C));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CF0B60));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x48);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x10E7);
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x54);
    edx = esp + 0x108;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x10F8);
    fpu.push(memory<float>(eax + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B58));
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    memory<float>(esp + 0x18) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1116);
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at5AEEDB;
at5AEEC6:
    ecx = memory<u32>(edi);
    if (ecx == 0) goto at5AEEDB;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1135);
    memory<u32>(edi) = 0;
at5AEEDB:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    edi += 4;
    { const u32 left = eax, right = 3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x10) = eax;
    if (less) goto at5AED67;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    eax = memory<u32>(eax + 0x28);
    ebp = memory<u32>(esp + 0x64);
    setLow(ebx, memory<u8>(esi + 0x29));
    edx = ebp;
    ecx = eax;
    enter(c, esp, game::exe::fn::side::relation, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1177);  // Recon_RelationIfIdentified
    setLow(eax, (eax != 3) ? 1 : 0);
    { const u8 left = u8(ebx), right = u8(eax), result = u8(left - right); zero = result == 0; }
    ecx = ebp;
    memory<u8>(esi + 0x29) = u8(u8(eax));
    memory<u8>(esp + 0x93) = u8((!zero) ? 1 : 0);
    enter(c, esp, game::exe::fn::unit::isFormationFollower, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1191);  // Unit_IsFormationFollower
    if (u8(eax) == 0) goto at5AEF46;
    eax = ::units::roleOf(ebp).group;
    eax = memory<u32>(eax + 0x14);
    goto at5AEF48;
at5AEF40:
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x11A4);
    goto at5AEEDB;
at5AEF46:
    eax = 0;
at5AEF48:
    ebx = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x30) = eax;
    if (zero) goto at5AF393;
    if (eax == ebp) goto at5AF393;
    if (memory<u8>(esi + 0x29) == u8(ebx)) goto at5AF393;
    if (memory<u32>(esi + 0x24) != ebx) goto at5AF06E;
    push(c, 0x50u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x11D6);  // operator_new_00bf681b
    edi = eax;
    esp += 4;
    memory<u32>(esp + 0x34) = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1A0) = 1;
    if (zero) goto at5AF018;
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x11F7);  // GlobalConfig_GetSingleton
    ebp = eax;
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u32>(eax + 0x5A0);
    edx = memory<u32>(eax + 0xC);
    ebx = edi + 0x30;
    push(c, ebx);
    eax = edi + 0x10;
    push(c, eax);
    eax = edi + 0xC;
    push(c, eax);
    eax = edi + 8;
    push(c, eax);
    eax = edi + 4;
    push(c, eax);
    memory<u32>(edi) = game::exe::var::rdata::rdata_CEFFE8;
    enter(c, esp, game::exe::fn::models::BSP_HudMap_CreateAlphaBlendModel, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1225);  // HudMap_CreateAlphaBlendModel
    ecx = memory<u32>(edi + 0x10);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::materialColour, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x122F);  // Material_GetDiffuseColor
    ecx = memory<u32>(ebp + 0x1A8);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax) = ecx;
    edx = memory<u32>(ebp + 0x1AC);
    memory<u32>(eax + 4) = edx;
    ecx = memory<u32>(ebp + 0x1B0);
    memory<u32>(eax + 8) = ecx;
    edx = memory<u32>(ebp + 0x1B4);
    ebp = memory<u32>(esp + 0x64);
    memory<u32>(eax + 0xC) = edx;
    memory<u8>(edi + 0x14) = u8(0);
    memory<u8>(edi + 0x2C) = u8(0);
    memory<u32>(ebx) = x0.u[0];
    memory<u32>(edi + 0x40) = x0.u[0];
    memory<u32>(edi + 0x1C) = 0;
    goto at5AF022;
at5AF018:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edi = 0;
at5AF022:
    eax = memory<u32>(esi + 0x30);
    { const u32 left = eax, right = memory<u32>(esi + 0x34), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1A0) = 0xFFFFFFFFu;
    memory<u32>(esi + 0x24) = edi;
    if (zero) goto at5AF04F;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE386C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(edi + 0x40) = x1.u[0];
    ecx = memory<u32>(esi + 0x24);
    memory<u32>(ecx + 0x30) = x0.u[0];
    goto at5AF076;
at5AF04F:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4D4); x1 = {}; x1.u[0] = bits; }
    memory<u32>(edi + 0x40) = x1.u[0];
    edx = memory<u32>(esi + 0x24);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE54A0); x1 = {}; x1.u[0] = bits; }
    memory<u32>(edx + 0x30) = x1.u[0];
    goto at5AF076;
at5AF06E:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at5AF076:
    eax = memory<u32>(esi + 0x24);
    if (eax == 0) goto at5AF3AD;
    ecx = memory<u32>(esi + 0x30);
    if (ecx == memory<u32>(esi + 0x34)) goto at5AF09E;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE386C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0x40) = x1.u[0];
    edx = memory<u32>(esi + 0x24);
    memory<u32>(edx + 0x30) = x0.u[0];
at5AF09E:
    eax = ::units::roleOf(ebp).group;
    ecx = memory<u32>(eax + 0x14);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0xC4);
    edx = esp + 0x28;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1316);
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x74));
    x0 = {};
    memory<u32>(esp + 0x2C) = x0.u[0];
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(0.0);
    fpu[0] = fpu.sub(fpu[0], fpu[0]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<float>(esp + 0x40));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at5AF165;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    goto at5AF170;
at5AF165:
    x0 = {};
     fpu.drop();
    memory<u32>(esp + 0x18) = x0.u[0];
at5AF170:
    fpu.push(memory<float>(esp + 0x18));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF0B50); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x44));
    eax = esp + 0x10;
    memory<float>(esp + 0x44) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF0B50));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5AF1C6;
    eax = esp + 0x18;
at5AF1C6:
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x44));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x40));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x74));
    memory<float>(esp + 0x68) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x7C));
    memory<float>(esp + 0x70) = float(fpu.pop());
    std::swap(fpu[0], fpu[3]);
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[4] = fpu.sub(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(0.0);
    fpu[3] = fpu.mul(fpu[3], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], fpu[4]);
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<u32>(esp + 0x18) = 0xFFFFFFFFu;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5AF266;
    memory<u32>(esp + 0x18) = 1;
at5AF266:
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = std::acos(fpu[0]);  // acos
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x68); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<s32>(esp + 0x18));
    ecx = memory<u32>(esi + 0x24);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0xBC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x70); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC4) = x0.u[0];
    edx = esp + 0x94;
    push(c, edx);
    memory<float>(esp + 0x48) = float(fpu.pop());
    eax = esp + 0xB4;
    fpu.push(memory<float>(esp + 0x70));
    push(c, eax);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B48));
    edx = esp + 0xC4;
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0xC8) = float(fpu.pop());
    { const u32 bits = memory<u32>(ecx + 0x40); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x18));
    memory<u32>(esp + 0xA4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    memory<u32>(esp + 0xB8) = x0.u[0];
    x0 = {};
    ecx = esp + 0xD0;
    memory<float>(esp + 0x9C) = float(fpu.pop());
    memory<u32>(esp + 0xA0) = x1.u[0];
    memory<u32>(esp + 0xBC) = x0.u[0];
    memory<u32>(esp + 0xC0) = x0.u[0];
    enter(c, esp, game::exe::fn::matrix::composeEulerScaleTranslation, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1596);  // Matrix_ComposeEulerScaleTranslation
    ecx = memory<u32>(esi + 0x24);
    ecx = memory<u32>(ecx + 8);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    eax = esp + 0xC8;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x15AB);
    eax = memory<u32>(esi + 0x24);
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A270));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(eax + 0x30) = float(fpu.pop());
    eax = memory<u32>(esi + 0x24);
    fpu.push(memory<float>(eax + 0x40));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3938), fpu[0]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(eax + 0x40) = float(fpu.pop());
    goto at5AF3AD;
at5AF393:
    if (memory<u32>(esi + 0x24) == ebx) goto at5AF3AA;
    ecx = memory<u32>(esi + 0x24);
    if (ecx == ebx) goto at5AF3AA;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1607);
    memory<u32>(esi + 0x24) = ebx;
at5AF3AA:
    memory<u32>(esi + 0x24) = ebx;
at5AF3AD:
    eax = memory<u32>(esi + 0x30);
    memory<u32>(esi + 0x34) = eax;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x34u);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x161F);
    if (u8(eax) != 0) goto at5B02D5;
    ecx = memory<u32>(esp + 0x64);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x2Bu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1634);
    if (u8(eax) != 0) goto at5B02D5;
    { const u32 left = memory<u32>(esi + 0x118), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x17) = u8(u8(eax));
    memory<u8>(esp + 0x15) = u8(u8(eax));
    memory<u8>(esp + 0x14) = u8(u8(eax));
    memory<u8>(esp + 0x16) = u8(u8(eax));
    if (!zero) goto at5AFEF6;
    ebp = memory<u32>(esp + 0x24);
    eax = memory<u32>(ebp + 0x128);
    eax += 0xFFFFFFFFu;
    if (eax > 3) goto at5AFEF6;
    switch (eax) {
    case 0: goto at5AF416;
    case 1: goto at5AF6EA;
    case 2: goto at5AFA0A;
    case 3: goto at5AFB88;
    case 4: goto at5AFC70;
    case 5: goto at5AFCDD;
    case 6: goto at5AFD52;
    case 7: goto at5AFDC7;
    case 8: goto at5B1901;
    case 9: goto at5B194C;
    case 10: goto at5B1987;
    case 11: goto at5B19C2;
    case 12: goto at5B230F;
    case 13: goto at5B2365;
    case 14: goto at5B23C8;
    case 15: goto at5B241F;
    default: x32::trap(c, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x166F); return;
    }
at5AF416:
    if (memory<u8>(esi + 0x29) == 0) goto at5AFEF6;
    eax = memory<u32>(esi + 0x7C);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = esi + 0x78;
    memory<u8>(esp + 0x17) = u8(1);
    if (zero) goto at5AF43D;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5AF50D;
at5AF43D:
    ebx = ebp;
    ecx = memory<u32>(ebx + 0xB4);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x16AC);  // GuiWidget_CloneSubtree
    ebp = eax;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    memory<u32>(esp + 0x14) = ebp;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x16BE);
    x0 = {};
    memory<u32>(esp + 0xBC) = x0.u[0];
    memory<u32>(esp + 0xC0) = x0.u[0];
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx + 0x30);
    eax = esp + 0xBC;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x16E5);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF0B40));
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x16F9);
    eax = esp + 0x10;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_43DCA0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1705);
    ecx = memory<u32>(ebx + 0xC0);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1712);  // GuiWidget_CloneSubtree
    ebp = eax;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    memory<u32>(esp + 0x14) = ebp;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1724);
    x0 = {};
    memory<u32>(esp + 0xB0) = x0.u[0];
    memory<u32>(esp + 0xB4) = x0.u[0];
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx + 0x30);
    eax = esp + 0xB0;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x174B);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF0B40));
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x175F);
    eax = esp + 0x10;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_43DCA0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x176B);
    ebp = ebx;
at5AF50D:
    ecx = memory<u32>(edi + 4);
    if (ecx == 0) goto at5AFEF6;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax != 2) goto at5AFEF6;
    push(c, 0);
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4391A0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1792);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1799);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFFFC); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    ecx = edi;
    memory<float>(esp + 0x14) = float(fpu.pop());
    memory<u32>(esp + 0x114) = x0.u[0];
    fpu.push(memory<float>(ebp + 0x550));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x80));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x54C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<double>(esp + 0x38) = fpu[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C));
    memory<float>(esp + 0x10C) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x110) = float(fpu.pop());
    enter(c, esp, game::exe::fn::menu::fn_4391A0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1816);
    ecx = esp + 0x108;
    push(c, ecx);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1825);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(ebp + 0x550));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE386C); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = edi;
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x34));
    memory<u32>(esp + 0xAC) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x54C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x38));
    memory<float>(esp + 0xA4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0xA8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::menu::fn_4391A0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x188B);
    ecx = memory<u32>(eax);
    edx = esp + 0xA0;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x189A);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x64);
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::hud::BSP_Unit_GetHudHealth, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x18A6);  // Unit_GetHudHealth
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D10));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    ecx = edi;
    memory<float>(esp + 0x98) = float(fpu.pop());
    memory<u32>(esp + 0x9C) = x0.u[0];
    enter(c, esp, game::exe::fn::menu::fn_4391A0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x18CD);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x48);
    eax = esp + 0x94;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x18DE);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE54A0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    push(c, 1);
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_4391A0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1903);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x48);
    edx = esp + 0x28;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1911);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::other::BSP_Unit_HealthColour, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1920);  // Unit_HealthColour
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFF50); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    ecx = edi;
    memory<u32>(esp + 0x64) = x0.u[0];
    enter(c, esp, game::exe::fn::menu::fn_4391A0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1937);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x50);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1945);
    goto at5AFEF6;
at5AF6EA:
    edi = memory<u32>(esp + 0x64);
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x1Cu);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1959);
    if (u8(eax) == 0) goto at5AFEF6;
    { const u32 left = memory<u32>(edi + 0x54), right = 2, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(ebp + 0xA8);
    setLow(eax, (zero) ? 1 : 0);
    memory<u8>(esp + 0x14) = u8(1);
    push(c, eax);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_RefreshUnitBadge, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x197C);  // HudMapIcon_RefreshUnitBadge
    ecx = memory<u32>(ebp + 0xA8);
    edi = 0;
    memory<u32>(esp + 0x44) = edi;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1991);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(ebp + 0xA8);
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x19A6);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0x9C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x18) = x0.u[0];
    if (!zero) goto at5AF75F;
    ecx = 0;
    goto at5AF76A;
at5AF75F:
    ecx = memory<u32>(esi + 0xA0);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
at5AF76A:
    push(c, ecx);
    edx = esp + 0x24;
    push(c, edx);
    eax = esp + 0x4C;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::menu::fn_59E0C0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x19DC);
    ebx = memory<u32>(esp + 0x44);
at5AF780:
    ecx = memory<u32>(esi + 0x9C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x20) = edi;
    if (zero) goto at5AF87B;
    eax = memory<u32>(esi + 0xA0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at5AF87B;
    fpu.push(memory<float>(esp + 0x74));
    eax = edi;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x54C));
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebx); eax = u32(number / by); edx = u32(number % by); }
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x30));
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    memory<u32>(esp + 0x40) = edx;
    fpu.push(memory<s32>(esp + 0x40));
    memory<u32>(esp + 0x4C) = eax;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x550));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    fpu.push(memory<s32>(esp + 0x4C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<s32>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC8F8));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B38));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    if (zero) goto at5AF82B;
    eax = memory<u32>(esi + 0xA0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5AF830;
at5AF82B:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1A90);  // LIBCRT_unmatched_00bf6713
at5AF830:
    edx = memory<u32>(esi + 0x9C);
    ecx = esp + 0x34;
    push(c, ecx);
    ecx = memory<u32>(edx + edi * 4);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1AA3);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0x9C);
    if (ecx == 0) goto at5AF85C;
    eax = memory<u32>(esi + 0xA0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5AF861;
at5AF85C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1AC1);  // LIBCRT_unmatched_00bf6713
at5AF861:
    eax = memory<u32>(esi + 0x9C);
    ecx = memory<u32>(eax + edi * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1AD3);
    edi += 1;
    goto at5AF780;
at5AF87B:
    eax = memory<u32>(esi + 0xBC);
    if (eax == 0) goto at5AF892;
    ecx = memory<u32>(esi + 0xC0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5AF8A0;
at5AF892:
    edx = memory<u32>(ebp + 0xAC);
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_RefreshCarriedUnitIcons, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1B00);  // HudMapIcon_RefreshCarriedUnitIcons
at5AF8A0:
    ecx = memory<u32>(ebp + 0xAC);
    ebx = 0;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1B0D);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(ebp + 0xAC);
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1B22);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0xBC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x18) = x0.u[0];
    if (zero) goto at5AF90A;
    edi = memory<u32>(esi + 0xC0);
    edi -= eax;
    { const u32 old = u32(s32(edi)); const u32 result = u32(u32(s32(edi) >> 2)); edi = result; zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at5AF90A;
    fpu.push(memory<s32>(esp + 0x4C));
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    eax = truncated(fpu.pop());  // to a whole number
    ebx = eax;
    eax *= ebx;
    if (s32(eax) >= s32(edi)) goto at5AF90A;
    ebx += 1;
at5AF90A:
    edi = 0;
at5AF90C:
    ecx = memory<u32>(esi + 0xBC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x44) = edi;
    if (zero) goto at5AFEF6;
    eax = memory<u32>(esi + 0xC0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at5AFEF6;
    fpu.push(memory<float>(esp + 0x74));
    eax = edi;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x54C));
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebx); eax = u32(number / by); edx = u32(number % by); }
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    edx += 1;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edx;
    fpu.push(memory<s32>(esp + 0x4C));
    memory<u32>(esp + 0x20) = eax;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x550));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    fpu.push(memory<s32>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<s32>(esp + 0x44));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC8F8));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B38));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    if (zero) goto at5AF9BA;
    eax = memory<u32>(esi + 0xC0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5AF9BF;
at5AF9BA:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1C1F);  // LIBCRT_unmatched_00bf6713
at5AF9BF:
    edx = memory<u32>(esi + 0xBC);
    ecx = esp + 0x34;
    push(c, ecx);
    ecx = memory<u32>(edx + edi * 4);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1C32);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xBC);
    if (ecx == 0) goto at5AF9EB;
    eax = memory<u32>(esi + 0xC0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5AF9F0;
at5AF9EB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1C50);  // LIBCRT_unmatched_00bf6713
at5AF9F0:
    eax = memory<u32>(esi + 0xBC);
    ecx = memory<u32>(eax + edi * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1C62);
    edi += 1;
    goto at5AF90C;
at5AFA0A:
    if (memory<u8>(esi + 0x29) == 0) goto at5AFEF6;
    ecx = memory<u32>(ebp + 0xA8);
    push(c, 1);
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0x1D) = u8(1);
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_RefreshPowerUpIcons, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1C89);  // HudMapIcon_RefreshPowerUpIcons
    ecx = memory<u32>(ebp + 0xA8);
    edi = 0;
    memory<u32>(esp + 0x10) = edi;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1C9E);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(ebp + 0xA8);
    memory<u32>(esp + 0x44) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1CB3);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x8C);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x40) = x0.u[0];
    if (!zero) goto at5AFA6C;
    eax = 0;
    goto at5AFA77;
at5AFA6C:
    eax = memory<u32>(esi + 0x90);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at5AFA77:
    push(c, eax);
    edx = esp + 0x50;
    push(c, edx);
    eax = esp + 0x18;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::menu::fn_59E0C0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1CE9);
    ebx = memory<u32>(esp + 0x10);
at5AFA8D:
    ecx = memory<u32>(esi + 0x8C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x18) = edi;
    if (zero) goto at5AFEF6;
    eax = memory<u32>(esi + 0x90);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at5AFEF6;
    fpu.push(memory<float>(esp + 0x74));
    eax = edi;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x54C));
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebx); eax = u32(number / by); edx = u32(number % by); }
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x30));
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<u32>(esp + 0x10) = edx;
    fpu.push(memory<s32>(esp + 0x10));
    memory<u32>(esp + 0x20) = eax;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x44));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x550));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    fpu.push(memory<s32>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x40));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<s32>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC8F8));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B38));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    if (zero) goto at5AFB38;
    eax = memory<u32>(esi + 0x90);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5AFB3D;
at5AFB38:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1D9D);  // LIBCRT_unmatched_00bf6713
at5AFB3D:
    edx = memory<u32>(esi + 0x8C);
    ecx = esp + 0x34;
    push(c, ecx);
    ecx = memory<u32>(edx + edi * 4);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1DB0);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0x8C);
    if (ecx == 0) goto at5AFB69;
    eax = memory<u32>(esi + 0x90);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5AFB6E;
at5AFB69:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1DCE);  // LIBCRT_unmatched_00bf6713
at5AFB6E:
    eax = memory<u32>(esi + 0x8C);
    ecx = memory<u32>(eax + edi * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1DE0);
    edi += 1;
    goto at5AFA8D;
at5AFB88:
    if (memory<u8>(esi + 0x29) == 0) goto at5AFEF6;
    ecx = memory<u32>(esp + 0x64);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1DFF);
    if (u8(eax) == 0) goto at5AFEF6;
    ecx = esp + 0x20;
    push(c, ecx);
    edx = esp + 0x14;
    push(c, edx);
    eax = esp + 0x20;
    push(c, eax);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0x54) = u8(0);
    memory<u8>(esp + 0x28) = u8(0);
    memory<u8>(esp + 0x20) = u8(0);
    memory<u8>(esp + 0x30) = u8(0);
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_QueryUnitStatusFlags, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1E36);  // HudMapIcon_QueryUnitStatusFlags
    if (memory<u8>(esp + 0x44) != 0) goto at5AFBF6;
    if (memory<u8>(esp + 0x18) != 0) goto at5AFBF6;
    if (memory<u8>(esp + 0x10) != 0) goto at5AFBF6;
    if (memory<u8>(esp + 0x20) == 0) goto at5AFEF6;
at5AFBF6:
    ecx = memory<u32>(esi + 0xAC);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = esi + 0xA8;
    memory<u8>(esp + 0x16) = u8(1);
    if (zero) goto at5AFC18;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax == 4) goto at5AFC51;
at5AFC18:
    ebx = 4;
    ecx = ecx;
at5AFC20:
    ecx = memory<u32>(ebp + 0xB0);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1E8D);  // GuiWidget_CloneSubtree
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x4C) = eax;
    if (zero) goto at5AFC4C;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1EA0);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_43DCA0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1EAC);
at5AFC4C:
    ebx -= 1;
    if (ebx != 0) goto at5AFC20;
at5AFC51:
    memory<u32>(esp + 0x40) = 0xFFFFFFFFu;
    ebx = 0;
    goto at5AFC60;
at5AFC60:
    if (ebx > 3) goto at5AFE65;
    switch (ebx) {
    case 0: goto at5AFC70;
    case 1: goto at5AFCDD;
    case 2: goto at5AFD52;
    case 3: goto at5AFDC7;
    case 4: goto at5B1901;
    case 5: goto at5B194C;
    case 6: goto at5B1987;
    case 7: goto at5B19C2;
    case 8: goto at5B230F;
    case 9: goto at5B2365;
    case 10: goto at5B23C8;
    case 11: goto at5B241F;
    default: x32::trap(c, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1EC9); return;
    }
at5AFC70:
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at5AFC81;
    edx = memory<u32>(edi + 8);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at5AFC86;
at5AFC81:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1EE6);  // LIBCRT_unmatched_00bf6713
at5AFC86:
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(esp + 0x44);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1EF7);
    eax = memory<u32>(edi + 4);
    if (eax == 0) goto at5AFCA8;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5AFCAD;
at5AFCA8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1F0D);  // LIBCRT_unmatched_00bf6713
at5AFCAD:
    edx = memory<u32>(edi + 4);
    fpu.push(1.0);
    ecx = memory<u32>(edx);
    setLow(edx, memory<u8>(esp + 0x44));
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x88);
    { const u8 old = u8(edx), result = u8(0 - old); setLow(edx, result); carry = old != 0; }
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    edx = carry ? 0xFFFFFFFFu : 0;
    edx &= 0xFFFFFFFBu;
    edx += 5;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1F33);
    { const u8 left = memory<u8>(esp + 0x44), right = 0, result = u8(left - right); zero = result == 0; }
    goto at5AFE5E;
at5AFCDD:
    ecx = memory<u32>(edi + 4);
    if (ecx == 0) goto at5AFCF1;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5AFCF6;
at5AFCF1:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1F56);  // LIBCRT_unmatched_00bf6713
at5AFCF6:
    ecx = memory<u32>(edi + 4);
    ecx = memory<u32>(ecx + 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(esp + 0x18);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1F68);
    ecx = memory<u32>(edi + 4);
    if (ecx == 0) goto at5AFD1C;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5AFD21;
at5AFD1C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1F81);  // LIBCRT_unmatched_00bf6713
at5AFD21:
    eax = memory<u32>(edi + 4);
    fpu.push(1.0);
    ecx = memory<u32>(eax + 4);
    setLow(eax, memory<u8>(esp + 0x18));
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x88);
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFFFBu;
    eax += 6;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1FA8);
    { const u8 left = memory<u8>(esp + 0x18), right = 0, result = u8(left - right); zero = result == 0; }
    goto at5AFE5E;
at5AFD52:
    ecx = memory<u32>(edi + 4);
    if (ecx == 0) goto at5AFD66;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5AFD6B;
at5AFD66:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1FCB);  // LIBCRT_unmatched_00bf6713
at5AFD6B:
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(eax + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(esp + 0x10);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1FDD);
    ecx = memory<u32>(edi + 4);
    if (ecx == 0) goto at5AFD91;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5AFD96;
at5AFD91:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x1FF6);  // LIBCRT_unmatched_00bf6713
at5AFD96:
    eax = memory<u32>(edi + 4);
    fpu.push(1.0);
    ecx = memory<u32>(eax + 8);
    setLow(eax, memory<u8>(esp + 0x10));
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x88);
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFFFBu;
    eax += 7;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x201D);
    { const u8 left = memory<u8>(esp + 0x10), right = 0, result = u8(left - right); zero = result == 0; }
    goto at5AFE5E;
at5AFDC7:
    ecx = memory<u32>(edi + 4);
    if (ecx == 0) goto at5AFDDB;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5AFDE0;
at5AFDDB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2040);  // LIBCRT_unmatched_00bf6713
at5AFDE0:
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(eax + 0xC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(esp + 0x20);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2052);
    ecx = memory<u32>(esp + 0x64);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 8);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x205F);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    push(c, 3);
    ecx = edi;
    if (zero) goto at5AFE31;
    enter(c, esp, game::exe::fn::menu::fn_4391A0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x206C);
    fpu.push(1.0);
    setLow(edx, memory<u8>(esp + 0x20));
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x88);
    { const u8 old = u8(edx), result = u8(0 - old); setLow(edx, result); carry = old != 0; }
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    edx = carry ? 0xFFFFFFFFu : 0;
    edx &= 0xFFFFFFFBu;
    edx += 9;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x208F);
    goto at5AFE59;
at5AFE31:
    enter(c, esp, game::exe::fn::menu::fn_4391A0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2096);
    fpu.push(1.0);
    ecx = memory<u32>(eax);
    setLow(eax, memory<u8>(esp + 0x20));
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x88);
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFFFBu;
    eax += 8;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x20B9);
at5AFE59:
    { const u8 left = memory<u8>(esp + 0x20), right = 0, result = u8(left - right); zero = result == 0; }
at5AFE5E:
    if (zero) goto at5AFE65;
    memory<u32>(esp + 0x40) += 1;
at5AFE65:
    fpu.push(memory<float>(ebp + 0x550));
    ecx = memory<u32>(ebp + 0xB0);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x74));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x54C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebp + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x20FE);  // GuiWidget_GetSize
    fpu.push(memory<s32>(esp + 0x40));
    ecx = memory<u32>(edi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFFFC); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    memory<u32>(esp + 0x5C) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x58) = float(fpu.pop());
    if (zero) goto at5AFED5;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at5AFEDA;
at5AFED5:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x213A);  // LIBCRT_unmatched_00bf6713
at5AFEDA:
    ecx = memory<u32>(edi + 4);
    ecx = memory<u32>(ecx + ebx * 4);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x214A);  // GuiWidget_SetResolvedPosition
    ebx += 1;
    if (s32(ebx) < 4) goto at5AFC60;
at5AFEF6:
    eax = memory<u32>(esi + 0x8C);
    if (eax == 0) goto at5AFFCC;
    edx = memory<u32>(esi + 0x90);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (zero) goto at5AFFCC;
    if (memory<u8>(esp + 0x15) != 0) goto at5AFFCC;
    ebp = 0;
at5AFF22:
    ecx = memory<u32>(esi + 0x8C);
    if (ecx == 0) goto at5AFF77;
    eax = memory<u32>(esi + 0x90);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at5AFF77;
    if (ecx == 0) goto at5AFF4E;
    eax = memory<u32>(esi + 0x90);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5AFF53;
at5AFF4E:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x21B3);  // LIBCRT_unmatched_00bf6713
at5AFF53:
    eax = memory<u32>(esi + 0x8C);
    ecx = memory<u32>(eax + ebp * 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = eax + ebp * 4;
    if (zero) goto at5AFF72;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x21CC);
    memory<u32>(edi) = 0;
at5AFF72:
    ebp += 1;
    goto at5AFF22;
at5AFF77:
    ebp = memory<u32>(esi + 0x90);
    if (memory<u32>(esi + 0x8C) <= ebp) goto at5AFF8A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x21EA);  // LIBCRT_unmatched_00bf6713
at5AFF8A:
    edi = memory<u32>(esi + 0x8C);
    if (edi <= memory<u32>(esi + 0x90)) goto at5AFF9D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x21FD);  // LIBCRT_unmatched_00bf6713
at5AFF9D:
    if (edi == ebp) goto at5AFFCC;
    eax = memory<u32>(esi + 0x90);
    eax -= ebp;
    eax = u32(s32(eax) >> 2);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax * 4;
    ebx = edi + ecx;
    if (less || zero) goto at5AFFC6;
    push(c, ecx);
    push(c, ebp);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memmove_s, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2223);  // _memmove_s
    esp += 0x10u;
at5AFFC6:
    memory<u32>(esi + 0x90) = ebx;
at5AFFCC:
    eax = memory<u32>(esi + 0x7C);
    if (eax == 0) goto at5B0093;
    ecx = memory<u32>(esi + 0x80);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at5B0093;
    if (memory<u8>(esp + 0x17) != 0) goto at5B0093;
    ebp = 0;
at5AFFF5:
    ecx = memory<u32>(esi + 0x7C);
    if (ecx == 0) goto at5B0044;
    eax = memory<u32>(esi + 0x80);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at5B0044;
    if (ecx == 0) goto at5B001E;
    eax = memory<u32>(esi + 0x80);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5B0023;
at5B001E:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2283);  // LIBCRT_unmatched_00bf6713
at5B0023:
    edx = memory<u32>(esi + 0x7C);
    ecx = memory<u32>(edx + ebp * 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = edx + ebp * 4;
    if (zero) goto at5B003F;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2299);
    memory<u32>(edi) = 0;
at5B003F:
    ebp += 1;
    goto at5AFFF5;
at5B0044:
    ebp = memory<u32>(esi + 0x80);
    if (memory<u32>(esi + 0x7C) <= ebp) goto at5B0054;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x22B4);  // LIBCRT_unmatched_00bf6713
at5B0054:
    edi = memory<u32>(esi + 0x7C);
    if (edi <= memory<u32>(esi + 0x80)) goto at5B0064;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x22C4);  // LIBCRT_unmatched_00bf6713
at5B0064:
    if (edi == ebp) goto at5B0093;
    eax = memory<u32>(esi + 0x80);
    eax -= ebp;
    eax = u32(s32(eax) >> 2);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax * 4;
    ebx = edi + ecx;
    if (less || zero) goto at5B008D;
    push(c, ecx);
    push(c, ebp);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memmove_s, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x22EA);  // _memmove_s
    esp += 0x10u;
at5B008D:
    memory<u32>(esi + 0x80) = ebx;
at5B0093:
    eax = memory<u32>(esi + 0xAC);
    if (eax == 0) goto at5B016A;
    ecx = memory<u32>(esi + 0xB0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at5B016A;
    if (memory<u8>(esp + 0x16) != 0) goto at5B016A;
    ebp = 0;
at5B00C0:
    ecx = memory<u32>(esi + 0xAC);
    if (ecx == 0) goto at5B0115;
    eax = memory<u32>(esi + 0xB0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at5B0115;
    if (ecx == 0) goto at5B00EC;
    eax = memory<u32>(esi + 0xB0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5B00F1;
at5B00EC:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2351);  // LIBCRT_unmatched_00bf6713
at5B00F1:
    edx = memory<u32>(esi + 0xAC);
    ecx = memory<u32>(edx + ebp * 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = edx + ebp * 4;
    if (zero) goto at5B0110;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x236A);
    memory<u32>(edi) = 0;
at5B0110:
    ebp += 1;
    goto at5B00C0;
at5B0115:
    ebp = memory<u32>(esi + 0xB0);
    if (memory<u32>(esi + 0xAC) <= ebp) goto at5B0128;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2388);  // LIBCRT_unmatched_00bf6713
at5B0128:
    edi = memory<u32>(esi + 0xAC);
    if (edi <= memory<u32>(esi + 0xB0)) goto at5B013B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x239B);  // LIBCRT_unmatched_00bf6713
at5B013B:
    if (edi == ebp) goto at5B016A;
    eax = memory<u32>(esi + 0xB0);
    eax -= ebp;
    eax = u32(s32(eax) >> 2);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax * 4;
    ebx = edi + ecx;
    if (less || zero) goto at5B0164;
    push(c, ecx);
    push(c, ebp);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memmove_s, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x23C1);  // _memmove_s
    esp += 0x10u;
at5B0164:
    memory<u32>(esi + 0xB0) = ebx;
at5B016A:
    eax = memory<u32>(esi + 0x9C);
    if (eax == 0) goto at5B0181;
    ecx = memory<u32>(esi + 0xA0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B01A0;
at5B0181:
    eax = memory<u32>(esi + 0xBC);
    if (eax == 0) goto at5B02D5;
    edx = memory<u32>(esi + 0xC0);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (zero) goto at5B02D5;
at5B01A0:
    if (memory<u8>(esp + 0x14) != 0) goto at5B02D5;
    ebp = 0;
    ecx = ecx;
at5B01B0:
    ecx = memory<u32>(esi + 0x9C);
    if (ecx == 0) goto at5B0205;
    eax = memory<u32>(esi + 0xA0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at5B0205;
    if (ecx == 0) goto at5B01DC;
    eax = memory<u32>(esi + 0xA0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5B01E1;
at5B01DC:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2441);  // LIBCRT_unmatched_00bf6713
at5B01E1:
    eax = memory<u32>(esi + 0x9C);
    ecx = memory<u32>(eax + ebp * 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = eax + ebp * 4;
    if (zero) goto at5B0200;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x245A);
    memory<u32>(edi) = 0;
at5B0200:
    ebp += 1;
    goto at5B01B0;
at5B0205:
    ebx = memory<u32>(esi + 0xA0);
    if (memory<u32>(esi + 0x9C) <= ebx) goto at5B0218;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2478);  // LIBCRT_unmatched_00bf6713
at5B0218:
    edi = memory<u32>(esi + 0x9C);
    if (edi <= memory<u32>(esi + 0xA0)) goto at5B022B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x248B);  // LIBCRT_unmatched_00bf6713
at5B022B:
    if (edi == ebx) goto at5B025A;
    eax = memory<u32>(esi + 0xA0);
    eax -= ebx;
    eax = u32(s32(eax) >> 2);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax * 4;
    ebp = edi + ecx;
    if (less || zero) goto at5B0254;
    push(c, ecx);
    push(c, ebx);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memmove_s, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x24B1);  // _memmove_s
    esp += 0x10u;
at5B0254:
    memory<u32>(esi + 0xA0) = ebp;
at5B025A:
    ebx = 0;
    edi = esi + 0xB8;
at5B0262:
    ecx = memory<u32>(edi + 4);
    if (ecx == 0) goto at5B02AC;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx >= eax) goto at5B02AC;
    if (ecx == 0) goto at5B0285;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at5B028A;
at5B0285:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x24EA);  // LIBCRT_unmatched_00bf6713
at5B028A:
    ecx = memory<u32>(edi + 4);
    ebp = ecx + ebx * 4;
    ecx = memory<u32>(ebp);
    if (ecx == 0) goto at5B02A7;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2500);
    memory<u32>(ebp) = 0;
at5B02A7:
    ebx += 1;
    goto at5B0262;
at5B02AC:
    ebp = memory<u32>(edi + 8);
    if (ecx <= ebp) goto at5B02B8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2518);  // LIBCRT_unmatched_00bf6713
at5B02B8:
    ebx = memory<u32>(edi + 4);
    if (ebx <= memory<u32>(edi + 8)) goto at5B02C5;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2525);  // LIBCRT_unmatched_00bf6713
at5B02C5:
    push(c, ebp);
    push(c, edi);
    push(c, ebx);
    push(c, edi);
    ecx = esp + 0x38;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_5A0B20, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2535);
at5B02D5:
    ebp = memory<u32>(esi + 0x20);
    { const u32 result = u32(ebp); zero = result == 0; }
    ebx = memory<u32>(esp + 0x24);
    if (zero) goto at5B03D8;
    fpu.push(memory<float>(ebx + 0x550));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE781C); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x7C));
    memory<u32>(esp + 0x30) = x0.u[0];
    x0 = {};
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(ebx + 0x34));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFF50); x0 = {}; x0.u[0] = bits; }
    edi = 0;
    { const u8 left = memory<u8>(esi + 0x28), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x74));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x54C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebx + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    if (zero) goto at5B0386;
    { const u8 left = memory<u8>(esi + 0x2A), right = 0, result = u8(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7D7C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    edi = 1;
    if (!zero) goto at5B0386;
    edx = esp + 0x10;
    push(c, edx);
    eax = esp + 0x2C;
    push(c, eax);
    ecx = esp + 0x7C;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_WorldToClampedMapPoint, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x25D6);  // HudMapScreen_WorldToClampedMapPoint
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    edi = 0;
at5B0386:
    edx = esp + 0x28;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x25F2);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 0x10));
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2604);
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2610);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2626);
    fpu.push(memory<float>(esp + 0x18));
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2638);
at5B03D8:
    eax = memory<u32>(esi + 0xEC);
    if (eax == 0) goto at5B03EF;
    ecx = memory<u32>(esi + 0xF0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B03F4;
at5B03EF:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2654);  // LIBCRT_unmatched_00bf6713
at5B03F4:
    edx = memory<u32>(esi + 0xEC);
    if (memory<u32>(edx) == 0) goto at5B0425;
    push(c, esi);
    ecx = ebx;
    memory<u32>(esi + 0x120) = 0;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_PlaceWidget, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2671);  // HudMapIcon_PlaceWidget
    push(c, esi);
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_UpdateOffscreenEdge, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2679);  // HudMapIcon_UpdateOffscreenEdge
    if (u8(eax) != 0) goto at5B0425;
    push(c, esi);
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_PlaceWidget, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2685);  // HudMapIcon_PlaceWidget
at5B0425:
    if (memory<u32>(esi + 0x118) != 1) goto at5B0767;
    fpu.push(memory<float>(esi + 0x110));
    fpu.push(memory<float>(game::exe::var::gameTime));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at5B0767;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7820); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x118) = 2;
    fpu.push(memory<float>(game::exe::var::gameTime));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D10));
    ebp = esi + 0xF8;
    memory<float>(esi + 0x110) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::gameTime); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x114) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0x100) = x0.u[0];
    memory<u32>(esi + 0x104) = x0.u[0];
    memory<u32>(esi + 0x108) = x0.u[0];
    memory<u32>(esi + 0x10C) = x0.u[0];
    memory<u32>(ebp) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x1 = {}; x1.u[0] = bits; }
    memory<u32>(ebp + 4) = x1.u[0];
    memory<u32>(esi + 0x120) = 0;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B04DB;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B04E3;
at5B04DB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2740);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at5B04E3:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 8) != 0) goto at5B0523;
    if (ecx == 0) goto at5B0503;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B0508;
at5B0503:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2768);  // LIBCRT_unmatched_00bf6713
at5B0508:
    edi = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ebx + 0xC4);
    push(c, 0);
    edi += 8;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x277E);  // GuiWidget_CloneSubtree
    x0 = {};
    memory<u32>(edi) = eax;
at5B0523:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B053D;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B0545;
at5B053D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x27A2);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at5B0545:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 8) == 0) goto at5B0767;
    if (ecx == 0) goto at5B0569;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B0571;
at5B0569:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x27CE);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at5B0571:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 8);
    memory<u32>(esp + 0x28) = x0.u[0];
    memory<u32>(esp + 0x2C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x30);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x27F2);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B05AC;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B05B1;
at5B05AC:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2811);  // LIBCRT_unmatched_00bf6713
at5B05B1:
    ebx = memory<u32>(esp + 0x64);
    eax = memory<u32>(ebx);
    edi = memory<u32>(esi + 0xEC);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    ecx = ebx;
    edi += 8;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2829);
    ecx = memory<u32>(edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2831);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B05EB;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B05F0;
at5B05EB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2850);  // LIBCRT_unmatched_00bf6713
at5B05F0:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 8);
    fpu.push(memory<float>(ecx + 0x114));
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEC380));
    memory<u32>(ebp + 4) = x0.u[0];
    fpu[1] = fpu.div(fpu[1], fpu[0]);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D08); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x34;
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esp + 0x34) = float(fpu.pop());
    edx = truncated(memory<float>(esp + 0x34));
    edx &= 0xFFFEu;
    x1.f[0] = float(s32(edx));
    memory<u32>(ebp) = x1.u[0];
    fpu.push(memory<float>(ebp));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220));
    memory<u32>(esp + 0x34) = x0.u[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5B065A;
    eax = ebp;
at5B065A:
    fpu.push(memory<float>(eax));
    memory<float>(ebp) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0679;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B067E;
at5B0679:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x28DE);  // LIBCRT_unmatched_00bf6713
at5B067E:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x28F0);
    memory<u8>(esi + 0x2C) = u8(0);
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x28FF);
    if (u8(eax) == 0) goto at5B06F0;
    ecx = esp + 0x14;
    push(c, ecx);
    edx = esp + 0x1A;
    push(c, edx);
    eax = esp + 0x1F;
    push(c, eax);
    ecx = esp + 0x21;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_QueryUnitStatusFlags, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x291E);  // HudMapIcon_QueryUnitStatusFlags
    if (memory<u8>(esp + 0x15) != 0) goto at5B06DA;
    if (memory<u8>(esp + 0x17) != 0) goto at5B06DA;
    if (memory<u8>(esp + 0x16) != 0) goto at5B06DA;
    if (memory<u8>(esp + 0x14) == 0) goto at5B06F0;
at5B06DA:
    fpu.push(memory<float>(esi + 0xFC));
    memory<u8>(esi + 0x2C) = u8(1);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A378));
    memory<float>(esi + 0xFC) = float(fpu.pop());
at5B06F0:
    if (memory<u8>(esi + 0x29) == 0) goto at5B0703;
    push(c, 0);
    push(c, 0);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_RefreshPowerUpIcons, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2961);  // HudMapIcon_RefreshPowerUpIcons
    goto at5B0705;
at5B0703:
    eax = 0;
at5B0705:
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x38) = eax;
    if (zero) goto at5B076B;
    fpu.push(memory<float>(ebp));
    edx = memory<u32>(esp + 0x24);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B30));
    ecx = memory<u32>(edx + 0xA8);
    memory<double>(esp + 0x28) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2988);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    fpu[0] = fpu.div(memory<double>(esp + 0x28), fpu[0]);
    eax = truncated(fpu.pop());  // to a whole number
    ecx = eax;
    eax = memory<u32>(esi + 0x38);
    eax = ecx + eax - 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    memory<u32>(esp + 0x10) = eax;
    fpu.push(memory<s32>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B30));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A328));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0xFC));
    memory<float>(esi + 0xFC) = float(fpu.pop());
    goto at5B076B;
at5B0767:
    ebx = memory<u32>(esp + 0x64);
at5B076B:
    eax = memory<u32>(esi + 0x118);
    if (eax != 2) goto at5B0845;
    eax = memory<u32>(esi + 0xEC);
    if (eax == 0) goto at5B0791;
    ecx = memory<u32>(esi + 0xF0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B0796;
at5B0791:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x29F6);  // LIBCRT_unmatched_00bf6713
at5B0796:
    edx = memory<u32>(esi + 0xEC);
    if (memory<u32>(edx) != 0) goto at5B0825;
    edi = memory<u32>(esp + 0x24);
    eax = memory<u32>(edi + 0xD8);
    if (eax == 0) goto at5B07C0;
    ecx = memory<u32>(edi + 0xDC);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B07C5;
at5B07C0:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2A25);  // LIBCRT_unmatched_00bf6713
at5B07C5:
    eax = memory<u32>(esi + 0xEC);
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = memory<u32>(edi + 0xD8);
    if (zero) goto at5B07E2;
    edx = memory<u32>(esi + 0xF0);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at5B07E7;
at5B07E2:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2A47);  // LIBCRT_unmatched_00bf6713
at5B07E7:
    ecx = memory<u32>(ebx);
    edi = memory<u32>(esi + 0xEC);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2A56);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    eax = memory<u32>(esi + 0xEC);
    if (eax == 0) goto at5B080F;
    ecx = memory<u32>(esi + 0xF0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B0814;
at5B080F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2A74);  // LIBCRT_unmatched_00bf6713
at5B0814:
    edx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(edx);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2A85);
at5B0825:
    push(c, 0);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_UpdateSizeAndVisibility, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2A8E);  // HudMapIcon_UpdateSizeAndVisibility
    if (u8(eax) == 0) goto at5B2573;
    memory<u32>(esi + 0x118) = 3;
    goto at5B2573;
at5B0845:
    if (eax != 3) goto at5B0EF0;
    if (memory<u8>(esi + 0x29) == 0) goto at5B0868;
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u32>(eax + 0xA8);
    push(c, 0);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_RefreshPowerUpIcons, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2AC8);  // HudMapIcon_RefreshPowerUpIcons
at5B0868:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0882;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5B0887;
at5B0882:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2AE7);  // LIBCRT_unmatched_00bf6713
at5B0887:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 4) != 0) goto at5B095B;
    if (ecx == 0) goto at5B08AB;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5B08B0;
at5B08AB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2B10);  // LIBCRT_unmatched_00bf6713
at5B08B0:
    edx = memory<u32>(esp + 0x24);
    edi = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(edx + 0xAC);
    push(c, 0);
    edi += 4;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2B2A);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B08E6;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5B08EB;
at5B08E6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2B4B);  // LIBCRT_unmatched_00bf6713
at5B08EB:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2B5D);
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x1Cu);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2B68);
    if (u8(eax) != 0) goto at5B0911;
    if (memory<u8>(esi + 0x29) == u8(eax)) goto at5B091E;
at5B0911:
    edx = 0;
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::iconOfUnit, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2B7A);  // Unit_GetHudIconIndex
    edi = eax;
    goto at5B0920;
at5B091E:
    edi = 0;
at5B0920:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B093A;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5B093F;
at5B093A:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2B9F);  // LIBCRT_unmatched_00bf6713
at5B093F:
    ecx = memory<u32>(esi + 0xEC);
    fpu.push(1.0);
    ecx = memory<u32>(ecx + 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2BBB);
at5B095B:
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2BC6);
    if (u8(eax) == 0) goto at5B09C1;
    ecx = memory<u32>(esi + 0xDC);
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = esi + 0xD8;
    if (zero) goto at5B0987;
    eax = memory<u32>(edi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax == 4) goto at5B09C1;
at5B0987:
    ebx = memory<u32>(esp + 0x24);
    ebp = 4;
at5B0990:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2BFD);  // GuiWidget_CloneSubtree
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x34) = eax;
    if (zero) goto at5B09BC;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2C10);
    ecx = esp + 0x34;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_43DCA0, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2C1C);
at5B09BC:
    ebp -= 1;
    if (ebp != 0) goto at5B0990;
at5B09C1:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B09DB;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 7) goto at5B09E0;
at5B09DB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2C40);  // LIBCRT_unmatched_00bf6713
at5B09E0:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 0x1C) != 0) goto at5B0AC0;
    if (ecx == 0) goto at5B0A04;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 7) goto at5B0A09;
at5B0A04:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2C69);  // LIBCRT_unmatched_00bf6713
at5B0A09:
    edi = memory<u32>(esi + 0xEC);
    ebx = memory<u32>(esp + 0x24);
    ecx = memory<u32>(ebx + 0xB4);
    push(c, 0);
    edi += 0x1Cu;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2C83);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0A3F;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 7) goto at5B0A44;
at5B0A3F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2CA4);  // LIBCRT_unmatched_00bf6713
at5B0A44:
    edx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(edx + 0x1C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2CB6);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0A70;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 6) goto at5B0A75;
at5B0A70:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2CD5);  // LIBCRT_unmatched_00bf6713
at5B0A75:
    edi = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ebx + 0xC0);
    push(c, 0);
    edi += 0x18u;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2CEB);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0AA7;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 6) goto at5B0AAC;
at5B0AA7:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2D0C);  // LIBCRT_unmatched_00bf6713
at5B0AAC:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x18);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2D1E);
    goto at5B0AC4;
at5B0AC0:
    ebx = memory<u32>(esp + 0x24);
at5B0AC4:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0ADE;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 8) goto at5B0AE3;
at5B0ADE:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2D43);  // LIBCRT_unmatched_00bf6713
at5B0AE3:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 0x20) != 0) goto at5B0B51;
    if (ecx == 0) goto at5B0B03;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 8) goto at5B0B08;
at5B0B03:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2D68);  // LIBCRT_unmatched_00bf6713
at5B0B08:
    edi = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ebx + 0xB8);
    push(c, 0);
    edi += 0x20u;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2D7E);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0B3A;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 8) goto at5B0B3F;
at5B0B3A:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2D9F);  // LIBCRT_unmatched_00bf6713
at5B0B3F:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x20);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2DB1);
at5B0B51:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0B6B;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 9) goto at5B0B70;
at5B0B6B:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2DD0);  // LIBCRT_unmatched_00bf6713
at5B0B70:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 0x24) != 0) goto at5B0BDE;
    if (ecx == 0) goto at5B0B90;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 9) goto at5B0B95;
at5B0B90:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2DF5);  // LIBCRT_unmatched_00bf6713
at5B0B95:
    edi = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ebx + 0xBC);
    push(c, 0);
    edi += 0x24u;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2E0B);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0BC7;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 9) goto at5B0BCC;
at5B0BC7:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2E2C);  // LIBCRT_unmatched_00bf6713
at5B0BCC:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x24);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2E3E);
at5B0BDE:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0BF8;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B0BFD;
at5B0BF8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2E5D);  // LIBCRT_unmatched_00bf6713
at5B0BFD:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 0x28) != 0) goto at5B0CB7;
    if (ecx == 0) goto at5B0C21;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B0C26;
at5B0C21:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2E86);  // LIBCRT_unmatched_00bf6713
at5B0C26:
    edi = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ebx + 0xD0);
    push(c, 0);
    edi += 0x28u;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2E9C);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0C58;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B0C5D;
at5B0C58:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2EBD);  // LIBCRT_unmatched_00bf6713
at5B0C5D:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x28);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2ECF);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0C89;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B0C8E;
at5B0C89:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2EEE);  // LIBCRT_unmatched_00bf6713
at5B0C8E:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x28);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x0.u[0];
    memory<u32>(esp + 0x2C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x30);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2F17);
at5B0CB7:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0CD1;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 4) goto at5B0CD6;
at5B0CD1:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2F36);  // LIBCRT_unmatched_00bf6713
at5B0CD6:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 0x10) != 0) goto at5B0EE1;
    if (ecx == 0) goto at5B0CFA;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 4) goto at5B0CFF;
at5B0CFA:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2F5F);  // LIBCRT_unmatched_00bf6713
at5B0CFF:
    edi = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ebx + 0xC4);
    push(c, 0);
    edi += 0x10u;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2F75);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0D31;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 4) goto at5B0D36;
at5B0D31:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2F96);  // LIBCRT_unmatched_00bf6713
at5B0D36:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x10);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2FA8);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0D62;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 4) goto at5B0D67;
at5B0D62:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2FC7);  // LIBCRT_unmatched_00bf6713
at5B0D67:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x10);
    x0 = {};
    memory<u32>(esp + 0x28) = x0.u[0];
    memory<u32>(esp + 0x2C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x30);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x2FEB);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0DA5;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B0DAA;
at5B0DA5:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x300A);  // LIBCRT_unmatched_00bf6713
at5B0DAA:
    edi = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ebx + 0xC8);
    push(c, 0);
    edi += 0xCu;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3020);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0DDC;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B0DE1;
at5B0DDC:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3041);  // LIBCRT_unmatched_00bf6713
at5B0DE1:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0xC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3053);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0E0D;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B0E12;
at5B0E0D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3072);  // LIBCRT_unmatched_00bf6713
at5B0E12:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0xC);
    x0 = {};
    memory<u32>(esp + 0x28) = x0.u[0];
    memory<u32>(esp + 0x2C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x30);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3096);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0E50;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 5) goto at5B0E55;
at5B0E50:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x30B5);  // LIBCRT_unmatched_00bf6713
at5B0E55:
    edi = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ebx + 0xCC);
    push(c, 0);
    edi += 0x14u;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x30CB);  // GuiWidget_CloneSubtree
    memory<u32>(edi) = eax;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0E87;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 5) goto at5B0E8C;
at5B0E87:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x30EC);  // LIBCRT_unmatched_00bf6713
at5B0E8C:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x14);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x30FE);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0EB8;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 5) goto at5B0EBD;
at5B0EB8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x311D);  // LIBCRT_unmatched_00bf6713
at5B0EBD:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x14);
    x0 = {};
    memory<u32>(esp + 0x28) = x0.u[0];
    memory<u32>(esp + 0x2C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x30);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3141);
at5B0EE1:
    memory<u32>(esi + 0x118) = 4;
    goto at5B2573;
at5B0EF0:
    if (eax != 4) goto at5B2520;
    eax = memory<u32>(esi + 0xEC);
    if (eax == 0) goto at5B0F10;
    ecx = memory<u32>(esi + 0xF0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B0F15;
at5B0F10:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3175);  // LIBCRT_unmatched_00bf6713
at5B0F15:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax);
    edx = esp + 0x68;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3187);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x68));
    { const u8 left = memory<u8>(esi + 0x28), right = 0, result = u8(left - right); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B28));
    memory<float>(esp + 0x68) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B20));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    memory<float>(esp + 0x70) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    if (zero) goto at5B0F63;
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    goto at5B0F69;
at5B0F63:
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC0));
at5B0F69:
    push(c, 0);
    memory<float>(esp + 0x44) = float(fpu.pop());
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_UpdateSizeAndVisibility, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x31D6);  // HudMapIcon_UpdateSizeAndVisibility
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xFC) = x0.u[0];
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B0FA0;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5B0FA5;
at5B0FA0:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3205);  // LIBCRT_unmatched_00bf6713
at5B0FA5:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 4) == 0) goto at5B10B5;
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B18));
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B10));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x58) = float(fpu.pop());
    if (zero) goto at5B1001;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5B1006;
at5B1001:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3266);  // LIBCRT_unmatched_00bf6713
at5B1006:
    edx = memory<u32>(esi + 0xEC);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = memory<u32>(edx + 4);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3279);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B1033;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5B1038;
at5B1033:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3298);  // LIBCRT_unmatched_00bf6713
at5B1038:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 4);
    eax = memory<u8>(esi + 0x2A);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x32AD);
    if (memory<u8>(esp + 0x93) == 0) goto at5B10B5;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x1Cu);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x32C2);
    if (u8(eax) != 0) goto at5B106B;
    if (memory<u8>(esi + 0x29) == u8(eax)) goto at5B1078;
at5B106B:
    edx = 0;
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::iconOfUnit, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x32D4);  // Unit_GetHudIconIndex
    edi = eax;
    goto at5B107A;
at5B1078:
    edi = 0;
at5B107A:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B1094;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5B1099;
at5B1094:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x32F9);  // LIBCRT_unmatched_00bf6713
at5B1099:
    eax = memory<u32>(esi + 0xEC);
    fpu.push(1.0);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3315);
at5B10B5:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B10CF;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B10D4;
at5B10CF:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3334);  // LIBCRT_unmatched_00bf6713
at5B10D4:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 8) == 0) goto at5B1203;
    if (memory<u8>(esi + 0x29) != 0) goto at5B112A;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x1Cu);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3355);
    if (u8(eax) != 0) goto at5B112A;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B1113;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B1118;
at5B1113:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3378);  // LIBCRT_unmatched_00bf6713
at5B1118:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 8);
    push(c, 1);
    push(c, game::exe::vtable::UnknownText);  // "globals.unknown"
    goto at5B1160;
at5B112A:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B1144;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B1149;
at5B1144:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x33A9);  // LIBCRT_unmatched_00bf6713
at5B1149:
    edx = memory<u32>(ebx);
    edi = memory<u32>(esi + 0xEC);
    eax = memory<u32>(edx + 0x14);
    push(c, 1);
    ecx = ebx;
    edi += 8;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x33BD);
    ecx = memory<u32>(edi);
    push(c, eax);
at5B1160:
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x33C5);  // GuiText_SetLocalisedCString
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEB690));
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x34) = float(fpu.pop());
    memory<u32>(esp + 0x5C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CED0E0));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x58) = float(fpu.pop());
    if (zero) goto at5B11B7;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B11BC;
at5B11B7:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x341C);  // LIBCRT_unmatched_00bf6713
at5B11BC:
    edx = memory<u32>(esi + 0xEC);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = memory<u32>(edx + 8);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x342F);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B11E9;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B11EE;
at5B11E9:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x344E);  // LIBCRT_unmatched_00bf6713
at5B11EE:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 8);
    eax = memory<u8>(esi + 0x2A);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3463);
at5B1203:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B121D;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 4) goto at5B1222;
at5B121D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3482);  // LIBCRT_unmatched_00bf6713
at5B1222:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 0x10) == 0) goto at5B1810;
    if (ecx == 0) goto at5B1246;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B124B;
at5B1246:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x34AB);  // LIBCRT_unmatched_00bf6713
at5B124B:
    ecx = memory<u32>(esi + 0xEC);
    if (memory<u32>(ecx + 0xC) == 0) goto at5B1810;
    if (ecx == 0) goto at5B126F;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 5) goto at5B1274;
at5B126F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x34D4);  // LIBCRT_unmatched_00bf6713
at5B1274:
    eax = memory<u32>(esi + 0xEC);
    if (memory<u32>(eax + 0x14) == 0) goto at5B1810;
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == 0) goto at5B1810;
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0xC4);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3501);
    edi = eax;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0xC4);
    ecx = esp + 0xA0;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3517);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    ecx = esp + 0x54;
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3554);  // Vector3_LengthFloatThreshold
    setLow(ecx, memory<u8>(game::exe::var::script::miles));
    memory<float>(esp + 0x10) = float(fpu.pop());
    if (u8(ecx) == 0) goto at5B130A;
    fpu.push(memory<double>(game::exe::var::text::fffff_g) * (::scale_fire::settings().shownMetresPerKm / 1000.0));   // ours [scale_fire]: 1 km shown = 500 m (writeDistance)
    goto at5B1310;
at5B130A:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220) * (::scale_fire::settings().shownMetresPerKm / 1000.0));
at5B1310:
    fpu[0] = fpu.div(memory<float>(esp + 0x10), fpu[0]);
    eax = 0x66666667u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    ebp = truncated(memory<float>(esp + 0x10));
    { const int64_t product = int64_t(s32(eax)) * s32(ebp); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
    memory<u32>(esp + 0x34) = ebp;
    eax = edi + edi * 4;
    fpu[0] = fpu.sub(fpu[0], memory<s32>(esp + 0x34));
    eax += eax;
    ebp -= eax;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B1353;
    ebp += 1;
at5B1353:
    if (ebp != 0xAu) goto at5B135D;
    edi += 1;
    ebp = 0;
at5B135D:
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    eax = game::exe::var::text::globals_mile;  // " |globals.mile|. "
    if (!zero) goto at5B136B;
    eax = game::exe::var::text::globals_kilometer;  // " |globals.kilometer|. "
at5B136B:
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x35D5);  // NativeString_Assign
    push(c, game::exe::var::strings::dot);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x1A4) = 2;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x35EE);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x1A4) = u8(3);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3600);  // NativeString_FromInt
    ebp = eax;
    push(c, edi);
    ecx = esp + 0xC0;
    memory<u8>(esp + 0x1A4) = u8(4);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3617);  // NativeString_FromInt
    push(c, eax);
    edx = game::exe::var::rdata::rdata_CF0AD8;
    ecx = esp + 0xB4;
    memory<u8>(esp + 0x1A4) = u8(5);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3631);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x34;
    push(c, ecx);
    edx = esp + 0x98;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x1A8) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x364D);  // NativeString_Concat
    push(c, ebp);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x1A8) = u8(7);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3662);  // NativeString_Concat
    edx = esp + 0x4C;
    push(c, edx);
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x1A8) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x367B);  // NativeString_Concat
    eax = memory<u32>(esp + 0x2C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x1A0) = u8(0xAu);
    if (zero) goto at5B1442;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x369B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x36A2);  // SizedStoragePool_ReturnBlock
at5B1442:
    ecx = memory<u32>(esp + 0x98);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1A0) = u8(0xBu);
    if (zero) goto at5B146F;
    eax = memory<u32>(esp + 0x94);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x36C8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x36CF);  // SizedStoragePool_ReturnBlock
at5B146F:
    ecx = memory<u32>(esp + 0xB4);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1A0) = u8(0xCu);
    if (zero) goto at5B149C;
    eax = memory<u32>(esp + 0xB0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x36F5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x36FC);  // SizedStoragePool_ReturnBlock
at5B149C:
    ecx = memory<u32>(esp + 0xC0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1A0) = u8(0xDu);
    if (zero) goto at5B14C9;
    eax = memory<u32>(esp + 0xBC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3722);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3729);  // SizedStoragePool_ReturnBlock
at5B14C9:
    ecx = memory<u32>(esp + 0x48);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1A0) = u8(0xEu);
    if (zero) goto at5B14F0;
    eax = memory<u32>(esp + 0x44);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3749);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3750);  // SizedStoragePool_ReturnBlock
at5B14F0:
    ecx = memory<u32>(esp + 0x38);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1A0) = u8(0xFu);
    if (zero) goto at5B1517;
    eax = memory<u32>(esp + 0x34);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3770);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3777);  // SizedStoragePool_ReturnBlock
at5B1517:
    ecx = memory<u32>(esp + 0x50);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1A0) = u8(0x10u);
    if (zero) goto at5B153E;
    eax = memory<u32>(esp + 0x4C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3797);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x379E);  // SizedStoragePool_ReturnBlock
at5B153E:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B1558;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 4) goto at5B155D;
at5B1558:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x37BD);  // LIBCRT_unmatched_00bf6713
at5B155D:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x10);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x37D2);  // GuiText_SetLocalisedSource
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B158C;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 4) goto at5B1591;
at5B158C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x37F1);  // LIBCRT_unmatched_00bf6713
at5B1591:
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    edx = memory<u32>(ecx + 0x10);
    fpu.push(memory<float>(edx + 0x114));
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0AD0));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x58) = float(fpu.pop());
    if (zero) goto at5B15F6;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B15FB;
at5B15F6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x385B);  // LIBCRT_unmatched_00bf6713
at5B15FB:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0xC);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x386E);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B1628;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B162D;
at5B1628:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x388D);  // LIBCRT_unmatched_00bf6713
at5B162D:
    edx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(edx + 0xC);
    edx = memory<u8>(esi + 0x2A);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x38A2);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B165C;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B1661;
at5B165C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x38C1);  // LIBCRT_unmatched_00bf6713
at5B1661:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x38D2);  // GuiWidget_GetSize
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0AC8));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x58) = float(fpu.pop());
    if (zero) goto at5B16C6;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 4) goto at5B16CB;
at5B16C6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x392B);  // LIBCRT_unmatched_00bf6713
at5B16CB:
    edx = memory<u32>(esi + 0xEC);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = memory<u32>(edx + 0x10);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x393E);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B16F8;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 4) goto at5B16FD;
at5B16F8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x395D);  // LIBCRT_unmatched_00bf6713
at5B16FD:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x10);
    eax = memory<u8>(esi + 0x2A);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3972);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B172C;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B1731;
at5B172C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3991);  // LIBCRT_unmatched_00bf6713
at5B1731:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x39A2);  // GuiWidget_GetSize
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    memory<u32>(esp + 0x5C) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0AD0));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    memory<float>(esp + 0x58) = float(fpu.pop());
    if (zero) goto at5B179A;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 5) goto at5B179F;
at5B179A:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x39FF);  // LIBCRT_unmatched_00bf6713
at5B179F:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x14);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3A12);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B17CC;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 5) goto at5B17D1;
at5B17CC:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3A31);  // LIBCRT_unmatched_00bf6713
at5B17D1:
    edx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(edx + 0x14);
    edx = memory<u8>(esi + 0x2A);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3A46);
    eax = memory<u32>(esp + 0x1C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x1A0) = 0xFFFFFFFFu;
    if (zero) goto at5B1810;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3A69);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3A70);  // SizedStoragePool_ReturnBlock
at5B1810:
    ecx = memory<u32>(esi + 0xDC);
    if (ecx == 0) goto at5B1AE4;
    eax = memory<u32>(esi + 0xE0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax != 4) goto at5B1AE4;
    memory<u8>(esi + 0x2C) = u8(0);
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    ecx = ebx;
    memory<u8>(esp + 0x1A) = u8(0);
    memory<u8>(esp + 0x1B) = u8(0);
    memory<u8>(esp + 0x19) = u8(0);
    memory<u8>(esp + 0x18) = u8(0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3AB5);
    if (u8(eax) == 0) goto at5B18A6;
    ecx = esp + 0x14;
    push(c, ecx);
    edx = esp + 0x19;
    push(c, edx);
    eax = esp + 0x1F;
    push(c, eax);
    ecx = esp + 0x22;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_QueryUnitStatusFlags, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3AD4);  // HudMapIcon_QueryUnitStatusFlags
    if (memory<u8>(esp + 0x16) != 0) goto at5B1890;
    if (memory<u8>(esp + 0x17) != 0) goto at5B1890;
    if (memory<u8>(esp + 0x15) != 0) goto at5B1890;
    if (memory<u8>(esp + 0x14) == 0) goto at5B18A6;
at5B1890:
    fpu.push(memory<float>(esi + 0xFC));
    memory<u8>(esi + 0x2C) = u8(1);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A378));
    memory<float>(esi + 0xFC) = float(fpu.pop());
at5B18A6:
    edi = 0;
    memory<u32>(esp + 0x10) = edi;
    esp = esp;
at5B18B0:
    if (memory<u8>(esi + 0x2A) == 0) goto at5B18C0;
    if (memory<u8>(esi + 0x2C) == 0) goto at5B18C0;
    setLow(ebx, 1);
    goto at5B18C2;
at5B18C0:
    setLow(ebx, 0);
at5B18C2:
    ecx = memory<u32>(esi + 0xDC);
    if (ecx == 0) goto at5B18DB;
    eax = memory<u32>(esi + 0xE0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5B18E0;
at5B18DB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3B40);  // LIBCRT_unmatched_00bf6713
at5B18E0:
    edx = memory<u32>(esi + 0xDC);
    ecx = memory<u32>(edx + edi * 4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3B51);
    if (edi > 3) goto at5B1A4E;
    switch (edi) {
    case 0: goto at5B1901;
    case 1: goto at5B194C;
    case 2: goto at5B1987;
    case 3: goto at5B19C2;
    case 4: goto at5B230F;
    case 5: goto at5B2365;
    case 6: goto at5B23C8;
    case 7: goto at5B241F;
    default: x32::trap(c, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3B5A); return;
    }
at5B1901:
    eax = memory<u32>(esi + 0xDC);
    if (eax == 0) goto at5B1918;
    ecx = memory<u32>(esi + 0xE0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B191D;
at5B1918:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3B7D);  // LIBCRT_unmatched_00bf6713
at5B191D:
    edx = memory<u32>(esi + 0xDC);
    fpu.push(1.0);
    ecx = memory<u32>(edx + edi * 4);
    setLow(edx, memory<u8>(esp + 0x16));
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x88);
    { const u8 old = u8(edx), result = u8(0 - old); setLow(edx, result); carry = old != 0; }
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    edx = carry ? 0xFFFFFFFFu : 0;
    edx &= 0xFFFFFFFBu;
    edx += 5;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3BA7);
    goto at5B1A4E;
at5B194C:
    ecx = memory<u32>(esi + 0xDC);
    if (ecx == 0) goto at5B1966;
    eax = memory<u32>(esi + 0xE0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 1) goto at5B196B;
at5B1966:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3BCB);  // LIBCRT_unmatched_00bf6713
at5B196B:
    setLow(eax, memory<u8>(esp + 0x17));
    ecx = memory<u32>(esi + 0xDC);
    ecx = memory<u32>(ecx + edi * 4);
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFFFBu;
    eax += 6;
    goto at5B1A3B;
at5B1987:
    ecx = memory<u32>(esi + 0xDC);
    if (ecx == 0) goto at5B19A1;
    eax = memory<u32>(esi + 0xE0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 2) goto at5B19A6;
at5B19A1:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3C06);  // LIBCRT_unmatched_00bf6713
at5B19A6:
    eax = memory<u32>(esi + 0xDC);
    ecx = memory<u32>(eax + edi * 4);
    setLow(eax, memory<u8>(esp + 0x15));
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFFFBu;
    eax += 7;
    goto at5B1A3B;
at5B19C2:
    ecx = memory<u32>(esp + 0x64);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 8);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3C2F);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0xDC);
    if (zero) goto at5B1A0B;
    if (ecx == 0) goto at5B19ED;
    eax = memory<u32>(esi + 0xE0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B19F2;
at5B19ED:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3C52);  // LIBCRT_unmatched_00bf6713
at5B19F2:
    eax = memory<u32>(esi + 0xDC);
    ecx = memory<u32>(eax + edi * 4);
    setLow(eax, memory<u8>(esp + 0x14));
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFFFBu;
    eax += 9;
    goto at5B1A3B;
at5B1A0B:
    if (ecx == 0) goto at5B1A1F;
    eax = memory<u32>(esi + 0xE0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 3) goto at5B1A24;
at5B1A1F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3C84);  // LIBCRT_unmatched_00bf6713
at5B1A24:
    eax = memory<u32>(esi + 0xDC);
    ecx = memory<u32>(eax + edi * 4);
    setLow(eax, memory<u8>(esp + 0x14));
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xFFFFFFFBu;
    eax += 8;
at5B1A3B:
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3CAE);
at5B1A4E:
    eax = memory<u32>(esi + 0xDC);
    if (eax == 0) goto at5B1A65;
    ecx = memory<u32>(esi + 0xE0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B1A6A;
at5B1A65:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3CCA);  // LIBCRT_unmatched_00bf6713
at5B1A6A:
    eax = memory<u32>(esi + 0xDC);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3CD7);  // GuiWidget_GetSize
    fpu.push(memory<s32>(esp + 0x10));
    ecx = memory<u32>(esi + 0xDC);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x5C) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x68));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0AC0));
    memory<float>(esp + 0x58) = float(fpu.pop());
    if (zero) goto at5B1AB8;
    eax = memory<u32>(esi + 0xE0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5B1ABD;
at5B1AB8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3D1D);  // LIBCRT_unmatched_00bf6713
at5B1ABD:
    eax = memory<u32>(esi + 0xDC);
    ecx = memory<u32>(eax + edi * 4);
    edx = esp + 0x54;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3D30);  // GuiWidget_SetResolvedPosition
    edi += 1;
    { const u32 left = edi, right = 4, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x10) = edi;
    if (less) goto at5B18B0;
    ebx = memory<u32>(esp + 0x64);
at5B1AE4:
    fpu.push(memory<float>(esi + 0xF8));
    edi = memory<u32>(esp + 0x24);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B30));
    ecx = memory<u32>(edi + 0xA8);
    memory<double>(esp + 0x28) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3D63);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    fpu[0] = fpu.div(memory<double>(esp + 0x28), fpu[0]);
    eax = truncated(fpu.pop());  // to a whole number
    { const u8 left = memory<u8>(esi + 0x29), right = 0, result = u8(left - right); zero = result == 0; }
    ebp = eax;
    memory<u32>(esp + 0x34) = ebp;
    if (zero) goto at5B1B32;
    ecx = memory<u32>(edi + 0xA8);
    push(c, 0);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_RefreshPowerUpIcons, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3D90);  // HudMapIcon_RefreshPowerUpIcons
    goto at5B1B34;
at5B1B32:
    eax = 0;
at5B1B34:
    memory<u32>(esi + 0x38) = eax;
    fpu.push(memory<float>(esi + 0xF8));
    eax = eax + ebp - 1;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B30));
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    memory<double>(esp + 0x28) = fpu.pop();
    ecx = memory<u32>(edi + 0xA8);
    memory<u32>(esp + 0x10) = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3DBD);  // GuiWidget_GetSize
    fpu.push(memory<s32>(esp + 0x34));
    { const u32 left = memory<u32>(esi + 0x38), right = 0, result = u32(left - right); zero = result == 0; }
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEC380));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    fpu.push(memory<float>(esp + 0x34));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<double>(esp + 0x28));
    fpu[3] = fpu.sub(fpu[0], fpu[3]); fpu.drop();
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x4C) = float(fpu.pop());
    if (zero) goto at5B1CD8;
    fpu.push(memory<s32>(esp + 0x10));
    edi = 0;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B30));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A328));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0xFC));
    memory<float>(esi + 0xFC) = float(fpu.pop());
at5B1BAD:
    ecx = memory<u32>(esi + 0xCC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x44) = edi;
    if (zero) goto at5B1CD8;
    eax = memory<u32>(esi + 0xD0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at5B1CD8;
    eax = edi;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ebp); eax = u32(number / by); edx = u32(number % by); }
    eax += 1;
    { const u8 left = memory<u8>(esi + 0x2C), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x34) = eax;
    fpu.push(memory<s32>(esp + 0x34));
    memory<u32>(esp + 0x20) = edx;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B30));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0AB8));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEF1B8));
    memory<float>(esp + 0x34) = float(fpu.pop());
    if (zero) goto at5B1C18;
    edx = memory<u32>(esp + 0x24);
    ecx = memory<u32>(edx + 0xB0);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3E71);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    goto at5B1C1B;
at5B1C18:
    x0 = {};
at5B1C1B:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u32>(eax + 0xA8);
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3E90);  // GuiWidget_GetSize
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    ecx = memory<u32>(esi + 0xCC);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.mul(fpu[0], memory<s32>(esp + 0x20));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x68));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<s32>(esp + 0x44));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC8F8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    if (zero) goto at5B1C85;
    eax = memory<u32>(esi + 0xD0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5B1C8A;
at5B1C85:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3EEA);  // LIBCRT_unmatched_00bf6713
at5B1C8A:
    edx = memory<u32>(esi + 0xCC);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = memory<u32>(edx + edi * 4);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3EFD);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xCC);
    if (ecx == 0) goto at5B1CB6;
    eax = memory<u32>(esi + 0xD0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at5B1CBB;
at5B1CB6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3F1B);  // LIBCRT_unmatched_00bf6713
at5B1CBB:
    eax = memory<u32>(esi + 0xCC);
    ecx = memory<u32>(eax + edi * 4);
    eax = memory<u8>(esi + 0x2A);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3F30);
    edi += 1;
    goto at5B1BAD;
at5B1CD8:
    eax = memory<u32>(ebx);
    x0 = {};
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x1Cu);
    ecx = ebx;
    memory<u32>(esp + 0x24) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3F4C);
    if (u8(eax) == 0) goto at5B1D59;
    ecx = ebx;
    enter(c, esp, game::exe::fn::commandBuilding::captureRingFill, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3F57);  // CommandBuilding_CaptureRingFill
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B1D0F;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    goto at5B1D1D;
at5B1D0F:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x18);
at5B1D1D:
    ecx = ebx;
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, game::exe::fn::commandBuilding::captureRingFill, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3F8A);  // CommandBuilding_CaptureRingFill
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B1D38;
    edi = 0;
    goto at5B1D5D;
at5B1D38:
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at5B1D52;
    edi = 1;
    goto at5B1D5D;
at5B1D52:
    edi = 2;
    goto at5B1D5D;
at5B1D59:
    edi = memory<u32>(esp + 0x34);
at5B1D5D:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B1D77;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 7) goto at5B1D7C;
at5B1D77:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x3FDC);  // LIBCRT_unmatched_00bf6713
at5B1D7C:
    eax = memory<u32>(esi + 0xEC);
    if (memory<u32>(eax + 0x1C) == 0) goto at5B2268;
    if (memory<u8>(esi + 0x29) == 0) goto at5B2268;
    { const u8 left = memory<u8>(esi + 0x2C), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esi + 0xFC));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC0));
    memory<float>(esi + 0xFC) = float(fpu.pop());
    if (zero) goto at5B1DC4;
    ecx = memory<u32>(esp + 0x24);
    ecx = memory<u32>(ecx + 0xB0);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x401D);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    goto at5B1DC7;
at5B1DC4:
    x0 = {};
at5B1DC7:
    { const u32 left = memory<u32>(esi + 0x38), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0AB0));
    memory<float>(esp + 0x34) = float(fpu.pop());
    if (zero) goto at5B1DFB;
    fpu.push(memory<s32>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B30));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEF1B8));
    fpu.push(0.0);
    goto at5B1E01;
at5B1DFB:
    fpu.push(0.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    std::swap(fpu[0], fpu[1]);
at5B1E01:
    fpu.push(memory<float>(esp + 0x34));
    { const u32 bits = memory<u32>(esp + 0x68); x0 = {}; x0.u[0] = bits; }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    std::swap(fpu[0], fpu[1]);
    memory<u32>(esp + 0x94) = x0.u[0];
    memory<float>(esp + 0x34) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x34));
    memory<u32>(esp + 0x9C) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x98) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x98));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    if (zero) goto at5B1E77;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 6) goto at5B1E7C;
at5B1E77:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x40DC);  // LIBCRT_unmatched_00bf6713
at5B1E7C:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x18);
    edx = esp + 0x54;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x40EF);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B1EA9;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 6) goto at5B1EAE;
at5B1EA9:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x410E);  // LIBCRT_unmatched_00bf6713
at5B1EAE:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x18);
    eax = memory<u8>(esi + 0x2A);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4123);
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    ecx = memory<u32>(esi + 0xEC);
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at5B2060;
    if (ecx == 0) goto at5B1EF4;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 7) goto at5B1EF9;
at5B1EF4:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4159);  // LIBCRT_unmatched_00bf6713
at5B1EF9:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x1C);
    eax = esp + 0x94;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x416F);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esp + 0x24);
    push(c, ebx);
    enter(c, esp, game::exe::fn::hud::BSP_Unit_GetHudHealth, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4179);  // Unit_GetHudHealth
    memory<float>(esp + 0x28) = float(fpu.pop());
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    if (zero) goto at5B1F45;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 7) goto at5B1F4A;
at5B1F45:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x41AA);  // LIBCRT_unmatched_00bf6713
at5B1F4A:
    edx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(edx + 0x1C);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x48);
    edx = esp + 0x28;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x41BF);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::other::BSP_Unit_HealthColour, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x41D1);  // Unit_HealthColour
    ecx = memory<u32>(eax);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x54) = ecx;
    edx = memory<u32>(eax + 4);
    memory<u32>(esp + 0x58) = edx;
    ecx = memory<u32>(eax + 8);
    memory<u32>(esp + 0x5C) = ecx;
    edx = memory<u32>(eax + 0xC);
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x60) = edx;
    memory<u32>(esp + 0x60) = x0.u[0];
    if (zero) goto at5B1FB4;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 7) goto at5B1FB9;
at5B1FB4:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4219);  // LIBCRT_unmatched_00bf6713
at5B1FB9:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x1C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x50);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x422E);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B1FE8;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 7) goto at5B1FED;
at5B1FE8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x424D);  // LIBCRT_unmatched_00bf6713
at5B1FED:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x1C);
    eax = memory<u8>(esi + 0x2A);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4262);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B201C;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 9) goto at5B2021;
at5B201C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4281);  // LIBCRT_unmatched_00bf6713
at5B2021:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x24);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4293);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B204D;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 8) goto at5B2052;
at5B204D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x42B2);  // LIBCRT_unmatched_00bf6713
at5B2052:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x20);
    goto at5B225F;
at5B2060:
    if (ecx == 0) goto at5B2074;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 7) goto at5B2079;
at5B2074:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x42D9);  // LIBCRT_unmatched_00bf6713
at5B2079:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x1C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x42EB);
    if (edi != 0) goto at5B2177;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B20AD;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 9) goto at5B20B2;
at5B20AD:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4312);  // LIBCRT_unmatched_00bf6713
at5B20B2:
    edx = memory<u32>(esi + 0xEC);
    ecx = esp + 0x94;
    push(c, ecx);
    ecx = memory<u32>(edx + 0x24);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4328);  // GuiWidget_SetResolvedPosition
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    if (zero) goto at5B20FC;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 9) goto at5B2101;
at5B20FC:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4361);  // LIBCRT_unmatched_00bf6713
at5B2101:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x24);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x48);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4376);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B2130;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 9) goto at5B2135;
at5B2130:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4395);  // LIBCRT_unmatched_00bf6713
at5B2135:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x24);
    eax = memory<u8>(esi + 0x2A);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x43AA);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B2164;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 8) goto at5B2169;
at5B2164:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x43C9);  // LIBCRT_unmatched_00bf6713
at5B2169:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x20);
    goto at5B225F;
at5B2177:
    if (edi != 1) goto at5B2268;
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B219A;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 8) goto at5B219F;
at5B219A:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x43FF);  // LIBCRT_unmatched_00bf6713
at5B219F:
    edx = memory<u32>(esi + 0xEC);
    ecx = esp + 0x94;
    push(c, ecx);
    ecx = memory<u32>(edx + 0x20);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4415);  // GuiWidget_SetResolvedPosition
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x2C) = x0.u[0];
    if (zero) goto at5B21E9;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 8) goto at5B21EE;
at5B21E9:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x444E);  // LIBCRT_unmatched_00bf6713
at5B21EE:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x20);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x48);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4463);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B221D;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 8) goto at5B2222;
at5B221D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4482);  // LIBCRT_unmatched_00bf6713
at5B2222:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x20);
    eax = memory<u8>(esi + 0x2A);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4497);
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B2251;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 9) goto at5B2256;
at5B2251:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x44B6);  // LIBCRT_unmatched_00bf6713
at5B2256:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x24);
at5B225F:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x44C8);
at5B2268:
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B2282;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B2287;
at5B2282:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x44E7);  // LIBCRT_unmatched_00bf6713
at5B2287:
    eax = memory<u32>(esi + 0xEC);
    if (memory<u32>(eax + 0x28) == 0) goto at5B2573;
    if (eax == 0) goto at5B22A8;
    ecx = memory<u32>(esi + 0xF0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B22AD;
at5B22A8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x450D);  // LIBCRT_unmatched_00bf6713
at5B22AD:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x451A);  // GuiWidget_GetSize
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B28));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0x120);
    memory<float>(esp + 0x28) = float(fpu.pop());
    { const u32 left = eax, right = 3, result = u32(left - right); carry = left < right; zero = result == 0; }
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B20));
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    fpu.push(0.0);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    if (!carry && !zero) goto at5B248E;
    switch (eax) {
    case 0: goto at5B230F;
    case 1: goto at5B2365;
    case 2: goto at5B23C8;
    case 3: goto at5B241F;
    default: x32::trap(c, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4568); return;
    }
at5B230F:
    fpu.push(memory<float>(esp + 0x28));
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esp + 0x30), fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    if (zero) goto at5B2345;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B234A;
at5B2345:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x45AA);  // LIBCRT_unmatched_00bf6713
at5B234A:
    edx = memory<u32>(esi + 0xEC);
    fpu.push(0.0);
    ecx = memory<u32>(edx + 0x28);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x45C0);
    goto at5B248C;
at5B2365:
    fpu.push(memory<float>(esp + 0x34));
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x80) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x80));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esp + 0x30), fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    if (zero) goto at5B23AF;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B23B4;
at5B23AF:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4614);  // LIBCRT_unmatched_00bf6713
at5B23B4:
    eax = memory<u32>(esi + 0xEC);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF0AAC));
    ecx = memory<u32>(eax + 0x28);
    goto at5B2481;
at5B23C8:
    fpu.push(memory<float>(esp + 0x38));
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x84) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x84));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esp + 0x30), fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    if (zero) goto at5B2412;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B2417;
at5B2412:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4677);  // LIBCRT_unmatched_00bf6713
at5B2417:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF0B40));
    goto at5B2478;
at5B241F:
    fpu.push(memory<float>(esp + 0x34));
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x30) = float(fpu.pop());
    if (zero) goto at5B246D;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B2472;
at5B246D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x46D2);  // LIBCRT_unmatched_00bf6713
at5B2472:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF0AA8));
at5B2478:
    ecx = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(ecx + 0x28);
at5B2481:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x44);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x46EC);
at5B248C:
    fpu.push(0.0);
at5B248E:
    fpu.push(memory<float>(esp + 0x28));
    ecx = memory<u32>(esi + 0xEC);
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esp + 0x80) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x84) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x88) = float(fpu.pop());
    if (zero) goto at5B24CF;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B24D4;
at5B24CF:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4734);  // LIBCRT_unmatched_00bf6713
at5B24D4:
    edx = memory<u32>(esi + 0xEC);
    ecx = esp + 0x80;
    push(c, ecx);
    ecx = memory<u32>(edx + 0x28);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x474A);  // GuiWidget_SetResolvedPosition
    ecx = memory<u32>(esi + 0xEC);
    if (ecx == 0) goto at5B2504;
    eax = memory<u32>(esi + 0xF0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax > 0xAu) goto at5B2509;
at5B2504:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x4769);  // LIBCRT_unmatched_00bf6713
at5B2509:
    eax = memory<u32>(esi + 0xEC);
    ecx = memory<u32>(eax + 0x28);
    eax = memory<u8>(esi + 0x2A);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x477E);
    goto at5B2573;
at5B2520:
    if (eax != 5) goto at5B2565;
    eax = memory<u32>(esi + 0xEC);
    if (eax == 0) goto at5B253C;
    ecx = memory<u32>(esi + 0xF0);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B2541;
at5B253C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x47A1);  // LIBCRT_unmatched_00bf6713
at5B2541:
    edx = memory<u32>(esi + 0xEC);
    if (memory<u32>(edx) == 0) goto at5B2559;
    push(c, 1);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_UpdateSizeAndVisibility, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x47B5);  // HudMapIcon_UpdateSizeAndVisibility
    if (u8(eax) == 0) goto at5B2573;
at5B2559:
    memory<u32>(esi + 0x118) = 6;
    goto at5B2573;
at5B2565:
    if (eax != 6) goto at5B2573;
    push(c, 0);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapIcon_ReleaseWidgets, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon + 0x47D3);  // HudMapIcon_ReleaseWidgets
at5B2573:
    esi = pop(c);
    ebx = pop(c);
at5B2575:
    ecx = memory<u32>(esp + 0x190);
    edi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x194u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon), "auto_menu", "HudMapScreen_UpdateUnitIcon", enter_5ADDA0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005ADDA0 = &::game::xmenu5adda0f::enter_5ADDA0; extern "C" void k3_005ADDA0(x32::Cpu& c) { k3a_005ADDA0(c); }   // K3 direct target (batch 6: adapter of this module)
