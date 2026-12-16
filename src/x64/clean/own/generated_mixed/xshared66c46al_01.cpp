// xshared66c46al_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared66c46al_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared66c46al {
namespace {
// 66C46A
// to be polished: plain form, because: plain form asked for
void enter_66C46A(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    edi = esi + 0x42C;
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x20) = ecx;
    eax += 0x70u;
    push(c, eax);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0x24) = edi;
    enter(c, esp, game::exe::fn::other::STL_IntMap_Find, game::exe::fn::shared::fn_66C46A + 0x23);  // STL_IntMap_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::menu::fn_611C80, game::exe::fn::shared::fn_66C46A + 0x2A);
    if (u8(eax) == 0) goto at66C4CD;
    eax = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(esi + 0x1CC);
    ebx = memory<u32>(edx);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    ebx += 0x88u;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::shared::fn_66C46A + 0x4D);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u32>(ebx);
    push(c, ecx);
    ecx = memory<u16>(eax);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    goto at66C4E5;
at66C4CD:
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
at66C4E5:
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x7D);
    ecx = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    push(c, 6);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x8C);
    ecx = memory<u32>(esi + 0xF0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    if (zero) goto at66C50D;
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x9F);
    push(c, 0);
    goto at66C513;
at66C50D:
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0xA7);
    push(c, 1);
at66C513:
    ecx = memory<u32>(esi + 0xF4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0xB6);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    enter(c, esp, game::exe::fn::mission::supportPoints, game::exe::fn::shared::fn_66C46A + 0xC6);  // player_support_points_00946f00
    memory<float>(esp + 0x24) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x18EC);
    enter(c, esp, game::exe::fn::units::highestPoints, game::exe::fn::shared::fn_66C46A + 0xDB);  // team_support_points_cap_00942130
    memory<float>(esp + 0x28) = float(fpu.pop());
    edx = memory<u32>(esi + 0x3A4);
    edi = memory<u32>(edx + 0x124);
    ecx = memory<u32>(game::exe::var::theGame);
    memory<u32>(esp + 0x18) = edi;
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0xFA);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at66C67C;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0x10D);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at66C67C;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0x121);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at66C67C;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0x135);  // Game_GetEffectiveGameMode
    if (eax == 3) goto at66C67C;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0x149);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at66C67C;
    if (memory<u8>(esi + 0x66) != 0) goto at66C686;
    push(c, game::exe::var::text::ingame_sm_support);  // "ingame.sm_support"
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_66C46A + 0x16A);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0xE4) = 0xAu;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_66C46A + 0x183);  // GuiText_SetLocalisedSource
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x197);  // NativeString_DestroyStorage
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x1A2);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x1AC); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x18) = x1.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x1CD);
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x1DC);
    ecx = memory<u32>(esi + 0x188);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x1EB);
    esi = memory<u32>(esi + 0x184);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x1FC);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C67C:
    if (memory<u8>(esi + 0x66) == 0) goto at66C73C;
