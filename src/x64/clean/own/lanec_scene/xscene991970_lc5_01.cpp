// xscene991970_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene991970_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xscene991970_lc5 {
namespace {
// 991970
// to be polished: plain form, because: plain form asked for
void enter_991970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, 0x991150u, 0x991978u);
    eax = arg1;
    word8 = 0x20u;
    ecx = esi;
    memory<u32>(esi + 0x28) = eax;
    memory<u32>(esi + 0x2C) = 0;
    enter(c, entry - 8, 0x991610u, 0x99198Fu);
    { const u32 left = memory<u32>(esi + 0x28), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esi + 0x30) = u8(u8(eax));
    if (!zero) goto at9919A8;
    eax = memory<u32>(esi + 8);
    eax |= 4;
    word8 = 0;
    wordC = eax;
    ecx = esi;
    enter(c, entry - 0xC, 0x991000u, 0x9919A8u);  // std_ios_base_clear_00991000
at9919A8:
    if (part<u8>(arg2, 0) == 0) goto at9919BC;
    word8 = esi;
    enter(c, entry - 8, 0xBF5E73u, 0x9919B5u);
    esi = word4;
    c.esp = entry + 0xC; return;
at9919BC:
    memory<u32>(esi + 4) = 0;
    esi = word4;
    c.esp = entry + 0xC; return;
}

// 995690
// to be polished: plain form, because: plain form asked for
void enter_995690(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xCAD346u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x2ACu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = ecx;
    ebx = 0;
    ecx = ebp + 0x20;
    push(c, ebx);
    memory<u32>(esp + 0x78) = ebp;
    enter(c, esp, 0x427110u, 0x9956C6u);  // NativeStringVector_Resize
    ecx = ebp + 0x2C;
    push(c, ebx);
    enter(c, esp, 0x427110u, 0x9956CFu);  // NativeStringVector_Resize
    esi = 0;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = esi;
    ecx = 0;
    memory<u32>(esp + 0x2C4) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ecx;
    eax = memory<u32>(ebp + 8);
    edi = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u8>(esp + 0x2C4) = u8(1);
    memory<u32>(esp + 0x4C) = edi;
    if (less || zero) goto at995FF0;
at995703:
    eax = edi;
    eax = eax << 5;
    esi = eax + ebp + 0x38;
    push(c, ebx);
    push(c, esi);
    enter(c, esp, 0xA4D4BEu, 0x995713u);
    edx = edi + edi * 2;
    edx += edx;
    edx += edx;
    edx += edx;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(ebp + 4);
    setLow(ecx, (!zero) ? 1 : 0);
    memory<u8>(eax + edx + 0x12) = u8(u8(ecx));
    ecx = memory<u32>(ebp + 4);
    { const u8 left = memory<u8>(ecx + edx + 0x10), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    eax = ecx + edx;
    memory<u32>(esp + 0x2C) = edx;
    if (zero) goto at995E32;
    if (memory<u8>(eax + 0x11) != u8(ebx)) goto at995E32;
    edx = esp + 0x48;
    push(c, edx);
    push(c, ebx);
    push(c, esi);
    push(c, ebx);
    memory<u32>(esp + 0x58) = ebx;
    enter(c, esp, 0xA4D4B8u, 0x995756u);
    if (eax != 0x8007007Au) goto at995783;
    if (memory<u32>(esp + 0x48) > 0x100u) goto at995783;
    eax = esp + 0x48;
    push(c, eax);
    ecx = esp + 0xBC;
    push(c, ecx);
    push(c, esi);
    push(c, ebx);
    memory<u16>(esp + 0xC8) = u16(u16(ebx));
    enter(c, esp, 0xA4D4B8u, 0x995783u);
at995783:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x80;
    memory<u32>(esp + 0x80) = ebx;
    memory<u32>(esp + 0x84) = ebx;
    enter(c, esp, 0x41DD40u, 0x9957A1u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x7C);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x78);
    if (zero) goto at9957BF;
    edx = ebp + 1;
    push(c, edx);
    push(c, 0xD1D82Cu);
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x9957BCu);  // _memcpy
    esp += 0xCu;
