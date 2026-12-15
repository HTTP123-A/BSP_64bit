// xsavebd6bd0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsavebd6bd0o_calls.h"
#include "../auto/plain_support.h"

namespace game::xsavebd6bd0o {
namespace {
// BD6BD0
// to be polished: plain form, because: plain form asked for
void enter_BD6BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCC5B98u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = esi;
    { const u8 left = memory<u8>(0x109CEE4u), right = 0, result = u8(left - right); zero = result == 0; }
    word4 = 0;
    if (zero) goto atBD6C46;
    esi = (entry - 0x1C);
    eax = entry + 4;
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    word10 = (entry - 0x1C);
    memory<u32>(esi) = 0;
    memory<u32>(esi + 4) = 0;
    if (zero) goto atBD6C3F;
    ecx = arg1;
    word20 = 1;
    word24 = ecx;
    ecx = esi;
    enter(c, entry - 0x24, 0x41DD40u, 0xBD6C24u);  // NativeString_Resize
    if (arg1 == 0) goto atBD6C3F;
    eax = memory<u32>(esi);
    edx = arg2;
    word20 = eax;
    eax = memory<u32>(esi + 4);
    word24 = edx;
    word28 = eax;
    enter(c, entry - 0x28, 0xBF7680u, 0xBD6C3Cu);  // _memcpy
atBD6C3F:
    enter(c, entry - 0x1C, 0xBD6100u, 0xBD6C44u);  // ArchiveTextWriter_EmitCompactEncoded
    goto atBD6C80;
atBD6C46:
    ecx = memory<u32>(0x109CEE0u);
    if (ecx == 0) goto atBD6C70;
    eax = arg2;
    if (eax != 0) goto atBD6C5D;
    eax = 0x109CEE5u;
atBD6C5D:
    word18 = ecx;
    ecx = arg1;
    word1C = 1;
    word20 = ecx;
    word24 = eax;
    enter(c, entry - 0x24, 0xBFB08Bu, 0xBD6C6Bu);
    goto atBD6C80;
atBD6C70:
    ecx = memory<u32>(0x109CECCu);
    edx = entry + 4;
    word18 = edx;
    enter(c, entry - 0x18, 0xBD49B0u, 0xBD6C80u);  // SaveStorage_AppendArchiveBytes
atBD6C80:
    ecx = arg2;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD6CA7;
    eax = arg1;
    word18 = 1;
    eax += 1;
    word1C = eax;
    word20 = ecx;
    enter(c, entry - 0x20, 0x419CC0u, 0xBD6CA0u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x20, 0xBD1510u, 0xBD6CA7u);  // SizedStoragePool_ReturnBlock
atBD6CA7:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    esi = word14;
    c.esp = entry + 0xC; return;
}

// BD7180
// to be polished: plain form, because: plain form asked for
void enter_BD7180(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCC5CE0u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg3;
    { const u32 result = u32(eax); zero = result == 0; }
    word38 = esi;
    esi = ecx;
    if (!zero) goto atBD7222;
    eax = arg1;
    if (eax != 0) goto atBD71CE;
    eax = arg4;
    ecx = arg2;
    word3C = eax;
    word40 = ecx;
    ecx = esi;
    enter(c, entry - 0x40, 0xB66790u, 0xBD71BCu);  // LuaObject_SetCString
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD71CE:
    if (eax != 1) goto atBD71F4;
    edx = arg4;
    eax = arg2;
    word3C = edx;
    word40 = eax;
    enter(c, entry - 0x40, 0xB66740u, 0xBD71E2u);  // LuaObject_SetStringAtIndex
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD71F4:
    if (eax != 2) goto atBD7A09;
    ecx = arg4;
    edx = truncated(part<float>(arg2, 0));
    word3C = ecx;
    word40 = edx;
    ecx = esi;
    enter(c, entry - 0x40, 0xB66740u, 0xBD7210u);  // LuaObject_SetStringAtIndex
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7222:
    word3C = ebp;
    ebp = 1;
    if (eax != ebp) goto atBD72F0;
    eax = arg1;
    if (eax != 0) goto atBD729B;
    eax = arg2;
    word40 = eax;
    ecx = entry + 4;
    enter(c, entry - 0x40, 0x41E870u, 0xBD7246u);  // NativeString_Assign
    ecx = arg4;
    word40 = ecx;
    edx = entry + 4;
    word44 = edx;
    ecx = esi;
    word4 = 0;
    enter(c, entry - 0x44, 0xB67460u, 0xBD725Fu);  // LuaObject_SetNativeStringInteger
    ecx = arg2;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD7A08;
    eax = arg1;
    word40 = ebp;
    eax += ebp;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, 0x419CC0u, 0xBD7281u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, 0xBD1510u, 0xBD7288u);  // SizedStoragePool_ReturnBlock
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD729B:
    if (eax != ebp) goto atBD72C3;
    eax = arg4;
    ecx = arg2;
    word40 = eax;
    word44 = ecx;
    ecx = esi;
    enter(c, entry - 0x44, 0xB665D0u, 0xBD72B0u);  // LuaObject_SetIntegerAtIndex
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD72C3:
    if (eax != 2) goto atBD7A08;
    edx = arg4;
    eax = truncated(part<float>(arg2, 0));
    word40 = edx;
    word44 = eax;
    enter(c, entry - 0x44, 0xB665D0u, 0xBD72DDu);  // LuaObject_SetIntegerAtIndex
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD72F0:
    if (eax != 2) goto atBD73BF;
    eax = arg1;
    if (eax != 0) goto atBD7364;
    ecx = arg2;
    word40 = ecx;
    ecx = entry + 4;
    enter(c, entry - 0x40, 0x41E870u, 0xBD730Fu);  // NativeString_Assign
    fpu.push(part<float>(arg4, 0));
    word40 = ecx;
    edx = entry + 4;
    part<float>(word40, 0) = float(fpu.pop());
    word44 = edx;
    ecx = esi;
    word4 = ebp;
    enter(c, entry - 0x44, 0xB67400u, 0xBD7327u);  // LuaObject_SetNumberField
    ecx = arg2;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atBD7A08;
    eax = arg1;
    word40 = ebp;
    eax += 1;
    word44 = eax;
    word48 = ecx;
    enter(c, entry - 0x48, 0x419CC0u, 0xBD734Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x48, 0xBD1510u, 0xBD7351u);  // SizedStoragePool_ReturnBlock
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7364:
    if (eax != ebp) goto atBD738D;
    fpu.push(part<float>(arg4, 0));
    eax = arg2;
    word40 = ecx;
    part<float>(word40, 0) = float(fpu.pop());
    word44 = eax;
    enter(c, entry - 0x44, 0xB66580u, 0xBD737Au);  // LuaObject_SetNumericElement
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD738D:
    if (eax != 2) goto atBD7A08;
    fpu.push(part<float>(arg4, 0));
    word40 = ecx;
    ecx = truncated(part<float>(arg2, 0));
    part<float>(word40, 0) = float(fpu.pop());
    word44 = ecx;
    ecx = esi;
    enter(c, entry - 0x44, 0xB66580u, 0xBD73ACu);  // LuaObject_SetNumericElement
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD73BF:
    if (eax != 3) goto atBD7470;
    eax = arg1;
    if (eax != 0) goto atBD741B;
    edx = arg2;
    word40 = edx;
    ecx = entry + 4;
    enter(c, entry - 0x40, 0x41E870u, 0xBD73DEu);  // NativeString_Assign
    eax = arg4;
    word40 = eax;
    ecx = entry + 4;
    word44 = ecx;
    ecx = esi;
    word4 = 2;
    enter(c, entry - 0x44, 0xB673A0u, 0xBD73F7u);  // LuaObject_SetBoolean
    ecx = entry + 4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x3C, 0x41DD20u, 0xBD7408u);  // NativeString_DestroyStorage
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD741B:
    if (eax != ebp) goto atBD7441;
    edx = arg4;
    eax = arg2;
    word40 = edx;
    word44 = eax;
    enter(c, entry - 0x44, 0xB66530u, 0xBD742Eu);  // LuaObject_SetBooleanAtIndex
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7441:
    if (eax != 2) goto atBD7A08;
    ecx = arg4;
    edx = truncated(part<float>(arg2, 0));
    word40 = ecx;
    word44 = edx;
    ecx = esi;
    enter(c, entry - 0x44, 0xB66530u, 0xBD745Du);  // LuaObject_SetBooleanAtIndex
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7470:
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    word40 = edi;
    if (!zero) goto atBD7527;
    ecx = arg4;
    enter(c, entry - 0x40, memory<u32>(0x109CEDCu), 0xBD7484u);
    edi = eax;
    eax = arg1;
    if (eax != 0) goto atBD74D6;
    eax = arg2;
    word44 = eax;
    ecx = entry + 4;
    enter(c, entry - 0x44, 0x41E870u, 0xBD749Cu);  // NativeString_Assign
    word44 = edi;
    ecx = entry + 4;
    word48 = ecx;
    ecx = esi;
    word4 = 3;
    enter(c, entry - 0x48, 0xB67460u, 0xBD74B1u);  // LuaObject_SetNativeStringInteger
    ecx = entry + 4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x40, 0x41DD20u, 0xBD74C2u);  // NativeString_DestroyStorage
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD74D6:
    if (eax != ebp) goto atBD74FB;
    edx = arg2;
    word44 = edi;
    word48 = edx;
    ecx = esi;
    enter(c, entry - 0x48, 0xB665D0u, 0xBD74E7u);  // LuaObject_SetIntegerAtIndex
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD74FB:
    if (eax != 2) goto atBD7A07;
    eax = truncated(part<float>(arg2, 0));
    word44 = edi;
    word48 = eax;
    ecx = esi;
    enter(c, entry - 0x48, 0xB665D0u, 0xBD7513u);  // LuaObject_SetIntegerAtIndex
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7527:
    if (eax != 5) goto atBD7648;
    ecx = entry - 0x34;
    enter(c, entry - 0x40, 0xB65F50u, 0xBD7539u);  // LuaObject_Construct
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 4;
    if (!zero) goto atBD758A;
    edi = arg2;
    word44 = edi;
    ecx = entry + 4;
    enter(c, entry - 0x44, 0x41E870u, 0xBD7557u);  // NativeString_Assign
    ecx = entry + 4;
    word44 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x44, 0xB67580u, 0xBD7568u);  // LuaObject_SetNewTable
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x40, 0x41DD20u, 0xBD7576u);  // NativeString_DestroyStorage
    word44 = edi;
    edx = entry - 0x20;
    word48 = edx;
    ecx = esi;
    enter(c, entry - 0x48, 0xB67800u, 0xBD7583u);  // LuaObject_GetByName
    part<u8>(word4, 0) = u8(6);
    goto atBD75D3;