at66C686:
    push(c, game::exe::var::text::ingame_sm_support);  // "ingame.sm_support"
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_66C46A + 0x22A);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0xE4) = 3;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_66C46A + 0x243);  // GuiText_SetLocalisedSource
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x257);  // NativeString_DestroyStorage
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x262);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x1AC); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x18) = x1.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x18;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x28D);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x29C);
    ecx = memory<u32>(esi + 0x188);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x2AB);
    esi = memory<u32>(esi + 0x184);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x2BC);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C73C:
    push(c, game::exe::var::text::ingame_sm_cost);  // " / |ingame.sm_cost|.: "
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_66C46A + 0x2E0);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x34;
    memory<u32>(esp + 0xE0) = 4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_66C46A + 0x2F5);  // NativeString_FromInt
    edi = eax;
    eax = truncated(memory<float>(esp + 0x24));
    push(c, eax);
    ecx = esp + 0x58;
    memory<u8>(esp + 0xE0) = u8(5);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_66C46A + 0x30F);  // NativeString_FromInt
    push(c, eax);
    edx = game::exe::var::text::ingame_sm_cp;  // "ingame.sm_cp|.: "
    ecx = esp + 0x7C;
    memory<u8>(esp + 0xE0) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_66C46A + 0x326);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10;
    push(c, ecx);
    edx = esp + 0x64;
    setLow(ebx, 7);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_66C46A + 0x340);  // NativeString_Concat
    push(c, edi);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_66C46A + 0x355);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xE4) = u8(9);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_66C46A + 0x36B);  // GuiText_SetLocalisedSource
    ecx = esp + 0x70;
    memory<u8>(esp + 0xDC) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x37C);  // NativeString_DestroyStorage
    ecx = esp + 0x60;
    memory<u8>(esp + 0xDC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x38C);  // NativeString_DestroyStorage
    ecx = esp + 0x78;
    memory<u8>(esp + 0xDC) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x39D);  // NativeString_DestroyStorage
    ecx = esp + 0x54;
    memory<u8>(esp + 0xDC) = u8(5);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x3AE);  // NativeString_DestroyStorage
    ecx = esp + 0x30;
    memory<u8>(esp + 0xDC) = u8(4);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x3BF);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x3D3);  // NativeString_DestroyStorage
    fpu.push(memory<s32>(esp + 0x18));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at66C914;
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x3F8);  // GuiWidget_GetSize
    fpu.push(memory<float>(esi + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x28));
    eax = esp + 0x10;
    push(c, eax);
    memory<float>(esp + 0x14) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x427);
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x432);  // GuiWidget_GetSize
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x18));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x188);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x1AC));
    edx = esp + 0x10;
    push(c, edx);
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x14) = float(fpu.pop());
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x465);
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x474);
    ecx = memory<u32>(esi + 0x184);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x483);
    esi = memory<u32>(esi + 0x188);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x494);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C914:
    if (memory<u8>(esi + 0x2C1) != 0) goto at66C966;
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x4BE);  // GuiWidget_GetSize
    fpu.push(memory<float>(esi + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x180);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x28));
    eax = esp + 0x10;
    push(c, eax);
    memory<float>(esp + 0x14) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x4ED);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x4FC);
at66C966:
    ecx = memory<u32>(esi + 0x184);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x50B);
    esi = memory<u32>(esi + 0x188);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x51C);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 66EA60
// to be polished: plain form, because: plain form asked for
void enter_66EA60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_HudSupportManagerScreen_Register);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x4Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ebx = 0;
    push(c, edi);
    memory<u8>(esi + 0xA) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::weaponGroups::beginScreen, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x2E);  // FrontEndScreen_Register
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF6B04); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2A8) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF0B40); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2A4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF6B00); x0 = {}; x0.u[0] = bits; }
    edi = 1;
    push(c, edi);
    memory<u32>(esi + 0x290) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE7638); x0 = {}; x0.u[0] = bits; }
    push(c, 0x10u);
    ecx = esp + 0x28;
    memory<u8>(esi + 0x70) = u8(u8(ebx));
    memory<u8>(esi + 0x66) = u8(u8(ebx));
    memory<u32>(esi + 0x294) = x0.u[0];
    memory<u8>(esi + 0x2B0) = u8(u8(ebx));
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x93);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EB10;
    ecx = memory<u32>(esp + 0x20);
    ecx += edi;
    push(c, ecx);
    push(c, game::exe::var::text::GUI_support_full);  // "GUI_support_full"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xAD);  // _memcpy
    esp += 0xCu;
at66EB10:
    memory<u32>(esp + 0x64) = ebx;
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xB9);  // GuiManager_GetOrCreate
    push(c, ebx);
    push(c, edi);
    edx = esp + 0x28;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::weaponGroups::loadPage, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xC7);  // GuiManager_LoadPage
    memory<u32>(esi + 0x78) = eax;
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66EB50;
    ecx = memory<u32>(esp + 0x20);
    push(c, edi);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xE9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xF0);  // SizedStoragePool_ReturnBlock
