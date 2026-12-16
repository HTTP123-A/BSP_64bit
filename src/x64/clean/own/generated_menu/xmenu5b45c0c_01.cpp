// xmenu5b45c0c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5b45c0c_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5b45c0c {
namespace {
// 5B45C0
// to be polished: plain form, because: plain form asked for
void enter_5B45C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false, less = false;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    fpu.push(memory<float>(esp + 8));
    push(c, game::exe::fn::eh::BSP_HudMapScreen_Update);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x40u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    esi = ecx;
    enter(c, esp, game::exe::fn::models::BSP_HudMapScreen_AnimateZoom, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x2B);  // HudMapScreen_AnimateZoom
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x30);  // AwardTracker_GetSingleton
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x3C);  // AwardTracker_CopyActiveHintName
    eax = memory<u32>(eax);
    edi = 0;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esp + 0x34);
    setLow(ebx, (zero) ? 1 : 0);
    if (eax == edi) goto at5B4624;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x5D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x64);  // SizedStoragePool_ReturnBlock
at5B4624:
    if (u8(ebx) == 0) goto at5B4673;
    push(c, game::exe::var::text::MAPPERMANENT);  // "MAPPERMANENT"
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x76);  // NativeString_Assign
    push(c, edi);
    edx = esp + 0x34;
    push(c, edx);
    memory<u32>(esp + 0x60) = edi;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x85);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x8C);  // AwardTracker_TriggerHint
    ecx = memory<u32>(esp + 0x34);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x58) = 0xFFFFFFFFu;
    if (zero) goto at5B4673;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xAC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xB3);  // SizedStoragePool_ReturnBlock
at5B4673:
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == edi) goto at5B46DA;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x13C);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xC7);
    ecx = memory<u32>(eax + 0x1B0);
    if (ecx == 8) goto at5B46B8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::entity::isComputerPlayer, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xDA);  // PartySlot_IsAiHeld
    if (u8(eax) != 0) goto at5B46B8;
    ecx = memory<u32>(game::exe::var::playerObject);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x13C);
    push(c, edi);
    push(c, 2);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xF1);
    ecx = eax;
    enter(c, esp, game::exe::fn::message::sendRole, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xF8);  // UnitInstance_SendRoleTransfer
at5B46B8:
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == edi) goto at5B46DA;
    if (memory<u32>(esi + 0x610) == ecx) goto at5B46DA;
    if (memory<u8>(game::exe::var::data::data_E19515) != 0) goto at5B46DA;
    memory<u8>(game::exe::var::data::data_E19515) = u8(1);
at5B46DA:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x610) = ecx;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x634) == 0) goto at5B46FE;
    memory<u32>(esp + 0x28) = x0.u[0];
    goto at5B4716;
at5B46FE:
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x143);  // GuiManager_GetOrCreate
    { const u32 bits = memory<u32>(eax + 0x5C); x0 = {}; x0.u[0] = bits; }
    eax += 0x5Cu;
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
at5B4716:
    memory<u32>(esp + 0x2C) = x0.u[0];
    eax = esp + 0x28;
    fpu.push(memory<float>(eax));
    x0 = {};
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x54C));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::mapOriginY));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x550));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esi + 0x554) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esi + 0x558) = float(fpu.pop());
    { const u32 bits = memory<u32>(esi + 0x5AC); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x30) = x1.u[0];
    if (carry || zero) goto at5B4972;
    fpu.push(memory<float>(esp + 0x30));
    fpu.push(memory<float>(esp + 0x60));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); }
    if (carry) goto at5B481D;
    fpu[1] = fpu[0]; fpu.drop();
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
     fpu.drop();
    memory<u32>(esi + 0x5AC) = x0.u[0];
    fpu.push(memory<float>(esi + 0x5B0));
    memory<float>(esi + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5B4));
    memory<float>(esi + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5E8));
    memory<float>(esi + 0x54C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5EC));
    memory<float>(esi + 0x550) = float(fpu.pop());
    memory<u32>(esi + 0x5D4) = x1.u[0];
    fpu.push(memory<float>(esi + 0x5BC));
    x1.f[0] = float(s32(memory<u32>(esi + 0x2C)));
    memory<float>(esi + 0x5B8) = float(fpu.pop());
    memory<u32>(esi + 0x5D0) = x0.u[0];
    fpu.push(memory<float>(esi + 0x5E0));
    memory<u32>(esi + 0x5D8) = x1.u[0];
    memory<float>(esi + 0x5DC) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5C8));
    memory<float>(esi + 0x5C4) = float(fpu.pop());
    goto at5B4972;
at5B481D:
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x30));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5B0));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x34));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5B4));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5E8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x54C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5EC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x550));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x54C));
    memory<float>(esi + 0x54C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x550));
    memory<float>(esi + 0x550) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5B8));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5BC));
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x5B8) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5DC));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5E0));
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x5DC) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5C4));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5C8));
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x5C4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5D0));
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<float>(esi + 0x5D0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5D4));
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esi + 0x5D4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5D8));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<s32>(esi + 0x2C));
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x5D8) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esi + 0x5AC), fpu[0]);
    memory<float>(esi + 0x5AC) = float(fpu.pop());
