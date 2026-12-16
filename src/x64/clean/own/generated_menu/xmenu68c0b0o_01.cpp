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
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudSupportManagerScreen_HasAvailableEntries, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0xE);  // HudSupportManagerScreen_HasAvailableEntries
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0xBC);
    if (!zero) goto at68C0E0;
    enter(c, entry - 4, game::exe::fn::shared::fn_6529E0, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x1D);
    if (u8(eax) != 0) goto at68C0F8;
at68C0D1:
    ecx = memory<u32>(esi + 0xBC);
    enter(c, entry - 4, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x2C);  // SupportManager_PlayUnavailableSound
at68C0DC:
    esi = word4;
    c.esp = entry + 8; return;
at68C0E0:
    enter(c, entry - 4, game::exe::fn::menu::fn_652A30, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x35);
    if (u8(eax) != 0) goto at68C0D1;
    ecx = memory<u32>(esi + 0xBC);
    enter(c, entry - 4, game::exe::fn::shared::fn_6529E0, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x44);
    if (u8(eax) == 0) goto at68C153;
at68C0F8:
    eax = memory<u32>(game::exe::var::data::data_E18D1C);
    if (eax == 0) goto at68C0DC;
    ecx = memory<u32>(game::exe::var::data::data_E18D20);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at68C0DC;
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0xBC);
    if (memory<u8>(eax + 0x30) == 0) goto at68C12A;
    ecx = memory<u32>(esi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
at68C12A:
    word8 = 0;
    enter(c, entry - 8, game::exe::fn::screens::showOnLevel3, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x81);  // FrontEndScreens_SetLevel3Set
    edx = memory<u32>(game::exe::var::theGame);
    wordC = 0;
    word10 = edx;
    enter(c, entry - 0x10, game::exe::fn::screens::openList, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x8F);  // GameInputContexts_PushLevel_004d8b70
    enter(c, entry - 4, game::exe::fn::hud::playerUnit, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x97);  // Game_GetControlledVehicle
    word8 = eax;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::BSP_InGameInterface_RequestSceneForUnit, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x9F);  // InGameInterface_RequestSceneForUnit
    esi = word4;
    c.esp = entry + 8; return;
at68C153:
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::other::BSP_InGameInterface_BuildTacticalOverlayList, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0xAA);  // InGameInterface_BuildTacticalOverlayList
    if (u8(eax) == 0) goto at68C0D1;
    eax = memory<u32>(esi + 0x64);
    if (memory<u8>(eax + 0x82) != 0) goto at68C0DC;
    if (memory<u8>(eax + 0x81) != 0) goto at68C0DC;
    word8 = 0;
    wordC = 0x50u;
    word10 = 0x4Eu;
    enter(c, entry - 0x10, game::exe::fn::screens::showOnLevel3, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0xDA);  // FrontEndScreens_SetLevel3Set
    eax = memory<u32>(game::exe::var::theGame);
    { const u8 left = memory<u8>(eax + 0x19C4), right = 0, result = u8(left - right); zero = result == 0; }
    word8 = 0;
    if (zero) goto at68C1BE;
    wordC = 0xEu;
    word10 = 0x14u;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::screens::openList, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0xF7);  // GameInputContexts_PushLevel_004d8b70
    eax = arg1;
    ecx = memory<u32>(esi + 0xBC);
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::ai::BSP_HudSupportManagerScreen_SetTrackedUnitTarget, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x10A);  // HudSupportManagerScreen_SetTrackedUnitTarget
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
    enter(c, entry - 0x24, game::exe::fn::screens::openList, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x120);  // GameInputContexts_PushLevel_004d8b70
    eax = arg1;
    ecx = memory<u32>(esi + 0xBC);
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::ai::BSP_HudSupportManagerScreen_SetTrackedUnitTarget, game::exe::fn::inGameInterface::toggleTacticalOverlay + 0x133);  // HudSupportManagerScreen_SetTrackedUnitTarget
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
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::other::BSP_InGameInterface_Update + 0x13);  // Game_GetEffectiveGameMode
    { const u32 left = eax, right = 4, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x14) = eax;
    if (zero) goto at68C21F;
    if (eax == 5) goto at68C21F;
    if (eax == 6) goto at68C21F;
    if (eax != 7) goto at68C3E7;
