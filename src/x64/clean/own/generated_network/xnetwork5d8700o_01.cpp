// xnetwork5d8700o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5d8700o_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork5d8700o {
namespace {
// 5E51D0
// to be polished: plain form, because: plain form asked for
void enter_5E51D0(Cpu& c) {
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
    push(c, game::exe::fn::eh::BSP_MultiGameLobbyScreen_Enter);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    eax = memory<u32>(game::exe::var::networkSession);
    esp -= 0x44u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebx = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    push(c, edi);
    edi = ecx;
    if (zero) goto at5E5202;
    memory<u8>(eax + 0x75) = u8(u8(ebx));
at5E5202:
    ecx = memory<u32>(game::exe::var::menus::network);
    push(c, ebx);
    push(c, 4);
    enter(c, esp, game::exe::fn::hud::BSP_MenuManager_HasScreen, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x40);  // MenuManager_HasScreen
    if (u8(eax) != 0) goto at5E534B;
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x56);  // NativeString_Assign
    eax = memory<u32>(game::exe::var::theGame);
    { const u8 left = memory<u8>(eax + 0x218C), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = ebx;
    if (zero) goto at5E5245;
    push(c, game::exe::var::text::FE_main_skirmish_title_CF2554);  // "FE.main_skirmish_title|. - |"
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignCString, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x75);  // NativeString_AssignCString
at5E5245:
    ecx = memory<u32>(game::exe::var::menu::setModeValue);
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x1C) = 2;
    enter(c, esp, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x8C);  // MultiLobbyOptionRegistry_GetSingleton
    edx = esp + 0x14;
    push(c, edx);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax + 0x10;
    enter(c, esp, game::exe::fn::network::fn_575E80, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x9E);
    ecx = eax;
    enter(c, esp, game::exe::fn::network::fn_5732C0, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0xA5);
    edx = memory<u32>(eax);
    push(c, edx);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0xB1);  // NativeString_Assign
    esi = memory<u32>(esp + 0x34);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x5C) = u8(1);
    if (zero) goto at5E52B7;
    eax = memory<u32>(esp + 0x3C);
    ebp = eax;
    push(c, 1);
    eax += esi;
    push(c, eax);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0xD2);  // NativeString_Resize
    eax = memory<u32>(esp + 0x38);
    ecx = memory<u32>(esp + 0x40);
    push(c, esi);
    push(c, eax);
    ecx += ebp;
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0xE4);  // _memcpy
    esp += 0xCu;
at5E52B7:
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x5C) = u8(u8(ebx));
    if (zero) goto at5E52D6;
    push(c, 1);
    esi += 1;
    push(c, esi);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0xFF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x106);  // SizedStoragePool_ReturnBlock
at5E52D6:
    ebp = memory<u32>(esp + 0x40);
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    eax = ebp;
    if (!zero) goto at5E52E5;
    eax = game::exe::var::data::emptyDigits;
at5E52E5:
    push(c, eax);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x11F);  // NativeString_Assign
    edx = esp + 0x34;
    push(c, edx);
    edx = 0;
    push(c, ebx);
    ecx = edx + 0xA;
    memory<u8>(esp + 0x64) = u8(2);
    enter(c, esp, game::exe::fn::app::BSP_FrontEndFrame_Select, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x134);  // FrontEndFrame_Select
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x5C) = u8(u8(ebx));
    if (zero) goto at5E5327;
    ecx = memory<u32>(esp + 0x34);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x150);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x157);  // SizedStoragePool_ReturnBlock
at5E5327:
    esi |= 0xFFFFFFFFu;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = esi;
    if (zero) goto at5E534E;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x172);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x179);  // SizedStoragePool_ReturnBlock
    goto at5E534E;
at5E534B:
    esi |= 0xFFFFFFFFu;
at5E534E:
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edi + 0x130);
    edx = memory<u32>(ecx);
    { const u8 left = memory<u8>(eax + 0x218C), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    if (!zero) goto at5E536D;
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x19A);
    push(c, ebx);
    goto at5E5372;
at5E536D:
    push(c, ebx);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x1A0);
    push(c, 1);
at5E5372:
    ecx = memory<u32>(edi + 0xB0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x1AF);
    ecx = memory<u32>(game::exe::var::menus::network);
    ecx = memory<u32>(ecx + 0x54);
    enter(c, esp, game::exe::fn::network::fn_5CE750, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x1BD);
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x218C) == u8(ebx)) goto at5E53B0;
    ecx = memory<u32>(eax + 0x18C8);
    push(c, 1);
    push(c, 1);
    push(c, ecx);
    ecx = eax + 0x1EF0;
    enter(c, esp, game::exe::fn::network::BSP_Session_RequestPlayerReady, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x1E0);  // Session_RequestPlayerReady
