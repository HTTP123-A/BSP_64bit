// xmenu5987f0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5987f0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5987f0b {
namespace {
// 5987F0
// to be polished: plain form, because: plain form asked for
void enter_5987F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MainMenuScreen_Enter;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word30 = esi;
    word34 = edi;
    esi = ecx;
    ecx = memory<u32>(game::exe::var::theGame);
    edi = 0;
    word38 = edi;
    ecx += 0x1EF0u;
    memory<u32>(game::exe::var::data::data_E198B0) = edi;
    enter(c, entry - 0x38, game::exe::fn::menu::setSession, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x36);  // Session_SetMode
    eax = memory<u32>(game::exe::var::theGame);
    word38 = 1;
    memory<u8>(eax + 0x218C) = u8(0);
    word3C = edi;
    ecx = entry - 0x2C;
    memory<u8>(esi + 0x2C4) = u8(0);
    memory<u8>(esi + 0x5C) = u8(0);
    word2C = edi;
    word28 = edi;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x61);  // NativeString_Resize
    eax = word28;
    if (eax == edi) goto at59886F;
    ecx = word2C;
    ecx += 1;
    word38 = ecx;
    word3C = game::exe::var::strings::empty;
    word40 = eax;
    enter(c, entry - 0x40, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x7C);  // _memcpy
at59886F:
    edx = entry - 0x2C;
    word38 = edx;
    word3C = edi;
    edx = 0;
    ecx = 0;
    word4 = edi;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_FrontEndFrame_Select, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x92);  // FrontEndFrame_Select
    ecx = word28;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at5988A9;
    eax = word2C;
    word38 = 1;
    eax += 1;
    word3C = eax;
    word40 = ecx;
    enter(c, entry - 0x40, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0xB2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0xB9);  // SizedStoragePool_ReturnBlock
at5988A9:
    word38 = ebp;
    word3C = edi;
    ecx = esi;
    enter(c, entry - 0x3C, game::exe::fn::mainMenuScreen::buildMissionMapIcons, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0xC2);  // MainMenuScreen_BuildMissionMapIcons
    word3C = edi;
    enter(c, entry - 0x3C, game::exe::fn::other::time64, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0xC8);  // __time64
    word40 = eax;
    enter(c, entry - 0x40, game::exe::fn::other::LIBCRT_unmatched_00bf98c2, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0xCE);  // LIBCRT_unmatched_00bf98c2
    memory<u32>(esi + 0x58) = edi;
    memory<u32>(esi + 0x44) = 1;
    memory<u32>(esi + 0x48) = 2;
    memory<u32>(esi + 0x4C) = 3;
    memory<u32>(esi + 0x50) = 4;
    memory<u32>(esi + 0x54) = 5;
    ebp = 0x14u;
at5988F0:
    enter(c, entry - 0x38, game::exe::fn::other::rand, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x105);  // _rand
    edx = u32(s32(eax) >> 31);
    ecx = 5;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    edi = edx;
    enter(c, entry - 0x38, game::exe::fn::other::rand, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x114);  // _rand
    edx = u32(s32(eax) >> 31);
    ecx = 5;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    { const u32 left = ebp, right = 1, result = u32(left - right); ebp = result; zero = result == 0; }
    eax = memory<u32>(esi + edi * 4 + 0x44);
    ecx = memory<u32>(esi + edx * 4 + 0x44);
    memory<u32>(esi + edi * 4 + 0x44) = ecx;
    memory<u32>(esi + edx * 4 + 0x44) = eax;
    if (!zero) goto at5988F0;
    ecx = memory<u32>(esi + 0x340);
    enter(c, entry - 0x38, game::exe::fn::menu::stopMovie, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x13C);  // GuiMovie_Stop
    word3C = 1;
    word40 = 4;
    ecx = entry - 0x2C;
    word2C = ebp;
    word28 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x151);  // NativeString_Resize
    edi = word28;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebp = word2C;
    if (zero) goto at59895F;
    edx = ebp + 1;
    word3C = edx;
    word40 = game::exe::var::text::bik;  // ".bik"
    word44 = edi;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x16C);  // _memcpy