at68C21F:
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    edx = memory<u32>(eax + ecx * 4 + 0x18CC);
    if (memory<u8>(edx + 0x19) == 0) goto at68C270;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, game::exe::fn::shared::fn_6529E0, game::exe::fn::other::BSP_InGameInterface_Update + 0x52);
    if (u8(eax) != 0) goto at68C270;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, game::exe::fn::menu::fn_652A20, game::exe::fn::other::BSP_InGameInterface_Update + 0x61);
    if (u8(eax) != 0) goto at68C270;
    ecx = memory<u32>(edi + 0xBC);
    if (memory<u8>(ecx + 0xA) != u8(eax)) goto at68C270;
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::fn_652A50, game::exe::fn::other::BSP_InGameInterface_Update + 0x77);
    push(c, 0);
    ecx = edi;
    enter(c, esp, game::exe::fn::inGameInterface::toggleTacticalOverlay, game::exe::fn::other::BSP_InGameInterface_Update + 0x80);  // InGameInterface_ToggleTacticalOverlay
at68C270:
    eax = memory<u32>(game::exe::var::theGame);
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
    enter(c, esp, eax, game::exe::fn::other::BSP_InGameInterface_Update + 0xAE);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    edx = memory<u32>(game::exe::var::theGame);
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
    enter(c, esp, game::exe::fn::mission::lossSlot, game::exe::fn::other::BSP_InGameInterface_Update + 0x100);  // Unit_LossCountingSlot
    if (eax != ebp) goto at68C31C;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x1Cu);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_InGameInterface_Update + 0x10F);
    if (u8(eax) != 0) goto at68C31C;
    eax = memory<u32>(esi + 0x188);
    if (eax == 9) goto at68C349;
    ecx = memory<u32>(game::exe::var::theGame);
    if (eax == memory<u32>(ecx + 0x18EC)) goto at68C349;
at68C31C:
    ebx = memory<u32>(ebx + 4);
    if (ebx != 0) goto at68C290;
    goto at68C3B4;
at68C32C:
    enter(c, esp, game::exe::fn::planes::BSP_PlaneSquadron_DetachPilot, game::exe::fn::other::BSP_InGameInterface_Update + 0x141);  // PlaneSquadron_DetachPilot
    ecx = memory<u32>(edi + 0xBC);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::fn_652A50, game::exe::fn::other::BSP_InGameInterface_Update + 0x14E);
    push(c, 0);
    ecx = edi;
    enter(c, esp, game::exe::fn::inGameInterface::toggleTacticalOverlay, game::exe::fn::other::BSP_InGameInterface_Update + 0x157);  // InGameInterface_ToggleTacticalOverlay
    goto at68C3B4;
at68C349:
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(esp + 0x13) = u8(1);
    enter(c, esp, game::exe::fn::shared::fn_6529E0, game::exe::fn::other::BSP_InGameInterface_Update + 0x169);
    if (u8(eax) == 0) goto at68C3B4;
    edx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(edx + 0x18EC);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_UnitRoleMaskFor, game::exe::fn::other::BSP_InGameInterface_Update + 0x181);  // UnitRoleMaskFor
    ecx = memory<u32>(edi + 0xBC);
    push(c, 1);
    enter(c, esp, game::exe::fn::menu::fn_652A50, game::exe::fn::other::BSP_InGameInterface_Update + 0x18E);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_CollapseLevel3WhenSpectating, game::exe::fn::other::BSP_InGameInterface_Update + 0x195);  // InGameInterface_CollapseLevel3WhenSpectating
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0xFu);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_InGameInterface_Update + 0x1A0);
    if (u8(eax) == 0) goto at68C3A6;
    ecx = memory<u32>(esi + 0x9D4);
    edx = memory<u32>(game::exe::var::view);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x40);
    goto at68C3AF;
at68C3A6:
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x40);
    push(c, esi);
at68C3AF:
    enter(c, esp, game::exe::fn::unit::show, game::exe::fn::other::BSP_InGameInterface_Update + 0x1C4);  // InGameHudRoot_SetSpectatedUnit
at68C3B4:
    ebp = pop(c);
at68C3B5:
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, game::exe::fn::menu::fn_652A30, game::exe::fn::other::BSP_InGameInterface_Update + 0x1D0);
    if (u8(eax) == 0) goto at68C3E7;
    if (memory<u8>(esp + 0xF) != 0) goto at68C3E7;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, game::exe::fn::menu::fn_652A20, game::exe::fn::other::BSP_InGameInterface_Update + 0x1E6);
    if (u8(eax) != 0) goto at68C3E7;
    ecx = memory<u32>(edi + 0xBC);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::fn_652A50, game::exe::fn::other::BSP_InGameInterface_Update + 0x1F7);
