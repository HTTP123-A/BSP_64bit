// xmenu5e8b20c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5e8b20c_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5e8b20c {
namespace {
// 5E8B20
// to be polished: plain form, because: plain form asked for
void enter_5E8B20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC7543Au);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x54u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebx = 0;
    memory<u32>(esp + 0x14) = ebx;
    esi = ecx;
    ecx = memory<u32>(0xF8A2FCu);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x198);
    push(c, edi);
    enter(c, esp, edx, 0x5E8B5Au);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esi + 0x14) = u8(u8(eax));
    ecx = esp + 0x40;
    if (zero) goto at5E8B7A;
    push(c, 0xCF297Cu);  // "FE_pc.main_live_title"
    enter(c, esp, 0x41E870u, 0x5E8B6Fu);  // NativeString_Assign
    eax = esp + 0x40;
    memory<u32>(esp + 0x6C) = ebx;
    push(c, eax);
    goto at5E8B91;
at5E8B7A:
    push(c, 0xCF2964u);  // "FE_pc.main_lan_title"
    enter(c, esp, 0x41E870u, 0x5E8B84u);  // NativeString_Assign
    ecx = esp + 0x40;
    memory<u32>(esp + 0x6C) = 1;
    push(c, ecx);
at5E8B91:
    push(c, ebx);
    edx = 0;
    ecx = 0;
    enter(c, esp, 0x518D60u, 0x5E8B9Bu);  // FrontEndFrame_Select
    ecx = memory<u32>(esp + 0x44);
    edi |= 0xFFFFFFFFu;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = edi;
    if (zero) goto at5E8BC1;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5E8BBAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E8BC1u);  // SizedStoragePool_ReturnBlock
at5E8BC1:
    ecx = 2;
    enter(c, esp, 0x518B90u, 0x5E8BCBu);  // FrontEndFrame_SetFlag
    ecx = memory<u32>(esi + 0xD0);
    edx = esp + 0x54;
    push(c, edx);
    enter(c, esp, 0xAA6750u, 0x5E8BDBu);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    ecx = memory<u32>(esi + 0x24);
    memory<float>(esp + 0x28) = float(fpu.pop());
    eax = esp + 0x40;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x5E8BEEu);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(0xCF2960u); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    ecx = memory<u32>(esi + 0x20);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x20));
    eax = esi + 8;
    push(c, eax);
    memory<u32>(esp + 0x20) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCF2958u));
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xD7A2F8u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    enter(c, esp, 0xA9AC40u, 0x5E8C26u);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u8>(esi + 0x14);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x60);
    push(c, eax);
    enter(c, esp, edx, 0x5E8C35u);
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u8>(esi + 0x14);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    push(c, edx);
    enter(c, esp, eax, 0x5E8C44u);
    setLow(eax, memory<u8>(esi + 0x14));
    ecx = memory<u32>(esi + 0x20);
    setLow(edx, (u8(eax) == 0) ? 1 : 0);
    push(c, 1);
    memory<u8>(ecx + 0x77) = u8(u8(edx));
    push(c, 0x10u);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = ebx;
    memory<u32>(esp + 0x44) = ebx;
    enter(c, esp, 0x41DD40u, 0x5E8C67u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebx) goto at5E8C85;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEC040u);  // "MainListbox_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E8C82u);  // _memcpy
    esp += 0xCu;
at5E8C85:
    ecx = memory<u32>(esi + 0x20);
    push(c, 1);
    edx = esp + 0x3C;
    push(c, edx);
    memory<u32>(esp + 0x74) = 2;
    enter(c, esp, 0xAA7E00u, 0x5E8C9Cu);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0x20) = eax;
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = edi;
    if (zero) goto at5E8CC3;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E8CBCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E8CC3u);  // SizedStoragePool_ReturnBlock
at5E8CC3:
    ecx = memory<u32>(esp + 0x20);
    push(c, 0);
    enter(c, esp, 0xAAB4C0u, 0x5E8CCEu);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x20);
    push(c, 0);
    push(c, 0);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, 0xA9DA30u, 0x5E8CDEu);  // GuiListbox_InsertRowWithData
    ebp = memory<u32>(ebx * 4 + 0xE08964);
    eax = 0;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x44) = eax;
    eax = ebp;
    edx = eax + 1;
