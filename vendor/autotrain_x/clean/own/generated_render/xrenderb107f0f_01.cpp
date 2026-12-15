// xrenderb107f0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb107f0f_calls.h"
#include "../auto/plain_support.h"

namespace game::xrenderb107f0f {
namespace {
// B107F0
// to be polished: plain form, because: plain form asked for
void enter_B107F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    u32 &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8);
    u32 &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8);
    u32 &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8);
    u32 &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8);
    u32 &wordDC = memory<u32>(entry - 0xDC), &wordE0 = memory<u32>(entry - 0xE0), &wordE4 = memory<u32>(entry - 0xE4), &wordE8 = memory<u32>(entry - 0xE8);
    u32 &wordEC = memory<u32>(entry - 0xEC), &wordF0 = memory<u32>(entry - 0xF0), &wordF4 = memory<u32>(entry - 0xF4), &wordF8 = memory<u32>(entry - 0xF8);
    u32 &wordFC = memory<u32>(entry - 0xFC), &word100 = memory<u32>(entry - 0x100), &word104 = memory<u32>(entry - 0x104), &word108 = memory<u32>(entry - 0x108);
    u32 &word10C = memory<u32>(entry - 0x10C), &word110 = memory<u32>(entry - 0x110), &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118);
    u32 &word11C = memory<u32>(entry - 0x11C), &word120 = memory<u32>(entry - 0x120), &word124 = memory<u32>(entry - 0x124), &word128 = memory<u32>(entry - 0x128);
    u32 &word12C = memory<u32>(entry - 0x12C), &word130 = memory<u32>(entry - 0x130), &word134 = memory<u32>(entry - 0x134), &word138 = memory<u32>(entry - 0x138);
    u32 &word13C = memory<u32>(entry - 0x13C), &word140 = memory<u32>(entry - 0x140), &word144 = memory<u32>(entry - 0x144), &word148 = memory<u32>(entry - 0x148);
    u32 &word14C = memory<u32>(entry - 0x14C), &word150 = memory<u32>(entry - 0x150), &word154 = memory<u32>(entry - 0x154), &word158 = memory<u32>(entry - 0x158);
    u32 &word15C = memory<u32>(entry - 0x15C), &word160 = memory<u32>(entry - 0x160), &word164 = memory<u32>(entry - 0x164), &word168 = memory<u32>(entry - 0x168);
    u32 &word16C = memory<u32>(entry - 0x16C), &word170 = memory<u32>(entry - 0x170), &word174 = memory<u32>(entry - 0x174), &word178 = memory<u32>(entry - 0x178);
    u32 &word17C = memory<u32>(entry - 0x17C), &word180 = memory<u32>(entry - 0x180), &word184 = memory<u32>(entry - 0x184), &word188 = memory<u32>(entry - 0x188);
    u32 &word18C = memory<u32>(entry - 0x18C), &word190 = memory<u32>(entry - 0x190), &word194 = memory<u32>(entry - 0x194), &word198 = memory<u32>(entry - 0x198);
    u32 &word19C = memory<u32>(entry - 0x19C), &word1A0 = memory<u32>(entry - 0x1A0), &word1A4 = memory<u32>(entry - 0x1A4), &word1A8 = memory<u32>(entry - 0x1A8);
    u32 &word1AC = memory<u32>(entry - 0x1AC), &word1B0 = memory<u32>(entry - 0x1B0), &word1B4 = memory<u32>(entry - 0x1B4), &word1B8 = memory<u32>(entry - 0x1B8);
    u32 &word1BC = memory<u32>(entry - 0x1BC), &word1C0 = memory<u32>(entry - 0x1C0), &word1C4 = memory<u32>(entry - 0x1C4), &word1C8 = memory<u32>(entry - 0x1C8);
    u32 &word1CC = memory<u32>(entry - 0x1CC), &word1D0 = memory<u32>(entry - 0x1D0), &word1D4 = memory<u32>(entry - 0x1D4), &word1D8 = memory<u32>(entry - 0x1D8);
    u32 &word1DC = memory<u32>(entry - 0x1DC), &word1E0 = memory<u32>(entry - 0x1E0), &word1E4 = memory<u32>(entry - 0x1E4), &word1E8 = memory<u32>(entry - 0x1E8);
    u32 &word1EC = memory<u32>(entry - 0x1EC), &word1F0 = memory<u32>(entry - 0x1F0), &word1F4 = memory<u32>(entry - 0x1F4), &word1F8 = memory<u32>(entry - 0x1F8);
    u32 &word1FC = memory<u32>(entry - 0x1FC), &word200 = memory<u32>(entry - 0x200), &word204 = memory<u32>(entry - 0x204), &word208 = memory<u32>(entry - 0x208);
    u32 &word20C = memory<u32>(entry - 0x20C), &word210 = memory<u32>(entry - 0x210), &word214 = memory<u32>(entry - 0x214), &word218 = memory<u32>(entry - 0x218);
    u32 &word21C = memory<u32>(entry - 0x21C), &word220 = memory<u32>(entry - 0x220), &word228 = memory<u32>(entry - 0x228), &word22C = memory<u32>(entry - 0x22C);
    u32 &word230 = memory<u32>(entry - 0x230), &word234 = memory<u32>(entry - 0x234), &word238 = memory<u32>(entry - 0x238), &word23C = memory<u32>(entry - 0x23C);
    u32 &word240 = memory<u32>(entry - 0x240), &word244 = memory<u32>(entry - 0x244), &word248 = memory<u32>(entry - 0x248), &word24C = memory<u32>(entry - 0x24C);
    u32 &word250 = memory<u32>(entry - 0x250), &word254 = memory<u32>(entry - 0x254), &word258 = memory<u32>(entry - 0x258), &word25C = memory<u32>(entry - 0x25C);
    u32 &word260 = memory<u32>(entry - 0x260), &word264 = memory<u32>(entry - 0x264), &word268 = memory<u32>(entry - 0x268), &word26C = memory<u32>(entry - 0x26C);
    u32 &word270 = memory<u32>(entry - 0x270), &word274 = memory<u32>(entry - 0x274), &word278 = memory<u32>(entry - 0x278), &word27C = memory<u32>(entry - 0x27C);
    u32 &word280 = memory<u32>(entry - 0x280), &word284 = memory<u32>(entry - 0x284), &word288 = memory<u32>(entry - 0x288), &word28C = memory<u32>(entry - 0x28C);
    u32 &word290 = memory<u32>(entry - 0x290), &word294 = memory<u32>(entry - 0x294), &word298 = memory<u32>(entry - 0x298), &word29C = memory<u32>(entry - 0x29C);
    u32 &word2A0 = memory<u32>(entry - 0x2A0), &word2A4 = memory<u32>(entry - 0x2A4);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCBC1E1u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    setLow(eax, part<u8>(arg2, 0));
    word274 = ebp;
    ebp = 0;
    word278 = esi;
    esi = ecx;
    word270 = ebp;
    { const u8 left = memory<u8>(esi + 0x1C4), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x219) = u8(u8(eax));
    if (zero) goto atB1084E;
    ecx = memory<u32>(esi + 0x20);
    if (ecx == ebp) goto atB10837;
    enter(c, entry - 0x278, 0xB50010u, 0xB10837u);
atB10837:
    if (memory<u8>(esi + 0x1C4) == 0) goto atB13010;
    ecx = memory<u32>(esi + 0x30);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    goto atB13009;
atB1084E:
    word27C = ebx;
    word280 = edi;
    edi = memory<u32>(esi + 0x1D4);
    if (edi == ebp) goto atB10876;
    ecx = edi + 4;
    word284 = ecx;
    enter(c, entry - 0x284, memory<u32>(0xCE2220u), 0xB10864u);
    if (eax != 0) goto atB10870;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x280, eax, 0xB10870u);
atB10870:
    memory<u32>(esi + 0x1D4) = ebp;
atB10876:
    word284 = 0x40u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB1087Du);  // operator_new_00bf681b
    word260 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB10898;
    ecx = eax;
    enter(c, entry - 0x280, 0xB1FBB0u, 0xB10896u);  // FrameTargets_Construct
    goto atB1089A;
atB10898:
    eax = 0;
atB1089A:
    memory<u32>(esi + 0x1D4) = eax;
    ecx = memory<u32>(0xF8D394u);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x128);
    ebx |= 0xFFFFFFFFu;
    word284 = ebp;
    word4 = ebx;
    enter(c, entry - 0x284, eax, 0xB108BBu);
    ecx = memory<u32>(esi + 0x1D4);
    word284 = eax;
    word288 = ebp;
    enter(c, entry - 0x288, 0xB1FAB0u, 0xB108C8u);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(0xF8D394u);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x12C);
    enter(c, entry - 0x280, eax, 0xB108D8u);
    ecx = memory<u32>(esi + 0x1D4);
    word284 = eax;
    enter(c, entry - 0x284, 0xB1FB00u, 0xB108E4u);  // FrameTargets_SetDepthSurface
    { const u32 bits = memory<u32>(esi + 0x294); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x290); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x28C); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x298); x3 = {}; x3.u[0] = bits; }
    memory<u8>(esi + 0x1C4) = u8(1);
    memory<u8>(esi + 0x218) = u8(1);
    memory<u8>(esi + 0xB0) = u8(1);
    memory<u32>(esi + 0x628) = x0.u[0];
    memory<u32>(esi + 0x62C) = x1.u[0];
    memory<u32>(esi + 0x630) = x2.u[0];
    memory<u32>(esi + 0x634) = x3.u[0];
    { const u32 bits = memory<u32>(esi + 0x2A4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x2A0); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x29C); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x2A8); x3 = {}; x3.u[0] = bits; }
    memory<u32>(esi + 0x638) = x0.u[0];
    memory<u32>(esi + 0x63C) = x1.u[0];
    memory<u32>(esi + 0x640) = x2.u[0];
    memory<u32>(esi + 0x644) = x3.u[0];
    ecx = memory<u32>(0xF8D394u);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x80);
    eax = entry - 0x268;
    word284 = eax;
    enter(c, entry - 0x284, edx, 0xB1098Eu);
    eax = word264;
    ecx = eax;
    ecx &= 0x80000007u;
    if (s32(ecx) >= 0) goto atB109A1;
    --ecx;
    ecx |= 0xFFFFFFF8u;
    ++ecx;