at68C3E7:
    if (memory<u8>(game::exe::var::data::data_E1AE80) != 0) goto at68C401;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x5Au);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x20D);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C462;
at68C401:
    memory<u8>(game::exe::var::data::data_E1AE80) = u8(0);
    ecx = memory<u32>(edi + 0x90);
    if (memory<u8>(ecx + 4) != 0) goto at68C452;
    ecx = memory<u32>(edi + 0x40);
    push(c, 0);
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_StoreField1C, game::exe::fn::other::BSP_InGameInterface_Update + 0x22E);  // InGameInterface_StoreField1C
    push(c, 0);
    push(c, 0x29u);
    ecx = edi;
    enter(c, esp, game::exe::fn::screen::open, game::exe::fn::other::BSP_InGameInterface_Update + 0x239);  // FrontEndManager_PushInterfaceRequest
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x5Au);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x246);  // InputAction_WasPressedThisFrame
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(edi + 0x90);
    if (zero) goto at68C449;
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::fn_53D290, game::exe::fn::other::BSP_InGameInterface_Update + 0x257);
    goto at68C462;
at68C449:
    push(c, 1);
    enter(c, esp, game::exe::fn::menu::fn_53D290, game::exe::fn::other::BSP_InGameInterface_Update + 0x260);
    goto at68C462;
at68C452:
    edx = memory<u32>(game::exe::var::playerObject);
    push(c, edx);
    push(c, 0x20u);
    ecx = edi;
    enter(c, esp, game::exe::fn::screen::open, game::exe::fn::other::BSP_InGameInterface_Update + 0x272);  // FrontEndManager_PushInterfaceRequest
at68C462:
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    edx = memory<u32>(eax + ecx * 4 + 0x18CC);
    if (memory<u8>(edx + 0x19) == 0) goto at68C5E4;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, game::exe::fn::shared::fn_6529E0, game::exe::fn::other::BSP_InGameInterface_Update + 0x299);
    ecx = memory<u32>(game::exe::var::data::data_E18D1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    esi = memory<u32>(game::exe::var::data::data_E18D20);
    setLow(ebx, u8(eax));
    if (zero) goto at68C4EA;
    eax = esi;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (eax != 1) goto at68C4EA;
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (!carry && !zero) goto at68C4BC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_InGameInterface_Update + 0x2C0);  // LIBCRT_unmatched_00bf6713
    esi = memory<u32>(game::exe::var::data::data_E18D20);
    ecx = memory<u32>(game::exe::var::data::data_E18D1C);
at68C4BC:
    setLow(eax, (memory<u32>(ecx) == 0x39u) ? 1 : 0);
    setLow(ebx, u8(ebx) | u8(eax));
    if (ecx == 0) goto at68C4D1;
    edx = esi;
    edx -= ecx;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at68C4E2;
at68C4D1:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_InGameInterface_Update + 0x2E6);  // LIBCRT_unmatched_00bf6713
    esi = memory<u32>(game::exe::var::data::data_E18D20);
    ecx = memory<u32>(game::exe::var::data::data_E18D1C);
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
    if (memory<u32>(game::exe::var::playerObject) != 0) goto at68C55A;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, game::exe::fn::shared::fn_6529E0, game::exe::fn::other::BSP_InGameInterface_Update + 0x332);
    if (u8(eax) != 0) goto at68C54E;
    ecx = memory<u32>(edi + 0xA8);
    enter(c, esp, game::exe::fn::script::hintSecondsCall, game::exe::fn::other::BSP_InGameInterface_Update + 0x341);
    if (eax != 0) goto at68C54E;
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0xBC);
    enter(c, esp, game::exe::fn::menu::fn_6529C0, game::exe::fn::other::BSP_InGameInterface_Update + 0x356);
    if (u8(eax) == 0) goto at68C5E4;
at68C54E:
    esi = memory<u32>(game::exe::var::data::data_E18D20);
    ecx = memory<u32>(game::exe::var::data::data_E18D1C);
