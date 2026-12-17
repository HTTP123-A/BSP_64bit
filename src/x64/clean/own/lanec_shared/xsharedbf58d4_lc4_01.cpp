// xsharedbf58d4_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbf58d4_lc4_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsharedbf58d4_lc4 {
namespace {
// BF58D4
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BF58D4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool less = false;
    push(c, edi);
    push(c, game::exe::var::data::data_E1536C);
    edi = ecx;
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::shared::fn_BF58D4 + 0xE);
    if (eax != 0) goto atBF58FF;
    push(c, esi);
    esi = game::exe::var::data::data_109DC48;
atBF58EC:
    push(c, esi);
    enter(c, esp, game::exe::fn::other::fn_BF62BE, game::exe::fn::shared::fn_BF58D4 + 0x1E);
    esi += 0x18u;
    { const u32 left = esi, right = game::exe::var::data::data_109DCA8, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = pop(c);
    if (less) goto atBF58EC;
    esi = pop(c);
atBF58FF:
    eax = edi;
    edi = pop(c);
    c.esp = esp + 4; return;
}

// BF8F6E
Object_1* function_BF8F6E(u32 value, Object_1* object) {
    if (g_109DE1C != 0) {
        exe::function_BF8F12(object, -1, 0);
        return object;
    }
    if (!object) {
        *exe::unmatched() = 22;
        exe::function_BF66EF(0, 0, 0, 0, 0);
        return nullptr;
    }
    for (auto* object2 = object; object2->field_0 != 0; object2 = advance(object2, 1)) {
        value = (value & 0xFFFFFF00u) | object2->field_0;
        if (s8(value) >= 65 && s8(value) <= 90) {
            value = (value & 0xFFFFFF00u) | u8(u8(value) + 32);
            object2->field_0 = u8(value);
        }
    }
    return object;
}

// BFB636
// to be polished: plain form, because: stack at ret
void enter_BFB636(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi;
    u32& esp = c.esp;
    push(c, 0xCu);
    push(c, game::exe::var::rdata::rdata_E02E70);
    enter(c, esp, game::exe::fn::other::fn_C07C00, game::exe::fn::mission::placeInFile + 0xC);
    eax = 0;
    esi = 0;
    setLow(eax, (memory<u32>(ebp + 8) != esi) ? 1 : 0);
    if (eax != esi) goto atBFB66D;
    enter(c, esp, game::exe::fn::other::LIBCRT_unmatched_00bffb8b, game::exe::fn::mission::placeInFile + 0x1F);  // LIBCRT_unmatched_00bffb8b
    memory<u32>(eax) = 0x16u;
    push(c, esi);
    push(c, esi);
    push(c, esi);
    push(c, esi);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::fn_BF66EF, game::exe::fn::mission::placeInFile + 0x2F);
    esp += 0x14u;
    eax |= 0xFFFFFFFFu;
    goto atBFB694;
atBFB66D:
    push(c, memory<u32>(ebp + 8));
    enter(c, esp, game::exe::fn::other::fn_BFE4CF, game::exe::fn::mission::placeInFile + 0x3F);
    ecx = pop(c);
    memory<u32>(ebp - 4) = esi;
    push(c, memory<u32>(ebp + 8));
    enter(c, esp, game::exe::fn::other::fn_BFB49E, game::exe::fn::mission::placeInFile + 0x4B);
    ecx = pop(c);
    memory<u32>(ebp - 0x1C) = eax;
    memory<u32>(ebp - 4) = u32(-2);
    enter(c, esp, game::exe::fn::save::fn_BFB69A, game::exe::fn::mission::placeInFile + 0x5B);
    eax = memory<u32>(ebp - 0x1C);
atBFB694:
    enter(c, esp, game::exe::fn::other::SEH_epilog4, game::exe::fn::mission::placeInFile + 0x63);  // __SEH_epilog4
    c.esp = esp + 4; return;
}

// BFB69A
void function_BFB69A(Object_2* object) {
    exe::function_BFE539(object->field_8);
}

// BFBA92
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BFBA92(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = arg1;
    eax = 0;
    goto atBFBAAA;
atBFBA9B:
    if (eax != 0) goto atBFBAB0;
    ecx = memory<u32>(esi);
    if (ecx == 0) goto atBFBAA7;
    enter(c, entry - 4, ecx, game::exe::fn::shared::fn_BFBA92 + 0x15);
atBFBAA7:
    esi += 4;
atBFBAAA:
    if (esi < arg2) goto atBFBA9B;
atBFBAB0:
    esi = word4;
    c.esp = entry + 4; return;
}

// ---- functions whose arguments come in registers
void enter_BF8F6E(Cpu& c) { enterPrivate(c, 0, [&] { return function_BF8F6E(incoming<u32>(c.ecx), incomingArgument<Object_1*>(c, 0)); }); }
void enter_BFB69A(Cpu& c) { enterPrivate(c, 0, [&] { return function_BFB69A(incoming<Object_2*>(c.ebp)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_BF58D4), "lanec_shared", "sub_BF58D4", enter_BF58D4},
    {s32(game::exe::fn::scene::fn_BF8F6E), "lanec_shared", "function_BF8F6E", enter_BF8F6E},
    {s32(game::exe::fn::mission::placeInFile), "lanec_shared", "sub_BFB636", enter_BFB636},
    {s32(game::exe::fn::save::fn_BFB69A), "lanec_shared", "function_BFB69A", enter_BFB69A},
    {s32(game::exe::fn::shared::fn_BFBA92), "lanec_shared", "sub_BFBA92", enter_BFBA92},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BF8F6E = &::game::xsharedbf58d4_lc4::enter_BF8F6E; extern "C" void k3_00BF8F6E(x32::Cpu& c) { k3a_00BF8F6E(c); }   // K3 direct target (batch 6: adapter of this module)
