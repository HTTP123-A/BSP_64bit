// xphysics408340_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysics408340_lc5_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xphysics408340_lc5 {
namespace {
// 40D860
// to be polished: plain form, because: plain form asked for
void enter_40D860(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    push(c, esi);
    push(c, edi);
    push(c, game::exe::var::data::data_109ED34);
    enter(c, esp, memory<u32>(game::exe::var::imports::enterCriticalSection), game::exe::fn::other::Mit_PoolAllocator_20_128_Allocate_0040D860 + 0xD);
    memory<u32>(game::exe::var::data::data_109ED4C) += 1;
    if (memory<u32>(game::exe::var::data::data_109ED5C) != 0xFFFFFFFFu) goto at40D932;
    eax = memory<u32>(game::exe::var::data::data_109ED54);
    push(c, 0xD04u);
    memory<u32>(game::exe::var::data::data_109ED5C) = eax;
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::other::Mit_PoolAllocator_20_128_Allocate_0040D860 + 0x35);  // operator_new_00bf681b
    esp += 4;
    if (eax == 0) goto at40D8AB;
    edi = memory<u32>(game::exe::var::data::data_109ED5C);
    enter(c, esp, game::exe::fn::other::Mit_PoolAllocator_20_128_PageConstruct_0040DA40, game::exe::fn::other::Mit_PoolAllocator_20_128_Allocate_0040D860 + 0x47);  // Mit_PoolAllocator_20_128_PageConstruct_0040DA40
    edi = eax;
    goto at40D8AD;
at40D8AB:
    edi = 0;
at40D8AD:
    eax = memory<u32>(game::exe::var::data::data_109ED58);
    if (memory<u32>(game::exe::var::data::data_109ED54) != eax) goto at40D917;
    eax += 1;
    eax += eax;
    ecx = eax * 4;
    push(c, ecx);
    memory<u32>(game::exe::var::data::data_109ED58) = eax;
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::other::Mit_PoolAllocator_20_128_Allocate_0040D860 + 0x71);  // operator_new
    esi = eax;
    eax = 0;
    esp += 4;
    if (memory<u32>(game::exe::var::data::data_109ED54) <= eax) goto at40D8FF;
    ecx = esi;
at40D8E2:
    if (ecx == 0) goto at40D8F1;
    edx = memory<u32>(game::exe::var::data::data_109ED50);
    edx = memory<u32>(edx + eax * 4);
    memory<u32>(ecx) = edx;
at40D8F1:
    eax += 1;
    ecx += 4;
    if (eax < memory<u32>(game::exe::var::data::data_109ED54)) goto at40D8E2;
at40D8FF:
    eax = memory<u32>(game::exe::var::data::data_109ED50);
    if (eax == 0) goto at40D911;
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::other::Mit_PoolAllocator_20_128_Allocate_0040D860 + 0xAE);  // _free_00bf6989
    esp += 4;
at40D911:
    memory<u32>(game::exe::var::data::data_109ED50) = esi;
at40D917:
    eax = memory<u32>(game::exe::var::data::data_109ED50);
    ecx = memory<u32>(game::exe::var::data::data_109ED54);
    eax = eax + ecx * 4;
    if (eax == 0) goto at40D92B;
    memory<u32>(eax) = edi;
at40D92B:
    memory<u32>(game::exe::var::data::data_109ED54) += 1;
at40D932:
    edx = memory<u32>(game::exe::var::data::data_109ED50);
    eax = memory<u32>(game::exe::var::data::data_109ED5C);
    eax = memory<u32>(edx + eax * 4);
    memory<u16>(eax + 0xD00) = u16(memory<u16>(eax + 0xD00) + 0xFFFFu);
    ecx = memory<u16>(eax + 0xD00);
    { const u16 result = u16(u16(ecx)); zero = result == 0; }
    edx = u16(ecx);
    edx = memory<u16>(eax + edx * 2 + 0xC00);
    edx = edx + edx * 2;
    esi = eax + edx * 8;
    if (!zero) goto at40D9AB;
    eax = memory<u32>(game::exe::var::data::data_109ED5C);
    ecx = memory<u32>(game::exe::var::data::data_109ED54);
    eax += 1;
    { const u32 left = eax, right = ecx, result = u32(left - right); carry = left < right; }
    memory<u32>(game::exe::var::data::data_109ED5C) = 0xFFFFFFFFu;
    if (!carry) goto at40D9AB;
    edx = memory<u32>(game::exe::var::data::data_109ED50);
    goto at40D990;
