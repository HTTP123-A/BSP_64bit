// xshared8ac2f8m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared8ac2f8m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared8ac2f8m {
namespace {
// 8AC2F8
// to be polished: plain form, because: stack at ret
void enter_8AC2F8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, game::exe::var::text::luaMW_RemoveUntouchableUnit_failed);  // "luaMW_RemoveUntouchableUnit failed:"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_8AC2F8 + 0xB);  // _memcpy
    esp += 0xCu;
    push(c, 1);
    push(c, esi);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_8AC2F8 + 0x17);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_8AC2F8 + 0x1E);  // SizedStoragePool_ReturnBlock
    edi |= 0xFFFFFFFFu;
    if ((memory<u8>(game::exe::var::data::data_F881AC) & 1) != 0) goto at8AC36A;
    memory<u32>(game::exe::var::data::data_F881AC) |= 1;
    push(c, game::exe::var::text::luakod);  // "luakod"
    ecx = esp + 0x14;
    memory<u32>(esp + 0x514) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_8AC2F8 + 0x46);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_F881A8) = ebp;
    if (zero) goto at8AC363;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_8AC2F8 + 0x64);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_8AC2F8 + 0x6B);  // SizedStoragePool_ReturnBlock
at8AC363:
    memory<u32>(esp + 0x510) = edi;
at8AC36A:
    push(c, ebx);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, game::exe::fn::shared::fn_8AC2F8 + 0x7C);  // LuaStateOwner_ConstructBorrowed
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x514) = 1;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, game::exe::fn::shared::fn_8AC2F8 + 0x95);  // LuaObject_OpenCallFrame
    push(c, ebp);
    ecx = esp + 0x30;
    push(c, ecx);
    setLow(ebx, 2);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x518) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::scriptArgs::argument, game::exe::fn::shared::fn_8AC2F8 + 0xAD);  // LuaObject_ArgumentAt
    ecx = eax;
    memory<u8>(esp + 0x510) = u8(3);
    enter(c, esp, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, game::exe::fn::shared::fn_8AC2F8 + 0xBC);  // ObjectHandle_FromLuaTable
    ecx = esp + 0x2C;
    esi = eax;
    memory<u8>(esp + 0x510) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::shared::fn_8AC2F8 + 0xCE);  // LuaObject_Destruct
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x140);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_8AC2F8 + 0xDA);
    ecx = esp + 0x18;
    memory<u8>(eax + 0x1D4) = u8(0);
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ResultCount, game::exe::fn::shared::fn_8AC2F8 + 0xEA);  // LuaObject_ResultCount
    ecx = esp + 0x18;
    esi = eax;
    memory<u8>(esp + 0x510) = u8(1);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::shared::fn_8AC2F8 + 0xFD);  // LuaObject_Destruct
    ecx = esp + 0x40;
    memory<u32>(esp + 0x510) = edi;
    enter(c, esp, game::exe::fn::mission::endScripts, game::exe::fn::shared::fn_8AC2F8 + 0x10D);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x508);
    edi = pop(c);
    eax = esi;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x504u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_8AC2F8), "auto_mixed", "sub_8AC2F8", enter_8AC2F8},
};
const bool installed = install(rows);
}  // namespace
}
