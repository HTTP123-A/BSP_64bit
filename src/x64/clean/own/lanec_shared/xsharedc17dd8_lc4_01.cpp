// xsharedc17dd8_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedc17dd8_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedc17dd8_lc4 {
namespace {
// C17DD8
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_C17DD8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    ecx = arg3;
    wordC = ebx;
    eax = 0;
    { const u32 left = arg1, right = eax, result = u32(left - right); zero = result == 0; }
    word10 = esi;
    memory<u32>(edi) = eax;
    esi = edx;
    edx = arg2;
    memory<u32>(ecx) = 1;
    if (zero) goto atC17DFE;
    ebx = arg1;
    arg1 += 4;
    memory<u32>(ebx) = edx;
atC17DFE:
    word8 = eax;
atC17E01:
    if (memory<u8>(esi) != 0x22u) goto atC17E16;
    eax = 0;
    { const u32 left = word8, right = eax, result = u32(left - right); zero = result == 0; }
    setLow(ebx, 0x22u);
    setLow(eax, (zero) ? 1 : 0);
    ++esi;
    word8 = eax;
    goto atC17E52;
atC17E16:
    ++memory<u32>(edi);
    if (edx == 0) goto atC17E24;
    setLow(eax, memory<u8>(esi));
    memory<u8>(edx) = u8(u8(eax));
    ++edx;
    arg2 = edx;
atC17E24:
    setLow(ebx, memory<u8>(esi));
    eax = u8(ebx);
    word14 = eax;
    ++esi;
    enter(c, entry - 0x14, game::exe::fn::other::fn_C0F623, game::exe::fn::shared::fn_C17DD8 + 0x58);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    if (zero) goto atC17E48;
    ++memory<u32>(edi);
    if (arg2 == 0) goto atC17E47;
    ecx = arg2;
    setLow(eax, memory<u8>(esi));
    ++arg2;
    memory<u8>(ecx) = u8(u8(eax));
atC17E47:
    ++esi;
atC17E48:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    edx = arg2;
    ecx = arg3;
    if (zero) goto atC17E84;
atC17E52:
    if (word8 != 0) goto atC17E01;
    if (u8(ebx) == 0x20u) goto atC17E62;
    if (u8(ebx) != 9) goto atC17E01;
atC17E62:
    if (edx == 0) goto atC17E6A;
    memory<u8>(edx - 1) = u8(0);
atC17E6A:
    word8 &= 0;
atC17E6E:
    if (memory<u8>(esi) == 0) goto atC17F60;
atC17E77:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) == 0x20u) goto atC17E81;
    if (u8(eax) != 9) goto atC17E87;
atC17E81:
    ++esi;
    goto atC17E77;
atC17E84:
    --esi;
    goto atC17E6A;
atC17E87:
    if (memory<u8>(esi) == 0) goto atC17F60;
    if (arg1 == 0) goto atC17E9F;
    eax = arg1;
    arg1 += 4;
    memory<u32>(eax) = edx;
atC17E9F:
    ++memory<u32>(ecx);
atC17EA1:
    ebx = 0;
    ++ebx;
    ecx = 0;
    goto atC17EAA;
atC17EA8:
    ++esi;
    ++ecx;
atC17EAA:
    if (memory<u8>(esi) == 0x5Cu) goto atC17EA8;
    if (memory<u8>(esi) != 0x22u) goto atC17EDA;
    if ((u8(ecx) & 1) != 0) goto atC17ED8;
    if (word8 == 0) goto atC17ECB;
    eax = esi + 1;
    if (memory<u8>(eax) != 0x22u) goto atC17ECB;
    esi = eax;
    goto atC17ED8;
atC17ECB:
    eax = 0;
    ebx = 0;
    setLow(eax, (word8 == eax) ? 1 : 0);
    word8 = eax;
atC17ED8:
    ecx = ecx >> 1;
atC17EDA:
    if (ecx == 0) goto atC17EF0;
atC17EDE:
    --ecx;
    if (edx == 0) goto atC17EE7;
    memory<u8>(edx) = u8(0x5Cu);
    ++edx;
atC17EE7:
    ++memory<u32>(edi);
    if (ecx != 0) goto atC17EDE;
    arg2 = edx;
atC17EF0:
    setLow(eax, memory<u8>(esi));
    if (u8(eax) == 0) goto atC17F4B;
    if (word8 != 0) goto atC17F04;
    if (u8(eax) == 0x20u) goto atC17F4B;
    if (u8(eax) == 9) goto atC17F4B;
