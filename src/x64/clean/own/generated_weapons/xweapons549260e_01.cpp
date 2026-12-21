// xweapons549260e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/lever_rates.h"
#include "own/auto/checked_iterators.h"
#include "xweapons549260e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons549260e {
namespace {
// 549260
// to be polished: plain form, because: repe cmpsb
void enter_549260(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::bind;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word28 = ebx;
    word2C = ebp;
    ebp = ecx;
    ecx = memory<u32>(ebp + 0x40);
    word30 = esi;
    esi = ebp + 0x2C;
    word34 = edi;
    edi = arg2;
    if (ecx == edi) goto at5492A7;
    if (ecx == 0) goto at549297;
    edx = esi;
    enter(c, entry - 0x34, game::exe::fn::entity::watchEnds, game::exe::fn::weaponGroups::bind + 0x37);  // Observer_UnregisterPair
at549297:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esi + 0x14) = edi;
    if (zero) goto at5492A7;
    edx = esi;
    ecx = edi;
    enter(c, entry - 0x34, game::exe::fn::entity::watch, game::exe::fn::weaponGroups::bind + 0x47);  // Observer_RegisterPair
at5492A7:
    esi = arg1;
    ebx = 0;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 0x54) = ebx;
    if (!zero) goto at5492D2;
    word38 = ebx;
    ecx = ebp + 0x20;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupArray_Resize, game::exe::fn::weaponGroups::bind + 0x5D);  // HudWeaponGroupArray_Resize
    edi = word34;
    esi = word30;
    ebp = word2C;
    ebx = word28;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
at5492D2:
    eax = memory<u32>(ebp + 0x24);
    if (eax == ebx) goto at5492E5;
    eax = memory<u32>(ebp + 0x20);
    { const u32 left = esi, right = memory<u32>(eax + 0x14), result = u32(left - right); zero = result == 0; }
    part<u8>(arg2, 0) = u8(u8(ebx));
    if (zero) goto at5492EA;
at5492E5:
    part<u8>(arg2, 0) = u8(1);
at5492EA:
    edi = ebp + 0x20;
    word38 = ebx;
    ecx = edi;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupArray_Resize, game::exe::fn::weaponGroups::bind + 0x95);  // HudWeaponGroupArray_Resize
    word38 = esi;
    ecx = entry - 0x24;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupEntry_Construct, game::exe::fn::weaponGroups::bind + 0x9F);  // HudWeaponGroupEntry_Construct
    word24 = game::exe::vtable::WeaponGroupUnitWatcher;
    ecx = entry - 0x24;
    word38 = ecx;
    ecx = edi;
    word4 = ebx;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupArray_Append, game::exe::fn::weaponGroups::bind + 0xB7);  // HudWeaponGroupArray_Append
    ecx = entry - 0x24;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x34, game::exe::fn::weapons::BSP_HudWeaponGroupEntryB_Destruct, game::exe::fn::weaponGroups::bind + 0xC8);  // HudWeaponGroupEntryB_Destruct
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word38 = 0x1Cu;
    ecx = esi;
    enter(c, entry - 0x38, eax, game::exe::fn::weaponGroups::bind + 0xD3);
    if (u8(eax) == 0) goto at549368;
    if (s32(memory<u32>(esi + 0x77C)) <= s32(ebx)) goto at549368;
    edi = 0;
at549341:
    ecx = memory<u32>(esi + 0x778);
    { const u32 left = memory<u32>(edi + ecx + 0x14), right = 0, result = u32(left - right); zero = result == 0; }
    eax = edi + ecx;
    if (zero) goto at54935A;
    word38 = eax;
    ecx = ebp + 0x20;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupArray_Append, game::exe::fn::weaponGroups::bind + 0xFA);  // HudWeaponGroupArray_Append
at54935A:
    ebx += 1;
    edi += 0x64u;
    if (s32(ebx) < s32(memory<u32>(esi + 0x77C))) goto at549341;