at5E8CF4:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at5E8CF4;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x48;
    enter(c, esp, 0x41DD40u, 0x5E8D0Bu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == 0) goto at5E8D25;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E8D22u);  // _memcpy
    esp += 0xCu;
at5E8D25:
    fpu.push(memory<float>(esp + 0x14));
    push(c, 1);
    push(c, ecx);
    edx = esp + 0x48;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x78) = 3;
    enter(c, esp, 0xABB000u, 0x5E8D43u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x44);
    ebp |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x6C) = ebp;
    if (zero) goto at5E8D69;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E8D62u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E8D69u);  // SizedStoragePool_ReturnBlock
at5E8D69:
    fpu.push(memory<float>(edi + 0x114));
    ecx = esp + 0x28;
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCEC380u));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5E8D8F;
    ecx = esp + 0x14;
at5E8D8F:
    fpu.push(memory<float>(esp + 0x1C));
    eax = ecx;
    fpu.push(memory<float>(ecx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5E8DA1;
    eax = esp + 0x1C;
at5E8DA1:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ebx += 1;
    { const u32 left = ebx, right = 2, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    if (less) goto at5E8CC3;
    ecx = memory<u32>(esi + 0x24);
    eax = esi + 8;
    push(c, eax);
    enter(c, esp, 0xA9AC40u, 0x5E8DC3u);  // GuiListbox_SetListener
    { const u8 left = memory<u8>(esi + 0x14), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x24);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x60);
    setLow(edx, (zero) ? 1 : 0);
    push(c, edx);
    enter(c, esp, eax, 0x5E8DD5u);
    { const u8 left = memory<u8>(esi + 0x14), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x24);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    setLow(eax, (zero) ? 1 : 0);
    push(c, eax);
    enter(c, esp, edx, 0x5E8DE7u);
    { const u8 left = memory<u8>(esi + 0x14), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x24);
    setLow(eax, (zero) ? 1 : 0);
    setLow(eax, (u8(eax) == 0) ? 1 : 0);
    push(c, 1);
    memory<u8>(ecx + 0x77) = u8(u8(eax));
    edi = 0;
    push(c, 0x10u);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, 0x41DD40u, 0x5E8E10u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == edi) goto at5E8E2E;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEC040u);  // "MainListbox_Text"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E8E2Bu);  // _memcpy
    esp += 0xCu;
at5E8E2E:
    ecx = memory<u32>(esi + 0x24);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    memory<u32>(esp + 0x74) = 4;
    enter(c, esp, 0xAA7E00u, 0x5E8E45u);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0x20) = eax;
    eax = memory<u32>(esp + 0x44);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = ebp;
    if (zero) goto at5E8E6C;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E8E65u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E8E6Cu);  // SizedStoragePool_ReturnBlock
at5E8E6C:
    ebx = 0;
    setLow(ebx, (memory<u8>(esi + 0x14) == u8(ebx)) ? 1 : 0);
    if (s32(ebx) >= 3) goto at5E8F75;
    ecx = ecx;
at5E8E80:
    ecx = memory<u32>(esp + 0x20);
    push(c, 0);
    enter(c, esp, 0xAAB4C0u, 0x5E8E8Bu);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x24);
    push(c, 0);
    push(c, 0);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, 0xA9DA30u, 0x5E8E9Bu);  // GuiListbox_InsertRowWithData
    ebp = memory<u32>(ebx * 4 + 0xE08974);
    eax = 0;
    memory<u32>(esp + 0x38) = eax;
    memory<u32>(esp + 0x3C) = eax;
    eax = ebp;
    edx = eax + 1;
at5E8EB1:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at5E8EB1;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0x41DD40u, 0x5E8EC8u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == 0) goto at5E8EE2;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E8EDFu);  // _memcpy
    esp += 0xCu;
at5E8EE2:
    fpu.push(memory<float>(esp + 0x14));
    push(c, 1);
    push(c, ecx);
    edx = esp + 0x40;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x78) = 5;
    enter(c, esp, 0xABB000u, 0x5E8F00u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x3C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 0xFFFFFFFFu;
    if (zero) goto at5E8F27;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E8F20u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E8F27u);  // SizedStoragePool_ReturnBlock
