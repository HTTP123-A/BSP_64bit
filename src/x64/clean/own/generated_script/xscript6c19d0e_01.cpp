// xscript6c19d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6c19d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript6c19d0e {
namespace {
// 6C19D0
// to be polished: plain form, because: plain form asked for
void enter_6C19D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = 0xC81178u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word30 = ebx;
    word34 = ebp;
    word38 = esi;
    esi = arg1;
    word3C = edi;
    edi = ecx;
    if (memory<u32>(edi + 0x18) == 0) goto at6C1AA0;
    eax = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF87B4u;  // "readySlots"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    arg1 = (entry - 0x44);
    enter(c, entry - 0x44, edx, 0x6C1A1Bu);
    eax = memory<u32>(edi + 0x14);
    ebx = memory<u32>(eax);
    ebp = edi + 0x10;
    arg1 = 0;
    goto at6C1A30;
at6C1A30:
    { const u32 left = ebp, right = ebp, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(ebp + 4);
    word20 = eax;
    if (zero) goto at6C1A40;
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C1A40u);  // LIBCRT_unmatched_00bf6713
at6C1A40:
    if (ebx == word20) goto at6C1A97;
    if (ebx != memory<u32>(ebp + 4)) goto at6C1A50;
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C1A50u);  // LIBCRT_unmatched_00bf6713
at6C1A50:
    ecx = memory<u32>(ebx + 8);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    ecx = arg1;
    memory<u32>(eax) = 1;
    word2C = (entry - 0x44);
    eax = (entry - 0x4C);
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    word2C = (entry - 0x4C);
    enter(c, entry - 0x4C, eax, 0x6C1A84u);
    if (ebx != memory<u32>(ebp + 4)) goto at6C1A8E;
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C1A8Eu);  // LIBCRT_unmatched_00bf6713
at6C1A8E:
    ebx = memory<u32>(ebx);
    arg1 += 1;
    goto at6C1A30;
at6C1A97:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, entry - 0x3C, eax, 0x6C1AA0u);
at6C1AA0:
    ebx = memory<u32>(edi + 4);
    { const u32 result = u32(ebx); zero = result == 0; }
    arg1 = ebx;
    word24 = 0xCE37FCu;
    word20 = ebx;
    if (zero) goto at6C1AC2;
    word40 = ebx;
    enter(c, entry - 0x40, memory<u32>(0xCE2218u), 0x6C1ABEu);
    memory<u32>(ebx + 0x18) += 1;
at6C1AC2:
    { const u32 left = memory<u32>(edi + 0x9C), right = 0, result = u32(left - right); zero = result == 0; }
    word4 = 0;
    if (zero) goto at6C1BC0;
    eax = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF87A0u;  // "landingSquadrons"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    word2C = (entry - 0x44);
    enter(c, entry - 0x44, eax, 0x6C1AF6u);
    ebp = memory<u32>(edi + 0x98);
    eax = memory<u32>(edi + 0x9C);
    ecx = eax + eax * 4;
    edx = ebp;
    eax = edx + ecx * 4;
    ebx = 0;
    if (ebp == eax) goto at6C1BB3;
at6C1B14:
    eax = (entry - 0x44);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    word2C = (entry - 0x44);
    enter(c, entry - 0x44, eax, 0x6C1B2Fu);
    ecx = memory<u32>(ebp);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 4;
    edx = memory<u32>(esi);
    word2C = (entry - 0x44);
    eax = 0xCF8794u;  // "squadronID"
    word48 = eax;
    eax = 0;
    word4C = eax;
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    enter(c, entry - 0x4C, eax, 0x6C1B56u);
    ecx = memory<u32>(ebp + 8);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    word2C = (entry - 0x44);
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF8788u;  // "waitingPos"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    word2C = (entry - 0x4C);
    enter(c, entry - 0x4C, eax, 0x6C1B8Au);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, entry - 0x3C, eax, 0x6C1B93u);
    eax = memory<u32>(edi + 0x9C);
    edx = memory<u32>(edi + 0x98);
    ecx = eax + eax * 4;
    ebp += 0x14u;
    eax = edx + ecx * 4;
    ebx += 1;
    if (ebp != eax) goto at6C1B14;
