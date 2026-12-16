// xshared5a81f1l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared5a81f1l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared5a81f1l {
namespace {
// 5A81F1
// to be polished: plain form, because: plain form asked for
void enter_5A81F1(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    goto at5A81F1;
at5A81B0:
    esi = memory<u32>(esp + 0x38);
    if (memory<u32>(esp + 0x34) <= esi) goto at5A81BF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapIcon_RefreshPowerUpIcons + 0x59F);  // LIBCRT_unmatched_00bf6713
at5A81BF:
    if (edi == 0) goto at5A81CB;
    eax = esp + 0x30;
    if (edi == eax) goto at5A81D0;
at5A81CB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapIcon_RefreshPowerUpIcons + 0x5B0);  // LIBCRT_unmatched_00bf6713
at5A81D0:
    if (ebx == esi) goto at5A835E;
    ecx = memory<u32>(esp + 0x50);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudMapIcon_RefreshPowerUpIcons + 0x5C3);  // GuiWidget_CloneSubtree
    esi = eax;
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(esp + 0x10) = esi;
    if (zero) goto at5A833B;
at5A81F1:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_5A81F1 + 0xB);
    ecx = memory<u32>(esp + 0x14);
    edx = memory<u32>(ecx + 4);
    edi = memory<u32>(edx + 0x54);
    if (s32(edi) < 2) goto at5A8220;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    edx = memory<u32>(eax + ecx * 4 + 0x18CC);
    edi = memory<u32>(edx + 0x28);
at5A8220:
    ebp = memory<u32>(esp + 0x18);
    if (ebp != 0) goto at5A822D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5A81F1 + 0x3C);  // LIBCRT_unmatched_00bf6713
at5A822D:
    if (ebx < memory<u32>(ebp + 8)) goto at5A8237;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5A81F1 + 0x46);  // LIBCRT_unmatched_00bf6713
at5A8237:
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ebx, right = memory<u32>(ecx + 8), result = u32(left - right); carry = left < right; }
    eax = memory<u32>(ebx);
    ebp = memory<u32>(eax + 4);
    if (carry) goto at5A824A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5A81F1 + 0x59);  // LIBCRT_unmatched_00bf6713
at5A824A:
    ecx = memory<u32>(ebx);
    eax = edi * 8;
    eax -= edi;
    eax += eax;
    eax += eax;
    eax += eax;
    edx = eax + ebp + 0x34;
    push(c, edx);
    edx = memory<u32>(ecx + 4);
    eax = memory<u32>(edx + eax + 0x30);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiIcon_AddState, game::exe::fn::shared::fn_5A81F1 + 0x7E);  // GuiIcon_AddState
    fpu.push(1.0);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_5A81F1 + 0x94);
    { const u8 left = memory<u8>(esp + 0x54), right = 0, result = u8(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x14);
    if (zero) goto at5A82E3;
    ecx = memory<u32>(edi + 0x8C);
    edi += 0x88u;
    if (ecx != 0) goto at5A82A4;
    edx = 0;
    goto at5A82AC;
at5A82A4:
    edx = memory<u32>(edi + 8);
    edx -= ecx;
    edx = u32(s32(edx) >> 2);
at5A82AC:
    if (ecx == 0) goto at5A82C9;
    eax = memory<u32>(edi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edx >= eax) goto at5A82C9;
    eax = memory<u32>(edi + 8);
    memory<u32>(eax) = esi;
    eax += 4;
    memory<u32>(edi + 8) = eax;
    goto at5A833B;
at5A82C9:
    esi = memory<u32>(edi + 8);
    if (ecx <= esi) goto at5A82D5;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5A81F1 + 0xE4);  // LIBCRT_unmatched_00bf6713
at5A82D5:
    ecx = esp + 0x10;
    push(c, ecx);
    push(c, esi);
    push(c, edi);
    edx = esp + 0x2C;
    push(c, edx);
    goto at5A8334;
at5A82E3:
    ecx = memory<u32>(edi + 0xCC);
    edi += 0xC8u;
    if (ecx != 0) goto at5A82F7;
    edx = 0;
    goto at5A82FF;
at5A82F7:
    edx = memory<u32>(edi + 8);
    edx -= ecx;
    edx = u32(s32(edx) >> 2);