at549368:
    if (part<u8>(arg2, 0) == 0) goto at5493B9;
    word38 = 1;
    word3C = 1;
    ecx = ebp;
    memory<u32>(ebp + 0x44) = 0;
    enter(c, entry - 0x3C, game::exe::fn::weaponGroups::stepGroup, game::exe::fn::weaponGroups::bind + 0x121);  // HudWeaponGroupScreen_StepGroup
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word38 = 6;
    ecx = esi;
    enter(c, entry - 0x38, eax, game::exe::fn::weaponGroups::bind + 0x12C);
    if (u8(eax) == 0) goto at5493DC;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word38 = 8;
    ecx = esi;
    enter(c, entry - 0x38, eax, game::exe::fn::weaponGroups::bind + 0x13B);
    if (u8(eax) != 0) goto at5493DC;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word38 = 0xEu;
    ecx = esi;
    enter(c, entry - 0x38, eax, game::exe::fn::weaponGroups::bind + 0x14A);
    if (u8(eax) != 0) goto at5493DC;
    word38 = 3;
    ecx = ebp;
    enter(c, entry - 0x38, game::exe::fn::weaponGroups::selectGroup, game::exe::fn::weaponGroups::bind + 0x157);  // HudWeaponGroupScreen_SelectGroup
    goto at5493DC;
at5493B9:
    ecx = memory<u32>(ebp + 0x44);
    word38 = ecx;
    ecx = ebp;
    enter(c, entry - 0x38, game::exe::fn::weaponGroups::anyUnitHasGroup, game::exe::fn::weaponGroups::bind + 0x164);  // HudWeaponGroupScreen_AnyUnitHasGroup
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebp;
    if (!zero) goto at5493D5;
    word38 = 0;
    word3C = 1;
    enter(c, entry - 0x3C, game::exe::fn::weaponGroups::stepGroup, game::exe::fn::weaponGroups::bind + 0x173);  // HudWeaponGroupScreen_StepGroup
    goto at5493DC;
at5493D5:
    word38 = 1;
    enter(c, entry - 0x38, game::exe::fn::weaponGroups::setAllGroupRoles, game::exe::fn::weaponGroups::bind + 0x17C);  // HudWeaponGroupScreen_SetAllGroupRoles
at5493DC:
    ecx = ebp;
    enter(c, entry - 0x34, game::exe::fn::weaponGroups::showAaHint, game::exe::fn::weaponGroups::bind + 0x183);  // HudWeaponGroupScreen_TriggerAAHint
    memory<u8>(ebp + 0xD6) = u8(0);
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == 0) goto at549414;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    enter(c, entry - 0x34, eax, game::exe::fn::weaponGroups::bind + 0x19B);
    edi = game::exe::var::text::LST_Rocket;  // "LST - Rocket"
    esi = eax;
    ecx = 0xDu;
    edx = 0;
    { u8 left = 0, right = 0; while (ecx) { --ecx; left = memory<u8>(esi); right = memory<u8>(edi); esi += 1; edi += 1; if (left != right) break; } zero = left == right; }
    if (!zero) goto at549414;
    memory<u8>(ebp + 0xD6) = u8(1);
at549414:
    ecx = wordC;
    edi = word34;
    esi = word30;
    ebp = word2C;
    ebx = word28;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// 6082D0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_6082D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_PlaneHudScreen_UpdateBombFire;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word44 = ebx;
    word48 = ebp;
    word4C = esi;
    word50 = edi;
    esi = ecx;
    ecx = memory<u32>(esi + 0xB8);
    word54 = 0;
    enter(c, entry - 0x54, game::exe::fn::planes::canDrop, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x2B);  // Unit_CanDropOrdnance
    if (u8(eax) == 0) goto at608316;
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    word54 = 0x17u;
    enter(c, entry - 0x54, edx, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x3E);
    if (u8(eax) != 0) goto at608316;
    setLow(eax, 1);
    goto at608318;
at608316:
    setLow(eax, 0);
at608318:
    if (memory<u8>(esi + 0xBD) != 0) goto at608325;
    if (u8(eax) == 0) goto at60836F;
at608325:
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx + 0x72C);
    edx = memory<u32>(eax + 0x38);
    ecx += 0x72Cu;
    enter(c, entry - 0x50, edx, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x6C);
    if (u8(eax) == 0) goto at60836F;
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    word54 = 0x10u;
    enter(c, entry - 0x54, edx, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x7F);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0xB8);
    word54 = 0;
    if (zero) goto at608362;
    enter(c, entry - 0x54, game::exe::fn::weapons::BSP_Plane_LevelBombAttitudeGate, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x90);  // Plane_LevelBombAttitudeGate
    goto at608367;
at608362:
    enter(c, entry - 0x54, game::exe::fn::planes::mayDive, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x97);  // Plane_DiveDropAttitudeGate
