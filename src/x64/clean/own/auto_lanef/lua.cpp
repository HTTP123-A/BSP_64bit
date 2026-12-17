// own/auto_lanef/lua.cpp - lane F 17.12: exe functions that had NO row (the translated exe code ran), in their plain form (autocpp/plain.py,
// written from the machine code). Step 1 of removing the guest layer; readable rewrites come later. One row per function, module lanef_plain;
// a row is switched on by its own line ADDR:lanef_plain=1 in replace.ini only after the fault-sim judge rated it equal.
#include "own/auto/plain_support.h"

namespace game::lanef_plain_lua {
namespace {
using x32::Cpu;
// A60F60 hookf
void enter_A60F60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    word8 = edi;
    edi = edx;
    edx = 0xD56F68u;
    esi = ecx;
    enter(c, entry - 8, 0xA67BE0u, 0xA60F70u);
    edx = 0xFFFFD8F0u;
    ecx = esi;
    enter(c, entry - 8, 0xA67CA0u, 0xA60F7Cu);
    edx = esi;
    ecx = esi;
    enter(c, entry - 8, 0xA67BE0u, 0xA60F85u);
    edx = 0xFFFFFFFEu;
    ecx = esi;
    enter(c, entry - 8, 0xA67CA0u, 0xA60F91u);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, 0xA675A0u, 0xA60F9Bu);
    if (eax != 6) goto atA60FE2;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax * 4 + 0xD56F6C);
    ecx = esi;
    enter(c, entry - 8, 0xA67A50u, 0xA60FB0u);
    edx = memory<u32>(edi + 0x14);
    { const u32 result = u32(edx); less = s32(result) < 0; }
    ecx = esi;
    if (less) goto atA60FCF;
    enter(c, entry - 8, 0xA679F0u, 0xA60FBEu);
    wordC = 0;
    edx = 2;
    ecx = esi;
    enter(c, entry - 0xC, 0xA68090u, 0xA60FCCu);
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA60FCF:
    enter(c, entry - 8, 0xA679C0u, 0xA60FD4u);
    wordC = 0;
    edx = 2;
    ecx = esi;
    enter(c, entry - 0xC, 0xA68090u, 0xA60FE2u);
atA60FE2:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A62150 writer
void enter_A62150(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    ecx = arg2;
    word8 = eax;
    enter(c, entry - 8, 0xA69C30u, 0xA6215Fu);  // luaL_addlstring
    eax = 0;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A64380 io_pclose
void enter_A64380(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    word10 = 0xD5796Cu;  // "FILE*"
    edx = 1;
    esi = ecx;
    enter(c, entry - 0x10, 0xA6A3C0u, 0xA64394u);  // luaL_checkudata
    edi = eax;
    eax = memory<u32>(edi);
    word10 = eax;
    enter(c, entry - 0x10, 0xC02EA6u, 0xA6439Eu);
    ebx = 0;
    setLow(ebx, (eax != 0xFFFFFFFFu) ? 1 : 0);
    memory<u32>(edi) = 0;
    enter(c, entry - 0xC, 0xBFFB8Bu, 0xA643B4u);  // LIBCRT_unmatched_00bffb8b
    { const u32 result = u32(ebx); zero = result == 0; }
    edi = memory<u32>(eax);
    ecx = esi;
    if (zero) goto atA643CF;
    edx = 1;
    enter(c, entry - 0xC, 0xA67BC0u, 0xA643C6u);
    edi = wordC;
    esi = word8;
    eax = 1;
    ebx = word4;
    c.esp = entry + 4; return;
atA643CF:
    enter(c, entry - 0xC, 0xA679C0u, 0xA643D4u);
    word10 = edi;
    enter(c, entry - 0x10, 0xBFFA8Au, 0xA643DAu);
    word14 = eax;
    word18 = 0xCEB484u;
    word1C = esi;
    enter(c, entry - 0x1C, 0xA67AF0u, 0xA643E6u);
    edx = edi;
    ecx = esi;
    enter(c, entry - 0xC, 0xA679F0u, 0xA643F2u);
    edi = wordC;
    esi = word8;
    eax = 3;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A64400 io_fclose
void enter_A64400(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    word10 = 0xD5796Cu;  // "FILE*"
    edx = 1;
    edi = ecx;
    enter(c, entry - 0x10, 0xA6A3C0u, 0xA64414u);  // luaL_checkudata
    ebx = eax;
    eax = memory<u32>(ebx);
    word10 = eax;
    enter(c, entry - 0x10, 0xBF8081u, 0xA6441Eu);
    esi = eax;
    { const u32 old = esi, result = u32(0 - old); esi = result; carry = old != 0; }
    esi = carry ? 0xFFFFFFFFu : 0;
    esi += 1;
    memory<u32>(ebx) = 0;
    enter(c, entry - 0xC, 0xBFFB8Bu, 0xA64435u);  // LIBCRT_unmatched_00bffb8b
    { const u32 result = u32(esi); zero = result == 0; }
    ebx = memory<u32>(eax);
    ecx = edi;
    if (zero) goto atA64450;
    edx = 1;
    enter(c, entry - 0xC, 0xA67BC0u, 0xA64447u);
    edi = wordC;
    esi = word8;
    eax = 1;
    ebx = word4;
    c.esp = entry + 4; return;
atA64450:
    enter(c, entry - 0xC, 0xA679C0u, 0xA64455u);
    word10 = ebx;
    enter(c, entry - 0x10, 0xBFFA8Au, 0xA6445Bu);
    word14 = eax;
    word18 = 0xCEB484u;
    word1C = edi;
    enter(c, entry - 0x1C, 0xA67AF0u, 0xA64467u);
    edx = ebx;
    ecx = edi;
    enter(c, entry - 0xC, 0xA679F0u, 0xA64473u);
    edi = wordC;
    esi = word8;
    eax = 3;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A64480 aux_close
void enter_A64480(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    edx = 1;
    ecx = esi;
    enter(c, entry, 0xA67DA0u, 0xA6448Cu);
    word4 = 0xD57994u;  // "__close"
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 4, 0xA67C40u, 0xA6449Bu);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry, 0xA678F0u, 0xA644A5u);  // lua_tocfunction
    ecx = esi;
    { leaveTo(c, entry, eax); return; }
}

// A64D40 io_readline
void enter_A64D40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    edx = 0xFFFFD8EDu;
    esi = ecx;
    enter(c, entry - 0xC, 0xA67910u, 0xA64D4Fu);
    edi = memory<u32>(eax);
    if (edi != 0) goto atA64D63;
    word10 = 0xD57A00u;  // "file is already closed"
    word14 = esi;
    enter(c, entry - 0x14, 0xA698B0u, 0xA64D60u);
atA64D63:
    word10 = esi;
    enter(c, entry - 0x10, 0xA649C0u, 0xA64D69u);  // read_line
    word10 = edi;
    ebx = eax;
    enter(c, entry - 0x10, 0xC0315Du, 0xA64D71u);
    if (eax == 0) goto atA64D98;
    enter(c, entry - 0xC, 0xBFFB8Bu, 0xA64D7Du);  // LIBCRT_unmatched_00bffb8b
    eax = memory<u32>(eax);
    word10 = eax;
    enter(c, entry - 0x10, 0xBFFA8Au, 0xA64D85u);
    word14 = eax;
    word18 = 0xCEB484u;
    word1C = esi;
    enter(c, entry - 0x1C, 0xA698B0u, 0xA64D91u);
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
atA64D98:
    if (ebx == 0) goto atA64DA5;
    edi = wordC;
    esi = word8;
    eax = 1;
    ebx = word4;
    c.esp = entry + 4; return;
atA64DA5:
    edx = 0xFFFFD8ECu;
    ecx = esi;
    enter(c, entry - 0xC, 0xA677E0u, 0xA64DB1u);
    if (eax == 0) goto atA64DCF;
    edx = 0;
    ecx = esi;
    enter(c, entry - 0xC, 0xA673E0u, 0xA64DBEu);
    edx = 0xFFFFD8EDu;
    ecx = esi;
    enter(c, entry - 0xC, 0xA67570u, 0xA64DCAu);
    enter(c, entry - 0xC, 0xA64480u, 0xA64DCFu);  // aux_close
atA64DCF:
    edi = wordC;
    esi = word8;
    eax = 0;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A66890 generic_reader
void enter_A66890(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = esi;
    wordC = 0xD57E78u;  // "too many nested functions"
    edx = 2;
    esi = ecx;
    enter(c, entry - 0xC, 0xA69950u, 0xA668A5u);
    edx = 1;
    ecx = esi;
    enter(c, entry - 8, 0xA67570u, 0xA668B1u);
    wordC = 1;
    edx = 0;
    ecx = esi;
    enter(c, entry - 0xC, 0xA68090u, 0xA668BCu);
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, 0xA675A0u, 0xA668C6u);
    if (eax != 0) goto atA668DA;
    eax = arg1;
    memory<u32>(eax) = 0;
    eax = 0;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA668DA:
    edx |= 0xFFFFFFFFu;
    ecx = esi;
    enter(c, entry - 8, 0xA67630u, 0xA668E4u);
    if (eax == 0) goto atA66909;
    edx = 3;
    ecx = esi;
    enter(c, entry - 8, 0xA674C0u, 0xA668F4u);
    ecx = arg1;
    wordC = ecx;
    edx = 3;
    ecx = esi;
    enter(c, entry - 0xC, 0xA67810u, 0xA66904u);
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA66909:
    wordC = 0xD57E50u;  // "reader function must return a string"
    word10 = esi;
    enter(c, entry - 0x10, 0xA698B0u, 0xA66914u);
    eax = 0;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A672D0 luaA_pushobject
void enter_A672D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ecx + 8);
    word4 = esi;
    esi = memory<u32>(edx);
    memory<u32>(eax) = esi;
    esi = memory<u32>(edx + 4);
    memory<u32>(eax + 4) = esi;
    edx = memory<u32>(edx + 8);
    memory<u32>(eax + 8) = edx;
    memory<u32>(ecx + 8) += 0x10u;
    esi = word4;
    c.esp = entry + 4; return;
}

// A680D0 f_call
void enter_A680D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(edx + 4);
    edx = memory<u32>(edx);
    word4 = eax;
    enter(c, entry - 4, 0xA69580u, 0xA680DBu);
    c.esp = entry + 4; return;
}

// A691A0 f_parser
void enter_A691A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp -= 8;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    edi = edx;
    esi = ecx;
    ecx = memory<u32>(edi);
    enter(c, esp, 0xA702D0u, 0xA691B4u);  // luaZ_lookahead
    ebx = eax;
    eax = memory<u32>(esi + 0x10);
    ecx = memory<u32>(eax + 0x44);
    if (ecx < memory<u32>(eax + 0x40)) goto atA691C8;
    ecx = esi;
    enter(c, esp, 0xA6CEE0u, 0xA691C8u);
atA691C8:
    { const u32 left = ebx, right = 0x1Bu, result = u32(left - right); zero = result == 0; }
    eax = 0xA75B00u;
    if (zero) goto atA691D7;
    eax = 0xA74F60u;
atA691D7:
    edx = memory<u32>(edi + 0x10);
    push(c, edx);
    edx = memory<u32>(edi);
    ecx = edi + 4;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, eax, 0xA691E5u);
    edx = memory<u32>(esi + 0x48);
    edi = eax;
    push(c, edx);
    edx = memory<u8>(edi + 0x48);
    ecx = esi;
    enter(c, esp, 0xA6FF10u, 0xA691F6u);  // luaF_newLclosure
    ebx = 0;
    memory<u32>(eax + 0x10) = edi;
    { const u8 left = memory<u8>(edi + 0x48), right = u8(ebx), result = u8(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(ebp - 8) = eax;
    if (carry || zero) goto atA69230;
    eax += 0x14u;
    memory<u32>(ebp - 4) = eax;
    esp = esp;
atA69210:
    ecx = esi;
    enter(c, esp, 0xA6FF70u, 0xA69217u);  // luaF_newupval
    ecx = memory<u32>(ebp - 4);
    memory<u32>(ecx) = eax;
    eax = memory<u8>(edi + 0x48);
    ebx += 1;
    ecx += 4;
    { const u32 left = ebx, right = eax, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp - 4) = ecx;
    if (less) goto atA69210;
    eax = memory<u32>(ebp - 8);
atA69230:
    ecx = memory<u32>(esi + 8);
    memory<u32>(ecx) = eax;
    memory<u32>(ecx + 8) = 6;
    ecx = memory<u32>(esi + 0x1C);
    ecx -= memory<u32>(esi + 8);
    edi = 0x10u;
    if (s32(ecx) > s32(edi)) goto atA69260;
    eax = memory<u32>(esi + 0x2C);
    { const u32 left = eax, right = 1, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = esi;
    edx = eax + eax;
    if (!less) goto atA6925B;
    edx = eax + 1;
atA6925B:
    enter(c, esp, 0xA68C70u, 0xA69260u);  // luaD_reallocstack
atA69260:
    memory<u32>(esi + 8) += edi;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// A69600 resume
void enter_A69600(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84);
    u32 &word88 = memory<u32>(entry - 0x88);
    word4 = esi;
    esi = ecx;
    { const u8 left = memory<u8>(esi + 6), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 0x14);
    if (!zero) goto atA6961C;
    word8 = 0xFFFFFFFFu;
    edx += 0xFFFFFFF0u;
    enter(c, entry - 8, 0xA693B0u, 0xA69616u);
    if (eax == 0) goto atA69646;
    esi = word4;
    c.esp = entry + 4; return;
atA6961C:
    memory<u8>(esi + 6) = u8(0);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    if (memory<u8>(ecx + 6) == 0) goto atA69641;
    ecx = esi;
    enter(c, entry - 4, 0xA69080u, 0xA69632u);  // luaD_poscall
    if (eax == 0) goto atA69646;
    edx = memory<u32>(esi + 0x14);
    eax = memory<u32>(edx + 8);
    memory<u32>(esi + 8) = eax;
    goto atA69646;
atA69641:
    ecx = memory<u32>(eax);
    memory<u32>(esi + 0xC) = ecx;
atA69646:
    ecx = memory<u32>(esi + 0x14);
    ecx -= memory<u32>(esi + 0x28);
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    eax = edx;
    eax = u32(s32(eax) >> 2);
    edx = eax;
    edx = edx >> 31;
    ecx = esi;
    edx += eax;
    esi = word4;
    goto atA6DDB0;
atA6DDB0:
    word4 = ebp;
    ebp = (entry - 4);
    word7C = ebx;
    word80 = esi;
    word84 = edi;
    word20 = edx;
    ebx = ecx;
    edi = edi;
    ecx = memory<u32>(ebx + 0x14);
    eax = memory<u32>(ebx + 0x18);
    edx = memory<u32>(ecx + 4);
    ecx = memory<u32>(ebx + 0xC);
    word8 = eax;
    eax = memory<u32>(edx);
    edx = memory<u32>(eax + 0x10);
    word14 = eax;
    eax = memory<u32>(edx + 8);
    wordC = ecx;
    word10 = eax;
    goto atA6DDE4;
atA6DDE4:
    edx = word8;
    edi = memory<u32>(edx);
    setLow(eax, memory<u8>(ebx + 0x36));
    edx += 4;
    { const u8 result = u8(u8(eax) & 0xCu); zero = result == 0; }
    word8 = edx;
    if (zero) goto atA6DE1E;
    { const u32 left = memory<u32>(ebx + 0x3C), right = 0xFFFFFFFFu, result = u32(left + right); memory<u32>(ebx + 0x3C) = result; zero = result == 0; }
    if (zero) goto atA6DE00;
    if ((u8(eax) & 4) == 0) goto atA6DE1E;
atA6DE00:
    ecx = word8;
    word88 = ecx;
    esi = ebx;
    enter(c, entry - 0x88, 0xA6D250u, 0xA6DE0Bu);  // traceexec
    if (memory<u8>(ebx + 6) == 1) goto atA6ECE5;
    edx = memory<u32>(ebx + 0xC);
    wordC = edx;
    edx = word8;
atA6DE1E:
    ecx = wordC;
    eax = edi;
    eax = eax >> 6;
    eax &= 0xFFu;
    word1C = eax;
    eax = eax << 4;
    esi = eax + ecx;
    word24 = eax;
    eax = edi;
    eax &= 0x3Fu;
    { const u32 left = eax, right = 0x25u, result = u32(left - right); carry = left < right; zero = result == 0; }
    word18 = esi;
    if (!carry && !zero) goto atA6DDE4;
    { leaveTo(c, entry - 0x84, memory<u32>(eax * 4 + 0xA6ECF8)); return; }
atA6ECE5:
    ecx = word8;
    ecx += 0xFFFFFFFCu;
    memory<u32>(ebx + 0x18) = ecx;
    edi = word84;
    esi = word80;
    ebx = word7C;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A69EA0 getF
void enter_A69EA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = esi;
    esi = edx;
    if (memory<u32>(esi) == 0) goto atA69EC4;
    eax = arg1;
    memory<u32>(esi) = 0;
    memory<u32>(eax) = 1;
    eax = 0xCE4390u;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA69EC4:
    ecx = memory<u32>(esi + 4);
    wordC = ecx;
    enter(c, entry - 0xC, 0xC0312Eu, 0xA69ECDu);
    if (eax == 0) goto atA69EDB;
    eax = 0;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA69EDB:
    edx = memory<u32>(esi + 4);
    wordC = edi;
    word10 = edx;
    word14 = 0x200u;
    edi = esi + 8;
    word18 = 1;
    word1C = edi;
    enter(c, entry - 0x1C, 0xBFB483u, 0xA69EF0u);  // LIBCRT_unmatched_00bfb483
    ecx = arg1;
    edx = 0;
    { const u32 left = edx, right = eax, result = u32(left - right); carry = left < right; }
    memory<u32>(ecx) = eax;
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= edi;
    edi = wordC;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A6A230 panic
void enter_A6A230(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = 0;
    edx |= 0xFFFFFFFFu;
    enter(c, entry - 4, 0xA67810u, 0xA6A23Au);
    word4 = eax;
    word8 = 0xD58198u;
    enter(c, entry - 8, 0xBFE3F8u, 0xA6A245u);
    eax += 0x40u;
    wordC = eax;
    enter(c, entry - 0xC, 0xBF80FDu, 0xA6A24Eu);
    eax = 0;
    c.esp = entry + 4; return;
}

// A6ABB0 findlocal
void enter_A6ABB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(esi + 4);
    if (memory<u32>(eax + 8) != 6) goto atA6ABF0;
    ecx = memory<u32>(eax);
    if (memory<u8>(ecx + 6) != 0) goto atA6ABF0;
    ecx = memory<u32>(ecx + 0x10);
    if (ecx == 0) goto atA6ABF0;
    if (esi != memory<u32>(ebx + 0x14)) goto atA6ABD3;
    edx = memory<u32>(ebx + 0x18);
    memory<u32>(esi + 0xC) = edx;
atA6ABD3:
    eax = memory<u32>(eax);
    edx = memory<u32>(eax + 0x10);
    eax = memory<u32>(esi + 0xC);
    eax -= memory<u32>(edx + 0xC);
    edx = edi;
    eax = u32(s32(eax) >> 2);
    eax -= 1;
    word4 = eax;
    enter(c, entry - 4, 0xA70230u, 0xA6ABECu);  // luaF_getlocalname
    if (eax != 0) goto atA6AC12;
atA6ABF0:
    if (esi != memory<u32>(ebx + 0x14)) goto atA6ABFA;
    eax = memory<u32>(ebx + 8);
    goto atA6ABFD;
atA6ABFA:
    eax = memory<u32>(esi + 0x1C);
atA6ABFD:
    eax -= memory<u32>(esi);
    eax = u32(s32(eax) >> 4);
    if (s32(eax) < s32(edi)) goto atA6AC10;
    if (s32(edi) <= 0) goto atA6AC10;
    eax = 0xD5828Cu;  // "(*temporary)"
    c.esp = entry + 4; return;
atA6AC10:
    eax = 0;
atA6AC12:
    c.esp = entry + 4; return;
}

// A6B310 luaG_checkcode
void enter_A6B310(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    eax = memory<u32>(ecx + 0x2C);
    word4 = 0xFFu;
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, 0xA6AED0u, 0xA6B31Fu);  // symbexec
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax = 0 - eax;
    c.esp = entry + 4; return;
}

// A6FF70 luaF_newupval
void enter_A6FF70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = esi;
    word8 = edi;
    wordC = 0x20u;
    word10 = 0;
    edx = 0;
    edi = ecx;
    enter(c, entry - 0x10, 0xA70A10u, 0xA6FF7Fu);  // luaM_realloc_
    esi = eax;
    wordC = 0xAu;
    edx = esi;
    ecx = edi;
    enter(c, entry - 0xC, 0xA6D020u, 0xA6FF8Cu);
    eax = esi + 0x10;
    memory<u32>(esi + 8) = eax;
    memory<u32>(eax + 8) = 0;
    edi = word8;
    eax = esi;
    esi = word4;
    c.esp = entry + 4; return;
}

// A70110 luaF_newproto
void enter_A70110(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    word10 = 0x4Cu;
    ebx = 0;
    word14 = ebx;
    edx = 0;
    edi = ecx;
    enter(c, entry - 0x14, 0xA70A10u, 0xA70121u);  // luaM_realloc_
    esi = eax;
    word10 = 9;
    edx = esi;
    ecx = edi;
    enter(c, entry - 0x10, 0xA6D020u, 0xA7012Eu);
    edi = wordC;
    memory<u32>(esi + 8) = ebx;
    memory<u32>(esi + 0x28) = ebx;
    memory<u32>(esi + 0x10) = ebx;
    memory<u32>(esi + 0x34) = ebx;
    memory<u32>(esi + 0xC) = ebx;
    memory<u32>(esi + 0x2C) = ebx;
    memory<u32>(esi + 0x30) = ebx;
    memory<u32>(esi + 0x24) = ebx;
    memory<u8>(esi + 0x48) = u8(u8(ebx));
    memory<u32>(esi + 0x1C) = ebx;
    memory<u8>(esi + 0x49) = u8(u8(ebx));
    memory<u8>(esi + 0x4A) = u8(u8(ebx));
    memory<u8>(esi + 0x4B) = u8(u8(ebx));
    memory<u32>(esi + 0x14) = ebx;
    memory<u32>(esi + 0x38) = ebx;
    memory<u32>(esi + 0x18) = ebx;
    memory<u32>(esi + 0x3C) = ebx;
    memory<u32>(esi + 0x40) = ebx;
    memory<u32>(esi + 0x20) = ebx;
    eax = esi;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A70280 luaZ_fill
void enter_A70280(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    u32& esp = c.esp;
    push(c, ebp);
    ebp = esp;
    push(c, ecx);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(esi + 0x10);
    edx = memory<u32>(esi + 0xC);
    eax = ebp - 4;
    push(c, eax);
    eax = memory<u32>(esi + 8);
    enter(c, esp, eax, 0xA70296u);
    if (eax == 0) goto atA702B9;
    ecx = memory<u32>(ebp - 4);
    if (ecx == 0) goto atA702B9;
    ecx += 0xFFFFFFFFu;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi) = ecx;
    ecx = memory<u8>(eax);
    eax += 1;
    memory<u32>(esi + 4) = eax;
    eax = ecx;
    esi = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
atA702B9:
    eax |= 0xFFFFFFFFu;
    esi = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// A702D0 luaZ_lookahead
void enter_A702D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    push(c, ecx);
    push(c, esi);
    esi = ecx;
    if (memory<u32>(esi) != 0) goto atA7031F;
    ecx = memory<u32>(esi + 0x10);
    edx = memory<u32>(esi + 0xC);
    eax = ebp - 4;
    push(c, eax);
    eax = memory<u32>(esi + 8);
    enter(c, esp, eax, 0xA702EBu);
    if (eax == 0) goto atA7030C;
    ecx = memory<u32>(ebp - 4);
    if (ecx == 0) goto atA7030C;
    ecx += 0xFFFFFFFFu;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi) = ecx;
    edx = memory<u8>(eax);
    eax += 1;
    { const u32 left = edx, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 4) = eax;
    if (!zero) goto atA70314;
atA7030C:
    eax |= 0xFFFFFFFFu;
    esi = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
atA70314:
    ecx += 1;
    eax += 0xFFFFFFFFu;
    memory<u32>(esi) = ecx;
    memory<u32>(esi + 4) = eax;
atA7031F:
    ecx = memory<u32>(esi + 4);
    eax = memory<u8>(ecx);
    esi = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// A70360 luaZ_read
void enter_A70360(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    push(c, ecx);
    push(c, ebx);
    ebx = memory<u32>(ebp + 8);
    { const u32 result = u32(ebx); zero = result == 0; }
    push(c, esi);
    push(c, edi);
    memory<u32>(ebp - 4) = edx;
    esi = ecx;
    if (zero) goto atA703E0;
atA70373:
    if (memory<u32>(esi) != 0) goto atA703B3;
    ecx = memory<u32>(esi + 0x10);
    edx = memory<u32>(esi + 0xC);
    eax = ebp + 8;
    push(c, eax);
    eax = memory<u32>(esi + 8);
    enter(c, esp, eax, 0xA70387u);
    if (eax == 0) goto atA703EB;
    ecx = memory<u32>(ebp + 8);
    if (ecx == 0) goto atA703EB;
    ecx += 0xFFFFFFFFu;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi) = ecx;
    edx = memory<u8>(eax);
    eax += 1;
    { const u32 left = edx, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 4) = eax;
    if (zero) goto atA703EB;
    ecx += 1;
    eax += 0xFFFFFFFFu;
    memory<u32>(esi) = ecx;
    memory<u32>(esi + 4) = eax;
atA703B3:
    eax = memory<u32>(esi + 4);
    ecx = memory<u8>(eax);
    if (ecx == 0xFFFFFFFFu) goto atA703EB;
    edi = memory<u32>(esi);
    if (ebx > edi) goto atA703C6;
    edi = ebx;
atA703C6:
    ecx = memory<u32>(ebp - 4);
    push(c, edi);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0xA703D1u);  // _memcpy
    memory<u32>(esi) -= edi;
    memory<u32>(esi + 4) += edi;
    memory<u32>(ebp - 4) += edi;
    esp += 0xCu;
    ebx -= edi;
    if (ebx != 0) goto atA70373;
atA703E0:
    edi = pop(c);
    esi = pop(c);
    eax = 0;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
atA703EB:
    edi = pop(c);
    esi = pop(c);
    eax = ebx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

// A70A60 luaM_growaux_
void enter_A70A60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp -= 8;
    eax = memory<u32>(ebp + 8);
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(ebp + 0x10);
    ebx = ecx;
    ecx = memory<u32>(eax);
    eax = esi;
    memory<u32>(ebp - 4) = edx;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    { const u32 left = ecx, right = eax, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    push(c, edi);
    memory<u32>(ebp - 8) = ebx;
    if (less) goto atA70A9A;
    if (s32(ecx) < s32(esi)) goto atA70A95;
    ecx = memory<u32>(ebp + 0x14);
    push(c, ecx);
    push(c, ebx);
    enter(c, esp, 0xA6B6D0u, 0xA70A92u);
    esp += 8;
atA70A95:
    memory<u32>(ebp + 0x10) = esi;
    goto atA70AB3;
atA70A9A:
    eax = ecx + ecx;
    { const u32 left = eax, right = 4, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp + 0x10) = eax;
    if (!less) goto atA70AB1;
    memory<u32>(ebp + 0x10) = 4;
    esi = memory<u32>(ebp + 0x10);
    goto atA70AB3;
atA70AB1:
    esi = eax;
atA70AB3:
    ecx = memory<u32>(ebp + 0xC);
    edx = 0;
    eax = 0xFFFFFFFDu;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    edi = esi + 1;
    if (edi > eax) goto atA70B10;
    edx = memory<u32>(ebp + 8);
    esi *= ecx;
    edi = memory<u32>(edx);
    ebx = memory<u32>(ebx + 0x10);
    edi *= ecx;
    edx = memory<u32>(ebp - 4);
    ecx = memory<u32>(ebx + 0x10);
    eax = memory<u32>(ebx + 0xC);
    push(c, esi);
    push(c, edi);
    enter(c, esp, eax, 0xA70AE1u);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp + 0x14) = eax;
    if (!zero) goto atA70AFA;
    { const u32 result = u32(esi); carry = false; zero = result == 0; }
    if (carry || zero) goto atA70AFA;
    ecx = memory<u32>(ebp - 8);
    edx = eax + 4;
    enter(c, esp, 0xA69330u, 0xA70AF7u);
    eax = memory<u32>(ebp + 0x14);
atA70AFA:
    ecx = memory<u32>(ebp + 0x10);
    edx = memory<u32>(ebp + 8);
    esi -= edi;
    memory<u32>(ebx + 0x44) += esi;
    edi = pop(c);
    esi = pop(c);
    memory<u32>(edx) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
atA70B10:
    push(c, 0xD58718u);  // "memory allocation error: block too big"
    push(c, ebx);
    enter(c, esp, 0xA6B6D0u, 0xA70B1Bu);
    ecx = memory<u32>(ebp + 8);
    esp += 8;
    edi = pop(c);
    memory<u32>(ecx) = esi;
    esi = pop(c);
    eax = 0;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// A70B30 save
void enter_A70B30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = esi;
    esi = memory<u32>(ebx + 0x3C);
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(esi + 8);
    ecx += 1;
    if (ecx <= eax) goto atA70B81;
    if (eax < 0x7FFFFFFEu) goto atA70B59;
    wordC = 0;
    edx = 0xD58848u;  // "lexical element too long"
    ecx = ebx;
    enter(c, entry - 0xC, 0xA70C70u, 0xA70B59u);  // luaX_lexerror
atA70B59:
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(ebx + 0x34);
    wordC = edi;
    edi = eax + eax;
    edx = edi + 1;
    if (edx > 0xFFFFFFFDu) goto atA70B76;
    edx = memory<u32>(esi);
    word10 = edi;
    word14 = eax;
    enter(c, entry - 0x14, 0xA70A10u, 0xA70B74u);  // luaM_realloc_
    goto atA70B7B;
atA70B76:
    enter(c, entry - 0xC, 0xA709F0u, 0xA70B7Bu);  // luaM_toobig
atA70B7B:
    memory<u32>(esi + 8) = edi;
    memory<u32>(esi) = eax;
    edi = wordC;
atA70B81:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    setLow(edx, part<u8>(arg1, 0));
    memory<u8>(eax + ecx) = u8(u8(edx));
    memory<u32>(esi + 4) += 1;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A70BF0 luaX_token2str
void enter_A70BF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = esi;
    esi = edx;
    { const u32 left = esi, right = 0x101u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word8 = edi;
    edi = ecx;
    if (!less) goto atA70C34;
    wordC = esi;
    enter(c, entry - 0xC, 0xBFDC05u, 0xA70C04u);
    { const u32 result = u32(eax); zero = result == 0; }
    wordC = esi;
    if (zero) goto atA70C20;
    eax = memory<u32>(edi + 0x34);
    word10 = 0xD58864u;  // "char(%d)"
    word14 = eax;
    enter(c, entry - 0x14, 0xA6BF60u, 0xA70C1Au);
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA70C20:
    ecx = memory<u32>(edi + 0x34);
    word10 = 0xD577F4u;
    word14 = ecx;
    enter(c, entry - 0x14, 0xA6BF60u, 0xA70C2Eu);
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA70C34:
    eax = memory<u32>(esi * 4 + 0xD583C4);
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A70C70 luaX_lexerror
void enter_A70C70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70);
    word4 = ebp;
    ebp = (entry - 4);
    word58 = ebx;
    word5C = esi;
    ebx = ecx;
    esi = edx;
    edx = memory<u32>(ebx + 0x40);
    word60 = 0x50u;
    edx += 0x10u;
    ecx = entry - 0x54;
    enter(c, entry - 0x60, 0xA6BF80u, 0xA70C8Cu);  // luaO_chunkid
    eax = memory<u32>(ebx + 4);
    edx = memory<u32>(ebx + 0x34);
    word60 = esi;
    word64 = eax;
    ecx = entry - 0x54;
    word68 = ecx;
    word6C = 0xD582E8u;  // "%s:%d: %s"
    word70 = edx;
    enter(c, entry - 0x70, 0xA6BF60u, 0xA70CA3u);
    edx = arg1;
    { const u32 result = u32(edx); zero = result == 0; }
    esi = eax;
    if (zero) goto atA70CE7;
    if (s32(edx) < 284) goto atA70CCD;
    if (s32(edx) > 286) goto atA70CCD;
    word60 = 0;
    enter(c, entry - 0x60, 0xA70B30u, 0xA70CC6u);  // save
    eax = memory<u32>(ebx + 0x3C);
    eax = memory<u32>(eax);
    goto atA70CD4;
atA70CCD:
    ecx = ebx;
    enter(c, entry - 0x5C, 0xA70BF0u, 0xA70CD4u);  // luaX_token2str
atA70CD4:
    ecx = memory<u32>(ebx + 0x34);
    word60 = eax;
    word64 = esi;
    word68 = 0xD58870u;  // "%s near '%s'"
    word6C = ecx;
    enter(c, entry - 0x6C, 0xA6BF60u, 0xA70CE4u);
atA70CE7:
    ecx = memory<u32>(ebx + 0x34);
    edx = 3;
    enter(c, entry - 0x5C, 0xA69330u, 0xA70CF4u);
    esi = word5C;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A70D00 luaX_syntaxerror
void enter_A70D00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ecx + 0x10);
    word4 = eax;
    enter(c, entry - 4, 0xA70C70u, 0xA70D09u);  // luaX_lexerror
    c.esp = entry + 4; return;
}

// A70D10 luaX_newstring
void enter_A70D10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    word8 = ebx;
    wordC = esi;
    esi = ecx;
    word10 = edi;
    edi = memory<u32>(esi + 0x34);
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, 0xA6FD10u, 0xA70D26u);
    ecx = memory<u32>(esi + 0x30);
    edx = memory<u32>(ecx + 4);
    ebx = eax;
    word14 = ebx;
    ecx = edi;
    enter(c, entry - 0x14, 0xA6FB70u, 0xA70D36u);  // luaH_setstr
    if (memory<u32>(eax + 8) != 0) goto atA70D49;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 8) = 1;
atA70D49:
    edi = word10;
    esi = wordC;
    eax = ebx;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A70DE0 luaX_setinput
void enter_A70DE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    word8 = esi;
    esi = edx;
    edx = arg2;
    memory<u32>(esi + 0x38) = eax;
    eax = 1;
    memory<u32>(esi + 4) = eax;
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(esi + 0x3C);
    memory<u8>(esi + 0x44) = u8(0x2Eu);
    memory<u32>(esi + 0x34) = ecx;
    memory<u32>(esi + 0x20) = 0x11Fu;
    memory<u32>(esi + 0x30) = 0;
    memory<u32>(esi + 0x40) = edx;
    edx = memory<u32>(eax + 8);
    wordC = 0x20u;
    word10 = edx;
    edx = memory<u32>(eax);
    enter(c, entry - 0x10, 0xA70A10u, 0xA70E22u);  // luaM_realloc_
    ecx = memory<u32>(esi + 0x3C);
    memory<u32>(ecx) = eax;
    edx = memory<u32>(esi + 0x3C);
    memory<u32>(edx + 8) = 0x20u;
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    if (carry || zero) goto atA70E55;
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax + 4);
    edx = memory<u8>(ecx);
    ecx += 1;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(esi) = edx;
    esi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA70E55:
    ecx = memory<u32>(esi + 0x38);
    enter(c, entry - 8, 0xA70280u, 0xA70E5Du);  // luaZ_fill
    memory<u32>(esi) = eax;
    esi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A70E70 check_next
void enter_A70E70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebx;
    ebx = eax;
    eax = memory<u32>(ebx);
    word8 = eax;
    wordC = ecx;
    enter(c, entry - 0xC, 0xBF86F0u, 0xA70E7Cu);  // _strchr
    if (eax != 0) goto atA70E85;
    ebx = word4;
    c.esp = entry + 4; return;
