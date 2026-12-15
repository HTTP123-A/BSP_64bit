// xscene986480o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene986480o_calls.h"
#include "../auto/plain_support.h"

namespace game::xscene986480o {
namespace {
// 986480
// to be polished: plain form, because: plain form asked for
void enter_986480(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCAC4D3u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word64 = ebx;
    word68 = ebp;
    word6C = esi;
    esi = ecx;
    word70 = edi;
    edi = memory<u32>(esi + 0x24);
    ebx = 0;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word60 = esi;
    word5C = edi;
    word48 = 0xCE37FCu;
    word44 = edi;
    if (zero) goto at9864C6;
    word74 = edi;
    enter(c, entry - 0x74, memory<u32>(0xCE2218u), 0x9864C2u);
    memory<u32>(edi + 0x18) += 1;
at9864C6:
    ebp = arg1;
    word74 = 1;
    ecx = ebp;
    word4 = ebx;
    enter(c, entry - 0x74, 0x923810u, 0x9864D7u);  // EntityAncestor
    if (eax == 0) goto at986505;
    word74 = 1;
    ecx = ebp;
    enter(c, entry - 0x74, 0x923810u, 0x9864E4u);  // EntityAncestor
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x5C);
    word74 = 0x44u;
    enter(c, entry - 0x74, eax, 0x9864EFu);
    if (u8(eax) != 0) goto at986505;
    if (edi == ebx) goto at9867FE;
    memory<u32>(edi + 0x18) += 0xFFFFFFFFu;
    word74 = edi;
    goto at9867F8;
at986505:
    eax = memory<u32>(ebp + 0x70);
    eax = memory<u32>(eax * 4 + 0xE0CF04);
    word74 = eax;
    ecx = entry - 0x50;
    enter(c, entry - 0x74, 0x41E870u, 0x986519u);  // NativeString_Assign
    word74 = 0xD1B850u;  // "entityKilled"
    ecx = entry - 0x58;
    part<u8>(word4, 0) = u8(1);
    memory<u8>(esi + 0x104) = u8(u8(ebx));
    memory<u8>(esi + 0x105) = u8(u8(ebx));
    enter(c, entry - 0x74, 0x41E870u, 0x986538u);  // NativeString_Assign
    ecx = entry - 0x58;
    word74 = ecx;
    ecx = esi + 0xF8;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x74, 0x980150u, 0x98654Du);  // WarningManager_ChannelIndex
    edi = eax;
    eax = word54;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at986573;
    ecx = word58;
    word74 = 1;
    ecx += 1;
    word78 = ecx;
    word7C = eax;
    enter(c, entry - 0x7C, 0x419CC0u, 0x98656Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x7C, 0xBD1510u, 0x986573u);  // SizedStoragePool_ReturnBlock
at986573:
    eax = memory<u32>(edi + 8);
    if (eax == ebx) goto at9867C8;
    word2C = ebx;
    word28 = ebx;
    word24 = ebx;
    word74 = 8;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x74, 0xBF681Bu, 0x986596u);  // operator_new_00bf681b
    if (eax == ebx) goto at9865B0;
    memory<u32>(eax) = 0xD1AF24u;
    setWord(edx, memory<u16>(ebp + 0x174));
    memory<u16>(eax + 4) = u16(u16(edx));
    goto at9865B2;
at9865B0:
    eax = 0;
at9865B2:
    arg1 = eax;
    eax = entry + 4;
    word74 = eax;
    ecx = entry - 0x30;
    enter(c, entry - 0x74, 0x975EA0u, 0x9865C4u);
    word74 = 0xCu;
    enter(c, entry - 0x74, 0xBF681Bu, 0x9865CBu);  // operator_new_00bf681b
    esi = eax;
    arg1 = esi;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto at9865F9;
    edx = entry - 0x50;
    ecx = (entry - 0x78);
    word58 = (entry - 0x78);
    word7C = edx;
    enter(c, entry - 0x7C, 0x426060u, 0x9865F0u);  // NativeString_CopyConstruct
    ecx = esi;
    enter(c, entry - 0x78, 0x96DC00u, 0x9865F7u);  // WarningEventRecord_Construct
    goto at9865FB;
at9865F9:
    eax = 0;