at68C55A:
    if (ecx == 0) goto at68C5E4;
    esi -= ecx;
    { const u32 old = u32(s32(esi)); const u32 result = u32(u32(s32(esi) >> 2)); esi = result; zero = result == 0; }
    if (zero) goto at68C5E4;
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0xBC);
    if (memory<u8>(eax + 0x30) == 0) goto at68C585;
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
at68C585:
    push(c, 0);
    enter(c, esp, game::exe::fn::screens::showOnLevel3, game::exe::fn::other::BSP_InGameInterface_Update + 0x39C);  // FrontEndScreens_SetLevel3Set
    edx = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    push(c, edx);
    enter(c, esp, game::exe::fn::screens::openList, game::exe::fn::other::BSP_InGameInterface_Update + 0x3AA);  // GameInputContexts_PushLevel_004d8b70
    esp += 0xCu;
    enter(c, esp, game::exe::fn::hud::playerUnit, game::exe::fn::other::BSP_InGameInterface_Update + 0x3B2);  // Game_GetControlledVehicle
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
    enter(c, esp, game::exe::fn::screen::open, game::exe::fn::other::BSP_InGameInterface_Update + 0x3F4);  // FrontEndManager_PushInterfaceRequest
at68C5E4:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x89u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x404);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C5FF;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_UpdateScreen98Spectate, game::exe::fn::other::BSP_InGameInterface_Update + 0x40F);  // InGameInterface_UpdateScreen98Spectate
at68C5FF:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x8Au);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x41F);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C61A;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_UpdateScreen9CSpectate, game::exe::fn::other::BSP_InGameInterface_Update + 0x42A);  // InGameInterface_UpdateScreen9CSpectate
at68C61A:
    eax = memory<u32>(edi + 0x20);
    if (eax == 0x2Bu) goto at68CAD9;
    if (eax == 0x2Cu) goto at68CAD9;
    if (eax == 0x2Du) goto at68CAD9;
    if (eax == 0x29u) goto at68CAD9;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0xC1u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x461);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C6B8;
    eax = memory<u32>(game::exe::var::view);
    eax = memory<u32>(eax + 0xA8);
    if (memory<u8>(eax + 5) == 0) goto at68C66C;
    if (memory<u8>(eax + 8) != 0) goto at68C6B8;
at68C66C:
    if (memory<u8>(game::exe::var::data::gamepadPresent) != 0) goto at68C685;
    push(c, 0xA4u);
    enter(c, esp, memory<u32>(game::exe::var::import::user32_GetKeyState), game::exe::fn::other::BSP_InGameInterface_Update + 0x490);
    if (s16(u16(eax)) < 0) goto at68C6C0;
at68C685:
    eax = memory<u32>(edi + 0x64);
    if (memory<u8>(eax + 0x81) != 0) goto at68C6C0;
    if (memory<u8>(eax + 0x82) != 0) goto at68C6C0;
    eax = memory<u32>(edi + 0x78);
    if (memory<u8>(eax + 0x156) != 0) goto at68C6C0;
    if (memory<u8>(eax + 0x157) != 0) goto at68C6C0;
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_BackOutOneOverlayLevel, game::exe::fn::other::BSP_InGameInterface_Update + 0x4C6);  // InGameInterface_BackOutOneOverlayLevel
    goto at68C6C0;
at68C6B8:
    ecx = memory<u32>(edi + 0x64);
    enter(c, esp, game::exe::fn::hud::BSP_HudOrderScreen_Idle, game::exe::fn::other::BSP_InGameInterface_Update + 0x4D0);  // HudOrderScreen_Idle