atA70E85:
    edx = memory<u32>(ebx);
    word8 = edx;
    enter(c, entry - 8, 0xA70B30u, 0xA70E8Du);  // save
    eax = memory<u32>(ebx + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(ebx + 0x38);
    if (carry || zero) goto atA70EB3;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(ebx) = eax;
    eax = 1;
    ebx = word4;
    c.esp = entry + 4; return;
atA70EB3:
    enter(c, entry - 4, 0xA70280u, 0xA70EB8u);  // luaZ_fill
    memory<u32>(ebx) = eax;
    eax = 1;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A70EF0 trydecpoint
void enter_A70EF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    word4 = ebp;
    ebp = (entry - 4);
    word5C = ebx;
    word60 = esi;
    ebx = eax;
    enter(c, entry - 0x60, 0xC03806u, 0xA70EFFu);
    { const u32 result = u32(eax); zero = result == 0; }
    setLow(ecx, memory<u8>(ebx + 0x44));
    part<u8>(word8, 3) = u8(u8(ecx));
    if (zero) goto atA70F10;
    edx = memory<u32>(eax);
    edx = u32(s32(s8(memory<u8>(edx))));
    goto atA70F15;
atA70F10:
    edx = 0x2Eu;
atA70F15:
    ecx = memory<u32>(ebx + 0x3C);
    memory<u8>(ebx + 0x44) = u8(u8(edx));
    eax = memory<u32>(ecx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = memory<u32>(ecx);
    if (zero) goto atA70F36;
atA70F24:
    setLow(ecx, part<u8>(word8, 3));
    eax -= 1;
    if (memory<u8>(esi + eax) != u8(ecx)) goto atA70F32;
    memory<u8>(esi + eax) = u8(u8(edx));
atA70F32:
    if (eax != 0) goto atA70F24;
atA70F36:
    eax = memory<u32>(ebx + 0x3C);
    edx = arg1;
    ecx = memory<u32>(eax);
    enter(c, entry - 0x60, 0xA6BB20u, 0xA70F43u);  // luaO_str2d
    if (eax != 0) goto atA70FC2;
    ecx = memory<u32>(ebx + 0x3C);
    eax = memory<u32>(ecx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    setLow(edx, memory<u8>(ebx + 0x44));
    esi = memory<u32>(ecx);
    if (zero) goto atA70F66;
atA70F56:
    eax -= 1;
    if (memory<u8>(esi + eax) != u8(edx)) goto atA70F62;
    memory<u8>(esi + eax) = u8(0x2Eu);
atA70F62:
    if (eax != 0) goto atA70F56;
atA70F66:
    edx = memory<u32>(ebx + 0x40);
    word64 = 0x50u;
    edx += 0x10u;
    ecx = entry - 0x58;
    enter(c, entry - 0x64, 0xA6BF80u, 0xA70F76u);  // luaO_chunkid
    ecx = memory<u32>(ebx + 4);
    eax = memory<u32>(ebx + 0x34);
    word64 = 0xD5889Cu;  // "malformed number"
    word68 = ecx;
    edx = entry - 0x58;
    word6C = edx;
    word70 = 0xD582E8u;  // "%s:%d: %s"
    word74 = eax;
    enter(c, entry - 0x74, 0xA6BF60u, 0xA70F91u);
    word64 = 0;
    esi = eax;
    enter(c, entry - 0x64, 0xA70B30u, 0xA70F9Du);  // save
    ecx = memory<u32>(ebx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(ebx + 0x34);
    word64 = eax;
    word68 = esi;
    word6C = 0xD58870u;  // "%s near '%s'"
    word70 = edx;
    enter(c, entry - 0x70, 0xA6BF60u, 0xA70FB2u);
    ecx = memory<u32>(ebx + 0x34);
    edx = 3;
    enter(c, entry - 0x60, 0xA69330u, 0xA70FC2u);
atA70FC2:
    esi = word60;
    ebx = word5C;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A70FD0 read_numeral
void enter_A70FD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    word4 = ebp;
    ebp = (entry - 4);
    word5C = ebx;
    word60 = edi;
atA70FD8:
    edi = memory<u32>(esi + 0x3C);
    eax = memory<u32>(esi);
    ecx = memory<u32>(edi + 4);
    word8 = eax;
    eax = memory<u32>(edi + 8);
    ecx += 1;
    if (ecx <= eax) goto atA71055;
    if (eax < 0x7FFFFFFEu) goto atA7102F;
    edx = memory<u32>(esi + 0x40);
    word64 = 0x50u;
    edx += 0x10u;
    ecx = entry - 0x58;
    enter(c, entry - 0x64, 0xA6BF80u, 0xA71004u);  // luaO_chunkid
    edx = memory<u32>(esi + 4);
    ecx = memory<u32>(esi + 0x34);
    word64 = 0xD58848u;  // "lexical element too long"
    word68 = edx;
    eax = entry - 0x58;
    word6C = eax;
    word70 = 0xD582E8u;  // "%s:%d: %s"
    word74 = ecx;
    enter(c, entry - 0x74, 0xA6BF60u, 0xA7101Fu);
    ecx = memory<u32>(esi + 0x34);
    edx = 3;
    enter(c, entry - 0x60, 0xA69330u, 0xA7102Fu);
atA7102F:
    eax = memory<u32>(edi + 8);
    ecx = memory<u32>(esi + 0x34);
    ebx = eax + eax;
    edx = ebx + 1;
    if (edx > 0xFFFFFFFDu) goto atA7104B;
    edx = memory<u32>(edi);
    word64 = ebx;
    word68 = eax;
    enter(c, entry - 0x68, 0xA70A10u, 0xA71049u);  // luaM_realloc_
    goto atA71050;
atA7104B:
    enter(c, entry - 0x60, 0xA709F0u, 0xA71050u);  // luaM_toobig
atA71050:
    memory<u32>(edi) = eax;
    memory<u32>(edi + 8) = ebx;
atA71055:
    ecx = memory<u32>(edi + 4);
    eax = memory<u32>(edi);
    setLow(edx, part<u8>(word8, 0));
    memory<u8>(eax + ecx) = u8(u8(edx));
    memory<u32>(edi + 4) += 1;
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71083;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71088;
atA71083:
    enter(c, entry - 0x60, 0xA70280u, 0xA71088u);  // luaZ_fill
atA71088:
    word64 = eax;
    memory<u32>(esi) = eax;
    enter(c, entry - 0x64, 0xBFD8A1u, 0xA71090u);
    if (eax != 0) goto atA70FD8;
    if (memory<u32>(esi) == 0x2Eu) goto atA70FD8;
    eax = memory<u32>(esi);
    word64 = eax;
    word68 = 0xD588B4u;
    enter(c, entry - 0x68, 0xBF86F0u, 0xA710B1u);  // _strchr
    if (eax == 0) goto atA710F4;
    ecx = memory<u32>(esi);
    word64 = ecx;
    ebx = esi;
    enter(c, entry - 0x64, 0xA70B30u, 0xA710C2u);  // save
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA710E1;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA710E6;
atA710E1:
    enter(c, entry - 0x60, 0xA70280u, 0xA710E6u);  // luaZ_fill
atA710E6:
    memory<u32>(esi) = eax;
    ecx = 0xD588B0u;
    eax = esi;
    enter(c, entry - 0x60, 0xA70E70u, 0xA710F4u);  // check_next
atA710F4:
    eax = memory<u32>(esi);
    word64 = eax;
    enter(c, entry - 0x64, 0xBFDA8Du, 0xA710FCu);
    if (eax != 0) goto atA7110C;
    if (memory<u32>(esi) != 0x5Fu) goto atA711C8;
atA7110C:
    edi = memory<u32>(esi + 0x3C);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(edi + 8);
    ecx = memory<u32>(esi);
    edx += 1;
    { const u32 left = edx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    word8 = ecx;
    if (carry || zero) goto atA71189;
    if (eax < 0x7FFFFFFEu) goto atA71163;
    edx = memory<u32>(esi + 0x40);
    word64 = 0x50u;
    edx += 0x10u;
    ecx = entry - 0x58;
    enter(c, entry - 0x64, 0xA6BF80u, 0xA71138u);  // luaO_chunkid
    eax = memory<u32>(esi + 4);
    edx = memory<u32>(esi + 0x34);
    word64 = 0xD58848u;  // "lexical element too long"
    word68 = eax;
    ecx = entry - 0x58;
    word6C = ecx;
    word70 = 0xD582E8u;  // "%s:%d: %s"
    word74 = edx;
    enter(c, entry - 0x74, 0xA6BF60u, 0xA71153u);
    ecx = memory<u32>(esi + 0x34);
    edx = 3;
    enter(c, entry - 0x60, 0xA69330u, 0xA71163u);
atA71163:
    eax = memory<u32>(edi + 8);
    ebx = eax + eax;
    ecx = ebx + 1;
    { const u32 left = ecx, right = 0xFFFFFFFDu, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x34);
    if (!carry && !zero) goto atA7117F;
    edx = memory<u32>(edi);
    word64 = ebx;
    word68 = eax;
    enter(c, entry - 0x68, 0xA70A10u, 0xA7117Du);  // luaM_realloc_
    goto atA71184;
atA7117F:
    enter(c, entry - 0x60, 0xA709F0u, 0xA71184u);  // luaM_toobig
atA71184:
    memory<u32>(edi) = eax;
    memory<u32>(edi + 8) = ebx;
atA71189:
    eax = memory<u32>(edi + 4);
    edx = memory<u32>(edi);
    setLow(ecx, part<u8>(word8, 0));
    memory<u8>(edx + eax) = u8(u8(ecx));
    memory<u32>(edi + 4) += 1;
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA711BC;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(esi) = eax;
    goto atA710F4;
atA711BC:
    enter(c, entry - 0x60, 0xA70280u, 0xA711C1u);  // luaZ_fill
    memory<u32>(esi) = eax;
    goto atA710F4;
atA711C8:
    word64 = 0;
    ebx = esi;
    enter(c, entry - 0x64, 0xA70B30u, 0xA711D1u);  // save
    ecx = memory<u32>(esi + 0x3C);
    eax = memory<u32>(ecx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    setLow(edx, memory<u8>(esi + 0x44));
    ecx = memory<u32>(ecx);
    if (zero) goto atA711F0;
atA711E0:
    eax -= 1;
    if (memory<u8>(ecx + eax) != 0x2Eu) goto atA711EC;
    memory<u8>(ecx + eax) = u8(u8(edx));
atA711EC:
    if (eax != 0) goto atA711E0;
atA711F0:
    eax = memory<u32>(esi + 0x3C);
    edi = arg1;
    ecx = memory<u32>(eax);
    edx = edi;
    enter(c, entry - 0x60, 0xA6BB20u, 0xA711FFu);  // luaO_str2d
    if (eax != 0) goto atA7120B;
    word64 = edi;
    eax = esi;
    enter(c, entry - 0x64, 0xA70EF0u, 0xA7120Bu);  // trydecpoint
atA7120B:
    edi = word60;
    ebx = word5C;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A71220 skip_sep
void enter_A71220(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    word4 = ebp;
    ebp = (entry - 4);
    word64 = ebx;
    word68 = edi;
    edi = memory<u32>(esi);
    word6C = edi;
    ebx = esi;
    word8 = 0;
    word10 = edi;
    enter(c, entry - 0x6C, 0xA70B30u, 0xA7123Cu);  // save
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA7125B;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71260;
atA7125B:
    enter(c, entry - 0x68, 0xA70280u, 0xA71260u);  // luaZ_fill
atA71260:
    { const u32 left = eax, right = 0x3Du, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (!zero) goto atA71334;
    goto atA71270;
atA71270:
    ebx = memory<u32>(esi + 0x3C);
    eax = memory<u32>(esi);
    ecx = memory<u32>(ebx + 4);
    wordC = eax;
    eax = memory<u32>(ebx + 8);
    ecx += 1;
    if (ecx <= eax) goto atA712ED;
    if (eax < 0x7FFFFFFEu) goto atA712C7;
    edx = memory<u32>(esi + 0x40);
    word6C = 0x50u;
    edx += 0x10u;
    ecx = entry - 0x60;
    enter(c, entry - 0x6C, 0xA6BF80u, 0xA7129Cu);  // luaO_chunkid
    edx = memory<u32>(esi + 4);
    ecx = memory<u32>(esi + 0x34);
    word6C = 0xD58848u;  // "lexical element too long"
    word70 = edx;
    eax = entry - 0x60;
    word74 = eax;
    word78 = 0xD582E8u;  // "%s:%d: %s"
    word7C = ecx;
    enter(c, entry - 0x7C, 0xA6BF60u, 0xA712B7u);
    ecx = memory<u32>(esi + 0x34);
    edx = 3;
    enter(c, entry - 0x68, 0xA69330u, 0xA712C7u);
atA712C7:
    eax = memory<u32>(ebx + 8);
    ecx = memory<u32>(esi + 0x34);
    edi = eax + eax;
    edx = edi + 1;
    if (edx > 0xFFFFFFFDu) goto atA712E3;
    edx = memory<u32>(ebx);
    word6C = edi;
    word70 = eax;
    enter(c, entry - 0x70, 0xA70A10u, 0xA712E1u);  // luaM_realloc_
    goto atA712E8;
atA712E3:
    enter(c, entry - 0x68, 0xA709F0u, 0xA712E8u);  // luaM_toobig
atA712E8:
    memory<u32>(ebx) = eax;
    memory<u32>(ebx + 8) = edi;
atA712ED:
    ecx = memory<u32>(ebx + 4);
    eax = memory<u32>(ebx);
    setLow(edx, part<u8>(wordC, 0));
    memory<u8>(eax + ecx) = u8(u8(edx));
    edi = 1;
    memory<u32>(ebx + 4) += edi;
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA7131E;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += edi;
    memory<u32>(ecx + 4) = edx;
    goto atA71323;
atA7131E:
    enter(c, entry - 0x68, 0xA70280u, 0xA71323u);  // luaZ_fill
atA71323:
    word8 += edi;
    { const u32 left = eax, right = 0x3Du, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (zero) goto atA71270;
    edi = word10;
atA71334:
    { const u32 left = memory<u32>(esi), right = edi, result = u32(left - right); zero = result == 0; }
    edi = word68;
    ebx = word64;
    if (!zero) goto atA71341;
    eax = word8;
    ebp = word4;
    c.esp = entry + 4; return;
atA71341:
    eax |= 0xFFFFFFFFu;
    eax -= word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A71350 read_long_string
void enter_A71350(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    word4 = ebp;
    ebp = (entry - 4);
    word5C = ebx;
    word60 = esi;
    ebx = eax;
    eax = memory<u32>(ebx);
    word64 = edi;
    edi = 0;
    word68 = eax;
    word8 = edi;
    enter(c, entry - 0x68, 0xA70B30u, 0xA71368u);  // save
    eax = memory<u32>(ebx + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(ebx + 0x38);
    if (carry || zero) goto atA71387;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA7138C;
atA71387:
    enter(c, entry - 0x64, 0xA70280u, 0xA7138Cu);  // luaZ_fill
atA7138C:
    { const u32 left = eax, right = 0xAu, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx) = eax;
    if (zero) goto atA71398;
    if (eax != 0xDu) goto atA713A0;
atA71398:
    esi = ebx;
    enter(c, entry - 0x64, 0xA70D60u, 0xA7139Fu);
atA713A0:
    eax = memory<u32>(ebx);
    ecx = eax + 1;
    if (ecx > 0x5Eu) goto atA71535;
    ecx = memory<u8>(ecx + 0xA71584);
    switch (ecx) {
    case 0: goto atA713BC;
    case 1: goto atA71513;
    case 2: goto atA7141A;
    case 3: goto atA7146A;
    case 4: goto atA71535;
    default: x32::trap(c, 0xA713B5u); return;
    }
atA713BC:
    { const u32 left = arg1, right = edi, result = u32(left - right); zero = result == 0; }
    esi = 0xD588D0u;  // "unfinished long string"
    if (!zero) goto atA713CB;
    esi = 0xD588B8u;  // "unfinished long comment"
atA713CB:
    edx = memory<u32>(ebx + 0x40);
    word68 = 0x50u;
    edx += 0x10u;
    ecx = entry - 0x58;
    enter(c, entry - 0x68, 0xA6BF80u, 0xA713DBu);  // luaO_chunkid
    edx = memory<u32>(ebx + 4);
    ecx = memory<u32>(ebx + 0x34);
    word68 = esi;
    word6C = edx;
    eax = entry - 0x58;
    word70 = eax;
    word74 = 0xD582E8u;  // "%s:%d: %s"
    word78 = ecx;
    enter(c, entry - 0x78, 0xA6BF60u, 0xA713F2u);
    edx = memory<u32>(0xD58840u);
    word7C = edx;
    word80 = eax;
    eax = memory<u32>(ebx + 0x34);
    word84 = 0xD58870u;  // "%s near '%s'"
    word88 = eax;
    enter(c, entry - 0x88, 0xA6BF60u, 0xA71408u);
    ecx = memory<u32>(ebx + 0x34);
    edx = 3;
    enter(c, entry - 0x64, 0xA69330u, 0xA71418u);
    goto atA713A0;
atA7141A:
    esi = ebx;
    enter(c, entry - 0x64, 0xA71220u, 0xA71421u);  // skip_sep
    if (eax != arg2) goto atA713A0;
    ecx = memory<u32>(ebx);
    word68 = ecx;
    enter(c, entry - 0x68, 0xA70B30u, 0xA71432u);  // save
    eax = memory<u32>(ebx + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(ebx + 0x38);
    if (carry || zero) goto atA7145A;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    word8 += 1;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(ebx) = eax;
    goto atA713A0;
atA7145A:
    enter(c, entry - 0x64, 0xA70280u, 0xA7145Fu);  // luaZ_fill
    word8 += 1;
    memory<u32>(ebx) = eax;
    goto atA713A0;
atA7146A:
    esi = ebx;
    enter(c, entry - 0x64, 0xA71220u, 0xA71471u);  // skip_sep
    if (eax != arg2) goto atA713A0;
    eax = memory<u32>(ebx);
    word68 = eax;
    enter(c, entry - 0x68, 0xA70B30u, 0xA71482u);  // save
    eax = memory<u32>(ebx + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(ebx + 0x38);
    if (carry || zero) goto atA714A1;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA714A6;
atA714A1:
    enter(c, entry - 0x64, 0xA70280u, 0xA714A6u);  // luaZ_fill
atA714A6:
    edx = arg2;
    word8 -= 1;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx) = eax;
    if (!zero) goto atA714BC;
    if (s32(word8) >= s32(edi)) goto atA713A0;
atA714BC:
    if (arg1 == edi) goto atA7150A;
    ecx = memory<u32>(ebx + 0x3C);
    eax = edx + edx;
    esi = eax;
    eax = memory<u32>(ecx + 4);
    ecx = memory<u32>(ecx);
    eax -= esi;
    esi = memory<u32>(ebx + 0x34);
    eax -= 4;
    edx = ecx + edx + 2;
    word68 = eax;
    ecx = esi;
    enter(c, entry - 0x68, 0xA6FD10u, 0xA714E2u);
    edx = memory<u32>(ebx + 0x30);
    edx = memory<u32>(edx + 4);
    edi = eax;
    word68 = edi;
    ecx = esi;
    enter(c, entry - 0x68, 0xA6FB70u, 0xA714F2u);  // luaH_setstr
    if (memory<u32>(eax + 8) != 0) goto atA71505;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 8) = 1;
atA71505:
    eax = arg1;
    memory<u32>(eax) = edi;
atA7150A:
    edi = word64;
    esi = word60;
    ebx = word5C;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA71513:
    word68 = 0xAu;
    enter(c, entry - 0x68, 0xA70B30u, 0xA7151Au);  // save
    esi = ebx;
    enter(c, entry - 0x64, 0xA70D60u, 0xA71521u);
    if (arg1 != edi) goto atA713A0;
    eax = memory<u32>(ebx + 0x3C);
    memory<u32>(eax + 4) = edi;
    goto atA713A0;
atA71535:
    if (arg1 == edi) goto atA71540;
    word68 = eax;
    enter(c, entry - 0x68, 0xA70B30u, 0xA71540u);  // save
atA71540:
    eax = memory<u32>(ebx + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(ebx + 0x38);
    if (carry || zero) goto atA71564;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(ebx) = eax;
    goto atA713A0;
atA71564:
    enter(c, entry - 0x64, 0xA70280u, 0xA71569u);  // luaZ_fill
    memory<u32>(ebx) = eax;
    goto atA713A0;
}

// A71B10 llex
void enter_A71B10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    word4 = ebp;
    ebp = (entry - 4);
    word58 = ebx;
    word5C = esi;
    esi = eax;
    eax = memory<u32>(esi + 0x3C);
    word60 = edi;
    edi = 0;
    memory<u32>(eax + 4) = edi;
atA71B23:
    ecx = memory<u32>(esi);
    eax = ecx + 1;
    if (eax > 0x7Fu) goto atA71C14;
    edx = memory<u8>(eax + 0xA72140);
    switch (edx) {
    case 0: goto atA72010;
    case 1: goto atA71B3F;
    case 2: goto atA71EE5;
    case 3: goto atA71B46;
    case 4: goto atA71F01;
    case 5: goto atA71D74;
    case 6: goto atA71CF9;
    case 7: goto atA71DEF;
    case 8: goto atA71C63;
    case 9: goto atA71E6A;
    case 10: goto atA71C14;
    default: x32::trap(c, 0xA71B38u); return;
    }
atA71B3F:
    enter(c, entry - 0x60, 0xA70D60u, 0xA71B44u);
    goto atA71B23;
atA71B46:
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71B65;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71B6A;
atA71B65:
    enter(c, entry - 0x60, 0xA70280u, 0xA71B6Au);  // luaZ_fill
atA71B6A:
    { const u32 left = eax, right = 0x2Du, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (!zero) goto atA71C55;
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71B94;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71B99;
atA71B94:
    enter(c, entry - 0x60, 0xA70280u, 0xA71B99u);  // luaZ_fill
atA71B99:
    { const u32 left = eax, right = 0x5Bu, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (!zero) goto atA71BC3;
    enter(c, entry - 0x60, 0xA71220u, 0xA71BA5u);  // skip_sep
    { const u32 left = eax, right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = memory<u32>(esi + 0x3C);
    memory<u32>(ecx + 4) = edi;
    if (less) goto atA71BC3;
    word64 = eax;
    word68 = edi;
    eax = esi;
    enter(c, entry - 0x68, 0xA71350u, 0xA71BB8u);  // read_long_string
    edx = memory<u32>(esi + 0x3C);
    memory<u32>(edx + 4) = edi;
    goto atA71B23;
atA71BC3:
    if (memory<u32>(esi) == 0xAu) goto atA71B23;
atA71BD0:
    eax = memory<u32>(esi);
    if (eax == 0xDu) goto atA71B23;
    if (eax == 0xFFFFFFFFu) goto atA71B23;
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71C03;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71C08;
atA71C03:
    enter(c, entry - 0x60, 0xA70280u, 0xA71C08u);  // luaZ_fill
atA71C08:
    { const u32 left = eax, right = 0xAu, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (!zero) goto atA71BD0;
    goto atA71B23;
atA71C14:
    word64 = ecx;
    enter(c, entry - 0x64, 0xBFD998u, 0xA71C1Au);
    if (eax == 0) goto atA7201E;
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71C49;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(esi) = eax;
    goto atA71B23;
atA71C49:
    enter(c, entry - 0x60, 0xA70280u, 0xA71C4Eu);  // luaZ_fill
    memory<u32>(esi) = eax;
    goto atA71B23;
atA71C55:
    edi = word60;
    esi = word5C;
    eax = 0x2Du;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71C63:
    enter(c, entry - 0x60, 0xA71220u, 0xA71C68u);  // skip_sep
    if (s32(eax) < s32(edi)) goto atA71C86;
    word64 = eax;
    eax = arg1;
    word68 = eax;
    eax = esi;
    enter(c, entry - 0x68, 0xA71350u, 0xA71C78u);  // read_long_string
    edi = word60;
    esi = word5C;
    eax = 0x11Eu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71C86:
    if (eax != 0xFFFFFFFFu) goto atA71C99;
    edi = word60;
    esi = word5C;
    eax = 0x5Bu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71C99:
    edx = memory<u32>(esi + 0x40);
    word64 = 0x50u;
    edx += 0x10u;
    ecx = entry - 0x54;
    enter(c, entry - 0x64, 0xA6BF80u, 0xA71CA9u);  // luaO_chunkid
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(esi + 0x34);
    word64 = 0xD58918u;  // "invalid long string delimiter"
    word68 = ecx;
    edx = entry - 0x54;
    word6C = edx;
    word70 = 0xD582E8u;  // "%s:%d: %s"
    word74 = eax;
    enter(c, entry - 0x74, 0xA6BF60u, 0xA71CC4u);
    word64 = 0;
    ebx = esi;
    edi = eax;
    enter(c, entry - 0x64, 0xA70B30u, 0xA71CD2u);  // save
    ecx = memory<u32>(esi + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(esi + 0x34);
    word64 = eax;
    word68 = edi;
    word6C = 0xD58870u;  // "%s near '%s'"
    word70 = edx;
    enter(c, entry - 0x70, 0xA6BF60u, 0xA71CE7u);
    ecx = memory<u32>(esi + 0x34);
    edx = 3;
    enter(c, entry - 0x60, 0xA69330u, 0xA71CF7u);
    edi = 0;
atA71CF9:
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71D18;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71D1D;
atA71D18:
    enter(c, entry - 0x60, 0xA70280u, 0xA71D1Du);  // luaZ_fill
atA71D1D:
    { const u32 left = eax, right = 0x3Du, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (zero) goto atA71D32;
    edi = word60;
    esi = word5C;
    eax = 0x3Du;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71D32:
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71D5F;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    edi = word60;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x118u;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71D5F:
    enter(c, entry - 0x60, 0xA70280u, 0xA71D64u);  // luaZ_fill
    edi = word60;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x118u;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71D74:
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71D93;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71D98;
atA71D93:
    enter(c, entry - 0x60, 0xA70280u, 0xA71D98u);  // luaZ_fill
atA71D98:
    { const u32 left = eax, right = 0x3Du, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (zero) goto atA71DAD;
    edi = word60;
    esi = word5C;
    eax = 0x3Cu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71DAD:
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71DDA;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    edi = word60;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x11Au;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71DDA:
    enter(c, entry - 0x60, 0xA70280u, 0xA71DDFu);  // luaZ_fill
    edi = word60;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x11Au;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71DEF:
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71E0E;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71E13;
atA71E0E:
    enter(c, entry - 0x60, 0xA70280u, 0xA71E13u);  // luaZ_fill
atA71E13:
    { const u32 left = eax, right = 0x3Du, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (zero) goto atA71E28;
    edi = word60;
    esi = word5C;
    eax = 0x3Eu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71E28:
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71E55;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    edi = word60;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x119u;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71E55:
    enter(c, entry - 0x60, 0xA70280u, 0xA71E5Au);  // luaZ_fill
    edi = word60;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x119u;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71E6A:
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71E89;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71E8E;
atA71E89:
    enter(c, entry - 0x60, 0xA70280u, 0xA71E8Eu);  // luaZ_fill
atA71E8E:
    { const u32 left = eax, right = 0x3Du, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    if (zero) goto atA71EA3;
    edi = word60;
    esi = word5C;
    eax = 0x7Eu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71EA3:
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71ED0;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    edi = word60;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x11Bu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71ED0:
    enter(c, entry - 0x60, 0xA70280u, 0xA71ED5u);  // luaZ_fill
    edi = word60;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x11Bu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71EE5:
    eax = arg1;
    ecx = memory<u32>(esi);
    word64 = eax;
    word68 = ecx;
    eax = esi;
    enter(c, entry - 0x68, 0xA715F0u, 0xA71EF3u);
    edi = word60;
    esi = word5C;
    eax = 0x11Eu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71F01:
    edx = memory<u32>(esi);
    word64 = edx;
    ebx = esi;
    enter(c, entry - 0x64, 0xA70B30u, 0xA71F0Bu);  // save
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71F2A;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71F2F;
atA71F2A:
    enter(c, entry - 0x60, 0xA70280u, 0xA71F2Fu);  // luaZ_fill
atA71F2F:
    word64 = eax;
    word68 = 0xCE3A70u;
    memory<u32>(esi) = eax;
    enter(c, entry - 0x68, 0xBF86F0u, 0xA71F3Cu);  // _strchr
    { const u32 result = u32(eax); zero = result == 0; }
    eax = memory<u32>(esi);
    word64 = eax;
    if (zero) goto atA71FDF;
    enter(c, entry - 0x64, 0xA70B30u, 0xA71F4Fu);  // save
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71F6E;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA71F73;
atA71F6E:
    enter(c, entry - 0x60, 0xA70280u, 0xA71F73u);  // luaZ_fill
atA71F73:
    word64 = eax;
    word68 = 0xCE3A70u;
    memory<u32>(esi) = eax;
    enter(c, entry - 0x68, 0xBF86F0u, 0xA71F80u);  // _strchr
    if (eax == 0) goto atA71FD1;
    eax = memory<u32>(esi);
    word64 = eax;
    enter(c, entry - 0x64, 0xA70B30u, 0xA71F8Fu);  // save
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA71FBC;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    edi = word60;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x117u;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71FBC:
    enter(c, entry - 0x60, 0xA70280u, 0xA71FC1u);  // luaZ_fill
    edi = word60;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = 0x117u;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71FD1:
    edi = word60;
    esi = word5C;
    eax = 0x116u;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71FDF:
    enter(c, entry - 0x64, 0xBFD8A1u, 0xA71FE4u);
    if (eax != 0) goto atA71FF9;
    edi = word60;
    esi = word5C;
    eax = 0x2Eu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA71FF9:
    ecx = arg1;
    word64 = ecx;
    enter(c, entry - 0x64, 0xA70FD0u, 0xA72002u);  // read_numeral
    edi = word60;
    esi = word5C;
    eax = 0x11Cu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA72010:
    edi = word60;
    esi = word5C;
    eax = 0x11Fu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA7201E:
    edx = memory<u32>(esi);
    word64 = edx;
    enter(c, entry - 0x64, 0xBFD8A1u, 0xA72026u);
    if (eax == 0) goto atA72044;
    eax = arg1;
    word64 = eax;
    enter(c, entry - 0x64, 0xA70FD0u, 0xA72036u);  // read_numeral
    edi = word60;
    esi = word5C;
    eax = 0x11Cu;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA72044:
    ecx = memory<u32>(esi);
    word64 = ecx;
    enter(c, entry - 0x64, 0xBFD737u, 0xA7204Cu);
    if (eax != 0) goto atA72096;
    ebx = memory<u32>(esi);
    if (ebx == 0x5Fu) goto atA72096;
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA72084;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    edi = word60;
    memory<u32>(ecx + 4) = edx;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = ebx;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA72084:
    enter(c, entry - 0x60, 0xA70280u, 0xA72089u);  // luaZ_fill
    edi = word60;
    memory<u32>(esi) = eax;
    esi = word5C;
    eax = ebx;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA72096:
    eax = memory<u32>(esi);
    word64 = eax;
    ebx = esi;
    enter(c, entry - 0x64, 0xA70B30u, 0xA720A0u);  // save
    eax = memory<u32>(esi + 0x38);
    ecx = memory<u32>(eax);
    edx = ecx - 1;
    memory<u32>(eax) = edx;
    { const u32 result = u32(ecx); carry = false; zero = result == 0; }
    ecx = memory<u32>(esi + 0x38);
    if (carry || zero) goto atA720BF;
    edx = memory<u32>(ecx + 4);
    eax = memory<u8>(edx);
    edx += 1;
    memory<u32>(ecx + 4) = edx;
    goto atA720C4;
atA720BF:
    enter(c, entry - 0x60, 0xA70280u, 0xA720C4u);  // luaZ_fill
atA720C4:
    word64 = eax;
    memory<u32>(esi) = eax;
    enter(c, entry - 0x64, 0xBFDA8Du, 0xA720CCu);
    if (eax != 0) goto atA72096;
    if (memory<u32>(esi) == 0x5Fu) goto atA72096;
    eax = memory<u32>(esi + 0x3C);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(eax);
    word64 = ecx;
    ecx = esi;
    enter(c, entry - 0x64, 0xA70D10u, 0xA720E8u);  // luaX_newstring
    setLow(ecx, memory<u8>(eax + 6));
    { const u8 result = u8(u8(ecx)); carry = false; zero = result == 0; }
    if (carry || zero) goto atA72100;
    edi = word60;
    eax = u8(ecx);
    esi = word5C;
    eax += 0x100u;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
atA72100:
    edx = arg1;
    edi = word60;
    esi = word5C;
    memory<u32>(edx) = eax;
    eax = 0x11Du;
    ebx = word58;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A721C0 luaX_next
void enter_A721C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 4);
    memory<u32>(esi + 8) = eax;
    eax = 0x11Fu;
    if (memory<u32>(esi + 0x20) == eax) goto atA721F0;
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u32>(esi + 0x24);
    memory<u32>(esi + 0x10) = ecx;
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esi + 0x14) = edx;
    edx = memory<u32>(esi + 0x2C);
    memory<u32>(esi + 0x18) = ecx;
    memory<u32>(esi + 0x1C) = edx;
    memory<u32>(esi + 0x20) = eax;
    esi = word4;
    c.esp = entry + 4; return;
atA721F0:
    eax = esi + 0x18;
    word8 = eax;
    eax = esi;
    enter(c, entry - 8, 0xA71B10u, 0xA721FBu);  // llex
    memory<u32>(esi + 0x10) = eax;
    esi = word4;
    c.esp = entry + 4; return;
}

// A72200 luaX_lookahead
void enter_A72200(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    eax = esi + 0x28;
    word8 = eax;
    eax = esi;
    enter(c, entry - 8, 0xA71B10u, 0xA7220Eu);  // llex
    memory<u32>(esi + 0x20) = eax;
    esi = word4;
    c.esp = entry + 4; return;
}

// A72280 errorlimit
void enter_A72280(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    eax = memory<u32>(esi);
    eax = memory<u32>(eax + 0x3C);
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ecx;
    word8 = edx;
    if (!zero) goto atA722A9;
    ecx = memory<u32>(esi + 0x10);
    wordC = 0xD58990u;  // "main function has more than %d %s"
    word10 = ecx;
    enter(c, entry - 0x10, 0xA6BF60u, 0xA72299u);
    ecx = memory<u32>(esi + 0xC);
    word4 = 0;
    edx = eax;
    enter(c, entry - 4, 0xA70C70u, 0xA722A8u);  // luaX_lexerror
    c.esp = entry + 4; return;
atA722A9:
    edx = memory<u32>(esi + 0x10);
    wordC = eax;
    word10 = 0xD58968u;  // "function at line %d has more than %d %s"
    word14 = edx;
    enter(c, entry - 0x14, 0xA6BF60u, 0xA722B8u);
    ecx = memory<u32>(esi + 0xC);
    word4 = 0;
    edx = eax;
    enter(c, entry - 4, 0xA70C70u, 0xA722C7u);  // luaX_lexerror
    c.esp = entry + 4; return;
}

// A722D0 testnext
void enter_A722D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(ecx + 0x10);
    if (eax != arg1) goto atA722E9;
    enter(c, entry - 4, 0xA721C0u, 0xA722E0u);  // luaX_next
    eax = 1;
    ebp = word4;
    c.esp = entry + 8; return;
atA722E9:
    eax = 0;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A72350 check_match
void enter_A72350(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    { const u32 left = memory<u32>(esi + 0x10), right = edi, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (!zero) goto atA72363;
    enter(c, entry - 4, 0xA721C0u, 0xA7235Fu);  // luaX_next
    ebp = word4;
    c.esp = entry + 8; return;
atA72363:
    if (eax != memory<u32>(esi + 4)) goto atA7238E;
    edx = edi;
    enter(c, entry - 4, 0xA70BF0u, 0xA7236Fu);  // luaX_token2str
    word8 = eax;
    eax = memory<u32>(esi + 0x34);
    wordC = 0xD58958u;  // "'%s' expected"
    word10 = eax;
    enter(c, entry - 0x10, 0xA6BF60u, 0xA7237Eu);
    edx = eax;
    ecx = esi;
    enter(c, entry - 4, 0xA70D00u, 0xA7238Au);  // luaX_syntaxerror
    ebp = word4;
    c.esp = entry + 8; return;
atA7238E:
    edx = arg1;
    word8 = eax;
    enter(c, entry - 8, 0xA70BF0u, 0xA72397u);  // luaX_token2str
    wordC = eax;
    edx = edi;
    ecx = esi;
    enter(c, entry - 0xC, 0xA70BF0u, 0xA723A1u);  // luaX_token2str
    ecx = memory<u32>(esi + 0x34);
    word10 = eax;
    word14 = 0xD589B4u;  // "'%s' expected (to close '%s' at line %d)"
    word18 = ecx;
    enter(c, entry - 0x18, 0xA6BF60u, 0xA723B0u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 4, 0xA70D00u, 0xA723BCu);  // luaX_syntaxerror
    ebp = word4;
    c.esp = entry + 8; return;
}

// A72440 checkname
void enter_A72440(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    edx = 0x11Du;
    if (memory<u32>(esi + 0x10) == edx) goto atA7246C;
    ecx = esi;
    enter(c, entry, 0xA70BF0u, 0xA72451u);  // luaX_token2str
    word4 = eax;
    eax = memory<u32>(esi + 0x34);
    word8 = 0xD58958u;  // "'%s' expected"
    wordC = eax;
    enter(c, entry - 0xC, 0xA6BF60u, 0xA72460u);
    edx = eax;
    ecx = esi;
    enter(c, entry, 0xA70D00u, 0xA7246Cu);  // luaX_syntaxerror
atA7246C:
    word4 = ebx;
    ebx = memory<u32>(esi + 0x18);
    ecx = esi;
    enter(c, entry - 4, 0xA721C0u, 0xA72477u);  // luaX_next
    ecx = memory<u32>(esi + 0x30);
    edx = ebx;
    enter(c, entry - 4, 0xA76050u, 0xA72481u);  // luaK_stringK
    ecx |= 0xFFFFFFFFu;
    memory<u32>(edi + 0x10) = ecx;
    memory<u32>(edi + 0x14) = ecx;
    memory<u32>(edi) = 4;
    memory<u32>(edi + 8) = eax;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A724A0 registerlocalvar
void enter_A724A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    eax = arg1;
    edx = memory<u32>(eax + 0x30);
    ecx = u32(s32(s16(memory<u16>(edx + 0x30))));
    wordC = ebx;
    word10 = esi;
    word14 = edi;
    edi = memory<u32>(edx);
    esi = memory<u32>(edi + 0x38);
    ebx = edi + 0x38;
    ecx += 1;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word8 = edx;
    if (less || zero) goto atA724E1;
    edx = memory<u32>(edi + 0x18);
    ecx = memory<u32>(eax + 0x34);
    word18 = 0xD589E0u;  // "too many local variables"
    word1C = 0x7FFFu;
    word20 = 0xCu;
    word24 = ebx;
    enter(c, entry - 0x24, 0xA70A60u, 0xA724DBu);  // luaM_growaux_
    edx = word8;
    memory<u32>(edi + 0x18) = eax;
atA724E1:
    if (s32(esi) >= s32(memory<u32>(ebx))) goto atA72504;
    eax = esi + esi * 2;
    eax += eax;
    eax += eax;
atA724F0:
    ecx = memory<u32>(edi + 0x18);
    memory<u32>(eax + ecx) = 0;
    esi += 1;
    eax += 0xCu;
    if (s32(esi) < s32(memory<u32>(ebx))) goto atA724F0;
atA72504:
    eax = u32(s32(s16(memory<u16>(edx + 0x30))));
    esi = memory<u32>(edi + 0x18);
    ecx = eax + eax * 2;
    eax = arg2;
    memory<u32>(esi + ecx * 4) = eax;
    if ((memory<u8>(eax + 5) & 3) == 0) goto atA72531;
    if ((memory<u8>(edi + 5) & 4) == 0) goto atA72531;
    word18 = eax;
    eax = arg1;
    ecx = memory<u32>(eax + 0x34);
    edx = edi;
    enter(c, entry - 0x18, 0xA6CFD0u, 0xA7252Eu);  // luaC_barrierf
    edx = word8;
atA72531:
    eax = memory<u16>(edx + 0x30);
    ecx = u16(eax);
    edi = word14;
    eax += 1;
    esi = word10;
    memory<u16>(edx + 0x30) = u16(u16(eax));
    eax = u32(s32(s16(u16(ecx))));
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A72550 new_localvar
void enter_A72550(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = esi;
    esi = memory<u32>(ebx + 0x30);
    eax = memory<u8>(esi + 0x32);
    ecx = eax + edi + 1;
    if (s32(ecx) <= 200) goto atA725AB;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x3C);
    { const u32 result = u32(eax); zero = result == 0; }
    wordC = 0xD589FCu;  // "local variables"
    word10 = 0xC8u;
    if (!zero) goto atA7258D;
    eax = memory<u32>(esi + 0x10);
    word14 = 0xD58990u;  // "main function has more than %d %s"
    word18 = eax;
    enter(c, entry - 0x18, 0xA6BF60u, 0xA72588u);
    goto atA7259F;
atA7258D:
    ecx = memory<u32>(esi + 0x10);
    word14 = eax;
    word18 = 0xD58968u;  // "function at line %d has more than %d %s"
    word1C = ecx;
    enter(c, entry - 0x1C, 0xA6BF60u, 0xA7259Cu);
atA7259F:
    ecx = memory<u32>(esi + 0xC);
    wordC = 0;
    edx = eax;
    enter(c, entry - 0xC, 0xA70C70u, 0xA725ABu);  // luaX_lexerror
atA725AB:
    edx = arg1;
    wordC = edx;
    word10 = ebx;
    enter(c, entry - 0x10, 0xA724A0u, 0xA725B5u);  // registerlocalvar
    ecx = memory<u8>(esi + 0x32);
    ecx += edi;
    memory<u16>(esi + ecx * 2 + 0xAC) = u16(u16(eax));
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A725D0 adjustlocalvars
void enter_A725D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(eax + 0x30);
    memory<u8>(eax + 0x32) = u8(memory<u8>(eax + 0x32) + u8(edx));
    if (edx == 0) goto atA72604;
    word4 = esi;
    word8 = edi;
atA725E0:
    ecx = memory<u8>(eax + 0x32);
    esi = memory<u32>(eax);
    esi = memory<u32>(esi + 0x18);
    edi = memory<u32>(eax + 0x18);
    ecx -= edx;
    { const u32 left = edx, right = 1, result = u32(left - right); edx = result; zero = result == 0; }
    ecx = memory<u16>(eax + ecx * 2 + 0xAC);
    ecx = ecx + ecx * 2;
    memory<u32>(esi + ecx * 4 + 4) = edi;
    if (!zero) goto atA725E0;
    edi = word8;
    esi = word4;
atA72604:
    c.esp = entry + 4; return;
}

// A72610 removevars
void enter_A72610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = memory<u32>(eax + 0x30);
    ecx = memory<u8>(eax + 0x32);
    if (s32(ecx) <= s32(edx)) goto atA72649;
    word4 = esi;
    word8 = edi;
    ecx = ecx;
atA72620:
    memory<u8>(eax + 0x32) = u8(memory<u8>(eax + 0x32) + 0xFFu);
    ecx = memory<u8>(eax + 0x32);
    ecx = memory<u16>(eax + ecx * 2 + 0xAC);
    esi = memory<u32>(eax);
    esi = memory<u32>(esi + 0x18);
    edi = memory<u32>(eax + 0x18);
    ecx = ecx + ecx * 2;
    memory<u32>(esi + ecx * 4 + 8) = edi;
    ecx = memory<u8>(eax + 0x32);
    if (s32(ecx) > s32(edx)) goto atA72620;
    edi = word8;
    esi = word4;
atA72649:
    c.esp = entry + 4; return;
}

// A72650 indexupvalue
void enter_A72650(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ebp;
    ebp = (entry - 4);
    ecx = arg1;
    word10 = ebx;
    word14 = esi;
    esi = memory<u32>(ecx);
    edx = memory<u8>(esi + 0x48);
    ebx = memory<u32>(esi + 0x24);
    word18 = edi;
    edi = esi + 0x24;
    eax = 0;
    { const u32 result = u32(edx); zero = result == 0; less = s32(result) < 0; }
    wordC = ebx;
    if (less || zero) goto atA726AC;
    edx = arg3;
    edx = memory<u32>(edx);
    word8 = edx;
    ecx += 0x34u;
atA72680:
    edx = memory<u8>(ecx - 1);
    if (edx != word8) goto atA72698;
    edx = memory<u8>(ecx);
    ebx = arg3;
    if (edx == memory<u32>(ebx + 8)) goto atA72792;
atA72698:
    edx = memory<u8>(esi + 0x48);
    eax += 1;
    ecx += 2;
    if (s32(eax) < s32(edx)) goto atA72680;
    ebx = wordC;
    ecx = arg1;
atA726AC:
    eax = memory<u8>(esi + 0x48);
    eax += 1;
    if (s32(eax) <= 60) goto atA726FD;
    eax = memory<u32>(esi + 0x3C);
    { const u32 result = u32(eax); zero = result == 0; }
    word1C = 0xD58A0Cu;  // "upvalues"
    word20 = 0x3Cu;
    if (!zero) goto atA726D9;
    eax = memory<u32>(ecx + 0x10);
    word24 = 0xD58990u;  // "main function has more than %d %s"
    word28 = eax;
    enter(c, entry - 0x28, 0xA6BF60u, 0xA726D4u);
    goto atA726EB;
atA726D9:
    ecx = memory<u32>(ecx + 0x10);
    word24 = eax;
    word28 = 0xD58968u;  // "function at line %d has more than %d %s"
    word2C = ecx;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA726E8u);
atA726EB:
    edx = eax;
    eax = arg1;
    ecx = memory<u32>(eax + 0xC);
    word1C = 0;
    enter(c, entry - 0x1C, 0xA70C70u, 0xA726FAu);  // luaX_lexerror
    ecx = arg1;
atA726FD:
    edx = memory<u8>(esi + 0x48);
    edx += 1;
    if (s32(edx) <= s32(memory<u32>(edi))) goto atA72729;
    eax = arg1;
    edx = memory<u32>(esi + 0x1C);
    ecx = memory<u32>(eax + 0x10);
    word1C = 0xCE3A0Cu;
    word20 = 0x7FFFFFFDu;
    word24 = 4;
    word28 = edi;
    enter(c, entry - 0x28, 0xA70A60u, 0xA72723u);  // luaM_growaux_
    ecx = arg1;
    memory<u32>(esi + 0x1C) = eax;
atA72729:
    if (s32(ebx) >= s32(memory<u32>(edi))) goto atA72741;
    ecx = ecx;
atA72730:
    edx = memory<u32>(esi + 0x1C);
    memory<u32>(edx + ebx * 4) = 0;
    ebx += 1;
    if (s32(ebx) < s32(memory<u32>(edi))) goto atA72730;
atA72741:
    edx = memory<u8>(esi + 0x48);
    eax = arg2;
    edi = memory<u32>(esi + 0x1C);
    memory<u32>(edi + edx * 4) = eax;
    if ((memory<u8>(eax + 5) & 3) == 0) goto atA7276B;
    if ((memory<u8>(esi + 5) & 4) == 0) goto atA7276B;
    word1C = eax;
    eax = arg1;
    ecx = memory<u32>(eax + 0x10);
    edx = esi;
    enter(c, entry - 0x1C, 0xA6CFD0u, 0xA72768u);  // luaC_barrierf
    ecx = arg1;
atA7276B:
    edx = memory<u8>(esi + 0x48);
    eax = arg3;
    setLow(ebx, memory<u8>(eax));
    memory<u8>(ecx + edx * 2 + 0x33) = u8(u8(ebx));
    eax = memory<u8>(eax + 8);
    edx = memory<u8>(esi + 0x48);
    memory<u8>(ecx + edx * 2 + 0x34) = u8(u8(eax));
    setLow(eax, memory<u8>(esi + 0x48));
    setLow(ecx, u8(eax));
    setLow(ecx, u8(ecx) + 1);
    memory<u8>(esi + 0x48) = u8(u8(ecx));
    eax = u8(eax);
atA72792:
    edi = word18;
    esi = word14;
    ebx = word10;
    ebp = word4;
    c.esp = entry + 0x10; return;
}

// A727F0 singlevaraux
void enter_A727F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, negative = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ebx;
    wordC = edi;
    edi = ecx;
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = edx;
    if (!zero) goto atA7281F;
    eax = arg1;
    edx |= 0xFFFFFFFFu;
    edi = wordC;
    memory<u32>(eax + 0x10) = edx;
    memory<u32>(eax + 0x14) = edx;
    memory<u32>(eax) = 8;
    memory<u32>(eax + 8) = 0xFFu;
    eax = ecx + 8;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA7281F:
    eax = memory<u8>(edi + 0x32);
    { const u32 left = eax, right = 1, result = u32(left - right); eax = result; negative = s32(result) < 0; }
    word10 = esi;
    if (negative) goto atA7284A;
    ecx = memory<u32>(edi);
    esi = memory<u32>(ecx + 0x18);
    edx = edi + eax * 2 + 0xAC;
atA72835:
    ecx = memory<u16>(edx);
    ecx = ecx + ecx * 2;
    if (ebx == memory<u32>(esi + ecx * 4)) goto atA72866;
    eax -= 1;
    edx -= 2;
    if (s32(eax) >= 0) goto atA72835;
atA7284A:
    esi = arg1;
    ecx = memory<u32>(edi + 8);
    word14 = 0;
    word18 = esi;
    edx = ebx;
    enter(c, entry - 0x18, 0xA727F0u, 0xA7285Au);  // singlevaraux
    if (eax != 8) goto atA728B8;
    esi = word10;
    edi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA72866:
    if (s32(eax) < 0) goto atA7284A;
    ecx = arg1;
    edx |= 0xFFFFFFFFu;
    { const u32 left = arg2, right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(ecx + 0x10) = edx;
    memory<u32>(ecx + 0x14) = edx;
    memory<u32>(ecx) = 6;
    memory<u32>(ecx + 8) = eax;
    if (!zero) goto atA728AC;
    ecx = memory<u32>(edi + 0x14);
    if (ecx == 0) goto atA728AC;
atA72890:
    edx = memory<u8>(ecx + 8);
    if (s32(edx) <= s32(eax)) goto atA728A8;
    ecx = memory<u32>(ecx);
    if (ecx != 0) goto atA72890;
    esi = word10;
    edi = wordC;
    eax = ecx + 6;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA728A8:
    memory<u8>(ecx + 9) = u8(1);
atA728AC:
    esi = word10;
    edi = wordC;
    eax = 6;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA728B8:
    word14 = esi;
    word18 = ebx;
    word1C = edi;
    enter(c, entry - 0x1C, 0xA72650u, 0xA728C0u);  // indexupvalue
    memory<u32>(esi + 8) = eax;
    memory<u32>(esi) = 7;
    esi = word10;
    edi = wordC;
    eax = 7;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A728E0 singlevar
void enter_A728E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = esi;
    esi = eax;
    edx = 0x11Du;
    { const u32 left = memory<u32>(esi + 0x10), right = edx, result = u32(left - right); zero = result == 0; }
    word8 = edi;
    if (zero) goto atA72910;
    ecx = esi;
    enter(c, entry - 8, 0xA70BF0u, 0xA728F5u);  // luaX_token2str
    wordC = eax;
    eax = memory<u32>(esi + 0x34);
    word10 = 0xD58958u;  // "'%s' expected"
    word14 = eax;
    enter(c, entry - 0x14, 0xA6BF60u, 0xA72904u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 8, 0xA70D00u, 0xA72910u);  // luaX_syntaxerror
atA72910:
    edi = memory<u32>(esi + 0x18);
    ecx = esi;
    enter(c, entry - 8, 0xA721C0u, 0xA7291Au);  // luaX_next
    esi = memory<u32>(esi + 0x30);
    wordC = 1;
    word10 = ebx;
    edx = edi;
    ecx = esi;
    enter(c, entry - 0x10, 0xA727F0u, 0xA72929u);  // singlevaraux
    if (eax != 8) goto atA7293A;
    edx = edi;
    ecx = esi;
    enter(c, entry - 8, 0xA76050u, 0xA72937u);  // luaK_stringK
    memory<u32>(ebx + 8) = eax;
atA7293A:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A72940 adjust_assign
void enter_A72940(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = esi;
    wordC = edi;
    edi = memory<u32>(eax + 0x30);
    eax = memory<u32>(edx);
    esi = ecx;
    esi -= arg1;
    if (eax == 0xDu) goto atA72986;
    if (eax == 0xEu) goto atA72986;
    if (eax == 0) goto atA72964;
    ecx = edi;
    enter(c, entry - 0xC, 0xA769F0u, 0xA72964u);  // luaK_exp2nextreg
atA72964:
    if (s32(esi) <= 0) goto atA729A4;
    word10 = ebx;
    ebx = memory<u32>(edi + 0x24);
    edx = esi;
    ecx = edi;
    enter(c, entry - 0x10, 0xA75EE0u, 0xA72975u);  // luaK_reserveregs
    word14 = esi;
    edx = ebx;
    ecx = edi;
    enter(c, entry - 0x14, 0xA764E0u, 0xA7297Fu);  // luaK_nil
    ebx = word10;
    edi = wordC;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA72986:
    esi += 1;
    if (s32(esi) >= 0) goto atA7298D;
    esi = 0;
atA7298D:
    word10 = esi;
    ecx = edi;
    enter(c, entry - 0x10, 0xA760F0u, 0xA72995u);  // luaK_setreturns
    if (s32(esi) <= 1) goto atA729A4;
    edx = esi - 1;
    ecx = edi;
    enter(c, entry - 0xC, 0xA75EE0u, 0xA729A4u);  // luaK_reserveregs
atA729A4:
    edi = wordC;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A72A40 pushclosure
void enter_A72A40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, overflow = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = ebp;
    ebp = (entry - 4);
    ecx = arg1;
    word8 = ebx;
    wordC = esi;
    esi = memory<u32>(ecx + 0x30);
    ebx = memory<u32>(esi);
    edx = memory<u32>(esi + 0x2C);
    eax = ebx + 0x34;
    word10 = edi;
    edi = memory<u32>(eax);
    edx += 1;
    if (s32(edx) <= s32(edi)) goto atA72A78;
    edx = memory<u32>(ebx + 0x10);
    ecx = memory<u32>(ecx + 0x34);
    word14 = 0xD58A3Cu;  // "constant table overflow"
    word18 = 0x3FFFFu;
    word1C = 4;
    word20 = eax;
    enter(c, entry - 0x20, 0xA70A60u, 0xA72A75u);  // luaM_growaux_
    memory<u32>(ebx + 0x10) = eax;
atA72A78:
    if (s32(edi) >= s32(memory<u32>(ebx + 0x34))) goto atA72A92;
    ecx = ecx;
atA72A80:
    eax = memory<u32>(ebx + 0x10);
    memory<u32>(eax + edi * 4) = 0;
    edi += 1;
    if (s32(edi) < s32(memory<u32>(ebx + 0x34))) goto atA72A80;
atA72A92:
    edi = arg2;
    eax = memory<u32>(edi);
    ecx = memory<u32>(esi + 0x2C);
    edx = memory<u32>(ebx + 0x10);
    memory<u32>(edx + ecx * 4) = eax;
    memory<u32>(esi + 0x2C) += 1;
    eax = memory<u32>(edi);
    if ((memory<u8>(eax + 5) & 3) == 0) goto atA72AC0;
    if ((memory<u8>(ebx + 5) & 4) == 0) goto atA72AC0;
    ecx = arg1;
    ecx = memory<u32>(ecx + 0x34);
    word14 = eax;
    edx = ebx;
    enter(c, entry - 0x14, 0xA6CFD0u, 0xA72AC0u);  // luaC_barrierf
atA72AC0:
    edx = memory<u32>(esi + 0x2C);
    edx -= 1;
    word14 = edx;
    word18 = 0;
    edx = 0x24u;
    ecx = esi;
    enter(c, entry - 0x18, 0xA76420u, 0xA72AD5u);  // luaK_codeABx
    ecx = arg3;
    edx |= 0xFFFFFFFFu;
    memory<u32>(ecx + 0x10) = edx;
    memory<u32>(ecx + 0x14) = edx;
    memory<u32>(ecx) = 0xBu;
    memory<u32>(ecx + 8) = eax;
    eax = memory<u32>(edi);
    ebx = 0;
    if (memory<u8>(eax + 0x48) <= u8(ebx)) goto atA72B25;
    edi += 0x33u;
atA72AF6:
    setLow(edx, memory<u8>(edi));
    ecx = memory<u8>(edi + 1);
    setLow(edx, u8(edx) - 6);
    { const u8 old = u8(edx), result = u8(0 - old); setLow(edx, result); carry = old != 0; }
    word14 = 0;
    word18 = ecx;
    word1C = 0;
    ecx = esi;
    edx = carry ? 0xFFFFFFFFu : 0;
    edx &= 4;
    enter(c, entry - 0x1C, 0xA763F0u, 0xA72B12u);  // luaK_codeABC
    edx = arg2;
    eax = memory<u32>(edx);
    ecx = memory<u8>(eax + 0x48);
    ebx += 1;
    edi += 2;
    if (s32(ebx) < s32(ecx)) goto atA72AF6;
atA72B25:
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0x10; return;
}

// A72B30 open_func
void enter_A72B30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = esi;
    word10 = edi;
    edi = memory<u32>(ebx + 0x34);
    ecx = edi;
    esi = eax;
    enter(c, entry - 0x10, 0xA70110u, 0xA72B42u);  // luaF_newproto
    memory<u32>(esi) = eax;
    ecx = memory<u32>(ebx + 0x30);
    memory<u32>(esi + 8) = ecx;
    ecx = 0;
    memory<u32>(esi + 0xC) = ebx;
    memory<u32>(esi + 0x10) = edi;
    memory<u32>(ebx + 0x30) = esi;
    edx |= 0xFFFFFFFFu;
    memory<u32>(esi + 0x18) = ecx;
    memory<u32>(esi + 0x1C) = edx;
    memory<u32>(esi + 0x20) = edx;
    memory<u32>(esi + 0x24) = ecx;
    memory<u32>(esi + 0x28) = ecx;
    memory<u32>(esi + 0x2C) = ecx;
    memory<u16>(esi + 0x30) = u16(u16(ecx));
    memory<u8>(esi + 0x32) = u8(u8(ecx));
    memory<u32>(esi + 0x14) = ecx;
    edx = memory<u32>(ebx + 0x40);
    memory<u32>(eax + 0x20) = edx;
    word14 = ecx;
    edx = 0;
    ecx = edi;
    word8 = eax;
    memory<u8>(eax + 0x4B) = u8(2);
    enter(c, entry - 0x14, 0xA6F380u, 0xA72B8Bu);
    memory<u32>(esi + 4) = eax;
    ecx = memory<u32>(edi + 8);
    memory<u32>(ecx) = eax;
    memory<u32>(ecx + 8) = 5;
    eax = memory<u32>(edi + 0x1C);
    eax -= memory<u32>(edi + 8);
    esi = 0x10u;
    if (s32(eax) > s32(esi)) goto atA72BB3;
    edx = esi - 0xF;
    ecx = edi;
    enter(c, entry - 0x10, 0xA68D50u, 0xA72BB3u);  // luaD_growstack
atA72BB3:
    memory<u32>(edi + 8) += esi;
    eax = memory<u32>(edi + 8);
    ecx = word8;
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 8) = 9;
    edx = memory<u32>(edi + 0x1C);
    edx -= memory<u32>(edi + 8);
    if (s32(edx) > s32(esi)) goto atA72BDB;
    edx = 1;
    ecx = edi;
    enter(c, entry - 0x10, 0xA68D50u, 0xA72BDBu);  // luaD_growstack
atA72BDB:
    memory<u32>(edi + 8) += esi;
    edi = word10;
    esi = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A72BF0 close_func
void enter_A72BF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    word8 = ebx;
    ebx = memory<u32>(eax + 0x34);
    wordC = esi;
    word10 = edi;
    edi = memory<u32>(eax + 0x30);
    esi = memory<u32>(edi);
    edx = 0;
    enter(c, entry - 0x10, 0xA72610u, 0xA72C08u);  // removevars
    word14 = edx;
    ecx = edi;
    enter(c, entry - 0x14, 0xA765B0u, 0xA72C10u);  // luaK_ret
    eax = memory<u32>(edi + 0x18);
    ecx = eax + 1;
    { const u32 left = ecx, right = 0x3FFFFFFFu, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = ebx;
    if (!carry && !zero) goto atA72C3A;
    edx = eax * 4;
    eax = memory<u32>(esi + 0x2C);
    eax += eax;
    word14 = edx;
    edx = memory<u32>(esi + 0xC);
    eax += eax;
    word18 = eax;
    enter(c, entry - 0x18, 0xA70A10u, 0xA72C38u);  // luaM_realloc_
    goto atA72C3F;
atA72C3A:
    enter(c, entry - 0x10, 0xA709F0u, 0xA72C3Fu);  // luaM_toobig
atA72C3F:
    memory<u32>(esi + 0xC) = eax;
    ecx = memory<u32>(edi + 0x18);
    memory<u32>(esi + 0x2C) = ecx;
    edx = memory<u32>(edi + 0x18);
    edx += 1;
    if (edx > 0x3FFFFFFFu) goto atA72C72;
    eax = memory<u32>(edi + 0x18);
    ecx = memory<u32>(esi + 0x30);
    edx = memory<u32>(esi + 0x14);
    eax += eax;
    ecx += ecx;
    eax += eax;
    ecx += ecx;
    word14 = eax;
    word18 = ecx;
    ecx = ebx;
    enter(c, entry - 0x18, 0xA70A10u, 0xA72C70u);  // luaM_realloc_
    goto atA72C79;
atA72C72:
    ecx = ebx;
    enter(c, entry - 0x10, 0xA709F0u, 0xA72C79u);  // luaM_toobig
atA72C79:
    memory<u32>(esi + 0x14) = eax;
    edx = memory<u32>(edi + 0x18);
    memory<u32>(esi + 0x30) = edx;
    eax = memory<u32>(edi + 0x28);
    ecx = eax + 1;
    { const u32 left = ecx, right = 0xFFFFFFFu, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = ebx;
    if (!carry && !zero) goto atA72CA7;
    edx = memory<u32>(esi + 0x28);
    eax = eax << 4;
    edx = edx << 4;
    word14 = eax;
    word18 = edx;
    edx = memory<u32>(esi + 8);
    enter(c, entry - 0x18, 0xA70A10u, 0xA72CA5u);  // luaM_realloc_
    goto atA72CAC;
atA72CA7:
    enter(c, entry - 0x10, 0xA709F0u, 0xA72CACu);  // luaM_toobig
atA72CAC:
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(edi + 0x28);
    memory<u32>(esi + 0x28) = eax;
    eax = memory<u32>(edi + 0x2C);
    ecx = eax + 1;
    { const u32 left = ecx, right = 0x3FFFFFFFu, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = ebx;
    if (!carry && !zero) goto atA72CDF;
    edx = eax * 4;
    eax = memory<u32>(esi + 0x34);
    eax += eax;
    word14 = edx;
    edx = memory<u32>(esi + 0x10);
    eax += eax;
    word18 = eax;
    enter(c, entry - 0x18, 0xA70A10u, 0xA72CDDu);  // luaM_realloc_
    goto atA72CE4;
atA72CDF:
    enter(c, entry - 0x10, 0xA709F0u, 0xA72CE4u);  // luaM_toobig
atA72CE4:
    memory<u32>(esi + 0x10) = eax;
    ecx = memory<u32>(edi + 0x2C);
    memory<u32>(esi + 0x34) = ecx;
    eax = u32(s32(s16(memory<u16>(edi + 0x30))));
    edx = eax + 1;
    if (edx > 0x15555555u) goto atA72D1B;
    edx = memory<u32>(esi + 0x18);
    eax = eax + eax * 2;
    eax += eax;
    eax += eax;
    word14 = eax;
    eax = memory<u32>(esi + 0x38);
    ecx = eax + eax * 2;
    ecx += ecx;
    ecx += ecx;
    word18 = ecx;
    ecx = ebx;
    enter(c, entry - 0x18, 0xA70A10u, 0xA72D19u);  // luaM_realloc_
    goto atA72D22;
atA72D1B:
    ecx = ebx;
    enter(c, entry - 0x10, 0xA709F0u, 0xA72D22u);  // luaM_toobig
atA72D22:
    memory<u32>(esi + 0x18) = eax;
    eax = memory<u8>(esi + 0x48);
    edx = u32(s32(s16(memory<u16>(edi + 0x30))));
    ecx = eax + 1;
    { const u32 left = ecx, right = 0x3FFFFFFFu, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esi + 0x38) = edx;
    ecx = ebx;
    if (!carry && !zero) goto atA72D57;
    edx = eax * 4;
    eax = memory<u32>(esi + 0x24);
    eax += eax;
    word14 = edx;
    edx = memory<u32>(esi + 0x1C);
    eax += eax;
    word18 = eax;
    enter(c, entry - 0x18, 0xA70A10u, 0xA72D55u);  // luaM_realloc_
    goto atA72D5C;
atA72D57:
    enter(c, entry - 0x10, 0xA709F0u, 0xA72D5Cu);  // luaM_toobig
atA72D5C:
    ecx = memory<u8>(esi + 0x48);
    memory<u32>(esi + 0x24) = ecx;
    ecx = arg1;
    memory<u32>(esi + 0x1C) = eax;
    edx = memory<u32>(edi + 8);
    memory<u32>(ecx + 0x30) = edx;
    memory<u32>(ebx + 8) += 0xFFFFFFE0u;
    eax = memory<u32>(ecx + 0x10);
    { const u32 left = eax, right = 0x11Du, result = u32(left - right); zero = result == 0; }
    edi = word10;
    esi = wordC;
    ebx = word8;
    if (zero) goto atA72D87;
    if (eax != 0x11Eu) goto atA72D96;
atA72D87:
    eax = memory<u32>(ecx + 0x18);
    edx = memory<u32>(eax + 0xC);
    word8 = edx;
    edx = eax + 0x10;
    enter(c, entry - 8, 0xA70D10u, 0xA72D96u);  // luaX_newstring
atA72D96:
    ebp = word4;
    c.esp = entry + 8; return;
}

// A72DE0 yindex
void enter_A72DE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    goto atA72DE0;
atA721C0:
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 4);
    memory<u32>(esi + 8) = eax;
    eax = 0x11Fu;
    if (memory<u32>(esi + 0x20) == eax) goto atA721F0;
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u32>(esi + 0x24);
    memory<u32>(esi + 0x10) = ecx;
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esi + 0x14) = edx;
    edx = memory<u32>(esi + 0x2C);
    memory<u32>(esi + 0x18) = ecx;
    memory<u32>(esi + 0x1C) = edx;
    memory<u32>(esi + 0x20) = eax;
    esi = word4;
    c.esp = entry + 4; return;
atA721F0:
    eax = esi + 0x18;
    word8 = eax;
    eax = esi;
    enter(c, entry - 8, 0xA71B10u, 0xA721FBu);  // llex
    memory<u32>(esi + 0x10) = eax;
    esi = word4;
    c.esp = entry + 4; return;
atA72DE0:
    ecx = esi;
    enter(c, entry, 0xA721C0u, 0xA72DE7u);  // luaX_next
    word4 = 0;
    edx = edi;
    ecx = esi;
    enter(c, entry - 4, 0xA73C00u, 0xA72DF2u);  // subexpr
    ecx = memory<u32>(esi + 0x30);
    edx = edi;
    enter(c, entry, 0xA76AB0u, 0xA72DFCu);  // luaK_exp2val
    edx = 0x5Du;
    if (memory<u32>(esi + 0x10) == edx) goto atA72E28;
    ecx = esi;
    enter(c, entry, 0xA70BF0u, 0xA72E0Du);  // luaX_token2str
    word4 = eax;
    eax = memory<u32>(esi + 0x34);
    word8 = 0xD58958u;  // "'%s' expected"
    wordC = eax;
    enter(c, entry - 0xC, 0xA6BF60u, 0xA72E1Cu);
    edx = eax;
    ecx = esi;
    enter(c, entry, 0xA70D00u, 0xA72E28u);  // luaX_syntaxerror
atA72E28:
    ecx = esi;
    goto atA721C0;
}

// A72E30 recfield
void enter_A72E30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50);
    word4 = ebp;
    ebp = (entry - 4);
    { const u32 left = memory<u32>(ebx + 0x10), right = 0x11Du, result = u32(left - right); zero = result == 0; }
    word40 = esi;
    esi = memory<u32>(ebx + 0x30);
    eax = memory<u32>(esi + 0x24);
    word44 = edi;
    word8 = esi;
    wordC = eax;
    if (!zero) goto atA72E70;
    ecx = arg1;
    edx = 0x7FFFFFFDu;
    if (s32(memory<u32>(ecx + 0x1C)) <= s32(edx)) goto atA72E64;
    ecx = 0xD58A54u;  // "items in a constructor"
    enter(c, entry - 0x44, 0xA72280u, 0xA72E64u);  // errorlimit
atA72E64:
    edi = entry - 0x24;
    esi = ebx;
    enter(c, entry - 0x44, 0xA72440u, 0xA72E6Eu);  // checkname
    goto atA72E7A;
atA72E70:
    edi = entry - 0x24;
    esi = ebx;
    enter(c, entry - 0x44, 0xA72DE0u, 0xA72E7Au);  // yindex
atA72E7A:
    eax = arg1;
    memory<u32>(eax + 0x1C) += 1;
    edx = 0x3Du;
    if (memory<u32>(ebx + 0x10) == edx) goto atA72EAD;
    ecx = ebx;
    enter(c, entry - 0x44, 0xA70BF0u, 0xA72E92u);  // luaX_token2str
    edx = memory<u32>(ebx + 0x34);
    word48 = eax;
    word4C = 0xD58958u;  // "'%s' expected"
    word50 = edx;
    enter(c, entry - 0x50, 0xA6BF60u, 0xA72EA1u);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x44, 0xA70D00u, 0xA72EADu);  // luaX_syntaxerror
atA72EAD:
    ecx = ebx;
    enter(c, entry - 0x44, 0xA721C0u, 0xA72EB4u);  // luaX_next
    esi = word8;
    edx = entry - 0x24;
    ecx = esi;
    enter(c, entry - 0x44, 0xA76B00u, 0xA72EC1u);  // luaK_exp2RK
    word48 = 0;
    edx = entry - 0x3C;
    ecx = ebx;
    edi = eax;
    enter(c, entry - 0x48, 0xA73C00u, 0xA72ECFu);  // subexpr
    edx = entry - 0x3C;
    ecx = esi;
    enter(c, entry - 0x44, 0xA76B00u, 0xA72ED9u);  // luaK_exp2RK
    word48 = eax;
    eax = arg1;
    ecx = memory<u32>(eax + 0x18);
    edx = memory<u32>(ecx + 8);
    word4C = edi;
    word50 = edx;
    edx = 9;
    ecx = esi;
    enter(c, entry - 0x50, 0xA763F0u, 0xA72EF1u);  // luaK_codeABC
    eax = wordC;
    edi = word44;
    memory<u32>(esi + 0x24) = eax;
    esi = word40;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A72F40 lastlistfield
void enter_A72F40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    if (memory<u32>(esi + 0x24) == 0) goto atA72F97;
    eax = memory<u32>(esi);
    if (eax == 0xDu) goto atA72F75;
    if (eax == 0xEu) goto atA72F75;
    if (eax == 0) goto atA72F5F;
    edx = esi;
    ecx = edi;
    enter(c, entry, 0xA769F0u, 0xA72F5Fu);  // luaK_exp2nextreg
atA72F5F:
    eax = memory<u32>(esi + 0x24);
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u32>(esi + 0x18);
    edx = memory<u32>(edx + 8);
    word4 = eax;
    word8 = ecx;
    ecx = edi;
    enter(c, entry - 8, 0xA76450u, 0xA72F74u);  // luaK_setlist
    c.esp = entry + 4; return;
atA72F75:
    word4 = 0xFFFFFFFFu;
    edx = esi;
    ecx = edi;
    enter(c, entry - 4, 0xA760F0u, 0xA72F80u);  // luaK_setreturns
    ecx = memory<u32>(esi + 0x18);
    eax = memory<u32>(esi + 0x20);
    edx = memory<u32>(ecx + 8);
    word4 = 0xFFFFFFFFu;
    word8 = eax;
    ecx = edi;
    enter(c, entry - 8, 0xA76450u, 0xA72F93u);  // luaK_setlist
    memory<u32>(esi + 0x20) += 0xFFFFFFFFu;
atA72F97:
    c.esp = entry + 4; return;
}

// A72FA0 listfield
void enter_A72FA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = esi;
    esi = eax;
    word8 = 0;
    edx = edi;
    ecx = esi;
    enter(c, entry - 8, 0xA73C00u, 0xA72FAEu);  // subexpr
    if (s32(memory<u32>(edi + 0x20)) <= 262143) goto atA72FFE;
    esi = memory<u32>(esi + 0x30);
    eax = memory<u32>(esi);
    eax = memory<u32>(eax + 0x3C);
    { const u32 result = u32(eax); zero = result == 0; }
    word8 = 0xD58A54u;  // "items in a constructor"
    wordC = 0x3FFFFu;
    if (!zero) goto atA72FE0;
    ecx = memory<u32>(esi + 0x10);
    word10 = 0xD58990u;  // "main function has more than %d %s"
    word14 = ecx;
    enter(c, entry - 0x14, 0xA6BF60u, 0xA72FDBu);
    goto atA72FF2;
atA72FE0:
    edx = memory<u32>(esi + 0x10);
    word10 = eax;
    word14 = 0xD58968u;  // "function at line %d has more than %d %s"
    word18 = edx;
    enter(c, entry - 0x18, 0xA6BF60u, 0xA72FEFu);
atA72FF2:
    ecx = memory<u32>(esi + 0xC);
    word8 = 0;
    edx = eax;
    enter(c, entry - 8, 0xA70C70u, 0xA72FFEu);  // luaX_lexerror
atA72FFE:
    eax = 1;
    memory<u32>(edi + 0x20) += eax;
    memory<u32>(edi + 0x24) += eax;
    esi = word4;
    c.esp = entry + 4; return;
}

// A73010 constructor
void enter_A73010(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word30 = memory<u32>(entry - 0x30), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    word4 = ebp;
    ebp = (entry - 4);
    word3C = ebx;
    word40 = esi;
    word44 = edi;
    ebx = ecx;
    esi = memory<u32>(ebx + 0x30);
    word48 = 0;
    edi = eax;
    eax = memory<u32>(ebx + 4);
    word4C = 0;
    word50 = 0;
    edx = 0xAu;
    ecx = esi;
    word8 = esi;
    wordC = eax;
    enter(c, entry - 0x50, 0xA763F0u, 0xA7303Bu);  // luaK_codeABC
    edx = 0;
    ecx |= 0xFFFFFFFFu;
    word14 = edx;
    word1C = edx;
    word18 = edx;
    memory<u32>(edi + 0x10) = ecx;
    memory<u32>(edi + 0x14) = ecx;
    memory<u32>(edi) = 0xBu;
    memory<u32>(edi + 8) = eax;
    word28 = ecx;
    word24 = ecx;
    ecx = memory<u32>(ebx + 0x30);
    word38 = edx;
    word30 = edx;
    edx = edi;
    word10 = eax;
    word20 = edi;
    enter(c, entry - 0x44, 0xA769F0u, 0xA73074u);  // luaK_exp2nextreg
    edx = 0x7Bu;
    if (memory<u32>(ebx + 0x10) == edx) goto atA730A0;
    ecx = ebx;
    enter(c, entry - 0x44, 0xA70BF0u, 0xA73085u);  // luaX_token2str
    ecx = memory<u32>(ebx + 0x34);
    word48 = eax;
    word4C = 0xD58958u;  // "'%s' expected"
    word50 = ecx;
    enter(c, entry - 0x50, 0xA6BF60u, 0xA73094u);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x44, 0xA70D00u, 0xA730A0u);  // luaX_syntaxerror
atA730A0:
    ecx = ebx;
    enter(c, entry - 0x44, 0xA721C0u, 0xA730A7u);  // luaX_next
    if (memory<u32>(ebx + 0x10) == 0x7Du) goto atA7313C;
    edi = 0;
    if (word38 == edi) goto atA730E1;
    edx = entry - 0x38;
    ecx = esi;
    enter(c, entry - 0x44, 0xA769F0u, 0xA730C2u);  // luaK_exp2nextreg
    { const u32 left = word14, right = 0x32u, result = u32(left - right); zero = result == 0; }
    word38 = edi;
    if (!zero) goto atA730E1;
    edx = word18;
    eax = word20;
    word48 = 0x32u;
    word4C = edx;
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, entry - 0x4C, 0xA76450u, 0xA730DEu);  // luaK_setlist
    word14 = edi;
atA730E1:
    eax = memory<u32>(ebx + 0x10);
    if (eax == 0x5Bu) goto atA7311B;
    if (eax == 0x11Du) goto atA730FC;
    edi = entry - 0x38;
    eax = ebx;
    enter(c, entry - 0x44, 0xA72FA0u, 0xA730FAu);  // listfield
    goto atA73127;
atA730FC:
    ecx = ebx;
    enter(c, entry - 0x44, 0xA72200u, 0xA73103u);  // luaX_lookahead
    if (memory<u32>(ebx + 0x20) == 0x3Du) goto atA73115;
    edi = entry - 0x38;
    eax = ebx;
    enter(c, entry - 0x44, 0xA72FA0u, 0xA73113u);  // listfield
    goto atA73127;
atA73115:
    ecx = entry - 0x38;
    word48 = ecx;
    goto atA7311F;
atA7311B:
    edx = entry - 0x38;
    word48 = edx;
atA7311F:
    enter(c, entry - 0x48, 0xA72E30u, 0xA73124u);  // recfield
    esi = word8;
atA73127:
    eax = memory<u32>(ebx + 0x10);
    if (eax == 0x2Cu) goto atA730A0;
    if (eax == 0x3Bu) goto atA730A0;
atA7313C:
    eax = wordC;
    word48 = 0x7Bu;
    edi = 0x7Du;
    esi = ebx;
    enter(c, entry - 0x48, 0xA72350u, 0xA7314Du);  // check_match
    edi = word8;
    esi = entry - 0x38;
    enter(c, entry - 0x44, 0xA72F40u, 0xA73158u);  // lastlistfield
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax + 0xC);
    ebx = word10;
    esi = ecx + ebx * 4;
    ecx = word18;
    enter(c, entry - 0x44, 0xA6BA50u, 0xA7316Bu);
    edx = memory<u32>(esi);
    eax = eax << 23;
    edx &= 0x7FFFFFu;
    eax |= edx;
    memory<u32>(esi) = eax;
    eax = memory<u32>(edi);
    ecx = memory<u32>(eax + 0xC);
    esi = ecx + ebx * 4;
    ecx = word1C;
    enter(c, entry - 0x44, 0xA6BA50u, 0xA7318Au);
    eax = eax << 14;
    eax ^= memory<u32>(esi);
    edi = word44;
    eax &= 0x7FC000u;
    memory<u32>(esi) ^= eax;
    esi = word40;
    ebx = word3C;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A731A0 parlist
void enter_A731A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = (entry - 4);
    word10 = ebx;
    ebx = eax;
    eax = memory<u32>(ebx + 0x30);
    word14 = esi;
    esi = memory<u32>(eax);
    word18 = edi;
    edi = 0;
    memory<u8>(esi + 0x4A) = u8(0);
    { const u32 left = memory<u32>(ebx + 0x10), right = 0x29u, result = u32(left - right); zero = result == 0; }
    wordC = eax;
    word8 = esi;
    if (zero) goto atA73228;
atA731C2:
    eax = memory<u32>(ebx + 0x10);
    { const u32 left = eax, right = 0x117u, result = u32(left - right); eax = result; zero = result == 0; }
    ecx = ebx;
    if (zero) goto atA73208;
    eax -= 6;
    if (eax == 0) goto atA731DF;
    edx = 0xD58A70u;  // "<name> or '...' expected"
    enter(c, entry - 0x18, 0xA70D00u, 0xA731DDu);  // luaX_syntaxerror
    goto atA731F3;
atA731DF:
    esi = memory<u32>(ebx + 0x18);
    enter(c, entry - 0x18, 0xA721C0u, 0xA731E7u);  // luaX_next
    word1C = esi;
    enter(c, entry - 0x1C, 0xA72550u, 0xA731EDu);  // new_localvar
    esi = word8;
    edi += 1;
atA731F3:
    if (memory<u8>(esi + 0x4A) != 0) goto atA73228;
    if (memory<u32>(ebx + 0x10) != 0x2Cu) goto atA73228;
    ecx = ebx;
    enter(c, entry - 0x18, 0xA721C0u, 0xA73206u);  // luaX_next
    goto atA731C2;
atA73208:
    enter(c, entry - 0x18, 0xA721C0u, 0xA7320Du);  // luaX_next
    word1C = 3;
    edx = 0xD58A6Cu;  // "arg"
    ecx = ebx;
    enter(c, entry - 0x1C, 0xA70D10u, 0xA7321Bu);  // luaX_newstring
    word1C = eax;
    enter(c, entry - 0x1C, 0xA72550u, 0xA73221u);  // new_localvar
    edi += 1;
    memory<u8>(esi + 0x4A) = u8(7);
atA73228:
    edx = edi;
    eax = ebx;
    enter(c, entry - 0x18, 0xA725D0u, 0xA73231u);  // adjustlocalvars
    ecx = wordC;
    setLow(eax, memory<u8>(esi + 0x4A));
    setLow(edx, memory<u8>(ecx + 0x32));
    setLow(eax, u8(eax) & 1);
    setLow(edx, u8(edx) - u8(eax));
    memory<u8>(esi + 0x49) = u8(u8(edx));
    edx = memory<u8>(ecx + 0x32);
    enter(c, entry - 0x18, 0xA75EE0u, 0xA7324Au);  // luaK_reserveregs
    edi = word18;
    esi = word14;
    ebx = word10;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A73260 body
void enter_A73260(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word240 = memory<u32>(entry - 0x240);
    u32 &word244 = memory<u32>(entry - 0x244), &word248 = memory<u32>(entry - 0x248), &word24C = memory<u32>(entry - 0x24C), &word250 = memory<u32>(entry - 0x250);
    u32 &word254 = memory<u32>(entry - 0x254), &word258 = memory<u32>(entry - 0x258);
    word4 = ebp;
    ebp = (entry - 4);
    word244 = ebx;
    word248 = esi;
    esi = eax;
    word24C = edi;
    ebx = ecx;
    eax = entry - 0x240;
    enter(c, entry - 0x24C, 0xA72B30u, 0xA7327Bu);  // open_func
    eax = word240;
    edx = 0x28u;
    memory<u32>(eax + 0x3C) = esi;
    if (memory<u32>(ebx + 0x10) == edx) goto atA732B0;
    ecx = ebx;
    enter(c, entry - 0x24C, 0xA70BF0u, 0xA73295u);  // luaX_token2str
    ecx = memory<u32>(ebx + 0x34);
    word250 = eax;
    word254 = 0xD58958u;  // "'%s' expected"
    word258 = ecx;
    enter(c, entry - 0x258, 0xA6BF60u, 0xA732A4u);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x24C, 0xA70D00u, 0xA732B0u);  // luaX_syntaxerror
atA732B0:
    ecx = ebx;
    enter(c, entry - 0x24C, 0xA721C0u, 0xA732B7u);  // luaX_next
    if (arg2 == 0) goto atA732F5;
    word250 = 4;
    edx = 0xD58A8Cu;  // "self"
    ecx = ebx;
    enter(c, entry - 0x250, 0xA70D10u, 0xA732CBu);  // luaX_newstring
    word250 = eax;
    edi = 0;
    enter(c, entry - 0x250, 0xA72550u, 0xA732D3u);  // new_localvar
    eax = memory<u32>(ebx + 0x30);
    memory<u8>(eax + 0x32) = u8(memory<u8>(eax + 0x32) + 1);
    edx = memory<u8>(eax + 0x32);
    ecx = memory<u16>(eax + edx * 2 + 0xAA);
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x18);
    eax = memory<u32>(eax + 0x18);
    ecx = ecx + ecx * 2;
    memory<u32>(edx + ecx * 4 + 4) = eax;
atA732F5:
    eax = ebx;
    enter(c, entry - 0x24C, 0xA731A0u, 0xA732FCu);  // parlist
    edx = 0x29u;
    if (memory<u32>(ebx + 0x10) == edx) goto atA73328;
    ecx = ebx;
    enter(c, entry - 0x24C, 0xA70BF0u, 0xA7330Du);  // luaX_token2str
    ecx = memory<u32>(ebx + 0x34);
    word250 = eax;
    word254 = 0xD58958u;  // "'%s' expected"
    word258 = ecx;
    enter(c, entry - 0x258, 0xA6BF60u, 0xA7331Cu);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x24C, 0xA70D00u, 0xA73328u);  // luaX_syntaxerror
atA73328:
    ecx = ebx;
    enter(c, entry - 0x24C, 0xA721C0u, 0xA7332Fu);  // luaX_next
    ecx = ebx;
    enter(c, entry - 0x24C, 0xA74EC0u, 0xA73336u);  // chunk
    eax = word240;
    edx = memory<u32>(ebx + 4);
    memory<u32>(eax + 0x40) = edx;
    eax = esi;
    word250 = 0x109u;
    edi = 0x106u;
    esi = ebx;
    enter(c, entry - 0x250, 0xA72350u, 0xA73355u);  // check_match
    word250 = ebx;
    enter(c, entry - 0x250, 0xA72BF0u, 0xA7335Bu);  // close_func
    ecx = arg1;
    word250 = ecx;
    edx = entry - 0x240;
    word254 = edx;
    word258 = ebx;
    enter(c, entry - 0x258, 0xA72A40u, 0xA7336Cu);  // pushclosure
    edi = word24C;
    esi = word248;
    ebx = word244;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A73380 explist1
void enter_A73380(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ebx;
    word8 = 0;
    edx = edi;
    ecx = esi;
    ebx = 1;
    enter(c, entry - 8, 0xA73C00u, 0xA73391u);  // subexpr
atA73391:
    if (memory<u32>(esi + 0x10) != 0x2Cu) goto atA733B8;
    ecx = esi;
    enter(c, entry - 4, 0xA721C0u, 0xA7339Eu);  // luaX_next
    ecx = memory<u32>(esi + 0x30);
    edx = edi;
    enter(c, entry - 4, 0xA769F0u, 0xA733A8u);  // luaK_exp2nextreg
    word8 = 0;
    edx = edi;
    ecx = esi;
    enter(c, entry - 8, 0xA73C00u, 0xA733B3u);  // subexpr
    ebx += 1;
    goto atA73391;
atA733B8:
    eax = ebx;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A733C0 funcargs
void enter_A733C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38);
    word4 = ebp;
    ebp = (entry - 4);
    word24 = ebx;
    word28 = esi;
    esi = eax;
    eax = memory<u32>(esi + 0x10);
    { const u32 left = eax, right = 0x28u, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esi + 0x30);
    word2C = edi;
    edi = memory<u32>(esi + 4);
    word8 = edi;
    if (zero) goto atA7342F;
    if (eax == 0x7Bu) goto atA73423;
    if (eax == 0x11Eu) goto atA733FD;
    edx = 0xD58AC8u;  // "function arguments expected"
    ecx = esi;
    enter(c, entry - 0x2C, 0xA70D00u, 0xA733F4u);  // luaX_syntaxerror
    edi = word2C;
    esi = word28;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 8; return;
atA733FD:
    edx = memory<u32>(esi + 0x18);
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA76050u, 0xA73407u);  // luaK_stringK
    ecx |= 0xFFFFFFFFu;
    word10 = ecx;
    wordC = ecx;
    ecx = esi;
    word20 = 4;
    word18 = eax;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA73421u);  // luaX_next
    goto atA7347A;
atA73423:
    eax = entry - 0x20;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA73010u, 0xA7342Du);  // constructor
    goto atA7347A;
atA7342F:
    if (edi == memory<u32>(esi + 8)) goto atA73440;
    edx = 0xD58A94u;  // "ambiguous syntax (function call x new statement)"
    ecx = esi;
    enter(c, entry - 0x2C, 0xA70D00u, 0xA73440u);  // luaX_syntaxerror
atA73440:
    ecx = esi;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA73447u);  // luaX_next
    if (memory<u32>(esi + 0x10) != 0x29u) goto atA73456;
    word20 = 0;
    goto atA7346C;
atA73456:
    edi = entry - 0x20;
    enter(c, entry - 0x2C, 0xA73380u, 0xA7345Eu);  // explist1
    word30 = 0xFFFFFFFFu;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x30, 0xA760F0u, 0xA73469u);  // luaK_setreturns
    edi = word8;
atA7346C:
    eax = edi;
    word30 = 0x28u;
    edi = 0x29u;
    enter(c, entry - 0x30, 0xA72350u, 0xA7347Au);  // check_match
atA7347A:
    eax = word20;
    { const u32 left = eax, right = 0xDu, result = u32(left - right); zero = result == 0; }
    esi = arg1;
    edi = memory<u32>(esi + 8);
    if (zero) goto atA734A5;
    if (eax == 0xEu) goto atA734A5;
    if (eax == 0) goto atA7349B;
    edx = entry - 0x20;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA769F0u, 0xA7349Bu);  // luaK_exp2nextreg
atA7349B:
    eax = memory<u32>(ebx + 0x24);
    eax -= edi;
    eax -= 1;
    goto atA734A8;
atA734A5:
    eax |= 0xFFFFFFFFu;
atA734A8:
    word30 = 2;
    eax += 1;
    word34 = eax;
    word38 = edi;
    edx = 0x1Cu;
    ecx = ebx;
    enter(c, entry - 0x38, 0xA763F0u, 0xA734BBu);  // luaK_codeABC
    edx = word8;
    ecx |= 0xFFFFFFFFu;
    memory<u32>(esi + 0x10) = ecx;
    memory<u32>(esi + 0x14) = ecx;
    ecx = ebx;
    memory<u32>(esi) = 0xDu;
    memory<u32>(esi + 8) = eax;
    enter(c, entry - 0x2C, 0xA76340u, 0xA734D7u);  // luaK_fixline
    edi += 1;
    memory<u32>(ebx + 0x24) = edi;
    edi = word2C;
    esi = word28;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A734F0 prefixexp
void enter_A734F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    goto atA734F0;
atA70D00:
    eax = memory<u32>(ecx + 0x10);
    word4 = eax;
    enter(c, entry - 4, 0xA70C70u, 0xA70D09u);  // luaX_lexerror
    c.esp = entry + 4; return;
atA734F0:
    word4 = ebx;
    word8 = esi;
    esi = ecx;
    ebx = eax;
    eax = memory<u32>(esi + 0x10);
    if (eax == 0x28u) goto atA7351B;
    if (eax == 0x11Du) goto atA73511;
    esi = word8;
    edx = 0xD58AE4u;  // "unexpected symbol"
    ebx = word4;
    goto atA70D00;
atA73511:
    eax = esi;
    enter(c, entry - 8, 0xA728E0u, 0xA73518u);  // singlevar
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
atA7351B:
    wordC = edi;
    edi = memory<u32>(esi + 4);
    enter(c, entry - 0xC, 0xA721C0u, 0xA73524u);  // luaX_next
    word10 = 0;
    edx = ebx;
    ecx = esi;
    enter(c, entry - 0x10, 0xA73C00u, 0xA7352Fu);  // subexpr
    eax = edi;
    word10 = 0x28u;
    edi = 0x29u;
    enter(c, entry - 0x10, 0xA72350u, 0xA7353Du);  // check_match
    ecx = memory<u32>(esi + 0x30);
    edi = wordC;
    esi = word8;
    edx = ebx;
    ebx = word4;
    goto atA76650;
atA76650:
    word4 = esi;
    word8 = edi;
    edi = edx;
    eax = memory<u32>(edi);
    eax += 0xFFFFFFFAu;
    { const u32 left = eax, right = 8, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = ecx;
    if (!carry && !zero) goto atA7668F;
    { leaveTo(c, entry - 8, memory<u32>(eax * 4 + 0xA76714)); return; }
atA7668F:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A73550 primaryexp
void enter_A73550(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = ebp;
    ebp = (entry - 4);
    word28 = ebx;
    ebx = memory<u32>(esi + 0x30);
    eax = edi;
    ecx = esi;
    word8 = ebx;
    enter(c, entry - 0x28, 0xA734F0u, 0xA73566u);  // prefixexp
    eax = memory<u32>(esi + 0x10);
    eax -= 0x28u;
    if (eax > 0xF6u) goto atA7370E;
    goto atA73580;
atA73580:
    eax = memory<u8>(eax + 0xA73728);
    switch (eax) {
    case 0: goto atA736EC;
    case 1: goto atA7358E;
    case 2: goto atA73677;
    case 3: goto atA7360B;
    case 4: goto atA7370E;
    default: x32::trap(c, 0xA73587u); return;
    }
atA7358E:
    ecx = memory<u32>(esi + 0x30);
    edx = edi;
    wordC = ecx;
    enter(c, entry - 0x28, 0xA76A60u, 0xA7359Bu);
    ecx = esi;
    enter(c, entry - 0x28, 0xA721C0u, 0xA735A2u);  // luaX_next
    edx = 0x11Du;
    if (memory<u32>(esi + 0x10) == edx) goto atA735CE;
    ecx = esi;
    enter(c, entry - 0x28, 0xA70BF0u, 0xA735B3u);  // luaX_token2str
    ecx = memory<u32>(esi + 0x34);
    word2C = eax;
    word30 = 0xD58958u;  // "'%s' expected"
    word34 = ecx;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA735C2u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x28, 0xA70D00u, 0xA735CEu);  // luaX_syntaxerror
atA735CE:
    ebx = memory<u32>(esi + 0x18);
    ecx = esi;
    enter(c, entry - 0x28, 0xA721C0u, 0xA735D8u);  // luaX_next
    ecx = memory<u32>(esi + 0x30);
    edx = ebx;
    enter(c, entry - 0x28, 0xA76050u, 0xA735E2u);  // luaK_stringK
    ecx |= 0xFFFFFFFFu;
    edx = entry - 0x24;
    word14 = ecx;
    word10 = ecx;
    ecx = wordC;
    word2C = edx;
    edx = edi;
    word24 = 4;
    word1C = eax;
    enter(c, entry - 0x2C, 0xA771B0u, 0xA73603u);  // luaK_indexed
    ebx = word8;
    goto atA736FD;
atA7360B:
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x28, 0xA76A60u, 0xA73614u);
    ecx = esi;
    enter(c, entry - 0x28, 0xA721C0u, 0xA7361Bu);  // luaX_next
    word2C = 0;
    edx = entry - 0x24;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA73C00u, 0xA73627u);  // subexpr
    ecx = memory<u32>(esi + 0x30);
    edx = entry - 0x24;
    enter(c, entry - 0x28, 0xA76AB0u, 0xA73632u);  // luaK_exp2val
    edx = 0x5Du;
    if (memory<u32>(esi + 0x10) == edx) goto atA7365E;
    ecx = esi;
    enter(c, entry - 0x28, 0xA70BF0u, 0xA73643u);  // luaX_token2str
    word2C = eax;
    eax = memory<u32>(esi + 0x34);
    word30 = 0xD58958u;  // "'%s' expected"
    word34 = eax;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA73652u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x28, 0xA70D00u, 0xA7365Eu);  // luaX_syntaxerror
