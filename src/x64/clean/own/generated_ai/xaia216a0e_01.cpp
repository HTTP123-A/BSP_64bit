// xaia216a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xaia216a0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xaia216a0e {
namespace {
// A216A0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_A216A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word4C = memory<u32>(entry - 0x4C), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::function_A216A0;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg3;
    { const u8 left = memory<u8>(eax + 0x1D), right = 0, result = u8(left - right); zero = result == 0; }
    word58 = ebp;
    word5C = esi;
    ebp = ecx;
    if (zero) goto atA21712;
    word60 = 0x1Bu;
    esi = 0;
    word64 = game::exe::var::text::invalid_map_set_T_iterator;  // "invalid map/set<T> iterator"
    ecx = entry - 0x50;
    word38 = 0xFu;
    word3C = esi;
    part<u8>(word4C, 0) = u8(0);
    enter(c, entry - 0x64, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::ai::function_A216A0 + 0x49);  // CharacterString_AssignCounted
    eax = entry - 0x50;
    word60 = eax;
    ecx = entry - 0x34;
    word4 = esi;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, game::exe::fn::ai::function_A216A0 + 0x5B);  // NativeLegacyLogicError_Construct
    word60 = game::exe::var::rdata::logicErrorThrowInfo;
    ecx = entry - 0x34;
    word64 = ecx;
    word34 = game::exe::var::rdata::logicErrorVtable;
    enter(c, entry - 0x64, game::exe::fn::other::fn_BF6885, game::exe::fn::ai::function_A216A0 + 0x72);
atA21712:
    word60 = ebx;
    ebx = eax;
    word64 = edi;
    ecx = entry + 8;
    word54 = ebx;
    enter(c, entry - 0x64, game::exe::fn::other::fn_A1B130, game::exe::fn::ai::function_A216A0 + 0x83);
    eax = memory<u32>(ebx);
    if (memory<u8>(eax + 0x1D) == 0) goto atA21730;
    edi = memory<u32>(ebx + 8);
    goto atA21748;
atA21730:
    edx = memory<u32>(ebx + 8);
    if (memory<u8>(edx + 0x1D) == 0) goto atA2173D;
    edi = eax;
    goto atA21748;
atA2173D:
    ecx = arg3;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(ecx + 8);
    if (!zero) goto atA217AF;
atA21748:
    { const u8 left = memory<u8>(edi + 0x1D), right = 0, result = u8(left - right); zero = result == 0; }
    esi = memory<u32>(ebx + 4);
    if (!zero) goto atA21754;
    memory<u32>(edi + 4) = esi;
atA21754:
    eax = memory<u32>(ebp + 4);
    if (memory<u32>(eax + 4) != ebx) goto atA21761;
    memory<u32>(eax + 4) = edi;
    goto atA2176C;
atA21761:
    if (memory<u32>(esi) != ebx) goto atA21769;
    memory<u32>(esi) = edi;
    goto atA2176C;
atA21769:
    memory<u32>(esi + 8) = edi;
atA2176C:
    ebx = memory<u32>(ebp + 4);
    eax = memory<u32>(ebx);
    if (eax != word54) goto atA2178A;
    if (memory<u8>(edi + 0x1D) == 0) goto atA21781;
    eax = esi;
    goto atA21788;
atA21781:
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::other::fn_A197A0, game::exe::fn::ai::function_A216A0 + 0xE8);
atA21788:
    memory<u32>(ebx) = eax;
atA2178A:
    ebx = memory<u32>(ebp + 4);
    ecx = word54;
    if (memory<u32>(ebx + 8) != ecx) goto atA21806;
    if (memory<u8>(edi + 0x1D) == 0) goto atA217A3;
    eax = esi;
    memory<u32>(ebx + 8) = eax;
    goto atA21806;
atA217A3:
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::other::fn_A19780, game::exe::fn::ai::function_A216A0 + 0x10A);
    memory<u32>(ebx + 8) = eax;
    goto atA21806;