at59895F:
    eax = memory<u32>(esi + 0x58);
    ecx = memory<u32>(esi + eax * 4 + 0x44);
    word3C = ecx;
    ecx = entry - 0x14;
    word4 = 1;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x188);  // NativeString_FromInt
    word3C = eax;
    edx = game::exe::var::text::movies_FE_bg_0;
    ecx = entry - 0x1C;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x19C);  // NativeString_ConstructPrefixedHeader
    edx = entry - 0x2C;
    word3C = edx;
    ecx = entry - 0x24;
    word40 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x1B2);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x340);
    word3C = 0;
    word40 = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x40, game::exe::fn::hud::BSP_GuiMovie_SetSource, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x1C5);  // GuiMovie_SetSource
    eax = word20;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at5989D9;
    ecx = word24;
    word3C = 1;
    ecx += 1;
    word40 = ecx;
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x1E2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x1E9);  // SizedStoragePool_ReturnBlock
at5989D9:
    ecx = word18;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at5989FD;
    eax = word1C;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x206);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x20D);  // SizedStoragePool_ReturnBlock
at5989FD:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at598A21;
    eax = word14;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x22A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x231);  // SizedStoragePool_ReturnBlock
at598A21:
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at598A40;
    word3C = 1;
    ebp += 1;
    word40 = ebp;
    word44 = edi;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x249);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x250);  // SizedStoragePool_ReturnBlock
at598A40:
    ecx = memory<u32>(esi + 0x340);
    enter(c, entry - 0x38, game::exe::fn::guiMovie::start, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x25B);  // GuiMovie_Start
    eax = memory<u32>(game::exe::var::menu::menuState);
    { const u32 left = eax, right = 1, result = u32(left - right); zero = result == 0; }
    ebp = word38;
    if (!zero) goto at598A64;
    word38 = 0;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::hud::BSP_MainMenu_BuildTopLevelPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x26F);  // MainMenu_BuildTopLevelPage
    goto at598AF6;
at598A64:
    if (eax != 2) goto at598A75;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::hud::BSP_MainMenu_BuildSinglePlayerPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x280);  // MainMenu_BuildSinglePlayerPage
    goto at598AF6;
at598A75:
    if (eax != 3) goto at598A83;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::hud::BSP_MainMenu_BuildMultiplayerPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x291);  // MainMenu_BuildMultiplayerPage
    goto at598AF6;
at598A83:
    if (eax != 4) goto at598A92;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_MainMenuScreen_BuildMissionListPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x2A0);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598A92:
    if (eax != 5) goto at598AA1;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_MainMenuScreen_BuildMissionListPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x2AF);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598AA1:
    if (eax != 6) goto at598AB0;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_MainMenuScreen_BuildMissionListPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x2BE);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598AB0:
    if (eax != 7) goto at598ABF;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_MainMenuScreen_BuildMissionListPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x2CD);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598ABF:
    if (eax != 8) goto at598ACE;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_MainMenuScreen_BuildMissionListPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x2DC);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598ACE:
    if (eax != 9) goto at598ADC;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::mainMenu::buildMissionDetailPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x2EA);  // MainMenu_BuildMissionDetailPage
    goto at598AF6;
at598ADC:
    if (eax != 0xBu) goto at598AEA;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::hud::BSP_MainMenu_BuildTacticalLibraryPage, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x2F8);  // MainMenu_BuildTacticalLibraryPage
    goto at598AF6;
at598AEA:
    if (eax != 0xCu) goto at598AF6;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x306);  // MainMenu_BuildObjectiveRows
at598AF6:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x130) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0x184) = x0.u[0];
    memory<u32>(esi + 0x188) = x0.u[0];
    memory<u32>(esi + 0x18C) = x0.u[0];
    ecx = memory<u32>(game::exe::var::helpBar);
    word38 = 0;
    enter(c, entry - 0x38, game::exe::fn::hud::BSP_MainMenuCommandOwner_SetHelpVariant, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x33E);  // MainMenuCommandOwner_SetHelpVariant
    eax = memory<u32>(game::exe::var::menus::options);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = word34;
    esi = word30;
    if (zero) goto at598B47;
    if (memory<u32>(eax + 0x40) == 0) goto at598B47;
    ecx = memory<u32>(eax + 0x40);
    enter(c, entry - 0x2C, game::exe::fn::optionsScreen::syncProfileValues, game::exe::fn::hud::BSP_MainMenuScreen_Enter + 0x357);  // OptionsScreen_SyncProfileValues
at598B47:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_MainMenuScreen_Enter), "auto_menu", "MainMenuScreen_Enter", enter_5987F0},
};
const bool installed = install(rows);
}  // namespace
}
