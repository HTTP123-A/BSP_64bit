// xcamera_and_inputb79bc0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputb79bc0f_calls.h"
#include "../auto/plain_support.h"

namespace game::xcamera_and_inputb79bc0f {
namespace {
// B79BC0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_B79BC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::ResourceInstance_BindAnimatorsSkinAndCameraTarge);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x104u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    ebx = ecx;
    push(c, edi);
    push(c, ebx);
    ecx = esp + 0x4C;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::camera::BSP_ResourceInstance_GetCompactTrackBindingRange, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x35);  // ResourceInstance_GetCompactTrackBindingRange
    if (memory<u32>(esp + 0x54) == 0) goto atB79ED8;
    push(c, 0x20u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x47);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x24) = eax;
    ecx = 0;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = ecx;
    if (zero) goto atB79C28;
    ecx = eax;
    enter(c, esp, game::exe::fn::models::BSP_AnimationRegistry_Construct, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x62);  // AnimationRegistry_Construct
    memory<u32>(esp + 0x10) = eax;
    goto atB79C2C;
atB79C28:
    memory<u32>(esp + 0x10) = ecx;
atB79C2C:
    edi = memory<u32>(esp + 0x54);
    ebp = memory<u32>(esp + 0x50);
    esi = 0;
    { const u32 result = u32(edi); carry = false; zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (carry || zero) goto atB79CB5;
atB79C45:
    if (memory<u32>(esp + 0x4C) != 0) goto atB79C51;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x91);  // LIBCRT_unmatched_00bf6713
atB79C51:
    eax = memory<u32>(esp + 0x4C);
    if (ebp != memory<u32>(eax + 4)) goto atB79C5F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x9F);  // LIBCRT_unmatched_00bf6713
atB79C5F:
    ecx = memory<u32>(ebp + 0x14);
    if (ecx == 0) goto atB79C72;
    eax = memory<u32>(ebp + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto atB79C77;
atB79C72:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xB7);  // LIBCRT_unmatched_00bf6713
atB79C77:
    ecx = memory<u32>(esp + 0x4C);
    if (ebp != memory<u32>(ecx + 4)) goto atB79C85;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xC5);  // LIBCRT_unmatched_00bf6713
atB79C85:
    ecx = memory<u32>(ebp + 0x14);
    if (ecx == 0) goto atB79C98;
    eax = memory<u32>(ebp + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto atB79C9D;
atB79C98:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xDD);  // LIBCRT_unmatched_00bf6713
atB79C9D:
    edx = memory<u32>(ebp + 0x14);
    eax = memory<u32>(esp + 0x10);
    ecx = memory<u32>(edx + esi * 8 + 4);
    push(c, eax);
    enter(c, esp, game::exe::fn::models::BSP_CompactTrackItem_RegisterAnimationNames, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xEE);  // CompactTrackItem_RegisterAnimationNames
    esi += 1;
    if (esi < edi) goto atB79C45;
atB79CB5:
    ecx = ebx;
    memory<u32>(esp + 0x14) = 0;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetNodeCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x104);  // ResourceInstance_GetNodeCount
    if (s32(eax) <= 0) goto atB79EBE;
    esp = esp;
atB79CD0:
    ecx = memory<u32>(ebx + 0x14);
    if (ecx == 0) goto atB79CE5;
    eax = memory<u32>(ebx + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (memory<u32>(esp + 0x14) < eax) goto atB79CEA;
atB79CE5:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x12A);  // LIBCRT_unmatched_00bf6713
atB79CEA:
    ecx = memory<u32>(ebx + 0x14);
    edx = memory<u32>(esp + 0x14);
    edi = memory<u32>(ecx + edx * 4);
    push(c, 0x38u);
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x13F);  // operator_new_00bf681b
    esi = eax;
    esp += 4;
    memory<u32>(esp + 0x24) = esi;
    ecx = 0;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 1;
    if (zero) goto atB79DAC;
    if (edi == ecx) goto atB79D42;
    eax = memory<u32>(edi);
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, game::exe::fn::scene::typeSkinModel, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x16C);  // SkinModel_GetCurrentType
    push(c, eax);
    eax = memory<u32>(esp + 0x24);
    eax = memory<u32>(eax + 0xC);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x178);
    ecx = 0;
    if (u8(eax) == 0) goto atB79D42;
    eax = edi;
    goto atB79D44;
atB79D42:
    eax = 0;
atB79D44:
    x0 = {};
    memory<u32>(esi) = game::exe::vtable::EffectsCounted;
    memory<u32>(esi + 4) = 1;
    memory<u32>(esi + 0x20) = ecx;
    memory<u32>(esi + 0x24) = ecx;
    memory<u32>(esi + 0x28) = ecx;
    memory<u32>(esi + 0x2C) = ecx;
    memory<u32>(esi + 8) = x0.u[0];
    memory<u32>(esi + 0xC) = x0.u[0];
    memory<u32>(esi + 0x10) = x0.u[0];
    memory<u32>(esi + 0x14) = x0.u[0];
    memory<u32>(esi + 0x18) = x0.u[0];
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x1C) = x0.u[0];
    setLow(edx, (zero) ? 1 : 0);
    memory<u32>(esp + 0xAC) = x0.u[0];
    memory<u32>(esp + 0xB0) = x0.u[0];
    memory<u32>(esp + 0xB4) = x0.u[0];
    memory<u32>(esi) = game::exe::var::rdata::rdata_D62EB0;
    memory<u8>(esi + 0x30) = u8(u8(edx));
    memory<u32>(esi + 0x34) = ecx;
    goto atB79DAE;
