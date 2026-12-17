// xshared630069l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared630069l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared630069l {
namespace {
// 630069
// to be polished: plain form, because: plain form asked for
void enter_630069(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    goto at630069;
at62FAD5:
    { const u32 result = u32(ebp); zero = result == 0; }
    eax = memory<u32>(ecx + 4);
    edi = memory<u32>(esp + 0x38);
    memory<u32>(esp + 0x6C) = eax;
    if (zero) goto at62FAE8;
    if (ebp == ecx) goto at62FAED;
at62FAE8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x382D);  // LIBCRT_unmatched_00bf6713
at62FAED:
    if (esi == memory<u32>(esp + 0x6C)) goto at630161;
    if (ebp != 0) goto at62FB00;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3840);  // LIBCRT_unmatched_00bf6713
at62FB00:
    if (esi != memory<u32>(ebp + 4)) goto at62FB0A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x384A);  // LIBCRT_unmatched_00bf6713
at62FB0A:
    memory<u8>(esp + 0x97) = u8((memory<u32>(esi + 0x1C) != 0) ? 1 : 0);
    if (memory<u32>(esp + 0x40) != 0) goto at62FB3B;
    if (esi != memory<u32>(ebp + 4)) goto at62FB27;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3867);  // LIBCRT_unmatched_00bf6713
at62FB27:
    eax = esi + 0xC;
    ecx = esp + 0xD3C;
    push(c, eax);
    push(c, ecx);
    ecx = edi + 0x21C;
    goto at62FB57;
at62FB3B:
    if (esi != memory<u32>(ebp + 4)) goto at62FB45;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3885);  // LIBCRT_unmatched_00bf6713
at62FB45:
    eax = esi + 0xC;
    push(c, eax);
    edx = esp + 0xD30;
    push(c, edx);
    ecx = edi + 0x240;
at62FB57:
    enter(c, esp, game::exe::fn::menu::fn_61F340, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x389C);
    { const u32 left = memory<u32>(esp + 0x40), right = 0, result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(eax);
    ebp = memory<u32>(eax + 4);
    eax = edi + 0x21C;
    if (zero) goto at62FB74;
    eax = edi + 0x240;
at62FB74:
    { const u32 result = u32(esi); zero = result == 0; }
    edi = memory<u32>(eax + 4);
    if (zero) goto at62FB7F;
    if (esi == eax) goto at62FB84;
at62FB7F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x38C4);  // LIBCRT_unmatched_00bf6713
at62FB84:
    setLow(eax, (ebp != edi) ? 1 : 0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x1F) = u8(u8(eax));
    if (zero) goto at62FBAD;
    if (esi != 0) goto at62FB9A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x38DA);  // LIBCRT_unmatched_00bf6713
at62FB9A:
    if (ebp != memory<u32>(esi + 4)) goto at62FBA4;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x38E4);  // LIBCRT_unmatched_00bf6713
at62FBA4:
    memory<u8>(esp + 0x1F) = u8((memory<u32>(ebp + 0x1C) != 0) ? 1 : 0);
at62FBAD:
    ecx = memory<u32>(ebx + 0xDC);
    push(c, 0);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x38FA);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::strings::dot);
    ecx = esp + 0x8C;
    edi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x390D);  // NativeString_Assign
    push(c, game::exe::var::text::number_Text);  // "number_Text"
    ecx = esp + 0x2B0;
    memory<u32>(esp + 0xE78) = 0x56u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3929);  // NativeString_Assign
    eax = memory<u32>(esp + 0x58);
    push(c, eax);
    ecx = esp + 0x884;
    memory<u8>(esp + 0xE78) = u8(0x57u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3942);  // NativeString_FromInt
    ecx = esp + 0x88;
    push(c, ecx);
    edx = esp + 0xA64;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0x58u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3961);  // NativeString_Concat
    push(c, 1);
    push(c, eax);
    push(c, 1);
    eax = esp + 0x2B8;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0xE84) = u8(0x59u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x397D);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3984);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA64);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x58u);
    if (zero) goto at62FC71;
    ecx = memory<u32>(esp + 0xA60);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x39AA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x39B1);  // SizedStoragePool_ReturnBlock
at62FC71:
    ecx = memory<u32>(esp + 0x884);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x57u);
    if (zero) goto at62FC9E;
    eax = memory<u32>(esp + 0x880);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x39D7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x39DE);  // SizedStoragePool_ReturnBlock
at62FC9E:
    ecx = memory<u32>(esp + 0x2B0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x56u);
    if (zero) goto at62FCCB;
    eax = memory<u32>(esp + 0x2AC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3A04);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3A0B);  // SizedStoragePool_ReturnBlock
at62FCCB:
    ecx = memory<u32>(esp + 0x8C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at62FCFB;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3A34);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3A3B);  // SizedStoragePool_ReturnBlock
at62FCFB:
    if (memory<u8>(esp + 0x1F) == 0) goto at62FD3F;
    ebp = memory<u32>(esp + 0x34);
    ecx = memory<u32>(esp + 0x30);
    if (ebp != memory<u32>(ecx + 4)) goto at62FD14;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3A54);  // LIBCRT_unmatched_00bf6713
at62FD14:
    push(c, 0x7FFFFFFFu);
    push(c, 1);
    edx = esp + 0x898;
    push(c, edx);
    ecx = ebp + 0xC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3A6B);  // NativeString_Substring
    esi = eax;
    memory<u32>(esp + 0x20) |= 0x10u;
    memory<u32>(esp + 0xE74) = 0x5Au;
    goto at62FD66;
at62FD3F:
    push(c, game::exe::var::text::globals_obj_hid);  // "globals.obj_hid"
    ecx = esp + 0xA74;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3A90);  // NativeString_Assign
    esi = eax;
    memory<u32>(esp + 0x20) |= 0x20u;
    ebp = memory<u32>(esp + 0x34);
    memory<u32>(esp + 0xE74) = 0x5Bu;
at62FD66:
    push(c, game::exe::var::text::primary_Text);  // "primary_Text"
    ecx = esp + 0x55C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3AB7);  // NativeString_Assign
    push(c, 1);
    push(c, esi);
    push(c, 1);
    eax = esp + 0x564;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE84) = 0x5Cu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3AD6);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3ADD);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x55C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x5Bu);
    if (zero) goto at62FDCA;
    ecx = memory<u32>(esp + 0x558);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3B03);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3B0A);  // SizedStoragePool_ReturnBlock
at62FDCA:
    { const u8 result = u8(memory<u8>(esp + 0x20) & 0x20u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x5Au;
    if (zero) goto at62FE06;
    ecx = memory<u32>(esp + 0xA74);
    memory<u32>(esp + 0x20) &= 0xFFFFFFDFu;
    if (ecx == 0) goto at62FE06;
    eax = memory<u32>(esp + 0xA70);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3B3F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3B46);  // SizedStoragePool_ReturnBlock
at62FE06:
    { const u8 result = u8(memory<u8>(esp + 0x20) & 0x10u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at62FE42;
    ecx = memory<u32>(esp + 0x894);
    memory<u32>(esp + 0x20) &= 0xFFFFFFEFu;
    if (ecx == 0) goto at62FE42;
    eax = memory<u32>(esp + 0x890);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3B7B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3B82);  // SizedStoragePool_ReturnBlock
at62FE42:
    { const u8 left = memory<u8>(esp + 0x97), right = 0, result = u8(left - right); zero = result == 0; }
    esi = game::exe::var::text::FE_rewards_completed;  // "^FE.rewards_completed"
    if (!zero) goto at62FE56;
    esi = game::exe::var::text::FE_rewards_failed;  // "^FE.rewards_failed"
at62FE56:
    push(c, game::exe::var::text::primary_value_Text);  // "primary_value_Text"
    ecx = esp + 0x2C0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3BA7);  // NativeString_Assign
    push(c, 1);
    push(c, esi);
    push(c, 1);
    ecx = esp + 0x2C8;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE84) = 0x5Du;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3BC6);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3BCD);  // GuiText_SetLocalisedCString
    eax = memory<u32>(esp + 0x2C0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at62FEBD;
    ecx = memory<u32>(esp + 0x2BC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3BF6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3BFD);  // SizedStoragePool_ReturnBlock
at62FEBD:
    edx = memory<u32>(esp + 0x30);
    if (ebp != memory<u32>(edx + 4)) goto at62FECB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3C0B);  // LIBCRT_unmatched_00bf6713
at62FECB:
    eax = memory<u32>(esp + 0x34);
    esi = memory<u32>(esp + 0x24);
    eax += 0x14u;
    push(c, eax);
    ecx = esp + 0xA4;
    esi += 0x18u;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::menu::fn_61EC70, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3C29);
    ebp = memory<u32>(esp + 0xA0);
    { const u32 result = u32(ebp); zero = result == 0; }
    edx = memory<u32>(esi + 4);
    memory<u32>(esp + 0xAC) = edx;
    if (zero) goto at62FF02;
    if (ebp == esi) goto at62FF07;
at62FF02:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3C47);  // LIBCRT_unmatched_00bf6713
at62FF07:
    esi = memory<u32>(esp + 0xA4);
    if (esi == memory<u32>(esp + 0xAC)) goto at62FF4E;
    if (ebp != 0) goto at62FF20;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3C60);  // LIBCRT_unmatched_00bf6713
at62FF20:
    if (esi != memory<u32>(ebp + 4)) goto at62FF2A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3C6A);  // LIBCRT_unmatched_00bf6713
at62FF2A:
    eax = memory<u32>(esi + 0x14);
    push(c, eax);
    ecx = esp + 0x8A4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3C7A);  // NativeString_FromInt
    esi = eax;
    memory<u32>(esp + 0x20) |= 0x40u;
    memory<u32>(esp + 0xE74) = 0x5Eu;
    goto at62FF74;
at62FF4E:
    push(c, game::exe::var::rdata::rdata_CE43BC);
    ecx = esp + 0xA84;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3C9F);  // NativeString_Assign
    esi = eax;
    memory<u32>(esp + 0x20) |= 0x80u;
    memory<u32>(esp + 0xE74) = 0x5Fu;
at62FF74:
    push(c, game::exe::var::text::primary_point_value_Text);  // "primary_point_value_Text"
    ecx = esp + 0x758;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3CC5);  // NativeString_Assign
    push(c, 0);
    push(c, esi);
    push(c, 1);
    ecx = esp + 0x760;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE84) = 0x60u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3CE4);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3CEB);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x758);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x5Fu);
    if (zero) goto at62FFD8;
    ecx = memory<u32>(esp + 0x754);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3D11);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3D18);  // SizedStoragePool_ReturnBlock
at62FFD8:
    { const u8 result = u8(memory<u8>(esp + 0x20) & 0x80u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x5Eu;
    if (zero) goto at630017;
    ecx = memory<u32>(esp + 0xA84);
    memory<u32>(esp + 0x20) &= 0xFFFFFF7Fu;
    if (ecx == 0) goto at630017;
    eax = memory<u32>(esp + 0xA80);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3D50);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3D57);  // SizedStoragePool_ReturnBlock
at630017:
    esi |= 0xFFFFFFFFu;
    { const u8 result = u8(memory<u8>(esp + 0x20) & 0x40u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630052;
    ecx = memory<u32>(esp + 0x8A4);
    memory<u32>(esp + 0x20) &= 0xFFFFFFBFu;
    if (ecx == 0) goto at630052;
    eax = memory<u32>(esp + 0x8A0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3D8B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_RewardsScreen_Enter + 0x3D92);  // SizedStoragePool_ReturnBlock
at630052:
    if (memory<u8>(esp + 0x97) != 0) goto at630106;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC9C) = x0.u[0];
    goto at630071;
at630069:
    memory<x32::Xmm>(esp + 0xC9C) = x0;
at630071:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCA0) = x0.u[0];
    memory<u32>(esp + 0xCA4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::primary_value_Text);  // "primary_value_Text"
    ecx = esp + 0x2D0;
    memory<u32>(esp + 0xCAC) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x44);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x2D0;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x61u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x60);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC9C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x71);
    eax = memory<u32>(esp + 0x2D0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630106;
    ecx = memory<u32>(esp + 0x2CC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x96);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x9D);  // SizedStoragePool_ReturnBlock
at630106:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0xA8);
    eax = esp + 0x14;
    push(c, eax);
    ecx = ebx + 0xF8;
    memory<u32>(esp + 0x18) = edi;
    enter(c, esp, game::exe::fn::hud::BSP_CreditsScreen_PushWidget, game::exe::fn::shared::fn_630069 + 0xBC);  // CreditsScreen_PushWidget
    ecx = esp + 0x78;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0xC8);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 0x7C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF5550));
    ecx = esp + 0x30;
    memory<float>(esp + 0x7C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::fn_57F010, game::exe::fn::shared::fn_630069 + 0xDF);
    memory<u32>(esp + 0x58) += 1;
    ecx = memory<u32>(esp + 0x90);
    esi = memory<u32>(esp + 0x34);
    ebp = memory<u32>(esp + 0x30);
    goto at62FAD5;
at630161:
    fpu.push(memory<float>(esp + 0x44));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0B20));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x7C));
    memory<float>(esp + 0x7C) = float(fpu.pop());
    goto at630188;
at630188:
    eax = memory<u32>(game::exe::var::theGame);
    memory<u8>(game::exe::var::data::data_E08C8B) = u8(0);
    if (memory<u32>(eax + 0x1FE4) == 0) goto at6301A7;
    memory<u32>(esp + 0x40) = 2;
    goto at6301B1;
at6301A7:
    ecx = memory<u32>(eax + 0x6AC);
    memory<u32>(esp + 0x40) = ecx;
at6301B1:
    ecx = memory<u32>(ebx + 0x10C);
    edx = esp + 0x134;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_630069 + 0x15B);  // GuiWidget_GetResolvedPosition
    ecx = memory<u32>(ebx + 0x110);
    eax = esp + 0xB4;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_630069 + 0x16E);  // GuiWidget_GetResolvedPosition
    ecx = esp + 0xCC;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x114);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_630069 + 0x181);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(esp + 0x134); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x48) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x138); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x4C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x13C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::separator_line_FrameBox);  // "separator_line_FrameBox"
    ecx = esp + 0x56C;
    memory<u32>(esp + 0x54) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1BF);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    edx = esp + 0x56C;
    push(c, edx);
    memory<u32>(esp + 0xE7C) = 0x62u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1DF);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_630069 + 0x1E6);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x740) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x744) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x56C);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x748) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6302A7;
    ecx = memory<u32>(esp + 0x568);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x237);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x23E);  // SizedStoragePool_ReturnBlock
at6302A7:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x2E0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x24F);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    eax = esp + 0x2E0;
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x63u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x26F);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_630069 + 0x276);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x80C) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x810) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x2E0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x814) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630334;
    ecx = memory<u32>(esp + 0x2DC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2C4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2CB);  // SizedStoragePool_ReturnBlock
at630334:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x6BC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2DC);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x6BC;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x10C);
    memory<u32>(esp + 0xE7C) = 0x64u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2FC);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_630069 + 0x303);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7BC) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7C0) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x6BC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x7C4) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6303C1;
    ecx = memory<u32>(esp + 0x6B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x351);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x358);  // SizedStoragePool_ReturnBlock
at6303C1:
    push(c, game::exe::var::text::vline2_FrameBox);  // "vline2_FrameBox"
    ecx = esp + 0x2F0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x369);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    edx = esp + 0x2F0;
    push(c, edx);
    memory<u32>(esp + 0xE7C) = 0x65u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x389);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_630069 + 0x390);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7D0) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7D4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x2F0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x7D8) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at63044E;
    ecx = memory<u32>(esp + 0x2EC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x3DE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x3E5);  // SizedStoragePool_ReturnBlock
at63044E:
    push(c, game::exe::var::text::vline3_FrameBox);  // "vline3_FrameBox"
    ecx = esp + 0x57C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x3F6);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    eax = esp + 0x57C;
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x66u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x416);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_630069 + 0x41D);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7E4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7E8) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x57C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x7EC) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6304DB;
    ecx = memory<u32>(esp + 0x578);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x46B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x472);  // SizedStoragePool_ReturnBlock
at6304DB:
    push(c, game::exe::var::text::vline4_FrameBox);  // "vline4_FrameBox"
    ecx = esp + 0x300;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x483);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x300;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x10C);
    memory<u32>(esp + 0xE7C) = 0x67u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x4A3);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_630069 + 0x4AA);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7F8) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7FC) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x300);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x800) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630568;
    ecx = memory<u32>(esp + 0x2FC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x4F8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x4FF);  // SizedStoragePool_ReturnBlock
at630568:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x7E0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x510);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    edx = esp + 0xC0;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x7E4;
    push(c, eax);
    memory<u32>(esp + 0xE80) = 0x68u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x538);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_630069 + 0x53F);  // GuiWidget_GetResolvedPosition
    eax = memory<u32>(esp + 0x7E0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6305D4;
    ecx = memory<u32>(esp + 0x7DC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x564);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x56B);  // SizedStoragePool_ReturnBlock
at6305D4:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x310;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x57C);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x310;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x10C);
    memory<u32>(esp + 0xE7C) = 0x69u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x59C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_630069 + 0x5A3);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xEC) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x310);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xF0) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630653;
    ecx = memory<u32>(esp + 0x30C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x5E3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x5EA);  // SizedStoragePool_ReturnBlock
at630653:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x58C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x5FB);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x10C);
    push(c, 1);
    edx = esp + 0x58C;
    push(c, edx);
    memory<u32>(esp + 0xE7C) = 0x6Au;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x61B);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_630069 + 0x622);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x58C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6306C1;
    ecx = memory<u32>(esp + 0x588);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x651);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x658);  // SizedStoragePool_ReturnBlock
at6306C1:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x320;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x669);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x110);
    push(c, 1);
    eax = esp + 0x320;
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x6Bu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x689);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_630069 + 0x690);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD8) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x320);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xDC) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at630740;
    ecx = memory<u32>(esp + 0x31C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x6D0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x6D7);  // SizedStoragePool_ReturnBlock
at630740:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x6CC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x6E8);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x6CC;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x114);
    memory<u32>(esp + 0xE7C) = 0x6Cu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x708);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_630069 + 0x70F);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xF4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x6CC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xF8) = x0.u[0];
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6307BF;
    ecx = memory<u32>(esp + 0x6C8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x74F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x756);  // SizedStoragePool_ReturnBlock
at6307BF:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x59C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x767);  // NativeString_Assign
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x330;
    memory<u32>(esp + 0xE78) = 0x6Du;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x783);  // NativeString_Assign
    ecx = memory<u32>(ebx + 0x114);
    push(c, 1);
    edx = esp + 0x59C;
    push(c, edx);
    memory<u8>(esp + 0xE7C) = u8(0x6Eu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x7A0);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_630069 + 0x7A7);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax));
    ecx = memory<u32>(ebx + 0x114);
    memory<double>(esp + 0x68) = fpu.pop();
    push(c, 1);
    eax = esp + 0x330;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x7C2);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_630069 + 0x7C9);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    eax = memory<u32>(esp + 0x330);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x6Du);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0000));
    memory<float>(esp + 0xF4) = float(fpu.pop());
    if (zero) goto at630872;
    ecx = memory<u32>(esp + 0x32C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x802);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x809);  // SizedStoragePool_ReturnBlock
at630872:
    ecx = memory<u32>(esp + 0x59C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at63089E;
    eax = memory<u32>(esp + 0x598);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x82E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x835);  // SizedStoragePool_ReturnBlock
at63089E:
    ecx = memory<u32>(esp + 0x24);
    eax = memory<u32>(ecx + 0xA4);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto at631BA3;
    memory<u8>(game::exe::var::data::data_E08C8B) = u8(0);
    edx = memory<u32>(ebx + 0x118);
    ecx = memory<u32>(ebx + 0x10C);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_630069 + 0x860);  // GuiWidget_CloneSubtree
    edi = eax;
    eax = esp + 0x48;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0x872);  // GuiWidget_SetResolvedPosition
    push(c, game::exe::var::text::FE_scoring_playeract);  // "FE.scoring_playeract"
    ecx = esp + 0x768;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x883);  // NativeString_Assign
    ebx = 0x6Fu;
    push(c, game::exe::var::text::header_Text);  // "header_Text"
    ecx = esp + 0x340;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x8A0);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x76C;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x34C;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0x70u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x8CD);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x8D4);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x340);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at630969;
    ecx = memory<u32>(esp + 0x33C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x8F9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x900);  // SizedStoragePool_ReturnBlock
at630969:
    ecx = memory<u32>(esp + 0x768);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630998;
    eax = memory<u32>(esp + 0x764);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x928);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x92F);  // SizedStoragePool_ReturnBlock
at630998:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x350;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x940);  // NativeString_Assign
    eax = esp + 0x7BC;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x354;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x71u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x964);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0x96B);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x350);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630A00;
    ecx = memory<u32>(esp + 0x34C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x990);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x997);  // SizedStoragePool_ReturnBlock
at630A00:
    push(c, game::exe::var::text::vline2_FrameBox);  // "vline2_FrameBox"
    ecx = esp + 0x5AC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x9A8);  // NativeString_Assign
    edx = esp + 0x7D0;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x5B0;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x72u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x9CC);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0x9D3);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x5AC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630A68;
    ecx = memory<u32>(esp + 0x5A8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x9F8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x9FF);  // SizedStoragePool_ReturnBlock
at630A68:
    push(c, game::exe::var::text::vline3_FrameBox);  // "vline3_FrameBox"
    ecx = esp + 0x360;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0xA10);  // NativeString_Assign
    ecx = esp + 0x7E4;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x364;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x73u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0xA34);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0xA3B);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x360);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630AD0;
    ecx = memory<u32>(esp + 0x35C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0xA60);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0xA67);  // SizedStoragePool_ReturnBlock
at630AD0:
    push(c, game::exe::var::text::vline4_FrameBox);  // "vline4_FrameBox"
    ecx = esp + 0x6DC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0xA78);  // NativeString_Assign
    eax = esp + 0x7F8;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x6E0;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x74u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0xA9C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0xAA3);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x6DC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630B38;
    ecx = memory<u32>(esp + 0x6D8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0xAC8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0xACF);  // SizedStoragePool_ReturnBlock
at630B38:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x370;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0xAE0);  // NativeString_Assign
    edx = esp + 0x80C;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x374;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x75u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0xB04);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0xB0B);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x370);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630BA0;
    ecx = memory<u32>(esp + 0x36C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0xB30);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0xB37);  // SizedStoragePool_ReturnBlock
at630BA0:
    push(c, game::exe::var::text::separator_line_FrameBox);  // "separator_line_FrameBox"
    ecx = esp + 0x5BC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0xB48);  // NativeString_Assign
    ecx = esp + 0x740;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x5C0;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x76u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0xB6C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0xB73);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x5BC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at630C08;
    ecx = memory<u32>(esp + 0x5B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0xB98);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0xB9F);  // SizedStoragePool_ReturnBlock
at630C08:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0xBAA);
    fpu.push(memory<float>(esp + 0xB8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x138));
    ecx = memory<u32>(esp + 0x24);
    ecx += 0x9Cu;
    memory<u32>(esp + 0x28) = ecx;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    eax = memory<u32>(ecx + 4);
    esi = memory<u32>(eax);
    memory<u32>(esp + 0x2C) = esi;
at630C40:
    eax = memory<u32>(esp + 0x24);
    ebp = memory<u32>(eax + 0xA0);
    eax += 0x9Cu;
    if (ecx == 0) goto at630C57;
    if (ecx == eax) goto at630C5C;
at630C57:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xBF3);  // LIBCRT_unmatched_00bf6713
at630C5C:
    if (esi == ebp) goto at63181C;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x110);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_630069 + 0xC11);  // GuiWidget_CloneSubtree
    edi = memory<u32>(esp + 0x28);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = eax;
    memory<u32>(esp + 0x14) = ebx;
    if (!zero) goto at630C8D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xC24);  // LIBCRT_unmatched_00bf6713
at630C8D:
    if (esi != memory<u32>(edi + 4)) goto at630C97;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xC2E);  // LIBCRT_unmatched_00bf6713
at630C97:
    eax = memory<u32>(esi + 0xC);
    eax = memory<u32>(eax * 4 + game::exe::var::data::data_E0B5E0);
    push(c, eax);
    ecx = esp + 0x7B8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0xC45);  // NativeString_Assign
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x380;
    memory<u32>(esp + 0xE78) = 0x77u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0xC61);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x7BC;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x38C;
    push(c, eax);
    ecx = ebx;
    memory<u8>(esp + 0xE88) = u8(0x78u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0xC8E);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0xC95);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x380);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x77u);
    if (zero) goto at630D2B;
    ecx = memory<u32>(esp + 0x37C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0xCBB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0xCC2);  // SizedStoragePool_ReturnBlock
at630D2B:
    ecx = memory<u32>(esp + 0x7B8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at630D5B;
    eax = memory<u32>(esp + 0x7B4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0xCEB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0xCF2);  // SizedStoragePool_ReturnBlock
at630D5B:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC04) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xC04;
    memory<u32>(esp + 0xC08) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebx;
    memory<u32>(esp + 0xC10) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0xD34);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::shared::fn_630069 + 0xD3F);
    if (esi != memory<u32>(edi + 4)) goto at630DB2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xD49);  // LIBCRT_unmatched_00bf6713
at630DB2:
    ecx = memory<u32>(esi + 0x14);
    edi = memory<u32>(ecx);
    eax = esi + 0x10;
    ebp = eax;
    memory<u32>(esp + 0x3C) = edi;
    memory<u32>(esp + 0x38) = ebp;
at630DC4:
    ecx = memory<u32>(esp + 0x28);
    if (esi != memory<u32>(ecx + 4)) goto at630DD2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xD69);  // LIBCRT_unmatched_00bf6713
at630DD2:
    eax = esi + 0xC;
    esi = memory<u32>(eax + 8);
    eax += 4;
    if (ebp == 0) goto at630DE3;
    if (ebp == eax) goto at630DE8;
at630DE3:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xD7F);  // LIBCRT_unmatched_00bf6713
at630DE8:
    if (edi == esi) goto at6316E9;
    if (ebp != 0) goto at630DF9;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xD90);  // LIBCRT_unmatched_00bf6713
at630DF9:
    if (edi != memory<u32>(ebp + 4)) goto at630E03;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xD9A);  // LIBCRT_unmatched_00bf6713
at630E03:
    ecx = memory<u32>(edi + 0x14);
    ebx = memory<u32>(ecx);
    eax = edi + 0x10;
    ebp = eax;
    memory<u32>(esp + 0x64) = ebx;
    memory<u32>(esp + 0x60) = ebp;