at6C1BB3:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, entry - 0x3C, eax, 0x6C1BBCu);
    ebx = arg1;
at6C1BC0:
    if (ebx == 0) goto at6C1BCF;
    memory<u32>(ebx + 0x18) += 0xFFFFFFFFu;
    word40 = ebx;
    enter(c, entry - 0x40, memory<u32>(0xCE2210u), 0x6C1BCFu);
at6C1BCF:
    ebx = memory<u32>(edi + 8);
    { const u32 result = u32(ebx); zero = result == 0; }
    word2C = ebx;
    word24 = 0xCE37FCu;
    word20 = ebx;
    if (zero) goto at6C1BF1;
    word40 = ebx;
    enter(c, entry - 0x40, memory<u32>(0xCE2218u), 0x6C1BEDu);
    memory<u32>(ebx + 0x18) += 1;
at6C1BF1:
    eax = memory<u32>(edi + 0xA8);
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 1;
    if (zero) goto at6C1F15;
    ecx = memory<u32>(edi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    ecx = edx;
    ecx = ecx >> 31;
    ecx += edx;
    if (ecx == 0) goto at6C1F15;
    eax = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF8778u;  // "landingPlanes"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    arg1 = (entry - 0x44);
    enter(c, entry - 0x44, eax, 0x6C1C45u);
    ebx = 0;
    ebp = 0;
at6C1C50:
    eax = memory<u32>(edi + 0xA8);
    if (eax == 0) goto at6C1F08;
    ecx = memory<u32>(edi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx >= eax) goto at6C1F08;
    eax = (entry - 0x44);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    arg1 = (entry - 0x44);
    enter(c, entry - 0x44, eax, 0x6C1C9Au);
    eax = memory<u32>(edi + 0xA8);
    if (eax == 0) goto at6C1CC1;
    ecx = memory<u32>(edi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at6C1CC6;
at6C1CC1:
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C1CC6u);  // LIBCRT_unmatched_00bf6713
at6C1CC6:
    eax = memory<u32>(edi + 0xA8);
    eax += ebp;
    eax = memory<u32>(eax);
    ecx = (entry - 0x44);
    memory<u32>(ecx + 4) = eax;
    arg1 = (entry - 0x44);
    eax = 0xCF8770u;  // "planeID"
    edx = 0;
    memory<u32>(ecx) = 4;
    word48 = eax;
    eax = memory<u32>(esi);
    word4C = edx;
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, entry - 0x4C, edx, 0x6C1CF4u);
    eax = memory<u32>(edi + 0xA8);
    if (eax == 0) goto at6C1D1B;
    ecx = memory<u32>(edi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at6C1D20;
at6C1D1B:
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C1D20u);  // LIBCRT_unmatched_00bf6713
at6C1D20:
    eax = memory<u32>(edi + 0xA8);
    { const u32 bits = memory<u32>(eax + ebp + 4); x0 = {}; x0.u[0] = bits; }
    eax += ebp;
    eax = (entry - 0x44);
    arg1 = (entry - 0x44);
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF8764u;  // "distance"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    arg1 = (entry - 0x4C);
    enter(c, entry - 0x4C, edx, 0x6C1D61u);
    eax = memory<u32>(edi + 0xA8);
    if (eax == 0) goto at6C1D88;
    ecx = memory<u32>(edi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at6C1D8D;
at6C1D88:
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C1D8Du);  // LIBCRT_unmatched_00bf6713
at6C1D8D:
    eax = memory<u32>(edi + 0xA8);
    { const u32 bits = memory<u32>(eax + ebp + 8); x0 = {}; x0.u[0] = bits; }
    eax += ebp;
    eax = (entry - 0x44);
    arg1 = (entry - 0x44);
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF8758u;  // "speedmul"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    arg1 = (entry - 0x4C);
    enter(c, entry - 0x4C, edx, 0x6C1DCEu);
    eax = memory<u32>(edi + 0xA8);
    if (eax == 0) goto at6C1DF5;
    ecx = memory<u32>(edi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at6C1DFA;
at6C1DF5:
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C1DFAu);  // LIBCRT_unmatched_00bf6713
at6C1DFA:
    eax = memory<u32>(edi + 0xA8);
    eax += ebp;
    setLow(eax, memory<u8>(eax + 0xD));
    ecx = (entry - 0x44);
    memory<u8>(ecx + 4) = u8(u8(eax));
    arg1 = (entry - 0x44);
    memory<u32>(ecx) = 3;
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF874Cu;  // "leftside"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    arg1 = (entry - 0x4C);
    enter(c, entry - 0x4C, edx, 0x6C1E36u);
    eax = memory<u32>(edi + 0xA8);
    if (eax == 0) goto at6C1E5D;
    ecx = memory<u32>(edi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at6C1E62;
at6C1E5D:
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C1E62u);  // LIBCRT_unmatched_00bf6713
at6C1E62:
    eax = memory<u32>(edi + 0xA8);
    eax += ebp;
    setLow(eax, memory<u8>(eax + 0xC));
    ecx = (entry - 0x44);
    memory<u8>(ecx + 4) = u8(u8(eax));
    arg1 = (entry - 0x44);
    memory<u32>(ecx) = 3;
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF8744u;  // "abort"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    arg1 = (entry - 0x4C);
    enter(c, entry - 0x4C, edx, 0x6C1E9Eu);
    eax = memory<u32>(edi + 0xA8);
    if (eax == 0) goto at6C1EC5;
    ecx = memory<u32>(edi + 0xAC);
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx < eax) goto at6C1ECA;
at6C1EC5:
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C1ECAu);  // LIBCRT_unmatched_00bf6713
at6C1ECA:
    eax = memory<u32>(edi + 0xA8);
    edx = memory<u32>(eax + ebp + 0x10);
    eax = (entry - 0x44);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edx;
    edx = memory<u32>(esi);
    eax = 0xCE7324u;  // "state"
    ecx = 0;
    word48 = eax;
    eax = memory<u32>(edx + 0xC);
    word4C = ecx;
    ecx = esi;
    enter(c, entry - 0x4C, eax, 0x6C1EF4u);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, entry - 0x3C, eax, 0x6C1EFDu);
    ebx += 1;
    ebp += 0x14u;
    goto at6C1C50;