atB79DAC:
    esi = 0;
atB79DAE:
    edi = 0;
    { const u32 left = memory<u32>(esp + 0x54), right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x11C) = 0xFFFFFFFFu;
    if (carry || zero) goto atB79E4A;
atB79DC5:
    if (memory<u32>(esp + 0x4C) != 0) goto atB79DD1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x211);  // LIBCRT_unmatched_00bf6713
atB79DD1:
    eax = memory<u32>(esp + 0x4C);
    if (ebp != memory<u32>(eax + 4)) goto atB79DDF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x21F);  // LIBCRT_unmatched_00bf6713
atB79DDF:
    ecx = memory<u32>(ebp + 0x14);
    if (ecx == 0) goto atB79DF2;
    eax = memory<u32>(ebp + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto atB79DF7;
atB79DF2:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x237);  // LIBCRT_unmatched_00bf6713
atB79DF7:
    ecx = memory<u32>(ebp + 0x14);
    edx = memory<u32>(esp + 0x18);
    if (edx == memory<u32>(ecx + edi * 8)) goto atB79E0E;
    edi += 1;
    if (edi < memory<u32>(esp + 0x54)) goto atB79DC5;
    goto atB79E4A;
atB79E0E:
    if (memory<u32>(esp + 0x4C) != 0) goto atB79E1A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x25A);  // LIBCRT_unmatched_00bf6713
atB79E1A:
    eax = memory<u32>(esp + 0x4C);
    if (ebp != memory<u32>(eax + 4)) goto atB79E28;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x268);  // LIBCRT_unmatched_00bf6713
atB79E28:
    ecx = memory<u32>(ebp + 0x14);
    if (ecx == 0) goto atB79E3B;
    eax = memory<u32>(ebp + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto atB79E40;
atB79E3B:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x280);  // LIBCRT_unmatched_00bf6713
atB79E40:
    ecx = memory<u32>(ebp + 0x14);
    edi = memory<u32>(ecx + edi * 8 + 4);
    memory<u32>(esi + 0x34) = edi;
atB79E4A:
    ecx = memory<u32>(esp + 0x18);
    push(c, esi);
    enter(c, esp, game::exe::fn::models::BSP_Node_AssignAnimator, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x294);  // Node_AssignAnimator
    edi = memory<u32>(esi + 0x2C);
    if (edi == memory<u32>(esp + 0x10)) goto atB79E8E;
    eax = memory<u32>(esp + 0x10);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esi + 0x2C) = eax;
    if (zero) goto atB79E74;
    edx = eax;
    edx += 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x2B4);
atB79E74:
    if (edi == 0) goto atB79E8E;
    eax = edi + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x2C2);
    if (eax != 0) goto atB79E8E;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x2CE);
atB79E8E:
    ecx = esi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x2D8);
    if (eax != 0) goto atB79EA4;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x2E4);
atB79EA4:
    esi = memory<u32>(esp + 0x14);
    esi += 1;
    ecx = ebx;
    memory<u32>(esp + 0x14) = esi;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetNodeCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x2F6);  // ResourceInstance_GetNodeCount
    if (s32(esi) < s32(eax)) goto atB79CD0;
atB79EBE:
    esi = memory<u32>(esp + 0x10);
    ecx = esi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x30C);
    if (eax != 0) goto atB79ED8;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x318);
atB79ED8:
    push(c, ebx);
    ecx = esp + 0x90;
    enter(c, esp, game::exe::fn::camera::BSP_ResourceInstance_GetTrackBindingRange, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x325);  // ResourceInstance_GetTrackBindingRange
    ebp = 0;
    if (memory<u32>(esp + 0x98) == ebp) goto atB7A744;
    push(c, 0x20u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x33B);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x24) = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 2;
    if (zero) goto atB79F1E;
    ecx = eax;
    enter(c, esp, game::exe::fn::models::BSP_AnimationRegistry_Construct, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x358);  // AnimationRegistry_Construct
    memory<u32>(esp + 0x18) = eax;
    goto atB79F22;
atB79F1E:
    memory<u32>(esp + 0x18) = ebp;
atB79F22:
    memory<u32>(esp + 0x3C) = ebp;
    memory<u32>(esp + 0x40) = ebp;
    memory<u32>(esp + 0x44) = ebp;
    ecx = memory<u32>(ebx + 0x14);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x11C) = 3;
    if (!zero) goto atB79F44;
    eax = 0;
    goto atB79F4C;
atB79F44:
    eax = memory<u32>(ebx + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
atB79F4C:
    push(c, eax);
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::postprocessNodeTracks::resize, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x396);  // PostprocessNodeTracks_Resize
    ecx = ebx;
    esi = 0;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetNodeCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x39F);  // ResourceInstance_GetNodeCount
    if (s32(eax) <= 0) goto atB79F9A;
    edi = memory<u32>(esp + 0x3C);
atB79F67:
    ecx = memory<u32>(ebx + 0x14);
    if (ecx == 0) goto atB79F7A;
    eax = memory<u32>(ebx + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto atB79F7F;
atB79F7A:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x3BF);  // LIBCRT_unmatched_00bf6713
atB79F7F:
    ecx = memory<u32>(ebx + 0x14);
    edx = memory<u32>(ecx + esi * 4);
    memory<u32>(edi) = edx;
    ecx = ebx;
    esi += 1;
    edi += 0x10u;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetNodeCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x3D4);  // ResourceInstance_GetNodeCount
    if (s32(esi) < s32(eax)) goto atB79F67;
    ebp = 0;