at630E15:
    edx = memory<u32>(esp + 0x38);
    if (edi != memory<u32>(edx + 4)) goto at630E23;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xDBA);  // LIBCRT_unmatched_00bf6713
at630E23:
    { const u32 result = u32(ebp); zero = result == 0; }
    esi = memory<u32>(edi + 0x14);
    eax = edi + 0x10;
    if (zero) goto at630E31;
    if (ebp == eax) goto at630E36;
at630E31:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xDCD);  // LIBCRT_unmatched_00bf6713
at630E36:
    if (ebx == esi) goto at6316CB;
    if (ebp != 0) goto at630E47;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xDDE);  // LIBCRT_unmatched_00bf6713
at630E47:
    if (ebx != memory<u32>(ebp + 4)) goto at630E51;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xDE8);  // LIBCRT_unmatched_00bf6713
at630E51:
    eax = memory<u32>(esp + 0x38);
    { const u32 left = edi, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    esi = ebx + 0xC;
    if (!zero) goto at630E62;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xDF9);  // LIBCRT_unmatched_00bf6713
at630E62:
    if (ebx != memory<u32>(ebp + 4)) goto at630E6C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xE03);  // LIBCRT_unmatched_00bf6713
at630E6C:
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x28);
    if (ecx != memory<u32>(edx + 4)) goto at630E7E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xE15);  // LIBCRT_unmatched_00bf6713
at630E7E:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u8>(eax + 0x24D);
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(esi + 4);
    push(c, ecx);
    push(c, edx);
    edx = memory<u32>(esi);
    push(c, eax);
    eax = memory<u32>(esp + 0x48);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(esp + 0x38);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    eax += 0xCu;
    eax = memory<u32>(eax);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::mission::damagePoints, game::exe::fn::shared::fn_630069 + 0xE53);  // ScoreTable_DamagePoints
    ebx = eax;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_630069 + 0xE6B);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x390;
    edi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0xE7E);  // NativeString_Assign
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x79u;
    if (!zero) goto at630F00;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xE97);  // LIBCRT_unmatched_00bf6713
at630F00:
    ecx = memory<u32>(esi + 4);
    push(c, ecx);
    ecx = esp + 0xA94;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_630069 + 0xEA7);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x398;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE84) = u8(0x7Au);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0xEC3);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_630069 + 0xECA);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA94);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x79u);
    if (zero) goto at630F60;
    ecx = memory<u32>(esp + 0xA90);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0xEF0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0xEF7);  // SizedStoragePool_ReturnBlock
at630F60:
    ecx = memory<u32>(esp + 0x390);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at630F90;
    eax = memory<u32>(esp + 0x38C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0xF20);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0xF27);  // SizedStoragePool_ReturnBlock
at630F90:
    eax = memory<u32>(esp + 0x24);
    eax += 0xB4u;
    push(c, eax);
    ecx = esp + 0x114;
    enter(c, esp, game::exe::fn::other::fn_593480, game::exe::fn::shared::fn_630069 + 0xF3D);
    ecx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x7Bu;
    if (!zero) goto at630FBF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xF56);  // LIBCRT_unmatched_00bf6713
at630FBF:
    edx = memory<u32>(esp + 0x28);
    eax = memory<u32>(esp + 0x2C);
    if (eax != memory<u32>(edx + 4)) goto at630FD1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xF68);  // LIBCRT_unmatched_00bf6713
at630FD1:
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(esp + 0x3C);
    if (edx != memory<u32>(ecx + 4)) goto at630FE3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xF7A);  // LIBCRT_unmatched_00bf6713
at630FE3:
    eax = memory<u32>(esp + 0x64);
    if (eax != memory<u32>(ebp + 4)) goto at630FF1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xF88);  // LIBCRT_unmatched_00bf6713
at630FF1:
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x28);
    if (ecx != memory<u32>(edx + 4)) goto at631003;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xF9A);  // LIBCRT_unmatched_00bf6713
at631003:
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(esp + 0x38);
    if (eax != memory<u32>(ecx + 4)) goto at631015;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0xFAC);  // LIBCRT_unmatched_00bf6713
at631015:
    eax = memory<u32>(esp + 0x2C);
    eax += 0xCu;
    push(c, esi);
    push(c, eax);
    eax = memory<u32>(esp + 0x44);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x11C;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_0062C170, game::exe::fn::shared::fn_630069 + 0xFC9);  // STL_Map_Subscript_0062C170
    ecx = eax;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_0062BB60, game::exe::fn::shared::fn_630069 + 0xFD0);  // STL_Map_Subscript_0062BB60
    ecx = eax;
    enter(c, esp, game::exe::fn::ai::counterOfCall, game::exe::fn::shared::fn_630069 + 0xFD7);
    edx = memory<u32>(esp + 0x24);
    ecx = memory<u8>(edx + 0x24D);
    x0.f[0] = float(s32(memory<u32>(eax)));
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(esi);
    push(c, ecx);
    push(c, edx);
    push(c, ecx);
    memory<u32>(esp) = x0.u[0];
    push(c, eax);
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(esp + 0x4C);
    edx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(game::exe::var::theGame);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, game::exe::fn::mission::killPoints, game::exe::fn::shared::fn_630069 + 0x101B);  // ScoreTable_KillPoints
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x5CC;
    ebx += eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x102E);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Cu);
    if (!zero) goto at6310AD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x1044);  // LIBCRT_unmatched_00bf6713
at6310AD:
    edx = memory<u32>(esp + 0x2C);
    eax = memory<u32>(esp + 0x28);
    if (edx != memory<u32>(eax + 4)) goto at6310BF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x1056);  // LIBCRT_unmatched_00bf6713
at6310BF:
    ecx = memory<u32>(esp + 0x3C);
    edx = memory<u32>(esp + 0x38);
    if (ecx != memory<u32>(edx + 4)) goto at6310D1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x1068);  // LIBCRT_unmatched_00bf6713
at6310D1:
    eax = memory<u32>(esp + 0x2C);
    eax += 0xCu;
    push(c, esi);
    push(c, eax);
    eax = memory<u32>(esp + 0x44);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x11C;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_0062C170, game::exe::fn::shared::fn_630069 + 0x1085);  // STL_Map_Subscript_0062C170
    ecx = eax;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_0062BB60, game::exe::fn::shared::fn_630069 + 0x108C);  // STL_Map_Subscript_0062BB60
    ecx = eax;
    enter(c, esp, game::exe::fn::ai::counterOfCall, game::exe::fn::shared::fn_630069 + 0x1093);
    eax = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x8B4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_630069 + 0x10A2);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x5D4;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0xE84) = u8(0x7Du);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x10BE);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_630069 + 0x10C5);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Cu);
    if (zero) goto at63115B;
    ecx = memory<u32>(esp + 0x8B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x10EB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x10F2);  // SizedStoragePool_ReturnBlock
at63115B:
    ecx = memory<u32>(esp + 0x5CC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at631188;
    eax = memory<u32>(esp + 0x5C8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1118);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x111F);  // SizedStoragePool_ReturnBlock
at631188:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x3A0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1130);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0xAA4;
    memory<u8>(esp + 0xE78) = u8(0x7Eu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_630069 + 0x1145);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x3A8;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE84) = u8(0x7Fu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1161);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_630069 + 0x1168);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xAA4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Eu);
    if (zero) goto at6311FE;
    ecx = memory<u32>(esp + 0xAA0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x118E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1195);  // SizedStoragePool_ReturnBlock
at6311FE:
    ecx = memory<u32>(esp + 0x3A0);
    ebx = 0;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at63122D;
    eax = memory<u32>(esp + 0x39C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x11BD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x11C4);  // SizedStoragePool_ReturnBlock
at63122D:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB5C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB5C;
    memory<u32>(esp + 0xB60) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xB68) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0x1206);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::shared::fn_630069 + 0x1211);
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(esp + 0x3C);
    if (edx != memory<u32>(ecx + 4)) goto at63128C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x1223);  // LIBCRT_unmatched_00bf6713
at63128C:
    eax = memory<u32>(esp + 0x3C);
    eax += 0xCu;
    if (memory<u32>(eax) != ebx) goto at63158F;
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x6EC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1243);  // NativeString_Assign
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x80u);
    if (!zero) goto at6312C2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x1259);  // LIBCRT_unmatched_00bf6713
at6312C2:
    esi = memory<u32>(esi);
    esi = memory<u32>(esi * 4 + game::exe::var::data::data_E0B5E0);
    push(c, esi);
    ecx = esp + 0x8CC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x126F);  // NativeString_Assign
    push(c, eax);
    edx = game::exe::var::text::FE_scoring_friendlyhit;  // "FE.scoring_friendlyhit|.: |"
    ecx = esp + 0xA2C;
    memory<u8>(esp + 0xE78) = u8(0x81u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_630069 + 0x1289);  // NativeString_ConstructPrefixedHeader
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x6F8;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0x82u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x12AF);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x12B6);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA2C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x81u);
    if (zero) goto at63134C;
    ecx = memory<u32>(esp + 0xA28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x12DC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x12E3);  // SizedStoragePool_ReturnBlock
at63134C:
    ecx = memory<u32>(esp + 0x8CC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x80u);
    if (zero) goto at631379;
    eax = memory<u32>(esp + 0x8C8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1309);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1310);  // SizedStoragePool_ReturnBlock
at631379:
    ecx = memory<u32>(esp + 0x6EC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at6313A6;
    eax = memory<u32>(esp + 0x6E8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1336);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x133D);  // SizedStoragePool_ReturnBlock
at6313A6:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC2C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC30) = x0.u[0];
    memory<u32>(esp + 0xC34) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x3B0;
    memory<u32>(esp + 0xC3C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x138A);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x3B0;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE7C) = u8(0x83u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x13A3);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC2C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x13B4);
    eax = memory<u32>(esp + 0x3B0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at63144A;
    ecx = memory<u32>(esp + 0x3AC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x13DA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x13E1);  // SizedStoragePool_ReturnBlock
at63144A:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC4C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC50) = x0.u[0];
    memory<u32>(esp + 0xC54) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x5DC;
    memory<u32>(esp + 0xC5C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x142E);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x5DC;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0xE7C) = u8(0x84u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1447);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC4C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x1458);
    eax = memory<u32>(esp + 0x5DC);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at6314EE;
    ecx = memory<u32>(esp + 0x5D8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x147E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1485);  // SizedStoragePool_ReturnBlock
at6314EE:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC6C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC70) = x0.u[0];
    memory<u32>(esp + 0xC74) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x3C0;
    memory<u32>(esp + 0xC7C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x14D2);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3C0;
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0xE7C) = u8(0x85u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x14EB);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC6C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x14FC);
    eax = memory<u32>(esp + 0x3C0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at63165A;
    ecx = memory<u32>(esp + 0x3BC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    goto at63164E;
at63158F:
    eax = memory<u32>(esp + 0x64);
    if (eax != memory<u32>(ebp + 4)) goto at63159D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x1534);  // LIBCRT_unmatched_00bf6713
at63159D:
    esi = memory<u32>(esi);
    esi = memory<u32>(esi * 4 + game::exe::var::data::data_E0B5E0);
    push(c, esi);
    ecx = esp + 0x3D0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x154A);  // NativeString_Assign
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x778;
    memory<u8>(esp + 0xE78) = u8(0x86u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1563);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x3D4;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x784;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0x87u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1590);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x1597);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x778);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x86u);
    if (zero) goto at63162D;
    ecx = memory<u32>(esp + 0x774);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x15BD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x15C4);  // SizedStoragePool_ReturnBlock
at63162D:
    ecx = memory<u32>(esp + 0x3D0);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x7Bu);
    if (zero) goto at63165A;
    eax = memory<u32>(esp + 0x3CC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
at63164E:
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x15EA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x15F1);  // SizedStoragePool_ReturnBlock
at63165A:
    fpu.push(memory<float>(esp + 0x4C));
    eax = memory<u32>(esp + 0x114);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    push(c, eax);
    ecx = esp + 0x114;
    push(c, ecx);
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = memory<u32>(eax);
    push(c, edx);
    esi = ecx;
    push(c, esi);
    eax = esp + 0x78;
    push(c, eax);
    memory<u32>(esp + 0xE88) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::script::STL_MissionKillCounterTree_EraseRange, game::exe::fn::shared::fn_630069 + 0x162A);  // STL_MissionKillCounterTree_EraseRange
    ecx = memory<u32>(esp + 0x114);
    push(c, ecx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_630069 + 0x1637);  // _free
    esp += 4;
    ecx = esp + 0x60;
    memory<u32>(esp + 0x114) = ebx;
    memory<u32>(esp + 0x118) = ebx;
    enter(c, esp, game::exe::fn::other::fn_57F4A0, game::exe::fn::shared::fn_630069 + 0x1651);
    ebp = memory<u32>(esp + 0x60);
    ebx = memory<u32>(esp + 0x64);
    edi = memory<u32>(esp + 0x3C);
    goto at630E15;
at6316CB:
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::other::fn_57F430, game::exe::fn::shared::fn_630069 + 0x166B);
    edi = memory<u32>(esp + 0x3C);
    ebp = memory<u32>(esp + 0x38);
    esi = memory<u32>(esp + 0x2C);
    ebx = memory<u32>(esp + 0x14);
    goto at630DC4;
at6316E9:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    ecx = esp + 0x5EC;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x169F);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x5EC;
    push(c, edx);
    ecx = ebx;
    memory<u32>(esp + 0xE7C) = 0x88u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x16BB);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x16CC);
    eax = memory<u32>(esp + 0x5EC);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at631764;
    ecx = memory<u32>(esp + 0x5E8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x16F4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x16FB);  // SizedStoragePool_ReturnBlock
at631764:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x3E0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x170C);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBBC;
    push(c, eax);
    memory<u32>(esp + 0xBC0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x3E4;
    memory<u32>(esp + 0xBC8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebx;
    memory<u32>(esp + 0xE80) = 0x89u;
    memory<u32>(esp + 0xBD0) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1763);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0x176A);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x3E0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at6317FF;
    ecx = memory<u32>(esp + 0x3DC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x178F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1796);  // SizedStoragePool_ReturnBlock
at6317FF:
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::fn_57F350, game::exe::fn::shared::fn_630069 + 0x179F);
    esi = memory<u32>(esp + 0x2C);
    ecx = memory<u32>(esp + 0x28);
    edi = memory<u32>(esp + 0x30);
    ebx |= 0xFFFFFFFFu;
    goto at630C40;
at63181C:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x6FC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x17C4);  // NativeString_Assign
    edx = esp + 0xD98;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x700;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x8Au;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x17E8);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_630069 + 0x17EF);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x6FC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x44) = x0.u[0];
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63188F;
    ecx = memory<u32>(esp + 0x6F8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x181F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1826);  // SizedStoragePool_ReturnBlock
at63188F:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x3F0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1837);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x3F0;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Bu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1853);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x9B8) = x0.u[0];
    ecx = esp + 0x9B8;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x9C0) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x188A);
    eax = memory<u32>(esp + 0x3F0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63191F;
    ecx = memory<u32>(esp + 0x3EC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x18AF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x18B6);  // SizedStoragePool_ReturnBlock
at63191F:
    push(c, game::exe::var::text::vline2_FrameBox);  // "vline2_FrameBox"
    ecx = esp + 0x5FC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x18C7);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x5FC;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Cu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x18E3);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8D8) = x0.u[0];
    ecx = esp + 0x8D8;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8E0) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x191A);
    eax = memory<u32>(esp + 0x5FC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6319AF;
    ecx = memory<u32>(esp + 0x5F8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x193F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1946);  // SizedStoragePool_ReturnBlock
at6319AF:
    push(c, game::exe::var::text::vline3_FrameBox);  // "vline3_FrameBox"
    ecx = esp + 0x400;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1957);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x400;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Du;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1973);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xA68) = x0.u[0];
    ecx = esp + 0xA68;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0xA70) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x19AA);
    eax = memory<u32>(esp + 0x400);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at631A3F;
    ecx = memory<u32>(esp + 0x3FC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x19CF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x19D6);  // SizedStoragePool_ReturnBlock
at631A3F:
    push(c, game::exe::var::text::vline4_FrameBox);  // "vline4_FrameBox"
    ecx = esp + 0x808;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x19E7);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x808;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Eu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1A03);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8E8) = x0.u[0];
    ecx = esp + 0x8E8;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8F0) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x1A3A);
    eax = memory<u32>(esp + 0x808);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at631ACF;
    ecx = memory<u32>(esp + 0x804);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1A5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1A66);  // SizedStoragePool_ReturnBlock
at631ACF:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x410;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1A77);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x410;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x8Fu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1A93);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x1AA4);
    eax = memory<u32>(esp + 0x410);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at631B39;
    ecx = memory<u32>(esp + 0x40C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1AC9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1AD0);  // SizedStoragePool_ReturnBlock
at631B39:
    push(c, game::exe::var::text::separator_line_FrameBox);  // "separator_line_FrameBox"
    ecx = esp + 0x60C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1AE1);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x60C;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x90u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1AFD);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x1B0E);
    eax = memory<u32>(esp + 0x60C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at631BA3;
    ecx = memory<u32>(esp + 0x608);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1B33);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1B3A);  // SizedStoragePool_ReturnBlock
at631BA3:
    eax = memory<u32>(esp + 0x24);
    if (memory<u32>(eax + 0xB0) <= 0) goto at632F5C;
    eax = memory<u32>(esp + 0x54);
    memory<u8>(game::exe::var::data::data_E08C8B) = u8(0);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x10C);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_630069 + 0x1B68);  // GuiWidget_CloneSubtree
    esi = eax;
    edx = esp + 0x48;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x34) = esi;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0x1B7A);  // GuiWidget_SetResolvedPosition
    push(c, game::exe::var::text::FE_scoring_partyact);  // "FE.scoring_partyact"
    ecx = esp + 0x708;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1B8B);  // NativeString_Assign
    ebx = 0x91u;
    push(c, game::exe::var::text::header_Text);  // "header_Text"
    ecx = esp + 0x420;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1BA8);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x70C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x42C;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0x92u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1BD5);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x1BDC);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x420);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at631C71;
    ecx = memory<u32>(esp + 0x41C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1C01);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1C08);  // SizedStoragePool_ReturnBlock
at631C71:
    ecx = memory<u32>(esp + 0x708);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631CA0;
    eax = memory<u32>(esp + 0x704);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1C30);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1C37);  // SizedStoragePool_ReturnBlock
at631CA0:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x430;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1C48);  // NativeString_Assign
    edx = esp + 0x7BC;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x434;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x93u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1C6C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0x1C73);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x430);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631D08;
    ecx = memory<u32>(esp + 0x42C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1C98);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1C9F);  // SizedStoragePool_ReturnBlock
at631D08:
    push(c, game::exe::var::text::vline2_FrameBox);  // "vline2_FrameBox"
    ecx = esp + 0x61C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1CB0);  // NativeString_Assign
    ecx = esp + 0x7D0;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x620;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x94u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1CD4);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0x1CDB);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x61C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631D70;
    ecx = memory<u32>(esp + 0x618);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1D00);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1D07);  // SizedStoragePool_ReturnBlock
at631D70:
    push(c, game::exe::var::text::vline3_FrameBox);  // "vline3_FrameBox"
    ecx = esp + 0x440;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1D18);  // NativeString_Assign
    eax = esp + 0x7E4;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x444;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x95u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1D3C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0x1D43);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x440);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631DD8;
    ecx = memory<u32>(esp + 0x43C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1D68);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1D6F);  // SizedStoragePool_ReturnBlock
at631DD8:
    push(c, game::exe::var::text::vline4_FrameBox);  // "vline4_FrameBox"
    ecx = esp + 0x788;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1D80);  // NativeString_Assign
    edx = esp + 0x7F8;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x78C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x96u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1DA4);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0x1DAB);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x788);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631E40;
    ecx = memory<u32>(esp + 0x784);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1DD0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1DD7);  // SizedStoragePool_ReturnBlock
at631E40:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x450;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1DE8);  // NativeString_Assign
    ecx = esp + 0x80C;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x454;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x97u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1E0C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0x1E13);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x450);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631EA8;
    ecx = memory<u32>(esp + 0x44C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1E38);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1E3F);  // SizedStoragePool_ReturnBlock
at631EA8:
    push(c, game::exe::var::text::separator_line_FrameBox);  // "separator_line_FrameBox"
    ecx = esp + 0x62C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1E50);  // NativeString_Assign
    eax = esp + 0x740;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x630;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x98u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1E74);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_630069 + 0x1E7B);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x62C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at631F10;
    ecx = memory<u32>(esp + 0x628);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1EA0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1EA7);  // SizedStoragePool_ReturnBlock
at631F10:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_630069 + 0x1EB2);
    fpu.push(memory<float>(esp + 0xB8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x138));
    ebx = memory<u32>(esp + 0x24);
    ebx += 0xA8u;
    memory<u32>(esp + 0x28) = ebx;
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    eax = memory<u32>(ebx + 4);
    edi = memory<u32>(eax);
    memory<u32>(esp + 0x2C) = edi;
    goto at631F50;
at631F50:
    eax = memory<u32>(esp + 0x24);
    ebp = memory<u32>(eax + 0xAC);
    eax += 0xA8u;
    if (ebx == 0) goto at631F67;
    if (ebx == eax) goto at631F6C;
at631F67:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x1F03);  // LIBCRT_unmatched_00bf6713
at631F6C:
    if (edi == ebp) goto at632BD2;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x110);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_630069 + 0x1F21);  // GuiWidget_CloneSubtree
    { const u32 result = u32(ebx); zero = result == 0; }
    ebp = eax;
    memory<u32>(esp + 0x14) = ebp;
    if (!zero) goto at631F99;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x1F30);  // LIBCRT_unmatched_00bf6713
at631F99:
    if (edi != memory<u32>(ebx + 4)) goto at631FA3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x1F3A);  // LIBCRT_unmatched_00bf6713
at631FA3:
    eax = memory<u32>(edi + 0xC);
    eax = memory<u32>(eax * 4 + game::exe::var::data::data_E0B5E0);
    push(c, eax);
    ecx = esp + 0x714;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1F51);  // NativeString_Assign
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x460;
    memory<u32>(esp + 0xE78) = 0x99u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x1F6D);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x718;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x46C;
    push(c, eax);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0x9Au);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x1F9A);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x1FA1);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x460);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x99u);
    if (zero) goto at632037;
    ecx = memory<u32>(esp + 0x45C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1FC7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1FCE);  // SizedStoragePool_ReturnBlock
at632037:
    ecx = memory<u32>(esp + 0x714);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at632067;
    eax = memory<u32>(esp + 0x710);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x1FF7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x1FFE);  // SizedStoragePool_ReturnBlock
at632067:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB74) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xB74;
    memory<u32>(esp + 0xB78) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xB80) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0x2040);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::shared::fn_630069 + 0x204C);
    if (edi != memory<u32>(ebx + 4)) goto at6320BF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x2056);  // LIBCRT_unmatched_00bf6713
at6320BF:
    esi = memory<u32>(esp + 0x2C);
    ecx = memory<u32>(esi + 0x14);
    ebx = memory<u32>(ecx);
    eax = esi + 0x10;
    edi = eax;
    memory<u32>(esp + 0x3C) = ebx;
    memory<u32>(esp + 0x38) = edi;
at6320D5:
    ecx = memory<u32>(esp + 0x28);
    if (esi != memory<u32>(ecx + 4)) goto at6320E3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x207A);  // LIBCRT_unmatched_00bf6713
at6320E3:
    eax = esi + 0xC;
    esi = memory<u32>(eax + 8);
    eax += 4;
    if (edi == 0) goto at6320F4;
    if (edi == eax) goto at6320F9;
at6320F4:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x2090);  // LIBCRT_unmatched_00bf6713
at6320F9:
    if (ebx == esi) goto at632AA2;
    if (edi != 0) goto at63210A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x20A1);  // LIBCRT_unmatched_00bf6713
at63210A:
    if (ebx != memory<u32>(edi + 4)) goto at632114;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x20AB);  // LIBCRT_unmatched_00bf6713
at632114:
    ecx = memory<u32>(ebx + 0x14);
    edx = memory<u32>(ecx);
    eax = ebx + 0x10;
    ebp = eax;
    memory<u32>(esp + 0x64) = edx;
    memory<u32>(esp + 0x60) = ebp;
at632126:
    if (ebx != memory<u32>(edi + 4)) goto at632130;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x20C7);  // LIBCRT_unmatched_00bf6713
at632130:
    { const u32 result = u32(ebp); zero = result == 0; }
    esi = memory<u32>(ebx + 0x14);
    eax = ebx + 0x10;
    if (zero) goto at63213E;
    if (ebp == eax) goto at632143;
at63213E:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x20DA);  // LIBCRT_unmatched_00bf6713
at632143:
    edi = memory<u32>(esp + 0x64);
    if (edi == esi) goto at632A84;
    if (ebp != 0) goto at632158;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x20EF);  // LIBCRT_unmatched_00bf6713
at632158:
    if (edi != memory<u32>(ebp + 4)) goto at632162;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x20F9);  // LIBCRT_unmatched_00bf6713
at632162:
    eax = memory<u32>(esp + 0x38);
    { const u32 left = ebx, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    esi = memory<u32>(esp + 0x64);
    edi = esi + 0xC;
    if (!zero) goto at632177;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x210E);  // LIBCRT_unmatched_00bf6713
at632177:
    if (esi != memory<u32>(ebp + 4)) goto at632181;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x2118);  // LIBCRT_unmatched_00bf6713
at632181:
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x28);
    if (ecx != memory<u32>(edx + 4)) goto at632193;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x212A);  // LIBCRT_unmatched_00bf6713
at632193:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u8>(eax + 0x24D);
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edi + 4);
    push(c, ecx);
    push(c, edx);
    edx = memory<u32>(edi);
    push(c, eax);
    eax = memory<u32>(esp + 0x48);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(esp + 0x38);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    eax += 0xCu;
    eax = memory<u32>(eax);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::mission::damagePoints, game::exe::fn::shared::fn_630069 + 0x2168);  // ScoreTable_DamagePoints
    ebx = eax;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_630069 + 0x2180);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x470;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2193);  // NativeString_Assign
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x9Bu;
    if (!zero) goto at632215;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x21AC);  // LIBCRT_unmatched_00bf6713
at632215:
    ecx = memory<u32>(edi + 4);
    push(c, ecx);
    ecx = esp + 0x9CC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_630069 + 0x21BC);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x478;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0x9Cu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x21D8);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_630069 + 0x21DF);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x9CC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Bu);
    if (zero) goto at632275;
    ecx = memory<u32>(esp + 0x9C8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2205);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x220C);  // SizedStoragePool_ReturnBlock
