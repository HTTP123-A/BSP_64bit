// xmenu675c40f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu675c40f_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu675c40f {
namespace {
// 675C40
// to be polished: plain form, because: plain form asked for
void enter_675C40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC7CDFDu);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x1C8u;
    push(c, ebx);
    ebx = 0;
    memory<u32>(esp + 0xC) = ebx;
    push(c, esi);
    memory<u32>(esp + 0x30) = ebx;
    x1 = {};
    esi = ecx;
    { const u32 bits = memory<u32>(esi + 0xC); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    push(c, edi);
    memory<u32>(esp + 0x14) = x0.u[0];
    if (!parity) goto at675CA6;
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 8));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esi + 0xC) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at675CA6;
    memory<u32>(esi + 0xC) = x1.u[0];
at675CA6:
    eax = memory<u32>(0xE198C4u);
    eax = memory<u32>(eax + 0xC4);
    ecx = memory<u32>(eax + 0x64);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x675CBDu);
    esp -= 8;
    { const u8 left = memory<u8>(0xF88A30u), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    ecx = esp;
    memory<u32>(esp + 0x34) = esp;
    if (!zero) goto at675CE6;
    push(c, 0xCF6CB8u);  // "ingame.sm_annoying_message_pc"
    enter(c, esp, 0x41E870u, 0x675CD8u);  // NativeString_Assign
    ecx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(ecx + 0xC4);
    goto at675CFC;
at675CE6:
    push(c, 0xCF6C98u);  // "ingame.sm_annoying_message_xbox"
    enter(c, esp, 0x41E870u, 0x675CF0u);  // NativeString_Assign
    edx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(edx + 0xC4);
at675CFC:
    enter(c, esp, 0x682BD0u, 0x675D01u);  // HudWarningScreen_SetWarning2Text
    eax = memory<u32>(0xE188A8u);
    if (memory<u8>(eax + 0x61F) != u8(ebx)) goto at67AF15;
    if (memory<u8>(eax + 0x620) != u8(ebx)) goto at67AF15;
    if (memory<u32>(esi + 0x5C) != 2) goto at675D97;
    if (memory<u32>(esi + 0x34C) == ebx) goto at675D97;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x675D39u);
    push(c, eax);
    ecx = esp + 0x130;
    enter(c, esp, 0x668540u, 0x675D46u);  // IntListIntRecord_Assign_00668540
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    ebx = 1;
    memory<u32>(esp + 0x1DC) = 0;
    memory<u32>(esp + 0x14) = ebx;
    if (zero) goto at675D97;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x675D66u);
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x668540u, 0x675D70u);  // IntListIntRecord_Assign_00668540
    ecx = memory<u32>(0xE188A8u);
    eax = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x18EC);
    eax = memory<u32>(eax + 0x54);
    ecx = memory<u32>(ecx + edx * 4 + 0x18CC);
    { const u32 left = eax, right = memory<u32>(ecx + 0x28), result = u32(left - right); zero = result == 0; }
    ebx = 3;
    memory<u8>(esp + 0x13) = u8(1);
    if (!zero) goto at675D9C;
at675D97:
    memory<u8>(esp + 0x13) = u8(0);
at675D9C:
    if ((u8(ebx) & 2) == 0) goto at675DAD;
    ecx = esp + 0x50;
    ebx &= 0xFFFFFFFDu;
    enter(c, esp, 0x5A0B80u, 0x675DADu);
at675DAD:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    if (zero) goto at675DCC;
    ecx = esp + 0x130;
    ebx &= 0xFFFFFFFEu;
    enter(c, esp, 0x5A0B80u, 0x675DCCu);
at675DCC:
    if (memory<u8>(esp + 0x13) == 0) goto at675E0B;
    ecx = esi;
    enter(c, esp, 0x66FB00u, 0x675DDAu);  // HudSupportManagerScreen_RefreshSiteIcons
    edi = 0;
    ecx = esi;
    memory<u32>(esi + 0x3A4) = edi;
    memory<u32>(esi + 0x2A0) = edi;
    memory<u32>(esi + 0x308) = edi;
    memory<u32>(esi + 0x30C) = edi;
    memory<u32>(esi + 0x5C) = 1;
    enter(c, esp, 0x65A2B0u, 0x675E02u);  // HudSupportManager_SyncCursorIterators
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x675E09u);  // HudSupportManager_ClearLoadoutIcons
    goto at675E0D;
at675E0B:
    edi = 0;
at675E0D:
    if (memory<u32>(esi + 0x5C) != 2) goto at676071;
    if (memory<u32>(esi + 0x34C) == edi) goto at676071;
    ecx = esi + 0x350;
    enter(c, esp, 0x658B50u, 0x675E2Eu);
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x668540u, 0x675E38u);  // IntListIntRecord_Assign_00668540
    eax += 4;
    push(c, eax);
    ecx = esp + 0x64;
    memory<u32>(esp + 0x1E0) = 1;
    enter(c, esp, 0x5AAAF0u, 0x675E50u);
    ecx = esp + 0x50;
    memory<u8>(esp + 0x1DC) = u8(3);
    enter(c, esp, 0x5A0B80u, 0x675E61u);
    { const u32 left = memory<u32>(esp + 0x68), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(0);
    memory<u8>(esp + 0x3B) = u8(0);
    if (zero) goto at67605B;
    eax = memory<u32>(esp + 0x64);
    ecx = memory<u32>(eax);
at675E7B:
    edx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x30) = ecx;
    if (zero) goto at675F6F;
    eax = ecx;
    edi = memory<u32>(eax + 8);
    if (memory<u32>(edi + 0x3C) == 0) goto at675F59;
    ecx = memory<u32>(edi + 0x3C);
    memory<u8>(esp + 0x3A) = u8(0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, 0x675EABu);
    if (u8(eax) == 0) goto at675EFD;
    push(c, 0xCF0B74u);  // "InferiorFailure"
    ecx = esp + 0x18;
    enter(c, esp, 0x41E870u, 0x675EBDu);  // NativeString_Assign
    ecx = memory<u32>(edi + 0x3C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x198);
    eax = esp + 0x3A;
    push(c, eax);
    push(c, 0);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u8>(esp + 0x1E8) = u8(4);
    enter(c, esp, edx, 0x675EDEu);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x1DC) = u8(3);
    enter(c, esp, 0x41DD20u, 0x675EEFu);  // NativeString_DestroyStorage
    if (memory<u8>(esp + 0x3A) == 0) goto at675F59;
    memory<u8>(esp + 0x3B) = u8(1);
    goto at675F59;
at675EFD:
    ecx = memory<u32>(edi + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, 0x675F09u);
    if (u8(eax) == 0) goto at675F59;
    push(c, 0xCF0B74u);  // "InferiorFailure"
    ecx = esp + 0x40;
    enter(c, esp, 0x41E870u, 0x675F1Bu);  // NativeString_Assign
    ecx = memory<u32>(edi + 0x3C);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x198);
    edx = esp + 0x3A;
    push(c, edx);
    push(c, 0);
    edx = esp + 0x44;
    push(c, edx);
    memory<u8>(esp + 0x1E8) = u8(5);
    enter(c, esp, eax, 0x675F3Cu);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x1DC) = u8(3);
    enter(c, esp, 0x41DD20u, 0x675F4Du);  // NativeString_DestroyStorage
    if (memory<u8>(esp + 0x3A) == 0) goto at675F59;
    memory<u8>(esp + 0x13) = u8(1);
at675F59:
    edi = memory<u32>(esp + 0x30);
    if (edi != memory<u32>(esp + 0x64)) goto at675F68;
    enter(c, esp, 0xBF6713u, 0x675F68u);  // LIBCRT_unmatched_00bf6713
at675F68:
    ecx = memory<u32>(edi);
    goto at675E7B;
at675F6F:
    if (memory<u8>(esp + 0x13) != 0) goto at675F81;
    if (memory<u8>(esp + 0x3B) == 0) goto at67605B;
at675F81:
    eax = memory<u32>(esi + 0x380);
    edi = memory<u32>(eax);
    esp = esp;
at675F90:
    edx = memory<u32>(esi + 0x380);
    eax = esi + 0x37C;
    { const u32 left = eax, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = edx;
    if (zero) goto at675FA9;
    enter(c, esp, 0xBF6713u, 0x675FA9u);  // LIBCRT_unmatched_00bf6713
at675FA9:
    if (edi == memory<u32>(esp + 0x20)) goto at67605B;
    if (memory<u8>(esp + 0x3B) == 0) goto at675FD7;
    if (edi != memory<u32>(esi + 0x380)) goto at675FC7;
    enter(c, esp, 0xBF6713u, 0x675FC7u);  // LIBCRT_unmatched_00bf6713
at675FC7:
    ecx = memory<u32>(edi + 8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    push(c, 6);
    enter(c, esp, edx, 0x675FD3u);
    if (u8(eax) != 0) goto at67600C;
at675FD7:
    if (memory<u8>(esp + 0x13) == 0) goto at675FFB;
    if (edi != memory<u32>(esi + 0x380)) goto at675FEB;
    enter(c, esp, 0xBF6713u, 0x675FEBu);  // LIBCRT_unmatched_00bf6713
at675FEB:
    ecx = memory<u32>(edi + 8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    push(c, 0xFu);
    enter(c, esp, edx, 0x675FF7u);
    if (u8(eax) != 0) goto at67600C;
at675FFB:
    if (edi != memory<u32>(esi + 0x380)) goto at676008;
    enter(c, esp, 0xBF6713u, 0x676008u);  // LIBCRT_unmatched_00bf6713
at676008:
    edi = memory<u32>(edi);
    goto at675F90;
at67600C:
    ecx = esi;
    enter(c, esp, 0x66FB00u, 0x676013u);  // HudSupportManagerScreen_RefreshSiteIcons
    edi = 0;
    ecx = esi;
    memory<u32>(esi + 0x3A4) = edi;
    memory<u32>(esi + 0x2A0) = edi;
    memory<u32>(esi + 0x308) = edi;
    memory<u32>(esi + 0x30C) = edi;
    memory<u32>(esi + 0x5C) = 1;
    enter(c, esp, 0x65A2B0u, 0x67603Bu);  // HudSupportManager_SyncCursorIterators
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x676042u);  // HudSupportManager_ClearLoadoutIcons
    ecx = esi;
    enter(c, esp, 0x66A130u, 0x676049u);  // HudSupportManagerScreen_BuildEntries
    memory<u32>(esi + 0x310) = edi;
    memory<u32>(esi + 0x324) = edi;
    memory<u32>(esi + 0x314) = edi;
at67605B:
    ecx = esp + 0x60;
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    enter(c, esp, 0x5A0B80u, 0x67606Fu);
    edi = 0;
at676071:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x668D40u, 0x67607Fu);  // HudSupportManager_StepCatalogRingScroll
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x661B50u, 0x67608Du);  // HudSupportManager_StepSlotRingScroll
    { const u32 bits = memory<u32>(esi + 0x2E0); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    memory<u32>(esp + 0x14) = x0.u[0];
    if (!parity) goto at6760D3;
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebp + 8));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esi + 0x2E0) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at6760CC;
    memory<u32>(esi + 0x2E0) = x1.u[0];
at6760CC:
    ecx = esi;
    enter(c, esp, 0x6619E0u, 0x6760D3u);  // HudSupportManagerScreen_LayoutScrollRows
at6760D3:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x65BD90u, 0x6760E1u);  // HudSupportManagerScreen_UpdateNameLabelFade
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x6760ECu);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at6760F8;
    ecx = esi;
    enter(c, esp, 0x66A8A0u, 0x6760F8u);  // HudSupportManager_RebuildLists
at6760F8:
    if (memory<u8>(esi + 0x2DC) != 0) goto at676124;
    if (memory<u8>(esi + 0x2C1) != 0) goto at676124;
    if (s32(memory<u32>(esi + 0x298)) <= 4) goto at676124;
    if (memory<u32>(esi + 0x34C) == edi) goto at676124;
    ecx = esi;
    enter(c, esp, 0x652AA0u, 0x676122u);  // HudSupportManager_ShowArrowsF8
    goto at676140;
at676124:
    ecx = memory<u32>(esi + 0xF8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x676132u);
    ecx = memory<u32>(esi + 0xFC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x676140u);
at676140:
    if (memory<u32>(esi + 0x5C) != 1) goto at676192;
    eax = memory<u32>(esi + 0x34C);
    if (eax != edi) goto at676156;
    eax = memory<u32>(esi + 0x1F4);
at676156:
    if (memory<u8>(esi + 0x2DD) != 0) goto at676176;
    if (memory<u8>(esi + 0x2C0) != 0) goto at676176;
    if (s32(eax) <= 4) goto at676176;
    ecx = esi;
    enter(c, esp, 0x652B00u, 0x676174u);  // HudSupportManager_ShowArrows100
    goto at676192;
at676176:
    ecx = memory<u32>(esi + 0x100);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x676184u);
    ecx = memory<u32>(esi + 0x104);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x676192u);
at676192:
    if (memory<u32>(esi + 0x5C) != 2) goto at6761E4;
    eax = memory<u32>(esi + 0x2EC);
    if (eax != edi) goto at6761A8;
    eax = memory<u32>(esi + 0x384);
at6761A8:
    if (memory<u8>(esi + 0x2DD) != 0) goto at6761C8;
    if (memory<u8>(esi + 0x2C0) != 0) goto at6761C8;
    if (s32(eax) <= 4) goto at6761C8;
    ecx = esi;
    enter(c, esp, 0x652B00u, 0x6761C6u);  // HudSupportManager_ShowArrows100
    goto at6761E4;
at6761C8:
    ecx = memory<u32>(esi + 0x100);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x6761D6u);
    ecx = memory<u32>(esi + 0x104);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x6761E4u);
at6761E4:
    if (memory<u32>(esi + 0x2C8) == edi) goto at676226;
    if (memory<u8>(esi + 0x2C1) != 0) goto at676203;
    ecx = esi;
    enter(c, esp, 0x661240u, 0x6761FCu);  // HudSupportManagerScreen_BeginScrollBack
    memory<u32>(esi + 0x2C8) += 0xFFFFFFFFu;
at676203:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esi + 0x154) = u8(0);
    enter(c, esp, 0x661B50u, 0x676218u);  // HudSupportManager_StepSlotRingScroll
    ecx = memory<u32>(esi + 0xDC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x676226u);
at676226:
    ecx = esi;
    enter(c, esp, 0x6605C0u, 0x67622Du);  // HudSupportManager_PruneLargeSlots
    ecx = esi;
    enter(c, esp, 0x65BF00u, 0x676234u);  // HudSupportManagerScreen_UpdateMapIcons
    if (memory<u8>(esi + 0x2B0) == 0) goto at676254;
    if (memory<u8>(esi + 0x2C0) != 0) goto at676254;
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x65FBF0u, 0x676254u);  // HudSupportManagerScreen_UpdateSlotHighlights
at676254:
    eax = 0;
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = eax;
    memory<u32>(esp + 0x38) = eax;
    enter(c, esp, 0x41DD40u, 0x67626Bu);  // NativeString_Resize
    edi = memory<u32>(esp + 0x30);
    if (edi == 0) goto at676289;
    eax = memory<u32>(esp + 0x2C);
    eax += 1;
    push(c, eax);
    push(c, 0xCF6B8Cu);  // "SM1STUSE"
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x676286u);  // _memcpy
    esp += 0xCu;
at676289:
    memory<u32>(esp + 0x1DC) = 6;
    enter(c, esp, 0x4E1CA0u, 0x676299u);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x6762A5u);  // AwardTracker_CopyActiveHintName
    if (memory<u32>(eax) != 0) goto at6762B4;
    eax = memory<u32>(esp + 0x2C);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at6762CF;
at6762B4:
    if (memory<u32>(esp + 0x2C) != 0) goto at6762C2;
    eax = 1;
    goto at6762CF;
at6762C2:
    edx = memory<u32>(eax + 4);
    push(c, edi);
    push(c, edx);
    enter(c, esp, 0xBF7FBFu, 0x6762CCu);  // __stricmp
    esp += 8;
at6762CF:
    ecx = memory<u32>(esp + 0x40);
    memory<u8>(esp + 0x13) = u8((eax != 0) ? 1 : 0);
    if (ecx == 0) goto at6762F5;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6762EEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6762F5u);  // SizedStoragePool_ReturnBlock
at6762F5:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    if (zero) goto at67631B;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x676314u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x67631Bu);  // SizedStoragePool_ReturnBlock
at67631B:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(esi + 0x5C);
    if (eax != 1) goto at676595;
    push(c, 0xCF6C84u);  // "SMPERMANENTSPLEVEL"
    ecx = esp + 0x30;
    enter(c, esp, 0x41E870u, 0x676340u);  // NativeString_Assign
    ebx |= 4;
    memory<u32>(esp + 0x1DC) = 7;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676357u);  // AwardTracker_GetSingleton
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676363u);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x2C;
    ebx |= 8;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 8;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, 0x449AF0u, 0x676381u);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at6763AD;
    enter(c, esp, 0x4E1CA0u, 0x67638Au);  // AwardTracker_GetSingleton
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676396u);  // AwardTracker_CopyActiveHintName
    ebx |= 0x10u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 9;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at6763E8;
at6763AD:
    enter(c, esp, 0x4E1CA0u, 0x6763B2u);  // AwardTracker_GetSingleton
    edx = esp + 0x3C;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x6763BEu);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x20u;
    memory<u32>(esp + 0x1DC) = 0xAu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x6763D7u);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0x690B00u, 0x6763DFu);  // AwardTracker_IsActiveHintBlocking
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (zero) goto at6763ED;
at6763E8:
    memory<u8>(esp + 0x13) = u8(0);
at6763ED:
    { const u8 result = u8(u8(ebx) & 0x20u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 9;
    if (zero) goto at676423;
    ecx = memory<u32>(esp + 0x40);
    ebx &= 0xFFFFFFDFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x14) = ebx;
    if (zero) goto at676423;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x67641Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x676423u);  // SizedStoragePool_ReturnBlock
at676423:
    { const u8 result = u8(u8(ebx) & 0x10u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 8;
    if (zero) goto at676459;
    ecx = memory<u32>(esp + 0x48);
    ebx &= 0xFFFFFFEFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x14) = ebx;
    if (zero) goto at676459;
    eax = memory<u32>(esp + 0x44);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x676452u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x676459u);  // SizedStoragePool_ReturnBlock
at676459:
    { const u8 result = u8(u8(ebx) & 8); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 7;
    if (zero) goto at67648F;
    ecx = memory<u32>(esp + 0x20);
    ebx &= 0xFFFFFFF7u;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x14) = ebx;
    if (zero) goto at67648F;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x676488u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x67648Fu);  // SizedStoragePool_ReturnBlock
at67648F:
    edi |= 0xFFFFFFFFu;
    { const u8 result = u8(u8(ebx) & 4); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at6764C0;
    ecx = memory<u32>(esp + 0x30);
    ebx &= 0xFFFFFFFBu;
    if (ecx == 0) goto at6764C0;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x6764B9u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x6764C0u);  // SizedStoragePool_ReturnBlock
at6764C0:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x2C;
    if (!zero) goto at67653E;
    push(c, 0xCF6C84u);  // "SMPERMANENTSPLEVEL"
    enter(c, esp, 0x41E870u, 0x6764F1u);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x30;
    push(c, edx);
    memory<u32>(esp + 0x1E4) = 0xBu;
    enter(c, esp, 0x4E1CA0u, 0x676508u);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, 0x690FD0u, 0x67650Fu);  // AwardTracker_TriggerHint
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at6770D8;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x676532u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x676539u);  // SizedStoragePool_ReturnBlock
    goto at6770D8;
