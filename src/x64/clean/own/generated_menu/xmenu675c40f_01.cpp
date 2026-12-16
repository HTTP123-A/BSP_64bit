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
    push(c, game::exe::fn::eh::BSP_HudSupportManagerScreen_Update);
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
    eax = memory<u32>(game::exe::var::view);
    eax = memory<u32>(eax + 0xC4);
    ecx = memory<u32>(eax + 0x64);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x7D);
    esp -= 8;
    { const u8 left = memory<u8>(game::exe::var::data::gamepadPresent), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    ecx = esp;
    memory<u32>(esp + 0x34) = esp;
    if (!zero) goto at675CE6;
    push(c, game::exe::var::text::ingame_sm_annoying_message_pc);  // "ingame.sm_annoying_message_pc"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x98);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0xC4);
    goto at675CFC;
at675CE6:
    push(c, game::exe::var::text::ingame_sm_annoying_message_xbox);  // "ingame.sm_annoying_message_xbox"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xB0);  // NativeString_Assign
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0xC4);
at675CFC:
    enter(c, esp, game::exe::fn::hud::BSP_HudWarningScreen_SetWarning2Text, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xC1);  // HudWarningScreen_SetWarning2Text
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x61F) != u8(ebx)) goto at67AF15;
    if (memory<u8>(eax + 0x620) != u8(ebx)) goto at67AF15;
    if (memory<u32>(esi + 0x5C) != 2) goto at675D97;
    if (memory<u32>(esi + 0x34C) == ebx) goto at675D97;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xF9);
    push(c, eax);
    ecx = esp + 0x130;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_00668540, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x106);  // IntListIntRecord_Assign_00668540
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    ebx = 1;
    memory<u32>(esp + 0x1DC) = 0;
    memory<u32>(esp + 0x14) = ebx;
    if (zero) goto at675D97;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x126);
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_00668540, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x130);  // IntListIntRecord_Assign_00668540
    ecx = memory<u32>(game::exe::var::theGame);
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
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x16D);
at675DAD:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    if (zero) goto at675DCC;
    ecx = esp + 0x130;
    ebx &= 0xFFFFFFFEu;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x18C);
at675DCC:
    if (memory<u8>(esp + 0x13) == 0) goto at675E0B;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSiteIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x19A);  // HudSupportManagerScreen_RefreshSiteIcons
    edi = 0;
    ecx = esi;
    memory<u32>(esi + 0x3A4) = edi;
    memory<u32>(esi + 0x2A0) = edi;
    memory<u32>(esi + 0x308) = edi;
    memory<u32>(esi + 0x30C) = edi;
    memory<u32>(esi + 0x5C) = 1;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1C2);  // HudSupportManager_SyncCursorIterators
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1C9);  // HudSupportManager_ClearLoadoutIcons
    goto at675E0D;
at675E0B:
    edi = 0;
at675E0D:
    if (memory<u32>(esi + 0x5C) != 2) goto at676071;
    if (memory<u32>(esi + 0x34C) == edi) goto at676071;
    ecx = esi + 0x350;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1EE);
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_00668540, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1F8);  // IntListIntRecord_Assign_00668540
    eax += 4;
    push(c, eax);
    ecx = esp + 0x64;
    memory<u32>(esp + 0x1E0) = 1;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x210);
    ecx = esp + 0x50;
    memory<u8>(esp + 0x1DC) = u8(3);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x221);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x26B);
    if (u8(eax) == 0) goto at675EFD;
    push(c, game::exe::var::text::InferiorFailure);  // "InferiorFailure"
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x27D);  // NativeString_Assign
    ecx = memory<u32>(edi + 0x3C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x198);
    eax = esp + 0x3A;
    push(c, eax);
    push(c, 0);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u8>(esp + 0x1E8) = u8(4);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x29E);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x1DC) = u8(3);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2AF);  // NativeString_DestroyStorage
    if (memory<u8>(esp + 0x3A) == 0) goto at675F59;
    memory<u8>(esp + 0x3B) = u8(1);
    goto at675F59;
at675EFD:
    ecx = memory<u32>(edi + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C9);
    if (u8(eax) == 0) goto at675F59;
    push(c, game::exe::var::text::InferiorFailure);  // "InferiorFailure"
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2DB);  // NativeString_Assign
    ecx = memory<u32>(edi + 0x3C);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x198);
    edx = esp + 0x3A;
    push(c, edx);
    push(c, 0);
    edx = esp + 0x44;
    push(c, edx);
    memory<u8>(esp + 0x1E8) = u8(5);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2FC);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x1DC) = u8(3);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x30D);  // NativeString_DestroyStorage
    if (memory<u8>(esp + 0x3A) == 0) goto at675F59;
    memory<u8>(esp + 0x13) = u8(1);
at675F59:
    edi = memory<u32>(esp + 0x30);
    if (edi != memory<u32>(esp + 0x64)) goto at675F68;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x328);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x369);  // LIBCRT_unmatched_00bf6713
at675FA9:
    if (edi == memory<u32>(esp + 0x20)) goto at67605B;
    if (memory<u8>(esp + 0x3B) == 0) goto at675FD7;
    if (edi != memory<u32>(esi + 0x380)) goto at675FC7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x387);  // LIBCRT_unmatched_00bf6713
at675FC7:
    ecx = memory<u32>(edi + 8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    push(c, 6);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x393);
    if (u8(eax) != 0) goto at67600C;
at675FD7:
    if (memory<u8>(esp + 0x13) == 0) goto at675FFB;
    if (edi != memory<u32>(esi + 0x380)) goto at675FEB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3AB);  // LIBCRT_unmatched_00bf6713
at675FEB:
    ecx = memory<u32>(edi + 8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    push(c, 0xFu);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3B7);
    if (u8(eax) != 0) goto at67600C;
at675FFB:
    if (edi != memory<u32>(esi + 0x380)) goto at676008;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C8);  // LIBCRT_unmatched_00bf6713
at676008:
    edi = memory<u32>(edi);
    goto at675F90;
at67600C:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSiteIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3D3);  // HudSupportManagerScreen_RefreshSiteIcons
    edi = 0;
    ecx = esi;
    memory<u32>(esi + 0x3A4) = edi;
    memory<u32>(esi + 0x2A0) = edi;
    memory<u32>(esi + 0x308) = edi;
    memory<u32>(esi + 0x30C) = edi;
    memory<u32>(esi + 0x5C) = 1;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3FB);  // HudSupportManager_SyncCursorIterators
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x402);  // HudSupportManager_ClearLoadoutIcons
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BuildEntries, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x409);  // HudSupportManagerScreen_BuildEntries
    memory<u32>(esi + 0x310) = edi;
    memory<u32>(esi + 0x324) = edi;
    memory<u32>(esi + 0x314) = edi;
at67605B:
    ecx = esp + 0x60;
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x42F);
    edi = 0;
at676071:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_StepCatalogRingScroll, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x43F);  // HudSupportManager_StepCatalogRingScroll
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_StepSlotRingScroll, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x44D);  // HudSupportManager_StepSlotRingScroll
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_LayoutScrollRows, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x493);  // HudSupportManagerScreen_LayoutScrollRows
at6760D3:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateNameLabelFade, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4A1);  // HudSupportManagerScreen_UpdateNameLabelFade
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4AC);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at6760F8;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RebuildLists, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4B8);  // HudSupportManager_RebuildLists
at6760F8:
    if (memory<u8>(esi + 0x2DC) != 0) goto at676124;
    if (memory<u8>(esi + 0x2C1) != 0) goto at676124;
    if (s32(memory<u32>(esi + 0x298)) <= 4) goto at676124;
    if (memory<u32>(esi + 0x34C) == edi) goto at676124;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ShowArrowsF8, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4E2);  // HudSupportManager_ShowArrowsF8
    goto at676140;
at676124:
    ecx = memory<u32>(esi + 0xF8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4F2);
    ecx = memory<u32>(esi + 0xFC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x500);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ShowArrows100, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x534);  // HudSupportManager_ShowArrows100
    goto at676192;
at676176:
    ecx = memory<u32>(esi + 0x100);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x544);
    ecx = memory<u32>(esi + 0x104);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x552);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ShowArrows100, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x586);  // HudSupportManager_ShowArrows100
    goto at6761E4;
at6761C8:
    ecx = memory<u32>(esi + 0x100);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x596);
    ecx = memory<u32>(esi + 0x104);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5A4);
at6761E4:
    if (memory<u32>(esi + 0x2C8) == edi) goto at676226;
    if (memory<u8>(esi + 0x2C1) != 0) goto at676203;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollBack, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5BC);  // HudSupportManagerScreen_BeginScrollBack
    memory<u32>(esi + 0x2C8) += 0xFFFFFFFFu;
at676203:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esi + 0x154) = u8(0);
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_StepSlotRingScroll, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5D8);  // HudSupportManager_StepSlotRingScroll
    ecx = memory<u32>(esi + 0xDC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5E6);
at676226:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_PruneLargeSlots, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5ED);  // HudSupportManager_PruneLargeSlots
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateMapIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5F4);  // HudSupportManagerScreen_UpdateMapIcons
    if (memory<u8>(esi + 0x2B0) == 0) goto at676254;
    if (memory<u8>(esi + 0x2C0) != 0) goto at676254;
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::render::BSP_HudSupportManagerScreen_UpdateSlotHighlights, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x614);  // HudSupportManagerScreen_UpdateSlotHighlights
at676254:
    eax = 0;
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = eax;
    memory<u32>(esp + 0x38) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x62B);  // NativeString_Resize
    edi = memory<u32>(esp + 0x30);
    if (edi == 0) goto at676289;
    eax = memory<u32>(esp + 0x2C);
    eax += 1;
    push(c, eax);
    push(c, game::exe::var::text::SM1STUSE);  // "SM1STUSE"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x646);  // _memcpy
    esp += 0xCu;
at676289:
    memory<u32>(esp + 0x1DC) = 6;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x659);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x665);  // AwardTracker_CopyActiveHintName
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
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x68C);  // __stricmp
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x6AE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x6B5);  // SizedStoragePool_ReturnBlock
at6762F5:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    if (zero) goto at67631B;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x6D4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x6DB);  // SizedStoragePool_ReturnBlock
at67631B:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(esi + 0x5C);
    if (eax != 1) goto at676595;
    push(c, game::exe::var::text::SMPERMANENTSPLEVEL);  // "SMPERMANENTSPLEVEL"
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x700);  // NativeString_Assign
    ebx |= 4;
    memory<u32>(esp + 0x1DC) = 7;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x717);  // AwardTracker_GetSingleton
    ecx = esp + 0x1C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x723);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x2C;
    ebx |= 8;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 8;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x741);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at6763AD;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x74A);  // AwardTracker_GetSingleton
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x756);  // AwardTracker_CopyActiveHintName
    ebx |= 0x10u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 9;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at6763E8;
at6763AD:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x772);  // AwardTracker_GetSingleton
    edx = esp + 0x3C;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x77E);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x20u;
    memory<u32>(esp + 0x1DC) = 0xAu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x797);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::isActiveHintBlocking, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x79F);  // AwardTracker_IsActiveHintBlocking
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x7DC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x7E3);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x812);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x819);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x848);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x84F);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x879);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x880);  // SizedStoragePool_ReturnBlock
at6764C0:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x2C;
    if (!zero) goto at67653E;
    push(c, game::exe::var::text::SMPERMANENTSPLEVEL);  // "SMPERMANENTSPLEVEL"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x8B1);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x30;
    push(c, edx);
    memory<u32>(esp + 0x1E4) = 0xBu;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x8C8);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x8CF);  // AwardTracker_TriggerHint
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at6770D8;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x8F2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x8F9);  // SizedStoragePool_ReturnBlock
    goto at6770D8;
at67653E:
    push(c, game::exe::var::text::SMPERMANENTSPLEVELSPECT);  // "SMPERMANENTSPLEVELSPECT"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x908);  // NativeString_Assign
    push(c, 0);
    eax = esp + 0x30;
    push(c, eax);
    memory<u32>(esp + 0x1E4) = 0xCu;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x91F);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x926);  // AwardTracker_TriggerHint
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at6770D8;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x949);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x950);  // SizedStoragePool_ReturnBlock
    goto at6770D8;
at676595:
    if (eax != 0) goto at676943;
    { const u8 left = memory<u8>(esi + 0x70), right = u8(eax), result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at67678B;
    push(c, game::exe::var::text::SMPERMANENTUNITLEVEL);  // "SMPERMANENTUNITLEVEL"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x974);  // NativeString_Assign
    ebx |= 0x40u;
    memory<u32>(esp + 0x1DC) = 0xDu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x98B);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x997);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x80u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0xEu;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x9B8);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676627;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x9C1);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x9CD);  // AwardTracker_CopyActiveHintName
    ebx |= 0x100u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFu;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676665;