atBD758A:
    if (eax != ebp) goto atBD75AE;
    edi = arg2;
    word44 = edi;
    ecx = esi;
    enter(c, entry - 0x44, 0xB66670u, 0xBD759Au);  // LuaObject_SetNewTableAtIndex
    word44 = edi;
    eax = entry - 0x20;
    word48 = eax;
    ecx = esi;
    enter(c, entry - 0x48, 0xB67720u, 0xBD75A7u);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(7);
    goto atBD75D3;
atBD75AE:
    if (eax != 2) goto atBD75EB;
    edi = truncated(part<float>(arg2, 0));
    word44 = edi;
    ecx = esi;
    enter(c, entry - 0x44, 0xB66670u, 0xBD75C1u);  // LuaObject_SetNewTableAtIndex
    word44 = edi;
    ecx = entry - 0x20;
    word48 = ecx;
    ecx = esi;
    enter(c, entry - 0x48, 0xB67720u, 0xBD75CEu);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(8);
atBD75D3:
    word44 = eax;
    ecx = entry - 0x34;
    enter(c, entry - 0x44, 0xB67690u, 0xBD75DDu);  // LuaObject_Assign
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x40, 0xB67700u, 0xBD75EBu);  // LuaObject_Destruct
atBD75EB:
    esi = arg4;
    fpu.push(memory<float>(esi));
    word44 = ecx;
    part<float>(word44, 0) = float(fpu.pop());
    word48 = ebp;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, 0xB66580u, 0xBD75FFu);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 4));
    word44 = ecx;
    part<float>(word44, 0) = float(fpu.pop());
    word48 = 2;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, 0xB66580u, 0xBD7611u);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 8));
    word44 = ecx;
    part<float>(word44, 0) = float(fpu.pop());
    word48 = 3;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, 0xB66580u, 0xBD7623u);  // LuaObject_SetNumericElement
    ecx = entry - 0x34;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x40, 0xB67700u, 0xBD7634u);  // LuaObject_Destruct
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD7648:
    { const u32 left = eax, right = 6, result = u32(left - right); zero = result == 0; }
    word44 = ebx;
    if (!zero) goto atBD772E;
    ecx = entry - 0x34;
    enter(c, entry - 0x44, 0xB65F50u, 0xBD765Bu);  // LuaObject_Construct
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = 9;
    word4 = ebx;
    if (!zero) goto atBD76AC;
    edi = arg2;
    word48 = edi;
    ecx = entry + 4;
    enter(c, entry - 0x48, 0x41E870u, 0xBD767Au);  // NativeString_Assign
    edx = entry + 4;
    word48 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x48, 0xB67580u, 0xBD768Bu);  // LuaObject_SetNewTable
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x44, 0x41DD20u, 0xBD7698u);  // NativeString_DestroyStorage
    word48 = edi;
    eax = entry - 0x20;
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67800u, 0xBD76A5u);  // LuaObject_GetByName
    part<u8>(word4, 0) = u8(0xBu);
    goto atBD76F5;