at66EB50:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x14);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xF9);
    ecx = memory<u32>(esi + 0x1C4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x107);
    x0 = {};
    ecx = memory<u32>(esi + 0x158);
    eax = esp + 0x38;
    push(c, eax);
    memory<u32>(esp + 0x3C) = x0.u[0];
    memory<u32>(esp + 0x40) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, ebx);
    memory<u32>(esp + 0x48) = x0.u[0];
    memory<u32>(esp + 0x4C) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_GuiIcon_AddState, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x13B);  // GuiIcon_AddState
    ecx = memory<u32>(esi + 0x170);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x149);
    ecx = memory<u32>(esi + 0x18C);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x154);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x194) = float(fpu.pop());
    ecx = esp + 0x38;
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    memory<float>(esi + 0x198) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x170);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x175);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x19C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x1A0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x1A4) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x184);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x19A);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    push(c, edi);
    memory<u32>(esi + 0x1AC) = x0.u[0];
    x0 = {};
    ebp = 3;
    push(c, 0x27u);
    ecx = esp + 0x28;
    memory<u32>(esi + 0x45C) = ebx;
    memory<u32>(esi + 0x2B4) = ebp;
    memory<u8>(esi + 0x1E4) = u8(u8(ebx));
    memory<u32>(esi + 0x1E8) = x0.u[0];
    memory<u8>(esi + 0x30) = u8(u8(ebx));
    memory<u32>(esi + 0x5C) = edi;
    memory<u32>(esi + 0x60) = edi;
    memory<u8>(esi + 0x288) = u8(u8(ebx));
    memory<u32>(esi + 0x28C) = x0.u[0];
    memory<u32>(esi + 0x308) = ebx;
    memory<u32>(esi + 0x30C) = ebx;
    memory<u32>(esi + 0x310) = ebx;
    memory<u32>(esi + 0x314) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x20B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EC89;
    edx = memory<u32>(esp + 0x20);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::environment_environment_unavailable_fsb);  // "environment/environment_unavailable.fsb"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x226);  // _memcpy
    esp += 0xCu;
at66EC89:
    eax = esp + 0x20;
    push(c, eax);
    ecx = esp + 0x14;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::data::soundSamples);
    memory<u32>(esp + 0x6C) = 1;
    enter(c, esp, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x246);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x10);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(2);
    if (zero) goto at66ECDF;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x10) = eax;
    if (zero) goto at66ECC5;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x265);
at66ECC5:
    if (edi == ebx) goto at66ECDF;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x273);
    if (eax != 0) goto at66ECDF;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x27F);
at66ECDF:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(1);
    if (zero) goto at66ED08;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x298);
    if (eax != 0) goto at66ED04;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x2A4);
at66ED04:
    memory<u32>(esp + 0x10) = ebx;
at66ED08:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66ED2F;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x2C8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x2CF);  // SizedStoragePool_ReturnBlock
at66ED2F:
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x2E4);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66ED62;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::environment_sm_sp_to_unit_fsb);  // "environment/sm_sp_to_unit.fsb"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x2FF);  // _memcpy
    esp += 0xCu;
at66ED62:
    ecx = memory<u32>(game::exe::var::data::soundSamples);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = ebp;
    enter(c, esp, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x31B);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x14);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(4);
    if (zero) goto at66EDB8;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x14) = eax;
    if (zero) goto at66ED9A;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x33A);
at66ED9A:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
    if (zero) goto at66EDBE;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x34A);
    if (eax != 0) goto at66EDBE;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x356);
    goto at66EDBE;
at66EDB8:
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
at66EDBE:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(3);
    if (zero) goto at66EDE3;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x373);
    if (eax != 0) goto at66EDDF;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x37F);
at66EDDF:
    memory<u32>(esp + 0x10) = ebx;
at66EDE3:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66EE0A;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x3A3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x3AA);  // SizedStoragePool_ReturnBlock
at66EE0A:
    push(c, 1);
    push(c, 0x1Eu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x3BF);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EE3D;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::environment_sm_change_weap_fsb);  // "environment/sm_change_weap.fsb"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x3DA);  // _memcpy
    esp += 0xCu;