atB109A1:
    eax -= ecx;
    word25C = eax;
    eax = word268;
    edx = eax;
    edx &= 0x80000007u;
    if (s32(edx) >= 0) goto atB109BA;
    --edx;
    edx |= 0xFFFFFFF8u;
    ++edx;
atB109BA:
    eax -= edx;
    word284 = 0x18u;
    word228 = eax;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB109C7u);  // operator_new_00bf681b
    word260 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 1;
    if (zero) goto atB109F5;
    ecx = word264;
    edx = word268;
    word284 = ebp;
    word288 = ebp;
    word28C = ebp;
    word290 = 0x15u;
    word294 = ecx;
    word298 = edx;
    ecx = eax;
    enter(c, entry - 0x298, 0xB4E020u, 0xB109F3u);  // RenderTextureSurfaceOwner_Construct_D61EB8
    goto atB109F7;
atB109F5:
    eax = 0;
atB109F7:
    word284 = 0x18u;
    word4 = ebx;
    memory<u32>(esi + 0x4C) = eax;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10A08u);  // operator_new_00bf681b
    word260 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 2;
    if (zero) goto atB10A36;
    ecx = word264;
    edx = word268;
    word284 = ebp;
    word288 = ebp;
    word28C = ebp;
    word290 = 0x15u;
    word294 = ecx;
    word298 = edx;
    ecx = eax;
    enter(c, entry - 0x298, 0xB4E020u, 0xB10A34u);  // RenderTextureSurfaceOwner_Construct_D61EB8
    goto atB10A38;
atB10A36:
    eax = 0;
atB10A38:
    word284 = 0x18u;
    word4 = ebx;
    memory<u32>(esi + 0x38) = eax;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10A49u);  // operator_new_00bf681b
    word260 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 3;
    if (zero) goto atB10A77;
    ecx = word264;
    edx = word268;
    word284 = ebp;
    word288 = ebp;
    word28C = ebp;
    word290 = 0x15u;
    word294 = ecx;
    word298 = edx;
    ecx = eax;
    enter(c, entry - 0x298, 0xB4E020u, 0xB10A75u);  // RenderTextureSurfaceOwner_Construct_D61EB8
    goto atB10A79;
atB10A77:
    eax = 0;
atB10A79:
    ebp = memory<u32>(0xCE221Cu);
    memory<u32>(esi + 0x3C) = eax;
    edi = memory<u32>(esi + 0x40);
    eax = memory<u32>(esi + 0x4C);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB10ABA;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x40) = eax;
    if (zero) goto atB10AA0;
    eax += 4;
    word284 = eax;
    enter(c, entry - 0x284, ebp, 0xB10AA0u);
atB10AA0:
    if (edi == 0) goto atB10ABA;
    eax = edi + 4;
    word284 = eax;
    enter(c, entry - 0x284, memory<u32>(0xCE2220u), 0xB10AAEu);
    if (eax != 0) goto atB10ABA;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x280, eax, 0xB10ABAu);
atB10ABA:
    edi = arg3;
    ecx = word264;
    edx = word268;
    word284 = edi;
    word288 = 0x71u;
    word28C = ecx;
    ecx = memory<u32>(0xF8D394u);
    word290 = edx;
    enter(c, entry - 0x290, 0xB2A7C0u, 0xB10AD9u);  // D3D9Renderer_CreateRegisteredRenderTarget
    word284 = 0x18u;
    memory<u32>(esi + 0x50) = eax;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10AE3u);  // operator_new_00bf681b
    word260 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 4;
    if (zero) goto atB10B15;
    ecx = memory<u32>(esi + 0x50);
    edx = word264;
    word284 = ecx;
    ecx = word268;
    word288 = 1;
    word28C = edi;
    word290 = 0x71u;
    word294 = edx;
    word298 = ecx;
    ecx = eax;
    enter(c, entry - 0x298, 0xB4E020u, 0xB10B13u);  // RenderTextureSurfaceOwner_Construct_D61EB8
    goto atB10B17;
atB10B15:
    eax = 0;
atB10B17:
    word284 = 0x18u;
    word4 = ebx;
    memory<u32>(esi + 0x44) = eax;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10B28u);  // operator_new_00bf681b
    word260 = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 5;
    if (zero) goto atB10B5A;
    edx = memory<u32>(esi + 0x50);
    ecx = word264;
    word284 = edx;
    edx = word268;
    word288 = 1;
    word28C = edi;
    word290 = 0x71u;
    word294 = ecx;
    word298 = edx;
    ecx = eax;
    enter(c, entry - 0x298, 0xB4E020u, 0xB10B58u);  // RenderTextureSurfaceOwner_Construct_D61EB8
    goto atB10B5C;
atB10B5A:
    eax = 0;
atB10B5C:
    memory<u32>(esi + 0x48) = eax;
    eax = word264;
    ecx = memory<u32>(0xF8D394u);
    edi = memory<u32>(ecx);
    edx = u32(s32(eax) >> 31);
    word284 = 0x10u;
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    word288 = 0x71u;
    word28C = 1;
    word290 = eax;
    eax = word268;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    word294 = eax;
    eax = memory<u32>(edi + 0x88);
    word4 = ebx;
    enter(c, entry - 0x294, eax, 0xB10B90u);
    memory<u32>(esi + 0x54) = eax;
    edx = memory<u32>(eax);
    word284 = 0;
    ecx = eax;
    eax = memory<u32>(edx + 0x30);
    word288 = 0;
    enter(c, entry - 0x288, eax, 0xB10BA0u);
    memory<u32>(esi + 0x5C) = eax;
    eax = memory<u32>(esi + 0x50);
    edi = memory<u32>(esi + 0x58);
    if (edi == eax) goto atB10BD4;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x58) = eax;
    if (zero) goto atB10BBA;
    eax += 4;
    word284 = eax;
    enter(c, entry - 0x284, ebp, 0xB10BBAu);
atB10BBA:
    if (edi == 0) goto atB10BD4;
    ecx = edi + 4;
    word284 = ecx;
    enter(c, entry - 0x284, memory<u32>(0xCE2220u), 0xB10BC8u);
    if (eax != 0) goto atB10BD4;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x280, eax, 0xB10BD4u);
atB10BD4:
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10BDBu);  // operator_new_00bf681b
    ebp = 0;
    if (eax == ebp) goto atB10C01;
    memory<u32>(eax) = 0xCEB130u;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax + 8) = ebp;
    memory<u32>(eax + 0xC) = ebp;
    memory<u32>(eax) = 0xD5E164u;
    ecx = eax;
    goto atB10C03;
atB10C01:
    ecx = 0;
atB10C03:
    eax = word264;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    word284 = 0x73u;
    word288 = eax;
    eax = word268;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    edx = memory<u32>(esi + 0x3C);
    eax = u32(s32(eax) >> 1);
    word28C = eax;
    word290 = edx;
    memory<u32>(esi + 0x60) = ecx;
    enter(c, entry - 0x290, 0xB540B0u, 0xB10C25u);  // DepthDownscalePass_Initialize
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10C2Cu);  // operator_new_00bf681b
    if (eax == ebp) goto atB10C4E;
    memory<u32>(eax) = 0xCEB130u;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax + 8) = ebp;
    memory<u32>(eax + 0xC) = ebp;
    memory<u32>(eax) = 0xD5E178u;
    goto atB10C50;
atB10C4E:
    eax = 0;
atB10C50:
    ecx = arg3;
    edx = word264;
    memory<u32>(esi + 0x64) = eax;
    eax = memory<u32>(esi + 0x50);
    word284 = eax;
    eax = word268;
    word288 = 1;
    word28C = ecx;
    ecx = memory<u32>(esi + 0x60);
    word290 = 0x71u;
    word294 = edx;
    word298 = eax;
    enter(c, entry - 0x298, 0xB4D170u, 0xB10C75u);  // NativeShadowMap_GetTextureHolder
    ecx = eax;
    enter(c, entry - 0x298, 0xB4CB10u, 0xB10C7Cu);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(esi + 0x54);
    edx = memory<u32>(esi + 0x44);
    word29C = eax;
    word2A0 = ecx;
    ecx = memory<u32>(esi + 0x64);
    word2A4 = edx;
    enter(c, entry - 0x2A4, 0xB542D0u, 0xB10C8Du);  // ParticleBlendPass_Initialize
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10C94u);  // operator_new_00bf681b
    edi = eax;
    word260 = edi;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 6;
    if (zero) goto atB10CDB;
    word284 = 0xD5E448u;  // "dummy_passtrough.mshd"
    ecx = entry - 0x248;
    enter(c, entry - 0x284, 0x41E870u, 0xB10CBAu);  // NativeString_Assign
    word284 = ebp;
    word288 = 3;
    eax = entry - 0x248;
    word28C = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(7);
    word270 = 1;
    enter(c, entry - 0x28C, 0xB4E470u, 0xB10CD9u);  // PostEffect20h_Construct
    goto atB10CDD;
atB10CDB:
    eax = 0;
atB10CDD:
    { const u8 result = u8(part<u8>(word270, 0) & 1); zero = result == 0; }
    memory<u32>(esi + 0x68) = eax;
    word4 = ebx;
    if (zero) goto atB10D12;
    ecx = word244;
    word270 &= 0xFFFFFFFEu;
    if (ecx == ebp) goto atB10D12;
    eax = word248;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB10D0Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB10D12u);  // SizedStoragePool_ReturnBlock
atB10D12:
    word284 = 0xD5E430u;  // "cSceneColorSampleOffset"
    ecx = entry - 0x128;
    enter(c, entry - 0x284, 0x41E870u, 0xB10D23u);  // NativeString_Assign
    ebp = esi + 4;
    word284 = ebp;
    ecx = entry - 0x128;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x68);
    word4 = 9;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB10D42u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB10D49u);  // Material_RegisterFloat2Parameter
    eax = word124;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB10D75;
    ecx = word128;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB10D6Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB10D75u);  // SizedStoragePool_ReturnBlock
atB10D75:
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10D7Cu);  // operator_new_00bf681b
    edi = eax;
    word260 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0xAu;
    if (zero) goto atB10DC1;
    word284 = 0xD5E41Cu;  // "blendparticles.mshd"
    ecx = entry - 0x238;
    enter(c, entry - 0x284, 0x41E870u, 0xB10DA2u);  // NativeString_Assign
    word270 |= 2;
    word284 = 0;
    word288 = 3;
    edx = entry - 0x238;
    word28C = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB10DBFu);  // PostEffect20h_Construct
    goto atB10DC3;
