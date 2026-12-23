// xmenu5f7050b_01.cpp (5F7310 OptionsScreen_Update by hand 22.12: one line, Back on our options pages 8 / 9 / 10) - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5f7050b_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5f7050b {
namespace {
// 5F7050
// to be polished: plain form, because: plain form asked for
void enter_5F7050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_OptionsScreen_ConfirmChanges;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    setLow(eax, part<u8>(arg1, 0));
    { const u8 left = memory<u8>(game::exe::var::data::gamepadPresent), right = 0, result = u8(left - right); zero = result == 0; }
    word30 = esi;
    esi = ecx;
    if (!zero) goto at5F7089;
    if (memory<u8>(esi + 0x252) != 0) goto at5F7096;
    if (u8(eax) == 0) goto at5F72DA;
at5F7089:
    if (memory<u8>(esi + 0x252) == 0) goto at5F715B;
at5F7096:
    word34 = game::exe::var::strings::empty;
    ecx = entry - 0x24;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x54);  // NativeString_Assign
    word34 = game::exe::var::text::FE_xbox_xsm_dlcchanged;  // "FE_xbox.xsm_dlcchanged"
    ecx = entry - 0x2C;
    word4 = 0;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x6A);  // NativeString_Assign
    word34 = 1;
    ecx = (entry - 0x3C);
    arg1 = (entry - 0x3C);
    word40 = game::exe::var::strings::empty;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x84);  // NativeString_Assign
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x3C, game::exe::fn::mission::promptScreen, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x8E);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    word40 = 0;
    word44 = ecx;
    part<float>(word44, 0) = float(fpu.pop());
    ecx = entry - 0x24;
    word48 = ecx;
    word4C = 0;
    word50 = game::exe::fn::other::BSP_PromptResult_OptionsApply_005f6fb0;
    word54 = 1;
    edx = entry - 0x2C;
    word58 = edx;
    word5C = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x5C, game::exe::fn::menuPromptScreen::raise, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0xB7);  // MenuPromptScreen_Raise
    eax = word28;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at5F712B;
    ecx = word2C;
    word34 = 1;
    ecx += 1;
    word38 = ecx;
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0xD4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0xDB);  // SizedStoragePool_ReturnBlock
at5F712B:
    ecx = word20;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at5F72E1;
    eax = word24;
at5F7143:
    word34 = 1;
    eax += 1;
    word38 = eax;
    word3C = ecx;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0xFF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x106);  // SizedStoragePool_ReturnBlock
    goto at5F72E1;
at5F715B:
    if (u8(eax) != 0) goto at5F7228;
    ecx = memory<u32>(game::exe::var::users);
    enter(c, entry - 0x30, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x11E);  // XenonSystemManager_HasSelectedUser
    if (u8(eax) == 0) goto at5F72DA;
    word34 = game::exe::var::strings::empty;
    ecx = entry - 0x2C;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x134);  // NativeString_Assign
    word34 = game::exe::var::text::FE_xbox_xsm_saveconfirm;  // "FE_xbox.xsm_saveconfirm"
    ecx = entry - 0x24;
    word4 = 3;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x14A);  // NativeString_Assign
    word34 = 1;
    ecx = (entry - 0x3C);
    arg1 = (entry - 0x3C);
    word40 = game::exe::var::strings::empty;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x164);  // NativeString_Assign
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x3C, game::exe::fn::mission::promptScreen, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x16E);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    word40 = 0;
    word44 = ecx;
    part<float>(word44, 0) = float(fpu.pop());
    ecx = entry - 0x2C;
    word48 = ecx;
    word4C = 0;
    word50 = game::exe::fn::other::BSP_PromptResult_OptionsApply_005f6fb0;
    word54 = 1;
    edx = entry - 0x24;
    word58 = edx;
    word5C = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x5C, game::exe::fn::menuPromptScreen::raise, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x197);  // MenuPromptScreen_Raise
    eax = word20;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at5F720B;
    ecx = word24;
    word34 = 1;
    ecx += 1;
    word38 = ecx;
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x1B4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x1BB);  // SizedStoragePool_ReturnBlock
at5F720B:
    ecx = word28;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at5F72E1;
    eax = word2C;
    goto at5F7143;