atA7365E:
    ecx = esi;
    enter(c, entry - 0x28, 0xA721C0u, 0xA73665u);  // luaX_next
    ecx = entry - 0x24;
    word2C = ecx;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA771B0u, 0xA73672u);  // luaK_indexed
    goto atA736FD;
atA73677:
    ecx = esi;
    enter(c, entry - 0x28, 0xA721C0u, 0xA7367Eu);  // luaX_next
    edx = 0x11Du;
    if (memory<u32>(esi + 0x10) == edx) goto atA736AA;
    ecx = esi;
    enter(c, entry - 0x28, 0xA70BF0u, 0xA7368Fu);  // luaX_token2str
    edx = memory<u32>(esi + 0x34);
    word2C = eax;
    word30 = 0xD58958u;  // "'%s' expected"
    word34 = edx;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA7369Eu);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x28, 0xA70D00u, 0xA736AAu);  // luaX_syntaxerror
atA736AA:
    ebx = memory<u32>(esi + 0x18);
    ecx = esi;
    enter(c, entry - 0x28, 0xA721C0u, 0xA736B4u);  // luaX_next
    ecx = memory<u32>(esi + 0x30);
    edx = ebx;
    enter(c, entry - 0x28, 0xA76050u, 0xA736BEu);  // luaK_stringK
    ecx |= 0xFFFFFFFFu;
    word1C = eax;
    eax = entry - 0x24;
    word14 = ecx;
    word10 = ecx;
    ecx = word8;
    word2C = eax;
    edx = edi;
    word24 = 4;
    enter(c, entry - 0x2C, 0xA76D40u, 0xA736DFu);  // luaK_self
    word2C = edi;
    eax = esi;
    enter(c, entry - 0x2C, 0xA733C0u, 0xA736E7u);  // funcargs
    ebx = word8;
    goto atA736FD;
