// xshared630069l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared630069l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared630069l {
namespace {
// 630069
// to be polished: plain form, because: plain form asked for
void enter_630069(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    goto at630069;
at62FAD5:
    { const u32 result = u32(ebp); zero = result == 0; }
    eax = memory<u32>(ecx + 4);
    edi = memory<u32>(esp + 0x38);
    memory<u32>(esp + 0x6C) = eax;
    if (zero) goto at62FAE8;
    if (ebp == ecx) goto at62FAED;
at62FAE8:
    enter(c, esp, 0xBF6713u, 0x62FAEDu);  // LIBCRT_unmatched_00bf6713
at62FAED:
    if (esi == memory<u32>(esp + 0x6C)) goto at630161;
    if (ebp != 0) goto at62FB00;
    enter(c, esp, 0xBF6713u, 0x62FB00u);  // LIBCRT_unmatched_00bf6713
at62FB00:
    if (esi != memory<u32>(ebp + 4)) goto at62FB0A;
    enter(c, esp, 0xBF6713u, 0x62FB0Au);  // LIBCRT_unmatched_00bf6713
at62FB0A:
    memory<u8>(esp + 0x97) = u8((memory<u32>(esi + 0x1C) != 0) ? 1 : 0);
    if (memory<u32>(esp + 0x40) != 0) goto at62FB3B;
    if (esi != memory<u32>(ebp + 4)) goto at62FB27;
    enter(c, esp, 0xBF6713u, 0x62FB27u);  // LIBCRT_unmatched_00bf6713
at62FB27:
    eax = esi + 0xC;
    ecx = esp + 0xD3C;
    push(c, eax);
    push(c, ecx);
    ecx = edi + 0x21C;
    goto at62FB57;
at62FB3B:
    if (esi != memory<u32>(ebp + 4)) goto at62FB45;
    enter(c, esp, 0xBF6713u, 0x62FB45u);  // LIBCRT_unmatched_00bf6713
at62FB45:
    eax = esi + 0xC;
    push(c, eax);
    edx = esp + 0xD30;
    push(c, edx);
    ecx = edi + 0x240;
at62FB57:
    enter(c, esp, 0x61F340u, 0x62FB5Cu);
    { const u32 left = memory<u32>(esp + 0x40), right = 0, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(eax);
    ebp = memory<u32>(eax + 4);
    eax = edi + 0x21C;
    if (zero) goto at62FB74;
    eax = edi + 0x240;
at62FB74:
    { const u32 result = u32(esi); zero = result == 0; }
    edi = memory<u32>(eax + 4);
    if (zero) goto at62FB7F;
    if (esi == eax) goto at62FB84;
at62FB7F:
    enter(c, esp, 0xBF6713u, 0x62FB84u);  // LIBCRT_unmatched_00bf6713
at62FB84:
    setLow(eax, (ebp != edi) ? 1 : 0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x1F) = u8(u8(eax));
    if (zero) goto at62FBAD;
    if (esi != 0) goto at62FB9A;
    enter(c, esp, 0xBF6713u, 0x62FB9Au);  // LIBCRT_unmatched_00bf6713
at62FB9A:
    if (ebp != memory<u32>(esi + 4)) goto at62FBA4;
    enter(c, esp, 0xBF6713u, 0x62FBA4u);  // LIBCRT_unmatched_00bf6713
at62FBA4:
    memory<u8>(esp + 0x1F) = u8((memory<u32>(ebp + 0x1C) != 0) ? 1 : 0);
at62FBAD:
    ecx = memory<u32>(ebx + 0xDC);
    push(c, 0);
    enter(c, esp, 0xAAB4C0u, 0x62FBBAu);  // GuiWidget_CloneSubtree
    push(c, 0xCE3A70u);
    ecx = esp + 0x8C;
    edi = eax;
    enter(c, esp, 0x41E870u, 0x62FBCDu);  // NativeString_Assign
    push(c, 0xCF4DD0u);  // "number_Text"
    ecx = esp + 0x2B0;
    memory<u32>(esp + 0xE78) = 0x56u;
    enter(c, esp, 0x41E870u, 0x62FBE9u);  // NativeString_Assign
    eax = memory<u32>(esp + 0x58);
    push(c, eax);
    ecx = esp + 0x884;
    memory<u8>(esp + 0xE78) = u8(0x57u);
    enter(c, esp, 0x4260B0u, 0x62FC02u);  // NativeString_FromInt
    ecx = esp + 0x88;
    push(c, ecx);
    edx = esp + 0xA64;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0x58u);
    enter(c, esp, 0x4261A0u, 0x62FC21u);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    push(c, 1);
    eax = esp + 0x2B8;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0xE84) = u8(0x59u);
    enter(c, esp, 0xAA7E00u, 0x62FC3Du);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x62FC44u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA64);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x58u);
    if (zero) goto at62FC71;
    ecx = memory<u32>(esp + 0xA60);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x62FC6Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x62FC71u);  // SizedStoragePool_ReturnBlock
at62FC71:
    ecx = memory<u32>(esp + 0x884);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x57u);
    if (zero) goto at62FC9E;
    eax = memory<u32>(esp + 0x880);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x62FC97u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x62FC9Eu);  // SizedStoragePool_ReturnBlock
at62FC9E:
    ecx = memory<u32>(esp + 0x2B0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x56u);
    if (zero) goto at62FCCB;
    eax = memory<u32>(esp + 0x2AC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x62FCC4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x62FCCBu);  // SizedStoragePool_ReturnBlock
at62FCCB:
    ecx = memory<u32>(esp + 0x8C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at62FCFB;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x62FCF4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x62FCFBu);  // SizedStoragePool_ReturnBlock
at62FCFB:
    if (memory<u8>(esp + 0x1F) == 0) goto at62FD3F;
    ebp = memory<u32>(esp + 0x34);
    ecx = memory<u32>(esp + 0x30);
    if (ebp != memory<u32>(ecx + 4)) goto at62FD14;
    enter(c, esp, 0xBF6713u, 0x62FD14u);  // LIBCRT_unmatched_00bf6713
at62FD14:
    push(c, 0x7FFFFFFFu);
    push(c, 1);
    edx = esp + 0x898;
    push(c, edx);
    ecx = ebp + 0xC;
    enter(c, esp, 0x469840u, 0x62FD2Bu);  // NativeString_Substring
    esi = eax;
    memory<u32>(esp + 0x20) |= 0x10u;
    memory<u32>(esp + 0xE74) = 0x5Au;
    goto at62FD66;
at62FD3F:
    push(c, 0xCEFCE8u);  // "globals.obj_hid"
    ecx = esp + 0xA74;
    enter(c, esp, 0x41E870u, 0x62FD50u);  // NativeString_Assign
    esi = eax;
    memory<u32>(esp + 0x20) |= 0x20u;
    ebp = memory<u32>(esp + 0x34);
    memory<u32>(esp + 0xE74) = 0x5Bu;
at62FD66:
    push(c, 0xCF552Cu);  // "primary_Text"
    ecx = esp + 0x55C;
    enter(c, esp, 0x41E870u, 0x62FD77u);  // NativeString_Assign
    push(c, 1);
    push(c, esi);
    push(c, 1);
    eax = esp + 0x564;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE84) = 0x5Cu;
    enter(c, esp, 0xAA7E00u, 0x62FD96u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x62FD9Du);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x55C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x5Bu);
    if (zero) goto at62FDCA;
    ecx = memory<u32>(esp + 0x558);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x62FDC3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x62FDCAu);  // SizedStoragePool_ReturnBlock
at62FDCA:
    { const u8 result = u8(memory<u8>(esp + 0x20) & 0x20u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x5Au;
    if (zero) goto at62FE06;
    ecx = memory<u32>(esp + 0xA74);
    memory<u32>(esp + 0x20) &= 0xFFFFFFDFu;
    if (ecx == 0) goto at62FE06;
    eax = memory<u32>(esp + 0xA70);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x62FDFFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x62FE06u);  // SizedStoragePool_ReturnBlock
at62FE06:
    { const u8 result = u8(memory<u8>(esp + 0x20) & 0x10u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at62FE42;
    ecx = memory<u32>(esp + 0x894);
    memory<u32>(esp + 0x20) &= 0xFFFFFFEFu;
    if (ecx == 0) goto at62FE42;
    eax = memory<u32>(esp + 0x890);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x62FE3Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x62FE42u);  // SizedStoragePool_ReturnBlock
at62FE42:
    { const u8 left = memory<u8>(esp + 0x97), right = 0, result = u8(left - right); zero = result == 0; }
    esi = 0xCF5514u;  // "^FE.rewards_completed"
    if (!zero) goto at62FE56;
    esi = 0xCF5500u;  // "^FE.rewards_failed"
at62FE56:
    push(c, 0xCF54ECu);  // "primary_value_Text"
    ecx = esp + 0x2C0;
    enter(c, esp, 0x41E870u, 0x62FE67u);  // NativeString_Assign
    push(c, 1);
    push(c, esi);
    push(c, 1);
    ecx = esp + 0x2C8;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE84) = 0x5Du;
    enter(c, esp, 0xAA7E00u, 0x62FE86u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABBE50u, 0x62FE8Du);  // GuiText_SetLocalisedCString
    eax = memory<u32>(esp + 0x2C0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at62FEBD;
    ecx = memory<u32>(esp + 0x2BC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x62FEB6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x62FEBDu);  // SizedStoragePool_ReturnBlock
at62FEBD:
    edx = memory<u32>(esp + 0x30);
    if (ebp != memory<u32>(edx + 4)) goto at62FECB;
    enter(c, esp, 0xBF6713u, 0x62FECBu);  // LIBCRT_unmatched_00bf6713
at62FECB:
    eax = memory<u32>(esp + 0x34);
    esi = memory<u32>(esp + 0x24);
    eax += 0x14u;
    push(c, eax);
    ecx = esp + 0xA4;
    esi += 0x18u;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x61EC70u, 0x62FEE9u);
    ebp = memory<u32>(esp + 0xA0);
    { const u32 result = u32(ebp); zero = result == 0; }
    edx = memory<u32>(esi + 4);
    memory<u32>(esp + 0xAC) = edx;
    if (zero) goto at62FF02;
    if (ebp == esi) goto at62FF07;
at62FF02:
    enter(c, esp, 0xBF6713u, 0x62FF07u);  // LIBCRT_unmatched_00bf6713
at62FF07:
    esi = memory<u32>(esp + 0xA4);
    if (esi == memory<u32>(esp + 0xAC)) goto at62FF4E;
    if (ebp != 0) goto at62FF20;
    enter(c, esp, 0xBF6713u, 0x62FF20u);  // LIBCRT_unmatched_00bf6713
at62FF20:
    if (esi != memory<u32>(ebp + 4)) goto at62FF2A;
    enter(c, esp, 0xBF6713u, 0x62FF2Au);  // LIBCRT_unmatched_00bf6713
at62FF2A:
    eax = memory<u32>(esi + 0x14);
    push(c, eax);
    ecx = esp + 0x8A4;
    enter(c, esp, 0x4260B0u, 0x62FF3Au);  // NativeString_FromInt
    esi = eax;
    memory<u32>(esp + 0x20) |= 0x40u;
    memory<u32>(esp + 0xE74) = 0x5Eu;
    goto at62FF74;
at62FF4E:
    push(c, 0xCE43BCu);
    ecx = esp + 0xA84;
    enter(c, esp, 0x41E870u, 0x62FF5Fu);  // NativeString_Assign
    esi = eax;
    memory<u32>(esp + 0x20) |= 0x80u;
    memory<u32>(esp + 0xE74) = 0x5Fu;
at62FF74:
    push(c, 0xCF54D0u);  // "primary_point_value_Text"
    ecx = esp + 0x758;
    enter(c, esp, 0x41E870u, 0x62FF85u);  // NativeString_Assign
    push(c, 0);
    push(c, esi);
    push(c, 1);
    ecx = esp + 0x760;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE84) = 0x60u;
    enter(c, esp, 0xAA7E00u, 0x62FFA4u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x62FFABu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x758);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x5Fu);
    if (zero) goto at62FFD8;
    ecx = memory<u32>(esp + 0x754);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x62FFD1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x62FFD8u);  // SizedStoragePool_ReturnBlock
at62FFD8:
    { const u8 result = u8(memory<u8>(esp + 0x20) & 0x80u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x5Eu;
    if (zero) goto at630017;
    ecx = memory<u32>(esp + 0xA84);
    memory<u32>(esp + 0x20) &= 0xFFFFFF7Fu;
    if (ecx == 0) goto at630017;
    eax = memory<u32>(esp + 0xA80);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x630010u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630017u);  // SizedStoragePool_ReturnBlock
at630017:
    esi |= 0xFFFFFFFFu;
    { const u8 result = u8(memory<u8>(esp + 0x20) & 0x40u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630052;
    ecx = memory<u32>(esp + 0x8A4);
    memory<u32>(esp + 0x20) &= 0xFFFFFFBFu;
    if (ecx == 0) goto at630052;
    eax = memory<u32>(esp + 0x8A0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63004Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630052u);  // SizedStoragePool_ReturnBlock
at630052:
    if (memory<u8>(esp + 0x97) != 0) goto at630106;
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC9C) = x0.u[0];
    goto at630071;
at630069:
    memory<x32::Xmm>(esp + 0xC9C) = x0;
at630071:
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCA0) = x0.u[0];
    memory<u32>(esp + 0xCA4) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF54ECu);  // "primary_value_Text"
    ecx = esp + 0x2D0;
    memory<u32>(esp + 0xCAC) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x6300ADu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x2D0;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x61u;
    enter(c, esp, 0xAA7E00u, 0x6300C9u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC9C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6300DAu);
    eax = memory<u32>(esp + 0x2D0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630106;
    ecx = memory<u32>(esp + 0x2CC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6300FFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630106u);  // SizedStoragePool_ReturnBlock
at630106:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, edx, 0x630111u);
    eax = esp + 0x14;
    push(c, eax);
    ecx = ebx + 0xF8;
    memory<u32>(esp + 0x18) = edi;
    enter(c, esp, 0x52ED20u, 0x630125u);  // CreditsScreen_PushWidget
    ecx = esp + 0x78;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0xAA8240u, 0x630131u);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 0x7C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF5550u));
    ecx = esp + 0x30;
    memory<float>(esp + 0x7C) = float(fpu.pop());
    enter(c, esp, 0x57F010u, 0x630148u);
    memory<u32>(esp + 0x58) += 1;
    ecx = memory<u32>(esp + 0x90);
    esi = memory<u32>(esp + 0x34);
    ebp = memory<u32>(esp + 0x30);
    goto at62FAD5;
at630161:
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF0B20u));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x7C));
    memory<float>(esp + 0x7C) = float(fpu.pop());
    goto at630188;
at630188:
    eax = memory<u32>(0xE188A8u);
    memory<u8>(0xE08C8Bu) = u8(0);
    if (memory<u32>(eax + 0x1FE4) == 0) goto at6301A7;
    memory<u32>(esp + 0x40) = 2;
    goto at6301B1;
at6301A7:
    ecx = memory<u32>(eax + 0x6AC);
    memory<u32>(esp + 0x40) = ecx;
at6301B1:
    ecx = memory<u32>(ebx + 0x10C);
    edx = esp + 0x134;
    push(c, edx);
    enter(c, esp, 0xAA6750u, 0x6301C4u);  // GuiWidget_GetResolvedPosition
    ecx = memory<u32>(ebx + 0x110);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, 0xAA6750u, 0x6301D7u);  // GuiWidget_GetResolvedPosition
    ecx = esp + 0xCC;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x114);
    enter(c, esp, 0xAA6750u, 0x6301EAu);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(esp + 0x134); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x138); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x4C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x13C); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF54B8u);  // "separator_line_FrameBox"
    ecx = esp + 0x56C;
    memory<u32>(esp + 0x54) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x630228u);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    edx = esp + 0x56C;
    push(c, edx);
    memory<u32>(esp + 0xE7C) = 0x62u;
    enter(c, esp, 0xAA7E00u, 0x630248u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA67F0u, 0x63024Fu);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x740) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x744) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x56C);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x748) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6302A7;
    ecx = memory<u32>(esp + 0x568);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6302A0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6302A7u);  // SizedStoragePool_ReturnBlock
at6302A7:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x2E0;
    enter(c, esp, 0x41E870u, 0x6302B8u);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    eax = esp + 0x2E0;
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x63u;
    enter(c, esp, 0xAA7E00u, 0x6302D8u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA67F0u, 0x6302DFu);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x80C) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x810) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x2E0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x814) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630334;
    ecx = memory<u32>(esp + 0x2DC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63032Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630334u);  // SizedStoragePool_ReturnBlock
at630334:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x6BC;
    enter(c, esp, 0x41E870u, 0x630345u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x6BC;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x10C);
    memory<u32>(esp + 0xE7C) = 0x64u;
    enter(c, esp, 0xAA7E00u, 0x630365u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA67F0u, 0x63036Cu);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7BC) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7C0) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x6BC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x7C4) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6303C1;
    ecx = memory<u32>(esp + 0x6B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6303BAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6303C1u);  // SizedStoragePool_ReturnBlock
at6303C1:
    push(c, 0xCF5484u);  // "vline2_FrameBox"
    ecx = esp + 0x2F0;
    enter(c, esp, 0x41E870u, 0x6303D2u);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    edx = esp + 0x2F0;
    push(c, edx);
    memory<u32>(esp + 0xE7C) = 0x65u;
    enter(c, esp, 0xAA7E00u, 0x6303F2u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA67F0u, 0x6303F9u);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7D0) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7D4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x2F0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x7D8) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at63044E;
    ecx = memory<u32>(esp + 0x2EC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630447u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63044Eu);  // SizedStoragePool_ReturnBlock
at63044E:
    push(c, 0xCF5474u);  // "vline3_FrameBox"
    ecx = esp + 0x57C;
    enter(c, esp, 0x41E870u, 0x63045Fu);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    eax = esp + 0x57C;
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x66u;
    enter(c, esp, 0xAA7E00u, 0x63047Fu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA67F0u, 0x630486u);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7E4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7E8) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x57C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x7EC) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6304DB;
    ecx = memory<u32>(esp + 0x578);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6304D4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6304DBu);  // SizedStoragePool_ReturnBlock
at6304DB:
    push(c, 0xCF5464u);  // "vline4_FrameBox"
    ecx = esp + 0x300;
    enter(c, esp, 0x41E870u, 0x6304ECu);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x10C);
    memory<u32>(esp + 0xE7C) = 0x67u;
    enter(c, esp, 0xAA7E00u, 0x63050Cu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA67F0u, 0x630513u);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7F8) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7FC) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x300);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x800) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630568;
    ecx = memory<u32>(esp + 0x2FC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630561u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630568u);  // SizedStoragePool_ReturnBlock
at630568:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x7E0;
    enter(c, esp, 0x41E870u, 0x630579u);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    edx = esp + 0xC0;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x7E4;
    push(c, eax);
    memory<u32>(esp + 0xE80) = 0x68u;
    enter(c, esp, 0xAA7E00u, 0x6305A1u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x6305A8u);  // GuiWidget_GetResolvedPosition
    eax = memory<u32>(esp + 0x7E0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6305D4;
    ecx = memory<u32>(esp + 0x7DC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6305CDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6305D4u);  // SizedStoragePool_ReturnBlock
at6305D4:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x310;
    enter(c, esp, 0x41E870u, 0x6305E5u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x310;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x10C);
    memory<u32>(esp + 0xE7C) = 0x69u;
    enter(c, esp, 0xAA7E00u, 0x630605u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6740u, 0x63060Cu);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xEC) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x310);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xF0) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630653;
    ecx = memory<u32>(esp + 0x30C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63064Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630653u);  // SizedStoragePool_ReturnBlock
at630653:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x58C;
    enter(c, esp, 0x41E870u, 0x630664u);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    edx = esp + 0x58C;
    push(c, edx);
    memory<u32>(esp + 0xE7C) = 0x6Au;
    enter(c, esp, 0xAA7E00u, 0x630684u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6740u, 0x63068Bu);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x58C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6306C1;
    ecx = memory<u32>(esp + 0x588);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6306BAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6306C1u);  // SizedStoragePool_ReturnBlock
at6306C1:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x320;
    enter(c, esp, 0x41E870u, 0x6306D2u);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x110);
    push(c, 1);
    eax = esp + 0x320;
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x6Bu;
    enter(c, esp, 0xAA7E00u, 0x6306F2u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6740u, 0x6306F9u);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD8) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x320);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xDC) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630740;
    ecx = memory<u32>(esp + 0x31C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630739u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630740u);  // SizedStoragePool_ReturnBlock
at630740:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x6CC;
    enter(c, esp, 0x41E870u, 0x630751u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x6CC;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x114);
    memory<u32>(esp + 0xE7C) = 0x6Cu;
    enter(c, esp, 0xAA7E00u, 0x630771u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6740u, 0x630778u);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xF4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x6CC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xF8) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6307BF;
    ecx = memory<u32>(esp + 0x6C8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6307B8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6307BFu);  // SizedStoragePool_ReturnBlock
at6307BF:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x59C;
    enter(c, esp, 0x41E870u, 0x6307D0u);  // NativeString_Assign
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x330;
    memory<u32>(esp + 0xE78) = 0x6Du;
    enter(c, esp, 0x41E870u, 0x6307ECu);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x114);
    push(c, 1);
    edx = esp + 0x59C;
    push(c, edx);
    memory<u8>(esp + 0xE7C) = u8(0x6Eu);
    enter(c, esp, 0xAA7E00u, 0x630809u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA67F0u, 0x630810u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax));
    ecx = memory<u32>(ebx + 0x114);
    memory<double>(esp + 0x68) = fpu.pop();
    push(c, 1);
    eax = esp + 0x330;
    push(c, eax);
    enter(c, esp, 0xAA7E00u, 0x63082Bu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA67F0u, 0x630832u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    eax = memory<u32>(esp + 0x330);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x6Du);
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCF0000u));
    memory<float>(esp + 0xF4) = float(fpu.pop());
    if (zero) goto at630872;
    ecx = memory<u32>(esp + 0x32C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63086Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630872u);  // SizedStoragePool_ReturnBlock
at630872:
    ecx = memory<u32>(esp + 0x59C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at63089E;
    eax = memory<u32>(esp + 0x598);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x630897u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63089Eu);  // SizedStoragePool_ReturnBlock
at63089E:
    ecx = memory<u32>(esp + 0x24);
    eax = memory<u32>(ecx + 0xA4);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto at631BA3;
    memory<u8>(0xE08C8Bu) = u8(0);
    edx = memory<u32>(ebx + 0x118);
    ecx = memory<u32>(ebx + 0x10C);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x6308C9u);  // GuiWidget_CloneSubtree
    edi = eax;
    eax = esp + 0x48;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, 0xAA8240u, 0x6308DBu);  // GuiWidget_SetResolvedPosition
    push(c, 0xCF5424u);  // "FE.scoring_playeract"
    ecx = esp + 0x768;
    enter(c, esp, 0x41E870u, 0x6308ECu);  // NativeString_Assign
    ebx = 0x6Fu;
    push(c, 0xCF5418u);  // "header_Text"
    ecx = esp + 0x340;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x630909u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x76C;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x34C;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0x70u);
    enter(c, esp, 0xAA7E00u, 0x630936u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x63093Du);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x340);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at630969;
    ecx = memory<u32>(esp + 0x33C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630962u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630969u);  // SizedStoragePool_ReturnBlock
at630969:
    ecx = memory<u32>(esp + 0x768);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630998;
    eax = memory<u32>(esp + 0x764);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x630991u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630998u);  // SizedStoragePool_ReturnBlock
at630998:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x350;
    enter(c, esp, 0x41E870u, 0x6309A9u);  // NativeString_Assign
    eax = esp + 0x7BC;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x354;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x71u;
    enter(c, esp, 0xAA7E00u, 0x6309CDu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x6309D4u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x350);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630A00;
    ecx = memory<u32>(esp + 0x34C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6309F9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630A00u);  // SizedStoragePool_ReturnBlock
at630A00:
    push(c, 0xCF5484u);  // "vline2_FrameBox"
    ecx = esp + 0x5AC;
    enter(c, esp, 0x41E870u, 0x630A11u);  // NativeString_Assign
    edx = esp + 0x7D0;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x5B0;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x72u;
    enter(c, esp, 0xAA7E00u, 0x630A35u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x630A3Cu);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x5AC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630A68;
    ecx = memory<u32>(esp + 0x5A8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630A61u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630A68u);  // SizedStoragePool_ReturnBlock
at630A68:
    push(c, 0xCF5474u);  // "vline3_FrameBox"
    ecx = esp + 0x360;
    enter(c, esp, 0x41E870u, 0x630A79u);  // NativeString_Assign
    ecx = esp + 0x7E4;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x364;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x73u;
    enter(c, esp, 0xAA7E00u, 0x630A9Du);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x630AA4u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x360);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630AD0;
    ecx = memory<u32>(esp + 0x35C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630AC9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630AD0u);  // SizedStoragePool_ReturnBlock
at630AD0:
    push(c, 0xCF5464u);  // "vline4_FrameBox"
    ecx = esp + 0x6DC;
    enter(c, esp, 0x41E870u, 0x630AE1u);  // NativeString_Assign
    eax = esp + 0x7F8;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x6E0;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x74u;
    enter(c, esp, 0xAA7E00u, 0x630B05u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x630B0Cu);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x6DC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630B38;
    ecx = memory<u32>(esp + 0x6D8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630B31u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630B38u);  // SizedStoragePool_ReturnBlock
at630B38:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x370;
    enter(c, esp, 0x41E870u, 0x630B49u);  // NativeString_Assign
    edx = esp + 0x80C;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x374;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x75u;
    enter(c, esp, 0xAA7E00u, 0x630B6Du);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x630B74u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x370);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630BA0;
    ecx = memory<u32>(esp + 0x36C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630B99u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630BA0u);  // SizedStoragePool_ReturnBlock
at630BA0:
    push(c, 0xCF54B8u);  // "separator_line_FrameBox"
    ecx = esp + 0x5BC;
    enter(c, esp, 0x41E870u, 0x630BB1u);  // NativeString_Assign
    ecx = esp + 0x740;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x5C0;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x76u;
    enter(c, esp, 0xAA7E00u, 0x630BD5u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x630BDCu);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x5BC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630C08;
    ecx = memory<u32>(esp + 0x5B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630C01u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630C08u);  // SizedStoragePool_ReturnBlock
at630C08:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, edx, 0x630C13u);
    fpu.push(memory<float>(esp + 0xB8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x138));
    ecx = memory<u32>(esp + 0x24);
    ecx += 0x9Cu;
    memory<u32>(esp + 0x28) = ecx;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    eax = memory<u32>(ecx + 4);
    esi = memory<u32>(eax);
    memory<u32>(esp + 0x2C) = esi;
at630C40:
    eax = memory<u32>(esp + 0x24);
    ebp = memory<u32>(eax + 0xA0);
    eax += 0x9Cu;
    if (ecx == 0) goto at630C57;
    if (ecx == eax) goto at630C5C;
at630C57:
    enter(c, esp, 0xBF6713u, 0x630C5Cu);  // LIBCRT_unmatched_00bf6713
at630C5C:
    if (esi == ebp) goto at63181C;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x110);
    enter(c, esp, 0xAAB4C0u, 0x630C7Au);  // GuiWidget_CloneSubtree
    edi = memory<u32>(esp + 0x28);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = eax;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at630C8D;
    enter(c, esp, 0xBF6713u, 0x630C8Du);  // LIBCRT_unmatched_00bf6713
at630C8D:
    if (esi != memory<u32>(edi + 4)) goto at630C97;
    enter(c, esp, 0xBF6713u, 0x630C97u);  // LIBCRT_unmatched_00bf6713
at630C97:
    eax = memory<u32>(esi + 0xC);
    eax = memory<u32>(eax * 4 + 0xE0B5E0);
    push(c, eax);
    ecx = esp + 0x7B8;
    enter(c, esp, 0x41E870u, 0x630CAEu);  // NativeString_Assign
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x380;
    memory<u32>(esp + 0xE78) = 0x77u;
    enter(c, esp, 0x41E870u, 0x630CCAu);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x7BC;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x38C;
    push(c, eax);
    ecx = ebx;
    memory<u8>(esp + 0xE88) = u8(0x78u);
    enter(c, esp, 0xAA7E00u, 0x630CF7u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x630CFEu);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x380);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x77u);
    if (zero) goto at630D2B;
    ecx = memory<u32>(esp + 0x37C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630D24u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630D2Bu);  // SizedStoragePool_ReturnBlock
at630D2B:
    ecx = memory<u32>(esp + 0x7B8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at630D5B;
    eax = memory<u32>(esp + 0x7B4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x630D54u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630D5Bu);  // SizedStoragePool_ReturnBlock
at630D5B:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC04) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xC04;
    memory<u32>(esp + 0xC08) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebx;
    memory<u32>(esp + 0xC10) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x630D9Du);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebx;
    enter(c, esp, eax, 0x630DA8u);
    if (esi != memory<u32>(edi + 4)) goto at630DB2;
    enter(c, esp, 0xBF6713u, 0x630DB2u);  // LIBCRT_unmatched_00bf6713
at630DB2:
    ecx = memory<u32>(esi + 0x14);
    edi = memory<u32>(ecx);
    eax = esi + 0x10;
    ebp = eax;
    memory<u32>(esp + 0x3C) = edi;
    memory<u32>(esp + 0x38) = ebp;
at630DC4:
    ecx = memory<u32>(esp + 0x28);
    if (esi != memory<u32>(ecx + 4)) goto at630DD2;
    enter(c, esp, 0xBF6713u, 0x630DD2u);  // LIBCRT_unmatched_00bf6713
at630DD2:
    eax = esi + 0xC;
    esi = memory<u32>(eax + 8);
    eax += 4;
    if (ebp == 0) goto at630DE3;
    if (ebp == eax) goto at630DE8;
at630DE3:
    enter(c, esp, 0xBF6713u, 0x630DE8u);  // LIBCRT_unmatched_00bf6713
