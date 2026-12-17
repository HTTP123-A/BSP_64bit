// xmenu50ce70b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu50ce70b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu50ce70b {
namespace {
// 50CE70
// to be polished: plain form, because: plain form asked for
void enter_50CE70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_TacticalLibraryScreen_LoadUnitLib);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x63Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    push(c, edi);
    ecx = esp + 0x180;
    memory<u32>(esp + 0x54) = esi;
    enter(c, esp, game::exe::fn::mission::constructScripts, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x37);  // LuaStateOwner_Construct
    ebx = 0;
    push(c, 4);
    ecx = esp + 0x184;
    memory<u32>(esp + 0x658) = ebx;
    enter(c, esp, game::exe::fn::mission::openScripts, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x4E);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x1Eu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x63);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at50CEF1;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Scripts_datatables_UnitLib_lua);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x7E);  // _memcpy
    esp += 0xCu;
at50CEF1:
    push(c, ebx);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esp + 0x188;
    memory<u8>(esp + 0x65C) = u8(1);
    enter(c, esp, game::exe::fn::mission::runFile, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x9B);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(u8(ebx));
    if (zero) goto at50CF31;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0xBA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0xC1);  // SizedStoragePool_ReturnBlock
at50CF31:
    eax = esp + 0x16C;
    push(c, eax);
    ecx = esp + 0x184;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0xD5);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::UnitLib);  // "UnitLib"
    ecx = esp + 0x15C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x65C) = u8(2);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0xF1);  // LuaObject_GetByName
    ecx = esp + 0x16C;
    memory<u8>(esp + 0x654) = u8(4);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x105);  // LuaObject_Destruct
    ecx = esp + 0xA8;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x111);  // LuaObject_Construct
    esi += 0x318u;
    memory<u8>(esp + 0x654) = u8(5);
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = esi;
at50CF97:
    eax = memory<u32>(esp + 0x38);
    eax += 1;
    push(c, eax);
    edx = esp + 0xC0;
    push(c, edx);
    ecx = esp + 0x160;
    memory<u32>(esp + 0x60) = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x147);  // LuaObject_GetByIndex
    push(c, game::exe::var::text::GroupName);  // "GroupName"
    eax = esp + 0x6C;
    push(c, eax);
    ecx = esp + 0xC4;
    memory<u8>(esp + 0x65C) = u8(6);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x165);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x654) = u8(7);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x174);  // LuaObject_GetString
    ebp = eax;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = ebp;
    if (zero) goto at50D000;
    edx = eax + 1;
at50CFF1:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at50CFF1;
    eax -= edx;
    edi = eax;
    goto at50D002;
at50D000:
    edi = 0;
at50D002:
    ecx = memory<u32>(esi);
    if (edi == ecx) goto at50D069;
    if (edi != ebx) goto at50D02D;
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at50D026;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x1AF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x1B6);  // SizedStoragePool_ReturnBlock
at50D026:
    memory<u32>(esi + 4) = ebx;
    memory<u32>(esi) = ebx;
    goto at50D069;
at50D02D:
    ebp = edi + 1;
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x1C5);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, ebp);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x1CF);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(esi);
    ebp = eax;
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at50D05D;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x1E6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x1ED);  // SizedStoragePool_ReturnBlock
at50D05D:
    memory<u32>(esi + 4) = ebp;
    memory<u32>(esi) = edi;
    memory<u8>(edi + ebp) = u8(u8(ebx));
    ebp = memory<u32>(esp + 0x24);
at50D069:
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at50D07D;
    ecx = memory<u32>(esi);
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x20A);  // _memcpy
    esp += 0xCu;
at50D07D:
    ecx = esp + 0x68;
    memory<u8>(esp + 0x654) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x21E);  // LuaObject_Destruct
    edi = 1;
    push(c, edi);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x235);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x654) = u8(8);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x244);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esp + 0x68;
    memory<u8>(esp + 0x13) = u8((zero) ? 1 : 0);
    memory<u8>(esp + 0x654) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x25C);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x13) == u8(ebx)) goto at50D782;
    memory<u32>(esp + 0x60) = edi;
    memory<u32>(esp + 0x50) = 2;
    memory<u32>(esp + 0x64) = 3;
    memory<u32>(esp + 0x5C) = 4;
    memory<u32>(esp + 0x24) = edi;