atA217AF:
    memory<u32>(eax + 4) = ecx;
    edx = memory<u32>(ebx);
    memory<u32>(ecx) = edx;
    if (ecx != memory<u32>(ebx + 8)) goto atA217BF;
    esi = ecx;
    goto atA217D9;
atA217BF:
    { const u8 left = memory<u8>(edi + 0x1D), right = 0, result = u8(left - right); zero = result == 0; }
    esi = memory<u32>(ecx + 4);
    if (!zero) goto atA217CB;
    memory<u32>(edi + 4) = esi;
atA217CB:
    memory<u32>(esi) = edi;
    eax = memory<u32>(ebx + 8);
    memory<u32>(ecx + 8) = eax;
    edx = memory<u32>(ebx + 8);
    memory<u32>(edx + 4) = ecx;
atA217D9:
    eax = memory<u32>(ebp + 4);
    if (memory<u32>(eax + 4) != ebx) goto atA217E6;
    memory<u32>(eax + 4) = ecx;
    goto atA217F4;
atA217E6:
    eax = memory<u32>(ebx + 4);
    if (memory<u32>(eax) != ebx) goto atA217F1;
    memory<u32>(eax) = ecx;
    goto atA217F4;
atA217F1:
    memory<u32>(eax + 8) = ecx;
atA217F4:
    eax = memory<u32>(ebx + 4);
    memory<u32>(ecx + 4) = eax;
    setLow(edx, memory<u8>(ebx + 0x1C));
    setLow(eax, memory<u8>(ecx + 0x1C));
    memory<u8>(ecx + 0x1C) = u8(u8(edx));
    memory<u8>(ebx + 0x1C) = u8(u8(eax));
atA21806:
    eax = word54;
    setLow(ebx, 1);
    if (memory<u8>(eax + 0x1C) != u8(ebx)) goto atA21907;
    ecx = memory<u32>(ebp + 4);
    if (edi == memory<u32>(ecx + 4)) goto atA21904;
atA21821:
    if (memory<u8>(edi + 0x1C) != u8(ebx)) goto atA21904;
    eax = memory<u32>(esi);
    if (edi != eax) goto atA21893;
    eax = memory<u32>(esi + 8);
    if (memory<u8>(eax + 0x1C) != 0) goto atA2184B;
    memory<u8>(eax + 0x1C) = u8(u8(ebx));
    word68 = esi;
    ecx = ebp;
    memory<u8>(esi + 0x1C) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_A1B0D0, game::exe::fn::ai::function_A216A0 + 0x1A8);
    eax = memory<u32>(esi + 8);
atA2184B:
    if (memory<u8>(eax + 0x1D) != 0) goto atA218C3;
    edx = memory<u32>(eax);
    if (memory<u8>(edx + 0x1C) != u8(ebx)) goto atA21860;
    ecx = memory<u32>(eax + 8);
    if (memory<u8>(ecx + 0x1C) == u8(ebx)) goto atA218BF;
atA21860:
    ecx = memory<u32>(eax + 8);
    if (memory<u8>(ecx + 0x1C) != u8(ebx)) goto atA2187A;
    memory<u8>(edx + 0x1C) = u8(u8(ebx));
    word68 = eax;
    ecx = ebp;
    memory<u8>(eax + 0x1C) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_A19200, game::exe::fn::ai::function_A216A0 + 0x1D7);
    eax = memory<u32>(esi + 8);
atA2187A:
    setLow(ecx, memory<u8>(esi + 0x1C));
    memory<u8>(eax + 0x1C) = u8(u8(ecx));
    memory<u8>(esi + 0x1C) = u8(u8(ebx));
    edx = memory<u32>(eax + 8);
    word68 = esi;
    ecx = ebp;
    memory<u8>(edx + 0x1C) = u8(u8(ebx));
    enter(c, entry - 0x68, game::exe::fn::other::fn_A1B0D0, game::exe::fn::ai::function_A216A0 + 0x1F1);
    goto atA21904;
atA21893:
    if (memory<u8>(eax + 0x1C) != 0) goto atA218AA;
    memory<u8>(eax + 0x1C) = u8(u8(ebx));
    word68 = esi;
    ecx = ebp;
    memory<u8>(esi + 0x1C) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_A19200, game::exe::fn::ai::function_A216A0 + 0x208);
    eax = memory<u32>(esi);
