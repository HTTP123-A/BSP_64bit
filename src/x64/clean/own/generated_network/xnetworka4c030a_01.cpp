// xnetworka4c030a_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka4c030a_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetworka4c030a {
namespace {
// A4C030
// to be polished: plain form, because: stack at join
void enter_A4C030(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    esp -= 0xCu;
    push(c, ebx);
    push(c, ebp);
    ebp = ecx;
    ebx = 0;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xC) = ebp;
    if (!zero) goto atA4C04C;
    ebp = pop(c);
    eax = 0x80070057u;
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 4; return;
atA4C04C:
    push(c, esi);
    push(c, edi);
    push(c, game::exe::var::data::data_109DD16);
    push(c, 0x2Cu);
    enter(c, esp, game::exe::fn::other::fn_BFD017, game::exe::fn::network::BSP_XLiveIpc_Create + 0x2A);
    esi = eax;
    esp += 8;
    if (esi == ebx) goto atA4C0BE;
    ebp = memory<u32>(game::exe::var::import::kernel32_SetLastError);
    edi = 1;
    push(c, ebx);
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    memory<u32>(esi + 8) = ebx;
    memory<u32>(esi + 0xC) = ebx;
    memory<u32>(esi + 0x10) = ebx;
    memory<u32>(esi + 0x18) = ebx;
    memory<u32>(esi + 0x1C) = ebx;
    memory<u32>(esi + 0x24) = ebx;
    memory<u32>(esi + 0x28) = edi;
    enter(c, esp, ebp, game::exe::fn::network::BSP_XLiveIpc_Create + 0x5B);
    push(c, ebx);
    push(c, ebx);
    push(c, edi);
    push(c, ebx);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_CreateEventA), game::exe::fn::network::BSP_XLiveIpc_Create + 0x65);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 8) = eax;
    if (!zero) goto atA4C0E7;
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_GetLastError), game::exe::fn::network::BSP_XLiveIpc_Create + 0x72);
    edi = eax;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (!zero) goto atA4C0D0;
    edi = 0x507u;
    edi &= 0xFFFFu;
    edi |= 0x80070000u;
    goto atA4C1BA;
atA4C0BE:
    edi = 0x8007000Eu;
    eax = edi;
    edi = pop(c);
    esi = pop(c);
    memory<u32>(ebp) = ebx;
    ebp = pop(c);
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 4; return;
atA4C0D0:
    if (less || zero) goto atA4C1BA;
    edi &= 0xFFFFu;
    edi |= 0x80070000u;
    goto atA4C1BA;
atA4C0E7:
    push(c, esi);
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::network::BSP_XLivePipe_Open, game::exe::fn::network::BSP_XLiveIpc_Create + 0xBF);  // XLivePipe_Open
    if (s32(eax) < s32(ebx)) goto atA4C1BE;
    ecx = memory<u32>(esi);
    eax = esp + 0x10;
    push(c, eax);
    push(c, 8);
    push(c, ecx);
    memory<u32>(esi + 0x24) = edi;
    enter(c, esp, game::exe::fn::network::BSP_PipeIPC_SendXlivePipeCapacity_00a5df96, game::exe::fn::network::BSP_XLiveIpc_Create + 0xD9);  // PipeIPC_SendXlivePipeCapacity_00a5df96
    if (s32(eax) < s32(ebx)) goto atA4C1BE;
    eax = memory<u32>(esp + 0x10);
    eax += 4;
    { const u32 left = eax, right = 0x400u, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esi + 0x1C) = eax;
    if (carry || zero) goto atA4C12A;
    memory<u32>(esi + 0x1C) = ebx;
    goto atA4C1BE;
atA4C12A:
    push(c, game::exe::var::data::data_109DD16);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_BFD012, game::exe::fn::network::BSP_XLiveIpc_Create + 0x105);
    esp += 8;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x18) = eax;
    if (!zero) goto atA4C144;
    memory<u32>(esi + 0x1C) = ebx;
    goto atA4C1BE;