atC17F04:
    if (ebx == 0) goto atC17F45;
    { const u32 result = u32(edx); zero = result == 0; }
    eax = u32(s32(s8(u8(eax))));
    word14 = eax;
    if (zero) goto atC17F33;
    enter(c, entry - 0x14, game::exe::fn::other::fn_C0F623, game::exe::fn::shared::fn_C17DD8 + 0x13D);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    if (zero) goto atC17F27;
    setLow(eax, memory<u8>(esi));
    ecx = arg2;
    ++arg2;
    memory<u8>(ecx) = u8(u8(eax));
    ++esi;
    ++memory<u32>(edi);
atC17F27:
    ecx = arg2;
    setLow(eax, memory<u8>(esi));
    ++arg2;
    memory<u8>(ecx) = u8(u8(eax));
    goto atC17F40;
atC17F33:
    enter(c, entry - 0x14, game::exe::fn::other::fn_C0F623, game::exe::fn::shared::fn_C17DD8 + 0x160);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = word14;
    if (zero) goto atC17F40;
    ++esi;
    ++memory<u32>(edi);
atC17F40:
    ++memory<u32>(edi);
    edx = arg2;
atC17F45:
    ++esi;
    goto atC17EA1;
atC17F4B:
    if (edx == 0) goto atC17F56;
    memory<u8>(edx) = u8(0);
    ++edx;
    arg2 = edx;
atC17F56:
    ++memory<u32>(edi);
    ecx = arg3;
    goto atC17E6E;
atC17F60:
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    esi = word10;
    ebx = wordC;
    if (zero) goto atC17F6C;
    memory<u32>(eax) &= 0;
atC17F6C:
    ++memory<u32>(ecx);
    ebp = word4;
    c.esp = entry + 4; return;
}

// C17F70
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_C17F70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    esp -= 0xCu;
    push(c, ebx);
    ebx = 0;
    { const u32 left = memory<u32>(game::exe::var::data::data_109FED4), right = ebx, result = u32(left - right); zero = result == 0; }
    push(c, esi);
    push(c, edi);
    if (!zero) goto atC17F88;
    enter(c, esp, game::exe::fn::other::fn_C0D0CF, game::exe::fn::shared::fn_C17F70 + 0x18);
atC17F88:
    push(c, 0x104u);
    esi = game::exe::var::data::data_109E458;
    push(c, esi);
    push(c, ebx);
    memory<u8>(game::exe::var::data::data_109E55C) = u8(u8(ebx));
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_GetModuleFileNameA), game::exe::fn::shared::fn_C17F70 + 0x30);
    eax = memory<u32>(game::exe::var::data::data_109FEC4);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_109DDB4) = esi;
    if (zero) goto atC17FB6;
    { const u8 left = memory<u8>(eax), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = eax;
    if (!zero) goto atC17FB9;
atC17FB6:
    memory<u32>(ebp - 4) = esi;
atC17FB9:
    edx = memory<u32>(ebp - 4);
    eax = ebp - 8;
    push(c, eax);
    push(c, ebx);
    push(c, ebx);
    edi = ebp - 0xC;
    enter(c, esp, game::exe::fn::shared::fn_C17DD8, game::exe::fn::shared::fn_C17F70 + 0x5A);
    eax = memory<u32>(ebp - 8);
    esp += 0xCu;
    if (eax >= 0x3FFFFFFFu) goto atC18021;
    ecx = memory<u32>(ebp - 0xC);
    if (ecx >= 0xFFFFFFFFu) goto atC18021;
    edi = eax;
    edi = edi << 2;
    eax = edi + ecx;
    if (eax < ecx) goto atC18021;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_C0481A, game::exe::fn::shared::fn_C17F70 + 0x81);
    esi = eax;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = pop(c);
    if (zero) goto atC18021;
    edx = memory<u32>(ebp - 4);
    eax = ebp - 8;
    push(c, eax);
    edi += esi;
    push(c, edi);
    push(c, esi);
    edi = ebp - 0xC;
    enter(c, esp, game::exe::fn::shared::fn_C17DD8, game::exe::fn::shared::fn_C17F70 + 0x9B);
    eax = memory<u32>(ebp - 8);
    esp += 0xCu;
    --eax;
    memory<u32>(game::exe::var::data::data_109DD98) = eax;
    memory<u32>(game::exe::var::data::data_109DD9C) = esi;
    eax = 0;
    goto atC18024;