atA218AA:
    if (memory<u8>(eax + 0x1D) != 0) goto atA218C3;
    edx = memory<u32>(eax + 8);
    if (memory<u8>(edx + 0x1C) != u8(ebx)) goto atA218D6;
    ecx = memory<u32>(eax);
    if (memory<u8>(ecx + 0x1C) != u8(ebx)) goto atA218D6;
atA218BF:
    memory<u8>(eax + 0x1C) = u8(0);
atA218C3:
    edx = memory<u32>(ebp + 4);
    edi = esi;
    { const u32 left = edi, right = memory<u32>(edx + 4), result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(esi + 4);
    if (!zero) goto atA21821;
    goto atA21904;
atA218D6:
    ecx = memory<u32>(eax);
    if (memory<u8>(ecx + 0x1C) != u8(ebx)) goto atA218EE;
    memory<u8>(edx + 0x1C) = u8(u8(ebx));
    word68 = eax;
    ecx = ebp;
    memory<u8>(eax + 0x1C) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_A1B0D0, game::exe::fn::ai::function_A216A0 + 0x24C);
    eax = memory<u32>(esi);
atA218EE:
    setLow(ecx, memory<u8>(esi + 0x1C));
    memory<u8>(eax + 0x1C) = u8(u8(ecx));
    memory<u8>(esi + 0x1C) = u8(u8(ebx));
    edx = memory<u32>(eax);
    word68 = esi;
    ecx = ebp;
    memory<u8>(edx + 0x1C) = u8(u8(ebx));
    enter(c, entry - 0x68, game::exe::fn::other::fn_A19200, game::exe::fn::ai::function_A216A0 + 0x264);
atA21904:
    memory<u8>(edi + 0x1C) = u8(u8(ebx));
atA21907:
    ecx = word54;
    ecx += 0x10u;
    enter(c, entry - 0x64, game::exe::fn::other::fn_A16B60, game::exe::fn::ai::function_A216A0 + 0x273);
    eax = word54;
    word68 = eax;
    enter(c, entry - 0x68, game::exe::fn::ship::deleteSlot, game::exe::fn::ai::function_A216A0 + 0x27D);  // _free
    eax = memory<u32>(ebp + 8);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    edi = word64;
    ebx = word60;
    if (carry || zero) goto atA2192F;
    eax += 0xFFFFFFFFu;
    memory<u32>(ebp + 8) = eax;
atA2192F:
    ecx = arg2;
    eax = arg1;
    edx = arg3;
    memory<u32>(eax) = ecx;
    ecx = wordC;
    esi = word5C;
    memory<u32>(eax + 4) = edx;
    ebp = word58;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}


// A21960
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_A21960(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word4C = memory<u32>(entry - 0x4C), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::function_A21960;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg3;
    { const u8 left = memory<u8>(eax + 0x1D), right = 0, result = u8(left - right); zero = result == 0; }
    word58 = ebp;
    word5C = esi;
    ebp = ecx;
    if (zero) goto atA219D2;
    word60 = 0x1Bu;
    esi = 0;
    word64 = game::exe::var::text::invalid_map_set_T_iterator;  // "invalid map/set<T> iterator"
    ecx = entry - 0x50;
    word38 = 0xFu;
    word3C = esi;
    part<u8>(word4C, 0) = u8(0);
    enter(c, entry - 0x64, game::exe::fn::other::BSP_CharacterString_AssignCounted, game::exe::fn::ai::function_A21960 + 0x49);  // CharacterString_AssignCounted
    eax = entry - 0x50;
    word60 = eax;
    ecx = entry - 0x34;
    word4 = esi;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, game::exe::fn::ai::function_A21960 + 0x5B);  // NativeLegacyLogicError_Construct
    word60 = game::exe::var::rdata::logicErrorThrowInfo;
    ecx = entry - 0x34;
    word64 = ecx;
    word34 = game::exe::var::rdata::logicErrorVtable;
    enter(c, entry - 0x64, game::exe::fn::other::fn_BF6885, game::exe::fn::ai::function_A21960 + 0x72);