at68C6C0:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0xD6u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x4E0);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C6FE;
    eax = memory<u32>(edi + 0x5C);
    if (memory<u8>(eax + 4) == 0) goto at68C6FE;
    push(c, 1);
    push(c, 1);
    ecx = edi;
    memory<u8>(eax + 4) = u8(0);
    enter(c, esp, game::exe::fn::hud::collapseOverlays, game::exe::fn::other::BSP_InGameInterface_Update + 0x4FC);  // InGameInterface_CollapseOverlays
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::other::BSP_InGameInterface_Update + 0x507);  // InputManager_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::input::update, game::exe::fn::other::BSP_InGameInterface_Update + 0x50E);  // InputManager_Update
at68C6FE:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0xFBu);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x51E);  // InputAction_WasPressedThisFrame
    memory<u8>(esp + 0x12) = u8(u8(eax));
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::other::BSP_InGameInterface_Update + 0x527);  // InputManager_GetSingleton
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx + 0x2F3C);
    setLow(ebx, memory<u8>(edx + 0xB));
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::other::BSP_InGameInterface_Update + 0x538);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 0x2F3C);
    edx = memory<u8>(ecx + 0x10);
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0xFCu);
    memory<u8>(esp + 0x14) = u8(u8(edx));
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x559);  // InputAction_WasPressedThisFrame
    memory<u8>(esp + 0x13) = u8(u8(eax));
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::other::BSP_InGameInterface_Update + 0x562);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 0x2F6C);
    edx = memory<u8>(ecx + 0xB);
    memory<u8>(esp + 0xF) = u8(u8(edx));
    enter(c, esp, game::exe::fn::input::get, game::exe::fn::other::BSP_InGameInterface_Update + 0x578);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 0x2F6C);
    edx = memory<u8>(ecx + 0x10);
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(esp + 0x11) = u8(u8(edx));
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateInfoPanel, game::exe::fn::other::BSP_InGameInterface_Update + 0x594);  // HudSupportManagerScreen_UpdateInfoPanel
    ecx = memory<u32>(edi + 0xC0);
    enter(c, esp, game::exe::fn::hud::BSP_HudPowerupManagerScreen_RefreshPromptWidgets, game::exe::fn::other::BSP_InGameInterface_Update + 0x59F);  // HudPowerupManagerScreen_RefreshPromptWidgets
    eax = memory<u32>(edi + 0xC0);
    if (memory<u8>(eax + 4) == 0) goto at68C801;
    ecx = memory<u32>(game::exe::var::modifiers);
    enter(c, esp, game::exe::fn::other::BSP_PowerUpManager_LocalPlayerHasUsableItem, game::exe::fn::other::BSP_InGameInterface_Update + 0x5B6);  // PowerUpManager_LocalPlayerHasUsableItem
    if (u8(eax) != 0) goto at68C801;
    eax = memory<u32>(game::exe::var::data::data_E18D1C);
    if (eax == 0) goto at68C801;
    ecx = memory<u32>(game::exe::var::data::data_E18D20);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at68C801;
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0xBC);
    if (memory<u8>(eax + 0x30) == 0) goto at68C7DC;
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
at68C7DC:
    push(c, 0);
    enter(c, esp, game::exe::fn::screens::showOnLevel3, game::exe::fn::other::BSP_InGameInterface_Update + 0x5F3);  // FrontEndScreens_SetLevel3Set
    edx = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    push(c, edx);
    enter(c, esp, game::exe::fn::screens::openList, game::exe::fn::other::BSP_InGameInterface_Update + 0x601);  // GameInputContexts_PushLevel_004d8b70
    esp += 0xCu;
    enter(c, esp, game::exe::fn::hud::playerUnit, game::exe::fn::other::BSP_InGameInterface_Update + 0x609);  // Game_GetControlledVehicle
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_RequestSceneForUnit, game::exe::fn::other::BSP_InGameInterface_Update + 0x611);  // InGameInterface_RequestSceneForUnit
at68C801:
    if (u8(ebx) == 0) goto at68C82D;
    eax = memory<u32>(edi + 0xC0);
    if (memory<u8>(eax + 4) != 0) goto at68C82D;
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == 0) goto at68C89A;
    enter(c, esp, game::exe::fn::ai::BSP_ControlledTarget, game::exe::fn::other::BSP_InGameInterface_Update + 0x630);  // ControlledTarget
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::inGameInterface::toggleTacticalOverlay, game::exe::fn::other::BSP_InGameInterface_Update + 0x638);  // InGameInterface_ToggleTacticalOverlay
    goto at68CA2C;
at68C82D:
    if (memory<u8>(esp + 0xF) == 0) goto at68C8A9;
    ecx = memory<u32>(edi + 0xC0);
    if (memory<u8>(ecx + 4) != 0) goto at68C8A9;
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, game::exe::fn::menu::fn_652A20, game::exe::fn::other::BSP_InGameInterface_Update + 0x65B);
    if (u8(eax) != 0) goto at68C8A9;
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0xA8);
    ecx = memory<u32>(eax + 0x20);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    enter(c, esp, eax, game::exe::fn::other::BSP_InGameInterface_Update + 0x675);
    if (u8(eax) == 0) goto at68C87B;
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0xA8);
    if (memory<u8>(edx + 8) != 0) goto at68C8A9;
