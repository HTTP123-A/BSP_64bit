// lanec6_plain.cpp - laneC6 17.12: lane C functions in their plain form (autocpp/plain.py, written from the machine code), where the typed text
// differs from the exe and the function is not worth a hand rewrite (debug text). One variable per register and stack word, calls where the game puts them.
// A2F6F0 AiGroup_DescribeDebug: the typed text (lanec_ai/xaia2f6f0_lc1g_01.cpp) took a 142-byte pool block twice where the exe takes it once.
#include "own/auto/plain_support.h"
#include "own/exe/addresses.h"

namespace game::lanec6_plain {
namespace {
using x32::Cpu;
// A2F6F0
void enter_A2F6F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C);
    u32 &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC);
    u32 &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC);
    u32 &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC);
    u32 &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8), &wordDC = memory<u32>(entry - 0xDC);
    u32 &wordE0 = memory<u32>(entry - 0xE0), &wordE4 = memory<u32>(entry - 0xE4), &wordE8 = memory<u32>(entry - 0xE8), &wordEC = memory<u32>(entry - 0xEC);
    u32 &wordF0 = memory<u32>(entry - 0xF0), &wordF4 = memory<u32>(entry - 0xF4), &wordF8 = memory<u32>(entry - 0xF8), &wordFC = memory<u32>(entry - 0xFC);
    u32 &word100 = memory<u32>(entry - 0x100), &word104 = memory<u32>(entry - 0x104), &word108 = memory<u32>(entry - 0x108), &word10C = memory<u32>(entry - 0x10C);
    u32 &word110 = memory<u32>(entry - 0x110), &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118), &word11C = memory<u32>(entry - 0x11C);
    u32 &word120 = memory<u32>(entry - 0x120), &word124 = memory<u32>(entry - 0x124), &word128 = memory<u32>(entry - 0x128), &word12C = memory<u32>(entry - 0x12C);
    u32 &word130 = memory<u32>(entry - 0x130), &word134 = memory<u32>(entry - 0x134), &word13C = memory<u32>(entry - 0x13C), &word140 = memory<u32>(entry - 0x140);
    u32 &word144 = memory<u32>(entry - 0x144), &word148 = memory<u32>(entry - 0x148), &word14C = memory<u32>(entry - 0x14C), &word150 = memory<u32>(entry - 0x150);
    u32 &word158 = memory<u32>(entry - 0x158), &word15C = memory<u32>(entry - 0x15C), &word160 = memory<u32>(entry - 0x160), &word164 = memory<u32>(entry - 0x164);
    u32 &word168 = memory<u32>(entry - 0x168), &word16C = memory<u32>(entry - 0x16C), &word170 = memory<u32>(entry - 0x170), &word174 = memory<u32>(entry - 0x174);
    u32 &word178 = memory<u32>(entry - 0x178), &word17C = memory<u32>(entry - 0x17C), &word180 = memory<u32>(entry - 0x180), &word184 = memory<u32>(entry - 0x184);
    u32 &word188 = memory<u32>(entry - 0x188), &word18C = memory<u32>(entry - 0x18C), &word190 = memory<u32>(entry - 0x190), &word194 = memory<u32>(entry - 0x194);
    u32 &word198 = memory<u32>(entry - 0x198), &word19C = memory<u32>(entry - 0x19C), &word1A0 = memory<u32>(entry - 0x1A0), &word1A4 = memory<u32>(entry - 0x1A4);
    u32 &word1A8 = memory<u32>(entry - 0x1A8), &word1AC = memory<u32>(entry - 0x1AC), &word1B0 = memory<u32>(entry - 0x1B0), &word1B4 = memory<u32>(entry - 0x1B4);
    u32 &word1B8 = memory<u32>(entry - 0x1B8), &word1BC = memory<u32>(entry - 0x1BC), &word1C0 = memory<u32>(entry - 0x1C0), &word1C4 = memory<u32>(entry - 0x1C4);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::AiGroup_DescribeDebug_Unwind;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1A4 = ebx;
    word1A8 = ebp;
    word1AC = esi;
    word1B0 = edi;
    ebx = 0;
    edi = ecx;
    word198 = ebx;
    word1B4 = 1;
    word1B8 = 0x11u;
    ecx = entry - 0x17C;
    word194 = edi;
    word4 = ebx;
    memory<u8>(edi + 0x565C) = u8(2);
    word17C = ebx;
    word178 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x4E);  // NativeString_Resize
    eax = word178;
    if (eax == ebx) goto atA2F75C;
    ecx = word17C;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::text::objectiveMembers_D2314C;  // "objectiveMembers:"
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x69);  // _memcpy
atA2F75C:
    ecx = entry - 0x138;
    word4 = 1;
    enter(c, entry - 0x1B0, game::exe::fn::other::fn_4C1630, game::exe::fn::ai::AiGroup_DescribeDebug + 0x80);
    word134 = eax;
    word130 = ebx;
    eax = memory<u32>(edi + 0x5638);
    edx = entry - 0x138;
    word1B4 = edx;
    word1B8 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_AiGroup_CollectMembersInWorldSet, game::exe::fn::ai::AiGroup_DescribeDebug + 0xA6);  // AiGroup_CollectMembersInWorldSet
    if (word130 != ebx) goto atA2F811;
    word1B4 = game::exe::var::rdata::rdata_D23148;
    ecx = entry - 0x1A0;
    enter(c, entry - 0x1B4, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::AiGroup_DescribeDebug + 0xBD);  // NativeString_Assign
    esi = word1A0;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word19C;
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atA2F7E9;
    edi = word17C;
    word1B4 = 1;
    ecx = esi + edi;
    word1B8 = ecx;
    ecx = entry - 0x17C;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0xE4);  // NativeString_Resize
    edx = word178;
    word1B4 = esi;
    edi += edx;
    word1B8 = ebp;
    word1BC = edi;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0xF2);  // _memcpy
    edi = word194;
atA2F7E9:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atA2F8EA;
    word1B4 = 1;
    esi += 1;
    word1B8 = esi;
    word1BC = ebp;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x115);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x11C);  // SizedStoragePool_ReturnBlock
    goto atA2F8EA;
atA2F811:
    eax = word134;
    ebp = memory<u32>(eax);
    esi = entry - 0x138;
    word1A0 = esi;
atA2F81F:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = word134;
    word19C = ebp;
    if (zero) goto atA2F833;
    ecx = entry - 0x138;
    if (esi == ecx) goto atA2F838;
atA2F833:
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x148);  // LIBCRT_unmatched_00bf6713
atA2F838:
    if (ebp == edi) goto atA2F8E6;
    if (esi != ebx) goto atA2F849;
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x159);  // LIBCRT_unmatched_00bf6713
atA2F849:
    if (ebp != memory<u32>(esi + 4)) goto atA2F853;
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x163);  // LIBCRT_unmatched_00bf6713
atA2F853:
    eax = memory<u32>(ebp + 8);
    eax += 0x154u;
    word1B4 = eax;
    edx = game::exe::var::rdata::rdata_CE3A90;
    ecx = entry - 0x174;
    enter(c, entry - 0x1B4, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::ai::AiGroup_DescribeDebug + 0x17A);  // NativeString_ConstructPrefixedHeader
    edi = eax;
    esi = memory<u32>(edi);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto atA2F8A5;
    ebp = word17C;
    word1B4 = 1;
    edx = esi + ebp;
    word1B8 = edx;
    ecx = entry - 0x17C;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x19D);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    ecx = word178;
    word1B4 = esi;
    word1B8 = eax;
    ebp += ecx;
    word1BC = ebp;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1AE);  // _memcpy
    ebp = word19C;
atA2F8A5:
    ecx = word170;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atA2F8CC;
    eax = word174;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1D5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1DC);  // SizedStoragePool_ReturnBlock
atA2F8CC:
    edx = word1A0;
    if (ebp != memory<u32>(edx + 4)) goto atA2F8DA;
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1EA);  // LIBCRT_unmatched_00bf6713
atA2F8DA:
    ebp = memory<u32>(ebp);
    esi = word1A0;
    goto atA2F81F;
atA2F8E6:
    edi = word194;
atA2F8EA:
    word1B4 = 1;
    word1B8 = 0xAu;
    ecx = entry - 0x16C;
    word16C = ebx;
    word168 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x20F);  // NativeString_Resize
    eax = word168;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word16C;
    if (zero) goto atA2F91D;
    ecx = ebp + 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::text::unitTypes_D2313C;  // "unitTypes:"
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x22A);  // _memcpy
atA2F91D:
    ecx = entry - 0x154;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x1B0, game::exe::fn::other::fn_5827F0, game::exe::fn::ai::AiGroup_DescribeDebug + 0x23E);
    word150 = eax;
    memory<u8>(eax + 0x15) = u8(1);
    eax = word150;
    memory<u32>(eax + 4) = eax;
    eax = word150;
    memory<u32>(eax) = eax;
    eax = word150;
    memory<u32>(eax + 8) = eax;
    word14C = ebx;
    edx = entry - 0x154;
    word1B4 = edx;
    ecx = edi;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x1B4, game::exe::fn::other::BSP_AiGroup_CountUnitTypes, game::exe::fn::ai::AiGroup_DescribeDebug + 0x272);  // AiGroup_CountUnitTypes
    if (word14C != ebx) goto atA2FAE1;
    word1B4 = 1;
    word1B8 = 2;
    ecx = entry - 0x1A0;
    word1A0 = ebx;
    word19C = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x291);  // NativeString_Resize
    edi = word19C;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = word1A0;
    if (zero) goto atA2F99F;
    eax = esi + 1;
    word1B4 = eax;
    word1B8 = game::exe::var::rdata::rdata_D23148;
    word1BC = edi;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x2AC);  // _memcpy
atA2F99F:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto atA2F9CB;
    word1B4 = 1;
    ecx = esi + ebp;
    word1B8 = ecx;
    ecx = entry - 0x16C;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x2CA);  // NativeString_Resize
    edx = word168;
    word1B4 = esi;
    ebp += edx;
    word1B8 = edi;
    word1BC = ebp;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x2D8);  // _memcpy
atA2F9CB:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto atA2F9EA;
    word1B4 = 1;
    eax = esi + 1;
    word1B8 = eax;
    word1BC = edi;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x2F3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x2FA);  // SizedStoragePool_ReturnBlock
