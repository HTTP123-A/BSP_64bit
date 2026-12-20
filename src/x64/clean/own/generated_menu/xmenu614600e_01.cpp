// xmenu614600e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu614600e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu614600e {
namespace {
// 614600
String* HudPowerupManagerScreen_LoadLayout(HudPowerupManagerScreen* self, s32 extra) {
    String string{};
    string.construct(pointer<char>(kText_GUI_support_full));
    self->page.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_GUI_powerups_info));
    self->prompt.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0));
    string.destroy();
    string.construct(pointer<char>(kText_New_Group));
    self->guiWidget_B4.address = addressOf(exe::GuiWidget_FindChildByName(self->prompt, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_text_Text));
    self->guiWidget_D4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B4, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_left_circle_Icon));
    self->guiWidget_E0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B4, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_right_circle_Icon));
    self->guiWidget_E4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B4, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_empty_circle_Icon));
    self->guiWidget_E8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B4, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_tile_Icon));
    self->guiWidget_EC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B4, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_icon_Icon));
    self->guiWidget_F0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B4, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_center_Group));
    auto* childByName = exe::GuiWidget_FindChildByName(self->page, &string, 1);
    string.destroy();
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    string2.construct(pointer<char>(kText_power_up_Group));
    self->guiWidget_B8.address = addressOf(exe::GuiWidget_FindChildByName(childByName, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_color_Icon));
    self->guiWidget_C0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_radar_Icon));
    self->guiWidget_BC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_sipp_Icon));
    self->guiWidget_C4.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_szub_Icon));
    self->guiWidget_C8.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_plane_Icon));
    self->guiWidget_CC.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_command_Icon));
    self->guiWidget_D0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string2, 1));
    string2.destroy();
    struct { String part; u8 rest[4]; } string3_{};
    String& string3 = string3_.part;
    exe::GuiWidget_GetResolvedPosition(g_E198C4->supportManager_BC->guiWidget_178, &string3);
    at<float>(&string2, 8) = at<float>(&string3, 8);
    string2.length = bitsOf(floatOf(string3.length) - 0.037f);
    string2.characters.address = bitsOf(floatOf(string3.characters.address) - 0.01833f);
    exe::GuiWidget_SetResolvedPosition(g_E198C4->supportManager_BC->guiWidget_178, &string2);
    string2.length = bitsOf(0.02625f);
    string2.characters.address = bitsOf(0.05f);
    at<float>(&string2, 8) = -2.0f;
    exe::GuiWidget_SetLocalPositionAndBounds(g_E198C4->supportManager_BC->guiWidget_1C4, &string2);
    struct { String part; u8 rest[4]; } string4_{};
    String& string4 = string4_.part;
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(g_E198C4->supportManager_BC->guiWidget_1C4, &string4);
    self->field_14.length = resolvedPosition->length;
    self->field_14.characters.address = resolvedPosition->characters.address;
    self->field_1C = at<float>(resolvedPosition, 8);
    return resolvedPosition;
}

// 616C70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_616C70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    esp -= 0x10u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = ecx;
    esi = memory<u32>(ebp + 0x19C);
    { const u32 left = memory<u32>(ebp + 0x198), right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = ebp + 0x194;
    memory<u32>(esp + 0x14) = ebp;
    memory<u32>(esp + 0x10) = ebx;
    if (carry || zero) goto at616CA0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x30);  // LIBCRT_unmatched_00bf6713
at616CA0:
    edi = memory<u32>(ebx + 4);
    if (edi <= memory<u32>(ebx + 8)) goto at616CAD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x3D);  // LIBCRT_unmatched_00bf6713
at616CAD:
    push(c, esi);
    push(c, ebx);
    push(c, edi);
    push(c, ebx);
    eax = esp + 0x28;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x4D);  // STL_CheckedDwordVector_EraseRange_004685A0
    edi = memory<u32>(ebp + 0x188);
    { const u32 left = edi, right = memory<u32>(ebp + 0x18C), result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = ebp + 0x184;
    if (carry || zero) goto at616CD6;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x66);  // LIBCRT_unmatched_00bf6713
at616CD6:
    ebp = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= ebp) goto at616CE3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x73);  // LIBCRT_unmatched_00bf6713
at616CE3:
    if (esi == esi) goto at616CEC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x7C);  // LIBCRT_unmatched_00bf6713
at616CEC:
    if (edi == ebp) goto at616D49;
    if (edi < memory<u32>(esi + 8)) goto at616CFA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x8A);  // LIBCRT_unmatched_00bf6713
at616CFA:
    ecx = memory<u32>(edi);
    if (memory<u32>(ecx + 8) == 0) goto at616D26;
    if (edi < memory<u32>(esi + 8)) goto at616D0C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x9C);  // LIBCRT_unmatched_00bf6713
at616D0C:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax + 4);
    edx = memory<u16>(ecx + 0x174);
    eax = esp + 0x18;
    memory<u32>(esp + 0x18) = edx;
    push(c, eax);
    goto at616D33;
at616D26:
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = 0;
    push(c, ecx);
at616D33:
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::fn_442190, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0xCA);
    if (edi < memory<u32>(esi + 8)) goto at616D44;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0xD4);  // LIBCRT_unmatched_00bf6713
at616D44:
    edi += 4;
    goto at616CD6;
at616D49:
    edi = memory<u32>(esp + 0x14);
    { const u8 left = memory<u8>(edi + 0x200), right = 0, result = u8(left - right); zero = result == 0; }
    esi = edi + 0x1A4;
    if (zero) goto at616E40;
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at616D6D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0xFD);  // LIBCRT_unmatched_00bf6713
at616D6D:
    ebp = memory<u32>(esi + 4);
    if (ebp <= memory<u32>(esi + 8)) goto at616D7A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x10A);  // LIBCRT_unmatched_00bf6713
at616D7A:
    if (ebp == edi) goto at616DAB;
    eax = memory<u32>(esi + 8);
    eax -= edi;
    eax = u32(s32(eax) >> 2);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax * 4;
    edx = ecx + ebp;
    memory<u32>(esp + 0x18) = edx;
    if (less || zero) goto at616DA4;
    push(c, ecx);
    push(c, edi);
    push(c, ecx);
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memmove_s, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x131);  // _memmove_s
    esp += 0x10u;
at616DA4:
    eax = memory<u32>(esp + 0x18);
    memory<u32>(esi + 8) = eax;
at616DAB:
    ebp = memory<u32>(ebx + 4);
    if (ebp <= memory<u32>(ebx + 8)) goto at616DB8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x148);  // LIBCRT_unmatched_00bf6713
at616DB8:
    edi = memory<u32>(ebx + 8);
    if (memory<u32>(ebx + 4) <= edi) goto at616DC5;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x155);  // LIBCRT_unmatched_00bf6713
at616DC5:
    if (ebx == ebx) goto at616DCE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x15E);  // LIBCRT_unmatched_00bf6713
at616DCE:
    if (ebp == edi) goto at61701F;
    if (ebp < memory<u32>(ebx + 8)) goto at616DE0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x170);  // LIBCRT_unmatched_00bf6713
at616DE0:
    edx = memory<u32>(esi + 4);
    if (edx != 0) goto at616DEB;
    ecx = 0;
    goto at616DF3;
at616DEB:
    ecx = memory<u32>(esi + 8);
    ecx -= edx;
    ecx = u32(s32(ecx) >> 2);
at616DF3:
    if (edx == 0) goto at616E13;
    eax = memory<u32>(esi + 0xC);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ecx >= eax) goto at616E13;
    eax = memory<u32>(esi + 8);
    ecx = memory<u32>(ebp);
    memory<u32>(eax) = ecx;
    eax += 4;
    memory<u32>(esi + 8) = eax;
    goto at616E2E;
at616E13:
    edi = memory<u32>(esi + 8);
    if (edx <= edi) goto at616E1F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x1AF);  // LIBCRT_unmatched_00bf6713
at616E1F:
    push(c, ebp);
    push(c, edi);
    push(c, esi);
    edx = esp + 0x24;
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_441F30, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x1BE);
at616E2E:
    if (ebp < memory<u32>(ebx + 8)) goto at616E38;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x1C8);  // LIBCRT_unmatched_00bf6713
at616E38:
    ebp += 4;
    goto at616DB8;
at616E40:
    eax = memory<u32>(esi + 4);
    if (eax != 0) goto at616E4B;
    ecx = 0;
    goto at616E53;
at616E4B:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
at616E53:
    edx = memory<u32>(ebx + 4);
    if (edx != 0) goto at616E5E;
    eax = 0;
    goto at616E66;
at616E5E:
    eax = memory<u32>(ebx + 8);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
at616E66:
    if (ecx == eax) goto at616E86;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u8>(edi + 0x1E4) = u8(1);
    memory<u32>(edi + 0x1E8) = x0.u[0];
    goto at616F34;
at616E86:
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at616F34;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at616F34;
    edi = eax;
    if (edi <= memory<u32>(esi + 8)) goto at616EAB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x23B);  // LIBCRT_unmatched_00bf6713
at616EAB:
    eax = ebx;
    ebp = memory<u32>(eax + 4);
    if (ebp <= memory<u32>(eax + 8)) goto at616EC0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x24A);  // LIBCRT_unmatched_00bf6713
    ebx = ebx;
at616EC0:
    ebx = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= ebx) goto at616ECD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x25D);  // LIBCRT_unmatched_00bf6713
at616ECD:
    if (esi == esi) goto at616ED6;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x266);  // LIBCRT_unmatched_00bf6713
at616ED6:
    if (edi == ebx) goto at616F34;
    if (edi < memory<u32>(esi + 8)) goto at616EE4;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x274);  // LIBCRT_unmatched_00bf6713
at616EE4:
    edx = memory<u32>(esp + 0x10);
    if (ebp < memory<u32>(edx + 8)) goto at616EF2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x282);  // LIBCRT_unmatched_00bf6713
at616EF2:
    eax = memory<u32>(edi);
    if (eax != memory<u32>(ebp)) goto at616F19;
    if (edi < memory<u32>(esi + 8)) goto at616F03;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x293);  // LIBCRT_unmatched_00bf6713