at630DE8:
    if (edi == esi) goto at6316E9;
    if (ebp != 0) goto at630DF9;
    enter(c, esp, 0xBF6713u, 0x630DF9u);  // LIBCRT_unmatched_00bf6713
at630DF9:
    if (edi != memory<u32>(ebp + 4)) goto at630E03;
    enter(c, esp, 0xBF6713u, 0x630E03u);  // LIBCRT_unmatched_00bf6713
at630E03:
    ecx = memory<u32>(edi + 0x14);
    ebx = memory<u32>(ecx);
    eax = edi + 0x10;
    ebp = eax;
    memory<u32>(esp + 0x64) = ebx;
    memory<u32>(esp + 0x60) = ebp;
at630E15:
    edx = memory<u32>(esp + 0x38);
    if (edi != memory<u32>(edx + 4)) goto at630E23;
    enter(c, esp, 0xBF6713u, 0x630E23u);  // LIBCRT_unmatched_00bf6713
at630E23:
    { const u32 result = u32(ebp); zero = result == 0; }
    esi = memory<u32>(edi + 0x14);
    eax = edi + 0x10;
    if (zero) goto at630E31;
    if (ebp == eax) goto at630E36;
at630E31:
    enter(c, esp, 0xBF6713u, 0x630E36u);  // LIBCRT_unmatched_00bf6713
at630E36:
    if (ebx == esi) goto at6316CB;
    if (ebp != 0) goto at630E47;
    enter(c, esp, 0xBF6713u, 0x630E47u);  // LIBCRT_unmatched_00bf6713
at630E47:
    if (ebx != memory<u32>(ebp + 4)) goto at630E51;
    enter(c, esp, 0xBF6713u, 0x630E51u);  // LIBCRT_unmatched_00bf6713
at630E51:
    eax = memory<u32>(esp + 0x38);
    { const u32 left = edi, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    esi = ebx + 0xC;
    if (!zero) goto at630E62;
    enter(c, esp, 0xBF6713u, 0x630E62u);  // LIBCRT_unmatched_00bf6713
at630E62:
    if (ebx != memory<u32>(ebp + 4)) goto at630E6C;
    enter(c, esp, 0xBF6713u, 0x630E6Cu);  // LIBCRT_unmatched_00bf6713
at630E6C:
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x28);
    if (ecx != memory<u32>(edx + 4)) goto at630E7E;
    enter(c, esp, 0xBF6713u, 0x630E7Eu);  // LIBCRT_unmatched_00bf6713
at630E7E:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u8>(eax + 0x24D);
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(esi + 4);
    push(c, ecx);
    push(c, edx);
    edx = memory<u32>(esi);
    push(c, eax);
    eax = memory<u32>(esp + 0x48);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(esp + 0x38);
    push(c, ecx);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    eax += 0xCu;
    eax = memory<u32>(eax);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x911CE0u, 0x630EBCu);  // ScoreTable_DamagePoints
    ebx = eax;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x630ED4u);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x390;
    edi = eax;
    enter(c, esp, 0x41E870u, 0x630EE7u);  // NativeString_Assign
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x79u;
    if (!zero) goto at630F00;
    enter(c, esp, 0xBF6713u, 0x630F00u);  // LIBCRT_unmatched_00bf6713
at630F00:
    ecx = memory<u32>(esi + 4);
    push(c, ecx);
    ecx = esp + 0xA94;
    enter(c, esp, 0x4260B0u, 0x630F10u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x398;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE84) = u8(0x7Au);
    enter(c, esp, 0xAA7E00u, 0x630F2Cu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x630F33u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA94);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x79u);
    if (zero) goto at630F60;
    ecx = memory<u32>(esp + 0xA90);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x630F59u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630F60u);  // SizedStoragePool_ReturnBlock
at630F60:
    ecx = memory<u32>(esp + 0x390);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at630F90;
    eax = memory<u32>(esp + 0x38C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x630F89u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x630F90u);  // SizedStoragePool_ReturnBlock
at630F90:
    eax = memory<u32>(esp + 0x24);
    eax += 0xB4u;
    push(c, eax);
    ecx = esp + 0x114;
    enter(c, esp, 0x593480u, 0x630FA6u);
    ecx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x7Bu;
    if (!zero) goto at630FBF;
    enter(c, esp, 0xBF6713u, 0x630FBFu);  // LIBCRT_unmatched_00bf6713
at630FBF:
    edx = memory<u32>(esp + 0x28);
    eax = memory<u32>(esp + 0x2C);
    if (eax != memory<u32>(edx + 4)) goto at630FD1;
    enter(c, esp, 0xBF6713u, 0x630FD1u);  // LIBCRT_unmatched_00bf6713
at630FD1:
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(esp + 0x3C);
    if (edx != memory<u32>(ecx + 4)) goto at630FE3;
    enter(c, esp, 0xBF6713u, 0x630FE3u);  // LIBCRT_unmatched_00bf6713
at630FE3:
    eax = memory<u32>(esp + 0x64);
    if (eax != memory<u32>(ebp + 4)) goto at630FF1;
    enter(c, esp, 0xBF6713u, 0x630FF1u);  // LIBCRT_unmatched_00bf6713
at630FF1:
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x28);
    if (ecx != memory<u32>(edx + 4)) goto at631003;
    enter(c, esp, 0xBF6713u, 0x631003u);  // LIBCRT_unmatched_00bf6713
at631003:
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(esp + 0x38);
    if (eax != memory<u32>(ecx + 4)) goto at631015;
    enter(c, esp, 0xBF6713u, 0x631015u);  // LIBCRT_unmatched_00bf6713
at631015:
    eax = memory<u32>(esp + 0x2C);
    eax += 0xCu;
    push(c, esi);
    push(c, eax);
    eax = memory<u32>(esp + 0x44);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x11C;
    enter(c, esp, 0x62C170u, 0x631032u);  // STL_Map_Subscript_0062C170
    ecx = eax;
    enter(c, esp, 0x62BB60u, 0x631039u);  // STL_Map_Subscript_0062BB60
    ecx = eax;
    enter(c, esp, 0x625900u, 0x631040u);
    edx = memory<u32>(esp + 0x24);
    ecx = memory<u8>(edx + 0x24D);
    x0.f[0] = float(s32(memory<u32>(eax)));
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(esi);
    push(c, ecx);
    push(c, edx);
    push(c, ecx);
    memory<u32>(esp) = x0.u[0];
    push(c, eax);
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(esp + 0x4C);
    edx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(0xE188A8u);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, 0x911C00u, 0x631084u);  // ScoreTable_KillPoints
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x5CC;
    ebx += eax;
    enter(c, esp, 0x41E870u, 0x631097u);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Cu);
    if (!zero) goto at6310AD;
    enter(c, esp, 0xBF6713u, 0x6310ADu);  // LIBCRT_unmatched_00bf6713
at6310AD:
    edx = memory<u32>(esp + 0x2C);
    eax = memory<u32>(esp + 0x28);
    if (edx != memory<u32>(eax + 4)) goto at6310BF;
    enter(c, esp, 0xBF6713u, 0x6310BFu);  // LIBCRT_unmatched_00bf6713
at6310BF:
    ecx = memory<u32>(esp + 0x3C);
    edx = memory<u32>(esp + 0x38);
    if (ecx != memory<u32>(edx + 4)) goto at6310D1;
    enter(c, esp, 0xBF6713u, 0x6310D1u);  // LIBCRT_unmatched_00bf6713
at6310D1:
    eax = memory<u32>(esp + 0x2C);
    eax += 0xCu;
    push(c, esi);
    push(c, eax);
    eax = memory<u32>(esp + 0x44);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x11C;
    enter(c, esp, 0x62C170u, 0x6310EEu);  // STL_Map_Subscript_0062C170
    ecx = eax;
    enter(c, esp, 0x62BB60u, 0x6310F5u);  // STL_Map_Subscript_0062BB60
    ecx = eax;
    enter(c, esp, 0x625900u, 0x6310FCu);
    eax = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x8B4;
    enter(c, esp, 0x4260B0u, 0x63110Bu);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x5D4;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0xE84) = u8(0x7Du);
    enter(c, esp, 0xAA7E00u, 0x631127u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x63112Eu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Cu);
    if (zero) goto at63115B;
    ecx = memory<u32>(esp + 0x8B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631154u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63115Bu);  // SizedStoragePool_ReturnBlock
at63115B:
    ecx = memory<u32>(esp + 0x5CC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at631188;
    eax = memory<u32>(esp + 0x5C8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x631181u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631188u);  // SizedStoragePool_ReturnBlock
at631188:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x3A0;
    enter(c, esp, 0x41E870u, 0x631199u);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0xAA4;
    memory<u8>(esp + 0xE78) = u8(0x7Eu);
    enter(c, esp, 0x4260B0u, 0x6311AEu);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x3A8;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE84) = u8(0x7Fu);
    enter(c, esp, 0xAA7E00u, 0x6311CAu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x6311D1u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xAA4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Eu);
    if (zero) goto at6311FE;
    ecx = memory<u32>(esp + 0xAA0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6311F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6311FEu);  // SizedStoragePool_ReturnBlock
at6311FE:
    ecx = memory<u32>(esp + 0x3A0);
    ebx = 0;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at63122D;
    eax = memory<u32>(esp + 0x39C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x631226u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63122Du);  // SizedStoragePool_ReturnBlock
at63122D:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB5C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB5C;
    memory<u32>(esp + 0xB60) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xB68) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x63126Fu);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, 0x63127Au);
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(esp + 0x3C);
    if (edx != memory<u32>(ecx + 4)) goto at63128C;
    enter(c, esp, 0xBF6713u, 0x63128Cu);  // LIBCRT_unmatched_00bf6713
at63128C:
    eax = memory<u32>(esp + 0x3C);
    eax += 0xCu;
    if (memory<u32>(eax) != ebx) goto at63158F;
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x6EC;
    enter(c, esp, 0x41E870u, 0x6312ACu);  // NativeString_Assign
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x80u);
    if (!zero) goto at6312C2;
    enter(c, esp, 0xBF6713u, 0x6312C2u);  // LIBCRT_unmatched_00bf6713
at6312C2:
    esi = memory<u32>(esi);
    esi = memory<u32>(esi * 4 + 0xE0B5E0);
    push(c, esi);
    ecx = esp + 0x8CC;
    enter(c, esp, 0x41E870u, 0x6312D8u);  // NativeString_Assign
    push(c, eax);
    edx = 0xCF53C0u;  // "FE.scoring_friendlyhit|.: |"
    ecx = esp + 0xA2C;
    memory<u8>(esp + 0xE78) = u8(0x81u);
    enter(c, esp, 0x43C130u, 0x6312F2u);  // NativeString_ConstructPrefixedHeader
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x6F8;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0x82u);
    enter(c, esp, 0xAA7E00u, 0x631318u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x63131Fu);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA2C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x81u);
    if (zero) goto at63134C;
    ecx = memory<u32>(esp + 0xA28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631345u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63134Cu);  // SizedStoragePool_ReturnBlock
at63134C:
    ecx = memory<u32>(esp + 0x8CC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x80u);
    if (zero) goto at631379;
    eax = memory<u32>(esp + 0x8C8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x631372u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631379u);  // SizedStoragePool_ReturnBlock
at631379:
    ecx = memory<u32>(esp + 0x6EC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at6313A6;
    eax = memory<u32>(esp + 0x6E8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63139Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6313A6u);  // SizedStoragePool_ReturnBlock
at6313A6:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC2C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC30) = x0.u[0];
    memory<u32>(esp + 0xC34) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x3B0;
    memory<u32>(esp + 0xC3C) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x6313F3u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x3B0;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE7C) = u8(0x83u);
    enter(c, esp, 0xAA7E00u, 0x63140Cu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63141Du);
    eax = memory<u32>(esp + 0x3B0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at63144A;
    ecx = memory<u32>(esp + 0x3AC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631443u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63144Au);  // SizedStoragePool_ReturnBlock
at63144A:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC4C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC50) = x0.u[0];
    memory<u32>(esp + 0xC54) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x5DC;
    memory<u32>(esp + 0xC5C) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x631497u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x5DC;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0xE7C) = u8(0x84u);
    enter(c, esp, 0xAA7E00u, 0x6314B0u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC4C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6314C1u);
    eax = memory<u32>(esp + 0x5DC);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at6314EE;
    ecx = memory<u32>(esp + 0x5D8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6314E7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6314EEu);  // SizedStoragePool_ReturnBlock
at6314EE:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC6C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC70) = x0.u[0];
    memory<u32>(esp + 0xC74) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x3C0;
    memory<u32>(esp + 0xC7C) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x63153Bu);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3C0;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0xE7C) = u8(0x85u);
    enter(c, esp, 0xAA7E00u, 0x631554u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC6C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x631565u);
    eax = memory<u32>(esp + 0x3C0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at63165A;
    ecx = memory<u32>(esp + 0x3BC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    goto at63164E;
at63158F:
    eax = memory<u32>(esp + 0x64);
    if (eax != memory<u32>(ebp + 4)) goto at63159D;
    enter(c, esp, 0xBF6713u, 0x63159Du);  // LIBCRT_unmatched_00bf6713
at63159D:
    esi = memory<u32>(esi);
    esi = memory<u32>(esi * 4 + 0xE0B5E0);
    push(c, esi);
    ecx = esp + 0x3D0;
    enter(c, esp, 0x41E870u, 0x6315B3u);  // NativeString_Assign
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x778;
    memory<u8>(esp + 0xE78) = u8(0x86u);
    enter(c, esp, 0x41E870u, 0x6315CCu);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x3D4;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x784;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0x87u);
    enter(c, esp, 0xAA7E00u, 0x6315F9u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x631600u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x778);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x86u);
    if (zero) goto at63162D;
    ecx = memory<u32>(esp + 0x774);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631626u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63162Du);  // SizedStoragePool_ReturnBlock
at63162D:
    ecx = memory<u32>(esp + 0x3D0);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at63165A;
    eax = memory<u32>(esp + 0x3CC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
at63164E:
    enter(c, esp, 0x419CC0u, 0x631653u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63165Au);  // SizedStoragePool_ReturnBlock
at63165A:
    fpu.push(memory<float>(esp + 0x4C));
    eax = memory<u32>(esp + 0x114);
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    push(c, eax);
    ecx = esp + 0x114;
    push(c, ecx);
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = memory<u32>(eax);
    push(c, edx);
    esi = ecx;
    push(c, esi);
    eax = esp + 0x78;
    push(c, eax);
    memory<u32>(esp + 0xE88) = 0xFFFFFFFFu;
    enter(c, esp, 0x593180u, 0x631693u);  // STL_MissionKillCounterTree_EraseRange
    ecx = memory<u32>(esp + 0x114);
    push(c, ecx);
    enter(c, esp, 0xBF65ACu, 0x6316A0u);  // _free
    esp += 4;
    ecx = esp + 0x60;
    memory<u32>(esp + 0x114) = ebx;
    memory<u32>(esp + 0x118) = ebx;
    enter(c, esp, 0x57F4A0u, 0x6316BAu);
    ebp = memory<u32>(esp + 0x60);
    ebx = memory<u32>(esp + 0x64);
    edi = memory<u32>(esp + 0x3C);
    goto at630E15;
at6316CB:
    ecx = esp + 0x38;
    enter(c, esp, 0x57F430u, 0x6316D4u);
    edi = memory<u32>(esp + 0x3C);
    ebp = memory<u32>(esp + 0x38);
    esi = memory<u32>(esp + 0x2C);
    ebx = memory<u32>(esp + 0x14);
    goto at630DC4;
at6316E9:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    ecx = esp + 0x5EC;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x631708u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x5EC;
    push(c, edx);
    ecx = ebx;
    memory<u32>(esp + 0xE7C) = 0x88u;
    enter(c, esp, 0xAA7E00u, 0x631724u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x631735u);
    eax = memory<u32>(esp + 0x5EC);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at631764;
    ecx = memory<u32>(esp + 0x5E8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63175Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631764u);  // SizedStoragePool_ReturnBlock
at631764:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x3E0;
    enter(c, esp, 0x41E870u, 0x631775u);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBBC;
    push(c, eax);
    memory<u32>(esp + 0xBC0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x3E4;
    memory<u32>(esp + 0xBC8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebx;
    memory<u32>(esp + 0xE80) = 0x89u;
    memory<u32>(esp + 0xBD0) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x6317CCu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x6317D3u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x3E0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6317FF;
    ecx = memory<u32>(esp + 0x3DC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6317F8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6317FFu);  // SizedStoragePool_ReturnBlock
at6317FF:
    ecx = esp + 0x28;
    enter(c, esp, 0x57F350u, 0x631808u);
    esi = memory<u32>(esp + 0x2C);
    ecx = memory<u32>(esp + 0x28);
    edi = memory<u32>(esp + 0x30);
    ebx |= 0xFFFFFFFFu;
    goto at630C40;
at63181C:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x6FC;
    enter(c, esp, 0x41E870u, 0x63182Du);  // NativeString_Assign
    edx = esp + 0xD98;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x700;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x8Au;
    enter(c, esp, 0xAA7E00u, 0x631851u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x631858u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x6FC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x44) = x0.u[0];
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63188F;
    ecx = memory<u32>(esp + 0x6F8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631888u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63188Fu);  // SizedStoragePool_ReturnBlock
at63188F:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x3F0;
    enter(c, esp, 0x41E870u, 0x6318A0u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x3F0;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Bu;
    enter(c, esp, 0xAA7E00u, 0x6318BCu);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x9B8) = x0.u[0];
    ecx = esp + 0x9B8;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x9C0) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x6318F3u);
    eax = memory<u32>(esp + 0x3F0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63191F;
    ecx = memory<u32>(esp + 0x3EC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631918u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63191Fu);  // SizedStoragePool_ReturnBlock
at63191F:
    push(c, 0xCF5484u);  // "vline2_FrameBox"
    ecx = esp + 0x5FC;
    enter(c, esp, 0x41E870u, 0x631930u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x5FC;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Cu;
    enter(c, esp, 0xAA7E00u, 0x63194Cu);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8D8) = x0.u[0];
    ecx = esp + 0x8D8;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8E0) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x631983u);
    eax = memory<u32>(esp + 0x5FC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6319AF;
    ecx = memory<u32>(esp + 0x5F8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6319A8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6319AFu);  // SizedStoragePool_ReturnBlock
at6319AF:
    push(c, 0xCF5474u);  // "vline3_FrameBox"
    ecx = esp + 0x400;
    enter(c, esp, 0x41E870u, 0x6319C0u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x400;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Du;
    enter(c, esp, 0xAA7E00u, 0x6319DCu);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xA68) = x0.u[0];
    ecx = esp + 0xA68;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0xA70) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x631A13u);
    eax = memory<u32>(esp + 0x400);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at631A3F;
    ecx = memory<u32>(esp + 0x3FC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631A38u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631A3Fu);  // SizedStoragePool_ReturnBlock
at631A3F:
    push(c, 0xCF5464u);  // "vline4_FrameBox"
    ecx = esp + 0x808;
    enter(c, esp, 0x41E870u, 0x631A50u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x808;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Eu;
    enter(c, esp, 0xAA7E00u, 0x631A6Cu);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8E8) = x0.u[0];
    ecx = esp + 0x8E8;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8F0) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x631AA3u);
    eax = memory<u32>(esp + 0x808);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at631ACF;
    ecx = memory<u32>(esp + 0x804);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631AC8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631ACFu);  // SizedStoragePool_ReturnBlock
at631ACF:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x410;
    enter(c, esp, 0x41E870u, 0x631AE0u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x410;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Fu;
    enter(c, esp, 0xAA7E00u, 0x631AFCu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x631B0Du);
    eax = memory<u32>(esp + 0x410);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at631B39;
    ecx = memory<u32>(esp + 0x40C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631B32u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631B39u);  // SizedStoragePool_ReturnBlock
at631B39:
    push(c, 0xCF54B8u);  // "separator_line_FrameBox"
    ecx = esp + 0x60C;
    enter(c, esp, 0x41E870u, 0x631B4Au);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x60C;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x90u;
    enter(c, esp, 0xAA7E00u, 0x631B66u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x631B77u);
    eax = memory<u32>(esp + 0x60C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at631BA3;
    ecx = memory<u32>(esp + 0x608);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631B9Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631BA3u);  // SizedStoragePool_ReturnBlock
at631BA3:
    eax = memory<u32>(esp + 0x24);
    if (memory<u32>(eax + 0xB0) <= 0) goto at632F5C;
    eax = memory<u32>(esp + 0x54);
    memory<u8>(0xE08C8Bu) = u8(0);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x10C);
    enter(c, esp, 0xAAB4C0u, 0x631BD1u);  // GuiWidget_CloneSubtree
    esi = eax;
    edx = esp + 0x48;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x34) = esi;
    enter(c, esp, 0xAA8240u, 0x631BE3u);  // GuiWidget_SetResolvedPosition
    push(c, 0xCF539Cu);  // "FE.scoring_partyact"
    ecx = esp + 0x708;
    enter(c, esp, 0x41E870u, 0x631BF4u);  // NativeString_Assign
    ebx = 0x91u;
    push(c, 0xCF5418u);  // "header_Text"
    ecx = esp + 0x420;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x631C11u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x70C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x42C;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0x92u);
    enter(c, esp, 0xAA7E00u, 0x631C3Eu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x631C45u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x420);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at631C71;
    ecx = memory<u32>(esp + 0x41C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631C6Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631C71u);  // SizedStoragePool_ReturnBlock
at631C71:
    ecx = memory<u32>(esp + 0x708);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631CA0;
    eax = memory<u32>(esp + 0x704);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x631C99u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631CA0u);  // SizedStoragePool_ReturnBlock
at631CA0:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x430;
    enter(c, esp, 0x41E870u, 0x631CB1u);  // NativeString_Assign
    edx = esp + 0x7BC;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x434;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x93u;
    enter(c, esp, 0xAA7E00u, 0x631CD5u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x631CDCu);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x430);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631D08;
    ecx = memory<u32>(esp + 0x42C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631D01u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631D08u);  // SizedStoragePool_ReturnBlock
at631D08:
    push(c, 0xCF5484u);  // "vline2_FrameBox"
    ecx = esp + 0x61C;
    enter(c, esp, 0x41E870u, 0x631D19u);  // NativeString_Assign
    ecx = esp + 0x7D0;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x620;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x94u;
    enter(c, esp, 0xAA7E00u, 0x631D3Du);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x631D44u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x61C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631D70;
    ecx = memory<u32>(esp + 0x618);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631D69u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631D70u);  // SizedStoragePool_ReturnBlock
at631D70:
    push(c, 0xCF5474u);  // "vline3_FrameBox"
    ecx = esp + 0x440;
    enter(c, esp, 0x41E870u, 0x631D81u);  // NativeString_Assign
    eax = esp + 0x7E4;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x444;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x95u;
    enter(c, esp, 0xAA7E00u, 0x631DA5u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x631DACu);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x440);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631DD8;
    ecx = memory<u32>(esp + 0x43C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631DD1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631DD8u);  // SizedStoragePool_ReturnBlock
at631DD8:
    push(c, 0xCF5464u);  // "vline4_FrameBox"
    ecx = esp + 0x788;
    enter(c, esp, 0x41E870u, 0x631DE9u);  // NativeString_Assign
    edx = esp + 0x7F8;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x78C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x96u;
    enter(c, esp, 0xAA7E00u, 0x631E0Du);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x631E14u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x788);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631E40;
    ecx = memory<u32>(esp + 0x784);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631E39u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631E40u);  // SizedStoragePool_ReturnBlock
at631E40:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x450;
    enter(c, esp, 0x41E870u, 0x631E51u);  // NativeString_Assign
    ecx = esp + 0x80C;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x454;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x97u;
    enter(c, esp, 0xAA7E00u, 0x631E75u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x631E7Cu);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x450);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631EA8;
    ecx = memory<u32>(esp + 0x44C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631EA1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631EA8u);  // SizedStoragePool_ReturnBlock
at631EA8:
    push(c, 0xCF54B8u);  // "separator_line_FrameBox"
    ecx = esp + 0x62C;
    enter(c, esp, 0x41E870u, 0x631EB9u);  // NativeString_Assign
    eax = esp + 0x740;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x630;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x98u;
    enter(c, esp, 0xAA7E00u, 0x631EDDu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x631EE4u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x62C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631F10;
    ecx = memory<u32>(esp + 0x628);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x631F09u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x631F10u);  // SizedStoragePool_ReturnBlock
at631F10:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x631F1Bu);
    fpu.push(memory<float>(esp + 0xB8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x138));
    ebx = memory<u32>(esp + 0x24);
    ebx += 0xA8u;
    memory<u32>(esp + 0x28) = ebx;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    eax = memory<u32>(ebx + 4);
    edi = memory<u32>(eax);
    memory<u32>(esp + 0x2C) = edi;
    goto at631F50;
at631F50:
    eax = memory<u32>(esp + 0x24);
    ebp = memory<u32>(eax + 0xAC);
    eax += 0xA8u;
    if (ebx == 0) goto at631F67;
    if (ebx == eax) goto at631F6C;
at631F67:
    enter(c, esp, 0xBF6713u, 0x631F6Cu);  // LIBCRT_unmatched_00bf6713
at631F6C:
    if (edi == ebp) goto at632BD2;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x110);
    enter(c, esp, 0xAAB4C0u, 0x631F8Au);  // GuiWidget_CloneSubtree
    { const u32 result = u32(ebx); zero = result == 0; }
    ebp = eax;
    memory<u32>(esp + 0x14) = ebp;
    if (!zero) goto at631F99;
    enter(c, esp, 0xBF6713u, 0x631F99u);  // LIBCRT_unmatched_00bf6713
at631F99:
    if (edi != memory<u32>(ebx + 4)) goto at631FA3;
    enter(c, esp, 0xBF6713u, 0x631FA3u);  // LIBCRT_unmatched_00bf6713
at631FA3:
    eax = memory<u32>(edi + 0xC);
    eax = memory<u32>(eax * 4 + 0xE0B5E0);
    push(c, eax);
    ecx = esp + 0x714;
    enter(c, esp, 0x41E870u, 0x631FBAu);  // NativeString_Assign
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x460;
    memory<u32>(esp + 0xE78) = 0x99u;
    enter(c, esp, 0x41E870u, 0x631FD6u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x718;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x46C;
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0x9Au);
    enter(c, esp, 0xAA7E00u, 0x632003u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x63200Au);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x460);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x99u);
    if (zero) goto at632037;
    ecx = memory<u32>(esp + 0x45C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632030u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632037u);  // SizedStoragePool_ReturnBlock
at632037:
    ecx = memory<u32>(esp + 0x714);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at632067;
    eax = memory<u32>(esp + 0x710);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x632060u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632067u);  // SizedStoragePool_ReturnBlock
at632067:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB74) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xB74;
    memory<u32>(esp + 0xB78) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xB80) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x6320A9u);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, eax, 0x6320B5u);
    if (edi != memory<u32>(ebx + 4)) goto at6320BF;
    enter(c, esp, 0xBF6713u, 0x6320BFu);  // LIBCRT_unmatched_00bf6713
at6320BF:
    esi = memory<u32>(esp + 0x2C);
    ecx = memory<u32>(esi + 0x14);
    ebx = memory<u32>(ecx);
    eax = esi + 0x10;
    edi = eax;
    memory<u32>(esp + 0x3C) = ebx;
    memory<u32>(esp + 0x38) = edi;
at6320D5:
    ecx = memory<u32>(esp + 0x28);
    if (esi != memory<u32>(ecx + 4)) goto at6320E3;
    enter(c, esp, 0xBF6713u, 0x6320E3u);  // LIBCRT_unmatched_00bf6713
at6320E3:
    eax = esi + 0xC;
    esi = memory<u32>(eax + 8);
    eax += 4;
    if (edi == 0) goto at6320F4;
    if (edi == eax) goto at6320F9;
at6320F4:
    enter(c, esp, 0xBF6713u, 0x6320F9u);  // LIBCRT_unmatched_00bf6713
at6320F9:
    if (ebx == esi) goto at632AA2;
    if (edi != 0) goto at63210A;
    enter(c, esp, 0xBF6713u, 0x63210Au);  // LIBCRT_unmatched_00bf6713
at63210A:
    if (ebx != memory<u32>(edi + 4)) goto at632114;
    enter(c, esp, 0xBF6713u, 0x632114u);  // LIBCRT_unmatched_00bf6713
at632114:
    ecx = memory<u32>(ebx + 0x14);
    edx = memory<u32>(ecx);
    eax = ebx + 0x10;
    ebp = eax;
    memory<u32>(esp + 0x64) = edx;
    memory<u32>(esp + 0x60) = ebp;
at632126:
    if (ebx != memory<u32>(edi + 4)) goto at632130;
    enter(c, esp, 0xBF6713u, 0x632130u);  // LIBCRT_unmatched_00bf6713
at632130:
    { const u32 result = u32(ebp); zero = result == 0; }
    esi = memory<u32>(ebx + 0x14);
    eax = ebx + 0x10;
    if (zero) goto at63213E;
    if (ebp == eax) goto at632143;
at63213E:
    enter(c, esp, 0xBF6713u, 0x632143u);  // LIBCRT_unmatched_00bf6713
at632143:
    edi = memory<u32>(esp + 0x64);
    if (edi == esi) goto at632A84;
    if (ebp != 0) goto at632158;
    enter(c, esp, 0xBF6713u, 0x632158u);  // LIBCRT_unmatched_00bf6713
at632158:
    if (edi != memory<u32>(ebp + 4)) goto at632162;
    enter(c, esp, 0xBF6713u, 0x632162u);  // LIBCRT_unmatched_00bf6713
at632162:
    eax = memory<u32>(esp + 0x38);
    { const u32 left = ebx, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(esp + 0x64);
    edi = esi + 0xC;
    if (!zero) goto at632177;
    enter(c, esp, 0xBF6713u, 0x632177u);  // LIBCRT_unmatched_00bf6713
at632177:
    if (esi != memory<u32>(ebp + 4)) goto at632181;
    enter(c, esp, 0xBF6713u, 0x632181u);  // LIBCRT_unmatched_00bf6713
at632181:
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x28);
    if (ecx != memory<u32>(edx + 4)) goto at632193;
    enter(c, esp, 0xBF6713u, 0x632193u);  // LIBCRT_unmatched_00bf6713