atB79F9A:
    if (memory<u32>(esp + 0x98) <= ebp) goto atB7A085;
    edi = memory<u32>(esp + 0x94);
    edi = edi;
atB79FB0:
    ebx = memory<u32>(esp + 0x90);
    if (ebx != 0) goto atB79FC0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x400);  // LIBCRT_unmatched_00bf6713
atB79FC0:
    if (edi != memory<u32>(ebx + 4)) goto atB79FCA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x40A);  // LIBCRT_unmatched_00bf6713
atB79FCA:
    ecx = memory<u32>(edi + 0x14);
    if (ecx == 0) goto atB79FDD;
    eax = memory<u32>(edi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (ebp < eax) goto atB79FE2;
atB79FDD:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x422);  // LIBCRT_unmatched_00bf6713
atB79FE2:
    { const u32 left = edi, right = memory<u32>(ebx + 4), result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(edi + 0x14);
    esi = memory<u32>(eax + ebp * 8);
    if (!zero) goto atB79FF2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x432);  // LIBCRT_unmatched_00bf6713
atB79FF2:
    ecx = memory<u32>(edi + 0x14);
    if (ecx == 0) goto atB7A005;
    eax = memory<u32>(edi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (ebp < eax) goto atB7A00A;
atB7A005:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x44A);  // LIBCRT_unmatched_00bf6713
atB7A00A:
    edx = memory<u32>(esp + 0x40);
    ecx = memory<u32>(edi + 0x14);
    ebx = memory<u32>(ecx + ebp * 8 + 4);
    eax = 0;
    if (s32(edx) <= 0) goto atB7A069;
    ecx = memory<u32>(esp + 0x3C);
atB7A020:
    if (memory<u32>(ecx) == esi) goto atB7A030;
    eax += 1;
    ecx += 0x10u;
    if (s32(eax) < s32(edx)) goto atB7A020;
    goto atB7A069;
atB7A030:
    edx = memory<u32>(esp + 0x3C);
    eax = eax << 4;
    esi = eax + edx + 4;
    eax = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) != eax) goto atB7A057;
    eax += eax;
    if (s32(eax) > 1) goto atB7A04F;
    eax = 1;
atB7A04F:
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_PostprocessItemPointers_Reserve, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x497);  // PostprocessItemPointers_Reserve
atB7A057:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esi);
    eax = ecx + eax * 4;
    if (eax == 0) goto atB7A065;
    memory<u32>(eax) = ebx;
atB7A065:
    memory<u32>(esi + 4) += 1;
atB7A069:
    edx = memory<u32>(esp + 0x18);
    push(c, edx);
    ecx = ebx;
    enter(c, esp, game::exe::fn::models::BSP_TrackItem_RegisterAnimationNames, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x4B5);  // TrackItem_RegisterAnimationNames
    ebp += 1;
    if (ebp < memory<u32>(esp + 0x98)) goto atB79FB0;
atB7A085:
    if (s32(memory<u32>(esp + 0x40)) <= 0) goto atB7A30F;
    eax = memory<u32>(esp + 0x3C);
    ecx = memory<u32>(esp + 0x40);
    memory<u32>(esp + 0x14) = eax;
    memory<u32>(esp + 0x20) = ecx;
atB7A0A0:
    edx = memory<u32>(esp + 0x14);
    eax = memory<u32>(edx);
    push(c, 0x30u);
    memory<u32>(esp + 0x5C) = eax;
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x4F1);  // operator_new_00bf681b
    edi = 0;
    esp += 4;
    if (eax == edi) goto atB7A117;
    x0 = {};
    memory<u32>(eax) = game::exe::vtable::EffectsCounted;
    memory<u32>(eax + 4) = 1;
    memory<u32>(eax) = game::exe::vtable::NodeAnimator;
    memory<u32>(eax + 0x20) = edi;
    memory<u32>(eax + 0x24) = edi;
    memory<u32>(eax + 0x28) = edi;
    memory<u32>(eax + 0x2C) = edi;
    memory<u32>(eax + 8) = x0.u[0];
    memory<u32>(eax + 0xC) = x0.u[0];
    memory<u32>(eax + 0x10) = x0.u[0];
    memory<u32>(eax + 0x14) = x0.u[0];
    memory<u32>(eax + 0x18) = x0.u[0];
    memory<u32>(esp + 0xB8) = x0.u[0];
    memory<u32>(esp + 0xBC) = x0.u[0];
    memory<u32>(esp + 0xC0) = x0.u[0];
    memory<u32>(eax + 0x1C) = x0.u[0];
    edi = eax;
