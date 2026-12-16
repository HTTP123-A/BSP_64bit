// xscript6e8770_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6e8770_lc1g_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript6e8770_lc1g {
namespace {
// 6E8770
// to be polished: plain form, because: plain form asked for
void enter_6E8770(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4);
    u32 &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4);
    u32 &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_BulletClass_ReadLuaFields;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordA8 = ebx;
    wordAC = ebp;
    wordB0 = esi;
    wordB4 = edi;
    edi = arg1;
    wordB8 = game::exe::var::text::Name;  // "Name"
    eax = entry - 0x9C;
    esi = ecx;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x39);  // LuaObject_GetByName
    wordB8 = game::exe::var::strings::empty;
    ecx = entry - 0xA4;
    wordBC = ecx;
    ecx = eax;
    word4 = 0;
    enter(c, entry - 0xBC, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x55);  // LuaObject_ConstructStringOrDefault
    ebx = eax;
    ebp = esi + 0x10;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at6E87FB;
    eax = memory<u32>(ebx);
    wordB8 = 1;
    wordBC = eax;
    ecx = ebp;
    enter(c, entry - 0xBC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x72);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at6E87FB;
    eax = memory<u32>(ebp);
    edx = memory<u32>(ebx + 4);
    wordB8 = eax;
    eax = memory<u32>(ebp + 4);
    wordBC = edx;
    wordC0 = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x88);  // _memcpy
at6E87FB:
    ecx = wordA0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at6E8822;
    eax = wordA4;
    wordB8 = 1;
    eax += 1;
    wordBC = eax;
    wordC0 = ecx;
    enter(c, entry - 0xC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xAB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xB2);  // SizedStoragePool_ReturnBlock
at6E8822:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xC6);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::Comment;  // "Comment"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD7);  // LuaObject_GetByName
    wordB8 = game::exe::var::strings::empty;
    edx = entry - 0xA4;
    wordBC = edx;
    ecx = eax;
    word4 = 2;
    enter(c, entry - 0xBC, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xF3);  // LuaObject_ConstructStringOrDefault
    ebx = eax;
    ebp = esi + 0x18;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at6E8899;
    eax = memory<u32>(ebx);
    wordB8 = 1;
    wordBC = eax;
    ecx = ebp;
    enter(c, entry - 0xBC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x110);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at6E8899;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(ebp + 4);
    wordB8 = eax;
    eax = memory<u32>(ebx + 4);
    wordBC = eax;
    wordC0 = ecx;
    enter(c, entry - 0xC0, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x126);  // _memcpy
at6E8899:
    ecx = wordA0;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at6E88C0;
    eax = wordA4;
    wordB8 = 1;
    eax += 1;
    wordBC = eax;
    wordC0 = ecx;
    enter(c, entry - 0xC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x149);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x150);  // SizedStoragePool_ReturnBlock
at6E88C0:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x164);  // LuaObject_Destruct
    wordB8 = game::exe::var::scene::textMesh;  // "Mesh"
    edx = entry - 0x9C;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x175);  // LuaObject_GetByName
    wordB8 = game::exe::var::strings::empty;
    ecx = entry - 0xA4;
    wordBC = ecx;
    ecx = eax;
    word4 = 4;
    enter(c, entry - 0xBC, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x191);  // LuaObject_ConstructStringOrDefault
    ebx = eax;
    ebp = esi + 0xA0;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at6E893A;
    eax = memory<u32>(ebx);
    wordB8 = 1;
    wordBC = eax;
    ecx = ebp;
    enter(c, entry - 0xBC, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x1B1);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at6E893A;
    eax = memory<u32>(ebp);
    edx = memory<u32>(ebx + 4);
    wordB8 = eax;
    eax = memory<u32>(ebp + 4);
    wordBC = edx;
    wordC0 = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x1C7);  // _memcpy
