// xshared66c46al_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared66c46al_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared66c46al {
namespace {
// 66C46A
// to be polished: plain form, because: plain form asked for
void enter_66C46A(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    edi = esi + 0x42C;
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x20) = ecx;
    eax += 0x70u;
    push(c, eax);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0x24) = edi;
    enter(c, esp, 0x614060u, 0x66C48Du);  // STL_IntMap_Find
    ecx = eax;
    enter(c, esp, 0x611C80u, 0x66C494u);
    if (u8(eax) == 0) goto at66C4CD;
    eax = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(esi + 0x1CC);
    ebx = memory<u32>(edx);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    ebx += 0x88u;
    enter(c, esp, 0x6171B0u, 0x66C4B7u);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u32>(ebx);
    push(c, ecx);
    ecx = memory<u16>(eax);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    goto at66C4E5;
at66C4CD:
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
at66C4E5:
    enter(c, esp, edx, 0x66C4E7u);
    ecx = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    push(c, 6);
    enter(c, esp, edx, 0x66C4F6u);
    ecx = memory<u32>(esi + 0xF0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    if (zero) goto at66C50D;
    push(c, 1);
    enter(c, esp, edx, 0x66C509u);
    push(c, 0);
    goto at66C513;
at66C50D:
    push(c, 0);
    enter(c, esp, edx, 0x66C511u);
    push(c, 1);
at66C513:
    ecx = memory<u32>(esi + 0xF4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    enter(c, esp, edx, 0x66C520u);
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    enter(c, esp, 0x946F00u, 0x66C530u);  // player_support_points_00946f00
    memory<float>(esp + 0x24) = float(fpu.pop());
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x18EC);
    enter(c, esp, 0x942130u, 0x66C545u);  // team_support_points_cap_00942130
    memory<float>(esp + 0x28) = float(fpu.pop());
    edx = memory<u32>(esi + 0x3A4);
    edi = memory<u32>(edx + 0x124);
    ecx = memory<u32>(0xE188A8u);
    memory<u32>(esp + 0x18) = edi;
    enter(c, esp, 0x4BCA50u, 0x66C564u);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at66C67C;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x66C577u);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at66C67C;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x66C58Bu);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at66C67C;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x66C59Fu);  // Game_GetEffectiveGameMode
    if (eax == 3) goto at66C67C;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x66C5B3u);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at66C67C;
    if (memory<u8>(esi + 0x66) != 0) goto at66C686;
    push(c, 0xCF69F8u);  // "ingame.sm_support"
    ecx = esp + 0x14;
    enter(c, esp, 0x41E870u, 0x66C5D4u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0xE4) = 0xAu;
    enter(c, esp, 0xABAED0u, 0x66C5EDu);  // GuiText_SetLocalisedSource
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x66C601u);  // NativeString_DestroyStorage
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C60Cu);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x1AC); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x18) = x1.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, eax, 0x66C637u);
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66C646u);
    ecx = memory<u32>(esi + 0x188);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66C655u);
    esi = memory<u32>(esi + 0x184);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x66C666u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C67C:
    if (memory<u8>(esi + 0x66) == 0) goto at66C73C;