atA2F9EA:
    eax = arg1;
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = ebx;
    word1B4 = 1;
    word1B8 = 1;
    ecx = entry - 0x1A0;
    word198 = 1;
    word1A0 = ebx;
    word19C = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x323);  // NativeString_Resize
    eax = word19C;
    if (eax == ebx) goto atA2FA31;
    ecx = word1A0;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::rdata::rdata_CE4390;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x33E);  // _memcpy
atA2FA31:
    esi = word194;
    { const u32 left = memory<u32>(esi + 0x5654), right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xEu);
    word1B4 = 1;
    if (zero) goto atA2FD76;
    word1B8 = 3;
    ecx = entry - 0x174;
    word174 = ebx;
    word170 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x36E);  // NativeString_Resize
    eax = word170;
    if (eax == ebx) goto atA2FA7C;
    edx = word174;
    edx += 1;
    word1B4 = edx;
    word1B8 = game::exe::var::rdata::rdata_D21D68;  // " : "
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x389);  // _memcpy
atA2FA7C:
    ecx = memory<u32>(esi + 0x5654);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x2C);
    edx = entry - 0x15C;
    word1B4 = edx;
    part<u8>(word4, 0) = u8(0xFu);
    word198 = 3;
    enter(c, entry - 0x1B4, eax, game::exe::fn::ai::AiGroup_DescribeDebug + 0x3AE);
    ecx = entry - 0x174;
    word1B4 = ecx;
    edx = entry - 0x44;
    word1B8 = edx;
    ecx = eax;
    word4 = 0x10u;
    word198 = 7;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0x3D5);  // NativeString_Concat
    word164 = eax;
    word4 = 0x11u;
    word198 = 0xFu;
    goto atA2FDC1;
atA2FAE1:
    eax = word150;
    edi = memory<u32>(eax);
    eax = entry - 0x154;
    ebp = eax;
    word1A0 = ebp;
    word19C = edi;
atA2FAF5:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    esi = word150;
    if (zero) goto atA2FB05;
    ecx = entry - 0x154;
    if (ebp == ecx) goto atA2FB0A;
atA2FB05:
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x41A);  // LIBCRT_unmatched_00bf6713
atA2FB0A:
    if (edi == esi) goto atA2F9EA;
    word1B4 = 1;
    word1B8 = 1;
    ecx = entry - 0x18C;
    word18C = ebx;
    word188 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x437);  // NativeString_Resize
    eax = word188;
    if (eax == ebx) goto atA2FB45;
    edx = word18C;
    edx += 1;
    word1B4 = edx;
    word1B8 = game::exe::var::rdata::rdata_CF00B0;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x452);  // _memcpy
atA2FB45:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (!zero) goto atA2FB56;
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x466);  // LIBCRT_unmatched_00bf6713
atA2FB56:
    if (edi != memory<u32>(ebp + 4)) goto atA2FB60;
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x470);  // LIBCRT_unmatched_00bf6713
atA2FB60:
    eax = memory<u32>(edi + 0xC);
    esi = memory<u32>(eax * 4 + game::exe::var::ship::categoryNamed);
    eax = esi;
    word184 = ebx;
    word180 = ebx;
    edx = eax + 1;
atA2FB77:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA2FB77;
    eax -= edx;
    word1B4 = 1;
    word1B8 = eax;
    ecx = entry - 0x184;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x49E);  // NativeString_Resize
    eax = word180;
    if (eax == ebx) goto atA2FBA8;
    ecx = word184;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = esi;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x4B5);  // _memcpy
atA2FBA8:
    word1B4 = 1;
    word1B8 = 1;
    ecx = entry - 0x164;
    part<u8>(word4, 0) = u8(9);
    word164 = ebx;
    word160 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x4D5);  // NativeString_Resize
    ebp = word160;
    if (ebp == ebx) goto atA2FBE3;
    edx = word164;
    edx += 1;
    word1B4 = edx;
    word1B8 = game::exe::var::rdata::rdata_CE3A90;
    word1BC = ebp;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x4F0);  // _memcpy
atA2FBE3:
    eax = entry - 0x184;
    word1B4 = eax;
    ecx = entry - 0x148;
    word1B8 = ecx;
    ecx = entry - 0x164;
    part<u8>(word4, 0) = u8(0xAu);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0x50E);  // NativeString_Concat
    edx = entry - 0x18C;
    word1B4 = edx;
    ecx = entry - 0x140;
    word1B8 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0x527);  // NativeString_Concat
    esi = eax;
    edx = word1A0;
    { const u32 left = edi, right = memory<u32>(edx + 4), result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (!zero) goto atA2FC2F;
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x53F);  // LIBCRT_unmatched_00bf6713
atA2FC2F:
    eax = memory<u32>(edi + 0x10);
    word1B4 = eax;
    ecx = entry - 0x174;
    word1B8 = ecx;
    ecx = esi;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::ai::AiGroup_DescribeDebug + 0x54F);  // NativeString_ConcatInt
    edi = eax;
    esi = memory<u32>(edi);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xDu);
    if (zero) goto atA2FC7A;
    ebp = word16C;
    word1B4 = 1;
    edx = esi + ebp;
    word1B8 = edx;
    ecx = entry - 0x16C;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x572);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    ecx = word168;
    word1B4 = esi;
    word1B8 = eax;
    ebp += ecx;
    word1BC = ebp;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x583);  // _memcpy
    ebp = word160;
atA2FC7A:
    ecx = word170;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (zero) goto atA2FCA1;
    eax = word174;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x5AA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x5B1);  // SizedStoragePool_ReturnBlock
atA2FCA1:
    ecx = word13C;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto atA2FCC8;
    eax = word140;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x5D1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x5D8);  // SizedStoragePool_ReturnBlock
atA2FCC8:
    ecx = word144;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto atA2FCEF;
    eax = word148;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x5F8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x5FF);  // SizedStoragePool_ReturnBlock
atA2FCEF:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(9);
    if (zero) goto atA2FD12;
    eax = word164;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ebp;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x61B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x622);  // SizedStoragePool_ReturnBlock
atA2FD12:
    ecx = word180;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto atA2FD39;
    eax = word184;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x642);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x649);  // SizedStoragePool_ReturnBlock
atA2FD39:
    eax = word188;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto atA2FD60;
    edx = word18C;
    word1B4 = 1;
    edx += 1;
    word1B8 = edx;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x669);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x670);  // SizedStoragePool_ReturnBlock
atA2FD60:
    ecx = entry - 0x1A0;
    enter(c, entry - 0x1B0, game::exe::fn::other::fn_57F4A0, game::exe::fn::ai::AiGroup_DescribeDebug + 0x679);
    edi = word19C;
    ebp = word1A0;
    goto atA2FAF5;
atA2FD76:
    word1B8 = ebx;
    ecx = entry - 0x140;
    word140 = ebx;
    word13C = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x698);  // NativeString_Resize
    eax = word13C;
    if (eax == ebx) goto atA2FDA6;
    ecx = word140;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::strings::empty;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x6B3);  // _memcpy
atA2FDA6:
    edx = entry - 0x140;
    word164 = edx;
    word4 = 0x12u;
    word198 = 0x11u;
atA2FDC1:
    word1B4 = 1;
    word1B8 = 1;
    ecx = entry - 0x148;
    word148 = ebx;
    word144 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x6E6);  // NativeString_Resize
    eax = word144;
    if (eax == ebx) goto atA2FDF4;
    ecx = word148;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::rdata::rdata_CE4390;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x701);  // _memcpy
atA2FDF4:
    word1B4 = 1;
    word1B8 = 1;
    ecx = entry - 0xF4;
    word4 = 0x13u;
    wordF4 = ebx;
    wordF0 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x72D);  // NativeString_Resize
    eax = wordF0;
    if (eax == ebx) goto atA2FE41;
    edx = wordF4;
    edx += 1;
    word1B4 = edx;
    word1B8 = game::exe::var::rdata::rdata_CE4390;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x74E);  // _memcpy
atA2FE41:
    word1B4 = 1;
    word1B8 = 3;
    ecx = entry - 0x114;
    part<u8>(word4, 0) = u8(0x14u);
    word114 = ebx;
    word110 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x777);  // NativeString_Resize
    eax = word110;
    if (eax == ebx) goto atA2FE8B;
    ecx = word114;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::rdata::rdata_D23138;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x798);  // _memcpy
atA2FE8B:
    word1B4 = 1;
    word1B8 = 0xCu;
    ecx = entry - 0xE4;
    part<u8>(word4, 0) = u8(0x15u);
    wordE4 = ebx;
    wordE0 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x7C1);  // NativeString_Resize
    eax = wordE0;
    if (eax == ebx) goto atA2FED5;
    edx = wordE4;
    edx += 1;
    word1B4 = edx;
    word1B8 = game::exe::var::text::reconRatio_D23128;  // "reconRatio: "
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x7E2);  // _memcpy
atA2FED5:
    word1B4 = 1;
    word1B8 = 1;
    ecx = entry - 0xDC;
    part<u8>(word4, 0) = u8(0x16u);
    wordDC = ebx;
    wordD8 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x80B);  // NativeString_Resize
    eax = wordD8;
    if (eax == ebx) goto atA2FF1F;
    ecx = wordDC;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::rdata::rdata_CE4390;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x82C);  // _memcpy
atA2FF1F:
    { const u8 left = memory<u8>(esi + 0x5648), right = 0, result = u8(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x17u);
    esi = game::exe::var::text::on;
    if (!zero) goto atA2FF3A;
    esi = game::exe::var::text::off;  // "off"
atA2FF3A:
    eax = esi;
    wordEC = ebx;
    wordE8 = ebx;
    edx = eax + 1;
    ecx = ecx;
atA2FF50:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA2FF50;
    eax -= edx;
    word1B4 = 1;
    word1B8 = eax;
    ecx = entry - 0xEC;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x87A);  // NativeString_Resize
    eax = wordE8;
    if (eax == ebx) goto atA2FF8A;
    edx = wordEC;
    edx += 1;
    word1B4 = edx;
    word1B8 = esi;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x897);  // _memcpy