at6E893A:
    ecx = wordA0;
    ebp = 0;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto at6E8963;
    eax = wordA4;
    wordB8 = 1;
    eax += 1;
    wordBC = eax;
    wordC0 = ecx;
    enter(c, entry - 0xC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x1EC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x1F3);  // SizedStoragePool_ReturnBlock
at6E8963:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x207);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::ExplWaterEfx;  // "ExplWaterEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x218);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = ebp;
    ecx = eax;
    word4 = 6;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x22D);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x238);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x24);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto at6E89E4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x24) = eax;
    if (zero) goto at6E89CA;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x25A);
at6E89CA:
    if (ebx == ebp) goto at6E89E4;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x268);
    if (eax != 0) goto at6E89E4;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x274);
at6E89E4:
    eax = wordA4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at6E8A10;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x290);
    if (eax != 0) goto at6E8A0C;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x29C);
at6E8A0C:
    wordA4 = ebp;
at6E8A10:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x2B4);  // LuaObject_Destruct
    eax = memory<u32>(esi + 0x24);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE17BF8u) != 0) goto at6E8A4C;
    eax = memory<u32>(esi + 0x14);
    if (eax != ebp) goto at6E8A3E;
    eax = game::exe::var::data::data_E199AC;
at6E8A3E:
    wordB8 = eax;
    wordBC = game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_az_E;  // "A %s bulletclass-ban nincs beallitva az ExplWaterEfx!!!"
    enter(c, entry - 0xBC, game::exe::fn::planes::complain, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x2D9);
at6E8A4C:
    wordB8 = game::exe::var::text::ExplGroundEfx;  // "ExplGroundEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x2ED);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = ebp;
    ecx = eax;
    word4 = 8;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x302);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x30D);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x38);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(9);
    if (zero) goto at6E8AB9;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x38) = eax;
    if (zero) goto at6E8A9F;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x32F);
at6E8A9F:
    if (ebx == ebp) goto at6E8AB9;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x33D);
    if (eax != 0) goto at6E8AB9;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x349);
at6E8AB9:
    eax = wordA4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at6E8AE5;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x365);
    if (eax != 0) goto at6E8AE1;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x371);
at6E8AE1:
    wordA4 = ebp;
at6E8AE5:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x389);  // LuaObject_Destruct
    eax = memory<u32>(esi + 0x38);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE17BF8u) != 0) goto at6E8B21;
    eax = memory<u32>(esi + 0x14);
    if (eax != ebp) goto at6E8B13;
    eax = game::exe::var::data::data_E199AC;
at6E8B13:
    wordB8 = eax;
    wordBC = game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_az_E_CFA38C;  // "A %s bulletclass-ban nincs beallitva az ExplGroundEfx!!!"
    enter(c, entry - 0xBC, game::exe::fn::planes::complain, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x3AE);
at6E8B21:
    wordB8 = game::exe::var::text::ExplAirEfx;  // "ExplAirEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x3C2);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = ebp;
    ecx = eax;
    word4 = 0xAu;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x3D7);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x3E2);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x2C);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xBu);
    if (zero) goto at6E8B8E;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x2C) = eax;
    if (zero) goto at6E8B74;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x404);
at6E8B74:
    if (ebx == ebp) goto at6E8B8E;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x412);
    if (eax != 0) goto at6E8B8E;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x41E);
at6E8B8E:
    eax = wordA4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto at6E8BBA;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x43A);
    if (eax != 0) goto at6E8BB6;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x446);
at6E8BB6:
    wordA4 = ebp;
at6E8BBA:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x45E);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::ExplArmorEfx;  // "ExplArmorEfx"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x46F);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = ebp;
    ecx = eax;
    word4 = 0xCu;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x484);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x48F);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x28);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xDu);
    if (zero) goto at6E8C3B;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x28) = eax;
    if (zero) goto at6E8C21;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x4B1);
at6E8C21:
    if (ebx == ebp) goto at6E8C3B;
    ecx = ebx + 4;
    wordB8 = ecx;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x4BF);
    if (eax != 0) goto at6E8C3B;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x4CB);
