// xships64dd30z_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/unit_state.h"   // the launches and locked guns of a unit live in its owner
#include "own/ships/lever_rates.h"
#include "own/ships/repair_orders.h"
#include "xships64dd30z_calls.h"
#include "../auto/plain_support.h"
#include "own/weapons/director/state/settings.h"
#include <bit>

namespace game::xships64dd30z {
namespace {
// 64DD30
// to be polished: plain form, because: x87 f2xm1
void enter_64DD30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false, less = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_HudShipScreen45_Update);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xD4u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebp = 0;
    memory<u32>(esp + 0xC) = ebp;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    x1 = {};
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0x119), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, edi);
    if (zero) goto at64DE90;
    fpu.push(memory<float>(esi + 0x30));
    fpu.push(memory<float>(esp + 0xF4));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esi + 0x30) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at64DDAC;
    eax = memory<u32>(esi + 0x184);
    if (eax == ebp) goto at64DDAC;
    eax = memory<u16>(eax + 0x174);
    if (memory<u16>(esi + 0xFC) == u16(eax)) goto at64DDB1;
at64DDAC:
    memory<u32>(esi + 0x30) = x1.u[0];
at64DDB1:
    { const u32 bits = memory<u32>(esi + 0x30); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    memory<u32>(esp + 0x4C) = x0.u[0];
    if (parity) goto at64DDE2;
    ecx = memory<u32>(esi + 0xF8);
     fpu.drop();
    eax = esi + 0x24;
    push(c, eax);
    memory<u8>(esi + 0x119) = u8(0);
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xAD);  // GuiWidget_SetResolvedPosition
    goto at64DE92;
at64DDE2:
    fpu.push(memory<float>(esi + 0x24));
    { const u32 bits = memory<u32>(esi + 0x2C); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<u32>(esp + 0x18) = x0.u[0];
    memory<u32>(esp + 0x20) = x0.u[0];
    ecx = esp + 0x3C;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esi + 0x28));
    ecx = memory<u32>(esi + 0xF8);
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x2C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x1C));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x14));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x48) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x15E);  // GuiWidget_SetResolvedPosition
    goto at64DE92;
at64DE90:
     fpu.drop();
at64DE92:
    enter(c, esp, game::exe::fn::settings::get, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x167);  // GameSettings_GetSingleton
    edi = eax;
    eax = memory<u32>(esi + 0x184);
    if (eax == ebp) goto at64E2F5;
    if (memory<u8>(edi + 0x44) == 0) goto at64E2F5;
    fpu.push(memory<float>(game::exe::var::gameTime));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.sub(fpu[0], memory<float>(game::exe::var::data::data_E197E8));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64E0C1;
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1AC);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x1CB0u;
    if (memory<u8>(eax + 0x28) == 0) goto at64E0C1;
    { const u32 bits = memory<u32>(eax + 0x24); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at64E0C1;
    ecx = memory<u32>(esi + 0x184);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x114);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1E0);
    ecx = memory<u32>(esi + 0x184);
    { const u32 bits = std::bit_cast<u32>(::weapons::director::settingsOf(eax).lastShot[5]); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x114);
    memory<u32>(esp + 0x14) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1FE);
    ecx = memory<u32>(esi + 0x184);
    { const u32 bits = std::bit_cast<u32>(::weapons::director::settingsOf(eax).lastShot[6]); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x114);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x21C);
    fpu.push(::weapons::director::settingsOf(eax).lastShot[7]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x20));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at64DF8A;
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    fpu.push(memory<float>(edi + 0x48));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x15C));
    memory<float>(esi + 0x15C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x64));
    goto at64DFDE;
at64DF8A:
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x34));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at64DFB6;
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    fpu.push(memory<float>(edi + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x15C));
    memory<float>(esi + 0x15C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x68));
    goto at64DFDE;
at64DFB6:
    fpu.push(memory<float>(esp + 0x14));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64E0C1;
    fpu.push(memory<float>(edi + 0x50));
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x15C));
    memory<float>(esi + 0x15C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x6C));
at64DFDE:
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::data::data_E197F4));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    edx = memory<u32>(game::exe::var::data::data_E08CA8);
    push(c, ebp);
    push(c, ebp);
    memory<float>(game::exe::var::data::data_E197F4) = float(fpu.pop());
    eax = memory<u32>(esi + 0x184);
    push(c, 1);
    ecx = esp + 0x60;
    push(c, ecx);
    memory<u32>(game::exe::var::data::data_E197E8) = x0.u[0];
    x0 = {};
    push(c, ecx);
    memory<u32>(esp + 0x68) = x1.u[0];
    memory<u32>(esp + 0x6C) = x0.u[0];
    memory<u32>(esp + 0x70) = x0.u[0];
    memory<u32>(esp + 0x74) = x0.u[0];
    memory<u32>(esp + 0x78) = x0.u[0];
    memory<u32>(esp + 0x7C) = x1.u[0];
    memory<u32>(esp + 0x80) = x0.u[0];
    memory<u32>(esp + 0x84) = x0.u[0];
    memory<u32>(esp + 0x88) = x0.u[0];
    memory<u32>(esp + 0x8C) = x0.u[0];
    memory<u32>(esp + 0x90) = x1.u[0];
    memory<u32>(esp + 0x94) = x0.u[0];
    memory<u32>(esp + 0x98) = x0.u[0];
    memory<u32>(esp + 0x9C) = x0.u[0];
    memory<u32>(esp + 0xA0) = x0.u[0];
    memory<u32>(esp + 0xA4) = x1.u[0];
    ebx = memory<u32>(eax + 0x4A4);
    eax = esi + edx * 4 + 0xC;
    ecx = esp;
    memory<u32>(esp + 0x38) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::fn_440490, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x377);
    edx = ebx;
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::effect::startOnNode, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x382);  // PointEffect_CreateWithParentMatrix
    ebx = memory<u32>(eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::planes::releaseEffect, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x38D);  // RefPtrSlot_Release
    memory<u8>(ebx + 9) = u8(1);
at64E0C1:
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0x50);
    eax = memory<u32>(edx + 0x44);
    if (eax == 1) goto at64E0D7;
    if (eax != 2) goto at64E0E6;
at64E0D7:
    fpu.push(memory<float>(game::exe::var::data::data_E197F4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x70));
    memory<float>(game::exe::var::data::data_E197F4) = float(fpu.pop());
at64E0E6:
    fpu.push(memory<float>(edi + 0x5C));
    fpu[0] = -fpu[0];
    fpu.push(memory<float>(game::exe::var::data::data_E197F0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edi + 0x58));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x15C));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0xF4));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(game::exe::var::data::data_E197F0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(game::exe::var::data::data_E197F0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x15C));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esi + 0x15C) = float(fpu[0]);
    fpu.push(1.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at64E187;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    memory<u32>(esi + 0x15C) = x0.u[0];
at64E157:
    x1 = {};
at64E15A:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x15C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    memory<u32>(esp + 0x14) = x0.u[0];
    if (parity) goto at64E1A0;
    memory<u32>(esp + 0x14) = x1.u[0];
    goto at64E1E3;
at64E187:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A398));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64E157;
    x1 = {};
    memory<u32>(esi + 0x15C) = x1.u[0];
    goto at64E15A;
at64E1A0:
    if (!(x1.f[0] > x0.f[0])) goto at64E1B7;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    memory<u32>(esp + 0x14) = x1.u[0];