atB7A117:
    ebx = memory<u32>(esp + 0x18);
    ebp = memory<u32>(ebx + 0x10);
    { const u32 left = ebp, right = memory<u32>(edi + 0x28), result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    esi = edi + 0x20;
    if (less || zero) goto atB7A12E;
    push(c, ebp);
    ecx = esi;
    enter(c, esp, game::exe::fn::models::BSP_AnimatorTrackPointers_Reserve, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x56E);  // AnimatorTrackPointers_Reserve
atB7A12E:
    eax = memory<u32>(esi + 4);
    if (s32(eax) >= s32(ebp)) goto atB7A14B;
atB7A135:
    ecx = memory<u32>(esi);
    ecx = ecx + eax * 4;
    if (ecx == 0) goto atB7A144;
    memory<u32>(ecx) = 0;
atB7A144:
    eax += 1;
    if (s32(eax) < s32(ebp)) goto atB7A135;
atB7A14B:
    if (s32(ebp) >= s32(memory<u32>(esi + 4))) goto atB7A15B;
    eax |= 0xFFFFFFFFu;
atB7A153:
    memory<u32>(esi + 4) += eax;
    if (s32(ebp) < s32(memory<u32>(esi + 4))) goto atB7A153;
atB7A15B:
    eax = 0;
    memory<u32>(esi + 4) = ebp;
    if (s32(memory<u32>(edi + 0x24)) <= s32(eax)) goto atB7A181;
    goto atB7A170;
atB7A170:
    edx = memory<u32>(esi);
    memory<u32>(edx + eax * 4) = 0;
    eax += 1;
    if (s32(eax) < s32(memory<u32>(edi + 0x24))) goto atB7A170;
atB7A181:
    ecx = memory<u32>(esp + 0x58);
    push(c, edi);
    enter(c, esp, game::exe::fn::models::BSP_Node_AssignAnimator, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x5CB);  // Node_AssignAnimator
    esi = memory<u32>(edi + 0x2C);
    if (esi == ebx) goto atB7A1B9;
    memory<u32>(edi + 0x2C) = ebx;
    ebx += 4;
    push(c, ebx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x5DF);
    if (esi == 0) goto atB7A1B9;
    eax = esi + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x5ED);
    if (eax != 0) goto atB7A1B9;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x5F9);
atB7A1B9:
    ecx = edi + 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x603);
    if (eax != 0) goto atB7A1CF;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x60F);
atB7A1CF:
    eax = 0;
    memory<u32>(esp + 0x1C) = eax;
atB7A1D5:
    ecx = memory<u32>(esp + 0x14);
    if (s32(eax) >= s32(memory<u32>(ecx + 8))) goto atB7A2FD;
    ecx = memory<u32>(ecx + 4);
    ecx = memory<u32>(ecx + eax * 4);
    memory<u32>(esp + 0x2C) = ecx;
    memory<u32>(esp + 0x10) = 0;
    enter(c, esp, game::exe::fn::other::BSP_TrackItem_GetTrackCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x639);  // TrackItem_GetTrackCount
    if (s32(eax) <= 0) goto atB7A2EF;
atB7A201:
    eax = memory<u32>(esp + 0x10);
    edx = memory<u32>(esp + 0x58);
    ecx = memory<u32>(esp + 0x2C);
    ebx = memory<u32>(edx + 0x130);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_TrackItem_GetTrackUnchecked, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x659);  // TrackItem_GetTrackUnchecked
    edi = eax + 8;
    memory<u32>(esp + 0x24) = eax;
    eax = memory<u32>(ebx + 0x2C);
    esi = eax + 8;
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::models::STL_AnimationNameTree_LowerBound, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x66E);  // STL_AnimationNameTree_LowerBound
    { const u32 result = u32(esi); zero = result == 0; }
    ebp = eax;
    memory<u32>(esp + 0x88) = ebp;
    if (!zero) goto atB7A240;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x680);  // LIBCRT_unmatched_00bf6713
atB7A240:
    { const u32 left = ebp, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x84) = esi;
    if (zero) goto atB7A27D;
    if (memory<u32>(edi) != 0) goto atB7A25A;
    eax = memory<u32>(ebp + 0xC);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atB7A270;
atB7A25A:
    if (memory<u32>(ebp + 0xC) == 0) goto atB7A274;
    ecx = memory<u32>(ebp + 0x10);
    edx = memory<u32>(edi + 4);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x6AD);  // __stricmp
    esp += 8;
atB7A270:
    if (s32(eax) < 0) goto atB7A27D;
atB7A274:
    eax = esp + 0x84;
    goto atB7A28F;
atB7A27D:
    eax = memory<u32>(esi + 4);
    memory<u32>(esp + 0x80) = eax;
    memory<u32>(esp + 0x7C) = esi;
    eax = esp + 0x7C;
atB7A28F:
    edi = memory<u32>(eax);
    { const u32 result = u32(edi); zero = result == 0; }
    ecx = memory<u32>(esi + 4);
    ebp = memory<u32>(eax + 4);
    memory<u32>(esp + 0x78) = ecx;
    if (zero) goto atB7A2A3;
    if (edi == esi) goto atB7A2A8;
atB7A2A3:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x6E8);  // LIBCRT_unmatched_00bf6713
atB7A2A8:
    if (ebp != memory<u32>(esp + 0x78)) goto atB7A2B3;
    eax |= 0xFFFFFFFFu;
    goto atB7A2C9;
atB7A2B3:
    if (edi != 0) goto atB7A2BC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x6FC);  // LIBCRT_unmatched_00bf6713
atB7A2BC:
    if (ebp != memory<u32>(edi + 4)) goto atB7A2C6;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x706);  // LIBCRT_unmatched_00bf6713
atB7A2C6:
    eax = memory<u32>(ebp + 0x14);