atB10DC1:
    eax = 0;
atB10DC3:
    { const u8 result = u8(part<u8>(word270, 0) & 2); zero = result == 0; }
    memory<u32>(esi + 0x6C) = eax;
    word4 = ebx;
    if (zero) goto atB10DF8;
    ecx = word234;
    word270 &= 0xFFFFFFFDu;
    if (ecx == 0) goto atB10DF8;
    eax = word238;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB10DF1u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB10DF8u);  // SizedStoragePool_ReturnBlock
atB10DF8:
    word284 = 0xD5E40Cu;  // "cSampleOffsets"
    ecx = entry - 0x9C;
    enter(c, entry - 0x284, 0x41E870u, 0xB10E09u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x6C);
    word284 = ebp;
    eax = entry - 0x9C;
    word288 = eax;
    word4 = 0xDu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB10E25u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB10E2Cu);  // Material_RegisterFloat2Parameter
    eax = word98;
    edi = 0;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB10E5A;
    ecx = word9C;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB10E53u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB10E5Au);  // SizedStoragePool_ReturnBlock
atB10E5A:
    word284 = 0x220u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10E64u);  // operator_new_00bf681b
    if (eax == edi) goto atB10E86;
    memory<u32>(eax) = 0xCEB130u;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax + 8) = edi;
    memory<u32>(eax + 0xC) = edi;
    memory<u32>(eax) = 0xD5E18Cu;
    goto atB10E88;
atB10E86:
    eax = 0;
atB10E88:
    ecx = memory<u32>(esi + 0x64);
    memory<u32>(esi + 0x18) = eax;
    eax = word25C;
    edx = u32(s32(eax) >> 31);
    edx &= 3;
    eax += edx;
    edi = eax;
    eax = word228;
    edx = u32(s32(eax) >> 31);
    edx &= 3;
    eax += edx;
    word284 = 0x71u;
    ebp = eax;
    edi = u32(s32(edi) >> 2);
    word288 = edi;
    ebp = u32(s32(ebp) >> 2);
    word28C = ebp;
    enter(c, entry - 0x28C, 0xB4D170u, 0xB10EB5u);  // NativeShadowMap_GetTextureHolder
    ecx = memory<u32>(esi + 0x18);
    word290 = eax;
    enter(c, entry - 0x290, 0xB544F0u, 0xB10EBEu);  // Downscale4x4Pass_Initialize
    word284 = 0x90u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10EC8u);  // operator_new_00bf681b
    if (eax == 0) goto atB10EEC;
    ecx = 0;
    memory<u32>(eax) = 0xCEB130u;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax + 8) = ecx;
    memory<u32>(eax + 0xC) = ecx;
    memory<u32>(eax) = 0xD5E1A0u;
    goto atB10EEE;
atB10EEC:
    eax = 0;
atB10EEE:
    memory<u32>(esi + 0x1C) = eax;
    eax = word25C;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    ecx = eax;
    eax = word228;
    edx = u32(s32(eax) >> 31);
    ecx = u32(s32(ecx) >> 1);
    word284 = 0x71u;
    eax -= edx;
    eax = u32(s32(eax) >> 1);
    word288 = ecx;
    wordA8 = ecx;
    ecx = memory<u32>(esi + 0x64);
    word28C = eax;
    word260 = eax;
    enter(c, entry - 0x28C, 0xB4D170u, 0xB10F1Cu);  // NativeShadowMap_GetTextureHolder
    ecx = memory<u32>(esi + 0x1C);
    word290 = eax;
    enter(c, entry - 0x290, 0xB546F0u, 0xB10F25u);  // Downscale2x2Pass_Initialize
    word284 = 0x250u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10F2Fu);  // operator_new_00bf681b
    word26C = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xEu;
    if (zero) goto atB10F4E;
    ecx = eax;
    enter(c, entry - 0x280, 0xB50D40u, 0xB10F4Cu);  // LuminanceOwner_Construct_D61FE0
    goto atB10F50;
atB10F4E:
    eax = 0;
atB10F50:
    ecx = memory<u32>(esi + 0x18);
    word4 = ebx;
    memory<u32>(esi + 0x20) = eax;
    enter(c, entry - 0x280, 0xB4D170u, 0xB10F62u);  // NativeShadowMap_GetTextureHolder
    ecx = memory<u32>(esi + 0x20);
    word284 = eax;
    enter(c, entry - 0x284, 0xB51090u, 0xB10F6Bu);  // LuminanceOwner_Initialize_D61FE0
    word284 = 0x224u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10F75u);  // operator_new_00bf681b
    if (eax == 0) goto atB10F99;
    ecx = 0;
    memory<u32>(eax) = 0xCEB130u;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax + 8) = ecx;
    memory<u32>(eax + 0xC) = ecx;
    memory<u32>(eax) = 0xD5E1B4u;
    goto atB10F9B;
atB10F99:
    eax = 0;
atB10F9B:
    ecx = memory<u32>(esi + 0x18);
    word284 = 0x15u;
    word288 = edi;
    word28C = ebp;
    memory<u32>(esi + 0x24) = eax;
    enter(c, entry - 0x28C, 0xB4D170u, 0xB10FAAu);  // NativeShadowMap_GetTextureHolder
    ecx = memory<u32>(esi + 0x24);
    word290 = eax;
    enter(c, entry - 0x290, 0xB54940u, 0xB10FB3u);  // BrightPass_Initialize_D5E1B4
    word284 = 0x43Cu;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB10FBDu);  // operator_new_00bf681b
    word26C = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFu;
    if (zero) goto atB10FDC;
    ecx = eax;
    enter(c, entry - 0x280, 0xB54E70u, 0xB10FDAu);  // BloomOwner_Construct_D62150
    goto atB10FDE;
atB10FDC:
    eax = 0;
atB10FDE:
    fpu.push(memory<float>(0xCE3854u));
    memory<u32>(esi + 0x28) = eax;
    eax = word25C;
    edx = u32(s32(eax) >> 31);
    word284 = ecx;
    ecx = memory<u32>(esi + 0x24);
    edx &= 7;
    part<float>(word284, 0) = float(fpu.pop());
    eax += edx;
    eax = u32(s32(eax) >> 3);
    word288 = 0x15u;
    word28C = eax;
    eax = word228;
    edx = u32(s32(eax) >> 31);
    edx &= 7;
    eax += edx;
    eax = u32(s32(eax) >> 3);
    word290 = eax;
    word4 = ebx;
    enter(c, entry - 0x290, 0xB4D170u, 0xB11018u);  // NativeShadowMap_GetTextureHolder
    ecx = memory<u32>(esi + 0x28);
    word294 = eax;
    enter(c, entry - 0x294, 0xB54F90u, 0xB11021u);  // BloomOwner_Initialize_D62150
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB11028u);  // operator_new_00bf681b
    edi = eax;
    word26C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0x10u;
    if (zero) goto atB11073;
    word284 = 0xD5E3FCu;  // "pipesight.mshd"
    ecx = entry - 0x118;
    enter(c, entry - 0x284, 0x41E870u, 0xB11051u);  // NativeString_Assign
    word270 |= 4;
    word284 = 0;
    word288 = 3;
    ecx = entry - 0x118;
    word28C = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x11u);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB11071u);  // PostEffect20h_Construct
    goto atB11075;
atB11073:
    eax = 0;
atB11075:
    { const u8 result = u8(part<u8>(word270, 0) & 4); zero = result == 0; }
    memory<u32>(esi + 0x80) = eax;
    word4 = ebx;
    if (zero) goto atB110B3;
    ecx = word114;
    word270 &= 0xFFFFFFFBu;
    if (ecx == 0) goto atB110B3;
    eax = word118;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB110ACu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB110B3u);  // SizedStoragePool_ReturnBlock
atB110B3:
    ecx = memory<u32>(esi + 0x44);
    enter(c, entry - 0x280, 0xB4CB10u, 0xB110BBu);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(esi + 0x80);
    word284 = eax;
    word288 = 0;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB110C9u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB189F0u, 0xB110D0u);  // Material_SetTextureSlot
    ecx = memory<u32>(esi + 0x28);
    enter(c, entry - 0x280, 0xB54CD0u, 0xB110D8u);  // BloomOwner_GetOutputHolder
    ecx = eax;
    enter(c, entry - 0x280, 0xB4CB10u, 0xB110DFu);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(esi + 0x80);
    word284 = eax;
    word288 = 1;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB110EDu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB189F0u, 0xB110F4u);  // Material_SetTextureSlot
    word284 = 0xD5E3F0u;  // "cMiddleGray"
    ecx = entry - 0x218;
    enter(c, entry - 0x284, 0x41E870u, 0xB11102u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x80);
    eax = esi + 0x8C;
    word284 = eax;
    edx = entry - 0x218;
    word288 = edx;
    word4 = 0x13u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11124u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB1112Bu);  // Material_RegisterFloatParameter
    eax = word214;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11151;
    ecx = word218;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1114Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11151u);  // SizedStoragePool_ReturnBlock
atB11151:
    word284 = 0xD5E3E4u;  // "cBloomScale"
    ecx = entry - 0x1C;
    enter(c, entry - 0x284, 0x41E870u, 0xB11162u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x80);
    eax = esi + 0x94;
    word284 = eax;
    eax = entry - 0x1C;
    word288 = eax;
    word4 = 0x14u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11187u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB1118Eu);  // Material_RegisterFloatParameter
    eax = word18;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB111BA;
    ecx = word1C;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB111B3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB111BAu);  // SizedStoragePool_ReturnBlock
atB111BA:
    word284 = 0xD5E3D0u;  // "cBloomSampleOffset"
    ecx = entry - 0x208;
    enter(c, entry - 0x284, 0x41E870u, 0xB111C8u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x28);
    ecx += 0x428u;
    word284 = ecx;
    ecx = memory<u32>(esi + 0x80);
    edx = entry - 0x208;
    word288 = edx;
    word4 = 0x15u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB111EDu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB111F4u);  // Material_RegisterFloat2Parameter
    eax = word204;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB1121A;
    ecx = word208;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11213u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1121Au);  // SizedStoragePool_ReturnBlock
