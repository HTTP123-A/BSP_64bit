// xsharedbfd09c_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbfd09c_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedbfd09c_lc4 {
namespace {
// BFD09C
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BFD09C(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    if (memory<u16>(0x400000u) != 0x5A4Du) goto atBFD0DA;
    eax = memory<u32>(0x40003Cu);
    if (memory<u32>(eax + 0x400000) != 0x4550u) goto atBFD0DA;
    if (memory<u16>(eax + 0x400018) != 0x10Bu) goto atBFD0DA;
    if (memory<u32>(eax + 0x400074) <= 0xEu) goto atBFD0DA;
    ecx = 0;
    setLow(ecx, (memory<u32>(eax + 0x4000E8) != ecx) ? 1 : 0);
    eax = ecx;
    c.esp = entry + 4; return;
atBFD0DA:
    eax = 0;
    c.esp = entry + 4; return;
}

// C0680F
s32 function_C0680F() {
    u32 value = 0u;
    for (;;) {
        s32* p = pointer<s32>(value + 0xE15BC8u);
        const s32 result = exe::CRT_EncodePointerCurrentState(*p);
        value += 4;
        *p = result;
        if (value >= 40u) return result;
    }
}

// C16D02
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_C16D02(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi, &edi = c.edi;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    word8 = edi;
    eax = 0xD83E74u;
    edi = 0xD83E74u;
    { const u32 left = eax, right = edi, result = u32(left - right); carry = left < right; }
    esi = eax;
    if (!carry) goto atC16D23;
atC16D14:
    eax = memory<u32>(esi);
    if (eax == 0) goto atC16D1C;
    enter(c, entry - 8, eax, 0xC16D1Cu);
atC16D1C:
    esi += 4;
    if (esi < edi) goto atC16D14;
atC16D23:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// C17C96
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_C17C96(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    word8 = edi;
    edi = 0;
    if (memory<u32>(0x109FED4u) != edi) goto atC17CA7;
    enter(c, entry - 8, 0xC0D0CFu, 0xC17CA7u);
atC17CA7:
    esi = memory<u32>(0x109FEC4u);
    if (esi != 0) goto atC17CB6;
    esi = 0xCE3A0Cu;
atC17CB6:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) > 0x20u) goto atC17CC4;
    if (u8(eax) == 0) goto atC17CEE;
    if (edi == 0) goto atC17CE8;
atC17CC4:
    if (u8(eax) != 0x22u) goto atC17CD1;
    ecx = 0;
    setLow(ecx, (edi == 0) ? 1 : 0);
    edi = ecx;
atC17CD1:
    eax = u8(eax);
    wordC = eax;
    enter(c, entry - 0xC, 0xC0F623u, 0xC17CDAu);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = wordC;
    if (zero) goto atC17CE0;
    ++esi;
atC17CE0:
    ++esi;
    goto atC17CB6;
atC17CE3:
    if (u8(eax) > 0x20u) goto atC17CEE;
    ++esi;
atC17CE8:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) != 0) goto atC17CE3;
atC17CEE:
    edi = word8;
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// C17CF3
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_C17CF3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word4 = ebx;
    ebx = 0;
    { const u32 left = memory<u32>(0x109FED4u), right = ebx, result = u32(left - right); zero = result == 0; }
    word8 = esi;
    wordC = edi;
    if (!zero) goto atC17D05;
    enter(c, entry - 0xC, 0xC0D0CFu, 0xC17D05u);
atC17D05:
    esi = memory<u32>(0x109DDC8u);
    edi = 0;
    if (esi != ebx) goto atC17D29;
atC17D11:
    eax |= 0xFFFFFFFFu;
    goto atC17DB4;
atC17D19:
    if (u8(eax) == 0x3Du) goto atC17D1E;
    ++edi;
atC17D1E:
    word10 = esi;
    enter(c, entry - 0x10, 0xC03DE0u, 0xC17D24u);
    ecx = word10;
    esi = esi + eax + 1;
atC17D29:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) != u8(ebx)) goto atC17D19;
    word10 = 4;
    ++edi;
    word14 = edi;
    enter(c, entry - 0x14, 0xC0485Au, 0xC17D38u);
    edi = eax;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = word14;
    ecx = word10;
    memory<u32>(0x109DDA4u) = edi;
    if (zero) goto atC17D11;
    esi = memory<u32>(0x109DDC8u);
    word10 = ebp;
    goto atC17D8F;
atC17D4F:
    word14 = esi;
    enter(c, entry - 0x14, 0xC03DE0u, 0xC17D55u);
    ebp = eax;
    ++ebp;
    { const u8 left = memory<u8>(esi), right = 0x3Du, result = u8(left - right); zero = result == 0; }
    ecx = word14;
    if (zero) goto atC17D8D;
    word14 = 1;
    word18 = ebp;
    enter(c, entry - 0x18, 0xC0485Au, 0xC17D66u);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = word18;
    ecx = word14;
    memory<u32>(edi) = eax;
    if (zero) goto atC17DB8;
    word14 = esi;
    word18 = ebp;
    word1C = eax;
    enter(c, entry - 0x1C, 0xBF93A4u, 0xC17D76u);
    if (eax == 0) goto atC17D8A;
    word14 = ebx;
    word18 = ebx;
    word1C = ebx;
    word20 = ebx;
    word24 = ebx;
    enter(c, entry - 0x24, 0xBF65BBu, 0xC17D87u);  // __invoke_watson
atC17D8A:
    edi += 4;
atC17D8D:
    esi += ebp;
atC17D8F:
    if (memory<u8>(esi) != u8(ebx)) goto atC17D4F;
    word14 = memory<u32>(0x109DDC8u);
    enter(c, entry - 0x14, 0xBF9DC8u, 0xC17D9Eu);  // _free_00bf9dc8
    memory<u32>(0x109DDC8u) = ebx;
    memory<u32>(edi) = ebx;
    memory<u32>(0x109FEC8u) = 1;
    eax = 0;
atC17DB2:
    ecx = word14;
    ebp = word10;
atC17DB4:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
atC17DB8:
    word14 = memory<u32>(0x109DDA4u);
    enter(c, entry - 0x14, 0xBF9DC8u, 0xC17DC3u);  // _free_00bf9dc8
    memory<u32>(0x109DDA4u) = ebx;
    eax |= 0xFFFFFFFFu;
    goto atC17DB2;
}

x32::Rep rows[] = {
    {0xBFD09C, "lanec_shared", "sub_BFD09C", enter_BFD09C},
    {0xC0680F, "lanec_shared", "function_C0680F", GAME_STDCALL(function_C0680F)},
    {0xC16D02, "lanec_shared", "sub_C16D02", enter_C16D02},
    {0xC17C96, "lanec_shared", "sub_C17C96", enter_C17C96},
    {0xC17CF3, "lanec_shared", "sub_C17CF3", enter_C17CF3},
};
const bool installed = install(rows);
}  // namespace
}
