// xmenu5e8b20c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5e8b20c_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu5e8b20c {
namespace {
// 5E8B20
// to be polished: plain form, because: plain form asked for
void enter_5E8B20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_MultiMainMenuScreen_Enter);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x54u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebx = 0;
    memory<u32>(esp + 0x14) = ebx;
    esi = ecx;
    ecx = memory<u32>(game::exe::var::networkSession);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x198);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x3A);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esi + 0x14) = u8(u8(eax));
    ecx = esp + 0x40;
    if (zero) goto at5E8B7A;
    push(c, game::exe::var::text::FE_pc_main_live_title);  // "FE_pc.main_live_title"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x4F);  // NativeString_Assign
    eax = esp + 0x40;
    memory<u32>(esp + 0x6C) = ebx;
    push(c, eax);
    goto at5E8B91;
at5E8B7A:
    push(c, game::exe::var::text::FE_pc_main_lan_title);  // "FE_pc.main_lan_title"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x64);  // NativeString_Assign
    ecx = esp + 0x40;
    memory<u32>(esp + 0x6C) = 1;
    push(c, ecx);
at5E8B91:
    push(c, ebx);
    edx = 0;
    ecx = 0;
    enter(c, esp, game::exe::fn::app::BSP_FrontEndFrame_Select, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x7B);  // FrontEndFrame_Select
    ecx = memory<u32>(esp + 0x44);
    edi |= 0xFFFFFFFFu;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = edi;
    if (zero) goto at5E8BC1;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x9A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xA1);  // SizedStoragePool_ReturnBlock
at5E8BC1:
    ecx = 2;
    enter(c, esp, game::exe::fn::app::BSP_FrontEndFrame_SetFlag, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xAB);  // FrontEndFrame_SetFlag
    ecx = memory<u32>(esi + 0xD0);
    edx = esp + 0x54;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xBB);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    ecx = memory<u32>(esi + 0x24);
    memory<float>(esp + 0x28) = float(fpu.pop());
    eax = esp + 0x40;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xCE);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF2960); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    ecx = memory<u32>(esi + 0x20);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x20));
    eax = esi + 8;
    push(c, eax);
    memory<u32>(esp + 0x20) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::text::UUUUUUu));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2F8));
    memory<float>(esp + 0x18) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_SetListener, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x106);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u8>(esi + 0x14);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x60);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x115);
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u8>(esi + 0x14);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x124);
    setLow(eax, memory<u8>(esi + 0x14));
    ecx = memory<u32>(esi + 0x20);
    setLow(edx, (u8(eax) == 0) ? 1 : 0);
    push(c, 1);
    memory<u8>(ecx + 0x77) = u8(u8(edx));
    push(c, 0x10u);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = ebx;
    memory<u32>(esp + 0x44) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x147);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebx) goto at5E8C85;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::MainListbox_Text);  // "MainListbox_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x162);  // _memcpy
    esp += 0xCu;
at5E8C85:
    ecx = memory<u32>(esi + 0x20);
    push(c, 1);
    edx = esp + 0x3C;
    push(c, edx);
    memory<u32>(esp + 0x74) = 2;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x17C);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0x20) = eax;
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = edi;
    if (zero) goto at5E8CC3;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x19C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x1A3);  // SizedStoragePool_ReturnBlock
at5E8CC3:
    ecx = memory<u32>(esp + 0x20);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x1AE);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x20);
    push(c, 0);
    push(c, 0);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_InsertRowWithData, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x1BE);  // GuiListbox_InsertRowWithData
    ebp = memory<u32>(ebx * 4 + game::exe::var::data::data_E08964);
    eax = 0;
    memory<u32>(esp + 0x40) = eax;
    memory<u32>(esp + 0x44) = eax;
    eax = ebp;
    edx = eax + 1;
at5E8CF4:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at5E8CF4;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x48;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x1EB);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == 0) goto at5E8D25;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x202);  // _memcpy
    esp += 0xCu;
at5E8D25:
    fpu.push(memory<float>(esp + 0x14));
    push(c, 1);
    push(c, ecx);
    edx = esp + 0x48;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x78) = 3;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x223);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x44);
    ebp |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x6C) = ebp;
    if (zero) goto at5E8D69;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x242);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x249);  // SizedStoragePool_ReturnBlock
at5E8D69:
    fpu.push(memory<float>(edi + 0x114));
    ecx = esp + 0x28;
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5E8D8F;
    ecx = esp + 0x14;
