// xcamera_and_input7a91a0c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input7a91a0c_calls.h"
#include "../auto/plain_support.h"

namespace game::xcamera_and_input7a91a0c {
namespace {
// 7A91A0
// to be polished: plain form, because: plain form asked for
void enter_7A91A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    u32 &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74);
    u32 &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84);
    u32 &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94);
    u32 &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4);
    u32 &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4);
    u32 &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4);
    u32 &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4);
    u32 &wordD8 = memory<u32>(entry - 0xD8), &wordDC = memory<u32>(entry - 0xDC);
    wordB4 = ebx;
    wordB8 = ebp;
    ebp = ecx;
    wordBC = esi;
    wordC0 = edi;
    eax = ebp + 0x3AC;
    ebx = ebp + 0x390;
    ecx = 7;
    esi = eax;
    edi = ebx;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    { const u8 left = memory<u8>(ebp + 0x3A8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(ebp + 0x3AF) = u8(0);
    memory<u8>(ebp + 0x3AE) = u8(0);
    memory<u8>(ebp + 0x3AD) = u8(0);
    memory<u8>(eax) = u8(0);
    memory<u8>(ebp + 0x3C6) = u8(0);
    memory<u8>(ebp + 0x3C5) = u8(0);
    memory<u8>(ebp + 0x3C4) = u8(0);
    edi = 1;
    if (!zero) goto at7A9207;
    if (memory<u8>(ebp + 0x3A9) == 0) goto at7A9213;
at7A9207:
    wordC4 = edi;
    ecx = ebp - 0x170;
    enter(c, entry - 0xC4, 0x7A84D0u, 0x7A9213u);  // MovCam_CycleTarget
at7A9213:
    { const u8 left = memory<u8>(ebp + 0x393), right = 0, result = u8(left - right); zero = result == 0; }
    x0 = {};
    esi = 2;
    if (zero) goto at7A9288;
    if (!(x0.f[0] >= memory<float>(ebp + 0x324))) goto at7A9288;
    eax = memory<u32>(ebp + 0x214);
    if (eax == esi) goto at7A923B;
    if (eax != edi) goto at7A9288;
at7A923B:
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    ecx = ebp - 0x170;
    memory<u32>(ebp + 0x324) = x0.u[0];
    enter(c, entry - 0xC0, 0x7A8DA0u, 0x7A9256u);  // MovCam_StepDeckWalk
    if (memory<u32>(ebp + 0x214) != edi) goto at7A9306;
    eax = memory<u32>(ebp + 0x218);
    ecx = eax;
    { const u32 result = u32(ecx & 0x80000001u); ecx = result; zero = result == 0; negative = s32(result) < 0; }
    if (!negative) goto at7A9277;
    --ecx;
    ecx |= 0xFFFFFFFEu;
    { const u32 left = ecx, right = 1, result = u32(left + right); ecx = result; zero = result == 0; }
at7A9277:
    if (!zero) goto at7A9306;
    eax += 1;
    memory<u32>(ebp + 0x218) = eax;
    goto at7A9306;
at7A9288:
    if (memory<u32>(ebp + 0x220) == 0) goto at7A9309;
    { const u32 bits = memory<u32>(ebp + 0x3A0); x1 = {}; x1.u[0] = bits; }
    wordB0 = x1.u[0];
    edx = wordB0;
    { const u32 bits = memory<u32>(ebp + 0x39C); x1 = {}; x1.u[0] = bits; }
    wordB0 = x1.u[0];
    eax = wordB0;
    edx &= 0x7FFFFFFFu;
    eax &= 0x7FFFFFFFu;
    word94 = edx;
    fpu.push(part<float>(word94, 0));
    word98 = eax;
    fpu.push(part<float>(word98, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7A92DE;
    { const u32 bits = word98; x1 = {}; x1.u[0] = bits; }
    goto at7A92E4;
at7A92DE:
    { const u32 bits = word94; x1 = {}; x1.u[0] = bits; }
at7A92E4:
    if (!(x1.f[0] > x0.f[0])) goto at7A9309;
    eax = memory<u32>(ebp + 0x214);
    if (eax == edi) goto at7A92F7;
    if (eax != esi) goto at7A9309;
at7A92F7:
    wordC4 = 0;
    wordC8 = 0;
    ecx = ebp - 0x170;
    enter(c, entry - 0xC8, 0x797070u, 0x7A9306u);  // MovCam_SetLookTarget
at7A9306:
    x0 = {};
at7A9309:
    if (memory<u8>(ebx) == 0) goto at7A9316;
    memory<u32>(ebp + 0x214) = edi;
    goto at7A9325;
at7A9316:
    if (memory<u8>(ebp + 0x391) == 0) goto at7A9335;
    memory<u32>(ebp + 0x214) = esi;
at7A9325:
    wordC4 = 0;
    ecx = ebp - 0x170;
    enter(c, entry - 0xC4, 0x7A5110u, 0x7A9332u);  // MovCam_EnterMode
    x0 = {};
at7A9335:
    if (memory<u8>(ebp + 0x3AA) == 0) goto at7A938E;
    setLow(ecx, (memory<u8>(ebp + 0x3C8) == 0) ? 1 : 0);
    { const u32 left = memory<u32>(ebp + 0x214), right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(ebp + 0x3C8) = u8(u8(ecx));
    if (zero) goto at7A935D;
    memory<u8>(ebp + 0x3C8) = u8(0);
at7A935D:
    if (memory<u8>(ebp + 0x3C8) == 0) goto at7A9379;
    edx = memory<u32>(ebp + 0x360);
    ecx = memory<u32>(edx + 0x28);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    wordC4 = edi;
    enter(c, entry - 0xC4, edx, 0x7A9377u);
    goto at7A938B;
at7A9379:
    eax = memory<u32>(ebp + 0x360);
    ecx = memory<u32>(eax + 0x28);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    wordC4 = 0;
    enter(c, entry - 0xC4, eax, 0x7A938Bu);
at7A938B:
    x0 = {};
at7A938E:
    if (memory<u32>(ebp + 0x214) != edi) goto at7A955D;
    eax = memory<u32>(ebp + 0x218);
    if (s32(eax) >= s32(esi)) goto at7A940C;
    if (memory<u8>(ebp + 0x392) == 0) goto at7A9408;
    fpu.push(0.0);
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    wordC4 = ecx;
    part<float>(wordC4, 0) = float(fpu.pop());
    ecx = memory<u32>(ebp + 0x21C);
    wordC8 = ecx;
    edx = entry - 0xAC;
    eax += 2;
    wordCC = edx;
    ecx = ebp - 0x170;
    memory<u32>(ebp + 0x218) = eax;
    memory<u32>(ebp + 0x328) = x0.u[0];
    enter(c, entry - 0xCC, 0x794910u, 0x7A93E3u);  // CameraPosition_AimDeltaToTarget
    ecx = eax;
    enter(c, entry - 0xC0, 0x414C60u, 0x7A93EAu);  // Vector2f_LengthWithCutoff
    fpu.push(memory<double>(0xCEDCD0u));
    x0 = {};
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7A955D;
    memory<u32>(ebp + 0x218) = esi;
    goto at7A955D;
at7A9408:
    if (s32(eax) < s32(esi)) goto at7A9434;
at7A940C:
    if (memory<u8>(ebp + 0x392) == 0) goto at7A9434;
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    memory<u32>(ebp + 0x218) = 0;
    memory<u32>(ebp + 0x328) = x1.u[0];
    goto at7A955D;
at7A9434:
    ecx = eax;
    { const u32 result = u32(ecx & 0x80000001u); ecx = result; zero = result == 0; negative = s32(result) < 0; }
    if (!negative) goto at7A9443;
    --ecx;
    ecx |= 0xFFFFFFFEu;
    { const u32 left = ecx, right = 1, result = u32(left + right); ecx = result; zero = result == 0; }
at7A9443:
    if (!zero) goto at7A94F9;
    if (!(x0.f[0] >= memory<float>(ebp + 0x328))) goto at7A94F9;
    { const u32 bits = memory<u32>(ebp + 0x39C); x1 = {}; x1.u[0] = bits; }
    wordB0 = x1.u[0];
    edx = wordB0;
    edx &= 0x7FFFFFFFu;
    wordB0 = edx;
    { const u32 bits = wordB0; x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at7A94A4;
    { const u32 bits = memory<u32>(ebp + 0x3A0); x1 = {}; x1.u[0] = bits; }
    wordB0 = x1.u[0];
    edx = wordB0;
    edx &= 0x7FFFFFFFu;
    wordB0 = edx;
    { const u32 bits = wordB0; x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at7A94F9;
at7A94A4:
    { const u32 bits = memory<u32>(ebp + 0x394); x1 = {}; x1.u[0] = bits; }
    wordB0 = x1.u[0];
    edx = wordB0;
    edx &= 0x7FFFFFFFu;
    wordB0 = edx;
    if (!(x0.f[0] >= part<float>(wordB0, 0))) goto at7A94F9;
    { const u32 bits = memory<u32>(ebp + 0x398); x1 = {}; x1.u[0] = bits; }
    wordB0 = x1.u[0];
    edx = wordB0;
    edx &= 0x7FFFFFFFu;
    wordB0 = edx;
    if (!(x0.f[0] >= part<float>(wordB0, 0))) goto at7A94F9;
    eax += 1;
    memory<u32>(ebp + 0x274) = 0;
    goto at7A9557;
at7A94F9:
    if (ecx != edi) goto at7A955D;
    if (!(x0.f[0] >= memory<float>(ebp + 0x324))) goto at7A955D;
    { const u32 bits = memory<u32>(ebp + 0x394); x1 = {}; x1.u[0] = bits; }
    wordB0 = x1.u[0];
    ecx = wordB0;
    ecx &= 0x7FFFFFFFu;
    wordB0 = ecx;
    { const u32 bits = wordB0; x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at7A9554;
    { const u32 bits = memory<u32>(ebp + 0x398); x1 = {}; x1.u[0] = bits; }
    wordB0 = x1.u[0];
    edx = wordB0;
    edx &= 0x7FFFFFFFu;
    wordB0 = edx;
    { const u32 bits = wordB0; x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at7A955D;
at7A9554:
    eax += 0xFFFFFFFFu;
at7A9557:
    memory<u32>(ebp + 0x218) = eax;
at7A955D:
    if (memory<u8>(ebp + 0x3C8) == 0) goto at7A9574;
    ecx = ebp - 0x170;
    enter(c, entry - 0xC0, 0x7A01F0u, 0x7A9571u);  // MovCam_DebugDrawVehicleCameras
    x0 = {};
at7A9574:
    eax = memory<u32>(ebp + 0x368);
    esi = memory<u32>(eax);
    ebx = ebp + 0x364;
at7A9582:
    { const u32 result = u32(ebx); zero = result == 0; }
    edi = memory<u32>(ebp + 0x368);
    eax = ebp + 0x364;
    if (zero) goto at7A9596;
    if (ebx == eax) goto at7A959E;
at7A9596:
    enter(c, entry - 0xC0, 0xBF6713u, 0x7A959Bu);  // LIBCRT_unmatched_00bf6713
    x0 = {};
at7A959E:
    if (esi == edi) goto at7A9644;
    if (ebx != 0) goto at7A95AF;
    enter(c, entry - 0xC0, 0xBF6713u, 0x7A95AFu);  // LIBCRT_unmatched_00bf6713
at7A95AF:
    if (esi != memory<u32>(ebx + 4)) goto at7A95B9;
    enter(c, entry - 0xC0, 0xBF6713u, 0x7A95B9u);  // LIBCRT_unmatched_00bf6713
at7A95B9:
    edi = memory<u32>(esi + 8);
    fpu.push(memory<float>(edi + 0x14));
    eax = ebp - 0x170;
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    wordC4 = eax;
    ecx = edi;
    memory<float>(edi + 0x14) = float(fpu.pop());
    enter(c, entry - 0xC4, 0x7901D0u, 0x7A95D7u);  // MovCam_ApplyInterpolators
    fpu.push(memory<float>(edi + 0x14));
    fpu.push(memory<float>(edi + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0xC));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7A9630;
    wordC4 = edi;
    enter(c, entry - 0xC4, 0xBF65ACu, 0x7A95EEu);  // _free
    { const u32 left = esi, right = memory<u32>(ebx + 4), result = u32(left - right); zero = result == 0; }
    wordA8 = esi;
    if (!zero) goto at7A95FF;
    enter(c, entry - 0xC0, 0xBF6713u, 0x7A95FFu);  // LIBCRT_unmatched_00bf6713
at7A95FF:
    { const u32 left = esi, right = memory<u32>(ebp + 0x368), result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esi);
    if (zero) goto at7A9626;
    ecx = memory<u32>(esi + 4);
    memory<u32>(ecx) = edi;
    edx = memory<u32>(esi);
    eax = memory<u32>(esi + 4);
    wordC4 = esi;
    memory<u32>(edx + 4) = eax;
    enter(c, entry - 0xC4, 0xBF65ACu, 0x7A961Cu);  // _free
    memory<u32>(ebp + 0x36C) += 0xFFFFFFFFu;
at7A9626:
    x0 = {};
    esi = edi;
    goto at7A9582;
at7A9630:
    if (esi != memory<u32>(ebx + 4)) goto at7A963A;
    enter(c, entry - 0xC0, 0xBF6713u, 0x7A963Au);  // LIBCRT_unmatched_00bf6713
at7A963A:
    esi = memory<u32>(esi);
    x0 = {};
    goto at7A9582;
at7A9644:
    memory<u32>(ebp + 0x23C) = x0.u[0];
    memory<u32>(ebp + 0x240) = x0.u[0];
    memory<u32>(ebp + 0x244) = x0.u[0];
    memory<u32>(ebp + 0x264) = x0.u[0];
    memory<u32>(ebp + 0x268) = x0.u[0];
    fpu.push(memory<float>(ebp + 0x324));
    fpu.push(part<float>(arg1, 0));
    ecx = memory<u32>(ebp + 0x21C);
    { const u32 result = u32(ecx); zero = result == 0; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    ebx = ebp + 0x21C;
    std::swap(fpu[0], fpu[1]);
    memory<float>(ebp + 0x324) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(ebp + 0x328), fpu[0]);
    memory<float>(ebp + 0x328) = float(fpu.pop());
    if (zero) goto at7A96F4;
    edx = memory<u32>(0xE188A8u);
    if (memory<u8>(edx + 0x634) != 0) goto at7A96F4;
    eax = memory<u32>(ebp + 0x214);
    if (eax == 2) goto at7A96F4;
    if (eax != 1) goto at7A96C9;
    if (s32(memory<u32>(ebp + 0x218)) >= 2) goto at7A96F4;
at7A96C9:
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    edx = entry - 0x7C;
    wordC4 = edx;
    enter(c, entry - 0xC4, eax, 0x7A96D5u);
    fpu.push(memory<float>(eax));
    x0 = {};
    memory<float>(ebp + 0x248) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ebp + 0x24C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0x250) = float(fpu.pop());
    goto at7A970C;
at7A96F4:
    memory<u32>(ebp + 0x248) = x0.u[0];
    memory<u32>(ebp + 0x24C) = x0.u[0];
    memory<u32>(ebp + 0x250) = x0.u[0];
at7A970C:
    esi = memory<u32>(ebp + 0x220);
    if (esi != 0) goto at7A974F;
    esi = memory<u32>(ebx);
    if (esi == 0) goto at7A973A;
    if (memory<u32>(ebp + 0x214) != 1) goto at7A973A;
    ecx = memory<u32>(ebp + 0x218);
    { const u32 result = u32(ecx & 0x80000001u); ecx = result; zero = result == 0; negative = s32(result) < 0; }
    if (!negative) goto at7A9738;
    --ecx;
    ecx |= 0xFFFFFFFEu;
    { const u32 left = ecx, right = 1, result = u32(left + right); ecx = result; zero = result == 0; }
at7A9738:
    if (zero) goto at7A9747;
at7A973A:
    if (memory<u32>(ebp + 0x214) != 4) goto at7A98B3;
at7A9747:
    if (esi == 0) goto at7A98B3;
at7A974F:
    wordC4 = esi;
    edx = entry - 0x40;
    wordC8 = edx;
    ecx = ebp - 0x170;
    enter(c, entry - 0xC8, 0x795300u, 0x7A9763u);  // MovCam_LookBasis
    if (memory<u8>(esi + 0xC8) != 0) goto at7A9773;
    ecx = esi;
    enter(c, entry - 0xC0, 0x414DB0u, 0x7A9773u);  // EntityPose_RefreshWorld
at7A9773:
    fpu.push(memory<float>(esi + 0xFC));
    ecx = entry - 0xAC;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x224));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x228));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x22C));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x42B2F0u, 0x7A97C4u);  // Vector3_LengthFloatThreshold
    fpu.push(1.0);
    x0 = {};
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x230));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x248));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x234));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x24C));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x238));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x250));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB0, 0));
    fpu.push(part<float>(word3C, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word98, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word38, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word94, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x230));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x248));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x234));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x24C));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x238));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x250));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB0, 0));
    fpu.push(part<float>(word2C, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word98, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word28, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word94, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = -fpu[0];
    fpu.push(part<float>(word84, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word9C, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    memory<float>(ebp + 0x26C) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    memory<float>(ebp + 0x270) = float(fpu.pop());
    goto at7A98C3;
at7A98B3:
    memory<u32>(ebp + 0x26C) = x0.u[0];
    memory<u32>(ebp + 0x270) = x0.u[0];
at7A98C3:
    eax = memory<u32>(ebp + 0x214);
    if (eax != 0) goto at7A997F;
    fpu.push(1.0);
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(ebp + 0x39C);
    { const u32 bits = memory<u32>(ebp + 0x3A0); x1 = {}; x1.u[0] = bits; }
    wordC4 = eax;
    wordC8 = 1;
    eax = (entry - 0xD4);
    part<float>(wordCC, 0) = float(fpu.pop());
    esi = ebp - 0x170;
    ecx = esi;
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    enter(c, entry - 0xD4, 0x794D60u, 0x7A990Du);  // MovCam_SteerAngles
    fpu.push(1.0);
    wordC4 = 1;
    part<float>(wordC8, 0) = float(fpu.pop());
    eax = (entry - 0xD4);
    fpu.push(memory<float>(ebp + 0x3A4));
    ecx = esi;
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xD8));
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xD4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word84, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp - 0xDC));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    memory<float>(eax + 8) = float(fpu.pop());
    enter(c, entry - 0xD4, 0x794B80u, 0x7A9961u);  // MovCam_SteerPosition
    fpu.push(part<float>(arg1, 0));
    wordC4 = ecx;
    ecx = esi;
    part<float>(wordC4, 0) = float(fpu.pop());
    enter(c, entry - 0xC4, 0x7943D0u, 0x7A9973u);  // MovCam_IntegratePosition
    ecx = esi;
    enter(c, entry - 0xC0, 0x790540u, 0x7A997Au);  // MovCam_KeepAboveGround
    goto at7AAD96;
