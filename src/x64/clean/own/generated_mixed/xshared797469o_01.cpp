// xshared797469o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared797469o_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared797469o {
namespace {
// 7996C0
// to be polished: plain form, because: plain form asked for
void enter_7996C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    word10 = 0xD046D4u;
    word14 = 0xD046C4u;  // "moviecamera.log"
    enter(c, entry - 0x14, 0xBF838Eu, 0x7996D2u);  // _fopen
    { const u8 left = memory<u8>(0xF871BAu), right = 0, result = u8(left - right); zero = result == 0; }
    esi = eax;
    if (!zero) goto at7996F9;
    word10 = esi;
    word14 = 9;
    word18 = 1;
    word1C = 0xD046B8u;
    enter(c, entry - 0x1C, 0xBFB08Bu, 0x7996EFu);
    memory<u8>(0xF871BAu) = u8(1);
at7996F9:
    edi = arg2;
    { const u32 result = u32(edi); zero = result == 0; }
    eax = edi;
    if (!zero) goto at799708;
    eax = 0xF871BBu;
at799708:
    ebx = arg1;
    word10 = esi;
    word14 = ebx;
    word18 = 1;
    word1C = eax;
    enter(c, entry - 0x1C, 0xBFB08Bu, 0x799716u);
    word20 = esi;
    word24 = 1;
    word28 = 1;
    word2C = 0xCE4390u;
    enter(c, entry - 0x2C, 0xBFB08Bu, 0x799725u);
    word30 = esi;
    enter(c, entry - 0x30, 0xBF8081u, 0x79972Bu);
    if (edi == 0) goto at799745;
    word10 = 1;
    ebx += 1;
    word14 = ebx;
    word18 = edi;
    enter(c, entry - 0x18, 0x419CC0u, 0x79973Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x18, 0xBD1510u, 0x799745u);  // SizedStoragePool_ReturnBlock
at799745:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {0x7996C0, "auto_mixed", "MovieCameraLog_Append", enter_7996C0},
};
const bool installed = install(rows);
}  // namespace
}
