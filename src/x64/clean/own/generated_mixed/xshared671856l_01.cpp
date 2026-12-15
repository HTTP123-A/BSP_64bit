// xshared671856l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared671856l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared671856l {
namespace {
// 671856
// to be polished: plain form, because: plain form asked for
void enter_671856(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    goto at671856;
at671516:
    if (eax == memory<u32>(esp + 0x70)) goto at6718BF;
    ebp = memory<u32>(eax + 8);
    ecx = esp + 0x28;
    enter(c, esp, 0x4E79F0u, 0x67152Cu);
    memory<u32>(esp + 0x2C) = eax;
    memory<u32>(esp + 0x30) = ebx;
    ecx = memory<u32>(0xE188A8u);
    edx = memory<u32>(ecx + 0x18EC);
    edx = memory<u32>(ecx + edx * 4 + 0x18CC);
    { const u32 left = memory<u32>(edx + 0x28), right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xFC) = u8(0xBu);
    edx = esp + 0x28;
    if (!zero) goto at6715B9;
    edi = ebp + 0x328;
    if (edx == edi) goto at671635;
    ebx = memory<u32>(edi + 4);
    ecx = memory<u32>(ebx);
    memory<u32>(esp + 0xA4) = ecx;
    ecx = memory<u32>(eax);
    memory<u32>(eax) = eax;
    eax = memory<u32>(esp + 0x2C);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = ecx, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x30) = 0;
    if (zero) goto at6715AB;
    ecx = ecx;
at671590:
    edx = memory<u32>(ecx);
    push(c, ecx);
    memory<u32>(esp + 0x18) = edx;
    enter(c, esp, 0xBF65ACu, 0x67159Cu);  // _free
    ecx = memory<u32>(esp + 0x18);
    eax = memory<u32>(esp + 0x30);
    esp += 4;
    if (ecx != eax) goto at671590;
at6715AB:
    edx = memory<u32>(esp + 0x14);
    push(c, edx);
    edx = memory<u32>(esp + 0xA8);
    goto at671617;
at6715B9:
    edi = ebp + 0x31C;
    if (edx == edi) goto at671635;
    ebx = memory<u32>(edi + 4);
    ecx = memory<u32>(ebx);
    memory<u32>(esp + 0xAC) = ecx;
    ecx = memory<u32>(eax);
    memory<u32>(eax) = eax;
    eax = memory<u32>(esp + 0x2C);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = ecx, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x30) = 0;
    if (zero) goto at67160B;
    ebx = ebx;
at6715F0:
    edx = memory<u32>(ecx);
    push(c, ecx);
    memory<u32>(esp + 0x18) = edx;
    enter(c, esp, 0xBF65ACu, 0x6715FCu);  // _free
    ecx = memory<u32>(esp + 0x18);
    eax = memory<u32>(esp + 0x30);
    esp += 4;
    if (ecx != eax) goto at6715F0;
at67160B:
    edx = memory<u32>(esp + 0x14);
    push(c, edx);
    edx = memory<u32>(esp + 0xB0);
at671617:
    eax = memory<u32>(eax);
    push(c, ebx);
    push(c, edi);
    push(c, edx);
    push(c, edi);
    push(c, eax);
    ecx = esp + 0x40;
    push(c, ecx);
    enter(c, esp, 0x664AF0u, 0x671628u);
    if (memory<u32>(esp + 0x30) != 0) goto at67165B;
    ecx = memory<u32>(0xE188A8u);