at5A82FF:
    if (ecx == 0) goto at5A831C;
    eax = memory<u32>(edi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edx >= eax) goto at5A831C;
    eax = memory<u32>(edi + 8);
    memory<u32>(eax) = esi;
    eax += 4;
    memory<u32>(edi + 8) = eax;
    goto at5A833B;
at5A831C:
    esi = memory<u32>(edi + 8);
    if (ecx <= esi) goto at5A8328;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5A81F1 + 0x137);  // LIBCRT_unmatched_00bf6713
at5A8328:
    eax = esp + 0x10;
    push(c, eax);
    push(c, esi);
    push(c, edi);
    ecx = esp + 0x34;
    push(c, ecx);
at5A8334:
    ecx = edi;
    enter(c, esp, game::exe::fn::other::addPowerUpIcon, game::exe::fn::shared::fn_5A81F1 + 0x14A);
at5A833B:
    esi = memory<u32>(esp + 0x18);
    if (esi != 0) goto at5A8348;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5A81F1 + 0x157);  // LIBCRT_unmatched_00bf6713
at5A8348:
    if (ebx < memory<u32>(esi + 8)) goto at5A8352;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5A81F1 + 0x161);  // LIBCRT_unmatched_00bf6713
at5A8352:
    edi = memory<u32>(esp + 0x18);
    ebx += 4;
    goto at5A81B0;
at5A835E:
    eax = memory<u32>(esp + 0x34);
    if (eax == 0) goto at5A836F;
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_5A81F1 + 0x17B);  // _free
    esp += 4;
at5A836F:
    { const u8 left = memory<u8>(esp + 0x54), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(esp + 0x14);
    if (zero) goto at5A83BB;
    ecx = memory<u32>(eax + 0x8C);
    if (ecx != 0) goto at5A839B;
at5A8384:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    eax = 0;
    ebx = pop(c);
    ecx = memory<u32>(esp + 0x30);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x3Cu;
    c.esp = esp + 0xC; return;
at5A839B:
    eax = memory<u32>(eax + 0x90);
    edi = pop(c);
    esi = pop(c);
    eax -= ecx;
    ebp = pop(c);
    eax = u32(s32(eax) >> 2);
    ebx = pop(c);
    ecx = memory<u32>(esp + 0x30);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x3Cu;
    c.esp = esp + 0xC; return;
at5A83BB:
    ecx = memory<u32>(eax + 0xCC);
    if (ecx == 0) goto at5A8384;
    eax = memory<u32>(eax + 0xD0);
    edi = pop(c);
    esi = pop(c);
    eax -= ecx;
    ebp = pop(c);
    eax = u32(s32(eax) >> 2);
    ebx = pop(c);
    ecx = memory<u32>(esp + 0x30);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x3Cu;
    c.esp = esp + 0xC; return;
}

// 5B2D70
// to be polished: plain form, because: plain form asked for
void enter_5B2D70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_HudMapScreen_LoadBackground);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x1Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    push(c, 1);
    edi = ecx;
    ebx = 0;
    push(c, 0x17u);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x3B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x14);
    if (eax == ebx) goto at5B2DC9;
    ecx = memory<u32>(esp + 0x10);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::terkep_alap_hdtv_Layer2);  // "terkep_alap_hdtv:Layer2"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x56);  // _memcpy
    esp += 0xCu;
at5B2DC9:
    edx = memory<u32>(edi + 0x8C);
    ecx = memory<u32>(edx + 0x4C);
    push(c, 1);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, game::exe::fn::scene::findChild, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x72);  // Node_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x34) = 0xFFFFFFFFu;
    if (zero) goto at5B2E0B;
    ecx = memory<u32>(esp + 0x10);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x94);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x9B);  // SizedStoragePool_ReturnBlock
at5B2E0B:
    if (esi == ebx) goto at5B2E39;
    if ((memory<u8>(esi + 0x5C) & 2) != 0) goto at5B2E1C;
    ecx = esi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0xAC);  // Transform_RefreshWorldMatrix
at5B2E1C:
    push(c, ebx);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, game::exe::fn::effects::geometry, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0xB5);  // GeneratedModel_GetGeometry
    ecx = eax;
    enter(c, esp, game::exe::fn::effects::part, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0xBC);  // MeshObject_GetElement
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF0B70); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x34) = x0.u[0];
at5B2E39:
    fpu.push(memory<float>(game::exe::var::gameTime));
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    eax = truncated(fpu.pop());  // to a whole number
    edx = u32(s32(eax) >> 31);
    ecx = 3;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    ebx = edi + 0x4F4;
    esi = ebx;
    memory<u32>(esp + 0x10) = esi;
    memory<u32>(edi + 0x4B0) = edx;
    edx = memory<u32>(ebx + 4);
    ebp = memory<u32>(edx);
    memory<u32>(esp + 0x14) = ebp;