at5B4972:
    { const u32 bits = memory<u32>(esi + 0x5AC); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at5B4989;
    { const u32 bits = memory<u32>(esi + 0x5B8); x1 = {}; x1.u[0] = bits; }
    goto at5B49AB;
at5B4989:
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x3CE);  // GlobalConfig_GetSingleton
    ecx = memory<u32>(esi + 0x2C);
    fpu.push(memory<float>(ecx * 4 + game::exe::var::data::data_F89AE4));
    x0 = {};
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x2BC));
    memory<float>(esp + 0x30) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x30); x1 = {}; x1.u[0] = bits; }
at5B49AB:
    memory<u32>(esi + 0x5C0) = x1.u[0];
    { const u32 bits = memory<u32>(esi + 0x5AC); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at5B49CA;
    { const u32 bits = memory<u32>(esi + 0x5C4); x2 = {}; x2.u[0] = bits; }
    goto at5B49D6;
at5B49CA:
    edx = memory<u32>(esi + 0x2C);
    { const u32 bits = memory<u32>(edx * 4 + game::exe::var::data::data_E0CF50); x2 = {}; x2.u[0] = bits; }
at5B49D6:
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esi + 0x5CC) = x2.u[0];
    if (carry || zero) goto at5B49ED;
    { const u32 bits = memory<u32>(esi + 0x5DC); x0 = {}; x0.u[0] = bits; }
    goto at5B49FE;
at5B49ED:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_ZoomScaleForMode, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x434);  // HudMapScreen_ZoomScaleForMode
    memory<float>(esp + 0x30) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
at5B49FE:
    memory<u32>(esi + 0x5E4) = x0.u[0];
    eax = memory<u32>(game::exe::var::view);
    eax = memory<u32>(eax + 0x60);
    if (memory<u8>(eax + 5) == 0) goto at5B4A21;
    if (memory<u8>(eax + 0x70) == 0) goto at5B4A21;
    eax = 1;
    goto at5B4A23;
at5B4A21:
    eax = 0;
at5B4A23:
    ecx = memory<u32>(esi + 0x100);
    edx = memory<u32>(ecx);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    memory<u8>(esp + 0x20) = u8((zero) ? 1 : 0);
    ebx = memory<u32>(esp + 0x20);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x47C);
    esp = esp;
at5B4A40:
    ecx = memory<u32>(esi + edi * 4 + 0x108);
    if (ecx != 0) goto at5B4A9A;
    { const u32 left = edi, right = 5, result = u32(left - right); zero = result == 0; }
    push(c, ecx);
    if (!zero) goto at5B4A83;
    ecx = memory<u32>(esi + 0xEC);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x49C);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x11C) = eax;
    ebp = memory<u32>(eax);
    ecx = memory<u32>(esi + 0x108);
    ebp += 0x58u;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x4B2);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x11C);
    edx = memory<u32>(ebp);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x4BE);
    goto at5B4B64;
at5B4A83:
    ecx = memory<u32>(esi + 0x104);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x4CE);  // GuiWidget_CloneSubtree
    memory<u32>(esi + edi * 4 + 0x108) = eax;
    goto at5B4B64;
at5B4A9A:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x4E2);
    if (memory<u8>(esp + 0x20) == 0) goto at5B4B64;
    if (edi != 5) goto at5B4ABE;
    eax = memory<u32>(esi + 0x128);
    memory<u32>(esp + 0x28) = eax;
    goto at5B4AC2;
at5B4ABE:
    memory<u32>(esp + 0x28) = edi;
at5B4AC2:
    ecx = esp + 0x14;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x100);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x512);  // GuiWidget_GetResolvedPosition
    ecx = memory<u32>(esi + 0x108);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x51D);  // GuiWidget_GetSize
    fpu.push(memory<s32>(esp + 0x28));
    edx = edi;
    edx -= 5;
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    ecx = memory<u32>(esi + edi * 4 + 0x108);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DF0));
    edx &= 0xFFFFFFF7u;
    edx += 0xFFFFFFFFu;
    memory<u32>(esp + 0x30) = edx;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0DC0));
    eax = esp + 0x44;
    push(c, eax);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<s32>(esp + 0x34));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B20));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x585);  // GuiWidget_SetResolvedPosition
    if (edi == 5) goto at5B4B64;
    ecx = memory<u32>(esi + edi * 4 + 0x108);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x5A4);
at5B4B64:
    edi += 1;
    if (s32(edi) < 6) goto at5B4A40;
    { const u8 left = memory<u8>(esp + 0x20), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(1.0);
    x0 = {};
    memory<u32>(esp + 0x28) = x0.u[0];
    if (zero) goto at5B4BDC;
    fpu.push(memory<float>(esi + 0x12C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], fpu[2]);
    fpu.push(memory<float>(game::exe::var::gameTime));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at5B4BBF;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
    memory<u32>(esp + 0x28) = x0.u[0];
at5B4BB0:
     fpu.drop();
    ecx = esi;
     fpu.drop();
     fpu.drop();
    enter(c, esp, game::exe::fn::hud::BSP_HudMapLabel_CenterOnWidget, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x5FD);  // HudMapLabel_CenterOnWidget
    goto at5B4BDE;
at5B4BBF:
    std::swap(fpu[0], fpu[2]);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A308));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at5B4BB0;
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    ecx = esi;
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x28) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudMapLabel_CenterOnWidget, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x61A);  // HudMapLabel_CenterOnWidget
    goto at5B4BDE;