atA219D2:
    word60 = ebx;
    ebx = eax;
    word64 = edi;
    ecx = entry + 8;
    word54 = ebx;
    enter(c, entry - 0x64, game::exe::fn::other::fn_A1B360, game::exe::fn::ai::function_A21960 + 0x83);
    eax = memory<u32>(ebx);
    if (memory<u8>(eax + 0x1D) == 0) goto atA219F0;
    edi = memory<u32>(ebx + 8);
    goto atA21A08;
atA219F0:
    edx = memory<u32>(ebx + 8);
    if (memory<u8>(edx + 0x1D) == 0) goto atA219FD;
    edi = eax;
    goto atA21A08;
atA219FD:
    ecx = arg3;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(ecx + 8);
    if (!zero) goto atA21A6F;
atA21A08:
    { const u8 left = memory<u8>(edi + 0x1D), right = 0, result = u8(left - right); zero = result == 0; }
    esi = memory<u32>(ebx + 4);
    if (!zero) goto atA21A14;
    memory<u32>(edi + 4) = esi;
atA21A14:
    eax = memory<u32>(ebp + 4);
    if (memory<u32>(eax + 4) != ebx) goto atA21A21;
    memory<u32>(eax + 4) = edi;
    goto atA21A2C;
atA21A21:
    if (memory<u32>(esi) != ebx) goto atA21A29;
    memory<u32>(esi) = edi;
    goto atA21A2C;
atA21A29:
    memory<u32>(esi + 8) = edi;
atA21A2C:
    ebx = memory<u32>(ebp + 4);
    eax = memory<u32>(ebx);
    if (eax != word54) goto atA21A4A;
    if (memory<u8>(edi + 0x1D) == 0) goto atA21A41;
    eax = esi;
    goto atA21A48;
atA21A41:
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::other::fn_A198A0, game::exe::fn::ai::function_A21960 + 0xE8);
atA21A48:
    memory<u32>(ebx) = eax;
atA21A4A:
    ebx = memory<u32>(ebp + 4);
    ecx = word54;
    if (memory<u32>(ebx + 8) != ecx) goto atA21AC6;
    if (memory<u8>(edi + 0x1D) == 0) goto atA21A63;
    eax = esi;
    memory<u32>(ebx + 8) = eax;
    goto atA21AC6;
atA21A63:
    ecx = edi;
    enter(c, entry - 0x64, game::exe::fn::other::fn_A19880, game::exe::fn::ai::function_A21960 + 0x10A);
    memory<u32>(ebx + 8) = eax;
    goto atA21AC6;
atA21A6F:
    memory<u32>(eax + 4) = ecx;
    edx = memory<u32>(ebx);
    memory<u32>(ecx) = edx;
    if (ecx != memory<u32>(ebx + 8)) goto atA21A7F;
    esi = ecx;
    goto atA21A99;
atA21A7F:
    { const u8 left = memory<u8>(edi + 0x1D), right = 0, result = u8(left - right); zero = result == 0; }
    esi = memory<u32>(ecx + 4);
    if (!zero) goto atA21A8B;
    memory<u32>(edi + 4) = esi;
atA21A8B:
    memory<u32>(esi) = edi;
    eax = memory<u32>(ebx + 8);
    memory<u32>(ecx + 8) = eax;
    edx = memory<u32>(ebx + 8);
    memory<u32>(edx + 4) = ecx;
atA21A99:
    eax = memory<u32>(ebp + 4);
    if (memory<u32>(eax + 4) != ebx) goto atA21AA6;
    memory<u32>(eax + 4) = ecx;
    goto atA21AB4;
atA21AA6:
    eax = memory<u32>(ebx + 4);
    if (memory<u32>(eax) != ebx) goto atA21AB1;
    memory<u32>(eax) = ecx;
    goto atA21AB4;
atA21AB1:
    memory<u32>(eax + 8) = ecx;