at66EE3D:
    ecx = memory<u32>(game::exe::var::data::soundSamples);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 5;
    enter(c, esp, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x3FA);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x18);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(6);
    if (zero) goto at66EE8F;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x18) = eax;
    if (zero) goto at66EE79;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x419);
at66EE79:
    if (edi == ebx) goto at66EE8F;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x423);
    if (eax != 0) goto at66EE8F;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x42F);
at66EE8F:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(5);
    if (zero) goto at66EEB4;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x444);
    if (eax != 0) goto at66EEB0;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x450);
at66EEB0:
    memory<u32>(esp + 0x10) = ebx;
at66EEB4:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66EEDB;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x474);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x47B);  // SizedStoragePool_ReturnBlock
at66EEDB:
    push(c, 1);
    push(c, 0x1Eu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x490);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EF0E;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::environment_sm_launch_unit_fsb);  // "environment/sm_launch_unit.fsb"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x4AB);  // _memcpy
    esp += 0xCu;
at66EF0E:
    ecx = memory<u32>(game::exe::var::data::soundSamples);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 7;
    enter(c, esp, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x4CB);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x20);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(8);
    if (zero) goto at66EF60;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x20) = eax;
    if (zero) goto at66EF4A;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x4EA);
at66EF4A:
    if (edi == ebx) goto at66EF60;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x4F4);
    if (eax != 0) goto at66EF60;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x500);
at66EF60:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(7);
    if (zero) goto at66EF85;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x515);
    if (eax != 0) goto at66EF81;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x521);
at66EF81:
    memory<u32>(esp + 0x10) = ebx;
at66EF85:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66EFAC;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x545);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x54C);  // SizedStoragePool_ReturnBlock
at66EFAC:
    push(c, 1);
    push(c, 0x1Fu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x561);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66EFDF;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::environment_sm_unit_to_unit_fsb);  // "environment/sm_unit_to_unit.fsb"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x57C);  // _memcpy
    esp += 0xCu;
at66EFDF:
    ecx = memory<u32>(game::exe::var::data::soundSamples);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 9;
    enter(c, esp, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x59C);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x1C);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xAu);
    if (zero) goto at66F031;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x1C) = eax;
    if (zero) goto at66F01B;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x5BB);
at66F01B:
    if (edi == ebx) goto at66F031;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x5C5);
    if (eax != 0) goto at66F031;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x5D1);
at66F031:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(9);
    if (zero) goto at66F056;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x5E6);
    if (eax != 0) goto at66F052;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x5F2);
at66F052:
    memory<u32>(esp + 0x10) = ebx;
at66F056:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66F07D;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x616);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x61D);  // SizedStoragePool_ReturnBlock
at66F07D:
    push(c, 1);
    push(c, 0x1Du);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x632);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66F0B0;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::environment_sm_left_right_fsb);  // "environment/sm_left_right.fsb"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x64D);  // _memcpy
    esp += 0xCu;
at66F0B0:
    ecx = memory<u32>(game::exe::var::data::soundSamples);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 0xBu;
    enter(c, esp, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x66D);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x24);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xCu);
    if (zero) goto at66F102;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x24) = eax;
    if (zero) goto at66F0EC;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x68C);
at66F0EC:
    if (edi == ebx) goto at66F102;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x696);
    if (eax != 0) goto at66F102;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x6A2);
at66F102:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xBu);
    if (zero) goto at66F127;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x6B7);
    if (eax != 0) goto at66F123;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x6C3);
at66F123:
    memory<u32>(esp + 0x10) = ebx;
at66F127:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66F14E;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x6E7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x6EE);  // SizedStoragePool_ReturnBlock
at66F14E:
    push(c, 1);
    push(c, 0x17u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x703);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66F181;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::environment_sm_open_fsb);  // "environment/sm_open.fsb"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x71E);  // _memcpy
    esp += 0xCu;