at6E8C3B:
    eax = wordA4;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xCu);
    if (zero) goto at6E8C67;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x4E7);
    if (eax != 0) goto at6E8C63;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x4F3);
at6E8C63:
    wordA4 = ebp;
at6E8C67:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x50B);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::ExplLightArmorEfx;  // "ExplLightArmorEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x51C);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0xEu;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x532);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x53D);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x3C);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    ebp = esi + 0x3C;
    part<u8>(word4, 0) = u8(0xFu);
    if (zero) goto at6E8CEC;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp) = eax;
    if (zero) goto at6E8CD2;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x562);
at6E8CD2:
    if (ebx == 0) goto at6E8CEC;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x570);
    if (eax != 0) goto at6E8CEC;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x57C);
at6E8CEC:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xEu);
    if (zero) goto at6E8D1C;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x598);
    if (eax != 0) goto at6E8D14;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x5A4);
at6E8D14:
    wordA4 = 0;
at6E8D1C:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x5C0);  // LuaObject_Destruct
    eax = memory<u32>(esi + 0x28);
    ebx = esi + 0x28;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax &= 0xE17BF8u;
    if (eax != 0) goto at6E8D74;
    ecx = memory<u32>(ebp);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE17BF8u) == 0) goto at6E8D74;
    eax = memory<u32>(esi + 0x14);
    if (eax != 0) goto at6E8D5C;
    eax = game::exe::var::data::data_E199AC;
at6E8D5C:
    wordB8 = eax;
    wordBC = game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_az_E_CFA324;  // "A %s bulletclass-ban nincs beallitva az ExplArmorEfx!!!"
    enter(c, entry - 0xBC, game::exe::fn::planes::complain, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x5F7);
    wordB8 = ebp;
    ecx = ebx;
    enter(c, entry - 0xB8, game::exe::fn::shared::fn_440580, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x602);
    goto at6E8DD7;
at6E8D74:
    if (eax == 0) goto at6E8DAF;
    edx = memory<u32>(ebp);
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE17BF8u) != 0) goto at6E8DAB;
    eax = memory<u32>(esi + 0x14);
    if (eax != 0) goto at6E8D93;
    eax = game::exe::var::data::data_E199AC;
at6E8D93:
    wordB8 = eax;
    wordBC = game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_az_E_CFA2E4;
    enter(c, entry - 0xBC, game::exe::fn::planes::complain, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x62E);
    wordB8 = ebx;
    ecx = ebp;
    enter(c, entry - 0xB8, game::exe::fn::shared::fn_440580, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x639);
    goto at6E8DD7;
at6E8DAB:
    if (eax != 0) goto at6E8DD7;
at6E8DAF:
    eax = memory<u32>(ebp);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE17BF8u) != 0) goto at6E8DD7;
    eax = memory<u32>(esi + 0x14);
    if (eax != 0) goto at6E8DC9;
    eax = game::exe::var::data::data_E199AC;
at6E8DC9:
    wordB8 = eax;
    wordBC = game::exe::var::text::A_s_bulletclass_ban_nincs_beallitva_se_a;
    enter(c, entry - 0xBC, game::exe::fn::planes::complain, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x664);
at6E8DD7:
    wordB8 = game::exe::var::text::TravelEfx;  // "TravelEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x678);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x10u;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x68E);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x699);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x40);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x11u);
    if (zero) goto at6E8E49;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x40) = eax;
    if (zero) goto at6E8E2B;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x6BB);
at6E8E2B:
    { const u32 result = u32(ebx); zero = result == 0; }
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
    if (zero) goto at6E8E4F;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x6CB);
    if (eax != 0) goto at6E8E4F;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x6D7);
    goto at6E8E4F;
at6E8E49:
    ebp = memory<u32>(game::exe::var::imports::interlockedDecrement);
at6E8E4F:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x10u);
    if (zero) goto at6E8E7B;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x6F7);
    if (eax != 0) goto at6E8E73;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x703);
at6E8E73:
    wordA4 = 0;
