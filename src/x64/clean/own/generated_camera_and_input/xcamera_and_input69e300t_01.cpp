// xcamera_and_input69e300t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input69e300t_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input69e300t {
namespace {
// 69E300
// to be polished: plain form, because: plain form asked for
void enter_69E300(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word110 = memory<u32>(entry - 0x110);
    u32 &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118), &word11C = memory<u32>(entry - 0x11C), &word120 = memory<u32>(entry - 0x120);
    u32 &word124 = memory<u32>(entry - 0x124), &word128 = memory<u32>(entry - 0x128), &word12C = memory<u32>(entry - 0x12C), &word130 = memory<u32>(entry - 0x130);
    u32 &word134 = memory<u32>(entry - 0x134), &word138 = memory<u32>(entry - 0x138), &word13C = memory<u32>(entry - 0x13C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_Input_KeyboardKeyDisplayName;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word124 = ebx;
    word128 = ebp;
    word12C = esi;
    word130 = edi;
    esi = edx;
    ebp = 0;
    { const u32 left = esi, right = 0xEu, result = u32(left - right); zero = result == 0; }
    edi = ecx;
    word110 = edi;
    word120 = ebp;
    if (!zero) goto at69E380;
    edx = esi + 0xE;
    ecx = entry - 0x118;
    enter(c, entry - 0x130, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x3E);  // Input_KeyboardKeyDisplayName
    word134 = game::exe::var::text::INVIO;  // "^.INVIO"
    ecx = eax;
    enter(c, entry - 0x134, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x4A);  // NativeString_EqualsCStringInsensitive
    ecx = word114;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    setLow(ebx, u8(eax));
    if (zero) goto at69E36B;
    eax = word118;
    word134 = 1;
    eax += 1;
    word138 = eax;
    word13C = ecx;
    enter(c, entry - 0x13C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x64);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x13C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x6B);  // SizedStoragePool_ReturnBlock
at69E36B:
    if (u8(ebx) == 0) goto at69E380;
    word134 = game::exe::var::text::INDIETRO;  // "^.INDIETRO"
    ecx = edi;
    enter(c, entry - 0x134, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x7B);  // NativeString_Assign
    goto at69E4DF;
at69E380:
    ecx = esi;
    ecx = ecx << 16;
    ecx += 1;
    eax = 0;
    ebx = ebx;
at69E390:
    if (memory<u32>(eax * 4 + game::exe::var::rdata::rdata_CF7F48) == esi) goto at69E3A3;
    eax += 1;
    if (s32(eax) < 20) goto at69E390;
    goto at69E3AA;
at69E3A3:
    ecx = memory<u32>(eax * 4 + game::exe::var::rdata::rdata_CF7F98);
at69E3AA:
    word134 = 0x100u;
    eax = entry - 0x10C;
    word138 = eax;
    word13C = ecx;
    enter(c, entry - 0x13C, memory<u32>(game::exe::var::import::user32_GetKeyNameTextA), game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0xBB);
    eax = entry - 0x10C;
    edx = eax + 1;
at69E3C2:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at69E3C2;
    eax -= edx;
    if (eax == 0) goto at69E4B5;
    eax = entry - 0x10C;
    word120 = ebp;
    word11C = ebp;
    edx = eax + 1;
at69E3E2:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at69E3E2;
    eax -= edx;
    word134 = 1;
    word138 = eax;
    ecx = entry - 0x120;
    enter(c, entry - 0x138, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0xF9);  // NativeString_Resize
    edi = word11C;
    if (edi == ebp) goto at69E417;
    ecx = word120;
    ecx += 1;
    word134 = ecx;
    edx = entry - 0x10C;
    word138 = edx;
    word13C = edi;
    enter(c, entry - 0x13C, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x114);  // _memcpy
at69E417:
    word134 = 1;
    word138 = 2;
    ecx = entry - 0x118;
    word4 = ebp;
    word118 = ebp;
    word114 = ebp;
    enter(c, entry - 0x138, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x133);  // NativeString_Resize
    esi = word114;
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    ebp = word118;
    if (zero) goto at69E451;
    eax = ebp + 1;
    word134 = eax;
    word138 = game::exe::var::rdata::rdata_CF7FF0;
    word13C = esi;
    enter(c, entry - 0x13C, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x14E);  // _memcpy
at69E451:
    ebx = word110;
    ecx = entry - 0x120;
    word134 = ecx;
    word138 = ebx;
    ecx = entry - 0x118;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x138, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x16C);  // NativeString_Concat
    { const u32 result = u32(esi); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at69E48B;
    word134 = 1;
    eax = ebp + 1;
    word138 = eax;
    word13C = esi;
    enter(c, entry - 0x13C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x184);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x13C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x18B);  // SizedStoragePool_ReturnBlock
