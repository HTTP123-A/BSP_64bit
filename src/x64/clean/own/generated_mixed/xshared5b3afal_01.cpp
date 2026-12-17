// xshared5b3afal_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared5b3afal_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared5b3afal {
namespace {
// 5C81F0
// to be polished: plain form, because: plain form asked for
void enter_5C81F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionRecord_CopyConstruct_Provisional;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    word18 = ebp;
    word1C = esi;
    esi = ecx;
    word20 = edi;
    edi = arg1;
    ebx = 0;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word10 = esi;
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    if (zero) goto at5C8240;
    eax = memory<u32>(edi);
    word24 = 1;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x39);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at5C8240;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word24 = eax;
    eax = memory<u32>(edi + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x4D);  // _memcpy
at5C8240:
    word4 = ebx;
    ebx = esi + 8;
    ebp = edi + 8;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8281;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x78);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8281;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x8E);  // _memcpy
at5C8281:
    ebx = esi + 0x10;
    ebp = edi + 0x10;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C82C3;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0xBA);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C82C3;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebx + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0xD0);  // _memcpy
at5C82C3:
    ebx = esi + 0x18;
    ebp = edi + 0x18;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8305;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0xFC);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8305;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebx + 4);
    word24 = eax;
    eax = memory<u32>(ebp + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x112);  // _memcpy
at5C8305:
    ebx = esi + 0x20;
    ebp = edi + 0x20;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8347;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x13E);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8347;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x154);  // _memcpy
at5C8347:
    ebx = esi + 0x28;
    ebp = edi + 0x28;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8389;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x180);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8389;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebx + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x196);  // _memcpy
at5C8389:
    ebx = esi + 0x30;
    ebp = edi + 0x30;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C83CB;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x1C2);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C83CB;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebx + 4);
    word24 = eax;
    eax = memory<u32>(ebp + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x1D8);  // _memcpy
at5C83CB:
    ebx = esi + 0x38;
    ebp = edi + 0x38;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C840D;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x204);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C840D;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x21A);  // _memcpy
at5C840D:
    ebx = esi + 0x40;
    ebp = edi + 0x40;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C844F;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x246);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C844F;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebx + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x25C);  // _memcpy
at5C844F:
    ebx = esi + 0x48;
    ebp = edi + 0x48;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8491;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x288);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8491;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebx + 4);
    word24 = eax;
    eax = memory<u32>(ebp + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x29E);  // _memcpy
at5C8491:
    ebx = esi + 0x50;
    ebp = edi + 0x50;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(9);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C84D3;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x2CA);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C84D3;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x2E0);  // _memcpy
at5C84D3:
    ebx = esi + 0x58;
    ebp = edi + 0x58;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8515;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x30C);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8515;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebx + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x322);  // _memcpy
at5C8515:
    eax = memory<u32>(edi + 0x60);
    memory<u32>(esi + 0x60) = eax;
    ecx = memory<u32>(edi + 0x64);
    memory<u32>(esi + 0x64) = ecx;
    edx = memory<u32>(edi + 0x68);
    memory<u32>(esi + 0x68) = edx;
    fpu.push(memory<float>(edi + 0x6C));
    memory<float>(esi + 0x6C) = float(fpu.pop());
    eax = edi + 0x78;
    fpu.push(memory<float>(edi + 0x70));
    word24 = eax;
    memory<float>(esi + 0x70) = float(fpu.pop());
    ecx = esi + 0x78;
    fpu.push(memory<float>(edi + 0x74));
    part<u8>(word4, 0) = u8(0xBu);
    memory<float>(esi + 0x74) = float(fpu.pop());
    enter(c, entry - 0x24, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x35A);  // STL_CheckedNativeStringVector_CopyConstruct_00557BC0
    ecx = edi + 0x88;
    word24 = ecx;
    ecx = esi + 0x88;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x24, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x371);  // STL_CheckedDwordVector_CopyConstruct_004F6210
    ebx = esi + 0x98;
    ebp = edi + 0x98;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xDu);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C85A9;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x3A0);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C85A9;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x3B6);  // _memcpy
at5C85A9:
    memory<u32>(esi + 0xA0) = 0;
    eax = memory<u32>(edi + 0xA0);
    if (eax == 0) goto at5C85CD;
    memory<u32>(esi + 0xA0) = eax;
    eax += 4;
    word24 = eax;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x3DD);