at6C1F08:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, entry - 0x3C, eax, 0x6C1F11u);
    ebx = word2C;
at6C1F15:
    eax |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx); zero = result == 0; }
    word4 = eax;
    if (zero) goto at6C1F2A;
    memory<u32>(ebx + 0x18) += eax;
    word40 = ebx;
    enter(c, entry - 0x40, memory<u32>(0xCE2210u), 0x6C1F2Au);
at6C1F2A:
    ecx = memory<u32>(edi + 0x38);
    eax = (entry - 0x44);
    arg1 = (entry - 0x44);
    edx = 0;
    ebx = 0xCF8730u;  // "launchingSquadronID"
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 4;
    eax = memory<u32>(esi);
    word48 = ebx;
    word4C = edx;
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, entry - 0x4C, edx, 0x6C1F51u);
    ecx = memory<u32>(edi + 0x58);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    arg1 = (entry - 0x44);
    memory<u32>(eax) = 1;
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF8720u;  // "maxInAirPlanes"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    arg1 = (entry - 0x4C);
    enter(c, entry - 0x4C, edx, 0x6C1F85u);
    setLow(eax, memory<u8>(edi + 0x1C));
    part<u8>(word28, 0) = u8(u8(eax));
    eax = entry - 0x24;
    ebx = 3;
    word40 = eax;
    ecx = entry - 0x2C;
    word24 = ebx;
    part<u8>(word20, 0) = u8(0);
    word2C = ebx;
    ebp = 0;
    enter(c, entry - 0x40, 0xBD5680u, 0x6C1FAEu);  // TaggedValue_Equals
    if (u8(eax) != 0) goto at6C1FCC;
    eax = word28;
    ecx = word2C;
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0xC);
    word40 = eax;
    word44 = ecx;
    eax = 0xCF8710u;  // "runwayFailure"
    word48 = eax;
    word4C = ebp;
    ecx = esi;
    enter(c, entry - 0x4C, edx, 0x6C1FCCu);