at9957BF:
    eax = esp + 0xB8;
    push(c, eax);
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x2C8) = u8(2);
    enter(c, esp, 0x436630u, 0x9957DBu);  // NativeString_ConstructFromWideLowBytes
    ecx = esp + 0x78;
    push(c, ecx);
    edx = esp + 0xB4;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x2CC) = u8(3);
    enter(c, esp, 0x4261A0u, 0x9957F7u);  // NativeString_Concat
    esi = eax;
    eax = esp + 0x24;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(4);
    if (zero) goto at995831;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, 0x41DD40u, 0x995817u);  // NativeString_Resize
    if (memory<u32>(esi) == ebx) goto at995831;
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x28);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x99582Eu);  // _memcpy
    esp += 0xCu;
at995831:
    ecx = memory<u32>(esp + 0xB4);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(3);
    if (zero) goto at99585E;
    eax = memory<u32>(esp + 0xB0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x995857u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x99585Eu);  // SizedStoragePool_ReturnBlock
at99585E:
    ecx = memory<u32>(esp + 0xAC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(2);
    if (zero) goto at99588B;
    eax = memory<u32>(esp + 0xA8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x995884u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x99588Bu);  // SizedStoragePool_ReturnBlock
at99588B:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(1);
    if (zero) goto at9958AA;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x9958A3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x9958AAu);  // SizedStoragePool_ReturnBlock
at9958AA:
    push(c, ebx);
    push(c, ebx);
    ecx = esp + 0x24;
    enter(c, esp, 0x41DD40u, 0x9958B5u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at9958D0;
    ecx = memory<u32>(esp + 0x1C);
    push(c, ecx);
    push(c, 0xCE3A0Cu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x9958CDu);  // _memcpy
    esp += 0xCu;
at9958D0:
    push(c, 1);
    push(c, 1);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, 0x41DD40u, 0x9958E5u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at995903;
    edx = memory<u32>(esp + 0x30);
    edx += 1;
    push(c, edx);
    push(c, 0xCE3A70u);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x995900u);  // _memcpy
    esp += 0xCu;
at995903:
    push(c, 0xFFFFFFFFu);
    push(c, 1);
    push(c, 0xFFFFFFF6u);
    eax = esp + 0x3C;
    push(c, eax);
    esp -= 8;
    esi = esp;
    ecx = esp + 0x3C;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2DC) = u8(5);
    memory<u32>(esp + 0x80) = esp;
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    if (zero) goto at995955;
    edi = memory<u32>(esp + 0x3C);
    push(c, 1);
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x41DD40u, 0x99593Du);  // NativeString_Resize
    if (edi == ebx) goto at995955;
    eax = memory<u32>(esi);
    edx = memory<u32>(esp + 0x40);
    push(c, eax);
    eax = memory<u32>(esi + 4);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x995952u);  // _memcpy
    esp += 0xCu;
at995955:
    ebp = memory<u32>(esp + 0x8C);
    ecx = esp + 0xB8;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, 0x994770u, 0x99596Bu);  // ContentPath_Compose
    ecx = memory<u32>(0x109CEECu);
    push(c, eax);
    memory<u8>(esp + 0x2D8) = u8(6);
    enter(c, esp, 0xBE1890u, 0x99597Fu);  // VFS_MountSystemPath
    esi = eax;
    eax = memory<u32>(esp + 0xA4);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(5);
    if (zero) goto at9959AE;
    ecx = memory<u32>(esp + 0xA0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x9959A7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x9959AEu);  // SizedStoragePool_ReturnBlock
at9959AE:
    ecx = memory<u32>(esp + 0x34);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(1);
    if (zero) goto at9959D5;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x9959CEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x9959D5u);  // SizedStoragePool_ReturnBlock