at5C85CD:
    ecx = memory<u32>(edi + 0xA4);
    memory<u32>(esi + 0xA4) = ecx;
    edx = memory<u32>(edi + 0xA8);
    word24 = game::exe::fn::script::BSP_MissionSideBlock_Destruct;
    memory<u32>(esi + 0xA8) = edx;
    eax = memory<u32>(edi + 0xAC);
    word28 = game::exe::fn::script::BSP_MissionSideBlock_CopyConstruct;
    memory<u32>(esi + 0xAC) = eax;
    ecx = memory<u32>(edi + 0xB0);
    word2C = 2;
    word30 = 0x154u;
    memory<u32>(esi + 0xB0) = ecx;
    edx = memory<u32>(edi + 0xB4);
    eax = edi + 0xB8;
    word34 = eax;
    ecx = esi + 0xB8;
    word38 = ecx;
    part<u8>(word4, 0) = u8(0xFu);
    memory<u32>(esi + 0xB4) = edx;
    enter(c, entry - 0x38, game::exe::fn::other::fn_BF9A96, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x442);
    setLow(edx, memory<u8>(edi + 0x360));
    memory<u8>(esi + 0x360) = u8(u8(edx));
    fpu.push(memory<float>(edi + 0x364));
    memory<float>(esi + 0x364) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x368));
    memory<float>(esi + 0x368) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x36C));
    memory<float>(esi + 0x36C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x370));
    memory<float>(esi + 0x370) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x374));
    memory<float>(esi + 0x374) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x378));
    memory<float>(esi + 0x378) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x37C));
    memory<float>(esi + 0x37C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x380));
    memory<float>(esi + 0x380) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x384));
    memory<float>(esi + 0x384) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x388));
    memory<float>(esi + 0x388) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x38C));
    memory<float>(esi + 0x38C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x390));
    memory<float>(esi + 0x390) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x394));
    memory<float>(esi + 0x394) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x398));
    memory<float>(esi + 0x398) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x39C));
    memory<float>(esi + 0x39C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3A0));
    memory<float>(esi + 0x3A0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3A4));
    memory<float>(esi + 0x3A4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3A8));
    memory<float>(esi + 0x3A8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3AC));
    memory<float>(esi + 0x3AC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3B0));
    memory<float>(esi + 0x3B0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3B4));
    memory<float>(esi + 0x3B4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3B8));
    memory<float>(esi + 0x3B8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3BC));
    memory<float>(esi + 0x3BC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C0));
    memory<float>(esi + 0x3C0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C4));
    memory<float>(esi + 0x3C4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C8));
    memory<float>(esi + 0x3C8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3CC));
    memory<float>(esi + 0x3CC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3D0));
    memory<float>(esi + 0x3D0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3D4));
    memory<float>(esi + 0x3D4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3D8));
    edi += 0x428u;
    memory<float>(esi + 0x3D8) = float(fpu.pop());
    word24 = edi;
    fpu.push(memory<float>(edi - 0x4C));
    ecx = esi + 0x428;
    memory<float>(esi + 0x3DC) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x48));
    memory<float>(esi + 0x3E0) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x44));
    memory<float>(esi + 0x3E4) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x40));
    memory<float>(esi + 0x3E8) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x3C));
    memory<float>(esi + 0x3EC) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x38));
    memory<float>(esi + 0x3F0) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x34));
    memory<float>(esi + 0x3F4) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x30));
    memory<float>(esi + 0x3F8) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x2C));
    memory<float>(esi + 0x3FC) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x28));
    memory<float>(esi + 0x400) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x24));
    memory<float>(esi + 0x404) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x20));
    memory<float>(esi + 0x408) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x1C));
    memory<float>(esi + 0x40C) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x18));
    memory<float>(esi + 0x410) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x14));
    memory<float>(esi + 0x414) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x10));
    memory<float>(esi + 0x418) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0xC));
    memory<float>(esi + 0x41C) = float(fpu.pop());
    fpu.push(memory<float>(edi - 8));
    memory<float>(esi + 0x420) = float(fpu.pop());
    setLow(eax, memory<u8>(edi - 4));
    memory<u8>(esi + 0x424) = u8(u8(eax));
    enter(c, entry - 0x24, game::exe::fn::other::fn_5C69A0, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x673);
    ecx = wordC;
    edi = word20;
    eax = esi;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional), "auto_mixed", "MissionRecord_CopyConstruct_Provisional", enter_5C81F0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005C81F0 = &::game::xshared5b3afal::enter_5C81F0; extern "C" void k3_005C81F0(x32::Cpu& c) { k3a_005C81F0(c); }   // K3 direct target (batch 6: adapter of this module)
