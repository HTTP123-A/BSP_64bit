// xaia2cdd0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia2cdd0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xaia2cdd0_lc5 {
namespace {
// A2CDD0
// to be polished: plain form, because: plain form asked for
void enter_A2CDD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFC0u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xCB2789u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x1A4u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    eax = memory<u32>(edi + 0x560C);
    ebp = 0;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x60) = edi;
    if (zero) goto atA2D427;
    if (memory<u32>(eax + 0x5644) == ebp) goto atA2D427;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    memory<u32>(esp + 0x1BC) = ebp;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x30) = ebp;
    push(c, 0xD23064u);
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x1C0) = u8(1);
    enter(c, esp, 0x41E870u, 0xA2CE44u);  // NativeString_Assign
    eax = memory<u32>(edi + 0x560C);
    eax = memory<u32>(eax + 0x5658);
    push(c, eax);
    ecx = esp + 0x68;
    memory<u8>(esp + 0x1C0) = u8(2);
    enter(c, esp, 0x4260B0u, 0xA2CE62u);  // NativeString_FromInt
    setLow(ebx, 3);
    push(c, eax);
    edx = 0xD2305Cu;  // " -- "
    ecx = esp + 0x44;
    memory<u8>(esp + 0x1C0) = u8(u8(ebx));
    enter(c, esp, 0x43C130u, 0xA2CE7Au);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x48;
    push(c, ecx);
    edx = esp + 0x58;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x1C4) = u8(4);
    enter(c, esp, 0x4261A0u, 0xA2CE93u);  // NativeString_Concat
    esi = eax;
    eax = esp + 0x34;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(5);
    if (zero) goto atA2CECD;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x3C;
    enter(c, esp, 0x41DD40u, 0xA2CEB3u);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto atA2CECD;
    ecx = memory<u32>(esp + 0x34);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(esp + 0x38);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA2CECAu);  // _memcpy
    esp += 0xCu;
atA2CECD:
    ecx = memory<u32>(esp + 0x58);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(4);
    if (zero) goto atA2CEF4;
    eax = memory<u32>(esp + 0x54);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA2CEEDu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2CEF4u);  // SizedStoragePool_ReturnBlock
atA2CEF4:
    ecx = memory<u32>(esp + 0x44);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(u8(ebx));
    if (zero) goto atA2CF1A;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA2CF13u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2CF1Au);  // SizedStoragePool_ReturnBlock
atA2CF1A:
    ecx = memory<u32>(esp + 0x68);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(2);
    if (zero) goto atA2CF41;
    eax = memory<u32>(esp + 0x64);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA2CF3Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2CF41u);  // SizedStoragePool_ReturnBlock
atA2CF41:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(1);
    if (zero) goto atA2CF68;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA2CF61u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2CF68u);  // SizedStoragePool_ReturnBlock
atA2CF68:
    ecx = memory<u32>(edi + 0x560C);
    memory<u32>(esp + 0x50) = ebp;
    enter(c, esp, 0xA10C20u, 0xA2CF77u);  // AiGroup_LeaderPoint
    { const u32 left = memory<u32>(edi + 0x5600), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x64) = ebp;
    if (less || zero) goto atA2D32F;
    ebp = edi + 0xA8;
    memory<u32>(esp + 0x3C) = ebp;
atA2CF91:
    eax = memory<u32>(edi + 0x5608);
    if (eax == 0) goto atA2CFB9;
    if (memory<u32>(ebp) == 0) goto atA2CFB9;
    if (s32(eax) > 1) goto atA2CFAC;
    if (memory<u8>(ebp - 4) == 0) goto atA2CFB9;
atA2CFAC:
    enter(c, esp, 0xA2C050u, 0xA2CFB1u);  // AiDebug_DefaultTextStyle
    ecx = memory<u32>(ebp);
    enter(c, esp, 0xA10C20u, 0xA2CFB9u);  // AiGroup_LeaderPoint
atA2CFB9:
    eax = memory<u32>(edi + 0x5604);
    if (s32(eax) <= 0) goto atA2CFCD;
    if (s32(memory<u32>(esp + 0x50)) >= s32(eax)) goto atA2D327;
atA2CFCD:
    setLow(edx, memory<u8>(ebp - 4));
    if (u8(edx) != 0) goto atA2CFD9;
    memory<u32>(esp + 0x50) += 1;
atA2CFD9:
    eax = memory<u32>(ebp);
    edi = 0;
    if (eax == edi) goto atA2CFEA;
    ecx = memory<u32>(eax + 0x5658);
    goto atA2CFEC;
atA2CFEA:
    ecx = 0;
atA2CFEC:
    { const u8 result = u8(u8(edx)); zero = result == 0; }
    eax = 0xD23058u;
    if (!zero) goto atA2CFFA;
    eax = 0xCE3A0Cu;