at632275:
    ecx = memory<u32>(esp + 0x470);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6322A5;
    eax = memory<u32>(esp + 0x46C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2235);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x223C);  // SizedStoragePool_ReturnBlock
at6322A5:
    eax = memory<u32>(esp + 0x24);
    eax += 0xC0u;
    push(c, eax);
    ecx = esp + 0x108;
    enter(c, esp, game::exe::fn::other::fn_593480, game::exe::fn::shared::fn_630069 + 0x2252);
    ecx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0x9Du;
    if (!zero) goto at6322D4;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x226B);  // LIBCRT_unmatched_00bf6713
at6322D4:
    edx = memory<u32>(esp + 0x28);
    eax = memory<u32>(esp + 0x2C);
    if (eax != memory<u32>(edx + 4)) goto at6322E6;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x227D);  // LIBCRT_unmatched_00bf6713
at6322E6:
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(esp + 0x3C);
    if (edx != memory<u32>(ecx + 4)) goto at6322F8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x228F);  // LIBCRT_unmatched_00bf6713
at6322F8:
    eax = memory<u32>(esp + 0x64);
    if (eax != memory<u32>(ebp + 4)) goto at632306;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x229D);  // LIBCRT_unmatched_00bf6713
at632306:
    ecx = memory<u32>(esp + 0x2C);
    edx = memory<u32>(esp + 0x28);
    if (ecx != memory<u32>(edx + 4)) goto at632318;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x22AF);  // LIBCRT_unmatched_00bf6713
at632318:
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(esp + 0x38);
    if (eax != memory<u32>(ecx + 4)) goto at63232A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x22C1);  // LIBCRT_unmatched_00bf6713
at63232A:
    eax = memory<u32>(esp + 0x2C);
    eax += 0xCu;
    push(c, edi);
    push(c, eax);
    eax = memory<u32>(esp + 0x44);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x110;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_0062C170, game::exe::fn::shared::fn_630069 + 0x22DE);  // STL_Map_Subscript_0062C170
    ecx = eax;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_0062BB60, game::exe::fn::shared::fn_630069 + 0x22E5);  // STL_Map_Subscript_0062BB60
    ecx = eax;
    enter(c, esp, game::exe::fn::ai::counterOfCall, game::exe::fn::shared::fn_630069 + 0x22EC);
    edx = memory<u32>(esp + 0x24);
    ecx = memory<u8>(edx + 0x24D);
    x0.f[0] = float(s32(memory<u32>(eax)));
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edi);
    push(c, ecx);
    push(c, edx);
    push(c, ecx);
    memory<u32>(esp) = x0.u[0];
    push(c, eax);
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(esp + 0x4C);
    edx = memory<u32>(eax + 0xC);
    eax += 0xCu;
    eax = memory<u32>(game::exe::var::theGame);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    push(c, edx);
    enter(c, esp, game::exe::fn::mission::killPoints, game::exe::fn::shared::fn_630069 + 0x2330);  // ScoreTable_KillPoints
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x63C;
    ebx += eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2343);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x64);
    { const u32 left = ecx, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Eu);
    if (!zero) goto at6323C2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x2359);  // LIBCRT_unmatched_00bf6713
at6323C2:
    edx = memory<u32>(esp + 0x2C);
    eax = memory<u32>(esp + 0x28);
    if (edx != memory<u32>(eax + 4)) goto at6323D4;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x236B);  // LIBCRT_unmatched_00bf6713
at6323D4:
    ecx = memory<u32>(esp + 0x3C);
    edx = memory<u32>(esp + 0x38);
    if (ecx != memory<u32>(edx + 4)) goto at6323E6;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x237D);  // LIBCRT_unmatched_00bf6713
at6323E6:
    eax = memory<u32>(esp + 0x2C);
    eax += 0xCu;
    push(c, edi);
    push(c, eax);
    eax = memory<u32>(esp + 0x44);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x110;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_0062C170, game::exe::fn::shared::fn_630069 + 0x239A);  // STL_Map_Subscript_0062C170
    ecx = eax;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_0062BB60, game::exe::fn::shared::fn_630069 + 0x23A1);  // STL_Map_Subscript_0062BB60
    ecx = eax;
    enter(c, esp, game::exe::fn::ai::counterOfCall, game::exe::fn::shared::fn_630069 + 0x23A8);
    eax = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x8FC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_630069 + 0x23B7);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x644;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0x9Fu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x23D3);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_630069 + 0x23DA);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8FC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Eu);
    if (zero) goto at632470;
    ecx = memory<u32>(esp + 0x8F8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2400);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2407);  // SizedStoragePool_ReturnBlock
at632470:
    ecx = memory<u32>(esp + 0x63C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at63249D;
    eax = memory<u32>(esp + 0x638);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x242D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2434);  // SizedStoragePool_ReturnBlock
at63249D:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x480;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2445);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0xA3C;
    memory<u8>(esp + 0xE78) = u8(0xA0u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_630069 + 0x245A);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x488;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xA1u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2476);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_630069 + 0x247D);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA3C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA0u);
    if (zero) goto at632513;
    ecx = memory<u32>(esp + 0xA38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x24A3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x24AA);  // SizedStoragePool_ReturnBlock
at632513:
    ecx = memory<u32>(esp + 0x480);
    ebx = 0;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at632542;
    eax = memory<u32>(esp + 0x47C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x24D2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x24D9);  // SizedStoragePool_ReturnBlock
at632542:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAD8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAD8;
    memory<u32>(esp + 0xADC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xAE4) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0x251B);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_630069 + 0x2526);
    ecx = memory<u32>(esp + 0x38);
    edx = memory<u32>(esp + 0x3C);
    if (edx != memory<u32>(ecx + 4)) goto at6325A1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x2538);  // LIBCRT_unmatched_00bf6713
at6325A1:
    eax = memory<u32>(esp + 0x3C);
    eax += 0xCu;
    if (memory<u32>(eax) != ebx) goto at632948;
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x7CC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2558);  // NativeString_Assign
    eax = memory<u32>(esp + 0x64);
    { const u32 left = eax, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA2u);
    if (!zero) goto at6325D7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x256E);  // LIBCRT_unmatched_00bf6713
at6325D7:
    edi = memory<u32>(edi);
    edi = memory<u32>(edi * 4 + game::exe::var::data::data_E0B5E0);
    push(c, edi);
    ecx = esp + 0x9DC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2584);  // NativeString_Assign
    push(c, eax);
    edx = game::exe::var::text::FE_scoring_friendlyhit;  // "FE.scoring_friendlyhit|.: |"
    ecx = esp + 0x90C;
    memory<u8>(esp + 0xE78) = u8(0xA3u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_630069 + 0x259E);  // NativeString_ConstructPrefixedHeader
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x7D8;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xA4u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x25C4);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x25CB);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x90C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA3u);
    if (zero) goto at632661;
    ecx = memory<u32>(esp + 0x908);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x25F1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x25F8);  // SizedStoragePool_ReturnBlock
at632661:
    ecx = memory<u32>(esp + 0x9DC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA2u);
    if (zero) goto at63268E;
    eax = memory<u32>(esp + 0x9D8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x261E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2625);  // SizedStoragePool_ReturnBlock
at63268E:
    ecx = memory<u32>(esp + 0x7CC);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at6326BB;
    eax = memory<u32>(esp + 0x7C8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x264B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2652);  // SizedStoragePool_ReturnBlock
at6326BB:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC8C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC90) = x0.u[0];
    memory<u32>(esp + 0xC94) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x490;
    memory<u32>(esp + 0xC9C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x269F);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x490;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0xA5u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x26B8);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC8C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x26C9);
    eax = memory<u32>(esp + 0x490);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at63275F;
    ecx = memory<u32>(esp + 0x48C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x26EF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x26F6);  // SizedStoragePool_ReturnBlock
at63275F:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCAC) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCB0) = x0.u[0];
    memory<u32>(esp + 0xCB4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x64C;
    memory<u32>(esp + 0xCBC) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2743);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x64C;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0xA6u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x275C);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xCAC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x276D);
    eax = memory<u32>(esp + 0x64C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at632803;
    ecx = memory<u32>(esp + 0x648);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2793);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x279A);  // SizedStoragePool_ReturnBlock
at632803:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCCC) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCD0) = x0.u[0];
    memory<u32>(esp + 0xCD4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x4A0;
    memory<u32>(esp + 0xCDC) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x27E7);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4A0;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0xA7u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2800);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xCCC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x2811);
    eax = memory<u32>(esp + 0x4A0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at6328A7;
    ecx = memory<u32>(esp + 0x49C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2837);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x283E);  // SizedStoragePool_ReturnBlock
at6328A7:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCEC) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xCF0) = x0.u[0];
    memory<u32>(esp + 0xCF4) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x724;
    memory<u32>(esp + 0xCFC) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x288B);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x724;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0xA8u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x28A4);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xCEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x28B5);
    eax = memory<u32>(esp + 0x724);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at632A13;
    ecx = memory<u32>(esp + 0x720);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    goto at632A07;
at632948:
    eax = memory<u32>(esp + 0x64);
    if (eax != memory<u32>(ebp + 4)) goto at632956;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_630069 + 0x28ED);  // LIBCRT_unmatched_00bf6713
at632956:
    edi = memory<u32>(edi);
    edi = memory<u32>(edi * 4 + game::exe::var::data::data_E0B5E0);
    push(c, edi);
    ecx = esp + 0x65C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2903);  // NativeString_Assign
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x4B0;
    memory<u8>(esp + 0xE78) = u8(0xA9u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x291C);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x660;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x4BC;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xAAu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2949);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x2950);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x4B0);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xA9u);
    if (zero) goto at6329E6;
    ecx = memory<u32>(esp + 0x4AC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2976);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x297D);  // SizedStoragePool_ReturnBlock
at6329E6:
    ecx = memory<u32>(esp + 0x65C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x9Du);
    if (zero) goto at632A13;
    eax = memory<u32>(esp + 0x658);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
at632A07:
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x29A3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x29AA);  // SizedStoragePool_ReturnBlock
at632A13:
    fpu.push(memory<float>(esp + 0x4C));
    eax = memory<u32>(esp + 0x108);
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    push(c, eax);
    ecx = esp + 0x108;
    push(c, ecx);
    memory<float>(esp + 0x54) = float(fpu.pop());
    edx = memory<u32>(eax);
    push(c, edx);
    esi = ecx;
    push(c, esi);
    eax = esp + 0x78;
    push(c, eax);
    memory<u32>(esp + 0xE88) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::script::STL_MissionKillCounterTree_EraseRange, game::exe::fn::shared::fn_630069 + 0x29E3);  // STL_MissionKillCounterTree_EraseRange
    ecx = memory<u32>(esp + 0x108);
    push(c, ecx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_630069 + 0x29F0);  // _free
    esp += 4;
    ecx = esp + 0x60;
    memory<u32>(esp + 0x108) = ebx;
    memory<u32>(esp + 0x10C) = ebx;
    enter(c, esp, game::exe::fn::other::fn_57F4A0, game::exe::fn::shared::fn_630069 + 0x2A0A);
    ebp = memory<u32>(esp + 0x60);
    ebx = memory<u32>(esp + 0x3C);
    edi = memory<u32>(esp + 0x38);
    goto at632126;
at632A84:
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::other::fn_57F430, game::exe::fn::shared::fn_630069 + 0x2A24);
    ebx = memory<u32>(esp + 0x3C);
    edi = memory<u32>(esp + 0x38);
    esi = memory<u32>(esp + 0x2C);
    ebp = memory<u32>(esp + 0x14);
    goto at6320D5;
at632AA2:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    ecx = esp + 0x4BC;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2A58);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x4BC;
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xABu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2A74);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x2A85);
    eax = memory<u32>(esp + 0x4BC);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at632B1D;
    ecx = memory<u32>(esp + 0x4B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2AAD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2AB4);  // SizedStoragePool_ReturnBlock
at632B1D:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x798;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2AC5);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAF0;
    push(c, eax);
    memory<u32>(esp + 0xAF4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x79C;
    memory<u32>(esp + 0xAFC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE80) = 0xACu;
    memory<u32>(esp + 0xB04) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2B1C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0x2B23);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x798);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at632BB8;
    ecx = memory<u32>(esp + 0x794);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2B48);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2B4F);  // SizedStoragePool_ReturnBlock
at632BB8:
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::fn_57F350, game::exe::fn::shared::fn_630069 + 0x2B58);
    edi = memory<u32>(esp + 0x2C);
    ebx = memory<u32>(esp + 0x28);
    esi = memory<u32>(esp + 0x30);
    goto at631F50;
at632BD2:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x4CC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2B7A);  // NativeString_Assign
    edx = esp + 0xDB0;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x4D0;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xADu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2B9E);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_630069 + 0x2BA5);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x4CC);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x44) = x0.u[0];
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632C48;
    ecx = memory<u32>(esp + 0x4C8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2BD8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2BDF);  // SizedStoragePool_ReturnBlock
at632C48:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x66C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2BF0);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x66C;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xAEu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2C0C);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x918) = x0.u[0];
    ecx = esp + 0x918;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x920) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x2C43);
    eax = memory<u32>(esp + 0x66C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632CD8;
    ecx = memory<u32>(esp + 0x668);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2C68);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2C6F);  // SizedStoragePool_ReturnBlock
at632CD8:
    push(c, game::exe::var::text::vline2_FrameBox);  // "vline2_FrameBox"
    ecx = esp + 0x4DC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2C80);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4DC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xAFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2C9C);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xA88) = x0.u[0];
    ecx = esp + 0xA88;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0xA90) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x2CD3);
    eax = memory<u32>(esp + 0x4DC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632D68;
    ecx = memory<u32>(esp + 0x4D8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2CF8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2CFF);  // SizedStoragePool_ReturnBlock
at632D68:
    push(c, game::exe::var::text::vline3_FrameBox);  // "vline3_FrameBox"
    ecx = esp + 0x734;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2D10);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x734;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xB0u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2D2C);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x928) = x0.u[0];
    ecx = esp + 0x928;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x930) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x2D63);
    eax = memory<u32>(esp + 0x734);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632DF8;
    ecx = memory<u32>(esp + 0x730);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2D88);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2D8F);  // SizedStoragePool_ReturnBlock
at632DF8:
    push(c, game::exe::var::text::vline4_FrameBox);  // "vline4_FrameBox"
    ecx = esp + 0x4EC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2DA0);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4EC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xB1u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2DBC);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x44));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x9E8) = x0.u[0];
    ecx = esp + 0x9E8;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x9F0) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x2DF3);
    eax = memory<u32>(esp + 0x4EC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632E88;
    ecx = memory<u32>(esp + 0x4E8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2E18);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2E1F);  // SizedStoragePool_ReturnBlock
at632E88:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x67C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2E30);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x67C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xB2u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2E4C);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x2E5D);
    eax = memory<u32>(esp + 0x67C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632EF2;
    ecx = memory<u32>(esp + 0x678);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2E82);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2E89);  // SizedStoragePool_ReturnBlock
at632EF2:
    push(c, game::exe::var::text::separator_line_FrameBox);  // "separator_line_FrameBox"
    ecx = esp + 0x4FC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2E9A);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4FC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xB3u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2EB6);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_630069 + 0x2EC7);
    eax = memory<u32>(esp + 0x4FC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at632F5C;
    ecx = memory<u32>(esp + 0x4F8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2EEC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2EF3);  // SizedStoragePool_ReturnBlock
at632F5C:
    ebp = memory<u32>(esp + 0x24);
    eax = memory<u32>(ebp + 0xD4);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (!carry && !zero) goto at632F94;
    if (memory<u32>(ebp + 0xE0) > 0) goto at632F94;
    { const u32 bits = memory<u32>(ebp + 0x14); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218)) goto at632F94;
    if (s32(memory<u32>(ebp + 0x1DC)) > 0) goto at632F94;
    if (memory<u32>(ebp + 0x50) <= 0) goto at6359A3;
at632F94:
    eax = memory<u32>(esp + 0x54);
    memory<u8>(game::exe::var::data::data_E08C8B) = u8(0);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x10C);
    edi |= 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_630069 + 0x2F4B);  // GuiWidget_CloneSubtree
    esi = eax;
    edx = esp + 0x48;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esi;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_630069 + 0x2F5D);  // GuiWidget_SetResolvedPosition
    push(c, game::exe::var::text::FE_scoring_command);  // "FE.scoring_command"
    ecx = esp + 0x50C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2F6E);  // NativeString_Assign
    ebx = 0xB4u;
    push(c, game::exe::var::text::header_Text);  // "header_Text"
    ecx = esp + 0x7F4;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x2F8B);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x510;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x800;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xB5u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x2FB8);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x2FBF);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x7F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633054;
    ecx = memory<u32>(esp + 0x7F0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x2FE4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x2FEB);  // SizedStoragePool_ReturnBlock
at633054:
    ecx = memory<u32>(esp + 0x50C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633080;
    eax = memory<u32>(esp + 0x508);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x3010);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x3017);  // SizedStoragePool_ReturnBlock
at633080:
    push(c, game::exe::var::text::FE_scoring_command_type);  // "FE.scoring_command_type"
    ecx = esp + 0x51C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x3028);  // NativeString_Assign
    ebx = 0xB6u;
    push(c, game::exe::var::text::done_by_Text);  // "done_by_Text"
    ecx = esp + 0x68C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x3045);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x520;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x698;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xB7u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x3072);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x3079);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x68C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at63310E;
    ecx = memory<u32>(esp + 0x688);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x309E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x30A5);  // SizedStoragePool_ReturnBlock
at63310E:
    ecx = memory<u32>(esp + 0x51C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63313A;
    eax = memory<u32>(esp + 0x518);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x30CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x30D1);  // SizedStoragePool_ReturnBlock
at63313A:
    push(c, game::exe::var::text::FE_scoring_command_amount);  // "FE.scoring_command_amount"
    ecx = esp + 0x24C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x30E2);  // NativeString_Assign
    ebx = 0xB8u;
    push(c, game::exe::var::text::done_to_Text);  // "done_to_Text"
    ecx = esp + 0x244;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x30FF);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x250;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x250;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xB9u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x312C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_630069 + 0x3133);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x244);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6331C8;
    ecx = memory<u32>(esp + 0x240);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x3158);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x315F);  // SizedStoragePool_ReturnBlock
at6331C8:
    ecx = memory<u32>(esp + 0x24C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6331F4;
    eax = memory<u32>(esp + 0x248);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_630069 + 0x3184);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_630069 + 0x318B);  // SizedStoragePool_ReturnBlock
at6331F4:
    push(c, game::exe::var::text::damage_Text);  // "damage_Text"
    ecx = esp + 0x25C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_630069 + 0x319C);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x25C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xBAu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_630069 + 0x31B8);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_630069 + 0x31C3);
    eax = memory<u32>(esp + 0x25C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633258;
    ecx = memory<u32>(esp + 0x258);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x7);  // SizedStoragePool_ReturnBlock
at633258:
    push(c, game::exe::var::text::kills_Text);  // "kills_Text"
    ecx = esp + 0x268;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x18);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x268;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xBBu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x34);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x3F);
    eax = memory<u32>(esp + 0x268);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6332BC;
    ecx = memory<u32>(esp + 0x264);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x64);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x6B);  // SizedStoragePool_ReturnBlock
at6332BC:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x278;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x7C);  // NativeString_Assign
    ecx = esp + 0x7BC;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x27C;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBCu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xA0);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0xA7);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x278);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633324;
    ecx = memory<u32>(esp + 0x274);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xCC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xD3);  // SizedStoragePool_ReturnBlock
at633324:
    push(c, game::exe::var::text::vline2_FrameBox);  // "vline2_FrameBox"
    ecx = esp + 0x288;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xE4);  // NativeString_Assign
    eax = esp + 0x7D0;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x28C;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBDu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x108);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x10F);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x288);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63338C;
    ecx = memory<u32>(esp + 0x284);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x134);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x13B);  // SizedStoragePool_ReturnBlock
at63338C:
    push(c, game::exe::var::text::vline3_FrameBox);  // "vline3_FrameBox"
    ecx = esp + 0x298;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x14C);  // NativeString_Assign
    edx = esp + 0x7E4;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x29C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBEu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x170);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x177);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x298);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6333F4;
    ecx = memory<u32>(esp + 0x294);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x19C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1A3);  // SizedStoragePool_ReturnBlock
at6333F4:
    push(c, game::exe::var::text::vline4_FrameBox);  // "vline4_FrameBox"
    ecx = esp + 0x2A8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1B4);  // NativeString_Assign
    ecx = esp + 0x7F8;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x2AC;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1D8);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x1DF);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2A8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63345C;
    ecx = memory<u32>(esp + 0x2A4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x204);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x20B);  // SizedStoragePool_ReturnBlock
at63345C:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x2B8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x21C);  // NativeString_Assign
    eax = esp + 0x80C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x2BC;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xC0u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x240);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x247);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2B8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6334C4;
    ecx = memory<u32>(esp + 0x2B4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x26C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x273);  // SizedStoragePool_ReturnBlock
at6334C4:
    push(c, game::exe::var::text::separator_line_FrameBox);  // "separator_line_FrameBox"
    ecx = esp + 0x2C8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x284);  // NativeString_Assign
    edx = esp + 0x740;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x2CC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xC1u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2A8);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x2AF);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2C8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63352C;
    ecx = memory<u32>(esp + 0x2C4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2D4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2DB);  // SizedStoragePool_ReturnBlock
at63352C:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x2E6);
    fpu.push(memory<float>(esp + 0xB8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x138));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    eax = memory<u32>(ebp + 0xD4);
    if (eax == 0) goto at633CFB;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x110);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x320);  // GuiWidget_CloneSubtree
    esi = eax;
    push(c, game::exe::var::text::FE_scoring_remaining);  // "FE.scoring_remaining"
    ecx = esp + 0x2E8;
    memory<u32>(esp + 0x3C) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x337);  // NativeString_Assign
    ebx = 0xC2u;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x2D8;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x354);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x2EC;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x2E4;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xC3u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x381);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x388);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x2D8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633605;
    ecx = memory<u32>(esp + 0x2D4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3AD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3B4);  // SizedStoragePool_ReturnBlock
at633605:
    ecx = memory<u32>(esp + 0x2E8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633635;
    eax = memory<u32>(esp + 0x2E4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3DD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3E4);  // SizedStoragePool_ReturnBlock
at633635:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    esi = memory<u32>(esp + 0x38);
    memory<u32>(esp + 0xB08) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xB08;
    memory<u32>(esp + 0xB0C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xB14) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x42A);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x435);
    ebx = memory<u32>(esp + 0x24);
    eax = memory<u32>(ebx + 0xD0);
    ebp = memory<u32>(eax);
    ebx += 0xCCu;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = ebx;
at6336A0:
    eax = memory<u32>(esp + 0x24);
    edi = memory<u32>(eax + 0xD0);
    eax += 0xCCu;
    if (ebx == 0) goto at6336B7;
    if (ebx == eax) goto at6336BC;
at6336B7:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x46B);  // LIBCRT_unmatched_00bf6713
at6336BC:
    if (ebp == edi) goto at633BE5;
    if (ebx != 0) goto at6336CD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x47C);  // LIBCRT_unmatched_00bf6713
at6336CD:
    if (ebp != memory<u32>(ebx + 4)) goto at6336D7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x486);  // LIBCRT_unmatched_00bf6713
at6336D7:
    if (memory<u32>(ebp + 0xC) != 0) goto at633BCB;
    if (ebp != memory<u32>(ebx + 4)) goto at6336EB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x49A);  // LIBCRT_unmatched_00bf6713
at6336EB:
    eax = memory<u32>(ebp + 0x14);
    esi = memory<u32>(eax);
    edi = ebp + 0x10;
    memory<u32>(esp + 0x18) = esi;
    memory<u32>(esp + 0x14) = edi;
    goto at633700;
at633700:
    if (ebp != memory<u32>(ebx + 4)) goto at63370A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4B9);  // LIBCRT_unmatched_00bf6713
at63370A:
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(ebp + 0x14);
    eax = ebp + 0x10;
    if (zero) goto at633718;
    if (edi == eax) goto at63371D;
at633718:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4CC);  // LIBCRT_unmatched_00bf6713
at63371D:
    if (esi == ebx) goto at633BCB;
    if (edi != 0) goto at63372E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4DD);  // LIBCRT_unmatched_00bf6713
at63372E:
    if (esi != memory<u32>(edi + 4)) goto at633742;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4E7);  // LIBCRT_unmatched_00bf6713
    if (esi != memory<u32>(edi + 4)) goto at633742;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4F1);  // LIBCRT_unmatched_00bf6713
at633742:
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(ecx + 8);
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::weapons::BSP_ScoreTable_RemainingUnitPoints, game::exe::fn::shared::fn_633251 + 0x50E);  // ScoreTable_RemainingUnitPoints
    edi = eax;
    eax = memory<u32>(esp + 0x54);
    edi *= memory<u32>(esi + 0x10);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x52A);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x2F8;
    ebp = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x53D);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x2F8;
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC4u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x559);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x564);
    eax = memory<u32>(esp + 0x2F8);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6337E4;
    ecx = memory<u32>(esp + 0x2F4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x58C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x593);  // SizedStoragePool_ReturnBlock
at6337E4:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x308;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x5A4);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x308;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC5u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x5C0);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x5CB);
    eax = memory<u32>(esp + 0x308);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633848;
    ecx = memory<u32>(esp + 0x304);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x5F0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x5F7);  // SizedStoragePool_ReturnBlock
at633848:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x318;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x608);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x93C;
    memory<u32>(esp + 0xE78) = 0xC6u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x620);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x320;
    push(c, ecx);
    ecx = ebp;
    memory<u8>(esp + 0xE84) = u8(0xC7u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x63C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x643);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x93C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xC6u);
    if (zero) goto at6338C1;
    ecx = memory<u32>(esp + 0x938);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x669);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x670);  // SizedStoragePool_ReturnBlock
at6338C1:
    ecx = memory<u32>(esp + 0x318);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6338ED;
    eax = memory<u32>(esp + 0x314);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x695);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x69C);  // SizedStoragePool_ReturnBlock
at6338ED:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x328;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x6AD);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x328;
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC8u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x6C9);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x6DA);
    eax = memory<u32>(esp + 0x328);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633957;
    ecx = memory<u32>(esp + 0x324);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x6FF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x706);  // SizedStoragePool_ReturnBlock