at5E8F27:
    fpu.push(memory<float>(edi + 0x114));
    ecx = esp + 0x28;
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCEC380u));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5E8F4D;
    ecx = esp + 0x14;
at5E8F4D:
    fpu.push(memory<float>(esp + 0x1C));
    eax = ecx;
    fpu.push(memory<float>(ecx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5E8F5F;
    eax = esp + 0x1C;
at5E8F5F:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ebx += 1;
    { const u32 left = ebx, right = 3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    if (less) goto at5E8E80;
at5E8F75:
    ecx = memory<u32>(esi + 0x24);
    push(c, 1);
    push(c, 1);
    enter(c, esp, 0xA9CF30u, 0x5E8F81u);  // GuiListbox_ResetHighlight
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A2F8u));
    ebp = 0;
    push(c, ebp);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xA9CEB0u, 0x5E8FA2u);  // GuiListbox_SetField124
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, 0xA9C310u, 0x5E8FAAu);  // GuiListbox_SelectFirstSelectable
    fpu.push(memory<float>(esp + 0x28));
    push(c, ebp);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x24);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xA9CEB0u, 0x5E8FBBu);  // GuiListbox_SetField124
    eax = memory<u32>(esi + 0xF4);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x24);
    if (zero) goto at5E8FD1;
    push(c, eax);
    enter(c, esp, 0xA9C7C0u, 0x5E8FCFu);  // GuiListbox_SelectIndex
    goto at5E8FD6;
at5E8FD1:
    enter(c, esp, 0xA9C310u, 0x5E8FD6u);  // GuiListbox_SelectFirstSelectable
at5E8FD6:
    ebx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(0xF8ABE8u);
    ebx += 0x650u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0xA3E520u, 0x5E8FF1u);  // XenonSystemManager_IsLiveEnabledAccount
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = 0xCF2940u;  // "FE.multi_gamertag"
    if (!zero) goto at5E8FFF;
    eax = 0xCF292Cu;  // "FE.multi_playername"
at5E8FFF:
    ecx = memory<u32>(esi + 0x30);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x5E900Au);  // GuiText_SetLocalisedCString
    { const u32 left = memory<u32>(ebx + 0x50), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = ebx + 0x50;
    if (!carry && !zero) goto at5E9015;
    edi = ebx + 0x3C;
at5E9015:
    eax = esp + 0x30;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x34) = ebp;
    if (zero) goto at5E904D;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x38;
    enter(c, esp, 0x41DD40u, 0x5E9033u);  // NativeString_Resize
    if (memory<u32>(edi) == ebp) goto at5E904D;
    ecx = memory<u32>(esp + 0x30);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x34);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E904Au);  // _memcpy
    esp += 0xCu;
at5E904D:
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 6;
    if (zero) goto at5E907D;
    push(c, 0xCEF794u);  // "globals.newplayer"
    push(c, eax);
    enter(c, esp, 0xBF7FBFu, 0x5E9068u);  // __stricmp
    esp += 8;
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at5E907D;
    push(c, 1);
    ecx = esp + 0x34;
    push(c, ecx);
    goto at5E9083;
at5E907D:
    push(c, ebp);
    edx = esp + 0x34;
    push(c, edx);
at5E9083:
    ecx = memory<u32>(esi + 0x34);
    enter(c, esp, 0xABAED0u, 0x5E908Bu);  // GuiText_SetLocalisedSource
    ecx = ebx;
    enter(c, esp, 0x574050u, 0x5E9092u);  // SessionFilter_ReadRankSetting
    ebp = u8(eax);
    ebp -= 1;
    if (s32(ebp) >= 0) goto at5E909E;
    ebp = 0;
    goto at5E90A8;
at5E909E:
    if (s32(ebp) <= 19) goto at5E90A8;
    ebp = 0x13u;
