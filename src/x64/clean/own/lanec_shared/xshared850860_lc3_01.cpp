// xshared850860_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared850860_lc3_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared850860_lc3 {
namespace {
// 850860
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_850860(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    wordC = ebx;
    word10 = ebp;
    word14 = esi;
    word18 = edi;
    edi = arg2;
    { const u32 result = u32(edi); zero = result == 0; }
    esi = ecx;
    eax = memory<u32>(esi + 4);
    ebp = memory<u32>(eax);
    if (zero) goto at85087A;
    if (edi == esi) goto at85087F;
at85087A:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_850860 + 0x1F);  // LIBCRT_unmatched_00bf6713
at85087F:
    ebx = arg3;
    if (ebx != ebp) goto at8508E0;
    eax = arg4;
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = memory<u32>(esi + 4);
    if (zero) goto at850896;
    if (eax == esi) goto at85089B;
at850896:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_850860 + 0x3B);  // LIBCRT_unmatched_00bf6713
at85089B:
    if (arg5 != ebp) goto at8508E0;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 4);
    word1C = edx;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_8501D0, game::exe::fn::shared::fn_850860 + 0x4F);
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esi + 4);
    memory<u32>(esi + 8) = 0;
    memory<u32>(eax) = eax;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 8) = eax;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax);
    eax = arg1;
    edi = word18;
    memory<u32>(eax) = esi;
    esi = word14;
    ebp = word10;
    memory<u32>(eax + 4) = ecx;
    ebx = wordC;
    c.esp = entry + 0x18; return;
at8508E0:
    if (edi == 0) goto at8508EA;
    if (edi == arg4) goto at8508EF;
at8508EA:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_850860 + 0x8F);  // LIBCRT_unmatched_00bf6713
at8508EF:
    if (ebx == arg5) goto at850916;
    ecx = entry + 8;
    enter(c, entry - 0x18, game::exe::fn::other::fn_84EE80, game::exe::fn::shared::fn_850860 + 0x9E);
    word1C = ebx;
    word20 = edi;
    edx = entry - 8;
    word24 = edx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::fn_84FE20, game::exe::fn::shared::fn_850860 + 0xAC);
    ebx = arg3;
    edi = arg2;
    goto at8508E0;
at850916:
    eax = arg1;
    memory<u32>(eax) = edi;
    edi = word18;
    esi = word14;
    ebp = word10;
    memory<u32>(eax + 4) = ebx;
    ebx = wordC;
    c.esp = entry + 0x18; return;
}

// 8D4DF0
Object_1* NativeIntVector_Assign(Object_1* self, Object_2* object) {
    exe::NativeDwordVector_Resize(self, 0);
    exe::NativeDwordVector_Reserve(self, object->field_4);
    for (s32 i = 0; i < object->field_4; ++i) {
        const s32 value_8 = self->field_8;
        s32* p = pointer<s32>(object->field_0 + i * 4);
        if (self->field_4 == value_8) {
            s32 value = value_8 * 2;
            if (value <= 1) value = 1;
            exe::NativeDwordVector_Reserve(self, value);
        }
        s32* p2 = pointer<s32>(self->field_0 + self->field_4 * 4);
        if (p2) *p2 = *p;
        ++self->field_4;
    }
    return self;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_850860), "lanec_shared", "sub_850860", enter_850860},
    {EXE_ROW(fn::other::BSP_NativeIntVector_Assign), "lanec_shared", "NativeIntVector_Assign", GAME_MEMBER(NativeIntVector_Assign)},
};
const bool installed = install(rows);
}  // namespace
}