at633957:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x338;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x717);  // NativeString_Assign
    push(c, game::exe::var::rdata::rdata_CE584C);
    ecx = esp + 0xA7C;
    memory<u32>(esp + 0xE78) = 0xC9u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x733);  // NativeString_Assign
    ebx = eax;
    push(c, game::exe::var::rdata::rdata_CF52FC);  // "|. (x"
    ecx = esp + 0x95C;
    memory<u8>(esp + 0xE78) = u8(0xCAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x74E);  // NativeString_Assign
    edi = eax;
    eax = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCBu);
    if (!zero) goto at6339B7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x766);  // LIBCRT_unmatched_00bf6713
at6339B7:
    eax = memory<u32>(esi + 0xC);
    eax = memory<u32>(eax * 4 + game::exe::var::data::data_E0B5E0);
    push(c, edi);
    edx = eax;
    ecx = esp + 0x9FC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_633251 + 0x77F);  // NativeString_ConstructPrefixedHeader
    edi = eax;
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = memory<u32>(ecx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCCu);
    if (!zero) goto at6339E8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x797);  // LIBCRT_unmatched_00bf6713
at6339E8:
    edx = memory<u32>(esi + 0x10);
    push(c, edx);
    eax = esp + 0x94C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::shared::fn_633251 + 0x7AA);  // NativeString_ConcatInt
    push(c, ebx);
    ecx = esp + 0xA4C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xCDu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0x7C2);  // NativeString_Concat
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    edx = esp + 0x344;
    push(c, edx);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0xCEu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x7E8);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x7EF);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA4C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCDu);
    if (zero) goto at633A6D;
    ecx = memory<u32>(esp + 0xA48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x815);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x81C);  // SizedStoragePool_ReturnBlock
at633A6D:
    ecx = memory<u32>(esp + 0x94C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCCu);
    if (zero) goto at633A9A;
    eax = memory<u32>(esp + 0x948);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x842);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x849);  // SizedStoragePool_ReturnBlock
at633A9A:
    ecx = memory<u32>(esp + 0x9FC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCBu);
    if (zero) goto at633AC7;
    eax = memory<u32>(esp + 0x9F8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x86F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x876);  // SizedStoragePool_ReturnBlock
at633AC7:
    ecx = memory<u32>(esp + 0x95C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCAu);
    if (zero) goto at633AF4;
    eax = memory<u32>(esp + 0x958);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x89C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x8A3);  // SizedStoragePool_ReturnBlock
at633AF4:
    ecx = memory<u32>(esp + 0xA7C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xC9u);
    if (zero) goto at633B21;
    eax = memory<u32>(esp + 0xA78);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x8C9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x8D0);  // SizedStoragePool_ReturnBlock
at633B21:
    ecx = memory<u32>(esp + 0x338);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633B51;
    eax = memory<u32>(esp + 0x334);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x8F9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x900);  // SizedStoragePool_ReturnBlock
at633B51:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB20) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB20;
    memory<u32>(esp + 0xB24) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xB2C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x942);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x94E);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    ecx = esp + 0x14;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::fn_57F4A0, game::exe::fn::shared::fn_633251 + 0x965);
    esi = memory<u32>(esp + 0x18);
    ebp = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x14);
    ebx = memory<u32>(esp + 0x30);
    goto at633700;
at633BCB:
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::fn_57F430, game::exe::fn::shared::fn_633251 + 0x983);
    ebp = memory<u32>(esp + 0x34);
    ebx = memory<u32>(esp + 0x30);
    esi = memory<u32>(esp + 0x38);
    goto at6336A0;
at633BE5:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    ecx = esp + 0x348;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x9B3);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x348;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xCFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x9CF);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x9E0);
    eax = memory<u32>(esp + 0x348);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633C60;
    ecx = memory<u32>(esp + 0x344);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xA08);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xA0F);  // SizedStoragePool_ReturnBlock
at633C60:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x358;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xA20);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB38;
    push(c, eax);
    memory<u32>(esp + 0xB3C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x35C;
    memory<u32>(esp + 0xB44) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xD0u;
    memory<u32>(esp + 0xB4C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xA77);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0xA7E);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x358);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633CFB;
    ecx = memory<u32>(esp + 0x354);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xAA3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xAAA);  // SizedStoragePool_ReturnBlock
at633CFB:
    edi = memory<u32>(esp + 0x24);
    if (memory<u32>(edi + 0xE0) == 0) goto at63457B;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x110);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0xAD1);  // GuiWidget_CloneSubtree
    esi = eax;
    push(c, game::exe::var::text::FE_scoring_suicide);  // "FE.scoring_suicide"
    ecx = esp + 0x378;
    memory<u32>(esp + 0x18) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xAE8);  // NativeString_Assign
    ebx = 0xD1u;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x368;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xB05);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x37C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x374;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xD2u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xB32);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0xB39);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x368);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633DB6;
    ecx = memory<u32>(esp + 0x364);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xB5E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xB65);  // SizedStoragePool_ReturnBlock
at633DB6:
    ecx = memory<u32>(esp + 0x378);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633DE6;
    eax = memory<u32>(esp + 0x374);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xB8E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xB95);  // SizedStoragePool_ReturnBlock
at633DE6:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB50) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xB50;
    memory<u32>(esp + 0xB54) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xB5C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0xBD7);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0xBE2);
    eax = memory<u32>(edi + 0xDC);
    ebp = memory<u32>(eax);
    edi += 0xD8u;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = edi;
    esp = esp;
at633E50:
    eax = memory<u32>(esp + 0x24);
    ebx = memory<u32>(eax + 0xDC);
    eax += 0xD8u;
    if (edi == 0) goto at633E67;
    if (edi == eax) goto at633E6C;
at633E67:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xC1B);  // LIBCRT_unmatched_00bf6713
at633E6C:
    if (ebp == ebx) goto at634465;
    if (edi != 0) goto at633E7D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xC2C);  // LIBCRT_unmatched_00bf6713
at633E7D:
    if (ebp != memory<u32>(edi + 4)) goto at633E91;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xC36);  // LIBCRT_unmatched_00bf6713
    if (ebp != memory<u32>(edi + 4)) goto at633E91;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xC40);  // LIBCRT_unmatched_00bf6713
at633E91:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(ebp + 0xC);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::mission::suicidePoints, game::exe::fn::shared::fn_633251 + 0xC62);  // ScoreTable_SuicidePoints
    edi = eax;
    eax = memory<u32>(esp + 0x54);
    edi *= memory<u32>(ebp + 0x10);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0xC7E);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x388;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xC91);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x388;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD3u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xCAD);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0xCB8);
    eax = memory<u32>(esp + 0x388);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633F38;
    ecx = memory<u32>(esp + 0x384);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xCE0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xCE7);  // SizedStoragePool_ReturnBlock
at633F38:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x398;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xCF8);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x398;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD4u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xD14);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0xD1F);
    eax = memory<u32>(esp + 0x398);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633F9C;
    ecx = memory<u32>(esp + 0x394);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xD44);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xD4B);  // SizedStoragePool_ReturnBlock
at633F9C:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x3A8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xD5C);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x96C;
    memory<u32>(esp + 0xE78) = 0xD5u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0xD74);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x3B0;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xD6u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xD90);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0xD97);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x96C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xD5u);
    if (zero) goto at634015;
    ecx = memory<u32>(esp + 0x968);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xDBD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xDC4);  // SizedStoragePool_ReturnBlock
at634015:
    ecx = memory<u32>(esp + 0x3A8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634041;
    eax = memory<u32>(esp + 0x3A4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xDE9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xDF0);  // SizedStoragePool_ReturnBlock
at634041:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD0C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD10) = x0.u[0];
    memory<u32>(esp + 0xD14) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x3B8;
    memory<u32>(esp + 0xD1C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xE3D);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x3B8;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD7u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xE59);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xD0C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0xE6A);
    eax = memory<u32>(esp + 0x3B8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6340E7;
    ecx = memory<u32>(esp + 0x3B4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xE8F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xE96);  // SizedStoragePool_ReturnBlock
at6340E7:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x3C8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xEA7);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3C8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD8u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xEC3);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0xED4);
    eax = memory<u32>(esp + 0x3C8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634151;
    ecx = memory<u32>(esp + 0x3C4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xEF9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xF00);  // SizedStoragePool_ReturnBlock
at634151:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x3D8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xF11);  // NativeString_Assign
    push(c, game::exe::var::rdata::rdata_CE584C);
    ecx = esp + 0xA1C;
    memory<u32>(esp + 0xE78) = 0xD9u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xF2D);  // NativeString_Assign
    ebx = eax;
    push(c, game::exe::var::rdata::rdata_CF52FC);  // "|. (x"
    ecx = esp + 0x98C;
    memory<u8>(esp + 0xE78) = u8(0xDAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xF48);  // NativeString_Assign
    edi = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDBu);
    if (!zero) goto at6341B1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xF60);  // LIBCRT_unmatched_00bf6713
at6341B1:
    eax = memory<u32>(ebp + 0xC);
    eax = memory<u32>(eax * 4 + game::exe::var::data::data_E0B5E0);
    push(c, edi);
    edx = eax;
    ecx = esp + 0xA5C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_633251 + 0xF79);  // NativeString_ConstructPrefixedHeader
    edi = eax;
    ecx = memory<u32>(esp + 0x30);
    { const u32 left = ebp, right = memory<u32>(ecx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDCu);
    if (!zero) goto at6341E2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xF91);  // LIBCRT_unmatched_00bf6713
at6341E2:
    edx = memory<u32>(ebp + 0x10);
    push(c, edx);
    eax = esp + 0x97C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::shared::fn_633251 + 0xFA4);  // NativeString_ConcatInt
    push(c, ebx);
    ecx = esp + 0xA0C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xDDu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0xFBC);  // NativeString_Concat
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    edx = esp + 0x3E4;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xDEu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xFE2);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0xFE9);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA0C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDDu);
    if (zero) goto at634267;
    ecx = memory<u32>(esp + 0xA08);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x100F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1016);  // SizedStoragePool_ReturnBlock
at634267:
    ecx = memory<u32>(esp + 0x97C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDCu);
    if (zero) goto at634294;
    eax = memory<u32>(esp + 0x978);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x103C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1043);  // SizedStoragePool_ReturnBlock
at634294:
    ecx = memory<u32>(esp + 0xA5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDBu);
    if (zero) goto at6342C1;
    eax = memory<u32>(esp + 0xA58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1069);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1070);  // SizedStoragePool_ReturnBlock
at6342C1:
    ecx = memory<u32>(esp + 0x98C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDAu);
    if (zero) goto at6342EE;
    eax = memory<u32>(esp + 0x988);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1096);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x109D);  // SizedStoragePool_ReturnBlock
at6342EE:
    ecx = memory<u32>(esp + 0xA1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xD9u);
    if (zero) goto at63431B;
    eax = memory<u32>(esp + 0xA18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x10C3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x10CA);  // SizedStoragePool_ReturnBlock
at63431B:
    ecx = memory<u32>(esp + 0x3D8);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63434A;
    eax = memory<u32>(esp + 0x3D4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x10F2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x10F9);  // SizedStoragePool_ReturnBlock
at63434A:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC3C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC40) = x0.u[0];
    memory<u32>(esp + 0xC44) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x3E8;
    memory<u32>(esp + 0xC4C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1146);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3E8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xDFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1162);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1173);
    eax = memory<u32>(esp + 0x3E8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6343F0;
    ecx = memory<u32>(esp + 0x3E4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1198);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x119F);  // SizedStoragePool_ReturnBlock
at6343F0:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB68) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB68;
    memory<u32>(esp + 0xB6C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xB74) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x11E1);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x11EC);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    ecx = esp + 0x30;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::fn_57F4A0, game::exe::fn::shared::fn_633251 + 0x1203);
    ebp = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x30);
    esi = memory<u32>(esp + 0x14);
    goto at633E50;
at634465:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    ecx = esp + 0x3F8;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1233);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x3F8;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE0u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x124F);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1260);
    eax = memory<u32>(esp + 0x3F8);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6344E0;
    ecx = memory<u32>(esp + 0x3F4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1288);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x128F);  // SizedStoragePool_ReturnBlock
at6344E0:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x408;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x12A0);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xACC;
    push(c, eax);
    memory<u32>(esp + 0xAD0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x40C;
    memory<u32>(esp + 0xAD8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xE1u;
    memory<u32>(esp + 0xAE0) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x12F7);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x12FE);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x408);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63457B;
    ecx = memory<u32>(esp + 0x404);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1323);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x132A);  // SizedStoragePool_ReturnBlock
at63457B:
    edi = memory<u32>(esp + 0x24);
    { const u32 bits = memory<u32>(edi + 0x14); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at634B98;
    esi = memory<u32>(esp + 0x54);
    edx = memory<u32>(esi + 0x118);
    ecx = memory<u32>(esi + 0x110);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x1356);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::FE_scoring_mapusage);  // "FE.scoring_mapusage"
    ecx = esp + 0x428;
    ebp = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1369);  // NativeString_Assign
    ebx = 0xE2u;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x418;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1386);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x42C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x424;
    push(c, ecx);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0xE3u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x13B3);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x13BA);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x418);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634637;
    ecx = memory<u32>(esp + 0x414);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x13DF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x13E6);  // SizedStoragePool_ReturnBlock
at634637:
    ecx = memory<u32>(esp + 0x428);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634666;
    eax = memory<u32>(esp + 0x424);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x140E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1415);  // SizedStoragePool_ReturnBlock
at634666:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAB4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xAB4;
    memory<u32>(esp + 0xAB8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xAC0) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1457);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1463);
    fpu.push(memory<float>(edi + 0x14));
    eax = memory<u32>(game::exe::var::theGame);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_ScoreTable_MapUsagePoints, game::exe::fn::shared::fn_633251 + 0x147A);  // ScoreTable_MapUsagePoints
    ecx = memory<u32>(esi + 0x118);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x114);
    edi = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x148E);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x438;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x14A1);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x438;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE4u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x14BD);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x14C8);
    eax = memory<u32>(esp + 0x438);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634745;
    ecx = memory<u32>(esp + 0x434);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x14ED);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x14F4);  // SizedStoragePool_ReturnBlock
at634745:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x448;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1505);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x448;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE5u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1521);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x152C);
    eax = memory<u32>(esp + 0x448);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6347A9;
    ecx = memory<u32>(esp + 0x444);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1551);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1558);  // SizedStoragePool_ReturnBlock
at6347A9:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x458;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1569);  // NativeString_Assign
    ebx = 0xE6u;
    push(c, edi);
    ecx = esp + 0x99C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x1582);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x460;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xE7u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x159E);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x15A5);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x99C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634822;
    ecx = memory<u32>(esp + 0x998);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x15CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x15D1);  // SizedStoragePool_ReturnBlock
at634822:
    ecx = memory<u32>(esp + 0x458);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634851;
    eax = memory<u32>(esp + 0x454);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x15F9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1600);  // SizedStoragePool_ReturnBlock
at634851:
    edx = memory<u32>(esp + 0x24);
    ecx = truncated(memory<float>(edx + 0x14));
    if (s32(ecx) < 3600) goto at6348A6;
    eax = 0x91A2B3C5u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 11);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
    eax = edi;
    eax = eax * 0xE10u;
    ecx -= eax;
    eax = ecx;
    edx = u32(s32(eax) >> 31);
    ecx = 0x3Cu;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    push(c, edx);
    push(c, eax);
    push(c, edi);
    edx = esp + 0xD28;
    push(c, game::exe::var::text::d_02d_02d);  // "%d:%02d:%02d"
    push(c, edx);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::shared::fn_633251 + 0x164D);  // _sprintf
    esp += 0x14u;
    edi |= 0xFFFFFFFFu;
    goto at634903;
at6348A6:
    if (s32(ecx) < 60) goto at6348E4;
    eax = 0x88888889u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = eax;
    edx = edx << 4;
    edx -= eax;
    edx += edx;
    edx += edx;
    ecx -= edx;
    push(c, ecx);
    push(c, eax);
    eax = esp + 0xD24;
    push(c, game::exe::var::text::d_02d);  // "%d:%02d"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::shared::fn_633251 + 0x168E);  // _sprintf
    esp += 0x10u;
    goto at634903;
at6348E4:
    if (s32(ecx) > 0) goto at6348ED;
    ecx = 1;
at6348ED:
    push(c, ecx);
    ecx = esp + 0xD20;
    push(c, game::exe::var::rdata::rdata_CE3A34);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::shared::fn_633251 + 0x16AF);  // _sprintf
    esp += 0xCu;
at634903:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x468;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x16C3);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x468;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE8u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x16DF);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x16F0);
    eax = memory<u32>(esp + 0x468);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63496D;
    ecx = memory<u32>(esp + 0x464);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1715);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x171C);  // SizedStoragePool_ReturnBlock
at63496D:
    eax = esp + 0xD1C;
    push(c, eax);
    ecx = esp + 0x488;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1730);  // NativeString_Assign
    ebx = 0xE9u;
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x478;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x174D);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x48C;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x484;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xEAu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x177A);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x1781);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x478);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6349FE;
    ecx = memory<u32>(esp + 0x474);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x17A6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x17AD);  // SizedStoragePool_ReturnBlock
at6349FE:
    ecx = memory<u32>(esp + 0x488);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634A2A;
    eax = memory<u32>(esp + 0x484);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x17D2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x17D9);  // SizedStoragePool_ReturnBlock
at634A2A:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAC0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAC0;
    memory<u32>(esp + 0xAC4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xACC) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x181B);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x1826);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x498;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1853);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x498;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xEBu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x186F);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1880);
    eax = memory<u32>(esp + 0x498);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634AFD;
    ecx = memory<u32>(esp + 0x494);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x18A5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x18AC);  // SizedStoragePool_ReturnBlock
at634AFD:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x4A8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x18BD);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB98;
    push(c, eax);
    memory<u32>(esp + 0xB9C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x4AC;
    memory<u32>(esp + 0xBA4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE80) = 0xECu;
    memory<u32>(esp + 0xBAC) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1914);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x191B);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x4A8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634B98;
    ecx = memory<u32>(esp + 0x4A4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1940);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1947);  // SizedStoragePool_ReturnBlock
at634B98:
    edx = memory<u32>(esp + 0x24);
    if (s32(memory<u32>(edx + 0x1DC)) <= 0) goto at6350F4;
    esi = memory<u32>(esp + 0x54);
    eax = memory<u32>(esi + 0x118);
    ecx = memory<u32>(esi + 0x110);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x196E);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::FE_scoring_badge);  // "FE.scoring_badge"
    ecx = esp + 0x4C4;
    edi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1981);  // NativeString_Assign
    ebx = 0xEDu;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x144;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x199E);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x4C8;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x150;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0xEEu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x19CB);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x19D2);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x144);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634C4F;
    ecx = memory<u32>(esp + 0x140);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x19F7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x19FE);  // SizedStoragePool_ReturnBlock
at634C4F:
    ecx = memory<u32>(esp + 0x4C4);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634C7E;
    eax = memory<u32>(esp + 0x4C0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1A26);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1A2D);  // SizedStoragePool_ReturnBlock
at634C7E:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBB0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBB0;
    memory<u32>(esp + 0xBB4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xBBC) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1A6F);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x1A7A);
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(esi + 0x118);
    ebp = memory<u32>(ecx + 0x1DC);
    ecx = memory<u32>(esi + 0x114);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x1A96);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x4D4;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1AA9);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4D4;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xEFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1AC5);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x1AD0);
    eax = memory<u32>(esp + 0x4D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634D4D;
    ecx = memory<u32>(esp + 0x4D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1AF5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1AFC);  // SizedStoragePool_ReturnBlock
at634D4D:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x4E4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1B0D);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x4E4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xF0u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1B29);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x1B34);
    eax = memory<u32>(esp + 0x4E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634DB1;
    ecx = memory<u32>(esp + 0x4E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1B59);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1B60);  // SizedStoragePool_ReturnBlock
at634DB1:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x4F4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1B71);  // NativeString_Assign
    ebx = 0xF1u;
    push(c, ebp);
    ecx = esp + 0xA9C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x1B8A);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x4FC;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xF2u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1BA6);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x1BAD);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA9C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634E2A;
    ecx = memory<u32>(esp + 0xA98);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1BD2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1BD9);  // SizedStoragePool_ReturnBlock
at634E2A:
    ecx = memory<u32>(esp + 0x4F4);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634E59;
    eax = memory<u32>(esp + 0x4F0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1C01);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1C08);  // SizedStoragePool_ReturnBlock
at634E59:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x504;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1C19);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x504;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xF3u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1C35);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1C46);
    eax = memory<u32>(esp + 0x504);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634EC3;
    ecx = memory<u32>(esp + 0x500);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1C6B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1C72);  // SizedStoragePool_ReturnBlock
at634EC3:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x514;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1C83);  // NativeString_Assign
    eax = 0x51EB851Fu;
    { const int64_t product = int64_t(s32(eax)) * s32(ebp); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    ebx = 0xF4u;
    push(c, eax);
    ecx = esp + 0x9AC;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x1CAD);  // NativeString_FromInt
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x520;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xF5u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1CD3);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x1CDA);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x9AC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634F57;
    ecx = memory<u32>(esp + 0x9A8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1CFF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1D06);  // SizedStoragePool_ReturnBlock
at634F57:
    ecx = memory<u32>(esp + 0x514);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634F86;
    eax = memory<u32>(esp + 0x510);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1D2E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1D35);  // SizedStoragePool_ReturnBlock
at634F86:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBC8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xBC8;
    memory<u32>(esp + 0xBCC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xBD4) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1D77);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1D82);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x524;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1DAF);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x524;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0xF6u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1DCB);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1DDC);
    eax = memory<u32>(esp + 0x524);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635059;
    ecx = memory<u32>(esp + 0x520);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1E01);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1E08);  // SizedStoragePool_ReturnBlock
at635059:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x534;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1E19);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBE0;
    push(c, eax);
    memory<u32>(esp + 0xBE4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x538;
    memory<u32>(esp + 0xBEC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0xF7u;
    memory<u32>(esp + 0xBF4) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1E70);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1E77);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x534);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6350F4;
    ecx = memory<u32>(esp + 0x530);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1E9C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1EA3);  // SizedStoragePool_ReturnBlock
at6350F4:
    esi = memory<u32>(esp + 0x24);
    if (memory<u32>(esi + 0x50) <= 0) goto at63566D;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x110);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x1EC7);  // GuiWidget_CloneSubtree
    edi = eax;
    push(c, game::exe::var::text::FE_scoring_missionspec);  // "FE.scoring_missionspec"
    ecx = esp + 0x554;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1EDE);  // NativeString_Assign
    ebx = 0xF8u;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x544;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1EFB);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x558;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x550;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0xF9u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1F28);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x1F2F);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x544);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6351AC;
    ecx = memory<u32>(esp + 0x540);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1F54);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1F5B);  // SizedStoragePool_ReturnBlock
at6351AC:
    ecx = memory<u32>(esp + 0x554);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6351DB;
    eax = memory<u32>(esp + 0x550);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1F83);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1F8A);  // SizedStoragePool_ReturnBlock
at6351DB:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBF8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xBF8;
    memory<u32>(esp + 0xBFC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xC04) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1FCC);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1FD7);
    eax = memory<u32>(esi + 0x4C);
    ebp = memory<u32>(eax);
    ecx = esi + 0x48;
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x3C) = ebp;
    memory<u32>(esp + 0x38) = ecx;
    esp = esp;
at635240:
    eax = memory<u32>(esp + 0x38);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = memory<u32>(ecx + 4);
    if (zero) goto at63524F;
    if (eax == ecx) goto at635254;
at63524F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2003);  // LIBCRT_unmatched_00bf6713
at635254:
    if (ebp == esi) goto at635558;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x114);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x2021);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x564;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2034);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x564;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFAu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2050);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x205B);
    eax = memory<u32>(esp + 0x564);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6352D8;
    ecx = memory<u32>(esp + 0x560);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2080);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2087);  // SizedStoragePool_ReturnBlock
at6352D8:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x574;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2098);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x574;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFBu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x20B4);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x20BF);
    eax = memory<u32>(esp + 0x574);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63533C;
    ecx = memory<u32>(esp + 0x570);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x20E4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x20EB);  // SizedStoragePool_ReturnBlock
at63533C:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x584;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x20FC);  // NativeString_Assign
    edi = memory<u32>(esp + 0x38);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFCu;
    if (!zero) goto at635365;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2114);  // LIBCRT_unmatched_00bf6713
at635365:
    if (ebp != memory<u32>(edi + 4)) goto at63536F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x211E);  // LIBCRT_unmatched_00bf6713
at63536F:
    ecx = memory<u32>(ebp + 0x14);
    edi = ebp + 0xC;
    push(c, ecx);
    ecx = esp + 0x8BC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x2131);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x58C;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xFDu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x214D);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2154);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8BC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xFCu);
    if (zero) goto at6353D2;
    ecx = memory<u32>(esp + 0x8B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x217A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2181);  // SizedStoragePool_ReturnBlock
at6353D2:
    ecx = memory<u32>(esp + 0x584);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6353FE;
    eax = memory<u32>(esp + 0x580);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x21A6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x21AD);  // SizedStoragePool_ReturnBlock
at6353FE:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x594;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x21BE);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x594;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFEu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x21DA);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x21EB);
    eax = memory<u32>(esp + 0x594);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635468;
    ecx = memory<u32>(esp + 0x590);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2210);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2217);  // SizedStoragePool_ReturnBlock
at635468:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x5A4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2228);  // NativeString_Assign
    eax = memory<u32>(esp + 0x38);
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFu;
    if (!zero) goto at635492;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2241);  // LIBCRT_unmatched_00bf6713
at635492:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    ecx = esp + 0x5B0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x225F);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x2266);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x5A4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6354E3;
    ecx = memory<u32>(esp + 0x5A0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x228B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2292);  // SizedStoragePool_ReturnBlock
at6354E3:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC10) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xC10;
    memory<u32>(esp + 0xC14) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xC1C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x22D4);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x22DF);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    ecx = esp + 0x38;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, game::exe::fn::shared::fn_633251 + 0x22F6);  // STL_NativeStringIntTree_IncrementIterator
    ebp = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(esp + 0x14);
    edi = memory<u32>(esp + 0x30);
    goto at635240;
at635558:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    ecx = esp + 0x5B4;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2326);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x5B4;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x100u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2342);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x2353);
    eax = memory<u32>(esp + 0x5B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6355D0;
    ecx = memory<u32>(esp + 0x5B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2378);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x237F);  // SizedStoragePool_ReturnBlock
at6355D0:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x5C4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2390);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAE4;
    push(c, eax);
    memory<u32>(esp + 0xAE8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x5C8;
    memory<u32>(esp + 0xAF0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x101u;
    memory<u32>(esp + 0xAF8) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x23E7);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x23EE);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x5C4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635670;
    ecx = memory<u32>(esp + 0x5C0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2413);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x241A);  // SizedStoragePool_ReturnBlock
    goto at635670;