at632193:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u8>(eax + 0x24D);
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edi + 4);
    push(c, ecx);
    push(c, edx);
    edx = memory<u32>(edi);
    push(c, eax);
    eax = memory<u32>(esp + 0x48);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(esp + 0x38);
    push(c, ecx);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    eax += 0xCu;
    eax = memory<u32>(eax);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x911CE0u, 0x6321D1u);  // ScoreTable_DamagePoints
    ebx = eax;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x6321E9u);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x470;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x6321FCu);  // NativeString_Assign
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x9Bu;
    if (!zero) goto at632215;
    enter(c, esp, 0xBF6713u, 0x632215u);  // LIBCRT_unmatched_00bf6713
at632215:
    ecx = memory<u32>(edi + 4);
    push(c, ecx);
    ecx = esp + 0x9CC;
    enter(c, esp, 0x4260B0u, 0x632225u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x478;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0x9Cu);
    enter(c, esp, 0xAA7E00u, 0x632241u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x632248u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x9CC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Bu);
    if (zero) goto at632275;
    ecx = memory<u32>(esp + 0x9C8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63226Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632275u);  // SizedStoragePool_ReturnBlock
at632275:
    ecx = memory<u32>(esp + 0x470);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6322A5;
    eax = memory<u32>(esp + 0x46C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63229Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6322A5u);  // SizedStoragePool_ReturnBlock
at6322A5:
    eax = memory<u32>(esp + 0x24);
    eax += 0xC0u;
    push(c, eax);
    ecx = esp + 0x108;
    enter(c, esp, 0x593480u, 0x6322BBu);
    ecx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x9Du;
    if (!zero) goto at6322D4;
    enter(c, esp, 0xBF6713u, 0x6322D4u);  // LIBCRT_unmatched_00bf6713
at6322D4:
    edx = memory<u32>(esp + 0x28);
    eax = memory<u32>(esp + 0x2C);
    if (eax != memory<u32>(edx + 4)) goto at6322E6;
    enter(c, esp, 0xBF6713u, 0x6322E6u);  // LIBCRT_unmatched_00bf6713
at6322E6:
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(esp + 0x3C);
    if (edx != memory<u32>(ecx + 4)) goto at6322F8;
    enter(c, esp, 0xBF6713u, 0x6322F8u);  // LIBCRT_unmatched_00bf6713
at6322F8:
    eax = memory<u32>(esp + 0x64);
    if (eax != memory<u32>(ebp + 4)) goto at632306;
    enter(c, esp, 0xBF6713u, 0x632306u);  // LIBCRT_unmatched_00bf6713
at632306:
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x28);
    if (ecx != memory<u32>(edx + 4)) goto at632318;
    enter(c, esp, 0xBF6713u, 0x632318u);  // LIBCRT_unmatched_00bf6713
at632318:
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(esp + 0x38);
    if (eax != memory<u32>(ecx + 4)) goto at63232A;
    enter(c, esp, 0xBF6713u, 0x63232Au);  // LIBCRT_unmatched_00bf6713
at63232A:
    eax = memory<u32>(esp + 0x2C);
    eax += 0xCu;
    push(c, edi);
    push(c, eax);
    eax = memory<u32>(esp + 0x44);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x110;
    enter(c, esp, 0x62C170u, 0x632347u);  // STL_Map_Subscript_0062C170
    ecx = eax;
    enter(c, esp, 0x62BB60u, 0x63234Eu);  // STL_Map_Subscript_0062BB60
    ecx = eax;
    enter(c, esp, 0x625900u, 0x632355u);
    edx = memory<u32>(esp + 0x24);
    ecx = memory<u8>(edx + 0x24D);
    x0.f[0] = float(s32(memory<u32>(eax)));
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edi);
    push(c, ecx);
    push(c, edx);
    push(c, ecx);
    memory<u32>(esp) = x0.u[0];
    push(c, eax);
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(esp + 0x4C);
    edx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(0xE188A8u);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, 0x911C00u, 0x632399u);  // ScoreTable_KillPoints
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x63C;
    ebx += eax;
    enter(c, esp, 0x41E870u, 0x6323ACu);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Eu);
    if (!zero) goto at6323C2;
    enter(c, esp, 0xBF6713u, 0x6323C2u);  // LIBCRT_unmatched_00bf6713
at6323C2:
    edx = memory<u32>(esp + 0x2C);
    eax = memory<u32>(esp + 0x28);
    if (edx != memory<u32>(eax + 4)) goto at6323D4;
    enter(c, esp, 0xBF6713u, 0x6323D4u);  // LIBCRT_unmatched_00bf6713
at6323D4:
    ecx = memory<u32>(esp + 0x3C);
    edx = memory<u32>(esp + 0x38);
    if (ecx != memory<u32>(edx + 4)) goto at6323E6;
    enter(c, esp, 0xBF6713u, 0x6323E6u);  // LIBCRT_unmatched_00bf6713
at6323E6:
    eax = memory<u32>(esp + 0x2C);
    eax += 0xCu;
    push(c, edi);
    push(c, eax);
    eax = memory<u32>(esp + 0x44);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x110;
    enter(c, esp, 0x62C170u, 0x632403u);  // STL_Map_Subscript_0062C170
    ecx = eax;
    enter(c, esp, 0x62BB60u, 0x63240Au);  // STL_Map_Subscript_0062BB60
    ecx = eax;
    enter(c, esp, 0x625900u, 0x632411u);
    eax = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x8FC;
    enter(c, esp, 0x4260B0u, 0x632420u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x644;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0x9Fu);
    enter(c, esp, 0xAA7E00u, 0x63243Cu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x632443u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8FC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Eu);
    if (zero) goto at632470;
    ecx = memory<u32>(esp + 0x8F8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632469u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632470u);  // SizedStoragePool_ReturnBlock
at632470:
    ecx = memory<u32>(esp + 0x63C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at63249D;
    eax = memory<u32>(esp + 0x638);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x632496u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63249Du);  // SizedStoragePool_ReturnBlock
at63249D:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x480;
    enter(c, esp, 0x41E870u, 0x6324AEu);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0xA3C;
    memory<u8>(esp + 0xE78) = u8(0xA0u);
    enter(c, esp, 0x4260B0u, 0x6324C3u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x488;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xA1u);
    enter(c, esp, 0xAA7E00u, 0x6324DFu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x6324E6u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA3C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA0u);
    if (zero) goto at632513;
    ecx = memory<u32>(esp + 0xA38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63250Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632513u);  // SizedStoragePool_ReturnBlock
at632513:
    ecx = memory<u32>(esp + 0x480);
    ebx = 0;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at632542;
    eax = memory<u32>(esp + 0x47C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63253Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632542u);  // SizedStoragePool_ReturnBlock
at632542:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAD8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAD8;
    memory<u32>(esp + 0xADC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xAE4) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x632584u);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x63258Fu);
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(esp + 0x3C);
    if (edx != memory<u32>(ecx + 4)) goto at6325A1;
    enter(c, esp, 0xBF6713u, 0x6325A1u);  // LIBCRT_unmatched_00bf6713
at6325A1:
    eax = memory<u32>(esp + 0x3C);
    eax += 0xCu;
    if (memory<u32>(eax) != ebx) goto at632948;
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x7CC;
    enter(c, esp, 0x41E870u, 0x6325C1u);  // NativeString_Assign
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA2u);
    if (!zero) goto at6325D7;
    enter(c, esp, 0xBF6713u, 0x6325D7u);  // LIBCRT_unmatched_00bf6713
at6325D7:
    edi = memory<u32>(edi);
    edi = memory<u32>(edi * 4 + 0xE0B5E0);
    push(c, edi);
    ecx = esp + 0x9DC;
    enter(c, esp, 0x41E870u, 0x6325EDu);  // NativeString_Assign
    push(c, eax);
    edx = 0xCF53C0u;  // "FE.scoring_friendlyhit|.: |"
    ecx = esp + 0x90C;
    memory<u8>(esp + 0xE78) = u8(0xA3u);
    enter(c, esp, 0x43C130u, 0x632607u);  // NativeString_ConstructPrefixedHeader
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x7D8;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xA4u);
    enter(c, esp, 0xAA7E00u, 0x63262Du);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x632634u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x90C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA3u);
    if (zero) goto at632661;
    ecx = memory<u32>(esp + 0x908);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63265Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632661u);  // SizedStoragePool_ReturnBlock
at632661:
    ecx = memory<u32>(esp + 0x9DC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA2u);
    if (zero) goto at63268E;
    eax = memory<u32>(esp + 0x9D8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x632687u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63268Eu);  // SizedStoragePool_ReturnBlock
at63268E:
    ecx = memory<u32>(esp + 0x7CC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at6326BB;
    eax = memory<u32>(esp + 0x7C8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6326B4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6326BBu);  // SizedStoragePool_ReturnBlock
at6326BB:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC8C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC90) = x0.u[0];
    memory<u32>(esp + 0xC94) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x490;
    memory<u32>(esp + 0xC9C) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x632708u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x490;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0xA5u);
    enter(c, esp, 0xAA7E00u, 0x632721u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC8C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x632732u);
    eax = memory<u32>(esp + 0x490);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at63275F;
    ecx = memory<u32>(esp + 0x48C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632758u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63275Fu);  // SizedStoragePool_ReturnBlock
at63275F:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCAC) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCB0) = x0.u[0];
    memory<u32>(esp + 0xCB4) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x64C;
    memory<u32>(esp + 0xCBC) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x6327ACu);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x64C;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0xA6u);
    enter(c, esp, 0xAA7E00u, 0x6327C5u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xCAC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6327D6u);
    eax = memory<u32>(esp + 0x64C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at632803;
    ecx = memory<u32>(esp + 0x648);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6327FCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632803u);  // SizedStoragePool_ReturnBlock
at632803:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCCC) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCD0) = x0.u[0];
    memory<u32>(esp + 0xCD4) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x4A0;
    memory<u32>(esp + 0xCDC) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x632850u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4A0;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0xA7u);
    enter(c, esp, 0xAA7E00u, 0x632869u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xCCC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63287Au);
    eax = memory<u32>(esp + 0x4A0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at6328A7;
    ecx = memory<u32>(esp + 0x49C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6328A0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6328A7u);  // SizedStoragePool_ReturnBlock
at6328A7:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCEC) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCF0) = x0.u[0];
    memory<u32>(esp + 0xCF4) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x724;
    memory<u32>(esp + 0xCFC) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x6328F4u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x724;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0xA8u);
    enter(c, esp, 0xAA7E00u, 0x63290Du);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xCEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63291Eu);
    eax = memory<u32>(esp + 0x724);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at632A13;
    ecx = memory<u32>(esp + 0x720);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    goto at632A07;
at632948:
    eax = memory<u32>(esp + 0x64);
    if (eax != memory<u32>(ebp + 4)) goto at632956;
    enter(c, esp, 0xBF6713u, 0x632956u);  // LIBCRT_unmatched_00bf6713
at632956:
    edi = memory<u32>(edi);
    edi = memory<u32>(edi * 4 + 0xE0B5E0);
    push(c, edi);
    ecx = esp + 0x65C;
    enter(c, esp, 0x41E870u, 0x63296Cu);  // NativeString_Assign
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x4B0;
    memory<u8>(esp + 0xE78) = u8(0xA9u);
    enter(c, esp, 0x41E870u, 0x632985u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x660;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x4BC;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xAAu);
    enter(c, esp, 0xAA7E00u, 0x6329B2u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x6329B9u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x4B0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA9u);
    if (zero) goto at6329E6;
    ecx = memory<u32>(esp + 0x4AC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6329DFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6329E6u);  // SizedStoragePool_ReturnBlock
at6329E6:
    ecx = memory<u32>(esp + 0x65C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at632A13;
    eax = memory<u32>(esp + 0x658);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
at632A07:
    enter(c, esp, 0x419CC0u, 0x632A0Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632A13u);  // SizedStoragePool_ReturnBlock
at632A13:
    fpu.push(memory<float>(esp + 0x4C));
    eax = memory<u32>(esp + 0x108);
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    push(c, eax);
    ecx = esp + 0x108;
    push(c, ecx);
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = memory<u32>(eax);
    push(c, edx);
    esi = ecx;
    push(c, esi);
    eax = esp + 0x78;
    push(c, eax);
    memory<u32>(esp + 0xE88) = 0xFFFFFFFFu;
    enter(c, esp, 0x593180u, 0x632A4Cu);  // STL_MissionKillCounterTree_EraseRange
    ecx = memory<u32>(esp + 0x108);
    push(c, ecx);
    enter(c, esp, 0xBF65ACu, 0x632A59u);  // _free
    esp += 4;
    ecx = esp + 0x60;
    memory<u32>(esp + 0x108) = ebx;
    memory<u32>(esp + 0x10C) = ebx;
    enter(c, esp, 0x57F4A0u, 0x632A73u);
    ebp = memory<u32>(esp + 0x60);
    ebx = memory<u32>(esp + 0x3C);
    edi = memory<u32>(esp + 0x38);
    goto at632126;
at632A84:
    ecx = esp + 0x38;
    enter(c, esp, 0x57F430u, 0x632A8Du);
    ebx = memory<u32>(esp + 0x3C);
    edi = memory<u32>(esp + 0x38);
    esi = memory<u32>(esp + 0x2C);
    ebp = memory<u32>(esp + 0x14);
    goto at6320D5;
at632AA2:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    ecx = esp + 0x4BC;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x632AC1u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x4BC;
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xABu;
    enter(c, esp, 0xAA7E00u, 0x632ADDu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x632AEEu);
    eax = memory<u32>(esp + 0x4BC);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at632B1D;
    ecx = memory<u32>(esp + 0x4B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632B16u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632B1Du);  // SizedStoragePool_ReturnBlock
at632B1D:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x798;
    enter(c, esp, 0x41E870u, 0x632B2Eu);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAF0;
    push(c, eax);
    memory<u32>(esp + 0xAF4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x79C;
    memory<u32>(esp + 0xAFC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE80) = 0xACu;
    memory<u32>(esp + 0xB04) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x632B85u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x632B8Cu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x798);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at632BB8;
    ecx = memory<u32>(esp + 0x794);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632BB1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632BB8u);  // SizedStoragePool_ReturnBlock
at632BB8:
    ecx = esp + 0x28;
    enter(c, esp, 0x57F350u, 0x632BC1u);
    edi = memory<u32>(esp + 0x2C);
    ebx = memory<u32>(esp + 0x28);
    esi = memory<u32>(esp + 0x30);
    goto at631F50;
at632BD2:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x4CC;
    enter(c, esp, 0x41E870u, 0x632BE3u);  // NativeString_Assign
    edx = esp + 0xDB0;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x4D0;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xADu;
    enter(c, esp, 0xAA7E00u, 0x632C07u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x632C0Eu);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x4CC);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x44) = x0.u[0];
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632C48;
    ecx = memory<u32>(esp + 0x4C8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632C41u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632C48u);  // SizedStoragePool_ReturnBlock
at632C48:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x66C;
    enter(c, esp, 0x41E870u, 0x632C59u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x66C;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xAEu;
    enter(c, esp, 0xAA7E00u, 0x632C75u);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x918) = x0.u[0];
    ecx = esp + 0x918;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x920) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x632CACu);
    eax = memory<u32>(esp + 0x66C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632CD8;
    ecx = memory<u32>(esp + 0x668);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632CD1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632CD8u);  // SizedStoragePool_ReturnBlock
at632CD8:
    push(c, 0xCF5484u);  // "vline2_FrameBox"
    ecx = esp + 0x4DC;
    enter(c, esp, 0x41E870u, 0x632CE9u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4DC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xAFu;
    enter(c, esp, 0xAA7E00u, 0x632D05u);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xA88) = x0.u[0];
    ecx = esp + 0xA88;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0xA90) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x632D3Cu);
    eax = memory<u32>(esp + 0x4DC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632D68;
    ecx = memory<u32>(esp + 0x4D8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632D61u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632D68u);  // SizedStoragePool_ReturnBlock
at632D68:
    push(c, 0xCF5474u);  // "vline3_FrameBox"
    ecx = esp + 0x734;
    enter(c, esp, 0x41E870u, 0x632D79u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x734;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xB0u;
    enter(c, esp, 0xAA7E00u, 0x632D95u);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x928) = x0.u[0];
    ecx = esp + 0x928;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x930) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x632DCCu);
    eax = memory<u32>(esp + 0x734);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632DF8;
    ecx = memory<u32>(esp + 0x730);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632DF1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632DF8u);  // SizedStoragePool_ReturnBlock
at632DF8:
    push(c, 0xCF5464u);  // "vline4_FrameBox"
    ecx = esp + 0x4EC;
    enter(c, esp, 0x41E870u, 0x632E09u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4EC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xB1u;
    enter(c, esp, 0xAA7E00u, 0x632E25u);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x9E8) = x0.u[0];
    ecx = esp + 0x9E8;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x9F0) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x632E5Cu);
    eax = memory<u32>(esp + 0x4EC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632E88;
    ecx = memory<u32>(esp + 0x4E8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632E81u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632E88u);  // SizedStoragePool_ReturnBlock
at632E88:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x67C;
    enter(c, esp, 0x41E870u, 0x632E99u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x67C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xB2u;
    enter(c, esp, 0xAA7E00u, 0x632EB5u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x632EC6u);
    eax = memory<u32>(esp + 0x67C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632EF2;
    ecx = memory<u32>(esp + 0x678);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632EEBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632EF2u);  // SizedStoragePool_ReturnBlock
at632EF2:
    push(c, 0xCF54B8u);  // "separator_line_FrameBox"
    ecx = esp + 0x4FC;
    enter(c, esp, 0x41E870u, 0x632F03u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4FC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xB3u;
    enter(c, esp, 0xAA7E00u, 0x632F1Fu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x632F30u);
    eax = memory<u32>(esp + 0x4FC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632F5C;
    ecx = memory<u32>(esp + 0x4F8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x632F55u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x632F5Cu);  // SizedStoragePool_ReturnBlock
at632F5C:
    ebp = memory<u32>(esp + 0x24);
    eax = memory<u32>(ebp + 0xD4);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (!carry && !zero) goto at632F94;
    if (memory<u32>(ebp + 0xE0) > 0) goto at632F94;
    { const u32 bits = memory<u32>(ebp + 0x14); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > memory<float>(0xD7A218u)) goto at632F94;
    if (s32(memory<u32>(ebp + 0x1DC)) > 0) goto at632F94;
    if (memory<u32>(ebp + 0x50) <= 0) goto at6359A3;
at632F94:
    eax = memory<u32>(esp + 0x54);
    memory<u8>(0xE08C8Bu) = u8(0);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x10C);
    edi |= 0xFFFFFFFFu;
    enter(c, esp, 0xAAB4C0u, 0x632FB4u);  // GuiWidget_CloneSubtree
    esi = eax;
    edx = esp + 0x48;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esi;
    enter(c, esp, 0xAA8240u, 0x632FC6u);  // GuiWidget_SetResolvedPosition
    push(c, 0xCF5388u);  // "FE.scoring_command"
    ecx = esp + 0x50C;
    enter(c, esp, 0x41E870u, 0x632FD7u);  // NativeString_Assign
    ebx = 0xB4u;
    push(c, 0xCF5418u);  // "header_Text"
    ecx = esp + 0x7F4;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x632FF4u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x510;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x800;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xB5u);
    enter(c, esp, 0xAA7E00u, 0x633021u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x633028u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x7F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633054;
    ecx = memory<u32>(esp + 0x7F0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63304Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633054u);  // SizedStoragePool_ReturnBlock
at633054:
    ecx = memory<u32>(esp + 0x50C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633080;
    eax = memory<u32>(esp + 0x508);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633079u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633080u);  // SizedStoragePool_ReturnBlock
at633080:
    push(c, 0xCF5370u);  // "FE.scoring_command_type"
    ecx = esp + 0x51C;
    enter(c, esp, 0x41E870u, 0x633091u);  // NativeString_Assign
    ebx = 0xB6u;
    push(c, 0xCF5360u);  // "done_by_Text"
    ecx = esp + 0x68C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x6330AEu);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x520;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x698;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xB7u);
    enter(c, esp, 0xAA7E00u, 0x6330DBu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x6330E2u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x68C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at63310E;
    ecx = memory<u32>(esp + 0x688);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633107u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63310Eu);  // SizedStoragePool_ReturnBlock
at63310E:
    ecx = memory<u32>(esp + 0x51C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63313A;
    eax = memory<u32>(esp + 0x518);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633133u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63313Au);  // SizedStoragePool_ReturnBlock
at63313A:
    push(c, 0xCF5344u);  // "FE.scoring_command_amount"
    ecx = esp + 0x24C;
    enter(c, esp, 0x41E870u, 0x63314Bu);  // NativeString_Assign
    ebx = 0xB8u;
    push(c, 0xCF5334u);  // "done_to_Text"
    ecx = esp + 0x244;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x633168u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x250;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x250;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xB9u);
    enter(c, esp, 0xAA7E00u, 0x633195u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x63319Cu);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x244);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6331C8;
    ecx = memory<u32>(esp + 0x240);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6331C1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6331C8u);  // SizedStoragePool_ReturnBlock
at6331C8:
    ecx = memory<u32>(esp + 0x24C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6331F4;
    eax = memory<u32>(esp + 0x248);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6331EDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6331F4u);  // SizedStoragePool_ReturnBlock
at6331F4:
    push(c, 0xCF5328u);  // "damage_Text"
    ecx = esp + 0x25C;
    enter(c, esp, 0x41E870u, 0x633205u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x25C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xBAu;
    enter(c, esp, 0xAA7E00u, 0x633221u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x63322Cu);
    eax = memory<u32>(esp + 0x25C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633258;
    ecx = memory<u32>(esp + 0x258);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633251u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633258u);  // SizedStoragePool_ReturnBlock
at633258:
    push(c, 0xCF531Cu);  // "kills_Text"
    ecx = esp + 0x268;
    enter(c, esp, 0x41E870u, 0x633269u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x268;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xBBu;
    enter(c, esp, 0xAA7E00u, 0x633285u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x633290u);
    eax = memory<u32>(esp + 0x268);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6332BC;
    ecx = memory<u32>(esp + 0x264);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6332B5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6332BCu);  // SizedStoragePool_ReturnBlock
at6332BC:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x278;
    enter(c, esp, 0x41E870u, 0x6332CDu);  // NativeString_Assign
    ecx = esp + 0x7BC;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x27C;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBCu;
    enter(c, esp, 0xAA7E00u, 0x6332F1u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x6332F8u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x278);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633324;
    ecx = memory<u32>(esp + 0x274);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63331Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633324u);  // SizedStoragePool_ReturnBlock
at633324:
    push(c, 0xCF5484u);  // "vline2_FrameBox"
    ecx = esp + 0x288;
    enter(c, esp, 0x41E870u, 0x633335u);  // NativeString_Assign
    eax = esp + 0x7D0;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x28C;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBDu;
    enter(c, esp, 0xAA7E00u, 0x633359u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x633360u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x288);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63338C;
    ecx = memory<u32>(esp + 0x284);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633385u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63338Cu);  // SizedStoragePool_ReturnBlock
at63338C:
    push(c, 0xCF5474u);  // "vline3_FrameBox"
    ecx = esp + 0x298;
    enter(c, esp, 0x41E870u, 0x63339Du);  // NativeString_Assign
    edx = esp + 0x7E4;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x29C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBEu;
    enter(c, esp, 0xAA7E00u, 0x6333C1u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x6333C8u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x298);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6333F4;
    ecx = memory<u32>(esp + 0x294);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6333EDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6333F4u);  // SizedStoragePool_ReturnBlock
at6333F4:
    push(c, 0xCF5464u);  // "vline4_FrameBox"
    ecx = esp + 0x2A8;
    enter(c, esp, 0x41E870u, 0x633405u);  // NativeString_Assign
    ecx = esp + 0x7F8;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x2AC;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBFu;
    enter(c, esp, 0xAA7E00u, 0x633429u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x633430u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2A8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63345C;
    ecx = memory<u32>(esp + 0x2A4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633455u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63345Cu);  // SizedStoragePool_ReturnBlock
at63345C:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x2B8;
    enter(c, esp, 0x41E870u, 0x63346Du);  // NativeString_Assign
    eax = esp + 0x80C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x2BC;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xC0u;
    enter(c, esp, 0xAA7E00u, 0x633491u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x633498u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2B8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6334C4;
    ecx = memory<u32>(esp + 0x2B4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6334BDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6334C4u);  // SizedStoragePool_ReturnBlock
at6334C4:
    push(c, 0xCF54B8u);  // "separator_line_FrameBox"
    ecx = esp + 0x2C8;
    enter(c, esp, 0x41E870u, 0x6334D5u);  // NativeString_Assign
    edx = esp + 0x740;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x2CC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xC1u;
    enter(c, esp, 0xAA7E00u, 0x6334F9u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x633500u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2C8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63352C;
    ecx = memory<u32>(esp + 0x2C4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633525u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63352Cu);  // SizedStoragePool_ReturnBlock
at63352C:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x633537u);
    fpu.push(memory<float>(esp + 0xB8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x138));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    eax = memory<u32>(ebp + 0xD4);
    if (eax == 0) goto at633CFB;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x110);
    enter(c, esp, 0xAAB4C0u, 0x633571u);  // GuiWidget_CloneSubtree
    esi = eax;
    push(c, 0xCF5304u);  // "FE.scoring_remaining"
    ecx = esp + 0x2E8;
    memory<u32>(esp + 0x3C) = esi;
    enter(c, esp, 0x41E870u, 0x633588u);  // NativeString_Assign
    ebx = 0xC2u;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x2D8;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x6335A5u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x2EC;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x2E4;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xC3u);
    enter(c, esp, 0xAA7E00u, 0x6335D2u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x6335D9u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x2D8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633605;
    ecx = memory<u32>(esp + 0x2D4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6335FEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633605u);  // SizedStoragePool_ReturnBlock
at633605:
    ecx = memory<u32>(esp + 0x2E8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633635;
    eax = memory<u32>(esp + 0x2E4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63362Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633635u);  // SizedStoragePool_ReturnBlock
at633635:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    esi = memory<u32>(esp + 0x38);
    memory<u32>(esp + 0xB08) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xB08;
    memory<u32>(esp + 0xB0C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xB14) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x63367Bu);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x633686u);
    ebx = memory<u32>(esp + 0x24);
    eax = memory<u32>(ebx + 0xD0);
    ebp = memory<u32>(eax);
    ebx += 0xCCu;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = ebx;
at6336A0:
    eax = memory<u32>(esp + 0x24);
    edi = memory<u32>(eax + 0xD0);
    eax += 0xCCu;
    if (ebx == 0) goto at6336B7;
    if (ebx == eax) goto at6336BC;
at6336B7:
    enter(c, esp, 0xBF6713u, 0x6336BCu);  // LIBCRT_unmatched_00bf6713
at6336BC:
    if (ebp == edi) goto at633BE5;
    if (ebx != 0) goto at6336CD;
    enter(c, esp, 0xBF6713u, 0x6336CDu);  // LIBCRT_unmatched_00bf6713
at6336CD:
    if (ebp != memory<u32>(ebx + 4)) goto at6336D7;
    enter(c, esp, 0xBF6713u, 0x6336D7u);  // LIBCRT_unmatched_00bf6713
at6336D7:
    if (memory<u32>(ebp + 0xC) != 0) goto at633BCB;
    if (ebp != memory<u32>(ebx + 4)) goto at6336EB;
    enter(c, esp, 0xBF6713u, 0x6336EBu);  // LIBCRT_unmatched_00bf6713
at6336EB:
    eax = memory<u32>(ebp + 0x14);
    esi = memory<u32>(eax);
    edi = ebp + 0x10;
    memory<u32>(esp + 0x18) = esi;
    memory<u32>(esp + 0x14) = edi;
    goto at633700;
at633700:
    if (ebp != memory<u32>(ebx + 4)) goto at63370A;
    enter(c, esp, 0xBF6713u, 0x63370Au);  // LIBCRT_unmatched_00bf6713
at63370A:
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(ebp + 0x14);
    eax = ebp + 0x10;
    if (zero) goto at633718;
    if (edi == eax) goto at63371D;
at633718:
    enter(c, esp, 0xBF6713u, 0x63371Du);  // LIBCRT_unmatched_00bf6713
at63371D:
    if (esi == ebx) goto at633BCB;
    if (edi != 0) goto at63372E;
    enter(c, esp, 0xBF6713u, 0x63372Eu);  // LIBCRT_unmatched_00bf6713
at63372E:
    if (esi != memory<u32>(edi + 4)) goto at633742;
    enter(c, esp, 0xBF6713u, 0x633738u);  // LIBCRT_unmatched_00bf6713
    if (esi != memory<u32>(edi + 4)) goto at633742;
    enter(c, esp, 0xBF6713u, 0x633742u);  // LIBCRT_unmatched_00bf6713
at633742:
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(ecx + 8);
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x910500u, 0x63375Fu);  // ScoreTable_RemainingUnitPoints
    edi = eax;
    eax = memory<u32>(esp + 0x54);
    edi *= memory<u32>(esi + 0x10);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x63377Bu);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x2F8;
    ebp = eax;
    enter(c, esp, 0x41E870u, 0x63378Eu);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x2F8;
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC4u;
    enter(c, esp, 0xAA7E00u, 0x6337AAu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x6337B5u);
    eax = memory<u32>(esp + 0x2F8);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6337E4;
    ecx = memory<u32>(esp + 0x2F4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6337DDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6337E4u);  // SizedStoragePool_ReturnBlock
at6337E4:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x308;
    enter(c, esp, 0x41E870u, 0x6337F5u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x308;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC5u;
    enter(c, esp, 0xAA7E00u, 0x633811u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x63381Cu);
    eax = memory<u32>(esp + 0x308);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633848;
    ecx = memory<u32>(esp + 0x304);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633841u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633848u);  // SizedStoragePool_ReturnBlock