at5E90A8:
    eax = memory<u32>(ebp * 4 + 0xE08E00);
    ecx = memory<u32>(esi + 0x44);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x5E90BAu);  // GuiText_SetLocalisedCString
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x50);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edi = 0;
    push(c, edi);
    push(c, ebp);
    enter(c, esp, eax, 0x5E90D1u);
    ecx = memory<u32>(esi + 0x38);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x5E90DCu);
    ecx = memory<u32>(esi + 0x3C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x5E90E7u);
    ecx = memory<u32>(esi + 0x54);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x5E90F2u);
    ecx = memory<u32>(esi + 0x58);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x5E90FDu);
    ecx = memory<u32>(esi + 0x5C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x5E9108u);
    ecx = ebx;
    enter(c, esp, 0x574050u, 0x5E910Fu);  // SessionFilter_ReadRankSetting
    if (u8(eax) == 0x14u) goto at5E918F;
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = edi;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, 0x41DD40u, 0x5E9128u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == edi) goto at5E9146;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCEF15Cu);  // "RANK"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E9143u);  // _memcpy
    esp += 0xCu;
at5E9146:
    ecx = memory<u32>(0xE19900u);
    edx = esp + 0x28;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x70) = u8(7);
    memory<u32>(esp + 0x1C) = 1;
    enter(c, esp, 0x50FC30u, 0x5E9166u);  // AwardTable_FindRecord
    edi = eax;
    ecx = memory<u32>(edi + 0x48);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebx = ebp + 1;
    if (zero) goto at5E917E;
    eax = memory<u32>(edi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at5E9183;
at5E917E:
    enter(c, esp, 0xBF6713u, 0x5E9183u);  // LIBCRT_unmatched_00bf6713
at5E9183:
    eax = memory<u32>(edi + 0x48);
    ecx = memory<u32>(eax + ebx * 4);
    memory<u32>(esp + 0x20) = ecx;
    goto at5E9193;
at5E918F:
    memory<u32>(esp + 0x20) = edi;
at5E9193:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 1); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 6;
    if (zero) goto at5E91C9;
    memory<u32>(esp + 0x18) &= 0xFFFFFFFEu;
    if (memory<u32>(esp + 0x2C) == 0) goto at5E91C9;
    eax = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edx);
    enter(c, esp, 0x419CC0u, 0x5E91C2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E91C9u);  // SizedStoragePool_ReturnBlock
at5E91C9:
    ecx = memory<u32>(esp + 0x14);
    enter(c, esp, 0x574050u, 0x5E91D2u);  // SessionFilter_ReadRankSetting
    edi = 0;
    if (u8(eax) <= 1) goto at5E924A;
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, 0x41DD40u, 0x5E91EDu);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x44);
    if (ebx == edi) goto at5E920B;
    eax = memory<u32>(esp + 0x40);
    eax += 1;
    push(c, eax);
    push(c, 0xCEF15Cu);  // "RANK"
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0x5E9208u);  // _memcpy
    esp += 0xCu;
at5E920B:
    memory<u32>(esp + 0x18) |= 2;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = memory<u32>(0xE19900u);
    ecx += 0x10u;
    memory<u8>(esp + 0x70) = u8(8);
    enter(c, esp, 0x50FC30u, 0x5E9228u);  // AwardTable_FindRecord
    edi = eax;
    ecx = memory<u32>(edi + 0x48);
    if (ecx == 0) goto at5E923D;
    eax = memory<u32>(edi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E9242;
at5E923D:
    enter(c, esp, 0xBF6713u, 0x5E9242u);  // LIBCRT_unmatched_00bf6713
at5E9242:
    edx = memory<u32>(edi + 0x48);
    edi = memory<u32>(edx + ebp * 4);
    goto at5E924E;
at5E924A:
    ebx = memory<u32>(esp + 0x44);
at5E924E:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 2); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 6;
    if (zero) goto at5E9278;
    if (ebx == 0) goto at5E9278;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0x5E9271u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E9278u);  // SizedStoragePool_ReturnBlock