at69E48B:
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at69E4B1;
    edx = word120;
    word134 = 1;
    edx += 1;
    word138 = edx;
    word13C = edi;
    enter(c, entry - 0x13C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x1AA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x13C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x1B1);  // SizedStoragePool_ReturnBlock
at69E4B1:
    eax = ebx;
    goto at69E4E1;
at69E4B5:
    word134 = 1;
    word138 = ebp;
    ecx = edi;
    memory<u32>(edi) = ebp;
    memory<u32>(edi + 4) = ebp;
    enter(c, entry - 0x138, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x1C4);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    if (eax == ebp) goto at69E4DF;
    ecx = memory<u32>(edi);
    ecx += 1;
    word134 = ecx;
    word138 = game::exe::var::strings::empty;
    word13C = eax;
    enter(c, entry - 0x13C, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName + 0x1DC);  // _memcpy
at69E4DF:
    eax = edi;
at69E4E1:
    ecx = wordC;
    edi = word130;
    esi = word12C;
    ebp = word128;
    ebx = word124;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 69E9E0
// to be polished: plain form, because: plain form asked for
void enter_69E9E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_InputSettings_AppendBindingDisplayText;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word38 = ebx;
    ebx = arg1;
    word3C = ebp;
    ebp = arg2;
    { const u32 left = memory<u32>(ebp + 4), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    word40 = esi;
    word44 = edi;
    word34 = ecx;
    if (carry || zero) goto at69EB2A;
    word48 = game::exe::var::rdata::rdata_CF801C;
    ecx = entry - 0x2C;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x40);  // NativeString_Assign
    word48 = game::exe::var::strings::dot;
    ecx = entry - 0x14;
    word4 = 0;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x56);  // NativeString_Assign
    ecx = memory<u32>(ebp + 4);
    ecx += 1;
    word48 = ecx;
    edx = entry - 0x1C;
    word4C = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x6E);  // NativeString_ConcatInt
    ecx = entry - 0x2C;
    word48 = ecx;
    edx = entry - 0x24;
    word4C = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x84);  // NativeString_Concat
    edi = eax;
    esi = memory<u32>(edi);
    { const u32 result = u32(esi); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at69EA97;
    ebp = memory<u32>(ebx);
    word48 = 1;
    eax = esi + ebp;
    word4C = eax;
    ecx = ebx;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0xA0);  // NativeString_Resize
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(ebx + 4);
    word48 = esi;
    word4C = ecx;
    edx += ebp;
    word50 = edx;
    enter(c, entry - 0x50, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0xB0);  // _memcpy
    ebp = arg2;
at69EA97:
    ecx = word20;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at69EABB;
    eax = word24;
    word48 = 1;
    eax += 1;
    word4C = eax;
    word50 = ecx;
    enter(c, entry - 0x50, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0xD4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0xDB);  // SizedStoragePool_ReturnBlock
at69EABB:
    ecx = word18;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at69EADF;
    eax = word1C;
    word48 = 1;
    eax += 1;
    word4C = eax;
    word50 = ecx;
    enter(c, entry - 0x50, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0xF8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0xFF);  // SizedStoragePool_ReturnBlock
at69EADF:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at69EB03;
    eax = word14;
    word48 = 1;
    eax += 1;
    word4C = eax;
    word50 = ecx;
    enter(c, entry - 0x50, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x11C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x123);  // SizedStoragePool_ReturnBlock
at69EB03:
    ecx = word28;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at69EB2A;
    eax = word2C;
    word48 = 1;
    eax += 1;
    word4C = eax;
    word50 = ecx;
    enter(c, entry - 0x50, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x143);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x14A);  // SizedStoragePool_ReturnBlock
