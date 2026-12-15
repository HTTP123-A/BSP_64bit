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
    enter(c, esp, 0x41DD40u, 0x8C29A7u);  // NativeString_Resize
    edi = memory<u32>(esp + 0x10);
    if (edi == esi) goto at8C29D7;
    esi = memory<u32>(esp + 0xC);
    esi += 1;
    push(c, esi);
    push(c, 0xD14CF8u);  // "luaMW_InsertFishSchool failed:"
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x8C29C2u);  // _memcpy
    esp += 0xCu;
    push(c, 1);
    push(c, esi);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x8C29CEu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x8C29D5u);  // SizedStoragePool_ReturnBlock
    esi = 0;
at8C29D7:
    push(c, ebp);
    ecx = esp + 0x4C;
    enter(c, esp, 0xB66C00u, 0x8C29E1u);  // LuaStateOwner_ConstructBorrowed
    eax = esp + 0x14;
    push(c, eax);
    ecx = esp + 0x4C;
    memory<u32>(esp + 0x51C) = esi;
    enter(c, esp, 0xB679B0u, 0x8C29F6u);  // LuaObject_OpenCallFrame
    push(c, esi);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x520) = u8(1);
    enter(c, esp, 0xB677E0u, 0x8C2A0Du);  // LuaObject_ArgumentAt
    ecx = eax;
    memory<u8>(esp + 0x518) = u8(2);
    enter(c, esp, 0xB66290u, 0x8C2A1Cu);  // LuaObject_GetInteger
    ecx = esp + 0x28;
    esi = eax;
    memory<u8>(esp + 0x518) = u8(1);
    enter(c, esp, 0xB67700u, 0x8C2A2Fu);  // LuaObject_Destruct
    push(c, 1);
    edx = esp + 0x2C;
    push(c, edx);
    ecx = esp + 0x1C;
    enter(c, esp, 0xB677E0u, 0x8C2A3Fu);  // LuaObject_ArgumentAt
    edx = eax;
    ecx = esp + 0x3C;
    memory<u8>(esp + 0x518) = u8(3);
    enter(c, esp, 0x888760u, 0x8C2A52u);  // LuaObject_ReadVector3
    ecx = esp + 0x28;
    memory<u8>(esp + 0x518) = u8(1);
    enter(c, esp, 0xB67700u, 0x8C2A63u);  // LuaObject_Destruct
    edx = esp + 0x3C;
    ecx = esi;
    enter(c, esp, 0x709620u, 0x8C2A6Eu);  // FishSchool_CreateFromDesc
    ecx = esp + 0x14;
    enter(c, esp, 0xB66400u, 0x8C2A77u);  // LuaObject_ResultCount
    ecx = esp + 0x14;
    esi = eax;
    memory<u8>(esp + 0x518) = u8(0);
    enter(c, esp, 0xB67700u, 0x8C2A8Au);  // LuaObject_Destruct
    ecx = esp + 0x48;
    memory<u32>(esp + 0x518) = 0xFFFFFFFFu;
    enter(c, esp, 0xB669A0u, 0x8C2A9Eu);  // LuaStateOwner_Close_00b669a0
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
    {0x8C298B, "auto_mixed", "sub_8C298B", enter_8C298B},
};
const bool installed = install(rows);
}  // namespace
}