atA736EC:
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x28, 0xA769F0u, 0xA736F5u);  // luaK_exp2nextreg
    word2C = edi;
    eax = esi;
    enter(c, entry - 0x2C, 0xA733C0u, 0xA736FDu);  // funcargs
atA736FD:
    eax = memory<u32>(esi + 0x10);
    eax -= 0x28u;
    if (eax <= 0xF6u) goto atA73580;
atA7370E:
    ebx = word28;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A73820 simpleexp
void enter_A73820(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    goto atA73820;
atA721C0:
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 4);
    memory<u32>(esi + 8) = eax;
    eax = 0x11Fu;
    if (memory<u32>(esi + 0x20) == eax) goto atA721F0;
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u32>(esi + 0x24);
    memory<u32>(esi + 0x10) = ecx;
    ecx = memory<u32>(esi + 0x28);
    memory<u32>(esi + 0x14) = edx;
    edx = memory<u32>(esi + 0x2C);
    memory<u32>(esi + 0x18) = ecx;
    memory<u32>(esi + 0x1C) = edx;
    memory<u32>(esi + 0x20) = eax;
    esi = word4;
    c.esp = entry + 4; return;
atA721F0:
    eax = esi + 0x18;
    word8 = eax;
    eax = esi;
    enter(c, entry - 8, 0xA71B10u, 0xA721FBu);  // llex
    memory<u32>(esi + 0x10) = eax;
    esi = word4;
    c.esp = entry + 4; return;
atA73820:
    word4 = esi;
    word8 = edi;
    edi = eax;
    esi = ecx;
    eax = memory<u32>(esi + 0x10);
    eax += 0xFFFFFF85u;
    if (eax > 0xA3u) goto atA73947;
    eax = memory<u8>(eax + 0xA73974);
    switch (eax) {
    case 0: goto atA73929;
    case 1: goto atA738BE;
    case 2: goto atA73932;
    case 3: goto atA73880;
    case 4: goto atA7389F;
    case 5: goto atA738DD;
    case 6: goto atA73845;
    case 7: goto atA7386A;
    case 8: goto atA73947;
    default: x32::trap(c, 0xA7383Eu); return;
    }
atA73845:
    ecx |= 0xFFFFFFFFu;
    memory<u32>(edi + 0x10) = ecx;
    memory<u32>(edi + 0x14) = ecx;
    memory<u32>(edi + 8) = 0;
    memory<u32>(edi) = 5;
    fpu.push(memory<double>(esi + 0x18));
    memory<double>(edi + 8) = fpu.pop();
    edi = word8;
    ecx = esi;
    esi = word4;
    goto atA721C0;
atA7386A:
    edx = memory<u32>(esi + 0x18);
    ecx = memory<u32>(esi + 0x30);
    enter(c, entry - 8, 0xA76050u, 0xA73875u);  // luaK_stringK
    memory<u32>(edi) = 4;
    goto atA73914;
atA73880:
    ecx |= 0xFFFFFFFFu;
    memory<u32>(edi + 0x10) = ecx;
    memory<u32>(edi + 0x14) = ecx;
    memory<u32>(edi) = 1;
    memory<u32>(edi + 8) = 0;
    edi = word8;
    ecx = esi;
    esi = word4;
    goto atA721C0;
atA7389F:
    ecx |= 0xFFFFFFFFu;
    memory<u32>(edi + 0x10) = ecx;
    memory<u32>(edi + 0x14) = ecx;
    memory<u32>(edi) = 2;
    memory<u32>(edi + 8) = 0;
    edi = word8;
    ecx = esi;
    esi = word4;
    goto atA721C0;
atA738BE:
    ecx |= 0xFFFFFFFFu;
    memory<u32>(edi + 0x10) = ecx;
    memory<u32>(edi + 0x14) = ecx;
    memory<u32>(edi) = 3;
    memory<u32>(edi + 8) = 0;
    edi = word8;
    ecx = esi;
    esi = word4;
    goto atA721C0;
atA738DD:
    wordC = ebx;
    ebx = memory<u32>(esi + 0x30);
    ecx = memory<u32>(ebx);
    if (memory<u8>(ecx + 0x4A) != 0) goto atA738F5;
    edx = 0xD58AF8u;  // "cannot use '...' outside a vararg function"
    ecx = esi;
    enter(c, entry - 0xC, 0xA70D00u, 0xA738F5u);  // luaX_syntaxerror
atA738F5:
    eax = memory<u32>(ebx);
    memory<u8>(eax + 0x4A) = u8(memory<u8>(eax + 0x4A) & 0xFBu);
    word10 = 0;
    word14 = 1;
    word18 = 0;
    edx = 0x25u;
    ecx = ebx;
    enter(c, entry - 0x18, 0xA763F0u, 0xA7390Du);  // luaK_codeABC
    memory<u32>(edi) = 0xEu;
    ebx = wordC;
atA73914:
    ecx |= 0xFFFFFFFFu;
    memory<u32>(edi + 0x10) = ecx;
    memory<u32>(edi + 0x14) = ecx;
    memory<u32>(edi + 8) = eax;
    edi = word8;
    ecx = esi;
    esi = word4;
    goto atA721C0;
atA73929:
    eax = edi;
    edi = word8;
    esi = word4;
    { leaveTo(c, entry, 0xA73010u); return; }  // constructor
atA73932:
    enter(c, entry - 8, 0xA721C0u, 0xA73937u);  // luaX_next
    eax = memory<u32>(esi + 4);
    wordC = 0;
    word10 = edi;
    ecx = esi;
    enter(c, entry - 0x10, 0xA73260u, 0xA73944u);  // body
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA73947:
    enter(c, entry - 8, 0xA73550u, 0xA7394Cu);  // primaryexp
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A73A50 getbinopr
void enter_A73A50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    eax += 0xFFFFFFDBu;
    if (eax > 0xF6u) goto atA73ABF;
    eax = memory<u8>(eax + 0xA73B08);
    switch (eax) {
    case 0: goto atA73A7D;
    case 1: goto atA73A71;
    case 2: goto atA73A68;
    case 3: goto atA73A6B;
    case 4: goto atA73A77;
    case 5: goto atA73A9B;
    case 6: goto atA73AA7;
    case 7: goto atA73A83;
    case 8: goto atA73AB3;
    case 9: goto atA73AB9;
    case 10: goto atA73A89;
    case 11: goto atA73A95;
    case 12: goto atA73AAD;
    case 13: goto atA73AA1;
    case 14: goto atA73A8F;
    case 15: goto atA73ABF;
    default: x32::trap(c, 0xA73A61u); return;
    }
atA73A68:
    eax = 0;
    c.esp = entry + 4; return;
atA73A6B:
    eax = 1;
    c.esp = entry + 4; return;
atA73A71:
    eax = 2;
    c.esp = entry + 4; return;
atA73A77:
    eax = 3;
    c.esp = entry + 4; return;
atA73A7D:
    eax = 4;
    c.esp = entry + 4; return;
atA73A83:
    eax = 5;
    c.esp = entry + 4; return;
atA73A89:
    eax = 6;
    c.esp = entry + 4; return;
atA73A8F:
    eax = 7;
    c.esp = entry + 4; return;
atA73A95:
    eax = 8;
    c.esp = entry + 4; return;
atA73A9B:
    eax = 9;
    c.esp = entry + 4; return;
atA73AA1:
    eax = 0xAu;
    c.esp = entry + 4; return;
atA73AA7:
    eax = 0xBu;
    c.esp = entry + 4; return;
atA73AAD:
    eax = 0xCu;
    c.esp = entry + 4; return;
atA73AB3:
    eax = 0xDu;
    c.esp = entry + 4; return;
atA73AB9:
    eax = 0xEu;
    c.esp = entry + 4; return;
atA73ABF:
    eax = 0xFu;
    c.esp = entry + 4; return;
}

// A73C00 subexpr
void enter_A73C00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = ebp;
    ebp = (entry - 4);
    word24 = ebx;
    word28 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x34);
    word2C = edi;
    edi = 1;
    memory<u16>(eax + 0x34) = u16(memory<u16>(eax + 0x34) + u16(edi));
    eax = memory<u32>(esi + 0x34);
    { const u16 left = memory<u16>(eax + 0x34), right = 0xC8u, result = u16(left - right); carry = left < right; zero = result == 0; }
    ebx = edx;
    word8 = ebx;
    if (carry || zero) goto atA73C33;
    word30 = 0;
    edx = 0xD58A18u;  // "chunk has too many syntax levels"
    enter(c, entry - 0x30, 0xA70C70u, 0xA73C33u);  // luaX_lexerror
atA73C33:
    eax = memory<u32>(esi + 0x10);
    if (eax == 0x23u) goto atA73C69;
    if (eax == 0x2Du) goto atA73C65;
    if (eax == 0x10Eu) goto atA73C6E;
    eax = ebx;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA73820u, 0xA73C50u);  // simpleexp
atA73C50:
    eax = memory<u32>(esi + 0x10);
    enter(c, entry - 0x2C, 0xA73A50u, 0xA73C58u);  // getbinopr
    edi = eax;
    if (edi == 0xFu) goto atA73CE0;
    goto atA73C93;
atA73C65:
    edi = 0;
    goto atA73C6E;
atA73C69:
    edi = 2;
atA73C6E:
    ecx = esi;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA73C75u);  // luaX_next
    word30 = 8;
    edx = ebx;
    ecx = esi;
    enter(c, entry - 0x30, 0xA73C00u, 0xA73C80u);  // subexpr
    ecx = memory<u32>(esi + 0x30);
    word30 = ebx;
    edx = edi;
    enter(c, entry - 0x30, 0xA77330u, 0xA73C8Bu);
    goto atA73C50;
atA73C90:
    ebx = word8;
atA73C93:
    ecx = memory<u8>(edi * 2 + 0xD58938);
    if (ecx <= arg1) goto atA73CE0;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA73CA7u);  // luaX_next
    ecx = memory<u32>(esi + 0x30);
    word30 = ebx;
    edx = edi;
    enter(c, entry - 0x30, 0xA773C0u, 0xA73CB2u);  // luaK_infix
    edx = memory<u8>(edi * 2 + 0xD58939);
    word30 = edx;
    edx = entry - 0x20;
    ecx = esi;
    enter(c, entry - 0x30, 0xA73C00u, 0xA73CC5u);  // subexpr
    ecx = word8;
    ebx = eax;
    eax = entry - 0x20;
    word30 = eax;
    word34 = ecx;
    ecx = memory<u32>(esi + 0x30);
    edx = edi;
    enter(c, entry - 0x34, 0xA77420u, 0xA73CD9u);  // luaK_posfix
    { const u32 left = ebx, right = 0xFu, result = u32(left - right); zero = result == 0; }
    edi = ebx;
    if (!zero) goto atA73C90;
atA73CE0:
    esi = memory<u32>(esi + 0x34);
    memory<u16>(esi + 0x34) = u16(memory<u16>(esi + 0x34) + 0xFFFFu);
    eax = edi;
    edi = word2C;
    esi = word28;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A73D60 block
void enter_A73D60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word4 = ebp;
    ebp = (entry - 4);
    word14 = esi;
    esi = memory<u32>(ecx + 0x30);
    wordC = 0xFFFFFFFFu;
    part<u8>(word8, 2) = u8(0);
    setLow(eax, memory<u8>(esi + 0x32));
    part<u8>(word8, 0) = u8(u8(eax));
    part<u8>(word8, 1) = u8(0);
    edx = memory<u32>(esi + 0x14);
    eax = entry - 0x10;
    word10 = edx;
    word18 = edi;
    memory<u32>(esi + 0x14) = eax;
    enter(c, entry - 0x18, 0xA74EC0u, 0xA73D91u);  // chunk
    edi = memory<u32>(esi + 0x14);
    ecx = memory<u32>(edi);
    eax = memory<u32>(esi + 0xC);
    memory<u32>(esi + 0x14) = ecx;
    edx = memory<u8>(edi + 8);
    enter(c, entry - 0x18, 0xA72610u, 0xA73DA5u);  // removevars
    if (memory<u8>(edi + 9) == 0) goto atA73DC0;
    edx = memory<u8>(edi + 8);
    word1C = 0;
    word20 = 0;
    word24 = edx;
    edx = 0x23u;
    ecx = esi;
    enter(c, entry - 0x24, 0xA763F0u, 0xA73DC0u);  // luaK_codeABC
atA73DC0:
    eax = memory<u8>(esi + 0x32);
    memory<u32>(esi + 0x24) = eax;
    edx = memory<u32>(edi + 4);
    ecx = esi;
    enter(c, entry - 0x18, 0xA76640u, 0xA73DD1u);  // luaK_patchtohere
    edi = word18;
    esi = word14;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A73DE0 check_conflict
void enter_A73DE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = esi;
    esi = memory<u32>(ecx + 0x30);
    edx = memory<u32>(esi + 0x24);
    ecx = 0;
    if (eax == 0) goto atA73E40;
    word8 = ebx;
    edi = edi;
atA73DF0:
    if (memory<u32>(eax + 8) != 9) goto atA73E16;
    ebx = memory<u32>(eax + 0x10);
    if (ebx != memory<u32>(edi + 8)) goto atA73E06;
    ecx = 1;
    memory<u32>(eax + 0x10) = edx;
atA73E06:
    ebx = memory<u32>(eax + 0x14);
    if (ebx != memory<u32>(edi + 8)) goto atA73E16;
    ecx = 1;
    memory<u32>(eax + 0x14) = edx;
atA73E16:
    eax = memory<u32>(eax);
    if (eax != 0) goto atA73DF0;
    { const u32 result = u32(ecx); zero = result == 0; }
    ebx = word8;
    if (zero) goto atA73E40;
    edx = memory<u32>(edi + 8);
    word8 = eax;
    eax = memory<u32>(esi + 0x24);
    wordC = edx;
    word10 = eax;
    edx = 0;
    ecx = esi;
    enter(c, entry - 0x10, 0xA763F0u, 0xA73E33u);  // luaK_codeABC
    ecx = esi;
    edx = 1;
    esi = word4;
    goto atA75EE0;
atA73E40:
    esi = word4;
    c.esp = entry + 4; return;
atA75EE0:
    word4 = ebx;
    word8 = esi;
    esi = ecx;
    eax = memory<u32>(esi);
    ebx = memory<u32>(esi + 0x24);
    ecx = memory<u8>(eax + 0x4B);
    wordC = edi;
    edi = edx;
    ebx += edi;
    if (s32(ebx) <= s32(ecx)) goto atA75F10;
    if (s32(ebx) < 250) goto atA75F0B;
    ecx = memory<u32>(esi + 0xC);
    edx = 0xD58E20u;  // "function or expression too complex"
    enter(c, entry - 0xC, 0xA70D00u, 0xA75F0Bu);  // luaX_syntaxerror
atA75F0B:
    edx = memory<u32>(esi);
    memory<u8>(edx + 0x4B) = u8(u8(ebx));
atA75F10:
    memory<u32>(esi + 0x24) += edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A73E50 assignment