at7A997F:
    if (eax != 1) goto at7AA066;
    esi = memory<u32>(ebx);
    if (memory<u8>(esi + 0xC8) != 0) goto at7A999A;
    ecx = esi;
    enter(c, entry - 0xC0, 0x414DB0u, 0x7A999Au);  // EntityPose_RefreshWorld
at7A999A:
    fpu.push(memory<float>(esi + 0xFC));
    ecx = entry - 0xAC;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x224));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x228));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x22C));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x42B2F0u, 0x7A99EBu);  // Vector3_LengthFloatThreshold
    ecx = memory<u32>(ebx);
    part<float>(word9C, 0) = float(fpu.pop());
    eax = memory<u32>(ecx + 0x538);
    fpu.push(part<float>(word9C, 0));
    fpu.push(memory<float>(eax + 0xA0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A328u));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A348u));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(part<float>(word98, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7A9A29;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    goto at7A9A2F;
at7A9A29:
    { const u32 bits = word98; x0 = {}; x0.u[0] = bits; }
at7A9A2F:
    eax = memory<u32>(ebp + 0x218);
    { const u32 result = u32(eax & 0x80000001u); eax = result; zero = result == 0; negative = s32(result) < 0; }
    word94 = x0.u[0];
    if (!negative) goto at7A9A47;
    --eax;
    eax |= 0xFFFFFFFEu;
    { const u32 left = eax, right = 1, result = u32(left + right); eax = result; zero = result == 0; }
at7A9A47:
    if (!zero) goto at7A9F5D;
    { const u32 bits = memory<u32>(ebp + 0x398); x0 = {}; x0.u[0] = bits; }
    word9C = x0.u[0];
    edx = word9C;
    { const u32 bits = memory<u32>(ebp + 0x394); x0 = {}; x0.u[0] = bits; }
    word9C = x0.u[0];
    eax = word9C;
    edx &= 0x7FFFFFFFu;
    eax &= 0x7FFFFFFFu;
    wordB0 = edx;
    fpu.push(part<float>(wordB0, 0));
    word98 = eax;
    fpu.push(part<float>(word98, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7A9A9A;
    { const u32 bits = word98; x0 = {}; x0.u[0] = bits; }
    goto at7A9AA0;
at7A9A9A:
    { const u32 bits = wordB0; x0 = {}; x0.u[0] = bits; }
at7A9AA0:
    { const double left = x0.f[0], right = memory<float>(0xD7A218u); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    part<u8>(word80, 3) = u8(1);
    if (!carry && !zero) goto at7A9AB3;
    part<u8>(word80, 3) = u8(0);
at7A9AB3:
    edx = memory<u32>(ebp + 0x360);
    fpu.push(memory<float>(edx + 0x54));
    esi = ebp - 0x170;
    wordC4 = ecx;
    part<float>(wordC4, 0) = float(fpu.pop());
    wordC8 = ecx;
    eax = entry - 0xAC;
    wordCC = eax;
    ecx = esi;
    enter(c, entry - 0xCC, 0x794910u, 0x7A9AD3u);  // CameraPosition_AimDeltaToTarget
    ecx = memory<u32>(ebx);
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    wordC4 = ecx;
    eax = (entry - 0xCC);
    x1 = x0;
    x1.f[0] -= part<float>(wordAC, 0);
    x0.f[0] -= part<float>(wordA8, 0);
    ecx = esi;
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    enter(c, entry - 0xCC, 0x794F70u, 0x7A9B02u);  // MovCam_SteerAnglesBraking
    if (part<u8>(word80, 3) == 0) goto at7A9C9F;
    edx = memory<u32>(ebx);
    wordC4 = edx;
    eax = entry - 0x40;
    wordC8 = eax;
    ecx = esi;
    enter(c, entry - 0xC8, 0x795300u, 0x7A9B1Fu);  // MovCam_LookBasis
    edi = memory<u32>(ebx);
    if (memory<u8>(edi + 0xC8) != 0) goto at7A9B31;
    ecx = edi;
    enter(c, entry - 0xC0, 0x414DB0u, 0x7A9B31u);  // EntityPose_RefreshWorld
at7A9B31:
    fpu.push(memory<float>(edi + 0xFC));
    edx = entry - 0xAC;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x224));
    ecx = entry - 0x7C;
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x228));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x22C));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x3A4));
    part<float>(word9C, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x419510u, 0x7A9B90u);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    wordC4 = 1;
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x398));
    fpu[0] = -fpu[0];
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word98, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word28, 0));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x394));
    fpu[0] = -fpu[0];
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word38, 0));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word84, 0));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word98, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word70, 0));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word90, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordA0, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(word70, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordAC, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(wordC8, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    eax = (entry - 0xD4);
    fpu.push(part<float>(word94, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(eax + 4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(wordAC, 0));
    goto at7A9D5A;
at7A9C9F:
    edi = memory<u32>(ebx);
    if (memory<u8>(edi + 0xC8) != 0) goto at7A9CB1;
    ecx = edi;
    enter(c, entry - 0xC0, 0x414DB0u, 0x7A9CB1u);  // EntityPose_RefreshWorld
at7A9CB1:
    fpu.push(memory<float>(edi + 0xFC));
    edx = entry - 0x70;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x224));
    ecx = entry - 0x7C;
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x228));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x22C));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x3A4));
    part<float>(wordAC, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x419510u, 0x7A9D10u);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    wordC4 = 1;
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    eax = (entry - 0xD4);
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(wordC8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu.push(part<float>(word94, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(eax + 4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word90, 0));
at7A9D5A:
    ecx = esi;
    memory<float>(eax + 8) = float(fpu.pop());
    enter(c, entry - 0xD4, 0x794B80u, 0x7A9D64u);  // MovCam_SteerPosition
    edi = memory<u32>(ebx);
    if (memory<u8>(edi + 0xC8) != 0) goto at7A9D76;
    ecx = edi;
    enter(c, entry - 0xC0, 0x414DB0u, 0x7A9D76u);  // EntityPose_RefreshWorld
at7A9D76:
    fpu.push(memory<float>(edi + 0xFC));
    edx = entry - 0x70;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x224));
    ecx = entry - 0x50;
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x228));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x22C));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x23C));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x240));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x244));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x230));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x248));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x234));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x24C));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x238));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x250));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word90, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word8C, 0));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word88, 0));
    part<float>(word74, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x419510u, 0x7A9E34u);  // Vector3f_Normalize
    wordC4 = eax;
    edx = entry - 0x7C;
    ecx = entry - 0x64;
    enter(c, entry - 0xC4, 0x4F9B30u, 0x7A9E42u);  // Vector3f_Cross
    fpu.push(memory<float>(eax + 4));
    fpu.push(memory<float>(eax));
    edi = memory<u32>(ebx);
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(eax + 8));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordAC, 0) = float(fpu.pop());
    if (!zero) goto at7A9E70;
    ecx = edi;
    enter(c, entry - 0xC0, 0x414DB0u, 0x7A9E70u);  // EntityPose_RefreshWorld