at64E1B7:
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x14));
    x32::x87_yl2x(&fpu[1], &fpu[0]); fpu.drop();
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::nearbyint(fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    x32::x87_2xm1(&fpu[0]);
    fpu.push(1.0);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = std::ldexp(fpu[0], int(fpu[1]));
    fpu[1] = fpu[0]; fpu.drop();
    memory<float>(esp + 0x34) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
at64E1E3:
    fpu.push(memory<float>(edi + 0x60));
    ecx = memory<u32>(game::exe::var::ship::updateSubmarine);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x15C));
    esp -= 8;
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_D7A2B0), fpu[0]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::render::BSP_RenderService_SetSightBlur, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x4ED);  // RenderService_SetSightBlur
    { const u32 bits = memory<u32>(edi + 0x78); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    memory<u32>(esp + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E197F4); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    memory<u32>(esp + 0x14) = x0.u[0];
    if (parity) goto at64E24A;
    memory<u32>(esp + 0x14) = x1.u[0];
    goto at64E295;
at64E24A:
    if (!(x1.f[0] > x0.f[0])) goto at64E261;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    memory<u32>(esp + 0x14) = x1.u[0];
at64E261:
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x14));
    x32::x87_yl2x(&fpu[1], &fpu[0]); fpu.drop();
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::nearbyint(fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    x32::x87_2xm1(&fpu[0]);
    fpu.push(1.0);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = std::ldexp(fpu[0], int(fpu[1]));
    fpu[1] = fpu[0]; fpu.drop();
    memory<float>(esp + 0x34) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E197F4); x0 = {}; x0.u[0] = bits; }
at64E295:
    fpu.push(memory<float>(edi + 0x74));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xF4));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x14));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(game::exe::var::data::data_E197F4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at64E2BD;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
at64E2BD:
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x14));
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
    memory<float>(game::exe::var::data::data_E197F4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x7C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(game::exe::var::data::data_E197F4));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::session::setUnitView, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x5C3);  // Game_SetViewFov
    goto at64E30C;
at64E2F5:
    fpu.push(0.0);
    ecx = memory<u32>(game::exe::var::ship::updateSubmarine);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu[0]);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::render::BSP_RenderService_SetSightBlur, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x5DC);  // RenderService_SetSightBlur
at64E30C:
    ecx = esi;
    enter(c, esp, game::exe::fn::ships::BSP_HudShipScreen45_UpdateFormationIcon, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x5E3);  // HudShipScreen45_UpdateFormationIcon
    fpu.push(memory<float>(esp + 0xF4));
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x4C);
    edx = 0;
    { const u32 left = memory<u32>(ecx + 0x30), right = 1, result = u32(left - right); zero = result == 0; }
    push(c, ecx);
    setLow(edx, (zero) ? 1 : 0);
    memory<float>(esp) = float(fpu.pop());
    ecx = esi + 0x18C;
    memory<u32>(esi + 0x1AC) = edx;
    enter(c, esp, game::exe::fn::hud::BSP_HudWidgetQuadFade_Update, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x610);  // HudWidgetQuadFade_Update
    if (memory<u8>(esi + 5) == 0) goto at6500C8;
    eax = memory<u32>(esi + 0x184);
    if (eax == ebp) goto at6500C8;
    fpu.push(::ships::controlsOf(eax).throttle);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x18) = float(fpu.pop());
    eax = esp + 0x4C;
    fpu.push(memory<float>(esp + 0x18));
    memory<u32>(esp + 0x4C) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    x0 = {};
    push(c, eax);
    edx = esp + 0x18;
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D78));
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x18) = x0.u[0];
    memory<float>(esp + 0x1C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampFloatByRef, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x66F);  // Math_ClampFloatByRef
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x44));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at64E400;
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A23C));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at64E3F1;
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x44) = float(fpu.pop());
    goto at64E404;
at64E3F1:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
    memory<u32>(esi + 0x44) = x0.u[0];
    goto at64E402;
at64E400:
     fpu.drop();
at64E402:
     fpu.drop();
at64E404:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF5C1C));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_HudShipScreen45_UpdateThrottleIndicator, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x6E5);  // HudShipScreen45_UpdateThrottleIndicator
    ecx = memory<u32>(game::exe::var::playerObject);
    ebx |= 0xFFFFFFFFu;
    if (ecx == ebp) goto at64F496;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x6FF);
    if (u8(eax) == 0) goto at64F490;
    ecx = memory<u32>(game::exe::var::playerObject);
    push(c, ebp);
    enter(c, esp, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x713);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at64F490;
    ecx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 8);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x72A);
    if (u8(eax) != 0) goto at64E5C9;
    ecx = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(game::exe::var::playerObject);
    push(c, 0x98u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x748);  // InputAction_WasPressedThisFrame
    if (u8(eax) != 0) goto at64E4A9;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x98u);
    enter(c, esp, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x75C);  // InputManager_IsActionHeld
    if (u8(eax) == 0) goto at64E5A2;
    { const u32 bits = memory<u32>(esi + 0x160); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] >= memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at64E5A2;
at64E4A9:
    { const u32 bits = memory<u32>(esi + 0x160); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x18) = x0.u[0];
    if (carry || zero) goto at64E562;
    { const u32 bits = memory<u32>(esp + 0xF4); x0 = {}; x0.u[0] = bits; }
    ::units::stateOf(edi).launch.lastSlot = s32(ebx);
    memory<u32>(esi + 0x160) = x0.u[0];
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0x4C);
    eax = memory<u32>(edx + 0x40);
    if (eax == ebp) goto at64E506;
    { const u32 bits = memory<u32>(eax + 0x384); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= x1.f[0];
    memory<u32>(esp + 0x10) = x0.u[0];
    goto at64E50C;
at64E506:
    memory<u32>(esp + 0x10) = x1.u[0];
at64E50C:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x50);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x7E5);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x800);  // Math_SubtractWrappedAngle
    fpu[0] = -fpu[0];
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    ecx = esp + 0x58;
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::network::BSP_SessionMessage7B_Construct, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x817);  // SessionMessage7B_Construct
    push(c, ebp);
    push(c, 2);
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xF8) = ebp;
    enter(c, esp, game::exe::fn::message::sendToHost, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x829);  // Session_RouteMessage
    memory<u32>(esp + 0xEC) = ebx;
    goto at64E5C9;
at64E562:
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xF4));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esi + 0x160) = float(fpu[0]);
    fpu.push(1.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64E5C9;
    ecx = edi;
    enter(c, esp, game::exe::fn::ships::ship_spectate_last_catapulted_009539e0, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x85C);  // ship_spectate_last_catapulted_009539e0
    if (u8(eax) == 0) goto at64E5C9;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x160) = x0.u[0];
    goto at64E5C9;
at64E5A2:
    { const u32 bits = memory<u32>(esi + 0x160); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] >= memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at64E5C9;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x160) = x0.u[0];
    ::units::stateOf(edi).launch.lastSlot = s32(ebx);
at64E5C9:
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == ebp) goto at64F496;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 6);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x8B0);
    if (u8(eax) == 0) goto at64F490;
    ecx = memory<u32>(game::exe::var::playerObject);
    eax = memory<u32>(ecx + 0x538);
    if (memory<u8>(eax + 0xD0) == 0) goto at64F496;
    if (memory<u8>(esi + 0x157) != 0) goto at64F4A3;
    ebp = ecx;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0xEFu);
    memory<u32>(esp + 0x18) = ebp;
    enter(c, esp, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x8F4);  // InputManager_IsActionHeld
    if (u8(eax) == 0) goto at64F311;
    edi = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edi + 0x64);
    enter(c, esp, game::exe::fn::hud::BSP_HudOrderMenu_IsOpen, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x90A);  // HudOrderMenu_IsOpen
    if (u8(eax) != 0) goto at64F311;
    eax = memory<u32>(edi + 0x5C);
    if (memory<u8>(eax + 5) != 0) goto at64F311;
    if (s32(memory<u32>(game::exe::var::data::data_F8898C)) <= 1) goto at64E713;
    push(c, game::exe::var::text::REPAIR1STUSE);  // "REPAIR1STUSE"
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x93A);  // NativeString_Assign
    memory<u32>(esp + 0xEC) = 1;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x94A);  // AwardTracker_GetSingleton
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::hasHintBeenShown, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x956);  // AwardTracker_HasHintBeenShown
    setLow(ebx, (u8(eax) == 0) ? 1 : 0);
    edi |= 0xFFFFFFFFu;
    ecx = esp + 0x24;
    memory<u32>(esp + 0xEC) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x96E);  // NativeString_DestroyStorage
    if (u8(ebx) == 0) goto at64E6E3;
    push(c, game::exe::var::text::REPAIR1STUSE);  // "REPAIR1STUSE"
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x980);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x28;
    push(c, edx);
    memory<u32>(esp + 0xF4) = 2;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x997);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x99E);  // AwardTracker_TriggerHint
    ecx = esp + 0x24;
    memory<u32>(esp + 0xEC) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x9AE);  // NativeString_DestroyStorage
    goto at6500C8;
