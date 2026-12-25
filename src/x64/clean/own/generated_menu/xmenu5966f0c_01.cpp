// xmenu5966f0c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5966f0c_calls.h"
#include "../auto/plain_support.h"
namespace ultra { void Log(const char*, ...); }

namespace game::xmenu5966f0c {
namespace {
// B20.9 trainrow (22/12, CHUA THU trong game): the Single Player page (state 2) has a 7th row, key 6 "Training" (gui hints_loading_menu.h
// kSinglePlayerKeys). The help texts E08808 of the exe are 6: the 7th word there is the next table ("FE_pc.main_live"). Row in changes/menu_clean.tsv.
constexpr u32 kTrainingRowKey = 6;
const char kTrainingHelp[] = "FE.main_training_help";
constexpr u32 kPostWarRowKey = 7;                                        // B20.10 pwrow: key 7 "Post-War Campaign"
const char kPostWarHelp[] = "FE.main_postwar_help";

// B20.11b dlcmap (23.12): the map widget whose "mission_mappoint_<n>_Icon" / "mission_mapflag_<n>_Icon" this listener looks up, by page
// (menu state 4..8), as an offset from the listener (esi = screen + 8, so listener + 0x314 = screen + 0x31C). The exe used the MAIN campaign
// maps for the side campaign pages too (state 6 -> listener + 0x30C, state 7 -> + 0x308), but 58D9E0 clones the icons of group 3 into
// screen + 0x31C and of group 4 into screen + 0x318, and 597870 / 5993A0 show those maps on pages 6 / 7. With more missions in a side group
// than in its main campaign (B20.10/11: group 4 has 35, group 2 30) findChild gave 0 for icon 31 and the next line read address 0:
// the owner's crash on opening "Side Missions - Allies". Checked with the data by tools/checks/menu_maps.py (it reads this table).
constexpr u32 kPageMapOffset[9] = {0, 0, 0, 0, 0x30C, 0x308, 0x314, 0x310, 0x318};   // MENU_MAPS: state 4 IJN, 5 USN, 6 IJN side, 7 USN side, 8 page 8
u32 g_missingIcons = 0;                                                 // icons not found (logged, at most 8 lines)
void noteMissingIcon(const char* kind, u32 n) {
    if (g_missingIcons++ < 8)
        ::ultra::Log("menu: 5966F0 page %u: no %s icon %u on its map (the mission is not shown there)", plain::memory<u32>(game::exe::var::menu::menuState), kind, n);
}

// 5966F0
// to be polished: plain form, because: plain form asked for
void enter_5966F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, game::exe::fn::eh::BSP_MainMenuListboxListener_Current08);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x74u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(esi + 0x1B0);
    push(c, edi);
    enter(c, esp, game::exe::fn::listbox::rowData, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x2F);  // GuiListbox_GetSelectedData
    ebx = eax;
    eax = memory<u32>(game::exe::var::menu::menuState);
    if (eax != 1) goto at596762;
    if (ebx != 2 && ebx != 3 && ebx != 6) ebx = 0;
    eax = memory<u32>(ebx * 4 + game::exe::var::data::data_E087D4);
    push(c, eax);
    ecx = esp + 0x34;
    memory<u32>(game::exe::var::data::lastTopRow) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x52);  // NativeString_Assign
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::helpBar);
    memory<u32>(esp + 0x90) = 0;
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x6D);  // MainMenuCommandBar_SetHelpLine
    goto at59782B;
at596762:
    if (eax != 2) goto at5967DA;
    edx = ebx == kTrainingRowKey ? u32(uintptr_t(kTrainingHelp)) : ebx == kPostWarRowKey ? u32(uintptr_t(kPostWarHelp)) : memory<u32>(ebx * 4 + game::exe::var::data::data_E08808);   // B20.9 trainrow: key 6, B20.10 pwrow: key 7
    push(c, edx);
    ecx = esp + 0x34;
    memory<u32>(game::exe::var::data::rowOfPage1) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x8E);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::helpBar);
    eax = esp + 0x30;
    push(c, eax);
    memory<u32>(esp + 0x90) = 1;
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xA9);  // MainMenuCommandBar_SetHelpLine
    goto at59782B;