at7A9E70:
    fpu.push(memory<float>(edi + 0xFC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x224));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x228));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    edi = memory<u32>(ebx);
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x22C));
    part<float>(word74, 0) = float(fpu.pop());
    if (!zero) goto at7A9EB2;
    ecx = edi;
    enter(c, entry - 0xC0, 0x414DB0u, 0x7A9EB2u);  // EntityPose_RefreshWorld
at7A9EB2:
    fpu.push(memory<float>(edi + 0xFC));
    ecx = entry - 0x7C;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x224));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x228));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x22C));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    memory<double>(entry - 0xAC) = fpu.pop();
    enter(c, entry - 0xC0, 0x42B2F0u, 0x7A9EF3u);  // Vector3_LengthFloatThreshold
    fpu[0] = fpu.div(memory<double>(entry - 0xAC), fpu[0]);
    edx = entry - 0x90;
    ecx = entry - 0x64;
    part<float>(wordAC, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x419510u, 0x7A9F08u);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x23C));
    fpu[0] = fpu.add(fpu[0], part<float>(wordAC, 0));
    memory<float>(ebp + 0x23C) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp + 0x240));
    memory<float>(ebp + 0x240) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp + 0x244));
    memory<float>(ebp + 0x244) = float(fpu.pop());
    goto at7AA030;
