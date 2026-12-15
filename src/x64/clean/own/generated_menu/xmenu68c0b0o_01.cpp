// xmenu68c0b0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu68c0b0o_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu68c0b0o {
namespace {
// 68C0B0
// to be polished: plain form, because: plain form asked for
void enter_68C0B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 0xBC);
    enter(c, entry - 4, 0x66FFA0u, 0x68C0BEu);  // HudSupportManagerScreen_HasAvailableEntries
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0xBC);
    if (!zero) goto at68C0E0;
    enter(c, entry - 4, 0x6529E0u, 0x68C0CDu);
    if (u8(eax) != 0) goto at68C0F8;
at68C0D1:
    ecx = memory<u32>(esi + 0xBC);
    enter(c, entry - 4, 0x65F170u, 0x68C0DCu);  // SupportManager_PlayUnavailableSound
at68C0DC:
    esi = word4;
    c.esp = entry + 8; return;
at68C0E0:
    enter(c, entry - 4, 0x652A30u, 0x68C0E5u);
    if (u8(eax) != 0) goto at68C0D1;
    ecx = memory<u32>(esi + 0xBC);
    enter(c, entry - 4, 0x6529E0u, 0x68C0F4u);
    if (u8(eax) == 0) goto at68C153;
at68C0F8:
    eax = memory<u32>(0xE18D1Cu);
    if (eax == 0) goto at68C0DC;
    ecx = memory<u32>(0xE18D20u);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at68C0DC;
    edx = memory<u32>(0xE198C4u);
    eax = memory<u32>(edx + 0xBC);
    if (memory<u8>(eax + 0x30) == 0) goto at68C12A;
    ecx = memory<u32>(esi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
at68C12A:
    word8 = 0;
    enter(c, entry - 8, 0x4F8670u, 0x68C131u);  // FrontEndScreens_SetLevel3Set
    edx = memory<u32>(0xE188A8u);
    wordC = 0;
    word10 = edx;
    enter(c, entry - 0x10, 0x4D8B70u, 0x68C13Fu);  // GameInputContexts_PushLevel_004d8b70
    enter(c, entry - 4, 0x4B4B00u, 0x68C147u);  // Game_GetControlledVehicle
    word8 = eax;
    ecx = esi;
    enter(c, entry - 8, 0x68AA40u, 0x68C14Fu);  // InGameInterface_RequestSceneForUnit
    esi = word4;
    c.esp = entry + 8; return;
at68C153:
    ecx = esi;
    enter(c, entry - 4, 0x68BC80u, 0x68C15Au);  // InGameInterface_BuildTacticalOverlayList
    if (u8(eax) == 0) goto at68C0D1;
    eax = memory<u32>(esi + 0x64);
    if (memory<u8>(eax + 0x82) != 0) goto at68C0DC;
    if (memory<u8>(eax + 0x81) != 0) goto at68C0DC;
    word8 = 0;
    wordC = 0x50u;
    word10 = 0x4Eu;
    enter(c, entry - 0x10, 0x4F8670u, 0x68C18Au);  // FrontEndScreens_SetLevel3Set
    eax = memory<u32>(0xE188A8u);
    { const u8 left = memory<u8>(eax + 0x19C4), right = 0, result = u8(left - right); zero = result == 0; }
    word8 = 0;
    if (zero) goto at68C1BE;
    wordC = 0xEu;
    word10 = 0x14u;
    word14 = eax;
    enter(c, entry - 0x14, 0x4D8B70u, 0x68C1A7u);  // GameInputContexts_PushLevel_004d8b70
    eax = arg1;
    ecx = memory<u32>(esi + 0xBC);
    word8 = eax;
    enter(c, entry - 8, 0x65BE80u, 0x68C1BAu);  // HudSupportManagerScreen_SetTrackedUnitTarget
    esi = word4;
    c.esp = entry + 8; return;
at68C1BE:
    wordC = 0xAu;
    word10 = 6;
    word14 = 0xBu;
    word18 = 4;
    word1C = 0x12u;
    word20 = 0x14u;
    word24 = eax;
    enter(c, entry - 0x24, 0x4D8B70u, 0x68C1D0u);  // GameInputContexts_PushLevel_004d8b70
    eax = arg1;
    ecx = memory<u32>(esi + 0xBC);
    word8 = eax;
    enter(c, entry - 8, 0x65BE80u, 0x68C1E3u);  // HudSupportManagerScreen_SetTrackedUnitTarget
    esi = word4;
    c.esp = entry + 8; return;
}

