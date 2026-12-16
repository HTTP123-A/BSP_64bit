// xships74c280b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships74c280b_calls.h"
#include "../auto/plain_support.h"

namespace game::xships74c280b {
namespace {
// 74C280
// to be polished: plain form, because: plain form asked for
void enter_74C280(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word4C = memory<u32>(entry - 0x4C);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_LandingShip_LoadSavedState;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word28 = ebx;
    word2C = ebp;
    word30 = esi;
    word34 = edi;
    esi = ecx;
    enter(c, entry - 0x34, game::exe::fn::ship::bindSectionPoints, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x23);  // ShipUnit_BindSectionPoints_Provisional
    eax = memory<u32>(esi + 0xC0);
    if (eax == 0) goto at74C541;
    if (memory<u32>(eax + 4) != 3) goto at74C541;
    eax = (entry - 0x48);
    word24 = (entry - 0x48);
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, game::exe::fn::saved::data, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x4C);  // SEntity_GetSavedEntityLuaData
    ecx = entry - 0x20;
    enter(c, entry - 0x48, game::exe::fn::script::BSP_LuaReader_Construct, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x55);  // LuaReader_Construct
    eax = (entry - 0x3C);
    ecx = entry - 0x20;
    word4 = 0;
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::landingship;  // "_landingship"
    enter(c, entry - 0x3C, game::exe::fn::saved::enterKey, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x7C);  // LuaReader_EnterKey
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    ecx = esi + 0x1188;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::nyitva;  // "nyitva"
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0xB3);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    edi = esi + 0x1189;
    memory<u32>(eax + 4) = edi;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::horgony;  // "horgony"
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0xEA);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    edx = esi + 0x118A;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::partraszallas;  // "partraszallas"
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x121);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    ecx = esi + 0x118B;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::gyorsPartraszallas;  // "gyorsPartraszallas"
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x158);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    edx = esi + 0x118C;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x44);
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::partraszalltunk;  // "partraszalltunk"
    ecx = entry - 0x20;
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x18F);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 2;
    ecx = esi + 0x11A4;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rampaElfordulas;  // "rampaElfordulas"
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x1C6);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 2;
    edx = esi + 0x11A8;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::lastTalaj;  // "lastTalaj"
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x1FD);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 2;
    ecx = esi + 0x11AC;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::nyitzarTimer;  // "nyitzarTimer"
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x234);  // LuaReader_ReadField
    if (memory<u8>(edi) == 0) goto at74C527;
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 5;
    edx = esi + 0x11B4;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::horgonyPont;  // "horgonyPont"
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x270);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 7;
    ecx = esi + 0x11C0;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::horgonyMatrix;  // "horgonyMatrix"
    enter(c, entry - 0x44, game::exe::fn::saved::readField, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x2A7);  // LuaReader_ReadField
at74C527:
    ecx = entry - 0x20;
    enter(c, entry - 0x34, game::exe::fn::saved::leaveKey, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x2B0);  // LuaReader_LeaveKeyThunk
    ecx = entry - 0x20;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x34, game::exe::fn::saved::endReader, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x2C1);  // LuaReader_DestroyStackInstance
at74C541:
    eax = memory<u32>(esi + 0xC0);
    if (memory<u32>(eax + 4) != 2) goto at74C57C;
    eax = memory<u32>(eax + 8);
    edi = memory<u16>(eax + 0x12C);
    if (u16(edi) == 0) goto at74C61D;
    ecx = memory<u16>(eax + 0x12E);
    if (u16(ecx) == 0) goto at74C61D;
    enter(c, entry - 0x34, game::exe::fn::entity::ofHandle, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x2F5);  // EntityHandleTable_Resolve
    ecx = edi;
    goto at74C60F;