at608367:
    if (u8(eax) == 0) goto at60836F;
    setLow(ebx, 1);
    goto at608371;
at60836F:
    setLow(ebx, 0);
at608371:
    ecx = memory<u32>(esi + 0xB8);
    word54 = 0;
    enter(c, entry - 0x54, game::exe::fn::armedPlane::carriesMen, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0xAE);  // WeaponController_HasParatrooperOrdnance
    if (u8(eax) == 0) goto at608391;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x50, game::exe::fn::planes::BSP_Plane_InParatrooperDropAltitude, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0xBD);  // Plane_InParatrooperDropAltitude
    if (u8(eax) == 0) goto at6083B9;
at608391:
    if (u8(ebx) == 0) goto at6083B9;
    enter(c, entry - 0x50, game::exe::fn::input::get, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0xCA);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x1F50u;
    if (memory<u8>(eax + 0x28) == 0) goto at6083B9;
    { const u32 bits = memory<u32>(eax + 0x24); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (!(x1.f[0] > x0.f[0])) goto at6083B9;
    setLow(eax, 1);
    goto at6083BE;
at6083B9:
    x0 = {};
    setLow(eax, 0);
at6083BE:
    if (u8(eax) == memory<u8>(esi + 0xBD)) goto at6083DE;
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esi + 0xBC) = u8(1);
    memory<u8>(esi + 0xBD) = u8(u8(eax));
    if (zero) goto at6083DE;
    memory<u8>(esi + 0x9C) = u8(0);
at6083DE:
    if (memory<u8>(esi + 0xBD) == 0) goto at608698;
    if (memory<u32>(esi + 0x94) != 0) goto at608424;
    if (memory<u32>(esi + 0xFC) != 1) goto at608424;
    eax = memory<u32>(esi + 0xB8);
    if (memory<u32>(eax + 0x970) == 0x12u) goto at608424;
    ecx = esi;
    memory<u32>(esi + 0xFC) = 0;
    enter(c, entry - 0x50, game::exe::fn::planes::BSP_PlaneHudScreen_ApplyViewMode, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x14D);  // PlaneHudScreen_ApplyViewMode
    memory<u8>(esi + 0x104) = u8(1);
at608424:
    if (memory<u8>(esi + 0x9C) != 0) goto at6086EB;
    if (memory<u32>(esi + 0x94) == 0) goto at6086EB;
    ecx = memory<u32>(esi + 0xB8);
    word54 = 0;
    enter(c, entry - 0x54, game::exe::fn::armedPlane::carriesBombs, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x17B);  // WeaponController_HasGeneralBombOrdnance
    if (u8(eax) != 0) goto at608666;
    ecx = memory<u32>(esi + 0xB8);
    word54 = 0;
    enter(c, entry - 0x54, game::exe::fn::armedPlane::carriesDepthCharge, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x190);  // WeaponController_HasDepthChargeOrdnance
    if (u8(eax) != 0) goto at608666;
    ecx = memory<u32>(esi + 0xB8);
    word54 = 0;
    enter(c, entry - 0x54, game::exe::fn::armedPlane::carriesMen, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x1A5);  // WeaponController_HasParatrooperOrdnance
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0xB8);
    if (zero) goto at608517;
    edi = entry - 0x40;
    ebp = entry - 0x3C;
    enter(c, entry - 0x50, game::exe::fn::entity::inverseOf, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x1C0);  // EntityPose_GetDerivedAffineInverse
    ebx = (entry - 0x5C);
    word3C = (entry - 0x5C);
    word60 = eax;
    ecx = entry - 0x38;
    word64 = ecx;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x64, game::exe::fn::planes::BSP_Plane_OrdnanceReleasePointWorld, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x1DA);  // Plane_OrdnanceReleasePointWorld
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x1E3);  // Vector3f_TransformAffinePointViaScratch
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B698); x0 = {}; x0.u[0] = bits; }
    eax = (entry - 0x68);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B69C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B6A0); x0 = {}; x0.u[0] = bits; }
    edx = edi;
    ecx = ebp;
    word3C = (entry - 0x68);
    memory<u32>(eax + 8) = x0.u[0];
    enter(c, entry - 0x68, game::exe::fn::other::BSP_Math_DirectionAngleDeltas, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x21B);  // Math_DirectionAngleDeltas
    eax = memory<u32>(esi + 0x94);
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x3F0) = u8(1);
    eax = memory<u32>(esi + 0x94);
    memory<u32>(eax + 0x3E8) = x0.u[0];
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    goto at6086E3;
at608517:
    word54 = 0;
    enter(c, entry - 0x54, game::exe::fn::armedPlane::carriesRocket, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x24E);  // WeaponController_HasRocketKind33
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0xB8);
    if (zero) goto at6085C0;
    edi = entry - 0x3C;
    ebp = entry - 0x40;
    enter(c, entry - 0x50, game::exe::fn::entity::inverseOf, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x269);  // EntityPose_GetDerivedAffineInverse
    ecx = memory<u32>(esi + 0xB8);
    ebx = (entry - 0x5C);
    word3C = (entry - 0x5C);
    word60 = eax;
    edx = entry - 0x38;
    word64 = edx;
    enter(c, entry - 0x64, game::exe::fn::weapons::BSP_Plane_PredictRocketImpactPoint, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x283);  // Plane_PredictRocketImpactPoint