// 68C1F0
// to be polished: plain form, because: plain form asked for
void enter_68C1F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x1Cu;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    edi = ecx;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x68C203u);  // Game_GetEffectiveGameMode
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x14) = eax;
    if (zero) goto at68C21F;
    if (eax == 5) goto at68C21F;
    if (eax == 6) goto at68C21F;
    if (eax != 7) goto at68C3E7;
at68C21F:
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    edx = memory<u32>(eax + ecx * 4 + 0x18CC);
    if (memory<u8>(edx + 0x19) == 0) goto at68C270;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, 0x6529E0u, 0x68C242u);
    if (u8(eax) != 0) goto at68C270;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, 0x652A20u, 0x68C251u);
    if (u8(eax) != 0) goto at68C270;
    ecx = memory<u32>(edi + 0xBC);
    if (memory<u8>(ecx + 0xA) != u8(eax)) goto at68C270;
    push(c, 0);
    enter(c, esp, 0x652A50u, 0x68C267u);
    push(c, 0);
    ecx = edi;
    enter(c, esp, 0x68C0B0u, 0x68C270u);  // InGameInterface_ToggleTacticalOverlay
at68C270:
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x19CC);
    ebx = memory<u32>(ecx + 0x58);
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0xF) = u8(0);
    if (zero) goto at68C3B5;
    push(c, ebp);
    esp = esp;
at68C290:
    esi = memory<u32>(ebx + 8);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    ecx = esi;
    enter(c, esp, eax, 0x68C29Eu);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    edx = memory<u32>(0xE188A8u);
    if (zero) goto at68C2DD;
    ecx = memory<u32>(esi + 0x9D4);
    if (ecx == 0) goto at68C2DD;
    eax = memory<u32>(edx + 0x18EC);
    eax = memory<u32>(edx + eax * 4 + 0x18CC);
    ebp = memory<u32>(esi + 0x54);
    if (ebp != memory<u32>(eax + 0x28)) goto at68C2DD;
    eax = memory<u32>(ecx + 0x3D0);
    eax = memory<u32>(eax + 0x900);
    if (eax == 4) goto at68C32C;
    if (eax == 5) goto at68C32C;
at68C2DD:
    if (memory<u8>(esi + 0x5D) != 0) goto at68C31C;
    ebp = memory<u32>(edx + 0x18EC);
    ecx = esi;
    enter(c, esp, 0x9FFD20u, 0x68C2F0u);  // Unit_LossCountingSlot
    if (eax != ebp) goto at68C31C;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x1Cu);
    ecx = esi;
    enter(c, esp, eax, 0x68C2FFu);
    if (u8(eax) != 0) goto at68C31C;
    eax = memory<u32>(esi + 0x188);
    if (eax == 9) goto at68C349;
    ecx = memory<u32>(0xE188A8u);
    if (eax == memory<u32>(ecx + 0x18EC)) goto at68C349;
at68C31C:
    ebx = memory<u32>(ebx + 4);
    if (ebx != 0) goto at68C290;
    goto at68C3B4;
at68C32C:
    enter(c, esp, 0x7EE4E0u, 0x68C331u);  // PlaneSquadron_DetachPilot
    ecx = memory<u32>(edi + 0xBC);
    push(c, 0);
    enter(c, esp, 0x652A50u, 0x68C33Eu);
    push(c, 0);
    ecx = edi;
    enter(c, esp, 0x68C0B0u, 0x68C347u);  // InGameInterface_ToggleTacticalOverlay
    goto at68C3B4;
at68C349:
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(esp + 0x13) = u8(1);
    enter(c, esp, 0x6529E0u, 0x68C359u);
    if (u8(eax) == 0) goto at68C3B4;
    edx = memory<u32>(0xE188A8u);
    eax = memory<u32>(edx + 0x18EC);
    push(c, eax);
    ecx = esi;
    enter(c, esp, 0x927CC0u, 0x68C371u);  // UnitRoleMaskFor
    ecx = memory<u32>(edi + 0xBC);
    push(c, 1);
    enter(c, esp, 0x652A50u, 0x68C37Eu);
    ecx = edi;
    enter(c, esp, 0x68B3F0u, 0x68C385u);  // InGameInterface_CollapseLevel3WhenSpectating
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    ecx = esi;
    enter(c, esp, eax, 0x68C390u);
    if (u8(eax) == 0) goto at68C3A6;
    ecx = memory<u32>(esi + 0x9D4);
    edx = memory<u32>(0xE198C4u);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x40);
    goto at68C3AF;