at5F7228:
    word34 = game::exe::var::strings::empty;
    ecx = entry - 0x14;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x1E6);  // NativeString_Assign
    word34 = game::exe::var::text::FE_opt_vid_res_confirm;  // "FE.opt_vid_res_confirm"
    ecx = entry - 0x1C;
    word4 = 6;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x1FC);  // NativeString_Assign
    word34 = 1;
    ecx = (entry - 0x3C);
    arg1 = (entry - 0x3C);
    word40 = game::exe::var::text::ResolutionRevertTimer;  // "ResolutionRevertTimer"
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x216);  // NativeString_Assign
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x3C, game::exe::fn::mission::promptScreen, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x220);  // MenuPromptScreen_GetSingleton
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE5380));
    word40 = 0;
    word44 = ecx;
    part<float>(word44, 0) = float(fpu.pop());
    ecx = entry - 0x14;
    word48 = ecx;
    word4C = 0;
    word50 = game::exe::fn::other::BSP_PromptResult_VideoConfirm;
    word54 = 1;
    edx = entry - 0x1C;
    word58 = edx;
    word5C = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x5C, game::exe::fn::menuPromptScreen::raise, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x24D);  // MenuPromptScreen_Raise
    eax = word18;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at5F72C1;
    ecx = word1C;
    word34 = 1;
    ecx += 1;
    word38 = ecx;
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x26A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x271);  // SizedStoragePool_ReturnBlock
at5F72C1:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at5F72E1;
    eax = word14;
    goto at5F7143;
at5F72DA:
    ecx = esi;
    enter(c, entry - 0x30, game::exe::fn::optionsScreen::commitSettings, game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges + 0x291);  // OptionsScreen_CommitSettings
at5F72E1:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    ecx = wordC;
    memory<u32>(esi + 0x260) = x0.u[0];
    memory<u32>(x32::g_fs) = ecx;
    esi = word30;
    c.esp = entry + 8; return;
}

// 5F7310
// to be polished: plain form, because: plain form asked for
void enter_5F7310(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    eax = memory<u32>(x32::g_fs);
    fpu.push(memory<float>(ebp + 8));
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_OptionsScreen_Update);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x68u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    { const u8 left = memory<u8>(esi + 0x264), right = 0, result = u8(left - right); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x268));
    push(c, edi);
    memory<float>(esi + 0x268) = float(fpu.pop());
    if (zero) goto at5F73C4;
    ecx = memory<u32>(esi + 0x10);
    { const u32 left = ecx, right = 0x3E5u, result = u32(left - right); zero = result == 0; }
    eax = esi + 0x10;
    if (zero) goto at5F73C4;
    push(c, 1);
    push(c, 0);
    push(c, eax);
    memory<u8>(esi + 0x264) = u8(0);
    enter(c, esp, game::exe::fn::network::fn_A4D42E, game::exe::fn::other::BSP_OptionsScreen_Update + 0x5A);
    if (eax != 0) goto at5F73C4;
    edx = esi + 0x48;
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_Utf16Char_SanitizeForName, game::exe::fn::other::BSP_OptionsScreen_Update + 0x69);  // Utf16Char_SanitizeForName
    if (u8(eax) != 0) goto at5F74C1;
    eax = esi + 0x4A;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_Utf16Char_SanitizeForName, game::exe::fn::other::BSP_OptionsScreen_Update + 0x7C);  // Utf16Char_SanitizeForName
    if (u8(eax) != 0) goto at5F74C1;
    ecx = esi + 0x4C;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_Utf16Char_SanitizeForName, game::exe::fn::other::BSP_OptionsScreen_Update + 0x8F);  // Utf16Char_SanitizeForName
    if (u8(eax) != 0) goto at5F74C1;
    x0 = {};
    ecx = esi;
    memory<u32>(esi + 0x268) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_ResetLanguageState, game::exe::fn::other::BSP_OptionsScreen_Update + 0xA9);  // OptionsScreen_ResetLanguageState
    ecx = memory<u32>(game::exe::var::menu::pleaseWait);
    enter(c, esp, game::exe::fn::other::BSP_FrontEndScreen_MarkVisibleAndRefresh, game::exe::fn::other::BSP_OptionsScreen_Update + 0xB4);  // FrontEndScreen_MarkVisibleAndRefresh
at5F73C4:
    edi |= 0xFFFFFFFFu;