atA2FF8A:
    word1B4 = 1;
    word1B8 = 0xEu;
    ecx = entry - 0x12C;
    part<u8>(word4, 0) = u8(0x18u);
    word12C = ebx;
    word128 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x8C0);  // NativeString_Resize
    eax = word128;
    if (eax == ebx) goto atA2FFD4;
    ecx = word12C;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::text::autoGrouping_D23110;  // "autoGrouping: "
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x8E1);  // _memcpy
atA2FFD4:
    word1B4 = 1;
    word1B8 = 1;
    ecx = entry - 0x10C;
    part<u8>(word4, 0) = u8(0x19u);
    word10C = ebx;
    word108 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x90A);  // NativeString_Resize
    eax = word108;
    if (eax == ebx) goto atA3001E;
    edx = word10C;
    edx += 1;
    word1B4 = edx;
    word1B8 = game::exe::var::rdata::rdata_CE4390;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x92B);  // _memcpy
atA3001E:
    word1B4 = 1;
    word1B8 = 9;
    ecx = entry - 0x11C;
    part<u8>(word4, 0) = u8(0x1Au);
    word11C = ebx;
    word118 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x954);  // NativeString_Resize
    eax = word118;
    if (eax == ebx) goto atA30068;
    ecx = word11C;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::text::members_D23104;  // "members: "
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x975);  // _memcpy
atA30068:
    word1B4 = 1;
    word1B8 = 2;
    ecx = entry - 0x124;
    part<u8>(word4, 0) = u8(0x1Bu);
    word124 = ebx;
    word120 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x99E);  // NativeString_Resize
    eax = word120;
    if (eax == ebx) goto atA300B2;
    edx = word124;
    edx += 1;
    word1B4 = edx;
    word1B8 = game::exe::var::rdata::rdata_D18C14;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x9BF);  // _memcpy
atA300B2:
    word1B4 = 1;
    word1B8 = 8;
    ecx = entry - 0x104;
    part<u8>(word4, 0) = u8(0x1Cu);
    word104 = ebx;
    word100 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x9E8);  // NativeString_Resize
    eax = word100;
    if (eax == ebx) goto atA300FC;
    ecx = word104;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::text::party_D230F8;  // " (party:"
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0xA09);  // _memcpy
atA300FC:
    word1B4 = 1;
    word1B8 = 8;
    ecx = entry - 0xFC;
    part<u8>(word4, 0) = u8(0x1Du);
    wordFC = ebx;
    wordF8 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0xA32);  // NativeString_Resize
    eax = wordF8;
    if (eax == ebx) goto atA30146;
    edx = wordFC;
    edx += 1;
    word1B4 = edx;
    word1B8 = game::exe::var::text::player_D230EC;  // "player: "
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0xA53);  // _memcpy
atA30146:
    word1B4 = 1;
    word1B8 = 1;
    ecx = entry - 0x184;
    part<u8>(word4, 0) = u8(0x1Eu);
    word184 = ebx;
    word180 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0xA73);  // NativeString_Resize
    eax = word180;
    if (eax == ebx) goto atA30181;
    ecx = word184;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::rdata::rdata_CE4390;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0xA8E);  // _memcpy
atA30181:
    ebp = word194;
    ecx = memory<u32>(ebp + 0x564C);
    edx = entry - 0x54;
    word1B4 = edx;
    part<u8>(word4, 0) = u8(0x1Fu);
    enter(c, entry - 0x1B4, game::exe::fn::other::BSP_AiCommand_DescribeString, game::exe::fn::ai::AiGroup_DescribeDebug + 0xAB0);  // AiCommand_DescribeString
    edi = eax;
    word1B4 = 1;
    word1B8 = 8;
    ecx = entry - 0x18C;
    part<u8>(word4, 0) = u8(0x20u);
    word18C = ebx;
    word188 = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0xACF);  // NativeString_Resize
    eax = word188;
    if (eax == ebx) goto atA301DD;
    ecx = word18C;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = game::exe::var::text::leader_D230E0;  // "leader: "
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0xAEA);  // _memcpy
atA301DD:
    eax = memory<u32>(ebp + 0x5640);
    esi = memory<u32>(eax);
    { const u32 left = esi, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x21u);
    if (!zero) goto atA301F6;
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0xB06);  // LIBCRT_unmatched_00bf6713
atA301F6:
    eax = memory<u32>(esi + 8);
    eax += 0x154u;
    word1B4 = eax;
    edx = entry - 0x64;
    word1B8 = edx;
    ecx = entry - 0x18C;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xB20);  // NativeString_Concat
    ecx = entry - 0x184;
    word1B4 = ecx;
    edx = entry - 0x74;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x22u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xB3C);  // NativeString_Concat
    ecx = entry - 0xFC;
    word1B4 = ecx;
    edx = entry - 0x84;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x23u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xB5B);  // NativeString_Concat
    ebp = word194;
    ecx = memory<u32>(ebp + 0x5634);
    word1B4 = ecx;
    edx = entry - 0x94;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x24u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::ai::AiGroup_DescribeDebug + 0xB7D);  // NativeString_ConcatInt
    ecx = entry - 0x104;
    word1B4 = ecx;
    edx = entry - 0xA4;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x25u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xB9C);  // NativeString_Concat
    ecx = memory<u32>(ebp + 0x5638);
    word1B4 = ecx;
    edx = entry - 0xB4;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x26u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::ai::AiGroup_DescribeDebug + 0xBBA);  // NativeString_ConcatInt
    ecx = entry - 0x124;
    word1B4 = ecx;
    edx = entry - 0xC4;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x27u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xBD9);  // NativeString_Concat
    ecx = entry - 0x11C;
    word1B4 = ecx;
    edx = entry - 0xCC;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x28u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xBF8);  // NativeString_Concat
    ecx = memory<u32>(ebp + 0x5644);
    word1B4 = ecx;
    ecx = entry - 0x2C;
    word1B8 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x29u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::ai::AiGroup_DescribeDebug + 0xC16);  // NativeString_ConcatInt
    edx = entry - 0x10C;
    word1B4 = edx;
    ecx = entry - 0x7C;
    word1B8 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Au);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xC35);  // NativeString_Concat
    edx = entry - 0x12C;
    word1B4 = edx;
    ecx = entry - 0x4C;
    word1B8 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xC54);  // NativeString_Concat
    edx = entry - 0xEC;
    word1B4 = edx;
    ecx = entry - 0x8C;
    word1B8 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Cu);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xC73);  // NativeString_Concat
    edx = entry - 0xDC;
    word1B4 = edx;
    ecx = entry - 0x1C;
    word1B8 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Du);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xC92);  // NativeString_Concat
    edx = entry - 0xE4;
    word1B4 = edx;
    ecx = entry - 0x9C;
    word1B8 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Eu);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xCB1);  // NativeString_Concat
    esi = eax;
    ecx = ebp;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0x1B0, game::exe::fn::other::BSP_AiGroup_ReconRatio, game::exe::fn::ai::AiGroup_DescribeDebug + 0xCC2);  // AiGroup_ReconRatio
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    eax = truncated(fpu.pop());  // to a whole number
    word1B4 = eax;
    edx = entry - 0x5C;
    word1B8 = edx;
    ecx = esi;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::ai::AiGroup_DescribeDebug + 0xCDD);  // NativeString_ConcatInt
    ecx = entry - 0x114;
    word1B4 = ecx;
    edx = entry - 0xAC;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xCFC);  // NativeString_Concat
    ecx = entry - 0x17C;
    word1B4 = ecx;
    edx = entry - 0x3C;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xD18);  // NativeString_Concat
    ecx = entry - 0xF4;
    word1B4 = ecx;
    edx = entry - 0xBC;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x32u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xD37);  // NativeString_Concat
    ecx = entry - 0x16C;
    word1B4 = ecx;
    edx = entry - 0x6C;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x33u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xD53);  // NativeString_Concat
    ecx = entry - 0x148;
    word1B4 = ecx;
    edx = entry - 0x14;
    part<u8>(word4, 0) = u8(0x34u);
    word1B8 = edx;
    ecx = eax;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xD6F);  // NativeString_Concat
    ecx = word164;
    word1B4 = ecx;
    edx = entry - 0xD4;
    word1B8 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x35u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xD8B);  // NativeString_Concat
    word1B4 = edi;
    ecx = entry - 0x34;
    word1B8 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x36u);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xDA3);  // NativeString_Concat
    edx = entry - 0x1A0;
    word1B4 = edx;
    ecx = entry - 0x24;
    word1B8 = ecx;
    setLow(ebx, 0x37u);
    ecx = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ai::AiGroup_DescribeDebug + 0xDC0);  // NativeString_Concat
    esi = eax;
    edi = arg1;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x38u);
    if (zero) goto atA304E9;
    eax = memory<u32>(esi);
    word1B4 = 1;
    word1B8 = eax;
    ecx = edi;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0xDE1);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atA304E9;
    eax = memory<u32>(edi);
    edx = memory<u32>(esi + 4);
    word1B4 = eax;
    eax = memory<u32>(edi + 4);
    word1B8 = edx;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0xDF6);  // _memcpy
atA304E9:
    ecx = word20;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto atA30515;
    eax = word24;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xE1E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xE25);  // SizedStoragePool_ReturnBlock
atA30515:
    ecx = word30;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x36u);
    if (zero) goto atA30542;
    eax = word34;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xE4B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xE52);  // SizedStoragePool_ReturnBlock
atA30542:
    ecx = wordD0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x35u);
    if (zero) goto atA3056F;
    eax = wordD4;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xE78);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xE7F);  // SizedStoragePool_ReturnBlock
atA3056F:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x34u);
    if (zero) goto atA3059C;
    eax = word14;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xEA5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xEAC);  // SizedStoragePool_ReturnBlock
atA3059C:
    ecx = word68;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x33u);
    if (zero) goto atA305C9;
    eax = word6C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xED2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xED9);  // SizedStoragePool_ReturnBlock
atA305C9:
    ecx = wordB8;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x32u);
    if (zero) goto atA305F6;
    eax = wordBC;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xEFF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xF06);  // SizedStoragePool_ReturnBlock
atA305F6:
    ecx = word38;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x31u);
    if (zero) goto atA30623;
    eax = word3C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xF2C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xF33);  // SizedStoragePool_ReturnBlock