at63566D:
    ebx |= 0xFFFFFFFFu;
at635670:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x5D4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2430);  // NativeString_Assign
    esi = memory<u32>(esp + 0x28);
    edx = esp + 0xDC8;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x5D8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x102u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2458);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_633251 + 0x245F);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x5D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6356E7;
    ecx = memory<u32>(esp + 0x5D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x248F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2496);  // SizedStoragePool_ReturnBlock
at6356E7:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x5E4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x24A7);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x5E4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x103u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x24C3);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8C0) = x0.u[0];
    ecx = esp + 0x8C0;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8C8) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x24FA);
    eax = memory<u32>(esp + 0x5E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635777;
    ecx = memory<u32>(esp + 0x5E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x251F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2526);  // SizedStoragePool_ReturnBlock
at635777:
    push(c, game::exe::var::text::vline2_FrameBox);  // "vline2_FrameBox"
    ecx = esp + 0x14C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2537);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x14C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x104u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2553);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x255E);
    eax = memory<u32>(esp + 0x14C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6357DB;
    ecx = memory<u32>(esp + 0x148);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2583);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x258A);  // SizedStoragePool_ReturnBlock
at6357DB:
    push(c, game::exe::var::text::vline3_FrameBox);  // "vline3_FrameBox"
    ecx = esp + 0x154;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x259B);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x154;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x105u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x25B7);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x25C2);
    eax = memory<u32>(esp + 0x154);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63583F;
    ecx = memory<u32>(esp + 0x150);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x25E7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x25EE);  // SizedStoragePool_ReturnBlock
at63583F:
    push(c, game::exe::var::text::vline4_FrameBox);  // "vline4_FrameBox"
    ecx = esp + 0x164;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x25FF);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x164;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x106u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x261B);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8D0) = x0.u[0];
    ecx = esp + 0x8D0;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8D8) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x2652);
    eax = memory<u32>(esp + 0x164);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6358CF;
    ecx = memory<u32>(esp + 0x160);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2677);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x267E);  // SizedStoragePool_ReturnBlock
at6358CF:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x174;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x268F);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x174;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x107u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x26AB);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x26BC);
    eax = memory<u32>(esp + 0x174);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635939;
    ecx = memory<u32>(esp + 0x170);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x26E1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x26E8);  // SizedStoragePool_ReturnBlock
at635939:
    push(c, game::exe::var::text::separator_line_FrameBox);  // "separator_line_FrameBox"
    ecx = esp + 0x184;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x26F9);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x184;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x108u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2715);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x2726);
    eax = memory<u32>(esp + 0x184);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6359A3;
    ecx = memory<u32>(esp + 0x180);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x274B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2752);  // SizedStoragePool_ReturnBlock
at6359A3:
    fpu.push(memory<float>(esp + 0x4C));
    edi = memory<u32>(esp + 0x54);
    ecx = memory<u32>(edi + 0x108);
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x2769);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    ecx = memory<u32>(edi + 0x108);
    eax = esp + 0xDE0;
    push(c, eax);
    memory<double>(esp + 0x6C) = fpu.pop();
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_633251 + 0x2787);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x6C), fpu[0]);
    ecx = edi + 0x128;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, game::exe::fn::shared::fn_633251 + 0x27A5);  // GuiScroller_SetScrollRange
    eax = memory<u32>(game::exe::var::theGame);
    memory<u8>(game::exe::var::data::data_E08C8C) = u8(0);
    if (memory<u8>(eax + 0x1EE3) == 0) goto at635FA3;
    ecx = memory<u32>(game::exe::var::networkSession);
    if (memory<u8>(ecx + 0x4D) == 0) goto at635FA3;
    esi = eax + 0x650;
    ecx = esi;
    memory<u8>(game::exe::var::data::data_E08C8C) = u8(1);
    memory<u32>(esp + 0x40) = esi;
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::shared::fn_633251 + 0x27E6);  // SessionFilter_ReadRankSetting
    ebp = u8(eax);
    ebp -= 1;
    if (s32(ebp) >= 0) goto at635A43;
    ebp = 0;
    goto at635A4D;
at635A43:
    if (s32(ebp) <= 19) goto at635A4D;
    ebp = 0x13u;
at635A4D:
    edx = memory<u32>(ebp * 4 + game::exe::var::data::data_E08E00);
    ecx = memory<u32>(edi + 0x204);
    push(c, 1);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::shared::fn_633251 + 0x2811);  // GuiText_SetLocalisedCString
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x208);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x282A);
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::shared::fn_633251 + 0x2831);  // SessionFilter_ReadRankSetting
    if (u8(eax) == 0x14u) goto at635AE5;
    push(c, game::exe::var::text::RANK);  // "RANK"
    ecx = esp + 0x8C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2846);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    memory<u32>(esp + 0x20) |= 0x100u;
    eax = esp + 0x88;
    push(c, eax);
    ecx += 0x10u;
    memory<u32>(esp + 0xE78) = 0x109u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::shared::fn_633251 + 0x286F);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = ebp + 1;
    if (zero) goto at635AD8;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebx < ecx) goto at635ADD;
at635AD8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x288C);  // LIBCRT_unmatched_00bf6713
at635ADD:
    ecx = memory<u32>(esi + 0x48);
    ebx = memory<u32>(ecx + ebx * 4);
    goto at635AE7;
at635AE5:
    ebx = 0;
at635AE7:
    { const u32 result = u32(memory<u32>(esp + 0x20) & 0x100u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635B29;
    ecx = memory<u32>(esp + 0x8C);
    memory<u32>(esp + 0x20) &= 0xFFFFFEFFu;
    if (ecx == 0) goto at635B29;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x28D1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x28D8);  // SizedStoragePool_ReturnBlock
at635B29:
    ecx = memory<u32>(esp + 0x40);
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::shared::fn_633251 + 0x28E1);  // SessionFilter_ReadRankSetting
    if (u8(eax) <= 1) goto at635B92;
    push(c, game::exe::var::text::RANK);  // "RANK"
    ecx = esp + 0x8C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x28F6);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    memory<u32>(esp + 0x20) |= 0x200u;
    edx = esp + 0x88;
    push(c, edx);
    ecx += 0x10u;
    memory<u32>(esp + 0xE78) = 0x10Au;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::shared::fn_633251 + 0x291F);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == 0) goto at635B85;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at635B8A;
at635B85:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2939);  // LIBCRT_unmatched_00bf6713
at635B8A:
    eax = memory<u32>(esi + 0x48);
    ebp = memory<u32>(eax + ebp * 4);
    goto at635B94;
at635B92:
    ebp = 0;
at635B94:
    { const u32 result = u32(memory<u32>(esp + 0x20) & 0x200u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635BCE;
    ecx = memory<u32>(esp + 0x8C);
    if (ecx == 0) goto at635BCE;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2976);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x297D);  // SizedStoragePool_ReturnBlock
at635BCE:
    ecx = memory<u32>(esp + 0x40);
    ecx = memory<u32>(ecx + 0x64);
    enter(c, esp, game::exe::fn::script::BSP_MissionProgress_SumMultiScores, game::exe::fn::shared::fn_633251 + 0x2989);  // MissionProgress_SumMultiScores
    edx = memory<u32>(esp + 0x40);
    esi = eax;
    eax = memory<u32>(edx + 0x30);
    if (eax != 0xFFFFFFFFu) goto at635C2D;
    push(c, esi);
    ecx = esp + 0x8E4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x29A4);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x200);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x10Bu;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x29BD);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635C87;
    ecx = memory<u32>(esp + 0x8E0);
    goto at635C74;
at635C2D:
    ecx = esi;
    ecx -= eax;
    push(c, ecx);
    ecx = esp + 0x8F4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x29ED);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x200);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x10Cu;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2A06);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635C87;
    ecx = memory<u32>(esp + 0x8F0);
at635C74:
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2A2F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2A36);  // SizedStoragePool_ReturnBlock
at635C87:
    if (ebx != 0) goto at635CA1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<u32>(esp + 0x38) = x0.u[0];
    goto at635CED;
at635CA1:
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edx + 0x30);
    if (s32(eax) < s32(ebp)) goto at635CC8;
    eax -= ebp;
    memory<u32>(esp + 0x14) = eax;
    fpu.push(memory<s32>(esp + 0x14));
    eax = ebx;
    eax -= ebp;
    memory<u32>(esp + 0x14) = eax;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    goto at635CD1;
at635CC8:
    x0 = {};
    memory<u32>(esp + 0x58) = x0.u[0];
at635CD1:
    ecx = esi;
    ecx -= ebp;
    memory<u32>(esp + 0x14) = ecx;
    fpu.push(memory<s32>(esp + 0x14));
    edx = ebx;
    edx -= ebp;
    memory<u32>(esp + 0x14) = edx;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x14));
    memory<float>(esp + 0x38) = float(fpu.pop());
at635CED:
    { const u32 result = u32(ebx); zero = result == 0; }
    eax = memory<u32>(esp + 0x40);
    memory<u32>(eax + 0x30) = esi;
    if (zero) goto at635E63;
    push(c, game::exe::var::rdata::rdata_CF2928);  // " / "
    ecx = esp + 0x8C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2ABC);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0x934;
    memory<u32>(esp + 0xE78) = 0x10Du;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x2AD4);  // NativeString_FromInt
    ebp = eax;
    push(c, esi);
    ecx = esp + 0x924;
    memory<u8>(esp + 0xE78) = u8(0xEu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x2AEB);  // NativeString_FromInt
    ecx = esp + 0x88;
    push(c, ecx);
    edx = esp + 0x914;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0x2B0A);  // NativeString_Concat
    push(c, ebp);
    ecx = esp + 0x904;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0x10u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0x2B22);  // NativeString_Concat
    ecx = memory<u32>(edi + 0x1FC);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0xE7C) = u8(0x11u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2B38);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x904);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x10u);
    if (zero) goto at635DB6;
    ecx = memory<u32>(esp + 0x900);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2B5E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2B65);  // SizedStoragePool_ReturnBlock
at635DB6:
    ecx = memory<u32>(esp + 0x914);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xFu);
    if (zero) goto at635DE3;
    eax = memory<u32>(esp + 0x910);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2B8B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2B92);  // SizedStoragePool_ReturnBlock
at635DE3:
    ecx = memory<u32>(esp + 0x924);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xEu);
    if (zero) goto at635E10;
    eax = memory<u32>(esp + 0x920);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2BB8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2BBF);  // SizedStoragePool_ReturnBlock
at635E10:
    ecx = memory<u32>(esp + 0x934);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDu);
    if (zero) goto at635E3D;
    eax = memory<u32>(esp + 0x930);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2BE5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2BEC);  // SizedStoragePool_ReturnBlock
at635E3D:
    ecx = memory<u32>(esp + 0x8C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635EB9;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    goto at635EAD;
at635E63:
    push(c, esi);
    ecx = esp + 0x944;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x2C1F);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x1FC);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x112u;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2C38);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x944);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635EB9;
    ecx = memory<u32>(esp + 0x940);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
at635EAD:
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2C61);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2C68);  // SizedStoragePool_ReturnBlock
at635EB9:
    ecx = memory<u32>(edi + 0x20C);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x2C73);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(edi + 0x214);
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x2C89);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0x100) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF2920));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x14;
    memory<u32>(esp + 0x14) = x0.u[0];
    x0 = {};
    memory<float>(esp + 0xFC) = float(fpu.pop());
    push(c, edx);
    edx = esp + 0x34;
    ecx = esp + 0x3C;
    memory<u8>(edi + 0x218) = u8(0);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Float_ClampByPointer, game::exe::fn::shared::fn_633251 + 0x2CDF);  // Float_ClampByPointer
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xFC));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x14;
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<float>(edi + 0x21C) = float(fpu.pop());
    x0 = {};
    push(c, eax);
    edx = esp + 0x34;
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Float_ClampByPointer, game::exe::fn::shared::fn_633251 + 0x2D15);  // Float_ClampByPointer
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xFC));
    eax = esp + 0xFC;
    push(c, eax);
    memory<float>(esp + 0x100) = float(fpu.pop());
    ecx = memory<u32>(edi + 0x20C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x2D38);
    ecx = memory<u32>(edi + 0x210);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    edx = esp + 0xFC;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x2D4D);
    eax = memory<u32>(game::exe::var::theGame);
at635FA3:
    memory<u8>(game::exe::var::data::data_E08C8D) = u8(0);
    if (memory<u8>(eax + 0x1EE3) != 0) goto at635FBD;
    if (memory<u8>(edi + 0x19) == 0) goto at636C38;
at635FBD:
    ecx = eax + 0x650;
    enter(c, esp, game::exe::fn::files::BSP_Profile_HasPendingAwards, game::exe::fn::shared::fn_633251 + 0x2D77);  // Profile_HasPendingAwards
    esi = edi + 0x248;
    memory<u8>(game::exe::var::data::data_E08C8D) = u8(u8(eax));
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x30) = esi;
    if (!zero) goto at635FE2;
    eax = 0;
    goto at635FEA;
at635FE2:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 4);
at635FEA:
    edx = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    setLow(ecx, (!carry && !zero) ? 1 : 0);
    memory<u8>(game::exe::var::data::data_E08C8D) = u8(memory<u8>(game::exe::var::data::data_E08C8D) | u8(ecx));
    setLow(eax, (s32(memory<u32>(edx + 0x1DC)) > 0) ? 1 : 0);
    memory<u8>(game::exe::var::data::data_E08C8D) = u8(memory<u8>(game::exe::var::data::data_E08C8D) | u8(eax));
    ecx = memory<u32>(edi + 0x18C);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x2DC3);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE0) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE8) = x0.u[0];
    ecx = memory<u32>(esi + 4);
    push(c, esi);
    push(c, ecx);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::menu::fn_61E610, game::exe::fn::shared::fn_633251 + 0x2DFA);
at63604B:
    edx = memory<u32>(esi + 8);
    ebp = memory<u32>(esp + 0x28);
    push(c, esi);
    push(c, edx);
    ecx = esp + 0xA8;
    enter(c, esp, game::exe::fn::menu::fn_61E610, game::exe::fn::shared::fn_633251 + 0x2E0F);
    if (ebp == 0) goto at63606D;
    if (ebp == memory<u32>(esp + 0xA0)) goto at636072;
at63606D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2E21);  // LIBCRT_unmatched_00bf6713
at636072:
    eax = memory<u32>(esp + 0x2C);
    if (eax == memory<u32>(esp + 0xA4)) goto at6363AC;
    ecx = memory<u32>(edi + 0x188);
    push(c, ecx);
    ecx = memory<u32>(edi + 0x18C);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x2E44);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::award_Icon);  // "award_Icon"
    ecx = esp + 0x194;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2E57);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x194;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x113u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2E73);  // GuiWidget_FindChildByName
    ebx = eax;
    eax = memory<u32>(esp + 0x194);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6360F6;
    ecx = memory<u32>(esp + 0x190);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2E9E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2EA5);  // SizedStoragePool_ReturnBlock
at6360F6:
    if (ebp != 0) goto at6360FF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2EAE);  // LIBCRT_unmatched_00bf6713
at6360FF:
    eax = memory<u32>(esp + 0x2C);
    if (eax < memory<u32>(ebp + 8)) goto at63610D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2EBC);  // LIBCRT_unmatched_00bf6713
at63610D:
    edi = memory<u32>(esp + 0x2C);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(game::exe::var::menus::main);
    push(c, ebx);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x70);
    enter(c, esp, game::exe::fn::hud::BSP_IconAtlas_ApplyById, game::exe::fn::shared::fn_633251 + 0x2ED3);  // IconAtlas_ApplyById
    push(c, game::exe::var::text::award_title_Text);  // "award_title_Text"
    ecx = esp + 0x1A4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2EE4);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x1A4;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x114u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2F00);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1A4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636183;
    ecx = memory<u32>(esp + 0x1A0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2F2B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2F32);  // SizedStoragePool_ReturnBlock
at636183:
    ecx = memory<u32>(esp + 0x28);
    if (edi < memory<u32>(ecx + 8)) goto at636191;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2F40);  // LIBCRT_unmatched_00bf6713
at636191:
    edi += 8;
    push(c, edi);
    edx = game::exe::var::text::FE_scoring_unlockedunit;  // "FE.scoring_unlockedunit|.: |"
    ecx = esp + 0x954;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_633251 + 0x2F55);  // NativeString_ConstructPrefixedHeader
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0x115u;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2F6A);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x954);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6361EB;
    ecx = memory<u32>(esp + 0x950);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2F93);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2F9A);  // SizedStoragePool_ReturnBlock
at6361EB:
    push(c, game::exe::var::text::award_detail_Text);  // "award_detail_Text"
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2FAB);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1B4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x116u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2FC7);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x1B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at63624A;
    ecx = memory<u32>(esp + 0x1B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2FF2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2FF9);  // SizedStoragePool_ReturnBlock
at63624A:
    push(c, 1);
    push(c, game::exe::var::text::FE_scoring_unlock_text);  // "FE.scoring_unlock_text"
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::shared::fn_633251 + 0x3007);  // GuiText_SetLocalisedCString
    ecx = ebp;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x300E);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x301C);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, game::exe::fn::shared::fn_633251 + 0x3039);  // GuiWidget_SetLocalY
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x3044);
    eax = esp + 0xE0;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x3053);  // GuiWidget_SetLocalPositionAndBounds
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x305A);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x306B);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x3079);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x3088);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636301;
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x30AB);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at63632C;
at636301:
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x30B7);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x30C5);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x30D4);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
at63632C:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEBDD0));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x30EC);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x960) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x964) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x960;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x3119);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3120);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    eax = memory<u32>(esp + 0x28);
    ecx = memory<u32>(esp + 0x2C);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    if (ecx < memory<u32>(eax + 8)) goto at63639A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3149);  // LIBCRT_unmatched_00bf6713
at63639A:
    memory<u32>(esp + 0x2C) += 0x10u;
    edi = memory<u32>(esp + 0x54);
    esi = memory<u32>(esp + 0x30);
    goto at63604B;
at6363AC:
    esi = memory<u32>(game::exe::var::theGame);
    ecx = esi + 0x650;
    enter(c, esp, game::exe::fn::files::BSP_Profile_HasPendingAwards, game::exe::fn::shared::fn_633251 + 0x316C);  // Profile_HasPendingAwards
    if (u8(eax) == 0) goto at636739;
    edx = memory<u32>(esi + 0x710);
    eax = esi + 0x70C;
    push(c, eax);
    push(c, edx);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::menu::fn_61EBC0, game::exe::fn::shared::fn_633251 + 0x318B);
    ebx = memory<u32>(esp + 0x34);
at6363E0:
    eax = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(esp + 0x30);
    eax += 0x70Cu;
    push(c, eax);
    eax = memory<u32>(eax + 8);
    push(c, eax);
    ecx = esp + 0xA8;
    enter(c, esp, game::exe::fn::menu::fn_61EBC0, game::exe::fn::shared::fn_633251 + 0x31AE);
    if (edi == 0) goto at63640C;
    if (edi == memory<u32>(esp + 0xA0)) goto at636411;
at63640C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x31C0);  // LIBCRT_unmatched_00bf6713
at636411:
    if (ebx == memory<u32>(esp + 0xA4)) goto at636724;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x188);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x18C);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x31E3);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::award_Icon);  // "award_Icon"
    ecx = esp + 0x1C4;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x31F6);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1C4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x117u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x3212);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1C4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x38) = ebp;
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636499;
    ecx = memory<u32>(esp + 0x1C0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3241);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3248);  // SizedStoragePool_ReturnBlock
at636499:
    if (edi != 0) goto at6364A2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3251);  // LIBCRT_unmatched_00bf6713
at6364A2:
    if (ebx < memory<u32>(edi + 8)) goto at6364AC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x325B);  // LIBCRT_unmatched_00bf6713
at6364AC:
    if (memory<u32>(ebx + 0x18) != 0) goto at6364D1;
    if (ebx < memory<u32>(edi + 8)) goto at6364BC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x326B);  // LIBCRT_unmatched_00bf6713
at6364BC:
    ecx = memory<u32>(game::exe::var::menus::main);
    ecx = memory<u32>(ecx + 0x70);
    push(c, ebp);
    eax = ebx + 0x10;
    push(c, eax);
    enter(c, esp, game::exe::fn::hud::BSP_IconAtlas_ApplyByName, game::exe::fn::shared::fn_633251 + 0x327E);  // IconAtlas_ApplyByName
    goto at6364ED;
at6364D1:
    if (ebx < memory<u32>(edi + 8)) goto at6364DB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x328A);  // LIBCRT_unmatched_00bf6713
at6364DB:
    edx = memory<u32>(ebx + 0x18);
    eax = memory<u32>(game::exe::var::menus::main);
    ecx = memory<u32>(eax + 0x70);
    push(c, ebp);
    push(c, edx);
    enter(c, esp, game::exe::fn::hud::BSP_IconAtlas_ApplyById, game::exe::fn::shared::fn_633251 + 0x329C);  // IconAtlas_ApplyById
at6364ED:
    push(c, game::exe::var::text::award_title_Text);  // "award_title_Text"
    ecx = esp + 0x1D4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x32AD);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x1D4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x118u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x32C9);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at63654C;
    ecx = memory<u32>(esp + 0x1D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x32F4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x32FB);  // SizedStoragePool_ReturnBlock
at63654C:
    if (ebx < memory<u32>(edi + 8)) goto at636556;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3305);  // LIBCRT_unmatched_00bf6713
at636556:
    push(c, 1);
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x330F);  // GuiText_SetLocalisedSource
    push(c, game::exe::var::text::award_detail_Text);  // "award_detail_Text"
    ecx = esp + 0x1E4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3320);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1E4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x119u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x333C);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x1E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6365BF;
    ecx = memory<u32>(esp + 0x1E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3367);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x336E);  // SizedStoragePool_ReturnBlock
at6365BF:
    eax = memory<u32>(esp + 0x30);
    if (ebx < memory<u32>(eax + 8)) goto at6365CD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x337C);  // LIBCRT_unmatched_00bf6713
at6365CD:
    push(c, 1);
    ecx = ebx + 8;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x3389);  // GuiText_SetLocalisedSource
    ecx = ebp;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x3390);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x339E);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, game::exe::fn::shared::fn_633251 + 0x33BB);  // GuiWidget_SetLocalY
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x33C6);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x33D5);  // GuiWidget_SetLocalPositionAndBounds
    ecx = memory<u32>(esp + 0x38);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x33DE);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x33EF);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x33FD);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x340C);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636687;
    ecx = memory<u32>(esp + 0x38);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3431);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at6366B2;
at636687:
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x343D);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x344B);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x345A);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
at6366B2:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEBDD0));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3472);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x970) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x974) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x970;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x349F);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x34A6);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    eax = memory<u32>(esp + 0x30);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    if (ebx < memory<u32>(eax + 8)) goto at63671C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x34CB);  // LIBCRT_unmatched_00bf6713
at63671C:
    ebx += 0x1Cu;
    goto at6363E0;
at636724:
    ecx = memory<u32>(game::exe::var::theGame);
    ecx += 0x650u;
    enter(c, esp, game::exe::fn::menu::fn_6277C0, game::exe::fn::shared::fn_633251 + 0x34E4);
    edi = memory<u32>(esp + 0x54);
at636739:
    esi = memory<u32>(esp + 0x24);
    if (s32(memory<u32>(esi + 0x1DC)) <= 0) goto at636BFE;
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3507);  // NativeString_Assign
    eax = memory<u32>(esi + 0x70);
    ebp = memory<u32>(eax);
    esi += 0x6Cu;
    ebx = esi;
    memory<u32>(esp + 0xE74) = 0x11Au;
    memory<u32>(esp + 0x98) = esi;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = ebx;
    esp = esp;
at636780:
    { const u32 result = u32(ebx); zero = result == 0; }
    ecx = memory<u32>(esi + 4);
    memory<u32>(esp + 0x6C) = ecx;
    if (zero) goto at63678F;
    if (ebx == esi) goto at636794;
at63678F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3543);  // LIBCRT_unmatched_00bf6713
at636794:
    if (ebp == memory<u32>(esp + 0x6C)) goto at636BD4;
    if (ebx != 0) goto at6367A7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3556);  // LIBCRT_unmatched_00bf6713
at6367A7:
    if (ebp != memory<u32>(ebx + 4)) goto at6367B1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3560);  // LIBCRT_unmatched_00bf6713
at6367B1:
    esp -= 8;
    ebp += 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::shared::fn_633251 + 0x3572);  // NativeString_CopyConstruct
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x21A0);
    enter(c, esp, game::exe::fn::other::BSP_ScoreTable_IsBadgeEarned, game::exe::fn::shared::fn_633251 + 0x3583);  // ScoreTable_IsBadgeEarned
    if (u8(eax) == 0) goto at636BBE;
    eax = memory<u32>(edi + 0x188);
    ecx = memory<u32>(edi + 0x18C);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x359D);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::award_Icon);  // "award_Icon"
    ecx = esp + 0x1F4;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x35B0);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x1F4;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x35C9);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0x58) = eax;
    eax = memory<u32>(esp + 0x1F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Au);
    if (zero) goto at63684B;
    ecx = memory<u32>(esp + 0x1F0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x35F3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x35FA);  // SizedStoragePool_ReturnBlock
at63684B:
    edx = memory<u32>(esp + 0x34);
    if (edx != memory<u32>(ebx + 4)) goto at636859;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3608);  // LIBCRT_unmatched_00bf6713
at636859:
    ecx = memory<u32>(game::exe::var::mission::awards);
    push(c, ebp);
    ecx += 0x10u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::shared::fn_633251 + 0x3617);  // AwardTable_FindRecord
    push(c, eax);
    ecx = esp + 0xE14;
    enter(c, esp, game::exe::fn::other::BSP_AwardRecord_CopyConstruct, game::exe::fn::shared::fn_633251 + 0x3624);  // AwardRecord_CopyConstruct
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xE78) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x363D);  // NativeString_Assign
    eax = esp + 0x88;
    push(c, eax);
    ecx = esp + 0xE28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::shared::fn_633251 + 0x3651);  // NativeString_NotEqualCaseInsensitive
    setLow(ebx, u8(eax));
    eax = memory<u32>(esp + 0x8C);
    if (eax == 0) goto at6368C9;
    ecx = memory<u32>(esp + 0x88);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3671);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3678);  // SizedStoragePool_ReturnBlock