at6C1FCC:
    setLow(eax, memory<u8>(edi + 0x1D));
    part<u8>(word28, 0) = u8(u8(eax));
    eax = entry - 0x24;
    word24 = ebx;
    word2C = ebx;
    word40 = eax;
    ecx = entry - 0x2C;
    part<u8>(word20, 0) = u8(0);
    ebx = 0;
    ebp = 0xCF8700u;  // "hangarFailure"
    enter(c, entry - 0x40, 0xBD5680u, 0x6C1FF5u);  // TaggedValue_Equals
    if (u8(eax) != 0) goto at6C200E;
    eax = word28;
    ecx = word2C;
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0xC);
    word40 = eax;
    word44 = ecx;
    word48 = ebp;
    word4C = ebx;
    ecx = esi;
    enter(c, entry - 0x4C, edx, 0x6C200Eu);
at6C200E:
    ecx = memory<u32>(edi + 0x20);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    arg1 = (entry - 0x44);
    memory<u32>(eax) = 1;
    eax = (entry - 0x4C);
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = 0xCF86F0u;  // "suppplanetypes"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    arg1 = (entry - 0x4C);
    enter(c, entry - 0x4C, edx, 0x6C203Eu);
    ebx = memory<u32>(edi + 0xC);
    { const u32 result = u32(ebx); zero = result == 0; }
    arg1 = ebx;
    word24 = 0xCE37FCu;
    word20 = ebx;
    if (zero) goto at6C2060;
    word40 = ebx;
    enter(c, entry - 0x40, memory<u32>(0xCE2218u), 0x6C205Cu);
    memory<u32>(ebx + 0x18) += 1;
at6C2060:
    { const u32 left = memory<u32>(edi + 0x50), right = 0, result = u32(left - right); zero = result == 0; }
    word4 = 2;
    if (zero) goto at6C2218;
    eax = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF86E8u;  // "slots"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    word2C = (entry - 0x44);
    enter(c, entry - 0x44, edx, 0x6C2091u);
    eax = memory<u32>(edi + 0x50);
    ebp = memory<u32>(edi + 0x4C);
    eax = eax * 0x58u;
    eax += ebp;
    ebx = 0;
    if (ebp == eax) goto at6C220B;
    word18 = 0xCF8794u;  // "squadronID"
    word10 = 0xCE7324u;  // "state"
    goto at6C20C0;
at6C20C0:
    eax = (entry - 0x44);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    word2C = (entry - 0x44);
    enter(c, entry - 0x44, eax, 0x6C20DBu);
    ecx = memory<u32>(ebp + 4);
    enter(c, entry - 0x3C, 0x95B9C0u, 0x6C20E3u);  // VehicleClass_GetRegistryId
    ecx = (entry - 0x44);
    memory<u32>(ecx + 4) = eax;
    word2C = (entry - 0x44);
    memory<u32>(ecx) = 1;
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF86E0u;  // "classID"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    word2C = (entry - 0x4C);
    enter(c, entry - 0x4C, eax, 0x6C2114u);
    ecx = memory<u32>(ebp + 8);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    word2C = (entry - 0x44);
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF86D8u;  // "count"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    word2C = (entry - 0x4C);
    enter(c, entry - 0x4C, eax, 0x6C2148u);
    ecx = memory<u32>(ebp + 0x10);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    word2C = (entry - 0x44);
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF86CCu;  // "equipment"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    word2C = (entry - 0x4C);
    enter(c, entry - 0x4C, eax, 0x6C217Cu);
    ecx = memory<u32>(ebp + 0x28);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 4;
    eax = word18;
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0xC);
    word2C = (entry - 0x44);
    word48 = eax;
    eax = 0;
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, edx, 0x6C21A2u);
    ecx = memory<u32>(ebp + 0x4C);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 4;
    edx = memory<u32>(esi);
    eax = 0xCF86C0u;  // "targetID"
    word2C = (entry - 0x44);
    word48 = eax;
    eax = 0;
    word4C = eax;
    ecx = esi;
    eax = memory<u32>(edx + 0xC);
    enter(c, entry - 0x4C, eax, 0x6C21C9u);
    ecx = memory<u32>(ebp + 0x2C);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    eax = word10;
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0xC);
    word48 = eax;
    eax = 0;
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, edx, 0x6C21EBu);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, entry - 0x3C, edx, 0x6C21F4u);
    eax = memory<u32>(edi + 0x50);
    eax = eax * 0x58u;
    eax += memory<u32>(edi + 0x4C);
    ebp += 0x58u;
    ebx += 1;
    if (ebp != eax) goto at6C20C0;
