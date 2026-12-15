// xmenua4c800o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenua4c800o_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenua4c800o {
namespace {
// A79230
// to be polished: plain form, because: plain form asked for
void enter_A79230(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCB4F77u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    word20 = ebp;
    word24 = esi;
    esi = ecx;
    word18 = esi;
    enter(c, entry - 0x24, 0xA778D0u, 0xA79256u);  // StreamedDialogManager_ConstructBase
    word28 = 0x4C87F0u;
    word2C = 0x4C87D0u;
    word30 = 0x12u;
    word34 = 0x18u;
    eax = esi + 0x10;
    ebx = 0;
    word38 = eax;
    word4 = ebx;
    memory<u32>(esi) = 0xD58F78u;
    enter(c, entry - 0x38, 0xBF7CD1u, 0xA79279u);
    word28 = 0x52E020u;
    word2C = 0xA778C0u;
    word30 = 0x12u;
    word34 = 4;
    ecx = esi + 0x1C0;
    word38 = ecx;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x38, 0xBF7CD1u, 0xA79298u);
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x218) = x0.u[0];
    memory<u32>(esi + 0x21C) = x0.u[0];
    memory<u32>(esi + 0x220) = x0.u[0];
    memory<u32>(esi + 0x224) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0x208) = 0xFFFFFFFFu;
    memory<u32>(esi + 0x210) = ebx;
    memory<u8>(esi + 0x214) = u8(1);
    memory<u8>(esi + 0x215) = u8(u8(ebx));
    memory<u32>(esi + 0x228) = x0.u[0];
    memory<u32>(esi + 0x22C) = ebx;
    word28 = 0x20u;
    part<u8>(word4, 0) = u8(3);
    memory<u32>(esi + 0x230) = ebx;
    enter(c, entry - 0x28, 0xBF681Bu, 0xA79300u);  // operator_new_00bf681b
    if (eax == ebx) goto atA7933A;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax) = 0xCEB130u;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax) = 0xD58F80u;
    memory<u32>(eax + 8) = ebx;
    memory<u32>(eax + 0xC) = ebx;
    memory<u32>(eax + 0x10) = ebx;
    memory<u32>(eax + 0x14) = x0.u[0];
    memory<u32>(eax + 0x18) = ebx;
    memory<u8>(eax + 0x1C) = u8(u8(ebx));
    ebp = eax;
    goto atA7933C;
atA7933A:
    ebp = 0;
atA7933C:
    word28 = edi;
    edi = memory<u32>(esi + 0x22C);
    if (edi == ebx) goto atA79363;
    edx = edi + 4;
    word2C = edx;
    enter(c, entry - 0x2C, memory<u32>(0xCE2220u), 0xA79351u);
    if (eax != 0) goto atA7935D;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x28, edx, 0xA7935Du);
atA7935D:
    memory<u32>(esi + 0x22C) = ebx;
atA79363:
    word2C = 1;
    word30 = 0x1Au;
    ecx = entry - 0x14;
    memory<u32>(esi + 0x22C) = ebp;
    word14 = ebx;
    word10 = ebx;
    enter(c, entry - 0x30, 0x41DD40u, 0xA7937Eu);  // NativeString_Resize
    eax = word10;
    if (eax == ebx) goto atA7939C;
    ecx = word14;
    ecx += 1;
    word2C = ecx;
    word30 = 0xD58F88u;  // "sound/streamed_dialogs.def"
    word34 = eax;
    enter(c, entry - 0x34, 0xBF7680u, 0xA79399u);  // _memcpy
atA7939C:
    ecx = memory<u32>(esi + 0x22C);
    edx = entry - 0x14;
    word2C = edx;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x2C, 0xA87060u, 0xA793B1u);  // DialogStreamTable_Parse
    eax = word10;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atA793D5;
    ecx = word14;
    word2C = 1;
    ecx += 1;
    word30 = ecx;
    word34 = eax;
    enter(c, entry - 0x34, 0x419CC0u, 0xA793CEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, 0xBD1510u, 0xA793D5u);  // SizedStoragePool_ReturnBlock
atA793D5:
    word2C = 0xCu;
    enter(c, entry - 0x2C, 0xBF55BEu, 0xA793DCu);  // operator_new
    word14 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto atA7940D;
    word2C = 0xA77D10u;
    word30 = 0xA77D00u;
    word34 = 1;
    edi = eax + 4;
    word38 = 8;
    word3C = edi;
    memory<u32>(eax) = 1;
    enter(c, entry - 0x3C, 0xBF7CD1u, 0xA79409u);
    eax = edi;
    goto atA7940F;
atA7940D:
    eax = 0;
atA7940F:
    word2C = 0x5Cu;
    part<u8>(word4, 0) = u8(3);
    memory<u32>(esi + 4) = eax;
    enter(c, entry - 0x2C, 0xBF681Bu, 0xA7941Eu);  // operator_new_00bf681b
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = word28;
    if (zero) goto atA79430;
    word28 = ebx;
    ecx = eax;
    enter(c, entry - 0x28, 0xA78150u, 0xA7942Eu);  // StreamedDialogLogicalProfileA_Construct
    goto atA79432;
atA79430:
    eax = 0;
atA79432:
    word28 = 0x5Cu;
    memory<u32>(esi + 8) = eax;
    enter(c, entry - 0x28, 0xBF681Bu, 0xA7943Cu);  // operator_new_00bf681b
    if (eax == ebx) goto atA79462;
    word28 = ebx;
    ecx = eax;
    enter(c, entry - 0x28, 0xA781C0u, 0xA7944Bu);  // StreamedDialogLogicalProfileB_Construct
    memory<u32>(esi + 0xC) = eax;
    eax = esi;
    esi = word24;
    ebp = word20;
    ebx = word1C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atA79462:
    ecx = wordC;
    memory<u32>(esi + 0xC) = ebx;
    eax = esi;
    esi = word24;
    ebp = word20;
    ebx = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0xA79230, "auto_menu", "StreamedDialogManager_Construct", enter_A79230},
};
const bool installed = install(rows);
}  // namespace
}
