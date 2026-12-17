// by hand: fix_network, 15.12.2026; the judge: weak
#include "h990340_calls.h"
#include "../auto/plain_support.h"

namespace game::h990340 {
namespace {
// 990340
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_990340(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::StdFilebuf_Overflow;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    ebx = arg1;
    { const u32 left = ebx, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    edx = ecx;
    word34 = edx;
    if (!zero) goto at99037C;
    eax = 0;
    ebx = word3C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at99037C:
    eax = memory<u32>(edx + 0x24);
    ecx = memory<u32>(eax);
    { const u32 result = u32(ecx); zero = result == 0; }
    word40 = esi;
    if (zero) goto at9903B5;
    eax = memory<u32>(edx + 0x34);
    esi = memory<u32>(eax);
    esi += ecx;
    if (ecx >= esi) goto at9903B5;
    memory<u32>(eax) += 0xFFFFFFFFu;
    eax = memory<u32>(edx + 0x24);
    ecx = memory<u32>(eax);
    edx = ecx + 1;
    memory<u32>(eax) = edx;
    memory<u8>(ecx) = u8(u8(ebx));
at9903A0:
    esi = word40;
    eax = ebx;
    ebx = word3C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at9903B5:
    eax = memory<u32>(edx + 0x4C);
    if (eax == 0) goto at9903D4;
    if (memory<u32>(edx + 0x3C) != 0) goto at9903EA;
    word44 = eax;
    eax = u32(s32(s8(u8(ebx))));
    word48 = eax;
    enter(c, entry - 0x48, game::exe::fn::other::fn_BFC87F, game::exe::fn::scene::StdFilebuf_Overflow + 0x8C);
    if (eax != 0xFFFFFFFFu) goto at9903A0;
at9903D4:
    esi = word40;
    eax |= 0xFFFFFFFFu;
    ebx = word3C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at9903EA:
    ecx = 0xFu;
    eax = 0;
    { const u32 left = ecx, right = 0x10u, result = u32(left - right); carry = left < right; }
    part<u8>(word24, 0) = u8(0);
    part<u8>(word38, 3) = u8(u8(ebx));
    word10 = ecx;
    word24 = eax;
    word20 = eax;
    word14 = 8;
    if (!carry) goto at990417;
    eax = entry - 0x24;
at990417:
    memory<u8>(eax + 8) = u8(0);
    word44 = ebp;
    word4 = 0;
    word48 = edi;
at990425:
    eax = word24;
    ebx = word14;
    edx = word10;
at990431:
    if (edx < 0x10u) goto at990677;
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = eax;
    if (zero) goto at990460;
at990440:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at99044B;
    ecx = entry - 0x24;
at99044B:
    if (ecx > ebp) goto at990460;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at99045A;
    ecx = entry - 0x24;
at99045A:
    ecx += ebx;
    if (ebp <= ecx) goto at990471;
at990460:
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::StdFilebuf_Overflow + 0x125);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    ebx = word14;
    eax = word24;
at990471:
    ecx = entry - 0x28;
    if (ecx == 0xFFFFFFFEu) goto at99049C;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at990485;
    ecx = entry - 0x24;
at990485:
    ecx += ebx;
    if (ebp < ecx) goto at99049C;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::StdFilebuf_Overflow + 0x150);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    ebx = word14;
    eax = word24;
at99049C:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    edi = ebx;
    if (carry) goto at990680;
    { const u32 result = u32(eax); zero = result == 0; }
    esi = eax;
    if (zero) goto at9904CD;
at9904AD:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at9904B8;
    ecx = entry - 0x24;
at9904B8:
    if (ecx > esi) goto at9904CD;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at9904C7;
    ecx = entry - 0x24;
at9904C7:
    ecx += ebx;
    if (esi <= ecx) goto at9904DE;
at9904CD:
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::StdFilebuf_Overflow + 0x192);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    ebx = word14;
    eax = word24;
at9904DE:
    ecx = entry - 0x28;
    if (ecx == 0xFFFFFFFEu) goto at9904FB;
    if (edx >= 0x10u) goto at9904F0;
    eax = entry - 0x24;
at9904F0:
    eax += ebx;
    if (esi < eax) goto at9904FB;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::StdFilebuf_Overflow + 0x1BB);  // LIBCRT_unmatched_00bf6713
at9904FB:
    ebx = word34;
    ecx = memory<u32>(ebx + 0x3C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x14);
    eax = entry - 0x30;
    word4C = eax;
    ebp += edi;
    word50 = ebp;
    word54 = esi;
    eax = entry - 0x2C;
    word58 = eax;
    eax = entry - 0x34;
    word5C = eax;
    eax = entry - 0x35;
    word60 = eax;
    eax = ebx + 0x44;
    word64 = eax;
    enter(c, entry - 0x64, edx, game::exe::fn::scene::StdFilebuf_Overflow + 0x1E5);
    if (s32(eax) < 0) goto at990719;
    if (s32(eax) > 1) goto at99069B;
    edx = word10;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    eax = word24;
    if (carry) goto at990689;
    { const u32 result = u32(eax); zero = result == 0; }
    esi = eax;
    if (zero) goto at990571;
at99054D:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at990558;
    ecx = entry - 0x24;