atA30623:
    ecx = wordA8;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x30u);
    if (zero) goto atA30650;
    eax = wordAC;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xF59);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xF60);  // SizedStoragePool_ReturnBlock
atA30650:
    ecx = word58;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x2Fu);
    if (zero) goto atA3067D;
    eax = word5C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xF86);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xF8D);  // SizedStoragePool_ReturnBlock
atA3067D:
    ecx = word98;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x2Eu);
    if (zero) goto atA306AA;
    eax = word9C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xFB3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xFBA);  // SizedStoragePool_ReturnBlock
atA306AA:
    ecx = word18;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x2Du);
    if (zero) goto atA306D7;
    eax = word1C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0xFE0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0xFE7);  // SizedStoragePool_ReturnBlock
atA306D7:
    ecx = word88;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x2Cu);
    if (zero) goto atA30704;
    eax = word8C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x100D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1014);  // SizedStoragePool_ReturnBlock
atA30704:
    ecx = word48;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x2Bu);
    if (zero) goto atA30731;
    eax = word4C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x103A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1041);  // SizedStoragePool_ReturnBlock
atA30731:
    ecx = word78;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x2Au);
    if (zero) goto atA3075E;
    eax = word7C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1067);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x106E);  // SizedStoragePool_ReturnBlock
atA3075E:
    ecx = word28;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x29u);
    if (zero) goto atA3078B;
    eax = word2C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1094);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x109B);  // SizedStoragePool_ReturnBlock
atA3078B:
    ecx = wordC8;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x28u);
    if (zero) goto atA307B8;
    eax = wordCC;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x10C1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x10C8);  // SizedStoragePool_ReturnBlock
atA307B8:
    ecx = wordC0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x27u);
    if (zero) goto atA307E5;
    eax = wordC4;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x10EE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x10F5);  // SizedStoragePool_ReturnBlock
atA307E5:
    ecx = wordB0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x26u);
    if (zero) goto atA30812;
    eax = wordB4;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x111B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1122);  // SizedStoragePool_ReturnBlock
atA30812:
    ecx = wordA0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x25u);
    if (zero) goto atA3083F;
    eax = wordA4;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1148);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x114F);  // SizedStoragePool_ReturnBlock
atA3083F:
    ecx = word90;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x24u);
    if (zero) goto atA3086C;
    eax = word94;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1175);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x117C);  // SizedStoragePool_ReturnBlock
atA3086C:
    ecx = word80;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x23u);
    if (zero) goto atA30899;
    eax = word84;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x11A2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x11A9);  // SizedStoragePool_ReturnBlock
atA30899:
    ecx = word70;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x22u);
    if (zero) goto atA308C6;
    eax = word74;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x11CF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x11D6);  // SizedStoragePool_ReturnBlock
atA308C6:
    ecx = word60;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x21u);
    if (zero) goto atA308F3;
    eax = word64;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x11FC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1203);  // SizedStoragePool_ReturnBlock
atA308F3:
    ecx = word188;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x20u);
    if (zero) goto atA3091A;
    eax = word18C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1223);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x122A);  // SizedStoragePool_ReturnBlock
atA3091A:
    ecx = word50;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Fu);
    if (zero) goto atA30947;
    eax = word54;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1250);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1257);  // SizedStoragePool_ReturnBlock
atA30947:
    ecx = word180;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Eu);
    if (zero) goto atA3096E;
    eax = word184;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1277);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x127E);  // SizedStoragePool_ReturnBlock
atA3096E:
    ecx = wordF8;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Du);
    if (zero) goto atA3099B;
    eax = wordFC;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x12A4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x12AB);  // SizedStoragePool_ReturnBlock
atA3099B:
    ecx = word100;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Cu);
    if (zero) goto atA309C8;
    eax = word104;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x12D1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x12D8);  // SizedStoragePool_ReturnBlock
atA309C8:
    ecx = word120;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Bu);
    if (zero) goto atA309F5;
    eax = word124;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x12FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1305);  // SizedStoragePool_ReturnBlock
atA309F5:
    ecx = word118;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Au);
    if (zero) goto atA30A22;
    eax = word11C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x132B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1332);  // SizedStoragePool_ReturnBlock
atA30A22:
    ecx = word108;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x19u);
    if (zero) goto atA30A4F;
    eax = word10C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1358);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x135F);  // SizedStoragePool_ReturnBlock
atA30A4F:
    ecx = word128;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x18u);
    if (zero) goto atA30A7C;
    eax = word12C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1385);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x138C);  // SizedStoragePool_ReturnBlock
atA30A7C:
    ecx = wordE8;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x17u);
    if (zero) goto atA30AA9;
    eax = wordEC;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x13B2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x13B9);  // SizedStoragePool_ReturnBlock
atA30AA9:
    ecx = wordD8;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x16u);
    if (zero) goto atA30AD6;
    eax = wordDC;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x13DF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x13E6);  // SizedStoragePool_ReturnBlock
atA30AD6:
    ecx = wordE0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x15u);
    if (zero) goto atA30B03;
    eax = wordE4;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x140C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1413);  // SizedStoragePool_ReturnBlock
atA30B03:
    ecx = word110;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x14u);
    if (zero) goto atA30B30;
    eax = word114;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1439);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1440);  // SizedStoragePool_ReturnBlock
atA30B30:
    ecx = wordF0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x13u);
    if (zero) goto atA30B5D;
    eax = wordF4;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1466);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x146D);  // SizedStoragePool_ReturnBlock
atA30B5D:
    ecx = word144;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x12u);
    if (zero) goto atA30B84;
    eax = word148;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x148D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1494);  // SizedStoragePool_ReturnBlock
atA30B84:
    ebx = word198;
    { const u8 result = u8(u8(ebx) & 0x10u); zero = result == 0; }
    word4 = 0x11u;
    if (zero) goto atA30BBE;
    ecx = word13C;
    ebx &= 0xFFFFFFEFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    word198 = ebx;
    if (zero) goto atA30BBE;
    eax = word140;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x14C7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x14CE);  // SizedStoragePool_ReturnBlock
atA30BBE:
    { const u8 result = u8(u8(ebx) & 8); zero = result == 0; }
    word4 = 0x10u;
    if (zero) goto atA30BFA;
    ecx = word40;
    ebx &= 0xFFFFFFF7u;
    { const u32 result = u32(ecx); zero = result == 0; }
    word198 = ebx;
    if (zero) goto atA30BFA;
    eax = word44;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1503);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x150A);  // SizedStoragePool_ReturnBlock
atA30BFA:
    { const u8 result = u8(u8(ebx) & 4); zero = result == 0; }
    word4 = 0xFu;
    if (zero) goto atA30C30;
    ecx = word158;
    ebx &= 0xFFFFFFFBu;
    { const u32 result = u32(ecx); zero = result == 0; }
    word198 = ebx;
    if (zero) goto atA30C30;
    eax = word15C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1539);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1540);  // SizedStoragePool_ReturnBlock
atA30C30:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    word4 = 0xEu;
    if (zero) goto atA30C66;
    ecx = word170;
    ebx &= 0xFFFFFFFDu;
    { const u32 result = u32(ecx); zero = result == 0; }
    word198 = ebx;
    if (zero) goto atA30C66;
    eax = word174;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x156F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1576);  // SizedStoragePool_ReturnBlock
atA30C66:
    ecx = word19C;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto atA30C8D;
    eax = word1A0;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1596);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x159D);  // SizedStoragePool_ReturnBlock
atA30C8D:
    eax = memory<u32>(ebp + 0x5640);
    esi = memory<u32>(eax);
    if (esi != eax) goto atA30C9E;
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x15AE);  // LIBCRT_unmatched_00bf6713
atA30C9E:
    if (memory<u32>(esi + 8) == 0) goto atA30F12;
    eax = memory<u32>(ebp + 0x5640);
    esi = memory<u32>(eax);
    if (esi != eax) goto atA30CB9;
    enter(c, entry - 0x1B0, game::exe::fn::crt::invalidParameter, game::exe::fn::ai::AiGroup_DescribeDebug + 0x15C9);  // LIBCRT_unmatched_00bf6713
atA30CB9:
    edi = memory<u32>(esi + 8);
    esi = 0;
    ebp = 0;
    word194 = esi;
    word190 = ebp;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x114);
    ecx = edi;
    part<u8>(word4, 0) = u8(0x39u);
    enter(c, entry - 0x1B0, eax, game::exe::fn::ai::AiGroup_DescribeDebug + 0x15EC);
    if (eax == 0) goto atA30EF3;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x114);
    ecx = edi;
    enter(c, entry - 0x1B0, eax, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1600);
    ecx = eax;
    enter(c, entry - 0x1B0, game::exe::fn::director::currentOrder, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1607);  // WeaponDirector_CurrentCommand
    if (eax == 0) goto atA30EF3;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x114);
    ecx = edi;
    enter(c, entry - 0x1B0, eax, game::exe::fn::ai::AiGroup_DescribeDebug + 0x161B);
    ecx = eax;
    enter(c, entry - 0x1B0, game::exe::fn::director::currentOrder, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1622);  // WeaponDirector_CurrentCommand
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 4);
    enter(c, entry - 0x1B0, eax, game::exe::fn::ai::AiGroup_DescribeDebug + 0x162B);
    esi = eax;
    eax = 0;
    word1A0 = eax;
    word19C = eax;
    eax = esi;
    edx = eax + 1;
atA30D30:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atA30D30;
    eax -= edx;
    word1B4 = 1;
    word1B8 = eax;
    ecx = entry - 0x1A0;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1657);  // NativeString_Resize
    ebx = word19C;
    if (ebx == 0) goto atA30D61;
    ecx = word1A0;
    ecx += 1;
    word1B4 = ecx;
    word1B8 = esi;
    word1BC = ebx;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x166E);  // _memcpy
atA30D61:
    esi = word1A0;
    word1B4 = 1;
    word1B8 = esi;
    ecx = entry - 0x194;
    part<u8>(word4, 0) = u8(0x3Au);
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1689);  // NativeString_Resize
    ebp = word190;
    { const u32 result = u32(esi); zero = result == 0; }
    esi = word194;
    if (zero) goto atA30D90;
    word1B4 = esi;
    word1B8 = ebx;
    word1BC = ebp;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x169D);  // _memcpy