at5B4BDC:
     fpu.drop();
at5B4BDE:
    ecx = memory<u32>(esi + 0x120);
    fpu.push(memory<float>(esp + 0x28));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x633);
    ecx = memory<u32>(esi + 0x124);
    fpu.push(memory<float>(esp + 0x28));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x648);
    ecx = memory<u32>(esi + 0x120);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x656);
    ecx = memory<u32>(esi + 0x124);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x664);
    if (memory<u8>(esi + 0x528) == 0) goto at5B4CBD;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x676);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(ecx + 0x35F4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    edx = memory<u32>(esp + 0x30);
    edx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x14) = edx;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x69A);  // InputManager_GetSingleton
    fpu.push(memory<float>(esp + 0x14));
    eax = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(eax + 0x35C4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    ecx = memory<u32>(esp + 0x30);
    ecx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x28) = ecx;
    fpu.push(memory<float>(esp + 0x28));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B4C8F;
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    goto at5B4C95;
at5B4C8F:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
at5B4C95:
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B4CB4;
    memory<u8>(esi + 0x528) = u8(0);
    goto at5B4D30;
at5B4CB4:
    if (memory<u8>(esi + 0x528) != 0) goto at5B4D30;
at5B4CBD:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x702);  // InputManager_GetSingleton
    edx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(edx + 0x35F4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    eax = memory<u32>(esp + 0x30);
    eax &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x14) = eax;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x725);  // InputManager_GetSingleton
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(ecx + 0x35C4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    edx = memory<u32>(esp + 0x30);
    edx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x28) = edx;
    fpu.push(memory<float>(esp + 0x28));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B4D1A;
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    goto at5B4D20;
at5B4D1A:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
at5B4D20:
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE3800))) goto at5B4D30;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_UpdatePointerPick, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x770);  // HudMapScreen_UpdatePointerPick
at5B4D30:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x775);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 0x278C);
    if (memory<u8>(ecx + 0xB) == 0) goto at5B4D8B;
    ecx = memory<u32>(esi + 0x520);
    if (ecx == 0) goto at5B4D8B;
    setLow(edx, 1);
    enter(c, esp, game::exe::fn::unit::isSelectableForCurrentPlayer, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x795);  // Unit_IsSelectableForCurrentPlayer
    if (u8(eax) == 0) goto at5B4D8B;
    eax = memory<u32>(esi + 0x520);
    if (memory<u32>(game::exe::var::playerObject) == eax) goto at5B4D8B;
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0x40);
    push(c, eax);
    enter(c, esp, game::exe::fn::unit::show, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x7B6);  // InGameHudRoot_SetSpectatedUnit
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xCC);
    memory<u32>(ecx + 0xB8) = 0;
at5B4D8B:
    if (memory<u8>(esp + 0x20) == 0) goto at5B4E3C;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x120u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x7E6);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at5B4E3C;
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0xBC);
    enter(c, esp, game::exe::fn::shared::fn_6529E0, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x7FF);
    if (u8(eax) != 0) goto at5B4E3C;
    memory<u32>(esi + 0x128) += 1;
    if (memory<u32>(esi + 0x128) != 5) goto at5B4DDD;
    memory<u32>(esi + 0x128) = 0;
at5B4DDD:
    eax = memory<u32>(esi + 0x128);
    { const u32 left = eax, right = 4, result = u32(left - right); carry = left < right; zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::gameTime); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x12C) = x0.u[0];
    if (!carry && !zero) goto at5B4E35;
    switch (eax) {
    case 0: goto at5B4DFF;
    case 1: goto at5B4E08;
    case 2: goto at5B4E11;
    case 3: goto at5B4E1A;
    case 4: goto at5B4E23;
    default: x32::trap(c, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x838); return;
    }
at5B4DFF:
    push(c, 1);
    push(c, game::exe::var::text::ingame_filters_nofilter);  // "ingame.filters_nofilter"
    goto at5B4E2A;
at5B4E08:
    push(c, 1);
    push(c, game::exe::var::text::ingame_filters_health);  // "ingame.filters_health"
    goto at5B4E2A;
at5B4E11:
    push(c, 1);
    push(c, game::exe::var::text::ingame_filters_cbinfo);  // "ingame.filters_cbinfo"
    goto at5B4E2A;
at5B4E1A:
    push(c, 1);
    push(c, game::exe::var::text::ingame_filters_powerups);  // "ingame.filters_powerups"
    goto at5B4E2A;
at5B4E23:
    push(c, 1);
    push(c, game::exe::var::text::ingame_filters_failures);  // "ingame.filters_failures"
at5B4E2A:
    ecx = memory<u32>(esi + 0x124);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x875);  // GuiText_SetLocalisedCString
