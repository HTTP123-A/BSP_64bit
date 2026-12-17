// own/auto_lanef/other.cpp - lane F 17.12: exe functions that had NO row (the translated exe code ran), in their plain form (autocpp/plain.py,
// written from the machine code). Step 1 of removing the guest layer; readable rewrites come later. One row per function, module lanef_plain;
// a row is switched on by its own line ADDR:lanef_plain=1 in replace.ini only after the fault-sim judge rated it equal.
#include "own/auto/plain_support.h"

namespace game::lanef_plain_other {
namespace {
using x32::Cpu;
// 4019A0 Mit_Vec3_RotateAroundAxis_004019A0
void enter_4019A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    fpu.push(memory<float>(ecx + 4));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx));
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word40, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word3C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word38, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word48, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word34, 0) = float(fpu.pop());
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu.push(part<float>(word34, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word24, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word20, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word24, 0));
    fpu[3] = fpu.sub(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word20, 0));
    fpu[3] = fpu.sub(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word1C, 0));
    part<float>(word28, 0) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu.push(part<float>(word28, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu.push(part<float>(word2C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    { const double copy = fpu[5]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word14, 0) = float(fpu.pop());
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word30, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word2C, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word28, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordC, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word8, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word4, 0));
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word24, 0));
    part<float>(wordC, 0) = float(fpu.pop());
    eax = wordC;
    fpu.push(part<float>(word2C, 0));
    memory<u32>(edx) = eax;
    fpu[0] = fpu.add(fpu[0], part<float>(word20, 0));
    part<float>(word8, 0) = float(fpu.pop());
    ecx = word8;
    fpu.push(part<float>(word28, 0));
    memory<u32>(edx + 4) = ecx;
    fpu[0] = fpu.add(fpu[0], part<float>(word1C, 0));
    part<float>(word4, 0) = float(fpu.pop());
    eax = word4;
    memory<u32>(edx + 8) = eax;
    c.esp = entry + 8; return;
}

// 406060 DYN_TwoBufferObject_FreeBuffers_00406060
void enter_406060(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(esi + 8);
    if (eax == 0) goto at406070;
    word4 = eax;
    enter(c, entry - 4, 0xBF6989u, 0x40606Du);  // _free_00bf6989
at406070:
    eax = memory<u32>(esi + 0x14);
    if (eax == 0) goto at40607E;
    word4 = eax;
    enter(c, entry - 4, 0xBF6989u, 0x40607Du);  // _free_00bf6989
    ecx = word4;
at40607E:
    c.esp = entry + 4; return;
}

// 407280 DYN_Vector_FreeBuffer_00407280
void enter_407280(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(eax);
    if (eax == 0) goto at40728D;
    word4 = eax;
    enter(c, entry - 4, 0xBF6989u, 0x40728Cu);  // _free_00bf6989
    ecx = word4;
at40728D:
    c.esp = entry + 4; return;
}

// 407A30 DYN_EdgeHashMap_Destroy_00407A30
void enter_407A30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = eax;
    enter(c, entry - 4, 0x408340u, 0x407A36u);  // DYN_EdgeHashMap_Clear_00408340
    c.esp = entry + 4; return;
}

// 408A78 BSP_LegacySboString_GrowthCommit
void enter_408A78(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    ebx = memory<u32>(ebp + 0xC);
    { const u32 result = u32(ebx); carry = false; zero = result == 0; }
    if (carry || zero) goto at408A9F;
    if (memory<u32>(edi + 0x18) < 0x10u) goto at408A8A;
    eax = memory<u32>(edi + 4);
    goto at408A8D;
at408A8A:
    eax = edi + 4;
at408A8D:
    push(c, ebx);
    push(c, eax);
    eax = memory<u32>(ebp + 8);
    edx = esi + 1;
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xBF672Cu, 0x408A9Cu);
    esp += 0x10u;
at408A9F:
    if (memory<u32>(edi + 0x18) < 0x10u) goto at408AB1;
    ecx = memory<u32>(edi + 4);
    push(c, ecx);
    enter(c, esp, 0xBF65ACu, 0x408AAEu);  // _free
    esp += 4;
at408AB1:
    { const u32 left = esi, right = 0x10u, result = u32(left - right); carry = left < right; }
    ecx = memory<u32>(ebp + 8);
    eax = edi + 4;
    memory<u8>(eax) = u8(0);
    memory<u32>(eax) = ecx;
    memory<u32>(edi + 0x18) = esi;
    memory<u32>(edi + 0x14) = ebx;
    if (carry) goto at408AC9;
    eax = ecx;
at408AC9:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    memory<u8>(eax + ebx) = u8(0);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
}

// 40C720 DYN_Vector_Tidy_0040C720
void enter_40C720(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(esi);
    if (eax == 0) goto at40C72F;
    word4 = eax;
    enter(c, entry - 4, 0xBF6989u, 0x40C72Cu);  // _free_00bf6989
at40C72F:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi) = 0;
    c.esp = entry + 4; return;
}

// 40CBA0 DYN_VectorOfVectors_Destroy_0040CBA0
void enter_40CBA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    if (memory<u32>(esi) == 0) goto at40CBDB;
    word4 = ebx;
    ebx = 0;
    if (memory<u32>(esi + 4) <= ebx) goto at40CBCF;
    word8 = edi;
    edi = 0;
at40CBB0:
    eax = memory<u32>(esi);
    eax += edi;
    eax = memory<u32>(eax);
    if (eax == 0) goto at40CBC3;
    wordC = eax;
    enter(c, entry - 0xC, 0xBF6989u, 0x40CBC0u);  // _free_00bf6989
at40CBC3:
    ebx += 1;
    edi += 0xCu;
    if (ebx < memory<u32>(esi + 4)) goto at40CBB0;
    edi = word8;
at40CBCF:
    eax = memory<u32>(esi);
    word8 = eax;
    enter(c, entry - 8, 0xBF6989u, 0x40CBD7u);  // _free_00bf6989
    ebx = word4;
at40CBDB:
    c.esp = entry + 4; return;
}

// 40CFC0 Mit_FormatString1024_0040CFC0
void enter_40CFC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    ecx = arg2;
    edx = arg1;
    eax = entry + 0xC;
    word4 = eax;
    word8 = ecx;
    wordC = 0x400u;
    word10 = edx;
    enter(c, entry - 0x10, 0xBF7289u, 0x40CFD9u);
    c.esp = entry + 4; return;
}

// 72D5D1 BSP_Gun_SelectBulletRecord
void enter_72D5D1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    push(c, esi);
    esi = ecx;
    if (!zero) goto at72D5E2;
    if (memory<u32>(esi + 0x3AC) == ebx) goto at72D6C9;
at72D5E2:
    if (memory<u32>(esi + 0x3FC) == eax) goto at72D6C9;
    edx = memory<u32>(esi + 0x3A8);
    ecx = eax + eax * 4;
    ecx = edx + ecx * 4;
    memory<u32>(esi + 0x3B4) = ecx;
    ecx = memory<u32>(esi + 0x3F4);
    ecx += 0x74u;
    { const u8 left = memory<u8>(esp + 0x40), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    edx = eax + eax * 8;
    memory<u32>(esi + 0x3FC) = eax;
    eax = memory<u32>(ecx);
    ecx = eax + edx * 8;
    push(c, edi);
    memory<u32>(esi + 0x3F8) = ecx;
    if (!zero) goto at72D682;
    edi = 0;
    if (s32(memory<u32>(esi + 0x448)) <= s32(ebx)) goto at72D682;
    edi = edi;
at72D630:
    ecx = memory<u32>(esi + 0x3F0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(esi + 0x3F4);
    edx = memory<u32>(edx + 0x1F4);
    push(c, eax);
    enter(c, esp, edx, 0x72D647u);
    if (u8(eax) == u8(ebx)) goto at72D664;
    ecx = memory<u32>(esi + 0x3F0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(esi + 0x3F4);
    eax = memory<u32>(eax + 0x1F8);
    push(c, edx);
    enter(c, esp, eax, 0x72D662u);
    goto at72D677;
at72D664:
    fpu.push(memory<float>(0xCFDBF8u));
    push(c, ebx);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    ecx = esi;
    enter(c, esp, 0x72CF00u, 0x72D677u);  // Gun_SetBarrelReloadTimer
at72D677:
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x448))) goto at72D630;
at72D682:
    edi = memory<u32>(esi + 0x3FC);
    push(c, 0xACu);
    ecx = esp + 0x10;
    enter(c, esp, 0x75B430u, 0x72D696u);  // SessionMessage_ConstructBase
    memory<u16>(esp + 0x24) = u16(u16(ebx));
    memory<u8>(esp + 0x26) = u8(u8(ebx));
    memory<u32>(esp + 0x10) = 1;
    memory<u8>(esp + 0x28) = u8(u8(ebx));
    memory<u32>(esp + 0xC) = 0xCFDE3Cu;
    memory<u32>(esp + 0x2C) = edi;
    push(c, ebx);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x40) = ebx;
    enter(c, esp, 0x77C7B0u, 0x72D6C8u);  // SessionOwner_BroadcastMessage
    edi = pop(c);
at72D6C9:
    ecx = memory<u32>(esp + 0x2C);
    esi = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x30u;
    c.esp = esp + 0xC; return;
}

// 73DC70 BSP_Application_ConstructOnlineManagerNonNull
void enter_73DC70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, 0x735520u);
    push(c, 0x735510u);
    ecx = eax;
    enter(c, esp, 0xA40DF0u, 0x73DC81u);  // XLiveSystem_Initialize
    ecx = memory<u32>(0xF8ABE8u);
    memory<u32>(ecx + 0x18) = 0x737D60u;
    { const u32 left = memory<u32>(0xF8ABDCu), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (!zero) goto at73DCCB;
    push(c, 0x4003F0u);
    enter(c, esp, 0xBF681Bu, 0x73DCA7u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x15u;
    if (zero) goto at73DCC4;
    ecx = eax;
    enter(c, esp, 0xA3D060u, 0x73DCC4u);  // NetworkConsoleSend_Construct
at73DCC4:
    memory<u32>(esp + 0x144) = ebx;
at73DCCB:
    setLow(edx, memory<u8>(0xF8899Du));
    { const u8 old = u8(edx), result = u8(0 - old); setLow(edx, result); carry = old != 0; }
    push(c, 0x2Cu);
    edx = carry ? 0xFFFFFFFFu : 0;
    edx &= 0x800u;
    edx += 0x800u;
    esi = edx;
    enter(c, esp, 0xBF681Bu, 0x73DCEAu);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x16u;
    if (zero) goto at73DD09;
    push(c, esi);
    push(c, esi);
    ecx = eax;
    enter(c, esp, 0xA8FE30u, 0x73DD09u);  // ShadowDepthTarget_Construct
at73DD09:
    ecx = ebp;
    memory<u32>(esp + 0x144) = ebx;
    enter(c, esp, 0x73BF80u, 0x73DD17u);  // ShaderCache_PreloadFromScript
    fpu.push(memory<float>(0xF889E4u));
    ecx = memory<u32>(0xF8D394u);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xF0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, 0x73DD31u);
    if (memory<u32>(0xF871B4u) != edi) goto at73DD67;
    push(c, 0x7649B4u);
    enter(c, esp, 0xBF681Bu, 0x73DD43u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x17u;
    if (zero) goto at73DD60;
    ecx = eax;
    enter(c, esp, 0x78C400u, 0x73DD60u);  // NetworkPacketStatistics_Construct
at73DD60:
    memory<u32>(esp + 0x144) = ebx;
at73DD67:
    enter(c, esp, 0x8D88E0u, 0x73DD6Cu);
    push(c, 0xF8u);
    enter(c, esp, 0xBF681Bu, 0x73DD76u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x18u;
    if (zero) goto at73DD93;
    ecx = eax;
    enter(c, esp, 0xA982D0u, 0x73DD93u);  // InputDeviceManager_Construct
at73DD93:
    eax = memory<u32>(0xF8BBF4u);
    memory<u32>(eax + 0xD8) = 0x4B4630u;
    ecx = memory<u32>(0xF8BBF4u);
    memory<u32>(esp + 0x144) = ebx;
    enter(c, esp, 0xA900F0u, 0x73DDB4u);  // InputDeviceTable_ResetSlots
    push(c, 0x1Cu);
    enter(c, esp, 0xBF681Bu, 0x73DDBBu);  // operator_new_00bf681b
    esi = eax;
    esp += 4;
    memory<u32>(esp + 0x10) = esi;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x19u;
    if (zero) goto at73DDF2;
    ecx = esi;
    enter(c, esp, 0x7364A0u, 0x73DDDAu);  // Singleton_Register_00f8c26c
    memory<u32>(esi) = 0xCFEAE8u;
    memory<u32>(esi + 4) = edi;
    memory<u32>(esi + 8) = edi;
    memory<u32>(esi + 0xC) = edi;
    memory<u32>(esi + 0x10) = edi;
    memory<u32>(esi + 0x14) = edi;
    memory<u32>(esi + 0x18) = edi;
at73DDF2:
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x14C) = ebx;
    memory<u32>(esp + 0x18) = edi;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x41DD40u, 0x73DE0Eu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == edi) goto at73DE2C;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCE81C4u);  // "interface/textures/common.ats"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x73DE29u);  // _memcpy
    esp += 0xCu;