at66F181:
    ecx = memory<u32>(game::exe::var::data::soundSamples);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 0xDu;
    enter(c, esp, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x73E);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x28);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xEu);
    if (zero) goto at66F1D3;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x28) = eax;
    if (zero) goto at66F1BD;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x75D);
at66F1BD:
    if (edi == ebx) goto at66F1D3;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x767);
    if (eax != 0) goto at66F1D3;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x773);
at66F1D3:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xDu);
    if (zero) goto at66F1F8;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x788);
    if (eax != 0) goto at66F1F4;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x794);
at66F1F4:
    memory<u32>(esp + 0x10) = ebx;
at66F1F8:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66F21F;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x7B8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x7BF);  // SizedStoragePool_ReturnBlock
at66F21F:
    push(c, 1);
    push(c, 0x18u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x7D4);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at66F252;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::environment_sm_close_fsb);  // "environment/sm_close.fsb"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x7EF);  // _memcpy
    esp += 0xCu;
at66F252:
    ecx = memory<u32>(game::exe::var::data::soundSamples);
    edx = esp + 0x20;
    push(c, edx);
    eax = esp + 0x14;
    push(c, eax);
    memory<u32>(esp + 0x6C) = 0xFu;
    enter(c, esp, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x80F);  // SoundSampleCache_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x2C);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x10u);
    if (zero) goto at66F2A4;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x2C) = eax;
    if (zero) goto at66F28E;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x82E);
at66F28E:
    if (edi == ebx) goto at66F2A4;
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x838);
    if (eax != 0) goto at66F2A4;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x844);
at66F2A4:
    eax = memory<u32>(esp + 0x10);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0xFu);
    if (zero) goto at66F2C9;
    edi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, ebp, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x859);
    if (eax != 0) goto at66F2C5;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x865);
at66F2C5:
    memory<u32>(esp + 0x10) = ebx;
at66F2C9:
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = 0xFFFFFFFFu;
    if (zero) goto at66F2F0;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x889);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x890);  // SizedStoragePool_ReturnBlock
at66F2F0:
    x0 = {};
    memory<u32>(esi + 0x2C8) = ebx;
    memory<u8>(esi + 0x154) = u8(u8(ebx));
    memory<u8>(esi + 0x3D5) = u8(u8(ebx));
    memory<u8>(esi + 0x2DC) = u8(u8(ebx));
    memory<u8>(esi + 0x2DD) = u8(u8(ebx));
    memory<u32>(esi + 0x2E0) = x0.u[0];
    memory<u32>(esi + 0x438) = ebx;
    memory<u32>(esi + 0x448) = ebx;
    memory<u32>(esi + 0x43C) = ebx;
    memory<u32>(esi + 0x44C) = ebx;
    memory<u32>(esi + 0x440) = ebx;
    memory<u32>(esi + 0x450) = ebx;
    memory<u32>(esi + 0x444) = ebx;
    memory<u32>(esi + 0x454) = ebx;
    memory<u8>(esi + 0x2D4) = u8(u8(ebx));
    memory<u32>(esi + 0x2D8) = ebx;
    ecx = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(ecx + 0x5FC);
    edi += 0x90Cu;
    ebp = 0;
    edx = esp + 0x20;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = ebp;
    memory<u32>(esp + 0x24) = ebx;
    if (zero) goto at66F39F;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x925);  // NativeString_Resize
    { const u32 left = memory<u32>(edi), right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x20);
    if (zero) goto at66F39F;
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(esp + 0x24);
    push(c, ebp);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x93C);  // _memcpy
    esp += 0xCu;
at66F39F:
    push(c, 0x7FFFFFFFu);
    push(c, game::exe::var::rdata::rdata_CE7898);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x6C) = 0x11u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x95A);  // NativeString_ReverseFindAnyByte
    if (eax != 0xFFFFFFFFu) goto at66F3D7;
    push(c, 0x7FFFFFFFu);
    push(c, game::exe::var::rdata::rdata_CE7894);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x972);  // NativeString_ReverseFindAnyByte
    if (eax == 0xFFFFFFFFu) goto at66F448;