at5E53B0:
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = ebx;
    memory<u32>(esp + 0x30) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x1F5);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == ebx) goto at5E53E3;
    edx = memory<u32>(esp + 0x24);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::Players_Listbox);  // "Players_Listbox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x210);  // _memcpy
    esp += 0xCu;
at5E53E3:
    ecx = memory<u32>(edi + 0x14);
    push(c, 1);
    eax = esp + 0x28;
    push(c, eax);
    memory<u32>(esp + 0x64) = 3;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x22A);  // GuiWidget_FindChildByName
    memory<u32>(edi + 0xA8) = eax;
    eax = memory<u32>(esp + 0x28);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = esi;
    if (zero) goto at5E5423;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x24C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x253);  // SizedStoragePool_ReturnBlock
at5E5423:
    eax = memory<u32>(edi + 0xA8);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF2550));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF254C); x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x149) = u8(u8(ebx));
    eax = memory<u32>(edi + 0xA8);
    memory<u32>(eax + 0x12C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF2548); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x130) = x0.u[0];
    x0 = {};
    push(c, ebx);
    push(c, ecx);
    memory<u32>(eax + 0x134) = x0.u[0];
    memory<float>(esp) = float(fpu.pop());
    ecx = memory<u32>(edi + 0xA8);
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_SetField124, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x2A6);  // GuiListbox_SetField124
    eax = memory<u32>(edi + 0xA8);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF2548); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x34;
    memory<u32>(eax + 0x128) = x0.u[0];
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x38) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x2D1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebx) goto at5E54BF;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Player1_Group);  // "Player1_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x2EC);  // _memcpy
    esp += 0xCu;
at5E54BF:
    ecx = memory<u32>(edi + 0xA8);
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    memory<u32>(esp + 0x64) = 4;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x309);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = esi;
    if (zero) goto at5E54FE;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x327);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x32E);  // SizedStoragePool_ReturnBlock
at5E54FE:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x33A);
    memory<u32>(esp + 0x14) = ebx;
    esi = edi + 0x250;
at5E5514:
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x34C);  // GuiWidget_CloneSubtree
    ecx = ebp;
    memory<u32>(esi) = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x355);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x20) = float(fpu.pop());
    ecx = ebp;
    fpu.push(memory<s32>(esp + 0x14));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A258));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x1C) = float(fpu[0]);
    fpu.push(memory<float>(esp + 0x20));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x393);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(esp + 0x1C));
    ecx = memory<u32>(esi);
    fpu[0] = fpu.add(fpu[0], memory<float>(eax));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x20));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    eax = esp + 0x44;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x24));
    push(c, eax);
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x3D7);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esi);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF2534); x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x78) = u8(1);
    eax = memory<u32>(esi);
    push(c, 1);
    memory<u32>(eax + 0x30) = x0.u[0];
    x0 = {};
    push(c, 0x10u);
    ecx = esp + 0x3C;
    memory<u32>(eax + 0x34) = x0.u[0];
    memory<u32>(esp + 0x3C) = ebx;
    memory<u32>(esp + 0x40) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x409);  // NativeString_Resize
    eax = memory<u32>(esp + 0x38);
    if (eax == ebx) goto at5E55F7;
    ecx = memory<u32>(esp + 0x34);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::player_name_Text);  // "player_name_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x424);  // _memcpy
    esp += 0xCu;
at5E55F7:
    ecx = memory<u32>(esi);
    push(c, ebx);
    push(c, game::exe::var::strings::empty);
    push(c, 1);
    edx = esp + 0x40;
    push(c, edx);
    memory<u32>(esp + 0x6C) = 5;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x443);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x44A);  // GuiText_SetLocalisedCString
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E5641;
    ecx = memory<u32>(esp + 0x34);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x46A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x471);  // SizedStoragePool_ReturnBlock
at5E5641:
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x44) = ebx;
    memory<u32>(esp + 0x48) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x486);  // NativeString_Resize
    eax = memory<u32>(esp + 0x40);
    if (eax == ebx) goto at5E5674;
    ecx = memory<u32>(esp + 0x3C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::player_tag_Text);  // "player_tag_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x4A1);  // _memcpy
    esp += 0xCu;
at5E5674:
    ecx = memory<u32>(esi);
    push(c, ebx);
    push(c, game::exe::var::strings::empty);
    push(c, 1);
    edx = esp + 0x48;
    push(c, edx);
    memory<u32>(esp + 0x6C) = 6;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x4C0);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x4C7);  // GuiText_SetLocalisedCString
    eax = memory<u32>(esp + 0x40);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E56BE;
    ecx = memory<u32>(esp + 0x3C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x4E7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x4EE);  // SizedStoragePool_ReturnBlock