atA30D90:
    { const u32 result = u32(ebx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x39u);
    if (zero) goto atA30DB3;
    eax = word1A0;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ebx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x16BC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x16C3);  // SizedStoragePool_ReturnBlock
atA30DB3:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    word1B4 = 0x18u;
    ecx = edi;
    enter(c, entry - 0x1B4, eax, game::exe::fn::ai::AiGroup_DescribeDebug + 0x16CE);
    if (u8(eax) == 0) goto atA30EC9;
    ecx = edi;
    enter(c, entry - 0x1B0, game::exe::fn::planes::BSP_PlaneSquadron_LeaderFirstOrdnance, game::exe::fn::ai::AiGroup_DescribeDebug + 0x16DD);  // PlaneSquadron_LeaderFirstOrdnance
    { const u32 result = u32(eax); zero = result == 0; }
    word164 = eax;
    ecx = entry - 0x15C;
    if (zero) goto atA30E60;
    word1B4 = game::exe::var::rdata::rdata_CE42FC;
    enter(c, entry - 0x1B4, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::AiGroup_DescribeDebug + 0x16F7);  // NativeString_Assign
    ebx = eax;
    edi = memory<u32>(ebx);
    { const u32 result = u32(edi); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x3Bu);
    if (zero) goto atA30E1F;
    word1B4 = 1;
    ecx = edi + esi;
    word1B8 = ecx;
    ecx = entry - 0x194;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1716);  // NativeString_Resize
    edx = memory<u32>(ebx + 4);
    ebp = word190;
    word1B4 = edi;
    word1B8 = edx;
    eax = esi + ebp;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1728);  // _memcpy
    esi = word194;
atA30E1F:
    ecx = word158;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x39u);
    if (zero) goto atA30E46;
    eax = word15C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x174F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1756);  // SizedStoragePool_ReturnBlock
atA30E46:
    ecx = word164;
    word1B4 = ecx;
    ecx = entry - 0x15C;
    enter(c, entry - 0x1B4, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1764);  // NativeString_Assign
    ebx = eax;
    part<u8>(word4, 0) = u8(0x3Cu);
    goto atA30E74;
atA30E60:
    word1B4 = game::exe::var::text::NoEquip;  // ", NoEquip"
    enter(c, entry - 0x1B4, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::AiGroup_DescribeDebug + 0x177A);  // NativeString_Assign
    ebx = eax;
    part<u8>(word4, 0) = u8(0x3Du);
atA30E74:
    edi = memory<u32>(ebx);
    if (edi == 0) goto atA30EA2;
    word1B4 = 1;
    edx = edi + esi;
    word1B8 = edx;
    ecx = entry - 0x194;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1799);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    ebp = word190;
    word1B4 = edi;
    word1B8 = eax;
    ecx = esi + ebp;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x17AB);  // _memcpy
    esi = word194;
atA30EA2:
    ecx = word158;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x39u);
    if (zero) goto atA30EC9;
    eax = word15C;
    word1B4 = 1;
    eax += 1;
    word1B8 = eax;
    word1BC = ecx;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x17D2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x17D9);  // SizedStoragePool_ReturnBlock
atA30EC9:
    if (esi == 0) goto atA30EF3;
    ebx = arg1;
    edi = memory<u32>(ebx);
    word1B4 = 1;
    edx = edi + esi;
    word1B8 = edx;
    ecx = ebx;
    enter(c, entry - 0x1B8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::AiGroup_DescribeDebug + 0x17F3);  // NativeString_Resize
    eax = memory<u32>(ebx + 4);
    word1B4 = esi;
    eax += edi;
    word1B8 = ebp;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::memcpy, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1800);  // _memcpy
atA30EF3:
    { const u32 result = u32(ebp); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto atA30F12;
    word1B4 = 1;
    esi += 1;
    word1B8 = esi;
    word1BC = ebp;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x181B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1822);  // SizedStoragePool_ReturnBlock
atA30F12:
    eax = word150;
    edx = memory<u32>(eax);
    word1B4 = eax;
    ecx = entry - 0x154;
    word1B8 = ecx;
    esi = ecx;
    word1BC = edx;
    word1C0 = esi;
    ecx = entry - 0x15C;
    word1C4 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x1C4, game::exe::fn::script::STL_MissionScalarTree_EraseRange_0058ad40, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1846);  // STL_MissionScalarTree_EraseRange_0058ad40
    edx = word150;
    word1B4 = edx;
    enter(c, entry - 0x1B4, game::exe::fn::ship::deleteSlot, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1850);  // _free
    eax = word168;
    edi = 0;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    word150 = edi;
    word14C = edi;
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atA30F74;
    ecx = word16C;
    word1B4 = 1;
    ecx += 1;
    word1B8 = ecx;
    word1BC = eax;
    enter(c, entry - 0x1BC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x187D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1BC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x1884);  // SizedStoragePool_ReturnBlock
atA30F74:
    ecx = word134;
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = word134;
    memory<u32>(ecx + 4) = ecx;
    ecx = word134;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    word130 = edi;
    if (zero) goto atA30FAA;
atA30F92:
    esi = memory<u32>(eax);
    word1B4 = eax;
    enter(c, entry - 0x1B4, game::exe::fn::ship::deleteSlot, game::exe::fn::ai::AiGroup_DescribeDebug + 0x18AA);  // _free
    ecx = word134;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    eax = esi;
    if (!zero) goto atA30F92;
atA30FAA:
    word1B4 = ecx;
    enter(c, entry - 0x1B4, game::exe::fn::ship::deleteSlot, game::exe::fn::ai::AiGroup_DescribeDebug + 0x18C0);  // _free
    eax = word178;
    word134 = edi;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    edi = word1B0;
    esi = word1AC;
    ebp = word1A8;
    part<u8>(word4, 0) = u8(0);
    ebx = word1A4;
    if (zero) goto atA30FE2;
    ecx = word17C;
    word1A4 = 1;
    ecx += 1;
    word1A8 = ecx;
    word1AC = eax;
    enter(c, entry - 0x1AC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::AiGroup_DescribeDebug + 0x18EB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x1AC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::AiGroup_DescribeDebug + 0x18F2);  // SizedStoragePool_ReturnBlock
atA30FE2:
    ecx = wordC;
    eax = arg1;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}


// 931610 std::vector<72-byte element>::resize(n, value by value): the typed text (lanec_shared/xmenu41c4d0_01.cpp) took the value's address from
// argumentObject (cpu().esp at the time of the call), not the stack slot the exe passes (entry + 8): 747900/92FEC0 returned another pointer (gate 17.12).
void enter_931610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    word10 = edi;
    if (!zero) goto at931621;
    eax = 0;
    goto at931637;
at931621:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x38E38E39u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at931637:
    ebx = arg1;
    if (eax >= ebx) goto at931681;
    if (ecx != 0) goto at931647;
    edi = 0;
    goto at93165D;
at931647:
    edx = memory<u32>(esi + 8);
    edx -= ecx;
    eax = 0x38E38E39u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    edi = edx;
    edi = edi >> 31;
    edi += edx;
at93165D:
    ebp = memory<u32>(esi + 8);
    if (ecx <= ebp) goto at931669;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::physics::fn_931610 + 0x59);  // LIBCRT_unmatched_00bf6713
at931669:
    eax = entry + 8;
    word14 = eax;
    ebx -= edi;
    word18 = ebx;
    word1C = ebp;
    word20 = esi;
    ecx = esi;
    enter(c, entry - 0x20, game::exe::fn::other::STL_Vector_InsertN_00747900, game::exe::fn::physics::fn_931610 + 0x6A);  // STL_Vector_InsertN_00747900
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x50; return;
at931681:
    if (ecx == 0) goto at9316E1;
    edi = memory<u32>(esi + 8);
    edx = edi;
    edx -= ecx;
    eax = 0x38E38E39u;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (ebx >= eax) goto at9316E1;
    if (ecx <= edi) goto at9316AA;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::physics::fn_931610 + 0x9A);  // LIBCRT_unmatched_00bf6713
at9316AA:
    ebp = memory<u32>(esi + 4);
    if (ebp <= memory<u32>(esi + 8)) goto at9316B7;
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::physics::fn_931610 + 0xA7);  // LIBCRT_unmatched_00bf6713
at9316B7:
    ecx = ebx + ebx * 8;
    ebx = ebp + ecx * 8;
    { const u32 left = ebx, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    arg3 = ebp;
    if (!carry && !zero) goto at9316CC;
    if (ebx >= memory<u32>(esi + 4)) goto at9316D1;
at9316CC:
    enter(c, entry - 0x10, game::exe::fn::crt::invalidParameter, game::exe::fn::physics::fn_931610 + 0xC1);  // LIBCRT_unmatched_00bf6713
at9316D1:
    word14 = edi;
    word18 = esi;
    word1C = ebx;
    word20 = esi;
    edx = entry + 8;
    word24 = edx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::physics::fn_92FEC0, game::exe::fn::physics::fn_931610 + 0xD1);
at9316E1:
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x50; return;
}