at67653E:
    push(c, 0xCF6C6Cu);  // "SMPERMANENTSPLEVELSPECT"
    enter(c, esp, 0x41E870u, 0x676548u);  // NativeString_Assign
    push(c, 0);
    eax = esp + 0x30;
    push(c, eax);
    memory<u32>(esp + 0x1E4) = 0xCu;
    enter(c, esp, 0x4E1CA0u, 0x67655Fu);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, 0x690FD0u, 0x676566u);  // AwardTracker_TriggerHint
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at6770D8;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x676589u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x676590u);  // SizedStoragePool_ReturnBlock
    goto at6770D8;
at676595:
    if (eax != 0) goto at676943;
    { const u8 left = memory<u8>(esi + 0x70), right = u8(eax), result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at67678B;
    push(c, 0xCF6C54u);  // "SMPERMANENTUNITLEVEL"
    enter(c, esp, 0x41E870u, 0x6765B4u);  // NativeString_Assign
    ebx |= 0x40u;
    memory<u32>(esp + 0x1DC) = 0xDu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x6765CBu);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x6765D7u);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x80u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0xEu;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, 0x449AF0u, 0x6765F8u);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676627;
    enter(c, esp, 0x4E1CA0u, 0x676601u);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x67660Du);  // AwardTracker_CopyActiveHintName
    ebx |= 0x100u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFu;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676665;
at676627:
    enter(c, esp, 0x4E1CA0u, 0x67662Cu);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676638u);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x200u;
    memory<u32>(esp + 0x1DC) = 0x10u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676654u);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0x690B00u, 0x67665Cu);  // AwardTracker_IsActiveHintBlocking
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (zero) goto at67666A;
at676665:
    memory<u8>(esp + 0x13) = u8(0);
at67666A:
    { const u32 result = u32(ebx & 0x200u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFu;
    if (zero) goto at676690;
    ebx &= 0xFFFFFDFFu;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676690u);  // NativeString_DestroyStorage
at676690:
    { const u32 result = u32(ebx & 0x100u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xEu;
    if (zero) goto at6766B6;
    ebx &= 0xFFFFFEFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x6766B6u);  // NativeString_DestroyStorage
at6766B6:
    { const u8 result = u8(u8(ebx)); negative = s8(result) < 0; }
    memory<u32>(esp + 0x1DC) = 0xDu;
    if (!negative) goto at6766D8;
    ebx &= 0xFFFFFF7Fu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x6766D8u);  // NativeString_DestroyStorage
at6766D8:
    { const u8 result = u8(u8(ebx) & 0x40u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    if (zero) goto at6766F4;
    ecx = esp + 0x1C;
    ebx &= 0xFFFFFFBFu;
    enter(c, esp, 0x41DD20u, 0x6766F4u);  // NativeString_DestroyStorage
at6766F4:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676753;
    push(c, 0xCF6C54u);  // "SMPERMANENTUNITLEVEL"
    enter(c, esp, 0x41E870u, 0x676725u);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x1E4) = 0x11u;
    enter(c, esp, 0x4E1CA0u, 0x67673Cu);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, 0x690FD0u, 0x676743u);  // AwardTracker_TriggerHint
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    goto at6770CF;
at676753:
    push(c, 0xCF6C38u);  // "SMPERMANENTUNITLEVELSPECT"
    enter(c, esp, 0x41E870u, 0x67675Du);  // NativeString_Assign
    push(c, 0);
    eax = esp + 0x20;
    push(c, eax);
    memory<u32>(esp + 0x1E4) = 0x12u;
    enter(c, esp, 0x4E1CA0u, 0x676774u);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, 0x690FD0u, 0x67677Bu);  // AwardTracker_TriggerHint
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    goto at6770CF;
at67678B:
    push(c, 0xCF6C1Cu);  // "SMPERMANENTUNITLEVELPLANE"
    enter(c, esp, 0x41E870u, 0x676795u);  // NativeString_Assign
    ebx |= 0x400u;
    memory<u32>(esp + 0x1DC) = 0x13u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x6767AFu);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x6767BBu);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x800u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x14u;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, 0x449AF0u, 0x6767DCu);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at67680B;
    enter(c, esp, 0x4E1CA0u, 0x6767E5u);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x6767F1u);  // AwardTracker_CopyActiveHintName
    ebx |= 0x1000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x15u;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676849;
at67680B:
    enter(c, esp, 0x4E1CA0u, 0x676810u);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x67681Cu);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x2000u;
    memory<u32>(esp + 0x1DC) = 0x16u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676838u);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0x690B00u, 0x676840u);  // AwardTracker_IsActiveHintBlocking
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (zero) goto at67684E;
at676849:
    memory<u8>(esp + 0x13) = u8(0);
at67684E:
    { const u32 result = u32(ebx & 0x2000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x15u;
    if (zero) goto at676874;
    ebx &= 0xFFFFDFFFu;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676874u);  // NativeString_DestroyStorage
at676874:
    { const u32 result = u32(ebx & 0x1000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x14u;
    if (zero) goto at67689A;
    ebx &= 0xFFFFEFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x67689Au);  // NativeString_DestroyStorage
at67689A:
    { const u32 result = u32(ebx & 0x800u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x13u;
    if (zero) goto at6768C0;
    ebx &= 0xFFFFF7FFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x6768C0u);  // NativeString_DestroyStorage
at6768C0:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x400u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at6768E1;
    ecx = esp + 0x1C;
    ebx &= 0xFFFFFBFFu;
    enter(c, esp, 0x41DD20u, 0x6768E1u);  // NativeString_DestroyStorage
at6768E1:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676929;
    push(c, 0xCF6C1Cu);  // "SMPERMANENTUNITLEVELPLANE"
    enter(c, esp, 0x41E870u, 0x676912u);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x17u;
    push(c, edx);
    goto at6770BC;
at676929:
    push(c, 0xCF6BFCu);  // "SMPERMANENTUNITLEVELPLANESPECT"
    enter(c, esp, 0x41E870u, 0x676933u);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x18u;
    goto at6770B5;
at676943:
    if (eax != 2) goto at6770D8;
    if (memory<u32>(esi + 0x34C) != 0) goto at676D17;
    if (memory<u32>(esi + 0x1F4) == 0) goto at676980;
    ecx = esi + 0x300;
    enter(c, esp, 0x658A60u, 0x67696Du);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, 0x676978u);
    if (u8(eax) != 0) goto at676D17;
at676980:
    ecx = memory<u32>(esi + 0x2A0);
    if (ecx == 0) goto at676B5B;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x676997u);
    if (u8(eax) == 0) goto at676B5B;
    push(c, 0xCF6BECu);  // "SMPERMANENTSHIP"
    ecx = esp + 0x20;
    enter(c, esp, 0x41E870u, 0x6769ADu);  // NativeString_Assign
    ebx |= 0x400000u;
    memory<u32>(esp + 0x1DC) = 0x25u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x6769C7u);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x6769D3u);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x800000u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x26u;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, 0x449AF0u, 0x6769F4u);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676A23;
    enter(c, esp, 0x4E1CA0u, 0x6769FDu);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676A09u);  // AwardTracker_CopyActiveHintName
    ebx |= 0x1000000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x27u;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676A61;
at676A23:
    enter(c, esp, 0x4E1CA0u, 0x676A28u);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676A34u);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x2000000u;
    memory<u32>(esp + 0x1DC) = 0x28u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676A50u);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0x690B00u, 0x676A58u);  // AwardTracker_IsActiveHintBlocking
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (zero) goto at676A66;
at676A61:
    memory<u8>(esp + 0x13) = u8(0);
at676A66:
    { const u32 result = u32(ebx & 0x2000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x27u;
    if (zero) goto at676A8C;
    ebx &= 0xFDFFFFFFu;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676A8Cu);  // NativeString_DestroyStorage
at676A8C:
    { const u32 result = u32(ebx & 0x1000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x26u;
    if (zero) goto at676AB2;
    ebx &= 0xFEFFFFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676AB2u);  // NativeString_DestroyStorage
at676AB2:
    { const u32 result = u32(ebx & 0x800000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x25u;
    if (zero) goto at676AD8;
    ebx &= 0xFF7FFFFFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676AD8u);  // NativeString_DestroyStorage
at676AD8:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x400000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at676AF9;
    ecx = esp + 0x1C;
    ebx &= 0xFFBFFFFFu;
    enter(c, esp, 0x41DD20u, 0x676AF9u);  // NativeString_DestroyStorage
at676AF9:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676B41;
    push(c, 0xCF6BECu);  // "SMPERMANENTSHIP"
    enter(c, esp, 0x41E870u, 0x676B2Au);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x29u;
    push(c, edx);
    goto at6770BC;
at676B41:
    push(c, 0xCF6BD4u);  // "SMPERMANENTSHIPSPECT"
    enter(c, esp, 0x41E870u, 0x676B4Bu);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x2Au;
    goto at6770B5;
at676B5B:
    push(c, 0xCF6BC0u);  // "SMPERMANENTPLANE"
    ecx = esp + 0x20;
    enter(c, esp, 0x41E870u, 0x676B69u);  // NativeString_Assign
    ebx |= 0x4000000u;
    memory<u32>(esp + 0x1DC) = 0x2Bu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676B83u);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676B8Fu);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x8000000u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x2Cu;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, 0x449AF0u, 0x676BB0u);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676BDF;
    enter(c, esp, 0x4E1CA0u, 0x676BB9u);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676BC5u);  // AwardTracker_CopyActiveHintName
    ebx |= 0x10000000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x2Du;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676C1D;
at676BDF:
    enter(c, esp, 0x4E1CA0u, 0x676BE4u);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676BF0u);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x20000000u;
    memory<u32>(esp + 0x1DC) = 0x2Eu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676C0Cu);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0x690B00u, 0x676C14u);  // AwardTracker_IsActiveHintBlocking
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (zero) goto at676C22;
at676C1D:
    memory<u8>(esp + 0x13) = u8(0);
at676C22:
    { const u32 result = u32(ebx & 0x20000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x2Du;
    if (zero) goto at676C48;
    ebx &= 0xDFFFFFFFu;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676C48u);  // NativeString_DestroyStorage
at676C48:
    { const u32 result = u32(ebx & 0x10000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x2Cu;
    if (zero) goto at676C6E;
    ebx &= 0xEFFFFFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676C6Eu);  // NativeString_DestroyStorage
at676C6E:
    { const u32 result = u32(ebx & 0x8000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x2Bu;
    if (zero) goto at676C94;
    ebx &= 0xF7FFFFFFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676C94u);  // NativeString_DestroyStorage
at676C94:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x4000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at676CB5;
    ecx = esp + 0x1C;
    ebx &= 0xFBFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x676CB5u);  // NativeString_DestroyStorage
at676CB5:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676CFD;
    push(c, 0xCF6BC0u);  // "SMPERMANENTPLANE"
    enter(c, esp, 0x41E870u, 0x676CE6u);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x2Fu;
    push(c, edx);
    goto at6770BC;
at676CFD:
    push(c, 0xCF6BA8u);  // "SMPERMANENTPLANESPECT"
    enter(c, esp, 0x41E870u, 0x676D07u);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x30u;
    goto at6770B5;
at676D17:
    ecx = memory<u32>(esi + 0x3A4);
    if (ecx == 0) goto at676F05;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x676D2Eu);
    if (u8(eax) != 0) goto at676D49;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 6);
    enter(c, esp, eax, 0x676D41u);
    if (u8(eax) == 0) goto at676F05;
at676D49:
    push(c, 0xCF6BECu);  // "SMPERMANENTSHIP"
    ecx = esp + 0x20;
    enter(c, esp, 0x41E870u, 0x676D57u);  // NativeString_Assign
    ebx |= 0x4000u;
    memory<u32>(esp + 0x1DC) = 0x19u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676D71u);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676D7Du);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x8000u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x1Au;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, 0x449AF0u, 0x676D9Eu);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676DCD;
    enter(c, esp, 0x4E1CA0u, 0x676DA7u);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676DB3u);  // AwardTracker_CopyActiveHintName
    ebx |= 0x10000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x1Bu;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676E0B;
at676DCD:
    enter(c, esp, 0x4E1CA0u, 0x676DD2u);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676DDEu);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x20000u;
    memory<u32>(esp + 0x1DC) = 0x1Cu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676DFAu);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0x690B00u, 0x676E02u);  // AwardTracker_IsActiveHintBlocking
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (zero) goto at676E10;
at676E0B:
    memory<u8>(esp + 0x13) = u8(0);
at676E10:
    { const u32 result = u32(ebx & 0x20000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x1Bu;
    if (zero) goto at676E36;
    ebx &= 0xFFFDFFFFu;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676E36u);  // NativeString_DestroyStorage
at676E36:
    { const u32 result = u32(ebx & 0x10000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x1Au;
    if (zero) goto at676E5C;
    ebx &= 0xFFFEFFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676E5Cu);  // NativeString_DestroyStorage
at676E5C:
    { const u32 result = u32(ebx & 0x8000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x19u;
    if (zero) goto at676E82;
    ebx &= 0xFFFF7FFFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676E82u);  // NativeString_DestroyStorage
at676E82:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x4000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at676EA3;
    ecx = esp + 0x1C;
    ebx &= 0xFFFFBFFFu;
    enter(c, esp, 0x41DD20u, 0x676EA3u);  // NativeString_DestroyStorage
at676EA3:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676EEB;
    push(c, 0xCF6BECu);  // "SMPERMANENTSHIP"
    enter(c, esp, 0x41E870u, 0x676ED4u);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x1Du;
    push(c, edx);
    goto at6770BC;
at676EEB:
    push(c, 0xCF6BD4u);  // "SMPERMANENTSHIPSPECT"
    enter(c, esp, 0x41E870u, 0x676EF5u);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x1Eu;
    goto at6770B5;
at676F05:
    push(c, 0xCF6BC0u);  // "SMPERMANENTPLANE"
    ecx = esp + 0x20;
    enter(c, esp, 0x41E870u, 0x676F13u);  // NativeString_Assign
    ebx |= 0x40000u;
    memory<u32>(esp + 0x1DC) = 0x1Fu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676F2Du);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676F39u);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x80000u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x20u;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, 0x449AF0u, 0x676F5Au);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676F89;
    enter(c, esp, 0x4E1CA0u, 0x676F63u);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676F6Fu);  // AwardTracker_CopyActiveHintName
    ebx |= 0x100000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x21u;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676FC7;
at676F89:
    enter(c, esp, 0x4E1CA0u, 0x676F8Eu);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x676F9Au);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x200000u;
    memory<u32>(esp + 0x1DC) = 0x22u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x4E1CA0u, 0x676FB6u);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, 0x690B00u, 0x676FBEu);  // AwardTracker_IsActiveHintBlocking
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (zero) goto at676FCC;
at676FC7:
    memory<u8>(esp + 0x13) = u8(0);
at676FCC:
    { const u32 result = u32(ebx & 0x200000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x21u;
    if (zero) goto at676FF2;
    ebx &= 0xFFDFFFFFu;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x676FF2u);  // NativeString_DestroyStorage
at676FF2:
    { const u32 result = u32(ebx & 0x100000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x20u;
    if (zero) goto at677018;
    ebx &= 0xFFEFFFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x677018u);  // NativeString_DestroyStorage
at677018:
    { const u32 result = u32(ebx & 0x80000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x1Fu;
    if (zero) goto at67703E;
    ebx &= 0xFFF7FFFFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x41DD20u, 0x67703Eu);  // NativeString_DestroyStorage
at67703E:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x40000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at67705F;
    ecx = esp + 0x1C;
    ebx &= 0xFFFBFFFFu;
    enter(c, esp, 0x41DD20u, 0x67705Fu);  // NativeString_DestroyStorage
at67705F:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at6770A0;
    push(c, 0xCF6BC0u);  // "SMPERMANENTPLANE"
    enter(c, esp, 0x41E870u, 0x67708Cu);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x23u;
    push(c, edx);
    goto at6770BC;
at6770A0:
    push(c, 0xCF6BA8u);  // "SMPERMANENTPLANESPECT"
    enter(c, esp, 0x41E870u, 0x6770AAu);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x24u;
at6770B5:
    push(c, 0);
    eax = esp + 0x20;
    push(c, eax);
at6770BC:
    enter(c, esp, 0x4E1CA0u, 0x6770C1u);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, 0x690FD0u, 0x6770C8u);  // AwardTracker_TriggerHint
    memory<u32>(esp + 0x1DC) = edi;
at6770CF:
    ecx = esp + 0x1C;
    enter(c, esp, 0x41DD20u, 0x6770D8u);  // NativeString_DestroyStorage
at6770D8:
    if (memory<u32>(esi + 0x5C) != 2) goto at6773D0;
    if (memory<u32>(esi + 0x34C) == 0) goto at6773D0;
    eax = memory<u32>(esi + 0x360);
    edi = memory<u32>(eax);
    if (edi != eax) goto at677100;
    enter(c, esp, 0xBF6713u, 0x677100u);  // LIBCRT_unmatched_00bf6713
at677100:
    { const u32 left = memory<u32>(esi + 0x350), right = 0, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(edi + 8);
    edx = memory<u16>(ecx + 0x174);
    edi = esi + 0x350;
    memory<u32>(esp + 0x14) = edx;
    if (!zero) goto at677122;
    enter(c, esp, 0xBF6713u, 0x677122u);  // LIBCRT_unmatched_00bf6713
at677122:
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    if (ecx != memory<u32>(eax + 4)) goto at677131;
    enter(c, esp, 0xBF6713u, 0x677131u);  // LIBCRT_unmatched_00bf6713
at677131:
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(eax + 0x10);
    ecx = memory<u32>(ecx);
    eax += 8;
    { const u32 left = ecx, right = memory<u32>(eax + 8), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = ecx;
    if (!zero) goto at67714E;
    enter(c, esp, 0xBF6713u, 0x67714Au);  // LIBCRT_unmatched_00bf6713
    ecx = memory<u32>(esp + 0x20);
at67714E:
    edx = memory<u32>(ecx + 8);
    eax = memory<u16>(edx + 0x174);
    if (memory<u16>(esp + 0x14) == u16(eax)) goto at6773D0;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x67716Au);
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x668540u, 0x677174u);  // IntListIntRecord_Assign_00668540
    eax = memory<u32>(eax);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x14) = eax;
    enter(c, esp, 0x5A0B80u, 0x677183u);
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x67718Au);
    if (memory<u32>(esp + 0x14) == 0) goto at6771D6;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x668540u, 0x67719Bu);  // IntListIntRecord_Assign_00668540
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    push(c, 1);
    memory<u32>(esp + 0x1E0) = 0x31u;
    enter(c, esp, eax, 0x6771B1u);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x6771BDu);  // GuiText_SetLocalisedCString
    ecx = esp + 0x50;
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    enter(c, esp, 0x5A0B80u, 0x6771D1u);
    goto at677386;
at6771D6:
    eax += 4;
    push(c, eax);
    ecx = esp + 0x74;
    enter(c, esp, 0x5AAAF0u, 0x6771E3u);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 0x40000000u;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x32u;
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x67720Eu);
    edx = memory<u32>(eax);
    if (memory<u32>(edx + 0x3C) == 0) goto at67726C;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x67721Du);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x64;
    enter(c, esp, 0x5AAAF0u, 0x67722Au);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 0x80000000u;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x33u;
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x677255u);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, 0x677263u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (!zero) goto at677271;
at67726C:
    memory<u8>(esp + 0x13) = u8(0);