atB7A2C9:
    edx = memory<u32>(ebx + 0x20);
    ecx = memory<u32>(esp + 0x24);
    esi = memory<u32>(esp + 0x10);
    memory<u32>(edx + eax * 4) = ecx;
    ecx = memory<u32>(esp + 0x2C);
    esi += 1;
    memory<u32>(esp + 0x10) = esi;
    enter(c, esp, game::exe::fn::other::BSP_TrackItem_GetTrackCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x727);  // TrackItem_GetTrackCount
    if (s32(esi) < s32(eax)) goto atB7A201;
atB7A2EF:
    memory<u32>(esp + 0x1C) += 1;
    eax = memory<u32>(esp + 0x1C);
    goto atB7A1D5;
atB7A2FD:
    ecx += 0x10u;
    { const u32 left = memory<u32>(esp + 0x20), right = 1, result = u32(left - right); memory<u32>(esp + 0x20) = result; zero = result == 0; }
    memory<u32>(esp + 0x14) = ecx;
    if (!zero) goto atB7A0A0;
atB7A30F:
    edx = memory<u32>(esp + 0x28);
    push(c, edx);
    ecx = esp + 0x68;
    enter(c, esp, game::exe::fn::models::BSP_ResourceInstance_GetSkinBindingRange, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x75D);  // ResourceInstance_GetSkinBindingRange
    eax = memory<u32>(esp + 0x40);
    if (s32(eax) <= 0) goto atB7A701;
    ecx = memory<u32>(esp + 0x3C);
    ebp = memory<u32>(esp + 0x6C);
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x2C) = eax;
atB7A339:
    edx = memory<u32>(esp + 0x14);
    edi = memory<u32>(edx);
    esi = memory<u32>(edi);
    memory<u32>(esp + 0x10) = edi;
    enter(c, esp, game::exe::fn::scene::typeSkinModel, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x78A);  // SkinModel_GetCurrentType
    push(c, eax);
    eax = memory<u32>(esi + 0xC);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x792);
    if (u8(eax) == 0) goto atB7A678;
    esi = 0;
    ebx = 0;
    memory<u32>(esp + 0x30) = esi;
    memory<u32>(esp + 0x34) = ebx;
    memory<u32>(esp + 0x38) = esi;
    { const u32 left = memory<u32>(esp + 0x70), right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u8>(esp + 0x11C) = u8(4);
    if (carry || zero) goto atB7A47D;
atB7A37C:
    if (memory<u32>(esp + 0x68) != 0) goto atB7A388;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x7C8);  // LIBCRT_unmatched_00bf6713
atB7A388:
    ecx = memory<u32>(esp + 0x68);
    if (ebp != memory<u32>(ecx + 4)) goto atB7A396;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x7D6);  // LIBCRT_unmatched_00bf6713
atB7A396:
    ecx = memory<u32>(ebp + 0x14);
    if (ecx == 0) goto atB7A3A9;
    eax = memory<u32>(ebp + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto atB7A3AE;
atB7A3A9:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x7EE);  // LIBCRT_unmatched_00bf6713
atB7A3AE:
    edx = memory<u32>(ebp + 0x14);
    eax = memory<u32>(edx + esi * 8);
    ecx = memory<u32>(eax + 0x30);
    if (ecx == 0) goto atB7A470;
    if (ecx == edi) goto atB7A3D2;
    edx = edi;
    enter(c, esp, game::exe::fn::other::BSP_Node_HasAncestor, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x80A);  // Node_HasAncestor
    if (u8(eax) == 0) goto atB7A470;
atB7A3D2:
    eax = memory<u32>(esp + 0x68);
    if (ebp != memory<u32>(eax + 4)) goto atB7A3E0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x820);  // LIBCRT_unmatched_00bf6713
atB7A3E0:
    ecx = memory<u32>(ebp + 0x14);
    if (ecx == 0) goto atB7A3F3;
    eax = memory<u32>(ebp + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto atB7A3F8;
atB7A3F3:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x838);  // LIBCRT_unmatched_00bf6713
atB7A3F8:
    ecx = memory<u32>(ebp + 0x14);
    eax = memory<u32>(esp + 0x68);
    { const u32 left = ebp, right = memory<u32>(eax + 4), result = u32(left - right); zero = result == 0; }
    edx = memory<u32>(ecx + esi * 8);
    memory<u32>(esp + 0x74) = edx;
    if (!zero) goto atB7A410;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x850);  // LIBCRT_unmatched_00bf6713
atB7A410:
    ecx = memory<u32>(ebp + 0x14);
    if (ecx == 0) goto atB7A423;
    eax = memory<u32>(ebp + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (esi < eax) goto atB7A428;
atB7A423:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x868);  // LIBCRT_unmatched_00bf6713
atB7A428:
    eax = memory<u32>(esp + 0x38);
    { const u32 left = ebx, right = eax, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(ebp + 0x14);
    edi = memory<u32>(ecx + esi * 8 + 4);
    if (!zero) goto atB7A451;
    eax += eax;
    if (s32(eax) > 1) goto atB7A443;
    eax = 1;
atB7A443:
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_PostprocessPairs_Reserve, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x88D);  // PostprocessPairs_Reserve
    ebx = memory<u32>(esp + 0x34);
atB7A451:
    edx = memory<u32>(esp + 0x30);
    eax = edx + ebx * 8;
    if (eax == 0) goto atB7A465;
    ecx = memory<u32>(esp + 0x74);
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 4) = edi;
atB7A465:
    edi = memory<u32>(esp + 0x10);
    ebx += 1;
    memory<u32>(esp + 0x34) = ebx;