at6E8E7B:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x71F);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::TravelEfx2;  // "TravelEfx2"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x730);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x12u;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x746);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x751);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x44);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x13u);
    if (zero) goto at6E8EF9;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x44) = eax;
    if (zero) goto at6E8EE3;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x773);
at6E8EE3:
    if (ebx == 0) goto at6E8EF9;
    ecx = ebx + 4;
    wordB8 = ecx;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x77D);
    if (eax != 0) goto at6E8EF9;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x789);
at6E8EF9:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x12u);
    if (zero) goto at6E8F25;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x7A1);
    if (eax != 0) goto at6E8F1D;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x7AD);
at6E8F1D:
    wordA4 = 0;
at6E8F25:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x7C9);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::WaterTravelEfx;  // "WaterTravelEfx"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x7DA);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x14u;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x7F0);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x7FB);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x48);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x15u);
    if (zero) goto at6E8FA3;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x48) = eax;
    if (zero) goto at6E8F8D;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x81D);
at6E8F8D:
    if (ebx == 0) goto at6E8FA3;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x827);
    if (eax != 0) goto at6E8FA3;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x833);
at6E8FA3:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x14u);
    if (zero) goto at6E8FCF;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x84B);
    if (eax != 0) goto at6E8FC7;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x857);
at6E8FC7:
    wordA4 = 0;
at6E8FCF:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x873);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::ExplUnderWaterArmorEfx;  // "ExplUnderWaterArmorEfx"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x884);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x16u;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x89A);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x8A5);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x30);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x17u);
    if (zero) goto at6E904D;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x30) = eax;
    if (zero) goto at6E9037;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x8C7);
at6E9037:
    if (ebx == 0) goto at6E904D;
    ecx = ebx + 4;
    wordB8 = ecx;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x8D1);
    if (eax != 0) goto at6E904D;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x8DD);
at6E904D:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x16u);
    if (zero) goto at6E9079;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x8F5);
    if (eax != 0) goto at6E9071;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x901);
at6E9071:
    wordA4 = 0;
at6E9079:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x91D);  // LuaObject_Destruct
    ecx = memory<u32>(esi + 0x30);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE17BF8u) != 0) goto at6E90CD;
    eax = memory<u32>(esi + 0x28);
    ebx = memory<u32>(esi + 0x30);
    if (ebx == eax) goto at6E90CD;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x30) = eax;
    if (zero) goto at6E90B7;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x947);
at6E90B7:
    if (ebx == 0) goto at6E90CD;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x951);
    if (eax != 0) goto at6E90CD;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x95D);
at6E90CD:
    wordB8 = game::exe::var::text::ExplDeepUnderWaterArmorEfx;  // "ExplDeepUnderWaterArmorEfx"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x96E);  // LuaObject_GetByName
    wordB8 = 1;
    wordBC = 0;
    ecx = eax;
    word4 = 0x18u;
    enter(c, entry - 0xBC, game::exe::fn::luaReference::getIntegerOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x984);  // LuaReference_GetIntegerOrDefault
    edx = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::units::effectByName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x98F);  // EffectHandle_Acquire
    eax = memory<u32>(eax);
    ebx = memory<u32>(esi + 0x34);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x19u);
    if (zero) goto at6E9137;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x34) = eax;
    if (zero) goto at6E9121;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x9B1);
at6E9121:
    if (ebx == 0) goto at6E9137;
    ecx = ebx + 4;
    wordB8 = ecx;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x9BB);
    if (eax != 0) goto at6E9137;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x9C7);
at6E9137:
    eax = wordA4;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x18u);
    if (zero) goto at6E9163;
    ebx = eax;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x9DF);
    if (eax != 0) goto at6E915B;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx);
    ecx = ebx;
    enter(c, entry - 0xB4, eax, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x9EB);
at6E915B:
    wordA4 = 0;