at9865FB:
    arg1 = eax;
    eax = entry + 4;
    word74 = eax;
    ecx = entry - 0x30;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x74, 0x975EA0u, 0x986612u);
    word3C = ebx;
    word38 = ebx;
    word34 = ebx;
    ecx = entry - 0x40;
    word74 = ecx;
    ecx = word60;
    edx = entry - 0x30;
    word78 = edx;
    word7C = edi;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x7C, 0x97B8C0u, 0x986637u);  // WarningChannel_Evaluate
    edx = word2C;
    edi = 0;
    ecx = ecx;
at986640:
    if (edx == ebx) goto at98666E;
    eax = word28;
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (edi >= eax) goto at98666E;
    ecx = memory<u32>(edx + edi * 4);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = edx + edi * 4;
    if (zero) goto at986669;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    word74 = 1;
    enter(c, entry - 0x74, edx, 0x986663u);
    memory<u32>(esi) = ebx;
    edx = word2C;
at986669:
    edi += 1;
    goto at986640;
at98666E:
    ecx = word3C;
    if (ecx == ebx) goto at986764;
    eax = word38;
    eax -= ecx;
    { const u32 old = u32(s32(eax)); const u32 result = u32(u32(s32(eax) >> 3)); eax = result; zero = result == 0; }
    if (zero) goto at986764;
    word74 = 0xCu;
    enter(c, entry - 0x74, 0xBF681Bu, 0x986690u);  // operator_new_00bf681b
    if (eax == ebx) goto at9866A3;
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = ebx;
    memory<u32>(eax + 8) = ebx;
    edi = eax;
    goto at9866A5;
at9866A3:
    edi = 0;
at9866A5:
    word74 = ebp;
    ecx = entry - 0x20;
    enter(c, entry - 0x74, 0x884A90u, 0x9866AFu);  // variant_construct_entity_00884a90
    ecx = entry - 0x20;
    word74 = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x74, 0x6EDF00u, 0x9866C0u);  // LuaVariantVector_PushBack
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x70, 0x884AF0u, 0x9866CEu);  // variant_destruct_00884af0
    edx = entry - 0x50;
    word74 = edx;
    ecx = entry - 0x20;
    enter(c, entry - 0x74, 0x884FC0u, 0x9866DCu);  // variant_construct_string_00884fc0
    eax = entry - 0x20;
    word74 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x74, 0x6EDF00u, 0x9866EDu);  // LuaVariantVector_PushBack
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x70, 0x884AF0u, 0x9866FBu);  // variant_destruct_00884af0
    esi = 0;
    ecx = ecx;
at986700:
    ecx = word3C;
    if (ecx == ebx) goto at986734;
    eax = word38;
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi >= eax) goto at986734;
    edx = memory<u32>(0xE188A8u);
    word74 = 0xFFFFFFFFu;
    word78 = ebx;
    word7C = edi;
    ecx = ecx + esi * 8;
    word80 = ecx;
    ecx = memory<u32>(edx + 0x1A08);
    word84 = ebx;
    enter(c, entry - 0x84, 0x887E50u, 0x98672Fu);  // MissionLuaHost_CallNamedThreadSafe
    esi += 1;
    goto at986700;
at986734:
    if (edi == ebx) goto at986755;
    word74 = ebx;
    ecx = edi;
    enter(c, entry - 0x74, 0x6B88E0u, 0x986740u);  // LuaVariantVector_Resize
    eax = memory<u32>(edi);
    word74 = eax;
    enter(c, entry - 0x74, 0xBF6989u, 0x986748u);  // _free_00bf6989
    word78 = edi;
    enter(c, entry - 0x78, 0xBF65ACu, 0x98674Eu);  // _free
    ecx = word3C;
at986755:
    eax = word60;
    edx = word2C;
    memory<u8>(eax + 0x105) = u8(1);
at986764:
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at9867AB;
    edi = word38;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    esi = ecx;
    if (zero) goto at98679E;
at986777:
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at986793;
    ecx = memory<u32>(esi);
    word74 = 1;
    ecx += 1;
    word78 = ecx;
    word7C = eax;
    enter(c, entry - 0x7C, 0x419CC0u, 0x98678Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x7C, 0xBD1510u, 0x986793u);  // SizedStoragePool_ReturnBlock
at986793:
    esi += 8;
    if (esi != edi) goto at986777;
    ecx = word3C;
at98679E:
    word74 = ecx;
    enter(c, entry - 0x74, 0xBF65ACu, 0x9867A4u);  // _free
    edx = word2C;
at9867AB:
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; }
    word3C = ebx;
    word38 = ebx;
    word34 = ebx;
    if (zero) goto at9867C4;
    word74 = edx;
    enter(c, entry - 0x74, 0xBF65ACu, 0x9867C1u);  // _free