atB7A470:
    esi += 1;
    if (esi < memory<u32>(esp + 0x70)) goto atB7A37C;
atB7A47D:
    push(c, ebx);
    ecx = edi;
    enter(c, esp, game::exe::fn::models::BSP_SkinModel_ResizeBindings, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x8C5);  // SkinModel_ResizeBindings
    push(c, 0);
    ecx = edi;
    enter(c, esp, game::exe::fn::effects::geometry, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x8CE);  // GeneratedModel_GetGeometry
    ecx = eax;
    enter(c, esp, game::exe::fn::scene::boneNames, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x8D5);  // Mesh_GetWeightNames
    if (s32(memory<u32>(eax + 4)) > s32(ebx)) {                              // memreview: a place for every weight name, not only for every skin item: the names number the places
        const u32 names = eax;
        push(c, memory<u32>(names + 4));
        ecx = memory<u32>(esp + 0x14);
        enter(c, esp, game::exe::fn::models::BSP_SkinModel_ResizeBindings, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x8C5);
        eax = names;
    }
    ecx = memory<u32>(esp + 0x28);
    edi = 0;
    memory<u32>(esp + 0x1C) = eax;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetItemCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x8E8);  // ResourceInstance_GetItemCount
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto atB7A5CB;
atB7A4B0:
    ecx = memory<u32>(esp + 0x28);
    push(c, edi);
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetItem, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x8FA);  // ResourceInstance_GetItem
    ebp = eax;
    esi = memory<u32>(ebp);
    enter(c, esp, game::exe::fn::scene::typeSkin, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x904);  // SkinBindingItem_GetTypeDescriptor
    edx = memory<u32>(esi + 0xC);
    push(c, eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x90C);
    if (u8(eax) == 0) goto atB7A5B3;
    eax = 0;
    if (s32(ebx) <= 0) goto atB7A5B3;
    edx = memory<u32>(esp + 0x30);
    ecx = edx + 4;
atB7A4E5:
    if (ebp == memory<u32>(ecx)) goto atB7A4F8;
    eax += 1;
    ecx += 8;
    if (s32(eax) < s32(ebx)) goto atB7A4E5;
    goto atB7A5B3;
atB7A4F8:
    eax = memory<u32>(edx + eax * 8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x24) = eax;
    if (zero) goto atB7A5B3;
    eax = memory<u32>(esp + 0x1C);
    esi = 0;
    if (s32(memory<u32>(eax + 4)) <= s32(esi)) goto atB7A5B3;
    ebx = 0;
atB7A518:
    ecx = memory<u32>(esp + 0x1C);
    edx = memory<u32>(ecx);
    ecx = ebp;
    edi = edx + esi * 8;
    enter(c, esp, game::exe::fn::models::BSP_SkinItem_GetName, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x968);  // SkinItem_GetName
    edx = memory<u32>(edi);
    ecx = memory<u32>(eax);
    if (edx != ecx) goto atB7A598;
    if (edx != 0) goto atB7A53C;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    eax = ecx;
    goto atB7A555;
atB7A53C:
    if (ecx != 0) goto atB7A545;
    eax = ecx + 1;
    goto atB7A555;
atB7A545:
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(edi + 4);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x992);  // __stricmp
    esp += 8;
atB7A555:
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto atB7A598;
    edx = memory<u32>(esp + 0x10);
    eax = memory<u32>(edx + 0x184);
    if (memory<u32>(ebx + eax) != 0) goto atB7A598;
    ecx = ebp;
    enter(c, esp, game::exe::fn::models::BSP_SkinItem_GetScalar, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x9B5);  // SkinItem_GetScalar
    push(c, ecx);
    ecx = ebp;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::models::BSP_SkinItem_GetAngles, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x9C0);  // SkinItem_GetAngles
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::models::BSP_SkinItem_GetTranslation, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x9C8);  // SkinItem_GetTranslation
    ecx = memory<u32>(esp + 0x2C);
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(esp + 0x20);
    push(c, esi);
    enter(c, esp, game::exe::fn::models::BSP_SkinModel_BindNode, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0x9D8);  // SkinModel_BindNode
atB7A598:
    edx = memory<u32>(esp + 0x1C);
    esi += 1;
    ebx += 0x60u;
    if (s32(esi) < s32(memory<u32>(edx + 4))) goto atB7A518;
    edi = memory<u32>(esp + 0x20);
    ebx = memory<u32>(esp + 0x34);
atB7A5B3:
    ecx = memory<u32>(esp + 0x28);
    edi += 1;
    memory<u32>(esp + 0x20) = edi;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetItemCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xA03);  // ResourceInstance_GetItemCount
    if (edi < eax) goto atB7A4B0;
atB7A5CB:
    ecx = memory<u32>(esp + 0x10);
    enter(c, esp, game::exe::fn::models::BSP_SkinModel_FinalizeBindings, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xA14);  // SkinModel_FinalizeBindings
    eax = memory<u32>(esp + 0x38);
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u8>(esp + 0x11C) = u8(3);
    if (!less) goto atB7A630;
    if (s32(eax) >= 1) goto atB7A630;
    push(c, 8);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xA30);  // operator_new
    esp += 4;
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    esi = eax;
    if (less || zero) goto atB7A619;
    ecx = memory<u32>(esp + 0x30);
    ecx -= esi;
    edx = ebx;
