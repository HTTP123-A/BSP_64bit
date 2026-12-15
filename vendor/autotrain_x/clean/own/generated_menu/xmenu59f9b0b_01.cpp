// xmenu59f9b0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu59f9b0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu59f9b0b {
namespace {
// 5A2730
// to be polished: plain form, because: plain form asked for
void enter_5A2730(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC71509u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word60 = ebx;
    word64 = ebp;
    word68 = esi;
    ebx = 0;
    word6C = edi;
    ecx = 0x184u;
    ebp = 0;
    word48 = ebx;
    enter(c, entry - 0x6C, 0xB74EB0u, 0x5A275Eu);  // NativeModelPool_AllocateCanonicalSlot
    esi = eax;
    word38 = esi;
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at5A279C;
    word70 = 0xCF008Cu;  // "ACone"
    ecx = entry - 0x30;
    enter(c, entry - 0x70, 0x41E870u, 0x5A277Au);  // NativeString_Assign
    eax = entry - 0x30;
    ebx = 1;
    word70 = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    word48 = ebx;
    enter(c, entry - 0x70, 0xB75030u, 0x5A2794u);  // GeneratedModel_Construct
    esi = eax;
    word50 = eax;
    goto at5A27A2;
at5A279C:
    esi = 0;
    word50 = esi;
at5A27A2:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    word4 = edi;
    if (zero) goto at5A27CD;
    ecx = word2C;
    if (ecx == ebp) goto at5A27CD;
    eax = word30;
    word70 = 1;
    eax += 1;
    word74 = eax;
    word78 = ecx;
    enter(c, entry - 0x78, 0x419CC0u, 0x5A27C6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x78, 0xBD1510u, 0x5A27CDu);  // SizedStoragePool_ReturnBlock
at5A27CD:
    ecx = 0xBCu;
    enter(c, entry - 0x6C, 0xB73B60u, 0x5A27D7u);  // MeshObject_AllocationContextEntry
    word38 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 3;
    if (zero) goto at5A27F6;
    ecx = eax;
    enter(c, entry - 0x6C, 0xB73D70u, 0x5A27EEu);  // MeshObject_Construct
    ebx = eax;
    word54 = ebx;
    goto at5A27FC;
at5A27F6:
    word54 = ebp;
    ebx = ebp;
at5A27FC:
    fpu.push(memory<float>(0xD7A260u));
    part<float>(word70, 0) = float(fpu[0]);
    ecx = esi;
    part<float>(word74, 0) = float(fpu.pop());
    word78 = ebx;
    word7C = ebp;
    word4 = edi;
    enter(c, entry - 0x7C, 0xB75170u, 0x5A2819u);  // GeneratedModel_SetGeometry
    word70 = 1;
    word74 = 0x10u;
    ecx = entry - 0x38;
    word38 = ebp;
    word34 = ebp;
    enter(c, entry - 0x74, 0x41DD40u, 0x5A282Eu);  // NativeString_Resize
    eax = word34;
    if (eax == ebp) goto at5A284C;
    ecx = word38;
    ecx += 1;
    word70 = ecx;
    word74 = 0xCF0078u;  // "SimpleColor.mvfm"
    word78 = eax;
    enter(c, entry - 0x78, 0xBF7680u, 0x5A2849u);  // _memcpy
at5A284C:
    ecx = memory<u32>(0xF8D394u);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x38);
    eax = entry - 0x38;
    word70 = eax;
    word4 = 4;
    enter(c, entry - 0x70, edx, 0x5A2866u);
    edi = eax;
    eax = word34;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at5A288F;
    ecx = word38;
    word70 = 1;
    ecx += 1;
    word74 = ecx;
    word78 = eax;
    enter(c, entry - 0x78, 0x419CC0u, 0x5A2888u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x78, 0xBD1510u, 0x5A288Fu);  // SizedStoragePool_ReturnBlock
at5A288F:
    ecx = memory<u32>(0xF8D394u);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    word70 = edi;
    word74 = 1;
    word78 = 0x4Au;
    enter(c, entry - 0x78, edx, 0x5A28A1u);
    ebp = memory<u32>(0xCE2220u);
    esi = eax;
    eax = edi + 4;
    word70 = eax;
    enter(c, entry - 0x70, ebp, 0x5A28AFu);
    if (eax != 0) goto at5A28BB;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x6C, eax, 0x5A28BBu);
at5A28BB:
    word70 = esi;
    word74 = 0;
    ecx = ebx;
    enter(c, entry - 0x74, 0xB73BB0u, 0x5A28C5u);  // Geometry_SetVertexStream
    ecx = esi + 4;
    word70 = ecx;
    enter(c, entry - 0x70, ebp, 0x5A28CBu);
    if (eax != 0) goto at5A28D7;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, entry - 0x6C, eax, 0x5A28D7u);