at7A9F5D:
    eax = memory<u32>(ebp + 0x220);
    fpu.push(1.0);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = ebp - 0x170;
    if (zero) goto at7A9FA7;
    wordC4 = eax;
    wordC8 = 0;
    part<float>(wordCC, 0) = float(fpu.pop());
    edi = (entry - 0xD4);
    wordD8 = eax;
    ecx = entry - 0xAC;
    wordDC = ecx;
    ecx = esi;
    enter(c, entry - 0xDC, 0x794B50u, 0x7A9F88u);  // MovCam_AimDeltaToTargetDefault
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x1 = x0;
    x1.f[0] -= memory<float>(eax);
    x0.f[0] -= memory<float>(eax + 4);
    memory<u32>(edi) = x1.u[0];
    memory<u32>(edi + 4) = x0.u[0];
    goto at7A9FD5;
at7A9FA7:
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(ebp + 0x39C);
    { const u32 bits = memory<u32>(ebp + 0x3A0); x1 = {}; x1.u[0] = bits; }
    wordC4 = 0;
    wordC8 = 1;
    eax = (entry - 0xD4);
    part<float>(wordCC, 0) = float(fpu.pop());
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x0.u[0];
at7A9FD5:
    ecx = esi;
    enter(c, entry - 0xD4, 0x794D60u, 0x7A9FDCu);  // MovCam_SteerAngles
    fpu.push(1.0);
    wordC4 = 1;
    part<float>(wordC8, 0) = float(fpu.pop());
    eax = (entry - 0xD4);
    fpu.push(memory<float>(ebp + 0x3A4));
    ecx = esi;
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xD8));
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xD4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp - 0xDC));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    memory<float>(eax + 8) = float(fpu.pop());
    enter(c, entry - 0xD4, 0x794B80u, 0x7AA030u);  // MovCam_SteerPosition