at5B2E70:
    { const u32 result = u32(esi); zero = result == 0; }
    eax = memory<u32>(ebx + 4);
    memory<u32>(esp + 0x1C) = eax;
    if (zero) goto at5B2E7F;
    if (esi == ebx) goto at5B2E84;
at5B2E7F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x114);  // LIBCRT_unmatched_00bf6713
at5B2E84:
    if (ebp == memory<u32>(esp + 0x1C)) goto at5B2EC7;
    if (esi != 0) goto at5B2E93;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x123);  // LIBCRT_unmatched_00bf6713
at5B2E93:
    if (ebp != memory<u32>(esi + 4)) goto at5B2E9D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x12D);  // LIBCRT_unmatched_00bf6713
at5B2E9D:
    if (memory<u32>(ebp + 0x10) == 0) goto at5B2EB4;
    if (ebp != memory<u32>(esi + 4)) goto at5B2EAD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x13D);  // LIBCRT_unmatched_00bf6713
at5B2EAD:
    ecx = memory<u32>(ebp + 0x10);
    memory<u8>(ecx + 8) = u8(0);
at5B2EB4:
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::other::fn_535110, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x14D);
    ebp = memory<u32>(esp + 0x14);
    esi = memory<u32>(esp + 0x10);
    goto at5B2E70;
at5B2EC7:
    eax = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(eax + 0x19CC);
    ebp = memory<u32>(edx + 0x16C);
    if (ebp == 0) goto at5B2F1E;
    esp = esp;
at5B2EE0:
    esi = memory<u32>(ebp + 8);
    if (memory<u8>(esi + 0x5C) == 0) goto at5B2F12;
    if (memory<u8>(esi + 0x5D) != 0) goto at5B2F12;
    if (memory<u8>(esi + 0x60) != 0) goto at5B2F12;
    if (memory<u8>(esi + 0x5E) != 0) goto at5B2F12;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    push(c, 2);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x196);
    if (u8(eax) == 0) goto at5B2F12;
    push(c, esi);
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_GetOrCreateLayer, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x1A2);  // HudMapScreen_GetOrCreateLayer
at5B2F12:
    ebp = memory<u32>(ebp + 4);
    if (ebp != 0) goto at5B2EE0;
    eax = memory<u32>(game::exe::var::theGame);
at5B2F1E:
    ecx = memory<u32>(eax + 0x18EC);
    edx = memory<u32>(eax + ecx * 4 + 0x18CC);
    eax = memory<u32>(edx + 0x30);
    ebx = memory<u32>(eax + 0xE0C);
    if (ebx == 0) goto at5B3002;
    ebp = 0x1Bu;
at5B2F41:
    ecx = memory<u32>(ebx + 8);
    esi = memory<u32>(ecx + 4);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xB4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x1E3);
    if (u8(eax) != 0) goto at5B2F79;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    eax = memory<u32>(eax + ecx * 4 + 0x21A4);
    push(c, esi);
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::isTarget, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x201);  // SzurkeNyil_ContainsUnit
    if (u8(eax) == 0) goto at5B2FF7;
at5B2F79:
    push(c, esi);
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_IsUnitShownAtZoom, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x211);  // HudMapScreen_IsUnitShownAtZoom
    if (u8(eax) == 0) goto at5B2FF7;
    if (memory<u8>(esi + 0x5C) == 0) goto at5B2FF7;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x18u);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x226);
    if (u8(eax) == 0) goto at5B2FAA;
    eax = memory<u32>(esi + 0x3D0);
    if (eax == 0) goto at5B2FF7;
    if (memory<u8>(eax + 0x5C) == 0) goto at5B2FF7;
at5B2FAA:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xBu);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x245);
    if (u8(eax) == 0) goto at5B2FC8;
    ecx = memory<u32>(esi + 0x538);
    if (memory<u8>(ecx + 0x808) != 0) goto at5B2FF7;