atB1121A:
    word284 = 0xD5E3C0u;  // "cMinLuminance"
    ecx = entry - 0x108;
    enter(c, entry - 0x284, 0x41E870u, 0xB1122Bu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x80);
    eax = esi + 0x98;
    word284 = eax;
    eax = entry - 0x108;
    word288 = eax;
    word4 = 0x16u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11250u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB11257u);  // Material_RegisterFloatParameter
    eax = word104;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11283;
    ecx = word108;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1127Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11283u);  // SizedStoragePool_ReturnBlock
atB11283:
    word284 = 0xD5E3B0u;  // "cMaxLuminance"
    ecx = entry - 0x1F8;
    enter(c, entry - 0x284, 0x41E870u, 0xB11294u);  // NativeString_Assign
    eax = esi + 0x9C;
    word284 = eax;
    ecx = entry - 0x1F8;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x80);
    word4 = 0x17u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB112B9u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB112C0u);  // Material_RegisterFloatParameter
    eax = word1F4;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB112EC;
    ecx = word1F8;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB112E5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB112ECu);  // SizedStoragePool_ReturnBlock
atB112EC:
    word284 = 0xD5E430u;  // "cSceneColorSampleOffset"
    ecx = entry - 0x8C;
    enter(c, entry - 0x284, 0x41E870u, 0xB112FDu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x80);
    eax = esi + 4;
    word284 = eax;
    edx = entry - 0x8C;
    word288 = edx;
    word4 = 0x18u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB1131Fu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB11326u);  // Material_RegisterFloat2Parameter
    eax = word88;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11352;
    ecx = word8C;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1134Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11352u);  // SizedStoragePool_ReturnBlock
atB11352:
    word284 = 0xD5E3A8u;  // "cLolka"
    ecx = entry - 0x1E8;
    enter(c, entry - 0x284, 0x41E870u, 0xB11363u);  // NativeString_Assign
    eax = esi + 0x250;
    word284 = eax;
    ecx = entry - 0x1E8;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x80);
    word4 = 0x19u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11388u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB1138Fu);  // Material_RegisterFloatParameter
    ecx = word1E4;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB113BB;
    eax = word1E8;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB113B4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB113BBu);  // SizedStoragePool_ReturnBlock
atB113BB:
    word284 = 0xD5E3A0u;  // "cBolka"
    ecx = entry - 0xF8;
    enter(c, entry - 0x284, 0x41E870u, 0xB113CCu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x80);
    edx = esi + 0x254;
    word284 = edx;
    eax = entry - 0xF8;
    word288 = eax;
    word4 = 0x1Au;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB113F1u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB113F8u);  // Material_RegisterFloatParameter
    ecx = wordF4;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11424;
    eax = wordF8;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1141Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11424u);  // SizedStoragePool_ReturnBlock
atB11424:
    word284 = 0xD5E384u;  // "cBlurredColorSampleOffset"
    ecx = entry - 0x1D8;
    enter(c, entry - 0x284, 0x41E870u, 0xB11435u);  // NativeString_Assign
    eax = esi + 0x18C;
    word284 = eax;
    ecx = entry - 0x1D8;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x80);
    word4 = 0x1Bu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB1145Au);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB11461u);  // Material_RegisterFloat2Parameter
    eax = word1D4;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB1148D;
    ecx = word1D8;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11486u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1148Du);  // SizedStoragePool_ReturnBlock
atB1148D:
    word284 = 0xD5E374u;  // "cNewHDRParams"
    ecx = entry - 0x4C;
    enter(c, entry - 0x284, 0x41E870u, 0xB1149Eu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x80);
    ebp = esi + 0xA0;
    word284 = ebp;
    edx = entry - 0x4C;
    word288 = edx;
    word4 = 0x1Cu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB114C3u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB114CAu);  // Material_RegisterFloat2Parameter
    eax = word48;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB114F6;
    ecx = word4C;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB114EFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB114F6u);  // SizedStoragePool_ReturnBlock
atB114F6:
    ecx = memory<u32>(esi + 0x4C);
    enter(c, entry - 0x280, 0xB4CB20u, 0xB114FEu);  // RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = memory<u32>(esi + 0x80);
    word284 = eax;
    enter(c, entry - 0x284, 0xB4CB70u, 0xB1150Au);  // PostEffect_SetColor0Surface
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB11511u);  // operator_new_00bf681b
    edi = eax;
    word26C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0x1Du;
    if (zero) goto atB1155C;
    word284 = 0xD5E360u;  // "HDRFinalPass.mshd"
    ecx = entry - 0x1C8;
    enter(c, entry - 0x284, 0x41E870u, 0xB1153Au);  // NativeString_Assign
    word270 |= 8;
    word284 = 0;
    word288 = 3;
    eax = entry - 0x1C8;
    word28C = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x1Eu);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB1155Au);  // PostEffect20h_Construct
    goto atB1155E;
atB1155C:
    eax = 0;
atB1155E:
    { const u8 result = u8(part<u8>(word270, 0) & 8); zero = result == 0; }
    memory<u32>(esi + 0x70) = eax;
    word4 = ebx;
    if (zero) goto atB11599;
    ecx = word1C4;
    word270 &= 0xFFFFFFF7u;
    if (ecx == 0) goto atB11599;
    eax = word1C8;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11592u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11599u);  // SizedStoragePool_ReturnBlock
atB11599:
    ecx = memory<u32>(esi + 0x64);
    enter(c, entry - 0x280, 0xB4D170u, 0xB115A1u);  // NativeShadowMap_GetTextureHolder
    ecx = eax;
    enter(c, entry - 0x280, 0xB4CB10u, 0xB115A8u);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(esi + 0x70);
    word284 = eax;
    word288 = 0;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB115B3u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB189F0u, 0xB115BAu);  // Material_SetTextureSlot
    ecx = memory<u32>(esi + 0x28);
    enter(c, entry - 0x280, 0xB54CD0u, 0xB115C2u);  // BloomOwner_GetOutputHolder
    ecx = eax;
    enter(c, entry - 0x280, 0xB4CB10u, 0xB115C9u);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(esi + 0x70);
    word284 = eax;
    word288 = 1;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB115D4u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB189F0u, 0xB115DBu);  // Material_SetTextureSlot
    word284 = 0xD5E3F0u;  // "cMiddleGray"
    ecx = entry - 0xE8;
    enter(c, entry - 0x284, 0x41E870u, 0xB115ECu);  // NativeString_Assign
    eax = esi + 0x8C;
    word284 = eax;
    ecx = entry - 0xE8;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x70);
    word4 = 0x20u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB1160Eu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB11615u);  // Material_RegisterFloatParameter
    eax = wordE4;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11641;
    ecx = wordE8;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1163Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11641u);  // SizedStoragePool_ReturnBlock
atB11641:
    word284 = 0xD5E3E4u;  // "cBloomScale"
    ecx = entry - 0x1B8;
    enter(c, entry - 0x284, 0x41E870u, 0xB11652u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x70);
    eax = esi + 0x94;
    word284 = eax;
    edx = entry - 0x1B8;
    word288 = edx;
    word4 = 0x21u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11674u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB1167Bu);  // Material_RegisterFloatParameter
    eax = word1B4;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB116A7;
    ecx = word1B8;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB116A0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB116A7u);  // SizedStoragePool_ReturnBlock
atB116A7:
    word284 = 0xD5E3D0u;  // "cBloomSampleOffset"
    ecx = entry - 0x7C;
    enter(c, entry - 0x284, 0x41E870u, 0xB116B8u);  // NativeString_Assign
    eax = memory<u32>(esi + 0x28);
    eax += 0x428u;
    word284 = eax;
    ecx = entry - 0x7C;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x70);
    word4 = 0x22u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB116DCu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB116E3u);  // Material_RegisterFloat2Parameter
    eax = word78;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB1170F;
    ecx = word7C;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11708u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1170Fu);  // SizedStoragePool_ReturnBlock
atB1170F:
    word284 = 0xD5E3C0u;  // "cMinLuminance"
    ecx = entry - 0x1A8;
    enter(c, entry - 0x284, 0x41E870u, 0xB11720u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x70);
    eax = esi + 0x98;
    word284 = eax;
    edx = entry - 0x1A8;
    word288 = edx;
    word4 = 0x23u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11742u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB11749u);  // Material_RegisterFloatParameter
    eax = word1A4;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11775;
    ecx = word1A8;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1176Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11775u);  // SizedStoragePool_ReturnBlock
atB11775:
    word284 = 0xD5E3B0u;  // "cMaxLuminance"
    ecx = entry - 0xD8;
    enter(c, entry - 0x284, 0x41E870u, 0xB11786u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x70);
    eax = esi + 0x9C;
    word284 = eax;
    eax = entry - 0xD8;
    word288 = eax;
    word4 = 0x24u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB117A8u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB117AFu);  // Material_RegisterFloatParameter
    eax = wordD4;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB117DB;
    ecx = wordD8;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB117D4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB117DBu);  // SizedStoragePool_ReturnBlock
atB117DB:
    word284 = 0xD5E374u;  // "cNewHDRParams"
    ecx = entry - 0x198;
    enter(c, entry - 0x284, 0x41E870u, 0xB117ECu);  // NativeString_Assign
    word284 = ebp;
    ecx = entry - 0x198;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x70);
    word4 = 0x25u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11808u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB1180Fu);  // Material_RegisterFloat2Parameter
    eax = word194;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB1183B;
    ecx = word198;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11834u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1183Bu);  // SizedStoragePool_ReturnBlock
atB1183B:
    word284 = 0xD5E430u;  // "cSceneColorSampleOffset"
    ecx = entry - 0x2C;
    enter(c, entry - 0x284, 0x41E870u, 0xB1184Cu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x70);
    eax = esi + 4;
    word284 = eax;
    edx = entry - 0x2C;
    word288 = edx;
    word4 = 0x26u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB1186Bu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB11872u);  // Material_RegisterFloat2Parameter
    eax = word28;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB1189E;
    ecx = word2C;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11897u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1189Eu);  // SizedStoragePool_ReturnBlock