at677271:
    if (s32(ebx) >= 0) goto at677284;
    ecx = esp + 0x60;
    ebx &= 0x7FFFFFFFu;
    enter(c, esp, 0x5A0B80u, 0x677284u);
at677284:
    { const u32 result = u32(ebx & 0x40000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    if (zero) goto at6772A0;
    ecx = esp + 0x70;
    enter(c, esp, 0x5A0B80u, 0x6772A0u);
at6772A0:
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x6772A7u);
    eax += 4;
    ecx = esp + 0x60;
    push(c, eax);
    enter(c, esp, 0x5AAAF0u, 0x6772B4u);
    if (memory<u8>(esp + 0x13) == 0) goto at6772E3;
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x34u;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x6772DCu);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    goto at677349;
at6772E3:
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x6772F9u);
    eax = memory<u32>(eax);
    { const u32 left = memory<u32>(eax + 0x15C), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = esp + 0x60;
    setLow(ebx, (!carry && !zero) ? 1 : 0);
    enter(c, esp, 0x5A0B80u, 0x67730Eu);
    if (u8(ebx) == 0) goto at677374;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x677319u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x64;
    enter(c, esp, 0x5AAAF0u, 0x677326u);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x35u;
    memory<u32>(esp + 0x20) = edx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x677347u);
    ecx = memory<u32>(eax);
at677349:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, 0x677352u);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x67735Eu);  // GuiText_SetLocalisedCString
    ecx = esp + 0x60;
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    enter(c, esp, 0x5A0B80u, 0x677372u);
    goto at677386;
at677374:
    ecx = memory<u32>(esi + 0x170);
    push(c, 1);
    push(c, 0xCF6B24u);  // "globals.unitclass_spawnpoint"
    enter(c, esp, 0xABBE50u, 0x677386u);  // GuiText_SetLocalisedCString
at677386:
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x67738Du);  // HudSupportManager_LayoutNameLabel
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x677394u);  // HudSupportManager_ClearLoadoutIcons
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    eax = esi + 0x344;
    memory<u32>(esi + 0x5C) = 1;
    memory<u8>(esi + 0x288) = u8(1);
    memory<u32>(esi + 0x28C) = x0.u[0];
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(edi) = eax;
    eax = 0;
    memory<u32>(edi + 4) = ecx;
    memory<u32>(esi + 0x308) = eax;
    memory<u32>(esi + 0x30C) = eax;
at6773D0:
    edi = 0;
    if (memory<u32>(esi + 0x34C) == edi) goto at677412;
    if (memory<u32>(esi + 0x350) != edi) goto at6773E7;
    enter(c, esp, 0xBF6713u, 0x6773E7u);  // LIBCRT_unmatched_00bf6713
at6773E7:
    eax = memory<u32>(esi + 0x350);
    ecx = memory<u32>(esi + 0x354);
    if (ecx != memory<u32>(eax + 4)) goto at6773FD;
    enter(c, esp, 0xBF6713u, 0x6773FDu);  // LIBCRT_unmatched_00bf6713
at6773FD:
    edx = memory<u32>(esi + 0x354);
    edx += 8;
    push(c, edx);
    ecx = esi + 0x358;
    enter(c, esp, 0x6697A0u, 0x677412u);  // IntListIntRecord_Assign_006697A0
at677412:
    ecx = esi;
    enter(c, esp, 0x66B6C0u, 0x677419u);  // HudSupportManager_RefreshInfoPanel
    fpu.push(memory<float>(esi + 0x1E0));
    if (memory<u8>(esi + 0x1DD) == 0) goto at677430;
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xCE4D68u));
    goto at677436;
at677430:
    fpu[0] = fpu.add(fpu[0], memory<double>(0xCE4D68u));
at677436:
    x1 = {};
    memory<float>(esi + 0x1E0) = float(fpu.pop());
    { const u32 bits = memory<u32>(esi + 0x1E0); x0 = {}; x0.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); }
    memory<u32>(esp + 0x14) = x0.u[0];
    if (carry) goto at67746B;
    { const u8 left = memory<u8>(esi + 0x1DC), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u8>(esi + 0x1DD) = u8(0);
    setLow(eax, (zero) ? 1 : 0);
    memory<u8>(esi + 0x1DC) = u8(u8(eax));
    goto at677482;
at67746B:
    fpu.push(memory<double>(0xCE3D40u));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at677482;
    memory<u8>(esi + 0x1DD) = u8(1);
at677482:
    push(c, edi);
    ecx = esp + 0xD4;
    enter(c, esp, 0x6C1960u, 0x67748Fu);  // SupportManagerItem_Construct_006c1960
    { const u32 left = memory<u32>(esi + 0x1F4), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at677707;
    if (memory<u32>(esi + 0x300) != edi) goto at6774B3;
    enter(c, esp, 0xBF6713u, 0x6774B3u);  // LIBCRT_unmatched_00bf6713
at6774B3:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at6774C9;
    enter(c, esp, 0xBF6713u, 0x6774C9u);  // LIBCRT_unmatched_00bf6713
at6774C9:
    eax = memory<u32>(esi + 0x304);
    if (memory<u32>(eax + 8) == edi) goto at67750A;
    if (memory<u32>(esi + 0x300) != edi) goto at6774E1;
    enter(c, esp, 0xBF6713u, 0x6774E1u);  // LIBCRT_unmatched_00bf6713
at6774E1:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at6774F7;
    enter(c, esp, 0xBF6713u, 0x6774F7u);  // LIBCRT_unmatched_00bf6713
at6774F7:
    eax = memory<u32>(esi + 0x304);
    ecx = memory<u32>(eax + 8);
    if (memory<u8>(ecx + 0x5D) == 0) goto at67758D;
at67750A:
    ecx = esi;
    enter(c, esp, 0x668770u, 0x677511u);  // HudSupportManagerScreen_RebuildUnitMarkers
    ecx = esi;
    memory<u32>(esi + 0x5C) = 1;
    memory<u32>(esi + 0x318) = edi;
    enter(c, esp, 0x65A2B0u, 0x677525u);  // HudSupportManager_SyncCursorIterators
    if (memory<u32>(esi + 0x300) != edi) goto at677532;
    enter(c, esp, 0xBF6713u, 0x677532u);  // LIBCRT_unmatched_00bf6713
at677532:
    edx = memory<u32>(esi + 0x300);
    eax = memory<u32>(esi + 0x304);
    if (eax != memory<u32>(edx + 4)) goto at677548;
    enter(c, esp, 0xBF6713u, 0x677548u);  // LIBCRT_unmatched_00bf6713
at677548:
    ecx = memory<u32>(esi + 0x304);
    ecx = memory<u32>(ecx + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    push(c, 1);
    enter(c, esp, eax, 0x67755Au);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x677566u);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x67756Du);  // HudSupportManager_LayoutNameLabel
    ecx = esi;
    enter(c, esp, 0x670020u, 0x677574u);  // HudSupportManagerScreen_RefreshView
    memory<u32>(esi + 0x324) = edi;
    memory<u32>(esi + 0x32C) = edi;
    memory<u32>(esi + 0x334) = edi;
    memory<u8>(esi + 0x3A8) = u8(0);
at67758D:
    if (memory<u32>(esi + 0x1F4) == edi) goto at677707;
    eax = memory<u32>(esi + 0x5C);
    if (eax == 2) goto at6775A9;
    if (eax != edi) goto at677707;
at6775A9:
    eax = memory<u32>(esi + 0x400);
    eax = memory<u32>(eax);
    edi = esi + 0x3FC;
    ebx = eax;
    memory<u32>(esp + 0x14) = edi;
    memory<u32>(esp + 0x18) = ebx;
at6775C1:
    { const u32 result = u32(edi); zero = result == 0; }
    ecx = memory<u32>(esi + 0x400);
    eax = esi + 0x3FC;
    memory<u32>(esp + 0x48) = ecx;
    if (zero) goto at6775D9;
    if (edi == eax) goto at6775DE;
at6775D9:
    enter(c, esp, 0xBF6713u, 0x6775DEu);  // LIBCRT_unmatched_00bf6713
at6775DE:
    if (ebx == memory<u32>(esp + 0x48)) goto at677707;
    if (edi != 0) goto at6775F1;
    enter(c, esp, 0xBF6713u, 0x6775F1u);  // LIBCRT_unmatched_00bf6713
at6775F1:
    if (ebx != memory<u32>(edi + 4)) goto at6775FB;
    enter(c, esp, 0xBF6713u, 0x6775FBu);  // LIBCRT_unmatched_00bf6713
at6775FB:
    if (memory<u32>(esi + 0x300) != 0) goto at677609;
    enter(c, esp, 0xBF6713u, 0x677609u);  // LIBCRT_unmatched_00bf6713
at677609:
    edx = memory<u32>(esi + 0x300);
    eax = memory<u32>(esi + 0x304);
    if (eax != memory<u32>(edx + 4)) goto at67761F;
    enter(c, esp, 0xBF6713u, 0x67761Fu);  // LIBCRT_unmatched_00bf6713
at67761F:
    ecx = memory<u32>(esi + 0x304);
    edx = memory<u32>(ebx + 0xC);
    if (edx != memory<u32>(ecx + 8)) goto at677646;
    if (ebx != memory<u32>(edi + 4)) goto at677637;
    enter(c, esp, 0xBF6713u, 0x677637u);  // LIBCRT_unmatched_00bf6713
at677637:
    ecx = memory<u32>(ebx + 0x10);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    goto at67765D;
at677646:
    if (ebx != memory<u32>(edi + 4)) goto at677650;
    enter(c, esp, 0xBF6713u, 0x677650u);  // LIBCRT_unmatched_00bf6713
at677650:
    ecx = memory<u32>(ebx + 0x10);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 1);
at67765D:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    enter(c, esp, edx, 0x677667u);
    if (ebx != memory<u32>(edi + 4)) goto at677671;
    enter(c, esp, 0xBF6713u, 0x677671u);  // LIBCRT_unmatched_00bf6713
at677671:
    ecx = memory<u32>(ebx + 0x10);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x67767Du);
    if (ebx != memory<u32>(edi + 4)) goto at677687;
    enter(c, esp, 0xBF6713u, 0x677687u);  // LIBCRT_unmatched_00bf6713
at677687:
    edi = memory<u32>(ebx + 0xC);
    if (memory<u8>(edi + 0xC8) != 0) goto at67769A;
    ecx = edi;
    enter(c, esp, 0x414DB0u, 0x67769Au);  // EntityPose_RefreshWorld
at67769A:
    fpu.push(memory<float>(edi + 0xFC));
    esp -= 0xCu;
    eax = esp;
    memory<float>(eax) = float(fpu.pop());
    memory<u32>(esp + 0x38) = esp;
    fpu.push(memory<float>(edi + 0x100));
    ecx = esi;
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    memory<float>(eax + 8) = float(fpu.pop());
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, 0x658580u, 0x6776C9u);  // HudSupportManagerScreen_WorldToMap
    ecx = memory<u32>(esp + 0x14);
    if (ebx != memory<u32>(ecx + 4)) goto at6776D7;
    enter(c, esp, 0xBF6713u, 0x6776D7u);  // LIBCRT_unmatched_00bf6713
at6776D7:
    fpu.push(memory<float>(esp + 0x20));
    ecx = memory<u32>(ebx + 0x10);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA7D00u, 0x6776F1u);  // GuiWidget_SetLocalXYAndBounds
    ecx = esp + 0x14;
    enter(c, esp, 0x654650u, 0x6776FAu);
    ebx = memory<u32>(esp + 0x18);
    edi = memory<u32>(esp + 0x14);
    goto at6775C1;
at677707:
    edi = 0;
    if (memory<u32>(esi + 0x34C) == edi) goto at67788A;
    if (memory<u32>(esi + 0x350) != edi) goto at677722;
    enter(c, esp, 0xBF6713u, 0x677722u);  // LIBCRT_unmatched_00bf6713
at677722:
    edx = memory<u32>(esi + 0x350);
    eax = memory<u32>(esi + 0x354);
    if (eax != memory<u32>(edx + 4)) goto at677738;
    enter(c, esp, 0xBF6713u, 0x677738u);  // LIBCRT_unmatched_00bf6713
at677738:
    ebx = memory<u32>(esi + 0x354);
    ecx = memory<u32>(ebx + 8);
    ebx += 8;
    edx = ebx + 4;
    memory<u32>(esp + 0x4C) = ecx;
    push(c, edx);
    ecx = esp + 0x54;
    enter(c, esp, 0x5AAAF0u, 0x677755u);
    eax = memory<u32>(ebx + 0x10);
    ebx = memory<u32>(esp + 0x4C);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x5C) = eax;
    enter(c, esp, 0x5A0B80u, 0x677769u);
    if (ebx == edi) goto at67788A;
    if (memory<u32>(esi + 0x350) != edi) goto at67777E;
    enter(c, esp, 0xBF6713u, 0x67777Eu);  // LIBCRT_unmatched_00bf6713
at67777E:
    ecx = memory<u32>(esi + 0x350);
    edx = memory<u32>(esi + 0x354);
    if (edx != memory<u32>(ecx + 4)) goto at677794;
    enter(c, esp, 0xBF6713u, 0x677794u);  // LIBCRT_unmatched_00bf6713
at677794:
    ebx = memory<u32>(esi + 0x354);
    eax = memory<u32>(ebx + 8);
    ebx += 8;
    ecx = ebx + 4;
    push(c, ecx);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x50) = eax;
    enter(c, esp, 0x5AAAF0u, 0x6777B1u);
    edx = memory<u32>(ebx + 0x10);
    eax = memory<u32>(esp + 0x4C);
    memory<u32>(esp + 0x5C) = edx;
    setLow(ebx, memory<u8>(eax + 0x5D));
    ecx = esp + 0x50;
    enter(c, esp, 0x5A0B80u, 0x6777C8u);
    if (u8(ebx) == 0) goto at67788A;
    ecx = esi;
    enter(c, esp, 0x66FB00u, 0x6777D7u);  // HudSupportManagerScreen_RefreshSiteIcons
    ecx = esi;
    memory<u32>(esi + 0x5C) = 1;
    memory<u32>(esi + 0x318) = edi;
    enter(c, esp, 0x65A2B0u, 0x6777EBu);  // HudSupportManager_SyncCursorIterators
    if (memory<u32>(esi + 0x350) != edi) goto at6777F8;
    enter(c, esp, 0xBF6713u, 0x6777F8u);  // LIBCRT_unmatched_00bf6713
at6777F8:
    ecx = memory<u32>(esi + 0x350);
    edx = memory<u32>(esi + 0x354);
    if (edx != memory<u32>(ecx + 4)) goto at67780E;
    enter(c, esp, 0xBF6713u, 0x67780Eu);  // LIBCRT_unmatched_00bf6713
at67780E:
    ebx = memory<u32>(esi + 0x354);
    eax = memory<u32>(ebx + 8);
    ebx += 8;
    ecx = ebx + 4;
    push(c, ecx);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x50) = eax;
    enter(c, esp, 0x5AAAF0u, 0x67782Bu);
    edx = memory<u32>(ebx + 0x10);
    memory<u32>(esp + 0x5C) = edx;
    ecx = memory<u32>(esp + 0x4C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    memory<u8>(esp + 0x1E0) = u8(0x37u);
    enter(c, esp, edx, 0x677847u);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x677853u);  // GuiText_SetLocalisedCString
    ecx = esp + 0x50;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x5A0B80u, 0x677864u);
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x67786Bu);  // HudSupportManager_LayoutNameLabel
    memory<u32>(esi + 0x324) = edi;
    memory<u32>(esi + 0x328) = edi;
    memory<u32>(esi + 0x32C) = edi;
    memory<u32>(esi + 0x334) = edi;
    memory<u8>(esi + 0x3A8) = u8(0);
at67788A:
    ecx = esi;
    enter(c, esp, 0x668570u, 0x677891u);  // HudSupportManagerScreen_SelectionHealth
    memory<float>(esp + 0x1C) = float(fpu.pop());
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x180);
    memory<u32>(esp + 0x20) = x0.u[0];
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x48);
    edx = esp + 0x1C;
    push(c, edx);
    enter(c, esp, eax, 0x6778B5u);
    if (memory<u32>(esi + 0x5C) != 1) goto at6778CB;
    if (memory<u8>(esi + 0x288) != 0) goto at6778D4;
    ecx = esi;
    enter(c, esp, 0x670020u, 0x6778CBu);  // HudSupportManagerScreen_RefreshView
at6778CB:
    if (memory<u8>(esi + 0x288) == 0) goto at6778E2;
at6778D4:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x6723F0u, 0x6778E2u);  // HudSupportManagerScreen_StepCloseFade
at6778E2:
    if (memory<u32>(esi + 0x1F4) != edi) goto at677917;
    if (memory<u32>(esi + 0x34C) != edi) goto at677917;
    esi += 0xCCu;
    ebx = 4;
    ecx = ecx;
at677900:
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x67790Au);
    esi += 4;
    ebx -= 1;
    if (ebx != 0) goto at677900;
    goto at67AEFE;
at677917:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x118u);
    enter(c, esp, 0x4C43C0u, 0x677927u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at677B97;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67793Au);  // Game_GetEffectiveGameMode
    if (memory<u32>(esi + 0x298) == edi) goto at677B97;
    ecx = memory<u32>(esi + 0x5C);
    if (ecx == edi) goto at677B97;
    if (memory<u8>(esi + 0x2C1) != 0) goto at677B97;
    if (memory<u8>(esi + 0x2DC) != 0) goto at677B97;
    if (eax == 4) goto at677B97;
    if (eax == 5) goto at677B97;
    if (eax == 6) goto at677B97;
    if (eax == 7) goto at677B97;
    memory<u32>(esi + 0x60) = ecx;
    ecx = memory<u32>(esi + 0x12C);
    memory<u32>(esi + 0x5C) = edi;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x6779A3u);
    ecx = memory<u32>(esi + 0x130);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x6779B1u);
    ecx = memory<u32>(esi + 0x134);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x6779BFu);
    ecx = esp + 0xD0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x660190u, 0x6779CEu);  // HudSupportManagerScreen_SelectDeckSlot
    ecx = esi;
    enter(c, esp, 0x65F800u, 0x6779D5u);  // SupportManager_PlayLeftRightSound
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x6779DCu);  // HudSupportManager_ClearLoadoutIcons
    if (memory<u32>(esi + 0x1F4) == edi) goto at677A21;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x6779EFu);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at677A21;
    push(c, 0xCF6B98u);  // "ingame.sm_na"
    ecx = esp + 0x20;
    enter(c, esp, 0x41E870u, 0x677A02u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x38u);
    enter(c, esp, 0xABAED0u, 0x677A18u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x1C;
    goto at677B8A;
at677A21:
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x677A2Cu);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at677A74;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x677A3Bu);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at677A74;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x677A4Bu);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at677A74;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x677A5Bu);  // Game_GetEffectiveGameMode
    if (eax == 3) goto at677A74;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x677A6Bu);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at677B97;