at671635:
    { const u8 left = memory<u8>(esi + 0x204), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(ecx + 0x18EC);
    ecx = memory<u32>(ecx + eax * 4 + 0x18CC);
    if (!zero) goto at671890;
    memory<u8>(esi + 0x204) = u8(1);
    goto at671890;
at67165B:
    if (memory<u32>(ebp + 0x3C) == 0) goto at671890;
    ecx = memory<u32>(ebp + 0x3C);
    memory<u8>(esp + 0x22) = u8(0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, 0x671676u);
    if (u8(eax) == 0) goto at6716F6;
    push(c, 0xCF0B74u);  // "InferiorFailure"
    ecx = esp + 0x54;
    enter(c, esp, 0x41E870u, 0x671688u);  // NativeString_Assign
    ecx = memory<u32>(ebp + 0x3C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x198);
    eax = esp + 0x22;
    push(c, eax);
    push(c, 0);
    eax = esp + 0x58;
    push(c, eax);
    memory<u8>(esp + 0x108) = u8(0xCu);
    enter(c, esp, edx, 0x6716A9u);
    eax = memory<u32>(esp + 0x54);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xFC) = u8(0xBu);
    if (zero) goto at6716D0;
    ecx = memory<u32>(esp + 0x50);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x6716C9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6716D0u);  // SizedStoragePool_ReturnBlock
at6716D0:
    { const u8 left = memory<u8>(esp + 0x22), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esp + 0x26) = u8(1);
    if (zero) goto at671890;
    ecx = memory<u32>(ebp + 0x3C);
    memory<u8>(esp + 0x24) = u8(1);
    enter(c, esp, 0x923BE0u, 0x6716EDu);  // UnitInstance_GetHealth
    memory<float>(esp + 0x68) = float(fpu.pop());
    goto at671890;
at6716F6:
    ecx = memory<u32>(ebp + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, 0x671702u);
    if (u8(eax) == 0) goto at671782;
    push(c, 0xCF0B74u);  // "InferiorFailure"
    ecx = esp + 0x5C;
    enter(c, esp, 0x41E870u, 0x671714u);  // NativeString_Assign
    ecx = memory<u32>(ebp + 0x3C);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x198);
    edx = esp + 0x22;
    push(c, edx);
    push(c, 0);
    edx = esp + 0x60;
    push(c, edx);
    memory<u8>(esp + 0x108) = u8(0xDu);
    enter(c, esp, eax, 0x671735u);
    eax = memory<u32>(esp + 0x5C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xFC) = u8(0xBu);
    if (zero) goto at67175C;
    ecx = memory<u32>(esp + 0x58);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x671755u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x67175Cu);  // SizedStoragePool_ReturnBlock
at67175C:
    { const u8 left = memory<u8>(esp + 0x22), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esp + 0x23) = u8(1);
    if (zero) goto at671890;
    ecx = memory<u32>(ebp + 0x3C);
    memory<u8>(esp + 0x25) = u8(1);
    enter(c, esp, 0x923BE0u, 0x671779u);  // UnitInstance_GetHealth
    memory<float>(esp + 0x60) = float(fpu.pop());
    goto at671890;
at671782:
    ecx = memory<u32>(ebp + 0x3C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x67178Eu);
    if (u8(eax) == 0) goto at671890;
    edx = memory<u32>(0xE188A8u);
    eax = memory<u32>(ebp + 0x3C);
    edi = memory<u32>(edx + 0x18EC);
    ecx = memory<u32>(eax + 0x54);
    edx = memory<u32>(edx + edi * 4 + 0x18CC);
    if (ecx != memory<u32>(edx + 0x28)) goto at67188B;
    eax = memory<u32>(eax + 0x538);
    ecx = memory<u32>(esi + 0x430);
    edi = esi + 0x42C;
    eax += 0x70u;
    push(c, eax);
    edx = esp + 0x88;
    memory<u32>(esp + 0x84) = ecx;
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x614060u, 0x6717E4u);  // STL_IntMap_Find
    ebx = eax;
    eax = memory<u32>(ebx);
    if (eax == 0) goto at6717F0;
    if (eax == edi) goto at6717F5;
at6717F0:
    enter(c, esp, 0xBF6713u, 0x6717F5u);  // LIBCRT_unmatched_00bf6713