at68C87B:
    if (memory<u32>(game::exe::var::playerObject) == 0) goto at68C89A;
    eax = memory<u32>(edi + 0xCC);
    eax = memory<u32>(eax + 0x4C);
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::inGameInterface::toggleTacticalOverlay, game::exe::fn::other::BSP_InGameInterface_Update + 0x6A5);  // InGameInterface_ToggleTacticalOverlay
    goto at68CA2C;
at68C89A:
    eax = 0;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::inGameInterface::toggleTacticalOverlay, game::exe::fn::other::BSP_InGameInterface_Update + 0x6B4);  // InGameInterface_ToggleTacticalOverlay
    goto at68CA2C;
at68C8A9:
    if (memory<u8>(esp + 0x10) != 0) goto at68C8CF;
    if (memory<u8>(esp + 0x11) != 0) goto at68C8CF;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x108u);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x6D7);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68C98E;
at68C8CF:
    eax = memory<u32>(edi + 0x64);
    if (memory<u8>(eax + 0x81) != 0) goto at68C98E;
    if (memory<u8>(eax + 0x82) != 0) goto at68C98E;
    ecx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(ecx + 0xA8);
    if (memory<u8>(eax + 5) == 0) goto at68C908;
    if (memory<u8>(eax + 8) != 0) goto at68C98E;
at68C908:
    if (memory<u8>(game::exe::var::modifiersOn) == 0) goto at68C974;
    edx = memory<u32>(edi + 0xC0);
    if (memory<u8>(edx + 4) != 0) goto at68C974;
    ecx = memory<u32>(game::exe::var::modifiers);
    enter(c, esp, game::exe::fn::other::BSP_PowerUpManager_LocalPlayerHasUsableItem, game::exe::fn::other::BSP_InGameInterface_Update + 0x738);  // PowerUpManager_LocalPlayerHasUsableItem
    if (u8(eax) == 0) goto at68C974;
    push(c, 0);
    push(c, 0x50u);
    push(c, 0x4Fu);
    enter(c, esp, game::exe::fn::screens::showOnLevel3, game::exe::fn::other::BSP_InGameInterface_Update + 0x747);  // FrontEndScreens_SetLevel3Set
    eax = memory<u32>(game::exe::var::theGame);
    esp += 0xCu;
    { const u8 left = memory<u8>(eax + 0x19C4), right = 0, result = u8(left - right); zero = result == 0; }
    push(c, 0);
    if (zero) goto at68C95C;
    push(c, 0xEu);
    push(c, 0x14u);
    push(c, eax);
    enter(c, esp, game::exe::fn::screens::openList, game::exe::fn::other::BSP_InGameInterface_Update + 0x764);  // GameInputContexts_PushLevel_004d8b70
    esp += 0x10u;
    goto at68CA2C;
at68C95C:
    push(c, 0xAu);
    push(c, 6);
    push(c, 0xBu);
    push(c, 4);
    push(c, 0x14u);
    push(c, eax);
    enter(c, esp, game::exe::fn::screens::openList, game::exe::fn::other::BSP_InGameInterface_Update + 0x77C);  // GameInputContexts_PushLevel_004d8b70
    esp += 0x1Cu;
    goto at68CA2C;
at68C974:
    ecx = memory<u32>(game::exe::var::data::data_E18D1C);
    if (ecx == 0) goto at68CA2C;
    eax = memory<u32>(game::exe::var::data::data_E18D20);
    eax -= ecx;
    { const u32 old = u32(s32(eax)); const u32 result = u32(u32(s32(eax) >> 2)); eax = result; zero = result == 0; }
    goto at68C9EB;
at68C98E:
    if (memory<u8>(esp + 0x12) != 0) goto at68C9A0;
    if (memory<u8>(esp + 0x13) == 0) goto at68CA2C;
at68C9A0:
    ecx = memory<u32>(edi + 0xBC);
    enter(c, esp, game::exe::fn::shared::fn_6529E0, game::exe::fn::other::BSP_InGameInterface_Update + 0x7BB);
    if (u8(eax) == 0) goto at68C9C2;
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_CollapseLevel3WhenSpectating, game::exe::fn::other::BSP_InGameInterface_Update + 0x7D0);  // InGameInterface_CollapseLevel3WhenSpectating
    goto at68CA2C;