at676627:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x9EC);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x9F8);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x200u;
    memory<u32>(esp + 0x1DC) = 0x10u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xA14);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::isActiveHintBlocking, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xA1C);  // AwardTracker_IsActiveHintBlocking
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xA50);  // NativeString_DestroyStorage
at676690:
    { const u32 result = u32(ebx & 0x100u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xEu;
    if (zero) goto at6766B6;
    ebx &= 0xFFFFFEFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xA76);  // NativeString_DestroyStorage
at6766B6:
    { const u8 result = u8(u8(ebx)); negative = s8(result) < 0; }
    memory<u32>(esp + 0x1DC) = 0xDu;
    if (!negative) goto at6766D8;
    ebx &= 0xFFFFFF7Fu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xA98);  // NativeString_DestroyStorage
at6766D8:
    { const u8 result = u8(u8(ebx) & 0x40u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    if (zero) goto at6766F4;
    ecx = esp + 0x1C;
    ebx &= 0xFFFFFFBFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xAB4);  // NativeString_DestroyStorage
at6766F4:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676753;
    push(c, game::exe::var::text::SMPERMANENTUNITLEVEL);  // "SMPERMANENTUNITLEVEL"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xAE5);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x1E4) = 0x11u;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xAFC);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xB03);  // AwardTracker_TriggerHint
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    goto at6770CF;
at676753:
    push(c, game::exe::var::text::SMPERMANENTUNITLEVELSPECT);  // "SMPERMANENTUNITLEVELSPECT"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xB1D);  // NativeString_Assign
    push(c, 0);
    eax = esp + 0x20;
    push(c, eax);
    memory<u32>(esp + 0x1E4) = 0x12u;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xB34);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xB3B);  // AwardTracker_TriggerHint
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    goto at6770CF;
at67678B:
    push(c, game::exe::var::text::SMPERMANENTUNITLEVELPLANE);  // "SMPERMANENTUNITLEVELPLANE"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xB55);  // NativeString_Assign
    ebx |= 0x400u;
    memory<u32>(esp + 0x1DC) = 0x13u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xB6F);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xB7B);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x800u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x14u;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xB9C);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at67680B;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xBA5);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xBB1);  // AwardTracker_CopyActiveHintName
    ebx |= 0x1000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x15u;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676849;
at67680B:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xBD0);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xBDC);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x2000u;
    memory<u32>(esp + 0x1DC) = 0x16u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xBF8);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::isActiveHintBlocking, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xC00);  // AwardTracker_IsActiveHintBlocking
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xC34);  // NativeString_DestroyStorage
at676874:
    { const u32 result = u32(ebx & 0x1000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x14u;
    if (zero) goto at67689A;
    ebx &= 0xFFFFEFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xC5A);  // NativeString_DestroyStorage
at67689A:
    { const u32 result = u32(ebx & 0x800u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x13u;
    if (zero) goto at6768C0;
    ebx &= 0xFFFFF7FFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xC80);  // NativeString_DestroyStorage
at6768C0:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x400u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at6768E1;
    ecx = esp + 0x1C;
    ebx &= 0xFFFFFBFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xCA1);  // NativeString_DestroyStorage
at6768E1:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676929;
    push(c, game::exe::var::text::SMPERMANENTUNITLEVELPLANE);  // "SMPERMANENTUNITLEVELPLANE"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xCD2);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x17u;
    push(c, edx);
    goto at6770BC;
at676929:
    push(c, game::exe::var::text::SMPERMANENTUNITLEVELPLANESPECT);  // "SMPERMANENTUNITLEVELPLANESPECT"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xCF3);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x18u;
    goto at6770B5;
at676943:
    if (eax != 2) goto at6770D8;
    if (memory<u32>(esi + 0x34C) != 0) goto at676D17;
    if (memory<u32>(esi + 0x1F4) == 0) goto at676980;
    ecx = esi + 0x300;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xD2D);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xD38);
    if (u8(eax) != 0) goto at676D17;
at676980:
    ecx = memory<u32>(esi + 0x2A0);
    if (ecx == 0) goto at676B5B;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xD57);
    if (u8(eax) == 0) goto at676B5B;
    push(c, game::exe::var::text::SMPERMANENTSHIP);  // "SMPERMANENTSHIP"
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xD6D);  // NativeString_Assign
    ebx |= 0x400000u;
    memory<u32>(esp + 0x1DC) = 0x25u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xD87);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xD93);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x800000u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x26u;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xDB4);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676A23;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xDBD);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xDC9);  // AwardTracker_CopyActiveHintName
    ebx |= 0x1000000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x27u;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676A61;
at676A23:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xDE8);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xDF4);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x2000000u;
    memory<u32>(esp + 0x1DC) = 0x28u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xE10);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::isActiveHintBlocking, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xE18);  // AwardTracker_IsActiveHintBlocking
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xE4C);  // NativeString_DestroyStorage
at676A8C:
    { const u32 result = u32(ebx & 0x1000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x26u;
    if (zero) goto at676AB2;
    ebx &= 0xFEFFFFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xE72);  // NativeString_DestroyStorage
at676AB2:
    { const u32 result = u32(ebx & 0x800000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x25u;
    if (zero) goto at676AD8;
    ebx &= 0xFF7FFFFFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xE98);  // NativeString_DestroyStorage
at676AD8:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x400000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at676AF9;
    ecx = esp + 0x1C;
    ebx &= 0xFFBFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xEB9);  // NativeString_DestroyStorage
at676AF9:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676B41;
    push(c, game::exe::var::text::SMPERMANENTSHIP);  // "SMPERMANENTSHIP"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xEEA);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x29u;
    push(c, edx);
    goto at6770BC;
at676B41:
    push(c, game::exe::var::text::SMPERMANENTSHIPSPECT);  // "SMPERMANENTSHIPSPECT"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xF0B);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x2Au;
    goto at6770B5;
at676B5B:
    push(c, game::exe::var::text::SMPERMANENTPLANE);  // "SMPERMANENTPLANE"
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xF29);  // NativeString_Assign
    ebx |= 0x4000000u;
    memory<u32>(esp + 0x1DC) = 0x2Bu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xF43);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xF4F);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x8000000u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x2Cu;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xF70);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676BDF;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xF79);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xF85);  // AwardTracker_CopyActiveHintName
    ebx |= 0x10000000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x2Du;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676C1D;
at676BDF:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xFA4);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xFB0);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x20000000u;
    memory<u32>(esp + 0x1DC) = 0x2Eu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xFCC);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::isActiveHintBlocking, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0xFD4);  // AwardTracker_IsActiveHintBlocking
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1008);  // NativeString_DestroyStorage
at676C48:
    { const u32 result = u32(ebx & 0x10000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x2Cu;
    if (zero) goto at676C6E;
    ebx &= 0xEFFFFFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x102E);  // NativeString_DestroyStorage
at676C6E:
    { const u32 result = u32(ebx & 0x8000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x2Bu;
    if (zero) goto at676C94;
    ebx &= 0xF7FFFFFFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1054);  // NativeString_DestroyStorage
at676C94:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x4000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at676CB5;
    ecx = esp + 0x1C;
    ebx &= 0xFBFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1075);  // NativeString_DestroyStorage
at676CB5:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676CFD;
    push(c, game::exe::var::text::SMPERMANENTPLANE);  // "SMPERMANENTPLANE"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x10A6);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x2Fu;
    push(c, edx);
    goto at6770BC;
at676CFD:
    push(c, game::exe::var::text::SMPERMANENTPLANESPECT);  // "SMPERMANENTPLANESPECT"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x10C7);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x30u;
    goto at6770B5;
at676D17:
    ecx = memory<u32>(esi + 0x3A4);
    if (ecx == 0) goto at676F05;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x10EE);
    if (u8(eax) != 0) goto at676D49;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 6);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1101);
    if (u8(eax) == 0) goto at676F05;
at676D49:
    push(c, game::exe::var::text::SMPERMANENTSHIP);  // "SMPERMANENTSHIP"
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1117);  // NativeString_Assign
    ebx |= 0x4000u;
    memory<u32>(esp + 0x1DC) = 0x19u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1131);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x113D);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x8000u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x1Au;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x115E);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676DCD;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1167);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1173);  // AwardTracker_CopyActiveHintName
    ebx |= 0x10000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x1Bu;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676E0B;
at676DCD:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1192);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x119E);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x20000u;
    memory<u32>(esp + 0x1DC) = 0x1Cu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x11BA);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::isActiveHintBlocking, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x11C2);  // AwardTracker_IsActiveHintBlocking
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x11F6);  // NativeString_DestroyStorage
at676E36:
    { const u32 result = u32(ebx & 0x10000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x1Au;
    if (zero) goto at676E5C;
    ebx &= 0xFFFEFFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x121C);  // NativeString_DestroyStorage
at676E5C:
    { const u32 result = u32(ebx & 0x8000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x19u;
    if (zero) goto at676E82;
    ebx &= 0xFFFF7FFFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1242);  // NativeString_DestroyStorage
at676E82:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x4000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at676EA3;
    ecx = esp + 0x1C;
    ebx &= 0xFFFFBFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1263);  // NativeString_DestroyStorage
at676EA3:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at676EEB;
    push(c, game::exe::var::text::SMPERMANENTSHIP);  // "SMPERMANENTSHIP"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1294);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x1Du;
    push(c, edx);
    goto at6770BC;
at676EEB:
    push(c, game::exe::var::text::SMPERMANENTSHIPSPECT);  // "SMPERMANENTSHIPSPECT"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x12B5);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x1Eu;
    goto at6770B5;
at676F05:
    push(c, game::exe::var::text::SMPERMANENTPLANE);  // "SMPERMANENTPLANE"
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x12D3);  // NativeString_Assign
    ebx |= 0x40000u;
    memory<u32>(esp + 0x1DC) = 0x1Fu;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x12ED);  // AwardTracker_GetSingleton
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x12F9);  // AwardTracker_CopyActiveHintName
    edx = esp + 0x1C;
    ebx |= 0x80000u;
    push(c, edx);
    ecx = eax;
    memory<u32>(esp + 0x1E0) = 0x20u;
    memory<u32>(esp + 0x18) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x131A);  // NativeString_NotEqualCaseInsensitive
    if (u8(eax) != 0) goto at676F89;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1323);  // AwardTracker_GetSingleton
    ecx = esp + 0x3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x132F);  // AwardTracker_CopyActiveHintName
    ebx |= 0x100000u;
    { const u32 left = memory<u32>(eax), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x21u;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at676FC7;
at676F89:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x134E);  // AwardTracker_GetSingleton
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x135A);  // AwardTracker_CopyActiveHintName
    edi = eax;
    ebx |= 0x200000u;
    memory<u32>(esp + 0x1DC) = 0x22u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1376);  // AwardTracker_GetSingleton
    push(c, edi);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::isActiveHintBlocking, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x137E);  // AwardTracker_IsActiveHintBlocking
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x13B2);  // NativeString_DestroyStorage
at676FF2:
    { const u32 result = u32(ebx & 0x100000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x20u;
    if (zero) goto at677018;
    ebx &= 0xFFEFFFFFu;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x13D8);  // NativeString_DestroyStorage
at677018:
    { const u32 result = u32(ebx & 0x80000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x1Fu;
    if (zero) goto at67703E;
    ebx &= 0xFFF7FFFFu;
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x13FE);  // NativeString_DestroyStorage
at67703E:
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ebx & 0x40000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = edi;
    if (zero) goto at67705F;
    ecx = esp + 0x1C;
    ebx &= 0xFFFBFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x141F);  // NativeString_DestroyStorage
at67705F:
    if (memory<u8>(esp + 0x13) == 0) goto at6770D8;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x18CC);
    { const u8 left = memory<u8>(eax + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x1C;
    if (!zero) goto at6770A0;
    push(c, game::exe::var::text::SMPERMANENTPLANE);  // "SMPERMANENTPLANE"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x144C);  // NativeString_Assign
    push(c, 0);
    edx = esp + 0x20;
    memory<u32>(esp + 0x1E0) = 0x23u;
    push(c, edx);
    goto at6770BC;
at6770A0:
    push(c, game::exe::var::text::SMPERMANENTPLANESPECT);  // "SMPERMANENTPLANESPECT"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x146A);  // NativeString_Assign
    memory<u32>(esp + 0x1DC) = 0x24u;
at6770B5:
    push(c, 0);
    eax = esp + 0x20;
    push(c, eax);
at6770BC:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1481);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1488);  // AwardTracker_TriggerHint
    memory<u32>(esp + 0x1DC) = edi;