at5B2FC8:
    if (memory<u32>(esi + 0xC4) != ebp) goto at5B2FEF;
    edx = memory<u32>(esi + 0x538);
    eax = memory<u32>(edx + 0x17C);
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0x54);
    if (memory<u32>(edx + eax * 4 + 0x438) == 0) goto at5B2FF7;
at5B2FEF:
    push(c, esi);
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_GetOrCreateLayer, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x287);  // HudMapScreen_GetOrCreateLayer
at5B2FF7:
    ebx = memory<u32>(ebx + 4);
    if (ebx != 0) goto at5B2F41;
at5B3002:
    eax = memory<u32>(edi + 0x4F8);
    esi = memory<u32>(eax);
    ebp = edi + 0x4F4;
at5B3010:
    memory<u32>(esp + 0x10) = ebp;
    memory<u32>(esp + 0x14) = esi;
    goto at5B3020;
at5B3020:
    { const u32 result = u32(ebp); zero = result == 0; }
    ebx = memory<u32>(edi + 0x4F8);
    eax = edi + 0x4F4;
    if (zero) goto at5B3034;
    if (ebp == eax) goto at5B3039;
at5B3034:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x2C9);  // LIBCRT_unmatched_00bf6713
at5B3039:
    if (esi == ebx) goto at5B312A;
    if (ebp != 0) goto at5B304A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x2DA);  // LIBCRT_unmatched_00bf6713
at5B304A:
    if (esi != memory<u32>(ebp + 4)) goto at5B3054;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x2E4);  // LIBCRT_unmatched_00bf6713
at5B3054:
    ecx = memory<u32>(esi + 0x10);
    if (memory<u8>(ecx + 8) == 0) goto at5B3070;
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::other::fn_535110, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x2F6);
    esi = memory<u32>(esp + 0x14);
    ebp = memory<u32>(esp + 0x10);
    goto at5B3020;
at5B3070:
    { const u32 bits = memory<u32>(edi + 0x5AC); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at5B30BC;
    if (esi != memory<u32>(ebp + 4)) goto at5B308B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x31B);  // LIBCRT_unmatched_00bf6713
at5B308B:
    if (memory<u32>(esi + 0x10) == 0) goto at5B30A6;
    if (esi != memory<u32>(ebp + 4)) goto at5B309B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x32B);  // LIBCRT_unmatched_00bf6713
at5B309B:
    edx = memory<u32>(esi + 0x10);
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_UpdateUnitIcon, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x336);  // HudMapScreen_UpdateUnitIcon
at5B30A6:
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::other::fn_535110, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x33F);
    esi = memory<u32>(esp + 0x14);
    ebp = memory<u32>(esp + 0x10);
    goto at5B3020;
at5B30BC:
    memory<u8>(edi + 0x598) = u8(1);
    if (esi != memory<u32>(ebp + 4)) goto at5B30CD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x35D);  // LIBCRT_unmatched_00bf6713
at5B30CD:
    ecx = memory<u32>(esi + 0x10);
    if (ecx == 0) goto at5B30E3;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x36C);
    memory<u32>(esi + 0x10) = 0;
at5B30E3:
    { const u32 left = esi, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    ebx = edi + 0x64;
    if (!zero) goto at5B30F0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x380);  // LIBCRT_unmatched_00bf6713
at5B30F0:
    ecx = memory<u32>(esi + 0xC);
    edx = ebx;
    enter(c, esp, game::exe::fn::entity::watchEnds, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x38A);  // Observer_UnregisterPair
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = ebp;
    memory<u32>(esp + 0x1C) = esi;
    enter(c, esp, game::exe::fn::other::fn_535110, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x39B);
    push(c, esi);
    push(c, ebp);
    eax = esp + 0x28;
    push(c, eax);
    ecx = edi + 0x4F4;
    enter(c, esp, game::exe::fn::other::fn_537F20, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x3AD);
    ebp = memory<u32>(esp + 0x18);
    esi = memory<u32>(esp + 0x1C);
    goto at5B3010;
at5B312A:
    memory<u32>(edi + 0x4D8) = 0;
    memory<u32>(edi + 0x4EC) = 0;
    memory<u32>(edi + 0x4C4) = 0;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    edx = memory<u32>(eax + ecx * 4 + 0x18CC);
    ecx = memory<u32>(edx + 0x30);
    esi = memory<u32>(ecx + 0xDDC);
    if (esi == 0) goto at5B31A4;
    goto at5B3170;