at9959D5:
    memory<u32>(esp + 0x10) = ebx;
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x18) = ebx;
    push(c, 1);
    push(c, ebx);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x2CC) = u8(7);
    memory<u32>(esp + 0x48) = ebx;
    memory<u32>(esp + 0x4C) = ebx;
    enter(c, esp, 0x41DD40u, 0x9959FDu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == ebx) goto at995A1B;
    edx = memory<u32>(esp + 0x40);
    edx += 1;
    push(c, edx);
    push(c, 0xCE3A0Cu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x995A18u);  // _memcpy
    esp += 0xCu;
at995A1B:
    push(c, 1);
    push(c, ebx);
    ecx = esp + 0x40;
    memory<u8>(esp + 0x2CC) = u8(8);
    memory<u32>(esp + 0x40) = ebx;
    memory<u32>(esp + 0x44) = ebx;
    enter(c, esp, 0x41DD40u, 0x995A37u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebx) goto at995A55;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE3A0Cu);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x995A52u);  // _memcpy
    esp += 0xCu;
at995A55:
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x14);
    eax = esp + 0x10;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x48;
    push(c, ecx);
    eax = esp + 0x44;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0x2D4) = u8(9);
    enter(c, esp, edx, 0x995A77u);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(8);
    if (zero) goto at995A9E;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x995A97u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995A9Eu);  // SizedStoragePool_ReturnBlock
at995A9E:
    ecx = memory<u32>(esp + 0x44);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(7);
    if (zero) goto at995AC5;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x995ABEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995AC5u);  // SizedStoragePool_ReturnBlock
at995AC5:
    eax = memory<u32>(esp + 0x14);
    if (eax == ebx) goto at995C94;
    edi = memory<u32>(esp + 0x4C);
at995AD5:
    ecx = memory<u32>(esp + 0x10);
    eax = memory<u32>(ecx + eax * 8 - 4);
    if (eax != ebx) goto at995AE6;
    eax = 0xF8A308u;
at995AE6:
    push(c, eax);
    push(c, edi);
    push(c, 0xD1D820u);  // "%d    %s"
    enter(c, esp, 0x4254B0u, 0x995AF2u);
    eax = memory<u32>(esp + 0x20);
    edx = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(edx + eax * 8 - 4);
    esi = edx + eax * 8 - 4;
    esp += 0xCu;
    if (ecx == ebx) goto at995DBA;
    push(c, 0xCE3A0Cu);
    push(c, ecx);
    enter(c, esp, 0xBF9440u, 0x995B18u);  // _strstr
    esp += 8;
    if (eax == ebx) goto at995DB6;
    eax -= memory<u32>(esi);
    if (eax != ebx) goto at995DB6;
    ecx = memory<u32>(esp + 0x10);
    eax = memory<u32>(esp + 0x14);
    esi = ecx + eax * 8 - 4;
    ecx = memory<u32>(esi);
    if (ecx == ebx) goto at995B59;
    push(c, 0xD1D818u);  // ".mpkg"
    push(c, ecx);
    enter(c, esp, 0xBF9440u, 0x995B4Au);  // _strstr
    esp += 8;
    if (eax != ebx) goto at995DA9;
    eax = memory<u32>(esp + 0x14);
at995B59:
    ecx |= 0xFFFFFFFFu;