at633848:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x318;
    enter(c, esp, 0x41E870u, 0x633859u);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x93C;
    memory<u32>(esp + 0xE78) = 0xC6u;
    enter(c, esp, 0x4260B0u, 0x633871u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x320;
    push(c, ecx);
    ecx = ebp;
    memory<u8>(esp + 0xE84) = u8(0xC7u);
    enter(c, esp, 0xAA7E00u, 0x63388Du);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x633894u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x93C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xC6u);
    if (zero) goto at6338C1;
    ecx = memory<u32>(esp + 0x938);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6338BAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6338C1u);  // SizedStoragePool_ReturnBlock
at6338C1:
    ecx = memory<u32>(esp + 0x318);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6338ED;
    eax = memory<u32>(esp + 0x314);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6338E6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6338EDu);  // SizedStoragePool_ReturnBlock
at6338ED:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x328;
    enter(c, esp, 0x41E870u, 0x6338FEu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x328;
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC8u;
    enter(c, esp, 0xAA7E00u, 0x63391Au);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63392Bu);
    eax = memory<u32>(esp + 0x328);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633957;
    ecx = memory<u32>(esp + 0x324);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633950u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633957u);  // SizedStoragePool_ReturnBlock
at633957:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x338;
    enter(c, esp, 0x41E870u, 0x633968u);  // NativeString_Assign
    push(c, 0xCE584Cu);
    ecx = esp + 0xA7C;
    memory<u32>(esp + 0xE78) = 0xC9u;
    enter(c, esp, 0x41E870u, 0x633984u);  // NativeString_Assign
    ebx = eax;
    push(c, 0xCF52FCu);  // "|. (x"
    ecx = esp + 0x95C;
    memory<u8>(esp + 0xE78) = u8(0xCAu);
    enter(c, esp, 0x41E870u, 0x63399Fu);  // NativeString_Assign
    edi = eax;
    eax = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCBu);
    if (!zero) goto at6339B7;
    enter(c, esp, 0xBF6713u, 0x6339B7u);  // LIBCRT_unmatched_00bf6713
at6339B7:
    eax = memory<u32>(esi + 0xC);
    eax = memory<u32>(eax * 4 + 0xE0B5E0);
    push(c, edi);
    edx = eax;
    ecx = esp + 0x9FC;
    enter(c, esp, 0x43C130u, 0x6339D0u);  // NativeString_ConstructPrefixedHeader
    edi = eax;
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = memory<u32>(ecx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCCu);
    if (!zero) goto at6339E8;
    enter(c, esp, 0xBF6713u, 0x6339E8u);  // LIBCRT_unmatched_00bf6713
at6339E8:
    edx = memory<u32>(esi + 0x10);
    push(c, edx);
    eax = esp + 0x94C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x4263B0u, 0x6339FBu);  // NativeString_ConcatInt
    push(c, ebx);
    ecx = esp + 0xA4C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xCDu);
    enter(c, esp, 0x4261A0u, 0x633A13u);  // NativeString_Concat
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    edx = esp + 0x344;
    push(c, edx);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0xCEu);
    enter(c, esp, 0xAA7E00u, 0x633A39u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x633A40u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA4C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCDu);
    if (zero) goto at633A6D;
    ecx = memory<u32>(esp + 0xA48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633A66u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633A6Du);  // SizedStoragePool_ReturnBlock
at633A6D:
    ecx = memory<u32>(esp + 0x94C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCCu);
    if (zero) goto at633A9A;
    eax = memory<u32>(esp + 0x948);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633A93u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633A9Au);  // SizedStoragePool_ReturnBlock
at633A9A:
    ecx = memory<u32>(esp + 0x9FC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCBu);
    if (zero) goto at633AC7;
    eax = memory<u32>(esp + 0x9F8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633AC0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633AC7u);  // SizedStoragePool_ReturnBlock
at633AC7:
    ecx = memory<u32>(esp + 0x95C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCAu);
    if (zero) goto at633AF4;
    eax = memory<u32>(esp + 0x958);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633AEDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633AF4u);  // SizedStoragePool_ReturnBlock
at633AF4:
    ecx = memory<u32>(esp + 0xA7C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xC9u);
    if (zero) goto at633B21;
    eax = memory<u32>(esp + 0xA78);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633B1Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633B21u);  // SizedStoragePool_ReturnBlock
at633B21:
    ecx = memory<u32>(esp + 0x338);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633B51;
    eax = memory<u32>(esp + 0x334);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633B4Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633B51u);  // SizedStoragePool_ReturnBlock
at633B51:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB20) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB20;
    memory<u32>(esp + 0xB24) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xB2C) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x633B93u);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, eax, 0x633B9Fu);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    ecx = esp + 0x14;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, 0x57F4A0u, 0x633BB6u);
    esi = memory<u32>(esp + 0x18);
    ebp = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x14);
    ebx = memory<u32>(esp + 0x30);
    goto at633700;
at633BCB:
    ecx = esp + 0x30;
    enter(c, esp, 0x57F430u, 0x633BD4u);
    ebp = memory<u32>(esp + 0x34);
    ebx = memory<u32>(esp + 0x30);
    esi = memory<u32>(esp + 0x38);
    goto at6336A0;
at633BE5:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    ecx = esp + 0x348;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x633C04u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x348;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xCFu;
    enter(c, esp, 0xAA7E00u, 0x633C20u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x633C31u);
    eax = memory<u32>(esp + 0x348);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633C60;
    ecx = memory<u32>(esp + 0x344);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633C59u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633C60u);  // SizedStoragePool_ReturnBlock
at633C60:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x358;
    enter(c, esp, 0x41E870u, 0x633C71u);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB38;
    push(c, eax);
    memory<u32>(esp + 0xB3C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x35C;
    memory<u32>(esp + 0xB44) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xD0u;
    memory<u32>(esp + 0xB4C) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x633CC8u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x633CCFu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x358);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633CFB;
    ecx = memory<u32>(esp + 0x354);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633CF4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633CFBu);  // SizedStoragePool_ReturnBlock
at633CFB:
    edi = memory<u32>(esp + 0x24);
    if (memory<u32>(edi + 0xE0) == 0) goto at63457B;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x110);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x633D22u);  // GuiWidget_CloneSubtree
    esi = eax;
    push(c, 0xCF52E8u);  // "FE.scoring_suicide"
    ecx = esp + 0x378;
    memory<u32>(esp + 0x18) = esi;
    enter(c, esp, 0x41E870u, 0x633D39u);  // NativeString_Assign
    ebx = 0xD1u;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x368;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x633D56u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x37C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x374;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xD2u);
    enter(c, esp, 0xAA7E00u, 0x633D83u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x633D8Au);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x368);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633DB6;
    ecx = memory<u32>(esp + 0x364);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633DAFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633DB6u);  // SizedStoragePool_ReturnBlock
at633DB6:
    ecx = memory<u32>(esp + 0x378);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633DE6;
    eax = memory<u32>(esp + 0x374);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633DDFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633DE6u);  // SizedStoragePool_ReturnBlock
at633DE6:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB50) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xB50;
    memory<u32>(esp + 0xB54) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xB5C) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x633E28u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x633E33u);
    eax = memory<u32>(edi + 0xDC);
    ebp = memory<u32>(eax);
    edi += 0xD8u;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = edi;
    esp = esp;
at633E50:
    eax = memory<u32>(esp + 0x24);
    ebx = memory<u32>(eax + 0xDC);
    eax += 0xD8u;
    if (edi == 0) goto at633E67;
    if (edi == eax) goto at633E6C;
at633E67:
    enter(c, esp, 0xBF6713u, 0x633E6Cu);  // LIBCRT_unmatched_00bf6713
at633E6C:
    if (ebp == ebx) goto at634465;
    if (edi != 0) goto at633E7D;
    enter(c, esp, 0xBF6713u, 0x633E7Du);  // LIBCRT_unmatched_00bf6713
at633E7D:
    if (ebp != memory<u32>(edi + 4)) goto at633E91;
    enter(c, esp, 0xBF6713u, 0x633E87u);  // LIBCRT_unmatched_00bf6713
    if (ebp != memory<u32>(edi + 4)) goto at633E91;
    enter(c, esp, 0xBF6713u, 0x633E91u);  // LIBCRT_unmatched_00bf6713
at633E91:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(ebp + 0xC);
    push(c, ecx);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x910570u, 0x633EB3u);  // ScoreTable_SuicidePoints
    edi = eax;
    eax = memory<u32>(esp + 0x54);
    edi *= memory<u32>(ebp + 0x10);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x633ECFu);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x388;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x633EE2u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x388;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD3u;
    enter(c, esp, 0xAA7E00u, 0x633EFEu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x633F09u);
    eax = memory<u32>(esp + 0x388);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633F38;
    ecx = memory<u32>(esp + 0x384);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633F31u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633F38u);  // SizedStoragePool_ReturnBlock
at633F38:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x398;
    enter(c, esp, 0x41E870u, 0x633F49u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x398;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD4u;
    enter(c, esp, 0xAA7E00u, 0x633F65u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x633F70u);
    eax = memory<u32>(esp + 0x398);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633F9C;
    ecx = memory<u32>(esp + 0x394);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633F95u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633F9Cu);  // SizedStoragePool_ReturnBlock
at633F9C:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x3A8;
    enter(c, esp, 0x41E870u, 0x633FADu);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x96C;
    memory<u32>(esp + 0xE78) = 0xD5u;
    enter(c, esp, 0x4260B0u, 0x633FC5u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x3B0;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xD6u);
    enter(c, esp, 0xAA7E00u, 0x633FE1u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x633FE8u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x96C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xD5u);
    if (zero) goto at634015;
    ecx = memory<u32>(esp + 0x968);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63400Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634015u);  // SizedStoragePool_ReturnBlock
at634015:
    ecx = memory<u32>(esp + 0x3A8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634041;
    eax = memory<u32>(esp + 0x3A4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63403Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634041u);  // SizedStoragePool_ReturnBlock
at634041:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD0C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD10) = x0.u[0];
    memory<u32>(esp + 0xD14) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x3B8;
    memory<u32>(esp + 0xD1C) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x63408Eu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x3B8;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD7u;
    enter(c, esp, 0xAA7E00u, 0x6340AAu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xD0C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6340BBu);
    eax = memory<u32>(esp + 0x3B8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6340E7;
    ecx = memory<u32>(esp + 0x3B4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6340E0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6340E7u);  // SizedStoragePool_ReturnBlock
at6340E7:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x3C8;
    enter(c, esp, 0x41E870u, 0x6340F8u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3C8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD8u;
    enter(c, esp, 0xAA7E00u, 0x634114u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x634125u);
    eax = memory<u32>(esp + 0x3C8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634151;
    ecx = memory<u32>(esp + 0x3C4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63414Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634151u);  // SizedStoragePool_ReturnBlock
at634151:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x3D8;
    enter(c, esp, 0x41E870u, 0x634162u);  // NativeString_Assign
    push(c, 0xCE584Cu);
    ecx = esp + 0xA1C;
    memory<u32>(esp + 0xE78) = 0xD9u;
    enter(c, esp, 0x41E870u, 0x63417Eu);  // NativeString_Assign
    ebx = eax;
    push(c, 0xCF52FCu);  // "|. (x"
    ecx = esp + 0x98C;
    memory<u8>(esp + 0xE78) = u8(0xDAu);
    enter(c, esp, 0x41E870u, 0x634199u);  // NativeString_Assign
    edi = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDBu);
    if (!zero) goto at6341B1;
    enter(c, esp, 0xBF6713u, 0x6341B1u);  // LIBCRT_unmatched_00bf6713
at6341B1:
    eax = memory<u32>(ebp + 0xC);
    eax = memory<u32>(eax * 4 + 0xE0B5E0);
    push(c, edi);
    edx = eax;
    ecx = esp + 0xA5C;
    enter(c, esp, 0x43C130u, 0x6341CAu);  // NativeString_ConstructPrefixedHeader
    edi = eax;
    ecx = memory<u32>(esp + 0x30);
    { const u32 left = ebp, right = memory<u32>(ecx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDCu);
    if (!zero) goto at6341E2;
    enter(c, esp, 0xBF6713u, 0x6341E2u);  // LIBCRT_unmatched_00bf6713
at6341E2:
    edx = memory<u32>(ebp + 0x10);
    push(c, edx);
    eax = esp + 0x97C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x4263B0u, 0x6341F5u);  // NativeString_ConcatInt
    push(c, ebx);
    ecx = esp + 0xA0C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xDDu);
    enter(c, esp, 0x4261A0u, 0x63420Du);  // NativeString_Concat
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    edx = esp + 0x3E4;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xDEu);
    enter(c, esp, 0xAA7E00u, 0x634233u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x63423Au);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA0C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDDu);
    if (zero) goto at634267;
    ecx = memory<u32>(esp + 0xA08);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634260u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634267u);  // SizedStoragePool_ReturnBlock
at634267:
    ecx = memory<u32>(esp + 0x97C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDCu);
    if (zero) goto at634294;
    eax = memory<u32>(esp + 0x978);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63428Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634294u);  // SizedStoragePool_ReturnBlock
at634294:
    ecx = memory<u32>(esp + 0xA5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDBu);
    if (zero) goto at6342C1;
    eax = memory<u32>(esp + 0xA58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6342BAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6342C1u);  // SizedStoragePool_ReturnBlock
at6342C1:
    ecx = memory<u32>(esp + 0x98C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDAu);
    if (zero) goto at6342EE;
    eax = memory<u32>(esp + 0x988);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6342E7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6342EEu);  // SizedStoragePool_ReturnBlock
at6342EE:
    ecx = memory<u32>(esp + 0xA1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xD9u);
    if (zero) goto at63431B;
    eax = memory<u32>(esp + 0xA18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634314u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63431Bu);  // SizedStoragePool_ReturnBlock
at63431B:
    ecx = memory<u32>(esp + 0x3D8);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63434A;
    eax = memory<u32>(esp + 0x3D4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634343u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63434Au);  // SizedStoragePool_ReturnBlock
at63434A:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC3C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC40) = x0.u[0];
    memory<u32>(esp + 0xC44) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x3E8;
    memory<u32>(esp + 0xC4C) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x634397u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3E8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xDFu;
    enter(c, esp, 0xAA7E00u, 0x6343B3u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6343C4u);
    eax = memory<u32>(esp + 0x3E8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6343F0;
    ecx = memory<u32>(esp + 0x3E4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6343E9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6343F0u);  // SizedStoragePool_ReturnBlock
at6343F0:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB68) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB68;
    memory<u32>(esp + 0xB6C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xB74) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x634432u);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x63443Du);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    ecx = esp + 0x30;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, 0x57F4A0u, 0x634454u);
    ebp = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x30);
    esi = memory<u32>(esp + 0x14);
    goto at633E50;
at634465:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    ecx = esp + 0x3F8;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x634484u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x3F8;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE0u;
    enter(c, esp, 0xAA7E00u, 0x6344A0u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6344B1u);
    eax = memory<u32>(esp + 0x3F8);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6344E0;
    ecx = memory<u32>(esp + 0x3F4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6344D9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6344E0u);  // SizedStoragePool_ReturnBlock
at6344E0:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x408;
    enter(c, esp, 0x41E870u, 0x6344F1u);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xACC;
    push(c, eax);
    memory<u32>(esp + 0xAD0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x40C;
    memory<u32>(esp + 0xAD8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xE1u;
    memory<u32>(esp + 0xAE0) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x634548u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x63454Fu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x408);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63457B;
    ecx = memory<u32>(esp + 0x404);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634574u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63457Bu);  // SizedStoragePool_ReturnBlock
at63457B:
    edi = memory<u32>(esp + 0x24);
    { const u32 bits = memory<u32>(edi + 0x14); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(0xD7A218u))) goto at634B98;
    esi = memory<u32>(esp + 0x54);
    edx = memory<u32>(esi + 0x118);
    ecx = memory<u32>(esi + 0x110);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x6345A7u);  // GuiWidget_CloneSubtree
    push(c, 0xCF52D4u);  // "FE.scoring_mapusage"
    ecx = esp + 0x428;
    ebp = eax;
    enter(c, esp, 0x41E870u, 0x6345BAu);  // NativeString_Assign
    ebx = 0xE2u;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x418;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x6345D7u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x42C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x424;
    push(c, ecx);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0xE3u);
    enter(c, esp, 0xAA7E00u, 0x634604u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x63460Bu);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x418);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634637;
    ecx = memory<u32>(esp + 0x414);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634630u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634637u);  // SizedStoragePool_ReturnBlock
at634637:
    ecx = memory<u32>(esp + 0x428);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634666;
    eax = memory<u32>(esp + 0x424);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63465Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634666u);  // SizedStoragePool_ReturnBlock
at634666:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAB4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xAB4;
    memory<u32>(esp + 0xAB8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xAC0) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x6346A8u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, 0x6346B4u);
    fpu.push(memory<float>(edi + 0x14));
    eax = memory<u32>(0xE188A8u);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x9064D0u, 0x6346CBu);  // ScoreTable_MapUsagePoints
    ecx = memory<u32>(esi + 0x118);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x114);
    edi = eax;
    enter(c, esp, 0xAAB4C0u, 0x6346DFu);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x438;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x6346F2u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x438;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE4u;
    enter(c, esp, 0xAA7E00u, 0x63470Eu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x634719u);
    eax = memory<u32>(esp + 0x438);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634745;
    ecx = memory<u32>(esp + 0x434);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63473Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634745u);  // SizedStoragePool_ReturnBlock
at634745:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x448;
    enter(c, esp, 0x41E870u, 0x634756u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x448;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE5u;
    enter(c, esp, 0xAA7E00u, 0x634772u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x63477Du);
    eax = memory<u32>(esp + 0x448);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6347A9;
    ecx = memory<u32>(esp + 0x444);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6347A2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6347A9u);  // SizedStoragePool_ReturnBlock
at6347A9:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x458;
    enter(c, esp, 0x41E870u, 0x6347BAu);  // NativeString_Assign
    ebx = 0xE6u;
    push(c, edi);
    ecx = esp + 0x99C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x4260B0u, 0x6347D3u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x460;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xE7u);
    enter(c, esp, 0xAA7E00u, 0x6347EFu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x6347F6u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x99C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634822;
    ecx = memory<u32>(esp + 0x998);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63481Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634822u);  // SizedStoragePool_ReturnBlock
at634822:
    ecx = memory<u32>(esp + 0x458);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634851;
    eax = memory<u32>(esp + 0x454);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63484Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634851u);  // SizedStoragePool_ReturnBlock
at634851:
    edx = memory<u32>(esp + 0x24);
    ecx = truncated(memory<float>(edx + 0x14));
    if (s32(ecx) < 3600) goto at6348A6;
    eax = 0x91A2B3C5u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 11);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
    eax = edi;
    eax = eax * 0xE10u;
    ecx -= eax;
    eax = ecx;
    edx = u32(s32(eax) >> 31);
    ecx = 0x3Cu;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    push(c, edx);
    push(c, eax);
    push(c, edi);
    edx = esp + 0xD28;
    push(c, 0xCF52C4u);  // "%d:%02d:%02d"
    push(c, edx);
    enter(c, esp, 0xBF7A6Au, 0x63489Eu);  // _sprintf
    esp += 0x14u;
    edi |= 0xFFFFFFFFu;
    goto at634903;
at6348A6:
    if (s32(ecx) < 60) goto at6348E4;
    eax = 0x88888889u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = eax;
    edx = edx << 4;
    edx -= eax;
    edx += edx;
    edx += edx;
    ecx -= edx;
    push(c, ecx);
    push(c, eax);
    eax = esp + 0xD24;
    push(c, 0xCF52BCu);  // "%d:%02d"
    push(c, eax);
    enter(c, esp, 0xBF7A6Au, 0x6348DFu);  // _sprintf
    esp += 0x10u;
    goto at634903;
at6348E4:
    if (s32(ecx) > 0) goto at6348ED;
    ecx = 1;
at6348ED:
    push(c, ecx);
    ecx = esp + 0xD20;
    push(c, 0xCE3A34u);
    push(c, ecx);
    enter(c, esp, 0xBF7A6Au, 0x634900u);  // _sprintf
    esp += 0xCu;
at634903:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x468;
    enter(c, esp, 0x41E870u, 0x634914u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x468;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE8u;
    enter(c, esp, 0xAA7E00u, 0x634930u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x634941u);
    eax = memory<u32>(esp + 0x468);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63496D;
    ecx = memory<u32>(esp + 0x464);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634966u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63496Du);  // SizedStoragePool_ReturnBlock
at63496D:
    eax = esp + 0xD1C;
    push(c, eax);
    ecx = esp + 0x488;
    enter(c, esp, 0x41E870u, 0x634981u);  // NativeString_Assign
    ebx = 0xE9u;
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x478;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x63499Eu);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x48C;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x484;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xEAu);
    enter(c, esp, 0xAA7E00u, 0x6349CBu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x6349D2u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x478);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6349FE;
    ecx = memory<u32>(esp + 0x474);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6349F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6349FEu);  // SizedStoragePool_ReturnBlock
at6349FE:
    ecx = memory<u32>(esp + 0x488);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634A2A;
    eax = memory<u32>(esp + 0x484);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634A23u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634A2Au);  // SizedStoragePool_ReturnBlock
at634A2A:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAC0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAC0;
    memory<u32>(esp + 0xAC4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xACC) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x634A6Cu);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x634A77u);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x498;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x634AA4u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x498;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xEBu;
    enter(c, esp, 0xAA7E00u, 0x634AC0u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x634AD1u);
    eax = memory<u32>(esp + 0x498);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634AFD;
    ecx = memory<u32>(esp + 0x494);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634AF6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634AFDu);  // SizedStoragePool_ReturnBlock
at634AFD:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x4A8;
    enter(c, esp, 0x41E870u, 0x634B0Eu);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB98;
    push(c, eax);
    memory<u32>(esp + 0xB9C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x4AC;
    memory<u32>(esp + 0xBA4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE80) = 0xECu;
    memory<u32>(esp + 0xBAC) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x634B65u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x634B6Cu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x4A8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634B98;
    ecx = memory<u32>(esp + 0x4A4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634B91u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634B98u);  // SizedStoragePool_ReturnBlock
at634B98:
    edx = memory<u32>(esp + 0x24);
    if (s32(memory<u32>(edx + 0x1DC)) <= 0) goto at6350F4;
    esi = memory<u32>(esp + 0x54);
    eax = memory<u32>(esi + 0x118);
    ecx = memory<u32>(esi + 0x110);
    push(c, eax);
    enter(c, esp, 0xAAB4C0u, 0x634BBFu);  // GuiWidget_CloneSubtree
    push(c, 0xCF52A8u);  // "FE.scoring_badge"
    ecx = esp + 0x4C4;
    edi = eax;
    enter(c, esp, 0x41E870u, 0x634BD2u);  // NativeString_Assign
    ebx = 0xEDu;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x144;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x634BEFu);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x4C8;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x150;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0xEEu);
    enter(c, esp, 0xAA7E00u, 0x634C1Cu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x634C23u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x144);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634C4F;
    ecx = memory<u32>(esp + 0x140);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634C48u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634C4Fu);  // SizedStoragePool_ReturnBlock
at634C4F:
    ecx = memory<u32>(esp + 0x4C4);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634C7E;
    eax = memory<u32>(esp + 0x4C0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634C77u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634C7Eu);  // SizedStoragePool_ReturnBlock
at634C7E:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBB0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBB0;
    memory<u32>(esp + 0xBB4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xBBC) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x634CC0u);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, 0x634CCBu);
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(esi + 0x118);
    ebp = memory<u32>(ecx + 0x1DC);
    ecx = memory<u32>(esi + 0x114);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x634CE7u);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x4D4;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x634CFAu);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4D4;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xEFu;
    enter(c, esp, 0xAA7E00u, 0x634D16u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x634D21u);
    eax = memory<u32>(esp + 0x4D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634D4D;
    ecx = memory<u32>(esp + 0x4D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634D46u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634D4Du);  // SizedStoragePool_ReturnBlock
at634D4D:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x4E4;
    enter(c, esp, 0x41E870u, 0x634D5Eu);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x4E4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xF0u;
    enter(c, esp, 0xAA7E00u, 0x634D7Au);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x634D85u);
    eax = memory<u32>(esp + 0x4E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634DB1;
    ecx = memory<u32>(esp + 0x4E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634DAAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634DB1u);  // SizedStoragePool_ReturnBlock
at634DB1:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x4F4;
    enter(c, esp, 0x41E870u, 0x634DC2u);  // NativeString_Assign
    ebx = 0xF1u;
    push(c, ebp);
    ecx = esp + 0xA9C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x4260B0u, 0x634DDBu);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x4FC;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xF2u);
    enter(c, esp, 0xAA7E00u, 0x634DF7u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x634DFEu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA9C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634E2A;
    ecx = memory<u32>(esp + 0xA98);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634E23u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634E2Au);  // SizedStoragePool_ReturnBlock
at634E2A:
    ecx = memory<u32>(esp + 0x4F4);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634E59;
    eax = memory<u32>(esp + 0x4F0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634E52u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634E59u);  // SizedStoragePool_ReturnBlock
at634E59:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x504;
    enter(c, esp, 0x41E870u, 0x634E6Au);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x504;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xF3u;
    enter(c, esp, 0xAA7E00u, 0x634E86u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x634E97u);
    eax = memory<u32>(esp + 0x504);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634EC3;
    ecx = memory<u32>(esp + 0x500);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634EBCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634EC3u);  // SizedStoragePool_ReturnBlock
at634EC3:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x514;
    enter(c, esp, 0x41E870u, 0x634ED4u);  // NativeString_Assign
    eax = 0x51EB851Fu;
    { const int64_t product = int64_t(s32(eax)) * s32(ebp); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    ebx = 0xF4u;
    push(c, eax);
    ecx = esp + 0x9AC;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x4260B0u, 0x634EFEu);  // NativeString_FromInt
    fpu.push(memory<float>(0xD7A260u));
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x520;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xF5u);
    enter(c, esp, 0xAA7E00u, 0x634F24u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x634F2Bu);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x9AC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634F57;
    ecx = memory<u32>(esp + 0x9A8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634F50u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634F57u);  // SizedStoragePool_ReturnBlock
at634F57:
    ecx = memory<u32>(esp + 0x514);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634F86;
    eax = memory<u32>(esp + 0x510);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634F7Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634F86u);  // SizedStoragePool_ReturnBlock
at634F86:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBC8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xBC8;
    memory<u32>(esp + 0xBCC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xBD4) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x634FC8u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x634FD3u);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x524;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x635000u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x524;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0xF6u;
    enter(c, esp, 0xAA7E00u, 0x63501Cu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63502Du);
    eax = memory<u32>(esp + 0x524);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635059;
    ecx = memory<u32>(esp + 0x520);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635052u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635059u);  // SizedStoragePool_ReturnBlock
at635059:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x534;
    enter(c, esp, 0x41E870u, 0x63506Au);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBE0;
    push(c, eax);
    memory<u32>(esp + 0xBE4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x538;
    memory<u32>(esp + 0xBEC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0xF7u;
    memory<u32>(esp + 0xBF4) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x6350C1u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x6350C8u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x534);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6350F4;
    ecx = memory<u32>(esp + 0x530);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6350EDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6350F4u);  // SizedStoragePool_ReturnBlock
at6350F4:
    esi = memory<u32>(esp + 0x24);
    if (memory<u32>(esi + 0x50) <= 0) goto at63566D;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x110);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x635118u);  // GuiWidget_CloneSubtree
    edi = eax;
    push(c, 0xCF5290u);  // "FE.scoring_missionspec"
    ecx = esp + 0x554;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, 0x41E870u, 0x63512Fu);  // NativeString_Assign
    ebx = 0xF8u;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x544;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x63514Cu);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x558;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x550;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0xF9u);
    enter(c, esp, 0xAA7E00u, 0x635179u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x635180u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x544);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6351AC;
    ecx = memory<u32>(esp + 0x540);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6351A5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6351ACu);  // SizedStoragePool_ReturnBlock
at6351AC:
    ecx = memory<u32>(esp + 0x554);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6351DB;
    eax = memory<u32>(esp + 0x550);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6351D4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6351DBu);  // SizedStoragePool_ReturnBlock
at6351DB:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBF8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xBF8;
    memory<u32>(esp + 0xBFC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xC04) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x63521Du);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, edx, 0x635228u);
    eax = memory<u32>(esi + 0x4C);
    ebp = memory<u32>(eax);
    ecx = esi + 0x48;
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x3C) = ebp;
    memory<u32>(esp + 0x38) = ecx;
    esp = esp;
at635240:
    eax = memory<u32>(esp + 0x38);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = memory<u32>(ecx + 4);
    if (zero) goto at63524F;
    if (eax == ecx) goto at635254;
at63524F:
    enter(c, esp, 0xBF6713u, 0x635254u);  // LIBCRT_unmatched_00bf6713
at635254:
    if (ebp == esi) goto at635558;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x114);
    enter(c, esp, 0xAAB4C0u, 0x635272u);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x564;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x635285u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x564;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFAu;
    enter(c, esp, 0xAA7E00u, 0x6352A1u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x6352ACu);
    eax = memory<u32>(esp + 0x564);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6352D8;
    ecx = memory<u32>(esp + 0x560);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6352D1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6352D8u);  // SizedStoragePool_ReturnBlock
at6352D8:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x574;
    enter(c, esp, 0x41E870u, 0x6352E9u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x574;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFBu;
    enter(c, esp, 0xAA7E00u, 0x635305u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x635310u);
    eax = memory<u32>(esp + 0x574);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63533C;
    ecx = memory<u32>(esp + 0x570);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635335u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63533Cu);  // SizedStoragePool_ReturnBlock
at63533C:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x584;
    enter(c, esp, 0x41E870u, 0x63534Du);  // NativeString_Assign
    edi = memory<u32>(esp + 0x38);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFCu;
    if (!zero) goto at635365;
    enter(c, esp, 0xBF6713u, 0x635365u);  // LIBCRT_unmatched_00bf6713