atA21AB4:
    eax = memory<u32>(ebx + 4);
    memory<u32>(ecx + 4) = eax;
    setLow(edx, memory<u8>(ebx + 0x1C));
    setLow(eax, memory<u8>(ecx + 0x1C));
    memory<u8>(ecx + 0x1C) = u8(u8(edx));
    memory<u8>(ebx + 0x1C) = u8(u8(eax));
atA21AC6:
    eax = word54;
    setLow(ebx, 1);
    if (memory<u8>(eax + 0x1C) != u8(ebx)) goto atA21BC7;
    ecx = memory<u32>(ebp + 4);
    if (edi == memory<u32>(ecx + 4)) goto atA21BC4;
atA21AE1:
    if (memory<u8>(edi + 0x1C) != u8(ebx)) goto atA21BC4;
    eax = memory<u32>(esi);
    if (edi != eax) goto atA21B53;
    eax = memory<u32>(esi + 8);
    if (memory<u8>(eax + 0x1C) != 0) goto atA21B0B;
    memory<u8>(eax + 0x1C) = u8(u8(ebx));
    word68 = esi;
    ecx = ebp;
    memory<u8>(esi + 0x1C) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_A1B2E0, game::exe::fn::ai::function_A21960 + 0x1A8);
    eax = memory<u32>(esi + 8);
atA21B0B:
    if (memory<u8>(eax + 0x1D) != 0) goto atA21B83;
    edx = memory<u32>(eax);
    if (memory<u8>(edx + 0x1C) != u8(ebx)) goto atA21B20;
    ecx = memory<u32>(eax + 8);
    if (memory<u8>(ecx + 0x1C) == u8(ebx)) goto atA21B7F;
atA21B20:
    ecx = memory<u32>(eax + 8);
    if (memory<u8>(ecx + 0x1C) != u8(ebx)) goto atA21B3A;
    memory<u8>(edx + 0x1C) = u8(u8(ebx));
    word68 = eax;
    ecx = ebp;
    memory<u8>(eax + 0x1C) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_A19410, game::exe::fn::ai::function_A21960 + 0x1D7);
    eax = memory<u32>(esi + 8);
atA21B3A:
    setLow(ecx, memory<u8>(esi + 0x1C));
    memory<u8>(eax + 0x1C) = u8(u8(ecx));
    memory<u8>(esi + 0x1C) = u8(u8(ebx));
    edx = memory<u32>(eax + 8);
    word68 = esi;
    ecx = ebp;
    memory<u8>(edx + 0x1C) = u8(u8(ebx));
    enter(c, entry - 0x68, game::exe::fn::other::fn_A1B2E0, game::exe::fn::ai::function_A21960 + 0x1F1);
    goto atA21BC4;
atA21B53:
    if (memory<u8>(eax + 0x1C) != 0) goto atA21B6A;
    memory<u8>(eax + 0x1C) = u8(u8(ebx));
    word68 = esi;
    ecx = ebp;
    memory<u8>(esi + 0x1C) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_A19410, game::exe::fn::ai::function_A21960 + 0x208);
    eax = memory<u32>(esi);
atA21B6A:
    if (memory<u8>(eax + 0x1D) != 0) goto atA21B83;
    edx = memory<u32>(eax + 8);
    if (memory<u8>(edx + 0x1C) != u8(ebx)) goto atA21B96;
    ecx = memory<u32>(eax);
    if (memory<u8>(ecx + 0x1C) != u8(ebx)) goto atA21B96;
atA21B7F:
    memory<u8>(eax + 0x1C) = u8(0);