at64E6E3:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x9B8);  // AwardTracker_GetSingleton
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x9C4);  // AwardTracker_CopyActiveHintName
    push(c, game::exe::var::text::REPAIR1STUSE);  // "REPAIR1STUSE"
    ecx = eax;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x9D0);  // NativeString_EqualsCStringInsensitive
    ecx = esp + 0x24;
    setLow(ebx, u8(eax));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x9DB);  // NativeString_DestroyStorage
    if (u8(ebx) != 0) goto at6500C8;
at64E713:
    if (memory<u8>(esi + 0x156) != 0) goto at64EAD4;
    ecx = memory<u32>(game::exe::var::theGame);
    edx = esp + 0x54;
    ecx += 0x1A0Cu;
    push(c, edx);
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xA06);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::VehicleClass);  // "VehicleClass"
    ecx = esp + 0xD4;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0xF4) = 3;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xA25);  // LuaObject_GetByName
    ecx = esp + 0x54;
    memory<u8>(esp + 0xEC) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xA36);  // LuaObject_Destruct
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xA42);  // LuaObject_Construct
    eax = memory<u32>(ebp + 0x538);
    edx = memory<u32>(eax + 0x70);
    push(c, edx);
    eax = esp + 0x98;
    push(c, eax);
    ecx = esp + 0xD8;
    memory<u8>(esp + 0xF4) = u8(6);
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xA68);  // LuaObject_GetByIndex
    push(c, eax);
    ecx = esp + 0xC0;
    memory<u8>(esp + 0xF0) = u8(7);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xA7D);  // LuaObject_Assign
    ecx = esp + 0x94;
    memory<u8>(esp + 0xEC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xA91);  // LuaObject_Destruct
    push(c, game::exe::var::text::NoRepairGUI);  // "NoRepairGUI"
    ecx = esp + 0xAC;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xAAA);  // LuaObject_GetByName
    ecx = esp + 0xA8;
    memory<u8>(esp + 0xEC) = u8(8);
    enter(c, esp, game::exe::fn::luaObject::isBoolean, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xABE);  // LuaObject_IsBoolean
    if (u8(eax) == 0) goto at64E806;
    ecx = esp + 0xA8;
    enter(c, esp, game::exe::fn::mission::yesNo, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xACE);  // LuaObject_GetBoolean
    if (u8(eax) == 1) goto at64EA95;
at64E806:
    push(c, game::exe::var::text::REPPERMANENT);  // "REPPERMANENT"
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xAE4);  // NativeString_Assign
    memory<u8>(esp + 0xEC) = u8(9);
    memory<u32>(esp + 0x10) = 1;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xAF9);  // AwardTracker_GetSingleton
    edx = esp + 0x3C;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xB05);  // AwardTracker_CopyActiveHintName
    ecx = esp + 0x18;
    push(c, ecx);
    ebp = 0xAu;
    ebx = 3;
    ecx = eax;
    memory<u32>(esp + 0xF0) = ebp;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xB26);  // NativeString_NotEqualCaseInsensitive
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    edi = ebp + 1;
    if (zero) goto at64E8AF;
    push(c, game::exe::var::text::REPAIR1STUSE);  // "REPAIR1STUSE"
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xB3B);  // NativeString_Assign
    memory<u32>(esp + 0xEC) = edi;
    memory<u32>(esp + 0x10) = 7;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xB4F);  // AwardTracker_GetSingleton
    edx = esp + 0x34;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xB5B);  // AwardTracker_CopyActiveHintName
    ecx = esp + 0x24;
    push(c, ecx);
    ebx = 0xFu;
    ecx = eax;
    memory<u32>(esp + 0xF0) = 0xCu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xB7B);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at64E8CD;
at64E8AF:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xB84);  // AwardTracker_GetSingleton
    edx = esp + 0x4C;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xB90);  // AwardTracker_CopyActiveHintName
    ebx |= 0x10u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x20) = u8(0);
    if (!zero) goto at64E8D2;
at64E8CD:
    memory<u8>(esp + 0x20) = u8(1);
at64E8D2:
    if ((u8(ebx) & 0x10u) == 0) goto at64E8E7;
    ebx &= 0xFFFFFFEFu;
    ecx = esp + 0x4C;
    memory<u32>(esp + 0x10) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xBB7);  // NativeString_DestroyStorage
at64E8E7:
    { const u8 result = u8(u8(ebx) & 8); zero = result == 0; }
    memory<u32>(esp + 0xEC) = edi;
    if (zero) goto at64E903;
    ebx &= 0xFFFFFFF7u;
    ecx = esp + 0x34;
    memory<u32>(esp + 0x10) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xBD3);  // NativeString_DestroyStorage
at64E903:
    { const u8 result = u8(u8(ebx) & 4); zero = result == 0; }
    memory<u32>(esp + 0xEC) = ebp;
    if (zero) goto at64E91F;
    ebx &= 0xFFFFFFFBu;
    ecx = esp + 0x24;
    memory<u32>(esp + 0x10) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xBEF);  // NativeString_DestroyStorage
at64E91F:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    memory<u32>(esp + 0xEC) = 9;
    if (zero) goto at64E93F;
    ebx &= 0xFFFFFFFDu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x10) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xC0F);  // NativeString_DestroyStorage
at64E93F:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esp + 0xEC) = 8;
    if (zero) goto at64E958;
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xC28);  // NativeString_DestroyStorage
at64E958:
    if (memory<u8>(esp + 0x20) == 0) goto at64E999;
    push(c, game::exe::var::text::REPPERMANENT);  // "REPPERMANENT"
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xC3D);  // NativeString_Assign
    push(c, 0);
    eax = esp + 0x28;
    push(c, eax);
    memory<u8>(esp + 0xF4) = u8(0xDu);
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xC51);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xC58);  // AwardTracker_TriggerHint
    ecx = esp + 0x24;
    memory<u8>(esp + 0xEC) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xC69);  // NativeString_DestroyStorage
at64E999:
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x64);
    enter(c, esp, game::exe::fn::other::BSP_FrontEndScreen_Close, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xC77);  // FrontEndScreen_Close
    ecx = memory<u32>(esi + 0x38);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xC83);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x94;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x38);
    memory<u32>(esp + 0x98) = x0.u[0];
    memory<u32>(esp + 0x9C) = x0.u[0];
    memory<u32>(esp + 0xA0) = x0.u[0];
    memory<u32>(esp + 0xA4) = x0.u[0];
    enter(c, esp, game::exe::fn::shared::fn_AA85B0, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xCBF);
    x0 = {};
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(esi + 0x110) = x0.u[0];
    memory<u32>(esi + 0x114) = x0.u[0];
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 8);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xCDF);
    ecx = memory<u32>(esi + 0xA4);
    edx = memory<u32>(ecx);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at64EA26;
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xCF2);
    push(c, 0);
    goto at64EA2C;
at64EA26:
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xCFA);
    push(c, 1);