atA2CFFA:
    fpu.push(memory<float>(ebp - 0xA8));
    esp -= 8;
    memory<double>(esp) = fpu.pop();
    push(c, ecx);
    push(c, eax);
    ecx = esp + 0x90;
    push(c, 0xD23048u);  // "%s%d :  %.3f "
    push(c, ecx);
    enter(c, esp, 0xBF7A6Au, 0xA2D01Au);  // _sprintf
    eax = esp + 0x98;
    esp += 0x18u;
    memory<u32>(esp + 0x54) = edi;
    memory<u32>(esp + 0x58) = edi;
    edx = eax + 1;
atA2D030:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA2D030;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x5C;
    enter(c, esp, 0x41DD40u, 0xA2D047u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x58);
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x54);
    if (zero) goto atA2D068;
    edx = edi + 1;
    push(c, edx);
    eax = esp + 0x84;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0xA2D065u);  // _memcpy
    esp += 0xCu;
atA2D068:
    push(c, 1);
    push(c, edi);
    ecx = esp + 0x34;
    memory<u8>(esp + 0x1C4) = u8(6);
    enter(c, esp, 0x41DD40u, 0xA2D07Cu);  // NativeString_Resize
    if (edi == 0) goto atA2D093;
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x30);
    push(c, ecx);
    push(c, esi);
    push(c, edx);
    enter(c, esp, 0xBF7680u, 0xA2D090u);  // _memcpy
    esp += 0xCu;
atA2D093:
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(1);
    if (zero) goto atA2D0B2;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0xA2D0ABu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2D0B2u);  // SizedStoragePool_ReturnBlock
atA2D0B2:
    if (s32(memory<u32>(ebp - 8)) <= 1) goto atA2D229;
    eax = ebp - 0x68;
    push(c, eax);
    ecx = esp + 0x74;
    enter(c, esp, 0x41E870u, 0xA2D0C9u);  // NativeString_Assign
    esi = memory<u32>(esp + 0x70);
    { const u32 result = u32(esi); zero = result == 0; }
    edi = memory<u32>(esp + 0x74);
    memory<u8>(esp + 0x1BC) = u8(7);
    if (zero) goto atA2D107;
    ebp = memory<u32>(esp + 0x2C);
    ecx = ebp;
    edx = esi + ecx;
    push(c, 1);
    push(c, edx);
    ecx = esp + 0x34;
    enter(c, esp, 0x41DD40u, 0xA2D0F2u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    push(c, esi);
    eax += ebp;
    push(c, edi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA2D100u);  // _memcpy
    ebp = memory<u32>(esp + 0x48);
    esp += 0xCu;
atA2D107:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(1);
    if (zero) goto atA2D126;
    push(c, 1);
    eax = esi + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0xA2D11Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2D126u);  // SizedStoragePool_ReturnBlock
atA2D126:
    eax = 1;
    { const u32 left = memory<u32>(ebp - 8), right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x6C) = eax;
    if (less || zero) goto atA2D229;
    ecx = ebp - 0x62;
    ebx = ebp - 0xA4;
    memory<u32>(esp + 0x5C) = ecx;
atA2D145:
    edx = memory<u32>(esp + 0x5C);
    fpu.push(memory<float>(ebx));
    push(c, edx);
    esp -= 8;
    memory<double>(esp) = fpu.pop();
    eax = esp + 0x8C;
    push(c, 0xD23040u);  // "%.3f%s"
    push(c, eax);
    enter(c, esp, 0xBF7A6Au, 0xA2D164u);  // _sprintf
    esp += 0x14u;
    edi = 0;
    eax = esp + 0x80;
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x4C) = edi;
    edx = eax + 1;
    goto atA2D180;
atA2D180:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA2D180;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x41DD40u, 0xA2D197u);  // NativeString_Resize
    esi = memory<u32>(esp + 0x4C);
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x48);
    if (zero) goto atA2D1B8;
    ecx = edi + 1;
    push(c, ecx);
    edx = esp + 0x84;
    push(c, edx);
    push(c, esi);
    enter(c, esp, 0xBF7680u, 0xA2D1B5u);  // _memcpy
    esp += 0xCu;
atA2D1B8:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(8);
    if (zero) goto atA2D1EE;
    ebp = memory<u32>(esp + 0x2C);
    eax = ebp;
    ecx = edi + eax;
    push(c, 1);
    push(c, ecx);
    ecx = esp + 0x34;
    enter(c, esp, 0x41DD40u, 0xA2D1D9u);  // NativeString_Resize
    edx = memory<u32>(esp + 0x30);
    push(c, edi);
    edx += ebp;
    push(c, esi);
    push(c, edx);
    enter(c, esp, 0xBF7680u, 0xA2D1E7u);  // _memcpy
    ebp = memory<u32>(esp + 0x48);
    esp += 0xCu;
atA2D1EE:
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(1);
    if (zero) goto atA2D20D;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, 0x419CC0u, 0xA2D206u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2D20Du);  // SizedStoragePool_ReturnBlock
atA2D20D:
    eax = memory<u32>(esp + 0x6C);
    memory<u32>(esp + 0x5C) += 6;
    eax += 1;
    ebx += 4;
    { const u32 left = eax, right = memory<u32>(ebp - 8), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x6C) = eax;
    if (less) goto atA2D145;