at6C220B:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, entry - 0x3C, eax, 0x6C2214u);
    ebx = arg1;
at6C2218:
    eax |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx); zero = result == 0; }
    word4 = eax;
    if (zero) goto at6C222D;
    memory<u32>(ebx + 0x18) += eax;
    word40 = ebx;
    enter(c, entry - 0x40, memory<u32>(0xCE2210u), 0x6C222Du);
at6C222D:
    if (memory<u32>(edi + 0x48) == 0) goto at6C2385;
    eax = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF86B8u;  // "stock"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    arg1 = (entry - 0x44);
    enter(c, entry - 0x44, eax, 0x6C2256u);
    eax = memory<u32>(edi + 0x44);
    ebp = memory<u32>(eax);
    ebx = edi + 0x40;
    arg1 = 0;
at6C2266:
    { const u32 left = ebx, right = ebx, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(ebx + 4);
    word10 = ecx;
    if (zero) goto at6C2276;
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C2276u);  // LIBCRT_unmatched_00bf6713
at6C2276:
    { const u32 left = ebp, right = word10, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (zero) goto at6C237E;
    edx = arg1;
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = edx;
    memory<u32>(eax) = 1;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    word2C = (entry - 0x44);
    enter(c, entry - 0x44, edx, 0x6C229Fu);
    if (ebp != memory<u32>(ebx + 4)) goto at6C22A9;
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C22A9u);  // LIBCRT_unmatched_00bf6713
at6C22A9:
    ecx = memory<u32>(ebp + 8);
    enter(c, entry - 0x3C, 0x95B9C0u, 0x6C22B1u);  // VehicleClass_GetRegistryId
    ecx = (entry - 0x44);
    memory<u32>(ecx + 4) = eax;
    word2C = (entry - 0x44);
    memory<u32>(ecx) = 1;
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF86E0u;  // "classID"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    word2C = (entry - 0x4C);
    enter(c, entry - 0x4C, edx, 0x6C22E2u);
    if (ebp != memory<u32>(ebx + 4)) goto at6C22EC;
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C22ECu);  // LIBCRT_unmatched_00bf6713
at6C22EC:
    ecx = memory<u32>(ebp + 0xC);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    word2C = (entry - 0x44);
    memory<u32>(eax) = 1;
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF86D8u;  // "count"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    word2C = (entry - 0x4C);
    enter(c, entry - 0x4C, edx, 0x6C2320u);
    if (ebp != memory<u32>(ebx + 4)) goto at6C232A;
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C232Au);  // LIBCRT_unmatched_00bf6713
at6C232A:
    ecx = memory<u32>(ebp + 0x10);
    eax = (entry - 0x44);
    memory<u32>(eax + 4) = ecx;
    word2C = (entry - 0x44);
    memory<u32>(eax) = 1;
    eax = (entry - 0x4C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCF86ACu;  // "squadLimit"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    word2C = (entry - 0x4C);
    enter(c, entry - 0x4C, edx, 0x6C235Eu);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, entry - 0x3C, edx, 0x6C2367u);
    if (ebp != memory<u32>(ebx + 4)) goto at6C2371;
    enter(c, entry - 0x3C, 0xBF6713u, 0x6C2371u);  // LIBCRT_unmatched_00bf6713
at6C2371:
    ebp = memory<u32>(ebp);
    arg1 += 1;
    goto at6C2266;
