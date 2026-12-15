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
    word8 = 0xC712D8u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word30 = esi;
    word34 = edi;
    esi = ecx;
    ecx = memory<u32>(0xE188A8u);
    edi = 0;
    word38 = edi;
    ecx += 0x1EF0u;
    memory<u32>(0xE198B0u) = edi;
    enter(c, entry - 0x38, 0x76FAD0u, 0x598826u);  // Session_SetMode
    eax = memory<u32>(0xE188A8u);
    word38 = 1;
    memory<u8>(eax + 0x218C) = u8(0);
    word3C = edi;
    ecx = entry - 0x2C;
    memory<u8>(esi + 0x2C4) = u8(0);
    memory<u8>(esi + 0x5C) = u8(0);
    word2C = edi;
    word28 = edi;
    enter(c, entry - 0x3C, 0x41DD40u, 0x598851u);  // NativeString_Resize
    eax = word28;
    if (eax == edi) goto at59886F;
    ecx = word2C;
    ecx += 1;
    word38 = ecx;
    word3C = 0xCE3A0Cu;
    word40 = eax;
    enter(c, entry - 0x40, 0xBF7680u, 0x59886Cu);  // _memcpy
at59886F:
    edx = entry - 0x2C;
    word38 = edx;
    word3C = edi;
    edx = 0;
    ecx = 0;
    word4 = edi;
    enter(c, entry - 0x3C, 0x518D60u, 0x598882u);  // FrontEndFrame_Select
    ecx = word28;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at5988A9;
    eax = word2C;
    word38 = 1;
    eax += 1;
    word3C = eax;
    word40 = ecx;
    enter(c, entry - 0x40, 0x419CC0u, 0x5988A2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x40, 0xBD1510u, 0x5988A9u);  // SizedStoragePool_ReturnBlock
at5988A9:
    word38 = ebp;
    word3C = edi;
    ecx = esi;
    enter(c, entry - 0x3C, 0x58D9E0u, 0x5988B2u);  // MainMenuScreen_BuildMissionMapIcons
    word3C = edi;
    enter(c, entry - 0x3C, 0xBF9886u, 0x5988B8u);  // __time64
    word40 = eax;
    enter(c, entry - 0x40, 0xBF98C2u, 0x5988BEu);  // LIBCRT_unmatched_00bf98c2
    memory<u32>(esi + 0x58) = edi;
    memory<u32>(esi + 0x44) = 1;
    memory<u32>(esi + 0x48) = 2;
    memory<u32>(esi + 0x4C) = 3;
    memory<u32>(esi + 0x50) = 4;
    memory<u32>(esi + 0x54) = 5;
    ebp = 0x14u;
at5988F0:
    enter(c, entry - 0x38, 0xBF98CFu, 0x5988F5u);  // _rand
    edx = u32(s32(eax) >> 31);
    ecx = 5;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    edi = edx;
    enter(c, entry - 0x38, 0xBF98CFu, 0x598904u);  // _rand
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
    enter(c, entry - 0x38, 0xAAC870u, 0x59892Cu);  // GuiMovie_Stop
    word3C = 1;
    word40 = 4;
    ecx = entry - 0x2C;
    word2C = ebp;
    word28 = ebp;
    enter(c, entry - 0x40, 0x41DD40u, 0x598941u);  // NativeString_Resize
    edi = word28;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebp = word2C;
    if (zero) goto at59895F;
    edx = ebp + 1;
    word3C = edx;
    word40 = 0xCEC130u;  // ".bik"
    word44 = edi;
    enter(c, entry - 0x44, 0xBF7680u, 0x59895Cu);  // _memcpy
at59895F:
    eax = memory<u32>(esi + 0x58);
    ecx = memory<u32>(esi + eax * 4 + 0x44);
    word3C = ecx;
    ecx = entry - 0x14;
    word4 = 1;
    enter(c, entry - 0x3C, 0x4260B0u, 0x598978u);  // NativeString_FromInt
    word3C = eax;
    edx = 0xCEF7C0u;
    ecx = entry - 0x1C;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x3C, 0x43C130u, 0x59898Cu);  // NativeString_ConstructPrefixedHeader
    edx = entry - 0x2C;
    word3C = edx;
    ecx = entry - 0x24;
    word40 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(3);
    enter(c, entry - 0x40, 0x4261A0u, 0x5989A2u);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x340);
    word3C = 0;
    word40 = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x40, 0xAAE320u, 0x5989B5u);  // GuiMovie_SetSource
    eax = word20;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at5989D9;
    ecx = word24;
    word3C = 1;
    ecx += 1;
    word40 = ecx;
    word44 = eax;
    enter(c, entry - 0x44, 0x419CC0u, 0x5989D2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, 0xBD1510u, 0x5989D9u);  // SizedStoragePool_ReturnBlock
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
    enter(c, entry - 0x44, 0x419CC0u, 0x5989F6u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, 0xBD1510u, 0x5989FDu);  // SizedStoragePool_ReturnBlock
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
    enter(c, entry - 0x44, 0x419CC0u, 0x598A1Au);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, 0xBD1510u, 0x598A21u);  // SizedStoragePool_ReturnBlock
