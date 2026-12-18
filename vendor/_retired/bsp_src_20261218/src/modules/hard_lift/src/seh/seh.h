// seh.h - hard_lift group seh (namespace hl::seh): MSVC C++ EH funclets "mov eax, offset FuncInfo; jmp
// __CxxFrameHandler3 (0xBF6B43)". CHUA THU trong game.
// seh_funclet / no_hook: these are reached only through the exe's EH tables (fs:[0] registration of the owning function),
// never by a call; a jmp hook would be pointless and the hybrid keeps the exe bytes. The port exists for native64
// (Legacy32 image): same FuncInfo, frame handler called with the 4 cdecl args (pExcept, pRegNode, pContext, pDispCtx)
// and EAX = FuncInfo (the handler's only register live-in).
#pragma once
#include "hl_core.h"
namespace hl {
namespace seh {

constexpr u32 kCxxFrameHandler3 = 0xBF6B43;

template <class E>
inline u32 funclet(E& e, u32 func_info, const Regs& r, const u32* A) {
    Regs g{func_info, r.ecx, r.edx, r.ebx, r.esi, r.edi};
    return e.callx(0xBF6B43, g, A, 4, RET_EAX).eax;   // jmp: same 4 stack args, handler is cdecl (caller pops)
}

// 00CC2E58 BSP_MeshWeightNamesRead_CompilerExceptionHandler  FuncInfo 0xDFC628
template <class E> u32 eh_cc2e58(E& e, const Regs& r, const u32* A) { return funclet(e, 0xDFC628, r, A); }
// 00CC2EA0 BSP_Mesh_SubsetFieldHandler                       FuncInfo 0xDFC688
template <class E> u32 eh_cc2ea0(E& e, const Regs& r, const u32* A) { return funclet(e, 0xDFC688, r, A); }
// 00CC2EB8 BSP_Mesh_FieldsHandler                            FuncInfo 0xDFC6B4
template <class E> u32 eh_cc2eb8(E& e, const Regs& r, const u32* A) { return funclet(e, 0xDFC6B4, r, A); }
// 00CC2ED8 BSP_Mesh_NodeConstructorHandler                   FuncInfo 0xDFC6E0
template <class E> u32 eh_cc2ed8(E& e, const Regs& r, const u32* A) { return funclet(e, 0xDFC6E0, r, A); }
// 00CC2F03 BSP_MeshResource_Support_00cc2f03                 FuncInfo 0xDFC714
template <class E> u32 eh_cc2f03(E& e, const Regs& r, const u32* A) { return funclet(e, 0xDFC714, r, A); }
// 00CC2F43 BSP_MeshResource_Support_00cc2f43                 FuncInfo 0xDFC77C
template <class E> u32 eh_cc2f43(E& e, const Regs& r, const u32* A) { return funclet(e, 0xDFC77C, r, A); }
// 00C5E123 BSP_NativeStringPool_GetSingleton_ExceptionHandler FuncInfo 0xD841EC
template <class E> u32 eh_c5e123(E& e, const Regs& r, const u32* A) { return funclet(e, 0xD841EC, r, A); }
// 00C64EF3 EH_FrameJobPool_GetSingleton                      FuncInfo 0xD8D4F0
template <class E> u32 eh_c64ef3(E& e, const Regs& r, const u32* A) { return funclet(e, 0xD8D4F0, r, A); }

}  // namespace seh
}  // namespace hl