void enter_A73E50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18), &word20 = memory<u32>(entry - 0x20), &word38 = memory<u32>(entry - 0x38);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    word4 = ebp;
    ebp = (entry - 4);
    word44 = ebx;
    ebx = edx;
    eax = ebx + 8;
    word8 = eax;
    eax = memory<u32>(eax);
    { const u32 left = eax, right = 6, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word48 = esi;
    word4C = edi;
    esi = ecx;
    if (less) goto atA73E6F;
    if (s32(eax) <= 9) goto atA73E79;
atA73E6F:
    edx = 0xD58B24u;  // "syntax error"
    enter(c, entry - 0x4C, 0xA70D00u, 0xA73E79u);  // luaX_syntaxerror
atA73E79:
    eax = memory<u32>(esi + 0x10);
    if (eax != 0x2Cu) goto atA73EB5;
    ecx = esi;
    enter(c, entry - 0x4C, 0xA721C0u, 0xA73E88u);  // luaX_next
    edi = entry - 0x38;
    word40 = ebx;
    enter(c, entry - 0x4C, 0xA73550u, 0xA73E93u);  // primaryexp
    if (word38 != 6) goto atA73EA2;
    eax = ebx;
    ecx = esi;
    enter(c, entry - 0x4C, 0xA73DE0u, 0xA73EA2u);  // check_conflict
atA73EA2:
    eax = arg1;
    eax += 1;
    word50 = eax;
    edx = entry - 0x40;
    ecx = esi;
    enter(c, entry - 0x50, 0xA73E50u, 0xA73EB3u);  // assignment
    goto atA73F12;
atA73EB5:
    if (eax == 0x3Du) goto atA73EE1;
    edx = 0x3Du;
    ecx = esi;
    enter(c, entry - 0x4C, 0xA70BF0u, 0xA73EC6u);  // luaX_token2str
    ecx = memory<u32>(esi + 0x34);
    word50 = eax;
    word54 = 0xD58958u;  // "'%s' expected"
    word58 = ecx;
    enter(c, entry - 0x58, 0xA6BF60u, 0xA73ED5u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x4C, 0xA70D00u, 0xA73EE1u);  // luaX_syntaxerror
atA73EE1:
    ecx = esi;
    enter(c, entry - 0x4C, 0xA721C0u, 0xA73EE8u);  // luaX_next
    edi = entry - 0x20;
    enter(c, entry - 0x4C, 0xA73380u, 0xA73EF0u);  // explist1
    edi = arg1;
    ebx = eax;
    { const u32 left = ebx, right = edi, result = u32(left - right); zero = result == 0; }
    edx = entry - 0x20;
    if (zero) goto atA73F45;
    word50 = ebx;
    ecx = edi;
    eax = esi;
    enter(c, entry - 0x50, 0xA72940u, 0xA73F06u);  // adjust_assign
    if (s32(ebx) <= s32(edi)) goto atA73F12;
    eax = memory<u32>(esi + 0x30);
    edi -= ebx;
    memory<u32>(eax + 0x24) += edi;
atA73F12:
    esi = memory<u32>(esi + 0x30);
    eax = memory<u32>(esi + 0x24);
    ecx |= 0xFFFFFFFFu;
    edx = entry - 0x20;
    eax -= 1;
    word10 = ecx;
    wordC = ecx;
    word50 = edx;
    edx = word8;
    ecx = esi;
    word20 = 0xCu;
    word18 = eax;
    enter(c, entry - 0x50, 0xA76C50u, 0xA73F3Cu);  // luaK_storevar
    edi = word4C;
    esi = word48;
    ebx = word44;
    ebp = word4;
    c.esp = entry + 8; return;
atA73F45:
    ecx = memory<u32>(esi + 0x30);
    enter(c, entry - 0x4C, 0xA761A0u, 0xA73F4Du);  // luaK_setoneret
    ecx = memory<u32>(esi + 0x30);
    edx = word8;
    eax = entry - 0x20;
    word50 = eax;
    enter(c, entry - 0x50, 0xA76C50u, 0xA73F5Cu);  // luaK_storevar
    edi = word4C;
    esi = word48;
    ebx = word44;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A73FB0 breakstat
void enter_A73FB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    ebx = memory<u32>(ecx + 0x30);
    word8 = esi;
    esi = memory<u32>(ebx + 0x14);
    wordC = edi;
    edi = 0;
    if (esi == 0) goto atA73FD2;
atA73FC0:
    if (memory<u8>(esi + 0xA) != 0) goto atA73FDC;
    eax = memory<u8>(esi + 9);
    esi = memory<u32>(esi);
    edi |= eax;
    if (esi != 0) goto atA73FC0;
atA73FD2:
    edx = 0xD58B34u;  // "no loop to break"
    enter(c, entry - 0xC, 0xA70D00u, 0xA73FDCu);  // luaX_syntaxerror
atA73FDC:
    if (edi == 0) goto atA73FF5;
    ecx = memory<u8>(esi + 8);
    word10 = 0;
    word14 = 0;
    word18 = ecx;
    edx = 0x23u;
    ecx = ebx;
    enter(c, entry - 0x18, 0xA763F0u, 0xA73FF5u);  // luaK_codeABC
atA73FF5:
    ecx = ebx;
    enter(c, entry - 0xC, 0xA76570u, 0xA73FFCu);
    word10 = eax;
    edx = esi + 4;
    ecx = ebx;
    enter(c, entry - 0x10, 0xA75E60u, 0xA74007u);
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A74010 whilestat
void enter_A74010(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40);
    word4 = ebp;
    ebp = (entry - 4);
    word2C = ebx;
    word30 = esi;
    esi = eax;
    ebx = memory<u32>(esi + 0x30);
    word34 = edi;
    ecx = esi;
    enter(c, entry - 0x34, 0xA721C0u, 0xA74025u);  // luaX_next
    ecx = ebx;
    enter(c, entry - 0x34, 0xA75BD0u, 0xA7402Cu);  // luaK_getlabel
    word38 = 0;
    edx = entry - 0x28;
    ecx = esi;
    edi = eax;
    enter(c, entry - 0x38, 0xA73C00u, 0xA7403Au);  // subexpr
    if (word28 != 1) goto atA74047;
    word28 = 3;
atA74047:
    ecx = memory<u32>(esi + 0x30);
    edx = entry - 0x28;
    enter(c, entry - 0x34, 0xA76E90u, 0xA74052u);
    wordC = 0xFFFFFFFFu;
    part<u8>(word8, 2) = u8(1);
    setLow(eax, memory<u8>(ebx + 0x32));
    part<u8>(word8, 0) = u8(u8(eax));
    part<u8>(word8, 1) = u8(0);
    ecx = memory<u32>(ebx + 0x14);
    edx = entry - 0x10;
    word10 = ecx;
    memory<u32>(ebx + 0x14) = edx;
    edx = 0x103u;
    if (memory<u32>(esi + 0x10) == edx) goto atA7409F;
    ecx = esi;
    enter(c, entry - 0x34, 0xA70BF0u, 0xA74084u);  // luaX_token2str
    word38 = eax;
    eax = memory<u32>(esi + 0x34);
    word3C = 0xD58958u;  // "'%s' expected"
    word40 = eax;
    enter(c, entry - 0x40, 0xA6BF60u, 0xA74093u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x34, 0xA70D00u, 0xA7409Fu);  // luaX_syntaxerror
atA7409F:
    ecx = esi;
    enter(c, entry - 0x34, 0xA721C0u, 0xA740A6u);  // luaX_next
    ecx = esi;
    enter(c, entry - 0x34, 0xA73D60u, 0xA740ADu);  // block
    word38 = edi;
    ecx = ebx;
    enter(c, entry - 0x38, 0xA76570u, 0xA740B5u);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x38, 0xA77670u, 0xA740BEu);
    eax = arg1;
    word38 = 0x115u;
    edi = 0x106u;
    enter(c, entry - 0x38, 0xA72350u, 0xA740D0u);  // check_match
    esi = memory<u32>(ebx + 0x14);
    ecx = memory<u32>(esi);
    eax = memory<u32>(ebx + 0xC);
    memory<u32>(ebx + 0x14) = ecx;
    edx = memory<u8>(esi + 8);
    enter(c, entry - 0x34, 0xA72610u, 0xA740E4u);  // removevars
    if (memory<u8>(esi + 9) == 0) goto atA740FF;
    edx = memory<u8>(esi + 8);
    word38 = 0;
    word3C = 0;
    word40 = edx;
    edx = 0x23u;
    ecx = ebx;
    enter(c, entry - 0x40, 0xA763F0u, 0xA740FFu);  // luaK_codeABC
atA740FF:
    eax = memory<u8>(ebx + 0x32);
    memory<u32>(ebx + 0x24) = eax;
    edx = memory<u32>(esi + 4);
    ecx = ebx;
    enter(c, entry - 0x34, 0xA76640u, 0xA74110u);  // luaK_patchtohere
    edx = word14;
    ecx = ebx;
    enter(c, entry - 0x34, 0xA76640u, 0xA7411Au);  // luaK_patchtohere
    edi = word34;
    esi = word30;
    ebx = word2C;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A74130 repeatstat
void enter_A74130(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50);
    word4 = ebp;
    ebp = (entry - 4);
    word3C = ebx;
    word40 = esi;
    esi = eax;
    ebx = memory<u32>(esi + 0x30);
    word44 = edi;
    ecx = ebx;
    enter(c, entry - 0x44, 0xA75BD0u, 0xA74145u);  // luaK_getlabel
    part<u8>(word18, 2) = u8(1);
    word8 = eax;
    eax |= 0xFFFFFFFFu;
    word1C = eax;
    setLow(ecx, memory<u8>(ebx + 0x32));
    part<u8>(word18, 0) = u8(u8(ecx));
    part<u8>(word18, 1) = u8(0);
    edx = memory<u32>(ebx + 0x14);
    word20 = edx;
    ecx = entry - 0x20;
    memory<u32>(ebx + 0x14) = ecx;
    word10 = eax;
    part<u8>(wordC, 2) = u8(0);
    setLow(edx, memory<u8>(ebx + 0x32));
    part<u8>(wordC, 0) = u8(u8(edx));
    part<u8>(wordC, 1) = u8(0);
    eax = memory<u32>(ebx + 0x14);
    ecx = entry - 0x14;
    word14 = eax;
    memory<u32>(ebx + 0x14) = ecx;
    ecx = esi;
    enter(c, entry - 0x44, 0xA721C0u, 0xA7418Cu);  // luaX_next
    ecx = esi;
    enter(c, entry - 0x44, 0xA74EC0u, 0xA74193u);  // chunk
    eax = arg1;
    word48 = 0x110u;
    edi = 0x114u;
    enter(c, entry - 0x48, 0xA72350u, 0xA741A5u);  // check_match
    word48 = 0;
    edx = entry - 0x38;
    ecx = esi;
    enter(c, entry - 0x48, 0xA73C00u, 0xA741B1u);  // subexpr
    if (word38 != 1) goto atA741BE;
    word38 = 3;
atA741BE:
    ecx = memory<u32>(esi + 0x30);
    edx = entry - 0x38;
    enter(c, entry - 0x44, 0xA76E90u, 0xA741C9u);
    if (part<u8>(wordC, 1) != 0) goto atA74218;
    edi = memory<u32>(ebx + 0x14);
    edx = memory<u32>(edi);
    eax = memory<u32>(ebx + 0xC);
    memory<u32>(ebx + 0x14) = edx;
    edx = memory<u8>(edi + 8);
    enter(c, entry - 0x44, 0xA72610u, 0xA741E3u);  // removevars
    if (memory<u8>(edi + 9) == 0) goto atA741FE;
    eax = memory<u8>(edi + 8);
    word48 = 0;
    word4C = 0;
    word50 = eax;
    edx = 0x23u;
    ecx = ebx;
    enter(c, entry - 0x50, 0xA763F0u, 0xA741FEu);  // luaK_codeABC
atA741FE:
    ecx = memory<u8>(ebx + 0x32);
    memory<u32>(ebx + 0x24) = ecx;
    edx = memory<u32>(edi + 4);
    ecx = ebx;
    enter(c, entry - 0x44, 0xA76640u, 0xA7420Fu);  // luaK_patchtohere
    edx = word8;
    word48 = edx;
    edx = word24;
    goto atA74277;
atA74218:
    ecx = esi;
    enter(c, entry - 0x44, 0xA73FB0u, 0xA7421Fu);  // breakstat
    edx = word24;
    ecx = memory<u32>(esi + 0x30);
    enter(c, entry - 0x44, 0xA76640u, 0xA7422Au);  // luaK_patchtohere
    edi = memory<u32>(ebx + 0x14);
    eax = memory<u32>(edi);
    memory<u32>(ebx + 0x14) = eax;
    edx = memory<u8>(edi + 8);
    eax = memory<u32>(ebx + 0xC);
    enter(c, entry - 0x44, 0xA72610u, 0xA7423Eu);  // removevars
    if (memory<u8>(edi + 9) == 0) goto atA74259;
    ecx = memory<u8>(edi + 8);
    word48 = 0;
    word4C = 0;
    word50 = ecx;
    edx = 0x23u;
    ecx = ebx;
    enter(c, entry - 0x50, 0xA763F0u, 0xA74259u);  // luaK_codeABC
atA74259:
    edx = memory<u8>(ebx + 0x32);
    memory<u32>(ebx + 0x24) = edx;
    edx = memory<u32>(edi + 4);
    ecx = ebx;
    enter(c, entry - 0x44, 0xA76640u, 0xA7426Au);  // luaK_patchtohere
    eax = word8;
    word48 = eax;
    ecx = ebx;
    enter(c, entry - 0x48, 0xA76570u, 0xA74275u);
    edx = eax;
atA74277:
    ecx = memory<u32>(esi + 0x30);
    enter(c, entry - 0x48, 0xA77670u, 0xA7427Fu);
    esi = memory<u32>(ebx + 0x14);
    ecx = memory<u32>(esi);
    eax = memory<u32>(ebx + 0xC);
    memory<u32>(ebx + 0x14) = ecx;
    edx = memory<u8>(esi + 8);
    enter(c, entry - 0x44, 0xA72610u, 0xA74293u);  // removevars
    if (memory<u8>(esi + 9) == 0) goto atA742AE;
    edx = memory<u8>(esi + 8);
    word48 = 0;
    word4C = 0;
    word50 = edx;
    edx = 0x23u;
    ecx = ebx;
    enter(c, entry - 0x50, 0xA763F0u, 0xA742AEu);  // luaK_codeABC
atA742AE:
    eax = memory<u8>(ebx + 0x32);
    memory<u32>(ebx + 0x24) = eax;
    edx = memory<u32>(esi + 4);
    ecx = ebx;
    enter(c, entry - 0x44, 0xA76640u, 0xA742BFu);  // luaK_patchtohere
    edi = word44;
    esi = word40;
    ebx = word3C;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A74300 forbody
void enter_A74300(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ebp;
    ebp = (entry - 4);
    word18 = ebx;
    word1C = esi;
    word20 = edi;
    edi = eax;
    esi = memory<u32>(edi + 0x30);
    ecx = 3;
    memory<u8>(esi + 0x32) = u8(memory<u8>(esi + 0x32) + u8(ecx));
atA74316:
    eax = memory<u8>(esi + 0x32);
    ebx = memory<u32>(esi + 0x18);
    eax -= ecx;
    { const u32 left = ecx, right = 1, result = u32(left - right); ecx = result; zero = result == 0; }
    eax = memory<u16>(esi + eax * 2 + 0xAC);
    edx = eax + eax * 2;
    eax = memory<u32>(esi);
    eax = memory<u32>(eax + 0x18);
    memory<u32>(eax + edx * 4 + 4) = ebx;
    if (!zero) goto atA74316;
    edx = 0x103u;
    if (memory<u32>(edi + 0x10) == edx) goto atA74364;
    ecx = edi;
    enter(c, entry - 0x20, 0xA70BF0u, 0xA74349u);  // luaX_token2str
    ecx = memory<u32>(edi + 0x34);
    word24 = eax;
    word28 = 0xD58958u;  // "'%s' expected"
    word2C = ecx;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA74358u);
    edx = eax;
    ecx = edi;
    enter(c, entry - 0x20, 0xA70D00u, 0xA74364u);  // luaX_syntaxerror
atA74364:
    ecx = edi;
    enter(c, entry - 0x20, 0xA721C0u, 0xA7436Bu);  // luaX_next
    { const u32 left = arg4, right = 0, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (zero) goto atA74388;
    edx = arg1;
    word24 = 0x1FFFEu;
    word28 = edx;
    edx = 0x20u;
    enter(c, entry - 0x28, 0xA76420u, 0xA74386u);  // luaK_codeABx
    goto atA7438D;
atA74388:
    enter(c, entry - 0x20, 0xA76570u, 0xA7438Du);
atA7438D:
    ebx = arg3;
    word10 = 0xFFFFFFFFu;
    part<u8>(wordC, 2) = u8(0);
    word8 = eax;
    setLow(eax, memory<u8>(esi + 0x32));
    part<u8>(wordC, 0) = u8(u8(eax));
    part<u8>(wordC, 1) = u8(0);
    ecx = memory<u32>(esi + 0x14);
    edx = entry - 0x14;
    word14 = ecx;
    memory<u32>(esi + 0x14) = edx;
    edx = ebx;
    eax = edi;
    enter(c, entry - 0x20, 0xA725D0u, 0xA743BDu);  // adjustlocalvars
    edx = ebx;
    ecx = esi;
    enter(c, entry - 0x20, 0xA75EE0u, 0xA743C6u);  // luaK_reserveregs
    ecx = edi;
    enter(c, entry - 0x20, 0xA73D60u, 0xA743CDu);  // block
    edi = memory<u32>(esi + 0x14);
    eax = memory<u32>(edi);
    memory<u32>(esi + 0x14) = eax;
    edx = memory<u8>(edi + 8);
    eax = memory<u32>(esi + 0xC);
    enter(c, entry - 0x20, 0xA72610u, 0xA743E1u);  // removevars
    if (memory<u8>(edi + 9) == 0) goto atA743FC;
    ecx = memory<u8>(edi + 8);
    word24 = 0;
    word28 = 0;
    word2C = ecx;
    edx = 0x23u;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA763F0u, 0xA743FCu);  // luaK_codeABC
atA743FC:
    edx = memory<u8>(esi + 0x32);
    memory<u32>(esi + 0x24) = edx;
    edx = memory<u32>(edi + 4);
    ecx = esi;
    enter(c, entry - 0x20, 0xA76640u, 0xA7440Du);  // luaK_patchtohere
    edx = word8;
    ecx = esi;
    enter(c, entry - 0x20, 0xA76640u, 0xA74417u);  // luaK_patchtohere
    edi = arg4;
    if (edi == 0) goto atA74435;
    eax = arg1;
    word24 = 0x1FFFEu;
    word28 = eax;
    edx = 0x1Fu;
    ecx = esi;
    enter(c, entry - 0x28, 0xA76420u, 0xA74433u);  // luaK_codeABx
    goto atA74448;
atA74435:
    ecx = arg1;
    word24 = ebx;
    word28 = 0;
    word2C = ecx;
    edx = 0x21u;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA763F0u, 0xA74448u);  // luaK_codeABC
atA74448:
    edx = arg2;
    ecx = esi;
    ebx = eax;
    enter(c, entry - 0x20, 0xA76340u, 0xA74454u);  // luaK_fixline
    if (edi == 0) goto atA7445C;
    eax = ebx;
    goto atA74463;
atA7445C:
    ecx = esi;
    enter(c, entry - 0x20, 0xA76570u, 0xA74463u);
atA74463:
    edx = word8;
    edx += 1;
    word24 = edx;
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x24, 0xA77670u, 0xA74473u);
    edi = word20;
    esi = word1C;
    ebx = word18;
    ebp = word4;
    c.esp = entry + 0x14; return;
}

// A74480 fornum
void enter_A74480(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = ebp;
    ebp = (entry - 4);
    word24 = ebx;
    ebx = eax;
    word28 = esi;
    esi = memory<u32>(ebx + 0x30);
    eax = memory<u32>(esi + 0x24);
    word2C = edi;
    word30 = 0xBu;
    edx = 0xD58B60u;  // "(for index)"
    ecx = ebx;
    word8 = eax;
    enter(c, entry - 0x30, 0xA70D10u, 0xA744A2u);  // luaX_newstring
    word30 = eax;
    edi = 0;
    enter(c, entry - 0x30, 0xA72550u, 0xA744AAu);  // new_localvar
    word30 = 0xBu;
    edx = 0xD58B54u;  // "(for limit)"
    ecx = ebx;
    enter(c, entry - 0x30, 0xA70D10u, 0xA744B8u);  // luaX_newstring
    word30 = eax;
    edi = 1;
    enter(c, entry - 0x30, 0xA72550u, 0xA744C3u);  // new_localvar
    word30 = 0xAu;
    edx = 0xD58B48u;  // "(for step)"
    ecx = ebx;
    enter(c, entry - 0x30, 0xA70D10u, 0xA744D1u);  // luaX_newstring
    word30 = eax;
    edi = 2;
    enter(c, entry - 0x30, 0xA72550u, 0xA744DCu);  // new_localvar
    ecx = arg1;
    word30 = ecx;
    edi = 3;
    enter(c, entry - 0x30, 0xA72550u, 0xA744EAu);  // new_localvar
    edx = 0x3Du;
    if (memory<u32>(ebx + 0x10) == edx) goto atA74516;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA70BF0u, 0xA744FBu);  // luaX_token2str
    edx = memory<u32>(ebx + 0x34);
    word30 = eax;
    word34 = 0xD58958u;  // "'%s' expected"
    word38 = edx;
    enter(c, entry - 0x38, 0xA6BF60u, 0xA7450Au);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA70D00u, 0xA74516u);  // luaX_syntaxerror
atA74516:
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA7451Du);  // luaX_next
    word30 = 0;
    edx = entry - 0x20;
    ecx = ebx;
    enter(c, entry - 0x30, 0xA73C00u, 0xA74529u);  // subexpr
    ecx = memory<u32>(ebx + 0x30);
    edx = entry - 0x20;
    enter(c, entry - 0x2C, 0xA769F0u, 0xA74534u);  // luaK_exp2nextreg
    edi = 0x2Cu;
    if (memory<u32>(ebx + 0x10) == edi) goto atA74562;
    edx = edi;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA70BF0u, 0xA74547u);  // luaX_token2str
    word30 = eax;
    eax = memory<u32>(ebx + 0x34);
    word34 = 0xD58958u;  // "'%s' expected"
    word38 = eax;
    enter(c, entry - 0x38, 0xA6BF60u, 0xA74556u);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA70D00u, 0xA74562u);  // luaX_syntaxerror
atA74562:
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA74569u);  // luaX_next
    word30 = 0;
    edx = entry - 0x20;
    ecx = ebx;
    enter(c, entry - 0x30, 0xA73C00u, 0xA74575u);  // subexpr
    ecx = memory<u32>(ebx + 0x30);
    edx = entry - 0x20;
    enter(c, entry - 0x2C, 0xA769F0u, 0xA74580u);  // luaK_exp2nextreg
    if (memory<u32>(ebx + 0x10) != edi) goto atA745A5;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA7458Cu);  // luaX_next
    word30 = 0;
    edx = entry - 0x20;
    ecx = ebx;
    enter(c, entry - 0x30, 0xA73C00u, 0xA74598u);  // subexpr
    ecx = memory<u32>(ebx + 0x30);
    edx = entry - 0x20;
    enter(c, entry - 0x2C, 0xA769F0u, 0xA745A3u);  // luaK_exp2nextreg
    goto atA745D1;
atA745A5:
    fpu.push(1.0);
    ecx = esi;
    memory<double>(entry - 0x34) = fpu.pop();
    enter(c, entry - 0x34, 0xA76070u, 0xA745B4u);  // luaK_numberK
    ecx = memory<u32>(esi + 0x24);
    word30 = eax;
    word34 = ecx;
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x34, 0xA76420u, 0xA745C5u);  // luaK_codeABx
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA75EE0u, 0xA745D1u);  // luaK_reserveregs
atA745D1:
    edx = arg2;
    eax = word8;
    word30 = 1;
    word34 = 1;
    word38 = edx;
    word3C = eax;
    eax = ebx;
    enter(c, entry - 0x3C, 0xA74300u, 0xA745E4u);  // forbody
    edi = word2C;
    esi = word28;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A745F0 forlist
void enter_A745F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    word4 = ebp;
    ebp = (entry - 4);
    word28 = ebx;
    word2C = esi;
    esi = eax;
    eax = memory<u32>(esi + 0x30);
    word30 = edi;
    word8 = eax;
    eax = memory<u32>(eax + 0x24);
    word34 = 0xFu;
    edx = 0xD58B88u;  // "(for generator)"
    ecx = esi;
    wordC = eax;
    enter(c, entry - 0x34, 0xA70D10u, 0xA74615u);  // luaX_newstring
    word34 = eax;
    edi = 0;
    ebx = esi;
    enter(c, entry - 0x34, 0xA72550u, 0xA7461Fu);  // new_localvar
    word34 = 0xBu;
    edx = 0xD58B7Cu;  // "(for state)"
    ecx = esi;
    enter(c, entry - 0x34, 0xA70D10u, 0xA7462Du);  // luaX_newstring
    word34 = eax;
    edi = 1;
    enter(c, entry - 0x34, 0xA72550u, 0xA74638u);  // new_localvar
    word34 = 0xDu;
    edx = 0xD58B6Cu;  // "(for control)"
    ecx = esi;
    enter(c, entry - 0x34, 0xA70D10u, 0xA74646u);  // luaX_newstring
    word34 = eax;
    edi = 2;
    enter(c, entry - 0x34, 0xA72550u, 0xA74651u);  // new_localvar
    ecx = arg1;
    word34 = ecx;
    edi = 3;
    enter(c, entry - 0x34, 0xA72550u, 0xA7465Fu);  // new_localvar
    arg1 = 4;
atA74666:
    if (memory<u32>(esi + 0x10) != 0x2Cu) goto atA746BA;
    ecx = esi;
    enter(c, entry - 0x30, 0xA721C0u, 0xA74673u);  // luaX_next
    edx = 0x11Du;
    if (memory<u32>(esi + 0x10) == edx) goto atA7469F;
    ecx = esi;
    enter(c, entry - 0x30, 0xA70BF0u, 0xA74684u);  // luaX_token2str
    edx = memory<u32>(esi + 0x34);
    word34 = eax;
    word38 = 0xD58958u;  // "'%s' expected"
    word3C = edx;
    enter(c, entry - 0x3C, 0xA6BF60u, 0xA74693u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x30, 0xA70D00u, 0xA7469Fu);  // luaX_syntaxerror
atA7469F:
    edi = memory<u32>(esi + 0x18);
    ecx = esi;
    enter(c, entry - 0x30, 0xA721C0u, 0xA746A9u);  // luaX_next
    word34 = edi;
    edi = arg1;
    ebx = esi;
    enter(c, entry - 0x34, 0xA72550u, 0xA746B4u);  // new_localvar
    arg1 += 1;
    goto atA74666;
atA746BA:
    edx = 0x10Bu;
    if (memory<u32>(esi + 0x10) == edx) goto atA746E6;
    ecx = esi;
    enter(c, entry - 0x30, 0xA70BF0u, 0xA746CBu);  // luaX_token2str
    word34 = eax;
    eax = memory<u32>(esi + 0x34);
    word38 = 0xD58958u;  // "'%s' expected"
    word3C = eax;
    enter(c, entry - 0x3C, 0xA6BF60u, 0xA746DAu);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x30, 0xA70D00u, 0xA746E6u);  // luaX_syntaxerror
atA746E6:
    ecx = esi;
    enter(c, entry - 0x30, 0xA721C0u, 0xA746EDu);  // luaX_next
    ebx = memory<u32>(esi + 4);
    edi = entry - 0x24;
    enter(c, entry - 0x30, 0xA73380u, 0xA746F8u);  // explist1
    word34 = eax;
    edx = edi;
    ecx = 3;
    eax = esi;
    enter(c, entry - 0x34, 0xA72940u, 0xA74707u);  // adjust_assign
    ecx = word8;
    edx = 3;
    enter(c, entry - 0x30, 0xA75EB0u, 0xA74714u);  // luaK_checkstack
    ecx = arg1;
    edx = wordC;
    word34 = 0;
    ecx += 0xFFFFFFFDu;
    word38 = ecx;
    word3C = ebx;
    word40 = edx;
    eax = esi;
    enter(c, entry - 0x40, 0xA74300u, 0xA74729u);  // forbody
    edi = word30;
    esi = word2C;
    ebx = word28;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A74740 forstat
void enter_A74740(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = ebp;
    ebp = (entry - 4);
    word14 = ebx;
    word18 = esi;
    esi = eax;
    ebx = memory<u32>(esi + 0x30);
    wordC = 0xFFFFFFFFu;
    part<u8>(word8, 2) = u8(1);
    setLow(eax, memory<u8>(ebx + 0x32));
    part<u8>(word8, 0) = u8(u8(eax));
    part<u8>(word8, 1) = u8(0);
    ecx = memory<u32>(ebx + 0x14);
    word10 = ecx;
    edx = entry - 0x10;
    ecx = esi;
    memory<u32>(ebx + 0x14) = edx;
    enter(c, entry - 0x18, 0xA721C0u, 0xA74775u);  // luaX_next
    edx = 0x11Du;
    if (memory<u32>(esi + 0x10) == edx) goto atA747A1;
    ecx = esi;
    enter(c, entry - 0x18, 0xA70BF0u, 0xA74786u);  // luaX_token2str
    word1C = eax;
    eax = memory<u32>(esi + 0x34);
    word20 = 0xD58958u;  // "'%s' expected"
    word24 = eax;
    enter(c, entry - 0x24, 0xA6BF60u, 0xA74795u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x18, 0xA70D00u, 0xA747A1u);  // luaX_syntaxerror
atA747A1:
    word1C = edi;
    edi = memory<u32>(esi + 0x18);
    ecx = esi;
    enter(c, entry - 0x1C, 0xA721C0u, 0xA747ACu);  // luaX_next
    eax = memory<u32>(esi + 0x10);
    if (eax == 0x2Cu) goto atA747DC;
    if (eax == 0x3Du) goto atA747CE;
    if (eax == 0x10Bu) goto atA747DC;
    edx = 0xD58B98u;  // "'=' or 'in' expected"
    ecx = esi;
    enter(c, entry - 0x1C, 0xA70D00u, 0xA747CCu);  // luaX_syntaxerror
    goto atA747E4;
atA747CE:
    ecx = arg1;
    word20 = ecx;
    word24 = edi;
    eax = esi;
    enter(c, entry - 0x24, 0xA74480u, 0xA747DAu);  // fornum
    goto atA747E4;
atA747DC:
    word20 = edi;
    eax = esi;
    enter(c, entry - 0x20, 0xA745F0u, 0xA747E4u);  // forlist
atA747E4:
    eax = arg1;
    word20 = 0x108u;
    edi = 0x106u;
    enter(c, entry - 0x20, 0xA72350u, 0xA747F6u);  // check_match
    esi = memory<u32>(ebx + 0x14);
    edx = memory<u32>(esi);
    eax = memory<u32>(ebx + 0xC);
    memory<u32>(ebx + 0x14) = edx;
    edx = memory<u8>(esi + 8);
    enter(c, entry - 0x1C, 0xA72610u, 0xA7480Au);  // removevars
    { const u8 left = memory<u8>(esi + 9), right = 0, result = u8(left - right); zero = result == 0; }
    edi = word1C;
    if (zero) goto atA74826;
    eax = memory<u8>(esi + 8);
    word1C = 0;
    word20 = 0;
    word24 = eax;
    edx = 0x23u;
    ecx = ebx;
    enter(c, entry - 0x24, 0xA763F0u, 0xA74826u);  // luaK_codeABC
atA74826:
    ecx = memory<u8>(ebx + 0x32);
    memory<u32>(ebx + 0x24) = ecx;
    edx = memory<u32>(esi + 4);
    ecx = ebx;
    enter(c, entry - 0x18, 0xA76640u, 0xA74837u);  // luaK_patchtohere
    esi = word18;
    ebx = word14;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A74840 test_then_block
void enter_A74840(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = ebp;
    ebp = (entry - 4);
    ecx = esi;
    enter(c, entry - 0x1C, 0xA721C0u, 0xA7484Du);  // luaX_next
    word20 = 0;
    edx = entry - 0x1C;
    ecx = esi;
    enter(c, entry - 0x20, 0xA73C00u, 0xA74859u);  // subexpr
    if (word1C != 1) goto atA74866;
    word1C = 3;
atA74866:
    ecx = memory<u32>(esi + 0x30);
    edx = entry - 0x1C;
    enter(c, entry - 0x1C, 0xA76E90u, 0xA74871u);
    edx = 0x112u;
    if (memory<u32>(esi + 0x10) == edx) goto atA7489D;
    ecx = esi;
    enter(c, entry - 0x1C, 0xA70BF0u, 0xA74882u);  // luaX_token2str
    word20 = eax;
    eax = memory<u32>(esi + 0x34);
    word24 = 0xD58958u;  // "'%s' expected"
    word28 = eax;
    enter(c, entry - 0x28, 0xA6BF60u, 0xA74891u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x1C, 0xA70D00u, 0xA7489Du);  // luaX_syntaxerror
atA7489D:
    ecx = esi;
    enter(c, entry - 0x1C, 0xA721C0u, 0xA748A4u);  // luaX_next
    ecx = esi;
    enter(c, entry - 0x1C, 0xA73D60u, 0xA748ABu);  // block
    eax = word8;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A748C0 ifstat
void enter_A748C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ebx;
    word10 = esi;
    esi = eax;
    word14 = edi;
    edi = memory<u32>(esi + 0x30);
    word8 = 0xFFFFFFFFu;
    enter(c, entry - 0x14, 0xA74840u, 0xA748D8u);  // test_then_block
    { const u32 left = memory<u32>(esi + 0x10), right = 0x105u, result = u32(left - right); zero = result == 0; }
    ebx = eax;
    if (!zero) goto atA7490E;
atA748E3:
    ecx = edi;
    enter(c, entry - 0x14, 0xA76570u, 0xA748EAu);
    word18 = eax;
    edx = entry - 8;
    ecx = edi;
    enter(c, entry - 0x18, 0xA75E60u, 0xA748F5u);
    edx = ebx;
    ecx = edi;
    enter(c, entry - 0x14, 0xA76640u, 0xA748FEu);  // luaK_patchtohere
    enter(c, entry - 0x14, 0xA74840u, 0xA74903u);  // test_then_block
    { const u32 left = memory<u32>(esi + 0x10), right = 0x105u, result = u32(left - right); zero = result == 0; }
    ebx = eax;
    if (zero) goto atA748E3;
atA7490E:
    { const u32 left = memory<u32>(esi + 0x10), right = 0x104u, result = u32(left - right); zero = result == 0; }
    ecx = edi;
    if (!zero) goto atA74942;
    enter(c, entry - 0x14, 0xA76570u, 0xA7491Eu);
    word18 = eax;
    edx = entry - 8;
    ecx = edi;
    enter(c, entry - 0x18, 0xA75E60u, 0xA74929u);
    edx = ebx;
    ecx = edi;
    enter(c, entry - 0x14, 0xA76640u, 0xA74932u);  // luaK_patchtohere
    ecx = esi;
    enter(c, entry - 0x14, 0xA721C0u, 0xA74939u);  // luaX_next
    ecx = esi;
    enter(c, entry - 0x14, 0xA73D60u, 0xA74940u);  // block
    goto atA7494B;
atA74942:
    word18 = ebx;
    edx = entry - 8;
    enter(c, entry - 0x18, 0xA75E60u, 0xA7494Bu);
atA7494B:
    edx = word8;
    ecx = edi;
    enter(c, entry - 0x14, 0xA76640u, 0xA74955u);  // luaK_patchtohere
    eax = arg1;
    word18 = 0x10Au;
    edi = 0x106u;
    enter(c, entry - 0x18, 0xA72350u, 0xA74967u);  // check_match
    edi = word14;
    esi = word10;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A74970 localfunc
void enter_A74970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word14 = memory<u32>(entry - 0x14);
    u32 &word1C = memory<u32>(entry - 0x1C), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    word4 = ebp;
    ebp = (entry - 4);
    word38 = ebx;
    ebx = eax;
    word3C = esi;
    esi = memory<u32>(ebx + 0x30);
    edx = 0x11Du;
    { const u32 left = memory<u32>(ebx + 0x10), right = edx, result = u32(left - right); zero = result == 0; }
    word40 = edi;
    if (zero) goto atA749AA;
    ecx = ebx;
    enter(c, entry - 0x40, 0xA70BF0u, 0xA7498Fu);  // luaX_token2str
    word44 = eax;
    eax = memory<u32>(ebx + 0x34);
    word48 = 0xD58958u;  // "'%s' expected"
    word4C = eax;
    enter(c, entry - 0x4C, 0xA6BF60u, 0xA7499Eu);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x40, 0xA70D00u, 0xA749AAu);  // luaX_syntaxerror
atA749AA:
    edi = memory<u32>(ebx + 0x18);
    ecx = ebx;
    enter(c, entry - 0x40, 0xA721C0u, 0xA749B4u);  // luaX_next
    word44 = edi;
    edi = 0;
    enter(c, entry - 0x44, 0xA72550u, 0xA749BCu);  // new_localvar
    eax = memory<u32>(esi + 0x24);
    ecx |= 0xFFFFFFFFu;
    wordC = ecx;
    word8 = ecx;
    edx = edi + 1;
    ecx = esi;
    word1C = 6;
    word14 = eax;
    enter(c, entry - 0x40, 0xA75EE0u, 0xA749DCu);  // luaK_reserveregs
    eax = memory<u32>(ebx + 0x30);
    memory<u8>(eax + 0x32) = u8(memory<u8>(eax + 0x32) + 1);
    ecx = memory<u8>(eax + 0x32);
    ecx = memory<u16>(eax + ecx * 2 + 0xAA);
    edx = ecx + ecx * 2;
    ecx = memory<u32>(eax);
    ecx = memory<u32>(ecx + 0x18);
    eax = memory<u32>(eax + 0x18);
    memory<u32>(ecx + edx * 4 + 4) = eax;
    eax = memory<u32>(ebx + 4);
    word44 = edi;
    ecx = entry - 0x34;
    word48 = ecx;
    ecx = ebx;
    enter(c, entry - 0x48, 0xA73260u, 0xA74A0Du);  // body
    edx = entry - 0x34;
    word44 = edx;
    edx = entry - 0x1C;
    ecx = esi;
    enter(c, entry - 0x44, 0xA76C50u, 0xA74A1Bu);  // luaK_storevar
    eax = memory<u8>(esi + 0x32);
    eax = memory<u16>(esi + eax * 2 + 0xAA);
    edx = memory<u32>(esi);
    ecx = eax + eax * 2;
    eax = memory<u32>(edx + 0x18);
    edx = memory<u32>(esi + 0x18);
    edi = word40;
    esi = word3C;
    memory<u32>(eax + ecx * 4 + 4) = edx;
    ebx = word38;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A74A40 localstat
void enter_A74A40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38);
    word4 = ebp;
    ebp = (entry - 4);
    word24 = ebx;
    word28 = esi;
    word2C = edi;
    ebx = eax;
    esi = 0;
    ecx = ecx;