at68C3A6:
    eax = memory<u32>(0xE198C4u);
    ecx = memory<u32>(eax + 0x40);
    push(c, esi);
at68C3AF:
    enter(c, esp, 0x647300u, 0x68C3B4u);  // InGameHudRoot_SetSpectatedUnit
at68C3B4:
    ebp = pop(c);
at68C3B5:
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, 0x652A30u, 0x68C3C0u);
    if (u8(eax) == 0) goto at68C3E7;
    if (memory<u8>(esp + 0xF) != 0) goto at68C3E7;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, 0x652A20u, 0x68C3D6u);
    if (u8(eax) != 0) goto at68C3E7;
    ecx = memory<u32>(edi + 0xBC);
    push(c, 0);
    enter(c, esp, 0x652A50u, 0x68C3E7u);
at68C3E7:
    if (memory<u8>(0xE1AE80u) != 0) goto at68C401;
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x5Au);
    enter(c, esp, 0x4C43C0u, 0x68C3FDu);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C462;
at68C401:
    memory<u8>(0xE1AE80u) = u8(0);
    ecx = memory<u32>(edi + 0x90);
    if (memory<u8>(ecx + 4) != 0) goto at68C452;
    ecx = memory<u32>(edi + 0x40);
    push(c, 0);
    enter(c, esp, 0x644220u, 0x68C41Eu);  // InGameInterface_StoreField1C
    push(c, 0);
    push(c, 0x29u);
    ecx = edi;
    enter(c, esp, 0x4CC460u, 0x68C429u);  // FrontEndManager_PushInterfaceRequest
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x5Au);
    enter(c, esp, 0x4C43C0u, 0x68C436u);  // InputAction_WasPressedThisFrame
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(edi + 0x90);
    if (zero) goto at68C449;
    push(c, 0);
    enter(c, esp, 0x53D290u, 0x68C447u);
    goto at68C462;
at68C449:
    push(c, 1);
    enter(c, esp, 0x53D290u, 0x68C450u);
    goto at68C462;
at68C452:
    edx = memory<u32>(0xE188D8u);
    push(c, edx);
    push(c, 0x20u);
    ecx = edi;
    enter(c, esp, 0x4CC460u, 0x68C462u);  // FrontEndManager_PushInterfaceRequest
at68C462:
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    edx = memory<u32>(eax + ecx * 4 + 0x18CC);
    if (memory<u8>(edx + 0x19) == 0) goto at68C5E4;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, 0x6529E0u, 0x68C489u);
    ecx = memory<u32>(0xE18D1Cu);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = memory<u32>(0xE18D20u);
    setLow(ebx, u8(eax));
    if (zero) goto at68C4EA;
    eax = esi;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax != 1) goto at68C4EA;
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (!carry && !zero) goto at68C4BC;
    enter(c, esp, 0xBF6713u, 0x68C4B0u);  // LIBCRT_unmatched_00bf6713
    esi = memory<u32>(0xE18D20u);
    ecx = memory<u32>(0xE18D1Cu);
at68C4BC:
    setLow(eax, (memory<u32>(ecx) == 0x39u) ? 1 : 0);
    setLow(ebx, u8(ebx) | u8(eax));
    if (ecx == 0) goto at68C4D1;
    edx = esi;
    edx -= ecx;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at68C4E2;
at68C4D1:
    enter(c, esp, 0xBF6713u, 0x68C4D6u);  // LIBCRT_unmatched_00bf6713
    esi = memory<u32>(0xE18D20u);
    ecx = memory<u32>(0xE18D1Cu);
at68C4E2:
    setLow(eax, (memory<u32>(ecx) == 0x3Bu) ? 1 : 0);
    setLow(ebx, u8(ebx) | u8(eax));