atB7A601:
    if (eax == 0) goto atB7A611;
    edi = memory<u32>(ecx + eax);
    memory<u32>(eax) = edi;
    edi = memory<u32>(ecx + eax + 4);
    memory<u32>(eax + 4) = edi;
atB7A611:
    eax += 8;
    edx -= 1;
    if (edx != 0) goto atB7A601;
atB7A619:
    eax = memory<u32>(esp + 0x30);
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xA63);  // _free_00bf6989
    esp += 4;
    memory<u32>(esp + 0x38) = 1;
    goto atB7A634;
atB7A630:
    esi = memory<u32>(esp + 0x30);
atB7A634:
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    if (!less) goto atB7A655;
    edx = ebx;
    eax = esi + ebx * 8;
    edx = 0 - edx;
atB7A640:
    if (eax == 0) goto atB7A64B;
    ecx = 0;
    memory<u32>(eax) = ecx;
    memory<u32>(eax + 4) = ecx;
atB7A64B:
    eax += 8;
    edx -= 1;
    if (edx != 0) goto atB7A640;
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
atB7A655:
    if (less || zero) goto atB7A65E;
atB7A657:
    ebx -= 1;
    if (s32(ebx) > 0) goto atB7A657;
atB7A65E:
    push(c, esi);
    memory<u32>(esp + 0x38) = 0;
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xAAC);  // _free_00bf6989
    ebp = memory<u32>(esp + 0x70);
    esp += 4;
    goto atB7A6F1;
atB7A678:
    if (memory<u32>(edi + 0x130) == 0) goto atB7A6F1;
    ebx = memory<u32>(esp + 0x10);
    ecx = ebx;
    enter(c, esp, game::exe::fn::ship::movePeriscope, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xACC);  // Node_GetLocalMatrix
    esi = eax;
    ecx = 0x10u;
    edi = esp + 0xD0;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    esi = memory<u32>(ebx + 0x130);
    { const u32 bits = memory<u32>(esp + 0x100); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 8) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x104); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0xC4;
    memory<u32>(esi + 0xC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x108); x0 = {}; x0.u[0] = bits; }
    push(c, ecx);
    ecx = esp + 0xD4;
    memory<u32>(esi + 0x10) = x0.u[0];
    enter(c, esp, game::exe::fn::models::BSP_Matrix_ExtractNodeAnimatorAngles, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xB20);  // Matrix_ExtractNodeAnimatorAngles
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x1C) = float(fpu.pop());
atB7A6F1:
    memory<u32>(esp + 0x14) += 0x10u;
    { const u32 left = memory<u32>(esp + 0x2C), right = 1, result = u32(left - right); memory<u32>(esp + 0x2C) = result; zero = result == 0; }
    if (!zero) goto atB7A339;
atB7A701:
    esi = memory<u32>(esp + 0x18);
    edx = esi + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xB4F);
    if (eax != 0) goto atB7A71B;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xB5B);
atB7A71B:
    push(c, 0);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x120) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::postprocessNodeTracks::resize, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xB71);  // PostprocessNodeTracks_Resize
    eax = memory<u32>(esp + 0x3C);
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xB7B);  // _free_00bf6989
    ebx = memory<u32>(esp + 0x2C);
    esp += 4;
    ebp = 0;
atB7A744:
    ecx = ebx;
    esi = 0;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetNodeCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xB8D);  // ResourceInstance_GetNodeCount
    if (s32(eax) <= 0) goto atB7A78E;
atB7A751:
    ecx = memory<u32>(ebx + 0x14);
    if (ecx == ebp) goto atB7A764;
    eax = memory<u32>(ebx + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto atB7A769;
atB7A764:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xBA9);  // LIBCRT_unmatched_00bf6713
atB7A769:
    ecx = memory<u32>(ebx + 0x14);
    edx = memory<u32>(ecx + esi * 4);
    ecx = memory<u32>(edx + 0x130);
    if (ecx == ebp) goto atB7A780;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x20);
    enter(c, esp, edx, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xBC0);
atB7A780:
    ecx = ebx;
    esi += 1;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetNodeCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xBCA);  // ResourceInstance_GetNodeCount
    if (s32(esi) < s32(eax)) goto atB7A751;
atB7A78E:
    push(c, ebx);
    ecx = esp + 0xA0;
    enter(c, esp, game::exe::fn::camera::BSP_ResourceInstance_GetCameraBindingRange, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xBDB);  // ResourceInstance_GetCameraBindingRange
    { const u32 left = memory<u32>(esp + 0xA8), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x18) = ebp;
    if (carry || zero) goto atB7A952;
    esp = esp;
atB7A7B0:
    ebp = memory<u32>(esp + 0xA0);
    ebx = 0;
    if (ebp != ebx) goto atB7A7C2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xC02);  // LIBCRT_unmatched_00bf6713
atB7A7C2:
    esi = memory<u32>(esp + 0xA4);
    if (esi != memory<u32>(ebp + 4)) goto atB7A7D3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xC13);  // LIBCRT_unmatched_00bf6713
atB7A7D3:
    ecx = memory<u32>(esi + 0x14);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x18);
    if (zero) goto atB7A7EA;
    eax = memory<u32>(esi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto atB7A7EF;
atB7A7EA:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xC2F);  // LIBCRT_unmatched_00bf6713
atB7A7EF:
    { const u32 left = esi, right = memory<u32>(ebp + 4), result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 0x14);
    ecx = memory<u32>(eax + edi * 8);
    memory<u32>(esp + 0x1C) = ecx;
    if (!zero) goto atB7A803;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xC43);  // LIBCRT_unmatched_00bf6713