at66C686:
    push(c, 0xCF69F8u);  // "ingame.sm_support"
    ecx = esp + 0x14;
    enter(c, esp, 0x41E870u, 0x66C694u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0xE4) = 3;
    enter(c, esp, 0xABAED0u, 0x66C6ADu);  // GuiText_SetLocalisedSource
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x66C6C1u);  // NativeString_DestroyStorage
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C6CCu);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x1AC); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x18) = x1.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x18;
    push(c, eax);
    enter(c, esp, edx, 0x66C6F7u);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x66C706u);
    ecx = memory<u32>(esi + 0x188);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x66C715u);
    esi = memory<u32>(esi + 0x184);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x66C726u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C73C:
    push(c, 0xCF69E0u);  // " / |ingame.sm_cost|.: "
    ecx = esp + 0x14;
    enter(c, esp, 0x41E870u, 0x66C74Au);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x34;
    memory<u32>(esp + 0xE0) = 4;
    enter(c, esp, 0x4260B0u, 0x66C75Fu);  // NativeString_FromInt
    edi = eax;
    eax = truncated(memory<float>(esp + 0x24));
    push(c, eax);
    ecx = esp + 0x58;
    memory<u8>(esp + 0xE0) = u8(5);
    enter(c, esp, 0x4260B0u, 0x66C779u);  // NativeString_FromInt
    push(c, eax);
    edx = 0xCF69CCu;  // "ingame.sm_cp|.: "
    ecx = esp + 0x7C;
    memory<u8>(esp + 0xE0) = u8(6);
    enter(c, esp, 0x43C130u, 0x66C790u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10;
    push(c, ecx);
    edx = esp + 0x64;
    setLow(ebx, 7);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(u8(ebx));
    enter(c, esp, 0x4261A0u, 0x66C7AAu);  // NativeString_Concat
    push(c, edi);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(8);
    enter(c, esp, 0x4261A0u, 0x66C7BFu);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xE4) = u8(9);
    enter(c, esp, 0xABAED0u, 0x66C7D5u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x70;
    memory<u8>(esp + 0xDC) = u8(8);
    enter(c, esp, 0x41DD20u, 0x66C7E6u);  // NativeString_DestroyStorage
    ecx = esp + 0x60;
    memory<u8>(esp + 0xDC) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x66C7F6u);  // NativeString_DestroyStorage
    ecx = esp + 0x78;
    memory<u8>(esp + 0xDC) = u8(6);
    enter(c, esp, 0x41DD20u, 0x66C807u);  // NativeString_DestroyStorage
    ecx = esp + 0x54;
    memory<u8>(esp + 0xDC) = u8(5);
    enter(c, esp, 0x41DD20u, 0x66C818u);  // NativeString_DestroyStorage
    ecx = esp + 0x30;
    memory<u8>(esp + 0xDC) = u8(4);
    enter(c, esp, 0x41DD20u, 0x66C829u);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x66C83Du);  // NativeString_DestroyStorage
    fpu.push(memory<s32>(esp + 0x18));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at66C914;
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C862u);  // GuiWidget_GetSize
    fpu.push(memory<float>(esi + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x28));
    eax = esp + 0x10;
    push(c, eax);
    memory<float>(esp + 0x14) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x66C891u);
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C89Cu);  // GuiWidget_GetSize
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x18));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x188);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x1AC));
    edx = esp + 0x10;
    push(c, edx);
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x14) = float(fpu.pop());
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    enter(c, esp, eax, 0x66C8CFu);
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66C8DEu);
    ecx = memory<u32>(esi + 0x184);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x66C8EDu);
    esi = memory<u32>(esi + 0x188);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x66C8FEu);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C914:
    if (memory<u8>(esi + 0x2C1) != 0) goto at66C966;
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C928u);  // GuiWidget_GetSize
    fpu.push(memory<float>(esi + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x180);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x28));
    eax = esp + 0x10;
    push(c, eax);
    memory<float>(esp + 0x14) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x66C957u);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x66C966u);
at66C966:
    ecx = memory<u32>(esi + 0x184);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x66C975u);
    esi = memory<u32>(esi + 0x188);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, 0x66C986u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 66EA60
// to be polished: plain form, because: plain form asked for
void enter_66EA60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC7BE50u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x4Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ebx = 0;
    push(c, edi);
    memory<u8>(esi + 0xA) = u8(u8(ebx));
    enter(c, esp, 0x4F71D0u, 0x66EA8Eu);  // FrontEndScreen_Register
    { const u32 bits = memory<u32>(0xCF6B04u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2A8) = x0.u[0];
    { const u32 bits = memory<u32>(0xCF0B40u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2A4) = x0.u[0];
    { const u32 bits = memory<u32>(0xCF6B00u); x0 = {}; x0.u[0] = bits; }
    edi = 1;
    push(c, edi);
    memory<u32>(esi + 0x290) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE7638u); x0 = {}; x0.u[0] = bits; }
    push(c, 0x10u);
    ecx = esp + 0x28;
    memory<u8>(esi + 0x70) = u8(u8(ebx));
    memory<u8>(esi + 0x66) = u8(u8(ebx));
    memory<u32>(esi + 0x294) = x0.u[0];
    memory<u8>(esi + 0x2B0) = u8(u8(ebx));
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x66EAF3u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EB10;
    ecx = memory<u32>(esp + 0x20);
    ecx += edi;
    push(c, ecx);
    push(c, 0xCF4D4Cu);  // "GUI_support_full"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66EB0Du);  // _memcpy
    esp += 0xCu;