// C4F140 Dyn_LCPSolver2_BuildConstraintRows: plain form (x87 arithmetic rounded like the unit, Fpu). The old typed text (retired: tools/_retired/lanec_c4f140)
// computed in float/double and wrote -1.1e-7 into a constraint row where the exe gets exactly 0 (fault sim o4fs18, hand state, 1/24).
void enter_C4F140(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C);
    u32 &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC);
    u32 &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC);
    u32 &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC);
    u32 &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8), &wordDC = memory<u32>(entry - 0xDC);
    u32 &wordE0 = memory<u32>(entry - 0xE0), &wordE4 = memory<u32>(entry - 0xE4), &wordE8 = memory<u32>(entry - 0xE8), &wordEC = memory<u32>(entry - 0xEC);
    u32 &wordF0 = memory<u32>(entry - 0xF0), &wordF4 = memory<u32>(entry - 0xF4), &wordF8 = memory<u32>(entry - 0xF8), &wordFC = memory<u32>(entry - 0xFC);
    u32 &word100 = memory<u32>(entry - 0x100), &word104 = memory<u32>(entry - 0x104), &word108 = memory<u32>(entry - 0x108), &word10C = memory<u32>(entry - 0x10C);
    u32 &word110 = memory<u32>(entry - 0x110), &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118), &word11C = memory<u32>(entry - 0x11C);
    u32 &word120 = memory<u32>(entry - 0x120), &word124 = memory<u32>(entry - 0x124), &word128 = memory<u32>(entry - 0x128), &word12C = memory<u32>(entry - 0x12C);
    u32 &word130 = memory<u32>(entry - 0x130), &word134 = memory<u32>(entry - 0x134), &word138 = memory<u32>(entry - 0x138), &word13C = memory<u32>(entry - 0x13C);
    u32 &word140 = memory<u32>(entry - 0x140), &word144 = memory<u32>(entry - 0x144), &word148 = memory<u32>(entry - 0x148), &word14C = memory<u32>(entry - 0x14C);
    u32 &word150 = memory<u32>(entry - 0x150), &word154 = memory<u32>(entry - 0x154), &word158 = memory<u32>(entry - 0x158), &word15C = memory<u32>(entry - 0x15C);
    u32 &word160 = memory<u32>(entry - 0x160), &word164 = memory<u32>(entry - 0x164), &word168 = memory<u32>(entry - 0x168), &word16C = memory<u32>(entry - 0x16C);
    u32 &word170 = memory<u32>(entry - 0x170), &word174 = memory<u32>(entry - 0x174), &word178 = memory<u32>(entry - 0x178), &word17C = memory<u32>(entry - 0x17C);
    u32 &word180 = memory<u32>(entry - 0x180), &word184 = memory<u32>(entry - 0x184), &word188 = memory<u32>(entry - 0x188), &word194 = memory<u32>(entry - 0x194);
    u32 &word198 = memory<u32>(entry - 0x198), &word1A0 = memory<u32>(entry - 0x1A0), &word1A4 = memory<u32>(entry - 0x1A4), &word1A8 = memory<u32>(entry - 0x1A8);
    u32 &word1AC = memory<u32>(entry - 0x1AC), &word1B0 = memory<u32>(entry - 0x1B0);
    eax = arg1;
    ecx = memory<u32>(eax + 0xEA68);
    word1A0 = ebx;
    word1A4 = ebp;
    memory<u32>(eax + 4) = 1;
    edx = memory<u32>(ecx + 4);
    ecx = 0;
    { const u32 left = edx, right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word1A8 = esi;
    word1AC = edi;
    wordCC = edx;
    memory<u32>(eax + 0xEAC4) = edx;
    word104 = ecx;
    if (less || zero) goto atC50303;
    x1 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x3 = {}; x3.u[0] = bits; }
    word140 = ecx;
    edi = edi;
atC4F190:
    edx = memory<u32>(eax + 0xEA68);
    edx = memory<u32>(edx);
    esi = memory<u32>(edx + ecx * 4);
    edx = memory<u32>(esi + 0xCC);
    { const u8 result = u8(memory<u8>(edx + 0x50) & 1); zero = result == 0; }
    edi = memory<u32>(eax);
    edi = memory<u32>(edi + 0x2C);
    ebp = memory<u32>(edx + 4);
    word14C = esi;
    esi = memory<u32>(esi + 0xD0);
    ebx = memory<u32>(esi + 4);
    word148 = edx;
    word120 = esi;
    word188 = edi;
    if (zero) goto atC4F1DB;
    memory<u32>(edx + 0x5C) = 0;
    edi = memory<u32>(eax + 4);
    memory<u32>(eax + edi * 4 + 8) = edx;
    goto atC4F1F4;
atC4F1DB:
    if (memory<u32>(edx + 0x58) == edi) goto atC4F1F8;
    memory<u32>(edx + 0x58) = edi;
    edi = memory<u32>(eax + 4);
    memory<u32>(edx + 0x5C) = edi;
    edi = memory<u32>(eax + 4);
    memory<u32>(eax + edi * 4 + 8) = edx;
    memory<u32>(eax + 4) += 1;
atC4F1F4:
    edi = word188;
atC4F1F8:
    if ((memory<u8>(esi + 0x50) & 1) == 0) goto atC4F20E;
    memory<u32>(esi + 0x5C) = 0;
    edi = memory<u32>(eax + 4);
    memory<u32>(eax + edi * 4 + 8) = esi;
    goto atC4F227;
atC4F20E:
    if (memory<u32>(esi + 0x58) == edi) goto atC4F227;
    memory<u32>(esi + 0x58) = edi;
    edi = memory<u32>(eax + 4);
    memory<u32>(esi + 0x5C) = edi;
    edi = memory<u32>(eax + 4);
    memory<u32>(eax + edi * 4 + 8) = esi;
    memory<u32>(eax + 4) += 1;