atC18021:
    eax |= 0xFFFFFFFFu;
atC18024:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp; ebp = pop(c);
    c.esp = esp + 4; return;
}

// C18029
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_C18029(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    word4 = ecx;
    word8 = ecx;
    eax = memory<u32>(game::exe::var::data::data_109E560);
    wordC = ebx;
    word10 = ebp;
    word14 = esi;
    word18 = edi;
    edi = memory<u32>(game::exe::var::import::kernel32_GetEnvironmentStringsW);
    ebx = 0;
    esi = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word1C = 2;
    ebp = word1C;
    if (!zero) goto atC18072;
    enter(c, entry - 0x18, edi, game::exe::fn::shared::fn_C18029 + 0x1E);
    esi = eax;
    if (esi == ebx) goto atC18059;
    memory<u32>(game::exe::var::data::data_109E560) = 1;
    goto atC1807B;
atC18059:
    enter(c, entry - 0x18, memory<u32>(game::exe::var::import::kernel32_GetLastError), game::exe::fn::shared::fn_C18029 + 0x36);
    if (eax != 0x78u) goto atC1806D;
    eax = ebp;
    memory<u32>(game::exe::var::data::data_109E560) = eax;
    goto atC18072;
atC1806D:
    eax = memory<u32>(game::exe::var::data::data_109E560);
atC18072:
    if (eax != 1) goto atC180FF;
atC1807B:
    if (esi != ebx) goto atC1808E;
    enter(c, entry - 0x18, edi, game::exe::fn::shared::fn_C18029 + 0x58);
    esi = eax;
    if (esi != ebx) goto atC1808E;
atC18087:
    eax = 0;
    goto atC18157;
atC1808E:
    { const u16 left = memory<u16>(esi), right = u16(ebx), result = u16(left - right); zero = result == 0; }
    eax = esi;
    if (zero) goto atC180A3;
atC18095:
    eax += ebp;
    if (memory<u16>(eax) != u16(ebx)) goto atC18095;
    eax += ebp;
    if (memory<u16>(eax) != u16(ebx)) goto atC18095;
atC180A3:
    edi = memory<u32>(game::exe::var::import::kernel32_WideCharToMultiByte);
    word1C = ebx;
    word20 = ebx;
    word24 = ebx;
    eax -= esi;
    word28 = ebx;
    eax = u32(s32(eax) >> 1);
    ++eax;
    word2C = eax;
    word30 = esi;
    word34 = ebx;
    word38 = ebx;
    word4 = eax;
    enter(c, entry - 0x38, edi, game::exe::fn::shared::fn_C18029 + 0x93);
    ebp = eax;
    if (ebp == ebx) goto atC180F4;
    word1C = ebp;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_C0481A, game::exe::fn::shared::fn_C18029 + 0x9F);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = word1C;
    word8 = eax;
    if (zero) goto atC180F4;
    word1C = ebx;
    word20 = ebx;
    word24 = ebp;
    word28 = eax;
    word2C = word4;
    word30 = esi;
    word34 = ebx;
    word38 = ebx;
    enter(c, entry - 0x38, edi, game::exe::fn::shared::fn_C18029 + 0xB5);
    if (eax != 0) goto atC180F0;
    word1C = word8;
    enter(c, entry - 0x1C, game::exe::fn::shared::free, game::exe::fn::shared::fn_C18029 + 0xC2);  // _free_00bf9dc8
    ecx = word1C;
    word8 = ebx;
atC180F0:
    ebx = word8;
atC180F4:
    word1C = esi;
    enter(c, entry - 0x1C, memory<u32>(game::exe::var::import::kernel32_FreeEnvironmentStringsW), game::exe::fn::shared::fn_C18029 + 0xD2);
    eax = ebx;
    goto atC18157;
atC180FF:
    if (eax == ebp) goto atC18107;
    if (eax != ebx) goto atC18087;
atC18107:
    enter(c, entry - 0x18, memory<u32>(game::exe::var::import::kernel32_GetEnvironmentStrings), game::exe::fn::shared::fn_C18029 + 0xE4);
    esi = eax;
    if (esi == ebx) goto atC18087;
    if (memory<u8>(esi) == u8(ebx)) goto atC18125;
atC1811B:
    ++eax;
    if (memory<u8>(eax) != u8(ebx)) goto atC1811B;
    ++eax;
    if (memory<u8>(eax) != u8(ebx)) goto atC1811B;