at73DE2C:
    ecx = memory<u32>(0xF8C26Cu);
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x148) = 0x1Au;
    enter(c, esp, 0xAF0060u, 0x73DE47u);  // TextureAtlas_Load
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73DE6D;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x73DE66u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x73DE6Du);  // SizedStoragePool_ReturnBlock
at73DE6D:
    push(c, 0x1Cu);
    enter(c, esp, 0xBF681Bu, 0x73DE74u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x1Bu;
    if (zero) goto at73DE91;
    ecx = eax;
    enter(c, esp, 0x740840u, 0x73DE91u);  // DecalSystem_LoadDefinitions
at73DE91:
    push(c, 0xA8u);
    memory<u32>(esp + 0x148) = ebx;
    enter(c, esp, 0xBF681Bu, 0x73DEA2u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x1Cu;
    if (zero) goto at73DEBF;
    ecx = eax;
    enter(c, esp, 0xAD9AC0u, 0x73DEBFu);  // FoliageSystem_LoadTypes
at73DEBF:
    { const u8 left = memory<u8>(0xF88A06u), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(0xF8C210u);
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73DED9;
    push(c, 1);
    goto at73DEDA;
at73DED9:
    push(c, edi);
at73DEDA:
    enter(c, esp, 0xAD71C0u, 0x73DEDFu);  // FoliageSystem_SetEnabled
    push(c, 0x6ACu);
    enter(c, esp, 0xBF681Bu, 0x73DEE9u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x1Du;
    if (zero) goto at73DF06;
    ecx = eax;
    enter(c, esp, 0xB14A10u, 0x73DF06u);  // RenderResources_Construct
at73DF06:
    push(c, 4);
    memory<u32>(esp + 0x148) = ebx;
    enter(c, esp, 0xBF681Bu, 0x73DF14u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x1Eu;
    if (zero) goto at73DF31;
    ecx = eax;
    enter(c, esp, 0xB3C4C0u, 0x73DF31u);  // RenderSingleton0108FED8_Construct_Provisional
at73DF31:
    push(c, 0x14u);
    memory<u32>(esp + 0x148) = ebx;
    enter(c, esp, 0xBF681Bu, 0x73DF3Fu);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x1Fu;
    if (zero) goto at73DF5C;
    ecx = eax;
    enter(c, esp, 0xAD9F90u, 0x73DF5Cu);  // TerrainRenderObject_ConstructSingleton_Provisional
at73DF5C:
    push(c, 0x30u);
    memory<u32>(esp + 0x148) = ebx;
    enter(c, esp, 0xBF681Bu, 0x73DF6Au);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x20u;
    if (zero) goto at73DF87;
    ecx = eax;
    enter(c, esp, 0xAF1450u, 0x73DF87u);  // ParticleSystem_LoadShaders
at73DF87:
    ecx = memory<u32>(0xF8C218u);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    memory<u32>(esp + 0x144) = ebx;
    enter(c, esp, edx, 0x73DF9Bu);
    push(c, 4);
    enter(c, esp, 0xBF681Bu, 0x73DFA2u);  // operator_new_00bf681b
    esi = eax;
    esp += 4;
    memory<u32>(esp + 0x10) = esi;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x21u;
    if (zero) goto at73DFD2;
    ecx = esi;
    enter(c, esp, 0x7366B0u, 0x73DFC1u);  // Singleton_Register_00f8aefc
    push(c, edi);
    push(c, 0xA4D35Cu);
    memory<u32>(esi) = 0xCFEA78u;  // "Pys"
    enter(c, esp, 0xA4D356u, 0x73DFD2u);
at73DFD2:
    push(c, 4);
    memory<u32>(esp + 0x148) = ebx;
    enter(c, esp, 0xBF681Bu, 0x73DFE0u);  // operator_new_00bf681b
    esi = eax;
    esp += 4;
    memory<u32>(esp + 0x10) = esi;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x22u;
    if (zero) goto at73E005;
    ecx = esi;
    enter(c, esp, 0x7367F0u, 0x73DFFFu);  // Singleton_Register_010909b0
    memory<u32>(esi) = 0xCFEAC8u;  // "0zs"
at73E005:
    push(c, 0x34u);
    memory<u32>(esp + 0x148) = ebx;
    enter(c, esp, 0xBF681Bu, 0x73E013u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x23u;
    if (zero) goto at73E030;
    ecx = eax;
    enter(c, esp, 0xAF0B10u, 0x73E030u);  // FoliageGroupManager_Ctor
at73E030:
    push(c, 0x4040u);
    memory<u32>(esp + 0x148) = ebx;
    enter(c, esp, 0xBF681Bu, 0x73E041u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x24u;
    if (zero) goto at73E05E;
    ecx = eax;
    enter(c, esp, 0x73C960u, 0x73E05Eu);  // LocaleTableManager_Construct
at73E05E:
    ecx = 0xF88980u;
    memory<u32>(esp + 0x144) = ebx;
    enter(c, esp, 0x8D4870u, 0x73E06Fu);  // GameSettings_GetLanguageName
    push(c, eax);
    ecx = esp + 0x14;
    enter(c, esp, 0x41E870u, 0x73E079u);  // NativeString_Assign
    ecx = memory<u32>(0xF8BC4Cu);
    eax = esp + 0x10;
    push(c, eax);
    memory<u32>(esp + 0x148) = 0x25u;
    enter(c, esp, 0xAA09D0u, 0x73E094u);  // Localization_SetLanguage
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73E0BA;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x73E0B3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x73E0BAu);  // SizedStoragePool_ReturnBlock
at73E0BA:
    push(c, 1);
    push(c, 7);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = edi;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x41DD40u, 0x73E0CFu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == edi) goto at73E0ED;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCF7774u);  // "globals"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x73E0EAu);  // _memcpy
    esp += 0xCu;
at73E0ED:
    ecx = memory<u32>(0xF8BC4Cu);
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x148) = 0x26u;
    enter(c, esp, 0xAA0D30u, 0x73E108u);  // Localization_RegisterTableName
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73E12E;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x73E127u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x73E12Eu);  // SizedStoragePool_ReturnBlock
at73E12E:
    ecx = memory<u32>(0xF8BC4Cu);
    push(c, edi);
    enter(c, esp, 0xAA06D0u, 0x73E13Au);  // Localization_ReloadTables
    ecx = ebp;
    enter(c, esp, 0x73BAE0u, 0x73E141u);  // FontSystem_LoadDefinitions
    ecx = 0xCFF1A8u;  // "After InitGui"
    enter(c, esp, 0x4C9C90u, 0x73E14Bu);  // Trace_MessageStub
    enter(c, esp, 0x4C14C0u, 0x73E150u);  // DiagnosticSink_GetOrCreate
    push(c, 0x71A0u);
    enter(c, esp, 0xBF55BEu, 0x73E15Au);  // operator_new
    push(c, 0x71A0u);
    esi = eax;
    push(c, edi);
    push(c, esi);
    enter(c, esp, 0xBF79F0u, 0x73E168u);  // _memset
    esp += 0x10u;
    memory<u32>(esp + 0x10) = esi;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x27u;
    if (zero) goto at73E1A8;
    eax = memory<u32>(0xE1AE78u);
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, 0x41E870u, 0x73E18Du);  // NativeString_Assign
    memory<u32>(esp + 0x20) |= 2;
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0x148) = u8(0x28u);
    enter(c, esp, 0x4DDB90u, 0x73E1A6u);  // Game_ConstructActualStorage
    goto at73E1AA;
at73E1A8:
    eax = 0;
at73E1AA:
    { const u8 result = u8(memory<u8>(esp + 0x20) & 2); zero = result == 0; }
    memory<u32>(ebp + 0x14) = eax;
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73E1DA;
    ecx = memory<u32>(esp + 0x30);
    if (ecx == edi) goto at73E1DA;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x73E1D3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x73E1DAu);  // SizedStoragePool_ReturnBlock
at73E1DA:
    edx = memory<u32>(ebp + 0x14);
    setLow(eax, memory<u8>(ebp + 0x1A));
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x18;
    memory<u8>(edx + 0x719D) = u8(u8(eax));
    memory<u32>(esp + 0x18) = edi;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x41DD40u, 0x73E1FBu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == edi) goto at73E219;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCFEB80u);  // "scripts/datatables/inputs.lua"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x73E216u);  // _memcpy
    esp += 0xCu;
at73E219:
    memory<u32>(esp + 0x144) = 0x2Au;
    enter(c, esp, 0x4FC150u, 0x73E229u);  // FileStoreFactory_GetSingleton
    push(c, 0x32u);
    edx = esp + 0x14;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xBE80B0u, 0x73E237u);  // FileStoreFactory_GetOrCreate
    ecx = eax;
    enter(c, esp, 0xBE7AB0u, 0x73E23Eu);  // FileStore_CacheFromVFS
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73E264;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x73E25Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x73E264u);  // SizedStoragePool_ReturnBlock
at73E264:
    push(c, 1);
    push(c, 0x24u);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = edi;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x41DD40u, 0x73E279u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == edi) goto at73E297;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCFEB58u);  // "scripts/datatables/keyboardsetup.lua"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x73E294u);  // _memcpy
    esp += 0xCu;
at73E297:
    memory<u32>(esp + 0x144) = 0x2Bu;
    enter(c, esp, 0x4FC150u, 0x73E2A7u);  // FileStoreFactory_GetSingleton
    push(c, 0x32u);
    edx = esp + 0x14;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xBE80B0u, 0x73E2B5u);  // FileStoreFactory_GetOrCreate
    ecx = eax;
    enter(c, esp, 0xBE7AB0u, 0x73E2BCu);  // FileStore_CacheFromVFS
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73E2E2;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x73E2DBu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x73E2E2u);  // SizedStoragePool_ReturnBlock
at73E2E2:
    push(c, 1);
    push(c, 0x2Bu);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = edi;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x41DD40u, 0x73E2F7u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == edi) goto at73E315;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCFEB2Cu);  // "scripts/datatables/controllerinputnames.lua"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x73E312u);  // _memcpy
    esp += 0xCu;
at73E315:
    memory<u32>(esp + 0x144) = 0x2Cu;
    enter(c, esp, 0x4FC150u, 0x73E325u);  // FileStoreFactory_GetSingleton
    push(c, 0x32u);
    edx = esp + 0x14;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xBE80B0u, 0x73E333u);  // FileStoreFactory_GetOrCreate
    ecx = eax;
    enter(c, esp, 0xBE7AB0u, 0x73E33Au);  // FileStore_CacheFromVFS
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73E360;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x73E359u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x73E360u);  // SizedStoragePool_ReturnBlock
at73E360:
    push(c, 1);
    push(c, 0x25u);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = edi;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x41DD40u, 0x73E375u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == edi) goto at73E393;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCFEB04u);  // "scripts/datatables/controlpresets.lua"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x73E390u);  // _memcpy
    esp += 0xCu;
at73E393:
    memory<u32>(esp + 0x144) = 0x2Du;
    enter(c, esp, 0x4FC150u, 0x73E3A3u);  // FileStoreFactory_GetSingleton
    push(c, 0x32u);
    edx = esp + 0x14;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xBE80B0u, 0x73E3B1u);  // FileStoreFactory_GetOrCreate
    ecx = eax;
    enter(c, esp, 0xBE7AB0u, 0x73E3B8u);  // FileStore_CacheFromVFS
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73E3DE;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x73E3D7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x73E3DEu);  // SizedStoragePool_ReturnBlock
at73E3DE:
    push(c, 1);
    push(c, 0x1Eu);
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x3C) = edi;
    memory<u32>(esp + 0x40) = edi;
    enter(c, esp, 0x41DD40u, 0x73E3F3u);  // NativeString_Resize
    eax = memory<u32>(esp + 0x38);
    if (eax == edi) goto at73E411;
    ecx = memory<u32>(esp + 0x34);
    ecx += 1;
    push(c, ecx);
    push(c, 0xCFF188u);  // "scripts/datatables/scoring.lua"
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0x73E40Eu);  // _memcpy
    esp += 0xCu;
at73E411:
    memory<u32>(esp + 0x144) = 0x2Eu;
    enter(c, esp, 0x4FC150u, 0x73E421u);  // FileStoreFactory_GetSingleton
    push(c, 0x32u);
    edx = esp + 0x38;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0xBE80B0u, 0x73E42Fu);  // FileStoreFactory_GetOrCreate
    ecx = eax;
    enter(c, esp, 0xBE7AB0u, 0x73E436u);  // FileStore_CacheFromVFS
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73E45C;
    ecx = memory<u32>(esp + 0x34);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x73E455u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x73E45Cu);  // SizedStoragePool_ReturnBlock
at73E45C:
    eax = memory<u32>(0xE1AE78u);
    if (eax == edi) goto at73E474;
    push(c, eax);
    enter(c, esp, 0xBF6989u, 0x73E46Bu);  // _free_00bf6989
    esp += 4;
    memory<u32>(0xE1AE78u) = edi;
at73E474:
    ecx = memory<u32>(ebp + 0x14);
    enter(c, esp, 0x4E5540u, 0x73E47Cu);  // Game_BeginStartupSequence
    ecx = 0xF88980u;
    memory<u8>(ebp + 4) = u8(1);
    enter(c, esp, 0x8D5B50u, 0x73E48Au);  // Settings_ApplyAll
    push(c, 0x23Cu);
    enter(c, esp, 0xBF681Bu, 0x73E494u);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x10) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x2Fu;
    if (zero) goto at73E4B1;
    ecx = eax;
    enter(c, esp, 0x757FE0u, 0x73E4B1u);  // MetricsSystem_Construct
at73E4B1:
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = ebx;
    if (zero) goto at73E4C9;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    push(c, 1);
    enter(c, esp, edx, 0x73E4C9u);
at73E4C9:
    push(c, 0xCu);
    enter(c, esp, 0xBF681Bu, 0x73E4D0u);  // operator_new_00bf681b
    esi = eax;
    esp += 4;
    memory<u32>(esp + 0x10) = esi;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x144) = 0x30u;
    if (zero) goto at73E501;
    ecx = esi;
    enter(c, esp, 0x7372A0u, 0x73E4EFu);  // FrameHook_ConstructAndRegister
    x0 = {};
    memory<u32>(esi) = 0xCFEA98u;
    memory<u8>(esi + 4) = u8(0);
    memory<u32>(esi + 8) = x0.u[0];
at73E501:
    ecx = 0xCFF168u;  // "End of cSkeletonAppMidway::Init"
    memory<u32>(esp + 0x144) = ebx;
    enter(c, esp, 0x4C9C90u, 0x73E512u);  // Trace_MessageStub
    ecx = memory<u32>(esp + 0x13C);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x138u;
    c.esp = esp + 0xC; return;
}

// 84B9F0 thunk_0084B9A0
void enter_84B9F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    goto at84B9F0;
at84B9A0:
    word4 = ebx;
    ebx = ecx;
    word8 = esi;
    esi = memory<u32>(ebx + 4);
    if (esi == 0) goto at84B9CE;
    wordC = edi;
    edi = memory<u32>(ebx + 8);
    if (esi == edi) goto at84B9C1;
at84B9B3:
    ecx = esi;
    enter(c, entry - 0xC, 0x4704B0u, 0x84B9BAu);  // HitRecord_Destroy
    esi += 0x54u;
    if (esi != edi) goto at84B9B3;
at84B9C1:
    eax = memory<u32>(ebx + 4);
    word10 = eax;
    enter(c, entry - 0x10, 0xBF65ACu, 0x84B9CAu);  // _free
    edi = wordC;
at84B9CE:
    esi = word8;
    memory<u32>(ebx + 4) = 0;
    memory<u32>(ebx + 8) = 0;
    memory<u32>(ebx + 0xC) = 0;
    ebx = word4;
    c.esp = entry + 4; return;
at84B9F0:
    goto at84B9A0;
}

