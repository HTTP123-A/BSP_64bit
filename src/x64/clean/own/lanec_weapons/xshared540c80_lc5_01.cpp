// xshared540c80_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared540c80_lc5_calls.h"
#include "own/ships/unit_state.h"
#include "../auto/plain_support.h"
#include "own/shared/stock.h"

namespace game::xshared540c80_lc5 {
namespace {
// 5484F0
// to be polished: plain form, because: plain form asked for
void enter_5484F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word48 = memory<u32>(entry - 0x48);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C);
    u32 &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC);
    u32 &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordC4 = memory<u32>(entry - 0xC4);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::update;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word90 = ebx;
    word94 = ebp;
    word98 = esi;
    ebp = 0;
    esi = ecx;
    { const u32 left = memory<u32>(esi + 0x40), right = ebp, result = u32(left - right); zero = result == 0; }
    word9C = edi;
    word80 = ebp;
    if (zero) goto at5491DB;
    if (memory<u32>(esi + 0x24) == ebp) goto at5491DB;
    eax = memory<u32>(esi + 0x20);
    if (memory<u32>(eax + 0x14) == ebp) goto at5491DB;
    if (memory<u32>(game::exe::var::playerObject) == ebp) goto at5491DB;
    eax = memory<u32>(eax + 0x14);
    wordA0 = ebp;
    ecx = eax;
    enter(c, entry - 0xA0, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::weaponGroups::update + 0x5C);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at5491DB;
    { const u8 left = memory<u8>(esi + 0x108), right = 0, result = u8(left - right); zero = result == 0; }
    edi = ebp + 1;
    if (zero) goto at54860B;
    memory<u8>(esi + 0x108) = u8(0);
    ecx = memory<u32>(game::exe::var::playerObject);
    if (memory<u8>(ecx + 0x5D) != 0) goto at54860B;
    if (memory<u8>(ecx + 0x5E) != 0) goto at54860B;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    wordA0 = 8;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0x9E);
    if (u8(eax) == 0) goto at5485E2;
    eax = memory<u32>(game::exe::var::view);
    if (memory<u32>(eax + 0x84) == ebp) goto at54860B;
    ecx = memory<u32>(eax + 0x84);
    wordA0 = edi;
    enter(c, entry - 0xA0, game::exe::fn::weapons::fn_6502C0, game::exe::fn::weaponGroups::update + 0xBB);
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x84);
    if (memory<u32>(ecx + 0x20) == ebp) goto at5485CD;
    edx = ecx;
    ecx = memory<u32>(edx + 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    wordA0 = edi;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0xD8);
    eax = memory<u32>(game::exe::var::view);
at5485CD:
    eax = memory<u32>(eax + 0x84);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3868); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x5C) = x0.u[0];
    goto at54860B;
at5485E2:
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x4C);
    if (memory<u32>(ecx + 0x30) == edi) goto at54860B;
    enter(c, entry - 0x9C, game::exe::fn::hud::BSP_HudBinoculars_UpdateZoom, game::exe::fn::weaponGroups::update + 0x105);  // HudBinoculars_UpdateZoom
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0x4C);
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1252028); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x38) = x0.u[0];
at54860B:
    if (memory<u8>(esi + 0x109) == 0) goto at54867A;
    memory<u8>(esi + 0x109) = u8(0);
    ecx = memory<u32>(game::exe::var::playerObject);
    if (memory<u8>(ecx + 0x5D) != 0) goto at54867A;
    if (memory<u8>(ecx + 0x5E) != 0) goto at54867A;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    wordA0 = 8;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0x146);
    if (u8(eax) == 0) goto at54867A;
    eax = memory<u32>(game::exe::var::view);
    if (memory<u32>(eax + 0x84) == ebp) goto at54867A;
    ecx = memory<u32>(eax + 0x84);
    if (memory<u32>(ecx + 0x2C) == ebp) goto at54867A;
    { const u32 bits = memory<u32>(esi + 0x10C); x0 = {}; x0.u[0] = bits; }
    eax = ecx;
    ecx = memory<u32>(eax + 0x2C);
    memory<u32>(ecx + 0x388) = x0.u[0];
    eax = memory<u32>(eax + 0x2C);
    { const u32 bits = memory<u32>(esi + 0x110); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x384) = x0.u[0];
at54867A:
    edx = memory<u32>(esi + 0x44);
    wordA0 = edx;
    ecx = esi;
    enter(c, entry - 0xA0, game::exe::fn::weaponGroups::anyUnitHasGroup, game::exe::fn::weaponGroups::update + 0x195);  // HudWeaponGroupScreen_AnyUnitHasGroup
    if (u8(eax) == 0) goto at54868E;
    if (memory<u32>(esi + 0x44) != ebp) goto at548697;
at54868E:
    wordA0 = ebp;
    wordA4 = edi;
    ecx = esi;
    enter(c, entry - 0xA4, game::exe::fn::weaponGroups::stepGroup, game::exe::fn::weaponGroups::update + 0x1A7);  // HudWeaponGroupScreen_StepGroup