at635365:
    if (ebp != memory<u32>(edi + 4)) goto at63536F;
    enter(c, esp, 0xBF6713u, 0x63536Fu);  // LIBCRT_unmatched_00bf6713
at63536F:
    ecx = memory<u32>(ebp + 0x14);
    edi = ebp + 0xC;
    push(c, ecx);
    ecx = esp + 0x8BC;
    enter(c, esp, 0x4260B0u, 0x635382u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x58C;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xFDu);
    enter(c, esp, 0xAA7E00u, 0x63539Eu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x6353A5u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8BC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xFCu);
    if (zero) goto at6353D2;
    ecx = memory<u32>(esp + 0x8B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6353CBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6353D2u);  // SizedStoragePool_ReturnBlock
at6353D2:
    ecx = memory<u32>(esp + 0x584);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6353FE;
    eax = memory<u32>(esp + 0x580);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6353F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6353FEu);  // SizedStoragePool_ReturnBlock
at6353FE:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x594;
    enter(c, esp, 0x41E870u, 0x63540Fu);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x594;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFEu;
    enter(c, esp, 0xAA7E00u, 0x63542Bu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63543Cu);
    eax = memory<u32>(esp + 0x594);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635468;
    ecx = memory<u32>(esp + 0x590);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635461u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635468u);  // SizedStoragePool_ReturnBlock
at635468:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x5A4;
    enter(c, esp, 0x41E870u, 0x635479u);  // NativeString_Assign
    eax = memory<u32>(esp + 0x38);
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFu;
    if (!zero) goto at635492;
    enter(c, esp, 0xBF6713u, 0x635492u);  // LIBCRT_unmatched_00bf6713
at635492:
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    ecx = esp + 0x5B0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0xAA7E00u, 0x6354B0u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x6354B7u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x5A4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6354E3;
    ecx = memory<u32>(esp + 0x5A0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6354DCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6354E3u);  // SizedStoragePool_ReturnBlock
at6354E3:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC10) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xC10;
    memory<u32>(esp + 0xC14) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xC1C) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x635525u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x635530u);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    ecx = esp + 0x38;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, 0x4FBD20u, 0x635547u);  // STL_NativeStringIntTree_IncrementIterator
    ebp = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(esp + 0x14);
    edi = memory<u32>(esp + 0x30);
    goto at635240;
at635558:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    ecx = esp + 0x5B4;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x635577u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x5B4;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x100u;
    enter(c, esp, 0xAA7E00u, 0x635593u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6355A4u);
    eax = memory<u32>(esp + 0x5B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6355D0;
    ecx = memory<u32>(esp + 0x5B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6355C9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6355D0u);  // SizedStoragePool_ReturnBlock
at6355D0:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x5C4;
    enter(c, esp, 0x41E870u, 0x6355E1u);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAE4;
    push(c, eax);
    memory<u32>(esp + 0xAE8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x5C8;
    memory<u32>(esp + 0xAF0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x101u;
    memory<u32>(esp + 0xAF8) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x635638u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x63563Fu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x5C4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635670;
    ecx = memory<u32>(esp + 0x5C0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635664u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63566Bu);  // SizedStoragePool_ReturnBlock
    goto at635670;
at63566D:
    ebx |= 0xFFFFFFFFu;
at635670:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x5D4;
    enter(c, esp, 0x41E870u, 0x635681u);  // NativeString_Assign
    esi = memory<u32>(esp + 0x28);
    edx = esp + 0xDC8;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x5D8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x102u;
    enter(c, esp, 0xAA7E00u, 0x6356A9u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x6356B0u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x5D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6356E7;
    ecx = memory<u32>(esp + 0x5D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6356E0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6356E7u);  // SizedStoragePool_ReturnBlock
at6356E7:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x5E4;
    enter(c, esp, 0x41E870u, 0x6356F8u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x5E4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x103u;
    enter(c, esp, 0xAA7E00u, 0x635714u);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8C0) = x0.u[0];
    ecx = esp + 0x8C0;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8C8) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x63574Bu);
    eax = memory<u32>(esp + 0x5E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635777;
    ecx = memory<u32>(esp + 0x5E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635770u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635777u);  // SizedStoragePool_ReturnBlock
at635777:
    push(c, 0xCF5484u);  // "vline2_FrameBox"
    ecx = esp + 0x14C;
    enter(c, esp, 0x41E870u, 0x635788u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x14C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x104u;
    enter(c, esp, 0xAA7E00u, 0x6357A4u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x6357AFu);
    eax = memory<u32>(esp + 0x14C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6357DB;
    ecx = memory<u32>(esp + 0x148);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6357D4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6357DBu);  // SizedStoragePool_ReturnBlock
at6357DB:
    push(c, 0xCF5474u);  // "vline3_FrameBox"
    ecx = esp + 0x154;
    enter(c, esp, 0x41E870u, 0x6357ECu);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x154;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x105u;
    enter(c, esp, 0xAA7E00u, 0x635808u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x635813u);
    eax = memory<u32>(esp + 0x154);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63583F;
    ecx = memory<u32>(esp + 0x150);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635838u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63583Fu);  // SizedStoragePool_ReturnBlock
at63583F:
    push(c, 0xCF5464u);  // "vline4_FrameBox"
    ecx = esp + 0x164;
    enter(c, esp, 0x41E870u, 0x635850u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x164;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x106u;
    enter(c, esp, 0xAA7E00u, 0x63586Cu);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8D0) = x0.u[0];
    ecx = esp + 0x8D0;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8D8) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x6358A3u);
    eax = memory<u32>(esp + 0x164);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6358CF;
    ecx = memory<u32>(esp + 0x160);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6358C8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6358CFu);  // SizedStoragePool_ReturnBlock
at6358CF:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x174;
    enter(c, esp, 0x41E870u, 0x6358E0u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x174;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x107u;
    enter(c, esp, 0xAA7E00u, 0x6358FCu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63590Du);
    eax = memory<u32>(esp + 0x174);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635939;
    ecx = memory<u32>(esp + 0x170);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635932u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635939u);  // SizedStoragePool_ReturnBlock
at635939:
    push(c, 0xCF54B8u);  // "separator_line_FrameBox"
    ecx = esp + 0x184;
    enter(c, esp, 0x41E870u, 0x63594Au);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x184;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x108u;
    enter(c, esp, 0xAA7E00u, 0x635966u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x635977u);
    eax = memory<u32>(esp + 0x184);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6359A3;
    ecx = memory<u32>(esp + 0x180);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63599Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6359A3u);  // SizedStoragePool_ReturnBlock
at6359A3:
    fpu.push(memory<float>(esp + 0x4C));
    edi = memory<u32>(esp + 0x54);
    ecx = memory<u32>(edi + 0x108);
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA6740u, 0x6359BAu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    ecx = memory<u32>(edi + 0x108);
    eax = esp + 0xDE0;
    push(c, eax);
    memory<double>(esp + 0x6C) = fpu.pop();
    enter(c, esp, 0xAA6750u, 0x6359D8u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x6C), fpu[0]);
    ecx = edi + 0x128;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6834A0u, 0x6359F6u);  // GuiScroller_SetScrollRange
    eax = memory<u32>(0xE188A8u);
    memory<u8>(0xE08C8Cu) = u8(0);
    if (memory<u8>(eax + 0x1EE3) == 0) goto at635FA3;
    ecx = memory<u32>(0xF8A2FCu);
    if (memory<u8>(ecx + 0x4D) == 0) goto at635FA3;
    esi = eax + 0x650;
    ecx = esi;
    memory<u8>(0xE08C8Cu) = u8(1);
    memory<u32>(esp + 0x40) = esi;
    enter(c, esp, 0x574050u, 0x635A37u);  // SessionFilter_ReadRankSetting
    ebp = u8(eax);
    ebp -= 1;
    if (s32(ebp) >= 0) goto at635A43;
    ebp = 0;
    goto at635A4D;
at635A43:
    if (s32(ebp) <= 19) goto at635A4D;
    ebp = 0x13u;
at635A4D:
    edx = memory<u32>(ebp * 4 + 0xE08E00);
    ecx = memory<u32>(edi + 0x204);
    push(c, 1);
    push(c, edx);
    enter(c, esp, 0xABBE50u, 0x635A62u);  // GuiText_SetLocalisedCString
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x208);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ebp);
    enter(c, esp, edx, 0x635A7Bu);
    ecx = esi;
    enter(c, esp, 0x574050u, 0x635A82u);  // SessionFilter_ReadRankSetting
    if (u8(eax) == 0x14u) goto at635AE5;
    push(c, 0xCEF15Cu);  // "RANK"
    ecx = esp + 0x8C;
    enter(c, esp, 0x41E870u, 0x635A97u);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    memory<u32>(esp + 0x20) |= 0x100u;
    eax = esp + 0x88;
    push(c, eax);
    ecx += 0x10u;
    memory<u32>(esp + 0xE78) = 0x109u;
    enter(c, esp, 0x50FC30u, 0x635AC0u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = ebp + 1;
    if (zero) goto at635AD8;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebx < ecx) goto at635ADD;
at635AD8:
    enter(c, esp, 0xBF6713u, 0x635ADDu);  // LIBCRT_unmatched_00bf6713
at635ADD:
    ecx = memory<u32>(esi + 0x48);
    ebx = memory<u32>(ecx + ebx * 4);
    goto at635AE7;
at635AE5:
    ebx = 0;
at635AE7:
    { const u32 result = u32(memory<u32>(esp + 0x20) & 0x100u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635B29;
    ecx = memory<u32>(esp + 0x8C);
    memory<u32>(esp + 0x20) &= 0xFFFFFEFFu;
    if (ecx == 0) goto at635B29;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635B22u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635B29u);  // SizedStoragePool_ReturnBlock
at635B29:
    ecx = memory<u32>(esp + 0x40);
    enter(c, esp, 0x574050u, 0x635B32u);  // SessionFilter_ReadRankSetting
    if (u8(eax) <= 1) goto at635B92;
    push(c, 0xCEF15Cu);  // "RANK"
    ecx = esp + 0x8C;
    enter(c, esp, 0x41E870u, 0x635B47u);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    memory<u32>(esp + 0x20) |= 0x200u;
    edx = esp + 0x88;
    push(c, edx);
    ecx += 0x10u;
    memory<u32>(esp + 0xE78) = 0x10Au;
    enter(c, esp, 0x50FC30u, 0x635B70u);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == 0) goto at635B85;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at635B8A;
at635B85:
    enter(c, esp, 0xBF6713u, 0x635B8Au);  // LIBCRT_unmatched_00bf6713
at635B8A:
    eax = memory<u32>(esi + 0x48);
    ebp = memory<u32>(eax + ebp * 4);
    goto at635B94;
at635B92:
    ebp = 0;
at635B94:
    { const u32 result = u32(memory<u32>(esp + 0x20) & 0x200u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635BCE;
    ecx = memory<u32>(esp + 0x8C);
    if (ecx == 0) goto at635BCE;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635BC7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635BCEu);  // SizedStoragePool_ReturnBlock
at635BCE:
    ecx = memory<u32>(esp + 0x40);
    ecx = memory<u32>(ecx + 0x64);
    enter(c, esp, 0x90BF50u, 0x635BDAu);  // MissionProgress_SumMultiScores
    edx = memory<u32>(esp + 0x40);
    esi = eax;
    eax = memory<u32>(edx + 0x30);
    if (eax != 0xFFFFFFFFu) goto at635C2D;
    push(c, esi);
    ecx = esp + 0x8E4;
    enter(c, esp, 0x4260B0u, 0x635BF5u);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x200);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x10Bu;
    enter(c, esp, 0xABAED0u, 0x635C0Eu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635C87;
    ecx = memory<u32>(esp + 0x8E0);
    goto at635C74;
at635C2D:
    ecx = esi;
    ecx -= eax;
    push(c, ecx);
    ecx = esp + 0x8F4;
    enter(c, esp, 0x4260B0u, 0x635C3Eu);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x200);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x10Cu;
    enter(c, esp, 0xABAED0u, 0x635C57u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635C87;
    ecx = memory<u32>(esp + 0x8F0);
at635C74:
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635C80u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635C87u);  // SizedStoragePool_ReturnBlock
at635C87:
    if (ebx != 0) goto at635CA1;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<u32>(esp + 0x38) = x0.u[0];
    goto at635CED;
at635CA1:
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edx + 0x30);
    if (s32(eax) < s32(ebp)) goto at635CC8;
    eax -= ebp;
    memory<u32>(esp + 0x14) = eax;
    fpu.push(memory<s32>(esp + 0x14));
    eax = ebx;
    eax -= ebp;
    memory<u32>(esp + 0x14) = eax;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    goto at635CD1;
at635CC8:
    x0 = {};
    memory<u32>(esp + 0x58) = x0.u[0];
at635CD1:
    ecx = esi;
    ecx -= ebp;
    memory<u32>(esp + 0x14) = ecx;
    fpu.push(memory<s32>(esp + 0x14));
    edx = ebx;
    edx -= ebp;
    memory<u32>(esp + 0x14) = edx;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x14));
    memory<float>(esp + 0x38) = float(fpu.pop());
at635CED:
    { const u32 result = u32(ebx); zero = result == 0; }
    eax = memory<u32>(esp + 0x40);
    memory<u32>(eax + 0x30) = esi;
    if (zero) goto at635E63;
    push(c, 0xCF2928u);  // " / "
    ecx = esp + 0x8C;
    enter(c, esp, 0x41E870u, 0x635D0Du);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0x934;
    memory<u32>(esp + 0xE78) = 0x10Du;
    enter(c, esp, 0x4260B0u, 0x635D25u);  // NativeString_FromInt
    ebp = eax;
    push(c, esi);
    ecx = esp + 0x924;
    memory<u8>(esp + 0xE78) = u8(0xEu);
    enter(c, esp, 0x4260B0u, 0x635D3Cu);  // NativeString_FromInt
    ecx = esp + 0x88;
    push(c, ecx);
    edx = esp + 0x914;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xFu);
    enter(c, esp, 0x4261A0u, 0x635D5Bu);  // NativeString_Concat
    push(c, ebp);
    ecx = esp + 0x904;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0x10u);
    enter(c, esp, 0x4261A0u, 0x635D73u);  // NativeString_Concat
    ecx = memory<u32>(edi + 0x1FC);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0xE7C) = u8(0x11u);
    enter(c, esp, 0xABAED0u, 0x635D89u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x904);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x10u);
    if (zero) goto at635DB6;
    ecx = memory<u32>(esp + 0x900);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635DAFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635DB6u);  // SizedStoragePool_ReturnBlock
at635DB6:
    ecx = memory<u32>(esp + 0x914);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xFu);
    if (zero) goto at635DE3;
    eax = memory<u32>(esp + 0x910);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635DDCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635DE3u);  // SizedStoragePool_ReturnBlock
at635DE3:
    ecx = memory<u32>(esp + 0x924);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xEu);
    if (zero) goto at635E10;
    eax = memory<u32>(esp + 0x920);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635E09u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635E10u);  // SizedStoragePool_ReturnBlock
at635E10:
    ecx = memory<u32>(esp + 0x934);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDu);
    if (zero) goto at635E3D;
    eax = memory<u32>(esp + 0x930);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635E36u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635E3Du);  // SizedStoragePool_ReturnBlock
at635E3D:
    ecx = memory<u32>(esp + 0x8C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635EB9;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    goto at635EAD;
at635E63:
    push(c, esi);
    ecx = esp + 0x944;
    enter(c, esp, 0x4260B0u, 0x635E70u);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x1FC);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x112u;
    enter(c, esp, 0xABAED0u, 0x635E89u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x944);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635EB9;
    ecx = memory<u32>(esp + 0x940);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
at635EAD:
    enter(c, esp, 0x419CC0u, 0x635EB2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635EB9u);  // SizedStoragePool_ReturnBlock
at635EB9:
    ecx = memory<u32>(edi + 0x20C);
    enter(c, esp, 0xAA6740u, 0x635EC4u);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(edi + 0x214);
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0xAA6740u, 0x635EDAu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0x100) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCF2920u));
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x14;
    memory<u32>(esp + 0x14) = x0.u[0];
    x0 = {};
    memory<float>(esp + 0xFC) = float(fpu.pop());
    push(c, edx);
    edx = esp + 0x34;
    ecx = esp + 0x3C;
    memory<u8>(edi + 0x218) = u8(0);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, 0x4155B0u, 0x635F30u);  // Float_ClampByPointer
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xFC));
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x14;
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<float>(edi + 0x21C) = float(fpu.pop());
    x0 = {};
    push(c, eax);
    edx = esp + 0x34;
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, 0x4155B0u, 0x635F66u);  // Float_ClampByPointer
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xFC));
    eax = esp + 0xFC;
    push(c, eax);
    memory<float>(esp + 0x100) = float(fpu.pop());
    ecx = memory<u32>(edi + 0x20C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x635F89u);
    ecx = memory<u32>(edi + 0x210);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    edx = esp + 0xFC;
    push(c, edx);
    enter(c, esp, eax, 0x635F9Eu);
    eax = memory<u32>(0xE188A8u);
at635FA3:
    memory<u8>(0xE08C8Du) = u8(0);
    if (memory<u8>(eax + 0x1EE3) != 0) goto at635FBD;
    if (memory<u8>(edi + 0x19) == 0) goto at636C38;
at635FBD:
    ecx = eax + 0x650;
    enter(c, esp, 0x61EB80u, 0x635FC8u);  // Profile_HasPendingAwards
    esi = edi + 0x248;
    memory<u8>(0xE08C8Du) = u8(u8(eax));
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x30) = esi;
    if (!zero) goto at635FE2;
    eax = 0;
    goto at635FEA;
at635FE2:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 4);
at635FEA:
    edx = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    setLow(ecx, (!carry && !zero) ? 1 : 0);
    memory<u8>(0xE08C8Du) = u8(memory<u8>(0xE08C8Du) | u8(ecx));
    setLow(eax, (s32(memory<u32>(edx + 0x1DC)) > 0) ? 1 : 0);
    memory<u8>(0xE08C8Du) = u8(memory<u8>(0xE08C8Du) | u8(eax));
    ecx = memory<u32>(edi + 0x18C);
    enter(c, esp, 0xAA67F0u, 0x636014u);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE0) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE8) = x0.u[0];
    ecx = memory<u32>(esi + 4);
    push(c, esi);
    push(c, ecx);
    ecx = esp + 0x30;
    enter(c, esp, 0x61E610u, 0x63604Bu);
at63604B:
    edx = memory<u32>(esi + 8);
    ebp = memory<u32>(esp + 0x28);
    push(c, esi);
    push(c, edx);
    ecx = esp + 0xA8;
    enter(c, esp, 0x61E610u, 0x636060u);
    if (ebp == 0) goto at63606D;
    if (ebp == memory<u32>(esp + 0xA0)) goto at636072;
at63606D:
    enter(c, esp, 0xBF6713u, 0x636072u);  // LIBCRT_unmatched_00bf6713
at636072:
    eax = memory<u32>(esp + 0x2C);
    if (eax == memory<u32>(esp + 0xA4)) goto at6363AC;
    ecx = memory<u32>(edi + 0x188);
    push(c, ecx);
    ecx = memory<u32>(edi + 0x18C);
    enter(c, esp, 0xAAB4C0u, 0x636095u);  // GuiWidget_CloneSubtree
    push(c, 0xCF5284u);  // "award_Icon"
    ecx = esp + 0x194;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x6360A8u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x194;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x113u;
    enter(c, esp, 0xAA7E00u, 0x6360C4u);  // GuiWidget_FindChildByName
    ebx = eax;
    eax = memory<u32>(esp + 0x194);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6360F6;
    ecx = memory<u32>(esp + 0x190);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6360EFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6360F6u);  // SizedStoragePool_ReturnBlock
at6360F6:
    if (ebp != 0) goto at6360FF;
    enter(c, esp, 0xBF6713u, 0x6360FFu);  // LIBCRT_unmatched_00bf6713
at6360FF:
    eax = memory<u32>(esp + 0x2C);
    if (eax < memory<u32>(ebp + 8)) goto at63610D;
    enter(c, esp, 0xBF6713u, 0x63610Du);  // LIBCRT_unmatched_00bf6713
at63610D:
    edi = memory<u32>(esp + 0x2C);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(0xE198ACu);
    push(c, ebx);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x70);
    enter(c, esp, 0x4FB150u, 0x636124u);  // IconAtlas_ApplyById
    push(c, 0xCF5270u);  // "award_title_Text"
    ecx = esp + 0x1A4;
    enter(c, esp, 0x41E870u, 0x636135u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x1A4;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x114u;
    enter(c, esp, 0xAA7E00u, 0x636151u);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1A4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636183;
    ecx = memory<u32>(esp + 0x1A0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63617Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636183u);  // SizedStoragePool_ReturnBlock
at636183:
    ecx = memory<u32>(esp + 0x28);
    if (edi < memory<u32>(ecx + 8)) goto at636191;
    enter(c, esp, 0xBF6713u, 0x636191u);  // LIBCRT_unmatched_00bf6713
at636191:
    edi += 8;
    push(c, edi);
    edx = 0xCF5250u;  // "FE.scoring_unlockedunit|.: |"
    ecx = esp + 0x954;
    enter(c, esp, 0x43C130u, 0x6361A6u);  // NativeString_ConstructPrefixedHeader
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0x115u;
    enter(c, esp, 0xABAED0u, 0x6361BBu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x954);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6361EB;
    ecx = memory<u32>(esp + 0x950);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6361E4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6361EBu);  // SizedStoragePool_ReturnBlock
at6361EB:
    push(c, 0xCF523Cu);  // "award_detail_Text"
    ecx = esp + 0x1B4;
    enter(c, esp, 0x41E870u, 0x6361FCu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1B4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x116u;
    enter(c, esp, 0xAA7E00u, 0x636218u);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x1B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at63624A;
    ecx = memory<u32>(esp + 0x1B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636243u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63624Au);  // SizedStoragePool_ReturnBlock
at63624A:
    push(c, 1);
    push(c, 0xCF5208u);  // "FE.scoring_unlock_text"
    ecx = edi;
    enter(c, esp, 0xABBE50u, 0x636258u);  // GuiText_SetLocalisedCString
    ecx = ebp;
    enter(c, esp, 0xAA67F0u, 0x63625Fu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x63626Du);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA78F0u, 0x63628Au);  // GuiWidget_SetLocalY
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x636295u);
    eax = esp + 0xE0;
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0xAA7DC0u, 0x6362A4u);  // GuiWidget_SetLocalPositionAndBounds
    ecx = ebx;
    enter(c, esp, 0xAA6740u, 0x6362ABu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x6362BCu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x6362CAu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x6362D9u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636301;
    ecx = ebx;
    enter(c, esp, 0xAA6740u, 0x6362FCu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at63632C;
at636301:
    ecx = edi;
    enter(c, esp, 0xAA67F0u, 0x636308u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x636316u);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636325u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
at63632C:
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCEBDD0u));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x63633Du);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x960) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x964) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x960;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, 0x63636Au);
    ecx = esi;
    enter(c, esp, 0xAA6740u, 0x636371u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    eax = memory<u32>(esp + 0x28);
    ecx = memory<u32>(esp + 0x2C);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    if (ecx < memory<u32>(eax + 8)) goto at63639A;
    enter(c, esp, 0xBF6713u, 0x63639Au);  // LIBCRT_unmatched_00bf6713
at63639A:
    memory<u32>(esp + 0x2C) += 0x10u;
    edi = memory<u32>(esp + 0x54);
    esi = memory<u32>(esp + 0x30);
    goto at63604B;
at6363AC:
    esi = memory<u32>(0xE188A8u);
    ecx = esi + 0x650;
    enter(c, esp, 0x61EB80u, 0x6363BDu);  // Profile_HasPendingAwards
    if (u8(eax) == 0) goto at636739;
    edx = memory<u32>(esi + 0x710);
    eax = esi + 0x70C;
    push(c, eax);
    push(c, edx);
    ecx = esp + 0x38;
    enter(c, esp, 0x61EBC0u, 0x6363DCu);
    ebx = memory<u32>(esp + 0x34);
at6363E0:
    eax = memory<u32>(0xE188A8u);
    edi = memory<u32>(esp + 0x30);
    eax += 0x70Cu;
    push(c, eax);
    eax = memory<u32>(eax + 8);
    push(c, eax);
    ecx = esp + 0xA8;
    enter(c, esp, 0x61EBC0u, 0x6363FFu);
    if (edi == 0) goto at63640C;
    if (edi == memory<u32>(esp + 0xA0)) goto at636411;
at63640C:
    enter(c, esp, 0xBF6713u, 0x636411u);  // LIBCRT_unmatched_00bf6713
at636411:
    if (ebx == memory<u32>(esp + 0xA4)) goto at636724;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x188);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x18C);
    enter(c, esp, 0xAAB4C0u, 0x636434u);  // GuiWidget_CloneSubtree
    push(c, 0xCF5284u);  // "award_Icon"
    ecx = esp + 0x1C4;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x636447u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1C4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x117u;
    enter(c, esp, 0xAA7E00u, 0x636463u);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1C4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x38) = ebp;
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636499;
    ecx = memory<u32>(esp + 0x1C0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636492u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636499u);  // SizedStoragePool_ReturnBlock
at636499:
    if (edi != 0) goto at6364A2;
    enter(c, esp, 0xBF6713u, 0x6364A2u);  // LIBCRT_unmatched_00bf6713
at6364A2:
    if (ebx < memory<u32>(edi + 8)) goto at6364AC;
    enter(c, esp, 0xBF6713u, 0x6364ACu);  // LIBCRT_unmatched_00bf6713
at6364AC:
    if (memory<u32>(ebx + 0x18) != 0) goto at6364D1;
    if (ebx < memory<u32>(edi + 8)) goto at6364BC;
    enter(c, esp, 0xBF6713u, 0x6364BCu);  // LIBCRT_unmatched_00bf6713
at6364BC:
    ecx = memory<u32>(0xE198ACu);
    ecx = memory<u32>(ecx + 0x70);
    push(c, ebp);
    eax = ebx + 0x10;
    push(c, eax);
    enter(c, esp, 0x4FC070u, 0x6364CFu);  // IconAtlas_ApplyByName
    goto at6364ED;
at6364D1:
    if (ebx < memory<u32>(edi + 8)) goto at6364DB;
    enter(c, esp, 0xBF6713u, 0x6364DBu);  // LIBCRT_unmatched_00bf6713
at6364DB:
    edx = memory<u32>(ebx + 0x18);
    eax = memory<u32>(0xE198ACu);
    ecx = memory<u32>(eax + 0x70);
    push(c, ebp);
    push(c, edx);
    enter(c, esp, 0x4FB150u, 0x6364EDu);  // IconAtlas_ApplyById
at6364ED:
    push(c, 0xCF5270u);  // "award_title_Text"
    ecx = esp + 0x1D4;
    enter(c, esp, 0x41E870u, 0x6364FEu);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x1D4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x118u;
    enter(c, esp, 0xAA7E00u, 0x63651Au);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at63654C;
    ecx = memory<u32>(esp + 0x1D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636545u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63654Cu);  // SizedStoragePool_ReturnBlock
at63654C:
    if (ebx < memory<u32>(edi + 8)) goto at636556;
    enter(c, esp, 0xBF6713u, 0x636556u);  // LIBCRT_unmatched_00bf6713
at636556:
    push(c, 1);
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, 0xABAED0u, 0x636560u);  // GuiText_SetLocalisedSource
    push(c, 0xCF523Cu);  // "award_detail_Text"
    ecx = esp + 0x1E4;
    enter(c, esp, 0x41E870u, 0x636571u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1E4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x119u;
    enter(c, esp, 0xAA7E00u, 0x63658Du);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x1E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6365BF;
    ecx = memory<u32>(esp + 0x1E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6365B8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6365BFu);  // SizedStoragePool_ReturnBlock
at6365BF:
    eax = memory<u32>(esp + 0x30);
    if (ebx < memory<u32>(eax + 8)) goto at6365CD;
    enter(c, esp, 0xBF6713u, 0x6365CDu);  // LIBCRT_unmatched_00bf6713
at6365CD:
    push(c, 1);
    ecx = ebx + 8;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0xABAED0u, 0x6365DAu);  // GuiText_SetLocalisedSource
    ecx = ebp;
    enter(c, esp, 0xAA67F0u, 0x6365E1u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x6365EFu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA78F0u, 0x63660Cu);  // GuiWidget_SetLocalY
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x636617u);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0xAA7DC0u, 0x636626u);  // GuiWidget_SetLocalPositionAndBounds
    ecx = memory<u32>(esp + 0x38);
    enter(c, esp, 0xAA6740u, 0x63662Fu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636640u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x63664Eu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x63665Du);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636687;
    ecx = memory<u32>(esp + 0x38);
    enter(c, esp, 0xAA6740u, 0x636682u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at6366B2;
at636687:
    ecx = edi;
    enter(c, esp, 0xAA67F0u, 0x63668Eu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x63669Cu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x6366ABu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
at6366B2:
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCEBDD0u));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x6366C3u);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x970) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x974) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x970;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, 0x6366F0u);
    ecx = esi;
    enter(c, esp, 0xAA6740u, 0x6366F7u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    eax = memory<u32>(esp + 0x30);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    if (ebx < memory<u32>(eax + 8)) goto at63671C;
    enter(c, esp, 0xBF6713u, 0x63671Cu);  // LIBCRT_unmatched_00bf6713
at63671C:
    ebx += 0x1Cu;
    goto at6363E0;
at636724:
    ecx = memory<u32>(0xE188A8u);
    ecx += 0x650u;
    enter(c, esp, 0x6277C0u, 0x636735u);
    edi = memory<u32>(esp + 0x54);
at636739:
    esi = memory<u32>(esp + 0x24);
    if (s32(memory<u32>(esi + 0x1DC)) <= 0) goto at636BFE;
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x2C;
    enter(c, esp, 0x41E870u, 0x636758u);  // NativeString_Assign
    eax = memory<u32>(esi + 0x70);
    ebp = memory<u32>(eax);
    esi += 0x6Cu;
    ebx = esi;
    memory<u32>(esp + 0xE74) = 0x11Au;
    memory<u32>(esp + 0x98) = esi;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = ebx;
    esp = esp;
at636780:
    { const u32 result = u32(ebx); zero = result == 0; }
    ecx = memory<u32>(esi + 4);
    memory<u32>(esp + 0x6C) = ecx;
    if (zero) goto at63678F;
    if (ebx == esi) goto at636794;
at63678F:
    enter(c, esp, 0xBF6713u, 0x636794u);  // LIBCRT_unmatched_00bf6713
at636794:
    if (ebp == memory<u32>(esp + 0x6C)) goto at636BD4;
    if (ebx != 0) goto at6367A7;
    enter(c, esp, 0xBF6713u, 0x6367A7u);  // LIBCRT_unmatched_00bf6713
at6367A7:
    if (ebp != memory<u32>(ebx + 4)) goto at6367B1;
    enter(c, esp, 0xBF6713u, 0x6367B1u);  // LIBCRT_unmatched_00bf6713
at6367B1:
    esp -= 8;
    ebp += 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, ebp);
    enter(c, esp, 0x426060u, 0x6367C3u);  // NativeString_CopyConstruct
    edx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(edx + 0x21A0);
    enter(c, esp, 0x90C000u, 0x6367D4u);  // ScoreTable_IsBadgeEarned
    if (u8(eax) == 0) goto at636BBE;
    eax = memory<u32>(edi + 0x188);
    ecx = memory<u32>(edi + 0x18C);
    push(c, eax);
    enter(c, esp, 0xAAB4C0u, 0x6367EEu);  // GuiWidget_CloneSubtree
    push(c, 0xCF5284u);  // "award_Icon"
    ecx = esp + 0x1F4;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x636801u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x1F4;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Bu);
    enter(c, esp, 0xAA7E00u, 0x63681Au);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0x58) = eax;
    eax = memory<u32>(esp + 0x1F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Au);
    if (zero) goto at63684B;
    ecx = memory<u32>(esp + 0x1F0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636844u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63684Bu);  // SizedStoragePool_ReturnBlock