at68C9C2:
    ecx = memory<u32>(edi + 0xC0);
    if (memory<u8>(ecx + 4) == 0) goto at68CA2C;
    enter(c, esp, game::exe::fn::hud::BSP_HudPowerupManagerScreen_IsScrolling, game::exe::fn::other::BSP_InGameInterface_Update + 0x7E3);  // HudPowerupManagerScreen_IsScrolling
    if (u8(eax) != 0) goto at68CA2C;
    eax = memory<u32>(game::exe::var::data::data_E18D1C);
    if (eax == 0) goto at68CA2C;
    edx = memory<u32>(game::exe::var::data::data_E18D20);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
at68C9EB:
    if (zero) goto at68CA2C;
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xBC);
    if (memory<u8>(ecx + 0x30) == 0) goto at68CA08;
    edx = memory<u32>(edi + 0xBC);
    memory<u8>(edx + 0xA) = u8(1);
at68CA08:
    push(c, 0);
    enter(c, esp, game::exe::fn::screens::showOnLevel3, game::exe::fn::other::BSP_InGameInterface_Update + 0x81F);  // FrontEndScreens_SetLevel3Set
    eax = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    push(c, eax);
    enter(c, esp, game::exe::fn::screens::openList, game::exe::fn::other::BSP_InGameInterface_Update + 0x82C);  // GameInputContexts_PushLevel_004d8b70
    esp += 0xCu;
    enter(c, esp, game::exe::fn::hud::playerUnit, game::exe::fn::other::BSP_InGameInterface_Update + 0x834);  // Game_GetControlledVehicle
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_RequestSceneForUnit, game::exe::fn::other::BSP_InGameInterface_Update + 0x83C);  // InGameInterface_RequestSceneForUnit
at68CA2C:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x4Bu);
    enter(c, esp, game::exe::fn::input::actionPressed, game::exe::fn::other::BSP_InGameInterface_Update + 0x849);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at68CAA9;
    ecx = memory<u32>(edi + 0xC0);
    if (memory<u8>(ecx + 4) == 0) goto at68CAA9;
    enter(c, esp, game::exe::fn::hud::BSP_HudPowerupManagerScreen_IsScrolling, game::exe::fn::other::BSP_InGameInterface_Update + 0x85E);  // HudPowerupManagerScreen_IsScrolling
    if (u8(eax) != 0) goto at68CAA9;
    eax = memory<u32>(game::exe::var::data::data_E18D1C);
    if (eax == 0) goto at68CAA9;
    ecx = memory<u32>(game::exe::var::data::data_E18D20);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at68CAA9;
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0xBC);
    if (memory<u8>(eax + 0x30) == 0) goto at68CA84;
    ecx = memory<u32>(edi + 0xBC);
    memory<u8>(ecx + 0xA) = u8(1);
at68CA84:
    push(c, 0);
    enter(c, esp, game::exe::fn::screens::showOnLevel3, game::exe::fn::other::BSP_InGameInterface_Update + 0x89B);  // FrontEndScreens_SetLevel3Set
    edx = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    push(c, edx);
    enter(c, esp, game::exe::fn::screens::openList, game::exe::fn::other::BSP_InGameInterface_Update + 0x8A9);  // GameInputContexts_PushLevel_004d8b70
    esp += 0xCu;
    enter(c, esp, game::exe::fn::hud::playerUnit, game::exe::fn::other::BSP_InGameInterface_Update + 0x8B1);  // Game_GetControlledVehicle
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_InGameInterface_RequestSceneForUnit, game::exe::fn::other::BSP_InGameInterface_Update + 0x8B9);  // InGameInterface_RequestSceneForUnit
at68CAA9:
    if (memory<u32>(game::exe::var::playerObject) == 0) goto at68CAD9;
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xBC);
    enter(c, esp, game::exe::fn::menu::fn_6529C0, game::exe::fn::other::BSP_InGameInterface_Update + 0x8D2);
    if (u8(eax) == 0) goto at68CAD9;
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0xBC);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::fn_6529B0, game::exe::fn::other::BSP_InGameInterface_Update + 0x8E9);
at68CAD9:
    edx = memory<u32>(edi + 0x104);
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE19311u) == 0) goto at68CB4A;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(eax + 0x19FC) == 0) goto at68CB4A;
    esi = memory<u32>(eax + 0x19FC);
    if ((memory<u8>(esi + 0x5C) & 2) != 0) goto at68CB0C;
    ecx = esi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::other::BSP_InGameInterface_Update + 0x91C);  // Transform_RefreshWorldMatrix