at6E9163:
    ecx = entry - 0x9C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xA07);  // LuaObject_Destruct
    ecx = memory<u32>(esi + 0x34);
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE17BF8u) != 0) goto at6E91B7;
    eax = memory<u32>(esi + 0x30);
    ebx = memory<u32>(esi + 0x34);
    if (ebx == eax) goto at6E91B7;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x34) = eax;
    if (zero) goto at6E91A1;
    eax += 4;
    wordB8 = eax;
    enter(c, entry - 0xB8, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xA31);
at6E91A1:
    if (ebx == 0) goto at6E91B7;
    edx = ebx + 4;
    wordB8 = edx;
    enter(c, entry - 0xB8, ebp, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xA3B);
    if (eax != 0) goto at6E91B7;
    eax = memory<u32>(ebx);
    edx = memory<u32>(eax);
    ecx = ebx;
    enter(c, entry - 0xB4, edx, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xA47);
at6E91B7:
    wordB8 = game::exe::var::text::ExplWaterHit;  // "ExplWaterHit"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xA58);  // LuaObject_GetByName
    wordB8 = 0;
    ecx = eax;
    word4 = 0x1Au;
    enter(c, entry - 0xB8, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xA6C);  // LuaReference_GetBooleanOrDefault
    ebp |= 0xFFFFFFFFu;
    ecx = entry - 0x9C;
    memory<u8>(esi + 0x74) = u8(u8(eax));
    word4 = ebp;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xA82);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::NoGravity;  // "NoGravity"
    ecx = entry - 0x9C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xA93);  // LuaObject_GetByName
    wordB8 = 0;
    ecx = eax;
    word4 = 0x1Bu;
    enter(c, entry - 0xB8, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xAA7);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x9C;
    memory<u8>(esi + 0x20) = u8(u8(eax));
    word4 = ebp;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xABA);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::FlyTime;  // "FlyTime"
    edx = entry - 0x9C;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xACB);  // LuaObject_GetByName
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A248));
    wordB8 = ecx;
    ecx = eax;
    part<float>(wordB8, 0) = float(fpu.pop());
    word4 = 0x1Cu;
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xAE7);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x54) = float(fpu.pop());
    ecx = entry - 0x9C;
    word4 = ebp;
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xAFA);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::SmallPayloadIcon;  // "SmallPayloadIcon"
    eax = entry - 0x9C;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xB0B);  // LuaObject_GetByName
    wordB8 = game::exe::var::strings::empty;
    ecx = entry - 0x6C;
    wordBC = ecx;
    ecx = eax;
    word4 = 0x1Du;
    enter(c, entry - 0xBC, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xB27);  // LuaObject_ConstructStringOrDefault
    ecx = entry - 0x9C;
    part<u8>(word4, 0) = u8(0x1Fu);
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xB38);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::BigPayloadIcon;  // "BigPayloadIcon"
    edx = entry - 0x34;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xB4C);  // LuaObject_GetByName
    wordB8 = game::exe::var::strings::empty;
    ecx = entry - 0x64;
    wordBC = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x20u);
    enter(c, entry - 0xBC, game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xB65);  // LuaObject_ConstructStringOrDefault
    setLow(ebx, 0x22u);
    ecx = entry - 0x34;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xB7A);  // LuaObject_Destruct
    if (word6C == 0) goto at6E9319;
    enter(c, entry - 0xB4, game::exe::fn::gui::managerOf, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xB86);  // GuiManager_GetOrCreate
    fpu.push(1.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    edx = entry - 0x74;
    wordBC = edx;
    ecx = esi + 0x80;
    wordC0 = ecx;
    edx = entry - 0x6C;
    wordC4 = edx;
    ecx = eax;
    enter(c, entry - 0xC4, game::exe::fn::gui::textureOf, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xBA4);  // GUI_ResolveTextureAndAtlasUV
    memory<u32>(esi + 0x78) = eax;
    goto at6E9320;
at6E9319:
    memory<u32>(esi + 0x78) = 0;
at6E9320:
    if (word64 == 0) goto at6E934F;
    enter(c, entry - 0xB4, game::exe::fn::gui::managerOf, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xBBC);  // GuiManager_GetOrCreate
    fpu.push(1.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = entry - 0x74;
    wordBC = ecx;
    edx = esi + 0x90;
    wordC0 = edx;
    ecx = entry - 0x6C;
    wordC4 = ecx;
    ecx = eax;
    enter(c, entry - 0xC4, game::exe::fn::gui::textureOf, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xBDA);  // GUI_ResolveTextureAndAtlasUV
    memory<u32>(esi + 0x7C) = eax;
    goto at6E9356;
at6E934F:
    memory<u32>(esi + 0x7C) = 0;
at6E9356:
    wordB8 = game::exe::var::text::DamageMin;  // "DamageMin"
    edx = entry - 0x88;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xBF7);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x23u);
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xC0C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xAC) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xC22);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::DamageMax;  // "DamageMax"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xC33);  // LuaObject_GetByName
    fpu.push(memory<float>(esi + 0xAC));
    wordB8 = ecx;
    ecx = eax;
    part<float>(wordB8, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x24u);
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xC4C);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xB0) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xC62);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::WaterDamage;  // "WaterDamage"
    ecx = entry - 0x88;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xC73);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x25u);
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xC88);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xBC) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xC9E);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::FireDamage;  // "FireDamage"
    edx = entry - 0x88;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xCAF);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x26u);
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xCC4);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xC0) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xCDA);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::FireChance;  // "FireChance"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xCEB);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x27u);
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD00);  // LuaReference_GetFloatOrDefault
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    memory<float>(esi + 0xC4) = float(fpu.pop());
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD1C);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::Mass;  // "Mass"
    ecx = entry - 0x88;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD2D);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x28u);
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD42);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x4C) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD55);  // LuaObject_Destruct
    wordB8 = game::exe::var::rdata::rdata_CFA1B0;
    edx = entry - 0x88;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD66);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x29u);
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD7B);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x50) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD8E);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::Range;  // "Range"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xD9F);  // LuaObject_GetByName
    fpu.push(0.0);
    wordB8 = ecx;
    part<float>(wordB8, 0) = float(fpu.pop());
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Au);
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xDB4);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x68) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xDC7);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::Blast;  // "Blast"
    ecx = entry - 0x5C;
    wordBC = ecx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xDD8);  // LuaObject_GetByName
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, game::exe::fn::planes::luaIsNil, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xDE9);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at6E9617;
    wordB8 = game::exe::var::text::BlastRange;  // "BlastRange"
    edx = entry - 0x88;
    wordBC = edx;
    ecx = entry - 0x5C;
    memory<u8>(esi + 0x6C) = u8(1);
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xE08);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Cu);
    enter(c, entry - 0xB4, game::exe::fn::scriptArgs::toNumber, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xE17);  // LuaObject_GetNumber
    memory<float>(esi + 0x70) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xE2B);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::BlastDamageMin;  // "BlastDamageMin"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = entry - 0x5C;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xE3E);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x2Du);
    enter(c, entry - 0xB4, game::exe::fn::scriptArgs::toNumber, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xE4D);  // LuaObject_GetNumber
    memory<float>(esi + 0xB4) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xE64);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::BlastDamageMax;  // "BlastDamageMax"
    ecx = entry - 0x88;
    wordBC = ecx;
    ecx = entry - 0x5C;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xE77);  // LuaObject_GetByName
    fpu.push(memory<float>(esi + 0xB4));
    wordB8 = ecx;
    ecx = eax;
    part<float>(wordB8, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0x2Eu);
    enter(c, entry - 0xB8, game::exe::fn::luaReference::getFloatOrDefault, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xE90);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0xB8) = float(fpu.pop());
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xEA7);  // LuaObject_Destruct
at6E9617:
    wordB8 = game::exe::var::text::Decals;  // "Decals"
    edx = entry - 0x48;
    wordBC = edx;
    ecx = edi;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xEB8);  // LuaObject_GetByName
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0xB4, game::exe::fn::planes::luaIsNil, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xEC9);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at6E974D;
    wordB8 = game::exe::var::text::Landscape;  // "Landscape"
    eax = entry - 0x88;
    wordBC = eax;
    ecx = entry - 0x48;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xEE4);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x30u);
    enter(c, entry - 0xB4, game::exe::fn::lua::text, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xEF3);  // LuaObject_GetString
    wordB8 = eax;
    ecx = entry - 0xA4;
    enter(c, entry - 0xB8, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xEFD);  // NativeString_Assign
    ecx = entry - 0xA4;
    wordB8 = ecx;
    ecx = memory<u32>(game::exe::var::ship::initModel);
    part<u8>(word4, 0) = u8(0x31u);
    enter(c, entry - 0xB8, game::exe::fn::other::BSP_NamedKeyArray_IndexOf, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xF15);  // NamedKeyArray_IndexOf
    memory<u32>(esi + 0xCC) = eax;
    eax = wordA0;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x30u);
    if (zero) goto at6E96B2;
    ecx = wordA4;
    wordB8 = 1;
    ecx += 1;
    wordBC = ecx;
    wordC0 = eax;
    enter(c, entry - 0xC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xF3B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xF42);  // SizedStoragePool_ReturnBlock
