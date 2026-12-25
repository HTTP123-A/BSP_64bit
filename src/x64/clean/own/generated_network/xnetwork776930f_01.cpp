// xnetwork776930f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork776930f_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork776930f {
namespace {
// 776930
// to be polished: plain form, because: plain form asked for
void enter_776930(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word528 = memory<u32>(entry - 0x528), &word52C = memory<u32>(entry - 0x52C), &word530 = memory<u32>(entry - 0x530);
    u32 &word538 = memory<u32>(entry - 0x538), &word53C = memory<u32>(entry - 0x53C), &word540 = memory<u32>(entry - 0x540), &word544 = memory<u32>(entry - 0x544);
    u32 &word548 = memory<u32>(entry - 0x548), &word54C = memory<u32>(entry - 0x54C), &word550 = memory<u32>(entry - 0x550), &word554 = memory<u32>(entry - 0x554);
    u32 &word55C = memory<u32>(entry - 0x55C), &word560 = memory<u32>(entry - 0x560), &word564 = memory<u32>(entry - 0x564), &word568 = memory<u32>(entry - 0x568);
    u32 &word56C = memory<u32>(entry - 0x56C), &word570 = memory<u32>(entry - 0x570), &word574 = memory<u32>(entry - 0x574), &word578 = memory<u32>(entry - 0x578);
    u32 &word580 = memory<u32>(entry - 0x580), &word584 = memory<u32>(entry - 0x584), &word588 = memory<u32>(entry - 0x588), &word58C = memory<u32>(entry - 0x58C);
    u32 &word590 = memory<u32>(entry - 0x590), &word594 = memory<u32>(entry - 0x594), &word598 = memory<u32>(entry - 0x598), &word59C = memory<u32>(entry - 0x59C);
    u32 &word5A0 = memory<u32>(entry - 0x5A0), &word5A4 = memory<u32>(entry - 0x5A4), &word5A8 = memory<u32>(entry - 0x5A8), &word5AC = memory<u32>(entry - 0x5AC);
    u32 &word5B0 = memory<u32>(entry - 0x5B0), &word5B4 = memory<u32>(entry - 0x5B4), &word5B8 = memory<u32>(entry - 0x5B8), &word5BC = memory<u32>(entry - 0x5BC);
    u32 &word5C0 = memory<u32>(entry - 0x5C0);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_SessionHostInfo_CheckDlc;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    edx = memory<u32>(ecx + 0x170);
    word5A8 = ebp;
    word5AC = esi;
    esi = memory<u32>(ecx + 0x174);
    ecx = arg1;
    eax = memory<u32>(ecx + 0x48);
    ecx = memory<u32>(ecx + 0x4C);
    ecx = ~ecx;
    ecx &= esi;
    eax = ~eax;
    eax &= edx;
    word588 = ecx;
    ecx = entry - 0x4D4;
    word58C = eax;
    enter(c, entry - 0x5AC, game::exe::fn::mission::constructScripts, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x52);  // LuaStateOwner_Construct
    ebp = 0;
    word5B0 = 4;
    ecx = entry - 0x4D4;
    word4 = ebp;
    enter(c, entry - 0x5B0, game::exe::fn::mission::openScripts, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x69);  // LuaStateOwner_Open
    word5B0 = 1;
    word5B4 = 0x1Au;
    ecx = entry - 0x5A4;
    word5A4 = ebp;
    word5A0 = ebp;
    enter(c, entry - 0x5B4, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x7E);  // NativeString_Resize
    eax = word5A0;
    if (eax == ebp) goto at7769CC;
    ecx = word5A4;
    ecx += 1;
    word5B0 = ecx;
    word5B4 = game::exe::var::text::SCRIPTS_datatables_DLC_lua;  // "SCRIPTS/datatables/DLC.lua"
    word5B8 = eax;
    enter(c, entry - 0x5B8, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x99);  // _memcpy
at7769CC:
    word5B0 = ebp;
    edx = entry - 0x5A4;
    word5B4 = edx;
    ecx = entry - 0x4D4;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x5B4, game::exe::fn::mission::runFile, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xB6);  // LuaStateOwner_RunScriptWithOverrides
    ecx = word5A0;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at776A0D;
    eax = word5A4;
    word5B0 = 1;
    eax += 1;
    word5B4 = eax;
    word5B8 = ecx;
    enter(c, entry - 0x5B8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xD6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5B8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xDD);  // SizedStoragePool_ReturnBlock
at776A0D:
    eax = entry - 0x4E8;
    word5B0 = eax;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x5B0, game::exe::fn::lua::globals, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xF1);  // LuaStateOwner_GetGlobals
    word5B0 = game::exe::var::text::DLCTable;  // "DLCTable"
    ecx = entry - 0x510;
    word5B4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x5B4, game::exe::fn::lua::byName, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x10D);  // LuaObject_GetByName
    ecx = entry - 0x4E8;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x5AC, game::exe::fn::lua::end, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x121);  // LuaObject_Destruct
    ecx = entry - 0x524;
    enter(c, entry - 0x5AC, game::exe::fn::luaObject::construct, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x12D);  // LuaObject_Construct
    ecx = entry - 0x4FC;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x5AC, game::exe::fn::luaObject::construct, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x141);  // LuaObject_Construct
    ecx = entry - 0x558;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x5AC, game::exe::fn::other::fn_76E970, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x152);
    word554 = eax;
    word550 = ebp;
    ecx = entry - 0x558;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x5AC, game::exe::fn::network::fn_776540, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x16B);
    word5B0 = ebx;
    word594 = ebp;
    word5B4 = edi;