at66EB10:
    memory<u32>(esp + 0x64) = ebx;
    enter(c, esp, 0x4C12B0u, 0x66EB19u);  // GuiManager_GetOrCreate
    push(c, ebx);
    push(c, edi);
    edx = esp + 0x28;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xAA5840u, 0x66EB27u);  // GuiManager_LoadPage
    memory<u32>(esi + 0x78) = eax;
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66EB50;
    ecx = memory<u32>(esp + 0x20);
    push(c, edi);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x66EB49u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66EB50u);  // SizedStoragePool_ReturnBlock
at66EB50:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x14);
    ecx = esi;
    enter(c, esp, edx, 0x66EB59u);
    ecx = memory<u32>(esi + 0x1C4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, 0x66EB67u);
    x0 = {};
    ecx = memory<u32>(esi + 0x158);
    eax = esp + 0x38;
    push(c, eax);
    memory<u32>(esp + 0x3C) = x0.u[0];
    memory<u32>(esp + 0x40) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, ebx);
    memory<u32>(esp + 0x48) = x0.u[0];
    memory<u32>(esp + 0x4C) = x0.u[0];
    enter(c, esp, 0xAB64C0u, 0x66EB9Bu);  // GuiIcon_AddState
    ecx = memory<u32>(esi + 0x170);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x66EBA9u);
    ecx = memory<u32>(esi + 0x18C);
    enter(c, esp, 0xAA6740u, 0x66EBB4u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x194) = float(fpu.pop());
    ecx = esp + 0x38;
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    memory<float>(esi + 0x198) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x170);
    enter(c, esp, 0xAA6750u, 0x66EBD5u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x19C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x1A0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x1A4) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x184);
    enter(c, esp, 0xAA6740u, 0x66EBFAu);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    push(c, edi);
    memory<u32>(esi + 0x1AC) = x0.u[0];
    x0 = {};
    ebp = 3;
    push(c, 0x27u);
    ecx = esp + 0x28;
    memory<u32>(esi + 0x45C) = ebx;
    memory<u32>(esi + 0x2B4) = ebp;
    memory<u8>(esi + 0x1E4) = u8(u8(ebx));
    memory<u32>(esi + 0x1E8) = x0.u[0];
    memory<u8>(esi + 0x30) = u8(u8(ebx));
    memory<u32>(esi + 0x5C) = edi;
    memory<u32>(esi + 0x60) = edi;
    memory<u8>(esi + 0x288) = u8(u8(ebx));
    memory<u32>(esi + 0x28C) = x0.u[0];
    memory<u32>(esi + 0x308) = ebx;
    memory<u32>(esi + 0x30C) = ebx;
    memory<u32>(esi + 0x310) = ebx;
    memory<u32>(esi + 0x314) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x66EC6Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EC89;
    edx = memory<u32>(esp + 0x20);
    edx += 1;
    push(c, edx);
    push(c, 0xCF5E68u);  // "environment/environment_unavailable.fsb"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66EC86u);  // _memcpy
    esp += 0xCu;
at66EC89:
    eax = esp + 0x20;
    push(c, eax);
    ecx = esp + 0x14;
    push(c, ecx);
    ecx = memory<u32>(0xF8BBE8u);
    memory<u32>(esp + 0x6C) = 1;
    enter(c, esp, 0xA83FD0u, 0x66ECA6u);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x10);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(2);
    if (zero) goto at66ECDF;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x10) = eax;
    if (zero) goto at66ECC5;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x66ECC5u);
at66ECC5:
    if (edi == ebx) goto at66ECDF;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(0xCE2220u), 0x66ECD3u);
    if (eax != 0) goto at66ECDF;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x66ECDFu);
at66ECDF:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(1);
    if (zero) goto at66ED08;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2220u), 0x66ECF8u);
    if (eax != 0) goto at66ED04;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, 0x66ED04u);
at66ED04:
    memory<u32>(esp + 0x10) = ebx;
at66ED08:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66ED2F;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66ED28u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66ED2Fu);  // SizedStoragePool_ReturnBlock
at66ED2F:
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x66ED44u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66ED62;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF6AE0u);  // "environment/sm_sp_to_unit.fsb"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66ED5Fu);  // _memcpy
    esp += 0xCu;
at66ED62:
    ecx = memory<u32>(0xF8BBE8u);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = ebp;
    enter(c, esp, 0xA83FD0u, 0x66ED7Bu);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x14);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(4);
    if (zero) goto at66EDB8;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x14) = eax;
    if (zero) goto at66ED9A;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x66ED9Au);
at66ED9A:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(0xCE2220u);
    if (zero) goto at66EDBE;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, 0x66EDAAu);
    if (eax != 0) goto at66EDBE;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66EDB6u);
    goto at66EDBE;