at6770CF:
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1498);  // NativeString_DestroyStorage
at6770D8:
    if (memory<u32>(esi + 0x5C) != 2) goto at6773D0;
    if (memory<u32>(esi + 0x34C) == 0) goto at6773D0;
    eax = memory<u32>(esi + 0x360);
    edi = memory<u32>(eax);
    if (edi != eax) goto at677100;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x14C0);  // LIBCRT_unmatched_00bf6713
at677100:
    { const u32 left = memory<u32>(esi + 0x350), right = 0, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(edi + 8);
    edx = memory<u16>(ecx + 0x174);
    edi = esi + 0x350;
    memory<u32>(esp + 0x14) = edx;
    if (!zero) goto at677122;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x14E2);  // LIBCRT_unmatched_00bf6713
at677122:
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    if (ecx != memory<u32>(eax + 4)) goto at677131;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x14F1);  // LIBCRT_unmatched_00bf6713
at677131:
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(eax + 0x10);
    ecx = memory<u32>(ecx);
    eax += 8;
    { const u32 left = ecx, right = memory<u32>(eax + 8), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = ecx;
    if (!zero) goto at67714E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x150A);  // LIBCRT_unmatched_00bf6713
    ecx = memory<u32>(esp + 0x20);
at67714E:
    edx = memory<u32>(ecx + 8);
    eax = memory<u16>(edx + 0x174);
    if (memory<u16>(esp + 0x14) == u16(eax)) goto at6773D0;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x152A);
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_00668540, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1534);  // IntListIntRecord_Assign_00668540
    eax = memory<u32>(eax);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x14) = eax;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1543);
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x154A);
    if (memory<u32>(esp + 0x14) == 0) goto at6771D6;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_00668540, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x155B);  // IntListIntRecord_Assign_00668540
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    push(c, 1);
    memory<u32>(esp + 0x1E0) = 0x31u;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1571);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x157D);  // GuiText_SetLocalisedCString
    ecx = esp + 0x50;
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1591);
    goto at677386;
at6771D6:
    eax += 4;
    push(c, eax);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x15A3);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 0x40000000u;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x32u;
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x15CE);
    edx = memory<u32>(eax);
    if (memory<u32>(edx + 0x3C) == 0) goto at67726C;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x15DD);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x64;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x15EA);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 0x80000000u;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x33u;
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1615);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1623);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (!zero) goto at677271;
at67726C:
    memory<u8>(esp + 0x13) = u8(0);
at677271:
    if (s32(ebx) >= 0) goto at677284;
    ecx = esp + 0x60;
    ebx &= 0x7FFFFFFFu;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1644);
at677284:
    { const u32 result = u32(ebx & 0x40000000u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    if (zero) goto at6772A0;
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1660);
at6772A0:
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1667);
    eax += 4;
    ecx = esp + 0x60;
    push(c, eax);
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1674);
    if (memory<u8>(esp + 0x13) == 0) goto at6772E3;
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x34u;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x169C);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    goto at677349;
at6772E3:
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x16B9);
    eax = memory<u32>(eax);
    { const u32 left = memory<u32>(eax + 0x15C), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = esp + 0x60;
    setLow(ebx, (!carry && !zero) ? 1 : 0);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x16CE);
    if (u8(ebx) == 0) goto at677374;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x16D9);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x64;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x16E6);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x35u;
    memory<u32>(esp + 0x20) = edx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1707);
    ecx = memory<u32>(eax);
at677349:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1712);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x171E);  // GuiText_SetLocalisedCString
    ecx = esp + 0x60;
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1732);
    goto at677386;
at677374:
    ecx = memory<u32>(esi + 0x170);
    push(c, 1);
    push(c, game::exe::var::text::globals_unitclass_spawnpoint);  // "globals.unitclass_spawnpoint"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1746);  // GuiText_SetLocalisedCString
at677386:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x174D);  // HudSupportManager_LayoutNameLabel
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1754);  // HudSupportManager_ClearLoadoutIcons
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x17A7);  // LIBCRT_unmatched_00bf6713
at6773E7:
    eax = memory<u32>(esi + 0x350);
    ecx = memory<u32>(esi + 0x354);
    if (ecx != memory<u32>(eax + 4)) goto at6773FD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x17BD);  // LIBCRT_unmatched_00bf6713
at6773FD:
    edx = memory<u32>(esi + 0x354);
    edx += 8;
    push(c, edx);
    ecx = esi + 0x358;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_006697A0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x17D2);  // IntListIntRecord_Assign_006697A0
at677412:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x17D9);  // HudSupportManager_RefreshInfoPanel
    fpu.push(memory<float>(esi + 0x1E0));
    if (memory<u8>(esi + 0x1DD) == 0) goto at677430;
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE4D68));
    goto at677436;
at677430:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE4D68));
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
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D40));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at677482;
    memory<u8>(esi + 0x1DD) = u8(1);
at677482:
    push(c, edi);
    ecx = esp + 0xD4;
    enter(c, esp, game::exe::fn::other::BSP_SupportManagerItem_Construct_006c1960, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x184F);  // SupportManagerItem_Construct_006c1960
    { const u32 left = memory<u32>(esi + 0x1F4), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at677707;
    if (memory<u32>(esi + 0x300) != edi) goto at6774B3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1873);  // LIBCRT_unmatched_00bf6713
at6774B3:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at6774C9;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1889);  // LIBCRT_unmatched_00bf6713
at6774C9:
    eax = memory<u32>(esi + 0x304);
    if (memory<u32>(eax + 8) == edi) goto at67750A;
    if (memory<u32>(esi + 0x300) != edi) goto at6774E1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x18A1);  // LIBCRT_unmatched_00bf6713
at6774E1:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at6774F7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x18B7);  // LIBCRT_unmatched_00bf6713
at6774F7:
    eax = memory<u32>(esi + 0x304);
    ecx = memory<u32>(eax + 8);
    if (memory<u8>(ecx + 0x5D) == 0) goto at67758D;
at67750A:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RebuildUnitMarkers, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x18D1);  // HudSupportManagerScreen_RebuildUnitMarkers
    ecx = esi;
    memory<u32>(esi + 0x5C) = 1;
    memory<u32>(esi + 0x318) = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x18E5);  // HudSupportManager_SyncCursorIterators
    if (memory<u32>(esi + 0x300) != edi) goto at677532;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x18F2);  // LIBCRT_unmatched_00bf6713
at677532:
    edx = memory<u32>(esi + 0x300);
    eax = memory<u32>(esi + 0x304);
    if (eax != memory<u32>(edx + 4)) goto at677548;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1908);  // LIBCRT_unmatched_00bf6713
at677548:
    ecx = memory<u32>(esi + 0x304);
    ecx = memory<u32>(ecx + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x191A);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1926);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x192D);  // HudSupportManager_LayoutNameLabel
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1934);  // HudSupportManagerScreen_RefreshView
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x199E);  // LIBCRT_unmatched_00bf6713
at6775DE:
    if (ebx == memory<u32>(esp + 0x48)) goto at677707;
    if (edi != 0) goto at6775F1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x19B1);  // LIBCRT_unmatched_00bf6713
at6775F1:
    if (ebx != memory<u32>(edi + 4)) goto at6775FB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x19BB);  // LIBCRT_unmatched_00bf6713
at6775FB:
    if (memory<u32>(esi + 0x300) != 0) goto at677609;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x19C9);  // LIBCRT_unmatched_00bf6713
at677609:
    edx = memory<u32>(esi + 0x300);
    eax = memory<u32>(esi + 0x304);
    if (eax != memory<u32>(edx + 4)) goto at67761F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x19DF);  // LIBCRT_unmatched_00bf6713
at67761F:
    ecx = memory<u32>(esi + 0x304);
    edx = memory<u32>(ebx + 0xC);
    if (edx != memory<u32>(ecx + 8)) goto at677646;
    if (ebx != memory<u32>(edi + 4)) goto at677637;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x19F7);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1A10);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1A27);
    if (ebx != memory<u32>(edi + 4)) goto at677671;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1A31);  // LIBCRT_unmatched_00bf6713
at677671:
    ecx = memory<u32>(ebx + 0x10);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1A3D);
    if (ebx != memory<u32>(edi + 4)) goto at677687;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1A47);  // LIBCRT_unmatched_00bf6713
at677687:
    edi = memory<u32>(ebx + 0xC);
    if (memory<u8>(edi + 0xC8) != 0) goto at67769A;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1A5A);  // EntityPose_RefreshWorld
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_WorldToMap, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1A89);  // HudSupportManagerScreen_WorldToMap
    ecx = memory<u32>(esp + 0x14);
    if (ebx != memory<u32>(ecx + 4)) goto at6776D7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1A97);  // LIBCRT_unmatched_00bf6713
at6776D7:
    fpu.push(memory<float>(esp + 0x20));
    ecx = memory<u32>(ebx + 0x10);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1AB1);  // GuiWidget_SetLocalXYAndBounds
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::fn_654650, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1ABA);
    ebx = memory<u32>(esp + 0x18);
    edi = memory<u32>(esp + 0x14);
    goto at6775C1;
at677707:
    edi = 0;
    if (memory<u32>(esi + 0x34C) == edi) goto at67788A;
    if (memory<u32>(esi + 0x350) != edi) goto at677722;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1AE2);  // LIBCRT_unmatched_00bf6713
at677722:
    edx = memory<u32>(esi + 0x350);
    eax = memory<u32>(esi + 0x354);
    if (eax != memory<u32>(edx + 4)) goto at677738;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1AF8);  // LIBCRT_unmatched_00bf6713
at677738:
    ebx = memory<u32>(esi + 0x354);
    ecx = memory<u32>(ebx + 8);
    ebx += 8;
    edx = ebx + 4;
    memory<u32>(esp + 0x4C) = ecx;
    push(c, edx);
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1B15);
    eax = memory<u32>(ebx + 0x10);
    ebx = memory<u32>(esp + 0x4C);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x5C) = eax;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1B29);
    if (ebx == edi) goto at67788A;
    if (memory<u32>(esi + 0x350) != edi) goto at67777E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1B3E);  // LIBCRT_unmatched_00bf6713
at67777E:
    ecx = memory<u32>(esi + 0x350);
    edx = memory<u32>(esi + 0x354);
    if (edx != memory<u32>(ecx + 4)) goto at677794;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1B54);  // LIBCRT_unmatched_00bf6713
at677794:
    ebx = memory<u32>(esi + 0x354);
    eax = memory<u32>(ebx + 8);
    ebx += 8;
    ecx = ebx + 4;
    push(c, ecx);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x50) = eax;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1B71);
    edx = memory<u32>(ebx + 0x10);
    eax = memory<u32>(esp + 0x4C);
    memory<u32>(esp + 0x5C) = edx;
    setLow(ebx, memory<u8>(eax + 0x5D));
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1B88);
    if (u8(ebx) == 0) goto at67788A;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSiteIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1B97);  // HudSupportManagerScreen_RefreshSiteIcons
    ecx = esi;
    memory<u32>(esi + 0x5C) = 1;
    memory<u32>(esi + 0x318) = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1BAB);  // HudSupportManager_SyncCursorIterators
    if (memory<u32>(esi + 0x350) != edi) goto at6777F8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1BB8);  // LIBCRT_unmatched_00bf6713
at6777F8:
    ecx = memory<u32>(esi + 0x350);
    edx = memory<u32>(esi + 0x354);
    if (edx != memory<u32>(ecx + 4)) goto at67780E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1BCE);  // LIBCRT_unmatched_00bf6713
at67780E:
    ebx = memory<u32>(esi + 0x354);
    eax = memory<u32>(ebx + 8);
    ebx += 8;
    ecx = ebx + 4;
    push(c, ecx);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x50) = eax;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1BEB);
    edx = memory<u32>(ebx + 0x10);
    memory<u32>(esp + 0x5C) = edx;
    ecx = memory<u32>(esp + 0x4C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    memory<u8>(esp + 0x1E0) = u8(0x37u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1C07);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1C13);  // GuiText_SetLocalisedCString
    ecx = esp + 0x50;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1C24);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1C2B);  // HudSupportManager_LayoutNameLabel
    memory<u32>(esi + 0x324) = edi;
    memory<u32>(esi + 0x328) = edi;
    memory<u32>(esi + 0x32C) = edi;
    memory<u32>(esi + 0x334) = edi;
    memory<u8>(esi + 0x3A8) = u8(0);