at6C237E:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    enter(c, entry - 0x3C, edx, 0x6C2385u);
at6C2385:
    edx = memory<u32>(esi);
    edi = memory<u32>(edi + 0x3C);
    ecx = 0xCE5890u;  // "traffic"
    eax = 0;
    word40 = ecx;
    word44 = eax;
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, entry - 0x44, eax, 0x6C239Au);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    word40 = esi;
    ecx = edi;
    enter(c, entry - 0x40, eax, 0x6C23A4u);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, entry - 0x3C, eax, 0x6C23ADu);
    ecx = wordC;
    edi = word3C;
    esi = word38;
    ebp = word34;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word30;
    c.esp = entry + 8; return;
}

// 6D0C30
s32 ClassRecordD1A9A0_VSlot14_PositiveThresholds(VehicleClass* self) {
    if (self->field_138 > 1e+01f && self->length > 1e+02f) return 1;
    return 0;
}

// 6D0C60
s32 air_field_reset_slots(AirField* self) {
    return exe::AirOps_ResetSlotsToDeck(&self->hangar);
}

// 6D74B0
void MarkerClasses_ResetLuaTable() {
    exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_MarkerClasses_nil, 0, 0, 2);
}

// 6E00F0
Object_9* BattleshipClass_ReadLuaFields(VehicleClass* self, LuaObject* luaObject) {
    exe::ShipClass_ReadLuaFields(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Battlecruiser), 0);
    self->isHeavyCruiser = booleanOrDefault;
    exe::LuaObject_Destruct(&luaObject2, booleanOrDefault);
    auto* singleton = exe::GameSettings_GetSingleton(0);
    auto* shipTuningBlock = exe::GameplaySettings_GetShipTuningBlock(singleton);
    const s32 value_2C = shipTuningBlock->field_2C;
    self->field_56C = value_2C;
    self->field_568 = value_2C;
    self->field_564 = value_2C;
    self->field_560 = value_2C;
    auto* shipTuningBlock2 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton));
    self->field_570 = shipTuningBlock2->field_28;
    return shipTuningBlock2;
}

// 6E01C0
void BombPlatformClass_ReadLuaFields(BSP* self, LuaObject* luaObject) {
    exe::GunClass_ReadLuaFields(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    self->field_DC = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_LaunchSpeed));
    exe::LuaObject_Destruct(&luaObject3, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    self->field_E0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject4, kText_RepeatTime), 0x3f19999a);
    exe::LuaObject_Destruct(&luaObject4, 0);
    self->field_E4 = 0;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject2, kText_HideAmmo);
    s32 isNil = exe::LuaObject_IsNil(&luaObject2);
    if (u8(isNil) == 0) {
        isNil = exe::LuaObject_GetBoolean(&luaObject2);
        self->field_E4 = u8(isNil);
    }
    exe::LuaObject_Destruct(&luaObject2, isNil);
}

x32::Rep rows[] = {
    {0x6C19D0, "auto_script", "AirOpsBlock_DeclareLuaProperties", enter_6C19D0},
    {0x6D0C30, "auto_script", "ClassRecordD1A9A0_VSlot14_PositiveThresholds", GAME_MEMBER(ClassRecordD1A9A0_VSlot14_PositiveThresholds)},
    {0x6D0C60, "auto_script", "air_field_reset_slots", GAME_MEMBER(air_field_reset_slots)},
    {0x6D74B0, "auto_script", "MarkerClasses_ResetLuaTable", GAME_STDCALL(MarkerClasses_ResetLuaTable)},
    {0x6E00F0, "auto_script", "BattleshipClass_ReadLuaFields", GAME_MEMBER(BattleshipClass_ReadLuaFields)},
    {0x6E01C0, "auto_script", "BombPlatformClass_ReadLuaFields", GAME_MEMBER(BombPlatformClass_ReadLuaFields)},
};
extern "C" const x32::Fn k3a_006D74B0 = GAME_STDCALL(MarkerClasses_ResetLuaTable); extern "C" void k3_006D74B0(x32::Cpu& c) { k3a_006D74B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E01C0 = GAME_MEMBER(BombPlatformClass_ReadLuaFields); extern "C" void k3_006E01C0(x32::Cpu& c) { k3a_006E01C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
