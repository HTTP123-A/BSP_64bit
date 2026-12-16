// xmenu43bc30b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu43bc30b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu43bc30b {
namespace {
// 43BC30
// to be polished: plain form, because: plain form asked for
void enter_43BC30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word18 = memory<u32>(entry - 0x18), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MainMenu_BuildLocalizedDate;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word30 = ebp;
    word34 = esi;
    word38 = edi;
    ebp = ecx;
    word3C = 0x80u;
    ecx = entry - 0x1C;
    edi = edx;
    word28 = ebp;
    word2C = 0;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_FixedStringBuilder_Construct, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x39);  // FixedStringBuilder_Construct
    ecx = game::exe::var::settingsObject;
    word4 = 1;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_GameSettings_GetLanguageName, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x4B);  // GameSettings_GetLanguageName
    word3C = eax;
    ecx = entry - 0x24;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x55);  // NativeString_Assign
    esi = word20;
    { const u32 result = u32(esi); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at43BCAD;
    word3C = game::exe::var::text::french;  // "french"
    word40 = esi;
    enter(c, entry - 0x40, game::exe::fn::other::stricmp, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x6D);  // __stricmp
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto at43BD4D;
at43BCAD:
    word3C = game::exe::var::text::italian;  // "italian"
    ecx = entry - 0x24;
    enter(c, entry - 0x3C, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x8B);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) != 0) goto at43BD4D;
    word3C = game::exe::var::text::spanish;  // "spanish"
    ecx = entry - 0x24;
    enter(c, entry - 0x3C, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0xA1);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at43BCEE;
    eax = arg1;
    ecx = memory<u32>(eax * 4 + game::exe::var::data::data_E08100);
    word3C = edi;
    word40 = game::exe::var::text::de;  // "| |.de |"
    word44 = ecx;
    word48 = game::exe::var::text::de;  // "| |.de |"
    goto at43BD64;
at43BCEE:
    word3C = game::exe::var::text::german;  // "german"
    ecx = entry - 0x24;
    enter(c, entry - 0x3C, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0xCC);  // NativeString_EqualsCStringInsensitive
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    word3C = edi;
    if (zero) goto at43BD19;
    eax = arg1;
    ecx = memory<u32>(eax * 4 + game::exe::var::data::data_E08100);
    word40 = game::exe::var::rdata::rdata_CE4304;
    word44 = ecx;
    word48 = game::exe::var::rdata::rdata_CE4300;  // ". |"
    goto at43BD64;
at43BD19:
    eax = arg2;
    ecx = arg1;
    edx = memory<u32>(ecx * 4 + game::exe::var::data::data_E08100);
    word40 = game::exe::var::rdata::rdata_CE42FC;
    word44 = eax;
    word48 = game::exe::var::rdata::rdata_CE4304;
    word4C = edx;
    ecx = entry - 0x1C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_FixedStringBuilder_AppendCString, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x10D);  // FixedStringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_FixedStringBuilder_AppendCString, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x114);  // FixedStringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_FixedStringBuilder_AppendInteger, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x11B);  // FixedStringBuilder_AppendInteger
    goto at43BD80;
at43BD4D:
    eax = arg1;
    ecx = memory<u32>(eax * 4 + game::exe::var::data::data_E08100);
    word3C = edi;
    word40 = game::exe::var::rdata::rdata_CE42F8;  // "|. "
    word44 = ecx;
    word48 = game::exe::var::rdata::rdata_CE42F4;  // "| |"
at43BD64:
    edx = arg2;
    word4C = edx;
    ecx = entry - 0x1C;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_FixedStringBuilder_AppendInteger, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x142);  // FixedStringBuilder_AppendInteger
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_FixedStringBuilder_AppendCString, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x149);  // FixedStringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_FixedStringBuilder_AppendCString, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x150);  // FixedStringBuilder_AppendCString
at43BD80:
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_FixedStringBuilder_AppendCString, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x157);  // FixedStringBuilder_AppendCString
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_FixedStringBuilder_AppendInteger, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x15E);  // FixedStringBuilder_AppendInteger
    eax = word18;
    word3C = eax;
    ecx = ebp;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x16A);  // NativeString_Assign
    { const u32 result = u32(esi); zero = result == 0; }
    word2C = 1;
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at43BDC2;
    eax = word24;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = esi;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x18B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x192);  // SizedStoragePool_ReturnBlock
at43BDC2:
    ecx = entry - 0x1C;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x38, game::exe::fn::other::BSP_FixedStringBuilder_Destruct, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate + 0x1A0);  // FixedStringBuilder_Destruct
    ecx = wordC;
    edi = word38;
    esi = word34;
    eax = ebp;
    ebp = word30;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate), "auto_menu", "MainMenu_BuildLocalizedDate", enter_43BC30},
};
const bool installed = install(rows);
}  // namespace
}
