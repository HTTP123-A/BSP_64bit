// xshared885fd0m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared885fd0m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared885fd0m {
namespace {
// 885FD0
// to be polished: plain form, because: stack at ret
void enter_885FD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    ebp = ecx;
    enter(c, esp, 0x885110u, 0x885FD7u);  // MissionLuaHost_RunScriptFile
    ebx = 0;
    if (memory<u8>(esp + 0x34) == u8(ebx)) goto at88608D;
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    push(c, esi);
    ecx = esp + 0x10;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, 0x41E870u, 0x885FFDu);  // NativeString_Assign
    eax = esp + 0x14;
    push(c, eax);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(0x109CEECu);
    memory<u8>(esp + 0x30) = u8(1);
    enter(c, esp, 0xBDEF90u, 0x886017u);  // VfsManager_AppendLuaScriptOverrides
    ecx = memory<u32>(esp + 0x10);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x28) = u8(u8(ebx));
    if (zero) goto at88603A;
    eax = memory<u32>(esp + 0xC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x886033u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x88603Au);  // SizedStoragePool_ReturnBlock
at88603A:
    eax = memory<u32>(esp + 0x14);
    edx = memory<u32>(esp + 0x18);
    push(c, edi);
    edi = eax + edx * 8;
    if (eax == edi) goto at88606D;
    esi = eax + 4;
    ecx = ecx;
at886050:
    eax = memory<u32>(esi);
    if (eax != ebx) goto at88605B;
    eax = 0xF87904u;
at88605B:
    push(c, eax);
    ecx = ebp;
    enter(c, esp, 0x885110u, 0x886063u);  // MissionLuaHost_RunScriptFile
    esi += 8;
    eax = esi - 4;
    if (eax != edi) goto at886050;
at88606D:
    push(c, ebx);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x30) = 0xFFFFFFFFu;
    enter(c, esp, 0x427110u, 0x88607Fu);  // NativeStringVector_Resize
    ecx = memory<u32>(esp + 0x18);
    push(c, ecx);
    enter(c, esp, 0xBF6989u, 0x886089u);  // _free_00bf6989
    esp += 4;
    edi = pop(c);
at88608D:
    ecx = memory<u32>(esp + 0x20);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x20u;
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {0x885FD0, "auto_mixed", "sub_885FD0", enter_885FD0},
};
const bool installed = install(rows);
}  // namespace
}