at5B4E35:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapLabel_CenterOnWidget, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x87C);  // HudMapLabel_CenterOnWidget
at5B4E3C:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x881);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x24C0u;
    if (memory<u8>(eax + 0x28) == 0) goto at5B519B;
    if (memory<u8>(eax + 0x20) != 0) goto at5B519B;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x8A2);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    x0 = {};
    if (!(x0.f[0] > memory<float>(eax + 0x24E4))) goto at5B4E7F;
    if (s32(memory<u32>(esi + 0x2C)) >= 3) goto at5B4E7F;
    setLow(ebx, 1);
    memory<u8>(esp + 0x13) = u8(u8(ebx));
    goto at5B4E88;
at5B4E7F:
    memory<u8>(esp + 0x13) = u8(0);
    setLow(ebx, memory<u8>(esp + 0x13));
at5B4E88:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x8CD);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(ecx + 0x24E4); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at5B4EB1;
    edx = memory<u32>(esi + 0x2C);
    { const u32 left = edx, right = memory<u32>(esi + 0x5FC), result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u8>(esp + 0x12) = u8(1);
    if (!less && !zero) goto at5B4EB6;
at5B4EB1:
    memory<u8>(esp + 0x12) = u8(0);
at5B4EB6:
    if (u8(ebx) != 0) goto at5B4EC4;
    if (memory<u8>(esp + 0x12) == u8(ebx)) goto at5B519B;
at5B4EC4:
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x909);  // GlobalConfig_GetSingleton
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ecx = memory<u32>(esi + 0x2C);
    fpu.push(memory<float>(ecx * 4 + game::exe::var::data::data_F89AE4));
    x0.f[0] = float(s32(ecx));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x2BC));
    memory<float>(esi + 0x5B8) = float(fpu.pop());
    fpu.push(memory<float>(ecx * 4 + game::exe::var::data::data_E0CF50));
    memory<u32>(esi + 0x5D8) = x0.u[0];
    memory<float>(esi + 0x5C4) = float(fpu.pop());
    if (zero) goto at5B4F09;
    ecx += 1;
    memory<u8>(esi + 0x40) = u8(1);
    memory<u8>(esi + 0x41) = u8(0);
    goto at5B4F14;
at5B4F09:
    ecx += 0xFFFFFFFFu;
    memory<u8>(esi + 0x41) = u8(1);
    memory<u8>(esi + 0x40) = u8(0);
at5B4F14:
    fpu.push(memory<float>(esi + 0x30));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esi + 0x5B0) = float(fpu.pop());
    memory<u32>(esi + 0x2C) = ecx;
    fpu.push(memory<float>(esi + 0x34));
    ebx = esi + 0x5E8;
    memory<float>(esi + 0x5B4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x54C));
    memory<float>(ebx) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x550));
    memory<float>(ebx + 4) = float(fpu.pop());
    memory<u32>(esi + 0x5D0) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0x5D4) = x0.u[0];
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x9A0);  // GlobalConfig_GetSingleton
    ecx = memory<u32>(esi + 0x2C);
    ecx += ecx;
    fpu.push(memory<float>(ecx + ecx + game::exe::var::data::data_F89AE4));
    ecx += ecx;
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x2BC));
    memory<float>(esi + 0x5BC) = float(fpu.pop());
    fpu.push(memory<float>(ecx + game::exe::var::data::data_E0CF50));
    ecx = esi;
    memory<float>(esi + 0x5C8) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_ZoomScaleForMode, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x9CD);  // HudMapScreen_ZoomScaleForMode
    memory<float>(esi + 0x5E0) = float(fpu.pop());
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x9D8);  // GlobalConfig_GetSingleton
    fpu.push(memory<float>(eax + 0x2B8));
    eax = memory<u32>(esi + 0x2C);
    memory<float>(esi + 0x5AC) = float(fpu.pop());
    { const u32 bits = memory<u32>(eax * 4 + game::exe::var::data::data_E0CF40); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    edi = esi + 0x4F4;
    memory<u32>(esi + 0x5B0) = x0.u[0];
    ebp = edi;
    memory<float>(esi + 0x5B4) = float(fpu.pop());
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(ecx);
    memory<u32>(esp + 0x34) = edx;
    memory<u32>(esp + 0x30) = ebp;
at5B4FE3:
    { const u32 result = u32(ebp); zero = result == 0; }
    eax = memory<u32>(edi + 4);
    memory<u32>(esp + 0x2C) = eax;
    if (zero) goto at5B4FF2;
    if (ebp == edi) goto at5B4FF7;
at5B4FF2:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xA37);  // LIBCRT_unmatched_00bf6713
at5B4FF7:
    ecx = memory<u32>(esp + 0x34);
    if (ecx == memory<u32>(esp + 0x2C)) goto at5B5032;
    if (ebp != 0) goto at5B500A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xA4A);  // LIBCRT_unmatched_00bf6713
at5B500A:
    edx = memory<u32>(esp + 0x34);
    if (edx != memory<u32>(ebp + 4)) goto at5B5018;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xA58);  // LIBCRT_unmatched_00bf6713