at6717F5:
    eax = memory<u32>(esp + 0x80);
    if (memory<u32>(ebx + 4) != eax) goto at671871;
    x0 = {};
    ecx = memory<u32>(ebp + 0x3C);
    memory<u32>(esp + 0x90) = x0.u[0];
    memory<u32>(esp + 0x94) = x0.u[0];
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x98) = x0.u[0];
    memory<u32>(esp + 0x9C) = x0.u[0];
    eax = memory<u32>(ecx + 0x538);
    eax = memory<u32>(eax + 0xD4);
    ecx = memory<u32>(esi + 0x1CC);
    edx = esp + 0x90;
    push(c, edx);
    push(c, eax);
    enter(c, esp, 0xAB64C0u, 0x671853u);  // GuiIcon_AddState
    ecx = memory<u32>(ebp + 0x3C);
at671856:
    ebx = eax;
    eax = memory<u32>(ecx + 0x538);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x6171B0u, 0x671869u);  // STL_Map_Subscript_006171B0
    memory<u32>(eax) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    goto at67188B;
at671871:
    edx = memory<u32>(ebp + 0x3C);
    eax = memory<u32>(edx + 0x538);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x6171B0u, 0x671885u);  // STL_Map_Subscript_006171B0
    eax = memory<u32>(eax);
    memory<u32>(esp + 0x1C) = eax;
at67188B:
    memory<u8>(esp + 0x27) = u8(1);
at671890:
    ecx = esp + 0x28;
    memory<u8>(esp + 0xFC) = u8(0xAu);
    enter(c, esp, 0x4E8150u, 0x6718A1u);
    edi = memory<u32>(esp + 0x38);
    if (edi != memory<u32>(esp + 0x70)) goto at6718B0;
    enter(c, esp, 0xBF6713u, 0x6718B0u);  // LIBCRT_unmatched_00bf6713
at6718B0:
    ecx = memory<u32>(edi);
    memory<u32>(esp + 0x38) = ecx;
    eax = ecx;
    ebx = 0;
    goto at671516;
at6718BF:
    ecx = memory<u32>(esi + 0x12C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x6718CDu);
    ecx = memory<u32>(esi + 0x130);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x6718DBu);
    ecx = memory<u32>(esi + 0x134);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, 0x6718E9u);
    if (memory<u8>(esp + 0x23) == 0) goto at6719E4;
    if (memory<u8>(esp + 0x26) == 0) goto at671A45;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 3);
    enter(c, esp, eax, 0x671918u);
    if (memory<u8>(esp + 0x24) == 0) goto at671982;
    ecx = memory<u32>(esi + 0x134);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x67192Eu);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x134);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(0xCF6B0Cu));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xABE6E0u, 0x67196Bu);  // GuiWidget_SetQuadFloats
    ecx = memory<u32>(esi + 0x134);
    fpu.push(memory<float>(0xCE7804u));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, 0x671982u);
at671982:
    if (memory<u8>(esp + 0x25) == 0) goto at671AFB;
    ecx = memory<u32>(esi + 0x130);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x67199Cu);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x130);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(0xCF6B08u));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A280u));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xABE6E0u, 0x6719D9u);  // GuiWidget_SetQuadFloats
    ecx = memory<u32>(esi + 0x130);
    goto at671AEA;
at6719E4:
    if (memory<u8>(esp + 0x26) == 0) goto at671A45;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, eax, 0x671A03u);
    if (memory<u8>(esp + 0x24) == 0) goto at671AFB;
    ecx = memory<u32>(esi + 0x12C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x671A1Du);
    fpu.push(1.0);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x78));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    goto at671AD6;
at671A45:
    if (memory<u8>(esp + 0x27) == 0) goto at671A7D;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    edx = memory<u32>(ecx);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    if (zero) goto at671A71;
    push(c, eax);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, 0x671A6Cu);
    goto at671AFB;
at671A71:
    eax = memory<u32>(edx + 0x88);
    push(c, 1);
    enter(c, esp, eax, 0x671A7Bu);
    goto at671AFB;