at64EA2C:
    ecx = memory<u32>(esi + 0xA8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xD09);
    x0 = {};
    push(c, 0);
    push(c, 0x45u);
    memory<u32>(esi + 0x14C) = 0;
    memory<u8>(esi + 0x156) = u8(1);
    memory<u8>(esi + 0x157) = u8(0);
    memory<u32>(esi + 0x130) = x0.u[0];
    memory<u32>(esi + 0x134) = x0.u[0];
    enter(c, esp, game::exe::fn::screens::showOnLevel3, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xD3D);  // FrontEndScreens_SetLevel3Set
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    push(c, 0x19u);
    push(c, 0x18u);
    push(c, ecx);
    enter(c, esp, game::exe::fn::screens::openList, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xD4F);  // GameInputContexts_PushLevel_004d8b70
    ecx = memory<u32>(esi + 0xA0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    esp += 0x18u;
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xD61);
    ebp = memory<u32>(esp + 0x14);
at64EA95:
    ecx = esp + 0xA8;
    memory<u8>(esp + 0xEC) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xD79);  // LuaObject_Destruct
    ecx = esp + 0xBC;
    memory<u8>(esp + 0xEC) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xD8D);  // LuaObject_Destruct
    ecx = esp + 0xD0;
    memory<u32>(esp + 0xEC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xDA4);  // LuaObject_Destruct
at64EAD4:
    ecx = memory<u32>(ebp + 0x538);
    setLow(eax, memory<u8>(ecx + 0xD0));
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esi + 0xBC) = u8(0);
    memory<u8>(esi + 0xBD) = u8(0);
    memory<u8>(esi + 0xBF) = u8(0);
    memory<u8>(esi + 0xBE) = u8(0);
    if (zero) goto at64EBA3;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x5C);
    push(c, 8);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xDE0);
    if (u8(eax) == 0) goto at64EB26;
    setLow(ecx, (memory<u32>(ebp + 0x122C) == 2) ? 1 : 0);
    memory<u8>(esi + 0xBE) = u8(u8(ecx));
    goto at64EB32;
at64EB26:
    setLow(edx, memory<u8>(ebp + 0x9E5));
    memory<u8>(esi + 0xBE) = u8(u8(edx));
at64EB32:
    edi = memory<u32>(ebp + 0x48);
    if (edi == 0) goto at64EB65;
    esp = esp;
at64EB40:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x20u);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xE1B);
    if (u8(eax) == 0) goto at64EB55;
    if (memory<u8>(edi + 0x5D) != 0) goto at64EB5E;
at64EB55:
    edi = memory<u32>(edi + 0x44);
    if (edi != 0) goto at64EB40;
    goto at64EB65;
at64EB5E:
    memory<u8>(esi + 0xBF) = u8(1);
at64EB65:
    edi = ebp + 0xA20;
    ecx = edi;
    enter(c, esp, game::exe::fn::shared::fn_939F80, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xE42);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A390));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64EB87;
    memory<u8>(esi + 0xBC) = u8(1);
at64EB87:
    ecx = edi;
    enter(c, esp, game::exe::fn::shared::fn_939F70, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xE5E);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A390));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64EBA3;
    memory<u8>(esi + 0xBD) = u8(1);
at64EBA3:
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x50);
    enter(c, esp, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Resume, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xE80);  // HudWeaponGroupScreen_Resume
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x40);
    enter(c, esp, game::exe::fn::ships::BSP_HudShipScreen45_ClearTimedEntry, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xE8E);  // HudShipScreen45_ClearTimedEntry
    { const u8 left = memory<u8>(esi + 0xBD), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xB0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at64EBD6;
    push(c, 1);
    goto at64EBD8;
at64EBD6:
    push(c, 0);
at64EBD8:
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xEAA);
    { const u8 left = memory<u8>(esi + 0xBE), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xB8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at64EBF2;
    push(c, 1);
    goto at64EBF4;
at64EBF2:
    push(c, 0);
at64EBF4:
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xEC6);
    { const u8 left = memory<u8>(esi + 0xBC), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xB4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at64EC0E;
    push(c, 1);
    goto at64EC10;
at64EC0E:
    push(c, 0);
at64EC10:
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xEE2);
    { const u8 left = memory<u8>(esi + 0xBF), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xAC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at64EC2A;
    push(c, 1);
    goto at64EC2C;
at64EC2A:
    push(c, 0);
at64EC2C:
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xEFE);
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x104u);
    enter(c, esp, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xF0E);  // InputManager_GetActionHoldTime
    memory<float>(esp + 0x4C) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x105u);
    enter(c, esp, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xF22);  // InputManager_GetActionHoldTime
    memory<float>(esp + 0x18) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x11Cu);
    enter(c, esp, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xF36);  // InputManager_GetActionHoldTime
    memory<float>(esp + 0x10) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x11Du);
    enter(c, esp, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xF4A);  // InputManager_GetActionHoldTime
    memory<float>(esp + 0x20) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x126u);
    enter(c, esp, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xF5E);  // InputManager_GetActionHoldTime
    memory<float>(esp + 0x34) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x127u);
    enter(c, esp, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xF72);  // InputManager_GetActionHoldTime
    memory<float>(esp + 0x14) = float(fpu.pop());
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xF7F);  // Math_AbsFloatByRef_Provisional
    memory<float>(esp + 0x24) = float(fpu.pop());
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0xF8C);  // Math_AbsFloatByRef_Provisional
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D40));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64EED8;
    { const u32 bits = memory<u32>(esp + 0x14); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x0.f[0] > x1.f[0])) goto at64ED4E;
    fpu.push(memory<float>(esi + 0x114));
    memory<u8>(esi + 0x108) = u8(0);
    memory<float>(esp + 0x10) = float(fpu.pop());
    memory<u8>(esi + 0x109) = u8(1);
    fpu.push(memory<float>(esp + 0x10));
    memory<u8>(esi + 0x10A) = u8(0);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    memory<u32>(esi + 0x130) = x0.u[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at64ED3C;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x1 = {}; x1.u[0] = bits; }
     fpu.drop();
    memory<u32>(esi + 0x110) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED6C8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x114) = x1.u[0];
    goto at64F0EA;
at64ED3C:
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0xF4));
    memory<float>(esi + 0x114) = float(fpu.pop());
    goto at64F0EA;
at64ED4E:
    if (!(x1.f[0] > x0.f[0])) goto at64EDC2;
    { const u32 bits = memory<u32>(esi + 0x114); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A300); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(esi + 0x108) = u8(0);
    memory<u8>(esi + 0x109) = u8(1);
    memory<u8>(esi + 0x10A) = u8(0);
    memory<u32>(esp + 0x10) = x1.u[0];
    memory<u32>(esi + 0x130) = x0.u[0];
    if (carry || zero) goto at64EDAC;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x110) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3860); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x114) = x1.u[0];
    goto at64F0EA;
at64EDAC:
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xF4));
    memory<float>(esi + 0x114) = float(fpu.pop());
    goto at64F0EA;
at64EDC2:
    { const u32 bits = memory<u32>(esp + 0x34); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at64EE4C;
    { const u32 bits = memory<u32>(esi + 0x110); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A300); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(esi + 0x108) = u8(0);
    memory<u8>(esi + 0x109) = u8(1);
    memory<u8>(esi + 0x10A) = u8(0);
    memory<u32>(esp + 0x10) = x1.u[0];
    memory<u32>(esi + 0x134) = x0.u[0];
    if (carry || zero) goto at64EE2E;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x110) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED6C8); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x114) = x0.u[0];
    memory<u32>(esi + 0x130) = x1.u[0];
    goto at64F0F2;
at64EE2E:
    fpu.push(memory<float>(esp + 0x10));
    memory<u32>(esi + 0x130) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xF4));
    memory<float>(esi + 0x110) = float(fpu.pop());
    goto at64F0F2;