atA21B83:
    edx = memory<u32>(ebp + 4);
    edi = esi;
    { const u32 left = edi, right = memory<u32>(edx + 4), result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(esi + 4);
    if (!zero) goto atA21AE1;
    goto atA21BC4;
atA21B96:
    ecx = memory<u32>(eax);
    if (memory<u8>(ecx + 0x1C) != u8(ebx)) goto atA21BAE;
    memory<u8>(edx + 0x1C) = u8(u8(ebx));
    word68 = eax;
    ecx = ebp;
    memory<u8>(eax + 0x1C) = u8(0);
    enter(c, entry - 0x68, game::exe::fn::other::fn_A1B2E0, game::exe::fn::ai::function_A21960 + 0x24C);
    eax = memory<u32>(esi);
atA21BAE:
    setLow(ecx, memory<u8>(esi + 0x1C));
    memory<u8>(eax + 0x1C) = u8(u8(ecx));
    memory<u8>(esi + 0x1C) = u8(u8(ebx));
    edx = memory<u32>(eax);
    word68 = esi;
    ecx = ebp;
    memory<u8>(edx + 0x1C) = u8(u8(ebx));
    enter(c, entry - 0x68, game::exe::fn::other::fn_A19410, game::exe::fn::ai::function_A21960 + 0x264);
atA21BC4:
    memory<u8>(edi + 0x1C) = u8(u8(ebx));
atA21BC7:
    ecx = word54;
    ecx += 0x10u;
    enter(c, entry - 0x64, game::exe::fn::other::fn_A16B60, game::exe::fn::ai::function_A21960 + 0x273);
    eax = word54;
    word68 = eax;
    enter(c, entry - 0x68, game::exe::fn::ship::deleteSlot, game::exe::fn::ai::function_A21960 + 0x27D);  // _free
    eax = memory<u32>(ebp + 8);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    edi = word64;
    ebx = word60;
    if (carry || zero) goto atA21BEF;
    eax += 0xFFFFFFFFu;
    memory<u32>(ebp + 8) = eax;
atA21BEF:
    ecx = arg2;
    eax = arg1;
    edx = arg3;
    memory<u32>(eax) = ecx;
    ecx = wordC;
    esi = word5C;
    memory<u32>(eax + 4) = edx;
    ebp = word58;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}


// A21C20
void function_A21C20(s32 value, Object_10* object) {
    if (object->field_1D == 0) {
        Object_11* child_02{};
        for (;;) {
            exe::function_A21C20(value, object->field_8);
            auto* child_14 = object->field_14.get();
            auto* child_0 = child_14->field_0.get();
            auto* child_03 = object->field_0.get();
            child_14->field_0.address = addressOf(child_14);
            auto* child_142 = object->field_14.get();
            child_142->field_4.address = addressOf(child_142);
            object->field_18 = 0;
            if (child_0 != object->field_14.get()) {
                for (;;) {
                    child_02 = child_0->field_0.get();
                    exe::free(child_0);
                    if (child_02 == object->field_14.get()) break;
                    child_0 = child_02;
                }
            }
            exe::free(object->field_14);
            object->field_14.address = 0;
            exe::free(object);
            if (child_03->field_1D != 0) break;
            object = child_03;
        }
    }
}

