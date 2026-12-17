// xmission4e3aa0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission4e3aa0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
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
    word8 = game::exe::fn::eh::BSP_Game_OnInit;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word4C = ebx;
    word50 = esi;
    esi = ecx;
    ebx = 3;
    word54 = edi;
    memory<u32>(esi + 0x5D4) = ebx;
    ecx = memory<u32>(game::exe::var::menu::destroyAttractValue);
    edi = 0;
    if (ecx == edi) goto at4E3AE2;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    word58 = 1;
    enter(c, entry - 0x58, edx, game::exe::fn::app::BSP_Game_OnInit + 0x3C);
    memory<u32>(game::exe::var::menu::destroyAttractValue) = edi;
at4E3AE2:
    if (memory<u8>(esi + 0x719C) != 0) goto at4E3FE2;
    word58 = game::exe::var::text::GGame_OnInit;  // "GGame::OnInit"
    ecx = entry - 0x40;
    memory<u8>(esi + 0x719C) = u8(1);
    enter(c, entry - 0x58, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Game_OnInit + 0x64);  // NativeString_Assign
    word58 = 1;
    eax = entry - 0x40;
    word5C = eax;
    ecx = entry - 0x28;
    word4 = edi;
    enter(c, entry - 0x5C, game::exe::fn::other::BSP_FileBlock_Construct, game::exe::fn::app::BSP_Game_OnInit + 0x78);  // FileBlock_Construct
    eax = word3C;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3B3C;
    ecx = word40;
    word58 = 1;
    ecx += 1;
    word5C = ecx;
    word60 = eax;
    enter(c, entry - 0x60, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Game_OnInit + 0x95);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Game_OnInit + 0x9C);  // SizedStoragePool_ReturnBlock
at4E3B3C:
    word58 = game::exe::var::text::Particles_Textures;
    ecx = entry - 0x48;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Game_OnInit + 0xAA);  // NativeString_Assign
    ecx = entry - 0x48;
    word58 = ecx;
    ecx = memory<u32>(game::exe::var::effects::atlas);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x58, game::exe::fn::render::BSP_TextureAtlas_LoadDirectory, game::exe::fn::app::BSP_Game_OnInit + 0xBE);  // TextureAtlas_LoadDirectory
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3B82;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Game_OnInit + 0xDB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Game_OnInit + 0xE2);  // SizedStoragePool_ReturnBlock
at4E3B82:
    word58 = game::exe::var::text::Effects_Flares_Textures;
    ecx = entry - 0x48;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Game_OnInit + 0xF0);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::effects::atlas);
    edx = entry - 0x48;
    word58 = edx;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x58, game::exe::fn::render::BSP_TextureAtlas_LoadDirectory, game::exe::fn::app::BSP_Game_OnInit + 0x105);  // TextureAtlas_LoadDirectory
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3BC9;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Game_OnInit + 0x122);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Game_OnInit + 0x129);  // SizedStoragePool_ReturnBlock
at4E3BC9:
    word58 = game::exe::var::text::Effects_Traceline;
    ecx = entry - 0x48;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Game_OnInit + 0x137);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::effects::atlas);
    eax = entry - 0x48;
    word58 = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x58, game::exe::fn::render::BSP_TextureAtlas_LoadDirectory, game::exe::fn::app::BSP_Game_OnInit + 0x14C);  // TextureAtlas_LoadDirectory
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3C10;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Game_OnInit + 0x169);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Game_OnInit + 0x170);  // SizedStoragePool_ReturnBlock
at4E3C10:
    word58 = game::exe::var::text::Effects_Numbers;
    ecx = entry - 0x48;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Game_OnInit + 0x17E);  // NativeString_Assign
    ecx = entry - 0x48;
    word58 = ecx;
    ecx = memory<u32>(game::exe::var::effects::atlas);
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x58, game::exe::fn::render::BSP_TextureAtlas_LoadDirectory, game::exe::fn::app::BSP_Game_OnInit + 0x193);  // TextureAtlas_LoadDirectory
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3C57;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Game_OnInit + 0x1B0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Game_OnInit + 0x1B7);  // SizedStoragePool_ReturnBlock
at4E3C57:
    word58 = game::exe::var::text::interface_textures_common_ats;  // "interface/textures/common.ats"
    ecx = entry - 0x48;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Game_OnInit + 0x1C5);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::effects::atlas);
    edx = entry - 0x48;
    word58 = edx;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x58, game::exe::fn::scene::loadAtlas, game::exe::fn::app::BSP_Game_OnInit + 0x1DA);  // TextureAtlas_Load
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3C9E;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Game_OnInit + 0x1F7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Game_OnInit + 0x1FE);  // SizedStoragePool_ReturnBlock
at4E3C9E:
    ecx = esi;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_Game_CreateEnumRegistryAndUniverseLibrary, game::exe::fn::app::BSP_Game_OnInit + 0x205);  // Game_CreateEnumRegistryAndUniverseLibrary
    word34 = edi;
    word30 = edi;
    word2C = edi;
    setLow(ebx, 8);
    word58 = game::exe::var::text::interface_Common_lua;  // "interface/_Common.lua"
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x58, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::app::BSP_Game_OnInit + 0x225);  // NativeString_Assign
    eax = entry - 0x48;
    word58 = eax;
    ecx = entry - 0x38;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x58, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, game::exe::fn::app::BSP_Game_OnInit + 0x238);  // STL_CheckedNativeStringVector_Append_00450540
    ecx = word44;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at4E3CFB;
    eax = word48;
    word58 = 1;
    eax += 1;
    word5C = eax;
    word60 = ecx;
    enter(c, entry - 0x60, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::app::BSP_Game_OnInit + 0x254);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::app::BSP_Game_OnInit + 0x25B);  // SizedStoragePool_ReturnBlock