atA74A50:
    edx = 0x11Du;
    if (memory<u32>(ebx + 0x10) == edx) goto atA74A7C;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA70BF0u, 0xA74A61u);  // luaX_token2str
    word30 = eax;
    eax = memory<u32>(ebx + 0x34);
    word34 = 0xD58958u;  // "'%s' expected"
    word38 = eax;
    enter(c, entry - 0x38, 0xA6BF60u, 0xA74A70u);
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA70D00u, 0xA74A7Cu);  // luaX_syntaxerror
atA74A7C:
    edi = memory<u32>(ebx + 0x18);
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA74A86u);  // luaX_next
    word30 = edi;
    edi = esi;
    enter(c, entry - 0x30, 0xA72550u, 0xA74A8Eu);  // new_localvar
    esi += 1;
    if (memory<u32>(ebx + 0x10) != 0x2Cu) goto atA74AA0;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA74A9Eu);  // luaX_next
    goto atA74A50;
atA74AA0:
    { const u32 left = memory<u32>(ebx + 0x10), right = 0x3Du, result = u32(left - right); zero = result == 0; }
    word8 = esi;
    if (!zero) goto atA74ABF;
    ecx = ebx;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA74AB0u);  // luaX_next
    edi = entry - 0x20;
    esi = ebx;
    enter(c, entry - 0x2C, 0xA73380u, 0xA74ABAu);  // explist1
    esi = word8;
    goto atA74AC4;
atA74ABF:
    eax = 0;
    word20 = eax;
atA74AC4:
    word30 = eax;
    edx = entry - 0x20;
    ecx = esi;
    eax = ebx;
    enter(c, entry - 0x30, 0xA72940u, 0xA74AD1u);  // adjust_assign
    edx = esi;
    eax = ebx;
    enter(c, entry - 0x2C, 0xA725D0u, 0xA74ADAu);  // adjustlocalvars
    edi = word2C;
    esi = word28;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A74AF0 funcname
void enter_A74AF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word18 = memory<u32>(entry - 0x18), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    word4 = ebp;
    ebp = (entry - 4);
    word24 = ebx;
    word28 = esi;
    esi = ecx;
    ebx = eax;
    word2C = edi;
    eax = esi;
    enter(c, entry - 0x2C, 0xA728E0u, 0xA74B04u);  // singlevar
    if (memory<u32>(esi + 0x10) != 0x2Eu) goto atA74B8B;
    edi = edi;
atA74B10:
    ecx = memory<u32>(esi + 0x30);
    edx = ebx;
    word8 = ecx;
    enter(c, entry - 0x2C, 0xA76A60u, 0xA74B1Du);
    ecx = esi;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA74B24u);  // luaX_next
    edx = 0x11Du;
    if (memory<u32>(esi + 0x10) == edx) goto atA74B50;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA70BF0u, 0xA74B35u);  // luaX_token2str
    word30 = eax;
    eax = memory<u32>(esi + 0x34);
    word34 = 0xD58958u;  // "'%s' expected"
    word38 = eax;
    enter(c, entry - 0x38, 0xA6BF60u, 0xA74B44u);
    edx = eax;
    ecx = esi;
    enter(c, entry - 0x2C, 0xA70D00u, 0xA74B50u);  // luaX_syntaxerror
atA74B50:
    edi = memory<u32>(esi + 0x18);
    ecx = esi;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA74B5Au);  // luaX_next
    ecx = memory<u32>(esi + 0x30);
    edx = edi;
    enter(c, entry - 0x2C, 0xA76050u, 0xA74B64u);  // luaK_stringK
    ecx |= 0xFFFFFFFFu;
    word10 = ecx;
    wordC = ecx;
    ecx = entry - 0x20;
    word30 = ecx;
    ecx = word8;
    edx = ebx;
    word20 = 4;
    word18 = eax;
    enter(c, entry - 0x30, 0xA771B0u, 0xA74B85u);  // luaK_indexed
    if (memory<u32>(esi + 0x10) == 0x2Eu) goto atA74B10;
atA74B8B:
    if (memory<u32>(esi + 0x10) != 0x3Au) goto atA74BC6;
    ecx = memory<u32>(esi + 0x30);
    edx = ebx;
    word8 = ecx;
    enter(c, entry - 0x2C, 0xA76A60u, 0xA74B9Eu);
    ecx = esi;
    enter(c, entry - 0x2C, 0xA721C0u, 0xA74BA5u);  // luaX_next
    edi = entry - 0x20;
    enter(c, entry - 0x2C, 0xA72440u, 0xA74BADu);  // checkname
    ecx = word8;
    edx = edi;
    word30 = edx;
    edx = ebx;
    enter(c, entry - 0x30, 0xA771B0u, 0xA74BBAu);  // luaK_indexed
    edi = word2C;
    esi = word28;
    eax = 1;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 4; return;
atA74BC6:
    edi = word2C;
    esi = word28;
    eax = 0;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A74BD0 funcstat
void enter_A74BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = ebp;
    ebp = (entry - 4);
    ecx = esi;
    enter(c, entry - 0x34, 0xA721C0u, 0xA74BDDu);  // luaX_next
    eax = entry - 0x34;
    ecx = esi;
    enter(c, entry - 0x34, 0xA74AF0u, 0xA74BE7u);  // funcname
    word38 = eax;
    eax = entry - 0x1C;
    word3C = eax;
    eax = edi;
    ecx = esi;
    enter(c, entry - 0x3C, 0xA73260u, 0xA74BF5u);  // body
    ecx = entry - 0x1C;
    word38 = ecx;
    ecx = memory<u32>(esi + 0x30);
    edx = entry - 0x34;
    enter(c, entry - 0x38, 0xA76C50u, 0xA74C04u);  // luaK_storevar
    ecx = memory<u32>(esi + 0x30);
    edx = edi;
    enter(c, entry - 0x34, 0xA76340u, 0xA74C0Eu);  // luaK_fixline
    ebp = word4;
    c.esp = entry + 4; return;
}

// A74C20 exprstat
void enter_A74C20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = ebp;
    ebp = (entry - 4);
    word28 = ebx;
    word2C = esi;
    word30 = edi;
    esi = eax;
    ebx = memory<u32>(esi + 0x30);
    edi = entry - 0x1C;
    enter(c, entry - 0x30, 0xA73550u, 0xA74C36u);  // primaryexp
    if (word1C != 0xDu) goto atA74C5E;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(eax + 0xC);
    edx = word14;
    eax = ecx + edx * 4;
    ecx = memory<u32>(eax);
    edi = word30;
    ecx &= 0xFF807FFFu;
    ecx |= 0x4000u;
    esi = word2C;
    memory<u32>(eax) = ecx;
    ebx = word28;
    ebp = word4;
    c.esp = entry + 4; return;
atA74C5E:
    word34 = 1;
    edx = entry - 0x24;
    ecx = esi;
    word24 = 0;
    enter(c, entry - 0x34, 0xA73E50u, 0xA74C71u);  // assignment
    edi = word30;
    esi = word2C;
    ebx = word28;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A74C80 retstat
void enter_A74C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = ebp;
    ebp = (entry - 4);
    word20 = ebx;
    word24 = esi;
    esi = eax;
    ebx = memory<u32>(esi + 0x30);
    ecx = esi;
    enter(c, entry - 0x24, 0xA721C0u, 0xA74C94u);  // luaX_next
    ecx = memory<u32>(esi + 0x10);
    eax = ecx - 0x104;
    if (eax > 0x1Bu) goto atA74CB0;
    eax = memory<u8>(eax + 0xA74D6C);
    switch (eax) {
    case 0: goto atA74D4E;
    case 1: goto atA74CB0;
    default: x32::trap(c, 0xA74CA9u); return;
    }
atA74CB0:
    if (ecx == 0x3Bu) goto atA74D4E;
    word28 = edi;
    edi = entry - 0x1C;
    enter(c, entry - 0x28, 0xA73380u, 0xA74CC2u);  // explist1
    esi = eax;
    eax = word1C;
    { const u32 left = eax, right = 0xDu, result = u32(left - right); zero = result == 0; }
    edi = word28;
    if (zero) goto atA74D0A;
    if (eax == 0xEu) goto atA74D0A;
    { const u32 left = esi, right = 1, result = u32(left - right); zero = result == 0; }
    edx = entry - 0x1C;
    ecx = ebx;
    if (!zero) goto atA74CF1;
    enter(c, entry - 0x24, 0xA76A60u, 0xA74CE1u);
    word28 = esi;
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x28, 0xA765B0u, 0xA74CEBu);  // luaK_ret
    esi = word24;
    ebx = word20;
    ebp = word4;
    c.esp = entry + 4; return;
atA74CF1:
    enter(c, entry - 0x24, 0xA769F0u, 0xA74CF6u);  // luaK_exp2nextreg
    eax = memory<u8>(ebx + 0x32);
    word28 = esi;
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x28, 0xA765B0u, 0xA74D04u);  // luaK_ret
    esi = word24;
    ebx = word20;
    ebp = word4;
    c.esp = entry + 4; return;
atA74D0A:
    word28 = 0xFFFFFFFFu;
    edx = entry - 0x1C;
    ecx = ebx;
    enter(c, entry - 0x28, 0xA760F0u, 0xA74D16u);  // luaK_setreturns
    if (word1C != 0xDu) goto atA74D37;
    if (esi != 1) goto atA74D37;
    ecx = memory<u32>(ebx);
    edx = memory<u32>(ecx + 0xC);
    eax = word14;
    ecx = memory<u32>(edx + eax * 4);
    eax = edx + eax * 4;
    ecx &= 0xFFFFFFDDu;
    ecx |= 0x1Du;
    memory<u32>(eax) = ecx;
atA74D37:
    eax = memory<u8>(ebx + 0x32);
    esi |= 0xFFFFFFFFu;
    word28 = esi;
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x28, 0xA765B0u, 0xA74D48u);  // luaK_ret
    esi = word24;
    ebx = word20;
    ebp = word4;
    c.esp = entry + 4; return;
atA74D4E:
    esi = 0;
    eax = 0;
    word28 = esi;
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x28, 0xA765B0u, 0xA74D5Cu);  // luaK_ret
    esi = word24;
    ebx = word20;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A74D90 statement
void enter_A74D90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = eax;
    eax = memory<u32>(esi + 0x10);
    eax += 0xFFFFFEFEu;
    { const u32 left = eax, right = 0x13u, result = u32(left - right); carry = left < right; zero = result == 0; }
    word8 = edi;
    edi = memory<u32>(esi + 4);
    if (!carry && !zero) goto atA74E6A;
    eax = memory<u8>(eax + 0xA74EA0);
    switch (eax) {
    case 0: goto atA74E54;
    case 1: goto atA74DD0;
    case 2: goto atA74DF4;
    case 3: goto atA74E0E;
    case 4: goto atA74DB6;
    case 5: goto atA74E18;
    case 6: goto atA74E01;
    case 7: goto atA74E45;
    case 8: goto atA74DC3;
    case 9: goto atA74E6A;
    default: x32::trap(c, 0xA74DAFu); return;
    }
atA74DB6:
    wordC = edi;
    eax = esi;
    enter(c, entry - 0xC, 0xA748C0u, 0xA74DBEu);  // ifstat
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA74DC3:
    wordC = edi;
    eax = esi;
    enter(c, entry - 0xC, 0xA74010u, 0xA74DCBu);  // whilestat
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA74DD0:
    ecx = esi;
    enter(c, entry - 8, 0xA721C0u, 0xA74DD7u);  // luaX_next
    ecx = esi;
    enter(c, entry - 8, 0xA73D60u, 0xA74DDEu);  // block
    eax = edi;
    wordC = 0x103u;
    edi = 0x106u;
    enter(c, entry - 0xC, 0xA72350u, 0xA74DEFu);  // check_match
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA74DF4:
    wordC = edi;
    eax = esi;
    enter(c, entry - 0xC, 0xA74740u, 0xA74DFCu);  // forstat
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA74E01:
    wordC = edi;
    eax = esi;
    enter(c, entry - 0xC, 0xA74130u, 0xA74E09u);  // repeatstat
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA74E0E:
    enter(c, entry - 8, 0xA74BD0u, 0xA74E13u);  // funcstat
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA74E18:
    ecx = esi;
    enter(c, entry - 8, 0xA721C0u, 0xA74E1Fu);  // luaX_next
    wordC = 0x109u;
    ecx = esi;
    enter(c, entry - 0xC, 0xA722D0u, 0xA74E2Bu);  // testnext
    { const u32 result = u32(eax); zero = result == 0; }
    eax = esi;
    if (zero) goto atA74E3B;
    enter(c, entry - 8, 0xA74970u, 0xA74E36u);  // localfunc
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA74E3B:
    enter(c, entry - 8, 0xA74A40u, 0xA74E40u);  // localstat
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA74E45:
    eax = esi;
    enter(c, entry - 8, 0xA74C80u, 0xA74E4Cu);  // retstat
    edi = word8;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
atA74E54:
    ecx = esi;
    enter(c, entry - 8, 0xA721C0u, 0xA74E5Bu);  // luaX_next
    ecx = esi;
    enter(c, entry - 8, 0xA73FB0u, 0xA74E62u);  // breakstat
    edi = word8;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
atA74E6A:
    eax = esi;
    enter(c, entry - 8, 0xA74C20u, 0xA74E71u);  // exprstat
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
}

// A74EC0 chunk
void enter_A74EC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x34);
    memory<u16>(eax + 0x34) = u16(memory<u16>(eax + 0x34) + 1);
    eax = memory<u32>(esi + 0x34);
    { const u16 left = memory<u16>(eax + 0x34), right = 0xC8u, result = u16(left - right); carry = left < right; zero = result == 0; }
    word8 = edi;
    if (carry || zero) goto atA74EE3;
    wordC = 0;
    edx = 0xD58A18u;  // "chunk has too many syntax levels"
    enter(c, entry - 0xC, 0xA70C70u, 0xA74EE3u);  // luaX_lexerror
atA74EE3:
    eax = memory<u32>(esi + 0x10);
    eax += 0xFFFFFEFCu;
    if (eax > 0x1Bu) goto atA74EFE;
    ecx = memory<u8>(eax + 0xA74F38);
    switch (ecx) {
    case 0: goto atA74F22;
    case 1: goto atA74EFE;
    default: x32::trap(c, 0xA74EF7u); return;
    }
atA74EFE:
    eax = esi;
    enter(c, entry - 8, 0xA74D90u, 0xA74F05u);  // statement
    { const u32 left = memory<u32>(esi + 0x10), right = 0x3Bu, result = u32(left - right); zero = result == 0; }
    edi = eax;
    if (!zero) goto atA74F14;
    ecx = esi;
    enter(c, entry - 8, 0xA721C0u, 0xA74F14u);  // luaX_next
atA74F14:
    { const u32 result = u32(edi); zero = result == 0; }
    eax = memory<u32>(esi + 0x30);
    edx = memory<u8>(eax + 0x32);
    memory<u32>(eax + 0x24) = edx;
    if (zero) goto atA74EE3;
atA74F22:
    esi = memory<u32>(esi + 0x34);
    memory<u16>(esi + 0x34) = u16(memory<u16>(esi + 0x34) + 0xFFFFu);
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A74F60 luaY_parser
void enter_A74F60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word10 = memory<u32>(entry - 0x10);
    u32 &word18 = memory<u32>(entry - 0x18), &word3C = memory<u32>(entry - 0x3C), &word288 = memory<u32>(entry - 0x288), &word28C = memory<u32>(entry - 0x28C);
    u32 &word290 = memory<u32>(entry - 0x290), &word294 = memory<u32>(entry - 0x294), &word298 = memory<u32>(entry - 0x298), &word29C = memory<u32>(entry - 0x29C);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    word28C = ebx;
    word290 = esi;
    word294 = edi;
    edi = edx;
    edx = arg2;
    word10 = eax;
    eax = edx;
    esi = ecx;
    ebx = eax + 1;
    edi = edi;
atA74F80:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA74F80;
    eax -= ebx;
    word298 = eax;
    ecx = esi;
    enter(c, entry - 0x298, 0xA6FD10u, 0xA74F93u);
    word298 = eax;
    word29C = edi;
    edx = entry - 0x4C;
    ecx = esi;
    enter(c, entry - 0x29C, 0xA70DE0u, 0xA74F9Fu);  // luaX_setinput
    eax = entry - 0x288;
    ebx = entry - 0x4C;
    enter(c, entry - 0x294, 0xA72B30u, 0xA74FADu);  // open_func
    ecx = word288;
    memory<u8>(ecx + 0x4A) = u8(2);
    ecx = ebx;
    enter(c, entry - 0x294, 0xA721C0u, 0xA74FBEu);  // luaX_next
    ecx = ebx;
    enter(c, entry - 0x294, 0xA74EC0u, 0xA74FC5u);  // chunk
    edi = word294;
    edx = 0x11Fu;
    { const u32 left = word3C, right = edx, result = u32(left - right); zero = result == 0; }
    esi = word290;
    ebx = word28C;
    if (zero) goto atA74FF6;
    ecx = entry - 0x4C;
    enter(c, entry - 0x288, 0xA70BF0u, 0xA74FDAu);  // luaX_token2str
    edx = word18;
    word28C = eax;
    word290 = 0xD58958u;  // "'%s' expected"
    word294 = edx;
    enter(c, entry - 0x294, 0xA6BF60u, 0xA74FE9u);
    edx = eax;
    ecx = entry - 0x4C;
    enter(c, entry - 0x288, 0xA70D00u, 0xA74FF6u);  // luaX_syntaxerror
atA74FF6:
    eax = entry - 0x4C;
    word28C = eax;
    enter(c, entry - 0x28C, 0xA72BF0u, 0xA74FFFu);  // close_func
    eax = word288;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A750D0 LoadInt
void enter_A750D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    ecx = memory<u32>(esi + 4);
    wordC = 4;
    edx = entry - 8;
    enter(c, entry - 0xC, 0xA70360u, 0xA750E1u);  // luaZ_read
    if (eax == 0) goto atA7510A;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    wordC = 0xD58BCCu;  // "unexpected end"
    word10 = eax;
    word14 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word18 = ecx;
    enter(c, entry - 0x18, 0xA6BF60u, 0xA750FBu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 8, 0xA69330u, 0xA7510Au);
atA7510A:
    eax = word8;
    if (s32(eax) >= 0) goto atA75139;
    edx = memory<u32>(esi + 0xC);
    eax = memory<u32>(esi);
    wordC = 0xD58BDCu;  // "bad integer"
    word10 = edx;
    word14 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word18 = eax;
    enter(c, entry - 0x18, 0xA6BF60u, 0xA75127u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 8, 0xA69330u, 0xA75136u);
    eax = word8;
atA75139:
    ebp = word4;
    c.esp = entry + 4; return;
}

// A75190 LoadString
void enter_A75190(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    ecx = memory<u32>(esi + 4);
    wordC = 4;
    edx = entry - 8;
    enter(c, entry - 0xC, 0xA70360u, 0xA751A1u);  // luaZ_read
    if (eax == 0) goto atA751CA;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    wordC = 0xD58BCCu;  // "unexpected end"
    word10 = eax;
    word14 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word18 = ecx;
    enter(c, entry - 0x18, 0xA6BF60u, 0xA751BBu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 8, 0xA69330u, 0xA751CAu);
atA751CA:
    eax = word8;
    if (eax != 0) goto atA751D5;
    ebp = word4;
    c.esp = entry + 4; return;
atA751D5:
    edx = memory<u32>(esi + 8);
    ecx = memory<u32>(esi);
    wordC = edi;
    word10 = eax;
    enter(c, entry - 0x10, 0xA70400u, 0xA751E1u);  // luaZ_openspace
    edx = word8;
    ecx = memory<u32>(esi + 4);
    edi = eax;
    word10 = edx;
    edx = edi;
    enter(c, entry - 0x10, 0xA70360u, 0xA751F1u);  // luaZ_read
    if (eax == 0) goto atA7521A;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    word10 = 0xD58BCCu;  // "unexpected end"
    word14 = eax;
    word18 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word1C = ecx;
    enter(c, entry - 0x1C, 0xA6BF60u, 0xA7520Bu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0xC, 0xA69330u, 0xA7521Au);
atA7521A:
    edx = word8;
    ecx = memory<u32>(esi);
    edx += 0xFFFFFFFFu;
    word10 = edx;
    edx = edi;
    enter(c, entry - 0x10, 0xA6FD10u, 0xA7522Au);
    edi = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A75230 LoadCode
void enter_A75230(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    goto atA75230;
atA69330:
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 0x70);
    if (eax == 0) goto atA6934B;
    memory<u32>(eax + 0x44) = edx;
    eax = memory<u32>(esi + 0x70);
    push(c, 1);
    eax += 4;
    push(c, eax);
    enter(c, esp, 0xC03570u, 0xA6934Bu);
atA6934B:
    ecx = memory<u32>(esi + 0x10);
    memory<u8>(esi + 6) = u8(u8(edx));
    if (memory<u32>(ecx + 0x58) == 0) goto atA69367;
    push(c, edx);
    enter(c, esp, 0xA692B0u, 0xA6935Du);  // resetstack
    edx = memory<u32>(esi + 0x10);
    eax = memory<u32>(edx + 0x58);
    ecx = esi;
    enter(c, esp, eax, 0xA69367u);
atA69367:
    push(c, 1);
    enter(c, esp, 0xBFBDBBu, 0xA6936Eu);
    x32::trap(c, 0xA6936Eu); return;
atA75230:
    push(c, esi);
    push(c, edi);
    esi = eax;
    enter(c, esp, 0xA750D0u, 0xA75239u);  // LoadInt
    edi = eax;
    eax = edi + 1;
    if (eax > 0x3FFFFFFFu) goto atA7525A;
    ecx = edi * 4;
    push(c, ecx);
    ecx = memory<u32>(esi);
    push(c, 0);
    edx = 0;
    enter(c, esp, 0xA70A10u, 0xA75258u);  // luaM_realloc_
    goto atA75261;
atA7525A:
    ecx = memory<u32>(esi);
    enter(c, esp, 0xA709F0u, 0xA75261u);  // luaM_toobig
atA75261:
    edx = edi * 4;
    memory<u32>(ebx + 0xC) = eax;
    memory<u32>(ebx + 0x2C) = edi;
    ecx = memory<u32>(esi + 4);
    push(c, edx);
    edx = eax;
    enter(c, esp, 0xA70360u, 0xA75279u);  // luaZ_read
    if (eax == 0) goto atA752A4;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    push(c, 0xD58BCCu);  // "unexpected end"
    push(c, eax);
    push(c, 0xD58BB0u);  // "%s: %s in precompiled chunk"
    push(c, ecx);
    enter(c, esp, 0xA6BF60u, 0xA75293u);
    ecx = memory<u32>(esi);
    esp += 0x10u;
    edi = pop(c);
    edx = 3;
    esi = pop(c);
    goto atA69330;
atA752A4:
    edi = pop(c);
    esi = pop(c);
    c.esp = esp + 4; return;
}

// A752B0 LoadConstants
void enter_A752B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = ebp;
    ebp = (entry - 4);
    word1C = ebx;
    word20 = esi;
    word24 = edi;
    esi = eax;
    enter(c, entry - 0x24, 0xA750D0u, 0xA752C0u);  // LoadInt
    edi = eax;
    eax = edi + 1;
    if (eax > 0xFFFFFFFu) goto atA752DF;
    ecx = edi;
    ecx = ecx << 4;
    word28 = ecx;
    ecx = memory<u32>(esi);
    word2C = 0;
    edx = 0;
    enter(c, entry - 0x2C, 0xA70A10u, 0xA752DDu);  // luaM_realloc_
    goto atA752E6;
atA752DF:
    ecx = memory<u32>(esi);
    enter(c, entry - 0x24, 0xA709F0u, 0xA752E6u);  // luaM_toobig
atA752E6:
    { const u32 result = u32(edi); zero = result == 0; less = s32(result) < 0; }
    ebx = arg1;
    memory<u32>(ebx + 8) = eax;
    memory<u32>(ebx + 0x28) = edi;
    if (less || zero) goto atA7544C;
    eax = 0;
    ecx = edi;
    goto atA75300;
atA75300:
    edx = memory<u32>(ebx + 8);
    memory<u32>(eax + edx + 8) = 0;
    eax += 0x10u;
    ecx -= 1;
    if (ecx != 0) goto atA75300;
    if (s32(edi) <= 0) goto atA7544C;
    wordC = ecx;
    word10 = edi;
atA75321:
    edi = memory<u32>(ebx + 8);
    ecx = memory<u32>(esi + 4);
    edi += wordC;
    word28 = 1;
    edx = entry - 5;
    enter(c, entry - 0x28, 0xA70360u, 0xA75334u);  // luaZ_read
    if (eax == 0) goto atA7535D;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    word28 = 0xD58BCCu;  // "unexpected end"
    word2C = eax;
    word30 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word34 = ecx;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA7534Eu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x24, 0xA69330u, 0xA7535Du);
atA7535D:
    eax = u32(s32(s8(part<u8>(word8, 3))));
    if (eax > 4) goto atA75419;
    switch (eax) {
    case 0: goto atA75371;
    case 1: goto atA7537D;
    case 2: goto atA75419;
    case 3: goto atA753C5;
    case 4: goto atA75409;
    default: x32::trap(c, 0xA7536Au); return;
    }
atA75371:
    memory<u32>(edi + 8) = 0;
    goto atA7543E;
atA7537D:
    ecx = memory<u32>(esi + 4);
    word28 = 1;
    edx = entry - 6;
    enter(c, entry - 0x28, 0xA70360u, 0xA7538Au);  // luaZ_read
    if (eax == 0) goto atA753B3;
    edx = memory<u32>(esi + 0xC);
    eax = memory<u32>(esi);
    word28 = 0xD58BCCu;  // "unexpected end"
    word2C = edx;
    word30 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word34 = eax;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA753A4u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x24, 0xA69330u, 0xA753B3u);
atA753B3:
    ecx = u32(s32(s8(part<u8>(word8, 2))));
    memory<u32>(edi) = ecx;
    memory<u32>(edi + 8) = 1;
    goto atA7543E;
atA753C5:
    ecx = memory<u32>(esi + 4);
    word28 = 8;
    edx = entry - 0x18;
    enter(c, entry - 0x28, 0xA70360u, 0xA753D2u);  // luaZ_read
    if (eax == 0) goto atA753FB;
    edx = memory<u32>(esi + 0xC);
    eax = memory<u32>(esi);
    word28 = 0xD58BCCu;  // "unexpected end"
    word2C = edx;
    word30 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word34 = eax;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA753ECu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x24, 0xA69330u, 0xA753FBu);
atA753FB:
    fpu.push(memory<double>(entry - 0x18));
    memory<u32>(edi + 8) = 3;
    memory<double>(edi) = fpu.pop();
    goto atA7543E;
atA75409:
    enter(c, entry - 0x24, 0xA75190u, 0xA7540Eu);  // LoadString
    memory<u32>(edi) = eax;
    memory<u32>(edi + 8) = 4;
    goto atA7543E;
atA75419:
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(esi);
    word28 = 0xD58BE8u;  // "bad constant"
    word2C = ecx;
    word30 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word34 = edx;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA7542Fu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x24, 0xA69330u, 0xA7543Eu);
atA7543E:
    wordC += 0x10u;
    { const u32 left = word10, right = 1, result = u32(left - right); word10 = result; zero = result == 0; }
    if (!zero) goto atA75321;
atA7544C:
    ecx = memory<u32>(esi + 4);
    word28 = 4;
    edx = entry - 0x10;
    enter(c, entry - 0x28, 0xA70360u, 0xA75459u);  // luaZ_read
    if (eax == 0) goto atA75482;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    word28 = 0xD58BCCu;  // "unexpected end"
    word2C = eax;
    word30 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word34 = ecx;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA75473u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x24, 0xA69330u, 0xA75482u);
atA75482:
    edi = word10;
    if (s32(edi) >= 0) goto atA754B1;
    edx = memory<u32>(esi + 0xC);
    eax = memory<u32>(esi);
    word28 = 0xD58BDCu;  // "bad integer"
    word2C = edx;
    word30 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word34 = eax;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA7549Fu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x24, 0xA69330u, 0xA754AEu);
    edi = word10;
atA754B1:
    ecx = edi + 1;
    { const u32 left = ecx, right = 0x3FFFFFFFu, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(esi);
    if (!carry && !zero) goto atA754D1;
    edx = edi * 4;
    word28 = edx;
    word2C = 0;
    edx = 0;
    enter(c, entry - 0x2C, 0xA70A10u, 0xA754CFu);  // luaM_realloc_
    goto atA754D6;
atA754D1:
    enter(c, entry - 0x24, 0xA709F0u, 0xA754D6u);  // luaM_toobig
atA754D6:
    memory<u32>(ebx + 0x10) = eax;
    eax = 0;
    { const u32 result = u32(edi); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(ebx + 0x34) = edi;
    if (less || zero) goto atA754F3;
atA754E2:
    ecx = memory<u32>(ebx + 0x10);
    memory<u32>(ecx + eax * 4) = 0;
    eax += 1;
    if (s32(eax) < s32(edi)) goto atA754E2;
atA754F3:
    ebx = 0;
    if (s32(edi) <= 0) goto atA7551D;
atA75500:
    edx = arg1;
    edx = memory<u32>(edx + 0x20);
    ecx = esi;
    enter(c, entry - 0x24, 0xA757F0u, 0xA7550Du);  // LoadFunction
    ecx = arg1;
    edx = memory<u32>(ecx + 0x10);
    memory<u32>(edx + ebx * 4) = eax;
    ebx += 1;
    if (s32(ebx) < s32(edi)) goto atA75500;
atA7551D:
    edi = word24;
    esi = word20;
    ebx = word1C;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A75540 LoadDebug
void enter_A75540(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ebp;
    ebp = (entry - 4);
    word18 = ebx;
    word1C = esi;
    esi = eax;
    enter(c, entry - 0x1C, 0xA750D0u, 0xA7554Fu);  // LoadInt
    ebx = eax;
    eax = ebx + 1;
    if (eax > 0x3FFFFFFFu) goto atA75570;
    ecx = ebx * 4;
    word20 = ecx;
    ecx = memory<u32>(esi);
    word24 = 0;
    edx = 0;
    enter(c, entry - 0x24, 0xA70A10u, 0xA7556Eu);  // luaM_realloc_
    goto atA75577;
atA75570:
    ecx = memory<u32>(esi);
    enter(c, entry - 0x1C, 0xA709F0u, 0xA75577u);  // luaM_toobig
atA75577:
    edx = ebx * 4;
    memory<u32>(edi + 0x14) = eax;
    memory<u32>(edi + 0x30) = ebx;
    ecx = memory<u32>(esi + 4);
    word20 = edx;
    edx = eax;
    enter(c, entry - 0x20, 0xA70360u, 0xA7558Fu);  // luaZ_read
    if (eax == 0) goto atA755B8;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    word20 = 0xD58BCCu;  // "unexpected end"
    word24 = eax;
    word28 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word2C = ecx;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA755A9u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x1C, 0xA69330u, 0xA755B8u);
atA755B8:
    enter(c, entry - 0x1C, 0xA750D0u, 0xA755BDu);  // LoadInt
    ecx = memory<u32>(esi);
    ebx = eax;
    edx = ebx + 1;
    if (edx > 0x15555555u) goto atA755DF;
    eax = ebx + ebx * 2;
    eax += eax;
    eax += eax;
    word20 = eax;
    word24 = 0;
    edx = 0;
    enter(c, entry - 0x24, 0xA70A10u, 0xA755DDu);  // luaM_realloc_
    goto atA755E4;
atA755DF:
    enter(c, entry - 0x1C, 0xA709F0u, 0xA755E4u);  // luaM_toobig
atA755E4:
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(edi + 0x18) = eax;
    memory<u32>(edi + 0x38) = ebx;
    if (less || zero) goto atA75714;
    eax = 0;
    ecx = ebx;
    goto atA75600;
atA75600:
    edx = memory<u32>(edi + 0x18);
    memory<u32>(eax + edx) = 0;
    eax += 0xCu;
    ecx -= 1;
    if (ecx != 0) goto atA75600;
    if (s32(ebx) <= 0) goto atA75714;
    word10 = ecx;
    word14 = ebx;
atA75620:
    enter(c, entry - 0x1C, 0xA75190u, 0xA75625u);  // LoadString
    ecx = memory<u32>(edi + 0x18);
    ebx = word10;
    memory<u32>(ebx + ecx) = eax;
    ecx = memory<u32>(esi + 4);
    word20 = 4;
    edx = entry - 8;
    enter(c, entry - 0x20, 0xA70360u, 0xA7563Bu);  // luaZ_read
    if (eax == 0) goto atA75664;
    edx = memory<u32>(esi + 0xC);
    eax = memory<u32>(esi);
    word20 = 0xD58BCCu;  // "unexpected end"
    word24 = edx;
    word28 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word2C = eax;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA75655u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x1C, 0xA69330u, 0xA75664u);
atA75664:
    if (s32(word8) >= 0) goto atA7568F;
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(esi);
    word20 = 0xD58BDCu;  // "bad integer"
    word24 = ecx;
    word28 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word2C = edx;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA75680u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x1C, 0xA69330u, 0xA7568Fu);
atA7568F:
    eax = memory<u32>(edi + 0x18);
    ecx = word8;
    memory<u32>(eax + ebx + 4) = ecx;
    ecx = memory<u32>(esi + 4);
    word20 = 4;
    edx = entry - 0xC;
    enter(c, entry - 0x20, 0xA70360u, 0xA756A6u);  // luaZ_read
    if (eax == 0) goto atA756CF;
    edx = memory<u32>(esi + 0xC);
    eax = memory<u32>(esi);
    word20 = 0xD58BCCu;  // "unexpected end"
    word24 = edx;
    word28 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word2C = eax;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA756C0u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x1C, 0xA69330u, 0xA756CFu);
atA756CF:
    if (s32(wordC) >= 0) goto atA756FA;
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(esi);
    word20 = 0xD58BDCu;  // "bad integer"
    word24 = ecx;
    word28 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word2C = edx;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA756EBu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x1C, 0xA69330u, 0xA756FAu);
atA756FA:
    eax = memory<u32>(edi + 0x18);
    ecx = wordC;
    memory<u32>(eax + ebx + 8) = ecx;
    ebx += 0xCu;
    { const u32 left = word14, right = 1, result = u32(left - right); word14 = result; zero = result == 0; }
    word10 = ebx;
    if (!zero) goto atA75620;
atA75714:
    ecx = memory<u32>(esi + 4);
    word20 = 4;
    edx = entry - 0x14;
    enter(c, entry - 0x20, 0xA70360u, 0xA75721u);  // luaZ_read
    if (eax == 0) goto atA7574A;
    edx = memory<u32>(esi + 0xC);
    eax = memory<u32>(esi);
    word20 = 0xD58BCCu;  // "unexpected end"
    word24 = edx;
    word28 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word2C = eax;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA7573Bu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x1C, 0xA69330u, 0xA7574Au);
atA7574A:
    ebx = word14;
    if (s32(ebx) >= 0) goto atA75779;
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(esi);
    word20 = 0xD58BDCu;  // "bad integer"
    word24 = ecx;
    word28 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word2C = edx;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA75767u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x1C, 0xA69330u, 0xA75776u);
    ebx = word14;
atA75779:
    eax = ebx + 1;
    if (eax > 0x3FFFFFFFu) goto atA75798;
    ecx = ebx * 4;
    word20 = ecx;
    ecx = memory<u32>(esi);
    word24 = 0;
    edx = 0;
    enter(c, entry - 0x24, 0xA70A10u, 0xA75796u);  // luaM_realloc_
    goto atA7579F;
atA75798:
    ecx = memory<u32>(esi);
    enter(c, entry - 0x1C, 0xA709F0u, 0xA7579Fu);  // luaM_toobig
atA7579F:
    memory<u32>(edi + 0x1C) = eax;
    eax = 0;
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(edi + 0x24) = ebx;
    if (less || zero) goto atA757C1;
    goto atA757B0;
atA757B0:
    edx = memory<u32>(edi + 0x1C);
    memory<u32>(edx + eax * 4) = 0;
    eax += 1;
    if (s32(eax) < s32(ebx)) goto atA757B0;
atA757C1:
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    word14 = 0;
    if (less || zero) goto atA757E8;
atA757D0:
    enter(c, entry - 0x1C, 0xA75190u, 0xA757D5u);  // LoadString
    ecx = word14;
    edx = memory<u32>(edi + 0x1C);
    memory<u32>(edx + ecx * 4) = eax;
    ecx += 1;
    { const u32 left = ecx, right = ebx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word14 = ecx;
    if (less) goto atA757D0;
atA757E8:
    esi = word1C;
    ebx = word18;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A757F0 LoadFunction
void enter_A757F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ebx;
    word10 = esi;
    esi = ecx;
    ecx = memory<u32>(esi);
    word14 = edi;
    ebx = edx;
    enter(c, entry - 0x14, 0xA70110u, 0xA75802u);  // luaF_newproto
    edi = eax;
    eax = memory<u32>(esi);
    eax = memory<u32>(eax + 8);
    memory<u32>(eax) = edi;
    memory<u32>(eax + 8) = 9;
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx + 0x1C);
    edx -= memory<u32>(ecx + 8);
    if (s32(edx) > 16) goto atA75829;
    edx = 1;
    enter(c, entry - 0x14, 0xA68D50u, 0xA75829u);  // luaD_growstack