at6368C9:
    if (u8(ebx) == 0) goto at63696C;
    ecx = esp + 0xE24;
    push(c, ecx);
    edx = esp + 0x984;
    push(c, edx);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0x3699);  // NativeString_Concat
    x0 = {};
    edi = memory<u32>(esp + 0x58);
    ecx = esp + 0xC1C;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0xC24) = x0.u[0];
    memory<u32>(esp + 0xC28) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    ecx = edi;
    memory<u8>(esp + 0xE80) = u8(0x1Du);
    memory<u32>(esp + 0xC30) = x0.u[0];
    memory<u32>(esp + 0xC34) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::shared::fn_633251 + 0x36E6);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x984);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at636964;
    ecx = memory<u32>(esp + 0x980);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x370C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3713);  // SizedStoragePool_ReturnBlock
at636964:
    edx = memory<u32>(edi);
    push(c, 1);
    ecx = edi;
    goto at636974;
at63696C:
    ecx = memory<u32>(esp + 0x58);
    edx = memory<u32>(ecx);
    push(c, 0);
at636974:
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x3728);
    push(c, game::exe::var::text::award_title_Text);  // "award_title_Text"
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3739);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x204;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x3752);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x204);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at6369D2;
    ecx = memory<u32>(esp + 0x200);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x377A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3781);  // SizedStoragePool_ReturnBlock
at6369D2:
    push(c, 1);
    edx = esp + 0xE14;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x3792);  // GuiText_SetLocalisedSource
    push(c, game::exe::var::text::award_detail_Text);  // "award_detail_Text"
    ecx = esp + 0x214;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x37A3);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x214;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x37BC);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x214);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at636A3C;
    ecx = memory<u32>(esp + 0x210);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x37E4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x37EB);  // SizedStoragePool_ReturnBlock
at636A3C:
    push(c, 1);
    ecx = esp + 0xE20;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x37FC);  // GuiText_SetLocalisedSource
    ecx = ebp;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x3803);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x3814);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, game::exe::fn::shared::fn_633251 + 0x3834);  // GuiWidget_SetLocalY
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x383F);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x384E);  // GuiWidget_SetLocalPositionAndBounds
    ebx = memory<u32>(esp + 0x58);
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3859);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA0) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x386A);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x387B);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x3890);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xA8), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636B0C;
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x38B6);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at636B43;
at636B0C:
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x38C2);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x38D3);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x38E8);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xA8), fpu[0]);
at636B43:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEBDD0));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3903);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x990) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x994) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x990;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x3930);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3937);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    ecx = esp + 0xE10;
    memory<u8>(esp + 0xE74) = u8(0x1Au);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, game::exe::fn::shared::fn_633251 + 0x3962);  // AwardRecord_DestroyActualStorage
    edi = memory<u32>(esp + 0x54);
    esi = memory<u32>(esp + 0x98);
at636BBE:
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, game::exe::fn::shared::fn_633251 + 0x3976);  // STL_NativeStringIntTree_IncrementIterator
    ebx = memory<u32>(esp + 0x30);
    ebp = memory<u32>(esp + 0x34);
    goto at636780;
at636BD4:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636BFE;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x39A6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x39AD);  // SizedStoragePool_ReturnBlock
at636BFE:
    fpu.push(memory<float>(esp + 0xE4));
    ecx = memory<u32>(edi + 0x184);
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x39C3);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x6C), fpu[0]);
    ecx = edi + 0x19C;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, game::exe::fn::shared::fn_633251 + 0x39E7);  // GuiScroller_SetScrollRange
at636C38:
    if (memory<u8>(edi + 0x258) == 0) goto at636C6E;
    eax = memory<u32>(edi + 0x23C);
    if (eax == 0) goto at636C6E;
    ecx = memory<u32>(edi + 0x240);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 4)); ecx = result; zero = result == 0; }
    if (zero) goto at636C6E;
    ecx = memory<u32>(edi + 0xD4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x3A16);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_RewardsScreen_FillRankPage, game::exe::fn::shared::fn_633251 + 0x3A1D);  // RewardsScreen_FillRankPage
at636C6E:
    ecx = 0;
    eax = 0;
at636C72:
    if (memory<u8>(eax + game::exe::var::data::data_E08C88) == 0) goto at636C7E;
    ecx += 1;
at636C7E:
    eax += 1;
    if (s32(eax) < 6) goto at636C72;
    setLow(ecx, (s32(ecx) > 1) ? 1 : 0);
    memory<u8>(edi + 0x1D) = u8(u8(ecx));
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x224;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3A4F);  // NativeString_Assign
    edx = esp + 0x220;
    push(c, edx);
    push(c, 0);
    edx = 0;
    ecx = 0;
    memory<u32>(esp + 0xE7C) = 0x120u;
    enter(c, esp, game::exe::fn::app::BSP_FrontEndFrame_Select, game::exe::fn::shared::fn_633251 + 0x3A6D);  // FrontEndFrame_Select
    eax = memory<u32>(esp + 0x224);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at636CED;
    ecx = memory<u32>(esp + 0x220);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3A95);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3A9C);  // SizedStoragePool_ReturnBlock
at636CED:
    push(c, 0);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_RewardsScreen_StepPage, game::exe::fn::shared::fn_633251 + 0x3AA5);  // RewardsScreen_StepPage
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x234;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3AB6);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::helpBar);
    eax = esp + 0x230;
    push(c, eax);
    memory<u32>(esp + 0xE78) = 0x121u;
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::shared::fn_633251 + 0x3AD4);  // MainMenuCommandBar_SetHelpLine
    eax = memory<u32>(esp + 0x234);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at636D51;
    ecx = memory<u32>(esp + 0x230);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3AF9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3B00);  // SizedStoragePool_ReturnBlock
at636D51:
    ecx = 0;
    setLow(ecx, (memory<u8>(edi + 0x18) == u8(ecx)) ? 1 : 0);
    ecx = ecx * 4 - 1;
    memory<u32>(edi + 0x38) = ecx;
    ecx = memory<u32>(esp + 0xE6C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 633251
// to be polished: plain form, because: plain form asked for
void enter_633251(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x7);  // SizedStoragePool_ReturnBlock
    push(c, game::exe::var::text::kills_Text);  // "kills_Text"
    ecx = esp + 0x268;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x18);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x268;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xBBu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x34);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x3F);
    eax = memory<u32>(esp + 0x268);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6332BC;
    ecx = memory<u32>(esp + 0x264);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x64);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x6B);  // SizedStoragePool_ReturnBlock
at6332BC:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x278;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x7C);  // NativeString_Assign
    ecx = esp + 0x7BC;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x27C;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBCu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xA0);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0xA7);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x278);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633324;
    ecx = memory<u32>(esp + 0x274);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xCC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xD3);  // SizedStoragePool_ReturnBlock
at633324:
    push(c, game::exe::var::text::vline2_FrameBox);  // "vline2_FrameBox"
    ecx = esp + 0x288;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xE4);  // NativeString_Assign
    eax = esp + 0x7D0;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x28C;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBDu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x108);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x10F);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x288);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63338C;
    ecx = memory<u32>(esp + 0x284);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x134);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x13B);  // SizedStoragePool_ReturnBlock
at63338C:
    push(c, game::exe::var::text::vline3_FrameBox);  // "vline3_FrameBox"
    ecx = esp + 0x298;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x14C);  // NativeString_Assign
    edx = esp + 0x7E4;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x29C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBEu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x170);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x177);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x298);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6333F4;
    ecx = memory<u32>(esp + 0x294);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x19C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1A3);  // SizedStoragePool_ReturnBlock
at6333F4:
    push(c, game::exe::var::text::vline4_FrameBox);  // "vline4_FrameBox"
    ecx = esp + 0x2A8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1B4);  // NativeString_Assign
    ecx = esp + 0x7F8;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x2AC;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xBFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1D8);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x1DF);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2A8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63345C;
    ecx = memory<u32>(esp + 0x2A4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x204);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x20B);  // SizedStoragePool_ReturnBlock
at63345C:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x2B8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x21C);  // NativeString_Assign
    eax = esp + 0x80C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x2BC;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xC0u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x240);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x247);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2B8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6334C4;
    ecx = memory<u32>(esp + 0x2B4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x26C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x273);  // SizedStoragePool_ReturnBlock
at6334C4:
    push(c, game::exe::var::text::separator_line_FrameBox);  // "separator_line_FrameBox"
    ecx = esp + 0x2C8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x284);  // NativeString_Assign
    edx = esp + 0x740;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x2CC;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xC1u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2A8);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x2AF);  // GuiWidget_SetLocalPositionAndBounds
    eax = memory<u32>(esp + 0x2C8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63352C;
    ecx = memory<u32>(esp + 0x2C4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2D4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2DB);  // SizedStoragePool_ReturnBlock
at63352C:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x2E6);
    fpu.push(memory<float>(esp + 0xB8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x138));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x4C) = float(fpu.pop());
    eax = memory<u32>(ebp + 0xD4);
    if (eax == 0) goto at633CFB;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x110);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x320);  // GuiWidget_CloneSubtree
    esi = eax;
    push(c, game::exe::var::text::FE_scoring_remaining);  // "FE.scoring_remaining"
    ecx = esp + 0x2E8;
    memory<u32>(esp + 0x3C) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x337);  // NativeString_Assign
    ebx = 0xC2u;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x2D8;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x354);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x2EC;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x2E4;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xC3u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x381);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x388);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x2D8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633605;
    ecx = memory<u32>(esp + 0x2D4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3AD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3B4);  // SizedStoragePool_ReturnBlock
at633605:
    ecx = memory<u32>(esp + 0x2E8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633635;
    eax = memory<u32>(esp + 0x2E4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3DD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3E4);  // SizedStoragePool_ReturnBlock
at633635:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    esi = memory<u32>(esp + 0x38);
    memory<u32>(esp + 0xB08) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xB08;
    memory<u32>(esp + 0xB0C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xB14) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x42A);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x435);
    ebx = memory<u32>(esp + 0x24);
    eax = memory<u32>(ebx + 0xD0);
    ebp = memory<u32>(eax);
    ebx += 0xCCu;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = ebx;
at6336A0:
    eax = memory<u32>(esp + 0x24);
    edi = memory<u32>(eax + 0xD0);
    eax += 0xCCu;
    if (ebx == 0) goto at6336B7;
    if (ebx == eax) goto at6336BC;
at6336B7:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x46B);  // LIBCRT_unmatched_00bf6713
at6336BC:
    if (ebp == edi) goto at633BE5;
    if (ebx != 0) goto at6336CD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x47C);  // LIBCRT_unmatched_00bf6713
at6336CD:
    if (ebp != memory<u32>(ebx + 4)) goto at6336D7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x486);  // LIBCRT_unmatched_00bf6713
at6336D7:
    if (memory<u32>(ebp + 0xC) != 0) goto at633BCB;
    if (ebp != memory<u32>(ebx + 4)) goto at6336EB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x49A);  // LIBCRT_unmatched_00bf6713
at6336EB:
    eax = memory<u32>(ebp + 0x14);
    esi = memory<u32>(eax);
    edi = ebp + 0x10;
    memory<u32>(esp + 0x18) = esi;
    memory<u32>(esp + 0x14) = edi;
    goto at633700;
at633700:
    if (ebp != memory<u32>(ebx + 4)) goto at63370A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4B9);  // LIBCRT_unmatched_00bf6713
at63370A:
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(ebp + 0x14);
    eax = ebp + 0x10;
    if (zero) goto at633718;
    if (edi == eax) goto at63371D;
at633718:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4CC);  // LIBCRT_unmatched_00bf6713
at63371D:
    if (esi == ebx) goto at633BCB;
    if (edi != 0) goto at63372E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4DD);  // LIBCRT_unmatched_00bf6713
at63372E:
    if (esi != memory<u32>(edi + 4)) goto at633742;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4E7);  // LIBCRT_unmatched_00bf6713
    if (esi != memory<u32>(edi + 4)) goto at633742;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x4F1);  // LIBCRT_unmatched_00bf6713
at633742:
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(ecx + 8);
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::weapons::BSP_ScoreTable_RemainingUnitPoints, game::exe::fn::shared::fn_633251 + 0x50E);  // ScoreTable_RemainingUnitPoints
    edi = eax;
    eax = memory<u32>(esp + 0x54);
    edi *= memory<u32>(esi + 0x10);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x52A);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x2F8;
    ebp = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x53D);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x2F8;
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC4u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x559);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x564);
    eax = memory<u32>(esp + 0x2F8);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6337E4;
    ecx = memory<u32>(esp + 0x2F4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x58C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x593);  // SizedStoragePool_ReturnBlock
at6337E4:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x308;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x5A4);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x308;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC5u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x5C0);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x5CB);
    eax = memory<u32>(esp + 0x308);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633848;
    ecx = memory<u32>(esp + 0x304);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x5F0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x5F7);  // SizedStoragePool_ReturnBlock
at633848:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x318;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x608);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x93C;
    memory<u32>(esp + 0xE78) = 0xC6u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x620);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x320;
    push(c, ecx);
    ecx = ebp;
    memory<u8>(esp + 0xE84) = u8(0xC7u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x63C);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x643);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x93C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xC6u);
    if (zero) goto at6338C1;
    ecx = memory<u32>(esp + 0x938);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x669);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x670);  // SizedStoragePool_ReturnBlock
at6338C1:
    ecx = memory<u32>(esp + 0x318);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6338ED;
    eax = memory<u32>(esp + 0x314);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x695);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x69C);  // SizedStoragePool_ReturnBlock
at6338ED:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x328;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x6AD);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x328;
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xC8u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x6C9);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x6DA);
    eax = memory<u32>(esp + 0x328);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633957;
    ecx = memory<u32>(esp + 0x324);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x6FF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x706);  // SizedStoragePool_ReturnBlock
at633957:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x338;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x717);  // NativeString_Assign
    push(c, game::exe::var::rdata::rdata_CE584C);
    ecx = esp + 0xA7C;
    memory<u32>(esp + 0xE78) = 0xC9u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x733);  // NativeString_Assign
    ebx = eax;
    push(c, game::exe::var::rdata::rdata_CF52FC);  // "|. (x"
    ecx = esp + 0x95C;
    memory<u8>(esp + 0xE78) = u8(0xCAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x74E);  // NativeString_Assign
    edi = eax;
    eax = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCBu);
    if (!zero) goto at6339B7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x766);  // LIBCRT_unmatched_00bf6713
at6339B7:
    eax = memory<u32>(esi + 0xC);
    eax = memory<u32>(eax * 4 + game::exe::var::data::data_E0B5E0);
    push(c, edi);
    edx = eax;
    ecx = esp + 0x9FC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_633251 + 0x77F);  // NativeString_ConstructPrefixedHeader
    edi = eax;
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = memory<u32>(ecx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCCu);
    if (!zero) goto at6339E8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x797);  // LIBCRT_unmatched_00bf6713
at6339E8:
    edx = memory<u32>(esi + 0x10);
    push(c, edx);
    eax = esp + 0x94C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::shared::fn_633251 + 0x7AA);  // NativeString_ConcatInt
    push(c, ebx);
    ecx = esp + 0xA4C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xCDu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0x7C2);  // NativeString_Concat
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    edx = esp + 0x344;
    push(c, edx);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0xCEu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x7E8);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x7EF);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA4C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCDu);
    if (zero) goto at633A6D;
    ecx = memory<u32>(esp + 0xA48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x815);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x81C);  // SizedStoragePool_ReturnBlock
at633A6D:
    ecx = memory<u32>(esp + 0x94C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCCu);
    if (zero) goto at633A9A;
    eax = memory<u32>(esp + 0x948);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x842);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x849);  // SizedStoragePool_ReturnBlock
at633A9A:
    ecx = memory<u32>(esp + 0x9FC);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCBu);
    if (zero) goto at633AC7;
    eax = memory<u32>(esp + 0x9F8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x86F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x876);  // SizedStoragePool_ReturnBlock
at633AC7:
    ecx = memory<u32>(esp + 0x95C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xCAu);
    if (zero) goto at633AF4;
    eax = memory<u32>(esp + 0x958);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x89C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x8A3);  // SizedStoragePool_ReturnBlock
at633AF4:
    ecx = memory<u32>(esp + 0xA7C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xC9u);
    if (zero) goto at633B21;
    eax = memory<u32>(esp + 0xA78);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x8C9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x8D0);  // SizedStoragePool_ReturnBlock
at633B21:
    ecx = memory<u32>(esp + 0x338);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633B51;
    eax = memory<u32>(esp + 0x334);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x8F9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x900);  // SizedStoragePool_ReturnBlock
at633B51:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB20) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB20;
    memory<u32>(esp + 0xB24) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xB2C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x942);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x94E);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    ecx = esp + 0x14;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::fn_57F4A0, game::exe::fn::shared::fn_633251 + 0x965);
    esi = memory<u32>(esp + 0x18);
    ebp = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x14);
    ebx = memory<u32>(esp + 0x30);
    goto at633700;
at633BCB:
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::fn_57F430, game::exe::fn::shared::fn_633251 + 0x983);
    ebp = memory<u32>(esp + 0x34);
    ebx = memory<u32>(esp + 0x30);
    esi = memory<u32>(esp + 0x38);
    goto at6336A0;
at633BE5:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    ecx = esp + 0x348;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x9B3);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x348;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xCFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x9CF);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x9E0);
    eax = memory<u32>(esp + 0x348);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633C60;
    ecx = memory<u32>(esp + 0x344);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xA08);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xA0F);  // SizedStoragePool_ReturnBlock
at633C60:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x358;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xA20);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB38;
    push(c, eax);
    memory<u32>(esp + 0xB3C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x35C;
    memory<u32>(esp + 0xB44) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xD0u;
    memory<u32>(esp + 0xB4C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xA77);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0xA7E);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x358);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at633CFB;
    ecx = memory<u32>(esp + 0x354);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xAA3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xAAA);  // SizedStoragePool_ReturnBlock
at633CFB:
    edi = memory<u32>(esp + 0x24);
    if (memory<u32>(edi + 0xE0) == 0) goto at63457B;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x110);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0xAD1);  // GuiWidget_CloneSubtree
    esi = eax;
    push(c, game::exe::var::text::FE_scoring_suicide);  // "FE.scoring_suicide"
    ecx = esp + 0x378;
    memory<u32>(esp + 0x18) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xAE8);  // NativeString_Assign
    ebx = 0xD1u;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x368;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xB05);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x37C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x374;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xD2u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xB32);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0xB39);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x368);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at633DB6;
    ecx = memory<u32>(esp + 0x364);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xB5E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xB65);  // SizedStoragePool_ReturnBlock
at633DB6:
    ecx = memory<u32>(esp + 0x378);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at633DE6;
    eax = memory<u32>(esp + 0x374);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xB8E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xB95);  // SizedStoragePool_ReturnBlock
at633DE6:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB50) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xB50;
    memory<u32>(esp + 0xB54) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xB5C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0xBD7);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0xBE2);
    eax = memory<u32>(edi + 0xDC);
    ebp = memory<u32>(eax);
    edi += 0xD8u;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = edi;
    esp = esp;
at633E50:
    eax = memory<u32>(esp + 0x24);
    ebx = memory<u32>(eax + 0xDC);
    eax += 0xD8u;
    if (edi == 0) goto at633E67;
    if (edi == eax) goto at633E6C;
at633E67:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xC1B);  // LIBCRT_unmatched_00bf6713
at633E6C:
    if (ebp == ebx) goto at634465;
    if (edi != 0) goto at633E7D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xC2C);  // LIBCRT_unmatched_00bf6713
at633E7D:
    if (ebp != memory<u32>(edi + 4)) goto at633E91;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xC36);  // LIBCRT_unmatched_00bf6713
    if (ebp != memory<u32>(edi + 4)) goto at633E91;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xC40);  // LIBCRT_unmatched_00bf6713
at633E91:
    eax = memory<u32>(esp + 0x24);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(ebp + 0xC);
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21A0);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::mission::suicidePoints, game::exe::fn::shared::fn_633251 + 0xC62);  // ScoreTable_SuicidePoints
    edi = eax;
    eax = memory<u32>(esp + 0x54);
    edi *= memory<u32>(ebp + 0x10);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x114);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0xC7E);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x388;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xC91);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x388;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD3u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xCAD);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0xCB8);
    eax = memory<u32>(esp + 0x388);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633F38;
    ecx = memory<u32>(esp + 0x384);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xCE0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xCE7);  // SizedStoragePool_ReturnBlock
at633F38:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x398;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xCF8);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x398;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD4u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xD14);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0xD1F);
    eax = memory<u32>(esp + 0x398);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at633F9C;
    ecx = memory<u32>(esp + 0x394);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xD44);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xD4B);  // SizedStoragePool_ReturnBlock
at633F9C:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x3A8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xD5C);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x96C;
    memory<u32>(esp + 0xE78) = 0xD5u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0xD74);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x3B0;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xD6u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xD90);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0xD97);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x96C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xD5u);
    if (zero) goto at634015;
    ecx = memory<u32>(esp + 0x968);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xDBD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xDC4);  // SizedStoragePool_ReturnBlock
at634015:
    ecx = memory<u32>(esp + 0x3A8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634041;
    eax = memory<u32>(esp + 0x3A4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xDE9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xDF0);  // SizedStoragePool_ReturnBlock
at634041:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD0C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xD10) = x0.u[0];
    memory<u32>(esp + 0xD14) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x3B8;
    memory<u32>(esp + 0xD1C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xE3D);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x3B8;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD7u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xE59);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xD0C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0xE6A);
    eax = memory<u32>(esp + 0x3B8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6340E7;
    ecx = memory<u32>(esp + 0x3B4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xE8F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xE96);  // SizedStoragePool_ReturnBlock
at6340E7:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x3C8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xEA7);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3C8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xD8u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xEC3);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0xED4);
    eax = memory<u32>(esp + 0x3C8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634151;
    ecx = memory<u32>(esp + 0x3C4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0xEF9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0xF00);  // SizedStoragePool_ReturnBlock
at634151:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x3D8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xF11);  // NativeString_Assign
    push(c, game::exe::var::rdata::rdata_CE584C);
    ecx = esp + 0xA1C;
    memory<u32>(esp + 0xE78) = 0xD9u;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xF2D);  // NativeString_Assign
    ebx = eax;
    push(c, game::exe::var::rdata::rdata_CF52FC);  // "|. (x"
    ecx = esp + 0x98C;
    memory<u8>(esp + 0xE78) = u8(0xDAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0xF48);  // NativeString_Assign
    edi = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDBu);
    if (!zero) goto at6341B1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xF60);  // LIBCRT_unmatched_00bf6713
at6341B1:
    eax = memory<u32>(ebp + 0xC);
    eax = memory<u32>(eax * 4 + game::exe::var::data::data_E0B5E0);
    push(c, edi);
    edx = eax;
    ecx = esp + 0xA5C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_633251 + 0xF79);  // NativeString_ConstructPrefixedHeader
    edi = eax;
    ecx = memory<u32>(esp + 0x30);
    { const u32 left = ebp, right = memory<u32>(ecx + 4), result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDCu);
    if (!zero) goto at6341E2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0xF91);  // LIBCRT_unmatched_00bf6713
at6341E2:
    edx = memory<u32>(ebp + 0x10);
    push(c, edx);
    eax = esp + 0x97C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::shared::fn_633251 + 0xFA4);  // NativeString_ConcatInt
    push(c, ebx);
    ecx = esp + 0xA0C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xDDu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0xFBC);  // NativeString_Concat
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    edx = esp + 0x3E4;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xDEu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0xFE2);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0xFE9);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0xA0C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDDu);
    if (zero) goto at634267;
    ecx = memory<u32>(esp + 0xA08);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x100F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1016);  // SizedStoragePool_ReturnBlock
at634267:
    ecx = memory<u32>(esp + 0x97C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDCu);
    if (zero) goto at634294;
    eax = memory<u32>(esp + 0x978);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x103C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1043);  // SizedStoragePool_ReturnBlock
at634294:
    ecx = memory<u32>(esp + 0xA5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDBu);
    if (zero) goto at6342C1;
    eax = memory<u32>(esp + 0xA58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1069);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1070);  // SizedStoragePool_ReturnBlock
at6342C1:
    ecx = memory<u32>(esp + 0x98C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDAu);
    if (zero) goto at6342EE;
    eax = memory<u32>(esp + 0x988);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1096);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x109D);  // SizedStoragePool_ReturnBlock
at6342EE:
    ecx = memory<u32>(esp + 0xA1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xD9u);
    if (zero) goto at63431B;
    eax = memory<u32>(esp + 0xA18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x10C3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x10CA);  // SizedStoragePool_ReturnBlock
at63431B:
    ecx = memory<u32>(esp + 0x3D8);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63434A;
    eax = memory<u32>(esp + 0x3D4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x10F2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x10F9);  // SizedStoragePool_ReturnBlock
at63434A:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3E18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC3C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A2F0); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC40) = x0.u[0];
    memory<u32>(esp + 0xC44) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x3E8;
    memory<u32>(esp + 0xC4C) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1146);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x3E8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xDFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1162);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x50);
    ecx = esp + 0xC3C;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1173);
    eax = memory<u32>(esp + 0x3E8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6343F0;
    ecx = memory<u32>(esp + 0x3E4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1198);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x119F);  // SizedStoragePool_ReturnBlock
at6343F0:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xB68) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB68;
    memory<u32>(esp + 0xB6C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xB74) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x11E1);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x11EC);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    ecx = esp + 0x30;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::fn_57F4A0, game::exe::fn::shared::fn_633251 + 0x1203);
    ebp = memory<u32>(esp + 0x34);
    edi = memory<u32>(esp + 0x30);
    esi = memory<u32>(esp + 0x14);
    goto at633E50;
at634465:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    ecx = esp + 0x3F8;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1233);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x3F8;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE0u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x124F);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1260);
    eax = memory<u32>(esp + 0x3F8);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at6344E0;
    ecx = memory<u32>(esp + 0x3F4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1288);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x128F);  // SizedStoragePool_ReturnBlock
at6344E0:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x408;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x12A0);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xACC;
    push(c, eax);
    memory<u32>(esp + 0xAD0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x40C;
    memory<u32>(esp + 0xAD8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0xE1u;
    memory<u32>(esp + 0xAE0) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x12F7);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x12FE);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x408);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63457B;
    ecx = memory<u32>(esp + 0x404);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1323);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x132A);  // SizedStoragePool_ReturnBlock
at63457B:
    edi = memory<u32>(esp + 0x24);
    { const u32 bits = memory<u32>(edi + 0x14); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at634B98;
    esi = memory<u32>(esp + 0x54);
    edx = memory<u32>(esi + 0x118);
    ecx = memory<u32>(esi + 0x110);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x1356);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::FE_scoring_mapusage);  // "FE.scoring_mapusage"
    ecx = esp + 0x428;
    ebp = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1369);  // NativeString_Assign
    ebx = 0xE2u;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x418;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1386);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x42C;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x424;
    push(c, ecx);
    ecx = ebp;
    memory<u8>(esp + 0xE88) = u8(0xE3u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x13B3);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x13BA);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x418);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634637;
    ecx = memory<u32>(esp + 0x414);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x13DF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x13E6);  // SizedStoragePool_ReturnBlock