atBD76AC:
    if (eax != ebp) goto atBD76D0;
    edi = arg2;
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, 0xB66670u, 0xBD76BCu);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    ecx = entry - 0x20;
    word4C = ecx;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67720u, 0xBD76C9u);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0xCu);
    goto atBD76F5;
atBD76D0:
    if (eax != 2) goto atBD770C;
    edi = truncated(part<float>(arg2, 0));
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, 0xB66670u, 0xBD76E3u);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    edx = entry - 0x20;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67720u, 0xBD76F0u);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0xDu);
atBD76F5:
    word48 = eax;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, 0xB67690u, 0xBD76FFu);  // LuaObject_Assign
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x44, 0xB67700u, 0xBD770Cu);  // LuaObject_Destruct
atBD770C:
    esi = arg4;
    fpu.push(memory<float>(esi));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = ebp;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, 0xB66580u, 0xBD7720u);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 4));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = 2;
    goto atBD795C;
atBD772E:
    if (eax != 7) goto atBD7858;
    ecx = entry - 0x34;
    enter(c, entry - 0x44, 0xB65F50u, 0xBD7740u);  // LuaObject_Construct
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xEu;
    if (!zero) goto atBD7791;
    edi = arg2;
    word48 = edi;
    ecx = entry + 4;
    enter(c, entry - 0x48, 0x41E870u, 0xBD775Eu);  // NativeString_Assign
    eax = entry + 4;
    word48 = eax;
    ecx = esi;
    part<u8>(word4, 0) = u8(0xFu);
    enter(c, entry - 0x48, 0xB67580u, 0xBD776Fu);  // LuaObject_SetNewTable
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x44, 0x41DD20u, 0xBD777Du);  // NativeString_DestroyStorage
    word48 = edi;
    ecx = entry - 0x20;
    word4C = ecx;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67800u, 0xBD778Au);  // LuaObject_GetByName
    part<u8>(word4, 0) = u8(0x10u);
    goto atBD77DA;