at66F3D7:
    edx = ebp;
    edx -= eax;
    edx -= 5;
    push(c, edx);
    eax += 1;
    push(c, eax);
    eax = esp + 0x40;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x991);  // NativeString_Substring
    edi = eax;
    ecx = esp + 0x20;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x12u);
    if (zero) goto at66F424;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x9AA);  // NativeString_Resize
    { const u32 left = memory<u32>(edi), right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x20);
    if (zero) goto at66F424;
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x24);
    push(c, ebp);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x9C1);  // _memcpy
    esp += 0xCu;
at66F424:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66F448;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x9E1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x9E8);  // SizedStoragePool_ReturnBlock
at66F448:
    if (ebp <= 0x14u) goto at66F48D;
    push(c, 0x14u);
    push(c, ebx);
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x9FE);  // NativeString_Substring
    edi = eax;
    edx = esp + 0x20;
    { const u32 left = edx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x13u);
    if (zero) goto at66F4D0;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xA19);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at66F4D0;
    eax = memory<u32>(esp + 0x20);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x24);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    goto at66F4C8;
at66F48D:
    push(c, ebp);
    push(c, ebx);
    eax = esp + 0x40;
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xA3D);  // NativeString_Substring
    edi = eax;
    ecx = esp + 0x20;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x14u);
    if (zero) goto at66F4D0;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xA56);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at66F4D0;
    edx = memory<u32>(esp + 0x20);
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(esp + 0x24);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
at66F4C8:
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xA6D);  // _memcpy
    esp += 0xCu;
at66F4D0:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66F4F4;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xA8D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xA94);  // SizedStoragePool_ReturnBlock
at66F4F4:
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xA9F);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at66F682;
    if (eax == 9) goto at66F682;
    if (eax > 7) goto at66F61B;
    switch (eax) {
    case 0: goto at66F521;
    case 1: goto at66F563;
    case 2: goto at66F57D;
    case 3: goto at66F597;
    case 4: goto at66F5AC;
    case 5: goto at66F5C9;
    case 6: goto at66F5E6;
    case 7: goto at66F5FE;
    default: x32::trap(c, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xABA); return;
    }
at66F521:
    push(c, game::exe::var::text::ICS);  // "_ICS"
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xACF);  // NativeString_Assign
    memory<u8>(esp + 0x64) = u8(0x15u);
at66F534:
    edx = esp + 0x18;
    push(c, edx);
at66F539:
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xAE2);  // NativeString_Append
    ecx = memory<u32>(esp + 0x1C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66F682;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    goto at66F676;
at66F563:
    push(c, game::exe::var::text::ICM);  // "_ICM"
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xB11);  // NativeString_Assign
    eax = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x16u);
    push(c, eax);
    goto at66F539;
at66F57D:
    push(c, game::exe::var::text::ICL);  // "_ICL"
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xB2B);  // NativeString_Assign
    ecx = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x17u);
    push(c, ecx);
    goto at66F539;
at66F597:
    push(c, game::exe::var::text::ICH);  // "_ICH"
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xB45);  // NativeString_Assign
    memory<u8>(esp + 0x64) = u8(0x18u);
    goto at66F534;
at66F5AC:
    push(c, game::exe::var::rdata::rdata_CF1308);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xB5A);  // NativeString_Assign
    eax = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x19u);
    push(c, eax);
    goto at66F539;
at66F5C9:
    push(c, game::exe::var::rdata::rdata_CF1304);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xB77);  // NativeString_Assign
    ecx = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x1Au);
    push(c, ecx);
    goto at66F539;
at66F5E6:
    push(c, game::exe::var::rdata::rdata_CF1300);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xB94);  // NativeString_Assign
    memory<u8>(esp + 0x64) = u8(0x1Bu);
    goto at66F534;
at66F5FE:
    push(c, game::exe::var::rdata::rdata_CF12FC);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xBAC);  // NativeString_Assign
    eax = esp + 0x18;
    memory<u8>(esp + 0x64) = u8(0x1Cu);
    push(c, eax);
    goto at66F539;
