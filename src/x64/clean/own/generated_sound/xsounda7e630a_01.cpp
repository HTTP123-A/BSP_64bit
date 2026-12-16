// xsounda7e630a_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7e630a_calls.h"
#include "../auto/plain_support.h"

namespace game::xsounda7e630a {
namespace {
// A7E630
// to be polished: plain form, because: plain form asked for
void enter_A7E630(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4], &x5 = c.x[5];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x58u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    ecx = memory<u32>(game::exe::var::timer);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    enter(c, esp, edx, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x16);
    ecx = memory<u32>(eax + 8);
    ebx = memory<u32>(eax);
    ebp = memory<u32>(eax + 4);
    edx = memory<u32>(eax + 0xC);
    esi = edi + 0x118;
    push(c, esi);
    eax = esp + 0x4C;
    memory<u32>(esp + 0x64) = ecx;
    push(c, eax);
    ecx = esp + 0x60;
    memory<u32>(esp + 0x60) = ebx;
    memory<u32>(esp + 0x64) = ebp;
    memory<u32>(esp + 0x6C) = edx;
    enter(c, esp, game::exe::fn::other::BSP_Timestamp_Subtract, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x46);  // Timestamp_Subtract
    fpu.push(double(memory<int64_t>(eax)));
    fpu.push(double(memory<int64_t>(eax + 8)));
    ecx = memory<u32>(esp + 0x60);
    edx = memory<u32>(esp + 0x64);
    memory<u32>(esi) = ebx;
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(esi + 4) = ebp;
    memory<u32>(esi + 8) = ecx;
    memory<u32>(esi + 0xC) = edx;
    ecx = memory<u32>(game::exe::var::mission::dialogs);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<float>(esp + 0x10) = float(fpu.pop());
    if (zero) goto atA7E6AD;
    eax = memory<u32>(ecx);
    fpu.push(memory<float>(esp + 0x10));
    edx = memory<u32>(eax + 4);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x7D);
atA7E6AD:
    ecx = memory<u32>(edi + 0x44);
    eax = esp + 0x14;
    push(c, eax);
    push(c, ecx);
    memory<u32>(esp + 0x1C) = 0;
    enter(c, esp, game::exe::fn::sound::fn_A4C296, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x93);
    if (memory<u8>(edi + 0x69) != 0) goto atA7EA18;
    { const u32 bits = memory<u32>(esp + 0x70); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x74); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esp + 0x78); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(edi + 0xB8); x3 = {}; x3.u[0] = bits; }
    { const u32 bits = memory<u32>(edi + 0xBC); x4 = {}; x4.u[0] = bits; }
    { const u32 bits = memory<u32>(edi + 0xC0); x5 = {}; x5.u[0] = bits; }
    memory<u32>(esp + 0x18) = x2.u[0];
    edx = memory<u32>(esp + 0x18);
    memory<u32>(esp + 0x18) = x1.u[0];
    eax = memory<u32>(esp + 0x18);
    edx &= 0x7FFFFFFFu;
    eax &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x1C) = edx;
    memory<u32>(esp + 0x18) = eax;
    fpu.push(memory<float>(esp + 0x18));
    memory<u32>(esp + 0x70) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C));
    ecx = memory<u32>(esp + 0x70);
    ecx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x20) = ecx;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x20));
    memory<u32>(esp + 0x70) = x3.u[0];
    edx = memory<u32>(esp + 0x70);
    memory<u32>(esp + 0x70) = x4.u[0];
    eax = memory<u32>(esp + 0x70);
    edx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x70) = x5.u[0];
    ecx = memory<u32>(esp + 0x70);
    memory<float>(esp + 0x70) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    memory<u32>(esp + 0x24) = edx;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x24));
    eax &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x28) = eax;
    ecx &= 0x7FFFFFFFu;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x28));
    memory<u32>(esp + 0x2C) = ecx;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x70) = float(fpu.pop());
    edx = memory<u32>(esp + 0x70);
    edx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x70) = edx;
    fpu.push(memory<float>(esp + 0x70));
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.div(memory<double>(game::exe::var::rdata::rdata_CE3938), fpu[0]);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (!carry) goto atA7E80A;
    memory<u32>(esp + 0x70) = x2.u[0];
    eax = memory<u32>(esp + 0x70);
    memory<u32>(esp + 0x70) = x1.u[0];
    ecx = memory<u32>(esp + 0x70);
    ecx &= 0x7FFFFFFFu;
    eax &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x2C) = ecx;
    fpu.push(memory<float>(esp + 0x2C));
    memory<u32>(esp + 0x70) = x0.u[0];
    edx = memory<u32>(esp + 0x70);
    memory<u32>(esp + 0x28) = eax;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x28));
    edx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x70) = edx;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x70));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D20198));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto atA7E813;
atA7E80A:
    x0 = {};
    x1 = x0;
    x2 = x0;
