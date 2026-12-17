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
    enter(c, esp, game::exe::fn::script::BSP_MissionLuaHost_RunScriptFile, game::exe::fn::shared::fn_885FD0 + 0x7);  // MissionLuaHost_RunScriptFile
    ebx = 0;
    if (memory<u8>(esp + 0x34) == u8(ebx)) goto at88608D;
    memory<u32>(esp + 0x14) = ebx;
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    push(c, esi);
    ecx = esp + 0x10;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_885FD0 + 0x2D);  // NativeString_Assign
    eax = esp + 0x14;
    push(c, eax);
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = memory<u32>(game::exe::var::mission::fileSystem);
    memory<u8>(esp + 0x30) = u8(1);
    enter(c, esp, game::exe::fn::script::BSP_VfsManager_AppendLuaScriptOverrides, game::exe::fn::shared::fn_885FD0 + 0x47);  // VfsManager_AppendLuaScriptOverrides
    ecx = memory<u32>(esp + 0x10);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x28) = u8(u8(ebx));
    if (zero) goto at88603A;
    eax = memory<u32>(esp + 0xC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_885FD0 + 0x63);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_885FD0 + 0x6A);  // SizedStoragePool_ReturnBlock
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
    eax = game::exe::var::data::data_F87904;
at88605B:
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_MissionLuaHost_RunScriptFile, game::exe::fn::shared::fn_885FD0 + 0x93);  // MissionLuaHost_RunScriptFile
    esi += 8;
    eax = esi - 4;
    if (eax != edi) goto at886050;
at88606D:
    push(c, ebx);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x30) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::stringArray::resize, game::exe::fn::shared::fn_885FD0 + 0xAF);  // NativeStringVector_Resize
    ecx = memory<u32>(esp + 0x18);
    push(c, ecx);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::shared::fn_885FD0 + 0xB9);  // _free_00bf6989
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
    {s32(game::exe::fn::shared::fn_885FD0), "auto_mixed", "sub_885FD0", enter_885FD0},
};
const bool installed = install(rows);
}  // namespace
}