at616F03:
    ecx = memory<u32>(esp + 0x10);
    edi += 4;
    if (ebp < memory<u32>(ecx + 8)) goto at616F14;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x2A4);  // LIBCRT_unmatched_00bf6713
at616F14:
    ebp += 4;
    goto at616EC0;
at616F19:
    eax = memory<u32>(esp + 0x14);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x1E4) = u8(1);
    memory<u32>(eax + 0x1E8) = x0.u[0];
at616F34:
    ebp = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= ebp) goto at616F41;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x2D1);  // LIBCRT_unmatched_00bf6713
at616F41:
    edi = memory<u32>(esi + 4);
    if (edi <= memory<u32>(esi + 8)) goto at616F4E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x2DE);  // LIBCRT_unmatched_00bf6713
at616F4E:
    if (edi == ebp) goto at616F77;
    eax = memory<u32>(esi + 8);
    eax -= ebp;
    eax = u32(s32(eax) >> 2);
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    ecx = eax * 4;
    ebx = edi + ecx;
    if (less || zero) goto at616F74;
    push(c, ecx);
    push(c, ebp);
    push(c, ecx);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memmove_s, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x301);  // _memmove_s
    esp += 0x10u;
at616F74:
    memory<u32>(esi + 8) = ebx;
at616F77:
    eax = memory<u32>(esp + 0x10);
    ebx = memory<u32>(eax + 4);
    if (ebx <= memory<u32>(eax + 8)) goto at616F90;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x318);  // LIBCRT_unmatched_00bf6713
at616F88:
    eax = memory<u32>(esp + 0x10);
    esp = esp;
at616F90:
    edi = memory<u32>(eax + 8);
    if (memory<u32>(eax + 4) <= edi) goto at616FA1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x32D);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x10);
at616FA1:
    if (eax == eax) goto at616FAE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x33A);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x10);
at616FAE:
    if (ebx == edi) goto at61701F;
    if (ebx < memory<u32>(eax + 8)) goto at616FBC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x34C);  // LIBCRT_unmatched_00bf6713
at616FBC:
    edx = memory<u32>(esi + 4);
    if (edx != 0) goto at616FC7;
    ecx = 0;
    goto at616FCF;
at616FC7:
    ecx = memory<u32>(esi + 8);
    ecx -= edx;
    ecx = u32(s32(ecx) >> 2);
at616FCF:
    if (edx == 0) goto at616FEE;
    eax = memory<u32>(esi + 0xC);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ecx >= eax) goto at616FEE;
    eax = memory<u32>(esi + 8);
    edx = memory<u32>(ebx);
    memory<u32>(eax) = edx;
    eax += 4;
    memory<u32>(esi + 8) = eax;
    goto at617009;
at616FEE:
    edi = memory<u32>(esi + 8);
    if (edx <= edi) goto at616FFA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x38A);  // LIBCRT_unmatched_00bf6713
at616FFA:
    push(c, ebx);
    push(c, edi);
    push(c, esi);
    eax = esp + 0x24;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_441F30, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x399);
at617009:
    ecx = memory<u32>(esp + 0x10);
    if (ebx < memory<u32>(ecx + 8)) goto at617017;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::HudPowerupManagerScreen_FillSecondRows + 0x3A7);  // LIBCRT_unmatched_00bf6713
at617017:
    ebx += 4;
    goto at616F88;
at61701F:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}