at4E3CFB:
    ecx = entry - 0x38;
    enter(c, entry - 0x54, game::exe::fn::script::BSP_LuaGlobals_ResetUnlessLoaded_Provisional, game::exe::fn::app::BSP_Game_OnInit + 0x264);  // LuaGlobals_ResetUnlessLoaded_Provisional
    word58 = 0x84u;
    enter(c, entry - 0x58, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Game_OnInit + 0x26E);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto at4E3D27;
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::app::BSP_FrameStatsScreen_Construct, game::exe::fn::app::BSP_Game_OnInit + 0x285);  // FrameStatsScreen_Construct
    goto at4E3D29;
at4E3D27:
    eax = 0;
at4E3D29:
    memory<u32>(esi + 0x19C8) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x54, eax, game::exe::fn::app::BSP_Game_OnInit + 0x29C);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE81A8));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x2AB);  // LoadingScreen_ReportProgress
    word58 = 0x70u;
    enter(c, entry - 0x58, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Game_OnInit + 0x2B2);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto at4E3D6B;
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::hud::BSP_CheatMenuScreen_Construct, game::exe::fn::app::BSP_Game_OnInit + 0x2C9);  // CheatMenuScreen_Construct
    goto at4E3D6D;
at4E3D6B:
    eax = 0;
at4E3D6D:
    memory<u32>(game::exe::var::data::data_E18DB0) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x54, eax, game::exe::fn::app::BSP_Game_OnInit + 0x2DF);
    word58 = 0x20u;
    enter(c, entry - 0x58, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Game_OnInit + 0x2E6);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (zero) goto at4E3D9F;
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_AchievementTable_Load, game::exe::fn::app::BSP_Game_OnInit + 0x2FD);  // AchievementTable_Load
    goto at4E3DA1;
at4E3D9F:
    eax = 0;