at7AA030:
    fpu.push(part<float>(arg1, 0));
    wordC4 = ecx;
    ecx = esi;
    part<float>(wordC4, 0) = float(fpu.pop());
    enter(c, entry - 0xC4, 0x7943D0u, 0x7AA042u);  // MovCam_IntegratePosition
    ecx = esi;
    enter(c, entry - 0xC0, 0x790540u, 0x7AA049u);  // MovCam_KeepAboveGround
    fpu.push(memory<float>(0xD7A2F0u));
    edx = memory<u32>(ebp + 0x220);
    wordC4 = ecx;
    part<float>(wordC4, 0) = float(fpu.pop());
    wordC8 = edx;
    ecx = esi;
    enter(c, entry - 0xC8, 0x79DA90u, 0x7AA061u);  // MovCam_CheckSecondaryArrival
    goto at7AAD96;
at7AA066:
    if (eax != 2) goto at7AA39E;
    if (memory<u8>(ebp + 0x3C8) == 0) goto at7AA121;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(eax + 0x538);
    if (memory<u32>(ecx + 0xBC) == 0) goto at7AA121;
    fpu.push(memory<float>(ebp + 0x254));
    part<float>(wordC4, 0) = float(fpu.pop());
    eax = ecx;
    fpu.push(memory<float>(ebp + 0x258));
    ecx = memory<u32>(ebp + 0x218);
    part<float>(wordC8, 0) = float(fpu.pop());
    wordCC = ecx;
    ecx = memory<u32>(eax + 0xBC);
    enter(c, entry - 0xCC, 0x5CD820u, 0x7AA0BBu);  // VehicleCameraArray_At
    ecx = eax;
    ecx += 0x48u;
    enter(c, entry - 0xC8, 0x78E2B0u, 0x7AA0C5u);  // MovCam_AngleWindowContains
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    x1 = {};
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    if (zero) goto at7AA0F2;
    word64 = x1.u[0];
    word60 = x0.u[0];
    word5C = x1.u[0];
    word58 = x0.u[0];
    eax = entry - 0x64;
    goto at7AA10E;
at7AA0F2:
    word50 = x0.u[0];
    word4C = x1.u[0];
    word48 = x1.u[0];
    word44 = x0.u[0];
    eax = entry - 0x50;
at7AA10E:
    edx = memory<u32>(ebp + 0x360);
    ecx = memory<u32>(edx + 0x28);
    edx = memory<u32>(ecx);
    wordC4 = eax;
    eax = memory<u32>(edx + 0x50);
    enter(c, entry - 0xC4, eax, 0x7AA11Fu);
    goto at7AA156;
at7AA121:
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(ebp + 0x360);
    word64 = x1.u[0];
    word60 = x1.u[0];
    word5C = x0.u[0];
    word58 = x1.u[0];
    ecx = memory<u32>(ecx + 0x28);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x50);
    eax = entry - 0x64;
    wordC4 = eax;
    enter(c, entry - 0xC4, edx, 0x7AA156u);
at7AA156:
    { const u32 bits = memory<u32>(ebp + 0x394); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    wordAC = x0.u[0];
    eax = wordAC;
    eax &= 0x7FFFFFFFu;
    wordAC = eax;
    if (!(x1.f[0] >= part<float>(wordAC, 0))) goto at7AA1AA;
    { const u32 bits = memory<u32>(ebp + 0x398); x2 = {}; x2.u[0] = bits; }
    wordAC = x2.u[0];
    ecx = wordAC;
    ecx &= 0x7FFFFFFFu;
    wordAC = ecx;
    if (!(x1.f[0] >= part<float>(wordAC, 0))) goto at7AA1AA;
    memory<u8>(ebp + 0x320) = u8(0);
    goto at7AA243;
at7AA1AA:
    if (memory<u8>(ebp + 0x320) != 0) goto at7AA243;
    wordAC = x0.u[0];
    edx = wordAC;
    { const u32 bits = memory<u32>(0xCE3800u); x0 = {}; x0.u[0] = bits; }
    edx &= 0x7FFFFFFFu;
    wordAC = edx;
    { const u32 bits = wordAC; x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at7AA204;
    { const u32 bits = memory<u32>(ebp + 0x398); x1 = {}; x1.u[0] = bits; }
    wordAC = x1.u[0];
    eax = wordAC;
    eax &= 0x7FFFFFFFu;
    wordAC = eax;
    { const u32 bits = wordAC; x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at7AA243;
at7AA204:
    ecx = memory<u32>(ebx);
    eax = memory<u32>(ecx + 0x538);
    if (memory<u32>(eax + 0xBC) == 0) goto at7AA243;
    edx = memory<u32>(eax + 0xBC);
    if (s32(memory<u32>(edx + 4)) <= 1) goto at7AA243;
    { const u8 left = memory<u8>(ebp + 0x3C8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(ebp + 0x320) = u8(1);
    ecx = ebp - 0x170;
    if (zero) goto at7AA23E;
    enter(c, entry - 0xC0, 0x79F9E0u, 0x7AA23Cu);  // MovCam_EditVehicleCameraWindow
    goto at7AA243;
at7AA23E:
    enter(c, entry - 0xC0, 0x7A87B0u, 0x7AA243u);  // MovCam_UpdateHandMode
at7AA243:
    eax = memory<u32>(ebp + 0x220);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = ebp - 0x170;
    if (zero) goto at7AA2D0;
    ecx = memory<u32>(ebp + 0x218);
    wordC4 = ecx;
    wordC8 = eax;
    ecx = esi;
    enter(c, entry - 0xC8, 0x7A0DD0u, 0x7AA266u);  // MovCam_HasVehicleCameraPose
    if (u8(eax) != 0) goto at7AA278;
    edx = memory<u32>(ebp + 0x220);
    wordC4 = edx;
    ecx = esi;
    enter(c, entry - 0xC4, 0x7A8C60u, 0x7AA278u);  // MovCam_PickDeckPointScored
at7AA278:
    eax = memory<u32>(ebp + 0x220);
    wordC4 = eax;
    ecx = entry - 0x70;
    wordC8 = ecx;
    ecx = esi;
    enter(c, entry - 0xC8, 0x794B50u, 0x7AA28Bu);  // MovCam_AimDeltaToTargetDefault
    fpu.push(memory<float>(eax));
    edx = memory<u32>(ebp + 0x220);
    fpu[0] = -fpu[0];
    part<float>(wordAC, 0) = float(fpu.pop());
    wordC4 = edx;
    fpu.push(memory<float>(eax + 4));
    wordC8 = 0;
    fpu[0] = -fpu[0];
    part<float>(word90, 0) = float(fpu.pop());
    eax = (entry - 0xD4);
    fpu.push(1.0);
    part<float>(wordCC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x2F0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu.push(part<float>(wordA0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(eax) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word90, 0), fpu[0]);
    goto at7AA313;
at7AA2D0:
    fpu.push(memory<float>(ebp + 0x39C));
    wordC4 = 0;
    fpu[0] = -fpu[0];
    wordC8 = 1;
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x3A0));
    eax = (entry - 0xD4);
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(wordCC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x2F0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(eax) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(wordA0, 0), fpu[0]);
at7AA313:
    ecx = esi;
    memory<float>(eax + 4) = float(fpu.pop());
    enter(c, entry - 0xD4, 0x794D60u, 0x7AA31Du);  // MovCam_SteerAngles
    fpu.push(part<float>(arg1, 0));
    wordC4 = ecx;
    ecx = esi;
    part<float>(wordC4, 0) = float(fpu.pop());
    enter(c, entry - 0xC4, 0x7943D0u, 0x7AA32Fu);  // MovCam_IntegratePosition
    eax = memory<u32>(ebp + 0x218);
    ecx = memory<u32>(ebp + 0x360);
    wordC4 = eax;
    wordC8 = ebx;
    ecx += 0x70u;
    enter(c, entry - 0xC8, 0x7A4E10u, 0x7AA345u);
    ecx = eax;
    enter(c, entry - 0xC4, 0x418170u, 0x7AA34Cu);
    fpu.push(memory<float>(ebp + 0x254));
    memory<float>(eax) = float(fpu.pop());
    wordC4 = ecx;
    fpu.push(memory<float>(ebp + 0x258));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xCC));
    memory<float>(ebp + 0x224) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xC8));
    memory<float>(ebp + 0x228) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xC4));
    memory<float>(ebp + 0x22C) = float(fpu.pop());
    ecx = memory<u32>(ebp + 0x220);
    fpu.push(memory<float>(0xD7A2F0u));
    part<float>(wordC4, 0) = float(fpu.pop());
    wordC8 = ecx;
    ecx = esi;
    enter(c, entry - 0xC8, 0x79DA90u, 0x7AA399u);  // MovCam_CheckSecondaryArrival
    goto at7AAD96;