// A21D90
Object_12* function_A21D90(Object_12* self, Object_12* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 5;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 5) : 0u;
                if (value <= value2) {
                    exe::function_A025A0(value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = (object->field_8 - value_43 >> 5) * 32 + self->field_4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 5) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 5 : 0;
                    const s32 value6 = value5 * 32 + value_4;
                    exe::function_A025A0(value_4, value6, value_42);
                    self->field_8 = exe::function_A1DAC0(self, value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 5 : 0;
                if (exe::function_A05480(self, value7)) {
                    self->field_8 = exe::function_A1DAC0(self, object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_A1F9C0(self);
    }
    return self;
}

// A22D10
void* function_A22D10(Object_13* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_14 part; u8 rest[4]; } local_{};
    Object_14& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0.0f;
        auto* result = exe::function_A21FB0(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// A22F60
void* function_A22F60(Object_17* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_31 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_31 == 0);
    }
    struct { Object_18 part; u8 rest[28]; } local_{};
    Object_18& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_28 = *to;
        local.field_8 = 0;
        local.field_C = 0;
        local.field_10 = 0;
        local.field_14 = 0;
        local.field_18 = 0;
        local.field_1C = 0;
        local.field_20 = 0;
        local.field_24 = 0;
        std::memcpy(&local.field_2C, &local.field_8, 32u);
        auto* result = exe::function_A223E0(self, &local, self, child_4, &local.field_28);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// A23320
void function_A23320(s32 value, s32 extra, u32, u32) {
    Object_21* object = pointer<Object_21>(value + 36);
    for (; value != extra; value += 52) {
        const s32 value_0 = object->field_0;
        if (value_0 != 0) exe::free(value_0);
        object->field_0 = 0;
        object->field_4 = 0;
        object->field_8 = 0;
        object = advance(object, 52);
    }
}

// A23360
Object_22* function_A23360(Object_22* self, Object_23* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    exe::function_A21D90(&self->field_20, &object->field_20);
    self->field_20.field_10 = object->field_20.field_10;
    return self;
}

// A233F0
// to polish: 8 places without a name
Object_25* function_A233F0(Object_24* object, Object_24* object2, Object_25* object3) {
    if (object != object2) {
        auto* object4 = as<Object_26>(advance(object3, 12));
        auto* object5 = as<Object_27>(advance(object2, 12));
        do {
            at<s32>(object3, -52) = at<s32>(object2, -52);
            at<float>(object4, -60) = at<float>(object5, -60);
            object5 = advance(object5, -52);
            object4 = advance(object4, -52);
            at<float>(object4, -4) = at<float>(object5, -4);
            object2 += -13;
            object3 += -13;
            object4->field_0 = object5->field_0;
            object4->field_4 = object5->field_4;
            object4->field_8 = object5->field_8;
            object4->field_C = object5->field_C;
            object4->field_10 = object5->field_10;
            exe::function_A21D90(&object4->field_14, &object5->field_14);
            object4->field_14.field_10 = object5->field_14.field_10;
        } while (object2 != object);
    }
    return object3;
}

// A23470
void function_A23470(Object_22* self, Object_23* object) {
    const s32 value_0 = self->field_0;
    const float x_4 = self->field_4;
    const float x_8 = self->field_8;
    const float x_C = self->field_C;
    const float x_10 = self->field_10;
    const float x_14 = self->field_14;
    const float x_18 = self->field_18;
    const float x_1C = self->field_1C;
    Object_12 local{};
    exe::function_A214F0(&local, &self->field_20);
    local.field_10 = self->field_20.field_10;
    exe::function_A23360(self, object);
    object->field_0 = value_0;
    object->field_4 = x_4;
    object->field_8 = x_8;
    object->field_C = x_C;
    object->field_10 = x_10;
    object->field_14 = x_14;
    object->field_18 = x_18;
    object->field_1C = x_1C;
    exe::function_A21D90(&object->field_20, &local);
    const s32 value_4 = local.field_4;
    object->field_20.field_10 = local.field_10;
    if (value_4 != 0) exe::free(value_4);
}

// A235A0
// to polish: 3 places without a name
void function_A235A0(Object_28* self, s32 extra, s32 arg1, s32 arg2, float x3, float x4, float x5, float x6, float x7, float x8, float x9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    Object_12& local = argumentObject<Object_12>(10);
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31) >> 1;
    bool leave = false;
    if (arg1 < extra) {
        for (;;) {
            const s32 value3 = value2 * 52;
            auto* object = as<Object_30>(&self->items_0[value3]);
            if (!(at<float>(self, value3 + 4) > 0.0f) || !(object->field_8 > x4)) break;
            const s32 value4 = extra * 52;
            at<s32>(self, value4) = object->field_0;
            auto* object2 = as<Object_29>(&self->items_0[value4]);
            object2->field_4 = object->field_4;
            object2->field_8 = object->field_8;
            object2->field_C = object->field_C;
            object2->field_10 = object->field_10;
            object2->field_14 = object->field_14;
            object2->field_18 = object->field_18;
            object2->field_1C = object->field_1C;
            exe::function_A21D90(&object2->field_20, &object->field_20);
            const s32 value5 = value2 - 1;
            object2->field_20.field_10 = object->field_20.field_10;
            const s32 value6 = value5 - (value5 >> 31) >> 1;
            if (arg1 >= value2) {
                leave = true;
                break;
            }
            extra = value2;
            value2 = value6;
        }
    }
    if (!leave) value2 = extra;
    auto* object3 = as<Object_31>(advance(self, value2 * 52));
    object3->field_0 = arg2;
    object3->field_4 = x3;
    object3->field_8 = x4;
    object3->field_C = x5;
    object3->field_10 = x6;
    object3->field_14 = x7;
    object3->field_18 = x8;
    object3->field_1C = x9;
    exe::function_A21D90(&object3->field_20, &local);
    const s32 value_4 = local.field_4;
    object3->field_20.field_10 = local.field_10;
    if (value_4 != 0) exe::free(value_4);
}

// A24B10
// to polish: 4 places without a name
void function_A24B10(Object_32* object, Object_32* object2, Object_33* object3) {
    auto* object4 = as<Object_12>(advance(object3, 32));
    auto* object5 = as<Object_34>(advance(object, 12));
    while (object != object2) {
        object->field_0 = object3->field_0;
        at<float>(object5, -8) = object3->field_4;
        at<float>(object5, -4) = object3->field_8;
        object5->field_0 = object3->field_C;
        object5->field_4 = object3->field_10;
        object5->field_8 = object3->field_14;
        object5->field_C = object3->field_18;
        object5->field_10 = object3->field_1C;
        exe::function_A21D90(&object5->field_14, object4);
        object = advance(object, 52);
        object5->field_14.field_10 = object3->field_30;
        object5 = advance(object5, 52);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_A216A0), "auto_ai", "function_A216A0", enter_A216A0},
    {EXE_ROW(fn::ai::function_A21960), "auto_ai", "function_A21960", enter_A21960},
    {EXE_ROW(fn::AI::fn_A21C20), "auto_ai", "function_A21C20", GAME_MEMBER(function_A21C20)},
    {EXE_ROW(fn::AI::fn_A21D90), "auto_ai", "function_A21D90", GAME_MEMBER(function_A21D90)},
    {EXE_ROW(fn::ai::function_A22D10), "auto_ai", "function_A22D10", GAME_MEMBER(function_A22D10)},
    {EXE_ROW(fn::ai::function_A22F60), "auto_ai", "function_A22F60", GAME_MEMBER(function_A22F60)},
    {EXE_ROW(fn::AI::fn_A23320), "auto_ai", "function_A23320", GAME_REGISTERS(function_A23320)},
    {EXE_ROW(fn::AI::fn_A23360), "auto_ai", "function_A23360", GAME_MEMBER(function_A23360)},
    {EXE_ROW(fn::AI::fn_A233F0), "auto_ai", "function_A233F0", GAME_CDECL(function_A233F0)},
    {EXE_ROW(fn::AI::fn_A23470), "auto_ai", "function_A23470", GAME_REGISTERS(function_A23470)},
    {EXE_ROW(fn::AI::fn_A235A0), "auto_ai", "function_A235A0", GAME_REGISTERS(function_A235A0)},
    {EXE_ROW(fn::AI::fn_A24B10), "auto_ai", "function_A24B10", GAME_CDECL(function_A24B10)},
};
extern "C" const x32::Fn k3a_00A21C20 = GAME_MEMBER(function_A21C20); extern "C" void k3_00A21C20(x32::Cpu& c) { k3a_00A21C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A21D90 = GAME_MEMBER(function_A21D90); extern "C" void k3_00A21D90(x32::Cpu& c) { k3a_00A21D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A23320 = GAME_REGISTERS(function_A23320); extern "C" void k3_00A23320(x32::Cpu& c) { k3a_00A23320(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A23360 = GAME_MEMBER(function_A23360); extern "C" void k3_00A23360(x32::Cpu& c) { k3a_00A23360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A233F0 = GAME_CDECL(function_A233F0); extern "C" void k3_00A233F0(x32::Cpu& c) { k3a_00A233F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A23470 = GAME_REGISTERS(function_A23470); extern "C" void k3_00A23470(x32::Cpu& c) { k3a_00A23470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A235A0 = GAME_REGISTERS(function_A235A0); extern "C" void k3_00A235A0(x32::Cpu& c) { k3a_00A235A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A24B10 = GAME_CDECL(function_A24B10); extern "C" void k3_00A24B10(x32::Cpu& c) { k3a_00A24B10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