at5E9278:
    ebx = memory<u32>(esp + 0x14);
    ecx = memory<u32>(ebx + 0x64);
    enter(c, esp, 0x90BF50u, 0x5E9284u);  // MissionProgress_SumMultiScores
    { const u32 left = memory<u32>(ebx + 0x30), right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ebp = eax;
    if (!zero) goto at5E928F;
    memory<u32>(ebx + 0x30) = ebp;
at5E928F:
    ecx = memory<u32>(esp + 0x20);
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    edx = 0;
    if (ecx != edx) goto at5E92AF;
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    goto at5E92F7;
at5E92AF:
    eax = memory<u32>(ebx + 0x30);
    if (s32(eax) < s32(edi)) goto at5E92D2;
    eax -= edi;
    memory<u32>(esp + 0x28) = eax;
    fpu.push(memory<s32>(esp + 0x28));
    eax = ecx;
    eax -= edi;
    memory<u32>(esp + 0x28) = eax;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x28));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    goto at5E92DB;
at5E92D2:
    x0 = {};
    memory<u32>(esp + 0x1C) = x0.u[0];
at5E92DB:
    eax = ebp;
    eax -= edi;
    memory<u32>(esp + 0x28) = eax;
    fpu.push(memory<s32>(esp + 0x28));
    eax = ecx;
    eax -= edi;
    memory<u32>(esp + 0x28) = eax;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x28));
    memory<float>(esp + 0x18) = float(fpu.pop());
at5E92F7:
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx + 0x30) = ebp;
    if (zero) goto at5E943E;
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = edx;
    memory<u32>(esp + 0x34) = edx;
    enter(c, esp, 0x41DD40u, 0x5E9317u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == 0) goto at5E9335;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF2928u);  // " / "
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E9332u);  // _memcpy
    esp += 0xCu;
at5E9335:
    edx = memory<u32>(esp + 0x20);
    push(c, edx);
    ecx = esp + 0x58;
    memory<u8>(esp + 0x70) = u8(9);
    enter(c, esp, 0x4260B0u, 0x5E9348u);  // NativeString_FromInt
    edi = eax;
    push(c, ebp);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x70) = u8(0xAu);
    enter(c, esp, 0x4260B0u, 0x5E9359u);  // NativeString_FromInt
    ecx = esp + 0x28;
    push(c, ecx);
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(0xBu);
    enter(c, esp, 0x4261A0u, 0x5E936Fu);  // NativeString_Concat
    push(c, edi);
    ecx = esp + 0x50;
    push(c, ecx);
    setLow(ebx, 0xCu);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(u8(ebx));
    enter(c, esp, 0x4261A0u, 0x5E9382u);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x3C);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0x74) = u8(0xDu);
    enter(c, esp, 0xABAED0u, 0x5E9392u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x50);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(u8(ebx));
    if (zero) goto at5E93B5;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E93AEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E93B5u);  // SizedStoragePool_ReturnBlock
at5E93B5:
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xBu);
    if (zero) goto at5E93D9;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5E93D2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E93D9u);  // SizedStoragePool_ReturnBlock
at5E93D9:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xAu);
    if (zero) goto at5E93FD;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5E93F6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E93FDu);  // SizedStoragePool_ReturnBlock
at5E93FD:
    ecx = memory<u32>(esp + 0x58);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(9);
    if (zero) goto at5E9421;
    eax = memory<u32>(esp + 0x54);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5E941Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E9421u);  // SizedStoragePool_ReturnBlock
at5E9421:
    { const u32 left = memory<u32>(esp + 0x2C), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(6);
    if (zero) goto at5E947C;
    eax = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edx);
    goto at5E9470;
at5E943E:
    push(c, ebp);
    ecx = esp + 0x58;
    enter(c, esp, 0x4260B0u, 0x5E9448u);  // NativeString_FromInt
    ecx = memory<u32>(esi + 0x3C);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0x74) = u8(0xEu);
    enter(c, esp, 0xABAED0u, 0x5E9458u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x58);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(6);
    if (zero) goto at5E947C;
    ecx = memory<u32>(esp + 0x54);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
at5E9470:
    enter(c, esp, 0x419CC0u, 0x5E9475u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E947Cu);  // SizedStoragePool_ReturnBlock
at5E947C:
    ecx = memory<u32>(esi + 0x54);
    enter(c, esp, 0xAA6740u, 0x5E9484u);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x5C);
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, 0xAA6740u, 0x5E9497u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    x0 = {};
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    { const u32 bits = memory<u32>(esp + 0x1C); x2 = {}; x2.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCF2920u));
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    memory<float>(esp + 0x4C) = float(fpu.pop());
    if (carry || zero) goto at5E94C9;
    memory<u32>(esp + 0x1C) = x0.u[0];
    goto at5E94D4;