at5E56BE:
    eax = memory<u32>(esi);
    ecx = memory<u32>(edi + 0xA8);
    push(c, ebx);
    push(c, ebx);
    push(c, eax);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x4FE);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi);
    push(c, 1);
    eax = edi + 0xC;
    push(c, eax);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x50B);  // GuiWidget_SetListenerFields
    ecx = memory<u32>(esp + 0x14);
    eax = memory<u32>(esi);
    memory<u32>(eax + 0xD8) = ecx;
    ecx += 1;
    esi += 4;
    { const u32 left = ecx, right = 8, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = ecx;
    if (less) goto at5E5514;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x535);
    ecx = memory<u32>(edi + 0xA8);
    push(c, ebx);
    enter(c, esp, game::exe::fn::listbox::selectRow, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x541);  // GuiListbox_SelectIndex
    ecx = memory<u32>(edi + 0xA8);
    push(c, ebx);
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_SetListener, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x54D);  // GuiListbox_SetListener
    fpu.push(1.0);
    eax = memory<u32>(edi + 0xA8);
    memory<u8>(eax + 0x14A) = u8(u8(ebx));
    ecx = memory<u32>(game::exe::var::menus::network);
    edx = memory<u32>(ecx + 0x54);
    ecx = memory<u32>(edi + 0x144);
    eax = memory<u32>(ecx);
    { const u8 left = memory<u8>(edx + 0x8C), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    if (zero) goto at5E577C;
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x582);
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x148);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 2);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x59B);
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x14C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, 2);
    goto at5E57A6;
at5E577C:
    push(c, 2);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x5B0);
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x148);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x5C8);
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x14C);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, ebx);
    push(c, ebx);
at5E57A6:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x5E0);
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x5EB);  // Game_GetEffectiveGameMode
    { const u32 left = eax, right = 3, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(game::exe::var::menu::setModeValue) = eax;
    if (!carry && !zero) goto at5E57CA;
    memory<u32>(game::exe::var::menu::setModeValue2) = eax;
at5E57CA:
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x60C);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF208C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_E19594) = ecx;
    ebp = 1;
    memory<u32>(edi + 0x278) = ebp;
    memory<u8>(edi + 0x280) = u8(u8(ebx));
    memory<u8>(edi + 0x281) = u8(u8(ebx));
    memory<u32>(game::exe::var::data::data_E08958) = 0xFFFFFFFFu;
    memory<u32>(edi + 0x2D0) = x0.u[0];
    edx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(edx + 0x1FE4) != ebp) goto at5E5821;
    ecx = edi;
    enter(c, esp, game::exe::fn::network::BSP_MultiGameLobby_CurrentMapName, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x651);  // MultiGameLobby_CurrentMapName
at5E5821:
    ecx = edi;
    memory<u32>(edi + 0x10) = ebx;
    enter(c, esp, game::exe::fn::network::BSP_MultiGameLobbyScreen_RefreshSettingRows, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x65B);  // MultiGameLobbyScreen_RefreshSettingRows
    push(c, ebx);
    ecx = edi;
    enter(c, esp, game::exe::fn::network::BSP_MultiGameLobbyScreen_SetEditable, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x663);  // MultiGameLobbyScreen_SetEditable
    eax = memory<u32>(edi + 0x1C);
    if (eax != ebx) goto at5E5840;
    eax = memory<u32>(edi + 0xA4);
at5E5840:
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::network::BSP_MultiGameLobby_SetFocus, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x678);  // MultiGameLobby_SetFocus
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(ecx + 0x1FE4) != ebp) goto at5E58DC;
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x68F);  // Game_GetEffectiveGameMode
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::network::BSP_MultiGameLobby_ReadVehicleClassTypes, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x697);  // MultiGameLobby_ReadVehicleClassTypes
    memory<u32>(edi + 0x2C8) = eax;
    memory<u32>(edi + 0x2CC) = edx;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x6AE);  // Game_GetEffectiveGameMode
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::network::BSP_MultiGameLobby_SelectedMapNumberMask, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x6B6);  // MultiGameLobby_SelectedMapNumberMask
    ecx = memory<u32>(edi + 0x2CC);
    memory<u32>(edi + 0x2C0) = eax;
    eax = memory<u32>(edi + 0x2C8);
    eax |= memory<u32>(edi + 0x2C0);
    memory<u32>(edi + 0x2C4) = edx;
    ecx |= edx;
    edx = memory<u32>(game::exe::var::theGame);
    memory<u32>(edx + 0x2060) = eax;
    eax = memory<u32>(game::exe::var::theGame);
    memory<u32>(eax + 0x2064) = ecx;
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(ecx + 0x1FE4) != ebp) goto at5E58DC;
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x174);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x70C);
at5E58DC:
    push(c, ebx);
    enter(c, esp, game::exe::fn::menu::soundAnswerCall2, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x712);
    ecx = eax;
    enter(c, esp, game::exe::fn::menu::soundAnswerCall, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x719);
    ecx = memory<u32>(game::exe::var::theGame);
    setLow(eax, memory<u8>(ecx + 0x2164));
    { const u8 left = u8(eax), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    memory<u8>(edi + 0x282) = u8(u8(eax));
    if (zero) goto at5E5925;
    edx = memory<u32>(game::exe::var::menu::pleaseWait);
    memory<u8>(edx + 4) = u8(1);
    ecx = memory<u32>(edi + 0xA8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x60);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x747);
    ecx = memory<u32>(edi + 0x94);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x60);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x755);