at990558:
    if (ecx > esi) goto at990571;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at990567;
    ecx = entry - 0x24;
at990567:
    ebx = word14;
    ecx += ebx;
    if (esi <= ecx) goto at990582;
at990571:
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::StdFilebuf_Overflow + 0x236);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    ebx = word14;
    eax = word24;
at990582:
    ecx = entry - 0x28;
    if (ecx == 0xFFFFFFFEu) goto at9905AD;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at990596;
    ecx = entry - 0x24;
at990596:
    ecx += ebx;
    if (esi < ecx) goto at9905AD;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::StdFilebuf_Overflow + 0x261);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    ebx = word14;
    eax = word24;
at9905AD:
    edi = word30;
    edi -= esi;
    if (edi == 0) goto at99063E;
    if (edx < 0x10u) goto at990692;
    { const u32 result = u32(eax); zero = result == 0; }
    esi = eax;
    if (zero) goto at9905E8;
at9905C8:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at9905D3;
    ecx = entry - 0x24;
at9905D3:
    if (ecx > esi) goto at9905E8;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at9905E2;
    ecx = entry - 0x24;
at9905E2:
    ecx += ebx;
    if (esi <= ecx) goto at9905F9;
at9905E8:
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::StdFilebuf_Overflow + 0x2AD);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    ebx = word14;
    eax = word24;
at9905F9:
    ecx = entry - 0x28;
    if (ecx == 0xFFFFFFFEu) goto at990616;
    if (edx >= 0x10u) goto at99060B;
    eax = entry - 0x24;
at99060B:
    eax += ebx;
    if (esi < eax) goto at990616;
    enter(c, entry - 0x48, game::exe::fn::crt::invalidParameter, game::exe::fn::scene::StdFilebuf_Overflow + 0x2D6);  // LIBCRT_unmatched_00bf6713
at990616:
    edx = word34;
    eax = memory<u32>(edx + 0x4C);
    word4C = eax;
    word50 = edi;
    word54 = 1;
    word58 = esi;
    enter(c, entry - 0x58, game::exe::fn::mission::writeToFile, game::exe::fn::scene::StdFilebuf_Overflow + 0x2E7);
    if (edi != eax) goto at990719;
    edx = word10;
    ebx = word14;
    eax = word24;
at99063E:
    ecx = word34;
    memory<u8>(ecx + 0x41) = u8(1);
    ecx = entry - 0x35;
    if (word2C != ecx) goto at9906F7;
    { const u32 result = u32(edi); carry = false; zero = result == 0; }
    if (!carry && !zero) goto at990431;
    { const u32 left = ebx, right = 0x20u, result = u32(left - right); carry = left < right; }
    ecx = entry - 0x28;
    if (!carry) goto at99071D;
    word4C = 0;
    word50 = 8;
    enter(c, entry - 0x50, game::exe::fn::menu::fn_98F9A0, game::exe::fn::scene::StdFilebuf_Overflow + 0x332);
    goto at990425;
at990677:
    ebp = entry - 0x24;
    goto at990440;
at990680:
    esi = entry - 0x24;
    goto at9904AD;
at990689:
    esi = entry - 0x24;
    goto at99054D;
at990692:
    esi = entry - 0x24;
    goto at9905C8;
at99069B:
    if (eax != 3) goto at990719;
    edx = memory<u32>(ebx + 0x4C);
    setLow(ecx, part<u8>(word38, 3));
    enter(c, entry - 0x48, game::exe::fn::menu::fn_98F580, game::exe::fn::scene::StdFilebuf_Overflow + 0x36C);
    if (u8(eax) == 0) goto at9906D4;
    esi = arg1;
    ecx = entry - 0x28;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_LegacySboString_Destroy, game::exe::fn::scene::StdFilebuf_Overflow + 0x37D);  // LegacySboString_Destroy
    edi = word48;
    ebp = word44;
    eax = esi;
    esi = word40;
    ebx = word3C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at9906D4:
    ecx = entry - 0x28;
    esi |= 0xFFFFFFFFu;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_LegacySboString_Destroy, game::exe::fn::scene::StdFilebuf_Overflow + 0x3A0);  // LegacySboString_Destroy
    edi = word48;
    ebp = word44;
    eax = esi;
    esi = word40;
    ebx = word3C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at9906F7:
    ecx = entry - 0x28;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_LegacySboString_Destroy, game::exe::fn::scene::StdFilebuf_Overflow + 0x3C0);  // LegacySboString_Destroy
    eax = arg1;
    edi = word48;
    ebp = word44;
    esi = word40;
    ebx = word3C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at990719:
    ecx = entry - 0x28;
at99071D:
    enter(c, entry - 0x48, game::exe::fn::other::BSP_LegacySboString_Destroy, game::exe::fn::scene::StdFilebuf_Overflow + 0x3E2);  // LegacySboString_Destroy
    ecx = wordC;
    edi = word48;
    ebp = word44;
    esi = word40;
    eax |= 0xFFFFFFFFu;
    ebx = word3C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::scene::StdFilebuf_Overflow), "auto_scene", "StdFilebuf_Overflow", enter_990340},
};
const bool installed = install(rows);
}  // namespace
}
