// xcontainersa42980_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainersa42980_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayouta42980 {
namespace {
// A44340
void List_DestroyNodesAndSentinel(Object_4* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::free(self->field_4);
    self->field_4.address = 0;
}

// A449A0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A449A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg20 = memory<u32>(entry + 0x50), &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10);
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::fn_A449A0;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    word18 = ebp;
    word1C = esi;
    word20 = edi;
    esi = edx;
    word10 = ecx;
    eax = esi - 1;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    ebp = eax;
    ebp = u32(s32(ebp) >> 1);
    { const u32 left = arg1, right = esi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word4 = 0;
    if (!less) goto atA44A5C;
atA449E0:
    edx = arg20;
    eax = ebp + ebp * 4;
    eax = eax << 4;
    { const u32 left = memory<u32>(eax + ecx + 0x48), right = edx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    ebx = eax + ecx;
    if (less || zero) goto atA44A5C;
    eax = memory<u32>(ebx);
    edi = esi + esi * 4;
    edi = edi << 4;
    edi += ecx;
    memory<u32>(edi) = eax;
    ecx = memory<u32>(ebx + 4);
    memory<u32>(edi + 4) = ecx;
    esi = ebx + 8;
    ecx = edi + 8;
    if (ecx == esi) goto atA44A33;
    eax = memory<u32>(esi);
    word24 = 1;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_A449A0 + 0x7A);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atA44A33;
    eax = memory<u32>(edi + 8);
    edx = memory<u32>(esi + 4);
    word24 = eax;
    eax = memory<u32>(edi + 0xC);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_A449A0 + 0x90);  // _memcpy
atA44A33:
    ecx = memory<u32>(ebx + 0x10);
    memory<u32>(edi + 0x10) = ecx;
    eax = ebp - 1;
    edx = u32(s32(eax) >> 31);
    edi += 0x18u;
    esi = ebx + 0x18;
    ecx = 0xEu;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    ecx = word10;
    eax -= edx;
    esi = ebp;
    eax = u32(s32(eax) >> 1);
    { const u32 left = arg1, right = esi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ebp = eax;
    if (less) goto atA449E0;
atA44A5C:
    edx = arg2;
    eax = arg3;
    ebx = arg5;
    ebp = arg4;
    esi = esi + esi * 4;
    esi = esi << 4;
    esi += ecx;
    edi = esi + 8;
    ecx = entry + 0x10;
    { const u32 left = edi, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = edx;
    memory<u32>(esi + 4) = eax;
    if (zero) goto atA44AA2;
    word24 = 1;
    word28 = ebp;
    ecx = edi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_A449A0 + 0xEE);  // NativeString_Resize
    if (ebp == 0) goto atA44AA2;
    eax = memory<u32>(edi);
    edx = memory<u32>(edi + 4);
    word24 = eax;
    word28 = ebx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_A449A0 + 0xFF);  // _memcpy
atA44AA2:
    { const u32 result = u32(ebx); zero = result == 0; }
    eax = arg6;
    memory<u32>(esi + 0x10) = eax;
    edi = esi + 0x18;
    ecx = 0xEu;
    esi = entry + 0x20;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atA44AD6;
    word24 = 1;
    ebp += 1;
    word28 = ebp;
    word2C = ebx;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_A449A0 + 0x12F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_A449A0 + 0x136);  // SizedStoragePool_ReturnBlock
atA44AD6:
    ecx = wordC;
    edi = word20;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x58; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_A44340), "lanec_shared_containers", "List_DestroyNodesAndSentinel", GAME_MEMBER(List_DestroyNodesAndSentinel)},
    {s32(game::exe::fn::shared::fn_A449A0), "lanec_shared_containers", "StatRecordHeap_Push", enter_A449A0},
};
const bool installed = install(rows);
}  // namespace
}