at66EDB8:
    ebp = memory<u32>(0xCE2220u);
at66EDBE:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(3);
    if (zero) goto at66EDE3;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x66EDD3u);
    if (eax != 0) goto at66EDDF;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66EDDFu);
at66EDDF:
    memory<u32>(esp + 0x10) = ebx;
at66EDE3:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66EE0A;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66EE03u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66EE0Au);  // SizedStoragePool_ReturnBlock
at66EE0A:
    push(c, 1);
    push(c, 0x1Eu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x66EE1Fu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EE3D;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF6AC0u);  // "environment/sm_change_weap.fsb"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66EE3Au);  // _memcpy
    esp += 0xCu;
at66EE3D:
    ecx = memory<u32>(0xF8BBE8u);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 5;
    enter(c, esp, 0xA83FD0u, 0x66EE5Au);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x18);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(6);
    if (zero) goto at66EE8F;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x18) = eax;
    if (zero) goto at66EE79;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x66EE79u);
at66EE79:
    if (edi == ebx) goto at66EE8F;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, 0x66EE83u);
    if (eax != 0) goto at66EE8F;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66EE8Fu);
at66EE8F:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(5);
    if (zero) goto at66EEB4;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x66EEA4u);
    if (eax != 0) goto at66EEB0;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66EEB0u);
at66EEB0:
    memory<u32>(esp + 0x10) = ebx;
at66EEB4:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66EEDB;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66EED4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66EEDBu);  // SizedStoragePool_ReturnBlock
at66EEDB:
    push(c, 1);
    push(c, 0x1Eu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x66EEF0u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EF0E;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF6AA0u);  // "environment/sm_launch_unit.fsb"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66EF0Bu);  // _memcpy
    esp += 0xCu;
at66EF0E:
    ecx = memory<u32>(0xF8BBE8u);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 7;
    enter(c, esp, 0xA83FD0u, 0x66EF2Bu);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x20);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(8);
    if (zero) goto at66EF60;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x20) = eax;
    if (zero) goto at66EF4A;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x66EF4Au);
at66EF4A:
    if (edi == ebx) goto at66EF60;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, 0x66EF54u);
    if (eax != 0) goto at66EF60;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66EF60u);
at66EF60:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(7);
    if (zero) goto at66EF85;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x66EF75u);
    if (eax != 0) goto at66EF81;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66EF81u);
at66EF81:
    memory<u32>(esp + 0x10) = ebx;
at66EF85:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66EFAC;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66EFA5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66EFACu);  // SizedStoragePool_ReturnBlock
at66EFAC:
    push(c, 1);
    push(c, 0x1Fu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x66EFC1u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EFDF;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF6A80u);  // "environment/sm_unit_to_unit.fsb"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66EFDCu);  // _memcpy
    esp += 0xCu;
at66EFDF:
    ecx = memory<u32>(0xF8BBE8u);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 9;
    enter(c, esp, 0xA83FD0u, 0x66EFFCu);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x1C);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xAu);
    if (zero) goto at66F031;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x1C) = eax;
    if (zero) goto at66F01B;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x66F01Bu);
at66F01B:
    if (edi == ebx) goto at66F031;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, 0x66F025u);
    if (eax != 0) goto at66F031;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66F031u);
at66F031:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(9);
    if (zero) goto at66F056;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x66F046u);
    if (eax != 0) goto at66F052;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66F052u);
at66F052:
    memory<u32>(esp + 0x10) = ebx;
at66F056:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66F07D;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66F076u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F07Du);  // SizedStoragePool_ReturnBlock
at66F07D:
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x66F092u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66F0B0;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF6A60u);  // "environment/sm_left_right.fsb"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66F0ADu);  // _memcpy
    esp += 0xCu;
at66F0B0:
    ecx = memory<u32>(0xF8BBE8u);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 0xBu;
    enter(c, esp, 0xA83FD0u, 0x66F0CDu);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x24);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xCu);
    if (zero) goto at66F102;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x24) = eax;
    if (zero) goto at66F0EC;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x66F0ECu);
at66F0EC:
    if (edi == ebx) goto at66F102;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, 0x66F0F6u);
    if (eax != 0) goto at66F102;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66F102u);
at66F102:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xBu);
    if (zero) goto at66F127;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x66F117u);
    if (eax != 0) goto at66F123;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66F123u);
at66F123:
    memory<u32>(esp + 0x10) = ebx;