// 865284 BSP_UnitGunneryAi_InsertRankedCandidate
void enter_865284(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    goto at865284;
at865160:
    eax = memory<u32>(esp + 0x14);
    edx = memory<u32>(esp + 0x1C);
    ecx = 0;
    eax = eax + eax * 2;
    { const u32 left = memory<u32>(edx + eax * 4 + 0x394), right = ecx, result = u32(left - right); zero = result == 0; }
    eax = edx + eax * 4;
    memory<u32>(esp + 0x18) = ecx;
    memory<u32>(esp + 0x38) = ecx;
    memory<u32>(esp + 0x40) = eax;
    if (zero) goto at865884;
    eax = memory<u32>(esp + 0x14);
    ecx = memory<u32>(esp + 0xC);
    if (memory<u8>(eax + ecx + 0x70) == 0) goto at8651A6;
    if (memory<u32>(ecx + eax * 4 + 0x80) == 0) goto at8651A6;
    setLow(ebx, 1);
    goto at8651A8;
at8651A6:
    setLow(ebx, 0);
at8651A8:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    memory<u32>(esp + 0x10) = 0;
    if (zero) goto at8651C0;
    if (memory<u32>(esp + 0x14) != 7) goto at8651C0;
    eax = ecx;
    setLow(ebx, memory<u8>(eax + 0x7C));
at8651C0:
    ecx = memory<u32>(ecx + 0x60);
    edx = memory<u32>(ecx);
    eax = memory<u32>(esp + 0x14);
    edx = memory<u32>(edx + 4);
    push(c, eax);
    enter(c, esp, edx, 0x8651CFu);
    if (u8(eax) == 0) goto at865773;
    edi = memory<u32>(esp + 0x1C);
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ebx = memory<u32>(esp + 0xC);
    if (zero) goto at865442;
    if (memory<u8>(ebx + 0x59) != 0) goto at865442;
    esi = memory<u32>(esp + 0x14);
    if (esi == 7) goto at865442;
    ecx = memory<u32>(edi + 0x54);
    enter(c, esp, 0x8053C0u, 0x865206u);  // Recon_EnsureSlot
    eax = memory<u32>(eax + 0xDE8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x18) = eax;
    if (zero) goto at865442;
    goto at865220;
at865220:
    eax = memory<u32>(esp + 0x18);
    ecx = memory<u32>(eax + 8);
    eax = memory<u32>(ecx + 4);
    edx = esp + 0x2C;
    push(c, edx);
    push(c, eax);
    push(c, esi);
    ecx = ebx;
    memory<u32>(esp + 0x2C) = eax;
    enter(c, esp, 0x863990u, 0x86523Cu);  // UnitGunneryAi_ScoreCandidate
    if (u8(eax) == 0) goto at86542F;
    ecx = memory<u32>(esp + 0x20);
    enter(c, esp, 0x862440u, 0x86524Du);  // Entity_UnitAiSuppressesGunnery
    if (u8(eax) != 0) goto at86542F;
    eax = memory<u32>(esp + 0x20);
    ecx = memory<u32>(ebx + 0x68);
    push(c, eax);
    enter(c, esp, 0x864D90u, 0x865262u);  // UnitGunneryVisibility_Test
    if (u8(eax) == 0) goto at86542F;
    ecx = memory<u32>(esp + 0x20);
    fpu.push(memory<float>(esp + 0x2C));
    esi = esi * 0x61u;
    edx = memory<u32>(ecx + 0xC4);
    edx += esi;
    edx = memory<u32>(edx * 4 + 0xE19BF8);
at865284:
    ecx = 0;
    if (s32(memory<u32>(esp + 0x10)) < 4) goto at865383;
at865291:
    edi = memory<u32>(esp + ecx * 4 + 0x90);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at8652CB;
    if (!less && !zero) goto at8653D5;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653D5;
at8652CB:
    edi = memory<u32>(esp + ecx * 4 + 0x94);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at865305;
    if (!less && !zero) goto at8653C8;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653C8;
at865305:
    edi = memory<u32>(esp + ecx * 4 + 0x98);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at86533F;
    if (!less && !zero) goto at8653CD;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653CD;
at86533F:
    edi = memory<u32>(esp + ecx * 4 + 0x9C);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at865371;
    if (!less && !zero) goto at8653D2;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653D2;
at865371:
    eax = memory<u32>(esp + 0x10);
    ecx += 4;
    eax += 0xFFFFFFFDu;
    if (s32(ecx) < s32(eax)) goto at865291;
at865383:
    if (s32(ecx) >= s32(memory<u32>(esp + 0x10))) goto at8653D5;
    ebx = memory<u32>(esp + 0x10);
at86538D:
    edi = memory<u32>(esp + ecx * 4 + 0x90);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at8653BF;
    if (!less && !zero) goto at8653D5;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653D5;
at8653BF:
    ecx += 1;
    if (s32(ecx) < s32(ebx)) goto at86538D;
    goto at8653D5;
at8653C8:
    ecx += 1;
    goto at8653D5;
at8653CD:
    ecx += 2;
    goto at8653D5;
at8653D2:
    ecx += 3;
at8653D5:
    edx = memory<u32>(esp + 0x10);
     fpu.drop();
    { const u32 left = edx, right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = memory<u32>(esp + 0x20);
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + edx * 8 + 0x1D0) = eax;
    memory<u32>(esp + edx * 8 + 0x1D4) = x0.u[0];
    eax = edx;
    if (less || zero) goto at865415;
    goto at865400;
at865400:
    esi = memory<u32>(esp + eax * 4 + 0x8C);
    memory<u32>(esp + eax * 4 + 0x90) = esi;
    eax -= 1;
    if (s32(eax) > s32(ecx)) goto at865400;
at865415:
    ebx = memory<u32>(esp + 0xC);
    esi = memory<u32>(esp + 0x14);
    edi = memory<u32>(esp + 0x1C);
    memory<u32>(esp + ecx * 4 + 0x90) = edx;
    edx += 1;
    memory<u32>(esp + 0x10) = edx;
at86542F:
    ecx = memory<u32>(esp + 0x18);
    eax = memory<u32>(ecx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x18) = eax;
    if (!zero) goto at865220;
at865442:
    ecx = memory<u32>(ebx + 0x5C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    enter(c, esp, eax, 0x86544Cu);
    { const u32 result = u32(edi); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x18) = esi;
    if (zero) goto at8654AC;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x140);
    ecx = edi;
    enter(c, esp, eax, 0x865462u);
    if (eax == 0) goto at8654AC;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x140);
    ecx = edi;
    enter(c, esp, eax, 0x865472u);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x114);
    enter(c, esp, eax, 0x86547Eu);
    if (eax == 0) goto at8654AC;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x140);
    ecx = edi;
    enter(c, esp, eax, 0x86548Eu);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x114);
    enter(c, esp, eax, 0x86549Au);
    ecx = eax;
    enter(c, esp, 0x71EBF0u, 0x8654A1u);  // WeaponDirector_NewestCommandTarget
    ecx = eax;
    enter(c, esp, 0x521EA0u, 0x8654A8u);  // CommandTarget_ResolveObject
    memory<u32>(esp + 0x38) = eax;
at8654AC:
    if (memory<u32>(esp + 0x38) == esi) goto at865609;
    if (memory<u32>(esp + 0x38) == 0) goto at865609;
    edx = memory<u32>(esp + 0x38);
    eax = memory<u32>(esp + 0x14);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x10);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x863990u, 0x8654D9u);  // UnitGunneryAi_ScoreCandidate
    if (u8(eax) == 0) goto at865609;
    ecx = memory<u32>(esp + 0x1C);
    enter(c, esp, 0x427EB0u, 0x8654EAu);  // EntityPose_GetWorldPositionRefreshed
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    esi = memory<u32>(esp + 0xC);
    memory<u32>(esp + 0x60) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x64) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    esi += 0xBCu;
    ecx = esi;
    memory<u32>(esp + 0x68) = x0.u[0];
    enter(c, esp, 0x63BCD0u, 0x86551Bu);
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0xFC);
    push(c, esi);
    enter(c, esp, eax, 0x86552Au);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x42EE00u, 0x865536u);
    edx = esp + 0x70;
    push(c, edx);
    ecx = esi;
    enter(c, esp, 0x42EDD0u, 0x865542u);
    edi = memory<u32>(esp + 0x48);
    ebx = memory<u32>(esp + 0x10);
at86554A:
    esi = memory<u32>(esp + 0x44);
    if (esi == 0) goto at865558;
    if (esi == memory<u32>(esp + 0x70)) goto at86555D;
at865558:
    enter(c, esp, 0xBF6713u, 0x86555Du);  // LIBCRT_unmatched_00bf6713
at86555D:
    if (edi == memory<u32>(esp + 0x74)) goto at865601;
    if (esi != 0) goto at865570;
    enter(c, esp, 0xBF6713u, 0x865570u);  // LIBCRT_unmatched_00bf6713
at865570:
    if (edi < memory<u32>(esi + 8)) goto at86557A;
    enter(c, esp, 0xBF6713u, 0x86557Au);  // LIBCRT_unmatched_00bf6713
at86557A:
    esi = memory<u32>(edi);
    eax = memory<u32>(esp + 0xC);
    ecx = memory<u32>(eax + 0x68);
    push(c, esi);
    enter(c, esp, 0x864D90u, 0x865589u);  // UnitGunneryVisibility_Test
    if (u8(eax) == 0) goto at8655EB;
    memory<u32>(esp + ebx * 8 + 0x1D0) = esi;
    if (memory<u8>(esi + 0xC8) != 0) goto at8655A4;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x8655A4u);  // EntityPose_RefreshWorld
at8655A4:
    fpu.push(memory<float>(esp + 0x60));
    ecx = esp + 0x78;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    memory<float>(esp + 0x78) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x100));
    memory<float>(esp + 0x7C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    memory<float>(esp + 0x80) = float(fpu.pop());
    enter(c, esp, 0x42B2F0u, 0x8655DAu);  // Vector3_LengthFloatThreshold
    memory<float>(esp + ebx * 8 + 0x1D4) = float(fpu.pop());
    memory<u32>(esp + ebx * 4 + 0x90) = ebx;
    ebx += 1;
at8655EB:
    ecx = memory<u32>(esp + 0x44);
    if (edi < memory<u32>(ecx + 8)) goto at8655F9;
    enter(c, esp, 0xBF6713u, 0x8655F9u);  // LIBCRT_unmatched_00bf6713
at8655F9:
    edi += 4;
    goto at86554A;
at865601:
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x10) = ebx;
at865609:
    edi = memory<u32>(esp + 0x18);
    if (edi == 0) goto at865773;
    eax = memory<u32>(esp + 0x14);
    ebx = memory<u32>(esp + 0xC);
    edx = esp + 0x6C;
    push(c, edx);
    push(c, edi);
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x863990u, 0x86562Bu);  // UnitGunneryAi_ScoreCandidate
    if (u8(eax) == 0) goto at865773;
    esi = memory<u32>(esp + 0x1C);
    if (memory<u8>(esi + 0xC8) != 0) goto at865647;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x865647u);  // EntityPose_RefreshWorld
at865647:
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x58) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x104); x0 = {}; x0.u[0] = bits; }
    esi = ebx + 0xBC;
    ecx = esi;
    memory<u32>(esp + 0x5C) = x0.u[0];
    enter(c, esp, 0x63BCD0u, 0x86567Eu);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0xFC);
    push(c, esi);
    ecx = edi;
    enter(c, esp, eax, 0x86568Bu);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x42EE00u, 0x865697u);
    edx = esp + 0x4C;
    push(c, edx);
    ecx = esi;
    enter(c, esp, 0x42EDD0u, 0x8656A3u);
    edi = memory<u32>(esp + 0x28);
    ebx = memory<u32>(esp + 0x10);
at8656AB:
    esi = memory<u32>(esp + 0x24);
    if (esi == 0) goto at8656B9;
    if (esi == memory<u32>(esp + 0x4C)) goto at8656BE;
at8656B9:
    enter(c, esp, 0xBF6713u, 0x8656BEu);  // LIBCRT_unmatched_00bf6713
at8656BE:
    if (edi == memory<u32>(esp + 0x50)) goto at86576B;
    if (esi != 0) goto at8656D1;
    enter(c, esp, 0xBF6713u, 0x8656D1u);  // LIBCRT_unmatched_00bf6713
at8656D1:
    if (edi < memory<u32>(esi + 8)) goto at8656DB;
    enter(c, esp, 0xBF6713u, 0x8656DBu);  // LIBCRT_unmatched_00bf6713
at8656DB:
    esi = memory<u32>(edi);
    eax = memory<u32>(esp + 0xC);
    ecx = memory<u32>(eax + 0x68);
    push(c, esi);
    enter(c, esp, 0x864D90u, 0x8656EAu);  // UnitGunneryVisibility_Test
    if (u8(eax) == 0) goto at865755;
    memory<u32>(esp + ebx * 8 + 0x1D0) = esi;
    if (memory<u8>(esi + 0xC8) != 0) goto at865705;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x865705u);  // EntityPose_RefreshWorld
at865705:
    fpu.push(memory<float>(esp + 0x54));
    ecx = esp + 0x84;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    memory<float>(esp + 0x84) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x100));
    memory<float>(esp + 0x88) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    memory<float>(esp + 0x8C) = float(fpu.pop());
    enter(c, esp, 0x42B2F0u, 0x865744u);  // Vector3_LengthFloatThreshold
    memory<float>(esp + ebx * 8 + 0x1D4) = float(fpu.pop());
    memory<u32>(esp + ebx * 4 + 0x90) = ebx;
    ebx += 1;
at865755:
    ecx = memory<u32>(esp + 0x24);
    if (edi < memory<u32>(ecx + 8)) goto at865763;
    enter(c, esp, 0xBF6713u, 0x865763u);  // LIBCRT_unmatched_00bf6713
at865763:
    edi += 4;
    goto at8656AB;
at86576B:
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x10) = ebx;
at865773:
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edx + 0x398);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (zero) goto at865884;
    ecx = memory<u32>(esp + 0x10);
    ecx += 0xFFFFFFFFu;
    memory<u32>(esp + 0x40) = ecx;
    goto at86579A;
at865796:
    eax = memory<u32>(esp + 0x20);
at86579A:
    ebx = memory<u32>(esp + 0x40);
    { const u32 result = u32(ebx); less = s32(result) < 0; }
    edi = memory<u32>(eax + 8);
    if (less) goto at86586A;
    esp = esp;
at8657B0:
    esi = memory<u32>(esp + ebx * 4 + 0x90);
    ecx = edi;
    esi = esp + esi * 8 + 0x1D0;
    enter(c, esp, 0x5459E0u, 0x8657C5u);  // Gun_IsTorpedoClassLauncher
    if (u8(eax) == 0) goto at8657F2;
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    enter(c, esp, eax, 0x8657D4u);
    if (u8(eax) == 0) goto at8657F2;
    fpu.push(memory<float>(esi + 4));
    ecx = edi;
    memory<double>(esp + 0x38) = fpu.pop();
    enter(c, esp, 0x729B90u, 0x8657E6u);  // Gun_MinimumAirEngagementRange
    fpu.push(memory<double>(esp + 0x38));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at865822;