at5F73C7:
    if (memory<u8>(esi + 0x265) == 0) goto at5F7859;
    eax = memory<u32>(esi + 0x2C);
    if (eax == 0x3E5u) goto at5F7859;
    push(c, 1);
    push(c, 0);
    ecx = esi + 0x10;
    push(c, ecx);
    memory<u8>(esi + 0x265) = u8(0);
    enter(c, esp, game::exe::fn::network::fn_A4D42E, game::exe::fn::other::BSP_OptionsScreen_Update + 0xE6);
    if (eax != 0) goto at5F7859;
    edx = memory<u32>(esi + 0x26C);
    eax = memory<u32>(edx + 2);
    if (eax != 0) goto at5F759B;
    { const u32 bits = memory<u32>(esi + 0x268); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE38B8))) goto at5F758F;
    eax = memory<u32>(game::exe::var::menu::pleaseWait);
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x4C;
    memory<u8>(eax + 4) = u8(0);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x12B);  // NativeString_Assign
    push(c, game::exe::var::text::FE_clantag_verto);  // "FE.clantag_verto"
    ecx = esp + 0x44;
    memory<u32>(esp + 0x80) = 4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x144);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    setLow(ebx, 5);
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x162);  // NativeString_Assign
    memory<u8>(esp + 0x88) = u8(6);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::other::BSP_OptionsScreen_Update + 0x16F);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x5C;
    push(c, ecx);
    push(c, 0);
    push(c, game::exe::fn::menu::fn_5EF4F0);
    push(c, 2);
    edx = esp + 0x64;
    push(c, edx);
    push(c, 2);
    ecx = eax;
    memory<u8>(esp + 0xA8) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::other::BSP_OptionsScreen_Update + 0x19A);  // MenuPromptScreen_Raise
    ecx = esp + 0x40;
    memory<u8>(esp + 0x7C) = u8(4);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_OptionsScreen_Update + 0x1A8);  // NativeString_DestroyStorage
    ecx = esp + 0x48;
    goto at5F7850;
at5F74C1:
    push(c, game::exe::var::text::fe_clantag_chars);  // "fe.clantag_chars"
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x1BF);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    push(c, game::exe::var::strings::empty);
    memory<u32>(esp + 0x8C) = 0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x1DF);  // NativeString_Assign
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x8C) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x1F5);  // NativeString_Assign
    edi = eax;
    memory<u8>(esp + 0x88) = u8(2);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::other::BSP_OptionsScreen_Update + 0x204);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x24;
    push(c, edx);
    push(c, 0);
    push(c, game::exe::fn::other::BSP_PromptResult_OptionsDefaults_005efcb0);
    push(c, 2);
    push(c, edi);
    push(c, 2);
    ecx = eax;
    memory<u8>(esp + 0xA8) = u8(3);
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::other::BSP_OptionsScreen_Update + 0x22C);  // MenuPromptScreen_Raise
    eax = memory<u32>(esp + 0x3C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0);
    if (zero) goto at5F7560;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_OptionsScreen_Update + 0x249);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_OptionsScreen_Update + 0x250);  // SizedStoragePool_ReturnBlock
at5F7560:
    ecx = memory<u32>(esp + 0x14);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at5F73C7;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_OptionsScreen_Update + 0x273);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_OptionsScreen_Update + 0x27A);  // SizedStoragePool_ReturnBlock
    goto at5F73C7;
at5F758F:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_ResetLanguageState, game::exe::fn::other::BSP_OptionsScreen_Update + 0x286);  // OptionsScreen_ResetLanguageState
    goto at5F7859;
at5F759B:
    if (memory<u32>(eax) != 0) goto at5F77B8;
    eax = esi + 0x48;
    push(c, eax);
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, game::exe::fn::other::BSP_OptionsScreen_Update + 0x2A1);  // NativeString_ConstructFromWideLowBytes
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esi + 0x18C;
    memory<u32>(esp + 0x80) = 7;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignHeader, game::exe::fn::other::BSP_OptionsScreen_Update + 0x2BC);  // NativeString_AssignHeader
    ecx = esp + 0x50;
    memory<u32>(esp + 0x7C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_OptionsScreen_Update + 0x2C9);  // NativeString_DestroyStorage
    if (memory<u8>(game::exe::var::data::gamepadPresent) != 0) goto at5F75EF;
    if (memory<u8>(esi + 0x252) == 0) goto at5F7792;