atA75829:
    eax = memory<u32>(esi);
    memory<u32>(eax + 8) += 0x10u;
    enter(c, entry - 0x14, 0xA75190u, 0xA75834u);  // LoadString
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(edi + 0x20) = eax;
    if (!zero) goto atA7583E;
    memory<u32>(edi + 0x20) = ebx;
atA7583E:
    enter(c, entry - 0x14, 0xA750D0u, 0xA75843u);  // LoadInt
    memory<u32>(edi + 0x3C) = eax;
    enter(c, entry - 0x14, 0xA750D0u, 0xA7584Bu);  // LoadInt
    memory<u32>(edi + 0x40) = eax;
    ecx = memory<u32>(esi + 4);
    word18 = 1;
    edx = entry - 5;
    enter(c, entry - 0x18, 0xA70360u, 0xA7585Bu);  // luaZ_read
    if (eax == 0) goto atA75884;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    word18 = 0xD58BCCu;  // "unexpected end"
    word1C = eax;
    word20 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word24 = ecx;
    enter(c, entry - 0x24, 0xA6BF60u, 0xA75875u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x14, 0xA69330u, 0xA75884u);
atA75884:
    setLow(edx, part<u8>(word8, 3));
    memory<u8>(edi + 0x48) = u8(u8(edx));
    ecx = memory<u32>(esi + 4);
    word18 = 1;
    edx = entry - 5;
    enter(c, entry - 0x18, 0xA70360u, 0xA75897u);  // luaZ_read
    if (eax == 0) goto atA758C0;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    word18 = 0xD58BCCu;  // "unexpected end"
    word1C = eax;
    word20 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word24 = ecx;
    enter(c, entry - 0x24, 0xA6BF60u, 0xA758B1u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x14, 0xA69330u, 0xA758C0u);
atA758C0:
    setLow(edx, part<u8>(word8, 3));
    memory<u8>(edi + 0x49) = u8(u8(edx));
    ecx = memory<u32>(esi + 4);
    word18 = 1;
    edx = entry - 5;
    enter(c, entry - 0x18, 0xA70360u, 0xA758D3u);  // luaZ_read
    if (eax == 0) goto atA758FC;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    word18 = 0xD58BCCu;  // "unexpected end"
    word1C = eax;
    word20 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word24 = ecx;
    enter(c, entry - 0x24, 0xA6BF60u, 0xA758EDu);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x14, 0xA69330u, 0xA758FCu);
atA758FC:
    setLow(edx, part<u8>(word8, 3));
    memory<u8>(edi + 0x4A) = u8(u8(edx));
    ecx = memory<u32>(esi + 4);
    word18 = 1;
    edx = entry - 5;
    enter(c, entry - 0x18, 0xA70360u, 0xA7590Fu);  // luaZ_read
    if (eax == 0) goto atA75938;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    word18 = 0xD58BCCu;  // "unexpected end"
    word1C = eax;
    word20 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word24 = ecx;
    enter(c, entry - 0x24, 0xA6BF60u, 0xA75929u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x14, 0xA69330u, 0xA75938u);
atA75938:
    setLow(edx, part<u8>(word8, 3));
    ebx = edi;
    eax = esi;
    memory<u8>(edi + 0x4B) = u8(u8(edx));
    enter(c, entry - 0x14, 0xA75230u, 0xA75947u);  // LoadCode
    word18 = edi;
    eax = esi;
    enter(c, entry - 0x18, 0xA752B0u, 0xA7594Fu);  // LoadConstants
    eax = esi;
    enter(c, entry - 0x14, 0xA75540u, 0xA75956u);  // LoadDebug
    ecx = edi;
    enter(c, entry - 0x14, 0xA6B310u, 0xA7595Du);  // luaG_checkcode
    if (eax != 0) goto atA75986;
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(esi);
    word18 = 0xD58BF8u;  // "bad code"
    word1C = eax;
    word20 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word24 = ecx;
    enter(c, entry - 0x24, 0xA6BF60u, 0xA75977u);
    ecx = memory<u32>(esi);
    edx = 3;
    enter(c, entry - 0x14, 0xA69330u, 0xA75986u);
atA75986:
    esi = memory<u32>(esi);
    memory<u32>(esi + 8) += 0xFFFFFFF0u;
    eax = edi;
    edi = word14;
    esi = word10;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A759E0 LoadHeader
void enter_A759E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = ebp;
    ebp = (entry - 4);
    ecx = memory<u32>(edi + 4);
    word20 = ebx;
    word24 = esi;
    ebx = 4;
    word28 = 0xCu;
    edx = entry - 0x1C;
    word10 = 0x61754C1Bu;
    part<u8>(wordC, 0) = u8(0x51u);
    part<u8>(wordC, 1) = u8(0);
    part<u8>(wordC, 2) = u8(1);
    part<u8>(wordC, 3) = u8(u8(ebx));
    part<u8>(word8, 0) = u8(u8(ebx));
    part<u8>(word8, 1) = u8(u8(ebx));
    part<u8>(word8, 2) = u8(8);
    part<u8>(word8, 3) = u8(0);
    enter(c, entry - 0x28, 0xA70360u, 0xA75A1Eu);  // luaZ_read
    if (eax == 0) goto atA75A45;
    eax = memory<u32>(edi + 0xC);
    ecx = memory<u32>(edi);
    word28 = 0xD58BCCu;  // "unexpected end"
    word2C = eax;
    word30 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word34 = ecx;
    enter(c, entry - 0x34, 0xA6BF60u, 0xA75A38u);
    ecx = memory<u32>(edi);
    edx = ebx - 1;
    enter(c, entry - 0x24, 0xA69330u, 0xA75A45u);
atA75A45:
    eax = 0xCu;
    ecx = entry - 0x1C;
    edx = entry - 0x10;
atA75A50:
    esi = memory<u32>(edx);
    if (esi != memory<u32>(ecx)) goto atA75A64;
    eax -= ebx;
    ecx += ebx;
    edx += ebx;
    if (eax >= ebx) goto atA75A50;
    if (eax == 0) goto atA75AC1;
atA75A64:
    esi = memory<u8>(edx);
    ebx = memory<u8>(ecx);
    esi -= ebx;
    if (esi != 0) goto atA75AB3;
    eax -= 1;
    ecx += 1;
    edx += 1;
    if (eax == 0) goto atA75AC1;
    esi = memory<u8>(edx);
    ebx = memory<u8>(ecx);
    esi -= ebx;
    if (esi != 0) goto atA75AB3;
    eax -= 1;
    ecx += 1;
    edx += 1;
    if (eax == 0) goto atA75AC1;
    esi = memory<u8>(edx);
    ebx = memory<u8>(ecx);
    esi -= ebx;
    if (esi != 0) goto atA75AB3;
    eax -= 1;
    ecx += 1;
    edx += 1;
    if (eax == 0) goto atA75AC1;
    esi = memory<u8>(edx);
    edx = memory<u8>(ecx);
    esi -= edx;
    if (esi == 0) goto atA75AC1;
atA75AB3:
    { const u32 result = u32(esi); zero = result == 0; less = s32(result) < 0; }
    eax = 1;
    if (!less && !zero) goto atA75AC3;
    eax |= 0xFFFFFFFFu;
    goto atA75AC3;
atA75AC1:
    eax = 0;
atA75AC3:
    { const u32 result = u32(eax); zero = result == 0; }
    esi = word24;
    ebx = word20;
    if (zero) goto atA75AEE;
    eax = memory<u32>(edi + 0xC);
    ecx = memory<u32>(edi);
    word20 = 0xD58C04u;  // "bad header"
    word24 = eax;
    word28 = 0xD58BB0u;  // "%s: %s in precompiled chunk"
    word2C = ecx;
    enter(c, entry - 0x2C, 0xA6BF60u, 0xA75ADFu);
    ecx = memory<u32>(edi);
    edx = 3;
    enter(c, entry - 0x1C, 0xA69330u, 0xA75AEEu);
atA75AEE:
    ebp = word4;
    c.esp = entry + 4; return;
}

// A75B00 luaU_undump
void enter_A75B00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    word4 = ebp;
    ebp = (entry - 4);
    word18 = esi;
    esi = ecx;
    ecx = arg2;
    setLow(eax, memory<u8>(ecx));
    { const u8 left = u8(eax), right = 0x40u, result = u8(left - right); zero = result == 0; }
    word1C = edi;
    if (zero) goto atA75B24;
    if (u8(eax) == 0x3Du) goto atA75B24;
    if (u8(eax) != 0x1Bu) goto atA75B27;
    word8 = 0xD58C14u;  // "binary string"
    goto atA75B2A;
atA75B24:
    ecx += 1;
atA75B27:
    word8 = ecx;
atA75B2A:
    eax = arg1;
    edi = entry - 0x14;
    word14 = esi;
    word10 = edx;
    wordC = eax;
    enter(c, entry - 0x1C, 0xA759E0u, 0xA75B3Eu);  // LoadHeader
    word20 = 2;
    edx = 0xD58C10u;
    ecx = esi;
    enter(c, entry - 0x20, 0xA6FD10u, 0xA75B4Cu);
    edx = eax;
    ecx = edi;
    enter(c, entry - 0x1C, 0xA757F0u, 0xA75B55u);  // LoadFunction
    edi = word1C;
    esi = word18;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A75BD0 luaK_getlabel
void enter_A75BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 0x18);
    memory<u32>(ecx + 0x1C) = eax;
    c.esp = entry + 4; return;
}

// A75C30 need_value
void enter_A75C30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    { const u32 left = edx, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    word4 = esi;
    word8 = edi;
    if (zero) goto atA75C80;
    ecx = memory<u32>(eax);
    edi = memory<u32>(ecx + 0xC);
atA75C40:
    { const u32 left = edx, right = 1, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    eax = edi + edx * 4;
    if (less) goto atA75C5C;
    esi = memory<u32>(eax - 4);
    ecx = eax - 4;
    esi &= 0x3Fu;
    { const u8 result = u8(memory<u8>(esi + 0xD58DDC) & 0x80u); zero = result == 0; }
    esi = ecx;
    if (!zero) goto atA75C5E;
atA75C5C:
    esi = eax;
atA75C5E:
    ecx = memory<u32>(esi);
    ecx &= 0x3Fu;
    if (u8(ecx) != 0x1Bu) goto atA75C85;
    eax = memory<u32>(eax);
    eax = eax >> 14;
    eax -= 0x1FFFFu;
    if (eax == 0xFFFFFFFFu) goto atA75C80;
    edx = edx + eax + 1;
    if (edx != 0xFFFFFFFFu) goto atA75C40;
atA75C80:
    edi = word8;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA75C85:
    edi = word8;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
}

// A75C90 patchtestreg
void enter_A75C90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    { const u32 left = eax, right = 1, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    edx = memory<u32>(edx);
    edx = memory<u32>(edx + 0xC);
    word4 = esi;
    edx = edx + eax * 4;
    if (less) goto atA75CB0;
    eax = memory<u32>(edx - 4);
    esi = edx - 4;
    eax &= 0x3Fu;
    if ((memory<u8>(eax + 0xD58DDC) & 0x80u) != 0) goto atA75CB2;
atA75CB0:
    esi = edx;
atA75CB2:
    eax = memory<u32>(esi);
    edx = eax;
    edx &= 0x3Fu;
    if (u8(edx) == 0x1Bu) goto atA75CC2;
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA75CC2:
    if (ecx == 0xFFu) goto atA75CE9;
    edx = eax;
    edx = edx >> 23;
    if (ecx == edx) goto atA75CE9;
    ecx = ecx << 6;
    ecx ^= eax;
    ecx &= 0x3FC0u;
    ecx ^= eax;
    memory<u32>(esi) = ecx;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
atA75CE9:
    ecx = eax;
    ecx &= 0xFFB5FFFFu;
    ecx |= 0x340000u;
    eax &= 0x7FC000u;
    ecx = ecx >> 17;
    ecx |= eax;
    memory<u32>(esi) = ecx;
    eax = 1;
    esi = word4;
    c.esp = entry + 4; return;
}

// A75EB0 luaK_checkstack
void enter_A75EB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ebx;
    word8 = esi;
    esi = ecx;
    eax = memory<u32>(esi);
    ebx = memory<u32>(esi + 0x24);
    ecx = memory<u8>(eax + 0x4B);
    ebx += edx;
    if (s32(ebx) <= s32(ecx)) goto atA75EDD;
    if (s32(ebx) < 250) goto atA75ED8;
    ecx = memory<u32>(esi + 0xC);
    edx = 0xD58E20u;  // "function or expression too complex"
    enter(c, entry - 8, 0xA70D00u, 0xA75ED8u);  // luaX_syntaxerror
atA75ED8:
    edx = memory<u32>(esi);
    memory<u8>(edx + 0x4B) = u8(u8(ebx));
atA75EDD:
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A75EE0 luaK_reserveregs
void enter_A75EE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebx;
    word8 = esi;
    esi = ecx;
    eax = memory<u32>(esi);
    ebx = memory<u32>(esi + 0x24);
    ecx = memory<u8>(eax + 0x4B);
    wordC = edi;
    edi = edx;
    ebx += edi;
    if (s32(ebx) <= s32(ecx)) goto atA75F10;
    if (s32(ebx) < 250) goto atA75F0B;
    ecx = memory<u32>(esi + 0xC);
    edx = 0xD58E20u;  // "function or expression too complex"
    enter(c, entry - 0xC, 0xA70D00u, 0xA75F0Bu);  // luaX_syntaxerror
atA75F0B:
    edx = memory<u32>(esi);
    memory<u8>(edx + 0x4B) = u8(u8(ebx));
atA75F10:
    memory<u32>(esi + 0x24) += edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A75F40 freeexp
void enter_A75F40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    if (memory<u32>(eax) != 0xCu) goto atA75F5B;
    eax = memory<u32>(eax + 8);
    if ((eax & 0x100u) != 0) goto atA75F5B;
    edx = memory<u8>(ecx + 0x32);
    if (s32(eax) < s32(edx)) goto atA75F5B;
    memory<u32>(ecx + 0x24) += 0xFFFFFFFFu;
atA75F5B:
    c.esp = entry + 4; return;
}

// A75F60 addk
void enter_A75F60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false, overflow = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ebx;
    word10 = esi;
    esi = arg1;
    ecx = memory<u32>(esi + 0x10);
    edx = memory<u32>(esi + 4);
    word14 = edi;
    word18 = eax;
    word8 = ecx;
    enter(c, entry - 0x18, 0xA6F5D0u, 0xA75F79u);  // luaH_set
    esi = memory<u32>(esi);
    ebx = memory<u32>(esi + 0x28);
    ecx = 3;
    { const u32 left = memory<u32>(eax + 8), right = ecx, result = u32(left - right); zero = result == 0; }
    edi = esi + 0x28;
    if (!zero) goto atA75F9B;
    fpu.push(memory<double>(eax));
    eax = truncated(fpu.pop());  // to a whole number
    edi = word14;
    esi = word10;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA75F9B:
    edx = arg1;
    fpu.push(memory<s32>(edx + 0x28));
    memory<u32>(eax + 8) = ecx;
    memory<double>(eax) = fpu.pop();
    ecx = memory<u32>(edx + 0x28);
    ecx += 1;
    if (s32(ecx) <= s32(memory<u32>(edi))) goto atA75FCE;
    edx = memory<u32>(esi + 8);
    ecx = word8;
    word18 = 0xD58A3Cu;  // "constant table overflow"
    word1C = 0x3FFFFu;
    word20 = 0x10u;
    word24 = edi;
    enter(c, entry - 0x24, 0xA70A60u, 0xA75FC8u);  // luaM_growaux_
    edx = arg1;
    memory<u32>(esi + 8) = eax;
atA75FCE:
    if (s32(ebx) >= s32(memory<u32>(edi))) goto atA75FF5;
    eax = ebx;
    eax = eax << 4;
    goto atA75FE0;
atA75FE0:
    ecx = memory<u32>(esi + 8);
    memory<u32>(eax + ecx + 8) = 0;
    ebx += 1;
    eax += 0x10u;
    if (s32(ebx) < s32(memory<u32>(edi))) goto atA75FE0;
atA75FF5:
    eax = memory<u32>(edx + 0x28);
    ecx = arg2;
    edi = memory<u32>(ecx);
    eax = eax << 4;
    eax += memory<u32>(esi + 8);
    memory<u32>(eax) = edi;
    edi = memory<u32>(ecx + 4);
    memory<u32>(eax + 4) = edi;
    edi = memory<u32>(ecx + 8);
    memory<u32>(eax + 8) = edi;
    eax = 4;
    if (s32(memory<u32>(ecx + 8)) < s32(eax)) goto atA76036;
    ecx = memory<u32>(ecx);
    if ((memory<u8>(ecx + 5) & 3) == 0) goto atA76036;
    if ((memory<u8>(esi + 5) & u8(eax)) == 0) goto atA76036;
    word18 = ecx;
    ecx = word8;
    edx = esi;
    enter(c, entry - 0x18, 0xA6CFD0u, 0xA76033u);  // luaC_barrierf
    edx = arg1;
atA76036:
    eax = memory<u32>(edx + 0x28);
    edi = word14;
    ecx = eax + 1;
    esi = word10;
    memory<u32>(edx + 0x28) = ecx;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A76050 luaK_stringK
void enter_A76050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &wordC = memory<u32>(entry - 0xC), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = (entry - 4);
    eax = entry - 0x14;
    word18 = eax;
    word1C = ecx;
    word14 = edx;
    wordC = 4;
    enter(c, entry - 0x1C, 0xA75F60u, 0xA7606Au);  // addk
    ebp = word4;
    c.esp = entry + 4; return;
}

// A76070 luaK_numberK
void enter_A76070(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &wordC = memory<u32>(entry - 0xC), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = (entry - 4);
    fpu.push(memory<double>(entry + 4));
    eax = entry - 0x14;
    word18 = eax;
    memory<double>(entry - 0x14) = fpu.pop();
    word1C = ecx;
    wordC = 3;
    enter(c, entry - 0x1C, 0xA75F60u, 0xA7608Du);  // addk
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A760F0 luaK_setreturns
void enter_A760F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(edx);
    { const u32 left = eax, right = 0xDu, result = u32(left - right); zero = result == 0; }
    word8 = esi;
    esi = ecx;
    if (!zero) goto atA76121;
    ecx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    edx = memory<u32>(ecx + 0xC);
    ecx = arg1;
    ecx += 1;
    ecx = ecx << 14;
    ecx ^= memory<u32>(edx + eax * 4);
    eax = edx + eax * 4;
    ecx &= 0x7FC000u;
    memory<u32>(eax) ^= ecx;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA76121:
    if (eax != 0xEu) goto atA76193;
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(esi);
    ecx = memory<u32>(ecx + 0xC);
    eax = ecx + eax * 4;
    ecx = arg1;
    wordC = ebx;
    ecx += 1;
    word10 = edi;
    edi = memory<u32>(eax);
    ecx = ecx << 23;
    edi &= 0x7FFFFFu;
    ecx ^= edi;
    memory<u32>(eax) = ecx;
    edx = memory<u32>(edx + 8);
    eax = memory<u32>(esi);
    ecx = memory<u32>(eax + 0xC);
    eax = ecx + edx * 4;
    edx = memory<u32>(esi + 0x24);
    edx = edx << 6;
    edx ^= memory<u32>(eax);
    edx &= 0x3FC0u;
    memory<u32>(eax) ^= edx;
    eax = memory<u32>(esi);
    ebx = memory<u32>(esi + 0x24);
    ecx = memory<u8>(eax + 0x4B);
    ebx += 1;
    if (s32(ebx) <= s32(ecx)) goto atA7618D;
    if (s32(ebx) < 250) goto atA76188;
    ecx = memory<u32>(esi + 0xC);
    edx = 0xD58E20u;  // "function or expression too complex"
    enter(c, entry - 0x10, 0xA70D00u, 0xA76188u);  // luaX_syntaxerror
atA76188:
    edx = memory<u32>(esi);
    memory<u8>(edx + 0x4B) = u8(u8(ebx));
atA7618D:
    memory<u32>(esi + 0x24) += 1;
    edi = word10;
    ebx = wordC;
atA76193:
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A761A0 luaK_setoneret
void enter_A761A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = memory<u32>(edx);
    if (eax != 0xDu) goto atA761C4;
    eax = memory<u32>(edx + 8);
    memory<u32>(edx) = 0xCu;
    ecx = memory<u32>(ecx);
    ecx = memory<u32>(ecx + 0xC);
    eax = memory<u32>(ecx + eax * 4);
    eax = eax >> 6;
    eax &= 0xFFu;
    memory<u32>(edx + 8) = eax;
    c.esp = entry + 4; return;
atA761C4:
    if (eax != 0xEu) goto atA761EA;
    ecx = memory<u32>(ecx);
    ecx = memory<u32>(ecx + 0xC);
    eax = memory<u32>(edx + 8);
    eax = ecx + eax * 4;
    ecx = memory<u32>(eax);
    ecx &= 0x7FFFFFu;
    ecx |= 0x1000000u;
    memory<u32>(eax) = ecx;
    memory<u32>(edx) = 0xBu;
atA761EA:
    c.esp = entry + 4; return;
}

// A76240 constfolding
void enter_A76240(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi;
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    word4 = ebp;
    ebp = (entry - 4);
    if (memory<u32>(esi) != 5) goto atA762C5;
    ecx |= 0xFFFFFFFFu;
    if (memory<u32>(esi + 0x10) != ecx) goto atA762C5;
    if (memory<u32>(esi + 0x14) != ecx) goto atA762C5;
    if (memory<u32>(eax) != 5) goto atA762C5;
    if (memory<u32>(eax + 0x10) != ecx) goto atA762C5;
    if (memory<u32>(eax + 0x14) != ecx) goto atA762C5;
    fpu.push(memory<double>(esi + 8));
    memory<double>(entry - 0x14) = fpu[0];
    fpu.push(memory<double>(eax + 8));
    eax = arg1;
    eax += 0xFFFFFFF4u;
    memory<double>(entry - 0xC) = fpu[0];
    if (eax > 8) goto atA76306;
    switch (eax) {
    case 0: goto atA76289;
    case 1: goto atA762A9;
    case 2: goto atA762AD;
    case 3: goto atA762B1;
    case 4: goto atA762D1;
    case 5: goto atA762F9;
    case 6: goto atA76300;
    case 7: goto atA76306;
    case 8: goto atA762C1;
    default: x32::trap(c, 0xA76282u); return;
    }
atA76289:
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
atA7628B:
    { const double copy = fpu[0]; fpu.push(copy); }
    { const double copy = fpu[1]; fpu.push(copy); }
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto atA762C3;
    memory<double>(esi + 8) = fpu.pop();
    eax = 1;
    ebp = word4;
    c.esp = entry + 8; return;
atA762A9:
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    goto atA7628B;
atA762AD:
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    goto atA7628B;
atA762B1:
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto atA762CD;
atA762C1:
     fpu.drop();
atA762C3:
     fpu.drop();
atA762C5:
    eax = 0;
    ebp = word4;
    c.esp = entry + 8; return;
atA762CD:
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    goto atA7628B;
atA762D1:
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto atA762C1;
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<double>(entry - 0x1C) = fpu.pop();
    enter(c, entry - 0x1C, 0xBF85B0u, 0xA762EEu);  // LIBCRT_unmatched_00bf85b0
    fpu[0] = fpu.mul(fpu[0], memory<double>(entry - 0xC));
    fpu[0] = fpu.sub(memory<double>(entry - 0x14), fpu[0]);
    goto atA7628B;
atA762F9:
    enter(c, entry - 0x14, 0xBFEB10u, 0xA762FEu);  // CRT_PowDispatchCurrentControls
    goto atA7628B;
atA76300:
     fpu.drop();
    fpu[0] = -fpu[0];
    goto atA7628B;
atA76306:
     fpu.drop();
    eax = 1;
     fpu.drop();
    fpu.push(0.0);
    memory<double>(esi + 8) = fpu.pop();
    ebp = word4;
    c.esp = entry + 8; return;
}

// A76340 luaK_fixline
void enter_A76340(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 0x18);
    ecx = memory<u32>(ecx);
    ecx = memory<u32>(ecx + 0x14);
    memory<u32>(ecx + eax * 4 - 4) = edx;
    c.esp = entry + 4; return;
}

// A763F0 luaK_codeABC
void enter_A763F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(ecx + 0xC);
    eax = memory<u32>(eax + 8);
    word8 = esi;
    wordC = eax;
    eax = arg2;
    eax = eax << 9;
    eax |= arg3;
    esi = ecx;
    eax = eax << 8;
    eax |= arg1;
    eax = eax << 6;
    eax |= edx;
    word10 = eax;
    enter(c, entry - 0x10, 0xA76350u, 0xA76417u);
    esi = word8;
    ebp = word4;
    c.esp = entry + 0x10; return;
}