at5E94C9:
    if (!(x2.f[0] > x1.f[0])) goto at5E94D4;
    memory<u32>(esp + 0x1C) = x1.u[0];
at5E94D4:
    { const u32 bits = memory<u32>(esp + 0x18); x2 = {}; x2.u[0] = bits; }
    if (!(x0.f[0] > x2.f[0])) goto at5E94E7;
    memory<u32>(esp + 0x18) = x0.u[0];
    goto at5E94F2;
at5E94E7:
    if (!(x2.f[0] > x1.f[0])) goto at5E94F2;
    memory<u32>(esp + 0x18) = x1.u[0];
at5E94F2:
    fpu.push(memory<float>(esp + 0x4C));
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1C));
    ecx = memory<u32>(esi + 0x54);
    memory<u32>(esp + 0x58) = x0.u[0];
    edx = esp + 0x54;
    memory<float>(esp + 0x54) = float(fpu.pop());
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    push(c, edx);
    enter(c, esp, eax, 0x5E9519u);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x58);
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, edx, 0x5E9540u);
    ecx = memory<u32>(esi + 0x48);
    push(c, 1);
    push(c, 0xCE3A0Cu);
    enter(c, esp, 0xABBE50u, 0x5E954Fu);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x4C);
    push(c, 1);
    push(c, 0xCE3A0Cu);
    enter(c, esp, 0xABBE50u, 0x5E955Eu);  // GuiText_SetLocalisedCString
    ebx = memory<u32>(esi + 0xD8);
    eax = memory<u32>(ebx + 0x68);
    ebp = memory<u32>(eax);
    ebx += 0x64u;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x44) = ebp;
at5E9574:
    eax = memory<u32>(esi + 0xD8);
    edi = memory<u32>(eax + 0x68);
    eax += 0x64u;
    if (ebx == eax) goto at5E9589;
    enter(c, esp, 0xBF6713u, 0x5E9589u);  // LIBCRT_unmatched_00bf6713
at5E9589:
    if (ebp == edi) goto at5E9775;
    if (ebp != memory<u32>(ebx + 4)) goto at5E959B;
    enter(c, esp, 0xBF6713u, 0x5E959Bu);  // LIBCRT_unmatched_00bf6713
at5E959B:
    eax = memory<u32>(ebp + 8);
    if (memory<u8>(eax + 0x76) == 0) goto at5E9752;
    ebx = memory<u32>(esp + 0x44);
    ecx = memory<u32>(esp + 0x1C);
    if (ebx != memory<u32>(ecx + 4)) goto at5E95BA;
    enter(c, esp, 0xBF6713u, 0x5E95BAu);  // LIBCRT_unmatched_00bf6713
at5E95BA:
    ecx = memory<u32>(ebx + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x28);
    enter(c, esp, eax, 0x5E95C4u);
    ebp = 0;
    edi = eax;
    ecx = esp + 0x28;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x28) = ebp;
    memory<u32>(esp + 0x2C) = ebp;
    if (zero) goto at5E95FC;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0x41DD40u, 0x5E95E2u);  // NativeString_Resize
    if (memory<u32>(edi) == ebp) goto at5E95FC;
    edx = memory<u32>(esp + 0x28);
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(esp + 0x2C);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0x5E95F9u);  // _memcpy
    esp += 0xCu;
at5E95FC:
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x54;
    memory<u8>(esp + 0x74) = u8(0xFu);
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, 0x41DD40u, 0x5E9616u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x50);
    if (eax == ebp) goto at5E9634;
    edx = memory<u32>(esp + 0x4C);
    edx += 1;
    push(c, edx);
    push(c, 0xCF2904u);  // "achievement_lock_Icon"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x5E9631u);  // _memcpy
    esp += 0xCu;
at5E9634:
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = ebx, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x10u);
    if (!zero) goto at5E9647;
    enter(c, esp, 0xBF6713u, 0x5E9647u);  // LIBCRT_unmatched_00bf6713