at8657F2:
    ecx = memory<u32>(esi);
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x729BC0u, 0x8657FCu);  // Gun_BotSlotAcceptsTarget
    if (u8(eax) == 0) goto at865822;
    edx = memory<u32>(esp + 0x18);
    setLow(eax, (memory<u32>(esi) == edx) ? 1 : 0);
    { const u32 left = memory<u32>(esp + 0x14), right = 7, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x30) = u8(u8(eax));
    if (!zero) goto at865829;
    if (u8(eax) == 0) goto at865829;
    eax = memory<u32>(esp + 0xC);
    if (memory<u8>(eax + 0x7D) != 0) goto at865829;
at865822:
    ebx -= 1;
    if (s32(ebx) >= 0) goto at8657B0;
    goto at86586A;
at865829:
    ecx = memory<u32>(esp + 0x30);
    edx = memory<u32>(esi);
    push(c, ecx);
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x727F10u, 0x865838u);  // Gun_SetBotFireTarget
    eax = memory<u32>(edi + 0x3F4);
    eax = memory<u32>(eax + 0x80);
    if (eax == 2) goto at865858;
    if (eax == 3) goto at865858;
    if (eax == 4) goto at865858;
    if (eax != 6) goto at865865;
at865858:
    ecx = memory<u32>(esi);
    push(c, edi);
    push(c, ecx);
    ecx = memory<u32>(esp + 0x14);
    enter(c, esp, 0x864CA0u, 0x865865u);  // UnitGunneryAi_AddGunToTargetRecord
at865865:
    if (memory<u32>(esi) != 0) goto at865871;
at86586A:
    ecx = edi;
    enter(c, esp, 0x728000u, 0x865871u);  // Gun_ClearBotFireTarget
at865871:
    edx = memory<u32>(esp + 0x20);
    eax = memory<u32>(edx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (!zero) goto at865796;
at865884:
    eax = memory<u32>(esp + 0x14);
    eax += 1;
    { const u32 left = eax, right = 0xCu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = eax;
    if (less) goto at865160;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

// 8657A3 BSP_UnitGunneryAi_WalkCandidatesForGun
void enter_8657A3(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    goto at8657A3;
at865160:
    eax = memory<u32>(esp + 0x14);
    edx = memory<u32>(esp + 0x1C);
    ecx = 0;
    eax = eax + eax * 2;
    { const u32 left = memory<u32>(edx + eax * 4 + 0x394), right = ecx, result = u32(left - right); zero = result == 0; }
    eax = edx + eax * 4;
    memory<u32>(esp + 0x18) = ecx;
    memory<u32>(esp + 0x38) = ecx;
    memory<u32>(esp + 0x40) = eax;
    if (zero) goto at865884;
    eax = memory<u32>(esp + 0x14);
    ecx = memory<u32>(esp + 0xC);
    if (memory<u8>(eax + ecx + 0x70) == 0) goto at8651A6;
    if (memory<u32>(ecx + eax * 4 + 0x80) == 0) goto at8651A6;
    setLow(ebx, 1);
    goto at8651A8;
at8651A6:
    setLow(ebx, 0);
at8651A8:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    memory<u32>(esp + 0x10) = 0;
    if (zero) goto at8651C0;
    if (memory<u32>(esp + 0x14) != 7) goto at8651C0;
    eax = ecx;
    setLow(ebx, memory<u8>(eax + 0x7C));
at8651C0:
    ecx = memory<u32>(ecx + 0x60);
    edx = memory<u32>(ecx);
    eax = memory<u32>(esp + 0x14);
    edx = memory<u32>(edx + 4);
    push(c, eax);
    enter(c, esp, edx, 0x8651CFu);
    if (u8(eax) == 0) goto at865773;
    edi = memory<u32>(esp + 0x1C);
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ebx = memory<u32>(esp + 0xC);
    if (zero) goto at865442;
    if (memory<u8>(ebx + 0x59) != 0) goto at865442;
    esi = memory<u32>(esp + 0x14);
    if (esi == 7) goto at865442;
    ecx = memory<u32>(edi + 0x54);
    enter(c, esp, 0x8053C0u, 0x865206u);  // Recon_EnsureSlot
    eax = memory<u32>(eax + 0xDE8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x18) = eax;
    if (zero) goto at865442;
    goto at865220;
at865220:
    eax = memory<u32>(esp + 0x18);
    ecx = memory<u32>(eax + 8);
    eax = memory<u32>(ecx + 4);
    edx = esp + 0x2C;
    push(c, edx);
    push(c, eax);
    push(c, esi);
    ecx = ebx;
    memory<u32>(esp + 0x2C) = eax;
    enter(c, esp, 0x863990u, 0x86523Cu);  // UnitGunneryAi_ScoreCandidate
    if (u8(eax) == 0) goto at86542F;
    ecx = memory<u32>(esp + 0x20);
    enter(c, esp, 0x862440u, 0x86524Du);  // Entity_UnitAiSuppressesGunnery
    if (u8(eax) != 0) goto at86542F;
    eax = memory<u32>(esp + 0x20);
    ecx = memory<u32>(ebx + 0x68);
    push(c, eax);
    enter(c, esp, 0x864D90u, 0x865262u);  // UnitGunneryVisibility_Test
    if (u8(eax) == 0) goto at86542F;
    ecx = memory<u32>(esp + 0x20);
    fpu.push(memory<float>(esp + 0x2C));
    esi = esi * 0x61u;
    edx = memory<u32>(ecx + 0xC4);
    edx += esi;
    edx = memory<u32>(edx * 4 + 0xE19BF8);
    ecx = 0;
    if (s32(memory<u32>(esp + 0x10)) < 4) goto at865383;
at865291:
    edi = memory<u32>(esp + ecx * 4 + 0x90);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at8652CB;
    if (!less && !zero) goto at8653D5;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653D5;
at8652CB:
    edi = memory<u32>(esp + ecx * 4 + 0x94);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at865305;
    if (!less && !zero) goto at8653C8;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653C8;
at865305:
    edi = memory<u32>(esp + ecx * 4 + 0x98);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at86533F;
    if (!less && !zero) goto at8653CD;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653CD;
at86533F:
    edi = memory<u32>(esp + ecx * 4 + 0x9C);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at865371;
    if (!less && !zero) goto at8653D2;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653D2;
at865371:
    eax = memory<u32>(esp + 0x10);
    ecx += 4;
    eax += 0xFFFFFFFDu;
    if (s32(ecx) < s32(eax)) goto at865291;
at865383:
    if (s32(ecx) >= s32(memory<u32>(esp + 0x10))) goto at8653D5;
    ebx = memory<u32>(esp + 0x10);
at86538D:
    edi = memory<u32>(esp + ecx * 4 + 0x90);
    eax = memory<u32>(esp + edi * 8 + 0x1D0);
    eax = memory<u32>(eax + 0xC4);
    eax += esi;
    eax = memory<u32>(eax * 4 + 0xE19BF8);
    { const u32 left = edx, right = eax, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (less) goto at8653BF;
    if (!less && !zero) goto at8653D5;
    fpu.push(memory<float>(esp + edi * 8 + 0x1D4));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at8653D5;
at8653BF:
    ecx += 1;
    if (s32(ecx) < s32(ebx)) goto at86538D;
    goto at8653D5;
at8653C8:
    ecx += 1;
    goto at8653D5;
at8653CD:
    ecx += 2;
    goto at8653D5;
at8653D2:
    ecx += 3;
at8653D5:
    edx = memory<u32>(esp + 0x10);
     fpu.drop();
    { const u32 left = edx, right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = memory<u32>(esp + 0x20);
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + edx * 8 + 0x1D0) = eax;
    memory<u32>(esp + edx * 8 + 0x1D4) = x0.u[0];
    eax = edx;
    if (less || zero) goto at865415;
    goto at865400;
at865400:
    esi = memory<u32>(esp + eax * 4 + 0x8C);
    memory<u32>(esp + eax * 4 + 0x90) = esi;
    eax -= 1;
    if (s32(eax) > s32(ecx)) goto at865400;
at865415:
    ebx = memory<u32>(esp + 0xC);
    esi = memory<u32>(esp + 0x14);
    edi = memory<u32>(esp + 0x1C);
    memory<u32>(esp + ecx * 4 + 0x90) = edx;
    edx += 1;
    memory<u32>(esp + 0x10) = edx;
at86542F:
    ecx = memory<u32>(esp + 0x18);
    eax = memory<u32>(ecx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x18) = eax;
    if (!zero) goto at865220;
at865442:
    ecx = memory<u32>(ebx + 0x5C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    enter(c, esp, eax, 0x86544Cu);
    { const u32 result = u32(edi); zero = result == 0; }
    esi = eax;
    memory<u32>(esp + 0x18) = esi;
    if (zero) goto at8654AC;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x140);
    ecx = edi;
    enter(c, esp, eax, 0x865462u);
    if (eax == 0) goto at8654AC;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x140);
    ecx = edi;
    enter(c, esp, eax, 0x865472u);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x114);
    enter(c, esp, eax, 0x86547Eu);
    if (eax == 0) goto at8654AC;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x140);
    ecx = edi;
    enter(c, esp, eax, 0x86548Eu);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x114);
    enter(c, esp, eax, 0x86549Au);
    ecx = eax;
    enter(c, esp, 0x71EBF0u, 0x8654A1u);  // WeaponDirector_NewestCommandTarget
    ecx = eax;
    enter(c, esp, 0x521EA0u, 0x8654A8u);  // CommandTarget_ResolveObject
    memory<u32>(esp + 0x38) = eax;
at8654AC:
    if (memory<u32>(esp + 0x38) == esi) goto at865609;
    if (memory<u32>(esp + 0x38) == 0) goto at865609;
    edx = memory<u32>(esp + 0x38);
    eax = memory<u32>(esp + 0x14);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x10);
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0x863990u, 0x8654D9u);  // UnitGunneryAi_ScoreCandidate
    if (u8(eax) == 0) goto at865609;
    ecx = memory<u32>(esp + 0x1C);
    enter(c, esp, 0x427EB0u, 0x8654EAu);  // EntityPose_GetWorldPositionRefreshed
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    esi = memory<u32>(esp + 0xC);
    memory<u32>(esp + 0x60) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x64) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    esi += 0xBCu;
    ecx = esi;
    memory<u32>(esp + 0x68) = x0.u[0];
    enter(c, esp, 0x63BCD0u, 0x86551Bu);
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0xFC);
    push(c, esi);
    enter(c, esp, eax, 0x86552Au);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x42EE00u, 0x865536u);
    edx = esp + 0x70;
    push(c, edx);
    ecx = esi;
    enter(c, esp, 0x42EDD0u, 0x865542u);
    edi = memory<u32>(esp + 0x48);
    ebx = memory<u32>(esp + 0x10);
at86554A:
    esi = memory<u32>(esp + 0x44);
    if (esi == 0) goto at865558;
    if (esi == memory<u32>(esp + 0x70)) goto at86555D;
at865558:
    enter(c, esp, 0xBF6713u, 0x86555Du);  // LIBCRT_unmatched_00bf6713
at86555D:
    if (edi == memory<u32>(esp + 0x74)) goto at865601;
    if (esi != 0) goto at865570;
    enter(c, esp, 0xBF6713u, 0x865570u);  // LIBCRT_unmatched_00bf6713
at865570:
    if (edi < memory<u32>(esi + 8)) goto at86557A;
    enter(c, esp, 0xBF6713u, 0x86557Au);  // LIBCRT_unmatched_00bf6713
at86557A:
    esi = memory<u32>(edi);
    eax = memory<u32>(esp + 0xC);
    ecx = memory<u32>(eax + 0x68);
    push(c, esi);
    enter(c, esp, 0x864D90u, 0x865589u);  // UnitGunneryVisibility_Test
    if (u8(eax) == 0) goto at8655EB;
    memory<u32>(esp + ebx * 8 + 0x1D0) = esi;
    if (memory<u8>(esi + 0xC8) != 0) goto at8655A4;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x8655A4u);  // EntityPose_RefreshWorld
at8655A4:
    fpu.push(memory<float>(esp + 0x60));
    ecx = esp + 0x78;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    memory<float>(esp + 0x78) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x100));
    memory<float>(esp + 0x7C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    memory<float>(esp + 0x80) = float(fpu.pop());
    enter(c, esp, 0x42B2F0u, 0x8655DAu);  // Vector3_LengthFloatThreshold
    memory<float>(esp + ebx * 8 + 0x1D4) = float(fpu.pop());
    memory<u32>(esp + ebx * 4 + 0x90) = ebx;
    ebx += 1;
at8655EB:
    ecx = memory<u32>(esp + 0x44);
    if (edi < memory<u32>(ecx + 8)) goto at8655F9;
    enter(c, esp, 0xBF6713u, 0x8655F9u);  // LIBCRT_unmatched_00bf6713
at8655F9:
    edi += 4;
    goto at86554A;
at865601:
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x10) = ebx;
at865609:
    edi = memory<u32>(esp + 0x18);
    if (edi == 0) goto at865773;
    eax = memory<u32>(esp + 0x14);
    ebx = memory<u32>(esp + 0xC);
    edx = esp + 0x6C;
    push(c, edx);
    push(c, edi);
    push(c, eax);
    ecx = ebx;
    enter(c, esp, 0x863990u, 0x86562Bu);  // UnitGunneryAi_ScoreCandidate
    if (u8(eax) == 0) goto at865773;
    esi = memory<u32>(esp + 0x1C);
    if (memory<u8>(esi + 0xC8) != 0) goto at865647;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x865647u);  // EntityPose_RefreshWorld
at865647:
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x58) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x104); x0 = {}; x0.u[0] = bits; }
    esi = ebx + 0xBC;
    ecx = esi;
    memory<u32>(esp + 0x5C) = x0.u[0];
    enter(c, esp, 0x63BCD0u, 0x86567Eu);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0xFC);
    push(c, esi);
    ecx = edi;
    enter(c, esp, eax, 0x86568Bu);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x42EE00u, 0x865697u);
    edx = esp + 0x4C;
    push(c, edx);
    ecx = esi;
    enter(c, esp, 0x42EDD0u, 0x8656A3u);
    edi = memory<u32>(esp + 0x28);
    ebx = memory<u32>(esp + 0x10);
at8656AB:
    esi = memory<u32>(esp + 0x24);
    if (esi == 0) goto at8656B9;
    if (esi == memory<u32>(esp + 0x4C)) goto at8656BE;
at8656B9:
    enter(c, esp, 0xBF6713u, 0x8656BEu);  // LIBCRT_unmatched_00bf6713
at8656BE:
    if (edi == memory<u32>(esp + 0x50)) goto at86576B;
    if (esi != 0) goto at8656D1;
    enter(c, esp, 0xBF6713u, 0x8656D1u);  // LIBCRT_unmatched_00bf6713
at8656D1:
    if (edi < memory<u32>(esi + 8)) goto at8656DB;
    enter(c, esp, 0xBF6713u, 0x8656DBu);  // LIBCRT_unmatched_00bf6713