// 618980
// to polish: 23 places without a name
void HudPowerupCarousel_RefreshSelectedLabel(HudPowerupCarousel* self) {
    const u32 value_1C = self->field_1C;
    if (value_1C == 0u || self->field_20 - s32(value_1C) >> 2 == 0 || (self->field_3F != 0 && self->field_3E == 0)) return;
    if (self->field_3E != 0) self->field_3E = 0;
    s32 value = 72;
    do {
        callVirtual(pointer<void>(at<s32>(g_E198C4->field_C0, value)), 13, {0});
        value += 4;
    } while (value < 88);
    auto* child_C0 = g_E198C4->field_C0.get();
    auto* child_4 = child_C0->field_144.field_4.get();
    auto* object = &child_C0->field_144;
    const u32 value2 = child_4 ? u32(object->field_8 - s32(addressOf(child_4)) >> 2) : 0u;
    if (self->field_4 >= value2) {
        self->field_0 = 0;
        self->field_4 = 0u;
    }
    auto* child_C02 = g_E198C4->field_C0.get();
    const u32 value_4 = self->field_4;
    auto* object2 = &child_C02->field_144;
    checked::checkIndex<4>(object2, value_4);
    auto* object_28 = g_E188A8.get();
    const s32 value3 = at<s32>(pointer<u8>(at<s32>(object_28, object_28->field_18EC * 4 + 6348)), 40);
    auto* child_42 = object2->field_4.get()[s32(value_4)]->field_4.get();
    auto* child_78 = as<GuiText>(g_E198C4->field_C0->items_78[23].get());
    exe::GuiText_SetLocalisedSource(child_78, self, advance(child_42, value3 * 56 + 12), 1);
    auto* object_15 = g_E198C4.get();
    auto* child_C03 = object_15->field_C0.get();
    if (at<float>(child_C03->items_78[23], 276) / 9.6e+02f > child_C03->field_254) {
        child_C03->field_254 = at<float>(child_C03->items_78[23], 276) / 9.6e+02f;
        callVirtual(g_E198C4->field_C0->items_78[23].get(), 13, {0});
        object_15 = g_E198C4.get();
    }
    auto* size = exe::GuiWidget_GetSize(object_15->field_C0->items_78[29]);
    const float x_4 = size->field_4;
    auto* child_C04 = g_E198C4->field_C0.get();
    child_C04->field_234 = child_C04->field_254 + 0.013f;
    child_C04->field_238 = x_4;
    struct { Object_26 part; u8 rest[20]; } local_{};
    Object_26& local = local_.part;
    exe::function_BF7CD1(&local, 8, 4, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    u32 value_42 = self->field_4;
    const s32 value_0 = self->field_0;
    s32 value4 = value_0 - 1;
    s32 value5{};
    if (value_0 - 1 < 0) {
        value5 = 1;
    }
    else {
        value5 = value4 + 2;
        auto* string = as<String>(advance(&local, value4 * 8));
        do {
            if (value_42 == 0u) {
                auto* child_C05 = g_E198C4->field_C0.get();
                auto* child_43 = child_C05->field_144.field_4.get();
                auto* object3 = &child_C05->field_144;
                if (child_43) value_42 = object3->field_8 - s32(addressOf(child_43)) >> 2;
            }
            auto* child_C06 = g_E198C4->field_C0.get();
            auto* object4 = &child_C06->field_144;
            --value_42;
            checked::checkIndex<4>(object4, value_42);
            auto* child_44 = object4->field_4.get()[s32(value_42)]->field_4.get();
            string->assign(*child_44);
            --value4;
            --string;
        } while (value4 >= 0);
    }
    auto* child_C07 = g_E198C4->field_C0.get();
    const u32 value_43 = self->field_4;
    auto* object5 = &child_C07->field_144;
    checked::checkIndex<4>(object5, value_43);
    auto* child_45 = object5->field_4.get()[s32(value_43)]->field_4.get();
    auto* string2 = as<String>(advance(&local, self->field_0 * 8));
    string2->assign(*child_45);
    u32 value_44 = self->field_4;
    s32 i = self->field_0 + 1;
    auto* string3 = as<String>(advance(&local, i * 8));
    for (; i <= 3; ++i) {
        auto* child_C08 = g_E198C4->field_C0.get();
        auto* child_46 = child_C08->field_144.field_4.get();
        if (!child_46 || u32(i) >= u32(child_C08->field_144.field_8 - s32(addressOf(child_46)) >> 2)) break;
        ++value_44;
        const u32 value6 = child_C08->field_144.field_8 - s32(addressOf(child_46)) >> 2;
        if (value_44 == value6) value_44 = 0u;
        checked::checkIndex<4>(&child_C08->field_144, value_44);
        auto* child_47 = child_C08->field_144.field_4.get()[s32(value_44)]->field_4.get();
        string3->assign(*child_47);
        ++value5;
        ++string3;
    }
    if (value5 > 0) {
        s32 value7 = 72;
        auto* object6 = &local;
        for (;;) {
            auto* child_C09 = g_E198C4->field_C0.get();
            s32* p = pointer<s32>(at<s32>(pointer<u8>(at<s32>(child_C09, value7)), 0) + 136);
            auto* subscript = exe::STL_StringMapCI_Subscript(&child_C09->field_1B4, object6);
            call(u32(*p), at<s32>(g_E198C4->field_C0, value7), {*subscript, 0, 1.0f});
            callVirtual(pointer<void>(at<s32>(g_E198C4->field_C0, value7)), 13, {1});
            value7 += 4;
            object6 = advance(object6, 8);
            const s32 value8 = value5 - 1;
            if (value5 == 1) break;
            value5 = value8;
        }
    }
    auto* child_782 = g_E198C4->field_C0->items_78[self->field_0].get();
    callVirtual(child_782, 13, {1});
    auto* child_10 = self->field_10.get();
    if (child_10 && self->field_3D != 0) {
        const u32 value_1C2 = self->field_1C;
        if (value_1C2 != 0u && self->field_20 - s32(value_1C2) >> 2 != 0) {
            self->field_3D = 0;
            callVirtual(child_10, 0, {self->field_4});
        }
    }
    exe::destroyArray(&local, 8, 4, kFunction_NativeString_DestroyStorage);
}

// 619C50
// to polish: block left with break, long
void HudPowerupCarousel_Update(HudPowerupCarousel* self, float x1) {
    if (self->field_3F != 0) {
        exe::HudPowerupCarousel_AnimateScroll(self, x1);
        exe::HudPowerupManagerScreen_UpdatePowerupBars(self);
        return;
    }
    do {
        exe::HudPowerupManagerScreen_UpdatePowerupBars(self);
        if (!exe::InputAction_WasPressedThisFrame(282)) {
            if (!exe::InputAction_WasPressedThisFrame(283)) break;
            do {
                const u32 value_1C = self->field_1C;
                s32 value{};
                if (value_1C == 0u) {
                    value = 0;
                }
                else {
                    if (u32(self->field_20 - s32(value_1C) >> 2) > 4u) break;
                    value = self->field_20 - s32(value_1C) >> 2;
                }
                if (self->field_4 == u32(value - 1)) return;
            } while (false);
            exe::SupportManager_PlayUnitToUnitSound(g_E198C4->supportManager_BC);
            auto* child_78 = g_E198C4->field_C0->items_78[self->field_0].get();
            callVirtual(child_78, 13, {0});
            self->field_3D = 1;
            const u32 value_1C2 = self->field_1C;
            const u32 value2 = value_1C2 != 0u ? u32(self->field_20 - s32(value_1C2) >> 2) : 0u;
            const s32 value_0 = self->field_0;
            self->field_4 = (self->field_4 + 1) % value2;
            if (value_0 < 3) {
                self->field_0 = value_0 + 1;
                exe::HudPowerupCarousel_RefreshSelectedLabel(self);
                break;
            }
            self->field_3C = 0;
        }
        else {
            const u32 value_1C3 = self->field_1C;
            if ((value_1C3 == 0u || u32(self->field_20 - s32(value_1C3) >> 2) <= 4u) && self->field_4 == 0u) return;
            exe::SupportManager_PlayUnitToUnitSound(g_E198C4->supportManager_BC);
            self->field_3D = 1;
            auto* child_782 = g_E198C4->field_C0->items_78[self->field_0].get();
            callVirtual(child_782, 13, {0});
            u32 value_1C4 = self->field_1C;
            const s32 value3 = value_1C4 != 0u ? self->field_20 - s32(value_1C4) >> 2 : 0;
            if (value_1C4 != 0u) value_1C4 = self->field_20 - s32(value_1C4) >> 2;
            const s32 value_02 = self->field_0;
            self->field_4 = u32(value3 + s32(self->field_4) - 1) % value_1C4;
            if (value_02 > 0) {
                self->field_0 = value_02 - 1;
                exe::HudPowerupCarousel_RefreshSelectedLabel(self);
                break;
            }
            self->field_3C = 1;
        }
        exe::HudPowerupCarousel_RebuildSlots(self);
        self->field_3E = 1;
        exe::HudPowerupCarousel_RefreshSelectedLabel(self);
    } while (false);
    const u32 value_4 = self->field_4;
    auto* child_C0 = g_E198C4->field_C0.get();
    auto* object = &child_C0->field_144;
    checked::checkIndex<4>(object, value_4);
    auto* string = advance(object->field_4.get()[s32(value_4)]->field_4.get(), 20);
    exe::GuiText_SetLocalisedSource(g_E198C4->supportManager_BC->guiWidget_178, 1, string, 1);
    auto* object_15 = g_E198C4.get();
    auto* child_C02 = object_15->field_C0.get();
    const u32 value_42 = self->field_4;
    auto* object2 = &child_C02->field_144;
    checked::checkIndex<4>(object2, value_42);
    const s32 value4 = at<s32>(object2->field_4.get()[s32(value_42)]->field_4, 8);
    if (value4 != 1) {
        callVirtual(object_15->supportManager_BC->field_F0.get(), 13, {1});
        callVirtual(g_E198C4->supportManager_BC->field_F4.get(), 13, {0});
        callVirtual(g_E198C4->supportManager_BC->guiIcon_1CC.get(), 13 /* SetVisible */, {0});
        callVirtual(g_E198C4->field_C0->items_78[16].get(), 13, {1});
        auto* child_C03 = g_E198C4->field_C0.get();
        const u32 value_43 = self->field_4;
        auto* object3 = &child_C03->field_144;
        checked::checkIndex<4>(object3, value_43);
        if (exe::NativeString_EqualsCStringInsensitive(object3->field_4.get()[s32(value_43)]->field_4, kText_radar_sweep)) {
            callVirtual(g_E198C4->field_C0->items_78[17].get(), 13, {1});
            return;
        }
        callVirtual(g_E198C4->field_C0->items_78[17].get(), 13, {0});
        callVirtual(g_E198C4->field_C0->items_78[18].get(), 13, {1});
        auto* result = exe::function_59AE40(&g_E198C4->field_C0->field_144, self->field_4);
        const u32 value5 = part<u8>((*result)->field_4->field_88, 0);
        const u32 value6 = (value5 & 0xFFFFFF00u) | u8(~u8(value5));
        callVirtual(g_E198C4->field_C0->items_78[19].get(), 13, {(value6 & 0xFFFFFF00u) | (value6 & 1)});
        auto* result2 = exe::function_59AE40(&g_E198C4->field_C0->field_144, self->field_4);
        const u32 value7 = (*result2)->field_4->field_88 >> 1;
        const u32 value8 = (value7 & 0xFFFFFF00u) | u8(~u8(value7));
        callVirtual(g_E198C4->field_C0->items_78[20].get(), 13, {(value8 & 0xFFFFFF00u) | (value8 & 1)});
        auto* result3 = exe::function_59AE40(&g_E198C4->field_C0->field_144, self->field_4);
        const u32 value9 = (*result3)->field_4->field_88 >> 2;
        const u32 value10 = (value9 & 0xFFFFFF00u) | u8(~u8(value9));
        callVirtual(g_E198C4->field_C0->items_78[21].get(), 13, {(value10 & 0xFFFFFF00u) | (value10 & 1)});
        auto* result4 = exe::function_59AE40(&g_E198C4->field_C0->field_144, self->field_4);
        const u32 value11 = (*result4)->field_4->field_88 >> 3;
        const u32 value12 = (value11 & 0xFFFFFF00u) | u8(~u8(value11));
        callVirtual(g_E198C4->field_C0->items_78[22].get(), 13, {(value12 & 0xFFFFFF00u) | (value12 & 1)});
        return;
    }
    callVirtual(object_15->supportManager_BC->field_F0.get(), 13, {0});
    callVirtual(g_E198C4->supportManager_BC->field_F4.get(), 13, {1});
    callVirtual(g_E198C4->supportManager_BC->guiIcon_1CC.get(), 13 /* SetVisible */, {1});
    callVirtual(g_E198C4->field_C0->items_78[16].get(), 13, {0});
    auto* child_C04 = g_E198C4->field_C0.get();
    const u32 value_44 = self->field_4;
    auto* object4 = &child_C04->field_144;
    checked::checkIndex<4>(object4, value_44);
    auto* object_28 = g_E188A8.get();
    const s32 value13 = at<s32>(pointer<u8>(at<s32>(object_28, object_28->field_18EC * 4 + 6348)), 40) * 7;
    auto* child_42 = object4->field_4.get()[s32(value_44)]->field_4.get();
    const s32 value14 = at<s32>(child_42, value13 * 8 + 40);
    auto* object5 = as<Object_37>(advance(child_42, value13 * 8 + 12));
    Object_34 local2{};
    if (value14 == 0) {
        callVirtual(g_E198C4->supportManager_BC->gui_158.get(), 34, {0, 0, 1.0f});
    }
    else {
        auto* record = exe::class_loadout_record(object5->field_20, value14);
        auto* resolveAndActivate = exe::DeviceClass_ResolveAndActivate(record->field_4->field_8->deviceClass_4, 0);
        const s32 value_7C = resolveAndActivate->field_74->field_34->field_7C;
        auto* record2 = as<Object_44>(exe::class_loadout_record(object5->field_20, object5->field_1C));
        auto* child_43 = record2->field_4.get();
        auto* resolveAndActivate2 = exe::DeviceClass_ResolveAndActivate(child_43->field_8->deviceClass_4, addressOf(child_43) & 0xFFFFFF00u);
        auto* child_34 = resolveAndActivate2->field_74->field_34.get();
        local2.field_0 = floatOf(child_34->field_90);
        local2.field_4 = floatOf(child_34->field_94);
        local2.field_8 = floatOf(child_34->field_98);
        local2.field_C = floatOf(child_34->field_9C);
        exe::GUI_SetStateTextureAndUV(g_E198C4->supportManager_BC->gui_158, 3, value_7C, &local2);
        callVirtual(g_E198C4->supportManager_BC->gui_158.get(), 34, {0, 0, 1.0f});
        callVirtual(g_E198C4->supportManager_BC->gui_158.get(), 34, {3, 0, 1.0f});
    }
    auto* child_20 = object5->field_20.get();
    Object_33 local{};
    if (child_20) {
        auto* supportManager_BC = g_E198C4->supportManager_BC.get();
        void* p = &supportManager_BC->field_42C;
        local.field_4 = supportManager_BC->field_430;
        local.field_0.address = addressOf(p);
        if (exe::function_611C50(exe::STL_IntMap_Find(p, &local2, &child_20->field_70), &local)) {
            auto* child_202 = object5->field_20.get();
            local2.field_0 = 0.0f;
            local2.field_4 = 0.0f;
            local2.field_8 = 1.0f;
            local2.field_C = 1.0f;
            const s32 addState = exe::GuiIcon_AddState(g_E198C4->supportManager_BC->guiIcon_1CC, child_202->field_D4, &local2);
            *exe::STL_Map_Subscript(&g_E198C4->supportManager_BC->field_42C, &object5->field_20->field_70) = addState;
        }
    }
    auto* child_203 = object5->field_20.get();
    if (child_203) {
        auto* supportManager_BC2 = g_E198C4->supportManager_BC.get();
        void* p2 = &supportManager_BC2->field_42C;
        local.field_4 = supportManager_BC2->field_430;
        local.field_0.address = addressOf(p2);
        if (exe::function_611C80(exe::STL_IntMap_Find(p2, &local2, &child_203->field_70), &local)) {
            auto* object_152 = g_E198C4.get();
            Object_49* table = pointer<Object_49>(object_152->supportManager_BC->guiIcon_1CC->table);
            auto* subscript = as<u16>(exe::STL_Map_Subscript(&object_152->supportManager_BC->field_42C, &object5->field_20->field_70));
            call(u32(table->field_88), g_E198C4->supportManager_BC->guiIcon_1CC, {*subscript, 0, 1.0f});
            return;
        }
    }
    callVirtual(g_E198C4->supportManager_BC->guiIcon_1CC.get(), 34 /* SelectState */, {0, 0, 1.0f});
}

// 61A400
void HudPowerupManagerScreen_AssignLists(HudPowerupManagerScreen* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    Object_50& local = argumentObject<Object_50>(1);
    Object_50& local2 = argumentObject<Object_50>(5);
    exe::function_4F60E0(&self->field_14.characters, &local);
    exe::function_4F60E0(&self->half, &local2);
    exe::HudPowerupCarousel_RefreshSelectedLabel(self);
    const s32 value_4 = local.field_4;
    if (value_4 != 0) exe::free(value_4);
    const s32 value_42 = local2.field_4;
    if (value_42 != 0) exe::free(value_42);
}

// 61A6C0
// to polish: block left with break, long
void HudPowerupManagerScreen_UpdateSelection(HudPowerupManagerScreen* self, HudPowerupCarousel* host) {
    Object_34 local{};
    do {
        u32 value{};
        Object_18* child_C0{};
        if (exe::InputAction_WasPressedThisFrame(282) && self->secondFilled == 0 && self->secondFading == 0) {
            if (!self->secondSelected) {
                auto* child_4 = self->lists144.field_4.get();
                if (!child_4 || u32(s32(self->lists144.field_8.address - addressOf(child_4)) >> 2) <= 4u) return;
            }
            do {
                exe::SupportManager_PlayUnitToUnitSound(g_E198C4->supportManager_BC);
                auto* secondSelected = self->secondSelected.get();
                if (!secondSelected) {
                    if (self->secondFirst.get() == secondSelected) self->secondFirst.address = addressOf(exe::function_59AE20(&self->lists144));
                    self->secondFirst.address = addressOf(advance(self->secondFirst.get(), -1));
                    if (!secondSelected) {
                        self->field_1F8 = 0;
                        exe::HudPowerupManagerScreen_RebuildSecondSlots(self);
                        break;
                    }
                }
                self->secondSelected.address = addressOf(advance(secondSelected, -1));
            } while (false);
            auto* child_42 = self->lists144.field_4.get();
            const s32 value2 = child_42 ? s32(self->lists144.field_8.address - addressOf(child_42)) >> 2 : 0;
            if (child_42) child_42 = pointer<Object_23>(s32(self->lists144.field_8.address - addressOf(child_42)) >> 2);
            value = u32(value2 + s32(self->field_1F4) - 1) % addressOf(child_42);
            self->field_1F4 = value;
            child_C0 = g_E198C4->field_C0.get();
        }
        else {
            if (!exe::InputAction_WasPressedThisFrame(283) || self->secondFilled != 0 || self->secondFading != 0) break;
            auto* child_43 = self->lists144.field_4.get();
            auto* object = &self->lists144;
            const s32 value3 = child_43 ? s32(object->field_8.address - addressOf(child_43)) >> 2 : 0;
            if (self->secondSelected.address >= u32(value3 - 1)) return;
            do {
                exe::SupportManager_PlayUnitToUnitSound(g_E198C4->supportManager_BC);
                host = self->secondSelected.get();
                if (host == pointer<HudPowerupCarousel>(0x3)) {
                    if (exe::function_59AE20(object) > pointer<HudPowerupCarousel>(0x4)) {
                        self->secondFirst.address = addressOf(advance(self->secondFirst.get(), 1));
                        auto* secondFirst = self->secondFirst.get();
                        if (secondFirst == exe::function_59AE20(object)) self->secondFirst.address = 0;
                    }
                    if (host == pointer<HudPowerupCarousel>(0x3)) {
                        self->field_1F8 = 1;
                        exe::HudPowerupManagerScreen_RebuildSecondSlots(self);
                        break;
                    }
                }
                host = advance(host, 1);
                self->secondSelected.address = addressOf(host);
            } while (false);
            auto* child_44 = object->field_4.get();
            const u32 value4 = child_44 ? u32(s32(object->field_8.address - addressOf(child_44)) >> 2) : 0u;
            value = (self->field_1F4 + 1) % value4;
            self->field_1F4 = value;
            child_C0 = g_E198C4->field_C0.get();
        }
        auto* result = exe::function_59AE40(&child_C0->field_184, value);
        auto* object_28 = g_E188A8.get();
        const s32 value5 = at<s32>(pointer<u8>(at<s32>(object_28, object_28->field_18EC * 4 + 6348)), 40);
        auto* child_78 = as<GuiText>(g_E198C4->field_C0->items_78[23].get());
        exe::GuiText_SetLocalisedSource(child_78, host, advance((*result)->field_4.get(), value5 * 56 + 12), 1);
        local.field_0 = self->guiWidget_D4->field_114 / 9.6e+02f;
        if (local.field_0 > self->field_254) {
            self->field_254 = local.field_0;
            callVirtual(g_E198C4->field_C0->items_78[23].get(), 13, {0});
        }
        auto* size = exe::GuiWidget_GetSize(self->guiWidget_EC);
        const float x_4 = size->field_4;
        local.field_0 = self->field_254 + 0.013f;
        self->field_234 = local.field_0;
        self->field_238 = x_4;
        exe::HudPowerupManagerScreen_RefreshSecondRows(self);
    } while (false);
    auto* child_45 = self->lists144.field_4.get();
    const u32 value6 = child_45 ? u32(s32(self->lists144.field_8.address - addressOf(child_45)) >> 2) : 0u;
    const u32 value_1F4 = self->field_1F4;
    if (value6 <= value_1F4) return;
    checked::checkIndex<4>(&self->lists144, value_1F4);
    String* string = pointer<String>(at<s32>(pointer<u8>(at<s32>(self->lists144.field_4, s32(value_1F4) * 4)), 4) + 20);
    exe::GuiText_SetLocalisedSource(g_E198C4->supportManager_BC->guiWidget_178, host, string, 1);
    auto* object_15 = g_E198C4.get();
    auto* child_C02 = object_15->field_C0.get();
    const u32 value_1F42 = self->field_1F4;
    auto* object2 = &child_C02->field_184;
    checked::checkIndex<4>(object2, value_1F42);
    const s32 value7 = at<s32>(object2->field_4.get()[s32(value_1F42)]->field_4, 8);
    if (value7 != 1) {
        auto* child_C03 = object_15->field_C0.get();
        const u32 value_1F43 = self->field_1F4;
        auto* object3 = &child_C03->field_184;
        checked::checkIndex<4>(object3, value_1F43);
        if (exe::NativeString_EqualsCStringInsensitive(object3->field_4.get()[s32(value_1F43)]->field_4, kText_radar_sweep)) {
            callVirtual(g_E198C4->field_C0->items_78[17].get(), 13, {1});
            return;
        }
        callVirtual(g_E198C4->field_C0->items_78[17].get(), 13, {0});
        callVirtual(g_E198C4->supportManager_BC->field_F0.get(), 13, {1});
        callVirtual(g_E198C4->supportManager_BC->field_F4.get(), 13, {0});
        callVirtual(g_E198C4->supportManager_BC->guiIcon_1CC.get(), 13 /* SetVisible */, {0});
        callVirtual(g_E198C4->field_C0->items_78[16].get(), 13, {1});
        callVirtual(g_E198C4->field_C0->items_78[18].get(), 13, {1});
        auto* result2 = exe::function_59AE40(&g_E198C4->field_C0->field_184, self->field_1F4);
        const u32 value8 = part<u8>((*result2)->field_4->field_88, 0);
        const s32 value9 = ((value8 & 0xFFFFFF00u) | u8(~u8(value8))) & 0xFFFFFF01u;
        callVirtual(g_E198C4->field_C0->items_78[19].get(), 13, {value9});
        auto* result3 = exe::function_59AE40(&g_E198C4->field_C0->field_184, self->field_1F4);
        const u32 value10 = (*result3)->field_4->field_88 >> 1;
        const s32 value11 = ((value10 & 0xFFFFFF00u) | u8(~u8(value10))) & 0xFFFFFF01u;
        callVirtual(g_E198C4->field_C0->items_78[20].get(), 13, {value11});
        auto* result4 = exe::function_59AE40(&g_E198C4->field_C0->field_184, self->field_1F4);
        const u32 value12 = (*result4)->field_4->field_88 >> 2;
        const s32 value13 = ((value12 & 0xFFFFFF00u) | u8(~u8(value12))) & 0xFFFFFF01u;
        callVirtual(g_E198C4->field_C0->items_78[21].get(), 13, {value13});
        auto* result5 = exe::function_59AE40(&g_E198C4->field_C0->field_184, self->field_1F4);
        const u32 value14 = (*result5)->field_4->field_88 >> 3;
        const s32 value15 = ((value14 & 0xFFFFFF00u) | u8(~u8(value14))) & 0xFFFFFF01u;
        callVirtual(g_E198C4->field_C0->items_78[22].get(), 13, {value15});
        return;
    }
    callVirtual(object_15->supportManager_BC->field_F0.get(), 13, {0});
    callVirtual(g_E198C4->supportManager_BC->field_F4.get(), 13, {1});
    callVirtual(g_E198C4->supportManager_BC->guiIcon_1CC.get(), 13 /* SetVisible */, {1});
    callVirtual(g_E198C4->field_C0->items_78[16].get(), 13, {0});
    auto* child_C04 = g_E198C4->field_C0.get();
    const u32 value_1F44 = self->field_1F4;
    auto* object4 = &child_C04->field_184;
    checked::checkIndex<4>(object4, value_1F44);
    auto* object_282 = g_E188A8.get();
    const s32 value16 = at<s32>(pointer<u8>(at<s32>(object_282, object_282->field_18EC * 4 + 6348)), 40) * 7;
    auto* child_47 = object4->field_4.get()[s32(value_1F44)]->field_4.get();
    const s32 value17 = at<s32>(child_47, value16 * 8 + 40);
    auto* object5 = as<Object_37>(advance(child_47, value16 * 8 + 12));
    if (value17 == 0) {
        callVirtual(g_E198C4->supportManager_BC->gui_158.get(), 34, {0, 0, 1.0f});
    }
    else {
        auto* record = as<Object_51>(exe::class_loadout_record(object5->field_20, value17));
        auto* resolveAndActivate = exe::DeviceClass_ResolveAndActivate(record->field_4->field_8->deviceClass_4, 0);
        const s32 value_7C = resolveAndActivate->field_74->field_34->field_7C;
        auto* record2 = as<Object_54>(exe::class_loadout_record(object5->field_20, object5->field_1C));
        auto* child_48 = record2->field_4.get();
        auto* resolveAndActivate2 = exe::DeviceClass_ResolveAndActivate(child_48->field_8->deviceClass_4, addressOf(child_48) & 0xFFFFFF00u);
        auto* child_34 = resolveAndActivate2->field_74->field_34.get();
        local.field_0 = floatOf(child_34->field_90);
        local.field_4 = floatOf(child_34->field_94);
        local.field_8 = floatOf(child_34->field_98);
        local.field_C = floatOf(child_34->field_9C);
        exe::GUI_SetStateTextureAndUV(g_E198C4->supportManager_BC->gui_158, 3, value_7C, &local);
        callVirtual(g_E198C4->supportManager_BC->gui_158.get(), 34, {0, 0, 1.0f});
        callVirtual(g_E198C4->supportManager_BC->gui_158.get(), 34, {3, 0, 1.0f});
    }
    auto* child_20 = object5->field_20.get();
    if (child_20) {
        auto* supportManager_BC = g_E198C4->supportManager_BC.get();
        const s32 value_430 = supportManager_BC->field_430;
        void* p = &supportManager_BC->field_42C;
        Object_57* find = pointer<Object_57>(exe::STL_IntMap_Find(p, &local, &child_20->field_70));
        checked::checkIteratorOwner(at<u32>(find, 0), addressOf(p));
        if (find->field_4 != value_430) {
            auto* child_202 = object5->field_20.get();
            if (child_202->field_D4 != 0) {
                local.field_0 = 0.0f;
                local.field_4 = 0.0f;
                local.field_8 = 1.0f;
                local.field_C = 1.0f;
                const s32 addState = exe::GuiIcon_AddState(g_E198C4->supportManager_BC->guiIcon_1CC, child_202->field_D4, &local);
                *exe::STL_Map_Subscript(&g_E198C4->supportManager_BC->field_42C, &object5->field_20->field_70) = addState;
            }
        }
    }
    auto* child_203 = object5->field_20.get();
    if (child_203) {
        auto* supportManager_BC2 = g_E198C4->supportManager_BC.get();
        const s32 value_4302 = supportManager_BC2->field_430;
        void* p2 = &supportManager_BC2->field_42C;
        Object_58* find2 = pointer<Object_58>(exe::STL_IntMap_Find(p2, &local, &child_203->field_70));
        checked::checkIteratorOwner(at<u32>(find2, 0), addressOf(p2));
        if (find2->field_4 != value_4302) {
            auto* object_152 = g_E198C4.get();
            Object_49* table = pointer<Object_49>(object_152->supportManager_BC->guiIcon_1CC->table);
            auto* subscript = as<u16>(exe::STL_Map_Subscript(&object_152->supportManager_BC->field_42C, &object5->field_20->field_70));
            call(u32(table->field_88), g_E198C4->supportManager_BC->guiIcon_1CC, {*subscript, 0, 1.0f});
            return;
        }
    }
    callVirtual(g_E198C4->supportManager_BC->guiIcon_1CC.get(), 34 /* SelectState */, {0, 0, 1.0f});
}

// 61B0F0
// to polish: 46 places without a name, block left with break, long
void HudPowerupManagerScreen_RebuildLists(HudPowerupManagerScreen* self) {
    auto* object = &self->field_144;
    auto* object2 = &self->lists144;
    exe::PowerUpManager_CollectActive(g_F88C30, object2, object, &self->field_154, &self->field_164, &self->field_174, 0, 0);
    auto* object_28 = g_E188A8.get();
    const s32 value = at<s32>(pointer<u8>(at<s32>(object_28, object_28->field_18EC * 4 + 6348)), 40);
    struct { Object_62 part; u8 rest[4]; } local9_{};
    Object_62& local9 = local9_.part;
    local9.field_14 = 0;
    local9.field_18.address = 0;
    local9.field_1C = 0;
    local9.field_4 = 0;
    local9.field_8.address = 0;
    local9.field_C = 0;
    u32 i = 0u;
    s32 value_14 = 0;
    Object_63* child_18 = nullptr;
    s32 value_1C = 0;
    s32 local3{};
    Object_61 local4{};
    Object_61 local5{};
    u32 local6[2]{};
    u32 local7[2]{};
    u32 local8[2]{};
    s32 stricmp{};
    String* child_4{};
    Object_61* object3{};
    Object_21* lowerBound{};
    s32 value2{};
    Object_21* child_42{};
    Object_12* object4{};
    s32 addState{};
    Ref<Object_27>* child_43{};
    s32 value3{};
    String* child_44{};
    for (; object->field_4 && i < u32(object->field_8 - s32(object->field_4.address) >> 2); ++i) {
        checked::checkIndex<4>(object, i);
        const s32 value4 = value * 56;
        auto* p = as<s32>(advance(object->field_4.get()[i]->field_4.get(), value4 + 28));
        if (value_14 != 0 && u32(s32(addressOf(child_18)) - value_14 >> 2) < u32(value_1C - value_14 >> 2)) {
            child_18->field_0 = *p;
            local9.field_18.address = addressOf(&child_18->field_4);
        }
        else {
            checked::checkIteratorRange(value_14, addressOf(child_18));
            exe::function_441F30(&local9.field_10, local6, &local9.field_10, child_18, p);
        }
        checked::checkIndex<4>(object, i);
        auto* p2 = as<s32>(advance(object->field_4.get()[i]->field_4.get(), value4 + 32));
        const s32 value_4 = local9.field_4;
        auto* child_8 = local9.field_8.get();
        if (value_4 != 0 && u32(s32(addressOf(child_8)) - value_4 >> 2) < u32(local9.field_C - value_4 >> 2)) {
            child_8->field_0 = *p2;
            local9.field_8.address = addressOf(&child_8->field_4);
        }
        else {
            checked::checkIteratorRange(value_4, addressOf(child_8));
            exe::function_441F30(&local9, local7, &local9, child_8, p2);
        }
        auto* child_C0 = g_E198C4->field_C0.get();
        auto* object5 = &child_C0->field_144;
        checked::checkIndex<4>(object5, i);
        auto* object_282 = g_E188A8.get();
        const s32 value5 = at<s32>(pointer<u8>(at<s32>(object_282, object_282->field_18EC * 4 + 6348)), 40) * 7;
        auto* child_46 = object5->field_4.get()[i]->field_4.get();
        const s32 value6 = at<s32>(child_46, value5 * 8 + 44);
        auto* object6 = as<Object_37>(advance(child_46, value5 * 8 + 12));
        if (value6 != 0) {
            auto* supportManager_BC = g_E198C4->supportManager_BC.get();
            void* p3 = &supportManager_BC->field_42C;
            local5.field_C = supportManager_BC->field_430;
            Object_65* find = pointer<Object_65>(exe::STL_IntMap_Find(p3, local8, value6 + 112));
            checked::checkIteratorOwner(at<u32>(find, 0), addressOf(p3));
            if (find->field_4 == local5.field_C) {
                auto* child_20 = object6->field_20.get();
                local9.field_20.field_0 = 0.0f;
                local9.field_20.field_4 = 0.0f;
                local9.field_20.field_8 = 1.0f;
                local9.field_20.field_C = 1.0f;
                const s32 addState2 = exe::GuiIcon_AddState(g_E198C4->supportManager_BC->guiIcon_1CC, child_20->field_D4, &local9.field_20);
                *exe::STL_Map_Subscript(&g_E198C4->supportManager_BC->field_42C, &object6->field_20->field_70) = addState2;
            }
        }
        do {
            object4 = &self->field_1B4;
            local5.field_14.address = self->field_1B4.field_4.address;
            checked::checkIndex<4>(object, i);
            child_4 = object->field_4.get()[i]->field_4.get();
            lowerBound = exe::STL_StringMapCI_LowerBound(object4, child_4);
            local4.field_4.address = addressOf(lowerBound);
            checked::checkIterator(addressOf(object4) != 0);
            child_42 = object4->field_4.get();
            local4.field_0.address = addressOf(object4);
            if (lowerBound != child_42) {
                if (child_4->length == 0) {
                    stricmp = lowerBound->field_C != 0 ? -1 : 0;
                }
                else {
                    if (lowerBound->field_C == 0) {
                        object3 = &local4;
                        break;
                    }
                    stricmp = exe::stricmp(child_4->characters, lowerBound->field_10);
                }
                if (stricmp >= 0) {
                    object3 = &local4;
                    break;
                }
            }
            local5.field_4.address = object4->field_4.address;
            local5.field_0.address = addressOf(object4);
            object3 = &local5;
        } while (false);
        auto* child_47 = object3->field_4.get();
        checked::checkIteratorOwner(object3->field_0.address, addressOf(object4));
        if (child_47 == local5.field_14.get()) {
            checked::checkIndex<4>(object, i);
            const s32 value7 = at<s32>(object->field_4.get()[i]->field_4, 208);
            if (value7 != 0) {
                auto* object7 = &self->field_48;
                s32 value8 = 4;
                for (;;) {
                    checked::checkIndex<4>(object, i);
                    child_43 = object->field_4.get();
                    child_44 = child_43[i]->field_4.get();
                    checked::checkIndex<4>(object, i);
                    value2 = at<s32>(object->field_4.get()[i]->field_4, 208);
                    addState = exe::GuiIcon_AddState(object7->guiIcon_0, value2, advance(child_44, 212));
                    object7 = advance(object7, 4);
                    value3 = value8 - 1;
                    local3 = addState;
                    if (value8 == 1) break;
                    value8 = value3;
                }
                checked::checkIndex<4>(object, i);
                at<s32>(exe::STL_StringMapCI_Subscript(&self->field_1B4, object->field_4.get()[i]->field_4), 0) = addState;
                checked::checkIndex<4>(object, i);
                auto* child_48 = object->field_4.get()[i]->field_4.get();
                (*exe::STL_Map_Subscript_6170F0(&self->field_1C0, &local3)).address = addressOf(child_48);
            }
        }
        value_1C = local9.field_1C;
        child_18 = local9.field_18.get();
        value_14 = local9.field_14;
    }
    u32 value9 = 0u;
    Object_66* object9{};
    s32 value10{};
    s32 stricmp2{};
    Object_66* object10{};
    Object_61* object11{};
    Object_21* lowerBound2{};
    s32 value11{};
    Object_21* child_410{};
    s32 addState3{};
    Object_12* object12{};
    Object_23* child_49{};
    for (;;) {
        auto* child_411 = self->lists144.field_4.get();
        auto* object8 = &self->lists144;
        if (!child_411 || value9 >= u32(s32(object8->field_8.address - addressOf(child_411)) >> 2)) break;
        do {
            object12 = &self->pictureOfName;
            local5.field_14.address = self->pictureOfName.field_4.address;
            checked::checkIndex<4>(object8, value9);
            object10 = pointer<Object_66>(at<s32>(pointer<u8>(at<s32>(object8->field_4, s32(value9) * 4)), 4));
            lowerBound2 = exe::STL_StringMapCI_LowerBound(object12, object10);
            local5.field_4.address = addressOf(lowerBound2);
            checked::checkIterator(addressOf(object12) != 0);
            child_410 = object12->field_4.get();
            local5.field_0.address = addressOf(object12);
            if (lowerBound2 != child_410) {
                if (object10->field_0 == 0) {
                    stricmp2 = lowerBound2->field_C != 0 ? -1 : 0;
                }
                else {
                    if (lowerBound2->field_C == 0) {
                        object11 = &local5;
                        break;
                    }
                    stricmp2 = exe::stricmp(object10->field_4, lowerBound2->field_10);
                }
                if (stricmp2 >= 0) {
                    object11 = &local5;
                    break;
                }
            }
            local4.field_4.address = object12->field_4.address;
            local4.field_0.address = addressOf(object12);
            object11 = &local4;
        } while (false);
        auto* child_412 = object11->field_4.get();
        checked::checkIteratorOwner(object11->field_0.address, addressOf(object12));
        if (child_412 == local5.field_14.get()) {
            checked::checkIndex<4>(object8, value9);
            const s32 value12 = at<s32>(pointer<u8>(at<s32>(pointer<u8>(at<s32>(object8->field_4, s32(value9) * 4)), 4)), 208);
            if (value12 != 0) {
                auto* object13 = &self->icon;
                s32 value13 = 4;
                for (;;) {
                    checked::checkIndex<4>(object8, value9);
                    child_49 = object8->field_4.get();
                    object9 = pointer<Object_66>(at<s32>(pointer<u8>(at<s32>(child_49, s32(value9) * 4)), 4));
                    checked::checkIndex<4>(object8, value9);
                    value11 = at<s32>(pointer<u8>(at<s32>(pointer<u8>(at<s32>(object8->field_4, s32(value9) * 4)), 4)), 208);
                    addState3 = exe::GuiIcon_AddState(object13->guiIcon_0, value11, &object9->field_D4);
                    object13 = advance(object13, 4);
                    value10 = value13 - 1;
                    local3 = addState3;
                    if (value13 == 1) break;
                    value13 = value10;
                }
                checked::checkIndex<4>(object8, value9);
                at<s32>(exe::STL_StringMapCI_Subscript(object12, at<s32>(pointer<u8>(at<s32>(object8->field_4, s32(value9) * 4)), 4)), 0) = addState3;
                checked::checkIndex<4>(object8, value9);
                Object_66* object14 = pointer<Object_66>(at<s32>(pointer<u8>(at<s32>(object8->field_4, s32(value9) * 4)), 4));
                (*exe::STL_Map_Subscript_6170F0(&self->field_1D8, &local3)).address = addressOf(object14);
            }
        }
        ++value9;
    }
    Object_60 local2{};
    exe::STL_CheckedDwordVector_CopyConstruct(&local2, &local9);
    Object_59 local{};
    exe::STL_CheckedDwordVector_CopyConstruct(&local, &local9.field_10);
    const s32 value_42 = local2.field_4;
    const s32 value_8 = local2.field_8;
    const s32 value_C = local2.field_C;
    exe::HudPowerupManagerScreen_AssignLists(&self->field_100, local.field_0, local.field_4, local.field_8, local.field_C, local2.field_0, value_42, value_8, value_C);
    const s32 value_43 = local9.field_4;
    if (value_43 != 0) exe::free(value_43);
    const s32 value_142 = local9.field_14;
    local9.field_4 = 0;
    local9.field_8.address = 0;
    local9.field_C = 0;
    if (value_142 != 0) exe::free(value_142);
}

// 61B850
// to polish: 22 places without a name
void HudPowerupManagerScreen_Enter(HudPowerupManagerScreen* self) {
    exe::HudCounters_Relayout(g_E198C4->hudCounters_C8);
    exe::GuiWidget_SetResolvedPosition(g_E198C4->supportManager_BC->guiWidget_1C4, &self->field_14);
    callVirtual(self->page.get(), 13 /* SetVisible */, {1});
    callVirtual(g_E198C4->supportManager_BC->field_12C.get(), 13, {0});
    callVirtual(g_E198C4->supportManager_BC->field_130.get(), 13, {0});
    callVirtual(g_E198C4->supportManager_BC->field_134.get(), 13, {0});
    exe::HudSupportManager_DeleteSlotClones(g_E198C4->supportManager_BC);
    exe::HudSupportManager_RebindSlots(g_E198C4->supportManager_BC);
    exe::SupportManager_PlayOpenSound(g_E198C4->supportManager_BC);
    callVirtual(g_E198C4->supportManager_BC->field_1B0.get(), 13, {1});
    callVirtual(g_E198C4->supportManager_BC->guiWidget_1C4.get(), 13 /* SetVisible */, {1});
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    string.length = bitsOf(0.2987f);
    string.characters.address = bitsOf(0.1984f);
    callVirtual(g_E198C4->supportManager_BC->guiWidget_1C4.get(), 22 /* SetSize */, {&string});
    callVirtual(g_E198C4->supportManager_BC->field_1C0.get(), 13, {0});
    callVirtual(g_E198C4->supportManager_BC->guiWidget_178.get(), 13 /* SetVisible */, {1});
    callVirtual(g_E198C4->supportManager_BC->field_1C8.get(), 13, {0});
    exe::HudPowerupManagerScreen_BindSupportWidgets(self);
    self->field_200 = 1;
    self->field_22C = 1;
    callVirtual(self->guiWidget_D4.get(), 13 /* SetVisible */, {0});
    self->field_20C = 0;
    self->field_230 = 0.0f;
    callVirtual(self->guiWidget_D4.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiWidget_E8.get(), 13 /* SetVisible */, {1});
    callVirtual(self->guiWidget_EC.get(), 13 /* SetVisible */, {1});
    callVirtual(self->guiWidget_E4.get(), 13 /* SetVisible */, {1});
    const float x_FC = self->field_FC;
    string.length = bitsOf(self->promptPosition);
    const float x_F8 = self->field_F8;
    auto* prompt = self->prompt.get();
    string.length = bitsOf(floatOf(string.length) - 0.3f);
    string.characters.address = bitsOf(x_F8);
    at<float>(&string, 8) = x_FC;
    exe::GuiWidget_SetResolvedPosition(prompt, &string);
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_E4, &string);
    self->field_248 = floatOf(resolvedPosition->length);
    self->field_24C = floatOf(resolvedPosition->characters.address);
    self->field_250 = at<float>(resolvedPosition, 8);
    self->field_110.address = addressOf(&self->field_8);
    self->field_100 = 0;
    self->field_104 = 0u;
    exe::HudPowerupManagerScreen_RebuildLists(self);
    auto* child_4 = self->field_144.field_4.get();
    if (child_4 && self->field_144.field_8 - s32(addressOf(child_4)) >> 2 != 0) {
        self->activeRow = 0;
        auto* child_C0 = g_E198C4->field_C0.get();
        auto* object = &child_C0->field_144;
        checked::checkIndex<4>(object, 0);
        auto* object_28 = g_E188A8.get();
        const s32 value = at<s32>(pointer<u8>(at<s32>(object_28, object_28->field_18EC * 4 + 6348)), 40);
        auto* string2 = advance((*object->field_4.get())->field_4.get(), value * 56 + 12);
        exe::GuiText_SetLocalisedSource(self->guiWidget_D4, 0, string2, 1);
        self->field_254 = self->guiWidget_D4->field_114 / 9.6e+02f;
        auto* size = exe::GuiWidget_GetSize(self->guiWidget_EC);
        self->field_238 = size->field_4;
        at<float>(&string, 12) = self->field_254 + 0.013f;
        self->field_234 = at<float>(&string, 12);
        auto* child_42 = self->field_144.field_4.get();
        if (!child_42) {
            self->field_204 = 0;
        }
        else {
            self->field_204 = self->field_144.field_8 - s32(addressOf(child_42)) >> 2;
        }
    }
    else {
        self->activeRow = 1;
        self->secondSelected.address = 0;
        self->secondFirst.address = 0;
        self->field_1F4 = 0u;
        auto* child_C02 = g_E198C4->field_C0.get();
        auto* object2 = &child_C02->field_184;
        checked::checkIndex<4>(object2, 0);
        auto* object_282 = g_E188A8.get();
        const s32 value2 = at<s32>(pointer<u8>(at<s32>(object_282, object_282->field_18EC * 4 + 6348)), 40);
        auto* string3 = advance((*object2->field_4.get())->field_4.get(), value2 * 56 + 12);
        exe::GuiText_SetLocalisedSource(g_E198C4->field_C0->items_78[23], 0, string3, 1);
        self->field_254 = self->guiWidget_D4->field_114 / 9.6e+02f;
        auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_EC);
        self->field_238 = size2->field_4;
        auto* object3 = &self->field_48;
        at<float>(&string, 12) = self->field_254 + 0.013f;
        self->field_234 = at<float>(&string, 12);
        s32 value3 = 4;
        for (;;) {
            callVirtual(object3->guiIcon_0.get(), 13 /* SetVisible */, {0});
            object3 = advance(object3, 4);
            const s32 value4 = value3 - 1;
            if (value3 == 1) break;
            value3 = value4;
        }
    }
    self->secondFading = 0;
    self->secondFade = 0.0f;
    const s32 value_8 = self->field_1A4.field_8;
    checked::checkIteratorRange(self->field_1A4.field_4, value_8);
    const s32 value_4 = self->field_1A4.field_4;
    checked::checkIteratorRange(value_4, self->field_1A4.field_8);
    if (value_4 != value_8) {
        const s32 value5 = self->field_1A4.field_8 - value_8 >> 2;
        const s32 value6 = value5 * 4;
        string.length = value6 + value_4;
        if (value5 > 0) exe::memmove_s(value_4, value6, value_8, value6);
        self->field_1A4.field_8 = string.length;
    }
    string.construct(pointer<char>(kText_PUM1STUSE));
    const u32 value7 = exe::AwardTracker_HasHintBeenShown(exe::AwardTracker_GetSingleton(0), &string) * 0x1000000;
    string.destroy();
    s32 characters{};
    s32 length2{};
    if (value7 >> 24 == 0u) {
        advance(&string, 12)->construct(pointer<char>(kText_PUM1STUSE));
        exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), advance(&string, 12), 0);
        characters = at<s32>(&string, 16);
        if (characters == 0) {
            exe::HudCounters_HideUnderManagerPanel(g_E198C4->hudCounters_C8);
            return;
        }
        length2 = at<s32>(&string, 12);
    }
    else {
        string.construct(pointer<char>(kText_PUMPERMANENT));
        exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string, 0);
        characters = string.characters.address;
        if (characters == 0) {
            exe::HudCounters_HideUnderManagerPanel(g_E198C4->hudCounters_C8);
            return;
        }
        length2 = string.length;
    }
    auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    exe::HudCounters_HideUnderManagerPanel(g_E198C4->hudCounters_C8);
}