at68C4EA:
    if (u8(ebx) != 0) goto at68C5E4;
    eax = memory<u32>(esp + 0x14);
    if (eax == 8) goto at68C55A;
    if (eax == 0) goto at68C55A;
    if (eax == 1) goto at68C55A;
    if (eax == 2) goto at68C55A;
    if (eax == 3) goto at68C55A;
    if (memory<u32>(0xE188D8u) != 0) goto at68C55A;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, 0x6529E0u, 0x68C522u);
    if (u8(eax) != 0) goto at68C54E;
    ecx = memory<u32>(edi + 0xA8);
    enter(c, esp, 0x54D3C0u, 0x68C531u);
    if (eax != 0) goto at68C54E;
    ecx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(ecx + 0xBC);
    enter(c, esp, 0x6529C0u, 0x68C546u);
    if (u8(eax) == 0) goto at68C5E4;
at68C54E:
    esi = memory<u32>(0xE18D20u);
    ecx = memory<u32>(0xE18D1Cu);
at68C55A:
    if (ecx == 0) goto at68C5E4;
    esi -= ecx;
    { const u32 old = u32(s32(esi)); const u32 result = u32(u32(s32(esi) >> 2)); esi = result; zero = result == 0; }
    if (zero) goto at68C5E4;
    edx = memory<u32>(0xE198C4u);
    eax = memory<u32>(edx + 0xBC);
    if (memory<u8>(eax + 0x30) == 0) goto at68C585;
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
at68C585:
    push(c, 0);
    enter(c, esp, 0x4F8670u, 0x68C58Cu);  // FrontEndScreens_SetLevel3Set
    edx = memory<u32>(0xE188A8u);
    push(c, 0);
    push(c, edx);
    enter(c, esp, 0x4D8B70u, 0x68C59Au);  // GameInputContexts_PushLevel_004d8b70
    esp += 0xCu;
    enter(c, esp, 0x4B4B00u, 0x68C5A2u);  // Game_GetControlledVehicle
    if (eax == memory<u32>(edi + 0x38)) goto at68C5E4;
    if (eax == 0) goto at68C5E4;
    if (memory<u8>(eax + 0x5C) == 0) goto at68C5E4;
    if (memory<u8>(eax + 0x5D) != 0) goto at68C5E4;
    if (memory<u8>(eax + 0x60) != 0) goto at68C5E4;
    if (memory<u8>(eax + 0x5E) != 0) goto at68C5E4;
    ecx = memory<u32>(edi + 0x20);
    if (ecx == 0x2Bu) goto at68C5E4;
    if (ecx == 0x2Cu) goto at68C5E4;
    if (ecx == 0x2Du) goto at68C5E4;
    if (ecx == 0x29u) goto at68C5E4;
    push(c, eax);
    push(c, 0x20u);
    ecx = edi;
    enter(c, esp, 0x4CC460u, 0x68C5E4u);  // FrontEndManager_PushInterfaceRequest
at68C5E4:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x89u);
    enter(c, esp, 0x4C43C0u, 0x68C5F4u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C5FF;
    ecx = edi;
    enter(c, esp, 0x68A160u, 0x68C5FFu);  // InGameInterface_UpdateScreen98Spectate
at68C5FF:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x8Au);
    enter(c, esp, 0x4C43C0u, 0x68C60Fu);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C61A;
    ecx = edi;
    enter(c, esp, 0x68A1F0u, 0x68C61Au);  // InGameInterface_UpdateScreen9CSpectate