atB1189E:
    ecx = memory<u32>(esi + 0x4C);
    enter(c, entry - 0x280, 0xB4CB20u, 0xB118A6u);  // RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = memory<u32>(esi + 0x70);
    word284 = eax;
    enter(c, entry - 0x284, 0xB4CB70u, 0xB118AFu);  // PostEffect_SetColor0Surface
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB118B6u);  // operator_new_00bf681b
    edi = eax;
    word26C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0x27u;
    if (zero) goto atB11901;
    word284 = 0xD5E348u;  // "HDRFinalPass_DOF.mshd"
    ecx = entry - 0x188;
    enter(c, entry - 0x284, 0x41E870u, 0xB118DFu);  // NativeString_Assign
    word270 |= 0x10u;
    word284 = 0;
    word288 = 3;
    eax = entry - 0x188;
    word28C = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x28u);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB118FFu);  // PostEffect20h_Construct
    goto atB11903;
atB11901:
    eax = 0;
atB11903:
    { const u8 result = u8(part<u8>(word270, 0) & 0x10u); zero = result == 0; }
    memory<u32>(esi + 0x74) = eax;
    word4 = ebx;
    if (zero) goto atB1193E;
    ecx = word184;
    word270 &= 0xFFFFFFEFu;
    if (ecx == 0) goto atB1193E;
    eax = word188;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11937u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1193Eu);  // SizedStoragePool_ReturnBlock
atB1193E:
    ecx = memory<u32>(esi + 0x64);
    enter(c, entry - 0x280, 0xB4D170u, 0xB11946u);  // NativeShadowMap_GetTextureHolder
    ecx = eax;
    enter(c, entry - 0x280, 0xB4CB10u, 0xB1194Du);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(esi + 0x74);
    word284 = eax;
    word288 = 0;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11958u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB189F0u, 0xB1195Fu);  // Material_SetTextureSlot
    ecx = memory<u32>(esi + 0x28);
    enter(c, entry - 0x280, 0xB54CD0u, 0xB11967u);  // BloomOwner_GetOutputHolder
    ecx = eax;
    enter(c, entry - 0x280, 0xB4CB10u, 0xB1196Eu);  // ShadowTextureHolder_GetTexture
    ecx = memory<u32>(esi + 0x74);
    word284 = eax;
    word288 = 1;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11979u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB189F0u, 0xB11980u);  // Material_SetTextureSlot
    word284 = 0xD5E3F0u;  // "cMiddleGray"
    ecx = entry - 0xC8;
    enter(c, entry - 0x284, 0x41E870u, 0xB11991u);  // NativeString_Assign
    eax = esi + 0x8C;
    word284 = eax;
    ecx = entry - 0xC8;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x74);
    word4 = 0x2Au;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB119B3u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB119BAu);  // Material_RegisterFloatParameter
    eax = wordC4;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB119E6;
    ecx = wordC8;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB119DFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB119E6u);  // SizedStoragePool_ReturnBlock
atB119E6:
    word284 = 0xD5E3E4u;  // "cBloomScale"
    ecx = entry - 0x178;
    enter(c, entry - 0x284, 0x41E870u, 0xB119F7u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x74);
    eax = esi + 0x94;
    word284 = eax;
    edx = entry - 0x178;
    word288 = edx;
    word4 = 0x2Bu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11A19u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB11A20u);  // Material_RegisterFloatParameter
    eax = word174;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11A4C;
    ecx = word178;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11A45u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11A4Cu);  // SizedStoragePool_ReturnBlock
atB11A4C:
    word284 = 0xD5E3D0u;  // "cBloomSampleOffset"
    ecx = entry - 0x6C;
    enter(c, entry - 0x284, 0x41E870u, 0xB11A5Du);  // NativeString_Assign
    eax = memory<u32>(esi + 0x28);
    eax += 0x428u;
    word284 = eax;
    ecx = entry - 0x6C;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x74);
    word4 = 0x2Cu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11A81u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB11A88u);  // Material_RegisterFloat2Parameter
    eax = word68;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11AB4;
    ecx = word6C;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11AADu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11AB4u);  // SizedStoragePool_ReturnBlock
atB11AB4:
    word284 = 0xD5E3C0u;  // "cMinLuminance"
    ecx = entry - 0x168;
    enter(c, entry - 0x284, 0x41E870u, 0xB11AC5u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x74);
    eax = esi + 0x98;
    word284 = eax;
    edx = entry - 0x168;
    word288 = edx;
    word4 = 0x2Du;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11AE7u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB11AEEu);  // Material_RegisterFloatParameter
    eax = word164;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11B1A;
    ecx = word168;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11B13u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11B1Au);  // SizedStoragePool_ReturnBlock
atB11B1A:
    word284 = 0xD5E3B0u;  // "cMaxLuminance"
    ecx = entry - 0xB8;
    enter(c, entry - 0x284, 0x41E870u, 0xB11B2Bu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x74);
    eax = esi + 0x9C;
    word284 = eax;
    eax = entry - 0xB8;
    word288 = eax;
    word4 = 0x2Eu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11B4Du);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB11B54u);  // Material_RegisterFloatParameter
    eax = wordB4;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11B80;
    ecx = wordB8;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11B79u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11B80u);  // SizedStoragePool_ReturnBlock
atB11B80:
    word284 = 0xD5E430u;  // "cSceneColorSampleOffset"
    ecx = entry - 0x158;
    enter(c, entry - 0x284, 0x41E870u, 0xB11B91u);  // NativeString_Assign
    eax = esi + 4;
    word284 = eax;
    ecx = entry - 0x158;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x74);
    word4 = 0x2Fu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11BB0u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB11BB7u);  // Material_RegisterFloat2Parameter
    eax = word154;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11BE3;
    ecx = word158;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11BDCu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11BE3u);  // SizedStoragePool_ReturnBlock
atB11BE3:
    word284 = 0xD5E374u;  // "cNewHDRParams"
    ecx = entry - 0x3C;
    enter(c, entry - 0x284, 0x41E870u, 0xB11BF4u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x74);
    word284 = ebp;
    edx = entry - 0x3C;
    word288 = edx;
    word4 = 0x30u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11C10u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB11C17u);  // Material_RegisterFloat2Parameter
    eax = word38;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11C43;
    ecx = word3C;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11C3Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11C43u);  // SizedStoragePool_ReturnBlock
atB11C43:
    word284 = 0xD5E384u;  // "cBlurredColorSampleOffset"
    ecx = entry - 0x148;
    enter(c, entry - 0x284, 0x41E870u, 0xB11C54u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x74);
    eax = esi + 0x18C;
    word284 = eax;
    eax = entry - 0x148;
    word288 = eax;
    word4 = 0x31u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11C76u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB11C7Du);  // Material_RegisterFloat2Parameter
    eax = word144;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11CA9;
    ecx = word148;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11CA2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11CA9u);  // SizedStoragePool_ReturnBlock
atB11CA9:
    word284 = 0xD5E338u;  // "cFocalPlaneData"
    ecx = entry - 0x258;
    enter(c, entry - 0x284, 0x41E870u, 0xB11CB7u);  // NativeString_Assign
    word284 = 1;
    ecx = esi + 0x26C;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x74);
    edx = entry - 0x258;
    word28C = edx;
    word4 = 0x32u;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB11CD8u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB11CDFu);  // Material_RegisterFloat4ArrayParameter
    eax = word254;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11D05;
    ecx = word258;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11CFEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11D05u);  // SizedStoragePool_ReturnBlock
atB11D05:
    word284 = 0xD5E324u;  // "cFocalPlaneData2"
    ecx = entry - 0x138;
    enter(c, entry - 0x284, 0x41E870u, 0xB11D16u);  // NativeString_Assign
    word284 = 1;
    eax = esi + 0x27C;
    word288 = eax;
    ecx = entry - 0x138;
    word28C = ecx;
    ecx = memory<u32>(esi + 0x74);
    word4 = 0x33u;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB11D3Au);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB11D41u);  // Material_RegisterFloat4ArrayParameter
    eax = word134;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11D6D;
    ecx = word138;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11D66u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11D6Du);  // SizedStoragePool_ReturnBlock
atB11D6D:
    ecx = memory<u32>(esi + 0x4C);
    enter(c, entry - 0x280, 0xB4CB20u, 0xB11D75u);  // RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = memory<u32>(esi + 0x74);
    word284 = eax;
    enter(c, entry - 0x284, 0xB4CB70u, 0xB11D7Eu);  // PostEffect_SetColor0Surface
    word284 = 0x40u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB11D85u);  // operator_new_00bf681b
    word26C = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0x34u;
    if (zero) goto atB11DA4;
    ecx = eax;
    enter(c, entry - 0x280, 0xB1FBB0u, 0xB11DA2u);  // FrameTargets_Construct
    goto atB11DA6;
atB11DA4:
    eax = 0;
atB11DA6:
    ecx = memory<u32>(esi + 0x44);
    word4 = ebx;
    memory<u32>(esi + 0x1CC) = eax;
    enter(c, entry - 0x280, 0xB4CB20u, 0xB11DBBu);  // RenderTextureSurfaceOwner_GetPrimarySurface
    ecx = memory<u32>(esi + 0x1CC);
    word284 = eax;
    word288 = 0;
    enter(c, entry - 0x288, 0xB1FAB0u, 0xB11DC9u);  // FrameTargets_SetColorSurface
    ecx = memory<u32>(0xF8D394u);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x12C);
    enter(c, entry - 0x280, eax, 0xB11DD9u);
    ecx = memory<u32>(esi + 0x1CC);
    word284 = eax;
    enter(c, entry - 0x284, 0xB1FB00u, 0xB11DE5u);  // FrameTargets_SetDepthSurface
    word284 = 0x43Cu;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB11DEFu);  // operator_new_00bf681b
    word26C = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0x35u;
    if (zero) goto atB11E0E;
    ecx = eax;
    enter(c, entry - 0x280, 0xB54E70u, 0xB11E0Cu);  // BloomOwner_Construct_D62150
    goto atB11E10;
atB11E0E:
    eax = 0;