at9867C4:
    esi = word60;
at9867C8:
    ecx = word4C;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at9867EB;
    eax = word50;
    word74 = 1;
    eax += 1;
    word78 = eax;
    word7C = ecx;
    enter(c, entry - 0x7C, 0x419CC0u, 0x9867E4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x7C, 0xBD1510u, 0x9867EBu);  // SizedStoragePool_ReturnBlock
at9867EB:
    eax = word5C;
    if (eax == ebx) goto at9867FE;
    memory<u32>(eax + 0x18) += 0xFFFFFFFFu;
    word74 = eax;
at9867F8:
    enter(c, entry - 0x74, memory<u32>(0xCE2210u), 0x9867FEu);
at9867FE:
    ecx = wordC;
    edi = word70;
    esi = word6C;
    ebp = word68;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word64;
    c.esp = entry + 8; return;
}

// 98FFE0
// to be polished: plain form, because: plain form asked for
void enter_98FFE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCACB68u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word34 = ebx;
    ebx = ecx;
    { const u32 left = memory<u32>(ebx + 0x3C), right = 0, result = u32(left - right); zero = result == 0; }
    word30 = ebx;
    if (zero) goto at9902F5;
    if (memory<u8>(ebx + 0x41) == 0) goto at9902F5;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 4);
    word38 = 0xFFFFFFFFu;
    enter(c, entry - 0x38, edx, 0x99001Cu);
    if (eax != 0xFFFFFFFFu) goto at990033;
    setLow(eax, 0);
    ebx = word34;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
at990033:
    ecx = 0xFu;
    eax = 0;
    { const u32 left = ecx, right = 0x10u, result = u32(left - right); carry = left < right; }
    part<u8>(word24, 0) = u8(0);
    word10 = ecx;
    word24 = eax;
    word20 = eax;
    word14 = 8;
    if (!carry) goto at99005C;
    eax = entry - 0x24;
at99005C:
    memory<u8>(eax + 8) = u8(0);
    word38 = ebp;
    word3C = esi;
    word4 = 0;
    word40 = edi;
at99006B:
    eax = word24;
    edx = word10;
at990073:
    if (edx < 0x10u) goto at99018F;
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = eax;
    if (zero) goto at9900A6;
at990082:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at99008D;
    ecx = entry - 0x24;
at99008D:
    if (ecx > ebp) goto at9900A6;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at99009C;
    ecx = entry - 0x24;
at99009C:
    esi = word14;
    ecx += esi;
    if (ebp <= ecx) goto at9900B3;
at9900A6:
    enter(c, entry - 0x40, 0xBF6713u, 0x9900ABu);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    eax = word24;
at9900B3:
    ecx = entry - 0x28;
    if (ecx == 0xFFFFFFFEu) goto at9900DE;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at9900C7;
    ecx = entry - 0x24;
at9900C7:
    esi = word14;
    ecx += esi;
    if (ebp < ecx) goto at9900DE;
    enter(c, entry - 0x40, 0xBF6713u, 0x9900D6u);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    eax = word24;
at9900DE:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    edi = word14;
    if (carry) goto at990198;
    { const u32 result = u32(eax); zero = result == 0; }
    esi = eax;
    if (zero) goto at990119;
at9900F1:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at9900FC;
    ecx = entry - 0x24;
at9900FC:
    if (ecx > esi) goto at990119;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at99010B;
    ecx = entry - 0x24;