at67788A:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_SelectionHealth, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1C51);  // HudSupportManagerScreen_SelectionHealth
    memory<float>(esp + 0x1C) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x180);
    memory<u32>(esp + 0x20) = x0.u[0];
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x48);
    edx = esp + 0x1C;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1C75);
    if (memory<u32>(esi + 0x5C) != 1) goto at6778CB;
    if (memory<u8>(esi + 0x288) != 0) goto at6778D4;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1C8B);  // HudSupportManagerScreen_RefreshView
at6778CB:
    if (memory<u8>(esi + 0x288) == 0) goto at6778E2;
at6778D4:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_StepCloseFade, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1CA2);  // HudSupportManagerScreen_StepCloseFade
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1CCA);
    esi += 4;
    ebx -= 1;
    if (ebx != 0) goto at677900;
    goto at67AEFE;
at677917:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x118u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1CE7);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at677B97;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1CFA);  // Game_GetEffectiveGameMode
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1D63);
    ecx = memory<u32>(esi + 0x130);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1D71);
    ecx = memory<u32>(esi + 0x134);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1D7F);
    ecx = esp + 0xD0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_SelectDeckSlot, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1D8E);  // HudSupportManagerScreen_SelectDeckSlot
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayLeftRightSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1D95);  // SupportManager_PlayLeftRightSound
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1D9C);  // HudSupportManager_ClearLoadoutIcons
    if (memory<u32>(esi + 0x1F4) == edi) goto at677A21;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1DAF);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at677A21;
    push(c, game::exe::var::text::ingame_sm_na);  // "ingame.sm_na"
    ecx = esp + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1DC2);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x38u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1DD8);  // GuiText_SetLocalisedSource
    ecx = esp + 0x1C;
    goto at677B8A;
at677A21:
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1DEC);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at677A74;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1DFB);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at677A74;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1E0B);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at677A74;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1E1B);  // Game_GetEffectiveGameMode
    if (eax == 3) goto at677A74;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1E2B);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at677B97;
at677A74:
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x18EC);
    enter(c, esp, game::exe::fn::mission::supportPoints, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1E45);  // player_support_points_00946f00
    memory<float>(esp + 0x14) = float(fpu.pop());
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    enter(c, esp, game::exe::fn::units::highestPoints, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1E59);  // team_support_points_cap_00942130
    memory<float>(esp + 0x2C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1E68);  // GuiWidget_GetSize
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
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1E97);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1EA5);
    ecx = memory<u32>(esi + 0x184);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1EB3);
    ecx = memory<u32>(esi + 0x188);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1EC2);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    enter(c, esp, game::exe::fn::mission::supportPoints, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1ED2);  // player_support_points_00946f00
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1EE1);  // NativeString_FromInt
    ebx = eax;
    push(c, game::exe::var::text::ingame_sm_cp);  // "ingame.sm_cp|.: "
    ecx = esp + 0x48;
    memory<u8>(esp + 0x1E0) = u8(0x39u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1EF9);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x1E4) = u8(0x3Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1F0E);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x3Bu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1F24);  // GuiText_SetLocalisedSource
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x3Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1F35);  // NativeString_DestroyStorage
    ecx = esp + 0x44;
    memory<u8>(esp + 0x1DC) = u8(0x39u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1F46);  // NativeString_DestroyStorage
    ecx = esp + 0x3C;
at677B8A:
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1F57);  // NativeString_DestroyStorage
at677B97:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x119u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1F67);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at677C2B;
    edx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + edx * 4 + 0xDC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1F84);
    eax = memory<u32>(esi + 0x5C);
    if (eax != edi) goto at677C24;
    if (memory<u32>(esi + 0x60) != 1) goto at677BF3;
    if (memory<u8>(esi + 0x2C1) != 0) goto at677BF3;
    if (memory<u8>(esi + 0x2DC) != 0) goto at677BF3;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ShowSelectionInfo, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1FAA);  // HudSupportManager_ShowSelectionInfo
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSelection, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1FDE);  // HudSupportManagerScreen_RefreshSelection
    memory<u32>(esi + 0x5C) = ebx;
at677C21:
    memory<u32>(esi + 0x60) = edi;
at677C24:
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayLeftRightSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1FEB);  // SupportManager_PlayLeftRightSound
at677C2B:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x11Au);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x1FFB);  // InputAction_WasPressedThisFrame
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2051);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x46u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x205C);
    if (u8(eax) == 0) goto at677F94;
at677CA4:
    if (memory<u32>(esi + 0x314) != edi) goto at677CC1;
    if (memory<u32>(esi + 0x384) > 4) goto at677CC1;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x207C);  // SupportManager_PlayUnavailableSound
    goto at678CBA;
at677CC1:
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2088);  // SupportManager_PlayUnitToUnitSound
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollForward, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x20C5);  // HudSupportManagerScreen_BeginScrollForward
at677D05:
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x20CC);  // HudSupportManagerScreen_UpdatePayloadStrip
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_GetCatalogEntryAtIndex, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x20D3);  // HudSupportManager_GetCatalogEntryAtIndex
    ecx = memory<u32>(esi + 0x314);
    memory<u32>(esi + 0x3A4) = eax;
    ecx = memory<u32>(esi + ecx * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x20EF);
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x20FE);
    if (u8(eax) == 0) goto at677E72;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2115);
    if (u8(eax) != 0) goto at677E72;
    ecx = memory<u32>(esi + 0x3A4);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_SelectValue, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x212B);  // HudSupportManagerScreen_SelectValue
    eax = memory<u32>(esi + 0x334);
    if (eax == edi) goto at677E30;
    ecx = memory<u32>(esi + 0x3A4);
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2145);  // class_loadout_record_009552e0
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2155);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x3A4);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2173);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2183);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x21C7);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x21DF);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2208);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_BuildLoadoutRing, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x220F);  // HudSupportManager_BuildLoadoutRing
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_HudSupportManager_HighlightLoadout, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2216);  // HudSupportManager_HighlightLoadout
    memory<u8>(esi + 0x2B0) = u8(1);
at677E5D:
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x222B);
    push(c, 1);
    goto at677F80;
at677E72:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2241);
    if (u8(eax) == 0) goto at677EA7;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x224C);  // HudSupportManager_ClearLoadoutIcons
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2265);
    goto at677E5D;
at677EA7:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 6);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2276);
    if (u8(eax) == 0) goto at677F06;
    push(c, game::exe::var::text::globals_unitclass_kamikazeboat);  // "globals.unitclass_kamikazeboat"
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2288);  // NativeString_Assign
    ebx = eax;
    ecx = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(ecx + 0x54);
    push(c, eax);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x1E0) = u8(0x49u);
    memory<u32>(esp + 0x38) = 8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x22AD);  // NativeString_Assign
    push(c, ebx);
    ecx = eax;
    memory<u32>(esp + 0x38) = 0x18u;
    enter(c, esp, game::exe::fn::menu::equalNames, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x22BD);  // NativeString_EqualsInsensitive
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x22E4);  // NativeString_DestroyStorage
at677F24:
    { const u8 result = u8(u8(ebx) & 8); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at677F44;
    ebx &= 0xFFFFFFF7u;
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2304);  // NativeString_DestroyStorage
at677F44:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x230B);  // HudSupportManager_ClearLoadoutIcons
    if (memory<u8>(esp + 0x13) == 0) goto at677F70;
    ecx = memory<u32>(esi + 0x158);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 2);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x232B);
    goto at677E5D;
at677F70:
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x233F);
    push(c, edi);
at677F80:
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x234D);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2354);  // HudSupportManager_RefreshInfoPanel
at677F94:
    if (memory<u32>(esi + 0x1F4) == edi) goto at678CBA;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x236D);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2378);
    if (u8(eax) != 0) goto at677FD6;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2383);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x238E);
    if (u8(eax) == 0) goto at678CBA;
at677FD6:
    ebx = memory<u32>(esi + 0x314);
    if (ebx != edi) goto at677FF5;
    if (memory<u32>(esi + 0x2EC) > 4) goto at677FF5;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x23B0);  // SupportManager_PlayUnavailableSound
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollForward, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x23EC);  // HudSupportManagerScreen_BeginScrollForward
at67802C:
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x23F3);  // HudSupportManagerScreen_UpdatePayloadStrip
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_GetCatalogEntry2E4AtIndex, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x23FA);  // HudSupportManager_GetCatalogEntry2E4AtIndex
    memory<u32>(esi + 0x2A0) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x240B);
    if (u8(eax) == 0) goto at678190;
    ecx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2422);
    if (u8(eax) != 0) goto at678190;
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_HudSupportManagerScreen_SelectWeaponValue, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2431);  // HudSupportManagerScreen_SelectWeaponValue
    eax = memory<u32>(esi + 0x334);
    if (eax == edi) goto at678139;
    ecx = memory<u32>(esi + 0x2A0);
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x244B);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x245B);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x2A0);
    edi = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2479);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2489);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x24CD);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x24E7);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2511);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_BuildHangarLoadoutRing, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2518);  // HudSupportManager_BuildHangarLoadoutRing
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_HudSupportManager_HighlightHangarLoadout, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x251F);  // HudSupportManager_HighlightHangarLoadout
    ecx = memory<u32>(esi + 0xF0);
    memory<u8>(esi + 0x2B0) = u8(1);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2535);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2544);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x254B);  // HudSupportManager_RefreshInfoPanel
    goto at678CB8;
at678190:
    ecx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x255F);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esi;
    if (zero) goto at6781EC;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x256A);  // HudSupportManager_ClearLoadoutIcons
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2583);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2591);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x25A0);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x25A7);  // HudSupportManager_RefreshInfoPanel
    goto at678CBA;
at6781EC:
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x25B1);  // HudSupportManager_ClearLoadoutIcons
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x25C0);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x25CE);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x25D5);  // HudSupportManager_RefreshInfoPanel
    goto at678CBA;
at67821A:
    if (memory<u8>(esi + 0x2C0) != 0) goto at678CBA;
    ecx = memory<u32>(esi + 0x30C);
    if (ecx != edi) goto at67826B;
    eax = memory<u32>(esi + 0x34C);
    if (eax == edi) goto at67824C;
    if (eax > 4) goto at67824C;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2607);  // SupportManager_PlayUnavailableSound
    goto at678CBA;
at67824C:
    if (ecx != edi) goto at67826B;
    eax = memory<u32>(esi + 0x1F4);
    if (eax == edi) goto at67826B;
    if (eax > 4) goto at67826B;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2626);  // SupportManager_PlayUnavailableSound
    goto at678CBA;
at67826B:
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2632);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x30C);
    if (eax == edi) goto at67828B;
    ecx = memory<u32>(esi + eax * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x264B);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollForward, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x26A2);  // HudSupportManagerScreen_BeginScrollForward
at6782E2:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x26A9);  // HudSupportManagerScreen_RefreshView
    if (memory<u32>(esi + 0x1F4) == edi) goto at6784F1;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x26C2);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x26CD);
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x26E8);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x26F3);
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x270F);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x271A);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2737);
at678377:
    if (memory<u32>(esi + 0x1F4) == edi) goto at6784F1;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x274E);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at6784F1;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2764);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x276F);
    if (u8(eax) != 0) goto at67844F;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x277E);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2789);
    if (u8(eax) != 0) goto at67844F;
    push(c, game::exe::var::text::ingame_sm_slots);  // "ingame.sm_slots|.: "
    ecx = esp + 0x90;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x27A2);  // NativeString_Assign
    edi = eax;
    ecx = ebx;
    memory<u8>(esp + 0x1DC) = u8(0x3Fu);
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x27B3);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::ships::BSP_Shipyard_CountIdleSlots, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x27BA);  // Shipyard_CountIdleSlots
    push(c, eax);
    ecx = esp + 0x98;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x27CA);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x40u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x27E0);  // GuiText_SetLocalisedSource
    ecx = esp + 0x94;
    memory<u8>(esp + 0x1DC) = u8(0x3Fu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x27F4);  // NativeString_DestroyStorage
    ecx = esp + 0x8C;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2808);  // NativeString_DestroyStorage
    edi = 0;
    goto at67858D;
at67844F:
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2816);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2821);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67847A;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x282C);
    eax = memory<u32>(eax);
    if (eax == edi) goto at67848D;
    ecx = eax + 0x72C;
    goto at67848F;
at67847A:
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x283F);
    eax = memory<u32>(eax);
    if (eax == edi) goto at67848D;
    ecx = eax + 0x1188;
    goto at67848F;
at67848D:
    ecx = 0;