at4E3DA1:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE81A4));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(game::exe::var::mission::awards) = eax;
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x319);  // LoadingScreen_ReportProgress
    word58 = 0x14u;
    enter(c, entry - 0x58, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Game_OnInit + 0x320);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xDu);
    if (zero) goto at4E3DD9;
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_PleaseWaitScreen_Construct, game::exe::fn::app::BSP_Game_OnInit + 0x337);  // PleaseWaitScreen_Construct
    goto at4E3DDB;
at4E3DD9:
    eax = 0;
at4E3DDB:
    memory<u32>(game::exe::var::menu::pleaseWait) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x54, eax, game::exe::fn::app::BSP_Game_OnInit + 0x34D);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE7818));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x35C);  // LoadingScreen_ReportProgress
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE81A0));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x36B);  // LoadingScreen_ReportProgress
    word58 = 0xACu;
    enter(c, entry - 0x58, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Game_OnInit + 0x375);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xEu);
    if (zero) goto at4E3E2E;
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::hud::BSP_MainMenuCommandOwner_Construct, game::exe::fn::app::BSP_Game_OnInit + 0x38C);  // MainMenuCommandOwner_Construct
    goto at4E3E30;
at4E3E2E:
    eax = 0;
at4E3E30:
    memory<u32>(game::exe::var::helpBar) = eax;
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x54, eax, game::exe::fn::app::BSP_Game_OnInit + 0x3A2);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE819C));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x3B1);  // LoadingScreen_ReportProgress
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE8198));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x3C0);  // LoadingScreen_ReportProgress
    enter(c, entry - 0x54, game::exe::fn::app::BSP_SceneDatabase_CreateSingleton, game::exe::fn::app::BSP_Game_OnInit + 0x3C5);  // SceneDatabase_CreateSingleton
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D38));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x3D4);  // LoadingScreen_ReportProgress
    word58 = 0x14B8u;
    enter(c, entry - 0x58, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Game_OnInit + 0x3DE);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xFu);
    if (zero) goto at4E3E97;
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_ScoringManager_Construct, game::exe::fn::app::BSP_Game_OnInit + 0x3F5);  // ScoringManager_Construct
    goto at4E3E99;
at4E3E97:
    eax = 0;
at4E3E99:
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x21A0) = eax;
    enter(c, entry - 0x54, game::exe::fn::mission::MissionPlayerRecords_LoadScoring, game::exe::fn::app::BSP_Game_OnInit + 0x40A);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE8194));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x419);  // LoadingScreen_ReportProgress
    word58 = 0x10u;
    enter(c, entry - 0x58, game::exe::fn::crt::newMemory, game::exe::fn::app::BSP_Game_OnInit + 0x420);  // operator_new_00bf681b
    word48 = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x10u);
    if (zero) goto at4E3ED9;
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::script::BSP_MissionEntityNameMap_Construct, game::exe::fn::app::BSP_Game_OnInit + 0x437);  // MissionEntityNameMap_Construct
    goto at4E3EDB;
at4E3ED9:
    eax = 0;
at4E3EDB:
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<u32>(esi + 0x21D8) = eax;
    enter(c, entry - 0x54, game::exe::fn::mission::fn_6AD180, game::exe::fn::app::BSP_Game_OnInit + 0x44C);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE8190));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x45B);  // LoadingScreen_ReportProgress
    enter(c, entry - 0x54, game::exe::fn::hud::awards, game::exe::fn::app::BSP_Game_OnInit + 0x460);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_AwardTracker_ReloadHintTables, game::exe::fn::app::BSP_Game_OnInit + 0x467);  // AwardTracker_ReloadHintTables
    if (memory<u32>(game::exe::var::networkSession) != edi) goto at4E3F22;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_OnlineSystem_Create, game::exe::fn::app::BSP_Game_OnInit + 0x474);  // OnlineSystem_Create
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    word58 = esi;
    enter(c, entry - 0x58, eax, game::exe::fn::app::BSP_Game_OnInit + 0x482);