atB7A803:
    ecx = memory<u32>(esi + 0x14);
    if (ecx == ebx) goto atB7A816;
    eax = memory<u32>(esi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (edi < eax) goto atB7A81B;
atB7A816:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xC5B);  // LIBCRT_unmatched_00bf6713
atB7A81B:
    edx = memory<u32>(esi + 0x14);
    ebp = memory<u32>(edx + edi * 8 + 4);
    push(c, 1);
    push(c, ebx);
    ecx = esp + 0x64;
    memory<u32>(esp + 0x64) = ebx;
    memory<u32>(esp + 0x68) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xC76);  // NativeString_Resize
    esi = memory<u32>(esp + 0x60);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x5C);
    if (zero) goto atB7A854;
    eax = edi + 1;
    push(c, eax);
    push(c, game::exe::var::strings::empty);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xC91);  // _memcpy
    esp += 0xCu;
atB7A854:
    if (memory<u32>(ebp + 0x10) != ebx) goto atB7A861;
    eax = edi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto atB7A879;
atB7A861:
    if (edi != ebx) goto atB7A86C;
    eax = 1;
    goto atB7A879;
atB7A86C:
    ecx = memory<u32>(ebp + 0x14);
    push(c, esi);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xCB6);  // __stricmp
    esp += 8;
atB7A879:
    setLow(ebx, (eax != 0) ? 1 : 0);
    if (esi == 0) goto atB7A895;
    push(c, 1);
    edi += 1;
    push(c, edi);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xCCE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xCD5);  // SizedStoragePool_ReturnBlock
atB7A895:
    if (u8(ebx) == 0) goto atB7A91A;
    edi = memory<u32>(esp + 0x28);
    ecx = edi;
    esi = 0;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetNodeCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xCEA);  // ResourceInstance_GetNodeCount
    if (s32(eax) <= 0) goto atB7A91A;
atB7A8B2:
    ecx = memory<u32>(edi + 0x14);
    if (ecx == 0) goto atB7A8C5;
    eax = memory<u32>(edi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto atB7A8CA;
atB7A8C5:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xD0A);  // LIBCRT_unmatched_00bf6713
atB7A8CA:
    edx = memory<u32>(edi + 0x14);
    ecx = memory<u32>(edx + esi * 4);
    enter(c, esp, game::exe::fn::node::nameOf, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xD15);  // Node_GetNameHeader
    ecx = memory<u32>(eax);
    edx = memory<u32>(ebp + 0x10);
    if (edx != ecx) goto atB7A90C;
    if (edx != 0) goto atB7A8EA;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    eax = ecx;
    goto atB7A903;
atB7A8EA:
    if (ecx != 0) goto atB7A8F3;
    eax = ecx + 1;
    goto atB7A903;
atB7A8F3:
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(ebp + 0x14);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xD40);  // __stricmp
    esp += 8;
atB7A903:
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) != 0) goto atB7A968;
atB7A90C:
    ecx = edi;
    esi += 1;
    enter(c, esp, game::exe::fn::files::BSP_ResourceInstance_GetNodeCount, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xD56);  // ResourceInstance_GetNodeCount
    if (s32(esi) < s32(eax)) goto atB7A8B2;
atB7A91A:
    ebx = memory<u32>(esp + 0x1C);
atB7A91E:
    fpu.push(memory<float>(ebp + 8));
    push(c, ecx);
    ecx = ebx;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::camera::setValue1C4, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xD6C);  // Camera_SetFieldOfView
    fpu.push(memory<float>(ebp + 0xC));
    push(c, ecx);
    ecx = ebx;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::camera::BSP_Camera_SetAspectRatio, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xD7A);  // Camera_SetAspectRatio
    eax = memory<u32>(esp + 0x18);
    eax += 1;
    { const u32 left = eax, right = memory<u32>(esp + 0xA8), result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x18) = eax;
    if (carry) goto atB7A7B0;
atB7A952:
    ecx = memory<u32>(esp + 0x114);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
atB7A968:
    ecx = memory<u32>(edi + 0x14);
    if (ecx == 0) goto atB7A97B;
    eax = memory<u32>(edi + 0x18);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto atB7A980;
atB7A97B:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xDC0);  // LIBCRT_unmatched_00bf6713
atB7A980:
    edx = memory<u32>(edi + 0x14);
    ebx = memory<u32>(esp + 0x1C);
    edi = memory<u32>(ebx + 0x438);
    { const u32 result = u32(edi); zero = result == 0; }
    esi = memory<u32>(edx + esi * 4);
    if (zero) goto atB7A9B4;
    eax = edi + 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xDDE);
    if (eax != 0) goto atB7A9AA;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xDEA);
atB7A9AA:
    memory<u32>(ebx + 0x438) = 0;
atB7A9B4:
    eax = esi;
    ecx = esi;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    { const u32 result = u32(ecx & 14775932u /* 0xE1767C */); zero = result == 0; }
    memory<u32>(ebx + 0x438) = esi;
    if (zero) goto atB7A91E;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge + 0xE18);
    goto atB7A91E;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge), "auto_camera_and_input", "ResourceInstance_BindAnimatorsSkinAndCameraTargets", enter_B79BC0},
};
const bool installed = install(rows);
}  // namespace
}
