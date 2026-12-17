// xmenuaa0020b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenuaa0020b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenuaa0020b {
namespace {
// AA0020
// to be polished: plain form, because: plain form asked for
void enter_AA0020(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_Localization_ParseTableFile);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    eax = 0x4F88u;
    memory<u32>(x32::g_fs) = esp;
    esp -= eax;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    memory<u32>(esp + 0x40) = ecx;
    eax = 0;
    memory<u32>(esp + 0x4FA0) = eax;
    memory<u32>(esp + 0x2C) = eax;
    memory<u32>(esp + 0x30) = eax;
    memory<u32>(esp + 0x34) = eax;
    eax = esp + 0x2C;
    push(c, eax);
    ecx = esp + 0x4FAC;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    memory<u8>(esp + 0x4FA8) = u8(1);
    enter(c, esp, game::exe::fn::script::BSP_VfsManager_AppendLuaScriptOverrides, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x5C);  // VfsManager_AppendLuaScriptOverrides
    edx = esp + 0x4FA8;
    push(c, edx);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::stringArray::append, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x6D);  // NativeStringVector_Append
    eax = memory<u32>(esp + 0x2C);
    ecx = memory<u32>(esp + 0x30);
    ecx = eax + ecx * 8;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x28) = ecx;
    if (zero) goto atAA036B;
    goto atAA00B0;
atAA00B0:
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    ebx = 0;
    memory<u32>(esp + 0x14) = ebx;
    edx = memory<u32>(ecx);
    push(c, 2);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    memory<u32>(esp + 0x2C) = 1;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0xB2);
    ecx = eax;
    memory<u32>(esp + 0x38) = eax;
    enter(c, esp, game::exe::fn::scene::toMemory, game::exe::fn::other::BSP_Localization_ParseTableFile + 0xBD);  // Stream_ConvertToMemory
    ebp = eax;
atAA00E0:
    eax = memory<u32>(esp + 0x24);
    edi = 1;
    eax -= edi;
    if (eax == 0) goto atAA02C0;
    eax -= edi;
    if (eax == 0) goto atAA0282;
    eax -= edi;
    if (eax != 0) goto atAA00E0;
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx + 0x40);
    eax = esp + 0x14;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_Localization_ParseTableFile + 0xEC);
    { const u16 left = u16(eax), right = 0xD00u, result = u16(left - right); zero = result == 0; }
    ecx = memory<u32>(esp + 0x10);
    ecx = esp + ecx * 2 + 0x178;
    memory<u16>(ecx) = u16(u16(eax));
    if (!zero) goto atAA02B7;
    if (memory<u16>(ecx - 2) != 0xA00u) goto atAA02B7;
    memory<u32>(esp + 0x24) = edi;
    edi = esp + 0x48;
    memory<u16>(ecx) = u16(u16(ebx));
    memory<u16>(ecx - 2) = u16(u16(ebx));
    memory<u32>(esp + 0x10) = ebx;
    edi += 0xFFFFFFFFu;
atAA0146:
    setLow(eax, memory<u8>(edi + 1));
    edi += 1;
    if (u8(eax) != 0) goto atAA0146;
    setWord(eax, memory<u16>(game::exe::var::strings::dot));
    memory<u16>(edi) = u16(u16(eax));
    eax = esp + 0xE0;
    edx = eax;
atAA0162:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atAA0162;
    edi = esp + 0x48;
    eax -= edx;
    edi += 0xFFFFFFFFu;
atAA0174:
    setLow(ecx, memory<u8>(edi + 1));
    edi += 1;
    if (u8(ecx) != 0) goto atAA0174;
    ecx = eax;
    ecx = ecx >> 2;
    esi = edx;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = eax;
    ecx &= 3;
    eax = esp + 0x48;
    for (; ecx; --ecx) { memory<u8>(edi) = memory<u8>(esi); edi += 1; esi += 1; }
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    edx = eax + 1;
    ecx = ecx;
atAA01A0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atAA01A0;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x197);  // NativeString_Resize
    edi = memory<u32>(esp + 0x1C);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(esp + 0x18);
    if (zero) goto atAA01D5;
    ecx = ebx + 1;
    push(c, ecx);
    edx = esp + 0x4C;
    push(c, edx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x1B2);  // _memcpy
    esp += 0xCu;
atAA01D5:
    ecx = memory<u32>(esp + 0x40);
    eax = esp + 0x18;
    push(c, eax);
    ecx += 0x14u;
    memory<u8>(esp + 0x4FA4) = u8(2);
    enter(c, esp, game::exe::fn::other::BSP_StringMap_InsertOrGet, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x1CE);  // StringMap_InsertOrGet
    esi = eax;
    eax = esp + 0x178;
    edx = eax + 2;
    ebx = ebx;