at634637:
    ecx = memory<u32>(esp + 0x428);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634666;
    eax = memory<u32>(esp + 0x424);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x140E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1415);  // SizedStoragePool_ReturnBlock
at634666:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAB4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xAB4;
    memory<u32>(esp + 0xAB8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = ebp;
    memory<u32>(esp + 0xAC0) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1457);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1463);
    fpu.push(memory<float>(edi + 0x14));
    eax = memory<u32>(game::exe::var::theGame);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x21A0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_ScoreTable_MapUsagePoints, game::exe::fn::shared::fn_633251 + 0x147A);  // ScoreTable_MapUsagePoints
    ecx = memory<u32>(esi + 0x118);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x114);
    edi = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x148E);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x438;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x14A1);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x438;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE4u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x14BD);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x14C8);
    eax = memory<u32>(esp + 0x438);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634745;
    ecx = memory<u32>(esp + 0x434);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x14ED);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x14F4);  // SizedStoragePool_ReturnBlock
at634745:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x448;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1505);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x448;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE5u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1521);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x152C);
    eax = memory<u32>(esp + 0x448);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6347A9;
    ecx = memory<u32>(esp + 0x444);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1551);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1558);  // SizedStoragePool_ReturnBlock
at6347A9:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x458;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1569);  // NativeString_Assign
    ebx = 0xE6u;
    push(c, edi);
    ecx = esp + 0x99C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x1582);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x460;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xE7u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x159E);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x15A5);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x99C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634822;
    ecx = memory<u32>(esp + 0x998);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x15CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x15D1);  // SizedStoragePool_ReturnBlock
at634822:
    ecx = memory<u32>(esp + 0x458);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634851;
    eax = memory<u32>(esp + 0x454);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x15F9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1600);  // SizedStoragePool_ReturnBlock
at634851:
    edx = memory<u32>(esp + 0x24);
    ecx = truncated(memory<float>(edx + 0x14));
    if (s32(ecx) < 3600) goto at6348A6;
    eax = 0x91A2B3C5u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 11);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
    eax = edi;
    eax = eax * 0xE10u;
    ecx -= eax;
    eax = ecx;
    edx = u32(s32(eax) >> 31);
    ecx = 0x3Cu;
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(ecx); eax = u32(number / by); edx = u32(number % by); }
    push(c, edx);
    push(c, eax);
    push(c, edi);
    edx = esp + 0xD28;
    push(c, game::exe::var::text::d_02d_02d);  // "%d:%02d:%02d"
    push(c, edx);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::shared::fn_633251 + 0x164D);  // _sprintf
    esp += 0x14u;
    edi |= 0xFFFFFFFFu;
    goto at634903;
at6348A6:
    if (s32(ecx) < 60) goto at6348E4;
    eax = 0x88888889u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx += ecx;
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = eax;
    edx = edx << 4;
    edx -= eax;
    edx += edx;
    edx += edx;
    ecx -= edx;
    push(c, ecx);
    push(c, eax);
    eax = esp + 0xD24;
    push(c, game::exe::var::text::d_02d);  // "%d:%02d"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::shared::fn_633251 + 0x168E);  // _sprintf
    esp += 0x10u;
    goto at634903;
at6348E4:
    if (s32(ecx) > 0) goto at6348ED;
    ecx = 1;
at6348ED:
    push(c, ecx);
    ecx = esp + 0xD20;
    push(c, game::exe::var::rdata::rdata_CE3A34);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::shared::fn_633251 + 0x16AF);  // _sprintf
    esp += 0xCu;
at634903:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x468;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x16C3);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x468;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xE8u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x16DF);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x16F0);
    eax = memory<u32>(esp + 0x468);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at63496D;
    ecx = memory<u32>(esp + 0x464);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1715);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x171C);  // SizedStoragePool_ReturnBlock
at63496D:
    eax = esp + 0xD1C;
    push(c, eax);
    ecx = esp + 0x488;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1730);  // NativeString_Assign
    ebx = 0xE9u;
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x478;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x174D);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x48C;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x484;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xEAu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x177A);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x1781);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x478);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6349FE;
    ecx = memory<u32>(esp + 0x474);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x17A6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x17AD);  // SizedStoragePool_ReturnBlock
at6349FE:
    ecx = memory<u32>(esp + 0x488);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634A2A;
    eax = memory<u32>(esp + 0x484);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x17D2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x17D9);  // SizedStoragePool_ReturnBlock
at634A2A:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xAC0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAC0;
    memory<u32>(esp + 0xAC4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xACC) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x181B);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x1826);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x498;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1853);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x498;
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0xEBu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x186F);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1880);
    eax = memory<u32>(esp + 0x498);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634AFD;
    ecx = memory<u32>(esp + 0x494);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x18A5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x18AC);  // SizedStoragePool_ReturnBlock
at634AFD:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x4A8;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x18BD);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xB98;
    push(c, eax);
    memory<u32>(esp + 0xB9C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x4AC;
    memory<u32>(esp + 0xBA4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = ebp;
    memory<u32>(esp + 0xE80) = 0xECu;
    memory<u32>(esp + 0xBAC) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1914);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x191B);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x4A8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = edi;
    if (zero) goto at634B98;
    ecx = memory<u32>(esp + 0x4A4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1940);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1947);  // SizedStoragePool_ReturnBlock
at634B98:
    edx = memory<u32>(esp + 0x24);
    if (s32(memory<u32>(edx + 0x1DC)) <= 0) goto at6350F4;
    esi = memory<u32>(esp + 0x54);
    eax = memory<u32>(esi + 0x118);
    ecx = memory<u32>(esi + 0x110);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x196E);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::FE_scoring_badge);  // "FE.scoring_badge"
    ecx = esp + 0x4C4;
    edi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1981);  // NativeString_Assign
    ebx = 0xEDu;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x144;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x199E);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x4C8;
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x150;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0xEEu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x19CB);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x19D2);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x144);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634C4F;
    ecx = memory<u32>(esp + 0x140);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x19F7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x19FE);  // SizedStoragePool_ReturnBlock
at634C4F:
    ecx = memory<u32>(esp + 0x4C4);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634C7E;
    eax = memory<u32>(esp + 0x4C0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1A26);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1A2D);  // SizedStoragePool_ReturnBlock
at634C7E:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBB0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBB0;
    memory<u32>(esp + 0xBB4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xBBC) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1A6F);  // GuiWidget_SetResolvedPosition
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x1A7A);
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(esi + 0x118);
    ebp = memory<u32>(ecx + 0x1DC);
    ecx = memory<u32>(esi + 0x114);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x1A96);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x4D4;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1AA9);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x4D4;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xEFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1AC5);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x1AD0);
    eax = memory<u32>(esp + 0x4D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634D4D;
    ecx = memory<u32>(esp + 0x4D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1AF5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1AFC);  // SizedStoragePool_ReturnBlock
at634D4D:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x4E4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1B0D);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x4E4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xF0u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1B29);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x1B34);
    eax = memory<u32>(esp + 0x4E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634DB1;
    ecx = memory<u32>(esp + 0x4E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1B59);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1B60);  // SizedStoragePool_ReturnBlock
at634DB1:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x4F4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1B71);  // NativeString_Assign
    ebx = 0xF1u;
    push(c, ebp);
    ecx = esp + 0xA9C;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x1B8A);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x4FC;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xF2u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1BA6);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x1BAD);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0xA9C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634E2A;
    ecx = memory<u32>(esp + 0xA98);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1BD2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1BD9);  // SizedStoragePool_ReturnBlock
at634E2A:
    ecx = memory<u32>(esp + 0x4F4);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634E59;
    eax = memory<u32>(esp + 0x4F0);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1C01);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1C08);  // SizedStoragePool_ReturnBlock
at634E59:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x504;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1C19);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x504;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xF3u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1C35);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1C46);
    eax = memory<u32>(esp + 0x504);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634EC3;
    ecx = memory<u32>(esp + 0x500);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1C6B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1C72);  // SizedStoragePool_ReturnBlock
at634EC3:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x514;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1C83);  // NativeString_Assign
    eax = 0x51EB851Fu;
    { const int64_t product = int64_t(s32(eax)) * s32(ebp); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    ebx = 0xF4u;
    push(c, eax);
    ecx = esp + 0x9AC;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x1CAD);  // NativeString_FromInt
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x520;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE88) = u8(0xF5u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1CD3);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x1CDA);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x9AC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at634F57;
    ecx = memory<u32>(esp + 0x9A8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1CFF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1D06);  // SizedStoragePool_ReturnBlock
at634F57:
    ecx = memory<u32>(esp + 0x514);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at634F86;
    eax = memory<u32>(esp + 0x510);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1D2E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1D35);  // SizedStoragePool_ReturnBlock
at634F86:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBC8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xBC8;
    memory<u32>(esp + 0xBCC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xBD4) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1D77);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1D82);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x524;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1DAF);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x524;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0xF6u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1DCB);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1DDC);
    eax = memory<u32>(esp + 0x524);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635059;
    ecx = memory<u32>(esp + 0x520);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1E01);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1E08);  // SizedStoragePool_ReturnBlock
at635059:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x534;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1E19);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xBE0;
    push(c, eax);
    memory<u32>(esp + 0xBE4) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x538;
    memory<u32>(esp + 0xBEC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0xF7u;
    memory<u32>(esp + 0xBF4) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1E70);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1E77);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x534);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6350F4;
    ecx = memory<u32>(esp + 0x530);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1E9C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1EA3);  // SizedStoragePool_ReturnBlock
at6350F4:
    esi = memory<u32>(esp + 0x24);
    if (memory<u32>(esi + 0x50) <= 0) goto at63566D;
    eax = memory<u32>(esp + 0x54);
    edx = memory<u32>(eax + 0x118);
    ecx = memory<u32>(eax + 0x110);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x1EC7);  // GuiWidget_CloneSubtree
    edi = eax;
    push(c, game::exe::var::text::FE_scoring_missionspec);  // "FE.scoring_missionspec"
    ecx = esp + 0x554;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1EDE);  // NativeString_Assign
    ebx = 0xF8u;
    push(c, game::exe::var::text::done_by_value_Text);  // "done_by_value_Text"
    ecx = esp + 0x544;
    memory<u32>(esp + 0xE78) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x1EFB);  // NativeString_Assign
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    eax = esp + 0x558;
    push(c, eax);
    push(c, 1);
    ecx = esp + 0x550;
    push(c, ecx);
    ecx = edi;
    memory<u8>(esp + 0xE88) = u8(0xF9u);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x1F28);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x1F2F);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x544);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(u8(ebx));
    if (zero) goto at6351AC;
    ecx = memory<u32>(esp + 0x540);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1F54);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1F5B);  // SizedStoragePool_ReturnBlock
at6351AC:
    ecx = memory<u32>(esp + 0x554);
    ebx |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6351DB;
    eax = memory<u32>(esp + 0x550);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x1F83);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x1F8A);  // SizedStoragePool_ReturnBlock
at6351DB:
    { const u32 bits = memory<u32>(esp + 0xB4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xBF8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xBF8;
    memory<u32>(esp + 0xBFC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xBC); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0xC04) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x1FCC);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x1FD7);
    eax = memory<u32>(esi + 0x4C);
    ebp = memory<u32>(eax);
    ecx = esi + 0x48;
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x3C) = ebp;
    memory<u32>(esp + 0x38) = ecx;
    esp = esp;
at635240:
    eax = memory<u32>(esp + 0x38);
    { const u32 result = u32(eax); zero = result == 0; }
    esi = memory<u32>(ecx + 4);
    if (zero) goto at63524F;
    if (eax == ecx) goto at635254;
at63524F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2003);  // LIBCRT_unmatched_00bf6713
at635254:
    if (ebp == esi) goto at635558;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x118);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x114);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x2021);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::damage_value_Text);  // "damage_value_Text"
    ecx = esp + 0x564;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2034);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x564;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFAu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2050);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x205B);
    eax = memory<u32>(esp + 0x564);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6352D8;
    ecx = memory<u32>(esp + 0x560);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2080);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2087);  // SizedStoragePool_ReturnBlock
at6352D8:
    push(c, game::exe::var::text::kills_value_Text);  // "kills_value_Text"
    ecx = esp + 0x574;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2098);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x574;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFBu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x20B4);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x20BF);
    eax = memory<u32>(esp + 0x574);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63533C;
    ecx = memory<u32>(esp + 0x570);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x20E4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x20EB);  // SizedStoragePool_ReturnBlock
at63533C:
    push(c, game::exe::var::text::total_value_Text);  // "total_value_Text"
    ecx = esp + 0x584;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x20FC);  // NativeString_Assign
    edi = memory<u32>(esp + 0x38);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFCu;
    if (!zero) goto at635365;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2114);  // LIBCRT_unmatched_00bf6713
at635365:
    if (ebp != memory<u32>(edi + 4)) goto at63536F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x211E);  // LIBCRT_unmatched_00bf6713
at63536F:
    ecx = memory<u32>(ebp + 0x14);
    edi = ebp + 0xC;
    push(c, ecx);
    ecx = esp + 0x8BC;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x2131);  // NativeString_FromInt
    push(c, 0);
    push(c, eax);
    push(c, 1);
    edx = esp + 0x58C;
    push(c, edx);
    ecx = esi;
    memory<u8>(esp + 0xE84) = u8(0xFDu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x214D);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2154);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8BC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xFCu);
    if (zero) goto at6353D2;
    ecx = memory<u32>(esp + 0x8B8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x217A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2181);  // SizedStoragePool_ReturnBlock
at6353D2:
    ecx = memory<u32>(esp + 0x584);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6353FE;
    eax = memory<u32>(esp + 0x580);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x21A6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x21AD);  // SizedStoragePool_ReturnBlock
at6353FE:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x594;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x21BE);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x594;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0xFEu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x21DA);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xF4;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x21EB);
    eax = memory<u32>(esp + 0x594);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635468;
    ecx = memory<u32>(esp + 0x590);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2210);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2217);  // SizedStoragePool_ReturnBlock
at635468:
    push(c, game::exe::var::text::done_to_value_Text);  // "done_to_value_Text"
    ecx = esp + 0x5A4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2228);  // NativeString_Assign
    eax = memory<u32>(esp + 0x38);
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFu;
    if (!zero) goto at635492;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2241);  // LIBCRT_unmatched_00bf6713
at635492:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 1);
    ecx = esp + 0x5B0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x225F);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::shared::fn_633251 + 0x2266);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x5A4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6354E3;
    ecx = memory<u32>(esp + 0x5A0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x228B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2292);  // SizedStoragePool_ReturnBlock
at6354E3:
    { const u32 bits = memory<u32>(esp + 0xCC); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC10) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x4C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0xC10;
    memory<u32>(esp + 0xC14) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD4); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xC1C) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x22D4);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x22DF);
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B8));
    ecx = esp + 0x38;
    memory<float>(esp + 0x4C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, game::exe::fn::shared::fn_633251 + 0x22F6);  // STL_NativeStringIntTree_IncrementIterator
    ebp = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(esp + 0x14);
    edi = memory<u32>(esp + 0x30);
    goto at635240;
at635558:
    fpu.push(memory<float>(esp + 0x4C));
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF53B0));
    ecx = esp + 0x5B4;
    memory<float>(esp + 0x50) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2326);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x5B4;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0xE7C) = 0x100u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2342);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xD8;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x2353);
    eax = memory<u32>(esp + 0x5B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6355D0;
    ecx = memory<u32>(esp + 0x5B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2378);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x237F);  // SizedStoragePool_ReturnBlock
at6355D0:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x5C4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2390);  // NativeString_Assign
    { const u32 bits = memory<u32>(esp + 0xC0); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0xAE4;
    push(c, eax);
    memory<u32>(esp + 0xAE8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x50); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esp + 0x5C8;
    memory<u32>(esp + 0xAF0) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0xD0); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0xE80) = 0x101u;
    memory<u32>(esp + 0xAF8) = x0.u[0];
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x23E7);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_633251 + 0x23EE);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x5C4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635670;
    ecx = memory<u32>(esp + 0x5C0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2413);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x241A);  // SizedStoragePool_ReturnBlock
    goto at635670;
at63566D:
    ebx |= 0xFFFFFFFFu;
at635670:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x5D4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2430);  // NativeString_Assign
    esi = memory<u32>(esp + 0x28);
    edx = esp + 0xDC8;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x5D8;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE80) = 0x102u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2458);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_633251 + 0x245F);  // GuiWidget_GetResolvedPosition
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esp + 0x5D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6356E7;
    ecx = memory<u32>(esp + 0x5D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x248F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2496);  // SizedStoragePool_ReturnBlock
at6356E7:
    push(c, game::exe::var::text::vline1_FrameBox);  // "vline1_FrameBox"
    ecx = esp + 0x5E4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x24A7);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x5E4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x103u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x24C3);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8C0) = x0.u[0];
    ecx = esp + 0x8C0;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8C8) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x24FA);
    eax = memory<u32>(esp + 0x5E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635777;
    ecx = memory<u32>(esp + 0x5E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x251F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2526);  // SizedStoragePool_ReturnBlock
at635777:
    push(c, game::exe::var::text::vline2_FrameBox);  // "vline2_FrameBox"
    ecx = esp + 0x14C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2537);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x14C;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x104u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2553);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x255E);
    eax = memory<u32>(esp + 0x14C);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6357DB;
    ecx = memory<u32>(esp + 0x148);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2583);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x258A);  // SizedStoragePool_ReturnBlock
at6357DB:
    push(c, game::exe::var::text::vline3_FrameBox);  // "vline3_FrameBox"
    ecx = esp + 0x154;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x259B);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x154;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x105u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x25B7);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x25C2);
    eax = memory<u32>(esp + 0x154);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at63583F;
    ecx = memory<u32>(esp + 0x150);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x25E7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x25EE);  // SizedStoragePool_ReturnBlock
at63583F:
    push(c, game::exe::var::text::vline4_FrameBox);  // "vline4_FrameBox"
    ecx = esp + 0x164;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x25FF);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x164;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x106u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x261B);  // GuiWidget_FindChildByName
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    { const u32 bits = memory<u32>(esp + 0x58); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x8D0) = x0.u[0];
    ecx = esp + 0x8D0;
    memory<float>(esp + 0x14) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x18));
    ecx = eax;
    memory<float>(esp + 0x8D8) = float(fpu.pop());
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x2652);
    eax = memory<u32>(esp + 0x164);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6358CF;
    ecx = memory<u32>(esp + 0x160);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2677);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x267E);  // SizedStoragePool_ReturnBlock
at6358CF:
    push(c, game::exe::var::text::row_line_FrameBox);  // "row_line_FrameBox"
    ecx = esp + 0x174;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x268F);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x174;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x107u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x26AB);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x26BC);
    eax = memory<u32>(esp + 0x174);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at635939;
    ecx = memory<u32>(esp + 0x170);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x26E1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x26E8);  // SizedStoragePool_ReturnBlock
at635939:
    push(c, game::exe::var::text::separator_line_FrameBox);  // "separator_line_FrameBox"
    ecx = esp + 0x184;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x26F9);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x184;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x108u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2715);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0x58);
    ecx = esp + 0xEC;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x2726);
    eax = memory<u32>(esp + 0x184);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = ebx;
    if (zero) goto at6359A3;
    ecx = memory<u32>(esp + 0x180);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x274B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2752);  // SizedStoragePool_ReturnBlock
at6359A3:
    fpu.push(memory<float>(esp + 0x4C));
    edi = memory<u32>(esp + 0x54);
    ecx = memory<u32>(edi + 0x108);
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x2769);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    ecx = memory<u32>(edi + 0x108);
    eax = esp + 0xDE0;
    push(c, eax);
    memory<double>(esp + 0x6C) = fpu.pop();
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_633251 + 0x2787);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x6C), fpu[0]);
    ecx = edi + 0x128;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, game::exe::fn::shared::fn_633251 + 0x27A5);  // GuiScroller_SetScrollRange
    eax = memory<u32>(game::exe::var::theGame);
    memory<u8>(game::exe::var::data::data_E08C8C) = u8(0);
    if (memory<u8>(eax + 0x1EE3) == 0) goto at635FA3;
    ecx = memory<u32>(game::exe::var::networkSession);
    if (memory<u8>(ecx + 0x4D) == 0) goto at635FA3;
    esi = eax + 0x650;
    ecx = esi;
    memory<u8>(game::exe::var::data::data_E08C8C) = u8(1);
    memory<u32>(esp + 0x40) = esi;
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::shared::fn_633251 + 0x27E6);  // SessionFilter_ReadRankSetting
    ebp = u8(eax);
    ebp -= 1;
    if (s32(ebp) >= 0) goto at635A43;
    ebp = 0;
    goto at635A4D;
at635A43:
    if (s32(ebp) <= 19) goto at635A4D;
    ebp = 0x13u;
at635A4D:
    edx = memory<u32>(ebp * 4 + game::exe::var::data::data_E08E00);
    ecx = memory<u32>(edi + 0x204);
    push(c, 1);
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::shared::fn_633251 + 0x2811);  // GuiText_SetLocalisedCString
    fpu.push(1.0);
    ecx = memory<u32>(edi + 0x208);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x282A);
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::shared::fn_633251 + 0x2831);  // SessionFilter_ReadRankSetting
    if (u8(eax) == 0x14u) goto at635AE5;
    push(c, game::exe::var::text::RANK);  // "RANK"
    ecx = esp + 0x8C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2846);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    memory<u32>(esp + 0x20) |= 0x100u;
    eax = esp + 0x88;
    push(c, eax);
    ecx += 0x10u;
    memory<u32>(esp + 0xE78) = 0x109u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::shared::fn_633251 + 0x286F);  // AwardTable_FindRecord
    esi = eax;
    eax = memory<u32>(esi + 0x48);
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = ebp + 1;
    if (zero) goto at635AD8;
    ecx = memory<u32>(esi + 0x4C);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 2);
    if (ebx < ecx) goto at635ADD;
at635AD8:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x288C);  // LIBCRT_unmatched_00bf6713
at635ADD:
    ecx = memory<u32>(esi + 0x48);
    ebx = memory<u32>(ecx + ebx * 4);
    goto at635AE7;
at635AE5:
    ebx = 0;
at635AE7:
    { const u32 result = u32(memory<u32>(esp + 0x20) & 0x100u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635B29;
    ecx = memory<u32>(esp + 0x8C);
    memory<u32>(esp + 0x20) &= 0xFFFFFEFFu;
    if (ecx == 0) goto at635B29;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x28D1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x28D8);  // SizedStoragePool_ReturnBlock
at635B29:
    ecx = memory<u32>(esp + 0x40);
    enter(c, esp, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, game::exe::fn::shared::fn_633251 + 0x28E1);  // SessionFilter_ReadRankSetting
    if (u8(eax) <= 1) goto at635B92;
    push(c, game::exe::var::text::RANK);  // "RANK"
    ecx = esp + 0x8C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x28F6);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::mission::awards);
    memory<u32>(esp + 0x20) |= 0x200u;
    edx = esp + 0x88;
    push(c, edx);
    ecx += 0x10u;
    memory<u32>(esp + 0xE78) = 0x10Au;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::shared::fn_633251 + 0x291F);  // AwardTable_FindRecord
    esi = eax;
    ecx = memory<u32>(esi + 0x48);
    if (ecx == 0) goto at635B85;
    eax = memory<u32>(esi + 0x4C);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at635B8A;
at635B85:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2939);  // LIBCRT_unmatched_00bf6713
at635B8A:
    eax = memory<u32>(esi + 0x48);
    ebp = memory<u32>(eax + ebp * 4);
    goto at635B94;
at635B92:
    ebp = 0;
at635B94:
    { const u32 result = u32(memory<u32>(esp + 0x20) & 0x200u); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635BCE;
    ecx = memory<u32>(esp + 0x8C);
    if (ecx == 0) goto at635BCE;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2976);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x297D);  // SizedStoragePool_ReturnBlock
at635BCE:
    ecx = memory<u32>(esp + 0x40);
    ecx = memory<u32>(ecx + 0x64);
    enter(c, esp, game::exe::fn::script::BSP_MissionProgress_SumMultiScores, game::exe::fn::shared::fn_633251 + 0x2989);  // MissionProgress_SumMultiScores
    edx = memory<u32>(esp + 0x40);
    esi = eax;
    eax = memory<u32>(edx + 0x30);
    if (eax != 0xFFFFFFFFu) goto at635C2D;
    push(c, esi);
    ecx = esp + 0x8E4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x29A4);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x200);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x10Bu;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x29BD);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635C87;
    ecx = memory<u32>(esp + 0x8E0);
    goto at635C74;
at635C2D:
    ecx = esi;
    ecx -= eax;
    push(c, ecx);
    ecx = esp + 0x8F4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x29ED);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x200);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x10Cu;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2A06);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x8F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635C87;
    ecx = memory<u32>(esp + 0x8F0);
at635C74:
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2A2F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2A36);  // SizedStoragePool_ReturnBlock
at635C87:
    if (ebx != 0) goto at635CA1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<u32>(esp + 0x38) = x0.u[0];
    goto at635CED;
at635CA1:
    edx = memory<u32>(esp + 0x40);
    eax = memory<u32>(edx + 0x30);
    if (s32(eax) < s32(ebp)) goto at635CC8;
    eax -= ebp;
    memory<u32>(esp + 0x14) = eax;
    fpu.push(memory<s32>(esp + 0x14));
    eax = ebx;
    eax -= ebp;
    memory<u32>(esp + 0x14) = eax;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    goto at635CD1;
at635CC8:
    x0 = {};
    memory<u32>(esp + 0x58) = x0.u[0];
at635CD1:
    ecx = esi;
    ecx -= ebp;
    memory<u32>(esp + 0x14) = ecx;
    fpu.push(memory<s32>(esp + 0x14));
    edx = ebx;
    edx -= ebp;
    memory<u32>(esp + 0x14) = edx;
    fpu[0] = fpu.div(fpu[0], memory<s32>(esp + 0x14));
    memory<float>(esp + 0x38) = float(fpu.pop());