at776AA1:
    eax = word58C;
    edx = word588;
    ecx = word594;
    enter(c, entry - 0x5B4, game::exe::fn::other::fn_BFAED0, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x182);
    eax &= 1;
    edx &= ebp;
    eax |= edx;
    if (eax == 0) goto at776D30;
    ecx = entry - 0x570;
    enter(c, entry - 0x5B4, game::exe::fn::other::fn_76E990, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x198);
    word56C = eax;
    word568 = ebp;
    eax = word554;
    ecx = memory<u32>(eax + 4);
    edi = eax + 4;
    edx = entry - 0x570;
    word5B8 = edx;
    word5BC = ecx;
    word5C0 = eax;
    ecx = entry - 0x558;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x5C0, game::exe::fn::network::fn_7767F0, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x1C2);
    word5B8 = 1;
    ecx = entry - 0x558;
    esi = eax;
    enter(c, entry - 0x5B8, game::exe::fn::other::fn_7736A0, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x1CF);
    memory<u32>(edi) = esi;
    eax = memory<u32>(esi + 4);
    ecx = entry - 0x570;
    memory<u32>(eax) = esi;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x5B4, game::exe::fn::text::clearNetworkNames, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x1E7);
    edx = word56C;
    word5B8 = edx;
    enter(c, entry - 0x5B8, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x1F1);  // _free
    eax = word554;
    esi = memory<u32>(eax + 4);
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    word56C = ebp;
    if (!zero) goto at776B43;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x208);  // LIBCRT_unmatched_00bf6713
    if (esi != word554) goto at776B43;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x213);  // LIBCRT_unmatched_00bf6713
at776B43:
    eax = entry - 0x4FC;
    word5B8 = eax;
    ecx = entry - 0x524;
    word5BC = ecx;
    ecx = entry - 0x510;
    ebx = esi + 8;
    enter(c, entry - 0x5BC, game::exe::fn::mission::firstPair, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x232);  // LuaObject_IterateFirst
    edx = entry - 0x524;
    word5B8 = edx;
    ecx = entry - 0x510;
    enter(c, entry - 0x5B8, game::exe::fn::mission::pairsOver, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x246);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at776D30;
    edi = edi;
at776B80:
    ecx = entry - 0x4FC;
    enter(c, entry - 0x5B4, game::exe::fn::lua::text, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x25C);  // LuaObject_GetString
    word59C = eax;
    eax -= word594;
    if (memory<u8>(eax + 0x3F) != 0x31u) goto at776CF8;
    word544 = ebp;
    word540 = ebp;
    word53C = ebp;
    word538 = ebp;
    esi = memory<u32>(ebx + 4);
    ecx = memory<u32>(esi + 4);
    eax = entry - 0x544;
    word5B8 = eax;
    word5BC = ecx;
    word5C0 = esi;
    ecx = ebx;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x5C0, game::exe::fn::text::allocateNetworkName, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x29A);
    word5B8 = 1;
    ecx = ebx;
    edi = eax;
    enter(c, entry - 0x5B8, game::exe::fn::text::growNetworkNames, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x2A5);
    memory<u32>(esi + 4) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
    eax = memory<u32>(ebx + 4);
    esi = memory<u32>(eax + 4);
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (!zero) goto at776BF4;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x2C4);  // LIBCRT_unmatched_00bf6713
at776BF4:
    if (esi != memory<u32>(ebx + 4)) goto at776BFE;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x2CE);  // LIBCRT_unmatched_00bf6713