at5F75EF:
    if (memory<u8>(esi + 0x252) == 0) goto at5F76C9;
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x2FA);  // NativeString_Assign
    push(c, game::exe::var::text::FE_xbox_xsm_dlcchanged);  // "FE_xbox.xsm_dlcchanged"
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x80) = 8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x313);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    setLow(ebx, 9);
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x331);  // NativeString_Assign
    memory<u8>(esp + 0x88) = u8(0xAu);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::other::BSP_OptionsScreen_Update + 0x33E);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x34;
    push(c, edx);
    push(c, 0);
    push(c, game::exe::fn::other::BSP_PromptResult_OptionsApply_005f6fb0);
    push(c, 1);
    ecx = esp + 0x3C;
    push(c, ecx);
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0xA8) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::other::BSP_OptionsScreen_Update + 0x369);  // MenuPromptScreen_Raise
    eax = memory<u32>(esp + 0x1C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(8);
    if (zero) goto at5F769D;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_OptionsScreen_Update + 0x386);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_OptionsScreen_Update + 0x38D);  // SizedStoragePool_ReturnBlock
at5F769D:
    ecx = memory<u32>(esp + 0x24);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at5F7799;
    eax = memory<u32>(esp + 0x20);
at5F76B1:
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_OptionsScreen_Update + 0x3AD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_OptionsScreen_Update + 0x3B4);  // SizedStoragePool_ReturnBlock
    goto at5F7799;
at5F76C9:
    ecx = memory<u32>(game::exe::var::users);
    enter(c, esp, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, game::exe::fn::other::BSP_OptionsScreen_Update + 0x3C4);  // XenonSystemManager_HasSelectedUser
    if (u8(eax) == 0) goto at5F7792;
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x3DA);  // NativeString_Assign
    push(c, game::exe::var::text::FE_xbox_xsm_saveconfirm);  // "FE_xbox.xsm_saveconfirm"
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x80) = 0xBu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x3F3);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    setLow(ebx, 0xCu);
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x411);  // NativeString_Assign
    memory<u8>(esp + 0x88) = u8(0xDu);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::other::BSP_OptionsScreen_Update + 0x41E);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x44;
    push(c, edx);
    push(c, 0);
    push(c, game::exe::fn::other::BSP_PromptResult_OptionsApply_005f6fb0);
    push(c, 1);
    ecx = esp + 0x4C;
    push(c, ecx);
    push(c, 0);
    ecx = eax;
    memory<u8>(esp + 0xA8) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::other::BSP_OptionsScreen_Update + 0x449);  // MenuPromptScreen_Raise
    eax = memory<u32>(esp + 0x2C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x7C) = u8(0xBu);
    if (zero) goto at5F777D;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_OptionsScreen_Update + 0x466);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_OptionsScreen_Update + 0x46D);  // SizedStoragePool_ReturnBlock
at5F777D:
    ecx = memory<u32>(esp + 0x34);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x7C) = edi;
    if (zero) goto at5F7799;
    eax = memory<u32>(esp + 0x30);
    goto at5F76B1;
at5F7792:
    ecx = esi;
    enter(c, esp, game::exe::fn::optionsScreen::commitSettings, game::exe::fn::other::BSP_OptionsScreen_Update + 0x489);  // OptionsScreen_CommitSettings
at5F7799:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x260) = x0.u[0];
    edx = memory<u32>(game::exe::var::menu::pleaseWait);
    memory<u8>(edx + 4) = u8(0);
    goto at5F7859;
at5F77B8:
    eax = memory<u32>(game::exe::var::menu::pleaseWait);
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x64;
    memory<u8>(eax + 4) = u8(0);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x4BF);  // NativeString_Assign
    push(c, game::exe::var::text::fe_clantag_filter);  // "fe.clantag_filter"
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x80) = 0x11u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x4D8);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    setLow(ebx, 0x12u);
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_OptionsScreen_Update + 0x4F6);  // NativeString_Assign
    memory<u8>(esp + 0x88) = u8(0x13u);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::other::BSP_OptionsScreen_Update + 0x503);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x74;
    push(c, ecx);
    push(c, 0);
    push(c, game::exe::fn::other::BSP_PromptResult_OptionsDefaults_005efcd0);
    push(c, 2);
    edx = esp + 0x7C;
    push(c, edx);
    push(c, 2);
    ecx = eax;
    memory<u8>(esp + 0xA8) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::other::BSP_OptionsScreen_Update + 0x52E);  // MenuPromptScreen_Raise
    ecx = esp + 0x58;
    memory<u8>(esp + 0x7C) = u8(0x11u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_OptionsScreen_Update + 0x53C);  // NativeString_DestroyStorage
    ecx = esp + 0x60;