// 61BEA0
// to polish: 29 places without a name, block left with break, long
void HudPowerupManagerScreen_Update(HudPowerupManagerScreen* self, s32 arg1) {
    String string3{};
    struct { String part; u8 rest[48]; } string4_{};
    String& string4 = string4_.part;
    u32 value{};
    u32 value2{};
    do {
        auto* copyActiveHintName = exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(self), &string3);
        if (copyActiveHintName->length == 0) {
            value2 = 1u;
        }
        else {
            auto* copyActiveHintName2 = exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), &string4);
            if (exe::AwardTracker_IsActiveHintBlocking(exe::AwardTracker_GetSingleton(0), copyActiveHintName2)) {
                value2 = 3u;
                value = 0x1000000u;
                break;
            }
            value2 = 3u;
        }
        value = 0u;
    } while (false);
    if (value2 & 2) {
        const s32 characters = string4.characters.address;
        value2 &= 0xFDu;
        if (characters != 0) {
            void* p = pointer<void>(string4.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    if (value2 & 1) {
        const s32 characters2 = string3.characters.address;
        value2 &= 0xFEu;
        if (characters2 != 0) {
            void* p2 = pointer<void>(string3.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
        }
    }
    if (value >> 24 != 0u || self->page->field_121 != 0 || self->prompt->field_121 != 0) return;
    auto* guiWidget_EC = self->guiWidget_EC.get();
    const float x_234 = self->field_234;
    const float x_230 = self->field_230;
    string4.characters.address = bitsOf(self->field_238);
    string4.length = bitsOf(x_230 * x_234);
    callVirtual(guiWidget_EC, 22 /* SetSize */, {&string4});
    const float x_250 = self->field_250;
    String string2{};
    string2.length = bitsOf(self->field_248);
    auto* guiWidget_EC2 = self->guiWidget_EC.get();
    string4.length = bitsOf(x_250);
    string3.length = bitsOf(self->field_24C);
    auto* size = exe::GuiWidget_GetSize(guiWidget_EC2);
    auto* guiWidget_E4 = self->guiWidget_E4.get();
    const float x = size->field_0 + floatOf(string2.length);
    at<float>(&string4, 12) = floatOf(string3.length);
    at<float>(&string4, 8) = x;
    at<float>(&string4, 16) = floatOf(string4.length);
    exe::GuiWidget_SetResolvedPosition(guiWidget_E4, advance(&string4, 8));
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_D4, advance(&string4, 20));
    auto* guiWidget_D4 = self->guiWidget_D4.get();
    string2.length = bitsOf(at<float>(resolvedPosition, 8));
    auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(guiWidget_D4, advance(&string4, 32));
    auto* guiWidget_E42 = self->guiWidget_E4.get();
    string3.length = resolvedPosition2->characters.address;
    auto* resolvedPosition3 = exe::GuiWidget_GetResolvedPosition(guiWidget_E42, advance(&string4, 44));
    string4.length = resolvedPosition3->length;
    const float x_254 = self->field_254;
    at<float>(&string4, 12) = floatOf(string3.length);
    auto* guiWidget_D42 = self->guiWidget_D4.get();
    at<float>(&string4, 16) = floatOf(string2.length);
    at<float>(&string4, 8) = floatOf(string4.length) - x_254 * 0.5f;
    exe::GuiWidget_SetResolvedPosition(guiWidget_D42, advance(&string4, 8));
    if (self->field_22C == 0) callVirtual(self->guiWidget_D4.get(), 13 /* SetVisible */, {1});
    callVirtual(g_E198C4->hudWarningScreen_C4->field_64.get(), 13, {1});
    String string{};
    string4.length = addressOf(&string);
    HudWarningScreen* hudWarningScreen_C4{};
    if (g_F88A30 == 0) {
        exe::NativeString_Assign(&string, kText_ingame_pum_annoying_message_pc);
        hudWarningScreen_C4 = g_E198C4->hudWarningScreen_C4.get();
    }
    else {
        exe::NativeString_Assign(&string, kText_ingame_pum_annoying_message_xbox);
        hudWarningScreen_C4 = g_E198C4->hudWarningScreen_C4.get();
    }
    exe::HudWarningScreen_SetWarning2Text(hudWarningScreen_C4, string.length, string.characters);
    auto* child_4 = self->field_144.field_4.get();
    if (child_4 && u32(self->field_144.field_8 - s32(addressOf(child_4)) >> 2) > 4u && self->field_13F == 0) {
        exe::HudSupportManager_ShowArrows100(g_E198C4->supportManager_BC);
    }
    else {
        exe::HudSupportManager_HideArrows100(g_E198C4->supportManager_BC);
    }
    auto* child_42 = self->lists144.field_4.get();
    if (child_42 && u32(s32(self->lists144.field_8.address - addressOf(child_42)) >> 2) > 4u && self->secondFilled == 0) {
        exe::HudSupportManager_ShowArrowsF8(g_E198C4->supportManager_BC);
    }
    else {
        exe::HudSupportManager_HideArrowsF8(g_E198C4->supportManager_BC);
    }
    u32 value3{};
    do {
        exe::NativeString_Assign(&string4, kText_PUMPERMANENT);
        auto* copyActiveHintName3 = exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), advance(&string4, 8));
        value3 = u8(value2 | 4) | 8;
        if (!exe::NativeString_NotEqualCaseInsensitive(copyActiveHintName3, &string4)) {
            auto* copyActiveHintName4 = exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), &string2);
            value3 = u8(value3 | 0x10u);
            if (copyActiveHintName4->length != 0) {
                value &= 0xFFFFFFu;
                break;
            }
        }
        auto* copyActiveHintName5 = exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), &string3);
        value3 = u8(value3 | 0x20u);
        const bool isActiveHintBlocking = exe::AwardTracker_IsActiveHintBlocking(exe::AwardTracker_GetSingleton(0), copyActiveHintName5);
        value = (value & 0xFFFFFFu) | 0x1000000u;
        if (isActiveHintBlocking) value &= 0xFFFFFFu;
    } while (false);
    if (value3 & 0x20u) {
        const s32 characters3 = string3.characters.address;
        value3 &= 0xDFu;
        if (characters3 != 0) {
            void* p3 = pointer<void>(string3.length + 1);
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, p3, 1);
        }
    }
    if (value3 & 0x10u) {
        const s32 characters4 = string2.characters.address;
        value3 &= 0xEFu;
        if (characters4 != 0) {
            void* p4 = pointer<void>(string2.length + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(characters4);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters4, p4, 1);
        }
    }
    if (value3 & 8) {
        const s32 value4 = at<s32>(&string4, 12);
        value3 &= 0xF7u;
        if (value4 != 0) {
            void* p5 = pointer<void>(at<s32>(&string4, 8) + 1);
            auto* singleton5 = exe::SizedStoragePool_GetSingleton(value4);
            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, value4, p5, 1);
        }
    }
    if (value3 & 4) string4.destroy();
    if (value >> 24 != 0u) {
        exe::NativeString_Assign(&string4, kText_PUMPERMANENT);
        exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string4, 0);
        string4.destroy();
    }
    auto* child_43 = self->field_144.field_4.get();
    const s32 value5 = child_43 ? self->field_144.field_8 - s32(addressOf(child_43)) >> 2 : 0;
    if (self->field_204 != value5) {
        auto* object = &self->field_78;
        auto* object2 = object;
        s32 value6 = 4;
        for (;;) {
            callVirtual(object2->field_0.get(), 13, {0});
            object2 = advance(object2, 4);
            const s32 value7 = value6 - 1;
            if (value6 == 1) break;
            value6 = value7;
        }
        auto* child_0 = object->field_0.get();
        self->field_100 = 0;
        self->field_104 = 0u;
        callVirtual(child_0, 13, {1});
        auto* child_44 = self->field_144.field_4.get();
        const s32 value8 = child_44 ? self->field_144.field_8 - s32(addressOf(child_44)) >> 2 : 0;
        self->field_204 = value8;
        self->field_208 = 1.0f;
        self->field_20C = 1;
    }
    if (self->field_20C != 0) {
        exe::HudPowerupManagerScreen_TickResetFade(self, arg1);
        exe::HudPowerupManagerScreen_UpdatePowerupBars(&self->field_100);
        return;
    }
    exe::HudPowerupManagerScreen_TickSlide(self, arg1);
    exe::HudPowerupManagerScreen_TickSecondFade(self, arg1);
    exe::HudPowerupManagerScreen_TickLabelFade(self, arg1);
    auto* child_45 = self->field_144.field_4.get();
    const s32 value9 = child_45 ? self->field_144.field_8 - s32(addressOf(child_45)) >> 2 : 0;
    if (self->field_204 != value9) {
        callVirtual(pointer<void>(at<s32>(&self->field_78, self->field_100 * 4)), 13, {0});
        self->field_100 = 0;
        self->field_104 = 0u;
        callVirtual(self->field_78.field_0.get(), 13, {1});
        auto* child_46 = self->field_144.field_4.get();
        const s32 value10 = child_46 ? self->field_144.field_8 - s32(addressOf(child_46)) >> 2 : 0;
        self->field_204 = value10;
    }
    do {
        auto* child_47 = self->lists144.field_4.get();
        SupportManager* supportManager_BC{};
        if (child_47 && s32(self->lists144.field_8.address - addressOf(child_47)) >> 2 != 0 && self->activeRow == 0 && exe::InputAction_WasPressedThisFrame(280) && self->field_13F == 0) {
            auto* object3 = &self->field_78;
            auto* hudPowerupCarousel = pointer<HudPowerupCarousel>(0x4);
            HudPowerupCarousel* hudPowerupCarousel2{};
            for (;;) {
                callVirtual(object3->field_0.get(), 13, {0});
                object3 = advance(object3, 4);
                hudPowerupCarousel2 = advance(hudPowerupCarousel, -1);
                if (hudPowerupCarousel == pointer<HudPowerupCarousel>(0x1)) break;
                hudPowerupCarousel = hudPowerupCarousel2;
            }
            self->activeRow = 1;
            auto* result = exe::function_59AE40(&g_E198C4->field_C0->field_184, self->field_1F4);
            auto* object_28 = g_E188A8.get();
            const s32 value11 = at<s32>(pointer<u8>(at<s32>(object_28, object_28->field_18EC * 4 + 6348)), 40);
            auto* child_78 = as<GuiText>(g_E198C4->field_C0->items_78[23].get());
            exe::GuiText_SetLocalisedSource(child_78, hudPowerupCarousel2, advance((*result)->field_4.get(), value11 * 56 + 12), 1);
            const float x2 = self->guiWidget_D4->field_114 / 9.6e+02f;
            if (x2 > self->field_254) {
                self->field_254 = x2;
                callVirtual(g_E198C4->field_C0->items_78[23].get(), 13, {hudPowerupCarousel2});
            }
            auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_EC);
            self->field_238 = size2->field_4;
            at<float>(&string4, 8) = self->field_254 + 0.013f;
            self->field_234 = at<float>(&string4, 8);
            supportManager_BC = g_E198C4->supportManager_BC.get();
        }
        else {
            auto* child_48 = self->field_144.field_4.get();
            if (!child_48 || self->field_144.field_8 - s32(addressOf(child_48)) >> 2 == 0 || self->activeRow != 1 || !exe::InputAction_WasPressedThisFrame(281) || self->secondFilled != 0) {
                break;
            }
            self->activeRow = 0;
            self->field_228 = 0;
            exe::HudPowerupCarousel_RefreshSelectedLabel(&self->field_100);
            auto* object4 = &self->highlight;
            s32 value12 = 4;
            for (;;) {
                callVirtual(object4->field_0.get(), 13, {0});
                object4 = advance(object4, 4);
                const s32 value13 = value12 - 1;
                if (value12 == 1) break;
                value12 = value13;
            }
            supportManager_BC = g_E198C4->supportManager_BC.get();
        }
        exe::SupportManager_PlayLeftRightSound(supportManager_BC);
    } while (false);
    exe::HudPowerupManagerScreen_RefreshSecondRows(self);
    auto* child_49 = self->field_144.field_4.get();
    auto* object5 = &self->field_144;
    if (!child_49 || object5->field_8 - s32(addressOf(child_49)) >> 2 == 0) self->activeRow = 1;
    if (self->activeRow == 0) {
        exe::HudPowerupCarousel_Update(&self->field_100, arg1);
    }
    else {
        exe::HudPowerupManagerScreen_UpdateSelection(self);
    }
    do {
        auto* child_410 = object5->field_4.get();
        if (child_410 && object5->field_8 - s32(addressOf(child_410)) >> 2 != 0) {
            auto* singleton6 = exe::InputManager_GetSingleton(0);
            auto* inputManager_2FFC = singleton6->field_4->inputManager_2FFC.get();
            if (inputManager_2FFC->field_B == 0) {
                auto* singleton7 = exe::InputManager_GetSingleton(inputManager_2FFC);
                if (singleton7->field_4->inputManager_2FFC->field_10 == 0) break;
            }
            if (self->activeRow != 0) {
                exe::HudPowerupManagerScreen_RefreshSecondRows(self);
                self->field_200 = 0;
                return;
            }
            auto* result2 = exe::function_59AE40(object5, self->field_104);
            exe::PowerUpManager_UseItemLocal(g_F88C30, *result2);
        }
    } while (false);
    if (self->activeRow == 0) {
        self->field_200 = 0;
        return;
    }
    exe::HudPowerupManagerScreen_RefreshSecondRows(self);
    self->field_200 = 0;
}