at5967DA:
    if (eax == 4) goto at596D80;
    if (eax == 5) goto at596D80;
    if (eax == 8) goto at596D80;
    if (eax == 7) goto at596D80;
    if (eax == 6) goto at596D80;
    if (eax == 9) goto at597855;
    if (eax != 0xBu) goto at59686D;
    if (ebx == 5 || ebx > 6) ebx = 0;
    eax = memory<u32>(ebx * 4 + game::exe::var::data::data_E0884C);
    push(c, eax);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x136);  // NativeString_Assign
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::helpBar);
    memory<u32>(esp + 0x90) = 0x19u;
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x151);  // MainMenuCommandBar_SetHelpLine
    ecx = esp + 0x40;
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x165);  // NativeString_DestroyStorage
    ecx = memory<u32>(esp + 0x84);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at59686D:
    if (eax != 0xCu) goto at597855;
    edx = memory<u32>(esi + 0x280);
    if (edx == 0) goto at5968D0;
    ecx = memory<u32>(esi + 0x27C);
    ecx = memory<u32>(ecx);
    eax = esi + 0x278;
    edi = 0;
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    memory<u32>(esp + 0x34) = ecx;
    memory<u32>(esp + 0x30) = eax;
    if (carry || zero) goto at5968D0;
    ebp = esi + 0x258;
at5968A2:
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::menu::fn_582130, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1BB);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1C5);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::menu::fn_582160, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1D5);
    edi += 1;
    if (edi < memory<u32>(esi + 0x280)) goto at5968A2;
at5968D0:
    edx = memory<u32>(esi + 0x298);
    if (edx == 0) goto at59692E;
    ecx = memory<u32>(esi + 0x294);
    ecx = memory<u32>(ecx);
    eax = esi + 0x290;
    edi = 0;
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    memory<u32>(esp + 0x34) = ecx;
    memory<u32>(esp + 0x30) = eax;
    if (carry || zero) goto at59692E;
    ebp = esi + 0x258;
    esp = esp;
at596900:
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::menu::fn_582130, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x219);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x223);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::menu::fn_582160, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x233);
    edi += 1;
    if (edi < memory<u32>(esi + 0x298)) goto at596900;
at59692E:
    edx = memory<u32>(esi + 0x2A4);
    if (edx == 0) goto at59698E;
    ecx = memory<u32>(esi + 0x2A0);
    ecx = memory<u32>(ecx);
    eax = esi + 0x29C;
    edi = 0;
    { const u32 result = u32(edx); carry = false; zero = result == 0; }
    memory<u32>(esp + 0x34) = ecx;
    memory<u32>(esp + 0x30) = eax;
    if (carry || zero) goto at59698E;
    ebp = esi + 0x258;
    ebx = ebx;
at596960:
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::menu::fn_582130, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x279);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x50);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x283);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::menu::fn_582160, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x293);
    edi += 1;
    if (edi < memory<u32>(esi + 0x2A4)) goto at596960;
at59698E:
    edx = memory<u32>(esi + 0x5C);
    if (s32(ebx) >= s32(edx)) goto at596A10;
    if (memory<u32>(esi + 0x280) == 0) goto at596A10;
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    ecx = memory<u32>(esi + 0x27C);
    edx = memory<u32>(ecx);
    eax = esi + 0x278;
    memory<u32>(esp + 0x2C) = edx;
    memory<u32>(esp + 0x28) = eax;
    if (less || zero) goto at5969D5;
    edi = ebx;
    ebx = ebx;
at5969C0:
    push(c, 0);
    eax = esp + 0x74;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::menu::fn_582160, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x2E0);
    edi -= 1;
    if (edi != 0) goto at5969C0;
at5969D5:
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::menu::fn_582130, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x2EE);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::menu::fn_582130, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x2F7);
    ecx = memory<u32>(eax);
    push(c, ecx);
    ecx = esi - 8;
    enter(c, esp, game::exe::fn::render::BSP_MainMenu_PositionHighlight, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x302);  // MainMenu_PositionHighlight
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::menu::fn_582130, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x30B);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x50);
    eax = esi + 0x268;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x31B);
    goto at596AE7;
at596A10:
    ecx = memory<u32>(esi + 0x60);
    eax = ebx;
    eax -= edx;
    if (s32(eax) >= s32(ecx)) goto at596A5E;
    if (memory<u32>(esi + 0x298) == 0) goto at596A5E;
    edx = memory<u32>(esi + 0x294);
    edx = memory<u32>(edx);
    ecx = esi + 0x290;
    edi = 0;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(esp + 0x2C) = edx;
    memory<u32>(esp + 0x28) = ecx;
    if (less || zero) goto at596AB1;
at596A40:
    push(c, 0);
    eax = esp + 0x74;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::menu::fn_582160, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x360);
    ecx = ebx;
    ecx -= memory<u32>(esi + 0x5C);
    edi += 1;
    if (s32(edi) < s32(ecx)) goto at596A40;
    goto at596AB1;