atB11E10:
    fpu.push(1.0);
    edi = wordA8;
    ebp = word260;
    word284 = ecx;
    ecx = memory<u32>(esi + 0x1C);
    part<float>(word284, 0) = float(fpu.pop());
    word288 = 0x71u;
    word28C = edi;
    word290 = ebp;
    word4 = ebx;
    memory<u32>(esi + 0x2C) = eax;
    enter(c, entry - 0x290, 0xB4D170u, 0xB11E37u);  // NativeShadowMap_GetTextureHolder
    ecx = memory<u32>(esi + 0x2C);
    word294 = eax;
    enter(c, entry - 0x294, 0xB54F90u, 0xB11E40u);  // BloomOwner_Initialize_D62150
    word284 = 0x26Cu;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB11E4Au);  // operator_new_00bf681b
    word26C = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0x36u;
    if (zero) goto atB11E69;
    ecx = eax;
    enter(c, entry - 0x280, 0xB4F0C0u, 0xB11E67u);  // DistortionOwner_Construct_D61F1C
    goto atB11E6B;
atB11E69:
    eax = 0;
atB11E6B:
    word284 = edi;
    word288 = ebp;
    ecx = eax;
    word4 = ebx;
    memory<u32>(esi + 0x30) = eax;
    enter(c, entry - 0x288, 0xB4F560u, 0xB11E7Eu);  // DistortionOwner_Initialize_D61F1C
    if (u8(eax) != 0) goto atB11EA6;
    edi = memory<u32>(esi + 0x30);
    if (edi == 0) goto atB11EA6;
    ecx = edi + 4;
    word284 = ecx;
    enter(c, entry - 0x284, memory<u32>(0xCE2220u), 0xB11E93u);
    if (eax != 0) goto atB11E9F;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x280, eax, 0xB11E9Fu);
atB11E9F:
    memory<u32>(esi + 0x30) = 0;
atB11EA6:
    word284 = 0x40u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB11EADu);  // operator_new_00bf681b
    word26C = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0x37u;
    if (zero) goto atB11ECC;
    ecx = eax;
    enter(c, entry - 0x280, 0xB1FBB0u, 0xB11ECAu);  // FrameTargets_Construct
    goto atB11ECE;
atB11ECC:
    eax = 0;
atB11ECE:
    ecx = arg3;
    edx = word264;
    word284 = ecx;
    memory<u32>(esi + 0x1C8) = eax;
    eax = word268;
    word288 = edx;
    word28C = eax;
    ecx = esi;
    word4 = ebx;
    enter(c, entry - 0x28C, 0xB0FC10u, 0xB11EF4u);  // RenderResources_ResizeDepthTarget
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB11EFBu);  // operator_new_00bf681b
    edi = eax;
    word26C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0x38u;
    if (zero) goto atB11F46;
    word284 = 0xD5E314u;  // "Passtrough.mshd"
    ecx = entry - 0x5C;
    enter(c, entry - 0x284, 0x41E870u, 0xB11F24u);  // NativeString_Assign
    word270 |= 0x20u;
    word284 = 0;
    word288 = 3;
    ecx = entry - 0x5C;
    word28C = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x39u);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB11F44u);  // PostEffect20h_Construct
    goto atB11F48;
atB11F46:
    eax = 0;
atB11F48:
    { const u8 result = u8(part<u8>(word270, 0) & 0x20u); zero = result == 0; }
    memory<u32>(esi + 0x650) = eax;
    word4 = ebx;
    if (zero) goto atB11F86;
    ecx = word58;
    word270 &= 0xFFFFFFDFu;
    if (ecx == 0) goto atB11F86;
    eax = word5C;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11F7Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11F86u);  // SizedStoragePool_ReturnBlock
atB11F86:
    word284 = 0xD5E430u;  // "cSceneColorSampleOffset"
    ecx = entry - 0x250;
    enter(c, entry - 0x284, 0x41E870u, 0xB11F94u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x650);
    eax = esi + 4;
    word284 = eax;
    edx = entry - 0x250;
    word288 = edx;
    word4 = 0x3Bu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB11FB3u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB11FBAu);  // Material_RegisterFloat2Parameter
    eax = word24C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atB11FE0;
    ecx = word250;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB11FD9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB11FE0u);  // SizedStoragePool_ReturnBlock
atB11FE0:
    word284 = 0xD5E2F8u;  // "cDisplacementSampleOffset"
    ecx = entry - 0x240;
    enter(c, entry - 0x284, 0x41E870u, 0xB11FEEu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x650);
    ebx = esi + 0x194;
    word284 = ebx;
    eax = entry - 0x240;
    word288 = eax;
    word4 = 0x3Cu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12010u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12017u);  // Material_RegisterFloat2Parameter
    eax = word23C;
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB12040;
    ecx = word240;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12039u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12040u);  // SizedStoragePool_ReturnBlock
atB12040:
    word284 = 0xD5E2E4u;  // "cAASampleOffsets"
    ecx = entry - 0x230;
    enter(c, entry - 0x284, 0x41E870u, 0xB1204Eu);  // NativeString_Assign
    word284 = 9;
    ebp = esi + 0xF4;
    word288 = ebp;
    ecx = entry - 0x230;
    word28C = ecx;
    ecx = memory<u32>(esi + 0x650);
    word4 = 0x3Du;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB12072u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB12079u);  // Material_RegisterFloat4ArrayParameter
    eax = word22C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB1209F;
    ecx = word230;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12098u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1209Fu);  // SizedStoragePool_ReturnBlock
atB1209F:
    edx = memory<u32>(esi + 0x1D4);
    ecx = memory<u32>(esi + 0x650);
    word284 = edx;
    enter(c, entry - 0x284, 0xB4E2B0u, 0xB120B1u);  // PostEffect20_AssignFrameTargetOwner
    ecx = memory<u32>(esi + 0x34);
    enter(c, entry - 0x280, 0xB52860u, 0xB120B9u);  // PostEffectState_InitializeDust
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB120C0u);  // operator_new_00bf681b
    edi = eax;
    word26C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0x3Eu;
    if (zero) goto atB12105;
    word284 = 0xD5E2CCu;  // "Passtrough_OldFilm.mshd"
    ecx = entry - 0x220;
    enter(c, entry - 0x284, 0x41E870u, 0xB120E6u);  // NativeString_Assign
    word270 |= 0x40u;
    word284 = 0;
    word288 = 3;
    eax = entry - 0x220;
    word28C = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x3Fu);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB12103u);  // PostEffect20h_Construct
    goto atB12107;
atB12105:
    eax = 0;
atB12107:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(part<u8>(word270, 0) & 0x40u); zero = result == 0; }
    memory<u32>(esi + 0x658) = eax;
    word4 = edi;
    if (zero) goto atB12142;
    ecx = word21C;
    word270 &= 0xFFFFFFBFu;
    if (ecx == 0) goto atB12142;
    eax = word220;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1213Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12142u);  // SizedStoragePool_ReturnBlock
atB12142:
    ecx = memory<u32>(esi + 0x67C);
    word284 = ecx;
    ecx = memory<u32>(esi + 0x658);
    word288 = 3;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12156u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB189F0u, 0xB1215Du);  // Material_SetTextureSlot
    word284 = 0xD5E430u;  // "cSceneColorSampleOffset"
    ecx = entry - 0x210;
    enter(c, entry - 0x284, 0x41E870u, 0xB1216Bu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x658);
    eax = esi + 4;
    word284 = eax;
    edx = entry - 0x210;
    word288 = edx;
    word4 = 0x41u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB1218Au);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12191u);  // Material_RegisterFloat2Parameter
    eax = word20C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB121B7;
    ecx = word210;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB121B0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB121B7u);  // SizedStoragePool_ReturnBlock
atB121B7:
    word284 = 0xD5E2F8u;  // "cDisplacementSampleOffset"
    ecx = entry - 0x200;
    enter(c, entry - 0x284, 0x41E870u, 0xB121C8u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x658);
    word284 = ebx;
    eax = entry - 0x200;
    word288 = eax;
    word4 = 0x42u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB121E7u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB121EEu);  // Material_RegisterFloat2Parameter
    eax = word1FC;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB1221A;
    ecx = word200;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12213u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1221Au);  // SizedStoragePool_ReturnBlock
atB1221A:
    word284 = 0xD5E2E4u;  // "cAASampleOffsets"
    ecx = entry - 0x1F0;
    enter(c, entry - 0x284, 0x41E870u, 0xB1222Bu);  // NativeString_Assign
    word284 = 9;
    word288 = ebp;
    ecx = entry - 0x1F0;
    word28C = ecx;
    ecx = memory<u32>(esi + 0x658);
    word4 = 0x43u;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB1224Cu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB12253u);  // Material_RegisterFloat4ArrayParameter
    eax = word1EC;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB1227F;
    ecx = word1F0;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12278u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1227Fu);  // SizedStoragePool_ReturnBlock
atB1227F:
    word284 = 0xD5E2BCu;  // "cLetterboxRatio"
    ecx = entry - 0x1E0;
    enter(c, entry - 0x284, 0x41E870u, 0xB12290u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x658);
    ebx = esi + 0x228;
    word284 = ebx;
    edx = entry - 0x1E0;
    word288 = edx;
    word4 = 0x44u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB122B5u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB122BCu);  // Material_RegisterFloatParameter
    eax = word1DC;
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB122EB;
    ecx = word1E0;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB122E4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB122EBu);  // SizedStoragePool_ReturnBlock
atB122EB:
    word284 = 0xD5E2ACu;  // "cNoiseOffset"
    ecx = entry - 0x1D0;
    enter(c, entry - 0x284, 0x41E870u, 0xB122FCu);  // NativeString_Assign
    eax = memory<u32>(esi + 0x34);
    eax += 8;
    word284 = eax;
    ecx = entry - 0x1D0;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x658);
    word4 = 0x45u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12321u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12328u);  // Material_RegisterFloat2Parameter
    eax = word1CC;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB12354;
    ecx = word1D0;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1234Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12354u);  // SizedStoragePool_ReturnBlock
atB12354:
    word284 = 0xD5E2A0u;  // "cNoiseScale"
    ecx = entry - 0x1C0;
    enter(c, entry - 0x284, 0x41E870u, 0xB12365u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x658);
    ebp = esi + 0x648;
    word284 = ebp;
    edx = entry - 0x1C0;
    word288 = edx;
    word4 = 0x46u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB1238Au);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12391u);  // Material_RegisterFloat2Parameter
    eax = word1BC;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB123BD;
    ecx = word1C0;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB123B6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB123BDu);  // SizedStoragePool_ReturnBlock