at776BFE:
    ebp = 0;
    word5A4 = ebp;
    word5A0 = ebp;
    edi = ebp + 0x3F;
    goto at776C10;
at776C10:
    edx = word59C;
    if (memory<u8>(edx + ebp) != 0x31u) goto at776C30;
    eax = 1;
    edx = 0;
    ecx = edi;
    enter(c, entry - 0x5B4, game::exe::fn::other::fn_BF9640, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x2F8);
    { const u32 left = word5A4, right = eax, result = u32(left + right); word5A4 = result; carry = result < left; }
    word5A0 = word5A0 + edx + u32(carry);
at776C30:
    edi -= 1;
    ebp += 1;
    if (s32(edi) > -1) goto at776C10;
    ecx = entry - 0x524;
    enter(c, entry - 0x5B4, game::exe::fn::lua::text, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x317);  // LuaObject_GetString
    ebp = eax;
    { const u32 result = u32(ebp); zero = result == 0; }
    word59C = ebp;
    if (zero) goto at776C63;
    edx = eax + 1;
at776C54:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at776C54;
    eax -= edx;
    edi = eax;
    goto at776C65;
at776C63:
    edi = 0;
at776C65:
    ecx = memory<u32>(esi + 8);
    if (edi == ecx) goto at776CD3;
    if (edi != 0) goto at776C94;
    eax = memory<u32>(esi + 0xC);
    if (eax == 0) goto at776C8A;
    word5B8 = 1;
    ecx += 1;
    word5BC = ecx;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x353);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x35A);  // SizedStoragePool_ReturnBlock
at776C8A:
    eax = 0;
    memory<u32>(esi + 0xC) = eax;
    memory<u32>(esi + 8) = eax;
    goto at776CD3;
at776C94:
    ebp = edi + 1;
    enter(c, entry - 0x5B4, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x36C);  // SizedStoragePool_GetSingleton
    word5B8 = 1;
    word5BC = ebp;
    ecx = eax;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x376);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(esi + 8);
    ebp = eax;
    eax = memory<u32>(esi + 0xC);
    if (eax == 0) goto at776CC5;
    word5B8 = 1;
    ecx += 1;
    word5BC = ecx;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x38E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x395);  // SizedStoragePool_ReturnBlock
at776CC5:
    memory<u32>(esi + 0xC) = ebp;
    memory<u32>(esi + 8) = edi;
    memory<u8>(edi + ebp) = u8(0);
    ebp = word59C;
at776CD3:
    eax = memory<u32>(esi + 0xC);
    if (eax == 0) goto at776CE8;
    ecx = memory<u32>(esi + 8);
    word5B8 = ecx;
    word5BC = ebp;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x3B5);  // _memcpy
at776CE8:
    eax = word5A4;
    ecx = word5A0;
    memory<u32>(esi + 0x10) = eax;
    memory<u32>(esi + 0x14) = ecx;
    ebp = 0;
at776CF8:
    edx = entry - 0x4FC;
    word5B8 = edx;
    eax = entry - 0x524;
    word5BC = eax;
    ecx = entry - 0x510;
    enter(c, entry - 0x5BC, game::exe::fn::mission::nextPair, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x3E4);  // LuaObject_IterateNext
    ecx = entry - 0x524;
    word5B8 = ecx;
    ecx = entry - 0x510;
    enter(c, entry - 0x5B8, game::exe::fn::mission::pairsOver, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x3F8);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto at776B80;
at776D30:
    eax = word594;
    eax += 1;
    { const u32 left = eax, right = 0x40u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word594 = eax;
    if (less) goto at776AA1;
    ecx = entry - 0x57C;
    enter(c, entry - 0x5B4, game::exe::fn::other::fn_76E990, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x41D);
    word578 = eax;
    word574 = ebp;
    eax = word554;
    esi = memory<u32>(eax);
    part<u8>(word4, 0) = u8(0xAu);
    word580 = esi;
at776D67:
    if (esi == eax) goto at777032;
    if (memory<u32>(esi + 0x10) <= 1) goto at776FCA;
    word594 = ebp;
    word590 = ebp;
    word59C = ebp;
    word598 = ebp;
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (!zero) goto at776D9A;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x46A);  // LIBCRT_unmatched_00bf6713
at776D9A:
    eax = memory<u32>(esi + 0xC);
    edi = memory<u32>(eax);
    if (edi != eax) goto at776DA8;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x478);  // LIBCRT_unmatched_00bf6713