at596A5E:
    eax = ebx;
    eax -= ecx;
    eax -= edx;
    if (s32(eax) >= s32(memory<u32>(esi + 0x64))) goto at596AE7;
    if (memory<u32>(esi + 0x2A4) == 0) goto at596AE7;
    edx = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(edx);
    ecx = esi + 0x29C;
    edi = 0;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(esp + 0x2C) = edx;
    memory<u32>(esp + 0x28) = ecx;
    if (less || zero) goto at596AB1;
at596A92:
    push(c, 0);
    eax = esp + 0x74;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::menu::fn_582160, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x3B2);
    ecx = ebx;
    ecx -= memory<u32>(esi + 0x5C);
    edi += 1;
    ecx -= memory<u32>(esi + 0x60);
    if (s32(edi) < s32(ecx)) goto at596A92;
at596AB1:
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::menu::fn_582130, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x3CA);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::menu::fn_582130, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x3D3);
    edx = memory<u32>(eax);
    push(c, edx);
    ecx = esi - 8;
    enter(c, esp, game::exe::fn::render::BSP_MainMenu_PositionHighlight, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x3DE);  // MainMenu_PositionHighlight
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::menu::fn_582130, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x3E7);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x50);
    edx = esi + 0x268;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x3F7);
at596AE7:
    eax = memory<u32>(esi + 0x60);
    ecx = memory<u32>(esi + 0x5C);
    edx = eax + ecx;
    edx += memory<u32>(esi + 0x64);
    if (ebx == edx) goto at596D1C;
    eax += ecx;
    if (s32(ebx) >= s32(eax)) goto at596B92;
    eax = memory<u32>(esi + 0x58);
    edi = esi + 0x2C4;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::STL_inst_00519dc0, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x426);  // STL_inst_00519dc0
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3E18));
    eax = memory<u32>(eax);
    eax = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x43E);  // SceneNode_SetVisibilityFactor
    ecx = memory<u32>(esi + 0x58);
    ebp = esi + 0x2D4;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::STL_inst_00519dc0, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x44F);  // STL_inst_00519dc0
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3E18));
    eax = memory<u32>(eax);
    eax = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x467);  // SceneNode_SetVisibilityFactor
    push(c, ebx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::STL_inst_00519dc0, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x46F);  // STL_inst_00519dc0
    fpu.push(1.0);
    eax = memory<u32>(eax);
    eax = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x483);  // SceneNode_SetVisibilityFactor
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::STL_inst_00519dc0, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x48B);  // STL_inst_00519dc0
    fpu.push(1.0);
    eax = memory<u32>(eax);
    eax = memory<u32>(eax + 0x4C);
    push(c, 1);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x49F);  // SceneNode_SetVisibilityFactor
    memory<u32>(esi + 0x58) = ebx;
at596B92:
    eax = memory<u32>(esi + 0x5C);
    if (s32(ebx) >= s32(eax)) goto at596BC2;
    if (memory<u32>(esi + 0x280) == 0) goto at596BC2;
    edx = memory<u32>(game::exe::var::data::data_E08868);
    push(c, edx);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x4C2);  // NativeString_Assign
    memory<u32>(esp + 0x8C) = 0x1Au;
    goto at596D35;
at596BC2:
    ecx = memory<u32>(esi + 0x60);
    edx = ebx;
    edx -= eax;
    if (s32(edx) >= s32(ecx)) goto at596BFA;
    if (memory<u32>(esi + 0x298) == 0) goto at596BFA;
    eax = memory<u32>(game::exe::var::data::data_E0886C);
    push(c, eax);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x4F5);  // NativeString_Assign
    ecx = esp + 0x40;
    memory<u32>(esp + 0x8C) = 0x1Bu;
    push(c, ecx);
    goto at596D3A;