atB123BD:
    word284 = 0xD5E294u;  // "cFlicker"
    ecx = entry - 0x1B0;
    enter(c, entry - 0x284, 0x41E870u, 0xB123CEu);  // NativeString_Assign
    eax = memory<u32>(esi + 0x34);
    eax += 0x10u;
    word284 = eax;
    ecx = entry - 0x1B0;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x658);
    word4 = 0x47u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB123F3u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB123FAu);  // Material_RegisterFloatParameter
    eax = word1AC;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB12426;
    ecx = word1B0;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1241Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12426u);  // SizedStoragePool_ReturnBlock
atB12426:
    word284 = 0xD5E28Cu;  // "cShake"
    ecx = entry - 0x1A0;
    enter(c, entry - 0x284, 0x41E870u, 0xB12437u);  // NativeString_Assign
    edx = memory<u32>(esi + 0x34);
    ecx = memory<u32>(esi + 0x658);
    edx += 0x14u;
    word284 = edx;
    eax = entry - 0x1A0;
    word288 = eax;
    word4 = 0x48u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB1245Cu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB12463u);  // Material_RegisterFloatParameter
    eax = word19C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB1248F;
    ecx = word1A0;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12488u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1248Fu);  // SizedStoragePool_ReturnBlock
atB1248F:
    ecx = memory<u32>(esi + 0x1D4);
    word284 = ecx;
    ecx = memory<u32>(esi + 0x658);
    enter(c, entry - 0x284, 0xB4E2B0u, 0xB124A1u);  // PostEffect20_AssignFrameTargetOwner
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB124A8u);  // operator_new_00bf681b
    edi = eax;
    word26C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0x49u;
    if (zero) goto atB124F6;
    word284 = 0xD5E26Cu;  // "Passtrough_OldFilm_Wave.mshd"
    ecx = entry - 0x190;
    enter(c, entry - 0x284, 0x41E870u, 0xB124D1u);  // NativeString_Assign
    word270 |= 0x80u;
    word284 = 0;
    word288 = 3;
    edx = entry - 0x190;
    word28C = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x4Au);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB124F4u);  // PostEffect20h_Construct
    goto atB124F8;
atB124F6:
    eax = 0;
atB124F8:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(part<u8>(word270, 0) & 0x80u); zero = result == 0; }
    memory<u32>(esi + 0x65C) = eax;
    word4 = edi;
    if (zero) goto atB1253C;
    ecx = word18C;
    word270 &= 0xFFFFFF7Fu;
    if (ecx == 0) goto atB1253C;
    eax = word190;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12535u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB1253Cu);  // SizedStoragePool_ReturnBlock
atB1253C:
    eax = memory<u32>(esi + 0x67C);
    ecx = memory<u32>(esi + 0x65C);
    word284 = eax;
    word288 = 3;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12550u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB189F0u, 0xB12557u);  // Material_SetTextureSlot
    word284 = 0xD5E430u;  // "cSceneColorSampleOffset"
    ecx = entry - 0x180;
    enter(c, entry - 0x284, 0x41E870u, 0xB12568u);  // NativeString_Assign
    eax = esi + 4;
    word284 = eax;
    ecx = entry - 0x180;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x65C);
    word4 = 0x4Cu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB1258Au);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12591u);  // Material_RegisterFloat2Parameter
    eax = word17C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB125BD;
    ecx = word180;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB125B6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB125BDu);  // SizedStoragePool_ReturnBlock
atB125BD:
    word284 = 0xD5E2F8u;  // "cDisplacementSampleOffset"
    ecx = entry - 0x170;
    enter(c, entry - 0x284, 0x41E870u, 0xB125CEu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x65C);
    eax = esi + 0x194;
    word284 = eax;
    edx = entry - 0x170;
    word288 = edx;
    word4 = 0x4Du;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB125F3u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB125FAu);  // Material_RegisterFloat2Parameter
    eax = word16C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB12626;
    ecx = word170;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1261Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12626u);  // SizedStoragePool_ReturnBlock
atB12626:
    word284 = 0xD5E2E4u;  // "cAASampleOffsets"
    ecx = entry - 0x160;
    enter(c, entry - 0x284, 0x41E870u, 0xB12637u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x65C);
    word284 = 9;
    eax = esi + 0xF4;
    word288 = eax;
    eax = entry - 0x160;
    word28C = eax;
    word4 = 0x4Eu;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB1265Eu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB12665u);  // Material_RegisterFloat4ArrayParameter
    eax = word15C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB12691;
    ecx = word160;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1268Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12691u);  // SizedStoragePool_ReturnBlock
atB12691:
    word284 = 0xD5E260u;  // "cHParams"
    ecx = entry - 0x150;
    enter(c, entry - 0x284, 0x41E870u, 0xB126A2u);  // NativeString_Assign
    word284 = 1;
    eax = esi + 0x628;
    word288 = eax;
    ecx = entry - 0x150;
    word28C = ecx;
    ecx = memory<u32>(esi + 0x65C);
    word4 = 0x4Fu;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB126C9u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB126D0u);  // Material_RegisterFloat4ArrayParameter
    eax = word14C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB126FC;
    ecx = word150;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB126F5u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB126FCu);  // SizedStoragePool_ReturnBlock
atB126FC:
    word284 = 0xD5E254u;  // "cVParams"
    ecx = entry - 0x140;
    enter(c, entry - 0x284, 0x41E870u, 0xB1270Du);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x65C);
    word284 = 1;
    eax = esi + 0x638;
    word288 = eax;
    edx = entry - 0x140;
    word28C = edx;
    word4 = 0x50u;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB12734u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB1273Bu);  // Material_RegisterFloat4ArrayParameter
    eax = word13C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB12767;
    ecx = word140;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12760u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12767u);  // SizedStoragePool_ReturnBlock
atB12767:
    word284 = 0xD5E2BCu;  // "cLetterboxRatio"
    ecx = entry - 0x130;
    enter(c, entry - 0x284, 0x41E870u, 0xB12778u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x65C);
    word284 = ebx;
    eax = entry - 0x130;
    word288 = eax;
    word4 = 0x51u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12797u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB1279Eu);  // Material_RegisterFloatParameter
    eax = word12C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB127CA;
    ecx = word130;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB127C3u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB127CAu);  // SizedStoragePool_ReturnBlock
atB127CA:
    word284 = 0xD5E2ACu;  // "cNoiseOffset"
    ecx = entry - 0x120;
    enter(c, entry - 0x284, 0x41E870u, 0xB127DBu);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x34);
    ecx += 8;
    word284 = ecx;
    ecx = memory<u32>(esi + 0x65C);
    edx = entry - 0x120;
    word288 = edx;
    word4 = 0x52u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12800u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12807u);  // Material_RegisterFloat2Parameter
    eax = word11C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB12833;
    ecx = word120;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1282Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12833u);  // SizedStoragePool_ReturnBlock
atB12833:
    word284 = 0xD5E2A0u;  // "cNoiseScale"
    ecx = entry - 0x110;
    enter(c, entry - 0x284, 0x41E870u, 0xB12844u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x65C);
    word284 = ebp;
    eax = entry - 0x110;
    word288 = eax;
    word4 = 0x53u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12863u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB1286Au);  // Material_RegisterFloat2Parameter
    eax = word10C;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB12896;
    ecx = word110;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB1288Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12896u);  // SizedStoragePool_ReturnBlock
atB12896:
    word284 = 0xD5E294u;  // "cFlicker"
    ecx = entry - 0x100;
    enter(c, entry - 0x284, 0x41E870u, 0xB128A7u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x34);
    ecx += 0x10u;
    word284 = ecx;
    ecx = memory<u32>(esi + 0x65C);
    edx = entry - 0x100;
    word288 = edx;
    word4 = 0x54u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB128CCu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB128D3u);  // Material_RegisterFloatParameter
    eax = wordFC;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB128FF;
    ecx = word100;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB128F8u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB128FFu);  // SizedStoragePool_ReturnBlock
atB128FF:
    word284 = 0xD5E28Cu;  // "cShake"
    ecx = entry - 0xF0;
    enter(c, entry - 0x284, 0x41E870u, 0xB12910u);  // NativeString_Assign
    eax = memory<u32>(esi + 0x34);
    eax += 0x14u;
    word284 = eax;
    ecx = entry - 0xF0;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x65C);
    word4 = 0x55u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12935u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB1293Cu);  // Material_RegisterFloatParameter
    eax = wordEC;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB12968;
    ecx = wordF0;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12961u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12968u);  // SizedStoragePool_ReturnBlock
atB12968:
    edx = memory<u32>(esi + 0x1D4);
    ecx = memory<u32>(esi + 0x65C);
    word284 = edx;
    enter(c, entry - 0x284, 0xB4E2B0u, 0xB1297Au);  // PostEffect20_AssignFrameTargetOwner
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB12981u);  // operator_new_00bf681b
    edi = eax;
    word26C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0x56u;
    ebx = 0x100u;
    if (zero) goto atB129D0;
    word284 = 0xD5E240u;  // "fakemotionblur.mshd"
    ecx = entry - 0xE0;
    enter(c, entry - 0x284, 0x41E870u, 0xB129AFu);  // NativeString_Assign
    word270 |= ebx;
    word284 = 0;
    word288 = 3;
    eax = entry - 0xE0;
    word28C = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x57u);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB129CEu);  // PostEffect20h_Construct
    goto atB129D2;
atB129D0:
    eax = 0;
atB129D2:
    ebp |= 0xFFFFFFFFu;
    { const u32 result = u32(word270 & ebx); zero = result == 0; }
    memory<u32>(esi + 0x664) = eax;
    word4 = ebp;
    if (zero) goto atB12A15;
    ecx = wordDC;
    word270 &= 0xFFFFFEFFu;
    if (ecx == 0) goto atB12A15;
    eax = wordE0;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12A0Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12A15u);  // SizedStoragePool_ReturnBlock
atB12A15:
    word284 = 0xD5E230u;  // "cCameraVelocity"
    ecx = entry - 0xD0;
    enter(c, entry - 0x284, 0x41E870u, 0xB12A26u);  // NativeString_Assign
    ecx = esi + 0x1A8;
    word284 = ecx;
    ecx = memory<u32>(esi + 0x664);
    edx = entry - 0xD0;
    word288 = edx;
    word4 = 0x59u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12A4Bu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12A52u);  // Material_RegisterFloat2Parameter
    ecx = wordCC;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12A7E;
    eax = wordD0;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12A77u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12A7Eu);  // SizedStoragePool_ReturnBlock