at5E8D8F:
    fpu.push(memory<float>(esp + 0x1C));
    eax = ecx;
    fpu.push(memory<float>(ecx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5E8DA1;
    eax = esp + 0x1C;
at5E8DA1:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ebx += 1;
    { const u32 left = ebx, right = 2, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    if (less) goto at5E8CC3;
    ecx = memory<u32>(esi + 0x24);
    eax = esi + 8;
    push(c, eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_SetListener, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x2A3);  // GuiListbox_SetListener
    { const u8 left = memory<u8>(esi + 0x14), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x24);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x60);
    setLow(edx, (zero) ? 1 : 0);
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x2B5);
    { const u8 left = memory<u8>(esi + 0x14), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x24);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    setLow(eax, (zero) ? 1 : 0);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x2C7);
    { const u8 left = memory<u8>(esi + 0x14), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x24);
    setLow(eax, (zero) ? 1 : 0);
    setLow(eax, (u8(eax) == 0) ? 1 : 0);
    push(c, 1);
    memory<u8>(ecx + 0x77) = u8(u8(eax));
    edi = 0;
    push(c, 0x10u);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x2F0);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == edi) goto at5E8E2E;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::MainListbox_Text);  // "MainListbox_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x30B);  // _memcpy
    esp += 0xCu;
at5E8E2E:
    ecx = memory<u32>(esi + 0x24);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    memory<u32>(esp + 0x74) = 4;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x325);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0x20) = eax;
    eax = memory<u32>(esp + 0x44);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = ebp;
    if (zero) goto at5E8E6C;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x345);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x34C);  // SizedStoragePool_ReturnBlock
at5E8E6C:
    ebx = 0;
    setLow(ebx, (memory<u8>(esi + 0x14) == u8(ebx)) ? 1 : 0);
    if (s32(ebx) >= 3) goto at5E8F75;
    ecx = ecx;
at5E8E80:
    ecx = memory<u32>(esp + 0x20);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x36B);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(esi + 0x24);
    push(c, 0);
    push(c, 0);
    edi = eax;
    push(c, ebx);
    push(c, edi);
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_InsertRowWithData, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x37B);  // GuiListbox_InsertRowWithData
    ebp = memory<u32>(ebx * 4 + game::exe::var::data::data_E08974);
    eax = 0;
    memory<u32>(esp + 0x38) = eax;
    memory<u32>(esp + 0x3C) = eax;
    eax = ebp;
    edx = eax + 1;
at5E8EB1:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at5E8EB1;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x3A8);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == 0) goto at5E8EE2;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x3BF);  // _memcpy
    esp += 0xCu;
at5E8EE2:
    fpu.push(memory<float>(esp + 0x14));
    push(c, 1);
    push(c, ecx);
    edx = esp + 0x40;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x78) = 5;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x3E0);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x3C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 0xFFFFFFFFu;
    if (zero) goto at5E8F27;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x400);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x407);  // SizedStoragePool_ReturnBlock
at5E8F27:
    fpu.push(memory<float>(edi + 0x114));
    ecx = esp + 0x28;
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5E8F4D;
    ecx = esp + 0x14;
at5E8F4D:
    fpu.push(memory<float>(esp + 0x1C));
    eax = ecx;
    fpu.push(memory<float>(ecx));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at5E8F5F;
    eax = esp + 0x1C;
at5E8F5F:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    ebx += 1;
    { const u32 left = ebx, right = 3, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x1C) = x0.u[0];
    if (less) goto at5E8E80;
at5E8F75:
    ecx = memory<u32>(esi + 0x24);
    push(c, 1);
    push(c, 1);
    enter(c, esp, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x461);  // GuiListbox_ResetHighlight
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2F8));
    ebp = 0;
    push(c, ebp);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x20);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_SetField124, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x482);  // GuiListbox_SetField124
    ecx = memory<u32>(esi + 0x20);
    enter(c, esp, game::exe::fn::menu::firstUsableRow, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x48A);  // GuiListbox_SelectFirstSelectable
    fpu.push(memory<float>(esp + 0x28));
    push(c, ebp);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x24);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiListbox_SetField124, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x49B);  // GuiListbox_SetField124
    eax = memory<u32>(esi + 0xF4);
    { const u32 left = eax, right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x24);
    if (zero) goto at5E8FD1;
    push(c, eax);
    enter(c, esp, game::exe::fn::listbox::selectRow, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x4AF);  // GuiListbox_SelectIndex
    goto at5E8FD6;