at67848F:
    enter(c, esp, game::exe::fn::other::BSP_AirOps_CountIdleSlots, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2854);  // AirOps_CountIdleSlots
    push(c, eax);
    ecx = esp + 0xA0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2861);  // NativeString_FromInt
    setLow(ebx, 0x3Du);
    push(c, eax);
    edx = game::exe::var::text::ingame_sm_slots;  // "ingame.sm_slots|.: "
    ecx = esp + 0x88;
    memory<u8>(esp + 0x1E0) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x287C);  // NativeString_ConstructPrefixedHeader
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x3Eu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2892);  // GuiText_SetLocalisedSource
    ecx = esp + 0x84;
    memory<u8>(esp + 0x1DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x28A5);  // NativeString_DestroyStorage
    ecx = esp + 0x9C;
    goto at678580;
at6784F1:
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x18EC);
    enter(c, esp, game::exe::fn::mission::supportPoints, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x28C2);  // player_support_points_00946f00
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    ecx = esp + 0x64;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x28D1);  // NativeString_FromInt
    ebx = eax;
    push(c, game::exe::var::text::ingame_sm_cp);  // "ingame.sm_cp|.: "
    ecx = esp + 0x74;
    memory<u8>(esp + 0x1E0) = u8(0x41u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x28E9);  // NativeString_Assign
    push(c, ebx);
    edx = esp + 0xA8;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x1E4) = u8(0x42u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2901);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x43u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2917);  // GuiText_SetLocalisedSource
    ecx = esp + 0xA4;
    memory<u8>(esp + 0x1DC) = u8(0x42u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x292B);  // NativeString_DestroyStorage
    ecx = esp + 0x70;
    memory<u8>(esp + 0x1DC) = u8(0x41u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x293C);  // NativeString_DestroyStorage
    ecx = esp + 0x60;
at678580:
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x294D);  // NativeString_DestroyStorage
at67858D:
    if (memory<u32>(esi + 0x1F4) == edi) goto at67861B;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2966);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x46u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2971);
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x298C);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2997);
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x29B3);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x29BE);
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
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x29DB);
at67861B:
    if (memory<u32>(esi + 0x34C) == edi) goto at67864E;
    ecx = esi + 0x350;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x29EE);
    push(c, eax);
    ecx = esp + 0x174;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_00668540, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x29FB);  // IntListIntRecord_Assign_00668540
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
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2A2F);
at67866F:
    if (memory<u8>(esp + 0x13) == 0) goto at6786CD;
    ecx = esi + 0x350;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2A41);
    push(c, eax);
    ecx = esp + 0x144;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_00668540, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2A4E);  // IntListIntRecord_Assign_00668540
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    memory<u8>(esp + 0x1E0) = u8(0x44u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2A61);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2A6D);  // GuiText_SetLocalisedCString
    ecx = esp + 0x144;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2A81);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2A88);  // HudSupportManager_LayoutNameLabel
    goto at678CB8;
at6786CD:
    if (memory<u32>(esi + 0x34C) == edi) goto at678779;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2AA6);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2AB6);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 2;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x45u);
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2ADB);
    edx = memory<u32>(eax);
    if (memory<u32>(edx + 0x3C) == 0) goto at678779;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2AEA);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xC8;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2AFA);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 4;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x46u;
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2B22);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2B30);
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
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2B56);
at678796:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at6787B9;
    ebx &= 0xFFFFFFFDu;
    ecx = esp + 0xB8;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2B79);
at6787B9:
    if (memory<u8>(esp + 0x13) == 0) goto at678833;
    ecx = esi + 0x350;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2B8B);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xB0;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2B9B);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x47u);
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2BB9);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2BC7);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2BD3);  // GuiText_SetLocalisedCString
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2BE7);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2BEE);  // HudSupportManager_LayoutNameLabel
    goto at678CB8;
at678833:
    if (memory<u32>(esi + 0x34C) == 0) goto at6788FE;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C0D);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x130;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C1D);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C33);
    eax = memory<u32>(eax);
    { const u32 left = memory<u32>(eax + 0x15C), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = esp + 0x12C;
    setLow(ebx, (!carry && !zero) ? 1 : 0);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C4B);
    if (u8(ebx) == 0) goto at6788F5;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C56);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C63);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x48u);
    memory<u32>(esp + 0x20) = edx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C81);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C8C);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2C98);  // GuiText_SetLocalisedCString
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2CA9);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2CB0);  // HudSupportManager_LayoutNameLabel
    goto at678CB8;
at6788F5:
    push(c, 1);
    push(c, game::exe::var::text::globals_unitclass_spawnpoint);  // "globals.unitclass_spawnpoint"
    goto at678915;
at6788FE:
    ecx = esi + 0x300;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2CC9);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2CD4);
    push(c, eax);
at678915:
    ecx = memory<u32>(esi + 0x170);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2CE0);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2CE7);  // HudSupportManager_LayoutNameLabel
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
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2D34);  // SupportManager_PlayUnavailableSound
    goto at678CBA;
at678979:
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2D40);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2D55);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollBack, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2D92);  // HudSupportManagerScreen_BeginScrollBack
at6789D2:
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2DA8);
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2DBE);
    goto at678CBA;
at678A03:
    if (memory<u32>(esi + 0x1F4) == edi) goto at678CBA;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2DDC);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2DE7);
    if (u8(eax) != 0) goto at678B41;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2DF6);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2E01);
    if (u8(eax) != 0) goto at678B41;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2E10);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2E1B);
    if (u8(eax) == 0) goto at678CA2;
    if (s32(memory<u32>(esi + 0x298)) <= 1) goto at678CA2;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2E37);  // SupportManager_PlayUnitToUnitSound
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2E46);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2E55);
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2E6B);
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2E72);
    edi = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x324);
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_656440, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2E81);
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
    enter(c, esp, game::exe::fn::menu::fn_846FD0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2EA7);
    push(c, eax);
    ecx = esi + 0x224;
    memory<u8>(esp + 0x1E0) = u8(0x3Cu);
    enter(c, esp, game::exe::fn::other::BSP_ObserverStringRecord_Assign_006626E0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2EBB);  // ObserverStringRecord_Assign_006626E0
    ecx = esp + 0x184;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::BSP_UnitSlotEntry_Destroy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2ECF);  // UnitSlotEntry_Destroy
    if (memory<u32>(esi + 0x228) != 0) goto at678B36;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_656440, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2EDF);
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
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2F21);  // SupportManager_PlayUnitToUnitSound
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2F36);
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2F3D);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2F48);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at678BA1;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2F53);
    eax = memory<u32>(eax);
    if (eax == edi) goto at678BB4;
    edi = eax + 0x72C;
    goto at678BB6;
at678BA1:
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2F66);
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
    enter(c, esp, game::exe::fn::other::BSP_LockedRecord_ReadAt50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2F87);  // LockedRecord_ReadAt50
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
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSlotRecord_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2FB7);  // AirOpsSlotRecord_Assign
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSlotRecord_IsOut, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2FC3);  // AirOpsSlotRecord_IsOut
    if (u8(eax) != 0) goto at678C33;
    eax = memory<u32>(esp + 0xFC);
    if (eax == 2) goto at678C33;
    if (eax == 5) goto at678C33;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_LockedRecord_ReadAt50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x2FDF);  // LockedRecord_ReadAt50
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3013);
    ecx = memory<u32>(esi + 0x220);
    enter(c, esp, game::exe::fn::entity::worldPosition, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x301E);  // EntityPose_GetWorldPositionRefreshed
    esp -= 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x38) = esp;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_Assign_00414220, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x302D);  // Vector3f_Assign_00414220
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_WorldToMap, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3039);  // HudSupportManagerScreen_WorldToMap
    fpu.push(memory<float>(esp + 0x20));
    ecx = memory<u32>(esi + 0x128);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3056);  // GuiWidget_SetLocalXYAndBounds
    goto at678C9C;
at678C98:
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x305C);
at678C9C:
    memory<u32>(esi + 0x324) = ebx;
at678CA2:
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3078);
at678CB8:
    edi = 0;
at678CBA:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x11Bu);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x308A);  // InputAction_WasPressedThisFrame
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x30DA);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x30E5);
    if (u8(eax) == 0) goto at679053;
at678D2D:
    ebx = memory<u32>(esi + 0x384);
    ecx = memory<u32>(esi + 0x314);
    edx = ebx - 1;
    if (ecx != edx) goto at678D4C;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3107);  // SupportManager_PlayUnavailableSound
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollForward, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3143);  // HudSupportManagerScreen_BeginScrollForward
at678D83:
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x314A);  // HudSupportManagerScreen_UpdatePayloadStrip
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3151);  // SupportManager_PlayUnitToUnitSound
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_GetCatalogEntryAtIndex, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3158);  // HudSupportManager_GetCatalogEntryAtIndex
    memory<u32>(esi + 0x3A4) = eax;
    eax = memory<u32>(esi + 0x314);
    ecx = memory<u32>(esi + eax * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3174);
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3183);
    if (u8(eax) == 0) goto at678EFD;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x319A);
    if (u8(eax) != 0) goto at678EFD;
    ecx = memory<u32>(esi + 0x3A4);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_SelectValue, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x31B0);  // HudSupportManagerScreen_SelectValue
    eax = memory<u32>(esi + 0x334);
    if (eax == edi) goto at678EB5;
    ecx = memory<u32>(esi + 0x3A4);
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x31CA);  // class_loadout_record_009552e0
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x31DA);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x3A4);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x31F8);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3208);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x324C);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3264);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x328D);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_BuildLoadoutRing, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3294);  // HudSupportManager_BuildLoadoutRing
    ecx = memory<u32>(esi + 0xF0);
    memory<u8>(esi + 0x2B0) = u8(1);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x32A9);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x32B8);
    goto at679053;
at678EFD:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x32CC);
    if (u8(eax) == 0) goto at678F59;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x32D7);  // HudSupportManager_ClearLoadoutIcons
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x32F0);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x32FE);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x330D);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3314);  // HudSupportManager_RefreshInfoPanel
    goto at679053;
at678F59:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 6);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3328);
    if (u8(eax) == 0) goto at678FB7;
    push(c, game::exe::var::text::globals_unitclass_kamikazeboat);  // "globals.unitclass_kamikazeboat"
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x333A);  // NativeString_Assign
    ebx = eax;
    ecx = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(ecx + 0x54);
    memory<u32>(esp + 0x34) |= 0x100u;
    push(c, eax);
    ecx = esp + 0x64;
    memory<u8>(esp + 0x1E0) = u8(0x57u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x335F);  // NativeString_Assign
    memory<u32>(esp + 0x34) |= 0x200u;
    push(c, ebx);
    ecx = eax;
    enter(c, esp, game::exe::fn::menu::equalNames, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x336F);  // NativeString_EqualsInsensitive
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
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3398);  // NativeString_DestroyStorage
at678FD8:
    { const u32 result = u32(edi & 0x100u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at678FF4;
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x33B4);  // NativeString_DestroyStorage
at678FF4:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x33BB);  // HudSupportManager_ClearLoadoutIcons
    if (u8(ebx) == 0) goto at67902C;
    ecx = memory<u32>(esi + 0x158);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 2);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x33D9);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x33E8);
    push(c, 1);
    goto at67903D;
at67902C:
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x33FB);
    push(c, 0);
at67903D:
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x340A);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3411);  // HudSupportManager_RefreshInfoPanel
    edi = 0;
at679053:
    if (memory<u32>(esi + 0x1F4) == edi) goto at679C8E;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x342C);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3437);
    if (u8(eax) != 0) goto at679095;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3442);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x344D);
    if (u8(eax) == 0) goto at679C8E;
at679095:
    eax = memory<u32>(esi + 0x2EC);
    eax += 0xFFFFFFFFu;
    if (memory<u32>(esi + 0x314) != eax) goto at6790B2;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x346D);  // SupportManager_PlayUnavailableSound
    goto at679C8E;
at6790B2:
    ecx = memory<u32>(esi + 0x30C);
    memory<u32>(esi + 0x334) = edi;
    ecx = memory<u32>(esi + ecx * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x348D);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollForward, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x34CA);  // HudSupportManagerScreen_BeginScrollForward
at67910A:
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x34D1);  // HudSupportManagerScreen_UpdatePayloadStrip
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_GetCatalogEntry2E4AtIndex, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x34D8);  // HudSupportManager_GetCatalogEntry2E4AtIndex
    memory<u32>(esi + 0x2A0) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x34E9);
    if (u8(eax) == 0) goto at67926A;
    ecx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3500);
    if (u8(eax) != 0) goto at67926A;
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_HudSupportManagerScreen_SelectWeaponValue, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x350F);  // HudSupportManagerScreen_SelectWeaponValue
    eax = memory<u32>(esi + 0x334);
    if (eax == edi) goto at679214;
    ecx = memory<u32>(esi + 0x2A0);
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3529);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3539);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x2A0);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3557);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3567);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x35AB);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x35C3);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x35EC);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_BuildHangarLoadoutRing, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x35F3);  // HudSupportManager_BuildHangarLoadoutRing
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_HudSupportManager_HighlightHangarLoadout, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x35FA);  // HudSupportManager_HighlightHangarLoadout
    ecx = memory<u32>(esi + 0xF0);
    memory<u8>(esi + 0x2B0) = u8(1);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x360F);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x361E);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3625);  // HudSupportManager_RefreshInfoPanel
    goto at679C8E;