at671A7D:
    if (memory<u8>(esp + 0x23) == 0) goto at671AFB;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 2);
    enter(c, esp, eax, 0x671A9Du);
    if (memory<u8>(esp + 0x25) == 0) goto at671AFB;
    ecx = memory<u32>(esi + 0x12C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x671AB3u);
    fpu.push(1.0);
    esp -= 0x10u;
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 8) = float(fpu[0]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
at671AD6:
    ecx = memory<u32>(esi + 0x12C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xABE6E0u, 0x671AE4u);  // GuiWidget_SetQuadFloats
    ecx = memory<u32>(esi + 0x12C);
at671AEA:
    edx = memory<u32>(ecx);
    fpu.push(memory<float>(0xCE7804u));
    eax = memory<u32>(edx + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, 0x671AFBu);
at671AFB:
    ecx = esp + 0x6C;
    memory<u32>(esp + 0xFC) = 0xFFFFFFFFu;
    enter(c, esp, 0x5A0B80u, 0x671B0Fu);
    if (memory<u32>(esi + 0x34C) == 0) goto at671D23;
    eax = memory<u32>(esi + 0x33C);
    edi = memory<u32>(eax);
    ebp = esi + 0x338;
    ebx = ebx;
at671B30:
    { const u32 left = ebp, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(ebp + 4);
    if (zero) goto at671B3C;
    enter(c, esp, 0xBF6713u, 0x671B3Cu);  // LIBCRT_unmatched_00bf6713
at671B3C:
    if (edi == ebx) goto at671B9B;
    if (edi != memory<u32>(ebp + 4)) goto at671B4A;
    enter(c, esp, 0xBF6713u, 0x671B4Au);  // LIBCRT_unmatched_00bf6713
at671B4A:
    ecx = memory<u32>(edi + 8);
    edx = edi + 0xC;
    memory<u32>(esp + 0x3C) = ecx;
    push(c, edx);
    ecx = esp + 0x44;
    enter(c, esp, 0x5AAAF0u, 0x671B5Eu);
    ecx = memory<u32>(edi + 0x18);
    memory<u32>(esp + 0x4C) = ecx;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    memory<u32>(esp + 0x100) = 0xEu;
    enter(c, esp, edx, 0x671B79u);
    ecx = esp + 0x40;
    memory<u32>(esp + 0xFC) = 0xFFFFFFFFu;
    enter(c, esp, 0x5A0B80u, 0x671B8Du);
    if (edi != memory<u32>(ebp + 4)) goto at671B97;
    enter(c, esp, 0xBF6713u, 0x671B97u);  // LIBCRT_unmatched_00bf6713
at671B97:
    edi = memory<u32>(edi);
    goto at671B30;
at671B9B:
    eax = memory<u32>(esi + 0x348);
    edi = memory<u32>(eax);
    ebp = esi + 0x344;
    esp = esp;
at671BB0:
    { const u32 left = ebp, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(ebp + 4);
    if (zero) goto at671BBC;
    enter(c, esp, 0xBF6713u, 0x671BBCu);  // LIBCRT_unmatched_00bf6713
at671BBC:
    if (edi == ebx) goto at671C75;
    if (edi != memory<u32>(ebp + 4)) goto at671BCE;
    enter(c, esp, 0xBF6713u, 0x671BCEu);  // LIBCRT_unmatched_00bf6713
at671BCE:
    eax = memory<u32>(edi + 8);
    ecx = edi + 0xC;
    push(c, ecx);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x40) = eax;
    enter(c, esp, 0x5AAAF0u, 0x671BE2u);
    ecx = memory<u32>(edi + 0x18);
    memory<u32>(esp + 0x4C) = ecx;
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 1);
    memory<u32>(esp + 0x108) = 0xFu;
    enter(c, esp, eax, 0x671C08u);
    ebx |= 0xFFFFFFFFu;
    ecx = esp + 0x40;
    memory<u32>(esp + 0xFC) = ebx;
    enter(c, esp, 0x5A0B80u, 0x671C1Bu);
    if (edi != memory<u32>(ebp + 4)) goto at671C25;
    enter(c, esp, 0xBF6713u, 0x671C25u);  // LIBCRT_unmatched_00bf6713
at671C25:
    ecx = memory<u32>(edi + 8);
    edx = edi + 0xC;
    memory<u32>(esp + 0x3C) = ecx;
    push(c, edx);
    ecx = esp + 0x44;
    enter(c, esp, 0x5AAAF0u, 0x671C39u);
    ecx = memory<u32>(edi + 0x18);
    memory<u32>(esp + 0x4C) = ecx;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    memory<u32>(esp + 0x100) = 0x10u;
    enter(c, esp, edx, 0x671C54u);
    ecx = esp + 0x40;
    memory<u32>(esp + 0xFC) = ebx;
    enter(c, esp, 0x5A0B80u, 0x671C64u);
    if (edi != memory<u32>(ebp + 4)) goto at671C6E;
    enter(c, esp, 0xBF6713u, 0x671C6Eu);  // LIBCRT_unmatched_00bf6713
at671C6E:
    edi = memory<u32>(edi);
    goto at671BB0;
at671C75:
    if (memory<u32>(esi + 0x350) != 0) goto at671C83;
    enter(c, esp, 0xBF6713u, 0x671C83u);  // LIBCRT_unmatched_00bf6713
at671C83:
    eax = memory<u32>(esi + 0x350);
    ecx = memory<u32>(esi + 0x354);
    if (ecx != memory<u32>(eax + 4)) goto at671C99;
    enter(c, esp, 0xBF6713u, 0x671C99u);  // LIBCRT_unmatched_00bf6713
at671C99:
    edi = memory<u32>(esi + 0x354);
    edx = memory<u32>(edi + 8);
    edi += 8;
    eax = edi + 4;
    push(c, eax);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x40) = edx;
    enter(c, esp, 0x5AAAF0u, 0x671CB6u);
    edi = memory<u32>(edi + 0x10);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, 0x5A0B80u, 0x671CC6u);
    fpu.push(1.0);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    ecx = edi;
    enter(c, esp, eax, 0x671CDCu);
    ecx = esp + 0x84;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0xAA6750u, 0x671CEBu);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(esp + 0x84); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x28) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x88); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x28;
    memory<u32>(esp + 0x2C) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x2D0); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, 0xAA8240u, 0x671D23u);  // GuiWidget_SetResolvedPosition