at5E8FD1:
    enter(c, esp, game::exe::fn::menu::firstUsableRow, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x4B6);  // GuiListbox_SelectFirstSelectable
at5E8FD6:
    ebx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(game::exe::var::users);
    ebx += 0x650u;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_XenonSystemManager_IsLiveEnabledAccount, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x4D1);  // XenonSystemManager_IsLiveEnabledAccount
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = game::exe::var::text::FE_multi_gamertag;  // "FE.multi_gamertag"
    if (!zero) goto at5E8FFF;
    eax = game::exe::var::text::FE_multi_playername;  // "FE.multi_playername"
at5E8FFF:
    ecx = memory<u32>(esi + 0x30);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x4EA);  // GuiText_SetLocalisedCString
    { const u32 left = memory<u32>(ebx + 0x50), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = ebx + 0x50;
    if (!carry && !zero) goto at5E9015;
    edi = ebx + 0x3C;
at5E9015:
    eax = esp + 0x30;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x30) = ebp;
    memory<u32>(esp + 0x34) = ebp;
    if (zero) goto at5E904D;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x513);  // NativeString_Resize
    if (memory<u32>(edi) == ebp) goto at5E904D;
    ecx = memory<u32>(esp + 0x30);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x34);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x52A);  // _memcpy
    esp += 0xCu;
at5E904D:
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 6;
    if (zero) goto at5E907D;
    push(c, game::exe::var::text::globals_newplayer);  // "globals.newplayer"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x548);  // __stricmp
    esp += 8;
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at5E907D;
    push(c, 1);
    ecx = esp + 0x34;
    push(c, ecx);
    goto at5E9083;
at5E907D:
    push(c, ebp);
    edx = esp + 0x34;
    push(c, edx);
at5E9083:
    ecx = memory<u32>(esi + 0x34);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x56B);  // GuiText_SetLocalisedSource
    ecx = ebx;
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x572);  // SessionFilter_ReadRankSetting
    ebp = u8(eax);
    ebp -= 1;
    if (s32(ebp) >= 0) goto at5E909E;
    ebp = 0;
    goto at5E90A8;
at5E909E:
    if (s32(ebp) <= 19) goto at5E90A8;
    ebp = 0x13u;
at5E90A8:
    eax = memory<u32>(ebp * 4 + game::exe::var::data::data_E08E00);
    ecx = memory<u32>(esi + 0x44);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x59A);  // GuiText_SetLocalisedCString
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x50);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edi = 0;
    push(c, edi);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x5B1);
    ecx = memory<u32>(esi + 0x38);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x5BC);
    ecx = memory<u32>(esi + 0x3C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x5C7);
    ecx = memory<u32>(esi + 0x54);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x5D2);
    ecx = memory<u32>(esi + 0x58);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x5DD);
    ecx = memory<u32>(esi + 0x5C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x5E8);
    ecx = ebx;
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x5EF);  // SessionFilter_ReadRankSetting
    if (u8(eax) == 0x14u) goto at5E918F;
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = edi;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x608);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == edi) goto at5E9146;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::RANK);  // "RANK"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x623);  // _memcpy
    esp += 0xCu;
at5E9146:
    ecx = memory<u32>(game::exe::var::mission::awards);
    edx = esp + 0x28;
    push(c, edx);
    ecx += 0x10u;
    memory<u8>(esp + 0x70) = u8(7);
    memory<u32>(esp + 0x1C) = 1;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x646);  // AwardTable_FindRecord
    edi = eax;
    ecx = memory<u32>(edi + 0x48);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebx = ebp + 1;
    if (zero) goto at5E917E;
    eax = memory<u32>(edi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at5E9183;
at5E917E:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x663);  // LIBCRT_unmatched_00bf6713
at5E9183:
    eax = memory<u32>(edi + 0x48);
    ecx = memory<u32>(eax + ebx * 4);
    memory<u32>(esp + 0x20) = ecx;
    goto at5E9193;
at5E918F:
    memory<u32>(esp + 0x20) = edi;
at5E9193:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 1); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 6;
    if (zero) goto at5E91C9;
    memory<u32>(esp + 0x18) &= 0xFFFFFFFEu;
    if (memory<u32>(esp + 0x2C) == 0) goto at5E91C9;
    eax = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x6A2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x6A9);  // SizedStoragePool_ReturnBlock