at995B5C:
    edx = memory<u32>(esp + 0x10);
    edx = memory<u32>(edx + eax * 8 - 8);
    edx += 0xFFFFFFFBu;
    if (ecx != edx) goto at995DBA;
    ecx = memory<u32>(esp + 0x10);
    ecx = ecx + eax * 8 - 8;
    eax = memory<u32>(ecx);
    push(c, 7);
    eax += 0xFFFFFFF4u;
    push(c, eax);
    edx = esp + 0x98;
    push(c, edx);
    enter(c, esp, 0x469840u, 0x995B8Cu);  // NativeString_Substring
    esi = eax;
    eax = memory<u32>(ebp + 4);
    ecx = memory<u32>(esp + 0x2C);
    edi = eax + ecx + 8;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(0xAu);
    if (zero) goto at995BC8;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x41DD40u, 0x995BB1u);  // NativeString_Resize
    if (memory<u32>(esi) == ebx) goto at995BC8;
    eax = memory<u32>(edi);
    edx = memory<u32>(esi + 4);
    push(c, eax);
    eax = memory<u32>(edi + 4);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x995BC5u);  // _memcpy
    esp += 0xCu;
at995BC8:
    ecx = memory<u32>(esp + 0x94);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(7);
    if (zero) goto at995BF5;
    eax = memory<u32>(esp + 0x90);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x995BEEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995BF5u);  // SizedStoragePool_ReturnBlock
at995BF5:
    ecx = memory<u32>(esp + 0x10);
    edx = memory<u32>(esp + 0x14);
    esi = ecx + edx * 8 - 8;
    eax = esp + 0x1C;
    if (eax == esi) goto at995C31;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, 0x41DD40u, 0x995C17u);  // NativeString_Resize
    if (memory<u32>(esi) == ebx) goto at995C31;
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x20);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x995C2Eu);  // _memcpy
    esp += 0xCu;
at995C31:
    push(c, 0xCE3A70u);
    ecx = esp + 0x8C;
    enter(c, esp, 0x41E870u, 0x995C42u);  // NativeString_Assign
    push(c, 0xFFFFFFFFu);
    push(c, ebx);
    push(c, 0xFFFFFFF6u);
    ecx = esp + 0x94;
    push(c, ecx);
    ecx = memory<u32>(0x109CEECu);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u8>(esp + 0x2D8) = u8(0xBu);
    enter(c, esp, 0xBE1890u, 0x995C67u);  // VFS_MountSystemPath
    eax = memory<u32>(esp + 0x8C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(7);
    if (zero) goto at995C94;
    ecx = memory<u32>(esp + 0x88);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x995C8Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995C94u);  // SizedStoragePool_ReturnBlock
at995C94:
    ecx = memory<u32>(esp + 0x2C);
    eax = memory<u32>(ebp + 4);
    eax += ecx;
    { const u32 left = memory<u32>(eax + 8), right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = eax + 8;
    if (!zero) goto at995DFF;
    eax = memory<u32>(eax + 4);
    if (eax != ebx) goto at995CB5;
    eax = 0xF8A308u;
at995CB5:
    push(c, eax);
    push(c, 0xD1D804u);  // "Damaged content %s"
    enter(c, esp, 0x4254B0u, 0x995CC0u);
    edx = memory<u32>(ebp + 4);
    esi = memory<u32>(esp + 0x34);
    esp += 8;
    push(c, 0xCE3A70u);
    ecx = esp + 0x84;
    memory<u8>(edx + esi + 0x12) = u8(1);
    enter(c, esp, 0x41E870u, 0x995CE0u);  // NativeString_Assign
    eax = esp + 0x80;
    push(c, eax);
    esp -= 8;
    memory<u32>(esp + 0x74) = esp;
    edi = esp;
    esp -= 8;
    edx = esp + 0xCC;
    ecx = esp;
    memory<u32>(esp + 0x7C) = esp;
    push(c, edx);
    memory<u8>(esp + 0x2DC) = u8(0xCu);
    enter(c, esp, 0x436630u, 0x995D0Fu);  // NativeString_ConstructFromWideLowBytes
    push(c, edi);
    ecx = ebp;
    enter(c, esp, 0x994770u, 0x995D17u);  // ContentPath_Compose
    eax = esp + 0xA4;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, 0x994770u, 0x995D26u);  // ContentPath_Compose
    ecx = memory<u32>(0x109CEECu);
    push(c, eax);
    memory<u8>(esp + 0x2CC) = u8(0xDu);
    enter(c, esp, 0xBE0750u, 0x995D3Au);  // UnmountNativeVfsName
    eax = memory<u32>(esp + 0x9C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(0xCu);
    if (zero) goto at995D67;
    ecx = memory<u32>(esp + 0x98);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x995D60u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995D67u);  // SizedStoragePool_ReturnBlock