at7AA39E:
    edi = 3;
    if (eax == edi) goto at7AA528;
    if (eax == 4) goto at7AA528;
    if (eax == 6) goto at7AA531;
    if (eax != 5) goto at7AA47F;
    if (memory<u32>(ebp + 0x304) == 0) goto at7AA3DE;
    esi = ebp - 0x170;
    ecx = esi;
    enter(c, entry - 0xC0, 0x7972F0u, 0x7AA3DCu);  // CameraPosition_UpdatePath
    goto at7AA420;
at7AA3DE:
    fpu.push(memory<float>(ebp + 0x2F8));
    wordC4 = 0;
    edx = entry - 0x7C;
    wordC8 = edx;
    edi = ebp + 0x224;
    wordCC = edi;
    wordD0 = ecx;
    ecx = memory<u32>(ebp + 0x2F4);
    part<float>(wordD0, 0) = float(fpu.pop());
    enter(c, entry - 0xD0, 0x7B04C0u, 0x7AA401u);  // CameraPath_SampleWorld_007b04c0
    eax = (entry - 0xCC);
    ecx = entry - 0x7C;
    wordD0 = ecx;
    wordD4 = eax;
    ecx = edi;
    esi = ebp - 0x170;
    enter(c, entry - 0xD4, 0x4142A0u, 0x7AA419u);  // Vector3f_AddTo
    ecx = esi;
    enter(c, entry - 0xCC, 0x794070u, 0x7AA420u);  // CameraPosition_AimAtPoint
at7AA420:
    fpu.push(memory<float>(ebp + 0x2FC));
    eax = memory<u32>(ebp + 0x360);
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x2F8));
    part<float>(wordAC, 0) = float(fpu.pop());
    edx = wordAC;
    edx &= 0x7FFFFFFFu;
    wordAC = edx;
    fpu.push(part<float>(wordAC, 0));
    fpu.push(memory<float>(eax + 0x34));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7AAD96;
    fpu.push(1.0);
    part<float>(wordC4, 0) = float(fpu.pop());
    eax = (entry - 0xD0);
    fpu.push(memory<float>(ebp + 0x224));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x228));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x22C));
    memory<float>(eax + 8) = float(fpu.pop());
    goto at7AAD8F;
at7AA47F:
    if (eax != 7) goto at7AAD96;
    ebx = memory<u32>(ebx);
    if (ebx == 0) goto at7AA4A7;
    ecx = ebx;
    enter(c, entry - 0xC0, 0x42D7E0u, 0x7AA495u);  // EntityPose_GetWorldMatrix
    wordC4 = eax;
    edx = ebp + 0x354;
    ecx = entry - 0x64;
    enter(c, entry - 0xC4, 0x414D10u, 0x7AA4A5u);  // Vector3f_TransformAffinePointViaScratch
    goto at7AA4AD;
at7AA4A7:
    eax = ebp + 0x354;
at7AA4AD:
    fpu.push(memory<float>(eax));
    memory<float>(ebp + 0x224) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ebp + 0x228) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ebp + 0x22C) = float(fpu.pop());
    ecx = memory<u32>(ebp + 0x220);
    if (ecx == 0) goto at7AA4E8;
    enter(c, entry - 0xC0, 0x42D7E0u, 0x7AA4D6u);  // EntityPose_GetWorldMatrix
    wordC4 = eax;
    edx = ebp + 0x348;
    ecx = entry - 0x64;
    enter(c, entry - 0xC4, 0x414D10u, 0x7AA4E6u);  // Vector3f_TransformAffinePointViaScratch
    goto at7AA4EE;
at7AA4E8:
    eax = ebp + 0x348;
at7AA4EE:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 4); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 8); x2 = {}; x2.u[0] = bits; }
    eax = (entry - 0xCC);
    esi = ebp - 0x170;
    ecx = esi;
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x1.u[0];
    memory<u32>(eax + 8) = x2.u[0];
    enter(c, entry - 0xCC, 0x794070u, 0x7AA51Cu);  // CameraPosition_AimAtPoint
    ecx = esi;
    enter(c, entry - 0xC0, 0x790540u, 0x7AA523u);  // MovCam_KeepAboveGround
    goto at7AAD96;
at7AA528:
    if (eax != 6) goto at7AA6B3;
at7AA531:
    ecx = memory<u32>(ebx);
    enter(c, entry - 0xC0, 0x42D7E0u, 0x7AA538u);  // EntityPose_GetWorldMatrix
    fpu.push(memory<float>(ebp + 0x318));
    part<float>(wordAC, 0) = float(fpu.pop());
    ecx = memory<u32>(ebp + 0x360);
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x20));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word90, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x28));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x54));
    ecx = memory<u32>(ebx);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu.push(part<float>(wordA0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word90, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word70, 0));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x2F0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu.push(part<float>(wordA0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word70, 0), fpu[0]);
    part<float>(word90, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x427EB0u, 0x7AA5C5u);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.add(fpu[0], part<float>(wordAC, 0));
    ecx = memory<u32>(ebp + 0x220);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], part<float>(wordA0, 0));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], part<float>(word90, 0));
    part<float>(word94, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x427EB0u, 0x7AA5F0u);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(part<float>(wordB0, 0));
    edx = entry - 0x7C;
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax));
    ecx = entry - 0x64;
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 4));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    part<float>(word74, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x419510u, 0x7AA635u);  // Vector3f_Normalize
    fpu.push(memory<float>(ebp + 0x318));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordB0, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word98, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word94, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    memory<float>(ebp + 0x298) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    memory<float>(ebp + 0x29C) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    memory<float>(ebp + 0x2A0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x31C));
    fpu[0] = fpu.add(fpu[0], memory<float>(ebp + 0x29C));
    memory<float>(ebp + 0x29C) = float(fpu.pop());