at5E91C9:
    ecx = memory<u32>(esp + 0x14);
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x6B2);  // SessionFilter_ReadRankSetting
    edi = 0;
    if (u8(eax) <= 1) goto at5E924A;
    push(c, 1);
    push(c, 4);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x6CD);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x44);
    if (ebx == edi) goto at5E920B;
    eax = memory<u32>(esp + 0x40);
    eax += 1;
    push(c, eax);
    push(c, game::exe::var::text::RANK);  // "RANK"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x6E8);  // _memcpy
    esp += 0xCu;
at5E920B:
    memory<u32>(esp + 0x18) |= 2;
    ecx = esp + 0x40;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::awards);
    ecx += 0x10u;
    memory<u8>(esp + 0x70) = u8(8);
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x708);  // AwardTable_FindRecord
    edi = eax;
    ecx = memory<u32>(edi + 0x48);
    if (ecx == 0) goto at5E923D;
    eax = memory<u32>(edi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at5E9242;
at5E923D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x722);  // LIBCRT_unmatched_00bf6713
at5E9242:
    edx = memory<u32>(edi + 0x48);
    edi = memory<u32>(edx + ebp * 4);
    goto at5E924E;
at5E924A:
    ebx = memory<u32>(esp + 0x44);
at5E924E:
    { const u8 result = u8(memory<u8>(esp + 0x18) & 2); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 6;
    if (zero) goto at5E9278;
    if (ebx == 0) goto at5E9278;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x751);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x758);  // SizedStoragePool_ReturnBlock
at5E9278:
    ebx = memory<u32>(esp + 0x14);
    ecx = memory<u32>(ebx + 0x64);
    enter(c, esp, game::exe::fn::script::BSP_MissionProgress_SumMultiScores, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x764);  // MissionProgress_SumMultiScores
    { const u32 left = memory<u32>(ebx + 0x30), right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ebp = eax;
    if (!zero) goto at5E928F;
    memory<u32>(ebx + 0x30) = ebp;
at5E928F:
    ecx = memory<u32>(esp + 0x20);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = 0;
    if (ecx != edx) goto at5E92AF;
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x18) = x0.u[0];
    goto at5E92F7;
at5E92AF:
    eax = memory<u32>(ebx + 0x30);
    if (s32(eax) < s32(edi)) goto at5E92D2;
    eax -= edi;
    memory<u32>(esp + 0x28) = eax;
    fpu.push(memory<s32>(esp + 0x28));
    eax = ecx;
    eax -= edi;
    memory<u32>(esp + 0x28) = eax;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x28));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    goto at5E92DB;
at5E92D2:
    x0 = {};
    memory<u32>(esp + 0x1C) = x0.u[0];
at5E92DB:
    eax = ebp;
    eax -= edi;
    memory<u32>(esp + 0x28) = eax;
    fpu.push(memory<s32>(esp + 0x28));
    eax = ecx;
    eax -= edi;
    memory<u32>(esp + 0x28) = eax;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x28));
    memory<float>(esp + 0x18) = float(fpu.pop());
at5E92F7:
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx + 0x30) = ebp;
    if (zero) goto at5E943E;
    push(c, 1);
    push(c, 3);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = edx;
    memory<u32>(esp + 0x34) = edx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x7F7);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == 0) goto at5E9335;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_CF2928);  // " / "
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x812);  // _memcpy
    esp += 0xCu;
at5E9335:
    edx = memory<u32>(esp + 0x20);
    push(c, edx);
    ecx = esp + 0x58;
    memory<u8>(esp + 0x70) = u8(9);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x828);  // NativeString_FromInt
    edi = eax;
    push(c, ebp);
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x70) = u8(0xAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x839);  // NativeString_FromInt
    ecx = esp + 0x28;
    push(c, ecx);
    edx = esp + 0x44;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(0xBu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x84F);  // NativeString_Concat
    push(c, edi);
    ecx = esp + 0x50;
    push(c, ecx);
    setLow(ebx, 0xCu);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x862);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x3C);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0x74) = u8(0xDu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x872);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x50);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(u8(ebx));
    if (zero) goto at5E93B5;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x88E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x895);  // SizedStoragePool_ReturnBlock
at5E93B5:
    ecx = memory<u32>(esp + 0x44);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xBu);
    if (zero) goto at5E93D9;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x8B2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x8B9);  // SizedStoragePool_ReturnBlock
at5E93D9:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xAu);
    if (zero) goto at5E93FD;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x8D6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x8DD);  // SizedStoragePool_ReturnBlock