atBD7791:
    if (eax != ebp) goto atBD77B5;
    edi = arg2;
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, 0xB66670u, 0xBD77A1u);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    edx = entry - 0x20;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67720u, 0xBD77AEu);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x11u);
    goto atBD77DA;
atBD77B5:
    if (eax != 2) goto atBD77F2;
    edi = truncated(part<float>(arg2, 0));
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, 0xB66670u, 0xBD77C8u);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    eax = entry - 0x20;
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67720u, 0xBD77D5u);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x12u);
atBD77DA:
    word48 = eax;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, 0xB67690u, 0xBD77E4u);  // LuaObject_Assign
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x44, 0xB67700u, 0xBD77F2u);  // LuaObject_Destruct
atBD77F2:
    esi = arg4;
    ebx = 4;
    goto atBD7800;
atBD7800:
    word48 = ebp;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, 0xB66670u, 0xBD780Au);  // LuaObject_SetNewTableAtIndex
    word48 = ebp;
    ecx = entry - 0x20;
    word4C = ecx;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, 0xB67720u, 0xBD7819u);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x13u);
    eax = 0;
atBD7820:
    fpu.push(memory<float>(esi));
    word48 = ecx;
    edi = eax + 1;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = edi;
    ecx = entry - 0x20;
    enter(c, entry - 0x4C, 0xB66580u, 0xBD7833u);  // LuaObject_SetNumericElement
    eax = edi;
    esi += 4;
    if (s32(eax) < 4) goto atBD7820;
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x44, 0xB67700u, 0xBD784Bu);  // LuaObject_Destruct
    ebp += 1;
    ebx -= 1;
    if (ebx != 0) goto atBD7800;
    goto atBD7965;