at68C61A:
    eax = memory<u32>(edi + 0x20);
    if (eax == 0x2Bu) goto at68CAD9;
    if (eax == 0x2Cu) goto at68CAD9;
    if (eax == 0x2Du) goto at68CAD9;
    if (eax == 0x29u) goto at68CAD9;
    ecx = memory<u32>(0xE188A8u);
    push(c, 0xC1u);
    enter(c, esp, 0x4C43C0u, 0x68C651u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C6B8;
    eax = memory<u32>(0xE198C4u);
    eax = memory<u32>(eax + 0xA8);
    if (memory<u8>(eax + 5) == 0) goto at68C66C;
    if (memory<u8>(eax + 8) != 0) goto at68C6B8;
at68C66C:
    if (memory<u8>(0xF88A30u) != 0) goto at68C685;
    push(c, 0xA4u);
    enter(c, esp, memory<u32>(0xCE2350u), 0x68C680u);
    if (s16(u16(eax)) < 0) goto at68C6C0;
at68C685:
    eax = memory<u32>(edi + 0x64);
    if (memory<u8>(eax + 0x81) != 0) goto at68C6C0;
    if (memory<u8>(eax + 0x82) != 0) goto at68C6C0;
    eax = memory<u32>(edi + 0x78);
    if (memory<u8>(eax + 0x156) != 0) goto at68C6C0;
    if (memory<u8>(eax + 0x157) != 0) goto at68C6C0;
    ecx = edi;
    enter(c, esp, 0x68B470u, 0x68C6B6u);  // InGameInterface_BackOutOneOverlayLevel
    goto at68C6C0;
at68C6B8:
    ecx = memory<u32>(edi + 0x64);
    enter(c, esp, 0x5FB080u, 0x68C6C0u);  // HudOrderScreen_Idle
at68C6C0:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0xD6u);
    enter(c, esp, 0x4C43C0u, 0x68C6D0u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C6FE;
    eax = memory<u32>(edi + 0x5C);
    if (memory<u8>(eax + 4) == 0) goto at68C6FE;
    push(c, 1);
    push(c, 1);
    ecx = edi;
    memory<u8>(eax + 4) = u8(0);
    enter(c, esp, 0x68AB80u, 0x68C6ECu);  // InGameInterface_CollapseOverlays
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x4BEC00u, 0x68C6F7u);  // InputManager_GetSingleton
    ecx = eax;
    enter(c, esp, 0xA92C40u, 0x68C6FEu);  // InputManager_Update
at68C6FE:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0xFBu);
    enter(c, esp, 0x4C43C0u, 0x68C70Eu);  // InputAction_WasPressedThisFrame
    memory<u8>(esp + 0x12) = u8(u8(eax));
    enter(c, esp, 0x4BEC00u, 0x68C717u);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx + 0x2F3C);
    setLow(ebx, memory<u8>(edx + 0xB));
    enter(c, esp, 0x4BEC00u, 0x68C728u);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 0x2F3C);
    edx = memory<u8>(ecx + 0x10);
    ecx = memory<u32>(0xE188A8u);
    push(c, 0xFCu);
    memory<u8>(esp + 0x14) = u8(u8(edx));
    enter(c, esp, 0x4C43C0u, 0x68C749u);  // InputAction_WasPressedThisFrame
    memory<u8>(esp + 0x13) = u8(u8(eax));
    enter(c, esp, 0x4BEC00u, 0x68C752u);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 0x2F6C);
    edx = memory<u8>(ecx + 0xB);
    memory<u8>(esp + 0xF) = u8(u8(edx));
    enter(c, esp, 0x4BEC00u, 0x68C768u);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 0x2F6C);
    edx = memory<u8>(ecx + 0x10);
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(esp + 0x11) = u8(u8(edx));
    enter(c, esp, 0x673130u, 0x68C784u);  // HudSupportManagerScreen_UpdateInfoPanel
    ecx = memory<u32>(edi + 0xC0);
    enter(c, esp, 0x612DA0u, 0x68C78Fu);  // HudPowerupManagerScreen_RefreshPromptWidgets
    eax = memory<u32>(edi + 0xC0);
    if (memory<u8>(eax + 4) == 0) goto at68C801;
    ecx = memory<u32>(0xF88C30u);
    enter(c, esp, 0x8ED9C0u, 0x68C7A6u);  // PowerUpManager_LocalPlayerHasUsableItem
    if (u8(eax) != 0) goto at68C801;
    eax = memory<u32>(0xE18D1Cu);
    if (eax == 0) goto at68C801;
    ecx = memory<u32>(0xE18D20u);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at68C801;
    edx = memory<u32>(0xE198C4u);
    eax = memory<u32>(edx + 0xBC);
    if (memory<u8>(eax + 0x30) == 0) goto at68C7DC;
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
at68C7DC:
    push(c, 0);
    enter(c, esp, 0x4F8670u, 0x68C7E3u);  // FrontEndScreens_SetLevel3Set
    edx = memory<u32>(0xE188A8u);
    push(c, 0);
    push(c, edx);
    enter(c, esp, 0x4D8B70u, 0x68C7F1u);  // GameInputContexts_PushLevel_004d8b70
    esp += 0xCu;
    enter(c, esp, 0x4B4B00u, 0x68C7F9u);  // Game_GetControlledVehicle
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x68AA40u, 0x68C801u);  // InGameInterface_RequestSceneForUnit
at68C801:
    if (u8(ebx) == 0) goto at68C82D;
    eax = memory<u32>(edi + 0xC0);
    if (memory<u8>(eax + 4) != 0) goto at68C82D;
    ecx = memory<u32>(0xE188D8u);
    if (ecx == 0) goto at68C89A;
    enter(c, esp, 0x927880u, 0x68C820u);  // ControlledTarget
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x68C0B0u, 0x68C828u);  // InGameInterface_ToggleTacticalOverlay
    goto at68CA2C;