at68CB0C:
    fpu.push(memory<float>(esi + 0x124));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A308));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A348));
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
    enter(c, esp, game::exe::fn::sound::BSP_SoundInstance_ScaleVolume, game::exe::fn::other::BSP_InGameInterface_Update + 0x95A);  // SoundInstance_ScaleVolume
at68CB4A:
    ecx = memory<u32>(edi + 0x6C);
    if (memory<u8>(ecx + 4) == 0) goto at68CB5D;
    enter(c, esp, game::exe::fn::planes::BSP_PlaneHudScreen_GetCockpitViewFlag, game::exe::fn::other::BSP_InGameInterface_Update + 0x968);  // PlaneHudScreen_GetCockpitViewFlag
    if (eax == 1) goto at68CB6F;
at68CB5D:
    edi = memory<u32>(edi + 0x84);
    if (memory<u8>(edi + 4) == 0) goto at68CB94;
    if (memory<u32>(edi + 0x74) != 2) goto at68CB94;
at68CB6F:
    push(c, game::exe::var::text::Cockpit);  // "Cockpit"
    goto at68CC49;
at68CB79:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at68CB31;
    memory<u32>(esp + 0x14) = x1.u[0];
    goto at68CB37;
at68CB94:
    eax = memory<u32>(game::exe::var::theGame);
    esi = memory<u32>(eax + 0x19FC);
    if ((memory<u8>(esi + 0x5C) & 2) != 0) goto at68CBAC;
    ecx = esi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::other::BSP_InGameInterface_Update + 0x9BC);  // Transform_RefreshWorldMatrix
at68CBAC:
    fpu.push(memory<float>(esi + 0x120));
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x19F0);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x124));
    esp -= 8;
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::sea::waveHeight, game::exe::fn::other::BSP_InGameInterface_Update + 0x9F3);  // GameWorld_SampleWaterHeight
    fpu.push(memory<float>(esp + 0x20));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at68CBF1;
    setLow(ebx, 1);
    goto at68CBF3;
at68CBF1:
    setLow(ebx, 0);
at68CBF3:
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == 0) goto at68CC35;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 8);
    enter(c, esp, eax, game::exe::fn::other::BSP_InGameInterface_Update + 0xA16);
    if (u8(eax) == 0) goto at68CC35;
    ecx = memory<u32>(game::exe::var::playerObject);
    { const u8 left = memory<u8>(ecx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    esi = ecx;
    if (!zero) goto at68CC20;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_InGameInterface_Update + 0xA30);  // EntityPose_RefreshWorld
at68CC20:
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] >= memory<float>(game::exe::var::rdata::rdata_CF1430)) goto at68CC35;
    eax = 0;
    goto at68CC3A;
at68CC35:
    eax = 1;
at68CC3A:
    { const u8 result = u8(u8(ebx) & u8(eax)); zero = result == 0; }
    eax = game::exe::var::text::Air;  // "Air"
    if (!zero) goto at68CC48;
    eax = game::exe::var::text::Underwater;  // "Underwater"
at68CC48:
    push(c, eax);
at68CC49:
    ecx = memory<u32>(game::exe::var::mission::sounds);
    enter(c, esp, game::exe::fn::sound::BSP_SoundManager_SetListenerEnvironment, game::exe::fn::other::BSP_InGameInterface_Update + 0xA64);  // SoundManager_SetListenerEnvironment
    push(c, 0xCu);
    enter(c, esp, game::exe::fn::mission::hintsOwner, game::exe::fn::other::BSP_InGameInterface_Update + 0xA6B);  // ProfileHintsOwner_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::autoTest::step, game::exe::fn::other::BSP_InGameInterface_Update + 0xA72);  // AutoTest_Step
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0x1Cu;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::inGameInterface::toggleTacticalOverlay), "auto_menu", "InGameInterface_ToggleTacticalOverlay", enter_68C0B0},
    {s32(game::exe::fn::other::BSP_InGameInterface_Update), "auto_menu", "InGameInterface_Update", enter_68C1F0},
};
const bool installed = install(rows);
}  // namespace
}