at8656DB:
    esi = memory<u32>(edi);
    eax = memory<u32>(esp + 0xC);
    ecx = memory<u32>(eax + 0x68);
    push(c, esi);
    enter(c, esp, 0x864D90u, 0x8656EAu);  // UnitGunneryVisibility_Test
    if (u8(eax) == 0) goto at865755;
    memory<u32>(esp + ebx * 8 + 0x1D0) = esi;
    if (memory<u8>(esi + 0xC8) != 0) goto at865705;
    ecx = esi;
    enter(c, esp, 0x414DB0u, 0x865705u);  // EntityPose_RefreshWorld
at865705:
    fpu.push(memory<float>(esp + 0x54));
    ecx = esp + 0x84;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0xFC));
    memory<float>(esp + 0x84) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x100));
    memory<float>(esp + 0x88) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x5C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x104));
    memory<float>(esp + 0x8C) = float(fpu.pop());
    enter(c, esp, 0x42B2F0u, 0x865744u);  // Vector3_LengthFloatThreshold
    memory<float>(esp + ebx * 8 + 0x1D4) = float(fpu.pop());
    memory<u32>(esp + ebx * 4 + 0x90) = ebx;
    ebx += 1;
at865755:
    ecx = memory<u32>(esp + 0x24);
    if (edi < memory<u32>(ecx + 8)) goto at865763;
    enter(c, esp, 0xBF6713u, 0x865763u);  // LIBCRT_unmatched_00bf6713
at865763:
    edi += 4;
    goto at8656AB;
at86576B:
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x10) = ebx;
at865773:
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edx + 0x398);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (zero) goto at865884;
    ecx = memory<u32>(esp + 0x10);
    ecx += 0xFFFFFFFFu;
    memory<u32>(esp + 0x40) = ecx;
    goto at86579A;
at865796:
    eax = memory<u32>(esp + 0x20);
at86579A:
    ebx = memory<u32>(esp + 0x40);
    { const u32 result = u32(ebx); less = s32(result) < 0; }
    edi = memory<u32>(eax + 8);
at8657A3:
    if (less) goto at86586A;
    esp = esp;
at8657B0:
    esi = memory<u32>(esp + ebx * 4 + 0x90);
    ecx = edi;
    esi = esp + esi * 8 + 0x1D0;
    enter(c, esp, 0x5459E0u, 0x8657C5u);  // Gun_IsTorpedoClassLauncher
    if (u8(eax) == 0) goto at8657F2;
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    enter(c, esp, eax, 0x8657D4u);
    if (u8(eax) == 0) goto at8657F2;
    fpu.push(memory<float>(esi + 4));
    ecx = edi;
    memory<double>(esp + 0x38) = fpu.pop();
    enter(c, esp, 0x729B90u, 0x8657E6u);  // Gun_MinimumAirEngagementRange
    fpu.push(memory<double>(esp + 0x38));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at865822;
at8657F2:
    ecx = memory<u32>(esi);
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x729BC0u, 0x8657FCu);  // Gun_BotSlotAcceptsTarget
    if (u8(eax) == 0) goto at865822;
    edx = memory<u32>(esp + 0x18);
    setLow(eax, (memory<u32>(esi) == edx) ? 1 : 0);
    { const u32 left = memory<u32>(esp + 0x14), right = 7, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x30) = u8(u8(eax));
    if (!zero) goto at865829;
    if (u8(eax) == 0) goto at865829;
    eax = memory<u32>(esp + 0xC);
    if (memory<u8>(eax + 0x7D) != 0) goto at865829;
at865822:
    ebx -= 1;
    if (s32(ebx) >= 0) goto at8657B0;
    goto at86586A;
at865829:
    ecx = memory<u32>(esp + 0x30);
    edx = memory<u32>(esi);
    push(c, ecx);
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x727F10u, 0x865838u);  // Gun_SetBotFireTarget
    eax = memory<u32>(edi + 0x3F4);
    eax = memory<u32>(eax + 0x80);
    if (eax == 2) goto at865858;
    if (eax == 3) goto at865858;
    if (eax == 4) goto at865858;
    if (eax != 6) goto at865865;
at865858:
    ecx = memory<u32>(esi);
    push(c, edi);
    push(c, ecx);
    ecx = memory<u32>(esp + 0x14);
    enter(c, esp, 0x864CA0u, 0x865865u);  // UnitGunneryAi_AddGunToTargetRecord
at865865:
    if (memory<u32>(esi) != 0) goto at865871;
at86586A:
    ecx = edi;
    enter(c, esp, 0x728000u, 0x865871u);  // Gun_ClearBotFireTarget
at865871:
    edx = memory<u32>(esp + 0x20);
    eax = memory<u32>(edx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x20) = eax;
    if (!zero) goto at865796;
at865884:
    eax = memory<u32>(esp + 0x14);
    eax += 1;
    { const u32 left = eax, right = 0xCu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = eax;
    if (less) goto at865160;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

// 8D97A0 FUN_008d97a0
void enter_8D97A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    edi = 0;
    if (s32(memory<u32>(0xF88BC0u)) <= s32(edi)) goto at8D981C;
    esi = 0xF88A50u;
at8D97B2:
    ecx = ebp;
    enter(c, esp, 0x8D8A70u, 0x8D97B9u);  // SceneTokenizer_PeekToken
    edx = memory<u32>(esi);
    ecx = eax;
    enter(c, esp, 0x438E10u, 0x8D97C2u);  // CString_CompareInsensitive
    edx = memory<u32>(esi + 4);
    ecx = memory<u32>(esp + 0x1C);
    setLow(ebx, (eax == 0) ? 1 : 0);
    enter(c, esp, 0x438E10u, 0x8D97D3u);  // CString_CompareInsensitive
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(ebx) == 0) goto at8D97E0;
    if (u8(eax) != 0) goto at8D9828;
at8D97E0:
    ecx = ebp;
    enter(c, esp, 0x8D8A70u, 0x8D97E7u);  // SceneTokenizer_PeekToken
    edx = memory<u32>(esi + 4);
    ecx = eax;
    enter(c, esp, 0x438E10u, 0x8D97F1u);  // CString_CompareInsensitive
    edx = memory<u32>(esi);
    ecx = memory<u32>(esp + 0x1C);
    setLow(ebx, (eax == 0) ? 1 : 0);
    enter(c, esp, 0x438E10u, 0x8D9801u);  // CString_CompareInsensitive
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(ebx) == 0) goto at8D980E;
    if (u8(eax) != 0) goto at8D9886;
at8D980E:
    edi += 1;
    esi += 0x10u;
    if (s32(edi) < s32(memory<u32>(0xF88BC0u))) goto at8D97B2;
at8D981C:
    fpu.push(memory<float>(esp + 0x18));
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    ebp = pop(c);
    ecx = pop(c);
    c.esp = esp + 0xC; return;
at8D9828:
    eax = ebp + 0x405;
    edx = ebp + 5;
    edx -= eax;
at8D9833:
    setLow(ecx, memory<u8>(edx + eax));
    memory<u8>(eax) = u8(u8(ecx));
    eax += 1;
    if (u8(ecx) != 0) goto at8D9833;
    edi = edi << 4;
    edi += 0xF88A50u;
    memory<u8>(ebp + 0x805) = u8(u8(ecx));
    fpu.push(memory<float>(edi + 8));
    if (memory<u8>(edi + 0xC) == u8(ecx)) goto at8D986A;
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x18));
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    ebp = pop(c);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    ecx = pop(c);
    c.esp = esp + 0xC; return;
at8D986A:
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    memory<float>(esp + 0xC) = float(fpu.pop());
    ebp = pop(c);
    fpu.push(memory<float>(esp + 8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    ecx = pop(c);
    c.esp = esp + 0xC; return;
at8D9886:
    ecx = ebp;
    enter(c, esp, 0x8D8960u, 0x8D988Du);  // SceneTokenizer_ConsumeToken
    fpu.push(memory<float>(esp + 0x18));
    edi = edi << 4;
    edi += 0xF88A50u;
    if (memory<u8>(edi + 0xC) == 0) goto at8D98B7;
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.div(fpu[0], memory<float>(edi + 8));
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    ebp = pop(c);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    ecx = pop(c);
    c.esp = esp + 0xC; return;
at8D98B7:
    fpu[0] = fpu.div(fpu[0], memory<float>(edi + 8));
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    ebp = pop(c);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    ecx = pop(c);
    c.esp = esp + 0xC; return;
}

// 953EC4 BSP_Unit_ClearInferiorFailureProperty_SplitTail
void enter_953EC4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    push(c, esi);
    esi = ecx;
    if (zero) goto at953F3E;
    push(c, 0xCF0B74u);  // "InferiorFailure"
    push(c, eax);
    enter(c, esp, 0xBF7FBFu, 0x953ED4u);  // __stricmp
    esp += 8;
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == u8(ebx)) goto at953F3E;
    push(c, 0x7Eu);
    ecx = esp + 0xC;
    enter(c, esp, 0x75B430u, 0x953EEBu);  // SessionMessage_ConstructBase
    { const u32 bits = memory<u32>(0xCF8B3Cu); x0 = {}; x0.u[0] = bits; }
    memory<u16>(esp + 0x20) = u16(u16(ebx));
    memory<u8>(esp + 0x22) = u8(u8(ebx));
    memory<u32>(esp + 0xC) = 1;
    memory<u8>(esp + 0x24) = u8(u8(ebx));
    memory<u32>(esp + 0x28) = x0.u[0];
    memory<u32>(esp + 8) = 0xD1A590u;
    push(c, ebx);
    push(c, 7);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x40) = ebx;
    enter(c, esp, 0x77C2A0u, 0x953F29u);  // Session_RouteMessage
    esi = pop(c);
    setLow(eax, 1);
    ebx = pop(c);
    ecx = memory<u32>(esp + 0x24);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x30u;
    c.esp = esp + 0xC; return;
at953F3E:
    ecx = memory<u32>(esp + 0x2C);
    esi = pop(c);
    setLow(eax, 0);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x30u;
    c.esp = esp + 0xC; return;
}

// 99E1CC BSP_PilotBot_RollLimitFromPitchError
void enter_99E1CC(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3], &x4 = c.x[4];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    enter(c, esp, 0x419010u, 0x99E1D1u);  // Math_InterpolateClamped
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at99E1EF;
    { const u32 bits = memory<u32>(esp + 0x1C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x18) = x0.u[0];
at99E1EF:
    { const u32 bits = memory<u32>(0xCE3958u); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x54;
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(0xCE7D7Cu); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    edx = esp + 0x54;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x54) = x0.u[0];
    enter(c, esp, 0x415690u, 0x99E21Du);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x18);
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0x58;
    ecx = esp + 0x28;
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, 0x415690u, 0x99E243u);  // Math_ClampInPlace
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(0xD7A208u); x4 = {}; x4.u[0] = bits; }
    { const u32 bits = memory<u32>(0xD7A24Cu); x3 = {}; x3.u[0] = bits; }
    x2 = {};
    memory<u32>(esi + 0x2C4) = x0.u[0];
    memory<u32>(esi + 0x2CC) = 1;
    if (memory<u32>(esi + 0x2CC) != 1) goto at99E3BF;
    fpu.push(memory<float>(esi + 0x2C8));
    ecx = esi + 0x2C8;
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<double>(0xCE3D28u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E2BA;
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x3C);
    push(c, ecx);
    ecx = esi + 0x2C4;
    edx = esp + 0x58;
    memory<u32>(esp + 0x58) = x0.u[0];
    enter(c, esp, 0x415690u, 0x99E2BAu);  // Math_ClampInPlace
at99E2BA:
    fpu.push(memory<float>(esp + 0x34));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x2C4));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x438B10u, 0x99E2D3u);  // Math_SubtractWrappedAngle
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x18) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at99E2F5;
    memory<u32>(esp + 0x3C) = x0.u[0];
    goto at99E307;
at99E2F5:
    { const u32 bits = memory<u32>(0xD7A208u); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    memory<u32>(esp + 0x3C) = x1.u[0];
at99E307:
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<float>(ebx + 0x40));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E319;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x44));
    goto at99E33A;
at99E319:
    { const double left = x0.f[0], right = memory<float>(0xD7A218u); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    { const u32 bits = memory<u32>(0xE0E2F4u); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x1.u[0];
    if (carry || zero) goto at99E337;
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x48));
    goto at99E33A;
at99E337:
    fpu[0] = fpu.add(fpu[0], memory<float>(ebx + 0x48));
at99E33A:
    eax = memory<u32>(esi + 0x2F4);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1A8));
    esp -= 0x14u;
    memory<float>(esp + 0x68) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x1BC));
    fpu[0] = fpu.div(fpu[0], memory<float>(ebx));
    memory<float>(esp + 0x68) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x68));
    memory<float>(esp + 0x68) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(0xD7A260u));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x68));
    memory<float>(esp + 8) = float(fpu[0]);
    fpu.push(1.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu[0] = -fpu[0];
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x419010u, 0x99E395u);  // Math_InterpolateClamped
    { const u32 bits = memory<u32>(0xD7A208u); x4 = {}; x4.u[0] = bits; }
    memory<float>(esi + 0x290) = float(fpu.pop());
    { const u32 bits = memory<u32>(0xD7A24Cu); x3 = {}; x3.u[0] = bits; }
    x2 = {};
    memory<u8>(esi + 0x294) = u8(1);
    memory<u32>(esi + 0x2CC) = 0;
at99E3BF:
    ecx = memory<u32>(esi + 0x2D0);
    fpu.push(memory<float>(esp + 0x20));
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x10) = x2.u[0];
    if (!zero) goto at99E490;
    fpu.push(memory<float>(0xE0E2F4u));
    fpu.push(memory<float>(esi + 0x2EC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E488;
    { const u8 left = memory<u8>(esi + 0x2A0), right = 0, result = u8(left - right); zero = result == 0; }
     fpu.drop();
    if (zero) goto at99E402;
    { const u32 bits = memory<u32>(esi + 0x29C); x0 = {}; x0.u[0] = bits; }
    goto at99E40A;
at99E402:
    { const u32 bits = memory<u32>(esi + 0x298); x0 = {}; x0.u[0] = bits; }
at99E40A:
    memory<u32>(esp + 0x3C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x298));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x34));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E432;
    { const u32 bits = memory<u32>(esp + 0x34); x0 = {}; x0.u[0] = bits; }
    goto at99E43B;
