// xmission4e3aa0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission4e3aa0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmission4e3aa0b {
namespace {
// 4E3AA0
// to be polished: plain form, because: plain form asked for
void enter_4E3AA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC679B5u;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word4C = ebx;
    word50 = esi;
    esi = ecx;
    ebx = 3;
    word54 = edi;
    memory<u32>(esi + 0x5D4) = ebx;
    ecx = memory<u32>(0xE198BCu);
    edi = 0;
    if (ecx == edi) goto at4E3AE2;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    word58 = 1;
    enter(c, entry - 0x58, edx, 0x4E3ADCu);
    memory<u32>(0xE198BCu) = edi;
at4E3AE2:
    if (memory<u8>(esi + 0x719C) != 0) goto at4E3FE2;
    word58 = 0xCE823Cu;  // "GGame::OnInit"
    ecx = entry - 0x40;
    memory<u8>(esi + 0x719C) = u8(1);
    enter(c, entry - 0x58, 0x41E870u, 0x4E3B04u);  // NativeString_Assign
    word58 = 1;
    eax = entry - 0x40;
    word5C = eax;
    ecx = entry - 0x28;
    word4 = edi;
    enter(c, entry - 0x5C, 0xBE0A30u, 0x4E3B18u);  // FileBlock_Construct
    eax = word3C;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3B3C;
    ecx = word40;
    word58 = 1;
    ecx += 1;
    word5C = ecx;
    word60 = eax;
    enter(c, entry - 0x60, 0x419CC0u, 0x4E3B35u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, 0xBD1510u, 0x4E3B3Cu);  // SizedStoragePool_ReturnBlock
at4E3B3C:
    word58 = 0xCE8228u;
    ecx = entry - 0x48;
    enter(c, entry - 0x58, 0x41E870u, 0x4E3B4Au);  // NativeString_Assign
    ecx = entry - 0x48;
    word58 = ecx;
    ecx = memory<u32>(0xF8C26Cu);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x58, 0xAEFF40u, 0x4E3B5Eu);  // TextureAtlas_LoadDirectory
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3B82;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, 0x419CC0u, 0x4E3B7Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, 0xBD1510u, 0x4E3B82u);  // SizedStoragePool_ReturnBlock
at4E3B82:
    word58 = 0xCE820Cu;
    ecx = entry - 0x48;
    enter(c, entry - 0x58, 0x41E870u, 0x4E3B90u);  // NativeString_Assign
    ecx = memory<u32>(0xF8C26Cu);
    edx = entry - 0x48;
    word58 = edx;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x58, 0xAEFF40u, 0x4E3BA5u);  // TextureAtlas_LoadDirectory
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3BC9;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, 0x419CC0u, 0x4E3BC2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, 0xBD1510u, 0x4E3BC9u);  // SizedStoragePool_ReturnBlock
at4E3BC9:
    word58 = 0xCE81F8u;
    ecx = entry - 0x48;
    enter(c, entry - 0x58, 0x41E870u, 0x4E3BD7u);  // NativeString_Assign
    ecx = memory<u32>(0xF8C26Cu);
    eax = entry - 0x48;
    word58 = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x58, 0xAEFF40u, 0x4E3BECu);  // TextureAtlas_LoadDirectory
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3C10;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, 0x419CC0u, 0x4E3C09u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, 0xBD1510u, 0x4E3C10u);  // SizedStoragePool_ReturnBlock
at4E3C10:
    word58 = 0xCE81E4u;
    ecx = entry - 0x48;
    enter(c, entry - 0x58, 0x41E870u, 0x4E3C1Eu);  // NativeString_Assign
    ecx = entry - 0x48;
    word58 = ecx;
    ecx = memory<u32>(0xF8C26Cu);
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x58, 0xAEFF40u, 0x4E3C33u);  // TextureAtlas_LoadDirectory
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3C57;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, 0x419CC0u, 0x4E3C50u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, 0xBD1510u, 0x4E3C57u);  // SizedStoragePool_ReturnBlock
at4E3C57:
    word58 = 0xCE81C4u;  // "interface/textures/common.ats"
    ecx = entry - 0x48;
    enter(c, entry - 0x58, 0x41E870u, 0x4E3C65u);  // NativeString_Assign
    ecx = memory<u32>(0xF8C26Cu);
    edx = entry - 0x48;
    word58 = edx;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x58, 0xAF0060u, 0x4E3C7Au);  // TextureAtlas_Load
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3C9E;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, 0x419CC0u, 0x4E3C97u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, 0xBD1510u, 0x4E3C9Eu);  // SizedStoragePool_ReturnBlock
at4E3C9E:
    ecx = esi;
    enter(c, entry - 0x54, 0x4D3040u, 0x4E3CA5u);  // Game_CreateEnumRegistryAndUniverseLibrary
    word34 = edi;
    word30 = edi;
    word2C = edi;
    setLow(ebx, 8);
    word58 = 0xCE81ACu;  // "interface/_Common.lua"
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x58, 0x41E870u, 0x4E3CC5u);  // NativeString_Assign
    eax = entry - 0x48;
    word58 = eax;
    ecx = entry - 0x38;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x58, 0x450540u, 0x4E3CD8u);  // STL_CheckedNativeStringVector_Append_00450540
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at4E3CFB;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, 0x419CC0u, 0x4E3CF4u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, 0xBD1510u, 0x4E3CFBu);  // SizedStoragePool_ReturnBlock
at4E3CFB:
    ecx = entry - 0x38;
    enter(c, entry - 0x54, 0xB6D3C0u, 0x4E3D04u);  // LuaGlobals_ResetUnlessLoaded_Provisional
    word58 = 0x84u;
    enter(c, entry - 0x58, 0xBF681Bu, 0x4E3D0Eu);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto at4E3D27;
    ecx = eax;
    enter(c, entry - 0x54, 0x53BA10u, 0x4E3D25u);  // FrameStatsScreen_Construct
    goto at4E3D29;