at64EE4C:
    if (!(x1.f[0] > x0.f[0])) goto at64F0F2;
    { const u32 bits = memory<u32>(esi + 0x110); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x2 = {}; x2.u[0] = bits; }
    { const double left = x2.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u8>(esi + 0x108) = u8(0);
    memory<u8>(esi + 0x109) = u8(1);
    memory<u8>(esi + 0x10A) = u8(0);
    memory<u32>(esp + 0x10) = x1.u[0];
    memory<u32>(esi + 0x134) = x0.u[0];
    if (carry || zero) goto at64EEBA;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE69D0); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x110) = x1.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3860); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x114) = x0.u[0];
    memory<u32>(esi + 0x130) = x1.u[0];
    goto at64F0F2;
at64EEBA:
    fpu.push(memory<float>(esp + 0x10));
    memory<u32>(esi + 0x130) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0xF4));
    memory<float>(esi + 0x110) = float(fpu.pop());
    goto at64F0F2;
at64EED8:
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x11B1);  // Math_AbsFloatByRef_Provisional
    memory<float>(esp + 0x34) = float(fpu.pop());
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x11BE);  // Math_AbsFloatByRef_Provisional
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    ecx = esp + 0x18;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
    memory<double>(esp + 0x3C) = fpu.pop();
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x11D7);  // Math_AbsFloatByRef_Provisional
    ecx = esp + 0x4C;
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x11E4);  // Math_AbsFloatByRef_Provisional
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    fpu.push(memory<double>(esp + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at64F03D;
    fpu[1] = fpu[0]; fpu.drop();
    memory<u8>(esi + 0x108) = u8(1);
     fpu.drop();
    memory<u8>(esi + 0x109) = u8(0);
    fpu.push(memory<float>(esp + 0x10));
    memory<u8>(esi + 0x10A) = u8(0);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[1] = fpu.div(fpu[1], fpu[0]);
    fpu.push(memory<float>(esi + 0x130));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esi + 0x130) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x20), fpu[0]);
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x134));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esi + 0x134) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64EFDE;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CED6C4))) goto at64EFB1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D30); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x130) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0x134) = x0.u[0];
at64EFB1:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED6C0); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esi + 0x130))) goto at64F0F2;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED6BC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x130) = x0.u[0];
    x0 = {};
    goto at64F0EA;
at64EFDE:
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CED6C4))) goto at64F008;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3D30); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x134) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0x130) = x0.u[0];
at64F008:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED6C0); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esi + 0x134))) goto at64F0F2;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED6BC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x134) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0x130) = x0.u[0];
    goto at64F0F2;
at64F03D:
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at64F072;
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    memory<u32>(esi + 0x130) = x0.u[0];
     fpu.drop();
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u8>(esi + 0x108) = u8(0);
    memory<u8>(esi + 0x109) = u8(0);
    memory<u8>(esi + 0x10A) = u8(1);
    goto at64F0EA;
at64F072:
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at64F0F2;
    if (memory<u8>(esi + 0x109) == 0) goto at64F0D6;
    ebx = esi + 0x134;
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1364);  // Math_AbsFloatByRef_Provisional
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CED6B8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F0D6;
    edi = esi + 0x130;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x137D);  // Math_AbsFloatByRef_Provisional
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CED6B8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F0D6;
    x0 = {};
    memory<u32>(ebx) = x0.u[0];
    memory<u32>(edi) = x0.u[0];
    memory<u32>(esi + 0x110) = x0.u[0];
    memory<u32>(esi + 0x114) = x0.u[0];
    goto at64F0D9;
at64F0D6:
    x0 = {};
at64F0D9:
    if (memory<u8>(esi + 0x10A) == 0) goto at64F0F2;
    memory<u32>(esi + 0x130) = x0.u[0];
at64F0EA:
    memory<u32>(esi + 0x134) = x0.u[0];
at64F0F2:
    ebx = esi + 0x134;
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x13CF);  // Math_AbsFloatByRef_Provisional
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE65D0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F139;
    ecx = esi + 0x130;
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x13EE);  // Math_AbsFloatByRef_Provisional
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE65D0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F139;
    memory<u32>(esi + 0x14C) = 0;
    goto at64F1CE;
at64F139:
    fpu.push(memory<float>(esp + 0x18));
    edi = esi + 0x130;
    ecx = edi;
    memory<double>(esp + 0x3C) = fpu.pop();
    enter(c, esp, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x141E);  // Math_AbsFloatByRef_Provisional
    fpu.push(memory<double>(esp + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F194;
    fpu.push(memory<float>(ebx));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE65D0));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at64F17C;
     fpu.drop();
    memory<u32>(esi + 0x14C) = 1;
    goto at64F1CE;
at64F17C:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CED6B0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F1CE;
    memory<u32>(esi + 0x14C) = 4;
    goto at64F1CE;
at64F194:
    fpu.push(memory<float>(edi));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE65D0));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at64F1B8;
     fpu.drop();
    memory<u32>(esi + 0x14C) = 3;
    goto at64F1CE;
at64F1B8:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CED6B0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F1CE;
    memory<u32>(esi + 0x14C) = 2;
at64F1CE:
    ecx = memory<u32>(esi + 0x90);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x14AD);
    ecx = memory<u32>(esi + 0x94);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x14BC);
    ecx = memory<u32>(esi + 0x98);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x14CB);
    ecx = memory<u32>(esi + 0x9C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x14DA);
    ecx = memory<u32>(esi + 0xA0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x14E9);
    eax = memory<u32>(esi + 0x14C);
    { const u32 left = eax, right = 2, result = u32(left - right); zero = result == 0; }
    push(c, 1);
    if (!zero) goto at64F24A;
    ecx = memory<u32>(esi + 0x90);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1503);
    ecx = memory<u32>(esi + 0xC0);
    push(c, 1);
    push(c, game::exe::var::text::ingame_repair_armament);  // "ingame.repair_armament"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1515);  // GuiText_SetLocalisedCString
    goto at64F39A;
at64F24A:
    if (eax != 4) goto at64F273;
    ecx = memory<u32>(esi + 0x98);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x152C);
    ecx = memory<u32>(esi + 0xC0);
    push(c, 1);
    push(c, game::exe::var::text::ingame_repair_water);  // "ingame.repair_water"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x153E);  // GuiText_SetLocalisedCString
    goto at64F39A;
at64F273:
    if (eax != 1) goto at64F2C4;
    ecx = memory<u32>(esi + 0x9C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1555);
    ecx = memory<u32>(game::exe::var::playerObject);
    ecx = memory<u32>(ecx + 0x538);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 8);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x156A);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0xC0);
    push(c, 1);
    if (zero) goto at64F2B5;
    push(c, game::exe::var::text::ingame_repair_periscope);  // "ingame.repair_periscope"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1580);  // GuiText_SetLocalisedCString
    goto at64F39A;
at64F2B5:
    push(c, game::exe::var::text::ingame_repair_engine);  // "ingame.repair_engine"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x158F);  // GuiText_SetLocalisedCString
    goto at64F39A;
at64F2C4:
    if (eax != 3) goto at64F2ED;
    ecx = memory<u32>(esi + 0x94);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x15A6);
    ecx = memory<u32>(esi + 0xC0);
    push(c, 1);
    push(c, game::exe::var::text::ingame_repair_fire);  // "ingame.repair_fire"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x15B8);  // GuiText_SetLocalisedCString
    goto at64F39A;
at64F2ED:
    ecx = memory<u32>(esi + 0xA0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x15CA);
    ecx = memory<u32>(esi + 0xC0);
    push(c, 1);
    push(c, game::exe::var::text::ingame_repair_body);  // "ingame.repair_body"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x15DC);  // GuiText_SetLocalisedCString
    goto at64F39A;
