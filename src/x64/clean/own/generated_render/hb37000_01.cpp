// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb37000_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb37000 {
namespace {
// B37000
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_B37000(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_ShaderBuilder_AppendInterpolatorUnpack;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    word24 = 1;
    edi = ecx;
    ebx = 0;
    word28 = 0x31u;
    ecx = entry - 0x14;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x34);  // NativeString_Resize
    esi = word10;
    if (esi == ebx) goto atB37052;
    eax = word14;
    eax += 1;
    word24 = eax;
    word28 = game::exe::var::rdata::rdata_D5F690;
    word2C = esi;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x4F);  // _memcpy
atB37052:
    word24 = ebp;
    ecx = entry - 0x14;
    ebp = edi + 0x4C;
    word28 = ecx;
    ecx = ebp;
    word4 = ebx;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x66);  // ShaderSource_AppendStringLine
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB37089;
    eax = word14;
    word28 = 1;
    eax += 1;
    word2C = eax;
    word30 = esi;
    enter(c, entry - 0x30, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x82);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x89);  // SizedStoragePool_ReturnBlock
atB37089:
    word28 = 1;
    word2C = 1;
    ecx = entry - 0x14;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x9E);  // NativeString_Resize
    esi = word10;
    if (esi == ebx) goto atB370BC;
    edx = word14;
    edx += 1;
    word28 = edx;
    word2C = game::exe::var::rdata::rdata_CE4D38;
    word30 = esi;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0xB9);  // _memcpy
atB370BC:
    eax = entry - 0x14;
    word28 = eax;
    ecx = ebp;
    word4 = 1;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0xD0);  // ShaderSource_AppendStringLine
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB370F3;
    eax = word14;
    word28 = 1;
    eax += 1;
    word2C = eax;
    word30 = esi;
    enter(c, entry - 0x30, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0xEC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0xF3);  // SizedStoragePool_ReturnBlock
atB370F3:
    word28 = game::exe::var::rdata::rdata_D5F678;
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0xFF);  // ShaderSource_AppendCStringLine
    eax = memory<u32>(edi + 0x58);
    esi = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = arg1;
    if (carry || zero) goto atB3716C;
    part<u8>(arg1, 0) = u8(0x78u);
    part<u8>(arg1, 1) = u8(0x79u);
    part<u8>(arg1, 2) = u8(0x7Au);
    part<u8>(arg1, 3) = u8(0x77u);
atB37120:
    ecx = memory<u32>(edi + 0x54);
    edx = memory<u32>(ebx);
    eax = ecx + esi * 2;
    ecx = memory<u8>(eax);
    ecx = memory<u32>(edx + ecx * 4);
    edx = memory<u8>(eax + 1);
    eax = memory<u32>(ecx + 4);
    if (eax != 0) goto atB3713E;
    eax = game::exe::var::data::data_108D6F2;
atB3713E:
    edx = u32(s32(s8(memory<u8>(entry + edx + 4))));
    ecx = esi;
    ecx &= 3;
    ecx = u32(s32(s8(memory<u8>(entry + ecx + 4))));
    word28 = ecx;
    ecx = esi;
    ecx = ecx >> 2;
    word2C = ecx;
    word30 = edx;
    word34 = eax;
    word38 = game::exe::var::rdata::rdata_D5F650;
    word3C = ebp;
    enter(c, entry - 0x3C, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x161);  // ShaderSource_AppendFormattedLine
    esi += 1;
    if (esi < memory<u32>(edi + 0x58)) goto atB37120;
atB3716C:
    esi = 0;
    if (memory<u32>(edi + 0x64) <= esi) goto atB371D5;
    part<u8>(arg1, 0) = u8(0x78u);
    part<u8>(arg1, 1) = u8(0x79u);
    part<u8>(arg1, 2) = u8(0x7Au);
    part<u8>(arg1, 3) = u8(0x77u);