at66F127:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66F14E;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66F147u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F14Eu);  // SizedStoragePool_ReturnBlock
at66F14E:
    push(c, 1);
    push(c, 0x17u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x66F163u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66F181;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF6A48u);  // "environment/sm_open.fsb"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66F17Eu);  // _memcpy
    esp += 0xCu;
at66F181:
    ecx = memory<u32>(0xF8BBE8u);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 0xDu;
    enter(c, esp, 0xA83FD0u, 0x66F19Eu);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x28);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xEu);
    if (zero) goto at66F1D3;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x28) = eax;
    if (zero) goto at66F1BD;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x66F1BDu);
at66F1BD:
    if (edi == ebx) goto at66F1D3;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, 0x66F1C7u);
    if (eax != 0) goto at66F1D3;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66F1D3u);
at66F1D3:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xDu);
    if (zero) goto at66F1F8;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x66F1E8u);
    if (eax != 0) goto at66F1F4;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66F1F4u);
at66F1F4:
    memory<u32>(esp + 0x10) = ebx;
at66F1F8:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66F21F;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66F218u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F21Fu);  // SizedStoragePool_ReturnBlock
at66F21F:
    push(c, 1);
    push(c, 0x18u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41DD40u, 0x66F234u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66F252;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF6A2Cu);  // "environment/sm_close.fsb"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66F24Fu);  // _memcpy
    esp += 0xCu;
at66F252:
    ecx = memory<u32>(0xF8BBE8u);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 0xFu;
    enter(c, esp, 0xA83FD0u, 0x66F26Fu);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x2C);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x10u);
    if (zero) goto at66F2A4;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x2C) = eax;
    if (zero) goto at66F28E;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE221Cu), 0x66F28Eu);
at66F28E:
    if (edi == ebx) goto at66F2A4;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, 0x66F298u);
    if (eax != 0) goto at66F2A4;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66F2A4u);
at66F2A4:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xFu);
    if (zero) goto at66F2C9;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, 0x66F2B9u);
    if (eax != 0) goto at66F2C5;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, 0x66F2C5u);
at66F2C5:
    memory<u32>(esp + 0x10) = ebx;
at66F2C9:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66F2F0;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66F2E9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F2F0u);  // SizedStoragePool_ReturnBlock
at66F2F0:
    x0 = {};
    memory<u32>(esi + 0x2C8) = ebx;
    memory<u8>(esi + 0x154) = u8(u8(ebx));
    memory<u8>(esi + 0x3D5) = u8(u8(ebx));
    memory<u8>(esi + 0x2DC) = u8(u8(ebx));
    memory<u8>(esi + 0x2DD) = u8(u8(ebx));
    memory<u32>(esi + 0x2E0) = x0.u[0];
    memory<u32>(esi + 0x438) = ebx;
    memory<u32>(esi + 0x448) = ebx;
    memory<u32>(esi + 0x43C) = ebx;
    memory<u32>(esi + 0x44C) = ebx;
    memory<u32>(esi + 0x440) = ebx;
    memory<u32>(esi + 0x450) = ebx;
    memory<u32>(esi + 0x444) = ebx;
    memory<u32>(esi + 0x454) = ebx;
    memory<u8>(esi + 0x2D4) = u8(u8(ebx));
    memory<u32>(esi + 0x2D8) = ebx;
    ecx = memory<u32>(0xE188A8u);
    edi = memory<u32>(ecx + 0x5FC);
    edi += 0x90Cu;
    ebp = 0;
    edx = esp + 0x20;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebx;
    if (zero) goto at66F39F;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, 0x41DD40u, 0x66F385u);  // NativeString_Resize
    { const u32 left = memory<u32>(edi), right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x20);
    if (zero) goto at66F39F;
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(esp + 0x24);
    push(c, ebp);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0x66F39Cu);  // _memcpy
    esp += 0xCu;
at66F39F:
    push(c, 0x7FFFFFFFu);
    push(c, 0xCE7898u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x6C) = 0x11u;
    enter(c, esp, 0x4BCB80u, 0x66F3BAu);  // NativeString_ReverseFindAnyByte
    if (eax != 0xFFFFFFFFu) goto at66F3D7;
    push(c, 0x7FFFFFFFu);
    push(c, 0xCE7894u);
    ecx = esp + 0x28;
    enter(c, esp, 0x4BCB80u, 0x66F3D2u);  // NativeString_ReverseFindAnyByte
    if (eax == 0xFFFFFFFFu) goto at66F448;