at66F61B:
    push(c, game::exe::var::text::xxx);  // "_xxx"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xBC9);  // NativeString_Assign
    edi = memory<u32>(esp + 0x38);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x3C);
    memory<u8>(esp + 0x64) = u8(0x1Du);
    if (zero) goto at66F666;
    eax = memory<u32>(esp + 0x20);
    ecx = edi + eax;
    push(c, 1);
    push(c, ecx);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xBF1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    edx = memory<u32>(esp + 0x24);
    push(c, edi);
    edx += eax;
    push(c, ebp);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xC03);  // _memcpy
    esp += 0xCu;
at66F666:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66F682;
    push(c, 1);
    edi += 1;
    push(c, edi);
    push(c, ebp);
at66F676:
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xC1B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xC22);  // SizedStoragePool_ReturnBlock
at66F682:
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x6C) = u8(0x1Eu);
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xC44);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x1C);
    if (ebp == ebx) goto at66F6C2;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::dds);  // ".dds"
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xC5F);  // _memcpy
    esp += 0xCu;
at66F6C2:
    edx = esp + 0x20;
    push(c, edx);
    edx = game::exe::var::text::interface_textures_gui_radarshots;  // "interface/textures/gui/radarshots/"
    ecx = esp + 0x14;
    memory<u8>(esp + 0x68) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xC7A);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0x3C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x6C) = u8(0x20u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xC90);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x28;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x21u);
    if (zero) goto at66F727;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xCAD);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at66F727;
    ecx = memory<u32>(esp + 0x28);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x2C);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xCC4);  // _memcpy
    esp += 0xCu;
at66F727:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x20u);
    if (zero) goto at66F74B;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xCE4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xCEB);  // SizedStoragePool_ReturnBlock
at66F74B:
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x1Fu);
    if (zero) goto at66F76F;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xD08);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xD0F);  // SizedStoragePool_ReturnBlock
at66F76F:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(0x1Eu);
    if (zero) goto at66F78F;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xD28);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xD2F);  // SizedStoragePool_ReturnBlock