atC4F227:
    edx = memory<u32>(edx + 0x5C);
    esi = memory<u32>(esi + 0x5C);
    edi = memory<u32>(eax + 0xEA7C);
    memory<u16>(edi + ecx * 4) = u16(u16(edx));
    edi = memory<u32>(eax + 0xEA7C);
    memory<u16>(edi + ecx * 4 + 2) = u16(u16(esi));
    edi = memory<u32>(eax + 0xEA98);
    memory<u16>(edi + ecx * 4) = u16(u16(edx));
    edx = memory<u32>(eax + 0xEA98);
    memory<u16>(edx + ecx * 4 + 2) = u16(u16(esi));
    esi = word140;
    edi = memory<u32>(eax + 0xEA84);
    edx = word14C;
    edi += esi;
    word174 = edi;
    edi = memory<u32>(eax + 0xEA9C);
    edi += esi;
    edx += 8;
    word188 = edi;
    edi = memory<u32>(eax + 0xEAA0);
    edi += esi;
    word17C = edx;
    edx = memory<u32>(eax + 0xEA80);
    edx += esi;
    esi = word14C;
    esi = memory<u32>(esi + 0xC8);
    word180 = edi;
    edi = memory<u32>(eax + 0xEA88);
    memory<u32>(edi + ecx * 4) = esi;
    edi = memory<u32>(eax + 0xEAA4);
    memory<u32>(edi + ecx * 4) = esi;
    edi = word14C;
    fpu.push(memory<float>(edi));
    word184 = esi;
    { const u32 left = word184, right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    esi = memory<u32>(eax + 0xEAB0);
    memory<float>(esi + ecx * 4) = float(fpu.pop());
    if (less || zero) goto atC502E4;
    eax = word17C;
    eax += 0x14u;
    word178 = eax;
    eax = word174;
    ecx = ecx << 4;
    esi = word188;
    word164 = ecx;
    ecx = word180;
    ecx += 0x28u;
    word100 = ecx;
    ecx = eax + 0x14;
    eax -= edx;
    wordFC = eax;
    eax = word188;
    eax -= edx;
    word150 = eax;
    eax = word180;
    eax -= edx;
    word118 = eax;
    eax = word188;
    edi = edx + 0x10;
    edx = word174;
    eax -= edx;
    word174 = eax;
    eax = word180;
    eax -= edx;
    edx = word184;
    word108 = eax;
    eax = word180;
    esi += 0x1Cu;
    eax -= word188;
    word154 = ecx;
    wordEC = eax;
    word11C = edx;
    goto atC4F364;
atC4F360:
    ecx = word154;
atC4F364:
    edx = word178;
    eax = word148;
    fpu.push(memory<float>(edx - 4));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx - 8));
    part<float>(word184, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx));
    part<float>(word188, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 8));
    fpu.push(part<float>(word184, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 0x20));
    fpu.push(part<float>(word188, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x2C));
    part<float>(word1C, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0xC));
    fpu.push(memory<float>(eax + 0x18));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x30));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 0x10));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x28));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x34));
    eax = word120;
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 8));
    part<float>(word184, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 4));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0xC));
    part<float>(word188, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    fpu.push(memory<float>(eax + 0x14));
    fpu.push(part<float>(word184, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word188, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x20));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 0x2C));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x18));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x30));
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 0x1C));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 0x28));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.add(fpu[0], memory<float>(eax + 0x34));
    eax = arg1;
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 0x10));
    edx = memory<u32>(eax);
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + 0x20));
    eax = memory<u32>(eax + 0xEAB4);
    edx = word164;
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    memory<float>(edx + eax) = float(fpu.pop());
    eax = arg1;
    edx = memory<u32>(eax + 0xEAB8);
    eax = word178;
    fpu.push(memory<float>(eax + 0x14));
    eax = word164;
    memory<float>(eax + edx) = float(fpu.pop());
    eax = arg1;
    edx = word178;
    { const u32 bits = memory<u32>(edx + 0x18); x0 = {}; x0.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    eax = memory<u32>(eax);
    { const u32 bits = memory<u32>(eax + 0x28); x2 = {}; x2.u[0] = bits; }
    wordDC = x0.u[0];
    word74 = x2.u[0];
    if (carry || zero) goto atC4F4EB;
    word144 = x1.u[0];
    goto atC4F50D;
atC4F4EB:
    fpu.push(part<float>(word74, 0));
    fpu.push(part<float>(wordDC, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC4F507;
    word144 = x2.u[0];
    goto atC4F50D;
atC4F507:
    word144 = x0.u[0];
atC4F50D:
    eax = word148;
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x2C));
    x0 = x3;
    part<float>(word13C, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x30));
    part<float>(word138, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x34));
    eax = word120;
    part<float>(word134, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x2C));
    part<float>(word114, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB8, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x30));
    part<float>(word110, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 0x34));
    eax = word17C;
    x0.f[0] -= memory<float>(eax);
    word64 = x0.u[0];
    part<float>(word10C, 0) = float(fpu.pop());
    eax = word64;
    fpu.push(part<float>(word13C, 0));
    x0 = x3;
    { const double copy = fpu[0]; fpu.push(copy); }
    x0.f[0] -= memory<float>(edx - 0x10);
    fpu[0] = -fpu[0];
    x3.f[0] -= memory<float>(edx - 0xC);
    part<float>(wordA4, 0) = float(fpu.pop());
    memory<u32>(edi - 0x10) = eax;
    fpu.push(part<float>(word138, 0));
    word60 = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    eax = word60;
    fpu[0] = -fpu[0];
    memory<u32>(edi - 0xC) = eax;
    part<float>(wordA0, 0) = float(fpu.pop());
    word5C = x3.u[0];
    fpu.push(part<float>(word134, 0));
    eax = word5C;
    fpu[0] = -fpu[0];
    memory<u32>(edi - 8) = eax;
    part<float>(word9C, 0) = float(fpu.pop());
    eax = word17C;
    fpu.push(part<float>(wordA0, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx - 0xC));
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx - 0x10));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(edi - 4) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    fpu.push(part<float>(wordA4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx - 0xC));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(edi) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx - 0x10));
    fpu.push(memory<float>(eax));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(edi + 4) = float(fpu.pop());
    eax = memory<u32>(eax);
    fpu.push(part<float>(word110, 0));
    memory<u32>(edi + 8) = eax;
    eax = word17C;
    { const double copy = fpu[0]; fpu.push(copy); }
    eax = memory<u32>(eax + 4);
    memory<u32>(edi + 0xC) = eax;
    eax = word17C;
    eax = memory<u32>(eax + 8);
    memory<u32>(edi + 0x10) = eax;
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx - 0xC));
    fpu.push(part<float>(word10C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx - 0x10));
    eax = word17C;
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(edi + 0x14) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    fpu.push(part<float>(word114, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx - 0xC));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(edi + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(edx - 0x10));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    memory<float>(edi + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x50));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x10));
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word34, 0) = float(fpu.pop());
    eax = word34;
    fpu.push(memory<float>(edi - 0xC));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi - 8));
    memory<u32>(ecx - 0x14) = eax;
    eax = word30;
    memory<u32>(ecx - 0x10) = eax;
    part<float>(word2C, 0) = float(fpu.pop());
    eax = word2C;
    memory<u32>(ecx - 0xC) = eax;
    fpu.push(memory<float>(ebp + 0x6C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi));
    eax = wordFC;
    fpu.push(memory<float>(ebp + 0x60));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi - 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 0x78));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ecx - 8) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x64));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi - 4));
    fpu.push(memory<float>(ebp + 0x70));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 0x7C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(eax + edi) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x68));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi - 4));
    fpu.push(memory<float>(ebp + 0x74));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 0x80));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ecx) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x50));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word8C, 0) = float(fpu.pop());
    eax = word8C;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0xC));
    part<float>(word88, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x10));
    memory<u32>(ecx + 4) = eax;
    part<float>(word84, 0) = float(fpu.pop());
    eax = word88;
    memory<u32>(ecx + 8) = eax;
    eax = word84;
    memory<u32>(ecx + 0xC) = eax;
    fpu.push(memory<float>(ebx + 0x6C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x18));
    fpu.push(memory<float>(ebx + 0x60));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x14));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0x78));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x1C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ecx + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x64));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x14));
    fpu.push(memory<float>(ebx + 0x70));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x18));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0x7C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x1C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ecx + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x68));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x14));
    fpu.push(memory<float>(ebx + 0x74));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x18));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0x80));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x1C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ecx + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x10));
    part<float>(word180, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x14));
    part<float>(word184, 0) = float(fpu.pop());
    fpu.push(part<float>(word134, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word180, 0));
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word184, 0));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordC8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0xC));
    part<float>(word188, 0) = float(fpu.pop());
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word184, 0));
    fpu.push(part<float>(word134, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word188, 0));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordC4, 0) = float(fpu.pop());
    fpu.push(part<float>(word188, 0));
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    fpu.push(part<float>(word180, 0));
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[4] = fpu.sub(fpu[0], fpu[4]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(wordC0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x10));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x14));
    part<float>(word184, 0) = float(fpu.pop());
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu.push(part<float>(word184, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0xC));
    part<float>(word198, 0) = float(fpu.pop());
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[6] = fpu.mul(fpu[6], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[5] = fpu.sub(fpu[0], fpu[5]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    eax = arg1;
    part<float>(word48, 0) = float(fpu.pop());
    eax = memory<u32>(eax);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordE8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 4));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordE4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 8));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word44, 0));
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordE0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp));
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE8, 0));
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordD8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 4));
    part<float>(word188, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE4, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word188, 0));
    part<float>(wordD4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 8));
    part<float>(word180, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE0, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word180, 0));
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordD8, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC8, 0));
    part<float>(word130, 0) = float(fpu.pop());
    fpu.push(part<float>(wordD4, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC4, 0));
    part<float>(word12C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordD0, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC0, 0));
    part<float>(word128, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    eax = word17C;
    fpu[0] = fpu.mul(fpu[0], part<float>(word144, 0));
    fpu[0] = fpu.div(fpu[0], part<float>(arg2, 0));
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word12C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx - 0x10));
    fpu.push(part<float>(word130, 0));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word128, 0));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx - 0xC));
    edx = word14C;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + 4));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A270));
    part<float>(word184, 0) = float(fpu.pop());
    fpu.push(part<float>(word184, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC4F9E6;
    { const u32 bits = word184; x0 = {}; x0.u[0] = bits; }
    word124 = x0.u[0];
    goto atC4F9EF;
atC4F9E6:
    word124 = x1.u[0];
atC4F9EF:
    fpu.push(part<float>(word124, 0));
    eax = arg1;
    fpu[0] = -fpu[0];
    edx = memory<u32>(eax + 0xEA90);
    fpu.push(memory<float>(ebp + 0x10));
    eax = word164;
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi));
    { const u32 bits = word194; x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(ebp + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi - 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    fpu.push(memory<float>(edi - 0xC));
    fpu[0] = fpu.mul(fpu[0], part<float>(word188, 0));
    fpu.push(memory<float>(edi - 0x10));
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edi - 8));
    fpu[0] = fpu.mul(fpu[0], part<float>(word180, 0));
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edi + 8));
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edi + 0xC));
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[3] = fpu.add(fpu[3], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edi + 0x10));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word198, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word198, 0));
    fpu.push(memory<float>(ebx + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x18));
    fpu.push(memory<float>(ebx + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x14));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x1C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word198, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word198, 0));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<float>(word198, 0) = float(fpu.pop());
    fpu.push(part<float>(word198, 0));
    memory<float>(eax + edx) = float(fpu.pop());
    edx = arg1;
    edx = memory<u32>(edx + 0xEA94);
    memory<u32>(eax + edx) = x0.u[0];
    fpu.push(memory<float>(ecx - 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi - 0xC));
    edx = wordFC;
    fpu.push(memory<float>(edi - 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx - 0x14));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ecx - 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi - 8));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    fpu.push(memory<float>(edi - 4));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx - 8));
    fpu.push(memory<float>(edi));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edx + edi));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    fpu.push(memory<float>(ecx + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0xC));
    fpu.push(memory<float>(edi + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ecx + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    fpu.push(memory<float>(ecx + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x18));
    fpu.push(memory<float>(edi + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ecx + 0x18));
    ecx = arg1;
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x1C));
    edx = memory<u32>(ecx + 0xEA8C);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    memory<float>(eax + edx) = float(fpu.pop());
    ecx = memory<u32>(ecx + 0xEABC);
    edx = word17C;
    memory<u32>(eax + ecx) = x1.u[0];
    fpu.push(memory<float>(edx));
    part<float>(word198, 0) = float(fpu.pop());
    word1B0 = ecx;
    fpu.push(part<float>(word198, 0));
    part<float>(word1B0, 0) = float(fpu.pop());
    enter(c, entry - 0x1B0, game::exe::fn::other::BSP_Math_AbsFloat, game::exe::fn::other::Dyn_LCPSolver2_BuildConstraintRows + 0xA26);  // Math_AbsFloat
    eax = word178;
    part<float>(word180, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax - 0x10));
    word1B0 = ecx;
    part<float>(word1B0, 0) = float(fpu.pop());
    word188 = 0;
    enter(c, entry - 0x1B0, game::exe::fn::other::BSP_Math_AbsFloat, game::exe::fn::other::Dyn_LCPSolver2_BuildConstraintRows + 0xA42);  // Math_AbsFloat
    part<float>(word184, 0) = float(fpu.pop());
    fpu.push(part<float>(word180, 0));
    fpu.push(part<float>(word184, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC4FBA8;
    { const u32 bits = word184; x0 = {}; x0.u[0] = bits; }
    word180 = x0.u[0];
    word188 = 1;
atC4FBA8:
    fpu.push(part<float>(word180, 0));
    word1B0 = ecx;
    ecx = word178;
    memory<double>(entry - 0x194) = fpu.pop();
    fpu.push(memory<float>(ecx - 0xC));
    part<float>(word1B0, 0) = float(fpu.pop());
    enter(c, entry - 0x1B0, game::exe::fn::other::BSP_Math_AbsFloat, game::exe::fn::other::Dyn_LCPSolver2_BuildConstraintRows + 0xA80);  // Math_AbsFloat
    fpu.push(memory<double>(entry - 0x194));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atC4FBD4;
    word188 = 2;
atC4FBD4:
    ecx = word188;
    edx = word17C;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    eax = 1;
    eax = eax << (ecx & 31);
    ecx = memory<u32>(edx);
    word160 = ecx;
    ecx = memory<u32>(edx + 4);
    edx = memory<u32>(edx + 8);
    word158 = edx;
    word15C = ecx;
    eax &= 3;
    ecx = memory<u32>(entry + eax * 4 - 0x160);
    edx = entry + eax * 4 - 0x160;
    word194 = eax;
    eax = word188;
    memory<u32>(entry + eax * 4 - 0x160) ^= ecx;
    ecx = memory<u32>(entry + eax * 4 - 0x160);
    memory<u32>(edx) ^= ecx;
    edx = memory<u32>(edx);
    memory<u32>(entry + eax * 4 - 0x160) ^= edx;
    ecx = word194;
    x0.f[0] -= memory<float>(entry + eax * 4 - 0x160);
    eax = entry + eax * 4 - 0x160;
    edx = 1;
    edx = edx << (ecx & 31);
    memory<u32>(eax) = x0.u[0];
    x0 = {};
    word1B0 = ecx;
    edx &= 3;
    memory<u32>(entry + edx * 4 - 0x160) = x0.u[0];
    fpu.push(part<float>(word15C, 0));
    fpu.push(part<float>(word160, 0));
    fpu.push(part<float>(word158, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    part<float>(word1B0, 0) = float(fpu.pop());
    enter(c, entry - 0x1B0, game::exe::fn::other::BSP_Math_SqrtFloat, game::exe::fn::other::Dyn_LCPSolver2_BuildConstraintRows + 0xB34);  // Math_SqrtFloat
    part<float>(word194, 0) = float(fpu.pop());
    eax = word178;
    fpu.push(part<float>(word160, 0));
    fpu.push(part<float>(word194, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(part<float>(word15C, 0));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(word15C, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word158, 0), fpu[0]);
    part<float>(word158, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax - 0xC));
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax - 0x10));
    part<float>(word184, 0) = float(fpu.pop());
    fpu.push(part<float>(word15C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word194, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word158, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word184, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(wordF8, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word198, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word160, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[4] = fpu.sub(fpu[0], fpu[4]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(wordF4, 0) = float(fpu.pop());
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordF0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF4, 0));
    fpu.push(part<float>(word12C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(wordF8, 0));
    fpu.push(part<float>(word130, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(wordF0, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word128, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF8, 0));
    fpu.push(part<float>(word194, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF4, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(wordF0, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word128, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word98, 0) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word94, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordB0, 0));
    part<float>(word170, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word94, 0));
    part<float>(word16C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word90, 0));
    part<float>(word168, 0) = float(fpu.pop());
    fpu.push(part<float>(word170, 0));
    fpu.push(part<float>(word16C, 0));
    fpu.push(part<float>(word168, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A288));
    fpu.push(part<float>(word194, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto atC4FE4F;
    word1B0 = ecx;
    part<float>(word1B0, 0) = float(fpu.pop());
    enter(c, entry - 0x1B0, game::exe::fn::other::BSP_Math_SqrtFloat, game::exe::fn::other::Dyn_LCPSolver2_BuildConstraintRows + 0xCE5);  // Math_SqrtFloat
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word170, 0));
    fpu.push(part<float>(word194, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word170, 0) = float(fpu.pop());
    fpu.push(part<float>(word16C, 0));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    part<float>(word16C, 0) = float(fpu.pop());
    fpu[0] = fpu.div(part<float>(word168, 0), fpu[0]);
    part<float>(word168, 0) = float(fpu.pop());
    goto atC4FE69;
atC4FE4F:
    eax = word160;
     fpu.drop();
    ecx = word15C;
    edx = word158;
    word170 = eax;
    word16C = ecx;
    word168 = edx;
atC4FE69:
    fpu.push(part<float>(word138, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x3 = {}; x3.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    x0 = x3;
    fpu.push(part<float>(word168, 0));
    x0.f[0] -= part<float>(word170, 0);
    { const double copy = fpu[0]; fpu.push(copy); }
    word80 = x0.u[0];
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    eax = word80;
    fpu.push(part<float>(word134, 0));
    x0 = x3;
    { const double copy = fpu[0]; fpu.push(copy); }
    x0.f[0] -= part<float>(word16C, 0);
    fpu.push(part<float>(word16C, 0));
    word7C = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = word7C;
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    x0 = x3;
    std::swap(fpu[0], fpu[4]);
    x0.f[0] -= part<float>(word168, 0);
    word78 = x0.u[0];
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    edx = word78;
    memory<u32>(esi - 0x1C) = eax;
    x0 = x3;
    part<float>(word70, 0) = float(fpu.pop());
    memory<u32>(esi - 0x18) = ecx;
    fpu.push(part<float>(word170, 0));
    x0.f[0] -= part<float>(word70, 0);
    { const double copy = fpu[0]; fpu.push(copy); }
    word58 = x0.u[0];
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    eax = word58;
    fpu.push(part<float>(word13C, 0));
    memory<u32>(esi - 0x14) = edx;
    { const double copy = fpu[0]; fpu.push(copy); }
    memory<u32>(esi - 0x10) = eax;
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    eax = word170;
    memory<u32>(esi - 4) = eax;
    fpu[3] = fpu.sub(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word6C, 0) = float(fpu.pop());
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[4] = fpu.sub(fpu[0], fpu[4]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(word6C, 0));
    fpu[0] = -fpu[0];
    part<float>(word54, 0) = float(fpu.pop());
    ecx = word54;
    fpu.push(part<float>(word68, 0));
    memory<u32>(esi - 0xC) = ecx;
    fpu[0] = -fpu[0];
    ecx = word16C;
    part<float>(word50, 0) = float(fpu.pop());
    edx = word50;
    fpu.push(part<float>(word110, 0));
    memory<u32>(esi - 8) = edx;
    { const double copy = fpu[0]; fpu.push(copy); }
    edx = word168;
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    memory<u32>(esi) = ecx;
    fpu.push(part<float>(word10C, 0));
    memory<u32>(esi + 4) = edx;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[5]);
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word40, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[4]);
    fpu.push(part<float>(word114, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[3] = fpu.sub(fpu[0], fpu[3]); fpu.drop();
    eax = word40;
    memory<u32>(esi + 8) = eax;
    std::swap(fpu[0], fpu[2]);
    eax = word100;
    part<float>(word3C, 0) = float(fpu.pop());
    ecx = word3C;
    memory<u32>(esi + 0xC) = ecx;
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word38, 0) = float(fpu.pop());
    edx = word38;
    memory<u32>(esi + 0x10) = edx;
    fpu.push(memory<float>(ebp + 0x50));
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 0x1C));
    part<float>(word28, 0) = float(fpu.pop());
    ecx = word28;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 0x18));
    part<float>(word24, 0) = float(fpu.pop());
    edx = word24;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 0x14));
    memory<u32>(eax - 0x28) = ecx;
    memory<u32>(eax - 0x24) = edx;
    edx = word150;
    part<float>(word20, 0) = float(fpu.pop());
    ecx = word20;
    memory<u32>(eax - 0x20) = ecx;
    fpu.push(memory<float>(ebp + 0x6C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + edx));
    ecx = word154;
    fpu.push(memory<float>(esi - 0x10));
    edx = word174;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0x60));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 0x78));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + edx));
    edx = word150;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(eax - 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x70));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + edx));
    edx = word174;
    fpu.push(memory<float>(ebp + 0x64));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 0x7C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + edx));
    edx = word118;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(edi + edx) = float(fpu.pop());
    edx = word150;
    fpu.push(memory<float>(ebp + 0x74));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + edx));
    edx = word174;
    fpu.push(memory<float>(ebp + 0x68));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 0x80));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + edx));
    edx = word108;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(ecx + edx) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x50));
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 4));
    part<float>(word10, 0) = float(fpu.pop());
    edx = word10;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 4));
    memory<u32>(eax - 0x10) = edx;
    part<float>(word8, 0) = float(fpu.pop());
    edx = wordC;
    memory<u32>(eax - 0xC) = edx;
    edx = word8;
    memory<u32>(eax - 8) = edx;
    fpu.push(memory<float>(ebx + 0x6C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0xC));
    edx = word150;
    fpu.push(memory<float>(esi + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x60));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0x78));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(eax - 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x70));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0xC));
    fpu.push(memory<float>(ebx + 0x64));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 8));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0x7C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x74));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0xC));
    fpu.push(memory<float>(ebx + 0x68));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 8));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0x80));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + edx));
    edx = word174;
    fpu.push(memory<float>(esi - 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 0xC));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + edx));
    ecx = arg1;
    edx = memory<u32>(ecx + 0xEAAC);
    ecx = word164;
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    fpu.push(memory<float>(esi - 0x1C));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp));
    fpu.push(memory<float>(esi - 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebp + 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 0x14));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    fpu.push(memory<float>(ebx + 4));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi));
    fpu.push(memory<float>(esi - 4));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    fpu.push(memory<float>(ebx + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0xC));
    fpu.push(memory<float>(esi + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0xC));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebx + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    fpu[0] = -fpu[0];
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    memory<float>(ecx + edx) = float(fpu.pop());
    fpu.push(memory<float>(eax - 0x24));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 0x18));
    edx = word150;
    fpu.push(memory<float>(eax - 0x28));
    ecx = word118;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 0x1C));
    x1 = {};
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax - 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 0x14));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    fpu.push(memory<float>(edi + edx));
    edx = word174;
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + ecx));
    ecx = word154;
    fpu.push(memory<float>(esi - 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax - 0x1C));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ecx + edx));
    edx = word108;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + edx));
    ecx = wordEC;
    edx = arg1;
    edx = memory<u32>(edx + 0xEAA8);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    fpu.push(memory<float>(esi + ecx));
    ecx = word164;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi));
    ecx += 4;
    fpu.push(memory<float>(eax - 0x10));
    word164 = ecx;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi - 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax - 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    fpu.push(memory<float>(esi + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    fpu.push(memory<float>(esi + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax - 4));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x10));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], part<float>(word194, 0));
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word194, 0) = float(fpu.pop());
    fpu.push(part<float>(word194, 0));
    memory<float>(ecx + edx - 4) = float(fpu.pop());
    ecx = 0x30u;
    word154 += ecx;
    word17C += ecx;
    word178 += ecx;
    eax += ecx;
    edi += ecx;
    esi += ecx;
    { const u32 left = word11C, right = 1, result = u32(left - right); word11C = result; zero = result == 0; }
    word100 = eax;
    if (!zero) goto atC4F360;
    eax = arg1;
    ecx = word104;
atC502E4:
    word140 += 0xC0u;
    ecx += 1;
    { const u32 left = ecx, right = wordCC, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word104 = ecx;
    if (less) goto atC4F190;
atC50303:
    edi = word1AC;
    esi = word1A8;
    ebp = word1A4;
    ebx = word1A0;
    c.esp = entry + 0xC; return;
}
x32::Rep rows[] = {
    {EXE_ROW(fn::ai::AiGroup_DescribeDebug), "lanec6_plain", "enter_A2F6F0", enter_A2F6F0},
    {EXE_ROW(fn::physics::fn_931610), "lanec6_plain", "enter_931610", enter_931610},
    {EXE_ROW(fn::other::Dyn_LCPSolver2_BuildConstraintRows), "lanec6_plain", "enter_C4F140", enter_C4F140},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanec6_plain
extern "C" const x32::Fn k3a_00931610 = game::lanec6_plain::enter_931610; extern "C" void k3_00931610(x32::Cpu& c) { k3a_00931610(c); }   // K3 direct target (17/12 lane B: rebound from lanec_shared/xmenu41c4d0_01.cpp, the row replace_install uses since laneC7)