at5E5925:
    eax = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(eax + 0x18EC);
    if (s32(eax) < s32(ebx)) goto at5E5940;
    if (s32(eax) > 7) goto at5E5940;
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_MultiGameLobbyScreen_RefreshMapAvailabilityI, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x770);  // MultiGameLobbyScreen_RefreshMapAvailabilityIcon
at5E5940:
    memory<u32>(edi + 0x2D4) = ebx;
    memory<u32>(edi + 0x10) = ebp;
    ecx = memory<u32>(game::exe::var::helpBar);
    push(c, ebx);
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandOwner_SetHelpVariant, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x785);  // MainMenuCommandOwner_SetHelpVariant
    push(c, ebp);
    push(c, 0xDu);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x44) = ebx;
    memory<u32>(esp + 0x48) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x799);  // NativeString_Resize
    eax = memory<u32>(esp + 0x40);
    if (eax == ebx) goto at5E5986;
    ecx = memory<u32>(esp + 0x3C);
    ecx += ebp;
    push(c, ecx);
    push(c, game::exe::var::text::noseart_Group);  // "noseart_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x7B3);  // _memcpy
    esp += 0xCu;
at5E5986:
    ecx = memory<u32>(edi + 0x14);
    push(c, ebp);
    edx = esp + 0x40;
    push(c, edx);
    memory<u32>(esp + 0x64) = 7;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x7CC);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x40);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E59C4;
    ecx = memory<u32>(esp + 0x3C);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x7ED);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x7F4);  // SizedStoragePool_ReturnBlock
at5E59C4:
    push(c, ebp);
    push(c, 0xAu);
    ecx = esp + 0x3C;
    memory<u32>(esp + 0x3C) = ebx;
    memory<u32>(esp + 0x40) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x808);  // NativeString_Resize
    eax = memory<u32>(esp + 0x38);
    if (eax == ebx) goto at5E59F6;
    ecx = memory<u32>(esp + 0x34);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::New_5_Text);  // "New_5_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x823);  // _memcpy
    esp += 0xCu;
at5E59F6:
    push(c, ebp);
    edx = esp + 0x38;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x64) = 8;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x83B);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x38);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E5A33;
    ecx = memory<u32>(esp + 0x34);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x85C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x863);  // SizedStoragePool_ReturnBlock
at5E5A33:
    push(c, ebp);
    push(c, game::exe::var::rdata::rdata_CE3A90);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x870);  // GuiText_SetLocalisedCString
    push(c, ebp);
    push(c, 0x16u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x884);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5E5A72;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::FE_multi_lobby_noseart);  // "FE.multi_lobby_noseart"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x89F);  // _memcpy
    esp += 0xCu;
at5E5A72:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF2318));
    push(c, ebp);
    push(c, ecx);
    edx = esp + 0x1C;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x68) = 9;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x8C1);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x5C) = 0xFFFFFFFFu;
    if (zero) goto at5E5AB7;
    ecx = memory<u32>(esp + 0x14);
    push(c, ebp);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x8E0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x8E7);  // SizedStoragePool_ReturnBlock
at5E5AB7:
    ecx = edi;
    enter(c, esp, game::exe::fn::network::BSP_MultiGameLobby_ResetSlotsOnEnter, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x8EE);  // MultiGameLobby_ResetSlotsOnEnter
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::network::BSP_Game_ResetLobbySlotsForMode, game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter + 0x8F9);  // Game_ResetLobbySlotsForMode
    ecx = memory<u32>(esp + 0x54);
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
    {s32(game::exe::fn::network::BSP_MultiGameLobbyScreen_Enter), "auto_network", "MultiGameLobbyScreen_Enter", enter_5E51D0},
};
const bool installed = install(rows);
}  // namespace
}