// 61C960
s32 function_61C960(Object_72* self, s32 arg1) {
    checked::checkIterator(at<u32>(self, 4) && u32(arg1) < u32(s32(at<u32>(self, 8) - at<u32>(self, 4)) >> 4));
    return arg1 * 16 + self->field_4;
}

// 61D710
u64 function_61D710(Object_73* self) {
    const s32 selectedData = exe::GuiListbox_GetSelectedData(self->guiListbox_D4);
    checked::checkIndex<96>(advance(self, 544), selectedData);
    return at<u64>(self->field_224, selectedData * 96);
}

// ---- functions whose arguments come in registers
void enter_614600(Cpu& c) { enterPrivate(c, 0, [&] { return HudPowerupManagerScreen_LoadLayout(incoming<HudPowerupManagerScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_61A6C0(Cpu& c) { enterPrivate(c, 0, [&] { return HudPowerupManagerScreen_UpdateSelection(incoming<HudPowerupManagerScreen*>(c.ecx), incoming<HudPowerupCarousel*>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudPowerupManagerScreen_LoadLayout), "auto_menu", "HudPowerupManagerScreen_LoadLayout", enter_614600},
    {EXE_ROW(fn::menu::HudPowerupManagerScreen_FillSecondRows), "auto_menu", "HudPowerupManagerScreen_FillSecondRows", enter_616C70},
    {EXE_ROW(fn::hud::BSP_HudPowerupCarousel_RefreshSelectedLabel), "auto_menu", "HudPowerupCarousel_RefreshSelectedLabel", GAME_MEMBER(HudPowerupCarousel_RefreshSelectedLabel)},
    {EXE_ROW(fn::hud::BSP_HudPowerupCarousel_Update), "auto_menu", "HudPowerupCarousel_Update", GAME_MEMBER(HudPowerupCarousel_Update)},
    {EXE_ROW(fn::hud::BSP_HudPowerupManagerScreen_AssignLists), "auto_menu", "HudPowerupManagerScreen_AssignLists", GAME_MEMBER(HudPowerupManagerScreen_AssignLists)},
    {s32(game::exe::fn::hud::BSP_HudPowerupManagerScreen_UpdateSelection), "auto_menu", "HudPowerupManagerScreen_UpdateSelection", enter_61A6C0},
    {EXE_ROW(fn::powerups::refresh), "auto_menu", "HudPowerupManagerScreen_RebuildLists", GAME_MEMBER(HudPowerupManagerScreen_RebuildLists)},
    {EXE_ROW(fn::menu::HudPowerupManagerScreen_Enter), "auto_menu", "HudPowerupManagerScreen_Enter", GAME_MEMBER(HudPowerupManagerScreen_Enter)},
    {EXE_ROW(fn::menu::HudPowerupManagerScreen_Update), "auto_menu", "HudPowerupManagerScreen_Update", GAME_MEMBER(HudPowerupManagerScreen_Update)},
    {EXE_ROW(fn::menu::fn_61C960), "auto_menu", "function_61C960", GAME_MEMBER(function_61C960)},
    {EXE_ROW(fn::menu::selectedXuid), "auto_menu", "function_61D710", GAME_MEMBER(function_61D710)},
};
extern "C" const x32::Fn k3a_00619C50 = GAME_MEMBER(HudPowerupCarousel_Update); extern "C" void k3_00619C50(x32::Cpu& c) { k3a_00619C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061B0F0 = GAME_MEMBER(HudPowerupManagerScreen_RebuildLists); extern "C" void k3_0061B0F0(x32::Cpu& c) { k3a_0061B0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00618980 = GAME_MEMBER(HudPowerupCarousel_RefreshSelectedLabel); extern "C" void k3_00618980(x32::Cpu& c) { k3a_00618980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061A400 = GAME_MEMBER(HudPowerupManagerScreen_AssignLists); extern "C" void k3_0061A400(x32::Cpu& c) { k3a_0061A400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061C960 = GAME_MEMBER(function_61C960); extern "C" void k3_0061C960(x32::Cpu& c) { k3a_0061C960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061D710 = GAME_MEMBER(function_61D710); extern "C" void k3_0061D710(x32::Cpu& c) { k3a_0061D710(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0061A6C0 = &::game::xmenu614600e::enter_61A6C0; extern "C" void k3_0061A6C0(x32::Cpu& c) { k3a_0061A6C0(c); }   // K3 direct target (batch 6: adapter of this module)