// A76420 luaK_codeABx
void enter_A76420(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(ecx + 0xC);
    eax = memory<u32>(eax + 8);
    word8 = esi;
    wordC = eax;
    eax = arg2;
    eax = eax << 8;
    eax |= arg1;
    esi = ecx;
    eax = eax << 6;
    eax |= edx;
    word10 = eax;
    enter(c, entry - 0x10, 0xA76350u, 0xA76441u);
    esi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A76450 luaK_setlist
void enter_A76450(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ebx;
    wordC = esi;
    esi = ecx;
    ecx = arg1;
    ecx += 0xFFFFFFFFu;
    word10 = edi;
    edi = edx;
    eax = 0x51EB851Fu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    ecx = arg2;
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    ebx = edx + eax + 1;
    eax = ecx;
    eax -= 0xFFFFFFFFu;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= ecx;
    { const u32 left = ebx, right = 0x1FFu, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(ecx + 8);
    word14 = edx;
    if (!less && !zero) goto atA764B3;
    eax = eax << 9;
    eax |= ebx;
    eax = eax << 8;
    eax |= edi;
    eax = eax << 6;
    eax |= 0x22u;
    word18 = eax;
    enter(c, entry - 0x18, 0xA76350u, 0xA764A6u);
    edi += 1;
    memory<u32>(esi + 0x24) = edi;
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA764B3:
    eax = eax << 17;
    eax |= edi;
    eax = eax << 6;
    eax |= 0x22u;
    word18 = eax;
    enter(c, entry - 0x18, 0xA76350u, 0xA764C4u);
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(eax + 8);
    word14 = ecx;
    word18 = ebx;
    enter(c, entry - 0x18, 0xA76350u, 0xA764D1u);
    edi += 1;
    memory<u32>(esi + 0x24) = edi;
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A764E0 luaK_nil
void enter_A764E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(ecx + 0x18);
    { const u32 left = eax, right = memory<u32>(ecx + 0x1C), result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word8 = ebx;
    wordC = esi;
    word10 = edi;
    esi = edx;
    if (less || zero) goto atA76546;
    if (eax == 0) goto atA76567;
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0xC);
    edi = edx + eax * 4 - 4;
    eax = memory<u32>(edi);
    edx = eax;
    edx &= 0x3Fu;
    if (u8(edx) != 3) goto atA76546;
    ebx = eax;
    ebx = ebx >> 6;
    edx = eax;
    ebx &= 0xFFu;
    edx = edx >> 23;
    if (s32(ebx) > s32(esi)) goto atA76546;
    ebx = edx + 1;
    if (s32(esi) > s32(ebx)) goto atA76546;
    ecx = arg1;
    ebx = esi + ecx - 1;
    if (s32(ebx) <= s32(edx)) goto atA76567;
    ecx = esi + ecx - 1;
    ecx = ecx << 23;
    eax &= 0x7FFFFFu;
    ecx |= eax;
    memory<u32>(edi) = ecx;
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA76546:
    edx = memory<u32>(ecx + 0xC);
    eax = memory<u32>(edx + 8);
    edx = arg1;
    word14 = eax;
    eax = esi + edx - 1;
    eax = eax << 17;
    eax |= esi;
    eax = eax << 6;
    eax |= 3;
    word18 = eax;
    esi = ecx;
    enter(c, entry - 0x18, 0xA76350u, 0xA76567u);
atA76567:
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A765B0 luaK_ret
void enter_A765B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    eax = memory<u32>(ecx + 0xC);
    eax = memory<u32>(eax + 8);
    word8 = esi;
    wordC = eax;
    eax = arg1;
    eax += 1;
    eax = eax << 23;
    edx = edx << 6;
    eax |= edx;
    eax |= 0x1Eu;
    word10 = eax;
    esi = ecx;
    enter(c, entry - 0x10, 0xA76350u, 0xA765D4u);
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A76640 luaK_patchtohere
void enter_A76640(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ecx + 0x18);
    word4 = edx;
    edx = ecx + 0x20;
    memory<u32>(ecx + 0x1C) = eax;
    enter(c, entry - 4, 0xA75E60u, 0xA7664Fu);
    c.esp = entry + 4; return;
}

// A76770 discharge2reg
void enter_A76770(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    edx = ebx;
    ecx = esi;
    enter(c, entry, 0xA76650u, 0xA76779u);
    eax = memory<u32>(ebx);
    ecx = eax - 1;
    if (ecx > 0xBu) goto atA7684A;
    switch (ecx) {
    case 0: goto atA7678E;
    case 1: case 2: goto atA767A3;
    case 3: goto atA767C5;
    case 4: goto atA767E0;
    case 5: case 6: case 7: case 8: case 9: goto atA7684A;
    case 10: goto atA76808;
    case 11: goto atA7682D;
    default: x32::trap(c, 0xA76787u); return;
    }
atA7678E:
    word4 = 1;
    edx = edi;
    ecx = esi;
    enter(c, entry - 4, 0xA764E0u, 0xA76799u);  // luaK_nil
    memory<u32>(ebx + 8) = edi;
    memory<u32>(ebx) = 0xCu;
    c.esp = entry + 4; return;
atA767A3:
    ecx = 0;
    setLow(ecx, (eax == 2) ? 1 : 0);
    word4 = 0;
    edx = 2;
    word8 = ecx;
    wordC = edi;
    ecx = esi;
    enter(c, entry - 0xC, 0xA763F0u, 0xA767BBu);  // luaK_codeABC
    memory<u32>(ebx + 8) = edi;
    memory<u32>(ebx) = 0xCu;
    c.esp = entry + 4; return;
atA767C5:
    edx = memory<u32>(ebx + 8);
    word4 = edx;
    word8 = edi;
    edx = 1;
    ecx = esi;
    enter(c, entry - 8, 0xA76420u, 0xA767D6u);  // luaK_codeABx
    memory<u32>(ebx + 8) = edi;
    memory<u32>(ebx) = 0xCu;
    c.esp = entry + 4; return;
atA767E0:
    fpu.push(memory<double>(ebx + 8));
    ecx = esi;
    memory<double>(entry - 8) = fpu.pop();
    enter(c, entry - 8, 0xA76070u, 0xA767F0u);  // luaK_numberK
    word4 = eax;
    word8 = edi;
    edx = 1;
    ecx = esi;
    enter(c, entry - 8, 0xA76420u, 0xA767FEu);  // luaK_codeABx
    memory<u32>(ebx + 8) = edi;
    memory<u32>(ebx) = 0xCu;
    c.esp = entry + 4; return;
atA76808:
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx + 0xC);
    eax = memory<u32>(ebx + 8);
    ecx = edi;
    ecx = ecx << 6;
    ecx ^= memory<u32>(edx + eax * 4);
    eax = edx + eax * 4;
    ecx &= 0x3FC0u;
    memory<u32>(eax) ^= ecx;
    memory<u32>(ebx + 8) = edi;
    memory<u32>(ebx) = 0xCu;
    c.esp = entry + 4; return;
atA7682D:
    eax = memory<u32>(ebx + 8);
    if (edi == eax) goto atA76841;
    word4 = 0;
    word8 = eax;
    edx = 0;
    wordC = edi;
    ecx = esi;
    enter(c, entry - 0xC, 0xA763F0u, 0xA76841u);  // luaK_codeABC
atA76841:
    memory<u32>(ebx + 8) = edi;
    memory<u32>(ebx) = 0xCu;
atA7684A:
    c.esp = entry + 4; return;
}

// A768E0 exp2reg
void enter_A768E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ebp;
    ebp = (entry - 4);
    word14 = ebx;
    word18 = esi;
    word1C = edi;
    edi = arg1;
    ebx = eax;
    esi = ecx;
    enter(c, entry - 0x1C, 0xA76770u, 0xA768F5u);  // discharge2reg
    if (memory<u32>(ebx) != 0xAu) goto atA76908;
    eax = memory<u32>(ebx + 8);
    word20 = eax;
    edx = ebx + 0x10;
    ecx = esi;
    enter(c, entry - 0x20, 0xA75E60u, 0xA76908u);
atA76908:
    edx = memory<u32>(ebx + 0x10);
    edi = memory<u32>(ebx + 0x14);
    if (edx == edi) goto atA769CD;
    eax |= 0xFFFFFFFFu;
    wordC = eax;
    word10 = eax;
    eax = esi;
    enter(c, entry - 0x1C, 0xA75C30u, 0xA76926u);  // need_value
    if (eax != 0) goto atA76937;
    edx = edi;
    eax = esi;
    enter(c, entry - 0x1C, 0xA75C30u, 0xA76933u);  // need_value
    if (eax == 0) goto atA769A3;
atA76937:
    if (memory<u32>(ebx) != 0xAu) goto atA76945;
    word8 = 0xFFFFFFFFu;
    goto atA7694F;
atA76945:
    ecx = esi;
    enter(c, entry - 0x1C, 0xA76570u, 0xA7694Cu);
    word8 = eax;
atA7694F:
    ecx = memory<u32>(esi + 0x18);
    edi = arg1;
    edx = memory<u32>(esi + 0xC);
    memory<u32>(esi + 0x1C) = ecx;
    eax = memory<u32>(edx + 8);
    edi = edi << 6;
    ecx = edi;
    word20 = eax;
    ecx |= 0x4002u;
    word24 = ecx;
    enter(c, entry - 0x24, 0xA76350u, 0xA76970u);
    edx = memory<u32>(esi + 0x18);
    wordC = eax;
    eax = memory<u32>(esi + 0xC);
    memory<u32>(esi + 0x1C) = edx;
    ecx = memory<u32>(eax + 8);
    word20 = ecx;
    edi |= 0x800002u;
    word24 = edi;
    enter(c, entry - 0x24, 0xA76350u, 0xA7698Cu);
    edx = memory<u32>(esi + 0x18);
    word10 = eax;
    eax = word8;
    memory<u32>(esi + 0x1C) = edx;
    word20 = eax;
    edx = esi + 0x20;
    ecx = esi;
    enter(c, entry - 0x20, 0xA75E60u, 0xA769A3u);
atA769A3:
    ecx = wordC;
    edx = arg1;
    edi = memory<u32>(esi + 0x18);
    word20 = ecx;
    word24 = edx;
    word28 = edi;
    memory<u32>(esi + 0x1C) = edi;
    eax = memory<u32>(ebx + 0x14);
    word2C = esi;
    enter(c, entry - 0x2C, 0xA75D90u, 0xA769BBu);
    eax = word10;
    ecx = arg1;
    word20 = eax;
    eax = memory<u32>(ebx + 0x10);
    word24 = ecx;
    word28 = edi;
    word2C = esi;
    enter(c, entry - 0x2C, 0xA75D90u, 0xA769CDu);
atA769CD:
    edx = arg1;
    edi = word1C;
    eax |= 0xFFFFFFFFu;
    esi = word18;
    memory<u32>(ebx + 0x10) = eax;
    memory<u32>(ebx + 0x14) = eax;
    memory<u32>(ebx + 8) = edx;
    memory<u32>(ebx) = 0xCu;
    ebx = word14;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A769F0 luaK_exp2nextreg
void enter_A769F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    edi = edx;
    esi = ecx;
    enter(c, entry - 0xC, 0xA76650u, 0xA769FCu);
    if (memory<u32>(edi) != 0xCu) goto atA76A17;
    eax = memory<u32>(edi + 8);
    if ((eax & 0x100u) != 0) goto atA76A17;
    ecx = memory<u8>(esi + 0x32);
    if (s32(eax) < s32(ecx)) goto atA76A17;
    memory<u32>(esi + 0x24) += 0xFFFFFFFFu;
atA76A17:
    edx = memory<u32>(esi);
    ebx = memory<u32>(esi + 0x24);
    eax = memory<u8>(edx + 0x4B);
    ebx += 1;
    if (s32(ebx) <= s32(eax)) goto atA76A41;
    if (s32(ebx) < 250) goto atA76A3C;
    ecx = memory<u32>(esi + 0xC);
    edx = 0xD58E20u;  // "function or expression too complex"
    enter(c, entry - 0xC, 0xA70D00u, 0xA76A3Cu);  // luaX_syntaxerror
atA76A3C:
    ecx = memory<u32>(esi);
    memory<u8>(ecx + 0x4B) = u8(u8(ebx));
atA76A41:
    memory<u32>(esi + 0x24) += 1;
    eax = memory<u32>(esi + 0x24);
    eax += 0xFFFFFFFFu;
    word10 = eax;
    eax = edi;
    ecx = esi;
    enter(c, entry - 0x10, 0xA768E0u, 0xA76A55u);  // exp2reg
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

// A76AB0 luaK_exp2val
void enter_A76AB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    goto atA76AB0;
atA761A0:
    eax = memory<u32>(edx);
    if (eax != 0xDu) goto atA761C4;
    eax = memory<u32>(edx + 8);
    memory<u32>(edx) = 0xCu;
    ecx = memory<u32>(ecx);
    ecx = memory<u32>(ecx + 0xC);
    eax = memory<u32>(ecx + eax * 4);
    eax = eax >> 6;
    eax &= 0xFFu;
    memory<u32>(edx + 8) = eax;
    c.esp = entry + 4; return;
atA761C4:
    if (eax != 0xEu) goto atA761EA;
    ecx = memory<u32>(ecx);
    ecx = memory<u32>(ecx + 0xC);
    eax = memory<u32>(edx + 8);
    eax = ecx + eax * 4;
    ecx = memory<u32>(eax);
    ecx &= 0x7FFFFFu;
    ecx |= 0x1000000u;
    memory<u32>(eax) = ecx;
    memory<u32>(edx) = 0xBu;
atA761EA:
    c.esp = entry + 4; return;
atA76650:
    word4 = esi;
    word8 = edi;
    edi = edx;
    eax = memory<u32>(edi);
    eax += 0xFFFFFFFAu;
    { const u32 left = eax, right = 8, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = ecx;
    if (!carry && !zero) goto atA7668F;
    switch (eax) {
    case 0: goto atA76667;
    case 1: goto atA76670;
    case 2: goto atA76692;
    case 3: goto atA766B4;
    case 4: case 5: case 6: goto atA7668F;
    case 7: case 8: goto atA7670B;
    default: x32::trap(c, 0xA76660u); return;
    }
atA76667:
    memory<u32>(edi) = 0xCu;
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA76670:
    eax = memory<u32>(edi + 8);
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(ecx + 8);
    eax = eax << 23;
    wordC = edx;
    eax |= 4;
    word10 = eax;
    enter(c, entry - 0x10, 0xA76350u, 0xA76686u);
    memory<u32>(edi) = 0xBu;
    memory<u32>(edi + 8) = eax;
atA7668F:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA76692:
    eax = memory<u32>(edi + 8);
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(ecx + 8);
    eax = eax << 14;
    wordC = edx;
    eax |= 5;
    word10 = eax;
    enter(c, entry - 0x10, 0xA76350u, 0xA766A8u);
    memory<u32>(edi) = 0xBu;
    memory<u32>(edi + 8) = eax;
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA766B4:
    eax = memory<u32>(edi + 0xC);
    ecx |= 0xFFFFFFFFu;
    if ((eax & 0x100u) != 0) goto atA766CC;
    edx = memory<u8>(esi + 0x32);
    if (s32(eax) < s32(edx)) goto atA766CC;
    memory<u32>(esi + 0x24) += ecx;
atA766CC:
    eax = memory<u32>(edi + 8);
    if ((eax & 0x100u) != 0) goto atA766E1;
    edx = memory<u8>(esi + 0x32);
    if (s32(eax) < s32(edx)) goto atA766E1;
    memory<u32>(esi + 0x24) += ecx;
atA766E1:
    eax = memory<u32>(edi + 8);
    ecx = memory<u32>(edi + 0xC);
    edx = memory<u32>(esi + 0xC);
    edx = memory<u32>(edx + 8);
    eax = eax << 9;
    eax |= ecx;
    eax = eax << 14;
    wordC = edx;
    eax |= 6;
    word10 = eax;
    enter(c, entry - 0x10, 0xA76350u, 0xA766FFu);
    memory<u32>(edi) = 0xBu;
    memory<u32>(edi + 8) = eax;
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA7670B:
    edi = word8;
    esi = word4;
    goto atA761A0;
atA769F0:
    word4 = ebx;
    word8 = esi;
    wordC = edi;
    edi = edx;
    esi = ecx;
    enter(c, entry - 0xC, 0xA76650u, 0xA769FCu);
    if (memory<u32>(edi) != 0xCu) goto atA76A17;
    eax = memory<u32>(edi + 8);
    if ((eax & 0x100u) != 0) goto atA76A17;
    ecx = memory<u8>(esi + 0x32);
    if (s32(eax) < s32(ecx)) goto atA76A17;
    memory<u32>(esi + 0x24) += 0xFFFFFFFFu;
atA76A17:
    edx = memory<u32>(esi);
    ebx = memory<u32>(esi + 0x24);
    eax = memory<u8>(edx + 0x4B);
    ebx += 1;
    if (s32(ebx) <= s32(eax)) goto atA76A41;
    if (s32(ebx) < 250) goto atA76A3C;
    ecx = memory<u32>(esi + 0xC);
    edx = 0xD58E20u;  // "function or expression too complex"
    enter(c, entry - 0xC, 0xA70D00u, 0xA76A3Cu);  // luaX_syntaxerror
atA76A3C:
    ecx = memory<u32>(esi);
    memory<u8>(ecx + 0x4B) = u8(u8(ebx));
atA76A41:
    memory<u32>(esi + 0x24) += 1;
    eax = memory<u32>(esi + 0x24);
    eax += 0xFFFFFFFFu;
    word10 = eax;
    eax = edi;
    ecx = esi;
    enter(c, entry - 0x10, 0xA768E0u, 0xA76A55u);  // exp2reg
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
atA76AB0:
    word4 = esi;
    esi = edx;
    eax = memory<u32>(esi + 0x10);
    { const u32 left = eax, right = memory<u32>(esi + 0x14), result = u32(left - right); zero = result == 0; }
    word8 = edi;
    edi = ecx;
    if (zero) goto atA76AF3;
    enter(c, entry - 8, 0xA76650u, 0xA76AC3u);
    if (memory<u32>(esi) != 0xCu) goto atA76AE8;
    ecx = memory<u32>(esi + 0x10);
    if (ecx == memory<u32>(esi + 0x14)) goto atA76AE5;
    edx = memory<u8>(edi + 0x32);
    eax = memory<u32>(esi + 8);
    if (s32(eax) < s32(edx)) goto atA76AE8;
    wordC = eax;
    eax = esi;
    ecx = edi;
    enter(c, entry - 0xC, 0xA768E0u, 0xA76AE5u);  // exp2reg
atA76AE5:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA76AE8:
    ecx = edi;
    edi = word8;
    edx = esi;
    esi = word4;
    goto atA769F0;
atA76AF3:
    edi = word8;
    esi = word4;
    goto atA76650;
}

// A76B00 luaK_exp2RK
void enter_A76B00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &wordC = memory<u32>(entry - 0xC), &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = ebp;
    ebp = (entry - 4);
    word28 = esi;
    esi = edx;
    eax = memory<u32>(esi + 0x10);
    { const u32 left = eax, right = memory<u32>(esi + 0x14), result = u32(left - right); zero = result == 0; }
    word2C = edi;
    edi = ecx;
    if (zero) goto atA76B48;
    enter(c, entry - 0x2C, 0xA76650u, 0xA76B19u);
    if (memory<u32>(esi) != 0xCu) goto atA76B3D;
    ecx = memory<u32>(esi + 0x10);
    if (ecx == memory<u32>(esi + 0x14)) goto atA76B4D;
    edx = memory<u8>(edi + 0x32);
    eax = memory<u32>(esi + 8);
    if (s32(eax) < s32(edx)) goto atA76B3D;
    word30 = eax;
    eax = esi;
    ecx = edi;
    enter(c, entry - 0x30, 0xA768E0u, 0xA76B3Bu);  // exp2reg
    goto atA76B4D;
atA76B3D:
    edx = esi;
    ecx = edi;
    enter(c, entry - 0x2C, 0xA769F0u, 0xA76B46u);  // luaK_exp2nextreg
    goto atA76B4D;
atA76B48:
    enter(c, entry - 0x2C, 0xA76650u, 0xA76B4Du);
atA76B4D:
    eax = memory<u32>(esi);
    ecx = eax - 1;
    if (ecx > 4) goto atA76BF4;
    switch (ecx) {
    case 0: case 1: case 2: case 4: goto atA76B62;
    case 3: goto atA76BEA;
    default: x32::trap(c, 0xA76B5Bu); return;
    }
atA76B62:
    if (s32(memory<u32>(edi + 0x28)) > 255) goto atA76BF4;
    if (eax != 1) goto atA76B8E;
    eax = memory<u32>(edi + 4);
    ecx = entry - 0x24;
    word1C = 0;
    word14 = eax;
    wordC = 5;
    word30 = ecx;
    goto atA76BCD;
atA76B8E:
    if (eax != 5) goto atA76BB7;
    fpu.push(memory<double>(esi + 8));
    ecx = edi;
    memory<double>(entry - 0x34) = fpu.pop();
    enter(c, entry - 0x34, 0xA76070u, 0xA76BA3u);  // luaK_numberK
    memory<u32>(esi + 8) = eax;
    edi = word2C;
    memory<u32>(esi) = 4;
    eax |= 0x100u;
    esi = word28;
    ebp = word4;
    c.esp = entry + 4; return;
atA76BB7:
    edx = 0;
    setLow(edx, (eax == 2) ? 1 : 0);
    eax = entry - 0x14;
    wordC = 1;
    word30 = eax;
    word14 = edx;
atA76BCD:
    word34 = edi;
    eax = entry - 0x14;
    enter(c, entry - 0x34, 0xA75F60u, 0xA76BD6u);  // addk
    memory<u32>(esi + 8) = eax;
    memory<u32>(esi) = 4;
atA76BDF:
    edi = word2C;
    eax |= 0x100u;
    esi = word28;
    ebp = word4;
    c.esp = entry + 4; return;
atA76BEA:
    eax = memory<u32>(esi + 8);
    if (s32(eax) <= 255) goto atA76BDF;
atA76BF4:
    edx = esi;
    ecx = edi;
    enter(c, entry - 0x2C, 0xA76650u, 0xA76BFDu);
    if (memory<u32>(esi) != 0xCu) goto atA76C28;
    ecx = memory<u32>(esi + 0x10);
    { const u32 left = ecx, right = memory<u32>(esi + 0x14), result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 8);
    if (zero) goto atA76C34;
    edx = memory<u8>(edi + 0x32);
    if (s32(eax) < s32(edx)) goto atA76C28;
    word30 = eax;
    eax = esi;
    ecx = edi;
    enter(c, entry - 0x30, 0xA768E0u, 0xA76C1Fu);  // exp2reg
    eax = memory<u32>(esi + 8);
    edi = word2C;
    esi = word28;
    ebp = word4;
    c.esp = entry + 4; return;
atA76C28:
    edx = esi;
    ecx = edi;
    enter(c, entry - 0x2C, 0xA769F0u, 0xA76C31u);  // luaK_exp2nextreg
    eax = memory<u32>(esi + 8);
atA76C34:
    edi = word2C;
    esi = word28;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A76C50 luaK_storevar
void enter_A76C50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ebx;
    ebx = arg1;
    wordC = esi;
    word10 = edi;
    edi = edx;
    eax = memory<u32>(edi);
    eax += 0xFFFFFFFAu;
    { const u32 left = eax, right = 3, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = ecx;
    if (!carry && !zero) goto atA76D06;
    switch (eax) {
    case 0: goto atA76C72;
    case 1: goto atA76CA2;
    case 2: goto atA76CBF;
    case 3: goto atA76CDE;
    default: x32::trap(c, 0xA76C6Bu); return;
    }
atA76C72:
    eax = ebx;
    if (memory<u32>(eax) != 0xCu) goto atA76C90;
    ecx = memory<u32>(eax + 8);
    if ((ecx & 0x100u) != 0) goto atA76C90;
    edx = memory<u8>(esi + 0x32);
    if (s32(ecx) < s32(edx)) goto atA76C90;
    memory<u32>(esi + 0x24) += 0xFFFFFFFFu;
atA76C90:
    ecx = memory<u32>(edi + 8);
    word14 = ecx;
    ecx = esi;
    enter(c, entry - 0x14, 0xA768E0u, 0xA76C9Bu);  // exp2reg
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA76CA2:
    edx = ebx;
    enter(c, entry - 0x10, 0xA76A60u, 0xA76CA9u);
    edx = memory<u32>(esi + 0xC);
    ecx = memory<u32>(edx + 8);
    edx = memory<u32>(edi + 8);
    edx = edx << 17;
    edx |= eax;
    edx = edx << 6;
    edx |= 8;
    goto atA76CFF;
atA76CBF:
    edx = ebx;
    enter(c, entry - 0x10, 0xA76A60u, 0xA76CC6u);
    ecx = memory<u32>(esi + 0xC);
    edx = memory<u32>(ecx + 8);
    ecx = memory<u32>(edi + 8);
    ecx = ecx << 8;
    ecx |= eax;
    ecx = ecx << 6;
    word14 = edx;
    ecx |= 7;
    word18 = ecx;
    goto atA76D01;
atA76CDE:
    edx = ebx;
    enter(c, entry - 0x10, 0xA76B00u, 0xA76CE5u);  // luaK_exp2RK
    edx = memory<u32>(esi + 0xC);
    ecx = memory<u32>(edx + 8);
    edx = memory<u32>(edi + 0xC);
    edx = edx << 9;
    edx |= eax;
    edx = edx << 8;
    edx |= memory<u32>(edi + 8);
    edx = edx << 6;
    edx |= 9;
atA76CFF:
    word14 = ecx;
    word18 = edx;
atA76D01:
    enter(c, entry - 0x18, 0xA76350u, 0xA76D06u);
atA76D06:
    if (memory<u32>(ebx) != 0xCu) goto atA76D22;
    ebx = memory<u32>(ebx + 8);
    if ((ebx & 0x100u) != 0) goto atA76D22;
    eax = memory<u8>(esi + 0x32);
    if (s32(ebx) < s32(eax)) goto atA76D22;
    memory<u32>(esi + 0x24) += 0xFFFFFFFFu;
atA76D22:
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A76D40 luaK_self
void enter_A76D40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ebx;
    wordC = esi;
    word10 = edi;
    edi = edx;
    esi = ecx;
    enter(c, entry - 0x10, 0xA76650u, 0xA76D4Fu);
    if (memory<u32>(edi) != 0xCu) goto atA76D73;
    eax = memory<u32>(edi + 0x10);
    if (eax == memory<u32>(edi + 0x14)) goto atA76D7C;
    ecx = memory<u8>(esi + 0x32);
    eax = memory<u32>(edi + 8);
    if (s32(eax) < s32(ecx)) goto atA76D73;
    word14 = eax;
    eax = edi;
    ecx = esi;
    enter(c, entry - 0x14, 0xA768E0u, 0xA76D71u);  // exp2reg
    goto atA76D7C;
atA76D73:
    edx = edi;
    ecx = esi;
    enter(c, entry - 0x10, 0xA769F0u, 0xA76D7Cu);  // luaK_exp2nextreg
atA76D7C:
    if (memory<u32>(edi) != 0xCu) goto atA76D97;
    eax = memory<u32>(edi + 8);
    if ((eax & 0x100u) != 0) goto atA76D97;
    edx = memory<u8>(esi + 0x32);
    if (s32(eax) < s32(edx)) goto atA76D97;
    memory<u32>(esi + 0x24) += 0xFFFFFFFFu;
atA76D97:
    ecx = memory<u32>(esi);
    ebx = memory<u32>(esi + 0x24);
    edx = memory<u8>(ecx + 0x4B);
    eax = ebx + 2;
    if (s32(eax) <= s32(edx)) goto atA76DC3;
    if (s32(eax) < 250) goto atA76DBB;
    ecx = memory<u32>(esi + 0xC);
    edx = 0xD58E20u;  // "function or expression too complex"
    enter(c, entry - 0x10, 0xA70D00u, 0xA76DBBu);  // luaX_syntaxerror
atA76DBB:
    ecx = memory<u32>(esi);
    eax = ebx + 2;
    memory<u8>(ecx + 0x4B) = u8(u8(eax));
atA76DC3:
    edx = arg1;
    memory<u32>(esi + 0x24) += 2;
    ecx = esi;
    enter(c, entry - 0x10, 0xA76B00u, 0xA76DD1u);  // luaK_exp2RK
    edx = memory<u32>(esi + 0xC);
    ecx = memory<u32>(edx + 8);
    edx = memory<u32>(edi + 8);
    edx = edx << 9;
    edx |= eax;
    edx = edx << 8;
    edx |= ebx;
    edx = edx << 6;
    word14 = ecx;
    edx |= 0xBu;
    word18 = edx;
    enter(c, entry - 0x18, 0xA76350u, 0xA76DF1u);
    eax = arg1;
    if (memory<u32>(eax) != 0xCu) goto atA76E0F;
    eax = memory<u32>(eax + 8);
    if ((eax & 0x100u) != 0) goto atA76E0F;
    ecx = memory<u8>(esi + 0x32);
    if (s32(eax) < s32(ecx)) goto atA76E0F;
    memory<u32>(esi + 0x24) += 0xFFFFFFFFu;
atA76E0F:
    memory<u32>(edi + 8) = ebx;
    memory<u32>(edi) = 0xCu;
    edi = word10;
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A771B0 luaK_indexed
void enter_A771B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &edx = c.edx, &ebp = c.ebp, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = esi;
    esi = edx;
    edx = arg1;
    enter(c, entry - 8, 0xA76B00u, 0xA771BEu);  // luaK_exp2RK
    memory<u32>(esi + 0xC) = eax;
    memory<u32>(esi) = 9;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A77290 codecomp
void enter_A77290(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = edi;
    edx = ebx;
    ecx = esi;
    edi = eax;
    enter(c, entry - 0xC, 0xA76B00u, 0xA772A0u);  // luaK_exp2RK
    edx = edi;
    ecx = esi;
    word8 = eax;
    enter(c, entry - 0xC, 0xA76B00u, 0xA772ACu);  // luaK_exp2RK
    edx |= 0xFFFFFFFFu;
    if (memory<u32>(edi) != 0xCu) goto atA772CA;
    edi = memory<u32>(edi + 8);
    if ((edi & 0x100u) != 0) goto atA772CA;
    ecx = memory<u8>(esi + 0x32);
    if (s32(edi) < s32(ecx)) goto atA772CA;
    memory<u32>(esi + 0x24) += edx;
atA772CA:
    if (memory<u32>(ebx) != 0xCu) goto atA772E5;
    ecx = memory<u32>(ebx + 8);
    if ((ecx & 0x100u) != 0) goto atA772E5;
    edi = memory<u8>(esi + 0x32);
    if (s32(ecx) < s32(edi)) goto atA772E5;
    memory<u32>(esi + 0x24) += edx;
atA772E5:
    { const u32 left = arg2, right = 0, result = u32(left - right); zero = result == 0; }
    edi = wordC;
    if (!zero) goto atA77301;
    if (arg1 == 0x17u) goto atA77301;
    ecx = word8;
    word8 = eax;
    eax = ecx;
    arg2 = 1;
atA77301:
    edx = arg2;
    wordC = eax;
    eax = arg1;
    word10 = edx;
    word14 = eax;
    eax = word8;
    ecx = esi;
    enter(c, entry - 0x14, 0xA765E0u, 0xA77314u);
    memory<u32>(ebx + 8) = eax;
    memory<u32>(ebx) = 0xAu;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// A773C0 luaK_infix
void enter_A773C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = ebp;
    ebp = (entry - 4);
    edx -= 6;
    if (edx == 0) goto atA7740C;
    edx -= 7;
    if (edx == 0) goto atA77400;
    edx -= 1;
    if (edx == 0) goto atA773F0;
    edx = arg1;
    if (memory<u32>(edx) != 5) goto atA773E7;
    eax |= 0xFFFFFFFFu;
    if (memory<u32>(edx + 0x10) != eax) goto atA773E7;
    if (memory<u32>(edx + 0x14) == eax) goto atA77414;
atA773E7:
    enter(c, entry - 4, 0xA76B00u, 0xA773ECu);  // luaK_exp2RK
    ebp = word4;
    c.esp = entry + 8; return;
atA773F0:
    word8 = edi;
    edi = arg1;
    eax = ecx;
    enter(c, entry - 8, 0xA76FC0u, 0xA773FBu);
    edi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA77400:
    edx = arg1;
    enter(c, entry - 4, 0xA76E90u, 0xA77408u);
    ebp = word4;
    c.esp = entry + 8; return;
atA7740C:
    edx = arg1;
    enter(c, entry - 4, 0xA769F0u, 0xA77414u);  // luaK_exp2nextreg
atA77414:
    ebp = word4;
    c.esp = entry + 8; return;
}

// A77420 luaK_posfix
void enter_A77420(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebp;
    ebp = (entry - 4);
    { const u32 left = edx, right = 0xEu, result = u32(left - right); carry = left < right; zero = result == 0; }
    word8 = edi;
    edi = ecx;
    if (!carry && !zero) goto atA7762E;
    wordC = ebx;
    word10 = esi;
    switch (edx) {
    case 0: goto atA77539;
    case 1: goto atA7754E;
    case 2: goto atA77563;
    case 3: goto atA77578;
    case 4: goto atA7758D;
    case 5: goto atA775A2;
    case 6: goto atA774C0;
    case 7: goto atA775CF;
    case 8: goto atA775B7;
    case 9: goto atA775E7;
    case 10: goto atA775FF;
    case 11: goto atA77603;
    case 12: goto atA7761B;
    case 13: goto atA77438;
    case 14: goto atA7747C;
    default: x32::trap(c, 0xA77431u); return;
    }
atA77438:
    esi = arg2;
    edx = esi;
    enter(c, entry - 0x10, 0xA76650u, 0xA77442u);
    ebx = arg1;
    eax = memory<u32>(ebx + 0x14);
    word14 = eax;
    edx = esi + 0x14;
    ecx = edi;
    enter(c, entry - 0x14, 0xA75E60u, 0xA77453u);
    ecx = memory<u32>(esi);
    memory<u32>(ebx) = ecx;
    edx = memory<u32>(esi + 4);
    memory<u32>(ebx + 4) = edx;
    eax = memory<u32>(esi + 8);
    memory<u32>(ebx + 8) = eax;
    ecx = memory<u32>(esi + 0xC);
    memory<u32>(ebx + 0xC) = ecx;
    edx = memory<u32>(esi + 0x10);
    memory<u32>(ebx + 0x10) = edx;
    eax = memory<u32>(esi + 0x14);
    esi = word10;
    memory<u32>(ebx + 0x14) = eax;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA7747C:
    esi = arg2;
    edx = esi;
    enter(c, entry - 0x10, 0xA76650u, 0xA77486u);
    ebx = arg1;
    ecx = memory<u32>(ebx + 0x10);
    word14 = ecx;
    edx = esi + 0x10;
    ecx = edi;
    enter(c, entry - 0x14, 0xA75E60u, 0xA77497u);
    edx = memory<u32>(esi);
    memory<u32>(ebx) = edx;
    eax = memory<u32>(esi + 4);
    memory<u32>(ebx + 4) = eax;
    ecx = memory<u32>(esi + 8);
    memory<u32>(ebx + 8) = ecx;
    edx = memory<u32>(esi + 0xC);
    memory<u32>(ebx + 0xC) = edx;
    eax = memory<u32>(esi + 0x10);
    memory<u32>(ebx + 0x10) = eax;
    ecx = memory<u32>(esi + 0x14);
    esi = word10;
    memory<u32>(ebx + 0x14) = ecx;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA774C0:
    esi = arg2;
    edx = esi;
    enter(c, entry - 0x10, 0xA76AB0u, 0xA774CAu);  // luaK_exp2val
    if (memory<u32>(esi) != 0xBu) goto atA7751E;
    edx = memory<u32>(edi);
    ecx = memory<u32>(edx + 0xC);
    eax = memory<u32>(esi + 8);
    edx = memory<u32>(ecx + eax * 4);
    edx &= 0x3Fu;
    if (u8(edx) != 0x15u) goto atA7751E;
    ebx = arg1;
    eax = ebx;
    ecx = edi;
    enter(c, entry - 0x10, 0xA75F40u, 0xA774EEu);  // freeexp
    eax = memory<u32>(edi);
    ecx = memory<u32>(esi + 8);
    edx = memory<u32>(eax + 0xC);
    eax = edx + ecx * 4;
    edx = memory<u32>(eax);
    ecx = memory<u32>(ebx + 8);
    ecx = ecx << 23;
    edx &= 0x7FFFFFu;
    ecx |= edx;
    memory<u32>(eax) = ecx;
    memory<u32>(ebx) = 0xBu;
    eax = memory<u32>(esi + 8);
    esi = word10;
    memory<u32>(ebx + 8) = eax;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA7751E:
    edx = esi;
    ecx = edi;
    enter(c, entry - 0x10, 0xA769F0u, 0xA77527u);  // luaK_exp2nextreg
    ebx = arg1;
    word14 = esi;
    word18 = 0x15u;
    enter(c, entry - 0x18, 0xA771D0u, 0xA77532u);
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA77539:
    ecx = arg2;
    ebx = arg1;
    word14 = ecx;
    word18 = 0xCu;
    enter(c, entry - 0x18, 0xA771D0u, 0xA77547u);
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA7754E:
    edx = arg2;
    ebx = arg1;
    word14 = edx;
    word18 = 0xDu;
    enter(c, entry - 0x18, 0xA771D0u, 0xA7755Cu);
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA77563:
    eax = arg2;
    ebx = arg1;
    word14 = eax;
    word18 = 0xEu;
    enter(c, entry - 0x18, 0xA771D0u, 0xA77571u);
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA77578:
    ecx = arg2;
    ebx = arg1;
    word14 = ecx;
    word18 = 0xFu;
    enter(c, entry - 0x18, 0xA771D0u, 0xA77586u);
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA7758D:
    edx = arg2;
    ebx = arg1;
    word14 = edx;
    word18 = 0x10u;
    enter(c, entry - 0x18, 0xA771D0u, 0xA7759Bu);
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA775A2:
    eax = arg2;
    ebx = arg1;
    word14 = eax;
    word18 = 0x11u;
    enter(c, entry - 0x18, 0xA771D0u, 0xA775B0u);
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA775B7:
    eax = arg2;
    ebx = arg1;
    word14 = 1;
    word18 = 0x17u;
    esi = edi;
    enter(c, entry - 0x18, 0xA77290u, 0xA775C8u);  // codecomp
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA775CF:
    eax = arg2;
    ebx = arg1;
    word14 = 0;
    word18 = 0x17u;
    esi = edi;
    enter(c, entry - 0x18, 0xA77290u, 0xA775E0u);  // codecomp
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA775E7:
    eax = arg2;
    ebx = arg1;
    word14 = 1;
    word18 = 0x18u;
    esi = edi;
    enter(c, entry - 0x18, 0xA77290u, 0xA775F8u);  // codecomp
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA775FF:
    word14 = 1;
    goto atA7761D;
atA77603:
    eax = arg2;
    ebx = arg1;
    word14 = 0;
    word18 = 0x18u;
    esi = edi;
    enter(c, entry - 0x18, 0xA77290u, 0xA77614u);  // codecomp
    esi = word10;
    ebx = wordC;
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
atA7761B:
    word14 = 0;
atA7761D:
    eax = arg2;
    ebx = arg1;
    word18 = 0x19u;
    esi = edi;
    enter(c, entry - 0x18, 0xA77290u, 0xA7762Cu);  // codecomp
    esi = word10;
    ebx = wordC;
atA7762E:
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {0x00A60F60, "lanef_plain", "hookf", enter_A60F60},
    {0x00A62150, "lanef_plain", "writer", enter_A62150},
    {0x00A64380, "lanef_plain", "io_pclose", enter_A64380},
    {0x00A64400, "lanef_plain", "io_fclose", enter_A64400},
    {0x00A64480, "lanef_plain", "aux_close", enter_A64480},
    {0x00A64D40, "lanef_plain", "io_readline", enter_A64D40},
    {0x00A66890, "lanef_plain", "generic_reader", enter_A66890},
    {0x00A672D0, "lanef_plain", "luaA_pushobject", enter_A672D0},
    {0x00A680D0, "lanef_plain", "f_call", enter_A680D0},
    {0x00A691A0, "lanef_plain", "f_parser", enter_A691A0},
    {0x00A69600, "lanef_plain", "resume", enter_A69600},
    {0x00A69EA0, "lanef_plain", "getF", enter_A69EA0},
    {0x00A6A230, "lanef_plain", "panic", enter_A6A230},
    {0x00A6ABB0, "lanef_plain", "findlocal", enter_A6ABB0},
    {0x00A6B310, "lanef_plain", "luaG_checkcode", enter_A6B310},
    {0x00A6FF70, "lanef_plain", "luaF_newupval", enter_A6FF70},
    {0x00A70110, "lanef_plain", "luaF_newproto", enter_A70110},
    {0x00A70280, "lanef_plain", "luaZ_fill", enter_A70280},
    {0x00A702D0, "lanef_plain", "luaZ_lookahead", enter_A702D0},
    {0x00A70360, "lanef_plain", "luaZ_read", enter_A70360},
    {0x00A70A60, "lanef_plain", "luaM_growaux_", enter_A70A60},
    {0x00A70B30, "lanef_plain", "save", enter_A70B30},
    {0x00A70BF0, "lanef_plain", "luaX_token2str", enter_A70BF0},
    {0x00A70C70, "lanef_plain", "luaX_lexerror", enter_A70C70},
    {0x00A70D00, "lanef_plain", "luaX_syntaxerror", enter_A70D00},
    {0x00A70D10, "lanef_plain", "luaX_newstring", enter_A70D10},
    {0x00A70DE0, "lanef_plain", "luaX_setinput", enter_A70DE0},
    {0x00A70E70, "lanef_plain", "check_next", enter_A70E70},
    {0x00A70EF0, "lanef_plain", "trydecpoint", enter_A70EF0},
    {0x00A70FD0, "lanef_plain", "read_numeral", enter_A70FD0},
    {0x00A71220, "lanef_plain", "skip_sep", enter_A71220},
    {0x00A71350, "lanef_plain", "read_long_string", enter_A71350},
    {0x00A71B10, "lanef_plain", "llex", enter_A71B10},
    {0x00A721C0, "lanef_plain", "luaX_next", enter_A721C0},
    {0x00A72200, "lanef_plain", "luaX_lookahead", enter_A72200},
    {0x00A72280, "lanef_plain", "errorlimit", enter_A72280},
    {0x00A722D0, "lanef_plain", "testnext", enter_A722D0},
    {0x00A72350, "lanef_plain", "check_match", enter_A72350},
    {0x00A72440, "lanef_plain", "checkname", enter_A72440},
    {0x00A724A0, "lanef_plain", "registerlocalvar", enter_A724A0},
    {0x00A72550, "lanef_plain", "new_localvar", enter_A72550},
    {0x00A725D0, "lanef_plain", "adjustlocalvars", enter_A725D0},
    {0x00A72610, "lanef_plain", "removevars", enter_A72610},
    {0x00A72650, "lanef_plain", "indexupvalue", enter_A72650},
    {0x00A727F0, "lanef_plain", "singlevaraux", enter_A727F0},
    {0x00A728E0, "lanef_plain", "singlevar", enter_A728E0},
    {0x00A72940, "lanef_plain", "adjust_assign", enter_A72940},
    {0x00A72A40, "lanef_plain", "pushclosure", enter_A72A40},
    {0x00A72B30, "lanef_plain", "open_func", enter_A72B30},
    {0x00A72BF0, "lanef_plain", "close_func", enter_A72BF0},
    {0x00A72DE0, "lanef_plain", "yindex", enter_A72DE0},
    {0x00A72E30, "lanef_plain", "recfield", enter_A72E30},
    {0x00A72F40, "lanef_plain", "lastlistfield", enter_A72F40},
    {0x00A72FA0, "lanef_plain", "listfield", enter_A72FA0},
    {0x00A73010, "lanef_plain", "constructor", enter_A73010},
    {0x00A731A0, "lanef_plain", "parlist", enter_A731A0},
    {0x00A73260, "lanef_plain", "body", enter_A73260},
    {0x00A73380, "lanef_plain", "explist1", enter_A73380},
    {0x00A733C0, "lanef_plain", "funcargs", enter_A733C0},
    {0x00A734F0, "lanef_plain", "prefixexp", enter_A734F0},
    {0x00A73550, "lanef_plain", "primaryexp", enter_A73550},
    {0x00A73820, "lanef_plain", "simpleexp", enter_A73820},
    {0x00A73A50, "lanef_plain", "getbinopr", enter_A73A50},
    {0x00A73C00, "lanef_plain", "subexpr", enter_A73C00},
    {0x00A73D60, "lanef_plain", "block", enter_A73D60},
    {0x00A73DE0, "lanef_plain", "check_conflict", enter_A73DE0},
    {0x00A73E50, "lanef_plain", "assignment", enter_A73E50},
    {0x00A73FB0, "lanef_plain", "breakstat", enter_A73FB0},
    {0x00A74010, "lanef_plain", "whilestat", enter_A74010},
    {0x00A74130, "lanef_plain", "repeatstat", enter_A74130},
    {0x00A74300, "lanef_plain", "forbody", enter_A74300},
    {0x00A74480, "lanef_plain", "fornum", enter_A74480},
    {0x00A745F0, "lanef_plain", "forlist", enter_A745F0},
    {0x00A74740, "lanef_plain", "forstat", enter_A74740},
    {0x00A74840, "lanef_plain", "test_then_block", enter_A74840},
    {0x00A748C0, "lanef_plain", "ifstat", enter_A748C0},
    {0x00A74970, "lanef_plain", "localfunc", enter_A74970},
    {0x00A74A40, "lanef_plain", "localstat", enter_A74A40},
    {0x00A74AF0, "lanef_plain", "funcname", enter_A74AF0},
    {0x00A74BD0, "lanef_plain", "funcstat", enter_A74BD0},
    {0x00A74C20, "lanef_plain", "exprstat", enter_A74C20},
    {0x00A74C80, "lanef_plain", "retstat", enter_A74C80},
    {0x00A74D90, "lanef_plain", "statement", enter_A74D90},
    {0x00A74EC0, "lanef_plain", "chunk", enter_A74EC0},
    {0x00A74F60, "lanef_plain", "luaY_parser", enter_A74F60},
    {0x00A750D0, "lanef_plain", "LoadInt", enter_A750D0},
    {0x00A75190, "lanef_plain", "LoadString", enter_A75190},
    {0x00A75230, "lanef_plain", "LoadCode", enter_A75230},
    {0x00A752B0, "lanef_plain", "LoadConstants", enter_A752B0},
    {0x00A75540, "lanef_plain", "LoadDebug", enter_A75540},
    {0x00A757F0, "lanef_plain", "LoadFunction", enter_A757F0},
    {0x00A759E0, "lanef_plain", "LoadHeader", enter_A759E0},
    {0x00A75B00, "lanef_plain", "luaU_undump", enter_A75B00},
    {0x00A75BD0, "lanef_plain", "luaK_getlabel", enter_A75BD0},
    {0x00A75C30, "lanef_plain", "need_value", enter_A75C30},
    {0x00A75C90, "lanef_plain", "patchtestreg", enter_A75C90},
    {0x00A75EB0, "lanef_plain", "luaK_checkstack", enter_A75EB0},
    {0x00A75EE0, "lanef_plain", "luaK_reserveregs", enter_A75EE0},
    {0x00A75F40, "lanef_plain", "freeexp", enter_A75F40},
    {0x00A75F60, "lanef_plain", "addk", enter_A75F60},
    {0x00A76050, "lanef_plain", "luaK_stringK", enter_A76050},
    {0x00A76070, "lanef_plain", "luaK_numberK", enter_A76070},
    {0x00A760F0, "lanef_plain", "luaK_setreturns", enter_A760F0},
    {0x00A761A0, "lanef_plain", "luaK_setoneret", enter_A761A0},
    {0x00A76240, "lanef_plain", "constfolding", enter_A76240},
    {0x00A76340, "lanef_plain", "luaK_fixline", enter_A76340},
    {0x00A763F0, "lanef_plain", "luaK_codeABC", enter_A763F0},
    {0x00A76420, "lanef_plain", "luaK_codeABx", enter_A76420},
    {0x00A76450, "lanef_plain", "luaK_setlist", enter_A76450},
    {0x00A764E0, "lanef_plain", "luaK_nil", enter_A764E0},
    {0x00A765B0, "lanef_plain", "luaK_ret", enter_A765B0},
    {0x00A76640, "lanef_plain", "luaK_patchtohere", enter_A76640},
    {0x00A76770, "lanef_plain", "discharge2reg", enter_A76770},
    {0x00A768E0, "lanef_plain", "exp2reg", enter_A768E0},
    {0x00A769F0, "lanef_plain", "luaK_exp2nextreg", enter_A769F0},
    {0x00A76AB0, "lanef_plain", "luaK_exp2val", enter_A76AB0},
    {0x00A76B00, "lanef_plain", "luaK_exp2RK", enter_A76B00},
    {0x00A76C50, "lanef_plain", "luaK_storevar", enter_A76C50},
    {0x00A76D40, "lanef_plain", "luaK_self", enter_A76D40},
    {0x00A771B0, "lanef_plain", "luaK_indexed", enter_A771B0},
    {0x00A77290, "lanef_plain", "codecomp", enter_A77290},
    {0x00A773C0, "lanef_plain", "luaK_infix", enter_A773C0},
    {0x00A77420, "lanef_plain", "luaK_posfix", enter_A77420},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanef_plain_lua