at776DA8:
    ebx = edi + 8;
    edx = entry - 0x594;
    if (edx == ebx) goto at776DD9;
    eax = memory<u32>(ebx);
    word5B8 = 1;
    word5BC = eax;
    ecx = edx;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x48F);  // NativeString_Resize
    if (memory<u32>(ebx) == ebp) goto at776DD9;
    eax = word594;
    ecx = memory<u32>(ebx + 4);
    edx = word590;
    word5B8 = eax;
    word5BC = ecx;
    word5C0 = edx;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x4A6);  // _memcpy
at776DD9:
    if (edi != memory<u32>(esi + 0xC)) goto at776DE3;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x4B3);  // LIBCRT_unmatched_00bf6713
at776DE3:
    { const u32 left = edi, right = memory<u32>(esi + 0xC), result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(edi + 0x10);
    ecx = memory<u32>(edi + 0x14);
    word5A4 = eax;
    word5A0 = ecx;
    if (!zero) goto at776DFB;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x4CB);  // LIBCRT_unmatched_00bf6713
at776DFB:
    ebx = memory<u32>(edi);
    if (ebx != memory<u32>(esi + 0xC)) goto at776E07;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x4D7);  // LIBCRT_unmatched_00bf6713
at776E07:
    edi = ebx + 8;
    edx = entry - 0x59C;
    if (edx == edi) goto at776E38;
    eax = memory<u32>(edi);
    word5B8 = 1;
    word5BC = eax;
    ecx = edx;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x4EE);  // NativeString_Resize
    if (memory<u32>(edi) == ebp) goto at776E38;
    eax = word59C;
    ecx = memory<u32>(edi + 4);
    edx = word598;
    word5B8 = eax;
    word5BC = ecx;
    word5C0 = edx;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x505);  // _memcpy
at776E38:
    if (ebx != memory<u32>(esi + 0xC)) goto at776E42;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x512);  // LIBCRT_unmatched_00bf6713
at776E42:
    eax = memory<u32>(ebx + 0x14);
    edx = word5A0;
    { const u32 left = edx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    ecx = memory<u32>(ebx + 0x10);
    word560 = ecx;
    word55C = eax;
    if (carry) goto at776E6C;
    if (!carry && !zero) goto at776E60;
    if (word5A4 <= ecx) goto at776E6C;
at776E60:
    esi = word5A4;
    { const u32 left = esi, right = ecx, result = u32(left - right); esi = result; carry = left < right; }
    edi = edx;
    edi = edi - eax - u32(carry);
    goto at776E76;
at776E6C:
    esi = ecx;
    { const u32 left = esi, right = word5A4, result = u32(left - right); esi = result; carry = left < right; }
    edi = eax;
    edi = edi - edx - u32(carry);
at776E76:
    eax = 0;
    word570 = eax;
    word56C = eax;
    word568 = eax;
    word564 = eax;
    eax = word578;
    edx = memory<u32>(eax + 4);
    ebx = eax + 4;
    ecx = entry - 0x570;
    word5B8 = ecx;
    word5BC = edx;
    word5C0 = eax;
    ecx = entry - 0x57C;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x5C0, game::exe::fn::text::allocateNetworkName, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x57A);
    word5B8 = 1;
    ecx = entry - 0x57C;
    ebp = eax;
    enter(c, entry - 0x5B8, game::exe::fn::text::growNetworkNames, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x587);
    memory<u32>(ebx) = ebp;
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax) = ebp;
    eax = word578;
    ebp = memory<u32>(eax + 4);
    { const u32 left = ebp, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (!zero) goto at776EE1;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x5A6);  // LIBCRT_unmatched_00bf6713
    if (ebp != word578) goto at776EE1;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x5B1);  // LIBCRT_unmatched_00bf6713
at776EE1:
    ebx = word5A4;
    eax = esi;
    esi &= word58C;
    ecx = edi;
    ecx &= word5A0;
    edi &= word588;
    eax &= ebx;
    ebp += 8;
    if (eax != esi) goto at776F3D;
    if (ecx != edi) goto at776F3D;
    eax = entry - 0x594;
    if (ebp == eax) goto at776F31;
    esi = word594;
    word5B8 = 1;
    word5BC = esi;
    ecx = ebp;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x5E8);  // NativeString_Resize
    if (esi == 0) goto at776F31;
    eax = memory<u32>(ebp);
    ecx = word590;
    edx = memory<u32>(ebp + 4);
    word5B8 = eax;
    word5BC = ecx;
    word5C0 = edx;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x5FE);  // _memcpy
at776F31:
    eax = word5A0;
    memory<u32>(ebp + 8) = ebx;
    memory<u32>(ebp + 0xC) = eax;
    goto at776F7A;