at608553:
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x28C);  // Vector3f_TransformAffinePointViaScratch
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B698); x0 = {}; x0.u[0] = bits; }
    eax = (entry - 0x68);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B69C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B6A0); x0 = {}; x0.u[0] = bits; }
    edx = edi;
    ecx = ebp;
    word3C = (entry - 0x68);
    memory<u32>(eax + 8) = x0.u[0];
    enter(c, entry - 0x68, game::exe::fn::other::BSP_Math_DirectionAngleDeltas, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x2C4);  // Math_DirectionAngleDeltas
    eax = memory<u32>(esi + 0x94);
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x3F0) = u8(1);
    eax = memory<u32>(esi + 0x94);
    memory<u32>(eax + 0x3E8) = x0.u[0];
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    goto at6086E3;
at6085C0:
    word54 = 0;
    enter(c, entry - 0x54, game::exe::fn::armedPlane::carriesTorpedo, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x2F7);  // WeaponController_HasTorpedoOrdnance
    if (u8(eax) == 0) goto at6086EB;
    ecx = memory<u32>(esi + 0xB8);
    edi = entry - 0x3C;
    ebp = entry - 0x40;
    enter(c, entry - 0x50, game::exe::fn::entity::inverseOf, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x312);  // EntityPose_GetDerivedAffineInverse
    ecx = memory<u32>(esi + 0xB8);
    ebx = (entry - 0x5C);
    word3C = (entry - 0x5C);
    word60 = eax;
    eax = entry - 0x38;
    word64 = eax;
    enter(c, entry - 0x64, game::exe::fn::weapons::BSP_Plane_PredictRocketImpactPoint, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x32C);  // Plane_PredictRocketImpactPoint
    edx = eax;
    ecx = ebx;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x335);  // Vector3f_TransformAffinePointViaScratch
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B698); x0 = {}; x0.u[0] = bits; }
    eax = (entry - 0x68);
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B69C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_E0B6A0); x0 = {}; x0.u[0] = bits; }
    edx = edi;
    ecx = ebp;
    word3C = (entry - 0x68);
    memory<u32>(eax + 8) = x0.u[0];
    enter(c, entry - 0x68, game::exe::fn::other::BSP_Math_DirectionAngleDeltas, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x36D);  // Math_DirectionAngleDeltas
    eax = memory<u32>(esi + 0x94);
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x3F0) = u8(1);
    eax = memory<u32>(esi + 0x94);
    memory<u32>(eax + 0x3E8) = x0.u[0];
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    goto at6086E3;
at608666:
    ecx = memory<u32>(esi + 0xB8);
    edi = entry - 0x3C;
    ebp = entry - 0x40;
    enter(c, entry - 0x50, game::exe::fn::entity::inverseOf, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x3A9);  // EntityPose_GetDerivedAffineInverse
    ebx = (entry - 0x5C);
    word3C = (entry - 0x5C);
    word60 = eax;
    ecx = entry - 0x38;
    word64 = ecx;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x64, game::exe::fn::weapons::BSP_Plane_PredictBombImpactPoint, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x3C3);  // Plane_PredictBombImpactPoint
    goto at608553;