atA2D229:
    eax = 0;
    push(c, 1);
    push(c, 1);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = eax;
    memory<u32>(esp + 0x4C) = eax;
    enter(c, esp, 0x41DD40u, 0xA2D240u);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x44);
    if (ebx == 0) goto atA2D25E;
    eax = memory<u32>(esp + 0x40);
    eax += 1;
    push(c, eax);
    push(c, 0xCE4390u);
    push(c, ebx);
    enter(c, esp, 0xBF7680u, 0xA2D25Bu);  // _memcpy
    esp += 0xCu;
atA2D25E:
    ecx = esp + 0x40;
    push(c, ecx);
    edx = esp + 0x7C;
    push(c, edx);
    ecx = esp + 0x34;
    memory<u8>(esp + 0x1C4) = u8(9);
    enter(c, esp, 0x4261A0u, 0xA2D279u);  // NativeString_Concat
    edi = eax;
    esi = memory<u32>(edi);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(0xAu);
    if (zero) goto atA2D2B6;
    ebp = memory<u32>(esp + 0x34);
    eax = ebp;
    ecx = esi + eax;
    push(c, 1);
    push(c, ecx);
    ecx = esp + 0x3C;
    enter(c, esp, 0x41DD40u, 0xA2D29Eu);  // NativeString_Resize
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x38);
    push(c, esi);
    push(c, edx);
    eax += ebp;
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xA2D2AFu);  // _memcpy
    ebp = memory<u32>(esp + 0x48);
    esp += 0xCu;
atA2D2B6:
    ecx = memory<u32>(esp + 0x7C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(9);
    if (zero) goto atA2D2DD;
    eax = memory<u32>(esp + 0x78);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA2D2D6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2D2DDu);  // SizedStoragePool_ReturnBlock
atA2D2DD:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(1);
    if (zero) goto atA2D300;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, 0x419CC0u, 0xA2D2F9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2D300u);  // SizedStoragePool_ReturnBlock
atA2D300:
    eax = memory<u32>(esp + 0x64);
    ecx = memory<u32>(esp + 0x60);
    eax += 1;
    ebp += 0xACu;
    { const u32 left = eax, right = memory<u32>(ecx + 0x5600), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x64) = eax;
    memory<u32>(esp + 0x3C) = ebp;
    edi = ecx;
    if (less) goto atA2CF91;
atA2D327:
    ebp = 0;
    { const u32 left = memory<u32>(edi + 0x5600), right = ebp, result = u32(left - right); zero = result == 0; }
atA2D32F:
    if (zero) goto atA2D36B;
    if ((memory<u8>(0xF8AA94u) & 1) != 0) goto atA2D3A6;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(0xF8AA94u) |= 1;
    memory<u32>(0xF8AA84u) = x0.u[0];
    memory<u32>(0xF8AA88u) = x0.u[0];
    memory<u32>(0xF8AA8Cu) = x0.u[0];
    memory<u32>(0xF8AA90u) = x0.u[0];
    goto atA2D3A6;
atA2D36B:
    if ((memory<u8>(0xF8AAE4u) & 1) != 0) goto atA2D3A6;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    memory<u32>(0xF8AAE4u) |= 1;
    memory<u32>(0xF8AAD4u) = x0.u[0];
    memory<u32>(0xF8AAD8u) = x0.u[0];
    memory<u32>(0xF8AADCu) = x1.u[0];
    memory<u32>(0xF8AAE0u) = x0.u[0];
atA2D3A6:
    eax = memory<u32>(edi + 0x560C);
    if (memory<u32>(eax + 0x5644) == ebp) goto atA2D3D6;
    ecx = memory<u32>(eax + 0x5640);
    esi = memory<u32>(ecx);
    if (esi != ecx) goto atA2D3C5;
    enter(c, esp, 0xBF6713u, 0xA2D3C5u);  // LIBCRT_unmatched_00bf6713
atA2D3C5:
    ecx = memory<u32>(esi + 8);
    if (memory<u8>(ecx + 0xC8) != 0) goto atA2D3D6;
    enter(c, esp, 0x414DB0u, 0xA2D3D6u);  // EntityPose_RefreshWorld
atA2D3D6:
    ecx = memory<u32>(esp + 0x30);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1BC) = u8(0);
    if (zero) goto atA2D3FD;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0xA2D3F6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2D3FDu);  // SizedStoragePool_ReturnBlock
atA2D3FD:
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1BC) = 0xFFFFFFFFu;
    if (zero) goto atA2D427;
    edx = memory<u32>(esp + 0x34);
    push(c, 1);
    edx += 1;
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0xA2D420u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA2D427u);  // SizedStoragePool_ReturnBlock
atA2D427:
    ecx = memory<u32>(esp + 0x1B4);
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
    {0xA2CDD0, "lanec_ai", "AiDebug_GroupTargetText", enter_A2CDD0},
};
const bool installed = install(rows);
}  // namespace
}