at63684B:
    edx = memory<u32>(esp + 0x34);
    if (edx != memory<u32>(ebx + 4)) goto at636859;
    enter(c, esp, 0xBF6713u, 0x636859u);  // LIBCRT_unmatched_00bf6713
at636859:
    ecx = memory<u32>(0xE19900u);
    push(c, ebp);
    ecx += 0x10u;
    enter(c, esp, 0x50FC30u, 0x636868u);  // AwardTable_FindRecord
    push(c, eax);
    ecx = esp + 0xE14;
    enter(c, esp, 0x50A210u, 0x636875u);  // AwardRecord_CopyConstruct
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xE78) = u8(0x1Cu);
    enter(c, esp, 0x41E870u, 0x63688Eu);  // NativeString_Assign
    eax = esp + 0x88;
    push(c, eax);
    ecx = esp + 0xE28;
    enter(c, esp, 0x449AF0u, 0x6368A2u);  // NativeString_NotEqualCaseInsensitive
    setLow(ebx, u8(eax));
    eax = memory<u32>(esp + 0x8C);
    if (eax == 0) goto at6368C9;
    ecx = memory<u32>(esp + 0x88);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6368C2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6368C9u);  // SizedStoragePool_ReturnBlock
at6368C9:
    if (u8(ebx) == 0) goto at63696C;
    ecx = esp + 0xE24;
    push(c, ecx);
    edx = esp + 0x984;
    push(c, edx);
    ecx = esp + 0x30;
    enter(c, esp, 0x4261A0u, 0x6368EAu);  // NativeString_Concat
    x0 = {};
    edi = memory<u32>(esp + 0x58);
    ecx = esp + 0xC1C;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0xC24) = x0.u[0];
    memory<u32>(esp + 0xC28) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    ecx = edi;
    memory<u8>(esp + 0xE80) = u8(0x1Du);
    memory<u32>(esp + 0xC30) = x0.u[0];
    memory<u32>(esp + 0xC34) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x636937u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x984);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at636964;
    ecx = memory<u32>(esp + 0x980);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63695Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636964u);  // SizedStoragePool_ReturnBlock
at636964:
    edx = memory<u32>(edi);
    push(c, 1);
    ecx = edi;
    goto at636974;
at63696C:
    ecx = memory<u32>(esp + 0x58);
    edx = memory<u32>(ecx);
    push(c, 0);
at636974:
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, 0x636979u);
    push(c, 0xCF5270u);  // "award_title_Text"
    ecx = esp + 0x204;
    enter(c, esp, 0x41E870u, 0x63698Au);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x204;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Eu);
    enter(c, esp, 0xAA7E00u, 0x6369A3u);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x204);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at6369D2;
    ecx = memory<u32>(esp + 0x200);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6369CBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6369D2u);  // SizedStoragePool_ReturnBlock
at6369D2:
    push(c, 1);
    edx = esp + 0xE14;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, 0xABAED0u, 0x6369E3u);  // GuiText_SetLocalisedSource
    push(c, 0xCF523Cu);  // "award_detail_Text"
    ecx = esp + 0x214;
    enter(c, esp, 0x41E870u, 0x6369F4u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x214;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Fu);
    enter(c, esp, 0xAA7E00u, 0x636A0Du);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x214);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at636A3C;
    ecx = memory<u32>(esp + 0x210);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636A35u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636A3Cu);  // SizedStoragePool_ReturnBlock
at636A3C:
    push(c, 1);
    ecx = esp + 0xE20;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0xABAED0u, 0x636A4Du);  // GuiText_SetLocalisedSource
    ecx = ebp;
    enter(c, esp, 0xAA67F0u, 0x636A54u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x636A65u);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA78F0u, 0x636A85u);  // GuiWidget_SetLocalY
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x636A90u);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0xAA7DC0u, 0x636A9Fu);  // GuiWidget_SetLocalPositionAndBounds
    ebx = memory<u32>(esp + 0x58);
    ecx = ebx;
    enter(c, esp, 0xAA6740u, 0x636AAAu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA0) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636ABBu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x636ACCu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636AE1u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xA8), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636B0C;
    ecx = ebx;
    enter(c, esp, 0xAA6740u, 0x636B07u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at636B43;
at636B0C:
    ecx = edi;
    enter(c, esp, 0xAA67F0u, 0x636B13u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x636B24u);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636B39u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xA8), fpu[0]);
at636B43:
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCEBDD0u));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x636B54u);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x990) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x994) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x990;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, 0x636B81u);
    ecx = esi;
    enter(c, esp, 0xAA6740u, 0x636B88u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    ecx = esp + 0xE10;
    memory<u8>(esp + 0xE74) = u8(0x1Au);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    enter(c, esp, 0x501FA0u, 0x636BB3u);  // AwardRecord_DestroyActualStorage
    edi = memory<u32>(esp + 0x54);
    esi = memory<u32>(esp + 0x98);
at636BBE:
    ecx = esp + 0x30;
    enter(c, esp, 0x4FBD20u, 0x636BC7u);  // STL_NativeStringIntTree_IncrementIterator
    ebx = memory<u32>(esp + 0x30);
    ebp = memory<u32>(esp + 0x34);
    goto at636780;
at636BD4:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636BFE;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x636BF7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636BFEu);  // SizedStoragePool_ReturnBlock
at636BFE:
    fpu.push(memory<float>(esp + 0xE4));
    ecx = memory<u32>(edi + 0x184);
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA6740u, 0x636C14u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x6C), fpu[0]);
    ecx = edi + 0x19C;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6834A0u, 0x636C38u);  // GuiScroller_SetScrollRange
at636C38:
    if (memory<u8>(edi + 0x258) == 0) goto at636C6E;
    eax = memory<u32>(edi + 0x23C);
    if (eax == 0) goto at636C6E;
    ecx = memory<u32>(edi + 0x240);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 4)); ecx = result; zero = result == 0; }
    if (zero) goto at636C6E;
    ecx = memory<u32>(edi + 0xD4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, 0);
    enter(c, esp, eax, 0x636C67u);
    ecx = edi;
    enter(c, esp, 0x62A970u, 0x636C6Eu);  // RewardsScreen_FillRankPage
at636C6E:
    ecx = 0;
    eax = 0;
at636C72:
    if (memory<u8>(eax + 0xE08C88) == 0) goto at636C7E;
    ecx += 1;
at636C7E:
    eax += 1;
    if (s32(eax) < 6) goto at636C72;
    setLow(ecx, (s32(ecx) > 1) ? 1 : 0);
    memory<u8>(edi + 0x1D) = u8(u8(ecx));
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x224;
    enter(c, esp, 0x41E870u, 0x636CA0u);  // NativeString_Assign
    edx = esp + 0x220;
    push(c, edx);
    push(c, 0);
    edx = 0;
    ecx = 0;
    memory<u32>(esp + 0xE7C) = 0x120u;
    enter(c, esp, 0x518D60u, 0x636CBEu);  // FrontEndFrame_Select
    eax = memory<u32>(esp + 0x224);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at636CED;
    ecx = memory<u32>(esp + 0x220);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636CE6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636CEDu);  // SizedStoragePool_ReturnBlock
at636CED:
    push(c, 0);
    ecx = edi;
    enter(c, esp, 0x622E30u, 0x636CF6u);  // RewardsScreen_StepPage
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x234;
    enter(c, esp, 0x41E870u, 0x636D07u);  // NativeString_Assign
    ecx = memory<u32>(0xE1930Cu);
    eax = esp + 0x230;
    push(c, eax);
    memory<u32>(esp + 0xE78) = 0x121u;
    enter(c, esp, 0x54A0C0u, 0x636D25u);  // MainMenuCommandBar_SetHelpLine
    eax = memory<u32>(esp + 0x234);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at636D51;
    ecx = memory<u32>(esp + 0x230);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636D4Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636D51u);  // SizedStoragePool_ReturnBlock
at636D51:
    ecx = 0;
    setLow(ecx, (memory<u8>(edi + 0x18) == u8(ecx)) ? 1 : 0);
    ecx = ecx * 4 - 1;
    memory<u32>(edi + 0x38) = ecx;
    ecx = memory<u32>(esp + 0xE6C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 633251
// to be polished: plain form, because: plain form asked for
void enter_633251(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633258u);  // SizedStoragePool_ReturnBlock
    push(c, 0xCF531Cu);  // "kills_Text"
    ecx = esp + 0x268;
    enter(c, esp, 0x41E870u, 0x633269u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x268;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xBBu;
    enter(c, esp, 0xAA7E00u, 0x633285u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x633290u);
    eax = memory<u32>(esp + 0x268);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6332BC;
    ecx = memory<u32>(esp + 0x264);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6332B5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6332BCu);  // SizedStoragePool_ReturnBlock
at6332BC:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x278;
    enter(c, esp, 0x41E870u, 0x6332CDu);  // NativeString_Assign
    ecx = esp + 0x7BC;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x27C;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBCu;
    enter(c, esp, 0xAA7E00u, 0x6332F1u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x6332F8u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x278);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633324;
    ecx = memory<u32>(esp + 0x274);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63331Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633324u);  // SizedStoragePool_ReturnBlock
at633324:
    push(c, 0xCF5484u);  // "vline2_FrameBox"
    ecx = esp + 0x288;
    enter(c, esp, 0x41E870u, 0x633335u);  // NativeString_Assign
    eax = esp + 0x7D0;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x28C;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBDu;
    enter(c, esp, 0xAA7E00u, 0x633359u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x633360u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x288);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63338C;
    ecx = memory<u32>(esp + 0x284);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633385u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63338Cu);  // SizedStoragePool_ReturnBlock
at63338C:
    push(c, 0xCF5474u);  // "vline3_FrameBox"
    ecx = esp + 0x298;
    enter(c, esp, 0x41E870u, 0x63339Du);  // NativeString_Assign
    edx = esp + 0x7E4;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x29C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBEu;
    enter(c, esp, 0xAA7E00u, 0x6333C1u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x6333C8u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x298);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6333F4;
    ecx = memory<u32>(esp + 0x294);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6333EDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6333F4u);  // SizedStoragePool_ReturnBlock
at6333F4:
    push(c, 0xCF5464u);  // "vline4_FrameBox"
    ecx = esp + 0x2A8;
    enter(c, esp, 0x41E870u, 0x633405u);  // NativeString_Assign
    ecx = esp + 0x7F8;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x2AC;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBFu;
    enter(c, esp, 0xAA7E00u, 0x633429u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x633430u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2A8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63345C;
    ecx = memory<u32>(esp + 0x2A4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633455u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63345Cu);  // SizedStoragePool_ReturnBlock
at63345C:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x2B8;
    enter(c, esp, 0x41E870u, 0x63346Du);  // NativeString_Assign
    eax = esp + 0x80C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x2BC;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xC0u;
    enter(c, esp, 0xAA7E00u, 0x633491u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x633498u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2B8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6334C4;
    ecx = memory<u32>(esp + 0x2B4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6334BDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6334C4u);  // SizedStoragePool_ReturnBlock
at6334C4:
    push(c, 0xCF54B8u);  // "separator_line_FrameBox"
    ecx = esp + 0x2C8;
    enter(c, esp, 0x41E870u, 0x6334D5u);  // NativeString_Assign
    edx = esp + 0x740;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x2CC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xC1u;
    enter(c, esp, 0xAA7E00u, 0x6334F9u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA7DC0u, 0x633500u);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2C8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63352C;
    ecx = memory<u32>(esp + 0x2C4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633525u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63352Cu);  // SizedStoragePool_ReturnBlock
at63352C:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x633537u);
    fpu.push(memory<float>(esp + 0xB8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x138));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    eax = memory<u32>(ebp + 0xD4);
    if (eax == 0) goto at633CFB;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x110);
    enter(c, esp, 0xAAB4C0u, 0x633571u);  // GuiWidget_CloneSubtree
    esi = eax;
    push(c, 0xCF5304u);  // "FE.scoring_remaining"
    ecx = esp + 0x2E8;
    memory<u32>(esp + 0x3C) = esi;
    enter(c, esp, 0x41E870u, 0x633588u);  // NativeString_Assign
    ebx = 0xC2u;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x2D8;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x6335A5u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x2EC;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x2E4;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xC3u);
    enter(c, esp, 0xAA7E00u, 0x6335D2u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x6335D9u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x2D8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633605;
    ecx = memory<u32>(esp + 0x2D4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6335FEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633605u);  // SizedStoragePool_ReturnBlock
at633605:
    ecx = memory<u32>(esp + 0x2E8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633635;
    eax = memory<u32>(esp + 0x2E4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63362Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633635u);  // SizedStoragePool_ReturnBlock
at633635:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    esi = memory<u32>(esp + 0x38);
    memory<u32>(esp + 0xB08) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xB08;
    memory<u32>(esp + 0xB0C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xB14) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x63367Bu);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x633686u);
    ebx = memory<u32>(esp + 0x24);
    eax = memory<u32>(ebx + 0xD0);
    ebp = memory<u32>(eax);
    ebx += 0xCCu;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = ebx;
at6336A0:
    eax = memory<u32>(esp + 0x24);
    edi = memory<u32>(eax + 0xD0);
    eax += 0xCCu;
    if (ebx == 0) goto at6336B7;
    if (ebx == eax) goto at6336BC;
at6336B7:
    enter(c, esp, 0xBF6713u, 0x6336BCu);  // LIBCRT_unmatched_00bf6713
at6336BC:
    if (ebp == edi) goto at633BE5;
    if (ebx != 0) goto at6336CD;
    enter(c, esp, 0xBF6713u, 0x6336CDu);  // LIBCRT_unmatched_00bf6713
at6336CD:
    if (ebp != memory<u32>(ebx + 4)) goto at6336D7;
    enter(c, esp, 0xBF6713u, 0x6336D7u);  // LIBCRT_unmatched_00bf6713
at6336D7:
    if (memory<u32>(ebp + 0xC) != 0) goto at633BCB;
    if (ebp != memory<u32>(ebx + 4)) goto at6336EB;
    enter(c, esp, 0xBF6713u, 0x6336EBu);  // LIBCRT_unmatched_00bf6713
at6336EB:
    eax = memory<u32>(ebp + 0x14);
    esi = memory<u32>(eax);
    edi = ebp + 0x10;
    memory<u32>(esp + 0x18) = esi;
    memory<u32>(esp + 0x14) = edi;
    goto at633700;
at633700:
    if (ebp != memory<u32>(ebx + 4)) goto at63370A;
    enter(c, esp, 0xBF6713u, 0x63370Au);  // LIBCRT_unmatched_00bf6713
at63370A:
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(ebp + 0x14);
    eax = ebp + 0x10;
    if (zero) goto at633718;
    if (edi == eax) goto at63371D;
at633718:
    enter(c, esp, 0xBF6713u, 0x63371Du);  // LIBCRT_unmatched_00bf6713
at63371D:
    if (esi == ebx) goto at633BCB;
    if (edi != 0) goto at63372E;
    enter(c, esp, 0xBF6713u, 0x63372Eu);  // LIBCRT_unmatched_00bf6713
at63372E:
    if (esi != memory<u32>(edi + 4)) goto at633742;
    enter(c, esp, 0xBF6713u, 0x633738u);  // LIBCRT_unmatched_00bf6713
    if (esi != memory<u32>(edi + 4)) goto at633742;
    enter(c, esp, 0xBF6713u, 0x633742u);  // LIBCRT_unmatched_00bf6713
at633742:
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(ecx + 8);
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x910500u, 0x63375Fu);  // ScoreTable_RemainingUnitPoints
    edi = eax;
    eax = memory<u32>(esp + 0x54);
    edi *= memory<u32>(esi + 0x10);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x63377Bu);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x2F8;
    ebp = eax;
    enter(c, esp, 0x41E870u, 0x63378Eu);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x2F8;
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC4u;
    enter(c, esp, 0xAA7E00u, 0x6337AAu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x6337B5u);
    eax = memory<u32>(esp + 0x2F8);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6337E4;
    ecx = memory<u32>(esp + 0x2F4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6337DDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6337E4u);  // SizedStoragePool_ReturnBlock
at6337E4:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x308;
    enter(c, esp, 0x41E870u, 0x6337F5u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x308;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC5u;
    enter(c, esp, 0xAA7E00u, 0x633811u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x63381Cu);
    eax = memory<u32>(esp + 0x308);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633848;
    ecx = memory<u32>(esp + 0x304);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633841u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633848u);  // SizedStoragePool_ReturnBlock
at633848:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x318;
    enter(c, esp, 0x41E870u, 0x633859u);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x93C;
    memory<u32>(esp + 0xE78) = 0xC6u;
    enter(c, esp, 0x4260B0u, 0x633871u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x320;
    push(c, ecx);
    ecx = ebp;
    memory<u8>(esp + 0xE84) = u8(0xC7u);
    enter(c, esp, 0xAA7E00u, 0x63388Du);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x633894u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x93C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xC6u);
    if (zero) goto at6338C1;
    ecx = memory<u32>(esp + 0x938);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6338BAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6338C1u);  // SizedStoragePool_ReturnBlock
at6338C1:
    ecx = memory<u32>(esp + 0x318);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6338ED;
    eax = memory<u32>(esp + 0x314);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6338E6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6338EDu);  // SizedStoragePool_ReturnBlock
at6338ED:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x328;
    enter(c, esp, 0x41E870u, 0x6338FEu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x328;
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC8u;
    enter(c, esp, 0xAA7E00u, 0x63391Au);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63392Bu);
    eax = memory<u32>(esp + 0x328);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633957;
    ecx = memory<u32>(esp + 0x324);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633950u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633957u);  // SizedStoragePool_ReturnBlock
at633957:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x338;
    enter(c, esp, 0x41E870u, 0x633968u);  // NativeString_Assign
    push(c, 0xCE584Cu);
    ecx = esp + 0xA7C;
    memory<u32>(esp + 0xE78) = 0xC9u;
    enter(c, esp, 0x41E870u, 0x633984u);  // NativeString_Assign
    ebx = eax;
    push(c, 0xCF52FCu);  // "|. (x"
    ecx = esp + 0x95C;
    memory<u8>(esp + 0xE78) = u8(0xCAu);
    enter(c, esp, 0x41E870u, 0x63399Fu);  // NativeString_Assign
    edi = eax;
    eax = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCBu);
    if (!zero) goto at6339B7;
    enter(c, esp, 0xBF6713u, 0x6339B7u);  // LIBCRT_unmatched_00bf6713
at6339B7:
    eax = memory<u32>(esi + 0xC);
    eax = memory<u32>(eax * 4 + 0xE0B5E0);
    push(c, edi);
    edx = eax;
    ecx = esp + 0x9FC;
    enter(c, esp, 0x43C130u, 0x6339D0u);  // NativeString_ConstructPrefixedHeader
    edi = eax;
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = memory<u32>(ecx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCCu);
    if (!zero) goto at6339E8;
    enter(c, esp, 0xBF6713u, 0x6339E8u);  // LIBCRT_unmatched_00bf6713
at6339E8:
    edx = memory<u32>(esi + 0x10);
    push(c, edx);
    eax = esp + 0x94C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x4263B0u, 0x6339FBu);  // NativeString_ConcatInt
    push(c, ebx);
    ecx = esp + 0xA4C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xCDu);
    enter(c, esp, 0x4261A0u, 0x633A13u);  // NativeString_Concat
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    edx = esp + 0x344;
    push(c, edx);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0xCEu);
    enter(c, esp, 0xAA7E00u, 0x633A39u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x633A40u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA4C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCDu);
    if (zero) goto at633A6D;
    ecx = memory<u32>(esp + 0xA48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633A66u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633A6Du);  // SizedStoragePool_ReturnBlock
at633A6D:
    ecx = memory<u32>(esp + 0x94C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCCu);
    if (zero) goto at633A9A;
    eax = memory<u32>(esp + 0x948);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633A93u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633A9Au);  // SizedStoragePool_ReturnBlock
at633A9A:
    ecx = memory<u32>(esp + 0x9FC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCBu);
    if (zero) goto at633AC7;
    eax = memory<u32>(esp + 0x9F8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633AC0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633AC7u);  // SizedStoragePool_ReturnBlock
at633AC7:
    ecx = memory<u32>(esp + 0x95C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCAu);
    if (zero) goto at633AF4;
    eax = memory<u32>(esp + 0x958);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633AEDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633AF4u);  // SizedStoragePool_ReturnBlock
at633AF4:
    ecx = memory<u32>(esp + 0xA7C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xC9u);
    if (zero) goto at633B21;
    eax = memory<u32>(esp + 0xA78);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633B1Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633B21u);  // SizedStoragePool_ReturnBlock
at633B21:
    ecx = memory<u32>(esp + 0x338);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633B51;
    eax = memory<u32>(esp + 0x334);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633B4Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633B51u);  // SizedStoragePool_ReturnBlock
at633B51:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB20) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB20;
    memory<u32>(esp + 0xB24) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xB2C) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x633B93u);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, eax, 0x633B9Fu);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    ecx = esp + 0x14;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, 0x57F4A0u, 0x633BB6u);
    esi = memory<u32>(esp + 0x18);
    ebp = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x14);
    ebx = memory<u32>(esp + 0x30);
    goto at633700;
at633BCB:
    ecx = esp + 0x30;
    enter(c, esp, 0x57F430u, 0x633BD4u);
    ebp = memory<u32>(esp + 0x34);
    ebx = memory<u32>(esp + 0x30);
    esi = memory<u32>(esp + 0x38);
    goto at6336A0;
at633BE5:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    ecx = esp + 0x348;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x633C04u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x348;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xCFu;
    enter(c, esp, 0xAA7E00u, 0x633C20u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x633C31u);
    eax = memory<u32>(esp + 0x348);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633C60;
    ecx = memory<u32>(esp + 0x344);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633C59u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633C60u);  // SizedStoragePool_ReturnBlock
at633C60:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x358;
    enter(c, esp, 0x41E870u, 0x633C71u);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB38;
    push(c, eax);
    memory<u32>(esp + 0xB3C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x35C;
    memory<u32>(esp + 0xB44) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xD0u;
    memory<u32>(esp + 0xB4C) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x633CC8u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x633CCFu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x358);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633CFB;
    ecx = memory<u32>(esp + 0x354);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633CF4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633CFBu);  // SizedStoragePool_ReturnBlock
at633CFB:
    edi = memory<u32>(esp + 0x24);
    if (memory<u32>(edi + 0xE0) == 0) goto at63457B;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x110);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x633D22u);  // GuiWidget_CloneSubtree
    esi = eax;
    push(c, 0xCF52E8u);  // "FE.scoring_suicide"
    ecx = esp + 0x378;
    memory<u32>(esp + 0x18) = esi;
    enter(c, esp, 0x41E870u, 0x633D39u);  // NativeString_Assign
    ebx = 0xD1u;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x368;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x633D56u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x37C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x374;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xD2u);
    enter(c, esp, 0xAA7E00u, 0x633D83u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x633D8Au);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x368);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633DB6;
    ecx = memory<u32>(esp + 0x364);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633DAFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633DB6u);  // SizedStoragePool_ReturnBlock
at633DB6:
    ecx = memory<u32>(esp + 0x378);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633DE6;
    eax = memory<u32>(esp + 0x374);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x633DDFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633DE6u);  // SizedStoragePool_ReturnBlock
at633DE6:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB50) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xB50;
    memory<u32>(esp + 0xB54) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xB5C) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x633E28u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x633E33u);
    eax = memory<u32>(edi + 0xDC);
    ebp = memory<u32>(eax);
    edi += 0xD8u;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = edi;
    esp = esp;
at633E50:
    eax = memory<u32>(esp + 0x24);
    ebx = memory<u32>(eax + 0xDC);
    eax += 0xD8u;
    if (edi == 0) goto at633E67;
    if (edi == eax) goto at633E6C;
at633E67:
    enter(c, esp, 0xBF6713u, 0x633E6Cu);  // LIBCRT_unmatched_00bf6713
at633E6C:
    if (ebp == ebx) goto at634465;
    if (edi != 0) goto at633E7D;
    enter(c, esp, 0xBF6713u, 0x633E7Du);  // LIBCRT_unmatched_00bf6713
at633E7D:
    if (ebp != memory<u32>(edi + 4)) goto at633E91;
    enter(c, esp, 0xBF6713u, 0x633E87u);  // LIBCRT_unmatched_00bf6713
    if (ebp != memory<u32>(edi + 4)) goto at633E91;
    enter(c, esp, 0xBF6713u, 0x633E91u);  // LIBCRT_unmatched_00bf6713
at633E91:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(ebp + 0xC);
    push(c, ecx);
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x910570u, 0x633EB3u);  // ScoreTable_SuicidePoints
    edi = eax;
    eax = memory<u32>(esp + 0x54);
    edi *= memory<u32>(ebp + 0x10);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x633ECFu);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x388;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x633EE2u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x388;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD3u;
    enter(c, esp, 0xAA7E00u, 0x633EFEu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x633F09u);
    eax = memory<u32>(esp + 0x388);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633F38;
    ecx = memory<u32>(esp + 0x384);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633F31u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633F38u);  // SizedStoragePool_ReturnBlock
at633F38:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x398;
    enter(c, esp, 0x41E870u, 0x633F49u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x398;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD4u;
    enter(c, esp, 0xAA7E00u, 0x633F65u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x633F70u);
    eax = memory<u32>(esp + 0x398);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633F9C;
    ecx = memory<u32>(esp + 0x394);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x633F95u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x633F9Cu);  // SizedStoragePool_ReturnBlock
at633F9C:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x3A8;
    enter(c, esp, 0x41E870u, 0x633FADu);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x96C;
    memory<u32>(esp + 0xE78) = 0xD5u;
    enter(c, esp, 0x4260B0u, 0x633FC5u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x3B0;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xD6u);
    enter(c, esp, 0xAA7E00u, 0x633FE1u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x633FE8u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x96C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xD5u);
    if (zero) goto at634015;
    ecx = memory<u32>(esp + 0x968);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63400Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634015u);  // SizedStoragePool_ReturnBlock
at634015:
    ecx = memory<u32>(esp + 0x3A8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634041;
    eax = memory<u32>(esp + 0x3A4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63403Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634041u);  // SizedStoragePool_ReturnBlock
at634041:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD0C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD10) = x0.u[0];
    memory<u32>(esp + 0xD14) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x3B8;
    memory<u32>(esp + 0xD1C) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x63408Eu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x3B8;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD7u;
    enter(c, esp, 0xAA7E00u, 0x6340AAu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xD0C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6340BBu);
    eax = memory<u32>(esp + 0x3B8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6340E7;
    ecx = memory<u32>(esp + 0x3B4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6340E0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6340E7u);  // SizedStoragePool_ReturnBlock
at6340E7:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x3C8;
    enter(c, esp, 0x41E870u, 0x6340F8u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3C8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD8u;
    enter(c, esp, 0xAA7E00u, 0x634114u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x634125u);
    eax = memory<u32>(esp + 0x3C8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634151;
    ecx = memory<u32>(esp + 0x3C4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63414Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634151u);  // SizedStoragePool_ReturnBlock
at634151:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x3D8;
    enter(c, esp, 0x41E870u, 0x634162u);  // NativeString_Assign
    push(c, 0xCE584Cu);
    ecx = esp + 0xA1C;
    memory<u32>(esp + 0xE78) = 0xD9u;
    enter(c, esp, 0x41E870u, 0x63417Eu);  // NativeString_Assign
    ebx = eax;
    push(c, 0xCF52FCu);  // "|. (x"
    ecx = esp + 0x98C;
    memory<u8>(esp + 0xE78) = u8(0xDAu);
    enter(c, esp, 0x41E870u, 0x634199u);  // NativeString_Assign
    edi = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDBu);
    if (!zero) goto at6341B1;
    enter(c, esp, 0xBF6713u, 0x6341B1u);  // LIBCRT_unmatched_00bf6713
at6341B1:
    eax = memory<u32>(ebp + 0xC);
    eax = memory<u32>(eax * 4 + 0xE0B5E0);
    push(c, edi);
    edx = eax;
    ecx = esp + 0xA5C;
    enter(c, esp, 0x43C130u, 0x6341CAu);  // NativeString_ConstructPrefixedHeader
    edi = eax;
    ecx = memory<u32>(esp + 0x30);
    { const u32 left = ebp, right = memory<u32>(ecx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDCu);
    if (!zero) goto at6341E2;
    enter(c, esp, 0xBF6713u, 0x6341E2u);  // LIBCRT_unmatched_00bf6713
at6341E2:
    edx = memory<u32>(ebp + 0x10);
    push(c, edx);
    eax = esp + 0x97C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x4263B0u, 0x6341F5u);  // NativeString_ConcatInt
    push(c, ebx);
    ecx = esp + 0xA0C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xDDu);
    enter(c, esp, 0x4261A0u, 0x63420Du);  // NativeString_Concat
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    edx = esp + 0x3E4;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xDEu);
    enter(c, esp, 0xAA7E00u, 0x634233u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x63423Au);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA0C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDDu);
    if (zero) goto at634267;
    ecx = memory<u32>(esp + 0xA08);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634260u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634267u);  // SizedStoragePool_ReturnBlock