at608698:
    if (memory<u8>(esi + 0x9C) != 0) goto at6086EB;
    eax = memory<u32>(esi + 0x94);
    if (eax == 0) goto at6086EB;
    if (memory<u8>(esi + 0x104) == 0) goto at6086CE;
    ecx = esi;
    memory<u32>(esi + 0xFC) = 1;
    enter(c, entry - 0x50, game::exe::fn::planes::BSP_PlaneHudScreen_ApplyViewMode, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x3F5);  // PlaneHudScreen_ApplyViewMode
    memory<u8>(esi + 0x104) = u8(0);
    goto at6086EB;
at6086CE:
    memory<u8>(eax + 0x3F0) = u8(0);
    eax = memory<u32>(esi + 0x94);
    memory<u32>(eax + 0x3E8) = x0.u[0];
at6086E3:
    memory<u32>(eax + 0x3E4) = x0.u[0];
at6086EB:
    enter(c, entry - 0x50, game::exe::fn::input::get, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x420);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x1FB0u;
    if (memory<u8>(eax + 0x28) == 0) goto at60870C;
    { const u32 bits = memory<u32>(eax + 0x24); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218)) goto at608713;
at60870C:
    memory<u8>(esi + 0xBC) = u8(0);
at608713:
    enter(c, entry - 0x50, game::exe::fn::input::get, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x448);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x1F80u;
    if (memory<u8>(eax + 0x28) == 0) goto at608734;
    { const u32 bits = memory<u32>(eax + 0x24); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218)) goto at60873F;
at608734:
    x0 = {};
    memory<u32>(esi + 0xCC) = x0.u[0];
at60873F:
    edi = arg1;
    memory<u8>(edi + 0x16) = u8(0);
    if (memory<u8>(esi + 0xBC) != 0) goto at60886E;
    if (memory<u8>(esi + 0xBD) == 0) goto at608841;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x50, game::exe::fn::weapons::BSP_Plane_BombReleaseAttitudeGate, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x49C);  // Plane_BombReleaseAttitudeGate
    if (u8(eax) == 0) goto at60886E;
    ecx = memory<u32>(game::exe::var::theGame);
    word54 = 0xA8u;
    enter(c, entry - 0x54, game::exe::fn::input::actionPressed, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x4B4);  // InputAction_WasPressedThisFrame
    setLow(ebx, u8(eax));
    if (u8(ebx) == 0) goto at6087BD;
    x0 = {};
    if (!(x0.f[0] >= memory<float>(esi + 0xCC))) goto at6087BD;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A238); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0xB8);
    memory<u32>(esi + 0xCC) = x0.u[0];
    enter(c, entry - 0x50, game::exe::fn::planes::firstBomb, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x4E1);  // WeaponController_FirstBombClass
    word54 = eax;
    ecx = esi + 0xD0;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_ObserverRef_Set_0042ECA0, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x4ED);  // ObserverRef_Set_0042ECA0
at6087BD:
    ecx = memory<u32>(esi + 0xB8);
    word54 = 0;
    enter(c, entry - 0x54, game::exe::fn::armedPlane::carriesMen, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x4FA);  // WeaponController_HasParatrooperOrdnance
    if (u8(eax) != 0) goto at6087FC;
    if (u8(ebx) == 0) goto at60886E;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x50, game::exe::fn::other::BSP_Unit_CanReleaseOrdnance, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x511);  // Unit_CanReleaseOrdnance
    if (u8(eax) == 0) goto at60886E;
    ecx = entry - 0x2C;
    enter(c, entry - 0x50, game::exe::fn::weapons::BSP_PlaneBombFireMessageC4_Construct, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x522);  // PlaneBombFireMessageC4_Construct
    word4 = 0;
    goto at608820;
at6087FC:
    if (u8(ebx) == 0) goto at60886E;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 0x50, game::exe::fn::planes::BSP_Plane_InParatrooperDropAltitude, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x53B);  // Plane_InParatrooperDropAltitude
    if (u8(eax) == 0) goto at60886E;
    ecx = entry - 0x2C;
    enter(c, entry - 0x50, game::exe::fn::weapons::BSP_PlaneBombFireMessageC4_Construct, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x548);  // PlaneBombFireMessageC4_Construct
    word4 = 1;
at608820:
    ecx = memory<u32>(esi + 0xB8);
    word54 = 0;
    word58 = 0;
    word5C = eax;
    enter(c, entry - 0x5C, game::exe::fn::message::sendToHost, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x560);  // Session_RouteMessage
    word4 = 0xFFFFFFFFu;
    memory<u8>(esi + 0xBC) = u8(1);
    goto at60886E;