at68C82D:
    if (memory<u8>(esp + 0xF) == 0) goto at68C8A9;
    ecx = memory<u32>(edi + 0xC0);
    if (memory<u8>(ecx + 4) != 0) goto at68C8A9;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, 0x652A20u, 0x68C84Bu);
    if (u8(eax) != 0) goto at68C8A9;
    edx = memory<u32>(0xE198C4u);
    eax = memory<u32>(edx + 0xA8);
    ecx = memory<u32>(eax + 0x20);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    enter(c, esp, eax, 0x68C865u);
    if (u8(eax) == 0) goto at68C87B;
    ecx = memory<u32>(0xE198C4u);
    edx = memory<u32>(ecx + 0xA8);
    if (memory<u8>(edx + 8) != 0) goto at68C8A9;
at68C87B:
    if (memory<u32>(0xE188D8u) == 0) goto at68C89A;
    eax = memory<u32>(edi + 0xCC);
    eax = memory<u32>(eax + 0x4C);
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x68C0B0u, 0x68C895u);  // InGameInterface_ToggleTacticalOverlay
    goto at68CA2C;
at68C89A:
    eax = 0;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x68C0B0u, 0x68C8A4u);  // InGameInterface_ToggleTacticalOverlay
    goto at68CA2C;
at68C8A9:
    if (memory<u8>(esp + 0x10) != 0) goto at68C8CF;
    if (memory<u8>(esp + 0x11) != 0) goto at68C8CF;
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x108u);
    enter(c, esp, 0x4C43C0u, 0x68C8C7u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C98E;
at68C8CF:
    eax = memory<u32>(edi + 0x64);
    if (memory<u8>(eax + 0x81) != 0) goto at68C98E;
    if (memory<u8>(eax + 0x82) != 0) goto at68C98E;
    ecx = memory<u32>(0xE198C4u);
    eax = memory<u32>(ecx + 0xA8);
    if (memory<u8>(eax + 5) == 0) goto at68C908;
    if (memory<u8>(eax + 8) != 0) goto at68C98E;
at68C908:
    if (memory<u8>(0xE0C978u) == 0) goto at68C974;
    edx = memory<u32>(edi + 0xC0);
    if (memory<u8>(edx + 4) != 0) goto at68C974;
    ecx = memory<u32>(0xF88C30u);
    enter(c, esp, 0x8ED9C0u, 0x68C928u);  // PowerUpManager_LocalPlayerHasUsableItem
    if (u8(eax) == 0) goto at68C974;
    push(c, 0);
    push(c, 0x50u);
    push(c, 0x4Fu);
    enter(c, esp, 0x4F8670u, 0x68C937u);  // FrontEndScreens_SetLevel3Set
    eax = memory<u32>(0xE188A8u);
    esp += 0xCu;
    { const u8 left = memory<u8>(eax + 0x19C4), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, 0);
    if (zero) goto at68C95C;
    push(c, 0xEu);
    push(c, 0x14u);
    push(c, eax);
    enter(c, esp, 0x4D8B70u, 0x68C954u);  // GameInputContexts_PushLevel_004d8b70
    esp += 0x10u;
    goto at68CA2C;
at68C95C:
    push(c, 0xAu);
    push(c, 6);
    push(c, 0xBu);
    push(c, 4);
    push(c, 0x14u);
    push(c, eax);
    enter(c, esp, 0x4D8B70u, 0x68C96Cu);  // GameInputContexts_PushLevel_004d8b70
    esp += 0x1Cu;
    goto at68CA2C;
at68C974:
    ecx = memory<u32>(0xE18D1Cu);
    if (ecx == 0) goto at68CA2C;
    eax = memory<u32>(0xE18D20u);
    eax -= ecx;
    { const u32 old = u32(s32(eax)); const u32 result = u32(u32(s32(eax) >> 2)); eax = result; zero = result == 0; }
    goto at68C9EB;
at68C98E:
    if (memory<u8>(esp + 0x12) != 0) goto at68C9A0;
    if (memory<u8>(esp + 0x13) == 0) goto at68CA2C;
at68C9A0:
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, 0x6529E0u, 0x68C9ABu);
    if (u8(eax) == 0) goto at68C9C2;
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
    ecx = edi;
    enter(c, esp, 0x68B3F0u, 0x68C9C0u);  // InGameInterface_CollapseLevel3WhenSpectating
    goto at68CA2C;
