// xscript8b45c0m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8b45c0m_calls.h"
#include "../auto/plain_support.h"

namespace game::xscript8b45c0m {
namespace {
// 8C298B
// to be polished: plain form, because: stack at ret
void enter_8C298B(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    push(c, 1);
    ebp = ecx;
    esi = 0;
    push(c, 0x1Eu);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x14) = esi;
    memory<u32>(esp + 0x18) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_8C298B + 0x1C);  // NativeString_Resize
    edi = memory<u32>(esp + 0x10);
    if (edi == esi) goto at8C29D7;
    esi = memory<u32>(esp + 0xC);
    esi += 1;
    push(c, esi);
    push(c, game::exe::var::text::luaMW_InsertFishSchool_failed);  // "luaMW_InsertFishSchool failed:"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_8C298B + 0x37);  // _memcpy
    esp += 0xCu;
    push(c, 1);
    push(c, esi);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_8C298B + 0x43);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_8C298B + 0x4A);  // SizedStoragePool_ReturnBlock
    esi = 0;
at8C29D7:
    push(c, ebp);
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::shared::fn_8C298B + 0x56);  // LuaStateOwner_ConstructBorrowed
    eax = esp + 0x14;
    push(c, eax);
    ecx = esp + 0x4C;
    memory<u32>(esp + 0x51C) = esi;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::shared::fn_8C298B + 0x6B);  // LuaObject_OpenCallFrame
    push(c, esi);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x520) = u8(1);
    enter(c, esp, game::exe::fn::scriptArgs::argument, game::exe::fn::shared::fn_8C298B + 0x82);  // LuaObject_ArgumentAt
    ecx = eax;
    memory<u8>(esp + 0x518) = u8(2);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::shared::fn_8C298B + 0x91);  // LuaObject_GetInteger
    ecx = esp + 0x28;
    esi = eax;
    memory<u8>(esp + 0x518) = u8(1);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::shared::fn_8C298B + 0xA4);  // LuaObject_Destruct
    push(c, 1);
    edx = esp + 0x2C;
    push(c, edx);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::scriptArgs::argument, game::exe::fn::shared::fn_8C298B + 0xB4);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x518) = u8(3);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadVector3, game::exe::fn::shared::fn_8C298B + 0xC7);  // LuaObject_ReadVector3
    ecx = esp + 0x28;
    memory<u8>(esp + 0x518) = u8(1);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::shared::fn_8C298B + 0xD8);  // LuaObject_Destruct
    edx = esp + 0x3C;
    ecx = esi;
    enter(c, esp, game::exe::fn::fishSchool::createFromDesc, game::exe::fn::shared::fn_8C298B + 0xE3);  // FishSchool_CreateFromDesc
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::shared::fn_8C298B + 0xEC);  // LuaObject_ResultCount
    ecx = esp + 0x14;
    esi = eax;
    memory<u8>(esp + 0x518) = u8(0);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::shared::fn_8C298B + 0xFF);  // LuaObject_Destruct
    ecx = esp + 0x48;
    memory<u32>(esp + 0x518) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::mission::endScripts, game::exe::fn::shared::fn_8C298B + 0x113);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x510);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x510u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_8C298B), "auto_mixed", "sub_8C298B", enter_8C298B},
};
const bool installed = install(rows);
}  // namespace
}