at5B3170:
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(edx + 4);
    if (memory<u8>(eax + 0x5C) == 0) goto at5B3198;
    if (memory<u8>(eax + 0x5D) != 0) goto at5B3198;
    if (memory<u8>(eax + 0x60) != 0) goto at5B3198;
    if (memory<u8>(eax + 0x5E) != 0) goto at5B3198;
    push(c, 0);
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_BuildUnitOrderOverlays, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x428);  // HudMapScreen_BuildUnitOrderOverlays
at5B3198:
    esi = memory<u32>(esi + 4);
    if (esi != 0) goto at5B3170;
    eax = memory<u32>(game::exe::var::theGame);
at5B31A4:
    ecx = memory<u32>(eax + 0x18EC);
    edx = memory<u32>(eax + ecx * 4 + 0x18CC);
    ecx = memory<u32>(edx + 0x30);
    esi = memory<u32>(ecx + 0xDE8);
    if (esi == 0) goto at5B31F4;
    edi = edi;
at5B31C0:
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(edx + 4);
    if (memory<u8>(eax + 0x5C) == 0) goto at5B31E8;
    if (memory<u8>(eax + 0x5D) != 0) goto at5B31E8;
    if (memory<u8>(eax + 0x60) != 0) goto at5B31E8;
    if (memory<u8>(eax + 0x5E) != 0) goto at5B31E8;
    push(c, 1);
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_BuildUnitOrderOverlays, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x478);  // HudMapScreen_BuildUnitOrderOverlays
at5B31E8:
    esi = memory<u32>(esi + 4);
    if (esi != 0) goto at5B31C0;
    eax = memory<u32>(game::exe::var::theGame);
at5B31F4:
    ecx = memory<u32>(eax + 0x18EC);
    edx = memory<u32>(eax + ecx * 4 + 0x18CC);
    eax = memory<u32>(edx + 0x30);
    esi = memory<u32>(eax + 0xDF4);
    if (esi == 0) goto at5B323F;
    edi = edi;
at5B3210:
    ecx = memory<u32>(esi + 8);
    eax = memory<u32>(ecx + 4);
    if (memory<u8>(eax + 0x5C) == 0) goto at5B3238;
    if (memory<u8>(eax + 0x5D) != 0) goto at5B3238;
    if (memory<u8>(eax + 0x60) != 0) goto at5B3238;
    if (memory<u8>(eax + 0x5E) != 0) goto at5B3238;
    push(c, 1);
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_BuildUnitOrderOverlays, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x4C8);  // HudMapScreen_BuildUnitOrderOverlays
at5B3238:
    esi = memory<u32>(esi + 4);
    if (esi != 0) goto at5B3210;
at5B323F:
    esi = 0;
at5B3241:
    ecx = memory<u32>(edi + 0x4CC);
    if (ecx == 0) goto at5B329C;
    eax = memory<u32>(edi + 0x4D0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at5B329C;
    if (ecx == 0) goto at5B326D;
    eax = memory<u32>(edi + 0x4D0);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at5B3272;
at5B326D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x502);  // LIBCRT_unmatched_00bf6713
at5B3272:
    eax = memory<u32>(edi + 0x4CC);
    edx = 0;
    { const u32 left = esi, right = memory<u32>(edi + 0x4D8), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    push(c, 0);
    setLow(edx, (less) ? 1 : 0);
    push(c, ecx);
    ecx = memory<u32>(eax + esi * 4);
    x0.f[0] = float(s32(edx));
    memory<u32>(esp) = x0.u[0];
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x527);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at5B3241;
at5B329C:
    esi = 0;
    edi = edi;
at5B32A0:
    ecx = memory<u32>(edi + 0x4E0);
    if (ecx == 0) goto at5B32FB;
    eax = memory<u32>(edi + 0x4E4);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at5B32FB;
    if (ecx == 0) goto at5B32CC;
    eax = memory<u32>(edi + 0x4E4);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at5B32D1;
at5B32CC:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x561);  // LIBCRT_unmatched_00bf6713
at5B32D1:
    edx = memory<u32>(edi + 0x4E0);
    ecx = 0;
    { const u32 left = esi, right = memory<u32>(edi + 0x4EC), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    push(c, 0);
    setLow(ecx, (less) ? 1 : 0);
    x0.f[0] = float(s32(ecx));
    push(c, ecx);
    ecx = memory<u32>(edx + esi * 4);
    memory<u32>(esp) = x0.u[0];
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x586);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at5B32A0;
at5B32FB:
    esi = 0;
    ecx = ecx;