at68C9C2:
    ecx = memory<u32>(edi + 0xC0);
    if (memory<u8>(ecx + 4) == 0) goto at68CA2C;
    enter(c, esp, 0x611750u, 0x68C9D3u);  // HudPowerupManagerScreen_IsScrolling
    if (u8(eax) != 0) goto at68CA2C;
    eax = memory<u32>(0xE18D1Cu);
    if (eax == 0) goto at68CA2C;
    edx = memory<u32>(0xE18D20u);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
at68C9EB:
    if (zero) goto at68CA2C;
    eax = memory<u32>(0xE198C4u);
    ecx = memory<u32>(eax + 0xBC);
    if (memory<u8>(ecx + 0x30) == 0) goto at68CA08;
    edx = memory<u32>(edi + 0xBC);
    memory<u8>(edx + 0xA) = u8(1);
at68CA08:
    push(c, 0);
    enter(c, esp, 0x4F8670u, 0x68CA0Fu);  // FrontEndScreens_SetLevel3Set
    eax = memory<u32>(0xE188A8u);
    push(c, 0);
    push(c, eax);
    enter(c, esp, 0x4D8B70u, 0x68CA1Cu);  // GameInputContexts_PushLevel_004d8b70
    esp += 0xCu;
    enter(c, esp, 0x4B4B00u, 0x68CA24u);  // Game_GetControlledVehicle
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x68AA40u, 0x68CA2Cu);  // InGameInterface_RequestSceneForUnit
at68CA2C:
    ecx = memory<u32>(0xE188A8u);
    push(c, 0x4Bu);
    enter(c, esp, 0x4C43C0u, 0x68CA39u);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68CAA9;
    ecx = memory<u32>(edi + 0xC0);
    if (memory<u8>(ecx + 4) == 0) goto at68CAA9;
    enter(c, esp, 0x611750u, 0x68CA4Eu);  // HudPowerupManagerScreen_IsScrolling
    if (u8(eax) != 0) goto at68CAA9;
    eax = memory<u32>(0xE18D1Cu);
    if (eax == 0) goto at68CAA9;
    ecx = memory<u32>(0xE18D20u);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at68CAA9;
    edx = memory<u32>(0xE198C4u);
    eax = memory<u32>(edx + 0xBC);
    if (memory<u8>(eax + 0x30) == 0) goto at68CA84;
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
at68CA84:
    push(c, 0);
    enter(c, esp, 0x4F8670u, 0x68CA8Bu);  // FrontEndScreens_SetLevel3Set
    edx = memory<u32>(0xE188A8u);
    push(c, 0);
    push(c, edx);
    enter(c, esp, 0x4D8B70u, 0x68CA99u);  // GameInputContexts_PushLevel_004d8b70
    esp += 0xCu;
    enter(c, esp, 0x4B4B00u, 0x68CAA1u);  // Game_GetControlledVehicle
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x68AA40u, 0x68CAA9u);  // InGameInterface_RequestSceneForUnit
at68CAA9:
    if (memory<u32>(0xE188D8u) == 0) goto at68CAD9;
    eax = memory<u32>(0xE198C4u);
    ecx = memory<u32>(eax + 0xBC);
    enter(c, esp, 0x6529C0u, 0x68CAC2u);
    if (u8(eax) == 0) goto at68CAD9;
    ecx = memory<u32>(0xE198C4u);
    ecx = memory<u32>(ecx + 0xBC);
    push(c, 0);
    enter(c, esp, 0x6529B0u, 0x68CAD9u);