at74C57C:
    ecx = memory<u32>(eax + 8);
    word38 = game::exe::var::text::LandingPoint;  // "LandingPoint"
    enter(c, entry - 0x38, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x309);  // ScenePropertyBag_Find
    edx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(edx + 8);
    word38 = game::exe::var::text::CommandBuilding;  // "CommandBuilding"
    ebx = eax;
    enter(c, entry - 0x38, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x31E);  // ScenePropertyBag_Find
    ebp = eax;
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    word38 = game::exe::var::text::SpawnPhase;  // "SpawnPhase"
    enter(c, entry - 0x38, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x333);  // ScenePropertyBag_Find
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    word38 = game::exe::var::text::LandingCommanderPlayer;  // "LandingCommanderPlayer"
    edi = eax;
    enter(c, entry - 0x38, game::exe::fn::scenePropertyBag::find, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x348);  // ScenePropertyBag_Find
    if (eax == 0) goto at74C5DD;
    if (memory<u32>(eax + 4) != 0) goto at74C5DD;
    edx = memory<u32>(eax + 0xC);
    memory<u32>(esi + 0x120C) = edx;
    goto at74C5E7;
at74C5DD:
    memory<u32>(esi + 0x120C) = 8;
at74C5E7:
    if (edi == 0) goto at74C5FA;
    if (memory<u32>(edi + 4) != 0) goto at74C5FA;
    eax = memory<u32>(edi + 0xC);
    memory<u32>(esi + 0x1208) = eax;
at74C5FA:
    if (ebx == 0) goto at74C61D;
    if (ebp == 0) goto at74C61D;
    setWord(ecx, memory<u16>(ebp + 0xC));
    enter(c, entry - 0x34, game::exe::fn::entity::ofHandle, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x38B);  // EntityHandleTable_Resolve
    setWord(ecx, memory<u16>(ebx + 0xC));
at74C60F:
    word38 = eax;
    enter(c, entry - 0x38, game::exe::fn::entity::ofHandle, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x395);  // EntityHandleTable_Resolve
    word3C = eax;
    ecx = esi;
    enter(c, entry - 0x3C, game::exe::fn::planes::BSP_LandingShip_BeginLandingAtPad, game::exe::fn::planes::BSP_LandingShip_LoadSavedState + 0x39D);  // LandingShip_BeginLandingAtPad
at74C61D:
    ecx = wordC;
    edi = word34;
    esi = word30;
    ebp = word2C;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word28;
    c.esp = entry + 4; return;
}

// 74FBB0
// to be polished: plain form, because: plain form asked for
void enter_74FBB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebx;
    word8 = esi;
    esi = memory<u32>(ecx + 0x1C);
    setLow(ebx, 0);
    { const u32 result = u32(esi); zero = result == 0; }
    wordC = edi;
    edi = edx;
    if (zero) goto at74FBFC;
    edi = edi;
at74FBC0:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    word10 = 1;
    ecx = esi;
    enter(c, entry - 0x10, edx, game::exe::fn::luaTriggerList::invokeByName + 0x1B);
    if (u8(eax) == 0) goto at74FBF5;
    setLow(eax, memory<u8>(esi + 0x24));
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE1AED0u) == 0) goto at74FBF5;
    word10 = edi;
    ecx = esi + 0x1C;
    enter(c, entry - 0x10, game::exe::fn::menu::equalNames, game::exe::fn::luaTriggerList::invokeByName + 0x36);  // NativeString_EqualsInsensitive
    if (u8(eax) == 0) goto at74FBF5;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, entry - 0xC, eax, game::exe::fn::luaTriggerList::invokeByName + 0x43);
    setLow(ebx, 1);
at74FBF5:
    esi = memory<u32>(esi + 0xC);
    if (esi != 0) goto at74FBC0;
at74FBFC:
    edi = wordC;
    esi = word8;
    setLow(eax, u8(ebx));
    ebx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_LandingShip_LoadSavedState), "auto_ships", "LandingShip_LoadSavedState", enter_74C280},
    {s32(game::exe::fn::luaTriggerList::invokeByName), "auto_ships", "LuaTriggerList_InvokeByName", enter_74FBB0},
};
const bool installed = install(rows);
}  // namespace
}