at67926A:
    ecx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3639);
    if (u8(eax) == 0) goto at679C8E;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3648);  // HudSupportManager_ClearLoadoutIcons
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3661);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x366F);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x367E);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3685);  // HudSupportManager_RefreshInfoPanel
    goto at679C8E;
at6792CA:
    if (memory<u8>(esi + 0x2C0) != 0) goto at679C8E;
    eax = memory<u32>(esi + 0x34C);
    if (eax == edi) goto at6792F8;
    eax += 0xFFFFFFFFu;
    if (memory<u32>(esi + 0x30C) != eax) goto at6792F8;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x36B3);  // SupportManager_PlayUnavailableSound
    goto at679C8E;
at6792F8:
    eax = memory<u32>(esi + 0x1F4);
    if (eax == edi) goto at679319;
    eax += 0xFFFFFFFFu;
    if (memory<u32>(esi + 0x30C) != eax) goto at679319;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x36D4);  // SupportManager_PlayUnavailableSound
    goto at679C8E;
at679319:
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x36E0);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x30C);
    if (eax == 3) goto at67933A;
    ecx = memory<u32>(esi + eax * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x36FA);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollForward, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x373B);  // HudSupportManagerScreen_BeginScrollForward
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollForward, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x377C);  // HudSupportManagerScreen_BeginScrollForward
at6793BC:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshView, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3783);  // HudSupportManagerScreen_RefreshView
    if (memory<u32>(esi + 0x1F4) == edi) goto at6795BE;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x379C);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x37A7);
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x37C2);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x37CD);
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x37E9);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x37F4);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3811);
at679451:
    if (memory<u32>(esi + 0x1F4) == edi) goto at6795BE;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3828);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at6795BE;
    edi = esi + 0x300;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x383E);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3849);
    if (u8(eax) != 0) goto at679516;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3858);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3863);
    if (u8(eax) != 0) goto at679516;
    push(c, game::exe::var::text::ingame_sm_slots);  // "ingame.sm_slots|.: "
    ecx = esp + 0xA0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3878);  // NativeString_Assign
    ebx = eax;
    ecx = edi;
    memory<u8>(esp + 0x1DC) = u8(0x4Du);
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3889);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::ships::BSP_Shipyard_CountIdleSlots, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3890);  // Shipyard_CountIdleSlots
    push(c, eax);
    ecx = esp + 0xA8;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x38A0);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x4Eu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x38B6);  // GuiText_SetLocalisedSource
    ecx = esp + 0xA4;
    memory<u8>(esp + 0x1DC) = u8(0x4Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x38CA);  // NativeString_DestroyStorage
    ecx = esp + 0x9C;
    goto at67964D;
at679516:
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x38DD);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x38E8);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = edi;
    if (zero) goto at679541;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x38F3);
    eax = memory<u32>(eax);
    if (eax == 0) goto at679554;
    ebx = eax + 0x72C;
    goto at679556;
at679541:
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3906);
    eax = memory<u32>(eax);
    if (eax == 0) goto at679554;
    ebx = eax + 0x1188;
    goto at679556;
at679554:
    ebx = 0;
at679556:
    push(c, game::exe::var::text::ingame_sm_slots);  // "ingame.sm_slots|.: "
    ecx = esp + 0x90;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3927);  // NativeString_Assign
    edi = eax;
    ecx = ebx;
    memory<u8>(esp + 0x1DC) = u8(0x4Bu);
    enter(c, esp, game::exe::fn::other::BSP_AirOps_CountIdleSlots, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3938);  // AirOps_CountIdleSlots
    push(c, eax);
    ecx = esp + 0x88;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3948);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x4Cu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x395E);  // GuiText_SetLocalisedSource
    ecx = esp + 0x84;
    memory<u8>(esp + 0x1DC) = u8(0x4Bu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3972);  // NativeString_DestroyStorage
    ecx = esp + 0x8C;
    goto at67964D;
at6795BE:
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x18EC);
    enter(c, esp, game::exe::fn::mission::supportPoints, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x398F);  // player_support_points_00946f00
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x399E);  // NativeString_FromInt
    edi = eax;
    push(c, game::exe::var::text::ingame_sm_cp);  // "ingame.sm_cp|.: "
    ecx = esp + 0x48;
    memory<u8>(esp + 0x1E0) = u8(0x4Fu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x39B6);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x98;
    push(c, ecx);
    setLow(ebx, 0x50u);
    ecx = eax;
    memory<u8>(esp + 0x1E4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x39CF);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x51u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x39E5);  // GuiText_SetLocalisedSource
    ecx = esp + 0x94;
    memory<u8>(esp + 0x1DC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x39F8);  // NativeString_DestroyStorage
    ecx = esp + 0x44;
    memory<u8>(esp + 0x1DC) = u8(0x4Fu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3A09);  // NativeString_DestroyStorage
    ecx = esp + 0x3C;
at67964D:
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3A1A);  // NativeString_DestroyStorage
    if (memory<u32>(esi + 0x34C) == 0) goto at67968E;
    ecx = esi + 0x350;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3A2E);
    push(c, eax);
    ecx = esp + 0x144;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_00668540, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3A3B);  // IntListIntRecord_Assign_00668540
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
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3A6B);
at6796AB:
    if (memory<u8>(esp + 0x13) == 0) goto at679709;
    ecx = esi + 0x350;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3A7D);
    push(c, eax);
    ecx = esp + 0x174;
    enter(c, esp, game::exe::fn::other::BSP_IntListIntRecord_Assign_00668540, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3A8A);  // IntListIntRecord_Assign_00668540
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x14);
    push(c, 1);
    memory<u8>(esp + 0x1E0) = u8(0x52u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3A9D);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3AA9);  // GuiText_SetLocalisedCString
    ecx = esp + 0x174;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3ABD);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3AC4);  // HudSupportManager_LayoutNameLabel
    goto at679C8C;
at679709:
    if (memory<u32>(esi + 0x34C) == 0) goto at6797B6;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3AE3);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x130;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3AF3);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 0x40u;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x53u);
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3B18);
    edx = memory<u32>(eax);
    if (memory<u32>(edx + 0x3C) == 0) goto at6797B6;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3B27);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3B34);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ebx |= 0x80u;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1DC) = 0x54u;
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3B5F);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3B6D);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x13) = u8(1);
    if (!zero) goto at6797BB;
at6797B6:
    memory<u8>(esp + 0x13) = u8(0);
at6797BB:
    if (s8(u8(ebx)) >= 0) goto at6797CE;
    ecx = esp + 0x4C;
    ebx &= 0xFFFFFF7Fu;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3B8E);
at6797CE:
    { const u8 result = u8(u8(ebx) & 0x40u); zero = result == 0; }
    memory<u32>(esp + 0x1DC) = 0x36u;
    if (zero) goto at6797EA;
    ecx = esp + 0x12C;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3BAA);
at6797EA:
    if (memory<u8>(esp + 0x13) == 0) goto at679864;
    ecx = esi + 0x350;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3BBC);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xB0;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3BCC);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x55u);
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3BEA);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3BF8);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C04);  // GuiText_SetLocalisedCString
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C18);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C1F);  // HudSupportManager_LayoutNameLabel
    goto at679C8C;
at679864:
    if (memory<u32>(esi + 0x34C) == 0) goto at679935;
    edi = esi + 0x350;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C3E);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xBC;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C4E);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C64);
    eax = memory<u32>(eax);
    { const u32 left = memory<u32>(eax + 0x15C), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = esp + 0xB8;
    setLow(ebx, (!carry && !zero) ? 1 : 0);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C7C);
    if (u8(ebx) == 0) goto at67992C;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C87);
    eax += 4;
    push(c, eax);
    ecx = esp + 0xC8;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3C97);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x56u);
    memory<u32>(esp + 0x20) = edx;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3CB5);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3CC0);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3CCC);  // GuiText_SetLocalisedCString
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3CE0);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3CE7);  // HudSupportManager_LayoutNameLabel
    goto at679C8C;
at67992C:
    push(c, 1);
    push(c, game::exe::var::text::globals_unitclass_spawnpoint);  // "globals.unitclass_spawnpoint"
    goto at67994C;
at679935:
    ecx = esi + 0x300;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3D00);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x14);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3D0B);
    push(c, eax);
at67994C:
    ecx = memory<u32>(esi + 0x170);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3D17);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3D1E);  // HudSupportManager_LayoutNameLabel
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
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3D69);  // SupportManager_PlayUnavailableSound
    goto at679C8E;
at6799AE:
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3D73);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3D88);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_BeginScrollBack, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3DC5);  // HudSupportManagerScreen_BeginScrollBack
at679A05:
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3DDB);
at679A1B:
    if (memory<u32>(esi + 0x1F4) == edi) goto at679C8E;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3DF4);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3DFF);
    if (u8(eax) != 0) goto at679B66;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E0E);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E19);
    if (u8(eax) != 0) goto at679B66;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E28);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x46u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E33);
    if (u8(eax) == 0) goto at679C76;
    if (s32(memory<u32>(esi + 0x298)) <= 1) goto at679C76;
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E4F);  // SupportManager_PlayUnitToUnitSound
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E5E);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E6D);
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E83);
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E8A);
    edi = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x324);
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_656440, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3E99);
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
    enter(c, esp, game::exe::fn::menu::fn_846FD0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3EC0);
    push(c, eax);
    ecx = esi + 0x224;
    memory<u8>(esp + 0x1E0) = u8(0x4Au);
    enter(c, esp, game::exe::fn::other::BSP_ObserverStringRecord_Assign_006626E0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3ED4);  // ObserverStringRecord_Assign_006626E0
    ecx = esp + 0x184;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::BSP_UnitSlotEntry_Destroy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3EE8);  // UnitSlotEntry_Destroy
    if (memory<u32>(esi + 0x228) != 0) goto at679B4F;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_656440, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3EF8);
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3F3A);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3F45);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at679B9E;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3F50);
    ebx = memory<u32>(eax);
    if (ebx == edi) goto at679BB1;
    ebx += 0x72Cu;
    goto at679BB3;
at679B9E:
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3F63);
    ebx = memory<u32>(eax);
    if (ebx == edi) goto at679BB1;
    ebx += 0x1188u;
    goto at679BB3;
at679BB1:
    ebx = 0;
at679BB3:
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_LockedRecord_ReadAt50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3F7A);  // LockedRecord_ReadAt50
    eax -= 1;
    { const u32 left = memory<u32>(esi + 0x324), right = eax, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (zero) goto at679C71;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3F90);  // SupportManager_PlayUnitToUnitSound
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3FA6);
    edi = memory<u32>(esi + 0x324);
    ecx = ebx;
    memory<u32>(esp + 0x14) = edi;
    enter(c, esp, game::exe::fn::other::BSP_LockedRecord_ReadAt50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3FB7);  // LockedRecord_ReadAt50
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
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSlotRecord_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3FDE);  // AirOpsSlotRecord_Assign
    ecx = esp + 0xD0;
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSlotRecord_IsOut, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x3FEA);  // AirOpsSlotRecord_IsOut
    if (u8(eax) != 0) goto at679C5A;
    eax = memory<u32>(esp + 0xFC);
    if (eax == 2) goto at679C5A;
    if (eax == 5) goto at679C5A;
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_LockedRecord_ReadAt50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4006);  // LockedRecord_ReadAt50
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
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4036);  // SupportManager_PlayUnavailableSound
at679C76:
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x404C);
at679C8C:
    edi = 0;
at679C8E:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x116u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x405E);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at67A051;
    if (memory<u32>(esi + 0x5C) != 2) goto at67A051;
    if (memory<u32>(esi + 0x1F4) == edi) goto at679FBA;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4089);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4094);
    if (u8(eax) != 0) goto at679E62;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x40A3);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x40AE);
    if (u8(eax) != 0) goto at679E62;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x40C5);
    if (u8(eax) == 0) goto at67A051;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x40DC);
    if (u8(eax) != 0) goto at67A051;
    ecx = memory<u32>(esi + 0x3A4);
    enter(c, esp, game::exe::fn::shared::fn_951F10, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x40EF);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4115);
    if (u8(eax) == 0) goto at679D75;
    ecx = memory<u32>(esi + 0x3A4);
    enter(c, esp, game::exe::fn::shared::fn_951F10, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4124);
    eax -= 1;
    if (memory<u32>(esi + 0x334) != eax) goto at679D75;
    memory<u32>(esi + 0x334) = edi;