at5B3300:
    ecx = memory<u32>(edi + 0x4B8);
    if (ecx == 0) goto at5B335C;
    eax = memory<u32>(edi + 0x4BC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at5B335C;
    if (ecx == 0) goto at5B332C;
    eax = memory<u32>(edi + 0x4BC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at5B3331;
at5B332C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x5C1);  // LIBCRT_unmatched_00bf6713
at5B3331:
    { const u32 left = esi, right = memory<u32>(edi + 0x4C4), result = u32(left - right); carry = left < right; }
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(edi + 0x4B8);
    edx = memory<u32>(ecx + esi * 4);
    ecx = memory<u32>(edx);
    eax = carry ? 0xFFFFFFFFu : 0;
    eax = 0 - eax;
    x0.f[0] = float(s32(eax));
    memory<u32>(esp) = x0.u[0];
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x5E7);  // SceneNode_SetVisibilityFactor
    esi += 1;
    goto at5B3300;
at5B335C:
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_HideUnusedArrowWidgets, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x5F3);  // HudMapScreen_HideUnusedArrowWidgets
    if (memory<u32>(edi + 0x608) == 0) goto at5B3417;
    eax = memory<u32>(edi + 0x604);
    ecx = memory<u32>(eax);
    esi = edi + 0x600;
    ebp = esi;
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x10) = ebp;
at5B3388:
    { const u32 result = u32(ebp); zero = result == 0; }
    ebx = memory<u32>(esi + 4);
    if (zero) goto at5B3393;
    if (ebp == esi) goto at5B3398;
at5B3393:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x628);  // LIBCRT_unmatched_00bf6713
at5B3398:
    if (memory<u32>(esp + 0x14) == ebx) goto at5B33CE;
    if (ebp != 0) goto at5B33A7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x637);  // LIBCRT_unmatched_00bf6713
at5B33A7:
    edx = memory<u32>(esp + 0x14);
    if (edx != memory<u32>(ebp + 4)) goto at5B33B5;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x645);  // LIBCRT_unmatched_00bf6713
at5B33B5:
    eax = memory<u32>(esp + 0x14);
    if (memory<u8>(eax + 0x10) != 0) goto at5B3417;
    ecx = esp + 0x10;
    enter(c, esp, game::exe::fn::other::fn_59F160, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x658);
    ebp = memory<u32>(esp + 0x10);
    goto at5B3388;
at5B33CE:
    ecx = memory<u32>(esi + 4);
    ebx = memory<u32>(ecx + 4);
    { const u8 left = memory<u8>(ebx + 0x15), right = 0, result = u8(left - right); zero = result == 0; }
    ebp = ebx;
    if (!zero) goto at5B33FF;
    esp = esp;
at5B33E0:
    edx = memory<u32>(ebp + 8);
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_59FDB0, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x67B);
    ebp = memory<u32>(ebp);
    push(c, ebx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x684);  // _free
    esp += 4;
    { const u8 left = memory<u8>(ebp + 0x15), right = 0, result = u8(left - right); zero = result == 0; }
    ebx = ebp;
    if (zero) goto at5B33E0;
at5B33FF:
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esi + 4);
    memory<u32>(esi + 8) = 0;
    memory<u32>(eax) = eax;
    esi = memory<u32>(esi + 4);
    memory<u32>(esi + 8) = esi;
at5B3417:
    ecx = memory<u32>(edi + 0x53C);
    if (ecx == 0) goto at5B3451;
    fpu.push(memory<float>(edi + 0x540));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu.push(memory<float>(game::exe::var::gameTime));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5B3447;
    push(c, 0);
    push(c, 0);
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::weapons::BSP_HudMapScreen_SetSpeakingUnit, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground + 0x6D7);  // HudMapScreen_SetSpeakingUnit
at5B3447:
    memory<u32>(edi + 0x53C) = 0;
at5B3451:
    ecx = memory<u32>(esp + 0x2C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_5A81F1), "auto_mixed", "sub_5A81F1", enter_5A81F1},
    {s32(game::exe::fn::hud::BSP_HudMapScreen_LoadBackground), "auto_mixed", "HudMapScreen_LoadBackground", enter_5B2D70},
};
const bool installed = install(rows);
}  // namespace
}