atA7E813:
    eax = memory<u32>(esp + 0x6C);
    esi = edi + 0xA4;
    memory<u32>(esi + 0x14) = x2.u[0];
    memory<u32>(esi + 0x18) = x1.u[0];
    push(c, eax);
    ecx = esi + 0x20;
    memory<u32>(esi + 0x1C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x205);  // Matrix_Copy4x4X87
    fpu.push(memory<float>(esi + 0x40));
    memory<float>(esi + 0x40) = float(fpu.pop());
    ebp = edi + 0x8C;
    fpu.push(memory<float>(esi + 0x44));
    memory<float>(esi + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x48));
    memory<float>(esi + 0x48) = float(fpu.pop());
    { const u32 bits = memory<u32>(esi + 0x50); x0 = {}; x0.u[0] = bits; }
    ebx = memory<u32>(ebp);
    ecx = memory<u32>(ebp + 4);
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x54); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x4C) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x50) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x14); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x3C) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x40) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x44) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x40); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x44); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x48); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x38) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x30); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x70) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x34); x0 = {}; x0.u[0] = bits; }
    edx = ebx;
    eax = edx + ecx * 4;
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x74) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x78) = x0.u[0];
    memory<u32>(esp + 0x6C) = eax;
    if (zero) goto atA7E913;
atA7E8E4:
    ecx = memory<u32>(ebx);
    fpu.push(memory<float>(esp + 0x10));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x30);
    push(c, esi);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x2C6);
    ecx = memory<u32>(ebx);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x24);
    enter(c, esp, edx, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x2CF);
    if (u8(eax) == 0) goto atA7E90A;
    memory<u32>(edi + 0x168) += 1;
atA7E90A:
    ebx += 4;
    if (ebx != memory<u32>(esp + 0x6C)) goto atA7E8E4;
atA7E913:
    edx = memory<u32>(esp + 0x78);
    eax = memory<u32>(esp + 0x70);
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(esp + 0x60) = edx;
    edx = memory<u32>(esp + 0x38);
    memory<u32>(esp + 0x78) = edx;
    edx = memory<u32>(esp + 0x44);
    memory<u32>(esp + 0x38) = edx;
    edx = memory<u32>(esp + 0x50);
    memory<u32>(esp + 0x44) = edx;
    memory<u32>(esp + 0x58) = eax;
    eax = memory<u32>(esp + 0x30);
    edx = esp + 0x58;
    push(c, edx);
    memory<u32>(esp + 0x60) = ecx;
    ecx = memory<u32>(esp + 0x38);
    memory<u32>(esp + 0x74) = eax;
    eax = memory<u32>(esp + 0x40);
    edx = esp + 0x74;
    push(c, edx);
    memory<u32>(esp + 0x7C) = ecx;
    ecx = memory<u32>(esp + 0x48);
    memory<u32>(esp + 0x38) = eax;
    eax = memory<u32>(esp + 0x50);
    edx = esp + 0x38;
    push(c, edx);
    memory<u32>(esp + 0x40) = ecx;
    ecx = memory<u32>(esp + 0x58);
    memory<u32>(esp + 0x48) = eax;
    eax = memory<u32>(edi + 0x48);
    edx = esp + 0x48;
    push(c, edx);
    memory<u32>(esp + 0x50) = ecx;
    ecx = memory<u32>(eax);
    push(c, 0);
    push(c, eax);
    eax = memory<u32>(ecx + 0x7C);
    enter(c, esp, eax, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x364);
    eax = memory<u32>(edi + 0x48);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 8);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x36F);
    esi = memory<u32>(ebp);
    eax = memory<u32>(ebp + 4);
    ecx = esi;
    edx = ecx + eax * 4;
    { const u32 left = esi, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = esi;
    if (zero) goto atA7EA18;
atA7E9B2:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x10);
    enter(c, esp, edx, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x38B);
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    enter(c, esp, edx, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x394);
    ecx = memory<u32>(esi);
    setLow(ebx, u8(eax));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    enter(c, esp, edx, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x39F);
    if (u8(ebx) != 0) goto atA7E9ED;
    if (u8(eax) != 0) goto atA7E9E4;
    eax = memory<u32>(esi);
    if (memory<u8>(eax + 0x50) != u8(ebx)) goto atA7E9E4;
    if (s32(memory<u32>(eax + 0x18)) > 5) goto atA7E9ED;
atA7E9E4:
    esi += 4;
    memory<u32>(esp + 0x6C) = esi;
    goto atA7EA0B;
atA7E9ED:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 8);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x3C8);
    eax = esp + 0x6C;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::sound::BSP_SoundEntryArray_EraseSwapLast, game::exe::fn::sound::BSP_SoundSystem_UpdateBase + 0x3D4);  // SoundEntryArray_EraseSwapLast
    memory<u32>(edi + 0x164) += 1;
atA7EA0B:
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebp);
    eax = edx + ecx * 4;
    if (esi != eax) goto atA7E9B2;
atA7EA18:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x58u;
    c.esp = esp + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::sound::BSP_SoundSystem_UpdateBase), "auto_sound", "SoundSystem_UpdateBase", enter_A7E630},
};
const bool installed = install(rows);
}  // namespace
}