atC18125:
    eax -= esi;
    ++eax;
    ebp = eax;
    word1C = ebp;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_C0481A, game::exe::fn::shared::fn_C18029 + 0x107);
    edi = eax;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = word1C;
    if (!zero) goto atC18143;
    word1C = esi;
    enter(c, entry - 0x1C, memory<u32>(game::exe::var::import::kernel32_FreeEnvironmentStringsA), game::exe::fn::shared::fn_C18029 + 0x115);
    goto atC18087;
atC18143:
    word1C = ebp;
    word20 = esi;
    word24 = edi;
    enter(c, entry - 0x24, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_C18029 + 0x122);  // _memcpy
    word1C = esi;
    enter(c, entry - 0x1C, memory<u32>(game::exe::var::import::kernel32_FreeEnvironmentStringsA), game::exe::fn::shared::fn_C18029 + 0x12C);
    eax = edi;
atC18157:
    edi = word18;
    esi = word14;
    ebp = word10;
    ebx = wordC;
    ecx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// C1B955
// to be polished: plain form, because: stack at ret
void enter_C1B955(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, 0x10u);
    push(c, game::exe::var::rdata::rdata_E038D8);
    enter(c, esp, game::exe::fn::other::fn_C07C00, game::exe::fn::shared::fn_C1B955 + 0xC);
    edi = 0;
    memory<u32>(ebp - 0x1C) = edi;
    push(c, 1);
    enter(c, esp, game::exe::fn::other::fn_C11C21, game::exe::fn::shared::fn_C1B955 + 0x18);
    ecx = pop(c);
    memory<u32>(ebp - 4) = edi;
    esi = 0;
atC1B973:
    memory<u32>(ebp - 0x20) = esi;
    if (s32(esi) >= s32(memory<u32>(game::exe::var::data::data_109FEC0))) goto atC1B9E0;
    eax = memory<u32>(game::exe::var::data::data_109EEB8);
    eax = eax + esi * 4;
    if (memory<u32>(eax) == edi) goto atC1B9C7;
    eax = memory<u32>(eax);
    if ((memory<u8>(eax + 0xC) & 0x83u) == 0) goto atC1B9C7;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::fn_BFE50B, game::exe::fn::shared::fn_C1B955 + 0x44);
    ecx = pop(c);
    ecx = pop(c);
    memory<u32>(ebp - 4) = 1;
    eax = memory<u32>(game::exe::var::data::data_109EEB8);
    eax = memory<u32>(eax + esi * 4);
    if ((memory<u8>(eax + 0xC) & 0x83u) == 0) goto atC1B9BF;
    if (memory<u32>(eax + 0x1C) == edi) goto atC1B9BF;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_BF800F, game::exe::fn::shared::fn_C1B955 + 0x66);
    ecx = pop(c);
    ++memory<u32>(ebp - 0x1C);
atC1B9BF:
    memory<u32>(ebp - 4) = edi;
    enter(c, esp, game::exe::fn::shared::fn_C1B9CF, game::exe::fn::shared::fn_C1B955 + 0x72);
atC1B9C7:
    ++esi;
    goto atC1B973;
atC1B9E0:
    memory<u32>(ebp - 4) = u32(-2);
    enter(c, esp, game::exe::fn::shared::fn_C1B9F5, game::exe::fn::shared::fn_C1B9CF + 0x1D);
    eax = memory<u32>(ebp - 0x1C);
    enter(c, esp, game::exe::fn::other::SEH_epilog4, game::exe::fn::shared::fn_C1B9CF + 0x25);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

// C1B9CF
void function_C1B9CF(s32 extra) {
    exe::function_BFE56F(extra, g_109EEB8.get()[extra]);
}

// ---- functions whose arguments come in registers
void enter_C1B9CF(Cpu& c) { enterPrivate(c, 0, [&] { return function_C1B9CF(incoming<s32>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_C17DD8), "lanec_shared", "sub_C17DD8", enter_C17DD8},
    {s32(game::exe::fn::shared::fn_C17F70), "lanec_shared", "sub_C17F70", enter_C17F70},
    {s32(game::exe::fn::shared::fn_C18029), "lanec_shared", "sub_C18029", enter_C18029},
    {s32(game::exe::fn::shared::fn_C1B955), "lanec_shared", "sub_C1B955", enter_C1B955},
    {s32(game::exe::fn::shared::fn_C1B9CF), "lanec_shared", "function_C1B9CF", enter_C1B9CF},
};
const bool installed = install(rows);
}  // namespace
}