at5E93FD:
    ecx = memory<u32>(esp + 0x58);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(9);
    if (zero) goto at5E9421;
    eax = memory<u32>(esp + 0x54);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x8FA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x901);  // SizedStoragePool_ReturnBlock
at5E9421:
    { const u32 left = memory<u32>(esp + 0x2C), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(6);
    if (zero) goto at5E947C;
    eax = memory<u32>(esp + 0x28);
    edx = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edx);
    goto at5E9470;
at5E943E:
    push(c, ebp);
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x928);  // NativeString_FromInt
    ecx = memory<u32>(esi + 0x3C);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0x74) = u8(0xEu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x938);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x58);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(6);
    if (zero) goto at5E947C;
    ecx = memory<u32>(esp + 0x54);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
at5E9470:
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x955);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x95C);  // SizedStoragePool_ReturnBlock
at5E947C:
    ecx = memory<u32>(esi + 0x54);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x964);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x5C);
    memory<u32>(esp + 0x28) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x977);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    x0 = {};
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    { const u32 bits = memory<u32>(esp + 0x1C); x2 = {}; x2.u[0] = bits; }
    { const double left = x0.f[0], right = x2.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF2920));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<float>(esp + 0x4C) = float(fpu.pop());
    if (carry || zero) goto at5E94C9;
    memory<u32>(esp + 0x1C) = x0.u[0];
    goto at5E94D4;
at5E94C9:
    if (!(x2.f[0] > x1.f[0])) goto at5E94D4;
    memory<u32>(esp + 0x1C) = x1.u[0];
at5E94D4:
    { const u32 bits = memory<u32>(esp + 0x18); x2 = {}; x2.u[0] = bits; }
    if (!(x0.f[0] > x2.f[0])) goto at5E94E7;
    memory<u32>(esp + 0x18) = x0.u[0];
    goto at5E94F2;
at5E94E7:
    if (!(x2.f[0] > x1.f[0])) goto at5E94F2;
    memory<u32>(esp + 0x18) = x1.u[0];
at5E94F2:
    fpu.push(memory<float>(esp + 0x4C));
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x1C));
    ecx = memory<u32>(esi + 0x54);
    memory<u32>(esp + 0x58) = x0.u[0];
    edx = esp + 0x54;
    memory<float>(esp + 0x54) = float(fpu.pop());
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0x9F9);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    { const u32 bits = memory<u32>(esp + 0x28); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x58);
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x54;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xA20);
    ecx = memory<u32>(esi + 0x48);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xA2F);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esi + 0x4C);
    push(c, 1);
    push(c, game::exe::var::strings::empty);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xA3E);  // GuiText_SetLocalisedCString
    ebx = memory<u32>(esi + 0xD8);
    eax = memory<u32>(ebx + 0x68);
    ebp = memory<u32>(eax);
    ebx += 0x64u;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x44) = ebp;
at5E9574:
    eax = memory<u32>(esi + 0xD8);
    edi = memory<u32>(eax + 0x68);
    eax += 0x64u;
    if (ebx == eax) goto at5E9589;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xA69);  // LIBCRT_unmatched_00bf6713
at5E9589:
    if (ebp == edi) goto at5E9775;
    if (ebp != memory<u32>(ebx + 4)) goto at5E959B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xA7B);  // LIBCRT_unmatched_00bf6713
at5E959B:
    eax = memory<u32>(ebp + 8);
    if (memory<u8>(eax + 0x76) == 0) goto at5E9752;
    ebx = memory<u32>(esp + 0x44);
    ecx = memory<u32>(esp + 0x1C);
    if (ebx != memory<u32>(ecx + 4)) goto at5E95BA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xA9A);  // LIBCRT_unmatched_00bf6713
at5E95BA:
    ecx = memory<u32>(ebx + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x28);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xAA4);
    ebp = 0;
    edi = eax;
    ecx = esp + 0x28;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x28) = ebp;
    memory<u32>(esp + 0x2C) = ebp;
    if (zero) goto at5E95FC;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xAC2);  // NativeString_Resize
    if (memory<u32>(edi) == ebp) goto at5E95FC;
    edx = memory<u32>(esp + 0x28);
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(esp + 0x2C);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xAD9);  // _memcpy
    esp += 0xCu;