at99E432:
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x34);
at99E43B:
    fpu.push(memory<double>(0xD7A3A0u));
    memory<u32>(esp + 0x3C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E466;
    { const u32 bits = memory<u32>(0xE0E2F4u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99E756;
at99E466:
    if (!(x0.f[0] > memory<float>(0xCE9BACu))) goto at99E756;
    { const u32 bits = memory<u32>(0xE0E2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99E756;
at99E488:
    if (ecx == 0) goto at99E754;
at99E490:
    ecx = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(esp + 0x1C));
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x25C));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(memory<float>(esp + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at99E4B6;
    memory<u32>(esp + 0x3C) = x3.u[0];
    goto at99E4C2;
at99E4B6:
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x3C) = x0.u[0];
at99E4C2:
    fpu.push(memory<float>(ebx + 0x88));
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xCE3DE0u));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x2BC));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu.push(memory<float>(esp + 0x40));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E508;
    { const u32 bits = memory<u32>(esp + 0x40); x0 = {}; x0.u[0] = bits; }
    goto at99E50E;
at99E508:
    { const u32 bits = memory<u32>(esp + 0x3C); x0 = {}; x0.u[0] = bits; }
at99E50E:
    fpu.push(memory<float>(esp + 0x2C));
    memory<u32>(esi + 0x2BC) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    esp -= 8;
    memory<u32>(esp + 0x48) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x1B8));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ecx + 0x1B0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0xA0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(esp + 0x1C), fpu[0]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x48));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x438B10u, 0x99E559u);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E571;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    goto at99E57F;
at99E571:
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x18);
at99E57F:
    fpu.push(memory<double>(0xCE3E00u));
    memory<u32>(esp + 0x40) = x0.u[0];
    fpu.push(memory<float>(esp + 0x40));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at99E5A9;
    { const u32 bits = memory<u32>(0xE0E2F4u); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99E5CB;
at99E5A9:
    fpu.push(memory<double>(0xD1A8A0u));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E5CB;
    edi = esi + 0x2EC;
    edx = 0xE0E2F0u;
    ecx = edi;
    enter(c, esp, 0x415510u, 0x99E5C9u);  // Math_MinFloatByRef
    memory<float>(edi) = float(fpu.pop());
at99E5CB:
    ecx = memory<u32>(esi + 0x2F0);
    ecx += 0xAB0u;
    enter(c, esp, 0x7D9A70u, 0x99E5DCu);  // PlaneFlight_ControlAuthority
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A390u));
    x2 = {};
    { const u32 bits = memory<u32>(esp + 0x44); x1 = {}; x1.u[0] = bits; }
    { const double left = x2.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[0] = fpu.add(fpu[0], memory<double>(0xD7A3A0u));
    { const u32 bits = memory<u32>(0xD7A24Cu); x3 = {}; x3.u[0] = bits; }
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x28));
    memory<float>(esp + 0x18) = float(fpu.pop());
    if (carry || zero) goto at99E624;
    edx = memory<u32>(esi + 0x2F4);
    { const u32 bits = memory<u32>(edx + 0x1D8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x40) = x0.u[0];
    goto at99E62A;
at99E624:
    memory<u32>(esp + 0x40) = x3.u[0];
at99E62A:
    eax = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(eax + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x54));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0xA0));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    memory<float>(esp + 0x54) = float(fpu[0]);
    ecx = memory<u32>(esp + 0x54);
    ecx &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x54) = ecx;
    { const u32 bits = memory<u32>(esp + 0x54); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(0xD7A23Cu))) goto at99E679;
    fpu[0] = fpu.div(memory<float>(esp + 0x18), fpu[0]);
    goto at99E689;
at99E679:
     fpu.drop();
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A220u));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x44));
at99E689:
    memory<float>(esp + 0x44) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x3.f[0])) goto at99E6EE;
    { const double left = x2.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    x0 = x3;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x1B8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x1B0));
    memory<float>(esp + 0x10) = float(fpu.pop());
    if (carry || zero) goto at99E6D8;
    { const u32 bits = memory<u32>(eax + 0x1D8); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x44) = x1.u[0];
    fpu.push(memory<float>(esp + 0x44));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(esp + 0x10), fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at99E731;
at99E6D8:
    memory<u32>(esp + 0x44) = x3.u[0];
    fpu.push(memory<float>(esp + 0x44));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(esp + 0x10), fpu[0]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at99E731;
at99E6EE:
    { const u32 bits = memory<u32>(0xD7A260u); x4 = {}; x4.u[0] = bits; }
    if (!(x4.f[0] > x0.f[0])) goto at99E72F;
    { const double left = x2.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    x0 = x4;
    if (carry || zero) goto at99E72F;
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x2C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x1B8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x1B0));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1D8));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x54));
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at99E731;
at99E72F:
     fpu.drop();
at99E731:
    { const u32 bits = memory<u32>(0xD7A208u); x4 = {}; x4.u[0] = bits; }
    memory<u32>(esi + 0x29C) = x0.u[0];
    memory<u8>(esi + 0x2A0) = u8(1);
    memory<u32>(esi + 0x2D0) = 0;
    goto at99E756;
at99E754:
     fpu.drop();
at99E756:
    ecx = memory<u32>(esi + 0x2D4);
    if (ecx != 0) goto at99E81A;
    fpu.push(memory<float>(0xE0E2F4u));
    fpu.push(memory<float>(esi + 0x2EC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E812;
    if (memory<u8>(esi + 0x288) == u8(ecx)) goto at99E78C;
    { const u32 bits = memory<u32>(esi + 0x284); x0 = {}; x0.u[0] = bits; }
    goto at99E794;
at99E78C:
    { const u32 bits = memory<u32>(esi + 0x280); x0 = {}; x0.u[0] = bits; }
at99E794:
    memory<u32>(esp + 0x6C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x280));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E7BC;
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    goto at99E7C5;
at99E7BC:
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x6C);
at99E7C5:
    fpu.push(memory<double>(0xD7A3A0u));
    memory<u32>(esp + 0x6C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E7F0;
    { const u32 bits = memory<u32>(0xE0E2F4u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99EA57;
at99E7F0:
    if (!(x0.f[0] > memory<float>(0xCE9BACu))) goto at99EA57;
    { const u32 bits = memory<u32>(0xE0E2F0u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99EA57;
at99E812:
    if (ecx == 0) goto at99EA57;
at99E81A:
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x18) = x2.u[0];
    if (carry || zero) goto at99E888;
    fpu.push(memory<float>(esp + 0x6C));
    edx = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(edx + 0x1B0));
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x30));
    eax = esp + 0x6C;
    push(c, eax);
    edx = esp + 0x58;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x9C));
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x70) = x3.u[0];
    memory<u32>(esp + 0x58) = x0.u[0];
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x1C) = float(fpu.pop());
    enter(c, esp, 0x415690u, 0x99E871u);  // Math_ClampInPlace
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(0xD7A24Cu); x3 = {}; x3.u[0] = bits; }
    x2 = {};
    memory<float>(esp + 0x18) = float(fpu.pop());
at99E888:
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    memory<u32>(esp + 0x6C) = x2.u[0];
    if (carry || zero) goto at99E960;
    fpu.push(memory<float>(esp + 0x1C));
    esp -= 0x14u;
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(0xCE3854u));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x80));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x7C));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x419010u, 0x99E8CDu);  // Math_InterpolateClamped
    memory<float>(esp + 0x38) = float(fpu.pop());
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x38;
    ecx = esp + 0x6C;
    memory<u32>(esp + 0x6C) = x0.u[0];
    enter(c, esp, 0x415510u, 0x99E8ECu);  // Math_MinFloatByRef
    memory<float>(esp + 0x38) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(ecx + 0x1B0));
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    edx = esp + 0x54;
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x9C));
    push(c, edx);
    edx = esp + 0x54;
    ecx = esp + 0x70;
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(esp + 0x54) = x0.u[0];
    memory<float>(esp + 0x70) = float(fpu.pop());
    enter(c, esp, 0x415690u, 0x99E93Eu);  // Math_ClampInPlace
    fpu.push(memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(0xD7A24Cu); x3 = {}; x3.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x6C) = float(fpu.pop());
at99E960:
    fpu.push(memory<float>(esp + 0x6C));
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    eax = esp + 0x54;
    push(c, eax);
    edx = esp + 0x54;
    ecx = esp + 0x70;
    memory<float>(esp + 0x70) = float(fpu.pop());
    memory<u32>(esp + 0x58) = x3.u[0];
    memory<u32>(esp + 0x54) = x0.u[0];
    enter(c, esp, 0x415620u, 0x99E992u);  // Math_ClampFloatByRef
    memory<float>(esp + 0x44) = float(fpu.pop());
    if (memory<u8>(esi + 0x288) == 0) goto at99E9A9;
    { const u32 bits = memory<u32>(esi + 0x284); x0 = {}; x0.u[0] = bits; }
    goto at99E9B1;
at99E9A9:
    { const u32 bits = memory<u32>(esi + 0x280); x0 = {}; x0.u[0] = bits; }
at99E9B1:
    { const u32 bits = memory<u32>(0xD7A208u); x4 = {}; x4.u[0] = bits; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x6C) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99E9DF;
    { const u32 bits = memory<u32>(esp + 0x6C); x0 = {}; x0.u[0] = bits; }
    goto at99E9E8;
at99E9DF:
    x0 = x4;
    x0.f[0] -= memory<float>(esp + 0x6C);
at99E9E8:
    fpu.push(memory<double>(0xCE3D10u));
    memory<u32>(esp + 0x6C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x6C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99EA10;
    { const u32 bits = memory<u32>(0xE0E2F4u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99EA35;
at99EA10:
    if (!(x0.f[0] > memory<float>(0xD05B50u))) goto at99EA35;
    edi = esi + 0x2EC;
    edx = 0xE0E2F0u;
    ecx = edi;
    enter(c, esp, 0x415510u, 0x99EA2Bu);  // Math_MinFloatByRef
    memory<float>(edi) = float(fpu.pop());
    { const u32 bits = memory<u32>(0xD7A208u); x4 = {}; x4.u[0] = bits; }
at99EA35:
    { const u32 bits = memory<u32>(esp + 0x44); x0 = {}; x0.u[0] = bits; }
    x2 = {};
    memory<u32>(esi + 0x284) = x0.u[0];
    memory<u8>(esi + 0x288) = u8(1);
    memory<u32>(esi + 0x2D4) = 0;
at99EA57:
    edi = memory<u32>(esi + 0x2F0);
    eax = memory<u32>(edi + 0x900);
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    ebp = pop(c);
    ebx = pop(c);
    if (zero) goto at99EA6F;
    if (eax != 5) goto at99EA84;
at99EA6F:
    { const u32 bits = memory<u32>(0xE0E2F4u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
    goto at99EB8C;
at99EA84:
    if (memory<u8>(esi + 0x26C) == 0) goto at99EB8C;
    fpu.push(memory<float>(edi + 0x908));
    memory<float>(esp + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x64));
    fpu.push(memory<double>(0xCE3D70u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (!carry && !zero) goto at99EABD;
    fpu.push(memory<double>(0xD1F3D0u));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99EB8C;
    goto at99EABF;
at99EABD:
     fpu.drop();
at99EABF:
    if (memory<u8>(esi + 0x288) == 0) goto at99EAD2;
    { const u32 bits = memory<u32>(esi + 0x284); x1 = {}; x1.u[0] = bits; }
    goto at99EADA;
at99EAD2:
    { const u32 bits = memory<u32>(esi + 0x280); x1 = {}; x1.u[0] = bits; }
at99EADA:
    if (!(x1.f[0] > x2.f[0])) goto at99EAE4;
    x0 = x1;
    goto at99EAEB;
at99EAE4:
    x0 = x4;
    x0.f[0] -= x1.f[0];
at99EAEB:
    { const u32 bits = memory<u32>(0xD1F3C8u); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at99EB8C;
    if (memory<u8>(esi + 0x2A0) == 0) goto at99EB0F;
    { const u32 bits = memory<u32>(esi + 0x29C); x0 = {}; x0.u[0] = bits; }
    goto at99EB17;
at99EB0F:
    { const u32 bits = memory<u32>(esi + 0x298); x0 = {}; x0.u[0] = bits; }
at99EB17:
    if (x0.f[0] > x2.f[0]) goto at99EB23;
    x4.f[0] -= x0.f[0];
    x0 = x4;
at99EB23:
    if (!(x1.f[0] > x0.f[0])) goto at99EB8C;
    ecx = esi + 0x28C;
    enter(c, esp, 0x99B260u, 0x99EB33u);  // PilotBot_OverrideOrValue
    memory<float>(esp + 0x64) = float(fpu.pop());
    ecx = esp + 0x64;
    enter(c, esp, 0x42BE90u, 0x99EB40u);  // Math_AbsFloatByRef_Provisional
    fpu.push(memory<float>(0xD1F3C8u));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99EB89;
    { const u32 bits = memory<u32>(0xCE3958u); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(esp + 0x40))) goto at99EB89;
    ecx = memory<u32>(0xE188A8u);
    edx = memory<u32>(ecx + 0x5FC);
    eax = memory<u32>(edx + 0x908);
    setLow(ecx, (eax == memory<u32>(edi + 0x54)) ? 1 : 0);
    memory<u8>(edi + 0x520) = u8(u8(ecx));
    { const u32 bits = memory<u32>(0xE0E2ECu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2EC) = x0.u[0];
at99EB89:
    x2 = {};
at99EB8C:
    { const u32 bits = memory<u32>(0xCE81A8u); x0 = {}; x0.u[0] = bits; }
    edi = pop(c);
    memory<u32>(esi + 0x260) = x0.u[0];
    memory<u32>(esi + 0x264) = x2.u[0];
    esi = pop(c);
    esp += 0x58u;
    c.esp = esp + 8; return;
}

// 9C3F5D dive_bomb_approach_ctor_class_desc_load
void enter_9C3F5D(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    ebp = memory<u32>(esi + 8);
    esp -= 8;
    ecx = 1;
    memory<float>(esi + 0xB0) = float(fpu.pop());
    fpu.push(memory<float>(0xCE74F8u));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(0xCE3D30u));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xBD2F10u, 0x9C3F86u);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x268));
    ebp = memory<u32>(esi + 8);
    esp -= 8;
    ecx = 1;
    memory<float>(esi + 0xB4) = float(fpu.pop());
    fpu.push(memory<float>(0xCF4848u));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(0xD06BB4u));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xBD2F10u, 0x9C3FB5u);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x268));
    x0 = {};
    memory<u32>(esi + 0xC0) = x0.u[0];
    { const u32 bits = memory<u32>(0xCFDEB0u); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x20) = float(fpu.pop());
    memory<u32>(esi + 0xC4) = x0.u[0];
    fpu.push(memory<float>(esp + 0x20));
    memory<u32>(esi + 0xCC) = 0xFFu;
    memory<float>(esi + 0xB8) = float(fpu[0]);
    memory<u8>(esi + 0xD0) = u8(0);
    memory<float>(esi + 0xBC) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xA8));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xAC));
    fpu.push(memory<float>(esp + 0x20));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCF8850u));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9C403F;
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
    goto at9C4045;