at679D75:
    eax = memory<u32>(esi + 0x334);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x3A4);
    if (zero) goto at679E3D;
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x414F);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x415F);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x3A4);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x417D);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x418D);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x41D1);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x41E9);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4206);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4231);
    if (u8(eax) != 0) goto at67A051;
    ecx = memory<u32>(esi + 0x2A0);
    enter(c, esp, game::exe::fn::shared::fn_951F10, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4244);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x426A);
    if (u8(eax) == 0) goto at679EC0;
    if (memory<u32>(esi + 0x334) != edi) goto at679EC0;
    memory<u32>(esi + 0x334) = 1;
at679EC0:
    eax = memory<u32>(esi + 0x334);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x2A0);
    if (zero) goto at679F85;
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x429A);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x42AA);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esi + 0x334);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esi + 0x2A0);
    ebx = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x42C8);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x42D8);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x431C);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4334);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x434E);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x436E);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_HudSupportManager_HighlightHangarLoadout, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4375);  // HudSupportManager_HighlightHangarLoadout
    goto at67A04A;
at679FBA:
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4389);
    if (u8(eax) == 0) goto at67A051;
    ecx = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x43A0);
    if (u8(eax) != 0) goto at67A051;
    ecx = memory<u32>(esi + 0x3A4);
    enter(c, esp, game::exe::fn::shared::fn_951F10, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x43AF);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x43D5);
    if (u8(eax) == 0) goto at679D75;
    if (memory<u32>(esi + 0x334) != edi) goto at679D75;
    memory<u32>(esi + 0x334) = 1;
    goto at679D75;
at67A038:
    push(c, edi);
at67A039:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4403);
    ecx = esi;
    enter(c, esp, game::exe::fn::render::BSP_HudSupportManager_HighlightLoadout, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x440A);  // HudSupportManager_HighlightLoadout
at67A04A:
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_SupportManager_PlayChangeWeaponSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4411);  // SupportManager_PlayChangeWeaponSound
at67A051:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x4Bu);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x441E);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at67A3DB;
    if (memory<u32>(esi + 0x5C) != 2) goto at67A3DB;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ShowSelectionInfo, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4437);  // HudSupportManager_ShowSelectionInfo
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlaySpToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x443E);  // SupportManager_PlaySpToUnitSound
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4449);  // GuiWidget_GetSize
    ecx = memory<u32>(game::exe::var::theGame);
    ebx = memory<u32>(ecx + 0x18EC);
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = ebx;
    memory<u32>(esp + 0x2C) = x0.u[0];
    enter(c, esp, game::exe::fn::mission::supportPoints, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4467);  // player_support_points_00946f00
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x1AC));
    ecx = ebx;
    memory<double>(esp + 0x60) = fpu.pop();
    enter(c, esp, game::exe::fn::units::highestPoints, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4478);  // team_support_points_cap_00942130
    fpu[0] = fpu.div(memory<double>(esp + 0x60), fpu[0]);
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x188);
    memory<u32>(esp + 0x20) = x0.u[0];
    eax = esp + 0x1C;
    push(c, eax);
    memory<float>(esp + 0x20) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x449E);
    if (memory<u32>(esi + 0x1F4) == edi) goto at67A231;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x44B5);  // Game_GetEffectiveGameMode
    if (eax != 8) goto at67A231;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x44CB);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x44D6);
    if (u8(eax) != 0) goto at67A186;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x44E1);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x44EC);
    if (u8(eax) != 0) goto at67A186;
    push(c, game::exe::var::text::ingame_sm_slots);  // "ingame.sm_slots|.: "
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x44FE);  // NativeString_Assign
    edi = eax;
    ecx = ebx;
    memory<u8>(esp + 0x1DC) = u8(0x5Au);
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x450F);
    ecx = memory<u32>(eax);
    enter(c, esp, game::exe::fn::ships::BSP_Shipyard_CountIdleSlots, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4516);  // Shipyard_CountIdleSlots
    push(c, eax);
    eax = esp + 0x64;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4523);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x5Bu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4539);  // GuiText_SetLocalisedSource
    memory<u8>(esp + 0x1DC) = u8(0x5Au);
    goto at67A210;
at67A186:
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x454D);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4558);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67A1B1;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4563);
    eax = memory<u32>(eax);
    if (eax == edi) goto at67A1C4;
    edi = eax + 0x72C;
    goto at67A1C6;
at67A1B1:
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4576);
    eax = memory<u32>(eax);
    if (eax == edi) goto at67A1C4;
    edi = eax + 0x1188;
    goto at67A1C6;
at67A1C4:
    edi = 0;
at67A1C6:
    push(c, game::exe::var::text::ingame_sm_slots);  // "ingame.sm_slots|.: "
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4594);  // NativeString_Assign
    ebx = eax;
    ecx = edi;
    memory<u8>(esp + 0x1DC) = u8(0x58u);
    enter(c, esp, game::exe::fn::other::BSP_AirOps_CountIdleSlots, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x45A5);  // AirOps_CountIdleSlots
    push(c, eax);
    ecx = esp + 0x64;
    push(c, ecx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x45B2);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x59u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x45C8);  // GuiText_SetLocalisedSource
    memory<u8>(esp + 0x1DC) = u8(0x58u);
at67A210:
    ecx = esp + 0x60;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x45D9);  // NativeString_DestroyStorage
    ecx = esp + 0x70;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x45EA);  // NativeString_DestroyStorage
    edi = 0;
    goto at67A396;
at67A231:
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x45FC);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at67A2BE;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x460F);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at67A2BE;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x461F);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at67A2BE;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x462F);  // Game_GetEffectiveGameMode
    if (eax == 3) goto at67A2BE;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x463F);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at67A2BE;
    push(c, game::exe::var::text::ingame_sm_support);  // "ingame.sm_support"
    ecx = esp + 0x64;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4652);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x5Fu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4668);  // GuiText_SetLocalisedSource
    ecx = esp + 0x60;
    memory<u8>(esp + 0x1DC) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4679);  // NativeString_DestroyStorage
    goto at67A396;
at67A2BE:
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x18EC);
    enter(c, esp, game::exe::fn::mission::supportPoints, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x468F);  // player_support_points_00946f00
    eax = truncated(fpu.pop());  // to a whole number
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x469E);  // NativeString_FromInt
    ebx = eax;
    push(c, game::exe::var::text::ingame_sm_cp);  // "ingame.sm_cp|.: "
    ecx = esp + 0x48;
    memory<u8>(esp + 0x1E0) = u8(0x5Cu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x46B6);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x1E4) = u8(0x5Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x46CB);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x1E4) = u8(0x5Eu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x46E1);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1DC) = u8(0x5Du);
    if (zero) goto at67A348;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4701);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4708);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4728);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x472F);  // SizedStoragePool_ReturnBlock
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x474F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4756);  // SizedStoragePool_ReturnBlock
at67A396:
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4764);
    ecx = memory<u32>(esi + 0x184);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4772);
    ecx = memory<u32>(esi + 0x188);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4781);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ClearLoadoutIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4788);  // HudSupportManager_ClearLoadoutIcons
    memory<u32>(esi + 0x310) = edi;
    memory<u32>(esi + 0x314) = edi;
    memory<u32>(esi + 0x60) = 2;
at67A3DB:
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x47A0);  // AwardTracker_GetSingleton
    ecx = esp + 0x7C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::copyActiveHintName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x47AC);  // AwardTracker_CopyActiveHintName
    { const u32 left = memory<u32>(esp + 0x7C), right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x1DC) = u8(0x60u);
    if (zero) goto at67A413;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x47BF);  // AwardTracker_GetSingleton
    edx = esp + 0x7C;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::isActiveHintBlocking, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x47CB);  // AwardTracker_IsActiveHintBlocking
    if (u8(eax) != 0) goto at67A664;
at67A413:
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x47D8);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x2FD0u;
    eax = memory<u32>(eax + 0x2C);
    setLow(ebx, memory<u8>(eax + 0xB));
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x47EB);  // InputManager_GetSingleton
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSelection, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4829);  // HudSupportManagerScreen_RefreshSelection
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlaySpToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4830);  // SupportManager_PlaySpToUnitSound
    ecx = memory<u32>(esi + 0x12C);
    memory<u32>(esi + 0x60) = 1;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4846);
    ecx = memory<u32>(esi + 0x130);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4855);
    ecx = memory<u32>(esi + 0x134);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4864);
    ebx = esi + 0x9C;
    edi = 4;
at67A4B0:
    ecx = memory<u32>(ebx);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x487B);
    ebx += 4;
    edi -= 1;
    if (edi != 0) goto at67A4B0;
    goto at67A664;
at67A4C8:
    if (memory<u32>(esi + 0x1F4) == edi) goto at67A664;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x48A1);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x48AC);
    if (u8(eax) != 0) goto at67A50A;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x48B7);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x48C2);
    if (u8(eax) == 0) goto at67A664;
at67A50A:
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x48D1);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x48DC);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67A535;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x48E7);
    ebx = memory<u32>(eax);
    if (ebx == edi) goto at67A548;
    ebx += 0x72Cu;
    goto at67A54A;
at67A535:
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x48FA);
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
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSlotRecord_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4925);  // AirOpsSlotRecord_Assign
    if (memory<u32>(esp + 0xFC) != 5) goto at67A664;
    edx = memory<u32>(esp + 0xD4);
    push(c, edx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_AirOps_StockCount, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4942);  // AirOps_StockCount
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
    enter(c, esp, game::exe::fn::script::fillSlotCall, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x496C);  // thunk_BSP_AirOps_FillSlot
    edx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(edx + 0x18EC);
    ecx = memory<u32>(esi + 0x21C);
    push(c, eax);
    eax = memory<u32>(esi + 0x324);
    push(c, ecx);
    push(c, 3);
    push(c, eax);
    push(c, ebx);
    ecx = esp + 0x154;
    enter(c, esp, game::exe::fn::network::BSP_SessionMessage130_Construct, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4996);  // SessionMessage130_Construct
    ebx = memory<u32>(ebx + 0x7C);
    push(c, edi);
    push(c, edi);
    push(c, eax);
    ecx = ebx;
    memory<u8>(esp + 0x1E8) = u8(0x61u);
    enter(c, esp, game::exe::fn::message::sendToHost, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x49AB);  // Session_RouteMessage
    memory<u8>(esp + 0x1DC) = u8(0x60u);
    goto at67A664;
at67A5F5:
    if (u8(eax) == 0) goto at67A664;
    eax = memory<u32>(esi + 0x5C);
    eax -= 1;
    if (eax == 0) goto at67A64B;
    eax -= 1;
    if (eax != 0) goto at67A664;
    if (memory<u32>(game::exe::var::playerObject) == edi) goto at67A664;
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0xCC);
    eax = memory<u32>(edx + 0x4C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    ecx = esi;
    if (!zero) goto at67A62A;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x49E8);  // SupportManager_PlayUnavailableSound
    goto at67A664;
at67A62A:
    push(c, eax);
at67A62B:
    enter(c, esp, game::exe::fn::ai::BSP_HudSupportManagerScreen_SetTrackedUnitTarget, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x49F0);  // HudSupportManagerScreen_SetTrackedUnitTarget
    { const u32 bits = memory<u32>(esi + 0xC); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at67A664;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_ConfirmOrder, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4A09);  // HudSupportManager_ConfirmOrder
    goto at67A664;
at67A64B:
    ecx = esi;
    memory<u8>(esi + 0x71) = u8(0);
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_RefreshSelection, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4A16);  // HudSupportManagerScreen_RefreshSelection
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlaySpToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4A1D);  // SupportManager_PlaySpToUnitSound
    memory<u32>(esi + 0x60) = 1;
at67A664:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x100u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4A34);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at67A686;
    ecx = esi;
    memory<u32>(esi + 0x5C) = 1;
    enter(c, esp, game::exe::fn::sound::BSP_SupportManager_PlaySpToUnitSound, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4A46);  // SupportManager_PlaySpToUnitSound
at67A686:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x102u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4A56);  // InputAction_WasPressedThisFrame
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
    enter(c, esp, game::exe::fn::menu::fn_658FE0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4AC9);
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x2C4))) goto at67A6F9;
    ebx = memory<u32>(esp + 0x30);