at5B5018:
    eax = memory<u32>(esp + 0x34);
    ecx = memory<u32>(eax + 0x10);
    memory<u8>(ecx + 9) = u8(1);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::fn_535110, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xA6C);
    ebp = memory<u32>(esp + 0x30);
    goto at5B4FE3;
at5B5032:
    if (memory<u8>(esp + 0x12) == 0) goto at5B50D4;
    fpu.push(memory<float>(esi + 0x5B0));
    edx = memory<u32>(esi + 0x2C);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(edx * 4 + game::exe::var::data::data_E0CF44));
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    fpu.push(1.0);
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x54C));
    fpu.push(memory<float>(esi + 0x554));
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    fpu[0] = fpu.div(fpu[0], memory<float>(esi + 0x30));
    fpu.push(memory<float>(game::exe::var::data::mapOriginX));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esp + 0x30), fpu[0]);
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(ebx) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x550));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x558));
    fpu[0] = fpu.div(fpu[0], memory<float>(esi + 0x34));
    fpu.push(memory<float>(game::exe::var::data::mapOriginY));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esp + 0x30), fpu[0]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    goto at5B5177;
at5B50D4:
    if (memory<u8>(esp + 0x13) == 0) goto at5B517D;
    eax = memory<u32>(esi + 0x2C);
    fpu.push(memory<float>(eax * 4 + game::exe::var::data::data_E0CF3C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5B0));
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    fpu.push(1.0);
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x54C));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x554));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esi + 0x30));
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(game::exe::var::data::mapOriginX));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ebx) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x550));
    fpu.push(memory<float>(esi + 0x558));
    fpu[0] = fpu.sub(fpu[1], fpu[0]);
    fpu[0] = fpu.div(fpu[0], memory<float>(esi + 0x34));
    fpu.push(memory<float>(game::exe::var::data::mapOriginY));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esp + 0x30), fpu[0]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC9D8));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
at5B5177:
    memory<float>(esi + 0x5EC) = float(fpu.pop());
at5B517D:
    fpu.push(memory<float>(esi + 0x5B4));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(esi + 0x5B0));
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::BSP_Game_ClampPointToWorldBoundsXZ, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xBDB);  // Game_ClampPointToWorldBoundsXZ
at5B519B:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0xC4u);
    setLow(ebx, 0);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xBED);  // InputAction_WasPressedThisFrame
    if (u8(eax) != 0) goto at5B5368;
    ecx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(ecx + 0x60);
    if (memory<u8>(eax + 5) == u8(ebx)) goto at5B51CC;
    if (memory<u8>(eax + 0x70) != u8(ebx)) goto at5B5368;
at5B51CC:
    { const u8 left = memory<u8>(esi + 0x528), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esi + 0x30));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE65D0));
    x0 = {};
    memory<u32>(esp + 0x20) = x0.u[0];
    memory<u32>(esp + 0x24) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x28) = float(fpu.pop());
    if (!zero) goto at5B527B;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xC3E);  // InputManager_GetSingleton
    edx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(edx + 0x2544); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xC54);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    fpu.push(memory<float>(eax + 0x2514));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x30);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp + 0x20) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 0x24) = float(fpu[0]);
    fpu.push(memory<float>(esi + 0x554));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi + 0x554) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x558));
    memory<float>(esi + 0x558) = float(fpu.pop());
at5B527B:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xCC0);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(ecx + 0x2484); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xCD6);  // InputManager_GetSingleton
    edx = memory<u32>(eax + 4);
    fpu.push(memory<float>(edx + 0x24B4));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x30);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    x0 = {};
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x30); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x54C));
    memory<float>(esi + 0x54C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x550));
    fpu.push(memory<float>(esp + 0x34));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi + 0x550) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x554));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi + 0x554) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x558));
    memory<float>(esi + 0x558) = float(fpu.pop());
    if (parity) goto at5B53ED;
    { const u32 bits = memory<u32>(esp + 0x34); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at5B53ED;
    { const u32 bits = memory<u32>(esp + 0x20); x1 = {}; x1.u[0] = bits; }
    setLow(ebx, 0);
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at5B535E;
    { const u32 bits = memory<u32>(esp + 0x24); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at5B5368;
at5B535E:
    memory<u32>(esi + 0x524) = 0;
at5B5368:
    fpu.push(memory<float>(esi + 0x54C));
    edi = esi + 0x54C;
    memory<float>(esp + 0x28) = float(fpu.pop());
    ebp = esi + 0x554;
    fpu.push(memory<float>(esi + 0x30));
    eax = memory<u32>(game::exe::var::application);
    memory<float>(esp + 0x20) = float(fpu.pop());
    setLow(ecx, memory<u8>(eax + 0xD));
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    fpu.push(memory<float>(ebp));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.div(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(game::exe::var::data::mapOriginX));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x550));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x34));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x558));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(game::exe::var::data::mapOriginY));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEFFA8));
    if (zero) goto at5B53F4;
    { const double copy = fpu[0]; fpu.push(copy); }
    goto at5B53FA;
at5B53ED:
    setLow(ebx, 1);
    goto at5B535E;