at9C403F:
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
at9C4045:
    memory<u32>(esi + 0xD4) = x0.u[0];
    if (memory<u8>(edi + 0xC8) != 0) goto at9C405D;
    ecx = edi;
    enter(c, esp, 0x414DB0u, 0x9C405Du);  // EntityPose_RefreshWorld
at9C405D:
    fpu.push(memory<float>(edi + 0xFC));
    ecx = esi;
    memory<float>(esi + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    memory<float>(esi + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    memory<float>(esi + 0xE0) = float(fpu.pop());
    enter(c, esp, 0x9C3DA0u, 0x9C4088u);  // BotTaskDiveBombApproach_RedrawAimError
    ecx = memory<u32>(esp + 0x10);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x10u;
    c.esp = esp + 0xC; return;
}

// 9CFBA4 BSP_Unit_Send7AhMessage_009cfba4
void enter_9CFBA4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    ebx = 0;
    if (memory<u8>(esi + 0xC8) != u8(ebx)) goto at9CFBB7;
    enter(c, esp, 0x414DB0u, 0x9CFBB7u);  // EntityPose_RefreshWorld
at9CFBB7:
    fpu.push(memory<float>(esi + 0xFC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x18));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x20));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(0.0);
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<double>(0xCE3D70u));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9CFC51;
    push(c, 0x7Au);
    ecx = esp + 0x18;
    enter(c, esp, 0x75B430u, 0x9CFC06u);  // SessionMessage_ConstructBase
    memory<u16>(esp + 0x2C) = u16(u16(ebx));
    memory<u8>(esp + 0x2E) = u8(u8(ebx));
    memory<u32>(esp + 0x18) = 1;
    memory<u8>(esp + 0x30) = u8(u8(ebx));
    memory<u32>(esp + 0x14) = 0xD03310u;
    memory<u8>(esp + 0x34) = u8(u8(ebx));
    ecx = memory<u32>(edi + 4);
    ecx = memory<u32>(ecx + 4);
    push(c, ebx);
    push(c, ebx);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x4C) = ebx;
    enter(c, esp, 0x77C2A0u, 0x9CFC3Du);  // Session_RouteMessage
    esi = pop(c);
    ebx = pop(c);
    setLow(eax, 1);
    edi = pop(c);
    ecx = memory<u32>(esp + 0x2C);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x38u;
    c.esp = esp + 4; return;
at9CFC51:
    ecx = memory<u32>(esp + 0x38);
    esi = pop(c);
    ebx = pop(c);
    setLow(eax, 0);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x38u;
    c.esp = esp + 4; return;
}

// 9EB4D1 BSP_ShipAi_NeighbourAvoidBoxArcArm
void enter_9EB4D1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x40));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x438AA0u, 0x9EB4E3u);  // Math_AddWrappedAngle
    memory<float>(esp + 0x48) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x4C));
    ecx = esp + 0x34;
    memory<float>(esi + 0x64) = float(fpu[0]);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6BC0C0u, 0x9EB4FBu);  // Geometry_HeadingToDirection
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(0xD7A208u); x0 = {}; x0.u[0] = bits; }
    memory<float>(esi + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x50) = float(fpu.pop());
    x0.f[0] -= memory<float>(esi + 0x4C);
    fpu.push(memory<float>(esi + 0x50));
    memory<u32>(esi + 0x58) = x0.u[0];
    memory<float>(esi + 0x54) = float(fpu.pop());
    { const u32 bits = memory<u32>(esi + 0x20); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x4C));
    memory<u32>(esp + 0x30) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    { const u32 bits = memory<u32>(esi + 0x24); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0x50));
    memory<u32>(esp + 0x34) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x50) = float(fpu.pop());
    ecx = memory<u32>(esp + 0x50);
    ecx &= 0x7FFFFFFFu;
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<u32>(esp + 0x50) = ecx;
    fpu.push(0.0);
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    fpu.push(memory<float>(esi + 0x30));
    fpu.push(memory<float>(esp + 0x50));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x34));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    if (carry || zero) goto at9EB5BA;
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esp + 0x34) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x54));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x58));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x3C));
    goto at9EB5F6;
at9EB5BA:
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x34) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x54));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x58));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x30));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
at9EB5F6:
    memory<float>(esp + 0x24) = float(fpu.pop());
    edi = pop(c);
    fpu.push(memory<float>(esp + 0x1C));
    ebx = pop(c);
    memory<float>(esi + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esi + 0x48) = float(fpu.pop());
    esi = pop(c);
    esp += 0x20u;
    c.esp = esp + 0x28; return;
}

// 9F9D22 BSP_BotApproach_PilotBotRow_Store
void enter_9F9D22(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    memory<u32>(ecx + 0x14) = edx;
    edx = 0;
    memory<u32>(ecx + 0x18) = edx;
    memory<u32>(ecx + 0x1C) = edx;
    memory<u32>(ecx + 0x20) = edx;
    eax = memory<u32>(eax + 0x538);
    esi = pop(c);
    fpu.push(memory<float>(eax + 0x188));
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 8));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(1.0);
    fpu.push(memory<float>(esp + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9F9D59;
    { const u32 bits = memory<u32>(esp + 4); x0 = {}; x0.u[0] = bits; }
    goto at9F9D61;
at9F9D59:
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
at9F9D61:
    memory<u32>(ecx + 0x24) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A260u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ecx + 0x28) = x0.u[0];
    eax = ecx;
    c.esp = esp + 0xC; return;
}

// A4D548 XSocketRecv
void enter_A4D548(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    { leaveTo(c, entry, memory<u32>(0xCE259Cu)); return; }
}

// A9E428 BSP_GuiListbox_ReadProperties_SplitTail
void enter_A9E428(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool carry = false, zero = false;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 3;
    memory<u8>(eax + 4) = u8(0);
    memory<u32>(esp + 0x38) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x40) = esp;
    ecx = edi + 0x11C;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD5BBD8u;  // "DontMoveTheItems"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x48) = esp;
    enter(c, esp, eax, 0xA9E472u);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 3;
    memory<u8>(eax + 4) = u8(0);
    memory<u32>(esp + 0x38) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x40) = esp;
    ecx = edi + 0x11E;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD5BBCCu;  // "AutoControl"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x48) = esp;
    enter(c, esp, eax, 0xA9E4BCu);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = 1;
    memory<u32>(esp + 0x38) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(esp + 0x40) = esp;
    ecx = edi + 0x118;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD5BCACu;  // "NewHighlightIndex"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x48) = esp;
    enter(c, esp, eax, 0xA9E509u);
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x38) = esp;
    esp -= 8;
    memory<u32>(eax) = 3;
    memory<u8>(eax + 4) = u8(0);
    eax = esp;
    memory<u32>(esp + 0x40) = esp;
    ecx = edi + 0x11D;
    esp -= 8;
    memory<u32>(eax) = 3;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(esp + 0x48) = esp;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xD5BBBCu;  // "CenterVertical"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    enter(c, esp, eax, 0xA9E553u);
    ebx = memory<u32>(edi + 0x174);
    { const u32 left = memory<u32>(edi + 0x170), right = ebx, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = edi + 0x16C;
    if (carry || zero) goto atA9E56C;
    enter(c, esp, 0xBF6713u, 0xA9E56Cu);  // LIBCRT_unmatched_00bf6713
atA9E56C:
    eax = memory<u32>(ebp + 4);
    { const u32 left = eax, right = memory<u32>(ebp + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x30) = eax;
    if (carry || zero) goto atA9E581;
    enter(c, esp, 0xBF6713u, 0xA9E57Du);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x30);
atA9E581:
    push(c, ebx);
    push(c, ebp);
    push(c, eax);
    push(c, ebp);
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, 0x4954F0u, 0xA9E591u);  // STL_CheckedNativeStringVector_EraseRange_004954f0
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    ebx = 0xD0D938u;  // "LineDistance"
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x38) = esp;
    enter(c, esp, eax, 0xA9E5B1u);
    if (u8(eax) == 0) goto atA9E5FF;
    x0 = {};
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x38) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(esp + 0x40) = esp;
    ecx = edi + 0x13C;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x48) = esp;
    enter(c, esp, eax, 0xA9E5FFu);
atA9E5FF:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    ebx = 0xD5BBB0u;  // "HeightPlus"
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x38) = esp;
    enter(c, esp, eax, 0xA9E61Fu);
    if (u8(eax) == 0) goto atA9E66D;
    x0 = {};
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x38) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(esp + 0x40) = esp;
    ecx = edi + 0x128;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x48) = esp;
    enter(c, esp, eax, 0xA9E66Du);
atA9E66D:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    ebx = 0xD5BBA8u;  // "Items"
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x38) = esp;
    enter(c, esp, eax, 0xA9E68Du);
    if (u8(eax) == 0) goto atA9E753;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x38) = esp;
    enter(c, esp, eax, 0xA9E6B0u);
    ebx = 1;
atA9E6B5:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    memory<u32>(esp + 0x38) = esp;
    enter(c, esp, eax, 0xA9E6D0u);
    if (u8(eax) == 0) goto atA9E74A;
    ecx = 0;
    memory<u32>(esp + 0x10) = ecx;
    memory<u32>(esp + 0x14) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = ecx;
    memory<u32>(esp + 0x30) = ecx;
    memory<u32>(esp + 0x38) = esp;
    ecx = esp + 0x18;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    memory<u32>(esp + 0x40) = esp;
    enter(c, esp, eax, 0xA9E70Fu);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, 0x450540u, 0xA9E71Bu);  // STL_CheckedNativeStringVector_Append_00450540
    eax = memory<u32>(esp + 0x14);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x28) = 0xFFFFFFFFu;
    if (zero) goto atA9E742;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0xA9E73Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xA9E742u);  // SizedStoragePool_ReturnBlock
atA9E742:
    ebx += 1;
    goto atA9E6B5;
atA9E74A:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, 0xA9E753u);
atA9E753:
    eax = memory<u32>(ebp + 4);
    if (eax == 0) goto atA9E7AF;
    ecx = memory<u32>(ebp + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 3)); ecx = result; zero = result == 0; }
    if (zero) goto atA9E7AF;
    esi = 0;
atA9E766:
    ecx = memory<u32>(ebp + 4);
    if (ecx == 0) goto atA9E7AF;
    eax = memory<u32>(ebp + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi >= eax) goto atA9E7AF;
    if (ecx == 0) goto atA9E789;
    eax = memory<u32>(ebp + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto atA9E78E;
atA9E789:
    enter(c, esp, 0xBF6713u, 0xA9E78Eu);  // LIBCRT_unmatched_00bf6713
atA9E78E:
    edx = memory<u32>(ebp + 4);
    push(c, 0);
    push(c, 0);
    eax = edx + esi * 8;
    push(c, 1);
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0xAA7E00u, 0xA9E7A2u);  // GuiWidget_FindChildByName
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0xA9D750u, 0xA9E7AAu);  // GuiListbox_InsertRow
    esi += 1;
    goto atA9E766;
atA9E7AF:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x80);
    push(c, 1);
    ecx = edi;
    enter(c, esp, edx, 0xA9E7BDu);
    ecx = memory<u32>(esp + 0x20);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x1Cu;
    c.esp = esp + 8; return;
}

// AF09AA BSP_GraphicsSingleton_00f8c278_Get_Tail
void enter_AF09AA(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    bool zero = false;
    esp -= 8;
    if (eax != 0) goto atAF0A4F;
    push(c, esi);
    enter(c, esp, 0x415350u, 0xAF09BBu);  // SingletonLifetime_GetManager
    esi = memory<u32>(eax + 0x10);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(esp + 4) = 0xCE37FCu;
    memory<u32>(esp + 8) = esi;
    if (zero) goto atAF09D9;
    push(c, esi);
    enter(c, esp, memory<u32>(0xCE2218u), 0xAF09D5u);
    memory<u32>(esi + 0x18) += 1;
atAF09D9:
    memory<u32>(esp + 0x14) = 0;
    if (memory<u32>(0xF8C278u) != 0) goto atAF0A3A;
    push(c, 8);
    enter(c, esp, 0xBF681Bu, 0xAF09F1u);  // operator_new_00bf681b
    esp += 4;
    if (eax == 0) goto atAF0A13;
    memory<u32>(eax + 4) = 0xD5D7E8u;
    memory<u32>(eax) = 0xD5D7F4u;
    memory<u32>(eax + 4) = 0xD5D7F0u;
    memory<u32>(0xF8C278u) = eax;
    goto atAF0A1D;
atAF0A13:
    memory<u32>(0xF8C278u) = 0;
atAF0A1D:
    eax = memory<u32>(0xF8C278u);
    if (eax == 0) goto atAF0A2B;
    eax += 4;
    goto atAF0A2D;
atAF0A2B:
    eax = 0;
atAF0A2D:
    push(c, eax);
    enter(c, esp, 0x415350u, 0xAF0A33u);  // SingletonLifetime_GetManager
    ecx = eax;
    enter(c, esp, 0xBD0C30u, 0xAF0A3Au);  // SingletonLifetime_Register
atAF0A3A:
    if (esi == 0) goto atAF0A49;
    memory<u32>(esi + 0x18) += 0xFFFFFFFFu;
    push(c, esi);
    enter(c, esp, memory<u32>(0xCE2210u), 0xAF0A49u);
atAF0A49:
    eax = memory<u32>(0xF8C278u);
    esi = pop(c);
atAF0A4F:
    ecx = memory<u32>(esp + 8);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x14u;
    c.esp = esp + 4; return;
}

// BF3ACC BSP_PhysicalDirectory_GetFileDate_EnabledContinuation
void enter_BF3ACC(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = memory<u32>(esp + 0x64);
    eax = 0;
    push(c, edi);
    ecx = esp + 0x14;
    ebx = 0;
    ebp = 0;
    edi = 0;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x2C) = eax;
    memory<u32>(esp + 0x28) = eax;
    memory<u32>(esp + 0x14) = eax;
    memory<u32>(esp + 0x18) = eax;
    if (zero) goto atBF3B1A;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0x41DD40u, 0xBF3AFEu);  // NativeString_Resize
    if (memory<u32>(esi) == ebx) goto atBF3B18;
    edx = memory<u32>(esp + 0x14);
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esp + 0x18);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0xBF7680u, 0xBF3B15u);  // _memcpy
    esp += 0xCu;
atBF3B18:
    eax = 0;
atBF3B1A:
    ecx = memory<u32>(esp + 0x10);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x18);
    memory<u32>(esp + 0x5C) = eax;
    eax = esp + 0x14;
    push(c, eax);
    enter(c, esp, edx, 0xBF3B2Eu);
    eax = memory<u32>(esp + 0x18);
    if (eax != 0) goto atBF3B3B;
    eax = 0x109DBECu;