at995D67:
    ecx = memory<u32>(esp + 0x84);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(7);
    if (zero) goto at995D94;
    eax = memory<u32>(esp + 0x80);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x995D8Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995D94u);  // SizedStoragePool_ReturnBlock
at995D94:
    ecx = memory<u32>(ebp + 4);
    edx = ecx + esi + 8;
    ecx = memory<u32>(0x109CEECu);
    push(c, edx);
    enter(c, esp, 0xBDD020u, 0x995DA7u);  // VFS_RemoveContentPackageName
    goto at995E0B;
at995DA9:
    eax -= memory<u32>(esi);
    ecx = eax;
    eax = memory<u32>(esp + 0x14);
    goto at995B5C;
at995DB6:
    eax = memory<u32>(esp + 0x14);
at995DBA:
    if (eax == ebx) goto at995C94;
    ecx = memory<u32>(esp + 0x10);
    ecx = memory<u32>(ecx + eax * 8 - 4);
    if (ecx == ebx) goto at995DED;
    edx = memory<u32>(esp + 0x10);
    eax = memory<u32>(edx + eax * 8 - 8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x995DE2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995DE9u);  // SizedStoragePool_ReturnBlock
    eax = memory<u32>(esp + 0x14);
at995DED:
    { const u32 left = eax, right = 1, result = u32(left - right); eax = result; zero = result == 0; }
    memory<u32>(esp + 0x14) = eax;
    if (!zero) goto at995AD5;
    goto at995C94;
at995DFF:
    push(c, ecx);
    ecx = memory<u32>(0x109CEECu);
    enter(c, esp, 0xBDEF80u, 0x995E0Bu);  // VfsManager_RegisterLuaScriptSuffix
at995E0B:
    push(c, ebx);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x2C8) = u8(1);
    enter(c, esp, 0x427110u, 0x995E1Du);  // NativeStringVector_Resize
    eax = memory<u32>(esp + 0x10);
    push(c, eax);
    enter(c, esp, 0xBF6989u, 0x995E27u);  // _free_00bf6989
    edx = memory<u32>(esp + 0x30);
    ebp = memory<u32>(esp + 0x78);
    esp += 4;
at995E32:
    ecx = memory<u32>(ebp + 4);
    { const u8 left = memory<u8>(ecx + edx + 0x10), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    eax = ecx + edx;
    if (zero) goto at995E4A;
    if (memory<u8>(eax + 0x12) != u8(ebx)) goto at995E4A;
    ecx = 1;
    goto at995E4C;
at995E4A:
    ecx = 0;
at995E4C:
    memory<u8>(eax + 0x11) = u8(u8(ecx));
    eax = memory<u32>(ebp + 4);
    { const u8 left = memory<u8>(eax + edx + 0x11), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    push(c, 1);
    if (zero) goto at995F0A;
    esi = memory<u32>(esp + 0x28);
    push(c, esi);
    ecx = esp + 0x58;
    memory<u32>(esp + 0x58) = ebx;
    memory<u32>(esp + 0x5C) = ebx;
    enter(c, esp, 0x41DD40u, 0x995E74u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x50);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(esp + 0x54);
    if (zero) goto at995E8F;
    ecx = memory<u32>(esp + 0x28);
    push(c, edi);
    push(c, ecx);
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x995E8Cu);  // _memcpy
    esp += 0xCu;
at995E8F:
    edx = esp + 0x50;
    push(c, edx);
    ecx = ebp + 0x20;
    memory<u8>(esp + 0x2C8) = u8(0xEu);
    enter(c, esp, 0x4CDC20u, 0x995EA4u);  // NativeStringVector_Append
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(1);
    if (zero) goto at995EC3;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x995EBCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995EC3u);  // SizedStoragePool_ReturnBlock