at6E96B2:
    ecx = entry - 0x88;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xF53);  // LuaObject_Destruct
    wordB8 = game::exe::var::text::Other;  // "Other"
    edx = entry - 0x20;
    wordBC = edx;
    ecx = entry - 0x48;
    enter(c, entry - 0xBC, game::exe::fn::lua::byName, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xF69);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x32u);
    enter(c, entry - 0xB4, game::exe::fn::lua::text, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xF78);  // LuaObject_GetString
    wordB8 = eax;
    ecx = entry - 0x74;
    enter(c, entry - 0xB8, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xF82);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::ship::initModel);
    eax = entry - 0x74;
    wordB8 = eax;
    part<u8>(word4, 0) = u8(0x33u);
    enter(c, entry - 0xB8, game::exe::fn::other::BSP_NamedKeyArray_IndexOf, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xF9A);  // NamedKeyArray_IndexOf
    memory<u32>(esi + 0xD0) = eax;
    eax = word70;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x32u);
    if (zero) goto at6E9737;
    ecx = word74;
    wordB8 = 1;
    ecx += 1;
    wordBC = ecx;
    wordC0 = eax;
    enter(c, entry - 0xC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xFC0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xFC7);  // SizedStoragePool_ReturnBlock
at6E9737:
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(0x2Fu);
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xFDB);  // LuaObject_Destruct
    goto at6E9759;