at66F3D7:
    edx = ebp;
    edx -= eax;
    edx -= 5;
    push(c, edx);
    eax += 1;
    push(c, eax);
    eax = esp + 0x40;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0x469840u, 0x66F3F1u);  // NativeString_Substring
    edi = eax;
    ecx = esp + 0x20;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x12u);
    if (zero) goto at66F424;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0x41DD40u, 0x66F40Au);  // NativeString_Resize
    { const u32 left = memory<u32>(edi), right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x20);
    if (zero) goto at66F424;
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x24);
    push(c, ebp);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66F421u);  // _memcpy
    esp += 0xCu;
at66F424:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66F448;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66F441u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F448u);  // SizedStoragePool_ReturnBlock
at66F448:
    if (ebp <= 0x14u) goto at66F48D;
    push(c, 0x14u);
    push(c, ebx);
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, 0x469840u, 0x66F45Eu);  // NativeString_Substring
    edi = eax;
    edx = esp + 0x20;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x13u);
    if (zero) goto at66F4D0;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, 0x41DD40u, 0x66F479u);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at66F4D0;
    eax = memory<u32>(esp + 0x20);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x24);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    goto at66F4C8;
at66F48D:
    push(c, ebp);
    push(c, ebx);
    eax = esp + 0x40;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0x469840u, 0x66F49Du);  // NativeString_Substring
    edi = eax;
    ecx = esp + 0x20;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x14u);
    if (zero) goto at66F4D0;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0x41DD40u, 0x66F4B6u);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at66F4D0;
    edx = memory<u32>(esp + 0x20);
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(esp + 0x24);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
at66F4C8:
    enter(c, esp, 0xBF7680u, 0x66F4CDu);  // _memcpy
    esp += 0xCu;
at66F4D0:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66F4F4;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66F4EDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F4F4u);  // SizedStoragePool_ReturnBlock
at66F4F4:
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x66F4FFu);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at66F682;
    if (eax == 9) goto at66F682;
    if (eax > 7) goto at66F61B;
    switch (eax) {
    case 0: goto at66F521;
    case 1: goto at66F563;
    case 2: goto at66F57D;
    case 3: goto at66F597;
    case 4: goto at66F5AC;
    case 5: goto at66F5C9;
    case 6: goto at66F5E6;
    case 7: goto at66F5FE;
    default: x32::trap(c, 0x66F51Au); return;
    }
at66F521:
    push(c, 0xCF1324u);  // "_ICS"
    ecx = esp + 0x1C;
    enter(c, esp, 0x41E870u, 0x66F52Fu);  // NativeString_Assign
    memory<u8>(esp + 0x64) = u8(0x15u);
at66F534:
    edx = esp + 0x18;
    push(c, edx);
at66F539:
    ecx = esp + 0x24;
    enter(c, esp, 0x425E10u, 0x66F542u);  // NativeString_Append
    ecx = memory<u32>(esp + 0x1C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66F682;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    goto at66F676;
at66F563:
    push(c, 0xCF131Cu);  // "_ICM"
    ecx = esp + 0x1C;
    enter(c, esp, 0x41E870u, 0x66F571u);  // NativeString_Assign
    eax = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x16u);
    push(c, eax);
    goto at66F539;
at66F57D:
    push(c, 0xCF1314u);  // "_ICL"
    ecx = esp + 0x1C;
    enter(c, esp, 0x41E870u, 0x66F58Bu);  // NativeString_Assign
    ecx = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x17u);
    push(c, ecx);
    goto at66F539;
at66F597:
    push(c, 0xCF130Cu);  // "_ICH"
    ecx = esp + 0x1C;
    enter(c, esp, 0x41E870u, 0x66F5A5u);  // NativeString_Assign
    memory<u8>(esp + 0x64) = u8(0x18u);
    goto at66F534;
at66F5AC:
    push(c, 0xCF1308u);
    ecx = esp + 0x1C;
    enter(c, esp, 0x41E870u, 0x66F5BAu);  // NativeString_Assign
    eax = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x19u);
    push(c, eax);
    goto at66F539;
at66F5C9:
    push(c, 0xCF1304u);
    ecx = esp + 0x1C;
    enter(c, esp, 0x41E870u, 0x66F5D7u);  // NativeString_Assign
    ecx = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x1Au);
    push(c, ecx);
    goto at66F539;
at66F5E6:
    push(c, 0xCF1300u);
    ecx = esp + 0x1C;
    enter(c, esp, 0x41E870u, 0x66F5F4u);  // NativeString_Assign
    memory<u8>(esp + 0x64) = u8(0x1Bu);
    goto at66F534;