atAA0200:
    setWord(ecx, memory<u16>(eax));
    eax += 2;
    if (u16(ecx) != 0) goto atAA0200;
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    push(c, 1);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::resizeWide, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x1F9);  // WideString_Resize
    edx = memory<u32>(esi + 4);
    if (edx == 0) goto atAA0238;
    ecx = esp + 0x178;
atAA0227:
    eax = memory<u16>(ecx);
    memory<u16>(edx) = u16(u16(eax));
    ecx += 2;
    edx += 2;
    if (u16(eax) != 0) goto atAA0227;
atAA0238:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x4FA0) = u8(1);
    if (zero) goto atAA0257;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x230);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x237);  // SizedStoragePool_ReturnBlock
atAA0257:
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x30);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x241);
    edi = edx;
    edx = memory<u32>(ebp);
    esi = eax;
    eax = memory<u32>(edx + 0x20);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x24F);
    if (eax != esi) goto atAA027B;
    if (edx == edi) goto atAA0327;
atAA027B:
    ebx = 0;
    goto atAA00E0;
atAA0282:
    esi = memory<u32>(esp + 0x10);
    edx = memory<u32>(ebp);
    edx = memory<u32>(edx + 0x24);
    eax = esp + 0x14;
    push(c, eax);
    push(c, edi);
    esi = esp + esi + 0xE8;
    push(c, esi);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x27E);
    if (memory<u8>(esi) != 0x20u) goto atAA02B7;
    memory<u32>(esp + 0x24) = 3;
    memory<u8>(esi) = u8(0);
    memory<u32>(esp + 0x10) = ebx;
    goto atAA00E0;
atAA02B7:
    memory<u32>(esp + 0x10) += edi;
    goto atAA00E0;
atAA02C0:
    esi = memory<u32>(esp + 0x10);
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x24);
    ecx = esp + 0x14;
    push(c, ecx);
    push(c, 1);
    esi = esp + esi + 0x50;
    push(c, esi);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x2BA);
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x30);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x2C4);
    ebx = eax;
    eax = memory<u32>(ebp);
    edi = edx;
    edx = memory<u32>(eax + 0x20);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x2D2);
    { const u32 left = edx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (!carry && !zero) goto atAA0327;
    if (carry) goto atAA02FC;
    if (eax >= ebx) goto atAA0327;
atAA02FC:
    if (memory<u8>(esi) != 0x20u) goto atAA031B;
    memory<u32>(esp + 0x24) = 2;
    memory<u8>(esi) = u8(0);
    memory<u32>(esp + 0x10) = 0;
    ebx = 0;
    goto atAA00E0;
atAA031B:
    memory<u32>(esp + 0x10) += 1;
    ebx = 0;
    goto atAA00E0;
atAA0327:
    edi = memory<u32>(game::exe::var::imports::interlockedDecrement);
    eax = ebp + 4;
    push(c, eax);
    enter(c, esp, edi, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x313);
    if (eax != 0) goto atAA0340;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x320);
atAA0340:
    esi = memory<u32>(esp + 0x38);
    ecx = esi + 4;
    push(c, ecx);
    enter(c, esp, edi, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x32A);
    if (eax != 0) goto atAA0356;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x336);
atAA0356:
    eax = memory<u32>(esp + 0x20);
    eax += 8;
    { const u32 left = eax, right = memory<u32>(esp + 0x28), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (!zero) goto atAA00B0;
atAA036B:
    if (memory<u8>(esp + 0x4FB4) != 0) goto atAA060E;
    ebx = memory<u32>(esp + 0x40);
    esi = memory<u32>(ebx + 0x4028);
    ebx += 0x4020u;
    { const u32 left = memory<u32>(ebx + 4), right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x28) = ebx;
    if (carry || zero) goto atAA0397;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x377);  // LIBCRT_unmatched_00bf6713
atAA0397:
    edi = memory<u32>(ebx + 4);
    if (edi <= memory<u32>(ebx + 8)) goto atAA03A4;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x384);  // LIBCRT_unmatched_00bf6713
atAA03A4:
    if (edi == esi) goto atAA03C8;
    eax = memory<u32>(ebx + 8);
    eax -= esi;
    eax = u32(s32(eax) >> 1);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax + eax;
    ebp = ecx + edi;
    if (less || zero) goto atAA03C5;
    push(c, ecx);
    push(c, esi);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memmove_s, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x3A2);  // _memmove_s
    esp += 0x10u;