at548697:
    ecx = esi;
    enter(c, entry - 0x9C, game::exe::fn::weaponGroups::hideSlots, game::exe::fn::weaponGroups::update + 0x1AE);  // HudWeaponGroupScreen_HideSlotWidgets
    ecx = esi;
    enter(c, entry - 0x9C, game::exe::fn::weaponGroups::updateSight, game::exe::fn::weaponGroups::update + 0x1B5);  // HudWeaponGroupScreen_UpdateGroupSight
    eax = memory<u32>(esi + 0x44);
    { const u32 left = eax, right = 3, result = u32(left - right); eax = result; zero = result == 0; }
    part<u8>(word88, 3) = u8(0);
    word84 = ebp;
    ebx = 4;
    if (zero) goto at548704;
    eax -= edi;
    if (eax == 0) goto at5486F7;
    eax -= edi;
    if (eax != 0) goto at5487F4;
    ecx = memory<u32>(esi + 0x98);
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x88);
    edx = 0;
    { const u8 left = memory<u8>(esi + 0xD5), right = u8(edx), result = u8(left - right); zero = result == 0; }
    wordA0 = ecx;
    setLow(edx, (!zero) ? 1 : 0);
    part<float>(wordA0, 0) = float(fpu.pop());
    wordA4 = ebp;
    word84 = 3;
    wordA8 = edx;
    enter(c, entry - 0xA8, eax, game::exe::fn::weaponGroups::update + 0x202);
    goto at5487F4;
at5486F7:
    word84 = 2;
    goto at5487F4;
at548704:
    if (memory<u8>(esi + 0xD6) == 0) goto at548716;
    word84 = ebx;
    goto at5487F4;
at548716:
    ecx = memory<u32>(esi + 0xC4);
    eax = memory<u8>(esi + 0xD4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    wordA0 = eax;
    word84 = edi;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0x23F);
    ecx = memory<u32>(esi + 0xC8);
    edx = memory<u8>(esi + 0xD4);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    wordA0 = edx;
    enter(c, entry - 0xA0, eax, game::exe::fn::weaponGroups::update + 0x254);
    ecx = memory<u32>(esi + 0xCC);
    eax = memory<u8>(esi + 0xD4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    wordA0 = eax;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0x269);
    ecx = memory<u32>(game::exe::var::playerObject);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    wordA0 = 0x18u;
    edi = ecx;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0x27A);
    if (u8(eax) == 0) goto at548779;
    eax = memory<u32>(game::exe::var::playerObject);
    edi = memory<u32>(eax + 0x3D0);
at548779:
    fpu.push(::units::stateOf(edi).fire.spread);
    wordA0 = ecx;
    ecx = memory<u32>(esi + 0xC4);
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2F8));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDF88));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    enter(c, entry - 0xA0, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, game::exe::fn::weaponGroups::update + 0x2C2);  // GuiWidget_SetLocalY
    fpu.push(part<float>(word7C, 0));
    wordA0 = ecx;
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CEDF80), fpu[0]);
    ecx = memory<u32>(esi + 0xC8);
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    enter(c, entry - 0xA0, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::weaponGroups::update + 0x2E3);  // GuiWidget_SetLocalX
    fpu.push(part<float>(word7C, 0));
    wordA0 = ecx;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEDF78));
    ecx = memory<u32>(esi + 0xCC);
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    enter(c, entry - 0xA0, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::weaponGroups::update + 0x304);  // GuiWidget_SetLocalX
at5487F4:
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x99u;
    enter(c, entry - 0xA0, game::exe::fn::input::actionPressed, game::exe::fn::weaponGroups::update + 0x314);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at548818;
    { const u32 bits = memory<u32>(game::exe::var::gameTime); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x104) = x0.u[0];
at548818:
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x9Cu;
    enter(c, entry - 0xA0, game::exe::fn::input::actionPressed, game::exe::fn::weaponGroups::update + 0x338);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at548A86;
    wordA0 = 2;
at548832:
    ecx = esi;
    enter(c, entry - 0xA0, game::exe::fn::weaponGroups::selectGroup, game::exe::fn::weaponGroups::update + 0x349);  // HudWeaponGroupScreen_SelectGroup
at548839:
    ecx = memory<u32>(esi + 0x40);
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, game::exe::fn::weaponGroups::update + 0x351);  // EntityPose_GetWorldMatrix
    ecx = entry - 0x78;
    wordA0 = ecx;
    ecx = eax + 0x20;
    edx = entry - 0x70;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_Direction_ToPitchYaw, game::exe::fn::weaponGroups::update + 0x362);  // Direction_ToPitchYaw
    { const u32 left = memory<u32>(esi + 0x44), right = 0, result = u32(left - right); zero = result == 0; }
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0xCC);
    eax = memory<u32>(eax + 0x4C);
    memory<u32>(esi + 0x54) = eax;
    if (zero) goto at5491C2;
    ecx = esi;
    enter(c, entry - 0x9C, game::exe::fn::weaponGroups::holdsGroup, game::exe::fn::weaponGroups::update + 0x385);  // HudWeaponGroup_HoldsKindRole
    if (u8(eax) == 0) goto at549134;
    wordA0 = 2;
    ecx = esi;
    enter(c, entry - 0xA0, game::exe::fn::weaponGroups::servesAnyUnit, game::exe::fn::weaponGroups::update + 0x396);  // HudWeaponGroup_AnyEntryHasRole
    if (u8(eax) != 0) goto at548E4A;
    wordA0 = 3;
    ecx = esi;
    enter(c, entry - 0xA0, game::exe::fn::weaponGroups::servesAnyUnit, game::exe::fn::weaponGroups::update + 0x3A7);  // HudWeaponGroup_AnyEntryHasRole
    if (u8(eax) != 0) goto at548E4A;
    part<u8>(word88, 2) = u8(u8(eax));