at596BFA:
    edx = ebx;
    edx -= ecx;
    edx -= eax;
    if (s32(edx) >= s32(memory<u32>(esi + 0x64))) goto at596D59;
    if (memory<u32>(esi + 0x2A4) == 0) goto at596D59;
    ecx = esi - 8;
    enter(c, esp, game::exe::fn::script::BSP_MainMenu_GetSelectedMission, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x52E);  // MainMenu_GetSelectedMission
    edi = eax;
    ecx = edi;
    enter(c, esp, game::exe::fn::script::BSP_MissionRecord_SideIndex, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x537);  // MissionRecord_SideIndex
    eax = eax * 0x154u;
    ebx -= memory<u32>(esi + 0x5C);
    eax = eax + edi + 0xB8;
    ebp = eax + 0x44;
    edi = ebx;
    edi -= memory<u32>(esi + 0x60);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeStringVector_Size, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x556);  // NativeStringVector_Size
    if (edi >= eax) goto at596C60;
    push(c, edi);
    ecx = ebp;
    enter(c, esp, game::exe::fn::menu::fn_47BC00, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x562);
    ecx = memory<u32>(game::exe::var::helpBar);
    push(c, eax);
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x56E);  // MainMenuCommandBar_SetHelpLine
    goto at596C9D;
at596C60:
    push(c, game::exe::var::text::Hidden_objective_hint_pls_fill_it_in_Mis);  // "Hidden objective hint, pls fill it in Missiontree.lua"
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x57E);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::helpBar);
    eax = esp + 0x40;
    push(c, eax);
    memory<u32>(esp + 0x90) = 0x1Cu;
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x599);  // MainMenuCommandBar_SetHelpLine
    ecx = esp + 0x40;
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x5AD);  // NativeString_DestroyStorage
at596C9D:
    ecx = memory<u32>(esi + 0x5C);
    ecx += memory<u32>(esi + 0x60);
    eax = memory<u32>(esi + 0x58);
    if (s32(eax) >= s32(ecx)) goto at596D59;
    push(c, eax);
    ecx = esi + 0x2C4;
    enter(c, esp, game::exe::fn::other::STL_inst_00519dc0, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x5CA);  // STL_inst_00519dc0
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    eax = memory<u32>(eax);
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x4C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x5E0);  // SceneNode_SetVisibilityFactor
    edx = memory<u32>(esi + 0x58);
    push(c, edx);
    ecx = esi + 0x2D4;
    enter(c, esp, game::exe::fn::other::STL_inst_00519dc0, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x5EF);  // STL_inst_00519dc0
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    eax = memory<u32>(eax);
    push(c, 1);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x4C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x605);  // SceneNode_SetVisibilityFactor
    ecx = memory<u32>(esi + 0x1B0);
    push(c, 0);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x614);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esp + 0x84);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at596D1C:
    push(c, game::exe::var::text::globals_back);  // "globals.back"
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x63A);  // NativeString_Assign
    memory<u32>(esp + 0x8C) = 0x1Du;
at596D35:
    eax = esp + 0x40;
    push(c, eax);
at596D3A:
    ecx = memory<u32>(game::exe::var::helpBar);
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x655);  // MainMenuCommandBar_SetHelpLine
    ecx = esp + 0x40;
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x669);  // NativeString_DestroyStorage
at596D59:
    ecx = memory<u32>(esi + 0x1B0);
    push(c, 0);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x678);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esp + 0x84);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at596D80:
    if (ebx != 0xFFFFFFFFu) goto at596D87;
    ebx = 0;
at596D87:
    ecx = esi - 8;
    push(c, ebx);
    enter(c, esp, game::exe::fn::menu::fn_580650, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x6A0);
    ecx = eax;
    ecx += 0x24u;
    enter(c, esp, game::exe::fn::menu::fn_57D4A0, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x6AA);
    x0 = {};
    ebp = eax;
    eax = memory<u32>(ebp + 0xA0);
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x2EC);
    push(c, eax);
    memory<u32>(esp + 0x78) = x0.u[0];
    memory<u32>(esp + 0x7C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x84) = x0.u[0];
    memory<u32>(esp + 0x88) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x6F2);  // GUI_SetStateTextureAndUV
    ecx = memory<u32>(esi + 0x2EC);
    edi = memory<u32>(ecx);
    push(c, 0);
    edx = esp + 0x74;
    push(c, edx);
    edi += 0x58u;
    enter(c, esp, game::exe::fn::render::BSP_GuiIcon_StateTextureSize, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x709);  // GuiIcon_StateTextureSize
    ecx = memory<u32>(esi + 0x2EC);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x714);
    push(c, 1);
    ecx = ebp + 8;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x2FC);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x725);  // GuiText_SetLocalisedSource
    fpu.push(0.0);
    edx = memory<u32>(esi + 0x32C);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x2FC);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::menu::fitHighlight, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x73C);  // GuiWidget_FitRelativeToSource
    ecx = memory<u32>(esi + 0x32C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x74B);
    ecx = memory<u32>(ebp + 0x68);
    edx = memory<u32>(ebp + 0x64);
    push(c, ecx);
    push(c, edx);
    edx = memory<u32>(ebp + 0x60);
    ecx = esp + 0x48;
    enter(c, esp, game::exe::fn::hud::BSP_MainMenu_BuildLocalizedDate, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x75F);  // MainMenu_BuildLocalizedDate
    ecx = memory<u32>(esi + 0x300);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0x94) = 3;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x778);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at596E92;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x79B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x7A2);  // SizedStoragePool_ReturnBlock