at64F311:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0xEFu);
    enter(c, esp, game::exe::fn::camera::BSP_InputAction_WasReleasedThisFrame, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x15F1);  // InputAction_WasReleasedThisFrame
    if (u8(eax) == 0) goto at64F39A;
    if (memory<u8>(esi + 0x156) == 0) goto at64F39A;
    ecx = memory<u32>(esi + 0x14C);
    push(c, ecx);
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::network::BSP_SessionMessage160_Construct, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x160E);  // SessionMessage160_Construct
    ecx = memory<u32>(game::exe::var::playerObject);
    push(c, 0);
    push(c, 7);
    push(c, eax);
    memory<u32>(esp + 0xF8) = 0xEu;
    enter(c, esp, game::exe::fn::message::sendToHost, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1629);  // Session_RouteMessage
    x0 = {};
    memory<u8>(esi + 0x156) = u8(0);
    memory<u8>(esi + 0x157) = u8(1);
    memory<u32>(esi + 0x158) = x0.u[0];
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0xA8);
    memory<u32>(esp + 0xEC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::hudHintsScreen::dismiss, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x165E);  // HudHintsScreen_Dismiss
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1663);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_AwardTracker_FinishActiveHint, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x166A);  // AwardTracker_FinishActiveHint
at64F39A:
    if (memory<u8>(esi + 0xBC) != 0) goto at64F3C2;
    if (memory<u8>(esi + 0xBE) != 0) goto at64F3C2;
    if (memory<u8>(esi + 0xBD) != 0) goto at64F3C2;
    if (memory<u8>(esi + 0xBF) == 0) goto at64F490;
at64F3C2:
    if (memory<u8>(esi + 0x118) == 0) goto at64F3DC;
    fpu.push(memory<float>(esp + 0xF4));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x10C));
    goto at64F3ED;
at64F3DC:
    fpu.push(memory<float>(esi + 0x10C));
    fpu.push(memory<float>(esp + 0xF4));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
at64F3ED:
    memory<float>(esi + 0x10C) = float(fpu.pop());
    { const u32 bits = memory<u32>(esi + 0x10C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_CE3E18); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x24) = x0.u[0];
    if (carry || zero) goto at64F411;
    memory<u8>(esi + 0x118) = u8(0);
at64F411:
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F428;
    memory<u8>(esi + 0x118) = u8(1);
at64F428:
    ecx = memory<u32>(esi + 0xAC);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x54);
    edx = esp + 0x3C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x170A);
    { const u32 bits = memory<u32>(esi + 0x10C); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0xAC);
    memory<u32>(esp + 0x48) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x50);
    eax = esp + 0x3C;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x172A);
    ecx = memory<u32>(esi + 0xB0);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x50);
    edx = esp + 0x3C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x173C);
    ecx = memory<u32>(esi + 0xB4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x50);
    eax = esp + 0x3C;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x174E);
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x50);
    edx = esp + 0x3C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1760);
at64F490:
    ecx = memory<u32>(game::exe::var::playerObject);
at64F496:
    if (memory<u8>(esi + 0x157) == 0) goto at64F633;
at64F4A3:
    ecx = memory<u32>(esi + 0x38);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x54);
    eax = esp + 0x3C;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1782);
    fpu.push(memory<float>(esi + 0x158));
    fpu.push(memory<float>(esp + 0xF4));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esi + 0x158) = float(fpu[0]);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F4F1;
    fpu.push(memory<float>(esp + 0x48));
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x48) = float(fpu.pop());
    goto at64F4F3;
at64F4F1:
     fpu.drop();
at64F4F3:
    x0 = {};
    if (!(x0.f[0] >= memory<float>(esp + 0x48))) goto at64F512;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = esi;
    memory<u32>(esp + 0x48) = x0.u[0];
    enter(c, esp, game::exe::fn::ships::BSP_HudShipScreen_CloseOrderMenu, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x17E2);  // HudShipScreen_CloseOrderMenu
at64F512:
    ecx = memory<u32>(esi + 0x38);
    eax = esp + 0x3C;
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::fn_AA85B0, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x17EF);
    if (memory<u8>(esi + 0x120) == 0) goto at64F53D;
    fpu.push(memory<float>(esp + 0xF4));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CED5D8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x11C));
    goto at64F552;
at64F53D:
    fpu.push(memory<float>(esi + 0x11C));
    fpu.push(memory<float>(esp + 0xF4));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CED5D8));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
at64F552:
    memory<float>(esi + 0x11C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x11C));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CED5D0));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F579;
    memory<u8>(esi + 0x120) = u8(0);
at64F579:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x18))) goto at64F58F;
    memory<u8>(esi + 0x120) = u8(1);
at64F58F:
    ecx = memory<u32>(esi + 0x90);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x54);
    eax = esp + 0x24;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1871);
    ecx = memory<u32>(eax);
    { const u32 bits = memory<u32>(esi + 0x11C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x3C) = ecx;
    edx = memory<u32>(eax + 4);
    memory<u32>(esp + 0x40) = edx;
    ecx = memory<u32>(eax + 8);
    memory<u32>(esp + 0x44) = ecx;
    edx = memory<u32>(eax + 0xC);
    ecx = memory<u32>(esi + 0x90);
    memory<u32>(esp + 0x48) = edx;
    memory<u32>(esp + 0x48) = x0.u[0];
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x50);
    edx = esp + 0x3C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x18AC);
    ecx = memory<u32>(esi + 0x94);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x50);
    eax = esp + 0x3C;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x18BE);
    ecx = memory<u32>(esi + 0x98);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x50);
    edx = esp + 0x3C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x18D0);
    ecx = memory<u32>(esi + 0x9C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x50);
    eax = esp + 0x3C;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x18E2);
    ecx = memory<u32>(esi + 0xA0);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x50);
    edx = esp + 0x3C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x18F4);
    { const u8 left = memory<u8>(esi + 0x157), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(game::exe::var::playerObject);
    if (!zero) goto at64F665;
at64F633:
    if (memory<u8>(esi + 0x156) != 0) goto at64F665;
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0x64);
    if (memory<u8>(eax + 0x81) != 0) goto at64F665;
    if (memory<u8>(eax + 0x82) != 0) goto at64F665;
    ecx = memory<u32>(edx + 0x50);
    enter(c, esp, game::exe::fn::weaponGroups::suspend, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x192F);  // HudWeaponGroupScreen_Suspend
    ecx = memory<u32>(game::exe::var::playerObject);
at64F665:
    if (ecx == 0) goto at64FD24;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 6);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1946);
    if (u8(eax) == 0) goto at64FD24;
    ecx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 8);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x195D);
    ecx = memory<u32>(esi + 0xD4);
    edx = memory<u32>(ecx);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at64F6A4;
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1970);
    push(c, 0);
    goto at64F6AA;
at64F6A4:
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1978);
    push(c, 1);
at64F6AA:
    ecx = memory<u32>(esi + 0xC4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1987);
    ecx = memory<u32>(game::exe::var::playerObject);
    eax = u32(::ships::vehicleRepair(pointer<void>(ecx)).first);
    if (eax != 0) goto at64F6D3;
    memory<u32>(esi + 0x150) = 0xFFFFFFFFu;
    goto at64F726;
at64F6D3:
    if (eax != 4) goto at64F6E4;
    memory<u32>(esi + 0x150) = 0;
    goto at64F726;
at64F6E4:
    if (eax != 3) goto at64F6F5;
    memory<u32>(esi + 0x150) = 1;
    goto at64F726;
at64F6F5:
    if (eax != 5) goto at64F706;
    memory<u32>(esi + 0x150) = 2;
    goto at64F726;
at64F706:
    if (eax != 1) goto at64F717;
    memory<u32>(esi + 0x150) = 2;
    goto at64F726;
at64F717:
    if (eax != 2) goto at64F726;
    memory<u32>(esi + 0x150) = 3;
at64F726:
    edi = 0;
    ebx = esi + 0xD8;
    edi = edi;