at5488A3:
    edx = memory<u32>(esi + 0x54);
    if (edx == 0) goto at5488FE;
    eax = memory<u32>(esi + 0x20);
    eax = memory<u32>(eax + 0x14);
    eax = memory<u32>(eax + 0x54);
    ecx = eax;
    enter(c, entry - 0x9C, game::exe::fn::side::relation, game::exe::fn::weaponGroups::update + 0x3CA);  // Recon_RelationIfIdentified
    if (eax != 0) goto at5488FE;
    ecx = memory<u32>(esi + 0x54);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    wordA0 = 0x36u;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0x3DA);
    if (u8(eax) != 0) goto at5488FE;
    eax = word84;
    eax = eax + eax * 4;
    { const u32 left = memory<u32>(esi + eax * 4 + 0x60), right = 0, result = u32(left - right); zero = result == 0; }
    eax = esi + eax * 4 + 0x60;
    if (zero) goto at5488FE;
    ecx = memory<u32>(esi + 0x20);
    ecx = memory<u32>(ecx + 0x14);
    if (memory<u32>(esi + 0x54) == ecx) goto at5488FE;
    ecx = memory<u8>(esi + 0xD4);
    eax = memory<u32>(eax);
    edx = memory<u32>(eax);
    wordA0 = ecx;
    ecx = eax;
at5488F9:
    edx = memory<u32>(edx + 0x34);
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0x40E);
at5488FE:
    ebp = 0;
    { const u8 left = part<u8>(word88, 2), right = 0, result = u8(left - right); zero = result == 0; }
    part<u8>(word8C, 0) = u8(0);
    if (zero) goto at548975;
    ecx = memory<u32>(esi + 0x54);
    if (ecx == 0) goto at548975;
    eax = memory<u32>(esi + 0x20);
    eax = memory<u32>(eax + 0x14);
    edx = memory<u32>(ecx + 0x54);
    if (edx == memory<u32>(eax + 0x54)) goto at548975;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x10C);
    enter(c, entry - 0x9C, edx, game::exe::fn::weaponGroups::update + 0x43B);
    if (u8(eax) == 0) goto at548975;
    eax = memory<u32>(esi + 0x54);
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = memory<u16>(eax + 0x174);
    part<u8>(word8C, 0) = u8(1);
    if (zero) goto at548975;
    if (memory<u8>(game::exe::var::data::data_E19B4D) == 0) goto at548975;
    wordA0 = 1;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_Color_StaticRedA, game::exe::fn::weaponGroups::update + 0x462);  // Color_StaticRedA
    wordA4 = eax;
    enter(c, entry - 0xA4, game::exe::fn::other::BSP_Color_StaticRedA, game::exe::fn::weaponGroups::update + 0x468);  // Color_StaticRedA
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE89CC));
    wordA8 = ecx;
    ecx = memory<u32>(esi + 0x54);
    part<float>(wordA8, 0) = float(fpu.pop());
    edi = eax;
    enter(c, entry - 0xA8, game::exe::fn::entity::worldPosition, game::exe::fn::weaponGroups::update + 0x47C);  // EntityPose_GetWorldPositionRefreshed
    edx = edi;
    ecx = eax;
    enter(c, entry - 0xA8, game::exe::fn::render::BSP_DebugDraw_WireSphereMarker, game::exe::fn::weaponGroups::update + 0x485);  // DebugDraw_WireSphereMarker