at66F5FE:
    push(c, 0xCF12FCu);
    ecx = esp + 0x1C;
    enter(c, esp, 0x41E870u, 0x66F60Cu);  // NativeString_Assign
    eax = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x1Cu);
    push(c, eax);
    goto at66F539;
at66F61B:
    push(c, 0xCF12F4u);  // "_xxx"
    ecx = esp + 0x3C;
    enter(c, esp, 0x41E870u, 0x66F629u);  // NativeString_Assign
    edi = memory<u32>(esp + 0x38);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x3C);
    memory<u8>(esp + 0x64) = u8(0x1Du);
    if (zero) goto at66F666;
    eax = memory<u32>(esp + 0x20);
    ecx = edi + eax;
    push(c, 1);
    push(c, ecx);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, 0x41DD40u, 0x66F651u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    edx = memory<u32>(esp + 0x24);
    push(c, edi);
    edx += eax;
    push(c, ebp);
    push(c, edx);
    enter(c, esp, 0xBF7680u, 0x66F663u);  // _memcpy
    esp += 0xCu;
at66F666:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66F682;
    push(c, 1);
    edi += 1;
    push(c, edi);
    push(c, ebp);
at66F676:
    enter(c, esp, 0x419CC0u, 0x66F67Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F682u);  // SizedStoragePool_ReturnBlock
at66F682:
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x6C) = u8(0x1Eu);
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, 0x41DD40u, 0x66F6A4u);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x1C);
    if (ebp == ebx) goto at66F6C2;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE9BC8u);  // ".dds"
    push(c, ebp);
    enter(c, esp, 0xBF7680u, 0x66F6BFu);  // _memcpy
    esp += 0xCu;
at66F6C2:
    edx = esp + 0x20;
    push(c, edx);
    edx = 0xCF12D0u;  // "interface/textures/gui/radarshots/"
    ecx = esp + 0x14;
    memory<u8>(esp + 0x68) = u8(0x1Fu);
    enter(c, esp, 0x43C130u, 0x66F6DAu);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0x3C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x6C) = u8(0x20u);
    enter(c, esp, 0x4261A0u, 0x66F6F0u);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x28;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x21u);
    if (zero) goto at66F727;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, 0x41DD40u, 0x66F70Du);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at66F727;
    ecx = memory<u32>(esp + 0x28);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x2C);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x66F724u);  // _memcpy
    esp += 0xCu;
at66F727:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x20u);
    if (zero) goto at66F74B;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66F744u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F74Bu);  // SizedStoragePool_ReturnBlock
at66F74B:
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x1Fu);
    if (zero) goto at66F76F;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x66F768u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F76Fu);  // SizedStoragePool_ReturnBlock
at66F76F:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x1Eu);
    if (zero) goto at66F78F;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, 0x419CC0u, 0x66F788u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66F78Fu);  // SizedStoragePool_ReturnBlock