atB12A7E:
    word284 = 0xD5E220u;  // "cCameraSpeed"
    ecx = entry - 0xC0;
    enter(c, entry - 0x284, 0x41E870u, 0xB12A8Fu);  // NativeString_Assign
    eax = esi + 0x1B0;
    word284 = eax;
    ecx = entry - 0xC0;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x664);
    word4 = 0x5Au;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12AB4u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB12ABBu);  // Material_RegisterFloatParameter
    ecx = wordBC;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12AE7;
    eax = wordC0;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12AE0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12AE7u);  // SizedStoragePool_ReturnBlock
atB12AE7:
    word284 = 0xD5E214u;  // "cMinSpeed"
    ecx = entry - 0xB0;
    enter(c, entry - 0x284, 0x41E870u, 0xB12AF8u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x664);
    edx = esi + 0x238;
    word284 = edx;
    eax = entry - 0xB0;
    word288 = eax;
    word4 = 0x5Bu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12B1Du);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB12B24u);  // Material_RegisterFloatParameter
    ecx = wordAC;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12B50;
    eax = wordB0;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12B49u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12B50u);  // SizedStoragePool_ReturnBlock
atB12B50:
    word284 = 0xD5E208u;  // "cMaxBlur"
    ecx = entry - 0xA4;
    enter(c, entry - 0x284, 0x41E870u, 0xB12B61u);  // NativeString_Assign
    ecx = esi + 0x240;
    word284 = ecx;
    ecx = memory<u32>(esi + 0x664);
    edx = entry - 0xA4;
    word288 = edx;
    word4 = 0x5Cu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12B86u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB12B8Du);  // Material_RegisterFloatParameter
    ecx = wordA0;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12BB9;
    eax = wordA4;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12BB2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12BB9u);  // SizedStoragePool_ReturnBlock
atB12BB9:
    word284 = 0xD5E1FCu;  // "cDivider"
    ecx = entry - 0x94;
    enter(c, entry - 0x284, 0x41E870u, 0xB12BCAu);  // NativeString_Assign
    eax = esi + 0x23C;
    word284 = eax;
    ecx = entry - 0x94;
    word288 = ecx;
    ecx = memory<u32>(esi + 0x664);
    word4 = 0x5Du;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12BEFu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B20u, 0xB12BF6u);  // Material_RegisterFloatParameter
    ecx = word90;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12C22;
    eax = word94;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12C1Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12C22u);  // SizedStoragePool_ReturnBlock
atB12C22:
    word284 = 0xD5E430u;  // "cSceneColorSampleOffset"
    ecx = entry - 0x84;
    enter(c, entry - 0x284, 0x41E870u, 0xB12C33u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x664);
    ebx = esi + 4;
    word284 = ebx;
    edx = entry - 0x84;
    word288 = edx;
    word4 = 0x5Eu;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12C55u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12C5Cu);  // Material_RegisterFloat2Parameter
    eax = word80;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12C88;
    ecx = word84;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12C81u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12C88u);  // SizedStoragePool_ReturnBlock
atB12C88:
    eax = memory<u32>(esi + 0x1D4);
    ecx = memory<u32>(esi + 0x664);
    word284 = eax;
    enter(c, entry - 0x284, 0xB4E2B0u, 0xB12C9Au);  // PostEffect20_AssignFrameTargetOwner
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB12CA1u);  // operator_new_00bf681b
    edi = eax;
    word26C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0x5Fu;
    if (zero) goto atB12CEF;
    word284 = 0xD5E1E4u;  // "Passtrough_Wave.mshd"
    ecx = entry - 0x74;
    enter(c, entry - 0x284, 0x41E870u, 0xB12CCAu);  // NativeString_Assign
    word270 |= 0x200u;
    word284 = 0;
    word288 = 3;
    ecx = entry - 0x74;
    word28C = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x60u);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB12CEDu);  // PostEffect20h_Construct
    goto atB12CF1;
atB12CEF:
    eax = 0;
atB12CF1:
    { const u32 result = u32(word270 & 0x200u); zero = result == 0; }
    memory<u32>(esi + 0x654) = eax;
    word4 = ebp;
    if (zero) goto atB12D35;
    ecx = word70;
    word270 &= 0xFFFFFDFFu;
    if (ecx == 0) goto atB12D35;
    eax = word74;
    word284 = 1;
    eax += 1;
    word288 = eax;
    word28C = ecx;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12D2Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12D35u);  // SizedStoragePool_ReturnBlock
atB12D35:
    word284 = 0xD5E430u;  // "cSceneColorSampleOffset"
    ecx = entry - 0x64;
    enter(c, entry - 0x284, 0x41E870u, 0xB12D46u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x654);
    word284 = ebx;
    edx = entry - 0x64;
    word288 = edx;
    word4 = 0x62u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12D65u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12D6Cu);  // Material_RegisterFloat2Parameter
    eax = word60;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12D98;
    ecx = word64;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12D91u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12D98u);  // SizedStoragePool_ReturnBlock
atB12D98:
    word284 = 0xD5E2F8u;  // "cDisplacementSampleOffset"
    ecx = entry - 0x54;
    enter(c, entry - 0x284, 0x41E870u, 0xB12DA9u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x654);
    eax = esi + 0x194;
    word284 = eax;
    eax = entry - 0x54;
    word288 = eax;
    word4 = 0x63u;
    enter(c, entry - 0x288, 0xB4CBA0u, 0xB12DCEu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x288, 0xB18B00u, 0xB12DD5u);  // Material_RegisterFloat2Parameter
    eax = word50;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12E01;
    ecx = word54;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12DFAu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12E01u);  // SizedStoragePool_ReturnBlock
atB12E01:
    word284 = 0xD5E260u;  // "cHParams"
    ecx = entry - 0x44;
    enter(c, entry - 0x284, 0x41E870u, 0xB12E12u);  // NativeString_Assign
    word284 = 1;
    eax = esi + 0x628;
    word288 = eax;
    ecx = entry - 0x44;
    word28C = ecx;
    ecx = memory<u32>(esi + 0x654);
    word4 = 0x64u;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB12E39u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB12E40u);  // Material_RegisterFloat4ArrayParameter
    eax = word40;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12E6C;
    ecx = word44;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12E65u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12E6Cu);  // SizedStoragePool_ReturnBlock
atB12E6C:
    word284 = 0xD5E254u;  // "cVParams"
    ecx = entry - 0x34;
    enter(c, entry - 0x284, 0x41E870u, 0xB12E7Du);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x654);
    word284 = 1;
    eax = esi + 0x638;
    word288 = eax;
    edx = entry - 0x34;
    word28C = edx;
    word4 = 0x65u;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB12EA4u);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB12EABu);  // Material_RegisterFloat4ArrayParameter
    eax = word30;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12ED7;
    ecx = word34;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12ED0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12ED7u);  // SizedStoragePool_ReturnBlock
atB12ED7:
    word284 = 0xD5E2E4u;  // "cAASampleOffsets"
    ecx = entry - 0x24;
    enter(c, entry - 0x284, 0x41E870u, 0xB12EE8u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x654);
    word284 = 9;
    eax = esi + 0xF4;
    word288 = eax;
    eax = entry - 0x24;
    word28C = eax;
    word4 = 0x66u;
    enter(c, entry - 0x28C, 0xB4CBA0u, 0xB12F0Fu);  // RenderChild_GetMaterial14
    ecx = eax;
    enter(c, entry - 0x28C, 0xB18AC0u, 0xB12F16u);  // Material_RegisterFloat4ArrayParameter
    eax = word20;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = ebp;
    if (zero) goto atB12F42;
    ecx = word24;
    word284 = 1;
    ecx += 1;
    word288 = ecx;
    word28C = eax;
    enter(c, entry - 0x28C, 0x419CC0u, 0xB12F3Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28C, 0xBD1510u, 0xB12F42u);  // SizedStoragePool_ReturnBlock
atB12F42:
    ecx = memory<u32>(esi + 0x1D4);
    word284 = ecx;
    ecx = memory<u32>(esi + 0x654);
    enter(c, entry - 0x284, 0xB4E2B0u, 0xB12F54u);  // PostEffect20_AssignFrameTargetOwner
    word284 = 0x20u;
    enter(c, entry - 0x284, 0xBF681Bu, 0xB12F5Bu);  // operator_new_00bf681b
    edi = eax;
    word26C = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0x67u;
    ebx = 0x400u;
    if (zero) goto atB12FAA;
    word284 = 0xD5E1D0u;  // "cleartargets.mshd"
    ecx = entry - 0x14;
    enter(c, entry - 0x284, 0x41E870u, 0xB12F89u);  // NativeString_Assign
    word270 |= ebx;
    word284 = 0;
    word288 = 3;
    edx = entry - 0x14;
    word28C = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x68u);
    enter(c, entry - 0x28C, 0xB4E470u, 0xB12FA8u);  // PostEffect20h_Construct
    goto atB12FAC;
atB12FAA:
    eax = 0;
atB12FAC:
    { const u32 result = u32(word270 & ebx); zero = result == 0; }
    edi = word280;
    memory<u32>(esi + 0x660) = eax;
    word4 = ebp;
    ebx = word27C;
    if (zero) goto atB12FE6;
    ecx = word10;
    if (ecx == 0) goto atB12FE6;
    eax = word14;
    word27C = 1;
    eax += 1;
    word280 = eax;
    word284 = ecx;
    enter(c, entry - 0x284, 0x419CC0u, 0xB12FDFu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x284, 0xBD1510u, 0xB12FE6u);  // SizedStoragePool_ReturnBlock
atB12FE6:
    if (memory<u8>(esi + 0x1C4) == 0) goto atB13010;
    ecx = memory<u32>(esi + 0x20);
    if (ecx == 0) goto atB12FFB;
    enter(c, entry - 0x278, 0xB50010u, 0xB12FFBu);
atB12FFB:
    if (memory<u8>(esi + 0x1C4) == 0) goto atB13010;
    ecx = memory<u32>(esi + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
atB13009:
    if (zero) goto atB13010;
    enter(c, entry - 0x278, 0xB4ECC0u, 0xB13010u);
atB13010:
    ecx = wordC;
    esi = word278;
    ebp = word274;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {0xB107F0, "auto_render", "RenderResources_InitializeMembers_PartialEntry", enter_B107F0},
};
const bool installed = install(rows);
}  // namespace
}