at548975:
    eax = word8C;
    ecx = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(esi + 0x40);
    wordA0 = ebp;
    wordA4 = eax;
    wordA8 = 0x99u;
    enter(c, entry - 0xA8, game::exe::fn::input::actionPressed, game::exe::fn::weaponGroups::update + 0x49E);  // InputAction_WasPressedThisFrame
    ecx = memory<u32>(game::exe::var::theGame);
    wordA8 = eax;
    wordAC = 0x99u;
    enter(c, entry - 0xAC, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::weaponGroups::update + 0x4AF);  // InputManager_IsActionHeld
    fpu.push(part<float>(word70, 0));
    ecx = edi;
    wordAC = eax;
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    part<float>(wordB4, 0) = float(fpu.pop());
    enter(c, entry - 0xB4, game::exe::fn::entity::worldPosition, game::exe::fn::weaponGroups::update + 0x4C9);  // EntityPose_GetWorldPositionRefreshed
    fpu.push(memory<float>(eax));
    ecx = (entry - 0xC0);
    memory<float>(ecx) = float(fpu.pop());
    word78 = (entry - 0xC0);
    fpu.push(memory<float>(eax + 4));
    memory<float>(ecx + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ecx + 8) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x44);
    wordC4 = ecx;
    ecx = entry - 0x48;
    enter(c, entry - 0xC4, game::exe::fn::weapons::BSP_GunAimMessage79_Construct, game::exe::fn::weaponGroups::update + 0x4EF);  // GunAimMessage79_Construct
    ebp = 0;
    { const u32 left = memory<u32>(esi + 0x24), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word4 = 0;
    if (less || zero) goto at548A2F;
    edi = 0;
at5489F3:
    edx = memory<u32>(esi + 0x20);
    { const u32 left = memory<u32>(edi + edx + 0x14), right = 0, result = u32(left - right); zero = result == 0; }
    eax = edi + edx;
    if (zero) goto at548A24;
    eax = memory<u32>(eax + 0x14);
    wordA0 = eax;
    ecx = esi;
    enter(c, entry - 0xA0, game::exe::fn::weaponGroups::servesUnit, game::exe::fn::weaponGroups::update + 0x51B);  // HudWeaponGroup_UnitHasKindRole
    if (u8(eax) == 0) goto at548A24;
    eax = memory<u32>(esi + 0x20);
    ecx = memory<u32>(edi + eax + 0x14);
    wordA0 = 0;
    wordA4 = 3;
    edx = entry - 0x48;
    wordA8 = edx;
    enter(c, entry - 0xA8, game::exe::fn::message::sendToHost, game::exe::fn::weaponGroups::update + 0x534);  // Session_RouteMessage
at548A24:
    ebp += 1;
    edi += 0x18u;
    if (s32(ebp) < s32(memory<u32>(esi + 0x24))) goto at5489F3;
at548A2F:
    if (memory<u32>(esi + 0x44) != 5) goto at54911A;
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x99u;
    enter(c, entry - 0xA0, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::weaponGroups::update + 0x559);  // InputManager_IsActionHeld
    memory<u8>(esi + 0x100) = u8(memory<u8>(esi + 0x100) | u8(eax));
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x4Bu;
    enter(c, entry - 0xA0, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::weaponGroups::update + 0x56C);  // InputManager_IsActionHeld
    if (u8(eax) != 0) goto at549019;
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0xECu;
    enter(c, entry - 0xA0, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::weaponGroups::update + 0x584);  // InputManager_IsActionHeld
    if (u8(eax) != 0) goto at549019;
    eax = 1;
    goto at54901B;
at548A86:
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x9Du;
    enter(c, entry - 0xA0, game::exe::fn::input::actionPressed, game::exe::fn::weaponGroups::update + 0x5A6);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at548AA1;
    wordA0 = 3;
    goto at548832;
at548AA1:
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x9Eu;
    enter(c, entry - 0xA0, game::exe::fn::input::actionPressed, game::exe::fn::weaponGroups::update + 0x5C1);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at548ABB;
    wordA0 = ebx;
    goto at548832;
at548ABB:
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x9Fu;
    enter(c, entry - 0xA0, game::exe::fn::input::actionPressed, game::exe::fn::weaponGroups::update + 0x5DB);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at548AD6;
    wordA0 = 5;
    goto at548832;
at548AD6:
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x9Bu;
    enter(c, entry - 0xA0, game::exe::fn::input::actionPressed, game::exe::fn::weaponGroups::update + 0x5F6);  // InputAction_WasPressedThisFrame
    if (u8(eax) == 0) goto at548C47;
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x99u;
    enter(c, entry - 0xA0, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::weaponGroups::update + 0x60E);  // InputManager_IsActionHeld
    if (u8(eax) == 0) goto at548C47;
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xBC);
    if (memory<u8>(ecx + 5) != 0) goto at548839;
    edx = memory<u32>(eax + 0xC0);
    if (memory<u8>(edx + 5) != 0) goto at548839;
    if (memory<u32>(esi + 0x44) != 3) goto at548839;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x19CC);
    eax = memory<u32>(ecx + 4);
    ecx = memory<u32>(eax + 8);
    edi = memory<u32>(eax + 4);
    ebp = 0;
    { const u32 result = u32(ecx); zero = result == 0; less = s32(result) < 0; }
    word8C = ecx;
    if (less || zero) goto at548839;
at548B57:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    wordA0 = 0x29u;
    ecx = edi;
    enter(c, entry - 0xA0, eax, game::exe::fn::weaponGroups::update + 0x672);
    if (u8(eax) == 0) goto at548BEA;
    if (memory<u8>(edi + 0x5E) != 0) goto at548BEA;
    eax = memory<u32>(edi + 0x174);
    eax = memory<u32>(eax + 8);
    if (eax == 4) goto at548B8D;
    if (eax == 5) goto at548B8D;
    if (eax == 6) goto at548B8D;
    if (eax != 7) goto at548BEA;