at4E3D27:
    eax = 0;
at4E3D29:
    memory<u32>(esi + 0x19C8) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x54, eax, 0x4E3D3Cu);
    fpu.push(memory<float>(0xCE81A8u));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3D4Bu);  // LoadingScreen_ReportProgress
    word58 = 0x70u;
    enter(c, entry - 0x58, 0xBF681Bu, 0x4E3D52u);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto at4E3D6B;
    ecx = eax;
    enter(c, entry - 0x54, 0x51F990u, 0x4E3D69u);  // CheatMenuScreen_Construct
    goto at4E3D6D;
at4E3D6B:
    eax = 0;
at4E3D6D:
    memory<u32>(0xE18DB0u) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x54, eax, 0x4E3D7Fu);
    word58 = 0x20u;
    enter(c, entry - 0x58, 0xBF681Bu, 0x4E3D86u);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (zero) goto at4E3D9F;
    ecx = eax;
    enter(c, entry - 0x54, 0x6B9450u, 0x4E3D9Du);  // AchievementTable_Load
    goto at4E3DA1;
at4E3D9F:
    eax = 0;
at4E3DA1:
    fpu.push(memory<float>(0xCE81A4u));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(0xE19900u) = eax;
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3DB9u);  // LoadingScreen_ReportProgress
    word58 = 0x14u;
    enter(c, entry - 0x58, 0xBF681Bu, 0x4E3DC0u);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xDu);
    if (zero) goto at4E3DD9;
    ecx = eax;
    enter(c, entry - 0x54, 0x60D290u, 0x4E3DD7u);  // PleaseWaitScreen_Construct
    goto at4E3DDB;
at4E3DD9:
    eax = 0;
at4E3DDB:
    memory<u32>(0xE19698u) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x54, eax, 0x4E3DEDu);
    fpu.push(memory<float>(0xCE7818u));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3DFCu);  // LoadingScreen_ReportProgress
    fpu.push(memory<float>(0xCE81A0u));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3E0Bu);  // LoadingScreen_ReportProgress
    word58 = 0xACu;
    enter(c, entry - 0x58, 0xBF681Bu, 0x4E3E15u);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xEu);
    if (zero) goto at4E3E2E;
    ecx = eax;
    enter(c, entry - 0x54, 0x54A8D0u, 0x4E3E2Cu);  // MainMenuCommandOwner_Construct
    goto at4E3E30;
at4E3E2E:
    eax = 0;
at4E3E30:
    memory<u32>(0xE1930Cu) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x54, eax, 0x4E3E42u);
    fpu.push(memory<float>(0xCE819Cu));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3E51u);  // LoadingScreen_ReportProgress
    fpu.push(memory<float>(0xCE8198u));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3E60u);  // LoadingScreen_ReportProgress
    enter(c, entry - 0x54, 0x46F350u, 0x4E3E65u);  // SceneDatabase_CreateSingleton
    fpu.push(memory<float>(0xCE3D38u));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3E74u);  // LoadingScreen_ReportProgress
    word58 = 0x14B8u;
    enter(c, entry - 0x58, 0xBF681Bu, 0x4E3E7Eu);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xFu);
    if (zero) goto at4E3E97;
    ecx = eax;
    enter(c, entry - 0x54, 0x91D640u, 0x4E3E95u);  // ScoringManager_Construct
    goto at4E3E99;