atBD7858:
    if (eax != 8) goto atBD798B;
    ecx = entry - 0x34;
    enter(c, entry - 0x44, 0xB65F50u, 0xBD786Au);  // LuaObject_Construct
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = 0x14u;
    word4 = ebx;
    if (!zero) goto atBD78BB;
    edi = arg2;
    word48 = edi;
    ecx = entry + 4;
    enter(c, entry - 0x48, 0x41E870u, 0xBD7889u);  // NativeString_Assign
    edx = entry + 4;
    word48 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(0x15u);
    enter(c, entry - 0x48, 0xB67580u, 0xBD789Au);  // LuaObject_SetNewTable
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x44, 0x41DD20u, 0xBD78A7u);  // NativeString_DestroyStorage
    word48 = edi;
    eax = entry - 0x20;
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67800u, 0xBD78B4u);  // LuaObject_GetByName
    part<u8>(word4, 0) = u8(0x16u);
    goto atBD7904;
atBD78BB:
    if (eax != ebp) goto atBD78DF;
    edi = arg2;
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, 0xB66670u, 0xBD78CBu);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    ecx = entry - 0x20;
    word4C = ecx;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67720u, 0xBD78D8u);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x17u);
    goto atBD7904;
atBD78DF:
    if (eax != 2) goto atBD791B;
    edi = truncated(part<float>(arg2, 0));
    word48 = edi;
    ecx = esi;
    enter(c, entry - 0x48, 0xB66670u, 0xBD78F2u);  // LuaObject_SetNewTableAtIndex
    word48 = edi;
    edx = entry - 0x20;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67720u, 0xBD78FFu);  // LuaObject_GetByIndex
    part<u8>(word4, 0) = u8(0x18u);
atBD7904:
    word48 = eax;
    ecx = entry - 0x34;
    enter(c, entry - 0x48, 0xB67690u, 0xBD790Eu);  // LuaObject_Assign
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x44, 0xB67700u, 0xBD791Bu);  // LuaObject_Destruct
atBD791B:
    esi = arg4;
    fpu.push(memory<float>(esi));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = ebp;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, 0xB66580u, 0xBD792Fu);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 4));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = 2;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, 0xB66580u, 0xBD7941u);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 8));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = 3;
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, 0xB66580u, 0xBD7953u);  // LuaObject_SetNumericElement
    fpu.push(memory<float>(esi + 0xC));
    word48 = ecx;
    part<float>(word48, 0) = float(fpu.pop());
    word4C = 4;
atBD795C:
    ecx = entry - 0x34;
    enter(c, entry - 0x4C, 0xB66580u, 0xBD7965u);  // LuaObject_SetNumericElement
atBD7965:
    ecx = entry - 0x34;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x44, 0xB67700u, 0xBD7976u);  // LuaObject_Destruct
    ebx = word44;
    edi = word40;
    ebp = word3C;
    esi = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
atBD798B:
    if (eax != 0xAu) goto atBD7A06;
    { const u32 bits = arg4; x0 = {}; x0.u[0] = bits; }
    arg3 = x0.u[0];
    eax = arg3;
    word48 = eax;
    ecx = entry + 0xC;
    enter(c, entry - 0x48, 0x4260B0u, 0xBD79AAu);  // NativeString_FromInt
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0x19u;
    if (!zero) goto atBD79CD;
    edx = arg2;
    ecx = entry + 0xC;
    word48 = ecx;
    word4C = edx;
    ecx = esi;
    enter(c, entry - 0x4C, 0xB67630u, 0xBD79CBu);  // LuaObject_SetString
    goto atBD79F5;
atBD79CD:
    if (eax != ebp) goto atBD79DD;
    ecx = arg2;
    eax = entry + 0xC;
    word48 = eax;
    word4C = ecx;
    goto atBD79EE;
atBD79DD:
    if (eax != 2) goto atBD79F5;
    eax = truncated(part<float>(arg2, 0));
    edx = entry + 0xC;
    word48 = edx;
    word4C = eax;
atBD79EE:
    ecx = esi;
    enter(c, entry - 0x4C, 0xB672F0u, 0xBD79F5u);  // LuaObject_SetLStringAtIndex
atBD79F5:
    ecx = entry + 0xC;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x44, 0x41DD20u, 0xBD7A06u);  // NativeString_DestroyStorage
atBD7A06:
    ebx = word44;
atBD7A07:
    edi = word40;
atBD7A08:
    ebp = word3C;
atBD7A09:
    ecx = wordC;
    esi = word38;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {0xBD6BD0, "auto_save", "ArchiveTextWriter_EmitString", enter_BD6BD0},
    {0xBD7180, "auto_save", "LuaObject_SetTypedValue", enter_BD7180},
};
const bool installed = install(rows);
}  // namespace
}