at548B8D:
    ecx = memory<u32>(edi + 0x21C);
    if (ecx == 0) goto at548BCF;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    wordA0 = 5;
    enter(c, entry - 0xA0, eax, game::exe::fn::weaponGroups::update + 0x6B0);
    if (u8(eax) == 0) goto at548BCF;
    eax = memory<u32>(edi + 0x21C);
    wordA0 = eax;
    ecx = entry - 0x6C;
    enter(c, entry - 0xA0, game::exe::fn::weapons::BSP_HudWeaponGroupEntryC_Construct, game::exe::fn::weaponGroups::update + 0x6C4);  // HudWeaponGroupEntryC_Construct
    word80 |= 1;
    ecx = entry - 0x6C;
    wordA0 = ecx;
    ecx = esi + 0x20;
    enter(c, entry - 0xA0, game::exe::fn::ai::TMPL_Rec18Array_IndexOfTarget_00545c20, game::exe::fn::weaponGroups::update + 0x6D6);  // TMPL_Rec18Array_IndexOfTarget_00545c20
    if (eax == 0xFFFFFFFFu) goto at548BCF;
    setLow(ebx, 1);
    goto at548BD1;
at548BCF:
    setLow(ebx, 0);
at548BD1:
    if ((part<u8>(word80, 0) & 1) == 0) goto at548BE6;
    word80 &= 0xFFFFFFFEu;
    ecx = entry - 0x6C;
    enter(c, entry - 0x9C, game::exe::fn::weapons::BSP_HudWeaponGroupEntryB_Destruct, game::exe::fn::weaponGroups::update + 0x6F6);  // HudWeaponGroupEntryB_Destruct
at548BE6:
    if (u8(ebx) != 0) goto at548BFF;
at548BEA:
    edi = memory<u32>(edi + 0x34);
    ebp += 1;
    if (s32(ebp) < s32(word8C)) goto at548B57;
    goto at548839;
at548BFF:
    ecx = memory<u32>(game::exe::var::view);
    edx = memory<u32>(ecx + 0x4C);
    if (memory<u32>(edx + 0x40) == 0) goto at548C3A;
    ecx = memory<u32>(ecx + 0x8C);
    eax = edx;
    eax = memory<u32>(eax + 0x40);
    fpu.push(memory<float>(eax + 0x388));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x384));
    part<float>(wordA4, 0) = float(fpu.pop());
    enter(c, entry - 0xA4, game::exe::fn::hud::BSP_HudScreen_QueueSelection_0067b3d0, game::exe::fn::weaponGroups::update + 0x744);  // HudScreen_QueueSelection_0067b3d0
    ecx = memory<u32>(game::exe::var::view);
at548C3A:
    wordA0 = edi;
    wordA4 = 0x26u;
    enter(c, entry - 0xA4, game::exe::fn::screen::open, game::exe::fn::weaponGroups::update + 0x752);  // FrontEndManager_PushInterfaceRequest
    goto at5491DB;
at548C47:
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x9Bu;
    enter(c, entry - 0xA0, game::exe::fn::camera::BSP_InputRepeat_ActionFired, game::exe::fn::weaponGroups::update + 0x767);  // InputRepeat_ActionFired
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(game::exe::var::theGame);
    if (zero) goto at548C9B;
    wordA0 = 0x9Bu;
    enter(c, entry - 0xA0, game::exe::fn::camera::BSP_InputManager_GetActionHoldTime, game::exe::fn::weaponGroups::update + 0x77B);  // InputManager_GetActionHoldTime
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word8C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at548C8B;
    setLow(eax, 1);
    wordA0 = ebp;
    ecx = esi;
    wordA4 = eax;
    enter(c, entry - 0xA4, game::exe::fn::weaponGroups::stepGroup, game::exe::fn::weaponGroups::update + 0x796);  // HudWeaponGroupScreen_StepGroup
    goto at548839;
at548C8B:
    setLow(eax, 0);
    wordA0 = ebp;
    ecx = esi;
    wordA4 = eax;
    enter(c, entry - 0xA4, game::exe::fn::weaponGroups::stepGroup, game::exe::fn::weaponGroups::update + 0x7A6);  // HudWeaponGroupScreen_StepGroup
    goto at548839;
at548C9B:
    wordA0 = 0x99u;
    enter(c, entry - 0xA0, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::weaponGroups::update + 0x7B5);  // InputManager_IsActionHeld
    if (u8(eax) == 0) goto at548839;
    if (memory<u32>(esi + 0x44) != ebx) goto at548839;
    enter(c, entry - 0x9C, game::exe::fn::settings::get, game::exe::fn::weaponGroups::update + 0x7CB);  // GameSettings_GetSingleton
    fpu.push(memory<float>(eax + 0x460));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x104));
    fpu.push(memory<float>(game::exe::var::gameTime));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at548839;
    ebx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ebx + 0xBC);
    if (memory<u8>(ecx + 5) != 0) goto at548839;
    edx = memory<u32>(ebx + 0xC0);
    if (memory<u8>(edx + 5) != 0) goto at548839;
    eax = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + 0x19CC);
    ecx = memory<u32>(eax + 0x21C);
    eax = memory<u32>(eax + 0x224);
    ebp = 0;
    if (s32(ecx) <= 0) goto at548839;
    edi = edi;