at69EB2A:
    if (memory<u32>(ebp) != 2) goto at69ED09;
    eax = memory<u32>(ebp + 4);
    ecx = memory<u32>(game::exe::var::inputDevices);
    word48 = eax;
    word4C = 2;
    enter(c, entry - 0x4C, game::exe::fn::menu::device, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x165);  // InputBackend_GetDeviceByClassAndIndex_Provisional
    if (eax == 0) goto at69ED09;
    ecx = memory<u32>(ebp + 4);
    word48 = ecx;
    ecx = memory<u32>(game::exe::var::inputDevices);
    word4C = 2;
    enter(c, entry - 0x4C, game::exe::fn::menu::device, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x17E);  // InputBackend_GetDeviceByClassAndIndex_Provisional
    esi = eax;
    if (esi == 0) goto at69ECCC;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    enter(c, entry - 0x44, eax, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x191);
    word48 = eax;
    ecx = entry - 0x2C;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x19B);  // NativeString_Assign
    edi = word34;
    ecx = entry - 0x2C;
    word48 = ecx;
    edx = entry - 0x34;
    edi += 0x60u;
    word4C = edx;
    ecx = edi;
    enter(c, entry - 0x4C, game::exe::fn::other::STL_Tree_Find_StrKeyCI_N24_0069df70, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x1B3);  // STL_Tree_Find_StrKeyCI_N24_0069df70
    eax = word28;
    if (eax == 0) goto at69EBB2;
    ecx = word2C;
    word48 = 1;
    ecx += 1;
    word4C = ecx;
    word50 = eax;
    enter(c, entry - 0x50, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x1CB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x1D2);  // SizedStoragePool_ReturnBlock
at69EBB2:
    eax = memory<u32>(edi + 4);
    word10 = eax;
    eax = word34;
    if (eax == 0) goto at69EBC5;
    if (eax == edi) goto at69EBCA;
at69EBC5:
    enter(c, entry - 0x44, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x1EA);  // LIBCRT_unmatched_00bf6713
at69EBCA:
    ecx = word10;
    if (word30 == ecx) goto at69EC6E;
    edx = memory<u32>(ebp + 0xC);
    ecx = entry - 0x34;
    arg2 = edx;
    enter(c, entry - 0x44, game::exe::fn::menu::fn_69CB10, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x208);
    ecx = memory<u32>(eax + 0xC);
    eax += 8;
    edx = entry - 0x14;
    word14 = eax;
    word48 = edx;
    word10 = ecx;
    eax = entry + 8;
    word4C = eax;
    ecx = entry - 0x1C;
    word50 = ecx;
    ecx = entry - 0x34;
    enter(c, entry - 0x50, game::exe::fn::menu::fn_69CB10, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x22E);
    ecx = eax;
    ecx += 8;
    enter(c, entry - 0x50, game::exe::fn::other::STL_Tree_Find_IntKey_N1C_0069dfe0, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x238);  // STL_Tree_Find_IntKey_N1C_0069dfe0
    ecx = eax;
    enter(c, entry - 0x48, game::exe::fn::menu::fn_69BAE0, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x23F);
    if (u8(eax) == 0) goto at69EC6E;
    edx = memory<u32>(ebp + 0xC);
    eax = entry + 8;
    word48 = eax;
    ecx = entry - 0x14;
    word4C = ecx;
    ecx = entry - 0x34;
    arg2 = edx;
    enter(c, entry - 0x4C, game::exe::fn::menu::fn_69CB10, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x25D);
    ecx = eax;
    ecx += 8;
    enter(c, entry - 0x4C, game::exe::fn::other::STL_Tree_Find_IntKey_N1C_0069dfe0, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x267);  // STL_Tree_Find_IntKey_N1C_0069dfe0
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::menu::fn_69CB40, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x26E);
    eax += 4;
    word48 = eax;
    ecx = ebx;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x279);  // NativeString_Append
    edi = word44;
    esi = word40;
    ebp = word3C;
    ebx = word38;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
at69EC6E:
    eax = memory<u32>(ebp + 0xC);
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x3C);
    word48 = eax;
    ecx = entry - 0x14;
    word4C = ecx;
    ecx = esi;
    enter(c, entry - 0x4C, edx, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x2A0);
    word48 = eax;
    ecx = ebx;
    word4 = 4;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x2B0);  // NativeString_Append
    eax = word10;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at69ECB7;
    ecx = word14;
    ecx += 1;
    word48 = 1;
at69ECA9:
    word4C = ecx;
    word50 = eax;
    enter(c, entry - 0x50, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x2D0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x2D7);  // SizedStoragePool_ReturnBlock
at69ECB7:
    ecx = wordC;
    edi = word44;
    esi = word40;
    ebp = word3C;
    ebx = word38;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