at4E3E97:
    eax = 0;
at4E3E99:
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x21A0) = eax;
    enter(c, entry - 0x54, 0x91B2E0u, 0x4E3EAAu);
    fpu.push(memory<float>(0xCE8194u));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3EB9u);  // LoadingScreen_ReportProgress
    word58 = 0x10u;
    enter(c, entry - 0x58, 0xBF681Bu, 0x4E3EC0u);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x10u);
    if (zero) goto at4E3ED9;
    ecx = eax;
    enter(c, entry - 0x54, 0x6AFE80u, 0x4E3ED7u);  // MissionEntityNameMap_Construct
    goto at4E3EDB;
at4E3ED9:
    eax = 0;
at4E3EDB:
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x21D8) = eax;
    enter(c, entry - 0x54, 0x6AD180u, 0x4E3EECu);
    fpu.push(memory<float>(0xCE8190u));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3EFBu);  // LoadingScreen_ReportProgress
    enter(c, entry - 0x54, 0x4E1CA0u, 0x4E3F00u);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, 0x6921B0u, 0x4E3F07u);  // AwardTracker_ReloadHintTables
    if (memory<u32>(0xF8A2FCu) != edi) goto at4E3F22;
    enter(c, entry - 0x54, 0x992A50u, 0x4E3F14u);  // OnlineSystem_Create
    ecx = memory<u32>(0xF8A2FCu);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    word58 = esi;
    enter(c, entry - 0x58, eax, 0x4E3F22u);
at4E3F22:
    ecx = 0xF89A08u;
    enter(c, entry - 0x54, 0x951560u, 0x4E3F2Cu);  // EntityIdTable_Reset
    ecx = 0xF89A5Cu;
    enter(c, entry - 0x54, 0x951560u, 0x4E3F36u);  // EntityIdTable_Reset
    fpu.push(memory<float>(0xCE77BCu));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3F45u);  // LoadingScreen_ReportProgress
    ecx = memory<u32>(esi + 0x1A08);
    enter(c, entry - 0x54, 0x886900u, 0x4E3F50u);  // MissionLua_RunGlobalScriptFolders
    fpu.push(memory<float>(0xCE69C8u));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3F5Fu);  // LoadingScreen_ReportProgress
    enter(c, entry - 0x54, 0x42E740u, 0x4E3F64u);  // GameTuning_GetSingleton
    fpu.push(memory<float>(0xCE818Cu));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, 0x57BEC0u, 0x4E3F73u);  // LoadingScreen_ReportProgress
    enter(c, entry - 0x54, 0x424C40u, 0x4E3F78u);  // GameSettings_GetSingleton
    enter(c, entry - 0x54, 0x4D6CE0u, 0x4E3F7Du);  // GameSingleton_00f8a71c_GetOrCreate
    enter(c, entry - 0x54, 0x485520u, 0x4E3F82u);  // SoldierGlobals_GetSingleton
    enter(c, entry - 0x54, 0x4C1D10u, 0x4E3F87u);  // GameSingleton_00e19a64_GetOrCreate
    enter(c, entry - 0x54, 0x4A9BD0u, 0x4E3F8Cu);  // PlanePartClasses_LoadGlobals
    enter(c, entry - 0x54, 0x4AF290u, 0x4E3F91u);  // ShipExplosion_LoadGlobals
    ecx = esi;
    enter(c, entry - 0x54, 0x4E27E0u, 0x4E3F98u);  // Game_ApplyCommandLineOptions
    ecx = word34;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3FC5;
    edx = word48;
    word58 = edx;
    edx = word30;
    eax = entry - 0x38;
    word5C = eax;
    enter(c, entry - 0x5C, 0x432050u, 0x4E3FB8u);  // STL_NativeStringRange_Destroy_00432050
    ecx = word34;
    word58 = ecx;
    enter(c, entry - 0x58, 0xBF65ACu, 0x4E3FC2u);  // _free
at4E3FC5:
    ecx = entry - 0x28;
    word34 = edi;
    word30 = edi;
    word2C = edi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x54, 0xBDCB30u, 0x4E3FE2u);  // FileBlock_Destroy
at4E3FE2:
    ecx = wordC;
    edi = word54;
    esi = word50;
    ebx = word4C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x4E3AA0, "auto_mission", "Game_OnInit", enter_4E3AA0},
};
const bool installed = install(rows);
}  // namespace
}