at548D20:
    edi = memory<u32>(eax + 8);
    if (memory<u8>(edi + 0x5E) != 0) goto at548D44;
    if (memory<u8>(edi + 0x468) != 0) goto at548D44;
    edx = memory<u32>(edi + 0x3BC);
    if (edx == 0) goto at548D44;
    if (edx == memory<u32>(game::exe::var::playerObject)) goto at548D52;
at548D44:
    eax = memory<u32>(eax);
    ebp += 1;
    if (s32(ebp) < s32(ecx)) goto at548D20;
    goto at548839;
at548D52:
    ecx = memory<u32>(ebx + 0x4C);
    if (memory<u32>(ecx + 0x40) == 0) goto at548D92;
    edx = ecx;
    eax = memory<u32>(edx + 0x40);
    fpu.push(memory<float>(eax + 0x388));
    ecx = memory<u32>(ebx + 0x8C);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x384));
    part<float>(wordA4, 0) = float(fpu.pop());
    enter(c, entry - 0xA4, game::exe::fn::hud::BSP_HudScreen_QueueSelection_0067b3d0, game::exe::fn::weaponGroups::update + 0x891);  // HudScreen_QueueSelection_0067b3d0
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x4C);
    { const u32 left = memory<u32>(ecx + 0x30), right = 1, result = u32(left - right); zero = result == 0; }
    goto at548E27;
at548D92:
    ecx = memory<u32>(game::exe::var::playerObject);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    wordA0 = 8;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0x8B1);
    if (u8(eax) == 0) goto at548E30;
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x84);
    eax = memory<u32>(ecx + 0x2C);
    if (eax == 0) goto at548E30;
    fpu.push(memory<float>(eax + 0x384));
    memory<float>(esi + 0x110) = float(fpu.pop());
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0x84);
    ecx = memory<u32>(eax + 0x2C);
    { const u32 bits = memory<u32>(ecx + 0x388); x0 = {}; x0.u[0] = bits; }
    word8C = x0.u[0];
    fpu.push(part<float>(word8C, 0));
    memory<u32>(esi + 0x10C) = x0.u[0];
    edx = memory<u32>(game::exe::var::view);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x110));
    ecx = memory<u32>(edx + 0x8C);
    part<float>(wordA4, 0) = float(fpu.pop());
    enter(c, entry - 0xA4, game::exe::fn::hud::BSP_HudScreen_QueueSelection_0067b3d0, game::exe::fn::weaponGroups::update + 0x921);  // HudScreen_QueueSelection_0067b3d0
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x84);
    { const u32 left = memory<u32>(ecx + 0x74), right = 1, result = u32(left - right); zero = result == 0; }
    memory<u8>(esi + 0x109) = u8(1);
at548E27:
    setLow(edx, (zero) ? 1 : 0);
    memory<u8>(esi + 0x108) = u8(u8(edx));
at548E30:
    ecx = memory<u32>(game::exe::var::view);
    wordA0 = edi;
    wordA4 = 0x26u;
    enter(c, entry - 0xA4, game::exe::fn::screen::open, game::exe::fn::weaponGroups::update + 0x94E);  // FrontEndManager_PushInterfaceRequest
    memory<u8>(edi + 0x468) = u8(1);
    goto at5491DB;
at548E4A:
    { const u32 left = memory<u32>(esi + 0x54), right = 0, result = u32(left - right); zero = result == 0; }
    part<u8>(word88, 2) = u8(1);
    if (zero) goto at5488A3;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    ebx = 0;
    ebp = 0;
    { const u32 left = memory<u32>(esi + 0x24), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word7C = ebx;
    word8C = x0.u[0];
    if (less || zero) goto at548F32;
    goto at548E80;
at548E80:
    ecx = memory<u32>(esi + 0x20);
    edi = memory<u32>(ebx + ecx + 0x14);
    if (edi == 0) goto at548F1F;
    wordA0 = 2;
    ecx = edi;
    enter(c, entry - 0xA0, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::weaponGroups::update + 0x9A8);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) != 0) goto at548EA9;
    wordA0 = 3;
    ecx = edi;
    enter(c, entry - 0xA0, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::weaponGroups::update + 0x9B5);  // UnitInstance_IsLocalPlayerRole
    if (u8(eax) == 0) goto at548F1F;