at64F730:
    ecx = memory<u32>(ebx);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x54);
    eax = esp + 0x94;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1A11);
    if (edi != memory<u32>(esi + 0x150)) goto at64F774;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0xA0))) goto at64F7A0;
    fpu.push(memory<float>(esp + 0xF4));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xA0));
    memory<float>(esp + 0xA0) = float(fpu.pop());
    goto at64F7A9;
at64F774:
    { const u32 bits = memory<u32>(esp + 0xA0); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at64F7A0;
    fpu.push(memory<float>(esp + 0xA0));
    fpu.push(memory<float>(esp + 0xF4));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0xA0) = float(fpu.pop());
    goto at64F7A9;
at64F7A0:
    memory<u32>(esp + 0xA0) = x0.u[0];
at64F7A9:
    ecx = memory<u32>(ebx);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x50);
    edx = esp + 0x94;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1A8A);
    edi += 1;
    ebx += 4;
    if (s32(edi) < 4) goto at64F730;
    ebx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 8);
    ecx = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1AAE);
    if (u8(eax) == 0) goto at64F8DA;
    enter(c, esp, game::exe::fn::settings::get, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1ABB);  // GameSettings_GetSingleton
    fpu.push(memory<float>(ebx + 0x125C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    edi = eax;
    enter(c, esp, game::exe::fn::settings::get, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1ACC);  // GameSettings_GetSingleton
    fpu.push(memory<float>(edi + 0x4C4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x24));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x4C4));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at64F8C4;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CED5D0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64F8C6;
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1B13);
    { const u8 left = memory<u8>(esi + 0x188), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xF0);
    if (zero) goto at64F876;
    fpu.push(1.0);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1B41);  // GuiWidget_SetQuadFloats
    goto at64FA7E;
at64F876:
    push(c, 2);
    enter(c, esp, game::exe::fn::hud::BSP_GuiTimedEntry_GetOrCreate, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1B4D);  // GuiTimedEntry_GetOrCreate
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    if (!(x1.f[0] > x0.f[0])) goto at64F8A5;
    x0 = x1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FA7E;
at64F8A5:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at64F8B5;
    x0 = x1;
at64F8B5:
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FA7E;
at64F8C4:
     fpu.drop();
at64F8C6:
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1BA5);
    goto at64FA7E;
at64F8DA:
    x0 = {};
    ebx = 0;
    memory<u32>(esp + 0x18) = x0.u[0];
    ebp = 0;
at64F8E7:
    enter(c, esp, game::exe::fn::settings::get, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1BBC);  // GameSettings_GetSingleton
    edx = memory<u32>(eax + 0x3E8);
    eax += 0x3E4u;
    if (edx == 0) goto at64F9C8;
    ecx = memory<u32>(eax + 8);
    ecx -= edx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx >= eax) goto at64F9C8;
    enter(c, esp, game::exe::fn::settings::get, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1BF2);  // GameSettings_GetSingleton
    edi = eax;
    eax = memory<u32>(edi + 0x3E8);
    edi += 0x3E4u;
    if (eax == 0) goto at64F94E;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at64F953;
at64F94E:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1C23);  // LIBCRT_unmatched_00bf6713
at64F953:
    ecx = memory<u32>(edi + 4);
    eax = ecx + ebp + 4;
    eax = memory<u32>(eax + 4);
    if (eax == 0) goto at64F9BD;
    push(c, game::exe::var::text::EngineJam);  // "EngineJam"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1C3C);  // __stricmp
    esp += 8;
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at64F9BD;
    enter(c, esp, game::exe::fn::settings::get, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1C4D);  // GameSettings_GetSingleton
    edi = eax;
    eax = memory<u32>(edi + 0x3E8);
    edi += 0x3E4u;
    if (eax == 0) goto at64F9A9;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at64F9AE;
at64F9A9:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1C7E);  // LIBCRT_unmatched_00bf6713
at64F9AE:
    edx = memory<u32>(edi + 4);
    { const u32 bits = memory<u32>(edx + ebp + 0xC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
at64F9BD:
    ebx += 1;
    ebp += 0x14u;
    goto at64F8E7;
at64F9C8:
    ecx = memory<u32>(esp + 0x20);
    ecx += 0xA20u;
    enter(c, esp, game::exe::fn::planes::BSP_RepairTask_EngineJamSeconds, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1CA7);  // RepairTask_EngineJamSeconds
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x18));
    ecx = memory<u32>(esi + 0xF0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64FA76;
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1CCE);
    { const u8 left = memory<u8>(esi + 0x188), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xF0);
    if (zero) goto at64FA2E;
    fpu.push(1.0);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1CFC);  // GuiWidget_SetQuadFloats
    goto at64FA7A;
at64FA2E:
    push(c, 2);
    enter(c, esp, game::exe::fn::hud::BSP_GuiTimedEntry_GetOrCreate, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1D05);  // GuiTimedEntry_GetOrCreate
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    if (!(x1.f[0] > x0.f[0])) goto at64FA5A;
    x0 = x1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FA7A;
at64FA5A:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at64FA6A;
    x0 = x1;
at64FA6A:
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FA7A;
at64FA76:
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1D4A);
at64FA7A:
    ebx = memory<u32>(esp + 0x20);
at64FA7E:
    fpu.push(::ships::vehicleRepair(pointer<void>(ebx)).waterSum);
    edi = ebx + 0xA20;
    ecx = edi;
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_939F80, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1D65);
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x24));
    ecx = memory<u32>(esi + 0xE8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64FB34;
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1D8C);
    { const u8 left = memory<u8>(esi + 0x188), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xE8);
    if (zero) goto at64FAEC;
    fpu.push(1.0);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1DBA);  // GuiWidget_SetQuadFloats
    goto at64FB38;
at64FAEC:
    push(c, 2);
    enter(c, esp, game::exe::fn::hud::BSP_GuiTimedEntry_GetOrCreate, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1DC3);  // GuiTimedEntry_GetOrCreate
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    if (!(x1.f[0] > x0.f[0])) goto at64FB18;
    x0 = x1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FB38;
at64FB18:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at64FB28;
    x0 = x1;
at64FB28:
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FB38;
at64FB34:
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1E08);
at64FB38:
    fpu.push(::ships::vehicleRepair(pointer<void>(ebx)).fireSum);
    ecx = edi;
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, game::exe::fn::shared::fn_939F70, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1E19);
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x24));
    ecx = memory<u32>(esi + 0xEC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A238));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64FBE8;
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1E40);
    { const u8 left = memory<u8>(esi + 0x188), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xEC);
    if (zero) goto at64FBA0;
    fpu.push(1.0);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1E6E);  // GuiWidget_SetQuadFloats
    goto at64FBEC;
at64FBA0:
    push(c, 2);
    enter(c, esp, game::exe::fn::hud::BSP_GuiTimedEntry_GetOrCreate, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1E77);  // GuiTimedEntry_GetOrCreate
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    if (!(x1.f[0] > x0.f[0])) goto at64FBCC;
    x0 = x1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FBEC;
at64FBCC:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at64FBDC;
    x0 = x1;
at64FBDC:
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FBEC;
at64FBE8:
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1EBC);
at64FBEC:
    edi = memory<u32>(ebx + 0x48);
    { const u32 result = u32(edi); zero = result == 0; }
    x0 = {};
    memory<u32>(esp + 0x10) = x0.u[0];
    if (zero) goto at64FD15;
    ebx = 1;
at64FC05:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 4);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1EE0);
    if (u8(eax) == 0) goto at64FC75;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0xFu);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1EEF);
    if (u8(eax) != 0) goto at64FC75;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x20u);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1EFE);
    if (u8(eax) == 0) goto at64FC75;
    eax = memory<u32>(edi + 0x3F4);
    if (memory<u32>(eax + 0x80) == ebx) goto at64FC75;
    if (memory<u8>(edi + 0x378) == 0) goto at64FC75;
    fpu.push(memory<float>(edi + 0x36C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x370));
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    fpu.push(memory<float>(esp + 0x10));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at64FC73;
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at64FC75;
at64FC73:
     fpu.drop();