at608841:
    enter(c, entry - 0x50, game::exe::fn::input::get, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x576);  // InputManager_GetSingleton
    eax = memory<u32>(eax + 4);
    eax += 0x1FB0u;
    if (memory<u8>(eax + 0x28) == 0) goto at608869;
    { const u32 bits = memory<u32>(eax + 0x24); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at608869;
    eax = 1;
    goto at60886B;
at608869:
    eax = 0;
at60886B:
    memory<u8>(edi + 0x16) = u8(u8(eax));
at60886E:
    edx = memory<u8>(esi + 0xBD);
    ecx = memory<u32>(esi + 0xB8);
    word54 = edx;
    enter(c, entry - 0x54, game::exe::fn::planes::BSP_Plane_PublishSlotByteDF0, game::exe::fn::weapons::BSP_PlaneHudScreen_UpdateBombFire + 0x5B1);  // Plane_PublishSlotByteDF0
    ecx = wordC;
    edi = word50;
    esi = word4C;
    ebp = word48;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word44;
    c.esp = entry + 8; return;
}

// 6502C0
void function_6502C0(Object_15* self, s32 arg1) {
    self->field_74 = arg1;
}

// 669170
void HudSupportManagerScreen_SelectWeaponValue(HudSupportManagerScreen* self) {
    checked::checkIteratorNode(at<u32>(self, 0x300), self->selectedNode.address);
    const s32 value_174 = self->selectedNode->field_8->field_174;
    auto* child_0 = self->field_40C->field_0.get();
    void* child_02 = &self->field_408;
    Object_17 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    u32 value = 0u;
    Object_18 local2{};
    u32 local3[2]{};
    Object_19 local4{};
    Object_24* child_4{};
    for (;;) {
        auto* child_40C = self->field_40C.get();
        checked::checkIteratorOwner(addressOf(child_02), addressOf(&self->field_408));
        if (child_0 == child_40C) break;
        if (value >> 24 != 0u) return;
        checked::checkIteratorNode(addressOf(child_02), addressOf(child_0));
        if (child_0->field_C == u16(value_174)) {
            checked::checkIterator(addressOf(child_0) != at<u32>(child_02, 4));
            auto* object = &child_0->field_10;
            exe::function_665340(&local4, object);
            checked::checkIterator(addressOf(child_0) != at<u32>(child_02, 4));
            auto* child_03 = object->field_4->field_0.get();
            local2.field_4.address = addressOf(child_03);
            local2.field_0.address = addressOf(object);
            for (;;) {
                checked::checkIterator(addressOf(child_0) != at<u32>(child_02, 4));
                child_4 = object->field_4.get();
                checked::checkIteratorOwner(local2.field_0.address, addressOf(object));
                if (child_03 == child_4 || value >> 24 != 0u) break;
                checked::checkIteratorNode(local2.field_0.address, addressOf(child_03));
                if (child_03->field_C.get() == self->field_2A0.get()) {
                    checked::checkIterator(addressOf(child_03) != at<u32>(local2.field_0.address, 4));
                    self->field_334 = child_03->field_10;
                    value = (value & 0xFFFFFFu) | 0x1000000u;
                }
                exe::function_654EB0(&local2);
                child_03 = local2.field_4.get();
                child_02 = local.field_0.get();
            }
            auto* child_42 = local4.field_4.get();
            exe::function_664450(&local4, local3, &local4, *child_42, &local4, child_42);
            exe::free(local4.field_4);
            local4.field_4.address = 0;
            local4.field_8 = 0;
        }
        exe::function_6582D0(&local);
        child_02 = local.field_0.get();
        child_0 = local.field_4.get();
    }
    if (value >> 24 == 0u) self->field_334 = self->field_2A0->field_134;
}

