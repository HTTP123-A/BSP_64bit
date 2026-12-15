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
    push(c, 0xD13660u);  // "luaMW_RemoveUntouchableUnit failed:"
    push(c, edi);
    enter(c, esp, 0xBF7680u, 0x8AC303u);  // _memcpy
    esp += 0xCu;
    push(c, 1);
    push(c, esi);
    push(c, edi);
    enter(c, esp, 0x419CC0u, 0x8AC30Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x8AC316u);  // SizedStoragePool_ReturnBlock
    edi |= 0xFFFFFFFFu;
    if ((memory<u8>(0xF881ACu) & 1) != 0) goto at8AC36A;
    memory<u32>(0xF881ACu) |= 1;
    push(c, 0xD11294u);  // "luakod"
    ecx = esp + 0x14;
    memory<u32>(esp + 0x514) = ebp;
    enter(c, esp, 0x41E870u, 0x8AC33Eu);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x14);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(0xF881A8u) = ebp;
    if (zero) goto at8AC363;
    eax = memory<u32>(esp + 0x10);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x8AC35Cu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x8AC363u);  // SizedStoragePool_ReturnBlock
at8AC363:
    memory<u32>(esp + 0x510) = edi;
at8AC36A:
    push(c, ebx);
    ecx = esp + 0x44;
    enter(c, esp, 0xB66C00u, 0x8AC374u);  // LuaStateOwner_ConstructBorrowed
    eax = esp + 0x18;
    push(c, eax);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x514) = 1;
    enter(c, esp, 0xB679B0u, 0x8AC38Du);  // LuaObject_OpenCallFrame
    push(c, ebp);
    ecx = esp + 0x30;
    push(c, ecx);
    setLow(ebx, 2);
    ecx = esp + 0x20;
    memory<u8>(esp + 0x518) = u8(u8(ebx));
    enter(c, esp, 0xB677E0u, 0x8AC3A5u);  // LuaObject_ArgumentAt
    ecx = eax;
    memory<u8>(esp + 0x510) = u8(3);
    enter(c, esp, 0x888AA0u, 0x8AC3B4u);  // ObjectHandle_FromLuaTable
    ecx = esp + 0x2C;
    esi = eax;
    memory<u8>(esp + 0x510) = u8(u8(ebx));
    enter(c, esp, 0xB67700u, 0x8AC3C6u);  // LuaObject_Destruct
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x140);
    ecx = esi;
    enter(c, esp, eax, 0x8AC3D2u);
    ecx = esp + 0x18;
    memory<u8>(eax + 0x1D4) = u8(0);
    enter(c, esp, 0xB66400u, 0x8AC3E2u);  // LuaObject_ResultCount
    ecx = esp + 0x18;
    esi = eax;
    memory<u8>(esp + 0x510) = u8(1);
    enter(c, esp, 0xB67700u, 0x8AC3F5u);  // LuaObject_Destruct
    ecx = esp + 0x40;
    memory<u32>(esp + 0x510) = edi;
    enter(c, esp, 0xB669A0u, 0x8AC405u);  // LuaStateOwner_Close_00b669a0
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
    {0x8AC2F8, "auto_mixed", "sub_8AC2F8", enter_8AC2F8},
};
const bool installed = install(rows);
}  // namespace
}
