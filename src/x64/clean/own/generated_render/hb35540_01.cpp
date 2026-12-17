// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb35540_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb35540 {
namespace {
// B35540
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_B35540(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_ShaderBuilder_AppendInterpolatorPack;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = ebp;
    word20 = esi;
    word24 = edi;
    word28 = 1;
    esi = ecx;
    ebx = 0;
    word2C = 0x31u;
    ecx = entry - 0x14;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x35);  // NativeString_Resize
    edi = word10;
    if (edi == ebx) goto atB35593;
    eax = word14;
    eax += 1;
    word28 = eax;
    word2C = game::exe::var::rdata::rdata_D5F3C0;
    word30 = edi;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x50);  // _memcpy
atB35593:
    ecx = entry - 0x14;
    ebp = esi + 0x4C;
    word28 = ecx;
    ecx = ebp;
    word4 = ebx;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x66);  // ShaderSource_AppendStringLine
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB355C9;
    eax = word14;
    word28 = 1;
    eax += 1;
    word2C = eax;
    word30 = edi;
    enter(c, entry - 0x30, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x82);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x89);  // SizedStoragePool_ReturnBlock
atB355C9:
    word28 = 1;
    word2C = 1;
    ecx = entry - 0x14;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x9E);  // NativeString_Resize
    edi = word10;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebx = word14;
    if (zero) goto atB355FC;
    edx = ebx + 1;
    word28 = edx;
    word2C = game::exe::var::rdata::rdata_CE4D38;
    word30 = edi;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0xB9);  // _memcpy
atB355FC:
    eax = entry - 0x14;
    word28 = eax;
    ecx = ebp;
    word4 = 1;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0xD0);  // ShaderSource_AppendStringLine
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB3562F;
    word28 = 1;
    eax = ebx + 1;
    word2C = eax;
    word30 = edi;
    enter(c, entry - 0x30, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0xE8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0xEF);  // SizedStoragePool_ReturnBlock
atB3562F:
    word28 = game::exe::var::rdata::rdata_D5F3A8;
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0xFB);  // ShaderSource_AppendCStringLine
    word28 = game::exe::var::rdata::rdata_D5F380;
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x107);  // ShaderSource_AppendCStringLine
    eax = memory<u32>(esi + 0x58);
    edi = 0;
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    setLow(ebx, 0x77u);
    if (carry || zero) goto atB356B2;
    part<u8>(word14, 0) = u8(0x78u);
    part<u8>(word14, 1) = u8(0x79u);
    part<u8>(word14, 2) = u8(0x7Au);
    part<u8>(word14, 3) = u8(u8(ebx));
atB35665:
    ecx = memory<u32>(esi + 0x54);
    edx = memory<u32>(esi + 0x28);
    eax = ecx + edi * 2;
    ecx = memory<u8>(eax);
    ecx = memory<u32>(edx + ecx * 4);
    edx = memory<u8>(eax + 1);
    eax = memory<u32>(ecx + 4);
    if (eax != 0) goto atB35684;
    eax = game::exe::var::data::data_108D6F2;
atB35684:
    ecx = u32(s32(s8(memory<u8>(entry + edx - 0x14))));
    word28 = ecx;
    word2C = eax;
    edx = edi;
    edx &= 3;
    eax = u32(s32(s8(memory<u8>(entry + edx - 0x14))));
    word30 = eax;
    ecx = edi;
    ecx = ecx >> 2;
    word34 = ecx;
    word38 = game::exe::var::rdata::rdata_D5F35C;
    word3C = ebp;
    enter(c, entry - 0x3C, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x167);  // ShaderSource_AppendFormattedLine
    edi += 1;
    if (edi < memory<u32>(esi + 0x58)) goto atB35665;
atB356B2:
    edi = 0;
    if (memory<u32>(esi + 0x64) <= edi) goto atB3571E;
    part<u8>(word14, 0) = u8(0x78u);
    part<u8>(word14, 1) = u8(0x79u);
    part<u8>(word14, 2) = u8(0x7Au);
    part<u8>(word14, 3) = u8(u8(ebx));
atB356D0:
    edx = memory<u32>(esi + 0x60);
    ecx = memory<u8>(edx + edi * 2);
    eax = edx + edi * 2;
    edx = memory<u32>(esi + 0x28);
    ecx = memory<u32>(edx + ecx * 4);
    edx = memory<u8>(eax + 1);
    eax = memory<u32>(ecx + 4);
    if (eax != 0) goto atB356F0;
    eax = game::exe::var::data::data_108D6F2;
atB356F0:
    ecx = u32(s32(s8(memory<u8>(entry + edx - 0x14))));
    word28 = ecx;
    word2C = eax;
    edx = edi;
    edx &= 3;
    eax = u32(s32(s8(memory<u8>(entry + edx - 0x14))));
    word30 = eax;
    ecx = edi;
    ecx = ecx >> 2;
    word34 = ecx;
    word38 = game::exe::var::rdata::rdata_D5F33C;
    word3C = ebp;
    enter(c, entry - 0x3C, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x1D3);  // ShaderSource_AppendFormattedLine
    edi += 1;
    if (edi < memory<u32>(esi + 0x64)) goto atB356D0;
atB3571E:
    setLow(eax, memory<u8>(esi + 0x6C));
    if (u8(eax) == 0xFFu) goto atB35749;
    edx = memory<u32>(esi + 0x28);
    eax = u8(eax);
    eax = memory<u32>(edx + eax * 4);
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atB3573A;
    eax = game::exe::var::data::data_108D6F2;
atB3573A:
    word28 = eax;
    word2C = game::exe::var::rdata::rdata_D5F328;
    word30 = ebp;
    enter(c, entry - 0x30, game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x206);  // ShaderSource_AppendFormattedLine
atB35749:
    word28 = game::exe::var::rdata::rdata_D5F318;
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x215);  // ShaderSource_AppendCStringLine
    word28 = 1;
    ebx = 0;
    word2C = 1;
    ecx = entry - 0x14;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x22C);  // NativeString_Resize
    esi = word10;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = word14;
    if (zero) goto atB3578A;
    eax = edi + 1;
    word28 = eax;
    word2C = game::exe::var::rdata::rdata_CE4CD4;
    word30 = esi;
    enter(c, entry - 0x30, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x247);  // _memcpy
atB3578A:
    ecx = entry - 0x14;
    word28 = ecx;
    ecx = ebp;
    word4 = 2;
    enter(c, entry - 0x28, game::exe::fn::render::BSP_ShaderSource_AppendStringLine, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x25E);  // ShaderSource_AppendStringLine
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atB357BD;
    word28 = 1;
    edi += 1;
    word2C = edi;
    word30 = esi;
    enter(c, entry - 0x30, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x276);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorPack + 0x27D);  // SizedStoragePool_ReturnBlock
atB357BD:
    ecx = wordC;
    edi = word24;
    esi = word20;
    ebp = word1C;
    ebx = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendInterpolatorPack), "auto_render", "ShaderBuilder_AppendInterpolatorPack", enter_B35540},
};
extern "C" const x32::Fn k3a_00B35540 = enter_B35540; extern "C" void k3_00B35540(x32::Cpu& c) { k3a_00B35540(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