at6E974D:
    memory<u32>(esi + 0xCC) = ebp;
    memory<u32>(esi + 0xD0) = ebp;
at6E9759:
    ecx = entry - 0x48;
    part<u8>(word4, 0) = u8(0x2Bu);
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0xFFA);  // LuaObject_Destruct
    ecx = entry - 0x5C;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0xB4, game::exe::fn::lua::end, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x100A);  // LuaObject_Destruct
    eax = word60;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x1Fu);
    if (zero) goto at6E97A1;
    ecx = word64;
    wordB8 = 1;
    ecx += 1;
    wordBC = ecx;
    wordC0 = eax;
    enter(c, entry - 0xC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x102A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xC0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x1031);  // SizedStoragePool_ReturnBlock
at6E97A1:
    ecx = word68;
    { const u32 result = u32(ecx); zero = result == 0; }
    edi = wordB4;
    esi = wordB0;
    word4 = ebp;
    ebp = wordAC;
    ebx = wordA8;
    if (zero) goto at6E97CB;
    eax = word6C;
    wordA8 = 1;
    eax += 1;
    wordAC = eax;
    wordB0 = ecx;
    enter(c, entry - 0xB0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x1054);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xB0, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields + 0x105B);  // SizedStoragePool_ReturnBlock
at6E97CB:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields), "lanec_script", "BulletClass_ReadLuaFields", enter_6E8770},
};
const bool installed = install(rows);
}  // namespace
}