at548EA9:
    ecx = memory<u32>(esi + 0x54);
    enter(c, entry - 0x9C, game::exe::fn::entity::worldPosition, game::exe::fn::weaponGroups::update + 0x9C1);  // EntityPose_GetWorldPositionRefreshed
    wordA0 = eax;
    edx = entry - 0x6C;
    wordA4 = edx;
    ecx = edi;
    enter(c, entry - 0xA4, game::exe::fn::entity::worldPosition, game::exe::fn::weaponGroups::update + 0x9CE);  // EntityPose_GetWorldPositionRefreshed
    ecx = eax;
    enter(c, entry - 0xA4, game::exe::fn::other::BSP_Vector3f_SubtractTo, game::exe::fn::weaponGroups::update + 0x9D5);  // Vector3f_SubtractTo
    ecx = eax;
    enter(c, entry - 0x9C, game::exe::fn::other::BSP_Vector3f_LengthSquared_00427e30, game::exe::fn::weaponGroups::update + 0x9DC);  // Vector3f_LengthSquared_00427e30
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x49C));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word80, 0));
    fpu.push(part<float>(word74, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at548F1D;
    if (word7C == 0) goto at548F09;
    fpu.push(part<float>(word8C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at548F1F;
    { const u32 bits = word80; x0 = {}; x0.u[0] = bits; }
    word7C = edi;
    word8C = x0.u[0];
    goto at548F1F;
at548F09:
    { const u32 bits = word80; x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    word7C = edi;
    word8C = x0.u[0];
    goto at548F1F;
at548F1D:
     fpu.drop();
at548F1F:
    ebp += 1;
    ebx += 0x18u;
    if (s32(ebp) < s32(memory<u32>(esi + 0x24))) goto at548E80;
    ebx = word7C;
at548F32:
    ecx = memory<u32>(esi + 0x54);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x10C);
    edi = word84;
    enter(c, entry - 0x9C, edx, game::exe::fn::weaponGroups::update + 0xA53);
    setLow(eax, (u8(eax) == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at548F6E;
    eax = memory<u32>(esi + 0x20);
    ecx = memory<u32>(eax + 0x14);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    wordA0 = 0xFu;
    enter(c, entry - 0xA0, eax, game::exe::fn::weaponGroups::update + 0xA6B);
    if (u8(eax) == 0) goto at548F6E;
    eax = memory<u32>(esi + 0x20);
    eax = memory<u32>(eax + 0x14);
    wordA0 = 2;
    ecx = eax;
    enter(c, entry - 0xA0, game::exe::fn::unit::isLocalPlayersRole, game::exe::fn::weaponGroups::update + 0xA7E);  // UnitInstance_IsLocalPlayerRole
at548F6E:
    if (ebx == 0) goto at54900D;
    ecx = memory<u32>(ebx + 0x54);
    edx = memory<u32>(esi + 0x54);
    enter(c, entry - 0x9C, game::exe::fn::side::relation, game::exe::fn::weaponGroups::update + 0xA91);  // Recon_RelationIfIdentified
    if (eax != 1) goto at548FB3;
    ecx = edi + edi * 4;
    { const u32 left = memory<u32>(esi + ecx * 4 + 0x6C), right = 0, result = u32(left - right); zero = result == 0; }
    eax = esi + ecx * 4 + 0x6C;
    if (zero) goto at5488FE;
    ecx = memory<u32>(eax);
    eax = memory<u8>(esi + 0xD4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    wordA0 = eax;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0xAB9);
    part<u8>(word88, 3) = u8(1);
    goto at5488FE;
at548FB3:
    ecx = memory<u32>(esi + 0x54);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    wordA0 = 0x36u;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0xACF);
    if (u8(eax) != 0) goto at5488FE;
    eax = edi + edi * 4;
    { const u32 left = memory<u32>(esi + eax * 4 + 0x60), right = 0, result = u32(left - right); zero = result == 0; }
    edi = esi + eax * 4 + 0x60;
    if (zero) goto at5488FE;
    ecx = memory<u32>(ebx + 0x54);
    edx = memory<u32>(esi + 0x54);
    enter(c, entry - 0x9C, game::exe::fn::side::relation, game::exe::fn::weaponGroups::update + 0xAF4);  // Recon_RelationIfIdentified
    if (eax == 2) goto at5488FE;
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx + 0x14);
    if (memory<u32>(esi + 0x54) == eax) goto at5488FE;
    eax = memory<u8>(esi + 0xD4);
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    wordA0 = eax;
    goto at5488F9;
at54900D:
    memory<u32>(esi + 0x54) = 0;
    goto at5488FE;
at549019:
    eax = 0;
at54901B:
    memory<u8>(esi + 0x100) = u8(memory<u8>(esi + 0x100) & u8(eax));
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x99u;
    enter(c, entry - 0xA0, game::exe::fn::camera::BSP_InputManager_IsActionHeld, game::exe::fn::weaponGroups::update + 0xB41);  // InputManager_IsActionHeld
    if (u8(eax) != 0) goto at54904A;
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x4C);
    enter(c, entry - 0x9C, game::exe::fn::weapons::BSP_HudWeaponGroupState_IsEngaged, game::exe::fn::weaponGroups::update + 0xB52);  // HudWeaponGroupState_IsEngaged
    if (u8(eax) == 0) goto at54904A;
    eax = 0;
    goto at54904F;
at54904A:
    eax = 1;
at54904F:
    { const u8 result = u8(memory<u8>(esi + 0x100) & u8(eax)); memory<u8>(esi + 0x100) = u8(result); zero = result == 0; }
    if (zero) goto at549121;
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(ecx + 0x14);
    edi = memory<u32>(eax + 0x48);
    if (edi == 0) goto at54909D;
    ebx = 9;
    ecx = ecx;
at549070:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    wordA0 = 0x24u;
    ecx = edi;
    enter(c, entry - 0xA0, eax, game::exe::fn::weaponGroups::update + 0xB8B);
    if (u8(eax) == 0) goto at54908D;
    ecx = memory<u32>(edi + 0x3F4);
    if (memory<u32>(ecx + 0x80) == ebx) goto at549096;
at54908D:
    edi = memory<u32>(edi + 0x44);
    if (edi != 0) goto at549070;
    goto at54909D;
at549096:
    memory<u8>(esi + 0x100) = u8(0);
at54909D:
    if (memory<u8>(esi + 0x100) == 0) goto at549121;
    edx = memory<u32>(esi + 0x20);
    ecx = memory<u32>(edx + 0x14);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    wordA0 = 0xEu;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0xBC5);
    if (u8(eax) == 0) goto at5490FD;
    eax = memory<u32>(esi + 0x20);
    eax = memory<u32>(eax + 0x14);
    ecx = entry - 0x54;
    wordA0 = ecx;
    ecx = eax + 0x74;
    enter(c, entry - 0xA0, game::exe::fn::models::BSP_Matrix_ExtractNodeAnimatorAngles, game::exe::fn::weaponGroups::update + 0xBDC);  // Matrix_ExtractNodeAnimatorAngles
    fpu.push(memory<float>(eax));
    edx = memory<u32>(game::exe::var::view);
    fpu[0] = -fpu[0];
    part<float>(word78, 0) = float(fpu.pop());
    wordA0 = ecx;
    fpu.push(part<float>(word78, 0));
    ecx = memory<u32>(edx + 0x80);
    part<float>(wordA0, 0) = float(fpu.pop());
    enter(c, entry - 0xA0, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_OrbitCamera, game::exe::fn::weaponGroups::update + 0xBFD);  // HudWeaponGroupScreen_OrbitCamera
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x4C);
    enter(c, entry - 0x9C, game::exe::fn::binoculars::reset, game::exe::fn::weaponGroups::update + 0xC0B);  // HudBinoculars_Reset
    goto at549121;
at5490FD:
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x7C);
    enter(c, entry - 0x9C, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_ResetOrbitCamera, game::exe::fn::weaponGroups::update + 0xC1A);  // HudWeaponGroupScreen_ResetOrbitCamera
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x4C);
    enter(c, entry - 0x9C, game::exe::fn::binoculars::reset, game::exe::fn::weaponGroups::update + 0xC28);  // HudBinoculars_Reset
    goto at549121;