at677A74:
    edx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(edx + 0x18EC);
    enter(c, esp, 0x946F00u, 0x677A85u);  // player_support_points_00946f00
    memory<float>(esp + 0x14) = float(fpu.pop());
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    enter(c, esp, 0x942130u, 0x677A99u);  // team_support_points_cap_00942130
    memory<float>(esp + 0x2C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x677AA8u);  // GuiWidget_GetSize
    fpu.push(memory<float>(esi + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x14));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x188);
    memory<u32>(esp + 0x20) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x2C));
    eax = esp + 0x1C;
    push(c, eax);
    memory<float>(esp + 0x20) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x677AD7u);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x677AE5u);
    ecx = memory<u32>(esi + 0x184);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x677AF3u);
    ecx = memory<u32>(esi + 0x188);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x677B02u);
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    enter(c, esp, 0x946F00u, 0x677B12u);  // player_support_points_00946f00
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0x4260B0u, 0x677B21u);  // NativeString_FromInt
    ebx = eax;
    push(c, 0xCF69CCu);  // "ingame.sm_cp|.: "
    ecx = esp + 0x48;
    memory<u8>(esp + 0x1E0) = u8(0x39u);
    enter(c, esp, 0x41E870u, 0x677B39u);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x1E4) = u8(0x3Au);
    enter(c, esp, 0x4261A0u, 0x677B4Eu);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x3Bu);
    enter(c, esp, 0xABAED0u, 0x677B64u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x3Au);
    enter(c, esp, 0x41DD20u, 0x677B75u);  // NativeString_DestroyStorage
    ecx = esp + 0x44;
    memory<u8>(esp + 0x1DC) = u8(0x39u);
    enter(c, esp, 0x41DD20u, 0x677B86u);  // NativeString_DestroyStorage
    ecx = esp + 0x3C;
at677B8A:
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x41DD20u, 0x677B97u);  // NativeString_DestroyStorage
at677B97:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x119u);
    enter(c, esp, 0x4C43C0u, 0x677BA7u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at677C2B;
    edx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + edx * 4 + 0xDC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, 0x677BC4u);
    eax = memory<u32>(esi + 0x5C);
    if (eax != edi) goto at677C24;
    if (memory<u32>(esi + 0x60) != 1) goto at677BF3;
    if (memory<u8>(esi + 0x2C1) != 0) goto at677BF3;
    if (memory<u8>(esi + 0x2DC) != 0) goto at677BF3;
    ecx = esi;
    enter(c, esp, 0x671D60u, 0x677BEAu);  // HudSupportManager_ShowSelectionInfo
    memory<u32>(esi + 0x5C) = 1;
    goto at677C21;
at677BF3:
    if (eax != edi) goto at677C24;
    ebx = 2;
    if (memory<u32>(esi + 0x60) != ebx) goto at677C24;
    if (memory<u8>(esi + 0x2C1) != 0) goto at677C24;
    if (memory<u8>(esi + 0x2DC) != 0) goto at677C24;
    ecx = esi;
    memory<u8>(esi + 0x71) = u8(1);
    enter(c, esp, 0x66D020u, 0x677C1Eu);  // HudSupportManagerScreen_RefreshSelection
    memory<u32>(esi + 0x5C) = ebx;
at677C21:
    memory<u32>(esi + 0x60) = edi;
at677C24:
    ecx = esi;
    enter(c, esp, 0x65F800u, 0x677C2Bu);  // SupportManager_PlayLeftRightSound
at677C2B:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x11Au);
    enter(c, esp, 0x4C43C0u, 0x677C3Bu);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at678CBA;
    eax = memory<u32>(esi + 0x5C);
    eax -= edi;
    if (eax == 0) goto at67892C;
    eax -= 1;
    if (eax == 0) goto at67821A;
    eax -= 1;
    if (eax != 0) goto at678CBA;
    if (memory<u8>(esi + 0x2C0) != u8(eax)) goto at678CBA;
    { const u32 left = memory<u32>(esi + 0x34C), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x334) = edi;
    if (!zero) goto at677CA4;
    if (memory<u32>(esi + 0x1F4) == edi) goto at678CBA;
    ecx = esi + 0x300;
    enter(c, esp, 0x658A60u, 0x677C91u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x46u);
    enter(c, esp, edx, 0x677C9Cu);
    if (u8(eax) == 0) goto at677F94;
at677CA4:
    if (memory<u32>(esi + 0x314) != edi) goto at677CC1;
    if (memory<u32>(esi + 0x384) > 4) goto at677CC1;
    ecx = esi;
    enter(c, esp, 0x65F170u, 0x677CBCu);  // SupportManager_PlayUnavailableSound
    goto at678CBA;
at677CC1:
    ecx = esi;
    enter(c, esp, 0x65F6B0u, 0x677CC8u);  // SupportManager_PlayUnitToUnitSound
    ecx = memory<u32>(esi + 0x384);
    eax = memory<u32>(esi + 0x310);
    eax = ecx + eax - 1;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    eax = memory<u32>(esi + 0x314);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x310) = edx;
    if (less || zero) goto at677CF7;
    eax += 0xFFFFFFFFu;
    memory<u32>(esi + 0x314) = eax;
    goto at677D05;
at677CF7:
    ecx = esi;
    memory<u8>(esi + 0x154) = u8(1);
    enter(c, esp, 0x660B10u, 0x677D05u);  // HudSupportManagerScreen_BeginScrollForward
at677D05:
    ecx = esi;
    enter(c, esp, 0x65A740u, 0x677D0Cu);  // HudSupportManagerScreen_UpdatePayloadStrip
    ecx = esi;
    enter(c, esp, 0x65AB40u, 0x677D13u);  // HudSupportManager_GetCatalogEntryAtIndex
    ecx = memory<u32>(esi + 0x314);
    memory<u32>(esi + 0x3A4) = eax;
    ecx = memory<u32>(esi + ecx * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x677D2Fu);
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, 0x677D3Eu);
    if (u8(eax) == 0) goto at677E72;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x677D55u);
    if (u8(eax) != 0) goto at677E72;
    ecx = memory<u32>(esi + 0x3A4);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x65C9A0u, 0x677D6Bu);  // HudSupportManagerScreen_SelectValue
    eax = memory<u32>(esi + 0x334);
    if (eax == edi) goto at677E30;
    ecx = memory<u32>(esi + 0x3A4);
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x677D85u);  // class_loadout_record_009552e0
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x677D95u);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x3A4);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, 0x9552E0u, 0x677DB3u);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x677DC3u);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ecx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x1C) = ecx;
    edx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x20) = edx;
    ecx = memory<u32>(eax + 0x98);
    memory<u32>(esp + 0x24) = ecx;
    edx = memory<u32>(eax + 0x9C);
    ecx = memory<u32>(esi + 0x158);
    eax = esp + 0x1C;
    push(c, eax);
    push(c, ebx);
    push(c, 3);
    memory<u32>(esp + 0x34) = edx;
    enter(c, esp, 0xAB2690u, 0x677E07u);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, 0x677E1Fu);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 3);
    goto at677E3E;
at677E30:
    ecx = memory<u32>(esi + 0x158);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
at677E3E:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, 0x677E48u);
    ecx = esi;
    enter(c, esp, 0x665F30u, 0x677E4Fu);  // HudSupportManager_BuildLoadoutRing
    ecx = esi;
    enter(c, esp, 0x662020u, 0x677E56u);  // HudSupportManager_HighlightLoadout
    memory<u8>(esi + 0x2B0) = u8(1);
at677E5D:
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x677E6Bu);
    push(c, 1);
    goto at677F80;
at677E72:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x677E81u);
    if (u8(eax) == 0) goto at677EA7;
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x677E8Cu);  // HudSupportManager_ClearLoadoutIcons
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    enter(c, esp, eax, 0x677EA5u);
    goto at677E5D;
at677EA7:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 6);
    enter(c, esp, eax, 0x677EB6u);
    if (u8(eax) == 0) goto at677F06;
    push(c, 0xCF6A0Cu);  // "globals.unitclass_kamikazeboat"
    ecx = esp + 0x40;
    enter(c, esp, 0x41E870u, 0x677EC8u);  // NativeString_Assign
    ebx = eax;
    ecx = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(ecx + 0x54);
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x1E0) = u8(0x49u);
    memory<u32>(esp + 0x38) = 8;
    enter(c, esp, 0x41E870u, 0x677EEDu);  // NativeString_Assign
    push(c, ebx);
    ecx = eax;
    memory<u32>(esp + 0x38) = 0x18u;
    enter(c, esp, 0x435C40u, 0x677EFDu);  // NativeString_EqualsInsensitive
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (!zero) goto at677F0B;
at677F06:
    memory<u8>(esp + 0x13) = u8(0);
at677F0B:
    ebx = memory<u32>(esp + 0x34);
    if ((u8(ebx) & 0x10u) == 0) goto at677F24;
    ebx &= 0xFFFFFFEFu;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, 0x41DD20u, 0x677F24u);  // NativeString_DestroyStorage
at677F24:
    { const u8 result = u8(u8(ebx) & 8); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at677F44;
    ebx &= 0xFFFFFFF7u;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, 0x41DD20u, 0x677F44u);  // NativeString_DestroyStorage
at677F44:
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x677F4Bu);  // HudSupportManager_ClearLoadoutIcons
    if (memory<u8>(esp + 0x13) == 0) goto at677F70;
    ecx = memory<u32>(esi + 0x158);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 2);
    enter(c, esp, eax, 0x677F6Bu);
    goto at677E5D;
at677F70:
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x677F7Fu);
    push(c, edi);
at677F80:
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, 0x677F8Du);
    ecx = esi;
    enter(c, esp, 0x66B6C0u, 0x677F94u);  // HudSupportManager_RefreshInfoPanel
at677F94:
    if (memory<u32>(esi + 0x1F4) == edi) goto at678CBA;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x677FADu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x677FB8u);
    if (u8(eax) != 0) goto at677FD6;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x677FC3u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x677FCEu);
    if (u8(eax) == 0) goto at678CBA;
at677FD6:
    ebx = memory<u32>(esi + 0x314);
    if (ebx != edi) goto at677FF5;
    if (memory<u32>(esi + 0x2EC) > 4) goto at677FF5;
    ecx = esi;
    enter(c, esp, 0x65F170u, 0x677FF0u);  // SupportManager_PlayUnavailableSound
    goto at678CBA;
at677FF5:
    edx = memory<u32>(esi + 0x310);
    ecx = memory<u32>(esi + 0x2EC);
    eax = ecx + edx - 1;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    { const u32 left = ebx, right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x310) = edx;
    if (less || zero) goto at67801E;
    ebx += 0xFFFFFFFFu;
    memory<u32>(esi + 0x314) = ebx;
    goto at67802C;
at67801E:
    ecx = esi;
    memory<u8>(esi + 0x154) = u8(1);
    enter(c, esp, 0x660B10u, 0x67802Cu);  // HudSupportManagerScreen_BeginScrollForward
at67802C:
    ecx = esi;
    enter(c, esp, 0x65A740u, 0x678033u);  // HudSupportManagerScreen_UpdatePayloadStrip
    ecx = esi;
    enter(c, esp, 0x65AE90u, 0x67803Au);  // HudSupportManager_GetCatalogEntry2E4AtIndex
    memory<u32>(esi + 0x2A0) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, 0x67804Bu);
    if (u8(eax) == 0) goto at678190;
    ecx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x678062u);
    if (u8(eax) != 0) goto at678190;
    ecx = esi;
    enter(c, esp, 0x669170u, 0x678071u);  // HudSupportManagerScreen_SelectWeaponValue
    eax = memory<u32>(esi + 0x334);
    if (eax == edi) goto at678139;
    ecx = memory<u32>(esi + 0x2A0);
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x67808Bu);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x67809Bu);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x2A0);
    edi = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, 0x9552E0u, 0x6780B9u);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x6780C9u);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ecx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x1C) = ecx;
    edx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x20) = edx;
    ecx = memory<u32>(eax + 0x98);
    memory<u32>(esp + 0x24) = ecx;
    edx = memory<u32>(eax + 0x9C);
    ecx = memory<u32>(esi + 0x158);
    eax = esp + 0x1C;
    push(c, eax);
    push(c, edi);
    push(c, 3);
    memory<u32>(esp + 0x34) = edx;
    enter(c, esp, 0xAB2690u, 0x67810Du);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    enter(c, esp, eax, 0x678127u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 3);
    goto at678147;
at678139:
    ecx = memory<u32>(esi + 0x158);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
at678147:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, 0x678151u);
    ecx = esi;
    enter(c, esp, 0x666DC0u, 0x678158u);  // HudSupportManager_BuildHangarLoadoutRing
    ecx = esi;
    enter(c, esp, 0x662210u, 0x67815Fu);  // HudSupportManager_HighlightHangarLoadout
    ecx = memory<u32>(esi + 0xF0);
    memory<u8>(esi + 0x2B0) = u8(1);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x678175u);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x678184u);
    ecx = esi;
    enter(c, esp, 0x66B6C0u, 0x67818Bu);  // HudSupportManager_RefreshInfoPanel
    goto at678CB8;
at678190:
    ecx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x67819Fu);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esi;
    if (zero) goto at6781EC;
    enter(c, esp, 0x65ABB0u, 0x6781AAu);  // HudSupportManager_ClearLoadoutIcons
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    enter(c, esp, eax, 0x6781C3u);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x6781D1u);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x6781E0u);
    ecx = esi;
    enter(c, esp, 0x66B6C0u, 0x6781E7u);  // HudSupportManager_RefreshInfoPanel
    goto at678CBA;
at6781EC:
    enter(c, esp, 0x65ABB0u, 0x6781F1u);  // HudSupportManager_ClearLoadoutIcons
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x678200u);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x67820Eu);
    ecx = esi;
    enter(c, esp, 0x66B6C0u, 0x678215u);  // HudSupportManager_RefreshInfoPanel
    goto at678CBA;
at67821A:
    if (memory<u8>(esi + 0x2C0) != 0) goto at678CBA;
    ecx = memory<u32>(esi + 0x30C);
    if (ecx != edi) goto at67826B;
    eax = memory<u32>(esi + 0x34C);
    if (eax == edi) goto at67824C;
    if (eax > 4) goto at67824C;
    ecx = esi;
    enter(c, esp, 0x65F170u, 0x678247u);  // SupportManager_PlayUnavailableSound
    goto at678CBA;
at67824C:
    if (ecx != edi) goto at67826B;
    eax = memory<u32>(esi + 0x1F4);
    if (eax == edi) goto at67826B;
    if (eax > 4) goto at67826B;
    ecx = esi;
    enter(c, esp, 0x65F170u, 0x678266u);  // SupportManager_PlayUnavailableSound
    goto at678CBA;
at67826B:
    ecx = esi;
    enter(c, esp, 0x65F6B0u, 0x678272u);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x30C);
    if (eax == edi) goto at67828B;
    ecx = memory<u32>(esi + eax * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x67828Bu);
at67828B:
    ecx = memory<u32>(esi + 0x34C);
    if (ecx == edi) goto at6782A1;
    edx = memory<u32>(esi + 0x308);
    eax = edx + ecx - 1;
    goto at6782B5;
at6782A1:
    ecx = memory<u32>(esi + 0x1F4);
    if (ecx == edi) goto at6782BF;
    eax = memory<u32>(esi + 0x308);
    eax = eax + ecx - 1;
at6782B5:
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    memory<u32>(esi + 0x308) = edx;
at6782BF:
    eax = memory<u32>(esi + 0x30C);
    if (s32(eax) <= s32(edi)) goto at6782D4;
    eax += 0xFFFFFFFFu;
    memory<u32>(esi + 0x30C) = eax;
    goto at6782E2;
at6782D4:
    ecx = esi;
    memory<u8>(esi + 0x154) = u8(1);
    enter(c, esp, 0x660B10u, 0x6782E2u);  // HudSupportManagerScreen_BeginScrollForward
at6782E2:
    ecx = esi;
    enter(c, esp, 0x670020u, 0x6782E9u);  // HudSupportManagerScreen_RefreshView
    if (memory<u32>(esi + 0x1F4) == edi) goto at6784F1;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x678302u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, 0x67830Du);
    if (u8(eax) == 0) goto at678321;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    goto at67836D;
at678321:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x678328u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x678333u);
    if (u8(eax) == 0) goto at678348;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    goto at67836D;
at678348:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67834Fu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x67835Au);
    if (u8(eax) == 0) goto at678377;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 2);
at67836D:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, 0x678377u);
at678377:
    if (memory<u32>(esi + 0x1F4) == edi) goto at6784F1;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67838Eu);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at6784F1;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x6783A4u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x6783AFu);
    if (u8(eax) != 0) goto at67844F;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x6783BEu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x6783C9u);
    if (u8(eax) != 0) goto at67844F;
    push(c, 0xCF6B10u);  // "ingame.sm_slots|.: "
    ecx = esp + 0x90;
    enter(c, esp, 0x41E870u, 0x6783E2u);  // NativeString_Assign
    edi = eax;
    ecx = ebx;
    memory<u8>(esp + 0x1DC) = u8(0x3Fu);
    enter(c, esp, 0x658A60u, 0x6783F3u);
    ecx = memory<u32>(eax);
    enter(c, esp, 0x8434D0u, 0x6783FAu);  // Shipyard_CountIdleSlots
    push(c, eax);
    ecx = esp + 0x98;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x4263B0u, 0x67840Au);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x40u);
    enter(c, esp, 0xABAED0u, 0x678420u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x94;
    memory<u8>(esp + 0x1DC) = u8(0x3Fu);
    enter(c, esp, 0x41DD20u, 0x678434u);  // NativeString_DestroyStorage
    ecx = esp + 0x8C;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x41DD20u, 0x678448u);  // NativeString_DestroyStorage
    edi = 0;
    goto at67858D;
at67844F:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x678456u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x678461u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67847A;
    enter(c, esp, 0x658A60u, 0x67846Cu);
    eax = memory<u32>(eax);
    if (eax == edi) goto at67848D;
    ecx = eax + 0x72C;
    goto at67848F;
at67847A:
    enter(c, esp, 0x658A60u, 0x67847Fu);
    eax = memory<u32>(eax);
    if (eax == edi) goto at67848D;
    ecx = eax + 0x1188;
    goto at67848F;
at67848D:
    ecx = 0;
at67848F:
    enter(c, esp, 0x6BDC30u, 0x678494u);  // AirOps_CountIdleSlots
    push(c, eax);
    ecx = esp + 0xA0;
    enter(c, esp, 0x4260B0u, 0x6784A1u);  // NativeString_FromInt
    setLow(ebx, 0x3Du);
    push(c, eax);
    edx = 0xCF6B10u;  // "ingame.sm_slots|.: "
    ecx = esp + 0x88;
    memory<u8>(esp + 0x1E0) = u8(u8(ebx));
    enter(c, esp, 0x43C130u, 0x6784BCu);  // NativeString_ConstructPrefixedHeader
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x3Eu);
    enter(c, esp, 0xABAED0u, 0x6784D2u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x84;
    memory<u8>(esp + 0x1DC) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x6784E5u);  // NativeString_DestroyStorage
    ecx = esp + 0x9C;
    goto at678580;
at6784F1:
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x18EC);
    enter(c, esp, 0x946F00u, 0x678502u);  // player_support_points_00946f00
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    ecx = esp + 0x64;
    enter(c, esp, 0x4260B0u, 0x678511u);  // NativeString_FromInt
    ebx = eax;
    push(c, 0xCF69CCu);  // "ingame.sm_cp|.: "
    ecx = esp + 0x74;
    memory<u8>(esp + 0x1E0) = u8(0x41u);
    enter(c, esp, 0x41E870u, 0x678529u);  // NativeString_Assign
    push(c, ebx);
    edx = esp + 0xA8;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x1E4) = u8(0x42u);
    enter(c, esp, 0x4261A0u, 0x678541u);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x43u);
    enter(c, esp, 0xABAED0u, 0x678557u);  // GuiText_SetLocalisedSource
    ecx = esp + 0xA4;
    memory<u8>(esp + 0x1DC) = u8(0x42u);
    enter(c, esp, 0x41DD20u, 0x67856Bu);  // NativeString_DestroyStorage
    ecx = esp + 0x70;
    memory<u8>(esp + 0x1DC) = u8(0x41u);
    enter(c, esp, 0x41DD20u, 0x67857Cu);  // NativeString_DestroyStorage
    ecx = esp + 0x60;