at634267:
    ecx = memory<u32>(esp + 0x97C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDCu);
    if (zero) goto at634294;
    eax = memory<u32>(esp + 0x978);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63428Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634294u);  // SizedStoragePool_ReturnBlock
at634294:
    ecx = memory<u32>(esp + 0xA5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDBu);
    if (zero) goto at6342C1;
    eax = memory<u32>(esp + 0xA58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6342BAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6342C1u);  // SizedStoragePool_ReturnBlock
at6342C1:
    ecx = memory<u32>(esp + 0x98C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDAu);
    if (zero) goto at6342EE;
    eax = memory<u32>(esp + 0x988);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6342E7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6342EEu);  // SizedStoragePool_ReturnBlock
at6342EE:
    ecx = memory<u32>(esp + 0xA1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xD9u);
    if (zero) goto at63431B;
    eax = memory<u32>(esp + 0xA18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634314u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63431Bu);  // SizedStoragePool_ReturnBlock
at63431B:
    ecx = memory<u32>(esp + 0x3D8);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63434A;
    eax = memory<u32>(esp + 0x3D4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634343u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63434Au);  // SizedStoragePool_ReturnBlock
at63434A:
    { const u32 bits = memory<u32>(0xCE3E18u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC3C) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC40) = x0.u[0];
    memory<u32>(esp + 0xC44) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x3E8;
    memory<u32>(esp + 0xC4C) = x0.u[0];
    enter(c, esp, 0x41E870u, 0x634397u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3E8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xDFu;
    enter(c, esp, 0xAA7E00u, 0x6343B3u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6343C4u);
    eax = memory<u32>(esp + 0x3E8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6343F0;
    ecx = memory<u32>(esp + 0x3E4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6343E9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6343F0u);  // SizedStoragePool_ReturnBlock
at6343F0:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB68) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB68;
    memory<u32>(esp + 0xB6C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xB74) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x634432u);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x63443Du);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    ecx = esp + 0x30;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, 0x57F4A0u, 0x634454u);
    ebp = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x30);
    esi = memory<u32>(esp + 0x14);
    goto at633E50;
at634465:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    ecx = esp + 0x3F8;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x634484u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x3F8;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE0u;
    enter(c, esp, 0xAA7E00u, 0x6344A0u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6344B1u);
    eax = memory<u32>(esp + 0x3F8);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6344E0;
    ecx = memory<u32>(esp + 0x3F4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6344D9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6344E0u);  // SizedStoragePool_ReturnBlock
at6344E0:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x408;
    enter(c, esp, 0x41E870u, 0x6344F1u);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xACC;
    push(c, eax);
    memory<u32>(esp + 0xAD0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x40C;
    memory<u32>(esp + 0xAD8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xE1u;
    memory<u32>(esp + 0xAE0) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x634548u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x63454Fu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x408);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63457B;
    ecx = memory<u32>(esp + 0x404);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634574u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63457Bu);  // SizedStoragePool_ReturnBlock
at63457B:
    edi = memory<u32>(esp + 0x24);
    { const u32 bits = memory<u32>(edi + 0x14); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(0xD7A218u))) goto at634B98;
    esi = memory<u32>(esp + 0x54);
    edx = memory<u32>(esi + 0x118);
    ecx = memory<u32>(esi + 0x110);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x6345A7u);  // GuiWidget_CloneSubtree
    push(c, 0xCF52D4u);  // "FE.scoring_mapusage"
    ecx = esp + 0x428;
    ebp = eax;
    enter(c, esp, 0x41E870u, 0x6345BAu);  // NativeString_Assign
    ebx = 0xE2u;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x418;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x6345D7u);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x42C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x424;
    push(c, ecx);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0xE3u);
    enter(c, esp, 0xAA7E00u, 0x634604u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x63460Bu);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x418);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634637;
    ecx = memory<u32>(esp + 0x414);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634630u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634637u);  // SizedStoragePool_ReturnBlock
at634637:
    ecx = memory<u32>(esp + 0x428);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634666;
    eax = memory<u32>(esp + 0x424);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63465Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634666u);  // SizedStoragePool_ReturnBlock
at634666:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAB4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xAB4;
    memory<u32>(esp + 0xAB8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xAC0) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x6346A8u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, 0x6346B4u);
    fpu.push(memory<float>(edi + 0x14));
    eax = memory<u32>(0xE188A8u);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x9064D0u, 0x6346CBu);  // ScoreTable_MapUsagePoints
    ecx = memory<u32>(esi + 0x118);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x114);
    edi = eax;
    enter(c, esp, 0xAAB4C0u, 0x6346DFu);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x438;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x6346F2u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x438;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE4u;
    enter(c, esp, 0xAA7E00u, 0x63470Eu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x634719u);
    eax = memory<u32>(esp + 0x438);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634745;
    ecx = memory<u32>(esp + 0x434);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63473Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634745u);  // SizedStoragePool_ReturnBlock
at634745:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x448;
    enter(c, esp, 0x41E870u, 0x634756u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x448;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE5u;
    enter(c, esp, 0xAA7E00u, 0x634772u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x63477Du);
    eax = memory<u32>(esp + 0x448);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6347A9;
    ecx = memory<u32>(esp + 0x444);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6347A2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6347A9u);  // SizedStoragePool_ReturnBlock
at6347A9:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x458;
    enter(c, esp, 0x41E870u, 0x6347BAu);  // NativeString_Assign
    ebx = 0xE6u;
    push(c, edi);
    ecx = esp + 0x99C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x4260B0u, 0x6347D3u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x460;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xE7u);
    enter(c, esp, 0xAA7E00u, 0x6347EFu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x6347F6u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x99C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634822;
    ecx = memory<u32>(esp + 0x998);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63481Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634822u);  // SizedStoragePool_ReturnBlock
at634822:
    ecx = memory<u32>(esp + 0x458);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634851;
    eax = memory<u32>(esp + 0x454);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x63484Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634851u);  // SizedStoragePool_ReturnBlock
at634851:
    edx = memory<u32>(esp + 0x24);
    ecx = truncated(memory<float>(edx + 0x14));
    if (s32(ecx) < 3600) goto at6348A6;
    eax = 0x91A2B3C5u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 11);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
    eax = edi;
    eax = eax * 0xE10u;
    ecx -= eax;
    eax = ecx;
    edx = u32(s32(eax) >> 31);
    ecx = 0x3Cu;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    push(c, edx);
    push(c, eax);
    push(c, edi);
    edx = esp + 0xD28;
    push(c, 0xCF52C4u);  // "%d:%02d:%02d"
    push(c, edx);
    enter(c, esp, 0xBF7A6Au, 0x63489Eu);  // _sprintf
    esp += 0x14u;
    edi |= 0xFFFFFFFFu;
    goto at634903;
at6348A6:
    if (s32(ecx) < 60) goto at6348E4;
    eax = 0x88888889u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = eax;
    edx = edx << 4;
    edx -= eax;
    edx += edx;
    edx += edx;
    ecx -= edx;
    push(c, ecx);
    push(c, eax);
    eax = esp + 0xD24;
    push(c, 0xCF52BCu);  // "%d:%02d"
    push(c, eax);
    enter(c, esp, 0xBF7A6Au, 0x6348DFu);  // _sprintf
    esp += 0x10u;
    goto at634903;
at6348E4:
    if (s32(ecx) > 0) goto at6348ED;
    ecx = 1;
at6348ED:
    push(c, ecx);
    ecx = esp + 0xD20;
    push(c, 0xCE3A34u);
    push(c, ecx);
    enter(c, esp, 0xBF7A6Au, 0x634900u);  // _sprintf
    esp += 0xCu;
at634903:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x468;
    enter(c, esp, 0x41E870u, 0x634914u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x468;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE8u;
    enter(c, esp, 0xAA7E00u, 0x634930u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x634941u);
    eax = memory<u32>(esp + 0x468);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63496D;
    ecx = memory<u32>(esp + 0x464);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634966u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63496Du);  // SizedStoragePool_ReturnBlock
at63496D:
    eax = esp + 0xD1C;
    push(c, eax);
    ecx = esp + 0x488;
    enter(c, esp, 0x41E870u, 0x634981u);  // NativeString_Assign
    ebx = 0xE9u;
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x478;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x63499Eu);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x48C;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x484;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xEAu);
    enter(c, esp, 0xAA7E00u, 0x6349CBu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x6349D2u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x478);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6349FE;
    ecx = memory<u32>(esp + 0x474);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6349F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6349FEu);  // SizedStoragePool_ReturnBlock
at6349FE:
    ecx = memory<u32>(esp + 0x488);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634A2A;
    eax = memory<u32>(esp + 0x484);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634A23u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634A2Au);  // SizedStoragePool_ReturnBlock
at634A2A:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAC0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAC0;
    memory<u32>(esp + 0xAC4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xACC) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x634A6Cu);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x634A77u);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x498;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x634AA4u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x498;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xEBu;
    enter(c, esp, 0xAA7E00u, 0x634AC0u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x634AD1u);
    eax = memory<u32>(esp + 0x498);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634AFD;
    ecx = memory<u32>(esp + 0x494);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634AF6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634AFDu);  // SizedStoragePool_ReturnBlock
at634AFD:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x4A8;
    enter(c, esp, 0x41E870u, 0x634B0Eu);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB98;
    push(c, eax);
    memory<u32>(esp + 0xB9C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x4AC;
    memory<u32>(esp + 0xBA4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE80) = 0xECu;
    memory<u32>(esp + 0xBAC) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x634B65u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x634B6Cu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x4A8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634B98;
    ecx = memory<u32>(esp + 0x4A4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634B91u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634B98u);  // SizedStoragePool_ReturnBlock
at634B98:
    edx = memory<u32>(esp + 0x24);
    if (s32(memory<u32>(edx + 0x1DC)) <= 0) goto at6350F4;
    esi = memory<u32>(esp + 0x54);
    eax = memory<u32>(esi + 0x118);
    ecx = memory<u32>(esi + 0x110);
    push(c, eax);
    enter(c, esp, 0xAAB4C0u, 0x634BBFu);  // GuiWidget_CloneSubtree
    push(c, 0xCF52A8u);  // "FE.scoring_badge"
    ecx = esp + 0x4C4;
    edi = eax;
    enter(c, esp, 0x41E870u, 0x634BD2u);  // NativeString_Assign
    ebx = 0xEDu;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x144;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x634BEFu);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x4C8;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x150;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0xEEu);
    enter(c, esp, 0xAA7E00u, 0x634C1Cu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x634C23u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x144);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634C4F;
    ecx = memory<u32>(esp + 0x140);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634C48u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634C4Fu);  // SizedStoragePool_ReturnBlock
at634C4F:
    ecx = memory<u32>(esp + 0x4C4);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634C7E;
    eax = memory<u32>(esp + 0x4C0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634C77u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634C7Eu);  // SizedStoragePool_ReturnBlock
at634C7E:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBB0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBB0;
    memory<u32>(esp + 0xBB4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xBBC) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x634CC0u);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, 0x634CCBu);
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(esi + 0x118);
    ebp = memory<u32>(ecx + 0x1DC);
    ecx = memory<u32>(esi + 0x114);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x634CE7u);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x4D4;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x634CFAu);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4D4;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xEFu;
    enter(c, esp, 0xAA7E00u, 0x634D16u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x634D21u);
    eax = memory<u32>(esp + 0x4D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634D4D;
    ecx = memory<u32>(esp + 0x4D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634D46u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634D4Du);  // SizedStoragePool_ReturnBlock
at634D4D:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x4E4;
    enter(c, esp, 0x41E870u, 0x634D5Eu);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x4E4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xF0u;
    enter(c, esp, 0xAA7E00u, 0x634D7Au);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x634D85u);
    eax = memory<u32>(esp + 0x4E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634DB1;
    ecx = memory<u32>(esp + 0x4E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634DAAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634DB1u);  // SizedStoragePool_ReturnBlock
at634DB1:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x4F4;
    enter(c, esp, 0x41E870u, 0x634DC2u);  // NativeString_Assign
    ebx = 0xF1u;
    push(c, ebp);
    ecx = esp + 0xA9C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x4260B0u, 0x634DDBu);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x4FC;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xF2u);
    enter(c, esp, 0xAA7E00u, 0x634DF7u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x634DFEu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA9C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634E2A;
    ecx = memory<u32>(esp + 0xA98);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634E23u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634E2Au);  // SizedStoragePool_ReturnBlock
at634E2A:
    ecx = memory<u32>(esp + 0x4F4);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634E59;
    eax = memory<u32>(esp + 0x4F0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634E52u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634E59u);  // SizedStoragePool_ReturnBlock
at634E59:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x504;
    enter(c, esp, 0x41E870u, 0x634E6Au);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x504;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xF3u;
    enter(c, esp, 0xAA7E00u, 0x634E86u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x634E97u);
    eax = memory<u32>(esp + 0x504);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634EC3;
    ecx = memory<u32>(esp + 0x500);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634EBCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634EC3u);  // SizedStoragePool_ReturnBlock
at634EC3:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x514;
    enter(c, esp, 0x41E870u, 0x634ED4u);  // NativeString_Assign
    eax = 0x51EB851Fu;
    { const int64_t product = int64_t(s32(eax)) * s32(ebp); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    ebx = 0xF4u;
    push(c, eax);
    ecx = esp + 0x9AC;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x4260B0u, 0x634EFEu);  // NativeString_FromInt
    fpu.push(memory<float>(0xD7A260u));
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x520;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xF5u);
    enter(c, esp, 0xAA7E00u, 0x634F24u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x634F2Bu);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x9AC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634F57;
    ecx = memory<u32>(esp + 0x9A8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x634F50u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634F57u);  // SizedStoragePool_ReturnBlock
at634F57:
    ecx = memory<u32>(esp + 0x514);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634F86;
    eax = memory<u32>(esp + 0x510);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x634F7Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x634F86u);  // SizedStoragePool_ReturnBlock
at634F86:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBC8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xBC8;
    memory<u32>(esp + 0xBCC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xBD4) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x634FC8u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x634FD3u);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x524;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x635000u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x524;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0xF6u;
    enter(c, esp, 0xAA7E00u, 0x63501Cu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63502Du);
    eax = memory<u32>(esp + 0x524);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635059;
    ecx = memory<u32>(esp + 0x520);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635052u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635059u);  // SizedStoragePool_ReturnBlock
at635059:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x534;
    enter(c, esp, 0x41E870u, 0x63506Au);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBE0;
    push(c, eax);
    memory<u32>(esp + 0xBE4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x538;
    memory<u32>(esp + 0xBEC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0xF7u;
    memory<u32>(esp + 0xBF4) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x6350C1u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x6350C8u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x534);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6350F4;
    ecx = memory<u32>(esp + 0x530);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6350EDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6350F4u);  // SizedStoragePool_ReturnBlock
at6350F4:
    esi = memory<u32>(esp + 0x24);
    if (memory<u32>(esi + 0x50) <= 0) goto at63566D;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x110);
    push(c, edx);
    enter(c, esp, 0xAAB4C0u, 0x635118u);  // GuiWidget_CloneSubtree
    edi = eax;
    push(c, 0xCF5290u);  // "FE.scoring_missionspec"
    ecx = esp + 0x554;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, 0x41E870u, 0x63512Fu);  // NativeString_Assign
    ebx = 0xF8u;
    push(c, 0xCF5404u);  // "done_by_value_Text"
    ecx = esp + 0x544;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, 0x41E870u, 0x63514Cu);  // NativeString_Assign
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x558;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x550;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0xF9u);
    enter(c, esp, 0xAA7E00u, 0x635179u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x635180u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x544);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6351AC;
    ecx = memory<u32>(esp + 0x540);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6351A5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6351ACu);  // SizedStoragePool_ReturnBlock
at6351AC:
    ecx = memory<u32>(esp + 0x554);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6351DB;
    eax = memory<u32>(esp + 0x550);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6351D4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6351DBu);  // SizedStoragePool_ReturnBlock
at6351DB:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBF8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xBF8;
    memory<u32>(esp + 0xBFC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xC04) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x63521Du);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, edx, 0x635228u);
    eax = memory<u32>(esi + 0x4C);
    ebp = memory<u32>(eax);
    ecx = esi + 0x48;
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x3C) = ebp;
    memory<u32>(esp + 0x38) = ecx;
    esp = esp;
at635240:
    eax = memory<u32>(esp + 0x38);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = memory<u32>(ecx + 4);
    if (zero) goto at63524F;
    if (eax == ecx) goto at635254;
at63524F:
    enter(c, esp, 0xBF6713u, 0x635254u);  // LIBCRT_unmatched_00bf6713
at635254:
    if (ebp == esi) goto at635558;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x114);
    enter(c, esp, 0xAAB4C0u, 0x635272u);  // GuiWidget_CloneSubtree
    push(c, 0xCF53F0u);  // "damage_value_Text"
    ecx = esp + 0x564;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x635285u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x564;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFAu;
    enter(c, esp, 0xAA7E00u, 0x6352A1u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x6352ACu);
    eax = memory<u32>(esp + 0x564);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6352D8;
    ecx = memory<u32>(esp + 0x560);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6352D1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6352D8u);  // SizedStoragePool_ReturnBlock
at6352D8:
    push(c, 0xCF53DCu);  // "kills_value_Text"
    ecx = esp + 0x574;
    enter(c, esp, 0x41E870u, 0x6352E9u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x574;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFBu;
    enter(c, esp, 0xAA7E00u, 0x635305u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x635310u);
    eax = memory<u32>(esp + 0x574);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63533C;
    ecx = memory<u32>(esp + 0x570);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635335u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63533Cu);  // SizedStoragePool_ReturnBlock
at63533C:
    push(c, 0xCF543Cu);  // "total_value_Text"
    ecx = esp + 0x584;
    enter(c, esp, 0x41E870u, 0x63534Du);  // NativeString_Assign
    edi = memory<u32>(esp + 0x38);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFCu;
    if (!zero) goto at635365;
    enter(c, esp, 0xBF6713u, 0x635365u);  // LIBCRT_unmatched_00bf6713
at635365:
    if (ebp != memory<u32>(edi + 4)) goto at63536F;
    enter(c, esp, 0xBF6713u, 0x63536Fu);  // LIBCRT_unmatched_00bf6713
at63536F:
    ecx = memory<u32>(ebp + 0x14);
    edi = ebp + 0xC;
    push(c, ecx);
    ecx = esp + 0x8BC;
    enter(c, esp, 0x4260B0u, 0x635382u);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x58C;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xFDu);
    enter(c, esp, 0xAA7E00u, 0x63539Eu);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABAED0u, 0x6353A5u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8BC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xFCu);
    if (zero) goto at6353D2;
    ecx = memory<u32>(esp + 0x8B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6353CBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6353D2u);  // SizedStoragePool_ReturnBlock
at6353D2:
    ecx = memory<u32>(esp + 0x584);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6353FE;
    eax = memory<u32>(esp + 0x580);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6353F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6353FEu);  // SizedStoragePool_ReturnBlock
at6353FE:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x594;
    enter(c, esp, 0x41E870u, 0x63540Fu);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x594;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFEu;
    enter(c, esp, 0xAA7E00u, 0x63542Bu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63543Cu);
    eax = memory<u32>(esp + 0x594);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635468;
    ecx = memory<u32>(esp + 0x590);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635461u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635468u);  // SizedStoragePool_ReturnBlock
at635468:
    push(c, 0xCF5450u);  // "done_to_value_Text"
    ecx = esp + 0x5A4;
    enter(c, esp, 0x41E870u, 0x635479u);  // NativeString_Assign
    eax = memory<u32>(esp + 0x38);
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFu;
    if (!zero) goto at635492;
    enter(c, esp, 0xBF6713u, 0x635492u);  // LIBCRT_unmatched_00bf6713
at635492:
    fpu.push(memory<float>(0xD7A260u));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    ecx = esp + 0x5B0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0xAA7E00u, 0x6354B0u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xABB000u, 0x6354B7u);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x5A4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6354E3;
    ecx = memory<u32>(esp + 0x5A0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6354DCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6354E3u);  // SizedStoragePool_ReturnBlock
at6354E3:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC10) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xC10;
    memory<u32>(esp + 0xC14) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xC1C) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x635525u);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x635530u);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B8u));
    ecx = esp + 0x38;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, 0x4FBD20u, 0x635547u);  // STL_NativeStringIntTree_IncrementIterator
    ebp = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(esp + 0x14);
    edi = memory<u32>(esp + 0x30);
    goto at635240;
at635558:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF53B0u));
    ecx = esp + 0x5B4;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, 0x41E870u, 0x635577u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x5B4;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x100u;
    enter(c, esp, 0xAA7E00u, 0x635593u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x6355A4u);
    eax = memory<u32>(esp + 0x5B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6355D0;
    ecx = memory<u32>(esp + 0x5B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6355C9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6355D0u);  // SizedStoragePool_ReturnBlock
at6355D0:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x5C4;
    enter(c, esp, 0x41E870u, 0x6355E1u);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAE4;
    push(c, eax);
    memory<u32>(esp + 0xAE8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x5C8;
    memory<u32>(esp + 0xAF0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x101u;
    memory<u32>(esp + 0xAF8) = x0.u[0];
    enter(c, esp, 0xAA7E00u, 0x635638u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA8240u, 0x63563Fu);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x5C4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635670;
    ecx = memory<u32>(esp + 0x5C0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635664u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63566Bu);  // SizedStoragePool_ReturnBlock
    goto at635670;
at63566D:
    ebx |= 0xFFFFFFFFu;
at635670:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x5D4;
    enter(c, esp, 0x41E870u, 0x635681u);  // NativeString_Assign
    esi = memory<u32>(esp + 0x28);
    edx = esp + 0xDC8;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x5D8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x102u;
    enter(c, esp, 0xAA7E00u, 0x6356A9u);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, 0xAA6750u, 0x6356B0u);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x5D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6356E7;
    ecx = memory<u32>(esp + 0x5D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6356E0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6356E7u);  // SizedStoragePool_ReturnBlock
at6356E7:
    push(c, 0xCF5494u);  // "vline1_FrameBox"
    ecx = esp + 0x5E4;
    enter(c, esp, 0x41E870u, 0x6356F8u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x5E4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x103u;
    enter(c, esp, 0xAA7E00u, 0x635714u);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8C0) = x0.u[0];
    ecx = esp + 0x8C0;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8C8) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x63574Bu);
    eax = memory<u32>(esp + 0x5E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635777;
    ecx = memory<u32>(esp + 0x5E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635770u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635777u);  // SizedStoragePool_ReturnBlock
at635777:
    push(c, 0xCF5484u);  // "vline2_FrameBox"
    ecx = esp + 0x14C;
    enter(c, esp, 0x41E870u, 0x635788u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x14C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x104u;
    enter(c, esp, 0xAA7E00u, 0x6357A4u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x6357AFu);
    eax = memory<u32>(esp + 0x14C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6357DB;
    ecx = memory<u32>(esp + 0x148);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6357D4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6357DBu);  // SizedStoragePool_ReturnBlock
at6357DB:
    push(c, 0xCF5474u);  // "vline3_FrameBox"
    ecx = esp + 0x154;
    enter(c, esp, 0x41E870u, 0x6357ECu);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x154;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x105u;
    enter(c, esp, 0xAA7E00u, 0x635808u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x635813u);
    eax = memory<u32>(esp + 0x154);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63583F;
    ecx = memory<u32>(esp + 0x150);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635838u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63583Fu);  // SizedStoragePool_ReturnBlock
at63583F:
    push(c, 0xCF5464u);  // "vline4_FrameBox"
    ecx = esp + 0x164;
    enter(c, esp, 0x41E870u, 0x635850u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x164;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x106u;
    enter(c, esp, 0xAA7E00u, 0x63586Cu);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8D0) = x0.u[0];
    ecx = esp + 0x8D0;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8D8) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x6358A3u);
    eax = memory<u32>(esp + 0x164);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6358CF;
    ecx = memory<u32>(esp + 0x160);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6358C8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6358CFu);  // SizedStoragePool_ReturnBlock
at6358CF:
    push(c, 0xCF54A4u);  // "row_line_FrameBox"
    ecx = esp + 0x174;
    enter(c, esp, 0x41E870u, 0x6358E0u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x174;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x107u;
    enter(c, esp, 0xAA7E00u, 0x6358FCu);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x63590Du);
    eax = memory<u32>(esp + 0x174);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635939;
    ecx = memory<u32>(esp + 0x170);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635932u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635939u);  // SizedStoragePool_ReturnBlock
at635939:
    push(c, 0xCF54B8u);  // "separator_line_FrameBox"
    ecx = esp + 0x184;
    enter(c, esp, 0x41E870u, 0x63594Au);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x184;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x108u;
    enter(c, esp, 0xAA7E00u, 0x635966u);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, 0x635977u);
    eax = memory<u32>(esp + 0x184);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6359A3;
    ecx = memory<u32>(esp + 0x180);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63599Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6359A3u);  // SizedStoragePool_ReturnBlock
at6359A3:
    fpu.push(memory<float>(esp + 0x4C));
    edi = memory<u32>(esp + 0x54);
    ecx = memory<u32>(edi + 0x108);
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA6740u, 0x6359BAu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    ecx = memory<u32>(edi + 0x108);
    eax = esp + 0xDE0;
    push(c, eax);
    memory<double>(esp + 0x6C) = fpu.pop();
    enter(c, esp, 0xAA6750u, 0x6359D8u);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x6C), fpu[0]);
    ecx = edi + 0x128;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6834A0u, 0x6359F6u);  // GuiScroller_SetScrollRange
    eax = memory<u32>(0xE188A8u);
    memory<u8>(0xE08C8Cu) = u8(0);
    if (memory<u8>(eax + 0x1EE3) == 0) goto at635FA3;
    ecx = memory<u32>(0xF8A2FCu);
    if (memory<u8>(ecx + 0x4D) == 0) goto at635FA3;
    esi = eax + 0x650;
    ecx = esi;
    memory<u8>(0xE08C8Cu) = u8(1);
    memory<u32>(esp + 0x40) = esi;
    enter(c, esp, 0x574050u, 0x635A37u);  // SessionFilter_ReadRankSetting
    ebp = u8(eax);
    ebp -= 1;
    if (s32(ebp) >= 0) goto at635A43;
    ebp = 0;
    goto at635A4D;
at635A43:
    if (s32(ebp) <= 19) goto at635A4D;
    ebp = 0x13u;
at635A4D:
    edx = memory<u32>(ebp * 4 + 0xE08E00);
    ecx = memory<u32>(edi + 0x204);
    push(c, 1);
    push(c, edx);
    enter(c, esp, 0xABBE50u, 0x635A62u);  // GuiText_SetLocalisedCString
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x208);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ebp);
    enter(c, esp, edx, 0x635A7Bu);
    ecx = esi;
    enter(c, esp, 0x574050u, 0x635A82u);  // SessionFilter_ReadRankSetting
    if (u8(eax) == 0x14u) goto at635AE5;
    push(c, 0xCEF15Cu);  // "RANK"
    ecx = esp + 0x8C;
    enter(c, esp, 0x41E870u, 0x635A97u);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    memory<u32>(esp + 0x20) |= 0x100u;
    eax = esp + 0x88;
    push(c, eax);
    ecx += 0x10u;
    memory<u32>(esp + 0xE78) = 0x109u;
    enter(c, esp, 0x50FC30u, 0x635AC0u);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = ebp + 1;
    if (zero) goto at635AD8;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebx < ecx) goto at635ADD;
at635AD8:
    enter(c, esp, 0xBF6713u, 0x635ADDu);  // LIBCRT_unmatched_00bf6713
at635ADD:
    ecx = memory<u32>(esi + 0x48);
    ebx = memory<u32>(ecx + ebx * 4);
    goto at635AE7;
at635AE5:
    ebx = 0;
at635AE7:
    { const u32 result = u32(memory<u32>(esp + 0x20) & 0x100u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635B29;
    ecx = memory<u32>(esp + 0x8C);
    memory<u32>(esp + 0x20) &= 0xFFFFFEFFu;
    if (ecx == 0) goto at635B29;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635B22u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635B29u);  // SizedStoragePool_ReturnBlock
at635B29:
    ecx = memory<u32>(esp + 0x40);
    enter(c, esp, 0x574050u, 0x635B32u);  // SessionFilter_ReadRankSetting
    if (u8(eax) <= 1) goto at635B92;
    push(c, 0xCEF15Cu);  // "RANK"
    ecx = esp + 0x8C;
    enter(c, esp, 0x41E870u, 0x635B47u);  // NativeString_Assign
    ecx = memory<u32>(0xE19900u);
    memory<u32>(esp + 0x20) |= 0x200u;
    edx = esp + 0x88;
    push(c, edx);
    ecx += 0x10u;
    memory<u32>(esp + 0xE78) = 0x10Au;
    enter(c, esp, 0x50FC30u, 0x635B70u);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == 0) goto at635B85;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at635B8A;
at635B85:
    enter(c, esp, 0xBF6713u, 0x635B8Au);  // LIBCRT_unmatched_00bf6713
at635B8A:
    eax = memory<u32>(esi + 0x48);
    ebp = memory<u32>(eax + ebp * 4);
    goto at635B94;
at635B92:
    ebp = 0;