// 67B4D0
void HudBombView_EnsureCamera(HudBombView* self, Observer* observer, s32 arg2) {
    if (!self->bsp_4C && !self->bsp_50) {
        Object_28 local{};
        BSP* bsp_4C{};
        if (observer && !callVirtual<bool>(observer, 23, {43})) {
            auto* new_ = exe::operator_new(1016);
            std::memset(new_, 0, 1016u);
            BSP* construct{};
            if (!new_) {
                construct = nullptr;
            }
            else {
                construct = exe::BombViewCamera_Construct(new_);
            }
            self->bsp_4C.address = addressOf(construct);
            local.field_0 = 1.0f;
            local.field_4 = 0.0f;
            local.field_8 = 0.0f;
            local.field_C = 0.0f;
            local.field_10 = 0.0f;
            local.field_14 = 1.0f;
            local.field_18 = 0.0f;
            local.field_1C = 0.0f;
            local.field_20 = 0.0f;
            local.field_24 = 0.0f;
            local.field_28 = 1.0f;
            local.field_2C = 0.0f;
            local.field_30 = 0.0f;
            local.field_34 = 0.0f;
            local.field_38 = 0.0f;
            local.field_3C = 1.0f;
            exe::EntityPlaceAndCommit(construct, 0, g_E188A8->world, &local);
            bsp_4C = self->bsp_4C.get();
        }
        else {
            auto* new_2 = as<TorpedoViewCamera>(exe::operator_new(972));
            std::memset(new_2, 0, 972u);
            BSP* construct2{};
            if (!new_2) {
                construct2 = nullptr;
            }
            else {
                construct2 = exe::TorpedoViewCamera_Construct(new_2);
            }
            self->bsp_50.address = addressOf(construct2);
            local.field_0 = 1.0f;
            local.field_4 = 0.0f;
            local.field_8 = 0.0f;
            local.field_C = 0.0f;
            local.field_10 = 0.0f;
            local.field_14 = 1.0f;
            local.field_18 = 0.0f;
            local.field_1C = 0.0f;
            local.field_20 = 0.0f;
            local.field_24 = 0.0f;
            local.field_28 = 1.0f;
            local.field_2C = 0.0f;
            local.field_30 = 0.0f;
            local.field_34 = 0.0f;
            local.field_38 = 0.0f;
            local.field_3C = 1.0f;
            exe::EntityPlaceAndCommit(construct2, 0, g_E188A8->world, &local);
            bsp_4C = self->bsp_50.get();
        }
        exe::Observer_RegisterPair(bsp_4C, &self->field_8);
    }
    auto* bsp_4C2 = self->bsp_4C.get();
    if (bsp_4C2) {
        exe::BombViewCamera_SetTarget(bsp_4C2, observer, arg2);
        const s32 setCameraMover = exe::Game_SetCameraMover(g_E188A8, self->bsp_4C);
        auto* bsp_4C3 = self->bsp_4C.get();
        if (bsp_4C3->field_C8 == 0) exe::EntityPose_RefreshWorld(bsp_4C3, setCameraMover);
        self->field_28 = bsp_4C3->field_FC;
        self->field_2C = bsp_4C3->field_100;
        self->field_30 = bsp_4C3->field_104;
    }
    auto* bsp_50 = self->bsp_50.get();
    if (bsp_50) {
        exe::TorpedoViewCamera_SetTarget(bsp_50, observer);
        const s32 setCameraMover2 = exe::Game_SetCameraMover(g_E188A8, self->bsp_50);
        auto* bsp_502 = self->bsp_50.get();
        if (bsp_502->field_C8 == 0) exe::EntityPose_RefreshWorld(bsp_502, setCameraMover2);
        self->field_28 = bsp_502->field_FC;
        self->field_2C = bsp_502->field_100;
        self->field_30 = bsp_502->field_104;
    }
    exe::Observer_RegisterPair(observer, &self->field_8);
}