at678580:
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x41DD20u, 0x67858Du);  // NativeString_DestroyStorage
at67858D:
    if (memory<u32>(esi + 0x1F4) == edi) goto at67861B;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x6785A6u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x46u);
    enter(c, esp, edx, 0x6785B1u);
    if (u8(eax) == 0) goto at6785C5;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    goto at678611;
at6785C5:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x6785CCu);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, 0x6785D7u);
    if (u8(eax) == 0) goto at6785EC;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    goto at678611;
at6785EC:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x6785F3u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, 0x6785FEu);
    if (u8(eax) == 0) goto at67861B;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 2);
at678611:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    enter(c, esp, edx, 0x67861Bu);
at67861B:
    if (memory<u32>(esi + 0x34C) == edi) goto at67864E;
    ecx = esi + 0x350;
    enter(c, esp, 0x658B50u, 0x67862Eu);
    push(c, eax);
    ecx = esp + 0x174;
    enter(c, esp, 0x668540u, 0x67863Bu);  // IntListIntRecord_Assign_00668540
    { const u32 left = memory<u32>(eax), right = edi, result = u32(left - right); zero = result == 0; }
    ebx = 1;
    memory<u32>(esp + 0x34) = ebx;
    if (zero) goto at678652;
    memory<u8>(esp + 0x13) = u8(u8(ebx));
    goto at678657;
at67864E:
    ebx = memory<u32>(esp + 0x34);
at678652:
    memory<u8>(esp + 0x13) = u8(0);
at678657:
    if ((u8(ebx) & 1) == 0) goto at67866F;
    ebx &= 0xFFFFFFFEu;
    ecx = esp + 0x174;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, 0x5A0B80u, 0x67866Fu);
at67866F:
    if (memory<u8>(esp + 0x13) == 0) goto at6786CD;
    ecx = esi + 0x350;
    enter(c, esp, 0x658B50u, 0x678681u);
    push(c, eax);
    ecx = esp + 0x144;
    enter(c, esp, 0x668540u, 0x67868Eu);  // IntListIntRecord_Assign_00668540
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    memory<u8>(esp + 0x1E0) = u8(0x44u);
    enter(c, esp, edx, 0x6786A1u);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x6786ADu);  // GuiText_SetLocalisedCString
    ecx = esp + 0x144;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x5A0B80u, 0x6786C1u);
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x6786C8u);  // HudSupportManager_LayoutNameLabel
    goto at678CB8;
at6786CD:
    if (memory<u32>(esi + 0x34C) == edi) goto at678779;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x6786E6u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, 0x5AAAF0u, 0x6786F6u);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 2;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x45u);
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x67871Bu);
    edx = memory<u32>(eax);
    if (memory<u32>(edx + 0x3C) == 0) goto at678779;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x67872Au);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xC8;
    enter(c, esp, 0x5AAAF0u, 0x67873Au);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 4;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x46u;
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x678762u);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, 0x678770u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (!zero) goto at67877E;
at678779:
    memory<u8>(esp + 0x13) = u8(0);
at67877E:
    if ((u8(ebx) & 4) == 0) goto at678796;
    ebx &= 0xFFFFFFFBu;
    ecx = esp + 0xC4;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, 0x5A0B80u, 0x678796u);
at678796:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at6787B9;
    ebx &= 0xFFFFFFFDu;
    ecx = esp + 0xB8;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, 0x5A0B80u, 0x6787B9u);
at6787B9:
    if (memory<u8>(esp + 0x13) == 0) goto at678833;
    ecx = esi + 0x350;
    enter(c, esp, 0x658B50u, 0x6787CBu);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xB0;
    enter(c, esp, 0x5AAAF0u, 0x6787DBu);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x47u);
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x6787F9u);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, 0x678807u);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x678813u);  // GuiText_SetLocalisedCString
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x5A0B80u, 0x678827u);
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x67882Eu);  // HudSupportManager_LayoutNameLabel
    goto at678CB8;
at678833:
    if (memory<u32>(esi + 0x34C) == 0) goto at6788FE;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x67884Du);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x130;
    enter(c, esp, 0x5AAAF0u, 0x67885Du);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x678873u);
    eax = memory<u32>(eax);
    { const u32 left = memory<u32>(eax + 0x15C), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = esp + 0x12C;
    setLow(ebx, (!carry && !zero) ? 1 : 0);
    enter(c, esp, 0x5A0B80u, 0x67888Bu);
    if (u8(ebx) == 0) goto at6788F5;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x678896u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x5AAAF0u, 0x6788A3u);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x48u);
    memory<u32>(esp + 0x20) = edx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x6788C1u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, 0x6788CCu);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x6788D8u);  // GuiText_SetLocalisedCString
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x5A0B80u, 0x6788E9u);
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x6788F0u);  // HudSupportManager_LayoutNameLabel
    goto at678CB8;
at6788F5:
    push(c, 1);
    push(c, 0xCF6B24u);  // "globals.unitclass_spawnpoint"
    goto at678915;
at6788FE:
    ecx = esi + 0x300;
    enter(c, esp, 0x658A60u, 0x678909u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, 0x678914u);
    push(c, eax);
at678915:
    ecx = memory<u32>(esi + 0x170);
    enter(c, esp, 0xABBE50u, 0x678920u);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x678927u);  // HudSupportManager_LayoutNameLabel
    goto at678CB8;
at67892C:
    if (memory<u8>(esi + 0x2C1) != 0) goto at678CBA;
    if (memory<u8>(esi + 0x2DC) != 0) goto at678CBA;
    if (memory<u32>(esi + 0x34C) == edi) goto at678A03;
    eax = memory<u32>(esi + 0x3E8);
    if (eax == edi) goto at678CBA;
    if (memory<u32>(esi + 0x324) != edi) goto at678979;
    if (eax >= 5) goto at678979;
    ecx = esi;
    enter(c, esp, 0x65F170u, 0x678974u);  // SupportManager_PlayUnavailableSound
    goto at678CBA;
at678979:
    ecx = esi;
    enter(c, esp, 0x65F6B0u, 0x678980u);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x678995u);
    edx = memory<u32>(esi + 0x2C4);
    ecx = memory<u32>(esi + 0x3E8);
    eax = ecx + edx - 1;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    eax = memory<u32>(esi + 0x324);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x2C4) = edx;
    if (less || zero) goto at6789C4;
    eax += 0xFFFFFFFFu;
    memory<u32>(esi + 0x324) = eax;
    goto at6789D2;
at6789C4:
    ecx = esi;
    memory<u8>(esi + 0x154) = u8(0);
    enter(c, esp, 0x661240u, 0x6789D2u);  // HudSupportManagerScreen_BeginScrollBack
at6789D2:
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x6789E8u);
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x6789FEu);
    goto at678CBA;
at678A03:
    if (memory<u32>(esi + 0x1F4) == edi) goto at678CBA;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x678A1Cu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x678A27u);
    if (u8(eax) != 0) goto at678B41;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x678A36u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x678A41u);
    if (u8(eax) != 0) goto at678B41;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x678A50u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, 0x678A5Bu);
    if (u8(eax) == 0) goto at678CA2;
    if (s32(memory<u32>(esi + 0x298)) <= 1) goto at678CA2;
    ecx = esi;
    enter(c, esp, 0x65F6B0u, 0x678A77u);  // SupportManager_PlayUnitToUnitSound
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x678A86u);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x678A95u);
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x678AABu);
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x678AB2u);
    edi = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x324);
    ecx = edi;
    enter(c, esp, 0x656440u, 0x678AC1u);
    ecx = eax;
    eax = ebx + 3;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx = edx;
    if (ebx == memory<u32>(esi + 0x324)) goto at678CA2;
at678AD7:
    push(c, ebx);
    edx = esp + 0x188;
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x846FD0u, 0x678AE7u);
    push(c, eax);
    ecx = esi + 0x224;
    memory<u8>(esp + 0x1E0) = u8(0x3Cu);
    enter(c, esp, 0x6626E0u, 0x678AFBu);  // ObserverStringRecord_Assign_006626E0
    ecx = esp + 0x184;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x65BB00u, 0x678B0Fu);  // UnitSlotEntry_Destroy
    if (memory<u32>(esi + 0x228) != 0) goto at678B36;
    ecx = edi;
    enter(c, esp, 0x656440u, 0x678B1Fu);
    ecx = eax;
    eax = ebx + 3;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx = edx;
    if (ebx != memory<u32>(esi + 0x324)) goto at678AD7;
    goto at678CA2;
at678B36:
    eax = memory<u32>(esi + 0x254);
    goto at678C3A;
at678B41:
    if (s32(memory<u32>(esi + 0x298)) <= 1) goto at678CA2;
    if (memory<u32>(esi + 0x324) == edi) goto at678CA2;
    ecx = esi;
    enter(c, esp, 0x65F6B0u, 0x678B61u);  // SupportManager_PlayUnitToUnitSound
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x678B76u);
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x678B7Du);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x678B88u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at678BA1;
    enter(c, esp, 0x658A60u, 0x678B93u);
    eax = memory<u32>(eax);
    if (eax == edi) goto at678BB4;
    edi = eax + 0x72C;
    goto at678BB6;
at678BA1:
    enter(c, esp, 0x658A60u, 0x678BA6u);
    eax = memory<u32>(eax);
    if (eax == edi) goto at678BB4;
    edi = eax + 0x1188;
    goto at678BB6;
at678BB4:
    edi = 0;
at678BB6:
    ebx = memory<u32>(esi + 0x324);
    ecx = edi;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, 0x656250u, 0x678BC7u);  // LockedRecord_ReadAt50
    ecx = eax;
    eax = ebx + 3;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx = edx;
    if (ebx == memory<u32>(esp + 0x14)) goto at678CA2;
    goto at678BE0;
at678BE0:
    eax = memory<u32>(edi + 0x4C);
    edx = ebx;
    edx = edx * 0x58u;
    edx += eax;
    push(c, edx);
    ecx = esp + 0xD4;
    enter(c, esp, 0x65CA50u, 0x678BF7u);  // AirOpsSlotRecord_Assign
    ecx = esp + 0xD0;
    enter(c, esp, 0x658530u, 0x678C03u);  // AirOpsSlotRecord_IsOut
    if (u8(eax) != 0) goto at678C33;
    eax = memory<u32>(esp + 0xFC);
    if (eax == 2) goto at678C33;
    if (eax == 5) goto at678C33;
    ecx = edi;
    enter(c, esp, 0x656250u, 0x678C1Fu);  // LockedRecord_ReadAt50
    ecx = eax;
    eax = ebx + 3;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx = edx;
    if (ebx != memory<u32>(esi + 0x324)) goto at678BE0;
    goto at678CA2;
at678C33:
    eax = memory<u32>(esp + 0xF8);
at678C3A:
    ecx = memory<u32>(esi + 0x128);
    memory<u32>(esi + 0x220) = eax;
    edx = memory<u32>(ecx);
    { const u32 result = u32(eax); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at678C98;
    push(c, 1);
    enter(c, esp, eax, 0x678C53u);
    ecx = memory<u32>(esi + 0x220);
    enter(c, esp, 0x427EB0u, 0x678C5Eu);  // EntityPose_GetWorldPositionRefreshed
    esp -= 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x38) = esp;
    push(c, eax);
    enter(c, esp, 0x414220u, 0x678C6Du);  // Vector3f_Assign_00414220
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x658580u, 0x678C79u);  // HudSupportManagerScreen_WorldToMap
    fpu.push(memory<float>(esp + 0x20));
    ecx = memory<u32>(esi + 0x128);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xAA7D00u, 0x678C96u);  // GuiWidget_SetLocalXYAndBounds
    goto at678C9C;
at678C98:
    push(c, 0);
    enter(c, esp, eax, 0x678C9Cu);
at678C9C:
    memory<u32>(esi + 0x324) = ebx;
at678CA2:
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x678CB8u);
at678CB8:
    edi = 0;
at678CBA:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x11Bu);
    enter(c, esp, 0x4C43C0u, 0x678CCAu);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at679C8E;
    eax = memory<u32>(esi + 0x5C);
    eax -= edi;
    if (eax == 0) goto at679963;
    eax -= 1;
    if (eax == 0) goto at6792CA;
    eax -= 1;
    if (eax != 0) goto at679C8E;
    if (memory<u8>(esi + 0x2C0) != u8(eax)) goto at679C8E;
    if (memory<u32>(esi + 0x34C) != edi) goto at678D2D;
    if (memory<u32>(esi + 0x1F4) == edi) goto at679C8E;
    ecx = esi + 0x300;
    enter(c, esp, 0x658A60u, 0x678D1Au);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, 0x678D25u);
    if (u8(eax) == 0) goto at679053;
at678D2D:
    ebx = memory<u32>(esi + 0x384);
    ecx = memory<u32>(esi + 0x314);
    edx = ebx - 1;
    if (ecx != edx) goto at678D4C;
    ecx = esi;
    enter(c, esp, 0x65F170u, 0x678D47u);  // SupportManager_PlayUnavailableSound
    goto at679C8E;
at678D4C:
    eax = memory<u32>(esi + 0x310);
    eax += 1;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ebx; eax = u32(number / by); edx = u32(number % by); }
    { const u32 left = ecx, right = 3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x334) = edi;
    memory<u32>(esi + 0x310) = edx;
    if (!less) goto at678D75;
    ecx += 1;
    memory<u32>(esi + 0x314) = ecx;
    goto at678D83;
at678D75:
    ecx = esi;
    memory<u8>(esi + 0x154) = u8(0);
    enter(c, esp, 0x660B10u, 0x678D83u);  // HudSupportManagerScreen_BeginScrollForward
at678D83:
    ecx = esi;
    enter(c, esp, 0x65A740u, 0x678D8Au);  // HudSupportManagerScreen_UpdatePayloadStrip
    ecx = esi;
    enter(c, esp, 0x65F6B0u, 0x678D91u);  // SupportManager_PlayUnitToUnitSound
    ecx = esi;
    enter(c, esp, 0x65AB40u, 0x678D98u);  // HudSupportManager_GetCatalogEntryAtIndex
    memory<u32>(esi + 0x3A4) = eax;
    eax = memory<u32>(esi + 0x314);
    ecx = memory<u32>(esi + eax * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x678DB4u);
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, 0x678DC3u);
    if (u8(eax) == 0) goto at678EFD;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x678DDAu);
    if (u8(eax) != 0) goto at678EFD;
    ecx = memory<u32>(esi + 0x3A4);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, 0x65C9A0u, 0x678DF0u);  // HudSupportManagerScreen_SelectValue
    eax = memory<u32>(esi + 0x334);
    if (eax == edi) goto at678EB5;
    ecx = memory<u32>(esi + 0x3A4);
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x678E0Au);  // class_loadout_record_009552e0
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x678E1Au);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x3A4);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, 0x9552E0u, 0x678E38u);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x678E48u);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ecx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x1C) = ecx;
    edx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x20) = edx;
    ecx = memory<u32>(eax + 0x98);
    memory<u32>(esp + 0x24) = ecx;
    edx = memory<u32>(eax + 0x9C);
    ecx = memory<u32>(esi + 0x158);
    eax = esp + 0x1C;
    push(c, eax);
    push(c, ebx);
    push(c, 3);
    memory<u32>(esp + 0x34) = edx;
    enter(c, esp, 0xAB2690u, 0x678E8Cu);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, 0x678EA4u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 3);
    goto at678EC3;
at678EB5:
    ecx = memory<u32>(esi + 0x158);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
at678EC3:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, 0x678ECDu);
    ecx = esi;
    enter(c, esp, 0x665F30u, 0x678ED4u);  // HudSupportManager_BuildLoadoutRing
    ecx = memory<u32>(esi + 0xF0);
    memory<u8>(esi + 0x2B0) = u8(1);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x678EE9u);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x678EF8u);
    goto at679053;
at678EFD:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x678F0Cu);
    if (u8(eax) == 0) goto at678F59;
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x678F17u);  // HudSupportManager_ClearLoadoutIcons
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    enter(c, esp, eax, 0x678F30u);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x678F3Eu);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x678F4Du);
    ecx = esi;
    enter(c, esp, 0x66B6C0u, 0x678F54u);  // HudSupportManager_RefreshInfoPanel
    goto at679053;
at678F59:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 6);
    enter(c, esp, eax, 0x678F68u);
    if (u8(eax) == 0) goto at678FB7;
    push(c, 0xCF6A0Cu);  // "globals.unitclass_kamikazeboat"
    ecx = esp + 0x74;
    enter(c, esp, 0x41E870u, 0x678F7Au);  // NativeString_Assign
    ebx = eax;
    ecx = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(ecx + 0x54);
    memory<u32>(esp + 0x34) |= 0x100u;
    push(c, eax);
    ecx = esp + 0x64;
    memory<u8>(esp + 0x1E0) = u8(0x57u);
    enter(c, esp, 0x41E870u, 0x678F9Fu);  // NativeString_Assign
    memory<u32>(esp + 0x34) |= 0x200u;
    push(c, ebx);
    ecx = eax;
    enter(c, esp, 0x435C40u, 0x678FAFu);  // NativeString_EqualsInsensitive
    if (u8(eax) == 0) goto at678FB7;
    setLow(ebx, 1);
    goto at678FB9;
at678FB7:
    setLow(ebx, 0);
at678FB9:
    edi = memory<u32>(esp + 0x34);
    if ((edi & 0x200u) == 0) goto at678FD8;
    edi &= 0xFFFFFDFFu;
    ecx = esp + 0x60;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, 0x41DD20u, 0x678FD8u);  // NativeString_DestroyStorage
at678FD8:
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at678FF4;
    ecx = esp + 0x70;
    enter(c, esp, 0x41DD20u, 0x678FF4u);  // NativeString_DestroyStorage
at678FF4:
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x678FFBu);  // HudSupportManager_ClearLoadoutIcons
    if (u8(ebx) == 0) goto at67902C;
    ecx = memory<u32>(esi + 0x158);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 2);
    enter(c, esp, eax, 0x679019u);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x679028u);
    push(c, 1);
    goto at67903D;
at67902C:
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x67903Bu);
    push(c, 0);
at67903D:
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, 0x67904Au);
    ecx = esi;
    enter(c, esp, 0x66B6C0u, 0x679051u);  // HudSupportManager_RefreshInfoPanel
    edi = 0;
at679053:
    if (memory<u32>(esi + 0x1F4) == edi) goto at679C8E;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67906Cu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x679077u);
    if (u8(eax) != 0) goto at679095;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679082u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x67908Du);
    if (u8(eax) == 0) goto at679C8E;
at679095:
    eax = memory<u32>(esi + 0x2EC);
    eax += 0xFFFFFFFFu;
    if (memory<u32>(esi + 0x314) != eax) goto at6790B2;
    ecx = esi;
    enter(c, esp, 0x65F170u, 0x6790ADu);  // SupportManager_PlayUnavailableSound
    goto at679C8E;
at6790B2:
    ecx = memory<u32>(esi + 0x30C);
    memory<u32>(esi + 0x334) = edi;
    ecx = memory<u32>(esi + ecx * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x6790CDu);
    eax = memory<u32>(esi + 0x310);
    ecx = memory<u32>(esi + 0x2EC);
    eax += 1;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    eax = memory<u32>(esi + 0x314);
    { const u32 left = eax, right = 3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x310) = edx;
    if (!less) goto at6790FC;
    eax += 1;
    memory<u32>(esi + 0x314) = eax;
    goto at67910A;