at7AA6B3:
    eax = memory<u32>(ebp + 0x360);
    fpu.push(memory<float>(eax + 0x34));
    ecx = memory<u32>(ebp + 0x220);
    { const u32 result = u32(ecx); zero = result == 0; }
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x4C));
    fpu.push(memory<double>(0xD7A280u));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word98, 0) = float(fpu.pop());
    if (zero) goto at7AA6ED;
    ebx = ecx;
    goto at7AA6EF;
at7AA6ED:
    ebx = memory<u32>(ebx);
at7AA6EF:
    { const u32 left = memory<u32>(ebp + 0x214), right = edi, result = u32(left - right); zero = result == 0; }
    esi = ebp - 0x170;
    ecx = esi;
    if (!zero) goto at7AA78C;
    fpu.push(memory<float>(eax + 0x38));
    { const u32 bits = memory<u32>(ebp + 0x39C); x0 = {}; x0.u[0] = bits; }
    part<float>(wordAC, 0) = float(fpu.pop());
    { const u32 bits = memory<u32>(0xCE3CCCu); x1 = {}; x1.u[0] = bits; }
    fpu.push(part<float>(wordAC, 0));
    wordC4 = 0;
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    wordC8 = 0;
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x50));
    eax = (entry - 0xD4);
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(wordCC, 0) = float(fpu.pop());
    enter(c, entry - 0xD4, 0x794D60u, 0x7AA74Eu);  // MovCam_SteerAngles
    fpu.push(memory<float>(ebp + 0x39C));
    wordC4 = ecx;
    part<float>(wordC4, 0) = float(fpu.pop());
    enter(c, entry - 0xC4, 0x64A740u, 0x7AA75Du);  // Math_SignFloat_0064A740
    { const u32 bits = memory<u32>(0xCE3CCCu); x0 = {}; x0.u[0] = bits; }
    wordAC = eax;
    fpu.push(part<s32>(wordAC, 0));
    memory<u32>(ebp + 0x2A8) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA0, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    memory<float>(ebp + 0x2AC) = float(fpu.pop());
    goto at7AA835;
at7AA78C:
    { const u32 result = u32(ebx); zero = result == 0; }
     fpu.drop();
    if (zero) goto at7AA7F4;
    wordC4 = ebx;
    edx = entry - 0xAC;
    wordC8 = edx;
    enter(c, entry - 0xC8, 0x794B50u, 0x7AA79Du);  // MovCam_AimDeltaToTargetDefault
    fpu.push(1.0);
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    wordC4 = ebx;
    wordC8 = 0;
    eax = (entry - 0xD4);
    part<float>(wordCC, 0) = float(fpu.pop());
    x1 = x0;
    x1.f[0] -= part<float>(wordAC, 0);
    x0.f[0] -= part<float>(wordA8, 0);
    ecx = esi;
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    enter(c, entry - 0xD4, 0x794D60u, 0x7AA7D2u);  // MovCam_SteerAngles
    fpu.push(memory<float>(ebp + 0x258));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordA8, 0));
    memory<float>(ebp + 0x2AC) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x254));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordAC, 0));
    memory<float>(ebp + 0x2A8) = float(fpu.pop());
    goto at7AA835;
at7AA7F4:
    fpu.push(1.0);
    wordC4 = 0;
    wordC8 = 0;
    part<float>(wordCC, 0) = float(fpu.pop());
    eax = (entry - 0xD4);
    fpu.push(memory<float>(ebp + 0x2A8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x254));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x2AC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x258));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    enter(c, entry - 0xD4, 0x794D60u, 0x7AA835u);  // MovCam_SteerAngles
at7AA835:
    if (memory<u32>(ebp + 0x214) != edi) goto at7AAB47;
    { const u32 bits = memory<u32>(ebp + 0x3A4); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at7AA87B;
    { const u32 bits = memory<u32>(ebp + 0x394); x2 = {}; x2.u[0] = bits; }
    { const double left = x2.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at7AA87B;
    { const u32 bits = memory<u32>(ebp + 0x398); x2 = {}; x2.u[0] = bits; }
    { const double left = x2.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at7AAB47;
at7AA87B:
    fpu.push(memory<float>(ebp + 0x29C));
    word94 = x1.u[0];
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu.push(memory<double>(0xCE4D70u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    fpu.push(memory<double>(0xD7A220u));
    if (carry || zero) goto at7AA8C5;
    if (!(x1.f[0] > x0.f[0])) goto at7AA8C5;
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    edx = entry - 0xAC;
    ecx = entry - 0xA0;
    wordA0 = x0.u[0];
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordAC, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x415550u, 0x7AA8BFu);  // Math_MaxFloatByRef
    part<float>(word94, 0) = float(fpu.pop());
    goto at7AA904;
at7AA8C5:
    { const u32 bits = wordB0; x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > memory<float>(0xD04FD0u))) goto at7AA900;
    if (!(x0.f[0] > x1.f[0])) goto at7AA900;
    std::swap(fpu[0], fpu[1]);
    edx = entry - 0xAC;
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCE7530u));
    ecx = entry - 0xA0;
    wordA0 = x0.u[0];
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(wordAC, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x415510u, 0x7AA8FAu);  // Math_MinFloatByRef
    part<float>(word94, 0) = float(fpu.pop());
    goto at7AA904;
at7AA900:
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at7AA904:
    fpu.push(memory<float>(ebp - 0xDC));
    wordC4 = 0;
    fpu.push(part<float>(word94, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    eax = (entry - 0xD4);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    ecx = esi;
    std::swap(fpu[0], fpu[1]);
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xD8));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp - 0xD4));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x398));
    fpu[0] = -fpu[0];
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp - 0xEC));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xE8));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word70, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp - 0xE4));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x394));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp - 0xFC));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0xF8));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word90, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp - 0xF4));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordA0, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word70, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word9C, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(wordC8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word84, 0));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordB0, 0));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word94, 0));
    memory<float>(eax + 8) = float(fpu.pop());
    enter(c, entry - 0xD4, 0x794B80u, 0x7AA9EEu);  // MovCam_SteerPosition
    edi = ebp + 0x230;
    ecx = edi;
    enter(c, entry - 0xC0, 0x42B2F0u, 0x7AA9FBu);  // Vector3_LengthFloatThreshold
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    eax = memory<u32>(ebp + 0x360);
    { const u32 bits = memory<u32>(eax + 0x4C); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi));
    wordAC = x0.u[0];
    wordB0 = x0.u[0];
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 8));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word88, 0), fpu[0]);
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x224));
    fpu[0] = fpu.add(fpu[0], part<float>(wordAC, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x228));
    fpu[0] = fpu.add(fpu[0], part<float>(wordA8, 0));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x22C));
    fpu[0] = fpu.add(fpu[0], part<float>(wordA4, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    fpu.push(memory<double>(0xD7A220u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at7AAAC9;
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    edx = entry - 0xAC;
    ecx = entry - 0xA0;
    part<float>(wordAC, 0) = float(fpu.pop());
    wordA0 = x0.u[0];
    enter(c, entry - 0xC0, 0x415510u, 0x7AAAAFu);  // Math_MinFloatByRef
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB0, 0));
    { const u32 bits = memory<u32>(0xCE3D08u); x0 = {}; x0.u[0] = bits; }
    word8C = x0.u[0];
    memory<float>(ebp + 0x240) = float(fpu.pop());
    goto at7AAB1D;
at7AAAC9:
    { const u32 bits = word8C; x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    if (!(x0.f[0] > memory<float>(0xCFA424u))) goto at7AAB1B;
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCE7530u));
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    edx = entry - 0xAC;
    ecx = entry - 0xA0;
    part<float>(wordAC, 0) = float(fpu.pop());
    wordA0 = x0.u[0];
    enter(c, entry - 0xC0, 0x415510u, 0x7AAAFFu);  // Math_MinFloatByRef
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], part<float>(wordB0, 0));
    { const u32 bits = memory<u32>(0xCFA424u); x0 = {}; x0.u[0] = bits; }
    word8C = x0.u[0];
    memory<float>(ebp + 0x240) = float(fpu.pop());
    goto at7AAB1D;