at68CAD9:
    edx = memory<u32>(edi + 0x104);
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE19311u) == 0) goto at68CB4A;
    eax = memory<u32>(0xE188A8u);
    if (memory<u32>(eax + 0x19FC) == 0) goto at68CB4A;
    esi = memory<u32>(eax + 0x19FC);
    if ((memory<u8>(esi + 0x5C) & 2) != 0) goto at68CB0C;
    ecx = esi;
    enter(c, esp, 0xB6DB70u, 0x68CB0Cu);  // Transform_RefreshWorldMatrix
at68CB0C:
    fpu.push(memory<float>(esi + 0x124));
    fpu[0] = fpu.sub(fpu[0], memory<double>(0xD7A308u));
    fpu[0] = fpu.mul(fpu[0], memory<double>(0xD7A348u));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at68CB79;
    x0 = {};
at68CB31:
    memory<u32>(esp + 0x14) = x0.u[0];
at68CB37:
    fpu.push(memory<float>(esp + 0x14));
    push(c, ecx);
    ecx = memory<u32>(edi + 0x104);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0xA79880u, 0x68CB4Au);  // SoundInstance_ScaleVolume
at68CB4A:
    ecx = memory<u32>(edi + 0x6C);
    if (memory<u8>(ecx + 4) == 0) goto at68CB5D;
    enter(c, esp, 0x604F30u, 0x68CB58u);  // PlaneHudScreen_GetCockpitViewFlag
    if (eax == 1) goto at68CB6F;
at68CB5D:
    edi = memory<u32>(edi + 0x84);
    if (memory<u8>(edi + 4) == 0) goto at68CB94;
    if (memory<u32>(edi + 0x74) != 2) goto at68CB94;
at68CB6F:
    push(c, 0xCF7A90u);  // "Cockpit"
    goto at68CC49;
at68CB79:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(0xD7A24Cu); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at68CB31;
    memory<u32>(esp + 0x14) = x1.u[0];
    goto at68CB37;
at68CB94:
    eax = memory<u32>(0xE188A8u);
    esi = memory<u32>(eax + 0x19FC);
    if ((memory<u8>(esi + 0x5C) & 2) != 0) goto at68CBAC;
    ecx = esi;
    enter(c, esp, 0xB6DB70u, 0x68CBACu);  // Transform_RefreshWorldMatrix
at68CBAC:
    fpu.push(memory<float>(esi + 0x120));
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x19F0);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x124));
    esp -= 8;
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, 0x78CF20u, 0x68CBE3u);  // GameWorld_SampleWaterHeight
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at68CBF1;
    setLow(ebx, 1);
    goto at68CBF3;
at68CBF1:
    setLow(ebx, 0);
at68CBF3:
    ecx = memory<u32>(0xE188D8u);
    if (ecx == 0) goto at68CC35;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 8);
    enter(c, esp, eax, 0x68CC06u);
    if (u8(eax) == 0) goto at68CC35;
    ecx = memory<u32>(0xE188D8u);
    { const u8 left = memory<u8>(ecx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    esi = ecx;
    if (!zero) goto at68CC20;
    enter(c, esp, 0x414DB0u, 0x68CC20u);  // EntityPose_RefreshWorld
at68CC20:
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] >= memory<float>(0xCF1430u)) goto at68CC35;
    eax = 0;
    goto at68CC3A;
at68CC35:
    eax = 1;
at68CC3A:
    { const u8 result = u8(u8(ebx) & u8(eax)); zero = result == 0; }
    eax = 0xCE9B1Cu;  // "Air"
    if (!zero) goto at68CC48;
    eax = 0xCE5484u;  // "Underwater"
at68CC48:
    push(c, eax);
at68CC49:
    ecx = memory<u32>(0xF8BBD8u);
    enter(c, esp, 0xA7B710u, 0x68CC54u);  // SoundManager_SetListenerEnvironment
    push(c, 0xCu);
    enter(c, esp, 0x4C1E90u, 0x68CC5Bu);  // ProfileHintsOwner_GetSingleton
    ecx = eax;
    enter(c, esp, 0x427190u, 0x68CC62u);  // AutoTest_Step
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0x1Cu;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x68C0B0, "auto_menu", "InGameInterface_ToggleTacticalOverlay", enter_68C0B0},
    {0x68C1F0, "auto_menu", "InGameInterface_Update", enter_68C1F0},
};
const bool installed = install(rows);
}  // namespace
}