at64FC75:
    edi = memory<u32>(edi + 0x44);
    if (edi != 0) goto at64FC05;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A238))) goto at64FD15;
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1F6D);
    { const u8 left = memory<u8>(esi + 0x188), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xF4);
    if (zero) goto at64FCCD;
    fpu.push(1.0);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1F9B);  // GuiWidget_SetQuadFloats
    goto at64FD24;
at64FCCD:
    push(c, 2);
    enter(c, esp, game::exe::fn::hud::BSP_GuiTimedEntry_GetOrCreate, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1FA4);  // GuiTimedEntry_GetOrCreate
    x1 = {};
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at64FCF9;
    x0 = x1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FD24;
at64FCF9:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at64FD09;
    x0 = x1;
at64FD09:
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x1.u[0];
    goto at64FD24;
at64FD15:
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x1FF4);
at64FD24:
    eax = memory<u32>(esi + 0x184);
    if (eax == 0) goto at64FD3B;
    ecx = eax + 0xA20;
    enter(c, esp, game::exe::fn::shared::fn_939F70, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x2009);
     fpu.drop();
at64FD3B:
    eax = memory<u32>(esi + 0x184);
    if (eax == 0) goto at64FD52;
    ecx = eax + 0xA20;
    enter(c, esp, game::exe::fn::shared::fn_939F80, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x2020);
     fpu.drop();
at64FD52:
    if (memory<u32>(esi + 0x184) == 0) goto at64FD68;
    ecx = esi;
    enter(c, esp, game::exe::fn::ships::BSP_HudShipScreen45_UpdateDirIcon, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x2032);  // HudShipScreen45_UpdateDirIcon
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at64FD71;
at64FD68:
    x0 = {};
    memory<u32>(esp + 0x10) = x0.u[0];
at64FD71:
    fpu.push(memory<float>(esi + 0x128));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at64FDB7;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(esi + 0x128) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A328));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x12C));
    memory<float>(esi + 0x12C) = float(fpu.pop());
    goto at64FDBB;
at64FDB7:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at64FDBB:
    { const u32 bits = memory<u32>(esi + 0x12C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at64FFA3;
    ecx = memory<u32>(game::exe::var::timer);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x20B1);
    ecx = memory<u32>(game::exe::var::data::data_E19808);
    ecx += 0x21u;
    { const u32 result = u32(ecx); less = s32(result) < 0; }
    memory<u32>(esp + 0x24) = ecx;
    fpu.push(memory<s32>(esp + 0x24));
    if (!less) goto at64FDFC;
    fpu[0] = fpu.add(fpu[0], memory<float>(game::exe::var::rdata::rdata_CE3978));
at64FDFC:
    fpu.push(double(memory<int64_t>(eax)));
    fpu.push(double(memory<int64_t>(eax + 8)));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64FFA3;
    ecx = memory<u32>(game::exe::var::timer);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    enter(c, esp, eax, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x2100);
    fpu.push(double(memory<int64_t>(eax)));
    fpu.push(double(memory<int64_t>(eax + 8)));
    { const u32 bits = memory<u32>(esi + 0x12C); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    memory<u16>(esp + 0x20) = c.cw;
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    eax = memory<u16>(esp + 0x20);
    eax |= 0xC00u;
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE47A0));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<u32>(esp + 0x24) = eax;
    c.cw = memory<u16>(esp + 0x24);
    memory<u32>(esp + 0x24) = x0.u[0];
    memory<u64>(esp + 0x3C) = fpu.whole64(fpu.pop());
    ecx = memory<u32>(esp + 0x3C);
    memory<u32>(game::exe::var::data::data_E19808) = ecx;
    c.cw = memory<u16>(esp + 0x20);
    if (carry || zero) goto at64FE95;
    memory<u32>(esp + 0x10) = 0xFFFFFFFFu;
    goto at64FEAA;
at64FE95:
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x10) = 1;
    if (!carry && !zero) goto at64FEAA;
    memory<u32>(esp + 0x10) = 0;
at64FEAA:
    fpu.push(memory<s32>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x24));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at64FECE;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    goto at64FED0;
at64FECE:
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
at64FED0:
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC0));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF6120));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64FF42;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF6120); x0 = {}; x0.u[0] = bits; }
at64FEFA:
    memory<u32>(esp + 0x10) = x0.u[0];
at64FF00:
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = std::fabs(fpu[0]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x18) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF6118));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at64FF5D;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    goto at64FF71;
at64FF42:
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF6110); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at64FEFA;
    memory<u32>(esp + 0x10) = x1.u[0];
    goto at64FF00;
at64FF5D:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at64FF6B;
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    goto at64FF71;
at64FF6B:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
at64FF71:
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D28));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D20));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x124));
    memory<float>(esi + 0x124) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF6108));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x12C) = float(fpu.pop());
at64FFA3:
    eax = memory<u32>(esi + 0x184);
    if (eax == 0) goto at6500C1;
    ecx = memory<u32>(eax + 0x1018);
    enter(c, esp, game::exe::fn::body::axisSpeed, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x228C);  // UnitController_GetBodyAxisSpeed
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF6100));
    ecx = memory<u32>(esi + 0x78);
    esp -= 8;
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xFC));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudDigitGauge_Update, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x22B3);  // HudDigitGauge_Update
    if (memory<u8>(esi + 0x105) == 0) goto at65000A;
    fpu.push(memory<float>(esp + 0xF4));
    edx = memory<u32>(esi + 0x184);
    x0.f[0] = float(::units::stateOf(edx).launch.catapultStock);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    goto at650080;
at65000A:
    if (memory<u8>(esi + 0x106) == 0) goto at65005C;
    ecx = memory<u32>(esi + 0x184);
    { const u32 bits = memory<u32>(ecx + 0x1124); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at650040;
    fpu.push(memory<float>(esp + 0xF4));
    eax = 0;
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    goto at65007C;
at650040:
    eax = memory<u32>(ecx + 0x538);
    fpu.push(memory<float>(esp + 0xF4));
    eax = memory<u32>(eax + 0x790);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    goto at65007C;
at65005C:
    if (memory<u8>(esi + 0x104) == 0) goto at65008D;
    ecx = memory<u32>(esi + 0x184);
    fpu.push(memory<float>(esp + 0xF4));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Unit_CountDevices25Ready, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x234B);  // Unit_CountDevices25Ready
    push(c, ecx);
at65007C:
    x0.f[0] = float(s32(eax));
at650080:
    ecx = memory<u32>(esi + 0x7C);
    memory<u32>(esp) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_HudDigitGauge_Update, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x235D);  // HudDigitGauge_Update
at65008D:
    if (memory<u8>(esi + 0x107) == 0) goto at6500C1;
    ecx = memory<u32>(esi + 0x184);
    fpu.push(memory<float>(esp + 0xF4));
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::weapons::BSP_Unit_TorpedoStockTotal, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x237C);  // Unit_TorpedoStockTotal
    push(c, ecx);
    ecx = memory<u32>(esi + 0x80);
    x0.f[0] = float(s32(eax));
    memory<u32>(esp) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_HudDigitGauge_Update, game::exe::fn::ships::BSP_HudShipScreen45_Update + 0x2391);  // HudDigitGauge_Update
at6500C1:
    memory<u8>(esi + 0x188) = u8(0);
at6500C8:
    ecx = memory<u32>(esp + 0xE4);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0xE0u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::BSP_HudShipScreen45_Update), "auto_ships", "HudShipScreen45_Update", enter_64DD30},
};
const bool installed = install(rows);
}  // namespace
}