at776F3D:
    ecx = entry - 0x59C;
    if (ebp == ecx) goto at776F6C;
    esi = word59C;
    word5B8 = 1;
    word5BC = esi;
    ecx = ebp;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x623);  // NativeString_Resize
    if (esi == 0) goto at776F6C;
    eax = memory<u32>(ebp);
    edx = word598;
    word5B8 = eax;
    eax = memory<u32>(ebp + 4);
    word5BC = edx;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x639);  // _memcpy
at776F6C:
    ecx = word560;
    edx = word55C;
    memory<u32>(ebp + 8) = ecx;
    memory<u32>(ebp + 0xC) = edx;
at776F7A:
    ecx = word598;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto at776FA1;
    eax = word59C;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x66A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x671);  // SizedStoragePool_ReturnBlock
at776FA1:
    eax = word590;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto at77700E;
    ecx = word594;
    word5B8 = 1;
    ecx += 1;
    word5BC = ecx;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x691);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x698);  // SizedStoragePool_ReturnBlock
    goto at77700E;
at776FCA:
    if (esi != eax) goto at776FD3;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x6A3);  // LIBCRT_unmatched_00bf6713
at776FD3:
    edx = memory<u32>(esi + 0xC);
    ebx = memory<u32>(edx);
    if (ebx != edx) goto at776FE1;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x6B1);  // LIBCRT_unmatched_00bf6713
at776FE1:
    eax = word578;
    ecx = memory<u32>(eax + 4);
    edi = eax + 4;
    ebx += 8;
    word5B8 = ebx;
    word5BC = ecx;
    word5C0 = eax;
    ecx = entry - 0x57C;
    enter(c, entry - 0x5C0, game::exe::fn::text::allocateNetworkName, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x6CA);
    word5B8 = 1;
    ecx = entry - 0x57C;
    esi = eax;
    enter(c, entry - 0x5B8, game::exe::fn::text::growNetworkNames, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x6D7);
    memory<u32>(edi) = esi;
    edx = memory<u32>(esi + 4);
    memory<u32>(edx) = esi;
at77700E:
    eax = word554;
    esi = word580;
    if (esi != eax) goto at777023;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x6EF);  // LIBCRT_unmatched_00bf6713
    eax = word554;
at777023:
    ecx = memory<u32>(esi);
    word580 = ecx;
    esi = ecx;
    ebp = 0;
    goto at776D67;
at777032:
    ecx = entry - 0x57C;
    enter(c, entry - 0x5B4, game::exe::fn::other::STL_List_Sort_007765a0, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x70B);  // STL_List_Sort_007765a0
    ecx = entry - 0x57C;
    enter(c, entry - 0x5B4, game::exe::fn::network::fn_774280, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x714);
    word5B8 = 1;
    word5BC = ebp;
    ecx = entry - 0x59C;
    word59C = ebp;
    word598 = ebp;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x728);  // NativeString_Resize
    eax = word598;
    if (eax == ebp) goto at777076;
    edx = word59C;
    edx += 1;
    word5B8 = edx;
    word5BC = game::exe::var::strings::empty;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x743);  // _memcpy
at777076:
    word54C = ebp;
    word548 = ebp;
    { const u32 left = word574, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xFu);
    if (zero) goto at777589;
    eax = word578;
    esi = arg1;
    edi = memory<u32>(eax);
    esi += 0x32u;
    eax = esi;
    word530 = edi;
    word594 = ebp;
    word590 = ebp;
    edx = eax + 1;
at7770B4:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at7770B4;
    eax -= edx;
    word5B8 = 1;
    word5BC = eax;
    ecx = entry - 0x594;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x79B);  // NativeString_Resize
    ebx = word590;
    if (ebx == ebp) goto at7770E5;
    ecx = word594;
    ecx += 1;
    word5B8 = ecx;
    word5BC = esi;
    word5C0 = ebx;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x7B2);  // _memcpy
at7770E5:
    word5B8 = 1;
    word5BC = 1;
    ecx = entry - 0x5A4;
    part<u8>(word4, 0) = u8(0x10u);
    word5A4 = ebp;
    word5A0 = ebp;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x7D2);  // NativeString_Resize
    esi = word5A0;
    if (esi == ebp) goto at777120;
    edx = word5A4;
    edx += 1;
    word5B8 = edx;
    word5BC = game::exe::var::rdata::rdata_CE7890;
    word5C0 = esi;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x7ED);  // _memcpy
at777120:
    { const u32 left = edi, right = word578, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x11u);
    if (!zero) goto at777133;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x803);  // LIBCRT_unmatched_00bf6713
