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
    word8 = 0xC87728u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word28 = ebx;
    word2C = ebp;
    word30 = esi;
    word34 = edi;
    esi = ecx;
    enter(c, entry - 0x34, 0x81F980u, 0x74C2A3u);  // ShipUnit_BindSectionPoints_Provisional
    eax = memory<u32>(esi + 0xC0);
    if (eax == 0) goto at74C541;
    if (memory<u32>(eax + 4) != 3) goto at74C541;
    eax = (entry - 0x48);
    word24 = (entry - 0x48);
    word4C = eax;
    ecx = esi;
    enter(c, entry - 0x4C, 0x9238A0u, 0x74C2CCu);  // SEntity_GetSavedEntityLuaData
    ecx = entry - 0x20;
    enter(c, entry - 0x48, 0x4425C0u, 0x74C2D5u);  // LuaReader_Construct
    eax = (entry - 0x3C);
    ecx = entry - 0x20;
    word4 = 0;
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF9A8u;  // "_landingship"
    enter(c, entry - 0x3C, 0xBD8E20u, 0x74C2FCu);  // LuaReader_EnterKey
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    ecx = esi + 0x1188;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF9A0u;  // "nyitva"
    enter(c, entry - 0x44, 0xBD6830u, 0x74C333u);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    edi = esi + 0x1189;
    memory<u32>(eax + 4) = edi;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF998u;  // "horgony"
    enter(c, entry - 0x44, 0xBD6830u, 0x74C36Au);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    edx = esi + 0x118A;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF988u;  // "partraszallas"
    enter(c, entry - 0x44, 0xBD6830u, 0x74C3A1u);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    ecx = esi + 0x118B;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF974u;  // "gyorsPartraszallas"
    enter(c, entry - 0x44, 0xBD6830u, 0x74C3D8u);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 3;
    edx = esi + 0x118C;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x44);
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF964u;  // "partraszalltunk"
    ecx = entry - 0x20;
    enter(c, entry - 0x44, 0xBD6830u, 0x74C40Fu);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 2;
    ecx = esi + 0x11A4;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF954u;  // "rampaElfordulas"
    enter(c, entry - 0x44, 0xBD6830u, 0x74C446u);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 2;
    edx = esi + 0x11A8;
    memory<u32>(eax + 4) = edx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF948u;  // "lastTalaj"
    enter(c, entry - 0x44, 0xBD6830u, 0x74C47Du);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 2;
    ecx = esi + 0x11AC;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF938u;  // "nyitzarTimer"
    enter(c, entry - 0x44, 0xBD6830u, 0x74C4B4u);  // LuaReader_ReadField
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
    memory<u32>(eax + 4) = 0xCFF92Cu;  // "horgonyPont"
    enter(c, entry - 0x44, 0xBD6830u, 0x74C4F0u);  // LuaReader_ReadField
    eax = (entry - 0x3C);
    word24 = (entry - 0x3C);
    memory<u32>(eax) = 7;
    ecx = esi + 0x11C0;
    memory<u32>(eax + 4) = ecx;
    eax = (entry - 0x44);
    ecx = entry - 0x20;
    word24 = (entry - 0x44);
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = 0xCFF91Cu;  // "horgonyMatrix"
    enter(c, entry - 0x44, 0xBD6830u, 0x74C527u);  // LuaReader_ReadField
at74C527:
    ecx = entry - 0x20;
    enter(c, entry - 0x34, 0xBD7A20u, 0x74C530u);  // LuaReader_LeaveKeyThunk
    ecx = entry - 0x20;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x34, 0x441A20u, 0x74C541u);  // LuaReader_DestroyStackInstance
at74C541:
    eax = memory<u32>(esi + 0xC0);
    if (memory<u32>(eax + 4) != 2) goto at74C57C;
    eax = memory<u32>(eax + 8);
    edi = memory<u16>(eax + 0x12C);
    if (u16(edi) == 0) goto at74C61D;
    ecx = memory<u16>(eax + 0x12E);
    if (u16(ecx) == 0) goto at74C61D;
    enter(c, entry - 0x34, 0x521E30u, 0x74C575u);  // EntityHandleTable_Resolve
    ecx = edi;
    goto at74C60F;
at74C57C:
    ecx = memory<u32>(eax + 8);
    word38 = 0xCE9238u;  // "LandingPoint"
    enter(c, entry - 0x38, 0x8F2260u, 0x74C589u);  // ScenePropertyBag_Find
    edx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(edx + 8);
    word38 = 0xCE5870u;  // "CommandBuilding"
    ebx = eax;
    enter(c, entry - 0x38, 0x8F2260u, 0x74C59Eu);  // ScenePropertyBag_Find
    ebp = eax;
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    word38 = 0xCFFCACu;  // "SpawnPhase"
    enter(c, entry - 0x38, 0x8F2260u, 0x74C5B3u);  // ScenePropertyBag_Find
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    word38 = 0xCFFC94u;  // "LandingCommanderPlayer"
    edi = eax;
    enter(c, entry - 0x38, 0x8F2260u, 0x74C5C8u);  // ScenePropertyBag_Find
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
    enter(c, entry - 0x34, 0x521E30u, 0x74C60Bu);  // EntityHandleTable_Resolve
    setWord(ecx, memory<u16>(ebx + 0xC));
at74C60F:
    word38 = eax;
    enter(c, entry - 0x38, 0x521E30u, 0x74C615u);  // EntityHandleTable_Resolve
    word3C = eax;
    ecx = esi;
    enter(c, entry - 0x3C, 0x74A990u, 0x74C61Du);  // LandingShip_BeginLandingAtPad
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
    enter(c, entry - 0x10, edx, 0x74FBCBu);
    if (u8(eax) == 0) goto at74FBF5;
    setLow(eax, memory<u8>(esi + 0x24));
    { const u8 old = u8(eax), result = u8(0 - old); setLow(eax, result); carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE1AED0u) == 0) goto at74FBF5;
    word10 = edi;
    ecx = esi + 0x1C;
    enter(c, entry - 0x10, 0x435C40u, 0x74FBE6u);  // NativeString_EqualsInsensitive
    if (u8(eax) == 0) goto at74FBF5;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, entry - 0xC, eax, 0x74FBF3u);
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
    {0x74C280, "auto_ships", "LandingShip_LoadSavedState", enter_74C280},
    {0x74FBB0, "auto_ships", "LuaTriggerList_InvokeByName", enter_74FBB0},
};
const bool installed = install(rows);
}  // namespace
}