at635CED:
    { const u32 result = u32(ebx); zero = result == 0; }
    eax = memory<u32>(esp + 0x40);
    memory<u32>(eax + 0x30) = esi;
    if (zero) goto at635E63;
    push(c, game::exe::var::rdata::rdata_CF2928);  // " / "
    ecx = esp + 0x8C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2ABC);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0x934;
    memory<u32>(esp + 0xE78) = 0x10Du;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x2AD4);  // NativeString_FromInt
    ebp = eax;
    push(c, esi);
    ecx = esp + 0x924;
    memory<u8>(esp + 0xE78) = u8(0xEu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x2AEB);  // NativeString_FromInt
    ecx = esp + 0x88;
    push(c, ecx);
    edx = esp + 0x914;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0x2B0A);  // NativeString_Concat
    push(c, ebp);
    ecx = esp + 0x904;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE7C) = u8(0x10u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0x2B22);  // NativeString_Concat
    ecx = memory<u32>(edi + 0x1FC);
    push(c, 0);
    push(c, eax);
    memory<u8>(esp + 0xE7C) = u8(0x11u);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2B38);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x904);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x10u);
    if (zero) goto at635DB6;
    ecx = memory<u32>(esp + 0x900);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2B5E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2B65);  // SizedStoragePool_ReturnBlock
at635DB6:
    ecx = memory<u32>(esp + 0x914);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xFu);
    if (zero) goto at635DE3;
    eax = memory<u32>(esp + 0x910);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2B8B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2B92);  // SizedStoragePool_ReturnBlock
at635DE3:
    ecx = memory<u32>(esp + 0x924);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xEu);
    if (zero) goto at635E10;
    eax = memory<u32>(esp + 0x920);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2BB8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2BBF);  // SizedStoragePool_ReturnBlock
at635E10:
    ecx = memory<u32>(esp + 0x934);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0xDu);
    if (zero) goto at635E3D;
    eax = memory<u32>(esp + 0x930);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2BE5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2BEC);  // SizedStoragePool_ReturnBlock
at635E3D:
    ecx = memory<u32>(esp + 0x8C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635EB9;
    eax = memory<u32>(esp + 0x88);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    goto at635EAD;
at635E63:
    push(c, esi);
    ecx = esp + 0x944;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_633251 + 0x2C1F);  // NativeString_FromInt
    ecx = memory<u32>(edi + 0x1FC);
    push(c, 0);
    push(c, eax);
    memory<u32>(esp + 0xE7C) = 0x112u;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2C38);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x944);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at635EB9;
    ecx = memory<u32>(esp + 0x940);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
at635EAD:
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2C61);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2C68);  // SizedStoragePool_ReturnBlock
at635EB9:
    ecx = memory<u32>(edi + 0x20C);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x2C73);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(edi + 0x214);
    memory<u32>(esp + 0x30) = x0.u[0];
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x2C89);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<u32>(esp + 0x100) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF2920));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    edx = esp + 0x14;
    memory<u32>(esp + 0x14) = x0.u[0];
    x0 = {};
    memory<float>(esp + 0xFC) = float(fpu.pop());
    push(c, edx);
    edx = esp + 0x34;
    ecx = esp + 0x3C;
    memory<u8>(edi + 0x218) = u8(0);
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Float_ClampByPointer, game::exe::fn::shared::fn_633251 + 0x2CDF);  // Float_ClampByPointer
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xFC));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    eax = esp + 0x14;
    memory<u32>(esp + 0x14) = x0.u[0];
    memory<float>(edi + 0x21C) = float(fpu.pop());
    x0 = {};
    push(c, eax);
    edx = esp + 0x34;
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x34) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_Float_ClampByPointer, game::exe::fn::shared::fn_633251 + 0x2D15);  // Float_ClampByPointer
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0xFC));
    eax = esp + 0xFC;
    push(c, eax);
    memory<float>(esp + 0x100) = float(fpu.pop());
    ecx = memory<u32>(edi + 0x20C);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x2D38);
    ecx = memory<u32>(edi + 0x210);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    edx = esp + 0xFC;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x2D4D);
    eax = memory<u32>(game::exe::var::theGame);
at635FA3:
    memory<u8>(game::exe::var::data::data_E08C8D) = u8(0);
    if (memory<u8>(eax + 0x1EE3) != 0) goto at635FBD;
    if (memory<u8>(edi + 0x19) == 0) goto at636C38;
at635FBD:
    ecx = eax + 0x650;
    enter(c, esp, game::exe::fn::files::BSP_Profile_HasPendingAwards, game::exe::fn::shared::fn_633251 + 0x2D77);  // Profile_HasPendingAwards
    esi = edi + 0x248;
    memory<u8>(game::exe::var::data::data_E08C8D) = u8(u8(eax));
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x30) = esi;
    if (!zero) goto at635FE2;
    eax = 0;
    goto at635FEA;
at635FE2:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 4);
at635FEA:
    edx = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    setLow(ecx, (!carry && !zero) ? 1 : 0);
    memory<u8>(game::exe::var::data::data_E08C8D) = u8(memory<u8>(game::exe::var::data::data_E08C8D) | u8(ecx));
    setLow(eax, (s32(memory<u32>(edx + 0x1DC)) > 0) ? 1 : 0);
    memory<u8>(game::exe::var::data::data_E08C8D) = u8(memory<u8>(game::exe::var::data::data_E08C8D) | u8(eax));
    ecx = memory<u32>(edi + 0x18C);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x2DC3);  // GuiWidget_GetLocalPosition
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE0) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE4) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xE8) = x0.u[0];
    ecx = memory<u32>(esi + 4);
    push(c, esi);
    push(c, ecx);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::menu::fn_61E610, game::exe::fn::shared::fn_633251 + 0x2DFA);
at63604B:
    edx = memory<u32>(esi + 8);
    ebp = memory<u32>(esp + 0x28);
    push(c, esi);
    push(c, edx);
    ecx = esp + 0xA8;
    enter(c, esp, game::exe::fn::menu::fn_61E610, game::exe::fn::shared::fn_633251 + 0x2E0F);
    if (ebp == 0) goto at63606D;
    if (ebp == memory<u32>(esp + 0xA0)) goto at636072;
at63606D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2E21);  // LIBCRT_unmatched_00bf6713
at636072:
    eax = memory<u32>(esp + 0x2C);
    if (eax == memory<u32>(esp + 0xA4)) goto at6363AC;
    ecx = memory<u32>(edi + 0x188);
    push(c, ecx);
    ecx = memory<u32>(edi + 0x18C);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x2E44);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::award_Icon);  // "award_Icon"
    ecx = esp + 0x194;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2E57);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x194;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x113u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2E73);  // GuiWidget_FindChildByName
    ebx = eax;
    eax = memory<u32>(esp + 0x194);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6360F6;
    ecx = memory<u32>(esp + 0x190);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2E9E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2EA5);  // SizedStoragePool_ReturnBlock
at6360F6:
    if (ebp != 0) goto at6360FF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2EAE);  // LIBCRT_unmatched_00bf6713
at6360FF:
    eax = memory<u32>(esp + 0x2C);
    if (eax < memory<u32>(ebp + 8)) goto at63610D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2EBC);  // LIBCRT_unmatched_00bf6713
at63610D:
    edi = memory<u32>(esp + 0x2C);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(game::exe::var::menus::main);
    push(c, ebx);
    push(c, ecx);
    ecx = memory<u32>(edx + 0x70);
    enter(c, esp, game::exe::fn::hud::BSP_IconAtlas_ApplyById, game::exe::fn::shared::fn_633251 + 0x2ED3);  // IconAtlas_ApplyById
    push(c, game::exe::var::text::award_title_Text);  // "award_title_Text"
    ecx = esp + 0x1A4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2EE4);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x1A4;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x114u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2F00);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1A4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636183;
    ecx = memory<u32>(esp + 0x1A0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2F2B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2F32);  // SizedStoragePool_ReturnBlock
at636183:
    ecx = memory<u32>(esp + 0x28);
    if (edi < memory<u32>(ecx + 8)) goto at636191;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x2F40);  // LIBCRT_unmatched_00bf6713
at636191:
    edi += 8;
    push(c, edi);
    edx = game::exe::var::text::FE_scoring_unlockedunit;  // "FE.scoring_unlockedunit|.: |"
    ecx = esp + 0x954;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_633251 + 0x2F55);  // NativeString_ConstructPrefixedHeader
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    memory<u32>(esp + 0xE7C) = 0x115u;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x2F6A);  // GuiText_SetLocalisedSource
    eax = memory<u32>(esp + 0x954);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6361EB;
    ecx = memory<u32>(esp + 0x950);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2F93);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2F9A);  // SizedStoragePool_ReturnBlock
at6361EB:
    push(c, game::exe::var::text::award_detail_Text);  // "award_detail_Text"
    ecx = esp + 0x1B4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x2FAB);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1B4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x116u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x2FC7);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x1B4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at63624A;
    ecx = memory<u32>(esp + 0x1B0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x2FF2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x2FF9);  // SizedStoragePool_ReturnBlock
at63624A:
    push(c, 1);
    push(c, game::exe::var::text::FE_scoring_unlock_text);  // "FE.scoring_unlock_text"
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::shared::fn_633251 + 0x3007);  // GuiText_SetLocalisedCString
    ecx = ebp;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x300E);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x301C);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, game::exe::fn::shared::fn_633251 + 0x3039);  // GuiWidget_SetLocalY
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x3044);
    eax = esp + 0xE0;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x3053);  // GuiWidget_SetLocalPositionAndBounds
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x305A);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x306B);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x3079);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x3088);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636301;
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x30AB);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at63632C;
at636301:
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x30B7);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x30C5);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x30D4);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
at63632C:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEBDD0));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x30EC);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x960) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x964) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x960;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x3119);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3120);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    eax = memory<u32>(esp + 0x28);
    ecx = memory<u32>(esp + 0x2C);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    if (ecx < memory<u32>(eax + 8)) goto at63639A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3149);  // LIBCRT_unmatched_00bf6713
at63639A:
    memory<u32>(esp + 0x2C) += 0x10u;
    edi = memory<u32>(esp + 0x54);
    esi = memory<u32>(esp + 0x30);
    goto at63604B;
at6363AC:
    esi = memory<u32>(game::exe::var::theGame);
    ecx = esi + 0x650;
    enter(c, esp, game::exe::fn::files::BSP_Profile_HasPendingAwards, game::exe::fn::shared::fn_633251 + 0x316C);  // Profile_HasPendingAwards
    if (u8(eax) == 0) goto at636739;
    edx = memory<u32>(esi + 0x710);
    eax = esi + 0x70C;
    push(c, eax);
    push(c, edx);
    ecx = esp + 0x38;
    enter(c, esp, game::exe::fn::menu::fn_61EBC0, game::exe::fn::shared::fn_633251 + 0x318B);
    ebx = memory<u32>(esp + 0x34);
at6363E0:
    eax = memory<u32>(game::exe::var::theGame);
    edi = memory<u32>(esp + 0x30);
    eax += 0x70Cu;
    push(c, eax);
    eax = memory<u32>(eax + 8);
    push(c, eax);
    ecx = esp + 0xA8;
    enter(c, esp, game::exe::fn::menu::fn_61EBC0, game::exe::fn::shared::fn_633251 + 0x31AE);
    if (edi == 0) goto at63640C;
    if (edi == memory<u32>(esp + 0xA0)) goto at636411;
at63640C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x31C0);  // LIBCRT_unmatched_00bf6713
at636411:
    if (ebx == memory<u32>(esp + 0xA4)) goto at636724;
    eax = memory<u32>(esp + 0x54);
    ecx = memory<u32>(eax + 0x188);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x18C);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x31E3);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::award_Icon);  // "award_Icon"
    ecx = esp + 0x1C4;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x31F6);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1C4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x117u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x3212);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1C4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x38) = ebp;
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636499;
    ecx = memory<u32>(esp + 0x1C0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3241);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3248);  // SizedStoragePool_ReturnBlock
at636499:
    if (edi != 0) goto at6364A2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3251);  // LIBCRT_unmatched_00bf6713
at6364A2:
    if (ebx < memory<u32>(edi + 8)) goto at6364AC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x325B);  // LIBCRT_unmatched_00bf6713
at6364AC:
    if (memory<u32>(ebx + 0x18) != 0) goto at6364D1;
    if (ebx < memory<u32>(edi + 8)) goto at6364BC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x326B);  // LIBCRT_unmatched_00bf6713
at6364BC:
    ecx = memory<u32>(game::exe::var::menus::main);
    ecx = memory<u32>(ecx + 0x70);
    push(c, ebp);
    eax = ebx + 0x10;
    push(c, eax);
    enter(c, esp, game::exe::fn::hud::BSP_IconAtlas_ApplyByName, game::exe::fn::shared::fn_633251 + 0x327E);  // IconAtlas_ApplyByName
    goto at6364ED;
at6364D1:
    if (ebx < memory<u32>(edi + 8)) goto at6364DB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x328A);  // LIBCRT_unmatched_00bf6713
at6364DB:
    edx = memory<u32>(ebx + 0x18);
    eax = memory<u32>(game::exe::var::menus::main);
    ecx = memory<u32>(eax + 0x70);
    push(c, ebp);
    push(c, edx);
    enter(c, esp, game::exe::fn::hud::BSP_IconAtlas_ApplyById, game::exe::fn::shared::fn_633251 + 0x329C);  // IconAtlas_ApplyById
at6364ED:
    push(c, game::exe::var::text::award_title_Text);  // "award_title_Text"
    ecx = esp + 0x1D4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x32AD);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x1D4;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x118u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x32C9);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x1D4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at63654C;
    ecx = memory<u32>(esp + 0x1D0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x32F4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x32FB);  // SizedStoragePool_ReturnBlock
at63654C:
    if (ebx < memory<u32>(edi + 8)) goto at636556;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3305);  // LIBCRT_unmatched_00bf6713
at636556:
    push(c, 1);
    push(c, ebx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x330F);  // GuiText_SetLocalisedSource
    push(c, game::exe::var::text::award_detail_Text);  // "award_detail_Text"
    ecx = esp + 0x1E4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3320);  // NativeString_Assign
    push(c, 1);
    edx = esp + 0x1E4;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0xE7C) = 0x119u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x333C);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x1E4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at6365BF;
    ecx = memory<u32>(esp + 0x1E0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3367);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x336E);  // SizedStoragePool_ReturnBlock
at6365BF:
    eax = memory<u32>(esp + 0x30);
    if (ebx < memory<u32>(eax + 8)) goto at6365CD;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x337C);  // LIBCRT_unmatched_00bf6713
at6365CD:
    push(c, 1);
    ecx = ebx + 8;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x3389);  // GuiText_SetLocalisedSource
    ecx = ebp;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x3390);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x339E);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, game::exe::fn::shared::fn_633251 + 0x33BB);  // GuiWidget_SetLocalY
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x33C6);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x33D5);  // GuiWidget_SetLocalPositionAndBounds
    ecx = memory<u32>(esp + 0x38);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x33DE);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x33EF);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x33FD);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x340C);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636687;
    ecx = memory<u32>(esp + 0x38);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3431);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at6366B2;
at636687:
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x343D);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x344B);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0x68));
    ecx = ebp;
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x345A);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0x68), fpu[0]);
at6366B2:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEBDD0));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3472);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x970) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x974) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x970;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x349F);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x34A6);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    eax = memory<u32>(esp + 0x30);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    if (ebx < memory<u32>(eax + 8)) goto at63671C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x34CB);  // LIBCRT_unmatched_00bf6713
at63671C:
    ebx += 0x1Cu;
    goto at6363E0;
at636724:
    ecx = memory<u32>(game::exe::var::theGame);
    ecx += 0x650u;
    enter(c, esp, game::exe::fn::menu::fn_6277C0, game::exe::fn::shared::fn_633251 + 0x34E4);
    edi = memory<u32>(esp + 0x54);
at636739:
    esi = memory<u32>(esp + 0x24);
    if (s32(memory<u32>(esi + 0x1DC)) <= 0) goto at636BFE;
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3507);  // NativeString_Assign
    eax = memory<u32>(esi + 0x70);
    ebp = memory<u32>(eax);
    esi += 0x6Cu;
    ebx = esi;
    memory<u32>(esp + 0xE74) = 0x11Au;
    memory<u32>(esp + 0x98) = esi;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x30) = ebx;
    esp = esp;
at636780:
    { const u32 result = u32(ebx); zero = result == 0; }
    ecx = memory<u32>(esi + 4);
    memory<u32>(esp + 0x6C) = ecx;
    if (zero) goto at63678F;
    if (ebx == esi) goto at636794;
at63678F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3543);  // LIBCRT_unmatched_00bf6713
at636794:
    if (ebp == memory<u32>(esp + 0x6C)) goto at636BD4;
    if (ebx != 0) goto at6367A7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3556);  // LIBCRT_unmatched_00bf6713
at6367A7:
    if (ebp != memory<u32>(ebx + 4)) goto at6367B1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3560);  // LIBCRT_unmatched_00bf6713
at6367B1:
    esp -= 8;
    ebp += 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::shared::fn_633251 + 0x3572);  // NativeString_CopyConstruct
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(edx + 0x21A0);
    enter(c, esp, game::exe::fn::other::BSP_ScoreTable_IsBadgeEarned, game::exe::fn::shared::fn_633251 + 0x3583);  // ScoreTable_IsBadgeEarned
    if (u8(eax) == 0) goto at636BBE;
    eax = memory<u32>(edi + 0x188);
    ecx = memory<u32>(edi + 0x18C);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::shared::fn_633251 + 0x359D);  // GuiWidget_CloneSubtree
    push(c, game::exe::var::text::award_Icon);  // "award_Icon"
    ecx = esp + 0x1F4;
    esi = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x35B0);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x1F4;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x35C9);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0x58) = eax;
    eax = memory<u32>(esp + 0x1F4);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Au);
    if (zero) goto at63684B;
    ecx = memory<u32>(esp + 0x1F0);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x35F3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x35FA);  // SizedStoragePool_ReturnBlock
at63684B:
    edx = memory<u32>(esp + 0x34);
    if (edx != memory<u32>(ebx + 4)) goto at636859;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_633251 + 0x3608);  // LIBCRT_unmatched_00bf6713
at636859:
    ecx = memory<u32>(game::exe::var::mission::awards);
    push(c, ebp);
    ecx += 0x10u;
    enter(c, esp, game::exe::fn::mission::findAward, game::exe::fn::shared::fn_633251 + 0x3617);  // AwardTable_FindRecord
    push(c, eax);
    ecx = esp + 0xE14;
    enter(c, esp, game::exe::fn::other::BSP_AwardRecord_CopyConstruct, game::exe::fn::shared::fn_633251 + 0x3624);  // AwardRecord_CopyConstruct
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xE78) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x363D);  // NativeString_Assign
    eax = esp + 0x88;
    push(c, eax);
    ecx = esp + 0xE28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, game::exe::fn::shared::fn_633251 + 0x3651);  // NativeString_NotEqualCaseInsensitive
    setLow(ebx, u8(eax));
    eax = memory<u32>(esp + 0x8C);
    if (eax == 0) goto at6368C9;
    ecx = memory<u32>(esp + 0x88);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3671);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3678);  // SizedStoragePool_ReturnBlock
at6368C9:
    if (u8(ebx) == 0) goto at63696C;
    ecx = esp + 0xE24;
    push(c, ecx);
    edx = esp + 0x984;
    push(c, edx);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_633251 + 0x3699);  // NativeString_Concat
    x0 = {};
    edi = memory<u32>(esp + 0x58);
    ecx = esp + 0xC1C;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0xC24) = x0.u[0];
    memory<u32>(esp + 0xC28) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    ecx = edi;
    memory<u8>(esp + 0xE80) = u8(0x1Du);
    memory<u32>(esp + 0xC30) = x0.u[0];
    memory<u32>(esp + 0xC34) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::shared::fn_633251 + 0x36E6);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x984);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at636964;
    ecx = memory<u32>(esp + 0x980);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x370C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3713);  // SizedStoragePool_ReturnBlock
at636964:
    edx = memory<u32>(edi);
    push(c, 1);
    ecx = edi;
    goto at636974;
at63696C:
    ecx = memory<u32>(esp + 0x58);
    edx = memory<u32>(ecx);
    push(c, 0);
at636974:
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x3728);
    push(c, game::exe::var::text::award_title_Text);  // "award_title_Text"
    ecx = esp + 0x204;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3739);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x204;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x3752);  // GuiWidget_FindChildByName
    ebp = eax;
    eax = memory<u32>(esp + 0x204);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at6369D2;
    ecx = memory<u32>(esp + 0x200);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x377A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3781);  // SizedStoragePool_ReturnBlock
at6369D2:
    push(c, 1);
    edx = esp + 0xE14;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x3792);  // GuiText_SetLocalisedSource
    push(c, game::exe::var::text::award_detail_Text);  // "award_detail_Text"
    ecx = esp + 0x214;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x37A3);  // NativeString_Assign
    push(c, 1);
    eax = esp + 0x214;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0xE7C) = u8(0x1Fu);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_633251 + 0x37BC);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x214);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0xE74) = u8(0x1Cu);
    if (zero) goto at636A3C;
    ecx = memory<u32>(esp + 0x210);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x37E4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x37EB);  // SizedStoragePool_ReturnBlock
at636A3C:
    push(c, 1);
    ecx = esp + 0xE20;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_633251 + 0x37FC);  // GuiText_SetLocalisedSource
    ecx = ebp;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x3803);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x3814);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    push(c, ecx);
    ecx = edi;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, game::exe::fn::shared::fn_633251 + 0x3834);  // GuiWidget_SetLocalY
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x383F);
    ecx = esp + 0xE0;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::shared::fn_633251 + 0x384E);  // GuiWidget_SetLocalPositionAndBounds
    ebx = memory<u32>(esp + 0x58);
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3859);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA0) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x386A);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x387B);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x3890);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xA8), fpu[0]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(esp + 0xA0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at636B0C;
    ecx = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x38B6);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    goto at636B43;
at636B0C:
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x38C2);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    ecx = edi;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, game::exe::fn::shared::fn_633251 + 0x38D3);  // TextContext_GetNormalizedTextHeight
    fpu[0] = fpu.add(fpu[0], memory<double>(esp + 0xA8));
    ecx = ebp;
    memory<double>(esp + 0xA8) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, game::exe::fn::shared::fn_633251 + 0x38E8);  // GuiWidget_GetLocalPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xA8), fpu[0]);
at636B43:
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEBDD0));
    ecx = esi;
    memory<float>(esp + 0x38) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3903);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x990) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x38); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x994) = x0.u[0];
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x990;
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_633251 + 0x3930);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x3937);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    ecx = esp + 0xE10;
    memory<u8>(esp + 0xE74) = u8(0x1Au);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0xE4));
    memory<float>(esp + 0xE4) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, game::exe::fn::shared::fn_633251 + 0x3962);  // AwardRecord_DestroyActualStorage
    edi = memory<u32>(esp + 0x54);
    esi = memory<u32>(esp + 0x98);
at636BBE:
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, game::exe::fn::shared::fn_633251 + 0x3976);  // STL_NativeStringIntTree_IncrementIterator
    ebx = memory<u32>(esp + 0x30);
    ebp = memory<u32>(esp + 0x34);
    goto at636780;
at636BD4:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0xE74) = 0xFFFFFFFFu;
    if (zero) goto at636BFE;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x39A6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x39AD);  // SizedStoragePool_ReturnBlock
at636BFE:
    fpu.push(memory<float>(esp + 0xE4));
    ecx = memory<u32>(edi + 0x184);
    memory<double>(esp + 0x68) = fpu.pop();
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_633251 + 0x39C3);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    push(c, ecx);
    fpu[0] = fpu.sub(memory<double>(esp + 0x6C), fpu[0]);
    ecx = edi + 0x19C;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF4570));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, game::exe::fn::shared::fn_633251 + 0x39E7);  // GuiScroller_SetScrollRange
at636C38:
    if (memory<u8>(edi + 0x258) == 0) goto at636C6E;
    eax = memory<u32>(edi + 0x23C);
    if (eax == 0) goto at636C6E;
    ecx = memory<u32>(edi + 0x240);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 4)); ecx = result; zero = result == 0; }
    if (zero) goto at636C6E;
    ecx = memory<u32>(edi + 0xD4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x60);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_633251 + 0x3A16);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_RewardsScreen_FillRankPage, game::exe::fn::shared::fn_633251 + 0x3A1D);  // RewardsScreen_FillRankPage
at636C6E:
    ecx = 0;
    eax = 0;
at636C72:
    if (memory<u8>(eax + game::exe::var::data::data_E08C88) == 0) goto at636C7E;
    ecx += 1;
at636C7E:
    eax += 1;
    if (s32(eax) < 6) goto at636C72;
    setLow(ecx, (s32(ecx) > 1) ? 1 : 0);
    memory<u8>(edi + 0x1D) = u8(u8(ecx));
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x224;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3A4F);  // NativeString_Assign
    edx = esp + 0x220;
    push(c, edx);
    push(c, 0);
    edx = 0;
    ecx = 0;
    memory<u32>(esp + 0xE7C) = 0x120u;
    enter(c, esp, game::exe::fn::app::BSP_FrontEndFrame_Select, game::exe::fn::shared::fn_633251 + 0x3A6D);  // FrontEndFrame_Select
    eax = memory<u32>(esp + 0x224);
    esi |= 0xFFFFFFFFu;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at636CED;
    ecx = memory<u32>(esp + 0x220);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3A95);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3A9C);  // SizedStoragePool_ReturnBlock
at636CED:
    push(c, 0);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_RewardsScreen_StepPage, game::exe::fn::shared::fn_633251 + 0x3AA5);  // RewardsScreen_StepPage
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x234;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_633251 + 0x3AB6);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::helpBar);
    eax = esp + 0x230;
    push(c, eax);
    memory<u32>(esp + 0xE78) = 0x121u;
    enter(c, esp, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, game::exe::fn::shared::fn_633251 + 0x3AD4);  // MainMenuCommandBar_SetHelpLine
    eax = memory<u32>(esp + 0x234);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0xE74) = esi;
    if (zero) goto at636D51;
    ecx = memory<u32>(esp + 0x230);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_633251 + 0x3AF9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_633251 + 0x3B00);  // SizedStoragePool_ReturnBlock
at636D51:
    ecx = 0;
    setLow(ecx, (memory<u8>(edi + 0x18) == u8(ecx)) ? 1 : 0);
    ecx = ecx * 4 - 1;
    memory<u32>(edi + 0x38) = ecx;
    ecx = memory<u32>(esp + 0xE6C);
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
    {s32(game::exe::fn::shared::fn_630069), "auto_mixed", "sub_630069", enter_630069},
    {s32(game::exe::fn::shared::fn_633251), "auto_mixed", "sub_633251", enter_633251},
};
const bool installed = install(rows);
}  // namespace
}