at596E92:
    ecx = memory<u32>(esi + 0x304);
    push(c, 1);
    ebp += 0x18u;
    push(c, ebp);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x7B3);  // GuiText_SetLocalisedSource
    memory<u32>(esi + 0x108) = 0;
    eax = memory<u32>(game::exe::var::menu::menuState);
    if (eax >= 4 && eax <= 8) {                                          // B20.11b dlcmap: the page's own map (kPageMapOffset), was 4/6 -> +30C, 5/7 -> +308, 8 -> +318
        edx = memory<u32>(esi + kPageMapOffset[eax]);
        memory<u32>(esi + 0x108) = edx;
    }
    // (eax, ecx, edx are written again below before they are read)
    { const u32 result = u32(ebx); zero = result == 0; }
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x1B4);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    if (!zero) goto at596F35;
    memory<u8>(esi + 0x1BD) = u8(u8(ebx));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x833);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    ecx = memory<u32>(esi + 0x1B4);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    goto at596F3C;
at596F35:
    memory<u8>(esi + 0x1BD) = u8(1);
at596F3C:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x4C);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x853);
    ecx = memory<u32>(esi + 0x1B0);
    eax = memory<u32>(ecx + 0x104);
    eax += 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (zero) goto at596F72;
    if (less || zero) goto at596F67;
    edx = ebx + 1;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::STL_inst_00a9be00, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x871);  // STL_inst_00a9be00
    if (memory<u8>(eax + 0x77) != 0) goto at596F72;
at596F67:
    fpu.push(1.0);
    memory<u8>(esi + 0x1BC) = u8(1);
    goto at596F99;
at596F72:
    ecx = memory<u32>(esi + 0x1B8);
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    memory<u8>(esi + 0x1BC) = u8(0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, 0);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x8A3);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
at596F99:
    ecx = memory<u32>(esi + 0x1B8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x4C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x8BA);
    push(c, game::exe::var::text::Icon);  // "_Icon"
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x8C8);  // NativeString_Assign
    push(c, game::exe::var::text::mission_mappoint);  // "mission_mappoint_"
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x90) = 4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x8E1);  // NativeString_Assign
    ecx = ebx + 1;
    push(c, ecx);
    edx = esp + 0x3C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(5);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x8F9);  // NativeString_ConcatInt
    ecx = esp + 0x28;
    push(c, ecx);
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x912);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x108);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0x94) = u8(7);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x928);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x328) = eax;
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(6);
    if (zero) goto at597045;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x94E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x955);  // SizedStoragePool_ReturnBlock
at597045:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(5);
    if (zero) goto at59706C;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x975);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x97C);  // SizedStoragePool_ReturnBlock
at59706C:
    ecx = memory<u32>(esp + 0x1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(4);
    if (zero) goto at597093;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x99C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x9A3);  // SizedStoragePool_ReturnBlock
at597093:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at5970BD;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x9C6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x9CD);  // SizedStoragePool_ReturnBlock
at5970BD:
    ecx = esi - 8;
    memory<u32>(esp + 0x18) = 1;
    enter(c, esp, game::exe::fn::menu::fn_580650, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x9DD);
    edi = memory<u32>(eax + 0x28);
    eax += 0x24u;
    { const u32 left = edi, right = memory<u32>(eax + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x10) = eax;
    if (carry || zero) goto at5970E1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x9F1);  // LIBCRT_unmatched_00bf6713
at5970E1:
    memory<u32>(esp + 0x2C) = edi;
at5970E5:
    eax = memory<u32>(game::exe::var::menus::main);
    ebp = memory<u32>(eax + 0x5C);
    eax = memory<u32>(ebp + 0x18);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = memory<u32>(game::exe::var::data::selectedCampaign);
    if (zero) goto at597114;
    ecx = memory<u32>(ebp + 0x1C);
    ecx -= eax;
    eax = 0x4EC4EC4Fu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at597119;
at597114:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xA29);  // LIBCRT_unmatched_00bf6713
at597119:
    edi = edi * 0x34u;
    edi += memory<u32>(ebp + 0x18);
    ebp = memory<u32>(edi + 0x2C);
    edi += 0x24u;
    if (memory<u32>(edi + 4) <= ebp) goto at59712F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xA3F);  // LIBCRT_unmatched_00bf6713