at635B94:
    { const u32 result = u32(memory<u32>(esp + 0x20) & 0x200u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635BCE;
    ecx = memory<u32>(esp + 0x8C);
    if (ecx == 0) goto at635BCE;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635BC7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635BCEu);  // SizedStoragePool_ReturnBlock
at635BCE:
    ecx = memory<u32>(esp + 0x40);
    ecx = memory<u32>(ecx + 0x64);
    enter(c, esp, 0x90BF50u, 0x635BDAu);  // MissionProgress_SumMultiScores
    edx = memory<u32>(esp + 0x40);
    esi = eax;
    eax = memory<u32>(edx + 0x30);
    if (eax != 0xFFFFFFFFu) goto at635C2D;
    push(c, esi);
    ecx = esp + 0x8E4;
    enter(c, esp, 0x4260B0u, 0x635BF5u);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x200);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x10Bu;
    enter(c, esp, 0xABAED0u, 0x635C0Eu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635C87;
    ecx = memory<u32>(esp + 0x8E0);
    goto at635C74;
at635C2D:
    ecx = esi;
    ecx -= eax;
    push(c, ecx);
    ecx = esp + 0x8F4;
    enter(c, esp, 0x4260B0u, 0x635C3Eu);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x200);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x10Cu;
    enter(c, esp, 0xABAED0u, 0x635C57u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635C87;
    ecx = memory<u32>(esp + 0x8F0);
at635C74:
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635C80u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635C87u);  // SizedStoragePool_ReturnBlock
at635C87:
    if (ebx != 0) goto at635CA1;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<u32>(esp + 0x38) = x0.u[0];
    goto at635CED;
at635CA1:
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edx + 0x30);
    if (s32(eax) < s32(ebp)) goto at635CC8;
    eax -= ebp;
    memory<u32>(esp + 0x14) = eax;
    fpu.push(memory<s32>(esp + 0x14));
    eax = ebx;
    eax -= ebp;
    memory<u32>(esp + 0x14) = eax;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    goto at635CD1;
at635CC8:
    x0 = {};
    memory<u32>(esp + 0x58) = x0.u[0];
at635CD1:
    ecx = esi;
    ecx -= ebp;
    memory<u32>(esp + 0x14) = ecx;
    fpu.push(memory<s32>(esp + 0x14));
    edx = ebx;
    edx -= ebp;
    memory<u32>(esp + 0x14) = edx;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x14));
    memory<float>(esp + 0x38) = float(fpu.pop());
at635CED:
    { const u32 result = u32(ebx); zero = result == 0; }
    eax = memory<u32>(esp + 0x40);
    memory<u32>(eax + 0x30) = esi;
    if (zero) goto at635E63;
    push(c, 0xCF2928u);  // " / "
    ecx = esp + 0x8C;
    enter(c, esp, 0x41E870u, 0x635D0Du);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0x934;
    memory<u32>(esp + 0xE78) = 0x10Du;
    enter(c, esp, 0x4260B0u, 0x635D25u);  // NativeString_FromInt
    ebp = eax;
    push(c, esi);
    ecx = esp + 0x924;
    memory<u8>(esp + 0xE78) = u8(0xEu);
    enter(c, esp, 0x4260B0u, 0x635D3Cu);  // NativeString_FromInt
    ecx = esp + 0x88;
    push(c, ecx);
    edx = esp + 0x914;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xFu);
    enter(c, esp, 0x4261A0u, 0x635D5Bu);  // NativeString_Concat
    push(c, ebp);
    ecx = esp + 0x904;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0x10u);
    enter(c, esp, 0x4261A0u, 0x635D73u);  // NativeString_Concat
    ecx = memory<u32>(edi + 0x1FC);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0xE7C) = u8(0x11u);
    enter(c, esp, 0xABAED0u, 0x635D89u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x904);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x10u);
    if (zero) goto at635DB6;
    ecx = memory<u32>(esp + 0x900);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x635DAFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635DB6u);  // SizedStoragePool_ReturnBlock
at635DB6:
    ecx = memory<u32>(esp + 0x914);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xFu);
    if (zero) goto at635DE3;
    eax = memory<u32>(esp + 0x910);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635DDCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635DE3u);  // SizedStoragePool_ReturnBlock
at635DE3:
    ecx = memory<u32>(esp + 0x924);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xEu);
    if (zero) goto at635E10;
    eax = memory<u32>(esp + 0x920);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635E09u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635E10u);  // SizedStoragePool_ReturnBlock
at635E10:
    ecx = memory<u32>(esp + 0x934);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDu);
    if (zero) goto at635E3D;
    eax = memory<u32>(esp + 0x930);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x635E36u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635E3Du);  // SizedStoragePool_ReturnBlock
at635E3D:
    ecx = memory<u32>(esp + 0x8C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635EB9;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    goto at635EAD;
at635E63:
    push(c, esi);
    ecx = esp + 0x944;
    enter(c, esp, 0x4260B0u, 0x635E70u);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x1FC);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x112u;
    enter(c, esp, 0xABAED0u, 0x635E89u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x944);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635EB9;
    ecx = memory<u32>(esp + 0x940);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
at635EAD:
    enter(c, esp, 0x419CC0u, 0x635EB2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x635EB9u);  // SizedStoragePool_ReturnBlock
at635EB9:
    ecx = memory<u32>(edi + 0x20C);
    enter(c, esp, 0xAA6740u, 0x635EC4u);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(edi + 0x214);
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, 0xAA6740u, 0x635EDAu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0x100) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCF2920u));
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x14;
    memory<u32>(esp + 0x14) = x0.u[0];
    x0 = {};
    memory<float>(esp + 0xFC) = float(fpu.pop());
    push(c, edx);
    edx = esp + 0x34;
    ecx = esp + 0x3C;
    memory<u8>(edi + 0x218) = u8(0);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, 0x4155B0u, 0x635F30u);  // Float_ClampByPointer
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xFC));
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x14;
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<float>(edi + 0x21C) = float(fpu.pop());
    x0 = {};
    push(c, eax);
    edx = esp + 0x34;
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, 0x4155B0u, 0x635F66u);  // Float_ClampByPointer
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xFC));
    eax = esp + 0xFC;
    push(c, eax);
    memory<float>(esp + 0x100) = float(fpu.pop());
    ecx = memory<u32>(edi + 0x20C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x635F89u);
    ecx = memory<u32>(edi + 0x210);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    edx = esp + 0xFC;
    push(c, edx);
    enter(c, esp, eax, 0x635F9Eu);
    eax = memory<u32>(0xE188A8u);
at635FA3:
    memory<u8>(0xE08C8Du) = u8(0);
    if (memory<u8>(eax + 0x1EE3) != 0) goto at635FBD;
    if (memory<u8>(edi + 0x19) == 0) goto at636C38;
at635FBD:
    ecx = eax + 0x650;
    enter(c, esp, 0x61EB80u, 0x635FC8u);  // Profile_HasPendingAwards
    esi = edi + 0x248;
    memory<u8>(0xE08C8Du) = u8(u8(eax));
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x30) = esi;
    if (!zero) goto at635FE2;
    eax = 0;
    goto at635FEA;
at635FE2:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 4);
at635FEA:
    edx = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    setLow(ecx, (!carry && !zero) ? 1 : 0);
    memory<u8>(0xE08C8Du) = u8(memory<u8>(0xE08C8Du) | u8(ecx));
    setLow(eax, (s32(memory<u32>(edx + 0x1DC)) > 0) ? 1 : 0);
    memory<u8>(0xE08C8Du) = u8(memory<u8>(0xE08C8Du) | u8(eax));
    ecx = memory<u32>(edi + 0x18C);
    enter(c, esp, 0xAA67F0u, 0x636014u);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE0) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE8) = x0.u[0];
    ecx = memory<u32>(esi + 4);
    push(c, esi);
    push(c, ecx);
    ecx = esp + 0x30;
    enter(c, esp, 0x61E610u, 0x63604Bu);
at63604B:
    edx = memory<u32>(esi + 8);
    ebp = memory<u32>(esp + 0x28);
    push(c, esi);
    push(c, edx);
    ecx = esp + 0xA8;
    enter(c, esp, 0x61E610u, 0x636060u);
    if (ebp == 0) goto at63606D;
    if (ebp == memory<u32>(esp + 0xA0)) goto at636072;
at63606D:
    enter(c, esp, 0xBF6713u, 0x636072u);  // LIBCRT_unmatched_00bf6713
at636072:
    eax = memory<u32>(esp + 0x2C);
    if (eax == memory<u32>(esp + 0xA4)) goto at6363AC;
    ecx = memory<u32>(edi + 0x188);
    push(c, ecx);
    ecx = memory<u32>(edi + 0x18C);
    enter(c, esp, 0xAAB4C0u, 0x636095u);  // GuiWidget_CloneSubtree
    push(c, 0xCF5284u);  // "award_Icon"
    ecx = esp + 0x194;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x6360A8u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x194;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x113u;
    enter(c, esp, 0xAA7E00u, 0x6360C4u);  // GuiWidget_FindChildByName
    ebx = eax;
    eax = memory<u32>(esp + 0x194);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6360F6;
    ecx = memory<u32>(esp + 0x190);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6360EFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6360F6u);  // SizedStoragePool_ReturnBlock
at6360F6:
    if (ebp != 0) goto at6360FF;
    enter(c, esp, 0xBF6713u, 0x6360FFu);  // LIBCRT_unmatched_00bf6713
at6360FF:
    eax = memory<u32>(esp + 0x2C);
    if (eax < memory<u32>(ebp + 8)) goto at63610D;
    enter(c, esp, 0xBF6713u, 0x63610Du);  // LIBCRT_unmatched_00bf6713
at63610D:
    edi = memory<u32>(esp + 0x2C);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(0xE198ACu);
    push(c, ebx);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x70);
    enter(c, esp, 0x4FB150u, 0x636124u);  // IconAtlas_ApplyById
    push(c, 0xCF5270u);  // "award_title_Text"
    ecx = esp + 0x1A4;
    enter(c, esp, 0x41E870u, 0x636135u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x1A4;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x114u;
    enter(c, esp, 0xAA7E00u, 0x636151u);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1A4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636183;
    ecx = memory<u32>(esp + 0x1A0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63617Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636183u);  // SizedStoragePool_ReturnBlock
at636183:
    ecx = memory<u32>(esp + 0x28);
    if (edi < memory<u32>(ecx + 8)) goto at636191;
    enter(c, esp, 0xBF6713u, 0x636191u);  // LIBCRT_unmatched_00bf6713
at636191:
    edi += 8;
    push(c, edi);
    edx = 0xCF5250u;  // "FE.scoring_unlockedunit|.: |"
    ecx = esp + 0x954;
    enter(c, esp, 0x43C130u, 0x6361A6u);  // NativeString_ConstructPrefixedHeader
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0x115u;
    enter(c, esp, 0xABAED0u, 0x6361BBu);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x954);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6361EB;
    ecx = memory<u32>(esp + 0x950);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6361E4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6361EBu);  // SizedStoragePool_ReturnBlock
at6361EB:
    push(c, 0xCF523Cu);  // "award_detail_Text"
    ecx = esp + 0x1B4;
    enter(c, esp, 0x41E870u, 0x6361FCu);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1B4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x116u;
    enter(c, esp, 0xAA7E00u, 0x636218u);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x1B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at63624A;
    ecx = memory<u32>(esp + 0x1B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636243u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63624Au);  // SizedStoragePool_ReturnBlock
at63624A:
    push(c, 1);
    push(c, 0xCF5208u);  // "FE.scoring_unlock_text"
    ecx = edi;
    enter(c, esp, 0xABBE50u, 0x636258u);  // GuiText_SetLocalisedCString
    ecx = ebp;
    enter(c, esp, 0xAA67F0u, 0x63625Fu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x63626Du);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA78F0u, 0x63628Au);  // GuiWidget_SetLocalY
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x636295u);
    eax = esp + 0xE0;
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0xAA7DC0u, 0x6362A4u);  // GuiWidget_SetLocalPositionAndBounds
    ecx = ebx;
    enter(c, esp, 0xAA6740u, 0x6362ABu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x6362BCu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x6362CAu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x6362D9u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636301;
    ecx = ebx;
    enter(c, esp, 0xAA6740u, 0x6362FCu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at63632C;
at636301:
    ecx = edi;
    enter(c, esp, 0xAA67F0u, 0x636308u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x636316u);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636325u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
at63632C:
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCEBDD0u));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x63633Du);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x960) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x964) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x960;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, 0x63636Au);
    ecx = esi;
    enter(c, esp, 0xAA6740u, 0x636371u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    eax = memory<u32>(esp + 0x28);
    ecx = memory<u32>(esp + 0x2C);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    if (ecx < memory<u32>(eax + 8)) goto at63639A;
    enter(c, esp, 0xBF6713u, 0x63639Au);  // LIBCRT_unmatched_00bf6713
at63639A:
    memory<u32>(esp + 0x2C) += 0x10u;
    edi = memory<u32>(esp + 0x54);
    esi = memory<u32>(esp + 0x30);
    goto at63604B;
at6363AC:
    esi = memory<u32>(0xE188A8u);
    ecx = esi + 0x650;
    enter(c, esp, 0x61EB80u, 0x6363BDu);  // Profile_HasPendingAwards
    if (u8(eax) == 0) goto at636739;
    edx = memory<u32>(esi + 0x710);
    eax = esi + 0x70C;
    push(c, eax);
    push(c, edx);
    ecx = esp + 0x38;
    enter(c, esp, 0x61EBC0u, 0x6363DCu);
    ebx = memory<u32>(esp + 0x34);
at6363E0:
    eax = memory<u32>(0xE188A8u);
    edi = memory<u32>(esp + 0x30);
    eax += 0x70Cu;
    push(c, eax);
    eax = memory<u32>(eax + 8);
    push(c, eax);
    ecx = esp + 0xA8;
    enter(c, esp, 0x61EBC0u, 0x6363FFu);
    if (edi == 0) goto at63640C;
    if (edi == memory<u32>(esp + 0xA0)) goto at636411;
at63640C:
    enter(c, esp, 0xBF6713u, 0x636411u);  // LIBCRT_unmatched_00bf6713
at636411:
    if (ebx == memory<u32>(esp + 0xA4)) goto at636724;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x188);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x18C);
    enter(c, esp, 0xAAB4C0u, 0x636434u);  // GuiWidget_CloneSubtree
    push(c, 0xCF5284u);  // "award_Icon"
    ecx = esp + 0x1C4;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x636447u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1C4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x117u;
    enter(c, esp, 0xAA7E00u, 0x636463u);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1C4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x38) = ebp;
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636499;
    ecx = memory<u32>(esp + 0x1C0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636492u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636499u);  // SizedStoragePool_ReturnBlock
at636499:
    if (edi != 0) goto at6364A2;
    enter(c, esp, 0xBF6713u, 0x6364A2u);  // LIBCRT_unmatched_00bf6713
at6364A2:
    if (ebx < memory<u32>(edi + 8)) goto at6364AC;
    enter(c, esp, 0xBF6713u, 0x6364ACu);  // LIBCRT_unmatched_00bf6713
at6364AC:
    if (memory<u32>(ebx + 0x18) != 0) goto at6364D1;
    if (ebx < memory<u32>(edi + 8)) goto at6364BC;
    enter(c, esp, 0xBF6713u, 0x6364BCu);  // LIBCRT_unmatched_00bf6713
at6364BC:
    ecx = memory<u32>(0xE198ACu);
    ecx = memory<u32>(ecx + 0x70);
    push(c, ebp);
    eax = ebx + 0x10;
    push(c, eax);
    enter(c, esp, 0x4FC070u, 0x6364CFu);  // IconAtlas_ApplyByName
    goto at6364ED;
at6364D1:
    if (ebx < memory<u32>(edi + 8)) goto at6364DB;
    enter(c, esp, 0xBF6713u, 0x6364DBu);  // LIBCRT_unmatched_00bf6713
at6364DB:
    edx = memory<u32>(ebx + 0x18);
    eax = memory<u32>(0xE198ACu);
    ecx = memory<u32>(eax + 0x70);
    push(c, ebp);
    push(c, edx);
    enter(c, esp, 0x4FB150u, 0x6364EDu);  // IconAtlas_ApplyById
at6364ED:
    push(c, 0xCF5270u);  // "award_title_Text"
    ecx = esp + 0x1D4;
    enter(c, esp, 0x41E870u, 0x6364FEu);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x1D4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x118u;
    enter(c, esp, 0xAA7E00u, 0x63651Au);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at63654C;
    ecx = memory<u32>(esp + 0x1D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636545u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63654Cu);  // SizedStoragePool_ReturnBlock
at63654C:
    if (ebx < memory<u32>(edi + 8)) goto at636556;
    enter(c, esp, 0xBF6713u, 0x636556u);  // LIBCRT_unmatched_00bf6713
at636556:
    push(c, 1);
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, 0xABAED0u, 0x636560u);  // GuiText_SetLocalisedSource
    push(c, 0xCF523Cu);  // "award_detail_Text"
    ecx = esp + 0x1E4;
    enter(c, esp, 0x41E870u, 0x636571u);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1E4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x119u;
    enter(c, esp, 0xAA7E00u, 0x63658Du);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x1E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6365BF;
    ecx = memory<u32>(esp + 0x1E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6365B8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6365BFu);  // SizedStoragePool_ReturnBlock
at6365BF:
    eax = memory<u32>(esp + 0x30);
    if (ebx < memory<u32>(eax + 8)) goto at6365CD;
    enter(c, esp, 0xBF6713u, 0x6365CDu);  // LIBCRT_unmatched_00bf6713
at6365CD:
    push(c, 1);
    ecx = ebx + 8;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0xABAED0u, 0x6365DAu);  // GuiText_SetLocalisedSource
    ecx = ebp;
    enter(c, esp, 0xAA67F0u, 0x6365E1u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x6365EFu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA78F0u, 0x63660Cu);  // GuiWidget_SetLocalY
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x636617u);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0xAA7DC0u, 0x636626u);  // GuiWidget_SetLocalPositionAndBounds
    ecx = memory<u32>(esp + 0x38);
    enter(c, esp, 0xAA6740u, 0x63662Fu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636640u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x63664Eu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x63665Du);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636687;
    ecx = memory<u32>(esp + 0x38);
    enter(c, esp, 0xAA6740u, 0x636682u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at6366B2;
at636687:
    ecx = edi;
    enter(c, esp, 0xAA67F0u, 0x63668Eu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x63669Cu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x6366ABu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
at6366B2:
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCEBDD0u));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x6366C3u);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x970) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x974) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x970;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, 0x6366F0u);
    ecx = esi;
    enter(c, esp, 0xAA6740u, 0x6366F7u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    eax = memory<u32>(esp + 0x30);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    if (ebx < memory<u32>(eax + 8)) goto at63671C;
    enter(c, esp, 0xBF6713u, 0x63671Cu);  // LIBCRT_unmatched_00bf6713
at63671C:
    ebx += 0x1Cu;
    goto at6363E0;
at636724:
    ecx = memory<u32>(0xE188A8u);
    ecx += 0x650u;
    enter(c, esp, 0x6277C0u, 0x636735u);
    edi = memory<u32>(esp + 0x54);
at636739:
    esi = memory<u32>(esp + 0x24);
    if (s32(memory<u32>(esi + 0x1DC)) <= 0) goto at636BFE;
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x2C;
    enter(c, esp, 0x41E870u, 0x636758u);  // NativeString_Assign
    eax = memory<u32>(esi + 0x70);
    ebp = memory<u32>(eax);
    esi += 0x6Cu;
    ebx = esi;
    memory<u32>(esp + 0xE74) = 0x11Au;
    memory<u32>(esp + 0x98) = esi;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = ebx;
    esp = esp;
at636780:
    { const u32 result = u32(ebx); zero = result == 0; }
    ecx = memory<u32>(esi + 4);
    memory<u32>(esp + 0x6C) = ecx;
    if (zero) goto at63678F;
    if (ebx == esi) goto at636794;
at63678F:
    enter(c, esp, 0xBF6713u, 0x636794u);  // LIBCRT_unmatched_00bf6713
at636794:
    if (ebp == memory<u32>(esp + 0x6C)) goto at636BD4;
    if (ebx != 0) goto at6367A7;
    enter(c, esp, 0xBF6713u, 0x6367A7u);  // LIBCRT_unmatched_00bf6713
at6367A7:
    if (ebp != memory<u32>(ebx + 4)) goto at6367B1;
    enter(c, esp, 0xBF6713u, 0x6367B1u);  // LIBCRT_unmatched_00bf6713
at6367B1:
    esp -= 8;
    ebp += 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, ebp);
    enter(c, esp, 0x426060u, 0x6367C3u);  // NativeString_CopyConstruct
    edx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(edx + 0x21A0);
    enter(c, esp, 0x90C000u, 0x6367D4u);  // ScoreTable_IsBadgeEarned
    if (u8(eax) == 0) goto at636BBE;
    eax = memory<u32>(edi + 0x188);
    ecx = memory<u32>(edi + 0x18C);
    push(c, eax);
    enter(c, esp, 0xAAB4C0u, 0x6367EEu);  // GuiWidget_CloneSubtree
    push(c, 0xCF5284u);  // "award_Icon"
    ecx = esp + 0x1F4;
    esi = eax;
    enter(c, esp, 0x41E870u, 0x636801u);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x1F4;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Bu);
    enter(c, esp, 0xAA7E00u, 0x63681Au);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0x58) = eax;
    eax = memory<u32>(esp + 0x1F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Au);
    if (zero) goto at63684B;
    ecx = memory<u32>(esp + 0x1F0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636844u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x63684Bu);  // SizedStoragePool_ReturnBlock
at63684B:
    edx = memory<u32>(esp + 0x34);
    if (edx != memory<u32>(ebx + 4)) goto at636859;
    enter(c, esp, 0xBF6713u, 0x636859u);  // LIBCRT_unmatched_00bf6713
at636859:
    ecx = memory<u32>(0xE19900u);
    push(c, ebp);
    ecx += 0x10u;
    enter(c, esp, 0x50FC30u, 0x636868u);  // AwardTable_FindRecord
    push(c, eax);
    ecx = esp + 0xE14;
    enter(c, esp, 0x50A210u, 0x636875u);  // AwardRecord_CopyConstruct
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xE78) = u8(0x1Cu);
    enter(c, esp, 0x41E870u, 0x63688Eu);  // NativeString_Assign
    eax = esp + 0x88;
    push(c, eax);
    ecx = esp + 0xE28;
    enter(c, esp, 0x449AF0u, 0x6368A2u);  // NativeString_NotEqualCaseInsensitive
    setLow(ebx, u8(eax));
    eax = memory<u32>(esp + 0x8C);
    if (eax == 0) goto at6368C9;
    ecx = memory<u32>(esp + 0x88);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6368C2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6368C9u);  // SizedStoragePool_ReturnBlock
at6368C9:
    if (u8(ebx) == 0) goto at63696C;
    ecx = esp + 0xE24;
    push(c, ecx);
    edx = esp + 0x984;
    push(c, edx);
    ecx = esp + 0x30;
    enter(c, esp, 0x4261A0u, 0x6368EAu);  // NativeString_Concat
    x0 = {};
    edi = memory<u32>(esp + 0x58);
    ecx = esp + 0xC1C;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0xC24) = x0.u[0];
    memory<u32>(esp + 0xC28) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    ecx = edi;
    memory<u8>(esp + 0xE80) = u8(0x1Du);
    memory<u32>(esp + 0xC30) = x0.u[0];
    memory<u32>(esp + 0xC34) = x0.u[0];
    enter(c, esp, 0xAB44B0u, 0x636937u);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x984);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at636964;
    ecx = memory<u32>(esp + 0x980);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x63695Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636964u);  // SizedStoragePool_ReturnBlock
at636964:
    edx = memory<u32>(edi);
    push(c, 1);
    ecx = edi;
    goto at636974;
at63696C:
    ecx = memory<u32>(esp + 0x58);
    edx = memory<u32>(ecx);
    push(c, 0);
at636974:
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, 0x636979u);
    push(c, 0xCF5270u);  // "award_title_Text"
    ecx = esp + 0x204;
    enter(c, esp, 0x41E870u, 0x63698Au);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x204;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Eu);
    enter(c, esp, 0xAA7E00u, 0x6369A3u);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x204);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at6369D2;
    ecx = memory<u32>(esp + 0x200);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6369CBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6369D2u);  // SizedStoragePool_ReturnBlock
at6369D2:
    push(c, 1);
    edx = esp + 0xE14;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, 0xABAED0u, 0x6369E3u);  // GuiText_SetLocalisedSource
    push(c, 0xCF523Cu);  // "award_detail_Text"
    ecx = esp + 0x214;
    enter(c, esp, 0x41E870u, 0x6369F4u);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x214;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Fu);
    enter(c, esp, 0xAA7E00u, 0x636A0Du);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x214);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at636A3C;
    ecx = memory<u32>(esp + 0x210);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636A35u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636A3Cu);  // SizedStoragePool_ReturnBlock
at636A3C:
    push(c, 1);
    ecx = esp + 0xE20;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0xABAED0u, 0x636A4Du);  // GuiText_SetLocalisedSource
    ecx = ebp;
    enter(c, esp, 0xAA67F0u, 0x636A54u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x636A65u);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA78F0u, 0x636A85u);  // GuiWidget_SetLocalY
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x636A90u);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0xAA7DC0u, 0x636A9Fu);  // GuiWidget_SetLocalPositionAndBounds
    ebx = memory<u32>(esp + 0x58);
    ecx = ebx;
    enter(c, esp, 0xAA6740u, 0x636AAAu);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA0) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636ABBu);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x636ACCu);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636AE1u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xA8), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636B0C;
    ecx = ebx;
    enter(c, esp, 0xAA6740u, 0x636B07u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at636B43;
at636B0C:
    ecx = edi;
    enter(c, esp, 0xAA67F0u, 0x636B13u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAB6BD0u, 0x636B24u);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, 0xAA67F0u, 0x636B39u);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xA8), fpu[0]);
at636B43:
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCEBDD0u));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, 0xAA6740u, 0x636B54u);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x990) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x994) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x990;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, 0x636B81u);
    ecx = esi;
    enter(c, esp, 0xAA6740u, 0x636B88u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    ecx = esp + 0xE10;
    memory<u8>(esp + 0xE74) = u8(0x1Au);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    enter(c, esp, 0x501FA0u, 0x636BB3u);  // AwardRecord_DestroyActualStorage
    edi = memory<u32>(esp + 0x54);
    esi = memory<u32>(esp + 0x98);
at636BBE:
    ecx = esp + 0x30;
    enter(c, esp, 0x4FBD20u, 0x636BC7u);  // STL_NativeStringIntTree_IncrementIterator
    ebx = memory<u32>(esp + 0x30);
    ebp = memory<u32>(esp + 0x34);
    goto at636780;
at636BD4:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636BFE;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x636BF7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636BFEu);  // SizedStoragePool_ReturnBlock
at636BFE:
    fpu.push(memory<float>(esp + 0xE4));
    ecx = memory<u32>(edi + 0x184);
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, 0xAA6740u, 0x636C14u);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x6C), fpu[0]);
    ecx = edi + 0x19C;
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF4570u));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6834A0u, 0x636C38u);  // GuiScroller_SetScrollRange
at636C38:
    if (memory<u8>(edi + 0x258) == 0) goto at636C6E;
    eax = memory<u32>(edi + 0x23C);
    if (eax == 0) goto at636C6E;
    ecx = memory<u32>(edi + 0x240);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 4)); ecx = result; zero = result == 0; }
    if (zero) goto at636C6E;
    ecx = memory<u32>(edi + 0xD4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, 0);
    enter(c, esp, eax, 0x636C67u);
    ecx = edi;
    enter(c, esp, 0x62A970u, 0x636C6Eu);  // RewardsScreen_FillRankPage
at636C6E:
    ecx = 0;
    eax = 0;
at636C72:
    if (memory<u8>(eax + 0xE08C88) == 0) goto at636C7E;
    ecx += 1;
at636C7E:
    eax += 1;
    if (s32(eax) < 6) goto at636C72;
    setLow(ecx, (s32(ecx) > 1) ? 1 : 0);
    memory<u8>(edi + 0x1D) = u8(u8(ecx));
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x224;
    enter(c, esp, 0x41E870u, 0x636CA0u);  // NativeString_Assign
    edx = esp + 0x220;
    push(c, edx);
    push(c, 0);
    edx = 0;
    ecx = 0;
    memory<u32>(esp + 0xE7C) = 0x120u;
    enter(c, esp, 0x518D60u, 0x636CBEu);  // FrontEndFrame_Select
    eax = memory<u32>(esp + 0x224);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at636CED;
    ecx = memory<u32>(esp + 0x220);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636CE6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636CEDu);  // SizedStoragePool_ReturnBlock
at636CED:
    push(c, 0);
    ecx = edi;
    enter(c, esp, 0x622E30u, 0x636CF6u);  // RewardsScreen_StepPage
    push(c, 0xCE3A0Cu);
    ecx = esp + 0x234;
    enter(c, esp, 0x41E870u, 0x636D07u);  // NativeString_Assign
    ecx = memory<u32>(0xE1930Cu);
    eax = esp + 0x230;
    push(c, eax);
    memory<u32>(esp + 0xE78) = 0x121u;
    enter(c, esp, 0x54A0C0u, 0x636D25u);  // MainMenuCommandBar_SetHelpLine
    eax = memory<u32>(esp + 0x234);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at636D51;
    ecx = memory<u32>(esp + 0x230);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x636D4Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x636D51u);  // SizedStoragePool_ReturnBlock
at636D51:
    ecx = 0;
    setLow(ecx, (memory<u8>(edi + 0x18) == u8(ecx)) ? 1 : 0);
    ecx = ecx * 4 - 1;
    memory<u32>(edi + 0x38) = ecx;
    ecx = memory<u32>(esp + 0xE6C);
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
    {0x630069, "auto_mixed", "sub_630069", enter_630069},
    {0x633251, "auto_mixed", "sub_633251", enter_633251},
};
const bool installed = install(rows);
}  // namespace
}