at5B53F4:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
at5B53FA:
    fpu.push(memory<float>(esp + 0x20));
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEFFB8));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEFFB0));
    if (carry || zero) goto at5B545A;
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    fpu[1] = fpu[0]; fpu.drop();
    if (zero) goto at5B5422;
    { const double copy = fpu[2]; fpu.push(copy); }
    goto at5B5428;
at5B5422:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
at5B5428:
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    { const double copy = fpu[5]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(edi) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::application);
    if (memory<u8>(ecx + 0xD) != 0) goto at5B5450;
     fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
at5B5450:
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    goto at5B54BA;
at5B545A:
    { const u8 result = u8(u8(ecx)); zero = result == 0; }
    fpu[3] = fpu[0]; fpu.drop();
    if (zero) goto at5B5464;
    { const double copy = fpu[0]; fpu.push(copy); }
    goto at5B5466;
at5B5464:
    { const double copy = fpu[2]; fpu.push(copy); }
at5B5466:
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[2] = fpu[0]; fpu.drop();
    if (carry || zero) goto at5B54B4;
    if (u8(ecx) == 0) goto at5B547E;
    { const double copy = fpu[0]; fpu.push(copy); }
    goto at5B5480;
at5B547E:
    { const double copy = fpu[2]; fpu.push(copy); }
at5B5480:
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[5]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(edi) = float(fpu.pop());
    edx = memory<u32>(game::exe::var::application);
    if (memory<u8>(edx + 0xD) != 0) goto at5B54A8;
    fpu[2] = fpu[0]; fpu.drop();
    { const double copy = fpu[1]; fpu.push(copy); }
    std::swap(fpu[0], fpu[2]);
at5B54A8:
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    goto at5B54BA;
at5B54B4:
    fpu[4] = fpu[0]; fpu.drop();
    fpu[3] = fpu[0]; fpu.drop();
    std::swap(fpu[0], fpu[2]);
at5B54BA:
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at5B54F2;
    fpu[4] = fpu[0]; fpu.drop();
    fpu[3] = fpu.sub(fpu[3], fpu[0]); fpu.drop();
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x14));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esi + 0x550) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFF54); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    goto at5B5526;
at5B54F2:
     fpu.drop();
    { const double left = fpu[0], right = fpu[3]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at5B5522;
    fpu.push(memory<float>(esp + 0x14));
    std::swap(fpu[0], fpu[1]);
    fpu[4] = fpu.sub(fpu[0], fpu[4]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    fpu[3] = fpu.sub(fpu[0], fpu[3]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esi + 0x550) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFF58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu.push(memory<float>(esp + 0x28));
    goto at5B5526;
at5B5522:
    fpu[3] = fpu[0]; fpu.drop();
    std::swap(fpu[0], fpu[2]);
at5B5526:
    fpu.push(memory<float>(game::exe::var::data::mapOriginX));
    fpu[3] = fpu.sub(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edi));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(game::exe::var::data::mapOriginY), fpu[0]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x550));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(ebp) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(ebp + 4) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x524);
    if (ecx == 0) goto at5B55CB;
    if (memory<u8>(ecx + 0x5D) != 0) goto at5B55C1;
    if (memory<u8>(ecx + 0x5E) != 0) goto at5B55C1;
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0xC4);
    edx = esp + 0x44;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xFC1);
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x524);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0xC4);
    eax = esp + 0x38;
    push(c, eax);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_Update + 0xFE0);
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x30); x1 = {}; x1.u[0] = bits; }
    memory<u32>(edi) = x1.u[0];
    memory<u32>(edi + 4) = x0.u[0];
    fpu.push(memory<float>(edi));
    memory<float>(ebp) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    memory<float>(ebp + 4) = float(fpu.pop());
    goto at5B55CB;
at5B55C1:
    memory<u32>(esi + 0x524) = 0;
at5B55CB:
    fpu.push(memory<float>(esi + 0x34));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(esi + 0x30));
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    enter(c, esp, game::exe::fn::other::BSP_Game_ClampPointToWorldBoundsXZ, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x1023);  // Game_ClampPointToWorldBoundsXZ
    fpu.push(memory<float>(edi));
    memory<float>(esp + 0x28) = float(fpu.pop());
    eax = memory<u32>(game::exe::var::application);
    fpu.push(memory<float>(esi + 0x30));
    setLow(eax, memory<u8>(eax + 0xD));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(ebp));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.div(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(game::exe::var::data::mapOriginX));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x550));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x34));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x558));
    fpu.push(memory<float>(esp + 0x28));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(game::exe::var::data::mapOriginY));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (zero) goto at5B565A;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEFFB8));
    goto at5B5660;
at5B565A:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEFFB0));
at5B5660:
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<float>(esp + 0x20) = float(fpu.pop());
    if (zero) goto at5B5670;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEFFA8));
    goto at5B5676;
at5B5670:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
at5B5676:
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu.push(memory<float>(esp + 0x28));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at5B5690;
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at5B56AA;
at5B5690:
    fpu.push(memory<float>(esp + 0x20));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B56A4;
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    goto at5B56AA;
at5B56A4:
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
at5B56AA:
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0x28) = x0.u[0];
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A270));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at5B56CA;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFF54); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at5B56E8;
at5B56CA:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEFFB0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B56E2;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEFF58); x0 = {}; x0.u[0] = bits; }
    goto at5B56E8;