at99010B:
    ebx = word14;
    ecx += ebx;
    { const u32 left = esi, right = ecx, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = word30;
    if (carry || zero) goto at990126;
at990119:
    enter(c, entry - 0x40, 0xBF6713u, 0x99011Eu);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    eax = word24;
at990126:
    ecx = entry - 0x28;
    if (ecx == 0xFFFFFFFEu) goto at990147;
    if (edx >= 0x10u) goto at990138;
    eax = entry - 0x24;
at990138:
    edx = word14;
    eax += edx;
    if (esi < eax) goto at990147;
    enter(c, entry - 0x40, 0xBF6713u, 0x990147u);  // LIBCRT_unmatched_00bf6713
at990147:
    ecx = memory<u32>(ebx + 0x3C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x18);
    eax = entry - 0x2C;
    word44 = eax;
    ebp += edi;
    word48 = ebp;
    word4C = esi;
    eax = ebx + 0x44;
    word50 = eax;
    enter(c, entry - 0x50, edx, 0x99015Eu);
    eax -= 0;
    if (eax == 0) goto at9901A1;
    eax -= 1;
    if (eax == 0) goto at9901A5;
    { const u32 left = eax, right = 2, result = u32(left - right); eax = result; zero = result == 0; }
    ecx = entry - 0x28;
    if (zero) goto at9902DB;
at990175:
    enter(c, entry - 0x40, 0x4072D0u, 0x99017Au);  // LegacySboString_Destroy
    edi = word40;
    esi = word3C;
    ebp = word38;
    setLow(eax, 0);
    ebx = word34;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
at99018F:
    ebp = entry - 0x24;
    goto at990082;
at990198:
    esi = entry - 0x24;
    goto at9900F1;
at9901A1:
    memory<u8>(ebx + 0x41) = u8(0);
at9901A5:
    edx = word10;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    eax = word24;
    if (carry) goto at9902BC;
    { const u32 result = u32(eax); zero = result == 0; }
    esi = eax;
    if (zero) goto at9901E0;
at9901BC:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at9901C7;
    ecx = entry - 0x24;
at9901C7:
    if (ecx > esi) goto at9901E0;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at9901D6;
    ecx = entry - 0x24;
at9901D6:
    edi = word14;
    ecx += edi;
    if (esi <= ecx) goto at9901ED;
at9901E0:
    enter(c, entry - 0x40, 0xBF6713u, 0x9901E5u);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    eax = word24;
at9901ED:
    ecx = entry - 0x28;
    if (ecx == 0xFFFFFFFEu) goto at990218;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at990201;
    ecx = entry - 0x24;
at990201:
    edi = word14;
    ecx += edi;
    if (esi < ecx) goto at990218;
    enter(c, entry - 0x40, 0xBF6713u, 0x990210u);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    eax = word24;
at990218:
    edi = word2C;
    edi -= esi;
    if (edi == 0) goto at99029D;
    if (edx < 0x10u) goto at9902C5;
    { const u32 result = u32(eax); zero = result == 0; }
    esi = eax;
    if (zero) goto at990253;
at99022F:
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at99023A;
    ecx = entry - 0x24;
at99023A:
    if (ecx > esi) goto at990253;
    { const u32 left = edx, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = eax;
    if (!carry) goto at990249;
    ecx = entry - 0x24;
at990249:
    ebp = word14;
    ecx += ebp;
    if (esi <= ecx) goto at990260;
at990253:
    enter(c, entry - 0x40, 0xBF6713u, 0x990258u);  // LIBCRT_unmatched_00bf6713
    edx = word10;
    eax = word24;
at990260:
    ecx = entry - 0x28;
    if (ecx == 0xFFFFFFFEu) goto at990281;
    if (edx >= 0x10u) goto at990272;
    eax = entry - 0x24;
at990272:
    edx = word14;
    eax += edx;
    if (esi < eax) goto at990281;
    enter(c, entry - 0x40, 0xBF6713u, 0x990281u);  // LIBCRT_unmatched_00bf6713
at990281:
    eax = memory<u32>(ebx + 0x4C);
    word44 = eax;
    word48 = edi;
    word4C = 1;
    word50 = esi;
    enter(c, entry - 0x50, 0xBFB08Bu, 0x99028Eu);
    if (edi != eax) goto at9902CE;
    edx = word10;
    eax = word24;
at99029D:
    if (memory<u8>(ebx + 0x41) == 0) goto at9902D7;
    if (edi != 0) goto at990073;
    word44 = edi;
    word48 = 8;
    ecx = entry - 0x28;
    enter(c, entry - 0x48, 0x98F9A0u, 0x9902B7u);
    goto at99006B;
at9902BC:
    esi = entry - 0x24;
    goto at9901BC;
at9902C5:
    esi = entry - 0x24;
    goto at99022F;
at9902CE:
    ecx = entry - 0x28;
    goto at990175;
at9902D7:
    ecx = entry - 0x28;
at9902DB:
    enter(c, entry - 0x40, 0x4072D0u, 0x9902E0u);  // LegacySboString_Destroy
    edi = word40;
    esi = word3C;
    ebp = word38;
    setLow(eax, 1);
    ebx = word34;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
at9902F5:
    ecx = wordC;
    setLow(eax, 1);
    ebx = word34;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x986480, "auto_scene", "WarningManager_FireEntityKilled", enter_986480},
    {0x98FFE0, "auto_scene", "sub_98FFE0", enter_98FFE0},
};
const bool installed = install(rows);
}  // namespace
}