at40D990:
    edi = memory<u32>(edx + eax * 4);
    if (memory<u16>(edi + 0xD00) != 0) goto at40D9A6;
    eax += 1;
    if (eax < ecx) goto at40D990;
    goto at40D9AB;
at40D9A6:
    memory<u32>(game::exe::var::data::data_109ED5C) = eax;
at40D9AB:
    memory<u32>(game::exe::var::data::data_109ED4C) -= 1;
    push(c, game::exe::var::data::data_109ED34);
    enter(c, esp, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::other::Mit_PoolAllocator_20_128_Allocate_0040D860 + 0x15D);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    c.esp = esp + 4; return;
}

// 426650
// to be polished: plain form, because: plain form asked for
void enter_426650(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_AutoTest_NextMpakScene);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xF4u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = ecx;
at426677:
    eax = memory<u32>(ebp + 0x18);
    eax -= 2;
    if (eax == 0) goto at42668D;
    setLow(eax, (s32(memory<u32>(ebp + 0x1C)) >= 100) ? 1 : 0);
    ebx = 0;
    goto at426B4A;
at42668D:
    if (s32(memory<u32>(ebp + 0x28)) >= 7) goto at426B2F;
at426697:
    push(c, 1);
    ebx = 0;
    push(c, 1);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x1E) = u8(0);
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x63);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at4266D1;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::strings::dot);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x7E);  // _memcpy
    esp += 0xCu;
at4266D1:
    edx = memory<u32>(ebp + 0x18);
    esi = memory<u32>(edx * 4 + game::exe::var::data::data_E08048);
    eax = esi;
    memory<u32>(esp + 0x10C) = ebx;
    memory<u32>(esp + 0x40) = ebx;
    memory<u32>(esp + 0x44) = ebx;
    edx = eax + 1;
at4266F0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at4266F0;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x48;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0xB7);  // NativeString_Resize
    edi = memory<u32>(esp + 0x44);
    if (edi == ebx) goto at426721;
    eax = memory<u32>(esp + 0x40);
    eax += 1;
    push(c, eax);
    push(c, esi);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0xCE);  // _memcpy
    esp += 0xCu;
at426721:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x114) = u8(1);
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0xEE);  // NativeString_Resize
    esi = memory<u32>(esp + 0x34);
    if (esi == ebx) goto at42675C;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::MPakScenes);  // "MPakScenes."
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x109);  // _memcpy
    esp += 0xCu;
at42675C:
    edx = esp + 0x40;
    push(c, edx);
    eax = esp + 0x80;
    push(c, eax);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x114) = u8(2);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x12A);  // NativeString_Concat
    ecx = esp + 0x18;
    push(c, ecx);
    edx = esp + 0x70;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x114) = u8(3);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x143);  // NativeString_Concat
    ecx = memory<u32>(ebp + 0x1C);
    push(c, ecx);
    edx = esp + 0x24;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x114) = u8(4);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x15B);  // NativeString_ConcatInt
    eax = memory<u32>(esp + 0x70);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(6);
    if (zero) goto at4267D2;
    ecx = memory<u32>(esp + 0x6C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x17B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x182);  // SizedStoragePool_ReturnBlock
at4267D2:
    ecx = memory<u32>(esp + 0x80);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(7);
    if (zero) goto at4267FC;
    eax = memory<u32>(esp + 0x7C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x1A5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x1AC);  // SizedStoragePool_ReturnBlock
at4267FC:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(8);
    if (zero) goto at42681F;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x1C8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x1CF);  // SizedStoragePool_ReturnBlock
at42681F:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(9);
    if (zero) goto at426842;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x1EB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x1F2);  // SizedStoragePool_ReturnBlock