at6790FC:
    ecx = esi;
    memory<u8>(esi + 0x154) = u8(0);
    enter(c, esp, 0x660B10u, 0x67910Au);  // HudSupportManagerScreen_BeginScrollForward
at67910A:
    ecx = esi;
    enter(c, esp, 0x65A740u, 0x679111u);  // HudSupportManagerScreen_UpdatePayloadStrip
    ecx = esi;
    enter(c, esp, 0x65AE90u, 0x679118u);  // HudSupportManager_GetCatalogEntry2E4AtIndex
    memory<u32>(esi + 0x2A0) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, 0x679129u);
    if (u8(eax) == 0) goto at67926A;
    ecx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x679140u);
    if (u8(eax) != 0) goto at67926A;
    ecx = esi;
    enter(c, esp, 0x669170u, 0x67914Fu);  // HudSupportManagerScreen_SelectWeaponValue
    eax = memory<u32>(esi + 0x334);
    if (eax == edi) goto at679214;
    ecx = memory<u32>(esi + 0x2A0);
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x679169u);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x679179u);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x2A0);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, 0x9552E0u, 0x679197u);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x6791A7u);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ecx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x1C) = ecx;
    edx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x20) = edx;
    ecx = memory<u32>(eax + 0x98);
    memory<u32>(esp + 0x24) = ecx;
    edx = memory<u32>(eax + 0x9C);
    ecx = memory<u32>(esi + 0x158);
    eax = esp + 0x1C;
    push(c, eax);
    push(c, ebx);
    push(c, 3);
    memory<u32>(esp + 0x34) = edx;
    enter(c, esp, 0xAB2690u, 0x6791EBu);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, 0x679203u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 3);
    goto at679222;
at679214:
    ecx = memory<u32>(esi + 0x158);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
at679222:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, 0x67922Cu);
    ecx = esi;
    enter(c, esp, 0x666DC0u, 0x679233u);  // HudSupportManager_BuildHangarLoadoutRing
    ecx = esi;
    enter(c, esp, 0x662210u, 0x67923Au);  // HudSupportManager_HighlightHangarLoadout
    ecx = memory<u32>(esi + 0xF0);
    memory<u8>(esi + 0x2B0) = u8(1);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x67924Fu);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x67925Eu);
    ecx = esi;
    enter(c, esp, 0x66B6C0u, 0x679265u);  // HudSupportManager_RefreshInfoPanel
    goto at679C8E;
at67926A:
    ecx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x679279u);
    if (u8(eax) == 0) goto at679C8E;
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x679288u);  // HudSupportManager_ClearLoadoutIcons
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    enter(c, esp, eax, 0x6792A1u);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x6792AFu);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x6792BEu);
    ecx = esi;
    enter(c, esp, 0x66B6C0u, 0x6792C5u);  // HudSupportManager_RefreshInfoPanel
    goto at679C8E;
at6792CA:
    if (memory<u8>(esi + 0x2C0) != 0) goto at679C8E;
    eax = memory<u32>(esi + 0x34C);
    if (eax == edi) goto at6792F8;
    eax += 0xFFFFFFFFu;
    if (memory<u32>(esi + 0x30C) != eax) goto at6792F8;
    ecx = esi;
    enter(c, esp, 0x65F170u, 0x6792F3u);  // SupportManager_PlayUnavailableSound
    goto at679C8E;
at6792F8:
    eax = memory<u32>(esi + 0x1F4);
    if (eax == edi) goto at679319;
    eax += 0xFFFFFFFFu;
    if (memory<u32>(esi + 0x30C) != eax) goto at679319;
    ecx = esi;
    enter(c, esp, 0x65F170u, 0x679314u);  // SupportManager_PlayUnavailableSound
    goto at679C8E;
at679319:
    ecx = esi;
    enter(c, esp, 0x65F6B0u, 0x679320u);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x30C);
    if (eax == 3) goto at67933A;
    ecx = memory<u32>(esi + eax * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x67933Au);
at67933A:
    ecx = memory<u32>(esi + 0x34C);
    if (ecx == edi) goto at67937B;
    eax = memory<u32>(esi + 0x308);
    eax += 1;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    eax = memory<u32>(esi + 0x30C);
    { const u32 left = eax, right = 3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x308) = edx;
    if (!less) goto at67936D;
    eax += 1;
    memory<u32>(esi + 0x30C) = eax;
    goto at67937B;
at67936D:
    ecx = esi;
    memory<u8>(esi + 0x154) = u8(0);
    enter(c, esp, 0x660B10u, 0x67937Bu);  // HudSupportManagerScreen_BeginScrollForward
at67937B:
    ecx = memory<u32>(esi + 0x1F4);
    if (ecx == edi) goto at6793BC;
    eax = memory<u32>(esi + 0x308);
    eax += 1;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    eax = memory<u32>(esi + 0x30C);
    { const u32 left = eax, right = 3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x308) = edx;
    if (!less) goto at6793AE;
    eax += 1;
    memory<u32>(esi + 0x30C) = eax;
    goto at6793BC;
at6793AE:
    ecx = esi;
    memory<u8>(esi + 0x154) = u8(0);
    enter(c, esp, 0x660B10u, 0x6793BCu);  // HudSupportManagerScreen_BeginScrollForward
at6793BC:
    ecx = esi;
    enter(c, esp, 0x670020u, 0x6793C3u);  // HudSupportManagerScreen_RefreshView
    if (memory<u32>(esi + 0x1F4) == edi) goto at6795BE;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x6793DCu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, 0x6793E7u);
    if (u8(eax) == 0) goto at6793FB;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    goto at679447;
at6793FB:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679402u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x67940Du);
    if (u8(eax) == 0) goto at679422;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    goto at679447;
at679422:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679429u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x679434u);
    if (u8(eax) == 0) goto at679451;
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 2);
at679447:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, 0x679451u);
at679451:
    if (memory<u32>(esi + 0x1F4) == edi) goto at6795BE;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x679468u);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at6795BE;
    edi = esi + 0x300;
    ecx = edi;
    enter(c, esp, 0x658A60u, 0x67947Eu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x679489u);
    if (u8(eax) != 0) goto at679516;
    ecx = edi;
    enter(c, esp, 0x658A60u, 0x679498u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x6794A3u);
    if (u8(eax) != 0) goto at679516;
    push(c, 0xCF6B10u);  // "ingame.sm_slots|.: "
    ecx = esp + 0xA0;
    enter(c, esp, 0x41E870u, 0x6794B8u);  // NativeString_Assign
    ebx = eax;
    ecx = edi;
    memory<u8>(esp + 0x1DC) = u8(0x4Du);
    enter(c, esp, 0x658A60u, 0x6794C9u);
    ecx = memory<u32>(eax);
    enter(c, esp, 0x8434D0u, 0x6794D0u);  // Shipyard_CountIdleSlots
    push(c, eax);
    ecx = esp + 0xA8;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, 0x4263B0u, 0x6794E0u);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x4Eu);
    enter(c, esp, 0xABAED0u, 0x6794F6u);  // GuiText_SetLocalisedSource
    ecx = esp + 0xA4;
    memory<u8>(esp + 0x1DC) = u8(0x4Du);
    enter(c, esp, 0x41DD20u, 0x67950Au);  // NativeString_DestroyStorage
    ecx = esp + 0x9C;
    goto at67964D;
at679516:
    ecx = edi;
    enter(c, esp, 0x658A60u, 0x67951Du);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x679528u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = edi;
    if (zero) goto at679541;
    enter(c, esp, 0x658A60u, 0x679533u);
    eax = memory<u32>(eax);
    if (eax == 0) goto at679554;
    ebx = eax + 0x72C;
    goto at679556;
at679541:
    enter(c, esp, 0x658A60u, 0x679546u);
    eax = memory<u32>(eax);
    if (eax == 0) goto at679554;
    ebx = eax + 0x1188;
    goto at679556;
at679554:
    ebx = 0;
at679556:
    push(c, 0xCF6B10u);  // "ingame.sm_slots|.: "
    ecx = esp + 0x90;
    enter(c, esp, 0x41E870u, 0x679567u);  // NativeString_Assign
    edi = eax;
    ecx = ebx;
    memory<u8>(esp + 0x1DC) = u8(0x4Bu);
    enter(c, esp, 0x6BDC30u, 0x679578u);  // AirOps_CountIdleSlots
    push(c, eax);
    ecx = esp + 0x88;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x4263B0u, 0x679588u);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x4Cu);
    enter(c, esp, 0xABAED0u, 0x67959Eu);  // GuiText_SetLocalisedSource
    ecx = esp + 0x84;
    memory<u8>(esp + 0x1DC) = u8(0x4Bu);
    enter(c, esp, 0x41DD20u, 0x6795B2u);  // NativeString_DestroyStorage
    ecx = esp + 0x8C;
    goto at67964D;
at6795BE:
    edx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(edx + 0x18EC);
    enter(c, esp, 0x946F00u, 0x6795CFu);  // player_support_points_00946f00
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0x4260B0u, 0x6795DEu);  // NativeString_FromInt
    edi = eax;
    push(c, 0xCF69CCu);  // "ingame.sm_cp|.: "
    ecx = esp + 0x48;
    memory<u8>(esp + 0x1E0) = u8(0x4Fu);
    enter(c, esp, 0x41E870u, 0x6795F6u);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x98;
    push(c, ecx);
    setLow(ebx, 0x50u);
    ecx = eax;
    memory<u8>(esp + 0x1E4) = u8(u8(ebx));
    enter(c, esp, 0x4261A0u, 0x67960Fu);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x51u);
    enter(c, esp, 0xABAED0u, 0x679625u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x94;
    memory<u8>(esp + 0x1DC) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x679638u);  // NativeString_DestroyStorage
    ecx = esp + 0x44;
    memory<u8>(esp + 0x1DC) = u8(0x4Fu);
    enter(c, esp, 0x41DD20u, 0x679649u);  // NativeString_DestroyStorage
    ecx = esp + 0x3C;
at67964D:
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x41DD20u, 0x67965Au);  // NativeString_DestroyStorage
    if (memory<u32>(esi + 0x34C) == 0) goto at67968E;
    ecx = esi + 0x350;
    enter(c, esp, 0x658B50u, 0x67966Eu);
    push(c, eax);
    ecx = esp + 0x144;
    enter(c, esp, 0x668540u, 0x67967Bu);  // IntListIntRecord_Assign_00668540
    ebx = memory<u32>(esp + 0x34);
    ebx |= 0x20u;
    if (memory<u32>(eax) == 0) goto at679692;
    memory<u8>(esp + 0x13) = u8(1);
    goto at679697;
at67968E:
    ebx = memory<u32>(esp + 0x34);
at679692:
    memory<u8>(esp + 0x13) = u8(0);
at679697:
    if ((u8(ebx) & 0x20u) == 0) goto at6796AB;
    ecx = esp + 0x144;
    ebx &= 0xFFFFFFDFu;
    enter(c, esp, 0x5A0B80u, 0x6796ABu);
at6796AB:
    if (memory<u8>(esp + 0x13) == 0) goto at679709;
    ecx = esi + 0x350;
    enter(c, esp, 0x658B50u, 0x6796BDu);
    push(c, eax);
    ecx = esp + 0x174;
    enter(c, esp, 0x668540u, 0x6796CAu);  // IntListIntRecord_Assign_00668540
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    push(c, 1);
    memory<u8>(esp + 0x1E0) = u8(0x52u);
    enter(c, esp, eax, 0x6796DDu);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x6796E9u);  // GuiText_SetLocalisedCString
    ecx = esp + 0x174;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x5A0B80u, 0x6796FDu);
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x679704u);  // HudSupportManager_LayoutNameLabel
    goto at679C8C;
at679709:
    if (memory<u32>(esi + 0x34C) == 0) goto at6797B6;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x679723u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x130;
    enter(c, esp, 0x5AAAF0u, 0x679733u);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 0x40u;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x53u);
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x679758u);
    edx = memory<u32>(eax);
    if (memory<u32>(edx + 0x3C) == 0) goto at6797B6;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x679767u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x5AAAF0u, 0x679774u);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 0x80u;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x54u;
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x67979Fu);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, 0x6797ADu);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (!zero) goto at6797BB;
at6797B6:
    memory<u8>(esp + 0x13) = u8(0);
at6797BB:
    if (s8(u8(ebx)) >= 0) goto at6797CE;
    ecx = esp + 0x4C;
    ebx &= 0xFFFFFF7Fu;
    enter(c, esp, 0x5A0B80u, 0x6797CEu);
at6797CE:
    { const u8 result = u8(u8(ebx) & 0x40u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at6797EA;
    ecx = esp + 0x12C;
    enter(c, esp, 0x5A0B80u, 0x6797EAu);
at6797EA:
    if (memory<u8>(esp + 0x13) == 0) goto at679864;
    ecx = esi + 0x350;
    enter(c, esp, 0x658B50u, 0x6797FCu);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xB0;
    enter(c, esp, 0x5AAAF0u, 0x67980Cu);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x55u);
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x67982Au);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, 0x679838u);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x679844u);  // GuiText_SetLocalisedCString
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x5A0B80u, 0x679858u);
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x67985Fu);  // HudSupportManager_LayoutNameLabel
    goto at679C8C;
at679864:
    if (memory<u32>(esi + 0x34C) == 0) goto at679935;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x67987Eu);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, 0x5AAAF0u, 0x67988Eu);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x6798A4u);
    eax = memory<u32>(eax);
    { const u32 left = memory<u32>(eax + 0x15C), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = esp + 0xB8;
    setLow(ebx, (!carry && !zero) ? 1 : 0);
    enter(c, esp, 0x5A0B80u, 0x6798BCu);
    if (u8(ebx) == 0) goto at67992C;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x6798C7u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xC8;
    enter(c, esp, 0x5AAAF0u, 0x6798D7u);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x56u);
    memory<u32>(esp + 0x20) = edx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x6798F5u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, 0x679900u);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x67990Cu);  // GuiText_SetLocalisedCString
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x5A0B80u, 0x679920u);
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x679927u);  // HudSupportManager_LayoutNameLabel
    goto at679C8C;
at67992C:
    push(c, 1);
    push(c, 0xCF6B24u);  // "globals.unitclass_spawnpoint"
    goto at67994C;
at679935:
    ecx = esi + 0x300;
    enter(c, esp, 0x658A60u, 0x679940u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, 0x67994Bu);
    push(c, eax);
at67994C:
    ecx = memory<u32>(esi + 0x170);
    enter(c, esp, 0xABBE50u, 0x679957u);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x67995Eu);  // HudSupportManager_LayoutNameLabel
    goto at679C8C;
at679963:
    if (memory<u8>(esi + 0x2C1) != 0) goto at679C8E;
    if (memory<u8>(esi + 0x2DC) != 0) goto at679C8E;
    if (memory<u32>(esi + 0x34C) == edi) goto at679A1B;
    eax = memory<u32>(esi + 0x3E8);
    if (eax == edi) goto at679A1B;
    eax += 0xFFFFFFFFu;
    { const u32 left = memory<u32>(esi + 0x324), right = eax, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (!zero) goto at6799AE;
    enter(c, esp, 0x65F170u, 0x6799A9u);  // SupportManager_PlayUnavailableSound
    goto at679C8E;
at6799AE:
    enter(c, esp, 0x65F6B0u, 0x6799B3u);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x6799C8u);
    eax = memory<u32>(esi + 0x2C4);
    ecx = memory<u32>(esi + 0x3E8);
    eax += 1;
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ecx; eax = u32(number / by); edx = u32(number % by); }
    eax = memory<u32>(esi + 0x324);
    { const u32 left = eax, right = 3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esi + 0x2C4) = edx;
    if (!less) goto at6799F7;
    eax += 1;
    memory<u32>(esi + 0x324) = eax;
    goto at679A05;
at6799F7:
    ecx = esi;
    memory<u8>(esi + 0x154) = u8(1);
    enter(c, esp, 0x661240u, 0x679A05u);  // HudSupportManagerScreen_BeginScrollBack
at679A05:
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x679A1Bu);
at679A1B:
    if (memory<u32>(esi + 0x1F4) == edi) goto at679C8E;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679A34u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x679A3Fu);
    if (u8(eax) != 0) goto at679B66;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679A4Eu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x679A59u);
    if (u8(eax) != 0) goto at679B66;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679A68u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, 0x679A73u);
    if (u8(eax) == 0) goto at679C76;
    if (s32(memory<u32>(esi + 0x298)) <= 1) goto at679C76;
    ecx = esi;
    enter(c, esp, 0x65F6B0u, 0x679A8Fu);  // SupportManager_PlayUnitToUnitSound
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x679A9Eu);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x679AADu);
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x679AC3u);
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679ACAu);
    edi = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x324);
    ecx = edi;
    enter(c, esp, 0x656440u, 0x679AD9u);
    ecx = eax;
    eax = ebx + 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx = edx;
    if (ebx == memory<u32>(esi + 0x324)) goto at679C76;
at679AF0:
    push(c, ebx);
    edx = esp + 0x188;
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x846FD0u, 0x679B00u);
    push(c, eax);
    ecx = esi + 0x224;
    memory<u8>(esp + 0x1E0) = u8(0x4Au);
    enter(c, esp, 0x6626E0u, 0x679B14u);  // ObserverStringRecord_Assign_006626E0
    ecx = esp + 0x184;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x65BB00u, 0x679B28u);  // UnitSlotEntry_Destroy
    if (memory<u32>(esi + 0x228) != 0) goto at679B4F;
    ecx = edi;
    enter(c, esp, 0x656440u, 0x679B38u);
    ecx = eax;
    eax = ebx + 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx = edx;
    if (ebx != memory<u32>(esi + 0x324)) goto at679AF0;
    goto at679C76;
at679B4F:
    edx = memory<u32>(esi + 0x254);
    memory<u32>(esi + 0x324) = ebx;
    memory<u32>(esi + 0x220) = edx;
    goto at679C76;
at679B66:
    if (s32(memory<u32>(esi + 0x298)) <= 1) goto at679C6F;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679B7Au);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, 0x679B85u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at679B9E;
    enter(c, esp, 0x658A60u, 0x679B90u);
    ebx = memory<u32>(eax);
    if (ebx == edi) goto at679BB1;
    ebx += 0x72Cu;
    goto at679BB3;
at679B9E:
    enter(c, esp, 0x658A60u, 0x679BA3u);
    ebx = memory<u32>(eax);
    if (ebx == edi) goto at679BB1;
    ebx += 0x1188u;
    goto at679BB3;
at679BB1:
    ebx = 0;
at679BB3:
    ecx = ebx;
    enter(c, esp, 0x656250u, 0x679BBAu);  // LockedRecord_ReadAt50
    eax -= 1;
    { const u32 left = memory<u32>(esi + 0x324), right = eax, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (zero) goto at679C71;
    enter(c, esp, 0x65F6B0u, 0x679BD0u);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x679BE6u);
    edi = memory<u32>(esi + 0x324);
    ecx = ebx;
    memory<u32>(esp + 0x14) = edi;
    enter(c, esp, 0x656250u, 0x679BF7u);  // LockedRecord_ReadAt50
    ecx = eax;
    eax = edi + 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    edi = edx;
    if (edi == memory<u32>(esp + 0x14)) goto at679C76;
at679C07:
    eax = memory<u32>(ebx + 0x4C);
    edx = edi;
    edx = edx * 0x58u;
    edx += eax;
    push(c, edx);
    ecx = esp + 0xD4;
    enter(c, esp, 0x65CA50u, 0x679C1Eu);  // AirOpsSlotRecord_Assign
    ecx = esp + 0xD0;
    enter(c, esp, 0x658530u, 0x679C2Au);  // AirOpsSlotRecord_IsOut
    if (u8(eax) != 0) goto at679C5A;
    eax = memory<u32>(esp + 0xFC);
    if (eax == 2) goto at679C5A;
    if (eax == 5) goto at679C5A;
    ecx = ebx;
    enter(c, esp, 0x656250u, 0x679C46u);  // LockedRecord_ReadAt50
    ecx = eax;
    eax = edi + 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    edi = edx;
    if (edi != memory<u32>(esi + 0x324)) goto at679C07;
    goto at679C76;