at671D23:
    eax = memory<u32>(esi + 0x30C);
    esi = memory<u32>(esi + eax * 4 + 0xCC);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x671D3Bu);
    ecx = memory<u32>(esp + 0xF4);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 6E776F
// to be polished: plain form, because: plain form asked for
void enter_6E776F(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    memory<float>(eax + 0xA4) = float(fpu.pop());
    push(c, esi);
    fpu.push(memory<float>(ecx + 0x1D4));
    memory<float>(eax + 0xA8) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x1D8));
    memory<float>(eax + 0xAC) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x178));
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x17C));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x180));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xA4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 4));
    memory<float>(eax + 0xA4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xA8));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 8));
    memory<float>(eax + 0xA8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xAC));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xC));
    memory<float>(eax + 0xAC) = float(fpu.pop());
    esi = memory<u32>(eax + 0x48);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(eax + 0xC8) = u8(0);
    memory<u8>(eax + 0x10C) = u8(0);
    if (zero) goto at6E780E;
    ecx = ecx;
at6E7800:
    ecx = esi;
    enter(c, esp, 0x42ED50u, 0x6E7807u);  // SceneNode_InvalidateSubtreePose
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at6E7800;
at6E780E:
    esi = pop(c);
    esp += 0xCu;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {0x671856, "auto_mixed", "sub_671856", enter_671856},
    {0x6E776F, "auto_mixed", "sub_6E776F", enter_6E776F},
};
const bool installed = install(rows);
}  // namespace
}