at598A21:
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at598A40;
    word3C = 1;
    ebp += 1;
    word40 = ebp;
    word44 = edi;
    enter(c, entry - 0x44, 0x419CC0u, 0x598A39u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, 0xBD1510u, 0x598A40u);  // SizedStoragePool_ReturnBlock
at598A40:
    ecx = memory<u32>(esi + 0x340);
    enter(c, entry - 0x38, 0xAB0EB0u, 0x598A4Bu);  // GuiMovie_Start
    eax = memory<u32>(0xE08874u);
    { const u32 left = eax, right = 1, result = u32(left - right); zero = result == 0; }
    ebp = word38;
    if (!zero) goto at598A64;
    word38 = 0;
    ecx = esi;
    enter(c, entry - 0x38, 0x584AE0u, 0x598A5Fu);  // MainMenu_BuildTopLevelPage
    goto at598AF6;
at598A64:
    if (eax != 2) goto at598A75;
    ecx = esi;
    enter(c, entry - 0x34, 0x584F50u, 0x598A70u);  // MainMenu_BuildSinglePlayerPage
    goto at598AF6;
at598A75:
    if (eax != 3) goto at598A83;
    ecx = esi;
    enter(c, entry - 0x34, 0x5853C0u, 0x598A81u);  // MainMenu_BuildMultiplayerPage
    goto at598AF6;
at598A83:
    if (eax != 4) goto at598A92;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, 0x597870u, 0x598A90u);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598A92:
    if (eax != 5) goto at598AA1;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, 0x597870u, 0x598A9Fu);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598AA1:
    if (eax != 6) goto at598AB0;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, 0x597870u, 0x598AAEu);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598AB0:
    if (eax != 7) goto at598ABF;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, 0x597870u, 0x598ABDu);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598ABF:
    if (eax != 8) goto at598ACE;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, 0x597870u, 0x598ACCu);  // MainMenuScreen_BuildMissionListPage
    goto at598AF6;
at598ACE:
    if (eax != 9) goto at598ADC;
    ecx = esi;
    enter(c, entry - 0x34, 0x58C010u, 0x598ADAu);  // MainMenu_BuildMissionDetailPage
    goto at598AF6;
at598ADC:
    if (eax != 0xBu) goto at598AEA;
    ecx = esi;
    enter(c, entry - 0x34, 0x5886F0u, 0x598AE8u);  // MainMenu_BuildTacticalLibraryPage
    goto at598AF6;
at598AEA:
    if (eax != 0xCu) goto at598AF6;
    ecx = esi;
    enter(c, entry - 0x34, 0x594BF0u, 0x598AF6u);  // MainMenu_BuildObjectiveRows
at598AF6:
    { const u32 bits = memory<u32>(0xD7A24Cu); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x130) = x0.u[0];
    x0 = {};
    memory<u32>(esi + 0x184) = x0.u[0];
    memory<u32>(esi + 0x188) = x0.u[0];
    memory<u32>(esi + 0x18C) = x0.u[0];
    ecx = memory<u32>(0xE1930Cu);
    word38 = 0;
    enter(c, entry - 0x38, 0x549620u, 0x598B2Eu);  // MainMenuCommandOwner_SetHelpVariant
    eax = memory<u32>(0xE198B8u);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = word34;
    esi = word30;
    if (zero) goto at598B47;
    if (memory<u32>(eax + 0x40) == 0) goto at598B47;
    ecx = memory<u32>(eax + 0x40);
    enter(c, entry - 0x2C, 0x5F6EF0u, 0x598B47u);  // OptionsScreen_SyncProfileValues
at598B47:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x5987F0, "auto_menu", "MainMenuScreen_Enter", enter_5987F0},
};
const bool installed = install(rows);
}  // namespace
}