at5A28D7:
    ecx = memory<u32>(0xF8D394u);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    word70 = 0x65u;
    word74 = 1;
    word78 = 0xD8u;
    enter(c, entry - 0x78, eax, 0x5A28EDu);
    ecx = word54;
    ebx = eax;
    word70 = ebx;
    enter(c, entry - 0x70, 0xB73B70u, 0x5A28F9u);  // Geometry_SetIndexStream
    ecx = ebx + 4;
    word70 = ecx;
    enter(c, entry - 0x70, ebp, 0x5A28FFu);
    if (eax != 0) goto at5A290B;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0x6C, eax, 0x5A290Bu);
at5A290B:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    word70 = 0;
    word74 = 0;
    word78 = 0;
    ecx = esi;
    enter(c, entry - 0x78, eax, 0x5A291Au);
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0xC);
    word70 = 0;
    word74 = 0;
    word78 = 0;
    ecx = ebx;
    enter(c, entry - 0x78, eax, 0x5A2929u);
    word3C = eax;
    enter(c, entry - 0x6C, 0x533FA0u, 0x5A2932u);  // DrawSection_Create
    word70 = 1;
    ebp = 0;
    word74 = 0x16u;
    ecx = entry - 0x30;
    edi = eax;
    word30 = ebp;
    word2C = ebp;
    enter(c, entry - 0x74, 0x41DD40u, 0x5A294Bu);  // NativeString_Resize
    eax = word2C;
    if (eax == ebp) goto at5A2969;
    ecx = word30;
    ecx += 1;
    word70 = ecx;
    word74 = 0xCF0060u;  // "guialphawritediff.mshd"
    word78 = eax;
    enter(c, entry - 0x78, 0xBF7680u, 0x5A2966u);  // _memcpy
at5A2969:
    ecx = entry - 0x30;
    word4 = 5;
    enter(c, entry - 0x6C, 0x535320u, 0x5A297Au);  // Material_CreateForEffectName
    ecx = word2C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word38 = eax;
    word4 = 0xFFFFFFFFu;
    if (zero) goto at5A29A5;
    eax = word30;
    word70 = 1;
    eax += 1;
    word74 = eax;
    word78 = ecx;
    enter(c, entry - 0x78, 0x419CC0u, 0x5A299Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x78, 0xBD1510u, 0x5A29A5u);  // SizedStoragePool_ReturnBlock
at5A29A5:
    x1 = {};
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    setLow(eax, 0xFFu);
    memory<u32>(edi + 8) = 4;
    memory<u32>(edi + 0xC) = ebp;
    memory<u32>(edi + 0x14) = ebp;
    memory<u32>(edi + 0x10) = 0x4Au;
    memory<u32>(edi + 0x18) = 0x48u;
    part<u8>(word5C, 2) = u8(u8(eax));
    part<u8>(word5C, 1) = u8(u8(eax));
    part<u8>(word5C, 0) = u8(u8(eax));
    part<u8>(word5C, 3) = u8(u8(eax));
    eax = memory<u32>(esi + 0x10);
    eax += memory<u32>(esi + 8);
    word1C = x0.u[0];
    memory<u32>(eax) = x1.u[0];
    memory<u32>(eax + 4) = x1.u[0];
    memory<u32>(eax + 8) = x1.u[0];
    eax = memory<u32>(esi + 0x34);
    { const u32 left = eax, right = ebp, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word18 = x0.u[0];
    word14 = x0.u[0];
    word10 = x0.u[0];
    if (less) goto at5A2A1C;
    edx = memory<u32>(esi + 8);
    ecx = word5C;
    memory<u32>(eax + edx) = ecx;
    goto at5A2A3F;
at5A2A1C:
    edx = memory<u32>(esi + 0x38);
    eax = memory<u32>(esi + 8);
    memory<u32>(eax + edx) = x0.u[0];
    ecx = memory<u32>(esi + 0x3C);
    memory<u32>(eax + ecx) = x0.u[0];
    edx = memory<u32>(esi + 0x40);
    memory<u32>(eax + edx) = x0.u[0];
    ecx = memory<u32>(esi + 0x44);
    memory<u32>(eax + ecx) = x0.u[0];
at5A2A3F:
    fpu.push(part<float>(arg2, 0));
    ecx = 1;
    fpu.push(memory<double>(0xD7A280u));
    word48 = 0x49u;
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[0] = fpu.sub(memory<double>(0xCE3830u), fpu[0]);
    part<float>(word58, 0) = float(fpu.pop());
    fpu[0] = fpu.div(fpu[0], memory<double>(0xCF0058u));
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A258u));
    part<float>(word24, 0) = float(fpu.pop());
    { const u32 bits = word24; x1 = {}; x1.u[0] = bits; }