at5F7850:
    memory<u32>(esp + 0x7C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_OptionsScreen_Update + 0x549);  // NativeString_DestroyStorage
at5F7859:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x4Bu);
    enter(c, esp, game::exe::fn::input::actionRepeats, game::exe::fn::other::BSP_OptionsScreen_Update + 0x556);  // FrontEnd_ActionEdgeOrRepeat
    if (u8(eax) == 0) goto at5F78DE;
    eax = memory<u32>(game::exe::var::menu::pleaseWait);
    if (memory<u8>(eax + 4) == 0) goto at5F78DE;
    edi = esi + 0x2C;
    push(c, edi);
    memory<u8>(eax + 4) = u8(0);
    enter(c, esp, game::exe::fn::network::fn_A4D416, game::exe::fn::other::BSP_OptionsScreen_Update + 0x572);
    ebx = esi + 0x10;
    push(c, ebx);
    enter(c, esp, game::exe::fn::network::fn_A4D416, game::exe::fn::other::BSP_OptionsScreen_Update + 0x57B);
    eax = memory<u32>(esi + 0x70);
    ecx = memory<u32>(esi + 0x26C);
    push(c, eax);
    push(c, 0);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memset, game::exe::fn::other::BSP_OptionsScreen_Update + 0x58D);  // _memset
    esp += 0xCu;
    eax = 0;
    memory<u32>(edi) = eax;
    memory<u32>(edi + 4) = eax;
    memory<u32>(edi + 8) = eax;
    memory<u32>(edi + 0xC) = eax;
    memory<u32>(edi + 0x10) = eax;
    memory<u32>(edi + 0x14) = eax;
    memory<u32>(edi + 0x18) = eax;
    memory<u32>(ebx) = eax;
    memory<u32>(ebx + 4) = eax;
    memory<u32>(ebx + 8) = eax;
    memory<u32>(ebx + 0xC) = eax;
    memory<u32>(ebx + 0x10) = eax;
    memory<u32>(ebx + 0x14) = eax;
    memory<u32>(ebx + 0x18) = eax;
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at5F78DE:
    eax = memory<u32>(game::exe::var::menus::main);
    if (eax == 0) goto at5F791C;
    if (memory<u32>(eax + 0x50) == 0) goto at5F791C;
    fpu.push(memory<float>(esi + 0x100));
    push(c, ecx);
    ecx = memory<u32>(eax + 0x50);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::files::BSP_SoundStream_SetGain, game::exe::fn::other::BSP_OptionsScreen_Update + 0x5F7);  // SoundStream_SetGain
    edx = memory<u32>(game::exe::var::menus::main);
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = memory<u32>(edx + 0x50);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::files::BSP_SoundStream_Update, game::exe::fn::other::BSP_OptionsScreen_Update + 0x60C);  // SoundStream_Update
at5F791C:
    { const u32 bits = memory<u32>(esi + 0x260); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at5F79A5;
    eax = memory<u32>(game::exe::var::theGame);
    fpu.push(memory<float>(eax + 0x21EC));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEB690));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5F7957;
    { const u32 bits = memory<u32>(esp + 0xC); x1 = {}; x1.u[0] = bits; }
    goto at5F795F;
at5F7957:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3DB8); x1 = {}; x1.u[0] = bits; }
at5F795F:
    fpu.push(memory<float>(esi + 0x260));
    memory<u32>(esp + 0xC) = x1.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0xC));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    memory<float>(esi + 0x260) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5F7BE1;
    memory<u32>(esi + 0x260) = x0.u[0];
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at5F79A5:
    eax = memory<u32>(game::exe::var::data::optionsPage);
    eax += 0xFFFFFFFFu;
    if (eax > 6) goto at5F79E4;
    switch (eax) {
    case 0: goto at5F79B9;
    case 1: goto at5F79D4;
    case 2: goto at5F79DD;
    case 3: goto at5F79C2;
    case 4: case 5: goto at5F79E4;
    case 6: goto at5F79CB;
    case 7: goto at5F7A0D;
    case 8: goto at5F7A28;
    case 9: goto at5F7A2F;
    default: x32::trap(c, game::exe::fn::other::BSP_OptionsScreen_Update + 0x6A2); return;
    }