at4E3F22:
    ecx = game::exe::var::mission::entityIds;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_EntityIdTable_Reset, game::exe::fn::app::BSP_Game_OnInit + 0x48C);  // EntityIdTable_Reset
    ecx = game::exe::var::mission::otherEntityIds;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_EntityIdTable_Reset, game::exe::fn::app::BSP_Game_OnInit + 0x496);  // EntityIdTable_Reset
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE77BC));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x4A5);  // LoadingScreen_ReportProgress
    ecx = memory<u32>(esi + 0x1A08);
    enter(c, entry - 0x54, game::exe::fn::script::BSP_MissionLua_RunGlobalScriptFolders, game::exe::fn::app::BSP_Game_OnInit + 0x4B0);  // MissionLua_RunGlobalScriptFolders
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE69C8));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x4BF);  // LoadingScreen_ReportProgress
    enter(c, entry - 0x54, game::exe::fn::settings::tuning, game::exe::fn::app::BSP_Game_OnInit + 0x4C4);  // GameTuning_GetSingleton
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE818C));
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, game::exe::fn::app::BSP_Game_OnInit + 0x4D3);  // LoadingScreen_ReportProgress
    enter(c, entry - 0x54, game::exe::fn::settings::get, game::exe::fn::app::BSP_Game_OnInit + 0x4D8);  // GameSettings_GetSingleton
    enter(c, entry - 0x54, game::exe::fn::app::BSP_GameSingleton_00f8a71c_GetOrCreate, game::exe::fn::app::BSP_Game_OnInit + 0x4DD);  // GameSingleton_00f8a71c_GetOrCreate
    enter(c, entry - 0x54, game::exe::fn::scene::soldierSettings, game::exe::fn::app::BSP_Game_OnInit + 0x4E2);  // SoldierGlobals_GetSingleton
    enter(c, entry - 0x54, game::exe::fn::app::BSP_GameSingleton_00e19a64_GetOrCreate, game::exe::fn::app::BSP_Game_OnInit + 0x4E7);  // GameSingleton_00e19a64_GetOrCreate
    enter(c, entry - 0x54, game::exe::fn::planes::BSP_PlanePartClasses_LoadGlobals, game::exe::fn::app::BSP_Game_OnInit + 0x4EC);  // PlanePartClasses_LoadGlobals
    enter(c, entry - 0x54, game::exe::fn::ships::BSP_ShipExplosion_LoadGlobals, game::exe::fn::app::BSP_Game_OnInit + 0x4F1);  // ShipExplosion_LoadGlobals
    ecx = esi;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_Game_ApplyCommandLineOptions, game::exe::fn::app::BSP_Game_OnInit + 0x4F8);  // Game_ApplyCommandLineOptions
    ecx = word34;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at4E3FC5;
    edx = word48;
    word58 = edx;
    edx = word30;
    eax = entry - 0x38;
    word5C = eax;
    enter(c, entry - 0x5C, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, game::exe::fn::app::BSP_Game_OnInit + 0x518);  // STL_NativeStringRange_Destroy_00432050
    ecx = word34;
    word58 = ecx;
    enter(c, entry - 0x58, game::exe::fn::ship::deleteSlot, game::exe::fn::app::BSP_Game_OnInit + 0x522);  // _free
at4E3FC5:
    ecx = entry - 0x28;
    word34 = edi;
    word30 = edi;
    word2C = edi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x54, game::exe::fn::other::BSP_FileBlock_Destroy, game::exe::fn::app::BSP_Game_OnInit + 0x542);  // FileBlock_Destroy
at4E3FE2:
    ecx = wordC;
    edi = word54;
    esi = word50;
    ebx = word4C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::app::BSP_Game_OnInit), "auto_mission", "Game_OnInit", enter_4E3AA0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004E3AA0 = &::game::xmission4e3aa0b::enter_4E3AA0; extern "C" void k3_004E3AA0(x32::Cpu& c) { k3a_004E3AA0(c); }   // K3 direct target (batch 6: adapter of this module)