at777133:
    eax = edi + 8;
    word5B8 = eax;
    edx = game::exe::var::text::globals_D03D60;  // "globals."
    ecx = entry - 0x544;
    enter(c, entry - 0x5B8, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x815);  // NativeString_ConstructPrefixedHeader
    ecx = entry - 0x5A4;
    word5B8 = ecx;
    edx = entry - 0x52C;
    word5BC = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x12u);
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x831);  // NativeString_Concat
    ecx = entry - 0x594;
    word5B8 = ecx;
    edx = entry - 0x560;
    word5BC = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x13u);
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x84A);  // NativeString_Concat
    eax = word528;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x15u);
    if (zero) goto at7771A7;
    ecx = word52C;
    word5B8 = 1;
    ecx += 1;
    word5BC = ecx;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x870);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x877);  // SizedStoragePool_ReturnBlock
at7771A7:
    ecx = word540;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x16u);
    if (zero) goto at7771CE;
    eax = word544;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x897);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x89E);  // SizedStoragePool_ReturnBlock
at7771CE:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x17u);
    if (zero) goto at7771F1;
    eax = word5A4;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = esi;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x8BA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x8C1);  // SizedStoragePool_ReturnBlock
at7771F1:
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x18u);
    if (zero) goto at777214;
    eax = word594;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ebx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x8DD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x8E4);  // SizedStoragePool_ReturnBlock
at777214:
    eax = entry - 0x560;
    word5B8 = eax;
    ecx = entry - 0x54C;
    word5BC = ecx;
    ecx = memory<u32>(game::exe::var::mission::translator);
    enter(c, entry - 0x5BC, game::exe::fn::mission::translate, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x8F9);  // Localization_ResolveKeyList
    eax = word55C;
    if (eax != ebp) goto at777236;
    eax = game::exe::var::data::data_F1B03C;
at777236:
    word5B8 = eax;
    ecx = entry - 0x584;
    enter(c, entry - 0x5B8, game::exe::fn::other::BSP_WideString_ConstructFromCString, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x910);  // WideString_ConstructFromCString
    word5B8 = ebp;
    edx = entry - 0x584;
    word5BC = edx;
    ecx = entry - 0x54C;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_WideString_MatchesAt, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x91F);  // WideString_MatchesAt
    ecx = word580;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    setLow(ebx, u8(eax));
    if (zero) goto at777271;
    eax = word584;
    word5B8 = 1;
    eax = eax + eax + 2;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x93A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x941);  // SizedStoragePool_ReturnBlock
at777271:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    word5B8 = 1;
    if (zero) goto at777444;
    word5BC = 0xCu;
    ecx = entry - 0x5A4;
    word5A4 = ebp;
    word5A0 = ebp;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x95E);  // NativeString_Resize
    eax = word5A0;
    if (eax == ebp) goto at7772AC;
    ecx = word5A4;
    ecx += 1;
    word5B8 = ecx;
    word5BC = game::exe::var::text::english_D03D50;  // "_english|.,|"
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x979);  // _memcpy
at7772AC:
    word5B8 = 1;
    word5BC = 8;
    ecx = entry - 0x594;
    part<u8>(word4, 0) = u8(0x19u);
    word594 = ebp;
    word590 = ebp;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x999);  // NativeString_Resize
    edi = word590;
    if (edi == ebp) goto at7772E7;
    edx = word594;
    edx += 1;
    word5B8 = edx;
    word5BC = game::exe::var::text::globals_D03D60;  // "globals."
    word5C0 = edi;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x9B4);  // _memcpy
at7772E7:
    eax = entry - 0x594;
    word5B8 = eax;
    ecx = entry - 0x570;
    word5BC = ecx;
    ecx = entry - 0x59C;
    part<u8>(word4, 0) = u8(0x1Au);
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x9D2);  // NativeString_Concat
    esi = eax;
    edx = word530;
    { const u32 left = edx, right = word578, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Bu);
    if (!zero) goto at77731E;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0x9EE);  // LIBCRT_unmatched_00bf6713
at77731E:
    eax = word530;
    eax += 8;
    word5B8 = eax;
    eax = entry - 0x58C;
    word5BC = eax;
    ecx = esi;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xA05);  // NativeString_Concat
    ecx = entry - 0x5A4;
    word5B8 = ecx;
    edx = entry - 0x584;
    setLow(ebx, 0x1Cu);
    word5BC = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xA1F);  // NativeString_Concat
    esi = eax;
    eax = entry - 0x59C;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Du);
    if (zero) goto at777389;
    eax = memory<u32>(esi);
    word5B8 = 1;
    word5BC = eax;
    ecx = entry - 0x59C;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xA3F);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto at777389;
    ecx = word59C;
    edx = memory<u32>(esi + 4);
    eax = word598;
    word5B8 = ecx;
    word5BC = edx;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xA56);  // _memcpy