at59712F:
    if (memory<u32>(esp + 0x10) == edi) goto at59713A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xA4A);  // LIBCRT_unmatched_00bf6713
at59713A:
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebp) goto at597414;
    ecx = memory<u32>(esp + 0x10);
    if (eax < memory<u32>(ecx + 8)) goto at597154;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xA64);  // LIBCRT_unmatched_00bf6713
at597154:
    push(c, game::exe::var::text::Icon);  // "_Icon"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xA72);  // NativeString_Assign
    push(c, game::exe::var::text::mission_mappoint);  // "mission_mappoint_"
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x90) = 8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xA8B);  // NativeString_Assign
    ebp = memory<u32>(esp + 0x18);
    push(c, ebp);
    edx = esp + 0x54;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(9);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xAA4);  // NativeString_ConcatInt
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x4C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(0xAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xABD);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x108);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x94) = u8(0xBu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xAD3);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x4C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0xAu);
    if (zero) goto at5971EC;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xAF5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xAFC);  // SizedStoragePool_ReturnBlock
at5971EC:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(9);
    if (zero) goto at597213;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xB1C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xB23);  // SizedStoragePool_ReturnBlock
at597213:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(8);
    if (zero) goto at59723A;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xB43);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xB4A);  // SizedStoragePool_ReturnBlock
at59723A:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at597264;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xB6D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xB74);  // SizedStoragePool_ReturnBlock
at597264:
    if (edi == 0) { noteMissingIcon("mission_mappoint_", ebp); goto at5972B4; }   // B20.11b dlcmap: the exe read address 0 here
    { const u32 left = edi, right = memory<u32>(esi + 0x328), result = u32(left - right); zero = result == 0; }
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    if (!zero) goto at597296;
    edx = memory<u32>(esp + 0x34);
    eax = memory<u32>(edi);
    eax = memory<u32>(eax + 0x88);
    ecx = 0;
    setLow(ecx, (memory<u8>(edx + 0x360) != u8(ecx)) ? 1 : 0);
    ecx = ecx + ecx + 1;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xBA4);
    goto at5972B4;
at597296:
    eax = memory<u32>(esp + 0x34);
    setLow(ecx, memory<u8>(eax + 0x360));
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x88);
    { const u8 old = u8(ecx), result = u8(0 - old); setLow(ecx, result); carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    ecx &= 2;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xBC4);
at5972B4:
    eax = ebp - 1;
    if (ebx != eax) goto at5972C5;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    goto at5972CD;
at5972C5:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7804); x0 = {}; x0.u[0] = bits; }
at5972CD:
    push(c, game::exe::var::text::Icon);  // "_Icon"
    ecx = esp + 0x44;
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xBF1);  // NativeString_Assign
    push(c, game::exe::var::text::mission_mapflag);  // "mission_mapflag_"
    ecx = esp + 0x74;
    memory<u32>(esp + 0x90) = 0xCu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xC0A);  // NativeString_Assign
    push(c, ebp);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(0xDu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xC1F);  // NativeString_ConcatInt
    edx = esp + 0x40;
    push(c, edx);
    ecx = esp + 0x64;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x94) = u8(0xEu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xC38);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x108);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0x94) = u8(0xFu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xC4E);  // GuiWidget_FindChildByName
    if (eax == 0) {                                                      // B20.11b dlcmap: the exe read address 0 here
        noteMissingIcon("mission_mapflag_", ebp);
    } else {
    fpu.push(memory<float>(esp + 0x14));
    edx = memory<u32>(eax);
    push(c, ecx);
    ecx = eax;
    memory<float>(esp) = float(fpu.pop());
    eax = memory<u32>(edx + 0x4C);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xC5F);
    }
    eax = memory<u32>(esp + 0x64);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0xEu);
    if (zero) goto at597376;
    ecx = memory<u32>(esp + 0x60);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xC7F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xC86);  // SizedStoragePool_ReturnBlock
at597376:
    ecx = memory<u32>(esp + 0x6C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0xDu);
    if (zero) goto at59739D;
    eax = memory<u32>(esp + 0x68);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xCA6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xCAD);  // SizedStoragePool_ReturnBlock
at59739D:
    ecx = memory<u32>(esp + 0x74);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0xCu);
    if (zero) goto at5973C4;
    eax = memory<u32>(esp + 0x70);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xCCD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xCD4);  // SizedStoragePool_ReturnBlock