atAA03C5:
    memory<u32>(ebx + 8) = ebp;
atAA03C8:
    ebp = memory<u32>(esp + 0x40);
    esi = memory<u32>(ebp + 0x4038);
    ebp += 0x4030u;
    if (memory<u32>(ebp + 4) <= esi) goto atAA03E2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x3C2);  // LIBCRT_unmatched_00bf6713
atAA03E2:
    edi = memory<u32>(ebp + 4);
    if (edi <= memory<u32>(ebp + 8)) goto atAA03EF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x3CF);  // LIBCRT_unmatched_00bf6713
atAA03EF:
    if (edi == esi) goto atAA0413;
    eax = memory<u32>(ebp + 8);
    eax -= esi;
    eax = u32(s32(eax) >> 1);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax + eax;
    ebx = ecx + edi;
    if (less || zero) goto atAA0410;
    push(c, ecx);
    push(c, esi);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memmove_s, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x3ED);  // _memmove_s
    esp += 0x10u;
atAA0410:
    memory<u32>(ebp + 8) = ebx;
atAA0413:
    eax = 0;
    push(c, 1);
    push(c, 1);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x40A);  // NativeString_Resize
    edi = memory<u32>(esp + 0x1C);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(esp + 0x18);
    if (zero) goto atAA0448;
    ecx = ebx + 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_CEB488);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x425);  // _memcpy
    esp += 0xCu;
atAA0448:
    esi = memory<u32>(game::exe::var::mission::fileSystem);
    edx = esp + 0x18;
    push(c, edx);
    eax = esp + 0x3C;
    push(c, eax);
    ecx = esp + 0x4FB0;
    memory<u8>(esp + 0x4FA8) = u8(3);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x44C);  // NativeString_Concat
    edx = memory<u32>(esi);
    push(c, 2);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u8>(esp + 0x4FA8) = u8(4);
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x460);
    esi = eax;
    eax = memory<u32>(esp + 0x3C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x4FA0) = u8(3);
    if (zero) goto atAA04A9;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x482);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x489);  // SizedStoragePool_ReturnBlock
atAA04A9:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x4FA0) = u8(1);
    if (zero) goto atAA04C8;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x4A1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x4A8);  // SizedStoragePool_ReturnBlock
atAA04C8:
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x24);
    push(c, 0);
    push(c, 2);
    eax = esp + 0x1C;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x4BA);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x30);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x4C3);
    ebx = eax;
    eax = memory<u32>(esi);
    edi = edx;
    edx = memory<u32>(eax + 0x20);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x4D0);
    { const u32 left = edx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (!carry && !zero) goto atAA05F8;
    if (carry) goto atAA0502;
    if (eax >= ebx) goto atAA05F8;
atAA0502:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x40);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x4ED);
    eax = u16(eax);
    memory<u32>(esp + 0x14) = eax;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x40);
    push(c, 0);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x4FF);
    ebx = memory<u32>(esp + 0x28);
    ecx = u16(eax);
    eax = memory<u32>(ebx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x20) = ecx;
    if (!zero) goto atAA0535;
    edx = 0;
    goto atAA053C;
atAA0535:
    edx = memory<u32>(ebx + 8);
    edx -= eax;
    edx = u32(s32(edx) >> 1);
atAA053C:
    if (eax == 0) goto atAA055E;
    ecx = memory<u32>(ebx + 0xC);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 1);
    if (edx >= ecx) goto atAA055E;
    eax = memory<u32>(ebx + 8);
    setWord(edx, memory<u16>(esp + 0x14));
    memory<u16>(eax) = u16(u16(edx));
    eax += 2;
    memory<u32>(ebx + 8) = eax;
    goto atAA057D;
atAA055E:
    edi = memory<u32>(ebx + 8);
    if (eax <= edi) goto atAA056A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x54A);  // LIBCRT_unmatched_00bf6713
atAA056A:
    eax = esp + 0x14;
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::fn_A9FF20, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x55D);
atAA057D:
    edx = memory<u32>(ebp + 4);
    if (edx != 0) goto atAA0588;
    ecx = 0;
    goto atAA058F;
atAA0588:
    ecx = memory<u32>(ebp + 8);
    ecx -= edx;
    ecx = u32(s32(ecx) >> 1);
atAA058F:
    if (edx == 0) goto atAA05B1;
    eax = memory<u32>(ebp + 0xC);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    if (ecx >= eax) goto atAA05B1;
    eax = memory<u32>(ebp + 8);
    setWord(edx, memory<u16>(esp + 0x20));
    memory<u16>(eax) = u16(u16(edx));
    eax += 2;
    memory<u32>(ebp + 8) = eax;
    goto atAA05D0;