at66F78F:
    x0 = {};
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1C0);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0x50) = x0.u[0];
    memory<u32>(esp + 0x54) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, ebx);
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<u32>(esp + 0x60) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xD68);  // GUI_SetStateTexture
    eax = memory<u32>(game::exe::var::theGame);
    fpu.push(memory<float>(eax + 0x711C));
    eax += 0x711Cu;
    memory<float>(esi + 0x460) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x464) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x468) = float(fpu.pop());
    eax = memory<u32>(game::exe::var::theGame);
    fpu.push(memory<float>(eax + 0x7128));
    eax += 0x7128u;
    memory<float>(esi + 0x46C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x470) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x474) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x1C0);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xDC3);  // GuiWidget_GetSize
    fpu.push(memory<float>(esi + 0x46C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x460));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEF1C8));
    memory<u32>(esp + 0x38) = x0.u[0];
    fpu[1] = fpu.div(fpu[1], fpu[0]);
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x3C) = x0.u[0];
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x468));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x474));
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at66F878;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    goto at66F87E;
at66F878:
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
at66F87E:
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x1C0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    edx = esp + 0x30;
    push(c, edx);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x3C));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x38) = float(fpu.pop());
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xE6E);
    fpu.push(memory<float>(esi + 0x468));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEF1D0));
    ecx = memory<u32>(esi + 0x1C0);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEF1C8));
    fpu[2] = fpu.div(fpu[2], fpu[0]);
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(0.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[0] = fpu.add(fpu[0], fpu[1]);
    memory<float>(esp + 0x3C) = float(fpu.pop());
    eax = memory<u32>(esp + 0x3C);
    fpu.push(memory<float>(esi + 0x474));
    fpu[0] = fpu.sub(fpu[0], fpu[4]);
    fpu[0] = fpu.div(fpu[0], fpu[5]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x460));
    fpu[0] = fpu.sub(fpu[0], fpu[3]);
    fpu[0] = fpu.div(fpu[0], fpu[4]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], fpu[2]);
    memory<float>(esp + 0x38) = float(fpu.pop());
    edx = memory<u32>(esp + 0x38);
    fpu.push(memory<float>(esi + 0x46C));
    memory<u32>(ecx + 0x118) = edx;
    fpu[3] = fpu.sub(fpu[0], fpu[3]); fpu.drop();
    memory<u32>(ecx + 0x11C) = eax;
    std::swap(fpu[0], fpu[2]);
    eax = memory<u32>(esp + 0x44);
    fpu[3] = fpu.div(fpu[0], fpu[3]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x40) = float(fpu.pop());
    edx = memory<u32>(esp + 0x40);
    memory<u32>(ecx + 0x120) = edx;
    edx = memory<u32>(ecx);
    memory<u32>(ecx + 0x124) = eax;
    eax = memory<u32>(edx + 0x8C);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xF2A);
    ecx = memory<u32>(esi + 0x1D8);
    edx = memory<u32>(ecx);
    push(c, ebx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xF38);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x1D8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xF51);
    memory<u8>(esi + 4) = u8(u8(ebx));
    memory<u8>(esi + 8) = u8(u8(ebx));
    ecx = memory<u32>(esi + 0x40C);
    edx = memory<u32>(ecx + 4);
    edi = esi + 0x408;
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_66CC80, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xF6E);
    eax = memory<u32>(edi + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(edi + 4);
    memory<u32>(edi + 8) = ebx;
    memory<u32>(eax) = eax;
    edi = memory<u32>(edi + 4);
    memory<u32>(edi + 8) = edi;
    memory<u8>(esi + 9) = u8(u8(ebx));
    ecx = memory<u32>(esi + 0x1F0);
    ecx = memory<u32>(ecx);
    eax = esi + 0x1EC;
    edi = esi + 0x208;
    memory<u32>(esi + 0x300) = eax;
    memory<u32>(esi + 0x304) = ecx;
    memory<u32>(esi + 0x318) = ebx;
    memory<u32>(esi + 0x320) = ebx;
    memory<u32>(esi + 0x324) = ebx;
    memory<u32>(esi + 0x32C) = ebx;
    memory<u32>(esi + 0x330) = ebx;
    memory<u32>(esi + 0x334) = ebx;
    ecx = memory<u32>(edi + 0x14);
    if (ecx == ebx) goto at66FA3A;
    edx = edi;
    enter(c, esp, game::exe::fn::entity::watchEnds, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0xFD7);  // Observer_UnregisterPair
    memory<u32>(edi + 0x14) = ebx;
at66FA3A:
    x0 = {};
    edx = esi + 0x2D0;
    ecx = esi + 0x338;
    memory<u32>(esi + 0x298) = ebx;
    memory<u32>(esi + 0x3D0) = x0.u[0];
    memory<u8>(esi + 0x3D4) = u8(u8(ebx));
    memory<u8>(esi + 0x204) = u8(u8(ebx));
    memory<u32>(esi + 0x3D8) = ebx;
    memory<u8>(esi + 0x3DC) = u8(1);
    enter(c, esp, game::exe::fn::hud::BSP_SupportSites_BuildWithIcons, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x1015);  // SupportSites_BuildWithIcons
    eax = memory<u32>(esp + 0x2C);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esi + 0x479) = u8(u8(ebx));
    memory<u32>(esi + 0x47C) = edi;
    memory<u8>(esp + 0x64) = u8(0x11u);
    if (zero) goto at66FAA8;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x1041);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x1048);  // SizedStoragePool_ReturnBlock
at66FAA8:
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = edi;
    if (zero) goto at66FACB;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x1064);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManagerScreen_Register + 0x106B);  // SizedStoragePool_ReturnBlock
at66FACB:
    ecx = memory<u32>(esp + 0x5C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_66C46A), "auto_mixed", "sub_66C46A", enter_66C46A},
    {s32(game::exe::fn::hud::BSP_HudSupportManagerScreen_Register), "auto_mixed", "HudSupportManagerScreen_Register", enter_66EA60},
};
const bool installed = install(rows);
}  // namespace
}