at69ECCC:
    word48 = game::exe::var::text::FE_pc_cs_unknown;  // "FE_pc.cs_unknown"
    ecx = entry - 0x2C;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x2FA);  // NativeString_Assign
    eax = entry - 0x2C;
    word48 = eax;
    ecx = ebx;
    word4 = 5;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x30E);  // NativeString_Append
    eax = word28;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at69ECB7;
    ecx = word2C;
    word48 = 1;
    ecx += 1;
    goto at69ECA9;
at69ED09:
    if (memory<u32>(ebp) != 0) goto at69ED75;
    edx = memory<u32>(ebp + 0xC);
    ecx = entry - 0x14;
    enter(c, entry - 0x44, game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x33B);  // Input_KeyboardKeyDisplayName
    ebp = eax;
    esi = memory<u32>(ebp);
    { const u32 result = u32(esi); zero = result == 0; }
    word4 = 6;
    if (zero) goto at69ED4E;
    edi = memory<u32>(ebx);
    word48 = 1;
    edx = esi + edi;
    word4C = edx;
    ecx = ebx;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x35B);  // NativeString_Resize
    eax = memory<u32>(ebp + 4);
    ecx = memory<u32>(ebx + 4);
    word48 = esi;
    word4C = eax;
    ecx += edi;
    word50 = ecx;
    enter(c, entry - 0x50, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x36B);  // _memcpy
at69ED4E:
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at69ED75;
    eax = word14;
    word48 = 1;
    eax += 1;
    word4C = eax;
    word50 = ecx;
    enter(c, entry - 0x50, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x38E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x50, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x395);  // SizedStoragePool_ReturnBlock
at69ED75:
    eax = word34;
    edx = memory<u32>(eax + 0x28);
    esi = memory<u32>(edx);
    eax += 0x24u;
    edi = eax;
    arg1 = eax;
    word34 = edi;
    word30 = esi;
at69ED90:
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = memory<u32>(eax + 4);
    if (zero) goto at69ED9B;
    if (edi == eax) goto at69EDA0;
at69ED9B:
    enter(c, entry - 0x44, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x3C0);  // LIBCRT_unmatched_00bf6713
at69EDA0:
    if (esi == ebp) goto at69ECB7;
    if (edi != 0) goto at69EDB1;
    enter(c, entry - 0x44, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x3D1);  // LIBCRT_unmatched_00bf6713
at69EDB1:
    if (esi != memory<u32>(edi + 4)) goto at69EDBB;
    enter(c, entry - 0x44, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x3DB);  // LIBCRT_unmatched_00bf6713
at69EDBB:
    eax = arg2;
    ecx = memory<u32>(eax);
    if (ecx != memory<u32>(esi + 0x14)) goto at69EE01;
    edx = memory<u32>(eax + 0xC);
    if (edx != memory<u32>(esi + 0x20)) goto at69EE01;
    if (esi != memory<u32>(edi + 4)) goto at69EDD8;
    enter(c, entry - 0x44, game::exe::fn::crt::invalidParameter, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x3F8);  // LIBCRT_unmatched_00bf6713
at69EDD8:
    edi = memory<u32>(esi + 0xC);
    if (edi == 0) goto at69EE01;
    ebp = memory<u32>(ebx);
    word48 = 1;
    eax = edi + ebp;
    word4C = eax;
    ecx = ebx;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x40E);  // NativeString_Resize
    ecx = memory<u32>(esi + 0x10);
    edx = memory<u32>(ebx + 4);
    word48 = edi;
    word4C = ecx;
    edx += ebp;
    word50 = edx;
    enter(c, entry - 0x50, game::exe::fn::other::memcpy, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x41E);  // _memcpy
at69EE01:
    ecx = entry - 0x34;
    enter(c, entry - 0x44, game::exe::fn::other::STL_Tree_Inc_StrKeyCI_N2C_0069c0f0, game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText + 0x42A);  // STL_Tree_Inc_StrKeyCI_N2C_0069c0f0
    esi = word30;
    edi = word34;
    eax = arg1;
    goto at69ED90;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::camera::BSP_Input_KeyboardKeyDisplayName), "auto_camera_and_input", "Input_KeyboardKeyDisplayName", enter_69E300},
    {s32(game::exe::fn::camera::BSP_InputSettings_AppendBindingDisplayText), "auto_camera_and_input", "InputSettings_AppendBindingDisplayText", enter_69E9E0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0069E9E0 = &::game::xcamera_and_input69e300t::enter_69E9E0; extern "C" void k3_0069E9E0(x32::Cpu& c) { k3a_0069E9E0(c); }   // K3 direct target (batch 6: adapter of this module)