at5F79B9:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_RefreshGameRows, game::exe::fn::other::BSP_OptionsScreen_Update + 0x6B0);  // OptionsScreen_RefreshGameRows
    goto at5F79E4;
at5F79C2:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_RefreshControlRows, game::exe::fn::other::BSP_OptionsScreen_Update + 0x6B9);  // OptionsScreen_RefreshControlRows
    goto at5F79E4;
at5F79CB:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_RefreshContentRows, game::exe::fn::other::BSP_OptionsScreen_Update + 0x6C2);  // OptionsScreen_RefreshContentRows
    goto at5F79E4;
at5F79D4:
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_OptionsScreen_RefreshAudioRows, game::exe::fn::other::BSP_OptionsScreen_Update + 0x6CB);  // OptionsScreen_RefreshAudioRows
    goto at5F79E4;
at5F79DD:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_RefreshVideoRows, game::exe::fn::other::BSP_OptionsScreen_Update + 0x6D4);  // OptionsScreen_RefreshVideoRows
at5F79E4:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x4Bu);
    enter(c, esp, game::exe::fn::input::actionRepeats, game::exe::fn::other::BSP_OptionsScreen_Update + 0x6E1);  // FrontEnd_ActionEdgeOrRepeat
    if (u8(eax) == 0) goto at5F7A2F;
    eax = memory<u32>(game::exe::var::data::optionsPage);
    if (eax >= 8u && eax <= 10u) goto at5F7A28;   // by hand 22.12: Back on our pages (menu/options/video_page.h) returns to the list (the game's table stops at 7)
    if (eax > 7) goto at5F7A2F;
    ecx = memory<u8>(eax + game::exe::fn::other::BSP_OptionsScreen_Update + 0x910);
    switch (ecx) {
    case 0: goto at5F7A0D;
    case 1: goto at5F7A28;
    case 2: goto at5F7A2F;
    default: x32::trap(c, game::exe::fn::other::BSP_OptionsScreen_Update + 0x6F6); return;
    }
at5F7A0D:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_OptionsScreen_LeaveToMainMenu, game::exe::fn::other::BSP_OptionsScreen_Update + 0x704);  // OptionsScreen_LeaveToMainMenu
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at5F7A28:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_ReturnToList, game::exe::fn::other::BSP_OptionsScreen_Update + 0x71F);  // OptionsScreen_ReturnToList
at5F7A2F:
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x50u);
    enter(c, esp, game::exe::fn::input::actionRepeats, game::exe::fn::other::BSP_OptionsScreen_Update + 0x72C);  // FrontEnd_ActionEdgeOrRepeat
    if (u8(eax) == 0) goto at5F7AA7;
    edx = memory<u32>(game::exe::var::data::optionsPage);
    edx += 0xFFFFFFFFu;
    if (edx > 3) goto at5F7AA7;
    ecx = memory<u32>(esi + 0x8C);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::other::BSP_OptionsScreen_Update + 0x74B);  // GuiWidget_CloneSubtree
    edi = eax;
    push(c, u32(-89));
    ecx = esp + 0x6C;
    memory<u32>(esp + 0x10) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructByte, game::exe::fn::other::BSP_OptionsScreen_Update + 0x75C);  // NativeString_ConstructByte
    push(c, 1);
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x84) = 0x14u;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_OptionsScreen_Update + 0x771);  // GuiText_SetLocalisedSource
    ecx = esp + 0x68;
    memory<u32>(esp + 0x7C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_OptionsScreen_Update + 0x782);  // NativeString_DestroyStorage
    eax = memory<u32>(esi + 0xC);
    edx = memory<u32>(eax + 4);
    ecx = esi + 0xC;
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::other::BSP_OptionsScreen_Update + 0x78E);
    ecx = esp + 0xC;
    enter(c, esp, game::exe::fn::menu::fn_59BEB0, game::exe::fn::other::BSP_OptionsScreen_Update + 0x797);