atBF3B3B:
    ecx = esp + 0x30;
    push(c, ecx);
    push(c, 0);
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE2118u), 0xBF3B49u);
    if (eax == 0) goto atBF3B96;
    edx = esp + 0x1C;
    push(c, edx);
    eax = esp + 0x48;
    push(c, eax);
    enter(c, esp, memory<u32>(0xCE211Cu), 0xBF3B5Du);
    eax = memory<u16>(esp + 0x24);
    edx = memory<u16>(esp + 0x26);
    edi = memory<u16>(esp + 0x1C);
    ebp = memory<u16>(esp + 0x1E);
    ebx = memory<u16>(esp + 0x22);
    ecx = eax;
    ecx = ecx << 4;
    ecx -= eax;
    eax = edx + ecx * 4;
    edx = memory<u16>(esp + 0x28);
    ecx = eax;
    ecx = ecx << 4;
    ecx -= eax;
    eax = edx + ecx * 4;
    ecx = memory<u16>(esp + 0x2A);
    goto atBF3BBF;
atBF3B96:
    esi = memory<u32>(esi + 4);
    if (esi != 0) goto atBF3BA2;
    esi = 0x109DBECu;
atBF3BA2:
    enter(c, esp, memory<u32>(0xCE2258u), 0xBF3BA8u);
    push(c, eax);
    push(c, esi);
    push(c, 0xD68E70u);
    enter(c, esp, 0x4254B0u, 0xBF3BB4u);
    eax = memory<u32>(esp + 0x34);
    ecx = memory<u32>(esp + 0x38);
    esp += 0xCu;
atBF3BBF:
    esi = memory<u32>(esp + 0x64);
    memory<u32>(esi) = edi;
    memory<u32>(esi + 4) = ebp;
    memory<u32>(esi + 8) = ebx;
    memory<u32>(esi + 0xC) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x10) = ecx;
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto atBF3BF8;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0xBF3BF1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xBF3BF8u);  // SizedStoragePool_ReturnBlock
atBF3BF8:
    ecx = memory<u32>(esp + 0x54);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x50u;
    c.esp = esp + 0xC; return;
}

// C307AD BSP_TextureSource_AppendCapturedChild
void enter_C307AD(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    goto atC307AD;
atC30711:
    ecx = esp + 0x44;
    enter(c, esp, 0xB66A60u, 0xC3071Au);  // LuaObject_IsInteger
    if (u8(eax) == 0) goto atC307E6;
    ecx = esp + 0x1C;
    enter(c, esp, 0xB662B0u, 0xC3072Bu);  // LuaObject_GetString
    esi = eax;
    memory<u32>(esp + 0x10) = ebx;
    memory<u32>(esp + 0x14) = ebx;
    edx = eax + 1;
atC30738:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto atC30738;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, 0x41DD40u, 0xC3074Fu);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == ebx) goto atC30769;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, esi);
    push(c, eax);
    enter(c, esp, 0xBF7680u, 0xC30766u);  // _memcpy
    esp += 0xCu;
atC30769:
    ecx = memory<u32>(0xF8D394u);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x64);
    push(c, ebx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u8>(esp + 0x584) = u8(0xAu);
    enter(c, esp, edx, 0xC30784u);
    edi = eax;
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x57C) = u8(9);
    if (zero) goto atC307AD;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0xC307A6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0xC307ADu);  // SizedStoragePool_ReturnBlock
atC307AD:
    esi = memory<u32>(esp + 0x18);
    eax = memory<u32>(esi + 0x18);
    esi += 0x10u;
    if (memory<u32>(esi + 4) != eax) goto atC307D0;
    eax += eax;
    if (s32(eax) > 1) goto atC307C8;
    eax = 1;
atC307C8:
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0x735FF0u, 0xC307D0u);  // PointerArray_ReserveCurrentStorage
atC307D0:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    eax = ecx + eax * 4;
    if (eax == ebx) goto atC307DE;
    memory<u32>(eax) = edi;
atC307DE:
    memory<u32>(esi + 4) += 1;
    esi = memory<u32>(esp + 0x18);
atC307E6:
    edx = esp + 0x1C;
    push(c, edx);
    eax = esp + 0x48;
    push(c, eax);
    ecx = esp + 0x38;
    enter(c, esp, 0xB67190u, 0xC307F9u);  // LuaObject_IterateNext
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = esp + 0x34;
    enter(c, esp, 0xB66420u, 0xC30807u);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto atC30711;
    ecx = esp + 0x1C;
    memory<u32>(esi + 8) = ebx;
    memory<u8>(esp + 0x57C) = u8(8);
    enter(c, esp, 0xB67700u, 0xC30823u);  // LuaObject_Destruct
    ecx = esp + 0x44;
    memory<u8>(esp + 0x57C) = u8(7);
    enter(c, esp, 0xB67700u, 0xC30834u);  // LuaObject_Destruct
    ecx = esp + 0x30;
    memory<u8>(esp + 0x57C) = u8(5);
    enter(c, esp, 0xB67700u, 0xC30845u);  // LuaObject_Destruct
    ecx = esp + 0x58;
    memory<u8>(esp + 0x57C) = u8(4);
    enter(c, esp, 0xB67700u, 0xC30856u);  // LuaObject_Destruct
    ecx = esp + 0x6C;
    memory<u8>(esp + 0x57C) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0xC30866u);  // LuaObject_Destruct
    ecx = esp + 0xA8;
    memory<u32>(esp + 0x57C) = 0xFFFFFFFFu;
    enter(c, esp, 0xB669A0u, 0xC3087Du);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x574);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

// C34CF0 BSP_expand_node_matrices_00c34cf0
void enter_C34CF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC);
    x0 = {};
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    word4 = ebp;
    ebp = arg2;
    word8 = edi;
    edi = 0;
    if (s32(ebx) < 4) goto atC34EDD;
    eax = arg1;
    wordC = esi;
    esi = ebx - 4;
    esi = esi >> 2;
    eax += 0x58u;
    esi += 1;
    edx = ebp + 8;
    edi = esi * 4;
atC34D27:
    ecx = memory<u32>(edx - 8);
    fpu.push(memory<float>(ecx + 8));
    ecx += 8;
    memory<float>(eax - 0x58) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    memory<float>(eax - 0x54) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    memory<float>(eax - 0x50) = float(fpu.pop());
    memory<u32>(eax - 0x4C) = x0.u[0];
    fpu.push(memory<float>(ecx + 0xC));
    memory<float>(eax - 0x48) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10));
    memory<float>(eax - 0x44) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x14));
    memory<float>(eax - 0x40) = float(fpu.pop());
    memory<u32>(eax - 0x3C) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x18));
    memory<float>(eax - 0x38) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x1C));
    memory<float>(eax - 0x34) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x20));
    memory<float>(eax - 0x30) = float(fpu.pop());
    memory<u32>(eax - 0x2C) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x24));
    memory<float>(eax - 0x28) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x28));
    memory<float>(eax - 0x24) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x2C));
    ecx = memory<u32>(edx - 4);
    memory<float>(eax - 0x20) = float(fpu.pop());
    memory<u32>(eax - 0x1C) = x1.u[0];
    fpu.push(memory<float>(ecx + 8));
    ecx += 8;
    memory<float>(eax - 0x18) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    memory<float>(eax - 0x14) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    memory<float>(eax - 0x10) = float(fpu.pop());
    memory<u32>(eax - 0xC) = x0.u[0];
    fpu.push(memory<float>(ecx + 0xC));
    memory<float>(eax - 8) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10));
    memory<float>(eax - 4) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x14));
    memory<float>(eax) = float(fpu.pop());
    memory<u32>(eax + 4) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x18));
    memory<float>(eax + 8) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x1C));
    memory<float>(eax + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x20));
    memory<float>(eax + 0x10) = float(fpu.pop());
    memory<u32>(eax + 0x14) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x24));
    memory<float>(eax + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x28));
    memory<float>(eax + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x2C));
    ecx = memory<u32>(edx);
    memory<float>(eax + 0x20) = float(fpu.pop());
    memory<u32>(eax + 0x24) = x1.u[0];
    fpu.push(memory<float>(ecx + 8));
    ecx += 8;
    memory<float>(eax + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    memory<float>(eax + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    memory<float>(eax + 0x30) = float(fpu.pop());
    memory<u32>(eax + 0x34) = x0.u[0];
    fpu.push(memory<float>(ecx + 0xC));
    memory<float>(eax + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10));
    memory<float>(eax + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x14));
    memory<float>(eax + 0x40) = float(fpu.pop());
    memory<u32>(eax + 0x44) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x18));
    memory<float>(eax + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x1C));
    memory<float>(eax + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x20));
    memory<float>(eax + 0x50) = float(fpu.pop());
    memory<u32>(eax + 0x54) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x24));
    eax += 0x100u;
    memory<float>(eax - 0xA8) = float(fpu.pop());
    edx += 0x10u;
    fpu.push(memory<float>(ecx + 0x28));
    memory<float>(eax - 0xA4) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x2C));
    ecx = memory<u32>(edx - 0xC);
    memory<float>(eax - 0xA0) = float(fpu.pop());
    memory<u32>(eax - 0x9C) = x1.u[0];
    fpu.push(memory<float>(ecx + 8));
    ecx += 8;
    { const u32 left = esi, right = 1, result = u32(left - right); esi = result; zero = result == 0; }
    memory<float>(eax - 0x98) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    memory<float>(eax - 0x94) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    memory<float>(eax - 0x90) = float(fpu.pop());
    memory<u32>(eax - 0x8C) = x0.u[0];
    fpu.push(memory<float>(ecx + 0xC));
    memory<float>(eax - 0x88) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10));
    memory<float>(eax - 0x84) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x14));
    memory<float>(eax - 0x80) = float(fpu.pop());
    memory<u32>(eax - 0x7C) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x18));
    memory<float>(eax - 0x78) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x1C));
    memory<float>(eax - 0x74) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x20));
    memory<float>(eax - 0x70) = float(fpu.pop());
    memory<u32>(eax - 0x6C) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x24));
    memory<float>(eax - 0x68) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x28));
    memory<float>(eax - 0x64) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x2C));
    memory<float>(eax - 0x60) = float(fpu.pop());
    memory<u32>(eax - 0x5C) = x1.u[0];
    if (!zero) goto atC34D27;
    esi = wordC;
atC34EDD:
    if (s32(edi) >= s32(ebx)) goto atC34F5D;
    ecx = arg1;
    eax = edi;
    eax = eax << 6;
    eax = eax + ecx + 0x18;
    edi = edi;
atC34EF0:
    ecx = memory<u32>(ebp + edi * 4);
    fpu.push(memory<float>(ecx + 8));
    ecx += 8;
    memory<float>(eax - 0x18) = float(fpu.pop());
    edi += 1;
    fpu.push(memory<float>(ecx + 4));
    eax += 0x40u;
    { const u32 left = edi, right = ebx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<float>(eax - 0x54) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 8));
    memory<u32>(eax - 0x4C) = x0.u[0];
    memory<float>(eax - 0x50) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0xC));
    memory<float>(eax - 0x48) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10));
    memory<float>(eax - 0x44) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x14));
    memory<float>(eax - 0x40) = float(fpu.pop());
    memory<u32>(eax - 0x3C) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x18));
    memory<float>(eax - 0x38) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x1C));
    memory<float>(eax - 0x34) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x20));
    memory<float>(eax - 0x30) = float(fpu.pop());
    memory<u32>(eax - 0x2C) = x0.u[0];
    fpu.push(memory<float>(ecx + 0x24));
    memory<float>(eax - 0x28) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x28));
    memory<float>(eax - 0x24) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x2C));
    memory<float>(eax - 0x20) = float(fpu.pop());
    memory<u32>(eax - 0x1C) = x1.u[0];
    if (less) goto atC34EF0;
atC34F5D:
    edi = word8;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {0x004019A0, "lanef_plain", "Mit_Vec3_RotateAroundAxis_004019A0", enter_4019A0},
    {0x00406060, "lanef_plain", "DYN_TwoBufferObject_FreeBuffers_00406060", enter_406060},
    {0x00407280, "lanef_plain", "DYN_Vector_FreeBuffer_00407280", enter_407280},
    {0x00407A30, "lanef_plain", "DYN_EdgeHashMap_Destroy_00407A30", enter_407A30},
    {0x00408A78, "lanef_plain", "BSP_LegacySboString_GrowthCommit", enter_408A78},
    {0x0040C720, "lanef_plain", "DYN_Vector_Tidy_0040C720", enter_40C720},
    {0x0040CBA0, "lanef_plain", "DYN_VectorOfVectors_Destroy_0040CBA0", enter_40CBA0},
    {0x0040CFC0, "lanef_plain", "Mit_FormatString1024_0040CFC0", enter_40CFC0},
    {0x0072D5D1, "lanef_plain", "BSP_Gun_SelectBulletRecord", enter_72D5D1},
    {0x0073DC70, "lanef_plain", "BSP_Application_ConstructOnlineManagerNonNull", enter_73DC70},
    {0x0084B9F0, "lanef_plain", "thunk_0084B9A0", enter_84B9F0},
    {0x00865284, "lanef_plain", "BSP_UnitGunneryAi_InsertRankedCandidate", enter_865284},
    {0x008657A3, "lanef_plain", "BSP_UnitGunneryAi_WalkCandidatesForGun", enter_8657A3},
    {0x008D97A0, "lanef_plain", "FUN_008d97a0", enter_8D97A0},
    {0x00953EC4, "lanef_plain", "BSP_Unit_ClearInferiorFailureProperty_SplitTail", enter_953EC4},
    {0x0099E1CC, "lanef_plain", "BSP_PilotBot_RollLimitFromPitchError", enter_99E1CC},
    {0x009C3F5D, "lanef_plain", "dive_bomb_approach_ctor_class_desc_load", enter_9C3F5D},
    {0x009CFBA4, "lanef_plain", "BSP_Unit_Send7AhMessage_009cfba4", enter_9CFBA4},
    {0x009EB4D1, "lanef_plain", "BSP_ShipAi_NeighbourAvoidBoxArcArm", enter_9EB4D1},
    {0x009F9D22, "lanef_plain", "BSP_BotApproach_PilotBotRow_Store", enter_9F9D22},
    {0x00A4D548, "lanef_plain", "XSocketRecv", enter_A4D548},
    {0x00A9E428, "lanef_plain", "BSP_GuiListbox_ReadProperties_SplitTail", enter_A9E428},
    {0x00AF09AA, "lanef_plain", "BSP_GraphicsSingleton_00f8c278_Get_Tail", enter_AF09AA},
    {0x00BF3ACC, "lanef_plain", "BSP_PhysicalDirectory_GetFileDate_EnabledContinuation", enter_BF3ACC},
    {0x00C307AD, "lanef_plain", "BSP_TextureSource_AppendCapturedChild", enter_C307AD},
    {0x00C34CF0, "lanef_plain", "BSP_expand_node_matrices_00c34cf0", enter_C34CF0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanef_plain_other