atAA05B1:
    edi = memory<u32>(ebp + 8);
    if (edx <= edi) goto atAA05BD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x59D);  // LIBCRT_unmatched_00bf6713
atAA05BD:
    eax = esp + 0x20;
    push(c, eax);
    push(c, edi);
    push(c, ebp);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::fn_A9FF20, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x5B0);
atAA05D0:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x30);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x5B9);
    edi = edx;
    edx = memory<u32>(esi);
    ebx = eax;
    eax = memory<u32>(edx + 0x20);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x5C6);
    { const u32 left = edx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    if (carry) goto atAA0502;
    if (!carry && !zero) goto atAA05F8;
    if (eax < ebx) goto atAA0502;
atAA05F8:
    ecx = esi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::BSP_Localization_ParseTableFile + 0x5E2);
    if (eax != 0) goto atAA060E;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x5EE);
atAA060E:
    push(c, 0);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x4FA4) = u8(0);
    enter(c, esp, game::exe::fn::stringArray::resize, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x601);  // NativeStringVector_Resize
    ecx = memory<u32>(esp + 0x2C);
    push(c, ecx);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x60B);  // _free_00bf6989
    ecx = memory<u32>(esp + 0x4FB0);
    esp += 4;
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(esp + 0x4F94) = 0xFFFFFFFFu;
    ebx = pop(c);
    if (zero) goto atAA0662;
    eax = memory<u32>(esp + 0x4F98);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x63B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_Localization_ParseTableFile + 0x642);  // SizedStoragePool_ReturnBlock
atAA0662:
    ecx = memory<u32>(esp + 0x4F88);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x4F94u;
    c.esp = esp + 0x14; return;
}

// AC6600
// to be polished: plain form, because: plain form asked for
void enter_AC6600(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word4D8 = memory<u32>(entry - 0x4D8), &word4EC = memory<u32>(entry - 0x4EC);
    u32 &word4F0 = memory<u32>(entry - 0x4F0), &word4F4 = memory<u32>(entry - 0x4F4), &word4F8 = memory<u32>(entry - 0x4F8), &word4FC = memory<u32>(entry - 0x4FC);
    u32 &word500 = memory<u32>(entry - 0x500), &word504 = memory<u32>(entry - 0x504), &word508 = memory<u32>(entry - 0x508), &word50C = memory<u32>(entry - 0x50C);
    u32 &word510 = memory<u32>(entry - 0x510), &word514 = memory<u32>(entry - 0x514), &word51C = memory<u32>(entry - 0x51C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::hud::EHHandler_GuiPageConstruction_00cb8a93;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word4F8 = ebx;
    word4FC = ebp;
    word500 = esi;
    word504 = edi;
    esi = ecx;
    word508 = 1;
    word4D8 = esi;
    enter(c, entry - 0x508, game::exe::fn::menu::constructWidget, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x2C);  // UIContext_Construct
    ebp = arg1;
    x0 = {};
    ebx = 0;
    edi = esi + 0x100;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = game::exe::vtable::GuiLayer;
    memory<u32>(esi + 0xEC) = ebx;
    memory<u32>(esi + 0xF0) = ebx;
    memory<u8>(esi + 0xF5) = u8(u8(ebx));
    memory<u32>(esi + 0xF8) = x0.u[0];
    memory<u32>(esi + 0xFC) = ebx;
    word4 = ebx;
    memory<u32>(edi) = ebx;
    memory<u32>(edi + 4) = ebx;
    if (zero) goto atAC6699;
    eax = memory<u32>(ebp);
    word508 = 1;
    word50C = eax;
    ecx = edi;
    enter(c, entry - 0x50C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x81);  // NativeString_Resize
    if (memory<u32>(ebp) == ebx) goto atAC6699;
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    word508 = eax;
    eax = memory<u32>(ebp + 4);
    word50C = eax;
    word510 = ecx;
    enter(c, entry - 0x510, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x96);  // _memcpy
atAC6699:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    setLow(edx, part<u8>(arg3, 0));
    eax = arg2;
    memory<u32>(esi + 0x108) = ebx;
    memory<u32>(esi + 0x10C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3804); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x110) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x114) = x0.u[0];
    memory<u32>(esi + 0x118) = ebx;
    memory<u32>(esi + 0x11C) = x1.u[0];
    memory<u8>(esi + 0x120) = u8(u8(edx));
    memory<u8>(esi + 0x121) = u8(u8(ebx));
    word508 = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    memory<u32>(esi + 0x20) = x0.u[0];
    memory<u32>(esi + 0x24) = x0.u[0];
    enter(c, entry - 0x508, game::exe::fn::menu::setNode, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x114);  // GuiWidget_SetSceneNode
    ecx = entry - 0x4D4;
    enter(c, entry - 0x504, game::exe::fn::mission::constructScripts, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x11D);  // LuaStateOwner_Construct
    word508 = 0x65u;
    ecx = entry - 0x4D4;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x508, game::exe::fn::mission::openScripts, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x130);  // LuaStateOwner_Open
    word508 = ebx;
    ecx = (entry - 0x510);
    word4F4 = (entry - 0x510);
    word514 = game::exe::var::text::Common;  // "_Common"
    enter(c, entry - 0x514, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x144);  // NativeString_Assign
    ecx = entry - 0x4F4;
    enter(c, entry - 0x510, game::exe::fn::script::BSP_GuiScreen_ComposeScriptPath, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x14D);  // GuiScreen_ComposeScriptPath
    word50C = eax;
    ecx = entry - 0x4D4;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x50C, game::exe::fn::mission::runFile, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x15F);  // LuaStateOwner_RunScriptWithOverrides
    eax = word4F0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atAC6786;
    ecx = word4F4;
    word508 = 1;
    ecx += 1;
    word50C = ecx;
    word510 = eax;
    enter(c, entry - 0x510, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x17F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x186);  // SizedStoragePool_ReturnBlock