at777389:
    ecx = word580;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at7773AF;
    eax = word584;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xA78);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xA7F);  // SizedStoragePool_ReturnBlock
at7773AF:
    ecx = word588;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Bu);
    if (zero) goto at7773D6;
    eax = word58C;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xA9F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xAA6);  // SizedStoragePool_ReturnBlock
at7773D6:
    ecx = word56C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Au);
    if (zero) goto at7773FD;
    eax = word570;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xAC6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xACD);  // SizedStoragePool_ReturnBlock
at7773FD:
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x19u);
    if (zero) goto at777420;
    eax = word594;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = edi;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xAE9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xAF0);  // SizedStoragePool_ReturnBlock
at777420:
    ecx = word5A0;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x18u);
    if (zero) goto at777550;
    eax = word5A4;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ecx;
    goto at777544;
at777444:
    word5BC = 4;
    ecx = entry - 0x58C;
    word58C = ebp;
    word588 = ebp;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xB27);  // NativeString_Resize
    ebx = word588;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = word58C;
    if (zero) goto at777475;
    ecx = edi + 1;
    word5B8 = ecx;
    word5BC = game::exe::var::rdata::rdata_D03D48;  // "|.,|"
    word5C0 = ebx;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xB42);  // _memcpy
at777475:
    edx = entry - 0x560;
    word5B8 = edx;
    eax = entry - 0x584;
    word5BC = eax;
    ecx = entry - 0x59C;
    part<u8>(word4, 0) = u8(0x1Eu);
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xB60);  // NativeString_Concat
    ecx = entry - 0x58C;
    word5B8 = ecx;
    edx = entry - 0x570;
    word5BC = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x1Fu);
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xB79);  // NativeString_Concat
    esi = eax;
    eax = entry - 0x59C;
    { const u32 left = eax, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x20u);
    if (zero) goto at7774E3;
    eax = memory<u32>(esi);
    word5B8 = 1;
    word5BC = eax;
    ecx = entry - 0x59C;
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xB99);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto at7774E3;
    ecx = word59C;
    edx = memory<u32>(esi + 4);
    eax = word598;
    word5B8 = ecx;
    word5BC = edx;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xBB0);  // _memcpy
at7774E3:
    ecx = word56C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Fu);
    if (zero) goto at77750A;
    eax = word570;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xBD3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xBDA);  // SizedStoragePool_ReturnBlock
at77750A:
    ecx = word580;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Eu);
    if (zero) goto at777531;
    eax = word584;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xBFA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xC01);  // SizedStoragePool_ReturnBlock
at777531:
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x18u);
    if (zero) goto at777550;
    word5B8 = 1;
    eax = edi + 1;
    word5BC = eax;
    word5C0 = ebx;
at777544:
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xC19);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xC20);  // SizedStoragePool_ReturnBlock
at777550:
    ecx = word530;
    if (ecx != word578) goto at777562;
    enter(c, entry - 0x5B4, game::exe::fn::crt::invalidParameter, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xC32);  // LIBCRT_unmatched_00bf6713
at777562:
    ecx = word55C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xFu);
    if (zero) goto at777589;
    eax = word560;
    word5B8 = 1;
    eax += 1;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xC52);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xC59);  // SizedStoragePool_ReturnBlock
at777589:
    edx = word59C;
    edx += u32(-4);
    word5B8 = edx;
    word5BC = ebp;
    eax = entry - 0x570;
    word5C0 = eax;
    ecx = entry - 0x59C;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xC70);  // NativeString_Substring
    edi = arg3;
    ecx = memory<u32>(game::exe::var::mission::translator);
    word5B8 = eax;
    word5BC = edi;
    part<u8>(word4, 0) = u8(0x21u);
    enter(c, entry - 0x5BC, game::exe::fn::mission::translate, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xC8C);  // Localization_ResolveKeyList
    eax = word56C;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xFu);
    if (zero) goto at7775E3;
    ecx = word570;
    word5B8 = 1;
    ecx += 1;
    word5BC = ecx;
    word5C0 = eax;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xCAC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xCB3);  // SizedStoragePool_ReturnBlock
at7775E3:
    if (memory<u32>(edi) <= 0x64u) goto at777711;
    esi = game::exe::var::rdata::rdata_CF3F98;  // "..."
    eax = esi;
    word5A4 = ebp;
    word5A0 = ebp;
    edx = eax + 1;
    edi = edi;