at5F7AA7:
    if (memory<u8>(game::exe::var::data::gamepadPresent) == 0) goto at5F7B07;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x4Fu);
    enter(c, esp, game::exe::fn::input::actionRepeats, game::exe::fn::other::BSP_OptionsScreen_Update + 0x7AD);  // FrontEnd_ActionEdgeOrRepeat
    if (u8(eax) == 0) goto at5F7B07;
    if (memory<u32>(game::exe::var::data::optionsPage) != 4) goto at5F7B07;
    eax = memory<u8>(esi + 0x118);
    ecx = memory<u8>(esi + 0x11B);
    edx = memory<u8>(esi + 0x11A);
    push(c, eax);
    eax = memory<u8>(esi + 0x119);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::menus::options);
    ecx = memory<u32>(ecx + 0x44);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::weapons::BSP_ControlLayoutScreen_SetPayload, game::exe::fn::other::BSP_OptionsScreen_Update + 0x7E8);  // ControlLayoutScreen_SetPayload
    ecx = memory<u32>(game::exe::var::menus::options);
    push(c, 0);
    push(c, 0xDu);
    enter(c, esp, game::exe::fn::screen::open, game::exe::fn::other::BSP_OptionsScreen_Update + 0x7F7);  // FrontEndManager_PushInterfaceRequest
at5F7B07:
    edx = memory<u32>(esi + 0x88);
    if (memory<u8>(edx + 0x85) == 0) goto at5F7B4D;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x4Cu);
    enter(c, esp, game::exe::fn::input::actionRepeats, game::exe::fn::other::BSP_OptionsScreen_Update + 0x813);  // FrontEnd_ActionEdgeOrRepeat
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0x4Du);
    setLow(ebx, u8(eax));
    enter(c, esp, game::exe::fn::input::actionRepeats, game::exe::fn::other::BSP_OptionsScreen_Update + 0x822);  // FrontEnd_ActionEdgeOrRepeat
    if (u8(ebx) != 0) goto at5F7B3A;
    if (u8(eax) == 0) goto at5F7B4D;
at5F7B3A:
    eax = 0;
    setLow(eax, (u8(ebx) == 0) ? 1 : 0);
    ecx = esi;
    eax = eax + eax - 1;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_AdjustFocusedValue, game::exe::fn::other::BSP_OptionsScreen_Update + 0x83D);  // OptionsScreen_AdjustFocusedValue
at5F7B4D:
    if (memory<u8>(esi + 0x251) == 0) goto at5F7BE1;
    eax = memory<u32>(game::exe::var::data::optionsPage);
    eax += 0xFFFFFFFFu;
    if (eax > 3) goto at5F7BDA;
    switch (eax) {
    case 0: goto at5F7B6E;
    case 1: goto at5F7B89;
    case 2: goto at5F7BA4;
    case 3: goto at5F7BBF;
    default: x32::trap(c, game::exe::fn::other::BSP_OptionsScreen_Update + 0x857); return;
    }
at5F7B6E:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_BuildGamePage, game::exe::fn::other::BSP_OptionsScreen_Update + 0x865);  // OptionsScreen_BuildGamePage
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at5F7B89:
    ecx = esi;
    enter(c, esp, game::exe::fn::sound::BSP_OptionsScreen_BuildAudioPage, game::exe::fn::other::BSP_OptionsScreen_Update + 0x880);  // OptionsScreen_BuildAudioPage
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at5F7BA4:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_BuildVideoPage, game::exe::fn::other::BSP_OptionsScreen_Update + 0x89B);  // OptionsScreen_BuildVideoPage
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at5F7BBF:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_OptionsScreen_BuildControlPage, game::exe::fn::other::BSP_OptionsScreen_Update + 0x8B6);  // OptionsScreen_BuildControlPage
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at5F7BDA:
    memory<u8>(esi + 0x251) = u8(0);
at5F7BE1:
    ecx = memory<u32>(esp + 0x74);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges), "auto_menu", "OptionsScreen_ConfirmChanges", enter_5F7050},
    {s32(game::exe::fn::other::BSP_OptionsScreen_Update), "auto_menu", "OptionsScreen_Update", enter_5F7310},
};
const bool installed = install(rows);
}  // namespace
}