at50D0F6:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0xD8) = ebx;
    memory<u32>(esp + 0xDC) = x0.u[0];
    memory<u32>(esp + 0xE0) = x0.u[0];
    memory<u32>(esp + 0xE4) = x1.u[0];
    memory<u32>(esp + 0xE8) = x1.u[0];
    memory<u32>(esp + 0xEC) = ebx;
    memory<u32>(esp + 0xF0) = x0.u[0];
    memory<u32>(esp + 0xF4) = x0.u[0];
    memory<u32>(esp + 0xF8) = x1.u[0];
    memory<u32>(esp + 0xFC) = x1.u[0];
    memory<u32>(esp + 0x100) = ebx;
    memory<u32>(esp + 0x104) = ebx;
    memory<u32>(esp + 0x108) = ebx;
    memory<u32>(esp + 0x10C) = ebx;
    memory<u32>(esp + 0x110) = ebx;
    memory<u32>(esp + 0x114) = ebx;
    memory<u32>(esp + 0x124) = ebx;
    memory<u32>(esp + 0x128) = ebx;
    memory<u32>(esp + 0x12C) = ebx;
    memory<u32>(esp + 0x130) = ebx;
    memory<u32>(esp + 0x134) = ebx;
    memory<u32>(esp + 0x138) = ebx;
    memory<u32>(esp + 0x13C) = ebx;
    memory<u32>(esp + 0x140) = ebx;
    edi = memory<u32>(esp + 0x54);
    edx = esp + 0xD8;
    edi += 0x3F4u;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0x658) = u8(9);
    enter(c, esp, game::exe::fn::other::fn_50AD00, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x36A);
    ecx = esp + 0xD8;
    memory<u8>(esp + 0x654) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryEntry_Destruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x37E);  // TacticalLibraryEntry_Destruct
    esi = memory<u32>(edi + 8);
    if (memory<u32>(edi + 4) <= esi) goto at50D1FB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x38B);  // LIBCRT_unmatched_00bf6713
at50D1FB:
    eax = esi - 0x6C;
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x34) = esi;
    if (!carry && !zero) goto at50D20C;
    if (eax >= memory<u32>(edi + 4)) goto at50D211;
at50D20C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x3A1);  // LIBCRT_unmatched_00bf6713
at50D211:
    esi += u32(-108);
    if (esi < memory<u32>(edi + 8)) goto at50D21E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x3AE);  // LIBCRT_unmatched_00bf6713
at50D21E:
    eax = memory<u32>(esp + 0x24);
    push(c, eax);
    ecx = esp + 0x98;
    push(c, ecx);
    ecx = esp + 0xC4;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x3C7);  // LuaObject_GetByIndex
    esp -= 0x14u;
    edx = esp + 0xA8;
    ecx = esp;
    memory<u32>(esp + 0x44) = esp;
    push(c, edx);
    memory<u8>(esp + 0x66C) = u8(0xAu);
    edi = esi + 0x28;
    ebp = game::exe::var::text::Name;  // "Name"
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x3ED);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadStringField_004fdf20, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x3F6);  // LuaObject_ReadStringField_004fdf20
    eax = esp + 0x94;
    push(c, eax);
    ecx = esp + 0x6C;
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x407);  // LuaObject_CopyConstruct
    push(c, game::exe::var::text::VehicleClass);  // "VehicleClass"
    ecx = esp + 0x148;
    push(c, ecx);
    ecx = esp + 0x70;
    memory<u8>(esp + 0x65C) = u8(0xBu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x425);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x654) = u8(0xCu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x434);  // LuaObject_GetInteger
    ecx = esp + 0x144;
    memory<u32>(esi + 0x48) = eax;
    memory<u8>(esp + 0x654) = u8(0xBu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x44B);  // LuaObject_Destruct
    ecx = esp + 0x68;
    memory<u8>(esp + 0x654) = u8(0xAu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x45C);  // LuaObject_Destruct
    memory<u32>(esp + 0x40) = ebx;
    memory<u32>(esp + 0x44) = ebx;
    memory<u32>(esp + 0x48) = ebx;
    memory<u32>(esp + 0x4C) = ebx;
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x65C) = u8(0xEu);
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x489);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at50D317;
    edx = memory<u32>(esp + 0x14);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::fe_units);  // "fe/units/"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x4A4);  // _memcpy
    esp += 0xCu;
at50D317:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x24;
    memory<u8>(esp + 0x65C) = u8(0xFu);
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x4C4);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at50D352;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::common_icons);  // "common/icons/"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x4DF);  // _memcpy
    esp += 0xCu;