at679C5A:
    edx = memory<u32>(esp + 0xF8);
    memory<u32>(esi + 0x324) = edi;
    memory<u32>(esi + 0x220) = edx;
    goto at679C76;
at679C6F:
    ecx = esi;
at679C71:
    enter(c, esp, 0x65F170u, 0x679C76u);  // SupportManager_PlayUnavailableSound
at679C76:
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x679C8Cu);
at679C8C:
    edi = 0;
at679C8E:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x116u);
    enter(c, esp, 0x4C43C0u, 0x679C9Eu);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at67A051;
    if (memory<u32>(esi + 0x5C) != 2) goto at67A051;
    if (memory<u32>(esi + 0x1F4) == edi) goto at679FBA;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679CC9u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x679CD4u);
    if (u8(eax) != 0) goto at679E62;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x679CE3u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x679CEEu);
    if (u8(eax) != 0) goto at679E62;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, 0x679D05u);
    if (u8(eax) == 0) goto at67A051;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x679D1Cu);
    if (u8(eax) != 0) goto at67A051;
    ecx = memory<u32>(esi + 0x3A4);
    enter(c, esp, 0x951F10u, 0x679D2Fu);
    ecx = eax;
    eax = memory<u32>(esi + 0x334);
    eax += 1;
    edx = u32(s32(eax) >> 31);
    ecx += 1;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ecx = memory<u32>(esi + 0x3A4);
    push(c, 0x10u);
    memory<u32>(esi + 0x334) = edx;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    enter(c, esp, eax, 0x679D55u);
    if (u8(eax) == 0) goto at679D75;
    ecx = memory<u32>(esi + 0x3A4);
    enter(c, esp, 0x951F10u, 0x679D64u);
    eax -= 1;
    if (memory<u32>(esi + 0x334) != eax) goto at679D75;
    memory<u32>(esi + 0x334) = edi;
at679D75:
    eax = memory<u32>(esi + 0x334);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x3A4);
    if (zero) goto at679E3D;
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x679D8Fu);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x679D9Fu);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x3A4);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, 0x9552E0u, 0x679DBDu);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x679DCDu);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ecx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x4C) = ecx;
    edx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x50) = edx;
    ecx = memory<u32>(eax + 0x98);
    memory<u32>(esp + 0x54) = ecx;
    edx = memory<u32>(eax + 0x9C);
    ecx = memory<u32>(esi + 0x158);
    eax = esp + 0x4C;
    push(c, eax);
    push(c, ebx);
    push(c, 3);
    memory<u32>(esp + 0x64) = edx;
    enter(c, esp, 0xAB2690u, 0x679E11u);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, 0x679E29u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 3);
    goto at67A039;
at679E3D:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x679E46u);
    fpu.push(1.0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    if (zero) goto at67A038;
    push(c, 1);
    goto at67A039;
at679E62:
    ecx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x679E71u);
    if (u8(eax) != 0) goto at67A051;
    ecx = memory<u32>(esi + 0x2A0);
    enter(c, esp, 0x951F10u, 0x679E84u);
    ecx = eax;
    eax = memory<u32>(esi + 0x334);
    eax += 1;
    edx = u32(s32(eax) >> 31);
    ecx += 1;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ecx = memory<u32>(esi + 0x2A0);
    push(c, 0x10u);
    memory<u32>(esi + 0x334) = edx;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    enter(c, esp, eax, 0x679EAAu);
    if (u8(eax) == 0) goto at679EC0;
    if (memory<u32>(esi + 0x334) != edi) goto at679EC0;
    memory<u32>(esi + 0x334) = 1;
at679EC0:
    eax = memory<u32>(esi + 0x334);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x2A0);
    if (zero) goto at679F85;
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x679EDAu);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x679EEAu);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x2A0);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, 0x9552E0u, 0x679F08u);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x679F18u);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ecx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x4C) = ecx;
    edx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x50) = edx;
    ecx = memory<u32>(eax + 0x98);
    memory<u32>(esp + 0x54) = ecx;
    edx = memory<u32>(eax + 0x9C);
    ecx = memory<u32>(esi + 0x158);
    eax = esp + 0x4C;
    push(c, eax);
    push(c, ebx);
    push(c, 3);
    memory<u32>(esp + 0x64) = edx;
    enter(c, esp, 0xAB2690u, 0x679F5Cu);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, 0x679F74u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 3);
    goto at679FA4;
at679F85:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x679F8Eu);
    fpu.push(1.0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    if (zero) goto at679FA3;
    push(c, 1);
    goto at679FA4;
at679FA3:
    push(c, edi);
at679FA4:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, 0x679FAEu);
    ecx = esi;
    enter(c, esp, 0x662210u, 0x679FB5u);  // HudSupportManager_HighlightHangarLoadout
    goto at67A04A;
at679FBA:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, 0x679FC9u);
    if (u8(eax) == 0) goto at67A051;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, 0x679FE0u);
    if (u8(eax) != 0) goto at67A051;
    ecx = memory<u32>(esi + 0x3A4);
    enter(c, esp, 0x951F10u, 0x679FEFu);
    ecx = eax;
    eax = memory<u32>(esi + 0x334);
    eax += 1;
    edx = u32(s32(eax) >> 31);
    ecx += 1;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ecx = memory<u32>(esi + 0x3A4);
    push(c, 0x10u);
    memory<u32>(esi + 0x334) = edx;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    enter(c, esp, eax, 0x67A015u);
    if (u8(eax) == 0) goto at679D75;
    if (memory<u32>(esi + 0x334) != edi) goto at679D75;
    memory<u32>(esi + 0x334) = 1;
    goto at679D75;
at67A038:
    push(c, edi);
at67A039:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, 0x67A043u);
    ecx = esi;
    enter(c, esp, 0x662020u, 0x67A04Au);  // HudSupportManager_HighlightLoadout
at67A04A:
    ecx = esi;
    enter(c, esp, 0x65F410u, 0x67A051u);  // SupportManager_PlayChangeWeaponSound
at67A051:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x4Bu);
    enter(c, esp, 0x4C43C0u, 0x67A05Eu);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at67A3DB;
    if (memory<u32>(esi + 0x5C) != 2) goto at67A3DB;
    ecx = esi;
    enter(c, esp, 0x671D60u, 0x67A077u);  // HudSupportManager_ShowSelectionInfo
    ecx = esi;
    enter(c, esp, 0x65F2C0u, 0x67A07Eu);  // SupportManager_PlaySpToUnitSound
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x67A089u);  // GuiWidget_GetSize
    ecx = memory<u32>(0xE188A8u);
    ebx = memory<u32>(ecx + 0x18EC);
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = ebx;
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, 0x946F00u, 0x67A0A7u);  // player_support_points_00946f00
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x1AC));
    ecx = ebx;
    memory<double>(esp + 0x60) = fpu.pop();
    enter(c, esp, 0x942130u, 0x67A0B8u);  // team_support_points_cap_00942130
    fpu[0] = fpu.div(memory<double>(esp + 0x60), fpu[0]);
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x188);
    memory<u32>(esp + 0x20) = x0.u[0];
    eax = esp + 0x1C;
    push(c, eax);
    memory<float>(esp + 0x20) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x67A0DEu);
    if (memory<u32>(esi + 0x1F4) == edi) goto at67A231;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67A0F5u);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at67A231;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A10Bu);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, 0x67A116u);
    if (u8(eax) != 0) goto at67A186;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A121u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, 0x67A12Cu);
    if (u8(eax) != 0) goto at67A186;
    push(c, 0xCF6B10u);  // "ingame.sm_slots|.: "
    ecx = esp + 0x74;
    enter(c, esp, 0x41E870u, 0x67A13Eu);  // NativeString_Assign
    edi = eax;
    ecx = ebx;
    memory<u8>(esp + 0x1DC) = u8(0x5Au);
    enter(c, esp, 0x658A60u, 0x67A14Fu);
    ecx = memory<u32>(eax);
    enter(c, esp, 0x8434D0u, 0x67A156u);  // Shipyard_CountIdleSlots
    push(c, eax);
    eax = esp + 0x64;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x4263B0u, 0x67A163u);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x5Bu);
    enter(c, esp, 0xABAED0u, 0x67A179u);  // GuiText_SetLocalisedSource
    memory<u8>(esp + 0x1DC) = u8(0x5Au);
    goto at67A210;
at67A186:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A18Du);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x67A198u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67A1B1;
    enter(c, esp, 0x658A60u, 0x67A1A3u);
    eax = memory<u32>(eax);
    if (eax == edi) goto at67A1C4;
    edi = eax + 0x72C;
    goto at67A1C6;
at67A1B1:
    enter(c, esp, 0x658A60u, 0x67A1B6u);
    eax = memory<u32>(eax);
    if (eax == edi) goto at67A1C4;
    edi = eax + 0x1188;
    goto at67A1C6;
at67A1C4:
    edi = 0;
at67A1C6:
    push(c, 0xCF6B10u);  // "ingame.sm_slots|.: "
    ecx = esp + 0x74;
    enter(c, esp, 0x41E870u, 0x67A1D4u);  // NativeString_Assign
    ebx = eax;
    ecx = edi;
    memory<u8>(esp + 0x1DC) = u8(0x58u);
    enter(c, esp, 0x6BDC30u, 0x67A1E5u);  // AirOps_CountIdleSlots
    push(c, eax);
    ecx = esp + 0x64;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, 0x4263B0u, 0x67A1F2u);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x59u);
    enter(c, esp, 0xABAED0u, 0x67A208u);  // GuiText_SetLocalisedSource
    memory<u8>(esp + 0x1DC) = u8(0x58u);
at67A210:
    ecx = esp + 0x60;
    enter(c, esp, 0x41DD20u, 0x67A219u);  // NativeString_DestroyStorage
    ecx = esp + 0x70;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x41DD20u, 0x67A22Au);  // NativeString_DestroyStorage
    edi = 0;
    goto at67A396;
at67A231:
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67A23Cu);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at67A2BE;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67A24Fu);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at67A2BE;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67A25Fu);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at67A2BE;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67A26Fu);  // Game_GetEffectiveGameMode
    if (eax == 3) goto at67A2BE;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67A27Fu);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at67A2BE;
    push(c, 0xCF69F8u);  // "ingame.sm_support"
    ecx = esp + 0x64;
    enter(c, esp, 0x41E870u, 0x67A292u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x5Fu);
    enter(c, esp, 0xABAED0u, 0x67A2A8u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x60;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, 0x41DD20u, 0x67A2B9u);  // NativeString_DestroyStorage
    goto at67A396;
at67A2BE:
    edx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(edx + 0x18EC);
    enter(c, esp, 0x946F00u, 0x67A2CFu);  // player_support_points_00946f00
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, 0x4260B0u, 0x67A2DEu);  // NativeString_FromInt
    ebx = eax;
    push(c, 0xCF69CCu);  // "ingame.sm_cp|.: "
    ecx = esp + 0x48;
    memory<u8>(esp + 0x1E0) = u8(0x5Cu);
    enter(c, esp, 0x41E870u, 0x67A2F6u);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x1E4) = u8(0x5Du);
    enter(c, esp, 0x4261A0u, 0x67A30Bu);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x5Eu);
    enter(c, esp, 0xABAED0u, 0x67A321u);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1DC) = u8(0x5Du);
    if (zero) goto at67A348;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, 0x419CC0u, 0x67A341u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x67A348u);  // SizedStoragePool_ReturnBlock
at67A348:
    ecx = memory<u32>(esp + 0x48);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1DC) = u8(0x5Cu);
    if (zero) goto at67A36F;
    eax = memory<u32>(esp + 0x44);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x67A368u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x67A36Fu);  // SizedStoragePool_ReturnBlock
at67A36F:
    ecx = memory<u32>(esp + 0x40);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    if (zero) goto at67A396;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x67A38Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x67A396u);  // SizedStoragePool_ReturnBlock
at67A396:
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x67A3A4u);
    ecx = memory<u32>(esi + 0x184);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, 0x67A3B2u);
    ecx = memory<u32>(esi + 0x188);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x67A3C1u);
    ecx = esi;
    enter(c, esp, 0x65ABB0u, 0x67A3C8u);  // HudSupportManager_ClearLoadoutIcons
    memory<u32>(esi + 0x310) = edi;
    memory<u32>(esi + 0x314) = edi;
    memory<u32>(esi + 0x60) = 2;
at67A3DB:
    enter(c, esp, 0x4E1CA0u, 0x67A3E0u);  // AwardTracker_GetSingleton
    ecx = esp + 0x7C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, 0x68E5B0u, 0x67A3ECu);  // AwardTracker_CopyActiveHintName
    { const u32 left = memory<u32>(esp + 0x7C), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1DC) = u8(0x60u);
    if (zero) goto at67A413;
    enter(c, esp, 0x4E1CA0u, 0x67A3FFu);  // AwardTracker_GetSingleton
    edx = esp + 0x7C;
    push(c, edx);
    ecx = eax;
    enter(c, esp, 0x690B00u, 0x67A40Bu);  // AwardTracker_IsActiveHintBlocking
    if (u8(eax) != 0) goto at67A664;
at67A413:
    enter(c, esp, 0x4BEC00u, 0x67A418u);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x2FD0u;
    eax = memory<u32>(eax + 0x2C);
    setLow(ebx, memory<u8>(eax + 0xB));
    enter(c, esp, 0x4BEC00u, 0x67A42Bu);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x2FD0u;
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    eax = memory<u32>(eax + 0x2C);
    setLow(eax, memory<u8>(eax + 0x10));
    if (zero) goto at67A5F5;
    eax = memory<u32>(esi + 0x5C);
    eax -= edi;
    if (eax == 0) goto at67A4C8;
    eax -= 1;
    if (eax == 0) goto at67A462;
    eax -= 1;
    if (eax != 0) goto at67A664;
    push(c, edi);
    ecx = esi;
    goto at67A62B;
at67A462:
    ecx = esi;
    enter(c, esp, 0x66D020u, 0x67A469u);  // HudSupportManagerScreen_RefreshSelection
    ecx = esi;
    enter(c, esp, 0x65F2C0u, 0x67A470u);  // SupportManager_PlaySpToUnitSound
    ecx = memory<u32>(esi + 0x12C);
    memory<u32>(esi + 0x60) = 1;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x67A486u);
    ecx = memory<u32>(esi + 0x130);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x67A495u);
    ecx = memory<u32>(esi + 0x134);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x67A4A4u);
    ebx = esi + 0x9C;
    edi = 4;
at67A4B0:
    ecx = memory<u32>(ebx);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x67A4BBu);
    ebx += 4;
    edi -= 1;
    if (edi != 0) goto at67A4B0;
    goto at67A664;
at67A4C8:
    if (memory<u32>(esi + 0x1F4) == edi) goto at67A664;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A4E1u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, 0x67A4ECu);
    if (u8(eax) != 0) goto at67A50A;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A4F7u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, 0x67A502u);
    if (u8(eax) == 0) goto at67A664;
at67A50A:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A511u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, 0x67A51Cu);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67A535;
    enter(c, esp, 0x658A60u, 0x67A527u);
    ebx = memory<u32>(eax);
    if (ebx == edi) goto at67A548;
    ebx += 0x72Cu;
    goto at67A54A;
at67A535:
    enter(c, esp, 0x658A60u, 0x67A53Au);
    ebx = memory<u32>(eax);
    if (ebx == edi) goto at67A548;
    ebx += 0x1188u;
    goto at67A54A;
at67A548:
    ebx = 0;
at67A54A:
    ecx = memory<u32>(esi + 0x324);
    eax = memory<u32>(ebx + 0x4C);
    ecx = ecx * 0x58u;
    ecx += eax;
    push(c, ecx);
    ecx = esp + 0xD4;
    enter(c, esp, 0x65CA50u, 0x67A565u);  // AirOpsSlotRecord_Assign
    if (memory<u32>(esp + 0xFC) != 5) goto at67A664;
    edx = memory<u32>(esp + 0xD4);
    push(c, edx);
    ecx = ebx;
    enter(c, esp, 0x6BF310u, 0x67A582u);  // AirOps_StockCount
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = memory<u32>(esi + 0x2B4);
    if (less || zero) goto at67A664;
    if (s32(eax) < s32(ecx)) ecx = eax;
    eax = memory<u32>(esp + 0xD4);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x324);
    push(c, eax);
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, 0x6C4780u, 0x67A5ACu);  // thunk_BSP_AirOps_FillSlot
    edx = memory<u32>(0xE188A8u);
    eax = memory<u32>(edx + 0x18EC);
    ecx = memory<u32>(esi + 0x21C);
    push(c, eax);
    eax = memory<u32>(esi + 0x324);
    push(c, ecx);
    push(c, 3);
    push(c, eax);
    push(c, ebx);
    ecx = esp + 0x154;
    enter(c, esp, 0x656280u, 0x67A5D6u);  // SessionMessage130_Construct
    ebx = memory<u32>(ebx + 0x7C);
    push(c, edi);
    push(c, edi);
    push(c, eax);
    ecx = ebx;
    memory<u8>(esp + 0x1E8) = u8(0x61u);
    enter(c, esp, 0x77C2A0u, 0x67A5EBu);  // Session_RouteMessage
    memory<u8>(esp + 0x1DC) = u8(0x60u);
    goto at67A664;
at67A5F5:
    if (u8(eax) == 0) goto at67A664;
    eax = memory<u32>(esi + 0x5C);
    eax -= 1;
    if (eax == 0) goto at67A64B;
    eax -= 1;
    if (eax != 0) goto at67A664;
    if (memory<u32>(0xE188D8u) == edi) goto at67A664;
    ecx = memory<u32>(0xE198C4u);
    edx = memory<u32>(ecx + 0xCC);
    eax = memory<u32>(edx + 0x4C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (!zero) goto at67A62A;
    enter(c, esp, 0x65F170u, 0x67A628u);  // SupportManager_PlayUnavailableSound
    goto at67A664;
at67A62A:
    push(c, eax);
at67A62B:
    enter(c, esp, 0x65BE80u, 0x67A630u);  // HudSupportManagerScreen_SetTrackedUnitTarget
    { const u32 bits = memory<u32>(esi + 0xC); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(0xD7A218u); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at67A664;
    ecx = esi;
    enter(c, esp, 0x673A10u, 0x67A649u);  // HudSupportManager_ConfirmOrder
    goto at67A664;
at67A64B:
    ecx = esi;
    memory<u8>(esi + 0x71) = u8(0);
    enter(c, esp, 0x66D020u, 0x67A656u);  // HudSupportManagerScreen_RefreshSelection
    ecx = esi;
    enter(c, esp, 0x65F2C0u, 0x67A65Du);  // SupportManager_PlaySpToUnitSound
    memory<u32>(esi + 0x60) = 1;
at67A664:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x100u);
    enter(c, esp, 0x4C43C0u, 0x67A674u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at67A686;
    ecx = esi;
    memory<u32>(esi + 0x5C) = 1;
    enter(c, esp, 0x65F2C0u, 0x67A686u);  // SupportManager_PlaySpToUnitSound
at67A686:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x102u);
    enter(c, esp, 0x4C43C0u, 0x67A696u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at67AAA7;
    if (memory<u32>(esi + 0x5C) != 0) goto at67AAA7;
    if (memory<u32>(esi + 0x34C) == 0) goto at67A7F1;
    if (memory<u32>(esi + 0x3B4) == 0) goto at67AAA7;
    ecx = memory<u32>(esi + 0x3E4);
    ebx = memory<u32>(ecx);
    eax = esi + 0x3E0;
    memory<u32>(esp + 0x2C) = eax;
    eax = memory<u32>(esi + 0x3E8);
    { const u32 left = memory<u32>(esi + 0x2C4), right = eax, result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x30) = ebx;
    if (carry) goto at67A6EF;
    eax += 0xFFFFFFFFu;
    memory<u32>(esi + 0x2C4) = eax;
at67A6EF:
    edi = 0;
    if (s32(memory<u32>(esi + 0x2C4)) <= s32(edi)) goto at67A718;
at67A6F9:
    push(c, 0);
    eax = esp + 0x64;
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, 0x658FE0u, 0x67A709u);
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x2C4))) goto at67A6F9;
    ebx = memory<u32>(esp + 0x30);