at777600:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at777600;
    eax -= edx;
    word5B8 = 1;
    word5BC = eax;
    ecx = entry - 0x5A4;
    enter(c, entry - 0x5BC, game::exe::fn::menu::resizeWide, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xCE7);  // WideString_Resize
    ecx = word5A0;
    if (ecx == ebp) goto at777632;
at777620:
    setWord(eax, memory<u8>(esi));
    memory<u16>(ecx) = u16(u16(eax));
    ecx += 2;
    esi += 1;
    if (u16(eax) != u16(ebp)) goto at777620;
at777632:
    word5B8 = 0x5Au;
    word5BC = ebp;
    ecx = entry - 0x544;
    word5C0 = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0x22u);
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_WideString_Substring, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xD19);  // WideString_Substring
    edx = entry - 0x5A4;
    word5B8 = edx;
    ecx = entry - 0x570;
    word5BC = ecx;
    setLow(ebx, 0x23u);
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5BC, game::exe::fn::other::BSP_WideString_Concat, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xD33);  // WideString_Concat
    esi = eax;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x24u);
    if (zero) goto at777698;
    eax = memory<u32>(esi);
    word5B8 = 1;
    word5BC = eax;
    ecx = edi;
    enter(c, entry - 0x5BC, game::exe::fn::menu::resizeWide, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xD4D);  // WideString_Resize
    if (memory<u32>(esi) == ebp) goto at777698;
    esi = memory<u32>(esi + 4);
    ecx = memory<u32>(edi + 4);
at777687:
    eax = memory<u16>(esi);
    memory<u16>(ecx) = u16(u16(eax));
    esi += 2;
    ecx += 2;
    if (u16(eax) != u16(ebp)) goto at777687;
at777698:
    ecx = word56C;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at7776BF;
    eax = word570;
    word5B8 = 1;
    eax = eax + eax + 2;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xD88);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xD8F);  // SizedStoragePool_ReturnBlock
at7776BF:
    ecx = word540;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x22u);
    if (zero) goto at7776E7;
    eax = word544;
    word5B8 = 1;
    eax = eax + eax + 2;
    word5BC = eax;
    word5C0 = ecx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xDB0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xDB7);  // SizedStoragePool_ReturnBlock
at7776E7:
    { const u32 left = word5A0, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xFu);
    if (zero) goto at777711;
    eax = word5A4;
    edx = word5A0;
    word5B8 = 1;
    eax = eax + eax + 2;
    word5BC = eax;
    word5C0 = edx;
    enter(c, entry - 0x5C0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xDDA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5C0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xDE1);  // SizedStoragePool_ReturnBlock
at777711:
    ecx = word548;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = word5B4;
    part<u8>(word4, 0) = u8(0xEu);
    ebx = word5B0;
    if (zero) goto at77773B;
    eax = word54C;
    word5B0 = 1;
    eax = eax + eax + 2;
    word5B4 = eax;
    word5B8 = ecx;
    enter(c, entry - 0x5B8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE04);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5B8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE0B);  // SizedStoragePool_ReturnBlock
at77773B:
    ecx = word598;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto at777762;
    eax = word59C;
    word5B0 = 1;
    eax += 1;
    word5B4 = eax;
    word5B8 = ecx;
    enter(c, entry - 0x5B8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE2B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x5B8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE32);  // SizedStoragePool_ReturnBlock
at777762:
    ecx = entry - 0x57C;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x5AC, game::exe::fn::text::clearNetworkNames, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE43);
    eax = word578;
    word5B0 = eax;
    enter(c, entry - 0x5B0, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE4D);  // _free
    ecx = entry - 0x558;
    word578 = ebp;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x5AC, game::exe::fn::network::fn_776540, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE65);
    ecx = word554;
    word5B0 = ecx;
    enter(c, entry - 0x5B0, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE6F);  // _free
    ecx = entry - 0x4FC;
    word554 = ebp;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x5AC, game::exe::fn::lua::end, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE8A);  // LuaObject_Destruct
    ecx = entry - 0x524;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x5AC, game::exe::fn::lua::end, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xE9E);  // LuaObject_Destruct
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x5AC, game::exe::fn::lua::end, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xEB2);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x5AC, game::exe::fn::mission::endScripts, game::exe::fn::network::BSP_SessionHostInfo_CheckDlc + 0xEC9);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    esi = word5AC;
    ebp = word5A8;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_SessionHostInfo_CheckDlc), "auto_network", "SessionHostInfo_CheckDlc", enter_776930},
};
const bool installed = install(rows);
}  // namespace
}