at50D352:
    esp -= 0x14u;
    edx = esp + 0xA8;
    ecx = esp;
    memory<u32>(esp + 0x44) = esp;
    push(c, edx);
    memory<u8>(esp + 0x66C) = u8(0x10u);
    edi = esp + 0x58;
    ebp = game::exe::var::text::GUITextureBackGround;  // "GUITextureBackGround"
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x509);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadStringField_004fdfd0, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x512);  // LuaObject_ReadStringField_004fdfd0
    esp -= 0x14u;
    eax = esp + 0xA8;
    ecx = esp;
    memory<u32>(esp + 0x44) = esp;
    push(c, eax);
    edi = esp + 0x60;
    ebp = game::exe::var::text::GUITextureForeGround;  // "GUITextureForeGround"
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x531);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadStringField_004fdfd0, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x53A);  // LuaObject_ReadStringField_004fdfd0
    ecx = esp + 0x40;
    push(c, ecx);
    edx = esp + 0x88;
    push(c, edx);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x550);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x14;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(0x11u);
    if (zero) goto at50D3FA;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x570);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at50D3FA;
    ecx = memory<u32>(esp + 0x14);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x18);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x587);  // _memcpy
    esp += 0xCu;
at50D3FA:
    ecx = memory<u32>(esp + 0x88);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(0x10u);
    if (zero) goto at50D427;
    eax = memory<u32>(esp + 0x84);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x5B0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x5B7);  // SizedStoragePool_ReturnBlock
at50D427:
    ecx = esp + 0x48;
    push(c, ecx);
    edx = esp + 0x90;
    push(c, edx);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x5CD);  // NativeString_Concat
    edi = eax;
    eax = esp + 0x1C;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(0x12u);
    if (zero) goto at50D477;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x5ED);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at50D477;
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x20);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x604);  // _memcpy
    esp += 0xCu;
at50D477:
    ecx = memory<u32>(esp + 0x90);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(0x10u);
    if (zero) goto at50D4A4;
    eax = memory<u32>(esp + 0x8C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x62D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x634);  // SizedStoragePool_ReturnBlock
at50D4A4:
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x639);  // GuiManager_GetOrCreate
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0xD4;
    push(c, ecx);
    edx = esi + 4;
    push(c, edx);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::gui::textureOf, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x657);  // GUI_ResolveTextureAndAtlasUV
    edi = memory<u32>(esi);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = eax;
    if (zero) goto at50D4E7;
    edx = edi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x669);
    if (eax != 0) goto at50D4E5;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x675);
at50D4E5:
    memory<u32>(esi) = ebx;
at50D4E7:
    memory<u32>(esi) = ebp;
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x67E);  // GuiManager_GetOrCreate
    fpu.push(1.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0xD4;
    push(c, ecx);
    edx = esi + 0x18;
    push(c, edx);
    ecx = esp + 0x28;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::gui::textureOf, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x69C);  // GUI_ResolveTextureAndAtlasUV
    ebp = memory<u32>(esi + 0x14);
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = eax;
    if (zero) goto at50D52F;
    edx = ebp + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x6AF);
    if (eax != 0) goto at50D52C;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x6BC);
at50D52C:
    memory<u32>(esi + 0x14) = ebx;
at50D52F:
    eax = memory<u32>(esp + 0x38);
    push(c, game::exe::var::text::Description);  // "Description"
    ecx = esp + 0x148;
    memory<u32>(esi + 0x14) = edi;
    push(c, ecx);
    ecx = esp + 0x9C;
    memory<u32>(esi + 0x40) = eax;
    memory<u8>(esi + 0x44) = u8(1);
    memory<u8>(esi + 0x45) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x6E9);  // LuaObject_GetByName
    push(c, eax);
    ecx = esp + 0xAC;
    memory<u8>(esp + 0x658) = u8(0x13u);
    enter(c, esp, game::exe::fn::mission::valueAssign, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x6FE);  // LuaObject_Assign
    ecx = esp + 0x144;
    memory<u8>(esp + 0x654) = u8(0x10u);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x712);  // LuaObject_Destruct
    esp -= 0x14u;
    edx = esp + 0xBC;
    ecx = esp;
    memory<u32>(esp + 0x44) = esp;
    push(c, edx);
    edi = esi + 0x4C;
    ebp = esp + 0x78;
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x72F);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadStringByIndex_004fe1e0, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x738);  // LuaObject_ReadStringByIndex_004fe1e0
    esp -= 0x14u;
    eax = esp + 0xBC;
    ecx = esp;
    memory<u32>(esp + 0x44) = esp;
    push(c, eax);
    edi = esi + 0x54;
    ebp = esp + 0x68;
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x755);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadStringByIndex_004fe1e0, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x75E);  // LuaObject_ReadStringByIndex_004fe1e0
    esp -= 0x14u;
    edx = esp + 0xBC;
    ecx = esp;
    memory<u32>(esp + 0x44) = esp;
    push(c, edx);
    edi = esi + 0x5C;
    ebp = esp + 0x7C;
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x77B);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadStringByIndex_004fe1e0, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x784);  // LuaObject_ReadStringByIndex_004fe1e0
    push(c, 1);
    push(c, ebx);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = ebx;
    memory<u32>(esp + 0x34) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x798);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == ebx) goto at50D626;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::strings::empty);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x7B3);  // _memcpy
    esp += 0xCu;