atAC6786:
    ecx = entry - 0x4F4;
    word508 = ecx;
    ecx = esi;
    enter(c, entry - 0x508, game::exe::fn::script::BSP_GuiLayer_ComposeScriptPath, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x192);  // GuiLayer_ComposeScriptPath
    word508 = ebx;
    word50C = eax;
    ecx = entry - 0x4D4;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x50C, game::exe::fn::mission::runFile, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x1A5);  // LuaStateOwner_RunScriptWithOverrides
    eax = word4F0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atAC67CC;
    ecx = word4F4;
    word508 = 1;
    ecx += 1;
    word50C = ecx;
    word510 = eax;
    enter(c, entry - 0x510, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x1C5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x1CC);  // SizedStoragePool_ReturnBlock
atAC67CC:
    edx = (entry - 0x518);
    word4F4 = (entry - 0x518);
    word51C = edx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x51C, game::exe::fn::lua::globals, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x1DF);  // LuaStateOwner_GetGlobals
    ecx = entry - 0x4EC;
    enter(c, entry - 0x518, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x1E8);  // LuaReader_Construct
    ecx = game::exe::var::text::GuiScreen;  // "GuiScreen"
    eax = 0;
    word508 = ecx;
    word50C = eax;
    eax = word4EC;
    edx = memory<u32>(eax + 4);
    ecx = entry - 0x4EC;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x50C, edx, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x206);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x18);
    ecx = entry - 0x4EC;
    word508 = ecx;
    ecx = esi;
    enter(c, entry - 0x508, edx, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x214);
    eax = word4EC;
    edx = memory<u32>(eax + 8);
    ecx = entry - 0x4EC;
    enter(c, entry - 0x504, edx, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x221);
    ecx = memory<u32>(esi + 0x4C);
    word508 = ebx;
    enter(c, entry - 0x508, game::exe::fn::ship::initModel, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x22A);  // Node_PropagateRootRegistration
    word4EC = game::exe::vtable::LuaReader;
    ecx = entry - 0x4E8;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x504, game::exe::fn::script::BSP_LuaObjectVector_Tidy, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x243);  // LuaObjectVector_Tidy
    ecx = entry - 0x4D4;
    word4EC = game::exe::var::rdata::rdata_CE374C;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x504, game::exe::fn::mission::endScripts, game::exe::fn::script::BSP_GuiLayer_ConstructFromScript + 0x25C);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word504;
    eax = esi;
    esi = word500;
    ebp = word4FC;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word4F8;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_Localization_ParseTableFile), "auto_menu", "Localization_ParseTableFile", enter_AA0020},
    {s32(game::exe::fn::script::BSP_GuiLayer_ConstructFromScript), "auto_menu", "GuiLayer_ConstructFromScript", enter_AC6600},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00AA0020 = &::game::xmenuaa0020b::enter_AA0020; extern "C" void k3_00AA0020(x32::Cpu& c) { k3a_00AA0020(c); }   // K3 direct target (batch 6: adapter of this module)