at67A718:
    if (memory<u32>(esp + 0x2C) != 0) goto at67A724;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4AE4);  // LIBCRT_unmatched_00bf6713
at67A724:
    ecx = memory<u32>(esp + 0x2C);
    if (ebx != memory<u32>(ecx + 4)) goto at67A732;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4AF2);  // LIBCRT_unmatched_00bf6713
at67A732:
    if (memory<u8>(ebx + 0x14) == 0) goto at67AAA7;
    edx = memory<u32>(esp + 0x2C);
    if (ebx != memory<u32>(edx + 4)) goto at67A74A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4B0A);  // LIBCRT_unmatched_00bf6713
at67A74A:
    ecx = memory<u32>(ebx + 0x18);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esi + 0x220) = ecx;
    if (zero) goto at67AAA7;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x18u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4B24);
    if (u8(eax) == 0) goto at67AAA7;
    ecx = memory<u32>(esi + 0x220);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x174);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4B3C);
    if (eax == game::exe::var::returnToBaseOrder) goto at67A7B3;
    ecx = memory<u32>(esi + 0x220);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x174);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4B53);
    if (eax == game::exe::var::ship::moveCommand) goto at67A7B3;
at67A79A:
    push(c, 1);
    ecx = esp + 0x144;
    enter(c, esp, game::exe::fn::ai::BSP_CommandTarget_InitializeRawStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4B68);  // CommandTarget_InitializeRawStorage
    push(c, eax);
    push(c, game::exe::var::returnToBaseOrder);
    goto at67AA9C;
at67A7B3:
    push(c, 1);
    ecx = esp + 0x144;
    enter(c, esp, game::exe::fn::ai::BSP_CommandTarget_InitializeRawStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4B81);  // CommandTarget_InitializeRawStorage
    ecx = memory<u32>(esi + 0x220);
    push(c, eax);
    push(c, game::exe::var::ai::stopOrder);
    enter(c, esp, game::exe::fn::unit::orderGiven, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4B92);  // Entity_IssueCommand
    fpu.push(1.0);
    eax = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + eax * 4 + 0xBC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4BAC);
    goto at67AAA7;
at67A7F1:
    if (memory<u32>(esi + 0x1F4) == 0) goto at67AAA7;
    ebx = esi + 0x300;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4BCB);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4BD6);
    if (u8(eax) != 0) goto at67A834;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4BE1);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4BEC);
    if (u8(eax) == 0) goto at67AA2C;
at67A834:
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4BFB);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4C06);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67A85E;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4C11);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67A870;
    eax += 0x72Cu;
    goto at67A872;
at67A85E:
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4C23);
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
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSlotRecord_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4C4D);  // AirOpsSlotRecord_Assign
    if (memory<u32>(esp + 0xFC) != 2) goto at67AA2C;
    { const u8 left = memory<u8>(esp + 0x104), right = 0, result = u8(left - right); zero = result == 0; }
    x0 = {};
    memory<u32>(esp + 0xFC) = 1;
    memory<u32>(esp + 0x100) = x0.u[0];
    if (zero) goto at67A8D5;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3850); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x100) = x0.u[0];
    memory<u8>(esp + 0x104) = u8(0);
at67A8D5:
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4C9C);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4CA7);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at67A900;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4CB2);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67A913;
    edi = eax + 0x72C;
    goto at67A915;
at67A900:
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4CC5);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67A913;
    edi = eax + 0x1188;
    goto at67A915;
at67A913:
    edi = 0;
at67A915:
    ecx = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ecx + 0x18EC);
    ecx = ebx;
    memory<u32>(esp + 0x2C) = edx;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4CEC);
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(eax);
    eax = memory<u32>(esi + 0x324);
    push(c, ecx);
    push(c, edx);
    push(c, 2);
    push(c, eax);
    push(c, edi);
    ecx = esp + 0x154;
    enter(c, esp, game::exe::fn::network::BSP_SessionMessage130_Construct, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4D0A);  // SessionMessage130_Construct
    ecx = memory<u32>(edi + 0x7C);
    push(c, 0);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0x1E8) = u8(0x62u);
    enter(c, esp, game::exe::fn::message::sendToHost, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4D1F);  // Session_RouteMessage
    ecx = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + ecx * 4 + 0xDC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    memory<u8>(esp + 0x1E0) = u8(0x60u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4D3D);
    ecx = edi;
    memory<u32>(esi + 0x5C) = 1;
    enter(c, esp, game::exe::fn::other::BSP_LockedRecord_ReadAt50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4D4B);  // LockedRecord_ReadAt50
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
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSlotRecord_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4D7E);  // AirOpsSlotRecord_Assign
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
    enter(c, esp, game::exe::fn::other::BSP_LockedRecord_ReadAt50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4DAB);  // LockedRecord_ReadAt50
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4DE7);
    goto at67AAA7;
at67AA2C:
    ecx = memory<u32>(esi + 0x220);
    if (ecx == 0) goto at67AAA7;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x18u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4DFF);
    if (u8(eax) != 0) goto at67AA56;
    ecx = memory<u32>(esi + 0x220);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4E12);
    if (u8(eax) == 0) goto at67AAA7;
at67AA56:
    ecx = memory<u32>(esi + 0x220);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x174);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4E26);
    if (eax == game::exe::var::returnToBaseOrder) goto at67AA88;
    ecx = memory<u32>(esi + 0x220);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x174);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4E3D);
    if (eax != game::exe::var::ship::moveCommand) goto at67A79A;
at67AA88:
    push(c, 1);
    ecx = esp + 0x144;
    enter(c, esp, game::exe::fn::ai::BSP_CommandTarget_InitializeRawStorage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4E56);  // CommandTarget_InitializeRawStorage
    push(c, eax);
    push(c, game::exe::var::ai::stopOrder);
at67AA9C:
    ecx = memory<u32>(esi + 0x220);
    enter(c, esp, game::exe::fn::unit::orderGiven, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4E67);  // Entity_IssueCommand
at67AAA7:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x101u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4E77);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at67AED4;
    eax = memory<u32>(esi + 0x5C);
    if (eax != 1) goto at67AD03;
    if (memory<u32>(esi + 0x1F4) == 0) goto at67AB60;
    { const u32 left = memory<u32>(esi + 0x300), right = 0, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(ecx + 0x18EC);
    if (!zero) goto at67AAF2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4EB2);  // LIBCRT_unmatched_00bf6713
at67AAF2:
    edx = memory<u32>(esi + 0x300);
    eax = memory<u32>(esi + 0x304);
    if (eax != memory<u32>(edx + 4)) goto at67AB08;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4EC8);  // LIBCRT_unmatched_00bf6713
at67AB08:
    ecx = memory<u32>(esi + 0x304);
    eax = memory<u32>(ecx + 8);
    eax = memory<u32>(eax + 0x188);
    if (eax == 9) goto at67AB20;
    if (eax != edi) goto at67AB60;
at67AB20:
    if (memory<u32>(esi + 0x300) != 0) goto at67AB2E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4EEE);  // LIBCRT_unmatched_00bf6713
at67AB2E:
    edx = memory<u32>(esi + 0x300);
    eax = memory<u32>(esi + 0x304);
    if (eax != memory<u32>(edx + 4)) goto at67AB44;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4F04);  // LIBCRT_unmatched_00bf6713
at67AB44:
    ecx = memory<u32>(esi + 0x304);
    edx = memory<u32>(ecx + 8);
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x40);
    push(c, edx);
    enter(c, esp, game::exe::fn::unit::show, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4F1B);  // InGameHudRoot_SetSpectatedUnit
    goto at67AED4;
at67AB60:
    if (memory<u32>(esi + 0x34C) == 0) goto at67AED4;
    esi += 0x350u;
    if (memory<u32>(esi) != 0) goto at67AB7D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4F3D);  // LIBCRT_unmatched_00bf6713
at67AB7D:
    ecx = memory<u32>(esi);
    edx = memory<u32>(esi + 4);
    if (edx != memory<u32>(ecx + 4)) goto at67AB8C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4F4C);  // LIBCRT_unmatched_00bf6713
at67AB8C:
    edi = memory<u32>(esi + 4);
    eax = memory<u32>(edi + 8);
    edi += 8;
    ecx = edi + 4;
    push(c, ecx);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x50) = eax;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4F66);
    edx = memory<u32>(edi + 0x10);
    edi = memory<u32>(esp + 0x4C);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x5C) = edx;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4F7A);
    if (edi == 0) goto at67ABD1;
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x40);
    push(c, edi);
    enter(c, esp, game::exe::fn::unit::show, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4F8C);  // InGameHudRoot_SetSpectatedUnit
    goto at67AED4;
at67ABD1:
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4F98);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4FA5);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4FBB);
    edx = memory<u32>(eax);
    edi = memory<u32>(edx + 0x3C);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4FC9);
    if (edi == 0) goto at67AED4;
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4FD8);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x4FE5);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x63u);
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5003);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5011);
    ecx = esp + 0x4C;
    setLow(ebx, u8(eax));
    memory<u8>(esp + 0x1DC) = u8(0x60u);
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5024);
    if (u8(ebx) == 0) goto at67AED4;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5037);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at67ACAF;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5046);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at67ACAF;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5056);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at67ACAF;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5066);  // Game_GetEffectiveGameMode
    if (eax != 3) goto at67AED4;
at67ACAF:
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5076);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5083);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x20) = ecx;
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x1DC) = u8(0x64u);
    memory<u32>(esp + 0x1C) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x50A1);
    edx = memory<u32>(eax);
    eax = memory<u32>(edx + 0x3C);
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x40);
    push(c, eax);
    enter(c, esp, game::exe::fn::unit::show, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x50B5);  // InGameHudRoot_SetSpectatedUnit
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x50BE);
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
    enter(c, esp, game::exe::fn::menu::fn_658FE0, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5126);
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x2C4))) goto at67AD56;
    ebx = memory<u32>(esp + 0x30);
at67AD75:
    edi = memory<u32>(esp + 0x2C);
    if (edi != 0) goto at67AD82;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5142);  // LIBCRT_unmatched_00bf6713
at67AD82:
    if (ebx != memory<u32>(edi + 4)) goto at67AD8C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x514C);  // LIBCRT_unmatched_00bf6713
at67AD8C:
    if (memory<u8>(ebx + 0x14) == 0) goto at67ADAA;
    if (ebx != memory<u32>(edi + 4)) goto at67AD9C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x515C);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5193);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x519E);
    if (u8(eax) != 0) goto at67ADF8;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x51A9);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x51B4);
    if (u8(eax) == 0) goto at67AE5E;
at67ADF8:
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x51BF);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x51CA);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = edi;
    if (zero) goto at67AE22;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x51D5);
    eax = memory<u32>(eax);
    if (eax == 0) goto at67AE34;
    eax += 0x72Cu;
    goto at67AE36;
at67AE22:
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x51E7);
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
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSlotRecord_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5211);  // AirOpsSlotRecord_Assign
    edx = memory<u32>(esp + 0xF8);
    memory<u32>(esi + 0x220) = edx;
at67AE5E:
    ecx = memory<u32>(esi + 0x220);
    if (ecx == 0) goto at67AE9A;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x18u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5231);
    if (u8(eax) != 0) goto at67AE88;
    ecx = memory<u32>(esi + 0x220);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0xFu);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5244);
    if (u8(eax) == 0) goto at67AE9A;
at67AE88:
    eax = memory<u32>(esi + 0x220);
    eax = memory<u32>(eax + 0x3D0);
    memory<u32>(esi + 0x458) = eax;
at67AE9A:
    esi = memory<u32>(esi + 0x220);
    if (esi == 0) goto at67AED4;
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x40);
    push(c, esi);
    enter(c, esp, game::exe::fn::unit::show, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5273);  // InGameHudRoot_SetSpectatedUnit
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0x54);
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_ClearSpeakingIcon, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5281);  // HudMapScreen_ClearSpeakingIcon
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5286);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    ecx += 0x3600u;
    enter(c, esp, game::exe::fn::camera::BSP_InputAction_Reset, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x5294);  // InputAction_Reset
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
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x52B7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x52BE);  // SizedStoragePool_ReturnBlock
at67AEFE:
    ecx = esp + 0xD0;
    memory<u32>(esp + 0x1DC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSlotRecord_Destruct, game::exe::fn::hud::BSP_HudSupportManagerScreen_Update + 0x52D5);  // AirOpsSlotRecord_Destruct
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
    {s32(game::exe::fn::hud::BSP_HudSupportManagerScreen_Update), "auto_menu", "HudSupportManagerScreen_Update", enter_675C40},
};
const bool installed = install(rows);
}  // namespace
}