at5A2A80:
    fpu.push(part<float>(word58, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(arg2, 0) = float(fpu.pop());
    fpu.push(part<float>(arg2, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    eax = memory<u32>(esi + 0xC);
    fpu.push(part<float>(arg1, 0));
    eax *= ecx;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word28, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word44, 0));
    eax += memory<u32>(esi + 0x10);
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word28, 0));
    eax += memory<u32>(esi + 8);
    memory<float>(eax) = float(fpu.pop());
    memory<u32>(eax + 4) = x1.u[0];
    fpu.push(part<float>(word20, 0));
    memory<float>(eax + 8) = float(fpu.pop());
    eax = memory<u32>(esi + 0x34);
    if (s32(eax) < s32(ebp)) goto at5A2AF1;
    edx = memory<u32>(esi + 0xC);
    ebp = word5C;
    edx *= ecx;
    edx += eax;
    eax = memory<u32>(esi + 8);
    memory<u32>(edx + eax) = ebp;
    ebp = 0;
    goto at5A2B1A;
at5A2AF1:
    eax = memory<u32>(esi + 0xC);
    edx = memory<u32>(esi + 0x38);
    eax *= ecx;
    eax += memory<u32>(esi + 8);
    memory<u32>(eax + edx) = x0.u[0];
    edx = memory<u32>(esi + 0x3C);
    memory<u32>(eax + edx) = x0.u[0];
    edx = memory<u32>(esi + 0x40);
    memory<u32>(eax + edx) = x0.u[0];
    edx = memory<u32>(esi + 0x44);
    memory<u32>(eax + edx) = x0.u[0];
at5A2B1A:
    fpu.push(part<float>(word40, 0));
    ecx += 1;
    { const u32 left = word48, right = 1, result = u32(left - right); word48 = result; zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], part<float>(word58, 0));
    part<float>(word58, 0) = float(fpu.pop());
    if (!zero) goto at5A2A80;
    eax = word3C;
    ecx = 0;
    eax += 4;
    goto at5A2B42;
at5A2B40:
    ebp = 0;
at5A2B42:
    edx = u16(ecx);
    memory<u16>(eax - 4) = u16(u16(ebp));
    ebp = edx + 1;
    edx += 2;
    memory<u16>(eax - 2) = u16(u16(ebp));
    memory<u16>(eax) = u16(u16(edx));
    ecx += 1;
    eax += 6;
    if (ecx < 0x48u) goto at5A2B40;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x14);
    ecx = esi;
    enter(c, entry - 0x6C, edx, 0x5A2B6Au);
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax + 0x10);
    ecx = ebx;
    enter(c, entry - 0x6C, edx, 0x5A2B73u);
    esi = word38;
    word70 = esi;
    ecx = edi;
    enter(c, entry - 0x70, 0xB864C0u, 0x5A2B7Fu);  // DrawSection_SetMaterial
    word70 = 0;
    ecx = esi;
    enter(c, entry - 0x70, 0xB179F0u, 0x5A2B88u);  // Material_GetDiffuseColor
    ecx = word1C;
    edx = word18;
    memory<u32>(eax) = ecx;
    ecx = word14;
    memory<u32>(eax + 4) = edx;
    edx = word10;
    memory<u32>(eax + 8) = ecx;
    word70 = 0;
    ecx = esi;
    memory<u32>(eax + 0xC) = edx;
    enter(c, entry - 0x70, 0xB179F0u, 0x5A2BACu);  // Material_GetDiffuseColor
    { const u32 bits = memory<u32>(0xCE3800u); x0 = {}; x0.u[0] = bits; }
    ebx = memory<u32>(0xCE2220u);
    memory<u32>(eax + 0xC) = x0.u[0];
    eax = esi + 4;
    word70 = eax;
    enter(c, entry - 0x70, ebx, 0x5A2BC5u);
    if (eax != 0) goto at5A2BD1;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, entry - 0x6C, eax, 0x5A2BD1u);
at5A2BD1:
    esi = word54;
    word70 = esi;
    ecx = edi;
    enter(c, entry - 0x70, 0xB865A0u, 0x5A2BDDu);  // DrawSection_RebuildVertexLayout
    word70 = edi;
    ecx = esi;
    enter(c, entry - 0x70, 0xB73C60u, 0x5A2BE5u);  // Geometry_AppendDrawSection
    ecx = edi + 4;
    word70 = ecx;
    enter(c, entry - 0x70, ebx, 0x5A2BEBu);
    if (eax != 0) goto at5A2BF7;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x6C, eax, 0x5A2BF7u);
at5A2BF7:
    ecx = esi + 4;
    word70 = ecx;
    enter(c, entry - 0x70, ebx, 0x5A2BFDu);
    if (eax != 0) goto at5A2C09;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, entry - 0x6C, eax, 0x5A2C09u);
at5A2C09:
    ecx = wordC;
    eax = word50;
    edi = word6C;
    esi = word68;
    ebp = word64;
    ebx = word60;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {0x5A2730, "auto_menu", "HudMap_CreateConeModel", enter_5A2730},
};
const bool installed = install(rows);
}  // namespace
}