at7AAB1B:
     fpu.drop();
at7AAB1D:
    ecx = memory<u32>(0xE198C4u);
    edx = memory<u32>(ecx + 0x98);
    wordC4 = 1;
    eax = entry - 0x90;
    ebx = ebp + 0x280;
    wordC8 = eax;
    ecx = ebx;
    memory<u32>(edx + 0x5C) = x0.u[0];
    enter(c, entry - 0xC8, 0x793CD0u, 0x7AAB42u);  // CameraRef_TransformPoint
    goto at7AAD47;
at7AAB47:
    fpu.push(part<float>(word98, 0));
    wordC4 = 0;
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A328u));
    edi = (entry - 0xD4);
    ecx = entry - 0x64;
    part<float>(wordAC, 0) = float(fpu.pop());
    ebx = ebp + 0x280;
    fpu.push(part<float>(wordAC, 0));
    part<float>(wordC8, 0) = float(fpu.pop());
    wordD8 = 1;
    wordDC = ecx;
    ecx = ebx;
    enter(c, entry - 0xDC, 0x793AC0u, 0x7AAB78u);  // CameraRef_Resolve
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x228));
    ecx = esi;
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x22C));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x224));
    memory<float>(edi) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    memory<float>(edi + 8) = float(fpu.pop());
    enter(c, entry - 0xD4, 0x794B80u, 0x7AABB1u);  // MovCam_SteerPosition
    wordC4 = 1;
    edx = entry - 0x64;
    wordC8 = edx;
    ecx = ebx;
    enter(c, entry - 0xC8, 0x793AC0u, 0x7AABBFu);  // CameraRef_Resolve
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x224));
    ecx = entry - 0x7C;
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x228));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 0x22C));
    part<float>(word74, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, 0x42B2F0u, 0x7AABEEu);  // Vector3_LengthFloatThreshold
    fpu.push(part<float>(word98, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7AAD47;
    edi = ebp + 0x23C;
    ecx = ebp + 0x230;
    edx = edi;
    enter(c, entry - 0xC0, 0x42B220u, 0x7AAC11u);  // Vector3f_Dot
    eax = memory<u32>(ebp + 0x360);
    fpu.push(memory<float>(eax + 0x4C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A348u));
    fpu[0] = -fpu[0];
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7AAD47;
    ecx = edi;
    enter(c, entry - 0xC0, 0x42B2F0u, 0x7AAC36u);  // Vector3_LengthFloatThreshold
    part<float>(wordB0, 0) = float(fpu.pop());
    edx = ebp + 0x230;
    ecx = entry - 0x7C;
    enter(c, entry - 0xC0, 0x419510u, 0x7AAC49u);  // Vector3f_Normalize
    fpu.push(memory<float>(edi + 4));
    fpu.push(part<float>(word78, 0));
    eax = entry - 0x7C;
    { const double copy = fpu[0]; fpu.push(copy); }
    wordC4 = eax;
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    ecx = edi;
    fpu.push(memory<float>(edi));
    fpu.push(part<float>(word7C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edi + 8));
    fpu.push(part<float>(word74, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(word7C, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word78, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word74, 0) = float(fpu.pop());
    enter(c, entry - 0xC4, 0x42AEE0u, 0x7AAC9Fu);  // Vector3f_SubtractInPlace
    ecx = edi;
    enter(c, entry - 0xC0, 0x42B2F0u, 0x7AACA6u);  // Vector3_LengthFloatThreshold
    fpu.push(memory<double>(0xD7A268u));
    std::swap(fpu[0], fpu[1]);
    ecx = entry - 0x64;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7AACEE;
    edx = edi;
    enter(c, entry - 0xC0, 0x419510u, 0x7AACBFu);  // Vector3f_Normalize
    fpu.push(part<float>(wordB0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    memory<float>(edi) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    goto at7AAD44;
at7AACEE:
    edx = ebp + 0x230;
    enter(c, entry - 0xC0, 0x419510u, 0x7AACF9u);  // Vector3f_Normalize
    fpu.push(memory<float>(eax));
    fpu[0] = -fpu[0];
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = -fpu[0];
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = -fpu[0];
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(wordAC, 0));
    part<float>(word90, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA8, 0));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(wordA4, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    memory<float>(edi) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    memory<float>(edi + 4) = float(fpu.pop());
    fpu.push(part<float>(word88, 0));
at7AAD44:
    memory<float>(edi + 8) = float(fpu.pop());
at7AAD47:
    fpu.push(part<float>(arg1, 0));
    wordC4 = ecx;
    ecx = esi;
    part<float>(wordC4, 0) = float(fpu.pop());
    enter(c, entry - 0xC4, 0x7943D0u, 0x7AAD59u);  // MovCam_IntegratePosition
    ecx = esi;
    enter(c, entry - 0xC0, 0x790540u, 0x7AAD60u);  // MovCam_KeepAboveGround
    fpu.push(memory<float>(0xD7A2F0u));
    wordC4 = ecx;
    ecx = memory<u32>(ebp + 0x220);
    part<float>(wordC4, 0) = float(fpu.pop());
    wordC8 = ecx;
    ecx = esi;
    enter(c, entry - 0xC8, 0x79DA90u, 0x7AAD78u);  // MovCam_CheckSecondaryArrival
    fpu.push(part<float>(word98, 0));
    part<float>(wordC4, 0) = float(fpu.pop());
    edx = (entry - 0xD0);
    wordD4 = 1;
    wordD8 = edx;
    ecx = ebx;
    enter(c, entry - 0xD8, 0x793AC0u, 0x7AAD8Fu);  // CameraRef_Resolve
at7AAD8F:
    ecx = esi;
    enter(c, entry - 0xD0, 0x79D960u, 0x7AAD96u);  // MovCam_CheckArrival
at7AAD96:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0xC);
    ecx = ebp;
    enter(c, entry - 0xC0, edx, 0x7AADA0u);
    edi = wordC0;
    esi = wordBC;
    ebp = wordB8;
    ebx = wordB4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0x7A91A0, "auto_camera_and_input", "MovCam_Step", enter_7A91A0},
};
const bool installed = install(rows);
}  // namespace
}