at66F78F:
    x0 = {};
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1C0);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0x50) = x0.u[0];
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, ebx);
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<u32>(esp + 0x60) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x66F7C8u);  // GUI_SetStateTexture
    eax = memory<u32>(0xE188A8u);
    fpu.push(memory<float>(eax + 0x711C));
    eax += 0x711Cu;
    memory<float>(esi + 0x460) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x464) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x468) = float(fpu.pop());
    eax = memory<u32>(0xE188A8u);
    fpu.push(memory<float>(eax + 0x7128));
    eax += 0x7128u;
    memory<float>(esi + 0x46C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x470) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x474) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x1C0);
    enter(c, esp, 0xAA6740u, 0x66F823u);  // GuiWidget_GetSize
    fpu.push(memory<float>(esi + 0x46C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x460));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(0xCEF1C8u));
    memory<u32>(esp + 0x38) = x0.u[0];
    fpu[1] = fpu.div(fpu[1], fpu[0]);
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x3C) = x0.u[0];
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x468));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x474));
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at66F878;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    goto at66F87E;
at66F878:
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
at66F87E:
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x1C0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    edx = esp + 0x30;
    push(c, edx);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x38) = float(fpu.pop());
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    enter(c, esp, eax, 0x66F8CEu);
    fpu.push(memory<float>(esi + 0x468));
    fpu.push(memory<double>(0xCEF1D0u));
    ecx = memory<u32>(esi + 0x1C0);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    fpu.push(memory<double>(0xCEF1C8u));
    fpu[2] = fpu.div(fpu[2], fpu[0]);
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(0.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    eax = memory<u32>(esp + 0x3C);
    fpu.push(memory<float>(esi + 0x474));
    fpu[0] = fpu.sub(fpu[0], fpu[4]);
    fpu[0] = fpu.div(fpu[0], fpu[5]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x460));
    fpu[0] = fpu.sub(fpu[0], fpu[3]);
    fpu[0] = fpu.div(fpu[0], fpu[4]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], fpu[2]);
    memory<float>(esp + 0x38) = float(fpu.pop());
    edx = memory<u32>(esp + 0x38);
    fpu.push(memory<float>(esi + 0x46C));
    memory<u32>(ecx + 0x118) = edx;
    fpu[3] = fpu.sub(fpu[0], fpu[3]); fpu.drop();
    memory<u32>(ecx + 0x11C) = eax;
    std::swap(fpu[0], fpu[2]);
    eax = memory<u32>(esp + 0x44);
    fpu[3] = fpu.div(fpu[0], fpu[3]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x40) = float(fpu.pop());
    edx = memory<u32>(esp + 0x40);
    memory<u32>(ecx + 0x120) = edx;
    edx = memory<u32>(ecx);
    memory<u32>(ecx + 0x124) = eax;
    eax = memory<u32>(edx + 0x8C);
    enter(c, esp, eax, 0x66F98Au);
    ecx = memory<u32>(esi + 0x1D8);
    edx = memory<u32>(ecx);
    push(c, ebx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, 0x66F998u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x1D8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 1);
    enter(c, esp, eax, 0x66F9B1u);
    memory<u8>(esi + 4) = u8(u8(ebx));
    memory<u8>(esi + 8) = u8(u8(ebx));
    ecx = memory<u32>(esi + 0x40C);
    edx = memory<u32>(ecx + 4);
    edi = esi + 0x408;
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x66CC80u, 0x66F9CEu);
    eax = memory<u32>(edi + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(edi + 4);
    memory<u32>(edi + 8) = ebx;
    memory<u32>(eax) = eax;
    edi = memory<u32>(edi + 4);
    memory<u32>(edi + 8) = edi;
    memory<u8>(esi + 9) = u8(u8(ebx));
    ecx = memory<u32>(esi + 0x1F0);
    ecx = memory<u32>(ecx);
    eax = esi + 0x1EC;
    edi = esi + 0x208;
    memory<u32>(esi + 0x300) = eax;
    memory<u32>(esi + 0x304) = ecx;
    memory<u32>(esi + 0x318) = ebx;
    memory<u32>(esi + 0x320) = ebx;
    memory<u32>(esi + 0x324) = ebx;
    memory<u32>(esi + 0x32C) = ebx;
    memory<u32>(esi + 0x330) = ebx;
    memory<u32>(esi + 0x334) = ebx;
    ecx = memory<u32>(edi + 0x14);
    if (ecx == ebx) goto at66FA3A;
    edx = edi;
    enter(c, esp, 0x6952A0u, 0x66FA37u);  // Observer_UnregisterPair
    memory<u32>(edi + 0x14) = ebx;
at66FA3A:
    x0 = {};
    edx = esi + 0x2D0;
    ecx = esi + 0x338;
    memory<u32>(esi + 0x298) = ebx;
    memory<u32>(esi + 0x3D0) = x0.u[0];
    memory<u8>(esi + 0x3D4) = u8(u8(ebx));
    memory<u8>(esi + 0x204) = u8(u8(ebx));
    memory<u32>(esi + 0x3D8) = ebx;
    memory<u8>(esi + 0x3DC) = u8(1);
    enter(c, esp, 0x66DF30u, 0x66FA75u);  // SupportSites_BuildWithIcons
    eax = memory<u32>(esp + 0x2C);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esi + 0x479) = u8(u8(ebx));
    memory<u32>(esi + 0x47C) = edi;
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66FAA8;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x66FAA1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66FAA8u);  // SizedStoragePool_ReturnBlock
at66FAA8:
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = edi;
    if (zero) goto at66FACB;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x66FAC4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x66FACBu);  // SizedStoragePool_ReturnBlock
at66FACB:
    ecx = memory<u32>(esp + 0x5C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x66C46A, "auto_mixed", "sub_66C46A", enter_66C46A},
    {0x66EA60, "auto_mixed", "HudSupportManagerScreen_Register", enter_66EA60},
};
const bool installed = install(rows);
}  // namespace
}