at67A718:
    if (memory<u32>(esp + 0x2C) != 0) goto at67A724;
    enter(c, esp, 0xBF6713u, 0x67A724u);  // LIBCRT_unmatched_00bf6713
at67A724:
    ecx = memory<u32>(esp + 0x2C);
    if (ebx != memory<u32>(ecx + 4)) goto at67A732;
    enter(c, esp, 0xBF6713u, 0x67A732u);  // LIBCRT_unmatched_00bf6713
at67A732:
    if (memory<u8>(ebx + 0x14) == 0) goto at67AAA7;
    edx = memory<u32>(esp + 0x2C);
    if (ebx != memory<u32>(edx + 4)) goto at67A74A;
    enter(c, esp, 0xBF6713u, 0x67A74Au);  // LIBCRT_unmatched_00bf6713
at67A74A:
    ecx = memory<u32>(ebx + 0x18);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esi + 0x220) = ecx;
    if (zero) goto at67AAA7;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x18u);
    enter(c, esp, edx, 0x67A764u);
    if (u8(eax) == 0) goto at67AAA7;
    ecx = memory<u32>(esi + 0x220);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x174);
    enter(c, esp, edx, 0x67A77Cu);
    if (eax == 0xE08F98u) goto at67A7B3;
    ecx = memory<u32>(esi + 0x220);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x174);
    enter(c, esp, edx, 0x67A793u);
    if (eax == 0xE08FA0u) goto at67A7B3;
at67A79A:
    push(c, 1);
    ecx = esp + 0x144;
    enter(c, esp, 0x4F1830u, 0x67A7A8u);  // CommandTarget_InitializeRawStorage
    push(c, eax);
    push(c, 0xE08F98u);
    goto at67AA9C;
at67A7B3:
    push(c, 1);
    ecx = esp + 0x144;
    enter(c, esp, 0x4F1830u, 0x67A7C1u);  // CommandTarget_InitializeRawStorage
    ecx = memory<u32>(esi + 0x220);
    push(c, eax);
    push(c, 0xE08F08u);
    enter(c, esp, 0x77D600u, 0x67A7D2u);  // Entity_IssueCommand
    fpu.push(1.0);
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xBC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, 0x67A7ECu);
    goto at67AAA7;
at67A7F1:
    if (memory<u32>(esi + 0x1F4) == 0) goto at67AAA7;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A80Bu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x67A816u);
    if (u8(eax) != 0) goto at67A834;
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A821u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x67A82Cu);
    if (u8(eax) == 0) goto at67AA2C;
at67A834:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A83Bu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x67A846u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67A85E;
    enter(c, esp, 0x658A60u, 0x67A851u);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67A870;
    eax += 0x72Cu;
    goto at67A872;
at67A85E:
    enter(c, esp, 0x658A60u, 0x67A863u);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67A870;
    eax += 0x1188u;
    goto at67A872;
at67A870:
    eax = 0;
at67A872:
    ecx = memory<u32>(esi + 0x324);
    eax = memory<u32>(eax + 0x4C);
    ecx = ecx * 0x58u;
    ecx += eax;
    push(c, ecx);
    ecx = esp + 0xD4;
    enter(c, esp, 0x65CA50u, 0x67A88Du);  // AirOpsSlotRecord_Assign
    if (memory<u32>(esp + 0xFC) != 2) goto at67AA2C;
    { const u8 left = memory<u8>(esp + 0x104), right = 0, result = u8(left - right); zero = result == 0; }
    x0 = {};
    memory<u32>(esp + 0xFC) = 1;
    memory<u32>(esp + 0x100) = x0.u[0];
    if (zero) goto at67A8D5;
    { const u32 bits = memory<u32>(0xCE3850u); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x100) = x0.u[0];
    memory<u8>(esp + 0x104) = u8(0);
at67A8D5:
    ecx = ebx;
    enter(c, esp, 0x658A60u, 0x67A8DCu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x67A8E7u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67A900;
    enter(c, esp, 0x658A60u, 0x67A8F2u);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67A913;
    edi = eax + 0x72C;
    goto at67A915;
at67A900:
    enter(c, esp, 0x658A60u, 0x67A905u);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67A913;
    edi = eax + 0x1188;
    goto at67A915;
at67A913:
    edi = 0;
at67A915:
    ecx = memory<u32>(0xE188A8u);
    edx = memory<u32>(ecx + 0x18EC);
    ecx = ebx;
    memory<u32>(esp + 0x2C) = edx;
    enter(c, esp, 0x658A60u, 0x67A92Cu);
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(eax);
    eax = memory<u32>(esi + 0x324);
    push(c, ecx);
    push(c, edx);
    push(c, 2);
    push(c, eax);
    push(c, edi);
    ecx = esp + 0x154;
    enter(c, esp, 0x656280u, 0x67A94Au);  // SessionMessage130_Construct
    ecx = memory<u32>(edi + 0x7C);
    push(c, 0);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0x1E8) = u8(0x62u);
    enter(c, esp, 0x77C2A0u, 0x67A95Fu);  // Session_RouteMessage
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    memory<u8>(esp + 0x1E0) = u8(0x60u);
    enter(c, esp, eax, 0x67A97Du);
    ecx = edi;
    memory<u32>(esi + 0x5C) = 1;
    enter(c, esp, 0x656250u, 0x67A98Bu);  // LockedRecord_ReadAt50
    ecx = eax;
    eax = memory<u32>(esi + 0x324);
    eax += 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx = edx;
    if (ebx == memory<u32>(esi + 0x324)) goto at67AAA7;
at67A9A7:
    eax = memory<u32>(edi + 0x4C);
    edx = ebx;
    edx = edx * 0x58u;
    edx += eax;
    push(c, edx);
    ecx = esp + 0xD4;
    enter(c, esp, 0x65CA50u, 0x67A9BEu);  // AirOpsSlotRecord_Assign
    ecx = memory<u32>(esp + 0xF8);
    { const u32 result = u32(ecx); zero = result == 0; }
    eax = memory<u32>(esp + 0xFC);
    if (zero) goto at67A9DA;
    if (eax == 3) goto at67AA02;
    if (eax == 4) goto at67AA02;
at67A9DA:
    if (eax == 2) goto at67AA02;
    if (eax == 5) goto at67AA02;
    ecx = edi;
    enter(c, esp, 0x656250u, 0x67A9EBu);  // LockedRecord_ReadAt50
    ecx = eax;
    eax = ebx + 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx = edx;
    if (ebx != memory<u32>(esi + 0x324)) goto at67A9A7;
    goto at67AAA7;
at67AA02:
    memory<u32>(esi + 0x220) = ecx;
    memory<u32>(esi + 0x324) = ebx;
    memory<u32>(esi + 0x5C) = 0;
    ebx = memory<u32>(esi + ebx * 4 + 0xDC);
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebx;
    enter(c, esp, eax, 0x67AA27u);
    goto at67AAA7;
at67AA2C:
    ecx = memory<u32>(esi + 0x220);
    if (ecx == 0) goto at67AAA7;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x18u);
    enter(c, esp, eax, 0x67AA3Fu);
    if (u8(eax) != 0) goto at67AA56;
    ecx = memory<u32>(esi + 0x220);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    enter(c, esp, eax, 0x67AA52u);
    if (u8(eax) == 0) goto at67AAA7;
at67AA56:
    ecx = memory<u32>(esi + 0x220);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x174);
    enter(c, esp, eax, 0x67AA66u);
    if (eax == 0xE08F98u) goto at67AA88;
    ecx = memory<u32>(esi + 0x220);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x174);
    enter(c, esp, eax, 0x67AA7Du);
    if (eax != 0xE08FA0u) goto at67A79A;
at67AA88:
    push(c, 1);
    ecx = esp + 0x144;
    enter(c, esp, 0x4F1830u, 0x67AA96u);  // CommandTarget_InitializeRawStorage
    push(c, eax);
    push(c, 0xE08F08u);
at67AA9C:
    ecx = memory<u32>(esi + 0x220);
    enter(c, esp, 0x77D600u, 0x67AAA7u);  // Entity_IssueCommand
at67AAA7:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x101u);
    enter(c, esp, 0x4C43C0u, 0x67AAB7u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at67AED4;
    eax = memory<u32>(esi + 0x5C);
    if (eax != 1) goto at67AD03;
    if (memory<u32>(esi + 0x1F4) == 0) goto at67AB60;
    { const u32 left = memory<u32>(esi + 0x300), right = 0, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(0xE188A8u);
    edi = memory<u32>(ecx + 0x18EC);
    if (!zero) goto at67AAF2;
    enter(c, esp, 0xBF6713u, 0x67AAF2u);  // LIBCRT_unmatched_00bf6713
at67AAF2:
    edx = memory<u32>(esi + 0x300);
    eax = memory<u32>(esi + 0x304);
    if (eax != memory<u32>(edx + 4)) goto at67AB08;
    enter(c, esp, 0xBF6713u, 0x67AB08u);  // LIBCRT_unmatched_00bf6713
at67AB08:
    ecx = memory<u32>(esi + 0x304);
    eax = memory<u32>(ecx + 8);
    eax = memory<u32>(eax + 0x188);
    if (eax == 9) goto at67AB20;
    if (eax != edi) goto at67AB60;
at67AB20:
    if (memory<u32>(esi + 0x300) != 0) goto at67AB2E;
    enter(c, esp, 0xBF6713u, 0x67AB2Eu);  // LIBCRT_unmatched_00bf6713
at67AB2E:
    edx = memory<u32>(esi + 0x300);
    eax = memory<u32>(esi + 0x304);
    if (eax != memory<u32>(edx + 4)) goto at67AB44;
    enter(c, esp, 0xBF6713u, 0x67AB44u);  // LIBCRT_unmatched_00bf6713
at67AB44:
    ecx = memory<u32>(esi + 0x304);
    edx = memory<u32>(ecx + 8);
    eax = memory<u32>(0xE198C4u);
    ecx = memory<u32>(eax + 0x40);
    push(c, edx);
    enter(c, esp, 0x647300u, 0x67AB5Bu);  // InGameHudRoot_SetSpectatedUnit
    goto at67AED4;
at67AB60:
    if (memory<u32>(esi + 0x34C) == 0) goto at67AED4;
    esi += 0x350u;
    if (memory<u32>(esi) != 0) goto at67AB7D;
    enter(c, esp, 0xBF6713u, 0x67AB7Du);  // LIBCRT_unmatched_00bf6713
at67AB7D:
    ecx = memory<u32>(esi);
    edx = memory<u32>(esi + 4);
    if (edx != memory<u32>(ecx + 4)) goto at67AB8C;
    enter(c, esp, 0xBF6713u, 0x67AB8Cu);  // LIBCRT_unmatched_00bf6713
at67AB8C:
    edi = memory<u32>(esi + 4);
    eax = memory<u32>(edi + 8);
    edi += 8;
    ecx = edi + 4;
    push(c, ecx);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x50) = eax;
    enter(c, esp, 0x5AAAF0u, 0x67ABA6u);
    edx = memory<u32>(edi + 0x10);
    edi = memory<u32>(esp + 0x4C);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x5C) = edx;
    enter(c, esp, 0x5A0B80u, 0x67ABBAu);
    if (edi == 0) goto at67ABD1;
    eax = memory<u32>(0xE198C4u);
    ecx = memory<u32>(eax + 0x40);
    push(c, edi);
    enter(c, esp, 0x647300u, 0x67ABCCu);  // InGameHudRoot_SetSpectatedUnit
    goto at67AED4;
at67ABD1:
    ecx = esi;
    enter(c, esp, 0x658B50u, 0x67ABD8u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x5AAAF0u, 0x67ABE5u);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x67ABFBu);
    edx = memory<u32>(eax);
    edi = memory<u32>(edx + 0x3C);
    ecx = esp + 0x4C;
    enter(c, esp, 0x5A0B80u, 0x67AC09u);
    if (edi == 0) goto at67AED4;
    ecx = esi;
    enter(c, esp, 0x658B50u, 0x67AC18u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x5AAAF0u, 0x67AC25u);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x63u);
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x67AC43u);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, 0x67AC51u);
    ecx = esp + 0x4C;
    setLow(ebx, u8(eax));
    memory<u8>(esp + 0x1DC) = u8(0x60u);
    enter(c, esp, 0x5A0B80u, 0x67AC64u);
    if (u8(ebx) == 0) goto at67AED4;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67AC77u);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at67ACAF;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67AC86u);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at67ACAF;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67AC96u);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at67ACAF;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x67ACA6u);  // Game_GetEffectiveGameMode
    if (eax != 3) goto at67AED4;
at67ACAF:
    ecx = esi;
    enter(c, esp, 0x658B50u, 0x67ACB6u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, 0x5AAAF0u, 0x67ACC3u);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x64u);
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, 0x59FB60u, 0x67ACE1u);
    edx = memory<u32>(eax);
    eax = memory<u32>(edx + 0x3C);
    ecx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(ecx + 0x40);
    push(c, eax);
    enter(c, esp, 0x647300u, 0x67ACF5u);  // InGameHudRoot_SetSpectatedUnit
    ecx = esp + 0x4C;
    enter(c, esp, 0x5A0B80u, 0x67ACFEu);
    goto at67AED4;
at67AD03:
    if (eax != 0) goto at67AED4;
    if (memory<u32>(esi + 0x34C) == eax) goto at67ADB9;
    ecx = memory<u32>(esi + 0x3E8);
    if (ecx == 0) goto at67ADB9;
    { const u32 left = memory<u32>(esi + 0x2C4), right = ecx, result = u32(left - right); carry = left < right; }
    edx = memory<u32>(esi + 0x3E4);
    ebx = memory<u32>(edx);
    eax = esi + 0x3E0;
    memory<u32>(esp + 0x30) = ebx;
    memory<u32>(esp + 0x2C) = eax;
    if (carry) goto at67AD4C;
    ecx += 0xFFFFFFFFu;
    memory<u32>(esi + 0x2C4) = ecx;
at67AD4C:
    edi = 0;
    if (s32(memory<u32>(esi + 0x2C4)) <= s32(edi)) goto at67AD75;
at67AD56:
    push(c, 0);
    edx = esp + 0x64;
    push(c, edx);
    ecx = esp + 0x34;
    enter(c, esp, 0x658FE0u, 0x67AD66u);
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x2C4))) goto at67AD56;
    ebx = memory<u32>(esp + 0x30);
at67AD75:
    edi = memory<u32>(esp + 0x2C);
    if (edi != 0) goto at67AD82;
    enter(c, esp, 0xBF6713u, 0x67AD82u);  // LIBCRT_unmatched_00bf6713
at67AD82:
    if (ebx != memory<u32>(edi + 4)) goto at67AD8C;
    enter(c, esp, 0xBF6713u, 0x67AD8Cu);  // LIBCRT_unmatched_00bf6713
at67AD8C:
    if (memory<u8>(ebx + 0x14) == 0) goto at67ADAA;
    if (ebx != memory<u32>(edi + 4)) goto at67AD9C;
    enter(c, esp, 0xBF6713u, 0x67AD9Cu);  // LIBCRT_unmatched_00bf6713
at67AD9C:
    eax = memory<u32>(ebx + 0x18);
    memory<u32>(esi + 0x220) = eax;
    goto at67AE5E;
at67ADAA:
    memory<u32>(esi + 0x220) = 0;
    goto at67AE5E;
at67ADB9:
    if (memory<u32>(esi + 0x1F4) == 0) goto at67AE5E;
    edi = esi + 0x300;
    ecx = edi;
    enter(c, esp, 0x658A60u, 0x67ADD3u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x67ADDEu);
    if (u8(eax) != 0) goto at67ADF8;
    ecx = edi;
    enter(c, esp, 0x658A60u, 0x67ADE9u);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x67ADF4u);
    if (u8(eax) == 0) goto at67AE5E;
at67ADF8:
    ecx = edi;
    enter(c, esp, 0x658A60u, 0x67ADFFu);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x67AE0Au);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = edi;
    if (zero) goto at67AE22;
    enter(c, esp, 0x658A60u, 0x67AE15u);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67AE34;
    eax += 0x72Cu;
    goto at67AE36;
at67AE22:
    enter(c, esp, 0x658A60u, 0x67AE27u);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67AE34;
    eax += 0x1188u;
    goto at67AE36;
at67AE34:
    eax = 0;
at67AE36:
    ecx = memory<u32>(esi + 0x324);
    eax = memory<u32>(eax + 0x4C);
    ecx = ecx * 0x58u;
    ecx += eax;
    push(c, ecx);
    ecx = esp + 0xD4;
    enter(c, esp, 0x65CA50u, 0x67AE51u);  // AirOpsSlotRecord_Assign
    edx = memory<u32>(esp + 0xF8);
    memory<u32>(esi + 0x220) = edx;
at67AE5E:
    ecx = memory<u32>(esi + 0x220);
    if (ecx == 0) goto at67AE9A;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x18u);
    enter(c, esp, edx, 0x67AE71u);
    if (u8(eax) != 0) goto at67AE88;
    ecx = memory<u32>(esi + 0x220);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0xFu);
    enter(c, esp, edx, 0x67AE84u);
    if (u8(eax) == 0) goto at67AE9A;
at67AE88:
    eax = memory<u32>(esi + 0x220);
    eax = memory<u32>(eax + 0x3D0);
    memory<u32>(esi + 0x458) = eax;
at67AE9A:
    esi = memory<u32>(esi + 0x220);
    if (esi == 0) goto at67AED4;
    ecx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(ecx + 0x40);
    push(c, esi);
    enter(c, esp, 0x647300u, 0x67AEB3u);  // InGameHudRoot_SetSpectatedUnit
    edx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(edx + 0x54);
    enter(c, esp, 0x5A4860u, 0x67AEC1u);  // HudMapScreen_ClearSpeakingIcon
    enter(c, esp, 0x4BEC00u, 0x67AEC6u);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    ecx += 0x3600u;
    enter(c, esp, 0xA91E20u, 0x67AED4u);  // InputAction_Reset
at67AED4:
    ecx = memory<u32>(esp + 0x80);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    if (zero) goto at67AEFE;
    eax = memory<u32>(esp + 0x7C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x67AEF7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x67AEFEu);  // SizedStoragePool_ReturnBlock
at67AEFE:
    ecx = esp + 0xD0;
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    enter(c, esp, 0x6BC690u, 0x67AF15u);  // AirOpsSlotRecord_Destruct
at67AF15:
    ecx = memory<u32>(esp + 0x1D4);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {0x675C40, "auto_menu", "HudSupportManagerScreen_Update", enter_675C40},
};
const bool installed = install(rows);
}  // namespace
}