atB37187:
    eax = memory<u32>(edi + 0x60);
    ecx = memory<u8>(eax + esi * 2);
    edx = memory<u32>(ebx);
    ecx = memory<u32>(edx + ecx * 4);
    edx = memory<u8>(eax + esi * 2 + 1);
    eax = eax + esi * 2;
    eax = memory<u32>(ecx + 4);
    if (eax != 0) goto atB371A7;
    eax = game::exe::var::data::data_108D6F2;
atB371A7:
    edx = u32(s32(s8(memory<u8>(entry + edx + 4))));
    ecx = esi;
    ecx &= 3;
    ecx = u32(s32(s8(memory<u8>(entry + ecx + 4))));
    word28 = ecx;
    ecx = esi;
    ecx = ecx >> 2;
    word2C = ecx;
    word30 = edx;
    word34 = eax;
    word38 = game::exe::var::rdata::rdata_D5F62C;
    word3C = ebp;
    enter(c, entry - 0x3C, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x1CA);  // ShaderSource_AppendFormattedLine
    esi += 1;
    if (esi < memory<u32>(edi + 0x64)) goto atB37187;
atB371D5:
    setLow(eax, memory<u8>(edi + 0x6C));
    if (u8(eax) == 0xFFu) goto atB37221;
    { const u8 left = memory<u8>(edi + 0x98), right = 0, result = u8(left - right); zero = result == 0; }
    eax = u8(eax);
    if (zero) goto atB37201;
    ecx = memory<u32>(ebx);
    eax = memory<u32>(ecx + eax * 4);
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atB371F9;
    eax = game::exe::var::data::data_108D6F2;
atB371F9:
    word28 = eax;
    word2C = game::exe::var::rdata::rdata_D5F618;
    goto atB37218;
atB37201:
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + eax * 4);
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atB37212;
    eax = game::exe::var::data::data_108D6F2;
atB37212:
    word28 = eax;
    word2C = game::exe::var::rdata::rdata_D5F600;
atB37218:
    word30 = ebp;
    enter(c, entry - 0x30, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x21E);  // ShaderSource_AppendFormattedLine
atB37221:
    eax = memory<u32>(edi + 0x70);
    if (memory<u8>(eax + 0x30) != 0) goto atB37233;
    ecx = memory<u32>(edi + 0x74);
    if (memory<u8>(ecx + 0x30) == 0) goto atB37241;
atB37233:
    word28 = game::exe::var::rdata::rdata_D5F5E4;
    word2C = ebp;
    enter(c, entry - 0x2C, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x23E);  // ShaderSource_AppendFormattedLine
atB37241:
    word28 = game::exe::var::rdata::rdata_D5F5D0;
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x24D);  // ShaderSource_AppendCStringLine
    word28 = 1;
    edi = 0;
    word2C = 1;
    ecx = entry - 0x14;
    word14 = edi;
    word10 = edi;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x264);  // NativeString_Resize
    esi = word10;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = word14;
    if (zero) goto atB37282;
    edx = ebx + 1;
    word28 = edx;
    word2C = game::exe::var::rdata::rdata_CE4CD4;
    word30 = esi;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x27F);  // _memcpy
atB37282:
    eax = entry - 0x14;
    word28 = eax;
    ecx = ebp;
    word4 = 2;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x296);  // ShaderSource_AppendStringLine
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    ebp = word24;
    if (zero) goto atB372B6;
    word24 = 1;
    ebx += 1;
    word28 = ebx;
    word2C = esi;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x2AF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack + 0x2B6);  // SizedStoragePool_ReturnBlock
atB372B6:
    ecx = wordC;
    edi = word20;
    esi = word1C;
    ebx = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack), "auto_render", "ShaderBuilder_AppendInterpolatorUnpack", enter_B37000},
};
extern "C" const x32::Fn k3a_00B37000 = enter_B37000; extern "C" void k3_00B37000(x32::Cpu& c) { k3a_00B37000(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