at5E9647:
    edx = memory<u32>(esp + 0x44);
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(edx + 8);
    enter(c, esp, 0xAA7E00u, 0x5E965Au);  // GuiWidget_FindChildByName
    edi = memory<u32>(esp + 0x14);
    edi += 0xA0u;
    ecx = esp + 0x28;
    ebx = eax;
    eax = memory<u32>(edi + 4);
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0x28) = eax;
    enter(c, esp, 0x4BF370u, 0x5E9679u);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = eax;
    memory<u32>(esp + 0x58) = ebp;
    if (!zero) goto at5E9688;
    enter(c, esp, 0xBF6713u, 0x5E9688u);  // LIBCRT_unmatched_00bf6713
at5E9688:
    { const u32 left = ebp, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x54) = edi;
    if (zero) goto at5E96C2;
    if (memory<u32>(esp + 0x28) != 0) goto at5E96A1;
    eax = memory<u32>(ebp + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at5E96B8;
at5E96A1:
    if (memory<u32>(ebp + 0xC) == 0) goto at5E96BC;
    edx = memory<u32>(ebp + 0x10);
    eax = memory<u32>(esp + 0x2C);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7FBFu, 0x5E96B5u);  // __stricmp
    esp += 8;
at5E96B8:
    if (s32(eax) < 0) goto at5E96C2;
at5E96BC:
    eax = esp + 0x54;
    goto at5E96D1;
at5E96C2:
    ecx = memory<u32>(edi + 4);
    memory<u32>(esp + 0x3C) = ecx;
    memory<u32>(esp + 0x38) = edi;
    eax = esp + 0x38;
at5E96D1:
    ecx = memory<u32>(eax);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebp = memory<u32>(eax + 4);
    if (zero) goto at5E96DE;
    if (ecx == edi) goto at5E96E3;
at5E96DE:
    enter(c, esp, 0xBF6713u, 0x5E96E3u);  // LIBCRT_unmatched_00bf6713
at5E96E3:
    if (ebp == memory<u32>(esp + 0x24)) goto at5E96F9;
    edx = esp + 0x28;
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x5070C0u, 0x5E96F5u);  // STL_CaseInsensitiveStringIntMap_Index
    eax = memory<u32>(eax);
    goto at5E96FB;
at5E96F9:
    eax = 0;
at5E96FB:
    edx = memory<u32>(ebx);
    edx = memory<u32>(edx + 0x34);
    setLow(eax, (s32(eax) <= 0) ? 1 : 0);
    ecx = ebx;
    push(c, eax);
    enter(c, esp, edx, 0x5E970Au);
    eax = memory<u32>(esp + 0x50);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xFu);
    if (zero) goto at5E972E;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E9727u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E972Eu);  // SizedStoragePool_ReturnBlock
at5E972E:
    eax = memory<u32>(esp + 0x2C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(6);
    if (zero) goto at5E9752;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x5E974Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E9752u);  // SizedStoragePool_ReturnBlock
at5E9752:
    edi = memory<u32>(esp + 0x44);
    edx = memory<u32>(esp + 0x1C);
    if (edi != memory<u32>(edx + 4)) goto at5E9764;
    enter(c, esp, 0xBF6713u, 0x5E9764u);  // LIBCRT_unmatched_00bf6713
at5E9764:
    eax = memory<u32>(edi);
    ebx = memory<u32>(esp + 0x1C);
    memory<u32>(esp + 0x44) = eax;
    ebp = eax;
    goto at5E9574;
at5E9775:
    ecx = memory<u32>(0xF8A2FCu);
    if (memory<u8>(ecx + 0x4C) != 0) goto at5E9794;
    ecx = memory<u32>(0xE188A8u);
    push(c, 0);
    ecx += 0x1EF0u;
    enter(c, esp, 0x76FAD0u, 0x5E9794u);  // Session_SetMode
at5E9794:
    ecx = memory<u32>(esp + 0x34);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 0xFFFFFFFFu;
    if (zero) goto at5E97BB;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x5E97B4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x5E97BBu);  // SizedStoragePool_ReturnBlock
at5E97BB:
    ecx = memory<u32>(esp + 0x64);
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
    {0x5E8B20, "auto_menu", "MultiMainMenuScreen_Enter", enter_5E8B20},
};
const bool installed = install(rows);
}  // namespace
}
