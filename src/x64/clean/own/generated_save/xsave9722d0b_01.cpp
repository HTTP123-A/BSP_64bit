// xsave9722d0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave9722d0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsave9722d0b {
namespace {
// 9722D0
// to be polished: plain form, because: plain form asked for
void enter_9722D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp -= 0x7E4u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    ecx = memory<u32>(esp + 0x7FC);
    eax = memory<u32>(edi);
    eax = memory<u32>(eax + 4);
    esi = edx;
    edx = memory<u32>(esp + 0x7F8);
    push(c, ecx);
    push(c, edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::saved::loadNumbers + 0x27);
    eax = esp + 0x20;
    ecx = 0xF9u;
at972300:
    memory<u32>(eax) = 0xFFFFFFFFu;
    eax += 8;
    ecx -= 1;
    if (s32(ecx) >= 0) goto at972300;
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x18);
    eax = esp + 0x20;
    ebx = 0;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x7F4) = ebx;
    enter(c, esp, edx, game::exe::fn::saved::loadNumbers + 0x55);
    if (s32(memory<u32>(esp + 0x7F0)) <= s32(ebx)) goto at972377;
    ebp = esi + 4;
    esi = esp + 0x20;
at972335:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    ecx = esp + 0x18;
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x10);
    push(c, eax);
    push(c, ecx);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::saved::loadNumbers + 0x87);
    eax = esp + 0x10;
    push(c, eax);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::fn_971250, game::exe::fn::saved::loadNumbers + 0x98);
    ebx += 1;
    esi += 8;
    if (s32(ebx) < s32(memory<u32>(esp + 0x7F0))) goto at972335;
at972377:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 8);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::saved::loadNumbers + 0xB0);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x7E4u;
    c.esp = esp + 0xC; return;
}

// 972390
// to be polished: plain form, because: plain form asked for
void enter_972390(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp -= 0x7E4u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    ecx = memory<u32>(esp + 0x7FC);
    eax = memory<u32>(edi);
    eax = memory<u32>(eax + 4);
    esi = edx;
    edx = memory<u32>(esp + 0x7F8);
    push(c, ecx);
    push(c, edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::files::BSP_ArchiveReader_LoadBoolSet + 0x27);
    eax = esp + 0x20;
    ecx = 0xF9u;
at9723C0:
    memory<u32>(eax) = 0xFFFFFFFFu;
    eax += 8;
    ecx -= 1;
    if (s32(ecx) >= 0) goto at9723C0;
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x18);
    eax = esp + 0x20;
    ebx = 0;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x7F4) = ebx;
    enter(c, esp, edx, game::exe::fn::files::BSP_ArchiveReader_LoadBoolSet + 0x55);
    if (s32(memory<u32>(esp + 0x7F0)) <= s32(ebx)) goto at972437;
    ebp = esi + 4;
    esi = esp + 0x20;
at9723F5:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 3;
    ecx = esp + 0x1B;
    memory<u32>(eax + 4) = ecx;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x10);
    push(c, eax);
    push(c, ecx);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::files::BSP_ArchiveReader_LoadBoolSet + 0x87);
    eax = esp + 0x13;
    push(c, eax);
    ecx = esp + 0x18;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::save::fn_971310, game::exe::fn::files::BSP_ArchiveReader_LoadBoolSet + 0x98);
    ebx += 1;
    esi += 8;
    if (s32(ebx) < s32(memory<u32>(esp + 0x7F0))) goto at9723F5;
at972437:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 8);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::files::BSP_ArchiveReader_LoadBoolSet + 0xB0);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x7E4u;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::saved::loadNumbers), "auto_save", "ArchiveReader_LoadIntSet", enter_9722D0},
    {s32(game::exe::fn::files::BSP_ArchiveReader_LoadBoolSet), "auto_save", "ArchiveReader_LoadBoolSet", enter_972390},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009722D0 = &::game::xsave9722d0b::enter_9722D0; extern "C" void k3_009722D0(x32::Cpu& c) { k3a_009722D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00972390 = &::game::xsave9722d0b::enter_972390; extern "C" void k3_00972390(x32::Cpu& c) { k3a_00972390(c); }   // K3 direct target (batch 6: adapter of this module)