at5973C4:
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at5973EE;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xCF7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xCFE);  // SizedStoragePool_ReturnBlock
at5973EE:
    edx = memory<u32>(esp + 0x10);
    eax = memory<u32>(esp + 0x2C);
    if (eax < memory<u32>(edx + 8)) goto at597400;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xD10);  // LIBCRT_unmatched_00bf6713
at597400:
    memory<u32>(esp + 0x2C) += 0x434u;
    ebp += 1;
    memory<u32>(esp + 0x18) = ebp;
    goto at5970E5;
at597414:
    edi = esi - 8;
    ecx = edi;
    memory<u32>(game::exe::var::data::selectedMission) = ebx;
    enter(c, esp, game::exe::fn::script::BSP_MainMenu_UpdateMissionMedal, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xD34);  // MainMenu_UpdateMissionMedal
    ecx = edi;
    enter(c, esp, game::exe::fn::script::BSP_MainMenu_GetSelectedMission, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xD3B);  // MainMenu_GetSelectedMission
    ecx = memory<u32>(game::exe::var::menus::main);
    ecx = memory<u32>(ecx + 0x5C);
    push(c, eax);
    enter(c, esp, game::exe::fn::script::BSP_MissionTree_SelectById, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xD4A);  // MissionTree_SelectById
    edx = memory<u32>(esi + 0x2F4);
    ecx = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(edx);
    ebp = memory<u32>(esp + 0x20);
    ecx += 0x650u;
    push(c, ebp);
    edi += 0x34u;
    enter(c, esp, game::exe::fn::script::hasCheckpointCall, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xD6B);
    ecx = memory<u32>(esi + 0x2F4);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xD76);
    edx = memory<u32>(esi + 0x2F8);
    ecx = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(edx);
    ecx += 0x650u;
    push(c, ebp);
    edi += 0x34u;
    enter(c, esp, game::exe::fn::script::hasCheckpointCall, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xD93);
    ecx = memory<u32>(esi + 0x2F8);
    push(c, eax);
    eax = memory<u32>(edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xD9E);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx += 0x650u;
    push(c, ebp);
    enter(c, esp, game::exe::fn::files::BSP_PlayerProfile_CheckpointVehicleClassValid, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xDB0);  // PlayerProfile_CheckpointVehicleClassValid
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = game::exe::var::text::FE_main_checkpoint;  // "FE.main_checkpoint"
    if (!zero) goto at5974AE;
    eax = game::exe::var::text::FE_main_checkpoint_dlc;  // "FE.main_checkpoint_dlc"
at5974AE:
    ecx = memory<u32>(esi + 0x2F8);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xDCC);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x2F4);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xDD7);  // GuiWidget_GetSize
    ecx = memory<u32>(esi + 0x2F8);
    fpu.push(memory<float>(ecx + 0x114));
    ecx = memory<u32>(esi + 0x2F4);
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x70;
    push(c, eax);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x10C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x110));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<u32>(esp + 0x78) = x0.u[0];
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x1C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x18));
    memory<float>(esp + 0x74) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xE2E);
    eax = memory<u32>(game::exe::var::data::data_E194E0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!less) goto at59753A;
    if (memory<u8>(esi + 0x1BC) == 0) goto at597538;
    ecx = memory<u32>(esi + 0x1B8);
    goto at59754B;
at597538:
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
at59753A:
    if (less || zero) goto at597563;
    if (memory<u8>(esi + 0x1BD) == 0) goto at597563;
    ecx = memory<u32>(esi + 0x1B4);
at59754B:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A2F0));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x84);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 2);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xE73);
at597563:
    push(c, 0);
    memory<u32>(game::exe::var::data::data_E194E0) = ebx;
    ecx = memory<u32>(esi + 0x1B0);
    push(c, 0);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xE88);  // GuiWidget_SetListenerFields
    edi = esi + 0x1CC;
    push(c, 0);
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_AttachContent, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xE97);  // GuiScroller_AttachContent
    ecx = memory<u32>(esi + 0x304);
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xEA2);  // TextContext_GetNormalizedTextHeight
    memory<double>(esp + 0x70) = fpu.pop();
    ecx = memory<u32>(esi + 0x300);
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xEB1);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x70));
    ecx = memory<u32>(esi + 0x228);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEED60));
    memory<double>(esp + 0x70) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xECA);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x74), fpu[0]);
    ecx = edi;
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xEE4);  // GuiScroller_SetScrollRange
    setLow(eax, memory<u8>(esi + 0x226));
    setLow(ecx, u8(eax));
    { const u8 old = u8(ecx), result = u8(0 - old); setLow(ecx, result); carry = old != 0; }
    setLow(ecx, carry ? 0xFFFFFFFFu : 0);
    setLow(ecx, u8(ecx) & 0xB2u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x18) = u8(u8(ecx));
    eax = game::exe::var::text::globals_scroll_menu;  // "globals.scroll_menu"
    if (!zero) goto at5975F5;
    eax = game::exe::var::strings::empty;