atA4C144:
    eax = memory<u32>(esi);
    edx = esp + 0x10;
    push(c, edx);
    push(c, 8);
    push(c, eax);
    enter(c, esp, game::exe::fn::network::BSP_PipeIPC_ReceiveXlivePipeCapacity_00a5dfce, game::exe::fn::network::BSP_XLiveIpc_Create + 0x123);  // PipeIPC_ReceiveXlivePipeCapacity_00a5dfce
    edi = eax;
    if (s32(edi) < s32(ebx)) goto atA4C1BE;
    eax = memory<u32>(esp + 0x10);
    eax += 4;
    { const u32 left = eax, right = 0x400u, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esi + 0x10) = eax;
    if (carry || zero) goto atA4C16F;
    memory<u32>(esi + 0x10) = ebx;
    goto atA4C1BE;
atA4C16F:
    push(c, game::exe::var::data::data_109DD16);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::fn_BFD012, game::exe::fn::network::BSP_XLiveIpc_Create + 0x14A);
    esp += 8;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0xC) = eax;
    if (!zero) goto atA4C189;
    memory<u32>(esi + 0x10) = ebx;
    goto atA4C1BE;
atA4C189:
    push(c, ebx);
    enter(c, esp, ebp, game::exe::fn::network::BSP_XLiveIpc_Create + 0x15C);
    push(c, ebx);
    push(c, ebx);
    push(c, esi);
    push(c, game::exe::fn::network::BSP_XLiveIpc_ThreadEntry);
    push(c, ebx);
    push(c, ebx);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_CreateThread), game::exe::fn::network::BSP_XLiveIpc_Create + 0x16C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 4) = eax;
    if (!zero) goto atA4C1BA;
    enter(c, esp, game::exe::fn::network::BSP_XLiveIpc_LastError, game::exe::fn::network::BSP_XLiveIpc_Create + 0x178);  // XLiveIpc_LastError
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    if (zero) goto atA4C1BA;
    if (less || zero) goto atA4C1B8;
    eax &= 0xFFFFu;
    eax |= 0x80070000u;
atA4C1B8:
    edi = eax;
atA4C1BA:
    if (s32(edi) >= s32(ebx)) goto atA4C212;
atA4C1BE:
    eax = memory<u32>(esi);
    if (eax == ebx) goto atA4C1CC;
    push(c, eax);
    enter(c, esp, game::exe::fn::network::BSP_XLivePipe_Close, game::exe::fn::network::BSP_XLiveIpc_Create + 0x19A);  // XLivePipe_Close
    memory<u32>(esi) = ebx;
atA4C1CC:
    eax = memory<u32>(esi + 8);
    if (eax == ebx) goto atA4C1DD;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::closeHandle), game::exe::fn::network::BSP_XLiveIpc_Create + 0x1AA);
    memory<u32>(esi + 8) = ebx;
atA4C1DD:
    eax = memory<u32>(esi + 0xC);
    if (eax == ebx) goto atA4C1F0;
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::network::BSP_XLiveIpc_Create + 0x1BA);  // _free_00bf6989
    esp += 4;
    memory<u32>(esi + 0xC) = ebx;
atA4C1F0:
    eax = memory<u32>(esi + 0x18);
    if (eax == ebx) goto atA4C203;
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::network::BSP_XLiveIpc_Create + 0x1CD);  // _free_00bf6989
    esp += 4;
    memory<u32>(esi + 0x18) = ebx;
atA4C203:
    push(c, esi);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::network::BSP_XLiveIpc_Create + 0x1D9);  // _free
    esp += 4;
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::fn_BFBDBB, game::exe::fn::network::BSP_XLiveIpc_Create + 0x1E2);
atA4C212:
    ebp = memory<u32>(esp + 0x14);
    ebx = esi;
    eax = edi;
    edi = pop(c);
    esi = pop(c);
    memory<u32>(ebp) = ebx;
    ebp = pop(c);
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_XLiveIpc_Create), "auto_network", "XLiveIpc_Create", enter_A4C030},
};
const bool installed = install(rows);
}  // namespace
}