at50D626:
    edx = esp + 0x28;
    push(c, edx);
    esp -= 0x14u;
    eax = esp + 0xC0;
    ecx = esp;
    memory<u32>(esp + 0x48) = esp;
    push(c, eax);
    memory<u8>(esp + 0x670) = u8(0x14u);
    esi += 0x64u;
    edi = esp + 0x78;
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x7E0);  // LuaObject_CopyConstruct
    edx = esi;
    ecx = edi;
    enter(c, esp, game::exe::fn::script::BSP_TacticalLibrary_ReadLuaStringField, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x7E9);  // TacticalLibrary_ReadLuaStringField
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(0x10u);
    if (zero) goto at50D680;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x809);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x810);  // SizedStoragePool_ReturnBlock
at50D680:
    ecx = memory<u32>(esp + 0x20);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(0xFu);
    if (zero) goto at50D6A7;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x830);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x837);  // SizedStoragePool_ReturnBlock
at50D6A7:
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(0xEu);
    if (zero) goto at50D6CE;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x857);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x85E);  // SizedStoragePool_ReturnBlock
at50D6CE:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(0xDu);
    if (zero) goto at50D6F5;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x87E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x885);  // SizedStoragePool_ReturnBlock
at50D6F5:
    ecx = memory<u32>(esp + 0x44);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x654) = u8(0xAu);
    if (zero) goto at50D71C;
    eax = memory<u32>(esp + 0x40);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x8A5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x8AC);  // SizedStoragePool_ReturnBlock
at50D71C:
    ecx = esp + 0x94;
    memory<u8>(esp + 0x654) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x8C0);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x24);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x6C;
    push(c, ecx);
    ecx = esp + 0xC4;
    memory<u32>(esp + 0x2C) = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x8DD);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x654) = u8(8);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x8EC);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esp + 0x68;
    memory<u8>(esp + 0x13) = u8((zero) ? 1 : 0);
    memory<u8>(esp + 0x654) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x904);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x13) != u8(ebx)) goto at50D0F6;
    esi = memory<u32>(esp + 0x3C);
at50D782:
    ecx = esp + 0xBC;
    memory<u8>(esp + 0x654) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x926);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x58);
    esi += 8;
    { const u32 left = eax, right = 5, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x38) = eax;
    memory<u32>(esp + 0x3C) = esi;
    if (less) goto at50CF97;
    ecx = esp + 0xA8;
    memory<u8>(esp + 0x654) = u8(4);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x952);  // LuaObject_Destruct
    ecx = esp + 0x158;
    memory<u8>(esp + 0x654) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x965);  // LuaObject_Destruct
    ecx = esp + 0x180;
    memory<u32>(esp + 0x654) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::mission::endScripts, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib + 0x97C);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x64C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 528920
// to be polished: plain form, because: plain form asked for
void enter_528920(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_ControlLayoutScreen_Exit;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(game::exe::var::theGame);
    setLow(eax, memory<u8>(eax + 0x61F));
    if (u8(eax) == 0) goto at528993;
    word18 = game::exe::var::text::FE_opt_title_control;  // "FE.opt_title_control"
    ecx = entry - 0x14;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_ControlLayoutScreen_Exit + 0x35);  // NativeString_Assign
    ecx = entry - 0x14;
    word18 = ecx;
    edx |= 0xFFFFFFFFu;
    word1C = 0;
    ecx |= edx;
    word4 = 0;
    enter(c, entry - 0x1C, game::exe::fn::app::BSP_FrontEndFrame_Select, game::exe::fn::other::BSP_ControlLayoutScreen_Exit + 0x4D);  // FrontEndFrame_Select
    ecx = word10;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at528993;
    eax = word14;
    word18 = 1;
    eax += 1;
    word1C = eax;
    word20 = ecx;
    enter(c, entry - 0x20, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_ControlLayoutScreen_Exit + 0x6C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_ControlLayoutScreen_Exit + 0x73);  // SizedStoragePool_ReturnBlock
at528993:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_LoadUnitLib), "auto_menu", "TacticalLibraryScreen_LoadUnitLib", enter_50CE70},
    {s32(game::exe::fn::other::BSP_ControlLayoutScreen_Exit), "auto_menu", "ControlLayoutScreen_Exit", enter_528920},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0050CE70 = &::game::xmenu50ce70b::enter_50CE70; extern "C" void k3_0050CE70(x32::Cpu& c) { k3a_0050CE70(c); }   // K3 direct target (batch 6: adapter of this module)