at426842:
    ecx = memory<u32>(esp + 0x1C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(0xAu);
    if (zero) goto at426869;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x212);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x219);  // SizedStoragePool_ReturnBlock
at426869:
    ecx = memory<u32>(game::exe::var::theGame);
    eax = esp + 0xC4;
    ecx += 0x1A0Cu;
    push(c, eax);
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x232);  // LuaStateOwner_GetGlobals
    ecx = esp + 0x16;
    push(c, ecx);
    edx = esp + 0x24;
    push(c, edx);
    ecx = esp + 0xA4;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x118) = u8(0xBu);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ResolveDotPath, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x253);  // LuaObject_ResolveDotPath
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x10C) = u8(0xDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x267);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x16) == 0) goto at426926;
    ecx = esp + 0x9C;
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x27A);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at426926;
    edx = memory<u32>(ebp + 0x28);
    edx += 1;
    push(c, edx);
    eax = esp + 0x5C;
    push(c, eax);
    ecx = esp + 0xA4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x296);  // LuaObject_GetByIndex
    ecx = esp + 0x58;
    memory<u8>(esp + 0x10C) = u8(0xEu);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x2A7);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at42690C;
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x2B4);  // LuaObject_GetInteger
    if (eax != 0) goto at426A8F;
at42690C:
    memory<u32>(ebp + 0x28) += 1;
    ecx = esp + 0x58;
    memory<u8>(esp + 0x10C) = u8(0xDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x2D1);  // LuaObject_Destruct
    goto at426A42;
at426926:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x58;
    memory<u32>(esp + 0x58) = ebx;
    memory<u32>(esp + 0x5C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x2EB);  // NativeString_Resize
    edi = memory<u32>(esp + 0x54);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x50);
    if (zero) goto at426959;
    ecx = ebx + 1;
    push(c, ecx);
    push(c, game::exe::var::text::MPakScenes_Modes);  // "MPakScenes.Modes."
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x306);  // _memcpy
    esp += 0xCu;
at426959:
    edx = memory<u32>(ebp + 0x28);
    push(c, edx);
    eax = esp + 0x98;
    push(c, eax);
    ecx = esp + 0x58;
    memory<u8>(esp + 0x114) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x326);  // NativeString_ConcatInt
    esi = eax;
    ecx = memory<u32>(game::exe::var::theGame);
    edx = esp + 0xD8;
    ecx += 0x1A0Cu;
    push(c, edx);
    memory<u8>(esp + 0x110) = u8(0x10u);
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x349);  // LuaStateOwner_GetGlobals
    ecx = esp + 0x16;
    push(c, ecx);
    push(c, esi);
    edx = esp + 0x60;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x118) = u8(0x11u);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ResolveDotPath, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x363);  // LuaObject_ResolveDotPath
    ecx = esp + 0xD8;
    memory<u8>(esp + 0x10C) = u8(0x13u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x377);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x98);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(0x14u);
    if (zero) goto at4269F4;
    ecx = memory<u32>(esp + 0x94);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x39D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x3A4);  // SizedStoragePool_ReturnBlock
at4269F4:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(0x15u);
    if (zero) goto at426A13;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x3BC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x3C3);  // SizedStoragePool_ReturnBlock
at426A13:
    if (memory<u8>(esp + 0x16) == 0) goto at426A2B;
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x3D3);  // LuaObject_GetInteger
    if (eax != 0) goto at426AE0;
at426A2B:
    memory<u32>(ebp + 0x28) += 1;
    ecx = esp + 0x58;
    memory<u8>(esp + 0x10C) = u8(0xDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x3F0);  // LuaObject_Destruct
    ebx = 0;
at426A42:
    ecx = esp + 0x9C;
    memory<u8>(esp + 0x10C) = u8(0xAu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x406);  // LuaObject_Destruct
    ecx = memory<u32>(esp + 0x24);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10C) = 0xFFFFFFFFu;
    if (zero) goto at426A80;
    eax = memory<u32>(esp + 0x20);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x429);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x430);  // SizedStoragePool_ReturnBlock