at5E95FC:
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x54;
    memory<u8>(esp + 0x74) = u8(0xFu);
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xAF6);  // NativeString_Resize
    eax = memory<u32>(esp + 0x50);
    if (eax == ebp) goto at5E9634;
    edx = memory<u32>(esp + 0x4C);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::achievement_lock_Icon);  // "achievement_lock_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xB11);  // _memcpy
    esp += 0xCu;
at5E9634:
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = ebx, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x10u);
    if (!zero) goto at5E9647;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xB27);  // LIBCRT_unmatched_00bf6713
at5E9647:
    edx = memory<u32>(esp + 0x44);
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(edx + 8);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xB3A);  // GuiWidget_FindChildByName
    edi = memory<u32>(esp + 0x14);
    edi += 0xA0u;
    ecx = esp + 0x28;
    ebx = eax;
    eax = memory<u32>(edi + 4);
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0x28) = eax;
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_LowerBound, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xB59);  // STL_CaseInsensitiveStringIntMap_LowerBound
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = eax;
    memory<u32>(esp + 0x58) = ebp;
    if (!zero) goto at5E9688;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xB68);  // LIBCRT_unmatched_00bf6713
at5E9688:
    { const u32 left = ebp, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x54) = edi;
    if (zero) goto at5E96C2;
    if (memory<u32>(esp + 0x28) != 0) goto at5E96A1;
    eax = memory<u32>(ebp + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at5E96B8;
at5E96A1:
    if (memory<u32>(ebp + 0xC) == 0) goto at5E96BC;
    edx = memory<u32>(ebp + 0x10);
    eax = memory<u32>(esp + 0x2C);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xB95);  // __stricmp
    esp += 8;
at5E96B8:
    if (s32(eax) < 0) goto at5E96C2;
at5E96BC:
    eax = esp + 0x54;
    goto at5E96D1;
at5E96C2:
    ecx = memory<u32>(edi + 4);
    memory<u32>(esp + 0x3C) = ecx;
    memory<u32>(esp + 0x38) = edi;
    eax = esp + 0x38;
at5E96D1:
    ecx = memory<u32>(eax);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebp = memory<u32>(eax + 4);
    if (zero) goto at5E96DE;
    if (ecx == edi) goto at5E96E3;
at5E96DE:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xBC3);  // LIBCRT_unmatched_00bf6713
at5E96E3:
    if (ebp == memory<u32>(esp + 0x24)) goto at5E96F9;
    edx = esp + 0x28;
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xBD5);  // STL_CaseInsensitiveStringIntMap_Index
    eax = memory<u32>(eax);
    goto at5E96FB;
at5E96F9:
    eax = 0;
at5E96FB:
    edx = memory<u32>(ebx);
    edx = memory<u32>(edx + 0x34);
    setLow(eax, (s32(eax) <= 0) ? 1 : 0);
    ecx = ebx;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xBEA);
    eax = memory<u32>(esp + 0x50);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xFu);
    if (zero) goto at5E972E;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xC07);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xC0E);  // SizedStoragePool_ReturnBlock
at5E972E:
    eax = memory<u32>(esp + 0x2C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(6);
    if (zero) goto at5E9752;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xC2B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xC32);  // SizedStoragePool_ReturnBlock
at5E9752:
    edi = memory<u32>(esp + 0x44);
    edx = memory<u32>(esp + 0x1C);
    if (edi != memory<u32>(edx + 4)) goto at5E9764;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xC44);  // LIBCRT_unmatched_00bf6713
at5E9764:
    eax = memory<u32>(edi);
    ebx = memory<u32>(esp + 0x1C);
    memory<u32>(esp + 0x44) = eax;
    ebp = eax;
    goto at5E9574;
at5E9775:
    ecx = memory<u32>(game::exe::var::networkSession);
    if (memory<u8>(ecx + 0x4C) != 0) goto at5E9794;
    ecx = memory<u32>(game::exe::var::theGame);
    push(c, 0);
    ecx += 0x1EF0u;
    enter(c, esp, game::exe::fn::menu::setSession, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xC74);  // Session_SetMode
at5E9794:
    ecx = memory<u32>(esp + 0x34);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 0xFFFFFFFFu;
    if (zero) goto at5E97BB;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xC94);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter + 0xC9B);  // SizedStoragePool_ReturnBlock
at5E97BB:
    ecx = memory<u32>(esp + 0x64);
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
    {s32(game::exe::fn::hud::BSP_MultiMainMenuScreen_Enter), "auto_menu", "MultiMainMenuScreen_Enter", enter_5E8B20},
};
const bool installed = install(rows);
}  // namespace
}