at54911A:
    memory<u8>(esi + 0x100) = u8(0);
at549121:
    word4 = 0xFFFFFFFFu;
    word48 = game::exe::vtable::Message;
at549134:
    if (memory<u32>(esi + 0x44) == 0) goto at5491C2;
    ecx = memory<u32>(game::exe::var::theGame);
    wordA0 = 0x99u;
    enter(c, entry - 0xA0, game::exe::fn::weapons::fn_547250, game::exe::fn::weaponGroups::update + 0xC5E);
    if (u8(eax) != 0) goto at5491C2;
    { const u8 left = part<u8>(word88, 3), right = u8(eax), result = u8(left - right); zero = result == 0; }
    edi = word84;
    if (!zero) goto at54917D;
    edx = edi + edi * 4;
    { const u32 left = memory<u32>(esi + edx * 4 + 0x5C), right = 0, result = u32(left - right); zero = result == 0; }
    eax = esi + edx * 4 + 0x5C;
    if (zero) goto at54917D;
    ecx = memory<u8>(esi + 0xD4);
    eax = memory<u32>(eax);
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x34);
    wordA0 = ecx;
    ecx = eax;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0xC8D);
at54917D:
    eax = memory<u32>(game::exe::var::missionEvents);
    ecx = memory<u32>(eax + 0x178);
    if (ecx != 1) goto at54919A;
    edx = edi + edi * 4 + 0x19;
    { const u32 left = memory<u32>(esi + edx * 4), right = 0, result = u32(left - right); zero = result == 0; }
    eax = esi + edx * 4;
    if (!zero) goto at5491AD;
at54919A:
    if (ecx != 2) goto at5491D5;
    eax = edi + edi * 4;
    { const u32 left = memory<u32>(esi + eax * 4 + 0x68), right = 0, result = u32(left - right); zero = result == 0; }
    eax = esi + eax * 4 + 0x68;
    if (zero) goto at5491D5;
at5491AD:
    ecx = memory<u8>(esi + 0xD4);
    eax = memory<u32>(eax);
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x34);
    wordA0 = ecx;
    ecx = eax;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0xCD0);
    goto at5491D5;
at5491C2:
    ecx = memory<u32>(esi + 0xC0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    wordA0 = 1;
    enter(c, entry - 0xA0, edx, game::exe::fn::weaponGroups::update + 0xCE1);
    edi = word84;
at5491D5:
    memory<u32>(esi + 0xD0) = edi;
at5491DB:
    ecx = wordC;
    edi = word9C;
    esi = word98;
    ebp = word94;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word90;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weaponGroups::update), "lanec_weapons", "HudWeaponGroupScreen_Update", enter_5484F0},
};
extern "C" const x32::Fn stock_005484F0 = enter_5484F0;   // for the extension that owns the address (own/shared/stock.h)
const bool installed = install(rows);
}  // namespace
}
