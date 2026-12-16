// xweapons6e43a0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e43a0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons6e43a0_lc5 {
namespace {
// 6E6E80
// to be polished: plain form, because: plain form asked for
void enter_6E6E80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool carry = false;
    push(c, ecx);
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(esp + 0x10);
    push(c, edi);
    esp -= 8;
    edi = ecx;
    eax = esp;
    memory<u32>(eax) = 5;
    memory<u32>(esp + 0x14) = esp;
    ecx = edi + 8;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bbv;  // "bbv"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x1C) = esp;
    enter(c, esp, eax, game::exe::fn::saved::writeFlight + 0x3E);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 5;
    memory<u32>(esp + 0x1C) = esp;
    ecx = edi + 0x38;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bberror;  // "bberror"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, eax, game::exe::fn::saved::writeFlight + 0x72);
    edx = memory<u32>(esi);
    ecx = game::exe::var::text::owner;  // "owner"
    eax = 0;
    push(c, ecx);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::saved::writeFlight + 0x84);
    ebx = memory<u16>(edi + 0xB0);
    esp -= 8;
    eax = esp;
    ebx = u16(ebx);
    edx = game::exe::var::text::id;
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0xAE);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0xB7);
    esp -= 0x18u;
    ebx = esp;
    eax = edi + 0xB4;
    memory<u32>(esp + 0x2C) = esp;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_ObserverMember9348_CopyConstruct, game::exe::fn::saved::writeFlight + 0xCE);  // ObserverMember9348_CopyConstruct
    esp -= 8;
    eax = esp;
    memory<u32>(ebx) = game::exe::vtable::TargetWatcher;
    ecx = esi;
    memory<u32>(esp + 0x34) = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::collOwner;  // "collOwner"
    enter(c, esp, game::exe::fn::other::BSP_SaveWriter_WriteObserverRef9348, game::exe::fn::saved::writeFlight + 0xF1);  // SaveWriter_WriteObserverRef9348
    { const u32 bits = memory<u32>(edi + 0x94); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x1C) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::ownerTime;  // "ownerTime"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, eax, game::exe::fn::saved::writeFlight + 0x12C);
    ebx = memory<u32>(edi + 0x14);
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::ownerType;  // "ownerType"
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0x14F);
    ecx = memory<u32>(edi + 0x18);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(esp + 0x1C) = esp;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::partyIndex;  // "partyIndex"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0x183);
    ecx = memory<u32>(edi + 0x1C);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(esp + 0x1C) = esp;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::playerIndex;  // "playerIndex"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0x1B7);
    setLow(ecx, memory<u8>(edi + 0x20));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(esp + 0x1C) = esp;
    memory<u32>(eax) = 3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::hitAnything;  // "hitAnything"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0x1EB);
    setLow(ecx, memory<u8>(edi + 0x44));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(esp + 0x1C) = esp;
    memory<u32>(eax) = 3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::underWater;  // "underWater"
    eax = memory<u32>(esi);
    memory<u32>(esp + 0x24) = esp;
    ecx = esi;
    edx = memory<u32>(eax + 0xC);
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0x21F);
    { const u32 bits = memory<u32>(edi + 0x54); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x1C) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::flyTime;  // "flyTime"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0x257);
    { const u32 bits = memory<u32>(edi + 0x58); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x1C) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::penetration;  // "penetration"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0x28F);
    { const u32 bits = memory<u32>(edi + 0xD0); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x1C) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::hitDamageMul;  // "hitDamageMul"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, edx, game::exe::fn::saved::writeFlight + 0x2CA);
    eax = memory<u32>(edi + 0x28);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE186ECu) != 0) goto at6E716B;
    ecx = memory<u32>(edi + 0x24);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE186ECu) != 0) goto at6E716B;
    setLow(ecx, 0);
    goto at6E716D;
at6E716B:
    setLow(ecx, 1);
at6E716D:
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x1C) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::tracers;  // "tracers"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, eax, game::exe::fn::saved::writeFlight + 0x31E);
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::saved::writeFlight), "lanec_weapons", "BulletBase_WriteState", enter_6E6E80},
};
const bool installed = install(rows);
}  // namespace
}