at426A80:
    if (s32(memory<u32>(ebp + 0x28)) < 7) goto at426697;
    goto at426B31;
at426A8F:
    ecx = esp + 0x58;
    memory<u8>(esp + 0x10C) = u8(0xDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x450);  // LuaObject_Destruct
    ecx = esp + 0x9C;
    memory<u8>(esp + 0x10C) = u8(0xAu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x464);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x10C) = 0xFFFFFFFFu;
    if (zero) goto at426B31;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x487);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x48E);  // SizedStoragePool_ReturnBlock
    goto at426B31;
at426AE0:
    ecx = esp + 0x58;
    memory<u8>(esp + 0x10C) = u8(0xDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x4A1);  // LuaObject_Destruct
    ecx = esp + 0x9C;
    memory<u8>(esp + 0x10C) = u8(0xAu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x4B5);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x24);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x10C) = 0xFFFFFFFFu;
    if (zero) goto at426B2F;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x4D8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x4DF);  // SizedStoragePool_ReturnBlock
at426B2F:
    ebx = 0;
at426B31:
    setLow(eax, (s32(memory<u32>(ebp + 0x28)) >= 7) ? 1 : 0);
    if (u8(eax) == 0) goto at426B43;
    memory<u32>(ebp + 0x1C) += 1;
    memory<u32>(ebp + 0x28) = ebx;
at426B43:
    setLow(eax, (s32(memory<u32>(ebp + 0x1C)) >= 100) ? 1 : 0);
at426B4A:
    if (u8(eax) == 0) goto at426B55;
    memory<u32>(ebp + 0x18) += 1;
    memory<u32>(ebp + 0x1C) = ebx;
at426B55:
    if (s32(memory<u32>(ebp + 0x18)) >= 6) goto at426E3D;
    if (memory<u32>(ebp + 8) != 2) goto at426E3D;
    push(c, 1);
    push(c, 1);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = ebx;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x52E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebx) goto at426B9C;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::strings::dot);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x549);  // _memcpy
    esp += 0xCu;
at426B9C:
    edx = memory<u32>(ebp + 0x18);
    esi = memory<u32>(edx * 4 + game::exe::var::data::data_E08048);
    eax = esi;
    memory<u32>(esp + 0x10C) = 0x16u;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    edx = eax + 1;
    edi = edi;
at426BC0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at426BC0;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x587);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x3C);
    edi = 0;
    if (ebx == edi) goto at426BF3;
    eax = memory<u32>(esp + 0x38);
    eax += 1;
    push(c, eax);
    push(c, esi);
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x5A0);  // _memcpy
    esp += 0xCu;
at426BF3:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x50;
    memory<u8>(esp + 0x114) = u8(0x17u);
    memory<u32>(esp + 0x50) = edi;
    memory<u32>(esp + 0x54) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x5C0);  // NativeString_Resize
    edi = memory<u32>(esp + 0x4C);
    if (edi == 0) goto at426C2E;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::MPakScenes);  // "MPakScenes."
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x5DB);  // _memcpy
    esp += 0xCu;
at426C2E:
    edx = esp + 0x38;
    push(c, edx);
    eax = esp + 0x88;
    push(c, eax);
    ecx = esp + 0x50;
    memory<u8>(esp + 0x114) = u8(0x18u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x5FC);  // NativeString_Concat
    ecx = esp + 0x28;
    push(c, ecx);
    edx = esp + 0x78;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x114) = u8(0x19u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x615);  // NativeString_Concat
    ecx = memory<u32>(ebp + 0x1C);
    push(c, ecx);
    edx = esp + 0x90;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x114) = u8(0x1Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x630);  // NativeString_ConcatInt
    esi = eax;
    ecx = memory<u32>(game::exe::var::theGame);
    eax = esp + 0xEC;
    ecx += 0x1A0Cu;
    push(c, eax);
    memory<u8>(esp + 0x110) = u8(0x1Bu);
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x653);  // LuaStateOwner_GetGlobals
    ecx = esp + 0x17;
    push(c, ecx);
    push(c, esi);
    edx = esp + 0xB8;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x118) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ResolveDotPath, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x670);  // LuaObject_ResolveDotPath
    ecx = esp + 0xEC;
    memory<u8>(esp + 0x10C) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x684);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x90);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(0x1Fu);
    if (zero) goto at426D01;
    ecx = memory<u32>(esp + 0x8C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x6AA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x6B1);  // SizedStoragePool_ReturnBlock