at5B56E2:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
at5B56E8:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x28));
    fpu[5] = fpu.sub(fpu[0], fpu[5]); fpu.drop();
    memory<u32>(esp + 0x20) = x0.u[0];
    std::swap(fpu[0], fpu[4]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::data::mapOriginY));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x20));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(ebp) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(ebp + 4) = float(fpu.pop());
    if (zero) goto at5B5731;
    fpu.push(memory<float>(edi));
    memory<float>(ebp) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    memory<float>(ebp + 4) = float(fpu.pop());
at5B5731:
    if (memory<u8>(esi + 0x5F0) == 0) goto at5B5757;
    fpu.push(memory<float>(esi + 0x5F4));
    memory<float>(ebp) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5F8));
    memory<float>(ebp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebp));
    memory<float>(edi) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 4));
    memory<float>(edi + 4) = float(fpu.pop());
at5B5757:
    if (memory<u32>(game::exe::var::data::activePriority) != 2) goto at5B5824;
    enter(c, esp, game::exe::fn::other::BSP_PriorityLists_GetTopPopulatedLevel, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x11A9);  // PriorityLists_GetTopPopulatedLevel
    setLow(ebx, (eax == 2) ? 1 : 0);
    enter(c, esp, game::exe::fn::other::BSP_PriorityLists_GetTopPopulatedLevel, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x11B4);  // PriorityLists_GetTopPopulatedLevel
    if (eax != 3) goto at5B57CD;
    { const u8 left = memory<u8>(esi + 0x5F0), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(game::exe::var::view);
    if (zero) goto at5B579E;
    eax = memory<u32>(ecx + 0x60);
    if (memory<u8>(eax + 5) == 0) goto at5B579E;
    if (memory<u8>(eax + 0x70) == 0) goto at5B579E;
    eax = 1;
    goto at5B57A0;
at5B579E:
    eax = 0;
at5B57A0:
    ecx = memory<u32>(ecx + 0xBC);
    setLow(ebx, u8(ebx) | u8(eax));
    enter(c, esp, game::exe::fn::shared::fn_6529E0, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x11ED);
    if (u8(eax) != 0) goto at5B57C6;
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0xC0);
    if (memory<u8>(edx + 4) != u8(eax)) goto at5B57C6;
    eax = 0;
    goto at5B57CB;
at5B57C6:
    eax = 1;
at5B57CB:
    setLow(ebx, u8(ebx) | u8(eax));
at5B57CD:
    if (u8(ebx) == 0) goto at5B5824;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x634) != 0) goto at5B5824;
    fpu.push(memory<float>(esi + 0x550));
    esp -= 8;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x558));
    eax = esp;
    memory<u32>(esp + 0x30) = esp;
    fpu[0] = fpu.div(fpu[0], memory<float>(esi + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginY));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(ebp));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    fpu[0] = fpu.div(fpu[0], memory<float>(esi + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::mapOriginX));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(eax + 4) = float(fpu.pop());
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x125D);  // GuiManager_GetOrCreate
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiManager_SetCursorPosition, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x1264);  // GuiManager_SetCursorPosition
at5B5824:
    ecx = memory<u32>(esi + 0x520);
    ebx = esi + 0x52C;
    memory<u32>(ebx) = ecx;
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == 0) goto at5B5843;
    enter(c, esp, game::exe::fn::ai::BSP_ControlledTarget, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x1281);  // ControlledTarget
    goto at5B5845;
at5B5843:
    eax = 0;
at5B5845:
    { const u32 result = u32(eax); zero = result == 0; }
    edi = esi + 0x534;
    memory<u32>(edi) = eax;
    if (zero) goto at5B5864;
    edx = memory<u32>(eax + 0x54);
    eax = memory<u32>(game::exe::var::playerObject);
    if (edx != memory<u32>(eax + 0x54)) goto at5B5864;
    memory<u32>(edi) = 0;
at5B5864:
    ecx = memory<u32>(ebx);
    if (ecx != memory<u32>(edi)) goto at5B5870;
    memory<u32>(ebx) = 0;