at995EC3:
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x60;
    memory<u32>(esp + 0x60) = ebx;
    memory<u32>(esp + 0x64) = ebx;
    enter(c, esp, 0x41DD40u, 0x995EDBu);  // NativeString_Resize
    { const u32 left = memory<u32>(esp + 0x1C), right = ebx, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(esp + 0x5C);
    edi = memory<u32>(esp + 0x58);
    if (zero) goto at995EF8;
    ecx = memory<u32>(esp + 0x20);
    push(c, edi);
    push(c, ecx);
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x995EF5u);  // _memcpy
    esp += 0xCu;
at995EF8:
    edx = esp + 0x58;
    memory<u8>(esp + 0x2C4) = u8(0xFu);
    push(c, edx);
    goto at995FAD;
at995F0A:
    push(c, ebx);
    ecx = esp + 0x68;
    memory<u32>(esp + 0x68) = ebx;
    memory<u32>(esp + 0x6C) = ebx;
    enter(c, esp, 0x41DD40u, 0x995F1Cu);  // NativeString_Resize
    esi = memory<u32>(esp + 0x64);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x60);
    if (zero) goto at995F3A;
    eax = edi + 1;
    push(c, eax);
    push(c, 0xCE3A0Cu);
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x995F37u);  // _memcpy
    esp += 0xCu;
at995F3A:
    ecx = esp + 0x60;
    push(c, ecx);
    ecx = ebp + 0x20;
    memory<u8>(esp + 0x2C8) = u8(0x10u);
    enter(c, esp, 0x4CDC20u, 0x995F4Fu);  // NativeStringVector_Append
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(1);
    if (zero) goto at995F6E;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x995F67u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995F6Eu);  // SizedStoragePool_ReturnBlock
at995F6E:
    push(c, 1);
    push(c, ebx);
    ecx = esp + 0x74;
    memory<u32>(esp + 0x74) = ebx;
    memory<u32>(esp + 0x78) = ebx;
    enter(c, esp, 0x41DD40u, 0x995F82u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x70);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x6C);
    if (zero) goto at995FA0;
    edx = edi + 1;
    push(c, edx);
    push(c, 0xCE3A0Cu);
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0x995F9Du);  // _memcpy
    esp += 0xCu;
at995FA0:
    eax = esp + 0x6C;
    memory<u8>(esp + 0x2C4) = u8(0x11u);
    push(c, eax);
at995FAD:
    ecx = ebp + 0x2C;
    enter(c, esp, 0x4CDC20u, 0x995FB5u);  // NativeStringVector_Append
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x2C4) = u8(1);
    if (zero) goto at995FD4;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x995FCDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x995FD4u);  // SizedStoragePool_ReturnBlock
at995FD4:
    edi = memory<u32>(esp + 0x4C);
    edi += 1;
    { const u32 left = edi, right = memory<u32>(ebp + 8), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (less) goto at995703;
    ecx = memory<u32>(esp + 0x20);
    esi = memory<u32>(esp + 0x28);
at995FF0:
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(ebp + 0x1C) = u8(u8(ebx));
    memory<u8>(esp + 0x2C4) = u8(u8(ebx));
    if (zero) goto at996015;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x99600Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x996015u);  // SizedStoragePool_ReturnBlock
at996015:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C4) = 0xFFFFFFFFu;
    if (zero) goto at99603B;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0x996034u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x99603Bu);  // SizedStoragePool_ReturnBlock
at99603B:
    ecx = memory<u32>(esp + 0x2BC);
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
    {0x991970, "lanec_scene", "std_basic_ios_init", enter_991970},
    {0x995690, "lanec_scene", "DownloadManager_ScanContentFolder", enter_995690},
};
const bool installed = install(rows);
}  // namespace
}