at426D01:
    ecx = memory<u32>(esp + 0x78);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(0x20u);
    if (zero) goto at426D28;
    eax = memory<u32>(esp + 0x74);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x6D1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x6D8);  // SizedStoragePool_ReturnBlock
at426D28:
    ecx = memory<u32>(esp + 0x88);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(0x21u);
    if (zero) goto at426D55;
    eax = memory<u32>(esp + 0x84);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x6FE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x705);  // SizedStoragePool_ReturnBlock
at426D55:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(0x22u);
    if (zero) goto at426D78;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x721);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x728);  // SizedStoragePool_ReturnBlock
at426D78:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(0x23u);
    if (zero) goto at426D9B;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x744);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x74B);  // SizedStoragePool_ReturnBlock
at426D9B:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x10C) = u8(0x24u);
    if (zero) goto at426DC2;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x76B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x772);  // SizedStoragePool_ReturnBlock
at426DC2:
    if (memory<u8>(esp + 0x17) == 0) goto at426DFF;
    ecx = esp + 0xB0;
    enter(c, esp, game::exe::fn::mission::isWhole, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x785);  // LuaObject_IsInteger
    if (u8(eax) == 0) goto at426DE9;
    ecx = esp + 0xB0;
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x795);  // LuaObject_GetInteger
    if (eax != 0) goto at426E26;
at426DE9:
    ecx = esp + 0xB0;
    enter(c, esp, game::exe::fn::luaObject::isTable, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x7A5);  // LuaObject_IsTable
    if (u8(eax) == 0) goto at426DFF;
    if (memory<u32>(ebp + 0x18) == 2) goto at426E26;
at426DFF:
    memory<u32>(ebp + 0x1C) += 1;
    ecx = esp + 0xB0;
    memory<u32>(ebp + 0x28) = 0;
    memory<u32>(esp + 0x10C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x7D1);  // LuaObject_Destruct
    goto at426677;
at426E26:
    ecx = esp + 0xB0;
    memory<u32>(esp + 0x10C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::files::BSP_AutoTest_NextMpakScene + 0x7ED);  // LuaObject_Destruct
at426E3D:
    ecx = memory<u32>(esp + 0x104);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 42ED80
// to be polished: plain form, because: plain form asked for
void enter_42ED80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    word4 = esi;
    word8 = edi;
    edi = ecx;
    esi = memory<u32>(edi + 0x48);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(edi + 0x150) = x0.u[0];
    if (zero) goto at42EDBD;
at42EDA0:
    eax = memory<u32>(esi);
    fpu.push(memory<float>(edi + 0x150));
    edx = memory<u32>(eax + 0xF4);
    wordC = ecx;
    ecx = esi;
    part<float>(wordC, 0) = float(fpu.pop());
    enter(c, entry - 0xC, edx, game::exe::fn::planes::setInvincible + 0x36);
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at42EDA0;
at42EDBD:
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Mit_PoolAllocator_20_128_Allocate_0040D860), "lanec_physics", "Mit_PoolAllocator_20_128_Allocate", enter_40D860},
    {s32(game::exe::fn::files::BSP_AutoTest_NextMpakScene), "lanec_physics", "AutoTest_NextMpakScene", enter_426650},
    {s32(game::exe::fn::planes::setInvincible), "lanec_physics", "MissionEntity_SetInvincible", enter_42ED80},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0040D860 = &::game::xphysics408340_lc5::enter_40D860; extern "C" void k3_0040D860(x32::Cpu& c) { k3a_0040D860(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00426650 = &::game::xphysics408340_lc5::enter_426650; extern "C" void k3_00426650(x32::Cpu& c) { k3a_00426650(c); }   // K3 direct target (batch 6: adapter of this module)