at5B5870:
    push(c, 0);
    edx = esi + 0x530;
    push(c, edx);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_ResolveIconUnit, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x12C1);  // HudMapScreen_ResolveIconUnit
    push(c, 1);
    eax = esi + 0x538;
    push(c, eax);
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_ResolveIconUnit, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x12D2);  // HudMapScreen_ResolveIconUnit
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x12D9);  // HudMapScreen_LoadBackground
    fpu.push(memory<float>(esp + 0x60));
    eax = memory<u32>(game::exe::var::view);
    { const u32 bits = memory<u32>(ebp); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x558); x1 = {}; x1.u[0] = bits; }
    eax += 0xF0u;
    memory<u32>(eax) = x0.u[0];
    x0 = {};
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(eax + 8) = x1.u[0];
    ecx = memory<u32>(game::exe::var::view);
    push(c, 0);
    push(c, ecx);
    memory<u8>(ecx + 0xFC) = u8(1);
    memory<float>(esp) = float(fpu.pop());
    ecx = esi;
    enter(c, esp, game::exe::fn::models::BSP_HudMapScreen_UpdateMarkerModels, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x131F);  // HudMapScreen_UpdateMarkerModels
    if (memory<u8>(esi + 0x40) == 0) goto at5B5936;
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x132A);  // GlobalConfig_GetSingleton
    edx = memory<u32>(esi + 0x2C);
    edx += 1;
    memory<u32>(esp + 0x30) = edx;
    fpu.push(memory<s32>(esp + 0x30));
    fpu.push(memory<float>(esi + 0x5AC));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x2B8));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x1C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x134E);  // GlobalConfig_GetSingleton
    fpu.push(memory<float>(esi + 0x5AC));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x2B8));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = std::fabs(fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    goto at5B5989;
at5B5936:
    if (memory<u8>(esi + 0x41) == 0) goto at5B599A;
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x1381);  // GlobalConfig_GetSingleton
    fpu.push(memory<float>(esi + 0x5AC));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x2B8));
    eax = memory<u32>(esi + 0x2C);
    eax += 1;
    memory<u32>(esp + 0x30) = eax;
    fpu[0] = fpu.add(fpu[0], memory<s32>(esp + 0x30));
    memory<float>(esi + 0x1C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::score::settings, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x13A3);  // GlobalConfig_GetSingleton
    fpu.push(memory<float>(esi + 0x5AC));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x2B8));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = std::fabs(fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
at5B5989:
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x28) = float(fpu.pop());
at5B599A:
    fpu.push(memory<float>(esi + 0x1C));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu[0] = fpu.sub(fpu[1], fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B5A66;
    x0 = {};
at5B59C4:
    memory<u32>(esp + 0x28) = x0.u[0];
at5B59CA:
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi + 0x20) = float(fpu.pop());
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[0] = fpu.sub(fpu[1], fpu[0]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esi + 0x24) = float(fpu[0]);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esi + 0x24) = float(fpu.pop());
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x1FE4) == 0) goto at5B5AF7;
    fpu.push(memory<float>(esp + 0x60));
    push(c, ecx);
    ecx = memory<u32>(eax + 0x18EC);
    memory<float>(esp) = float(fpu.pop());
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    enter(c, esp, game::exe::fn::other::BSP_ScoreRecord_AddField18, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x146D);  // ScoreRecord_AddField18
    { const u32 bits = memory<u32>(esi + 0x60C); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x30) = x0.u[0];
    if (carry || zero) goto at5B5A88;
    ecx = memory<u32>(game::exe::var::theGame);
    ecx += 0x1EF0u;
    enter(c, esp, game::exe::fn::network::BSP_Session_ClientSendLocalScore, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x1494);  // Session_ClientSendLocalScore
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x60C) = x0.u[0];
    goto at5B5A96;
at5B5A66:
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at5B59C4;
    memory<u32>(esp + 0x28) = x1.u[0];
    goto at5B59CA;
at5B5A88:
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esi + 0x60C) = float(fpu.pop());
at5B5A96:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x109u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x14E6);  // InputAction_WasPressedThisFrame
    if (u8(eax) != 0) goto at5B5AF7;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x10Bu);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x14FA);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at5B5AC5;
    ecx = 2;
    goto at5B5ADE;
at5B5AC5:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x10Au);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x1515);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at5B5AF7;
    ecx = 1;
at5B5ADE:
    fpu.push(memory<float>(ebp));
    esp -= 8;
    eax = esp;
    memory<float>(eax) = float(fpu.pop());
    memory<u32>(esp + 0x68) = esp;
    fpu.push(memory<float>(ebp + 4));
    memory<float>(eax + 4) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_MapPing_SendLocal, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x1537);  // MapPing_SendLocal
at5B5AF7:
    ecx = memory<u32>(game::exe::var::playerObject);
    edi = 0;
    if (ecx == 0) goto at5B5B33;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x154C);
    if (u8(eax) == 0) goto at5B5B33;
    ecx = memory<u32>(game::exe::var::playerObject);
    ecx = memory<u32>(ecx + 0x538);
    push(c, edi);
    enter(c, esp, game::exe::fn::ship::createBody, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x1562);  // ShipClass_NavigationGroupAtDepth
    push(c, ebp);
    ecx = eax;
    enter(c, esp, game::exe::fn::avoidZoneGroup::zoneContainingPoint, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x156A);  // AvoidZoneGroup_ZoneContainingPoint
    if (eax == 0) goto at5B5B33;
    edi = 2;
at5B5B33:
    if (memory<u32>(esi + 0x520) == 0) goto at5B5B41;
    edi = 1;
at5B5B41:
    push(c, edi);
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x1587);  // GuiManager_GetOrCreate
    ecx = eax;
    enter(c, esp, game::exe::fn::models::BSP_GuiAnimatedValue_SetTarget, game::exe::fn::hud::BSP_HudMapScreen_Update + 0x158E);  // GuiAnimatedValue_SetTarget
    ecx = memory<u32>(esp + 0x50);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x4Cu;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudMapScreen_Update), "auto_menu", "HudMapScreen_Update", enter_5B45C0},
};
const bool installed = install(rows);
}  // namespace
}
