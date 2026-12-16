// xweapons6e9e80_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e9e80_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xweapons6e9e80_lc5 {
namespace {
// 6E9E80
// to be polished: plain form, because: plain form asked for
void enter_6E9E80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_BulletClass_Destruct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    word18 = esi;
    esi = ecx;
    word1C = edi;
    word10 = esi;
    memory<u32>(esi) = game::exe::var::rdata::rdata_CFA138;
    word4 = 0xDu;
    enter(c, entry - 0x1C, game::exe::fn::shotClass::cache, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x32);  // BulletClassCache_Get
    edi = memory<u32>(esi + 0xC);
    { const u32 left = edi, right = memory<u32>(eax + 8), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ebx = eax + 4;
    if (less) goto at6E9EC8;
    eax = edi + 1;
    word20 = eax;
    ecx = ebx;
    enter(c, entry - 0x20, game::exe::fn::shotClass::resizeCache, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x48);  // BulletClassCache_Resize
at6E9EC8:
    ecx = memory<u32>(ebx);
    edi = ecx + edi * 4;
    word20 = ebp;
    ebp = memory<u32>(edi);
    ebx = 0;
    if (ebp == ebx) goto at6E9EEF;
    edx = ebp + 4;
    word24 = edx;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x60);
    if (eax != 0) goto at6E9EED;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = ebp;
    enter(c, entry - 0x20, edx, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x6D);
at6E9EED:
    memory<u32>(edi) = ebx;
at6E9EEF:
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
    memory<u32>(edi) = ebx;
    edi = memory<u32>(esi + 0xA8);
    if (edi == ebx) goto at6E9F19;
    eax = edi + 4;
    word24 = eax;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x87);
    if (eax != 0) goto at6E9F13;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x93);
at6E9F13:
    memory<u32>(esi + 0xA8) = ebx;
at6E9F19:
    eax = memory<u32>(game::exe::var::theGame);
    if (eax == ebx) goto at6E9F85;
    if (memory<u32>(eax + 0x19CC) == ebx) goto at6E9F85;
    ecx = memory<u32>(eax + 0x19CC);
    edx = memory<u32>(ecx + 4);
    edi = memory<u32>(edx);
    if (edi == ebx) goto at6E9F85;
at6E9F40:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    ebp = memory<u32>(edi + 0x38);
    word24 = 0x29u;
    ecx = edi;
    enter(c, entry - 0x24, edx, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0xCE);
    if (u8(eax) == 0) goto at6E9F5A;
    if (memory<u32>(edi + 0x174) == esi) goto at6E9F71;
at6E9F5A:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x5C);
    word24 = 0x2Au;
    ecx = edi;
    enter(c, entry - 0x24, edx, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0xE5);
    if (u8(eax) == 0) goto at6E9F79;
    if (memory<u32>(edi + 0x314) != esi) goto at6E9F79;
at6E9F71:
    word24 = ebx;
    ecx = edi;
    enter(c, entry - 0x24, game::exe::fn::entity::remove, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0xF9);  // MissionEntity_Kill
at6E9F79:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = ebp;
    if (!zero) goto at6E9F40;
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
at6E9F85:
    edi = memory<u32>(esi + 0x78);
    if (edi == ebx) goto at6E9FA1;
    eax = edi + 4;
    word24 = eax;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x112);
    if (eax != 0) goto at6E9F9E;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x11E);
at6E9F9E:
    memory<u32>(esi + 0x78) = ebx;
at6E9FA1:
    edi = memory<u32>(esi + 0x7C);
    if (edi == ebx) goto at6E9FBD;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x12E);
    if (eax != 0) goto at6E9FBA;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x13A);
at6E9FBA:
    memory<u32>(esi + 0x7C) = ebx;
at6E9FBD:
    eax = memory<u32>(esi + 0xA4);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (zero) goto at6E9FE5;
    ecx = memory<u32>(esi + 0xA0);
    word24 = 1;
    ecx += 1;
    word28 = ecx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x15E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x165);  // SizedStoragePool_ReturnBlock
at6E9FE5:
    edi = memory<u32>(esi + 0x48);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto at6EA006;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x177);
    if (eax != 0) goto at6EA003;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x183);
at6EA003:
    memory<u32>(esi + 0x48) = ebx;
at6EA006:
    edi = memory<u32>(esi + 0x44);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto at6EA027;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x198);
    if (eax != 0) goto at6EA024;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x1A4);
at6EA024:
    memory<u32>(esi + 0x44) = ebx;
at6EA027:
    edi = memory<u32>(esi + 0x40);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(9);
    if (zero) goto at6EA048;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x1B9);
    if (eax != 0) goto at6EA045;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x1C5);
at6EA045:
    memory<u32>(esi + 0x40) = ebx;
at6EA048:
    edi = memory<u32>(esi + 0x3C);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at6EA069;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x1DA);
    if (eax != 0) goto at6EA066;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x1E6);
at6EA066:
    memory<u32>(esi + 0x3C) = ebx;
at6EA069:
    edi = memory<u32>(esi + 0x38);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto at6EA08A;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x1FB);
    if (eax != 0) goto at6EA087;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x207);
at6EA087:
    memory<u32>(esi + 0x38) = ebx;
at6EA08A:
    edi = memory<u32>(esi + 0x34);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at6EA0AB;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x21C);
    if (eax != 0) goto at6EA0A8;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x228);
at6EA0A8:
    memory<u32>(esi + 0x34) = ebx;
at6EA0AB:
    edi = memory<u32>(esi + 0x30);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at6EA0CC;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x23D);
    if (eax != 0) goto at6EA0C9;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x249);
at6EA0C9:
    memory<u32>(esi + 0x30) = ebx;
at6EA0CC:
    edi = memory<u32>(esi + 0x2C);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto at6EA0ED;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x25E);
    if (eax != 0) goto at6EA0EA;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x26A);
at6EA0EA:
    memory<u32>(esi + 0x2C) = ebx;
at6EA0ED:
    edi = memory<u32>(esi + 0x28);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at6EA10E;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x27F);
    if (eax != 0) goto at6EA10B;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x28B);
at6EA10B:
    memory<u32>(esi + 0x28) = ebx;
at6EA10E:
    edi = memory<u32>(esi + 0x24);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at6EA12F;
    ecx = edi + 4;
    word24 = ecx;
    enter(c, entry - 0x24, ebp, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x2A0);
    if (eax != 0) goto at6EA12C;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x2AC);
at6EA12C:
    memory<u32>(esi + 0x24) = ebx;
at6EA12F:
    eax = memory<u32>(esi + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    ebp = word20;
    if (zero) goto at6EA152;
    ecx = memory<u32>(esi + 0x18);
    word20 = 1;
    ecx += 1;
    word24 = ecx;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x2CB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x2D2);  // SizedStoragePool_ReturnBlock
at6EA152:
    eax = memory<u32>(esi + 0x14);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at6EA173;
    ecx = memory<u32>(esi + 0x10);
    word20 = 1;
    ecx += 1;
    word24 = ecx;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x2EC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x2F3);  // SizedStoragePool_ReturnBlock
at6EA173:
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1C, game::exe::fn::counted::end, game::exe::fn::weapons::BSP_BulletClass_Destruct + 0x302);  // RefCounted_DestroyBase_00bd30f0
    ecx = wordC;
    edi = word1C;
    esi = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BulletClass_Destruct), "lanec_weapons", "BulletClass_Destruct", enter_6E9E80},
};
const bool installed = install(rows);
}  // namespace
}