// 67C1A0
// to polish: block left with break
void HudTorpedoBoatView_BindUnitCamera(HudTorpedoBoatView* self, UnitInstance* unitInstance) {
    exe::HudWeaponGroupScreen_Release(g_E198C4->hudWeaponGroupScreen_50);
    auto* unitInstance_24 = self->unitInstance_24.get();
    if (unitInstance_24) exe::UnitInstance_SendRoleTransfer(unitInstance_24, 510, 0);
    auto* unitInstance_242 = self->unitInstance_24.get();
    if (unitInstance_242) {
        void* p = &self->field_8;
        if (exe::Observer_IsPairRegistered(unitInstance_242, p)) exe::Observer_UnregisterPair(self->unitInstance_24, p);
    }
    Object_28 local{};
    do {
        self->unitInstance_24.address = addressOf(unitInstance);
        if (self->bsp_2C) {
            exe::HudBinoculars_Reset(g_E198C4->hudBinoculars_4C);
            if (self->bsp_2C) break;
        }
        auto* new_ = as<ShipCaptainCamera>(exe::operator_new(1028));
        std::memset(new_, 0, 1028u);
        BSP* construct{};
        if (!new_) {
            construct = nullptr;
        }
        else {
            construct = exe::ShipCaptainCamera_Construct(new_);
        }
        self->bsp_2C.address = addressOf(construct);
        local.field_0 = 1.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 1.0f;
        local.field_18 = 0.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 1.0f;
        local.field_2C = 0.0f;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 0.0f;
        local.field_3C = 1.0f;
        exe::EntityPlaceAndCommit(construct, 0, g_E188A8->world, &local);
        auto* bsp_2C = self->bsp_2C.get();
        bsp_2C->field_3EC = -1.553343f;
        bsp_2C->field_3F0 = 1.553343f;
        exe::Observer_RegisterPair(self->bsp_2C, &self->field_8);
    } while (false);
    auto* unitInstance_243 = self->unitInstance_24.get();
    auto* bsp_2C2 = self->bsp_2C.get();
    const bool yes = bsp_2C2->unitInstance_3AC.get() != unitInstance_243;
    exe::CameraMover_SetTargetAndMode(bsp_2C2, unitInstance_243, 0);
    if (yes) {
        auto* bsp_2C3 = self->bsp_2C.get();
        const float x = self->unitInstance_24->field_538->field_A0 * 0.75f;
        if (bsp_2C3->field_3E8 == 0) {
            bsp_2C3->field_384 = 0.0f;
            bsp_2C3->field_388 = 0.0f;
            bsp_2C3->field_38C = x;
            bsp_2C3->field_398 = x;
            bsp_2C3->field_394 = x;
            bsp_2C3->field_390 = x;
        }
        self->bsp_2C->field_A8 = self->unitInstance_24->field_A8 + 5.0f;
    }
    exe::Game_SetCameraMover(g_E188A8, self->bsp_2C);
    exe::HudBinoculars_BindUnit(g_E198C4->hudBinoculars_4C, self->bsp_2C);
    exe::HudWeaponGroupScreen_BindUnit(g_E198C4->hudWeaponGroupScreen_50, self->unitInstance_24, self->bsp_2C);
    auto* unitInstance_244 = self->unitInstance_24.get();
    if (unitInstance_244) {
        void* p2 = &self->field_8;
        if (!exe::Observer_IsPairRegistered(unitInstance_244, p2)) exe::Observer_RegisterPair(self->unitInstance_24, p2);
        self->field_1C = ::ships::controlsOf(self->unitInstance_24.get()).throttle;
    }
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weaponGroups::bind), "auto_weapons", "HudWeaponGroupScreen_BindUnit", enter_549260},
    {EXE_ROW(fn::weapons::BSP_PlaneHudScreen_UpdateBombFire), "auto_weapons", "PlaneHudScreen_UpdateBombFire", enter_6082D0},
    {EXE_ROW(fn::weapons::fn_6502C0), "auto_weapons", "function_6502C0", GAME_MEMBER(function_6502C0)},
    {EXE_ROW(fn::weapons::BSP_HudSupportManagerScreen_SelectWeaponValue), "auto_weapons", "HudSupportManagerScreen_SelectWeaponValue", GAME_MEMBER(HudSupportManagerScreen_SelectWeaponValue)},
    {EXE_ROW(fn::weapons::BSP_HudBombView_EnsureCamera), "auto_weapons", "HudBombView_EnsureCamera", GAME_MEMBER(HudBombView_EnsureCamera)},
    {EXE_ROW(fn::weapons::BSP_HudTorpedoBoatView_BindUnitCamera), "auto_weapons", "HudTorpedoBoatView_BindUnitCamera", GAME_MEMBER(HudTorpedoBoatView_BindUnitCamera)},
};
extern "C" const x32::Fn k3a_00669170 = GAME_MEMBER(HudSupportManagerScreen_SelectWeaponValue); extern "C" void k3_00669170(x32::Cpu& c) { k3a_00669170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067B4D0 = GAME_MEMBER(HudBombView_EnsureCamera); extern "C" void k3_0067B4D0(x32::Cpu& c) { k3a_0067B4D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067C1A0 = GAME_MEMBER(HudTorpedoBoatView_BindUnitCamera); extern "C" void k3_0067C1A0(x32::Cpu& c) { k3a_0067C1A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00549260 = &::game::xweapons549260e::enter_549260; extern "C" void k3_00549260(x32::Cpu& c) { k3a_00549260(c); }   // K3 direct target (batch 6: adapter of this module)