at5975F5:
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xF0F);  // NativeString_Assign
    { const u8 left = memory<u8>(game::exe::var::data::gamepadPresent), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0x10u;
    push(c, game::exe::var::text::globals_back);  // "globals.back"
    ecx = esp + 0x24;
    if (zero) goto at597705;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xF35);  // NativeString_Assign
    push(c, game::exe::var::text::globals_navigate);  // "globals.navigate"
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x90) = u8(0x11u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xF4B);  // NativeString_Assign
    push(c, game::exe::var::text::FE_zoom);  // "FE.zoom"
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x90) = u8(0x12u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xF61);  // NativeString_Assign
    setLow(ebx, 0x13u);
    push(c, game::exe::var::text::globals_select);  // "globals.select"
    ecx = esp + 0x44;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xF78);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x18);
    push(c, 2);
    edx = esp + 0x24;
    push(c, edx);
    push(c, u32(-93));
    push(c, 1);
    eax = esp + 0x40;
    push(c, eax);
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    push(c, u32(-77));
    push(c, 1);
    eax = esp + 0x60;
    push(c, eax);
    push(c, 9);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::helpBar);
    push(c, u32(-94));
    memory<u8>(esp + 0xC8) = u8(0x14u);
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xFBB);  // MainMenuCommandBar_Rebuild
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at5976D1;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xFDA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0xFE1);  // SizedStoragePool_ReturnBlock
at5976D1:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x12u);
    if (zero) goto at5976F8;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1001);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1008);  // SizedStoragePool_ReturnBlock
at5976F8:
    memory<u8>(esp + 0x8C) = u8(0x11u);
    goto at5977E5;
at597705:
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x101A);  // NativeString_Assign
    push(c, game::exe::var::text::globals_navigate);  // "globals.navigate"
    ecx = esp + 0x2C;
    memory<u8>(esp + 0x90) = u8(0x15u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1030);  // NativeString_Assign
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x90) = u8(0x16u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1046);  // NativeString_Assign
    setLow(ebx, 0x17u);
    push(c, game::exe::var::text::globals_select);  // "globals.select"
    ecx = esp + 0x44;
    memory<u8>(esp + 0x90) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x105D);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x18);
    push(c, 2);
    edx = esp + 0x24;
    push(c, edx);
    push(c, u32(-93));
    push(c, 1);
    eax = esp + 0x40;
    push(c, eax);
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    push(c, u32(-77));
    push(c, 1);
    eax = esp + 0x60;
    push(c, eax);
    push(c, 0);
    push(c, 0);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::helpBar);
    push(c, u32(-94));
    memory<u8>(esp + 0xC8) = u8(0x18u);
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x10A0);  // MainMenuCommandBar_Rebuild
    eax = memory<u32>(esp + 0x44);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(u8(ebx));
    if (zero) goto at5977B6;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x10BF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x10C6);  // SizedStoragePool_ReturnBlock
at5977B6:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x16u);
    if (zero) goto at5977DD;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x10E6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x10ED);  // SizedStoragePool_ReturnBlock
at5977DD:
    memory<u8>(esp + 0x8C) = u8(0x15u);
at5977E5:
    ecx = memory<u32>(esp + 0x2C);
    if (ecx == 0) goto at597804;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x110D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1114);  // SizedStoragePool_ReturnBlock
at597804:
    ecx = memory<u32>(esp + 0x24);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x8C) = u8(0x10u);
    if (zero) goto at59782B;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1134);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x113B);  // SizedStoragePool_ReturnBlock
at59782B:
    ecx = memory<u32>(esp + 0x34);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x8C) = 0xFFFFFFFFu;
    if (zero) goto at597855;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x115E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MainMenuListboxListener_Current08 + 0x1165);  // SizedStoragePool_ReturnBlock
at597855:
    ecx = memory<u32>(esp + 0x84);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_MainMenuListboxListener_Current08), "auto_menu", "MainMenuListboxListener_Current08", enter_5966F0},
};
const bool installed = install(rows);
}  // namespace
}
