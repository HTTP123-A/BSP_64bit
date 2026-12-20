// xscenebb6180_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebb6180_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscenebb6180 {
namespace {
// BB6180
Object_1* STL_DwordVector_CopyConstruct(Object_1* self, Object_2* actualSource) {
    const s32 value_4 = actualSource->field_4;
    auto* bad_alloc_std = value_4 != 0 ? pointer<Bad_alloc_std>(actualSource->field_8 - value_4 >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_A40AD0();
    const s32 result = exe::function_A3E910(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = actualSource->field_8;
    if (u32(actualSource->field_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_42 = actualSource->field_4;
    if (u32(value_42) > u32(actualSource->field_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_43 = self->field_4;
    const s32 value = value_8 - value_42 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + value_43;
    if (value != 0) exe::memmove_s(value_43, value2, value_42, value2);
    self->field_8 = value3;
    return self;
}

// BB6220
// to polish: 2 places without a name
void STL_MpakFileRange_Destroy(s32* self, s32* to, u32, u32) {
    auto* object = as<Object_4>(self + 6);
    for (; self != to; self += 9) {
        const s32 value_0 = object->field_0;
        if (value_0 != 0) exe::free(value_0);
        object->field_0 = 0;
        object->field_4 = 0;
        object->field_8 = 0;
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(object, -20));
        if (sizedStoragePool) {
            const s32 value = *self + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value, 1);
        }
        object = advance(object, 36);
    }
}

// BB6800
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BB6800(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    esi = arg2;
    if (ebx == esi) goto atBB6869;
    wordC = edi;
    edi = arg3;
atBB6813:
    esi -= 0x24u;
    edi -= 0x24u;
    if (edi == esi) goto atBB6841;
    eax = memory<u32>(esi);
    word10 = 1;
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_BB6800 + 0x29);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atBB6841;
    ecx = memory<u32>(edi);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_BB6800 + 0x3E);  // _memcpy
atBB6841:
    ecx = memory<u32>(esi + 8);
    memory<u32>(edi + 8) = ecx;
    edx = memory<u32>(esi + 0xC);
    ecx = esi + 0x14;
    memory<u32>(edi + 0xC) = edx;
    setLow(eax, memory<u8>(esi + 0x10));
    word10 = ecx;
    ecx = edi + 0x14;
    memory<u8>(edi + 0x10) = u8(u8(eax));
    enter(c, entry - 0x10, game::exe::fn::scene::fn_BB6310, game::exe::fn::shared::fn_BB6800 + 0x5F);
    if (esi != ebx) goto atBB6813;
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
atBB6869:
    eax = arg3;
    esi = word8;
    ebx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_DwordVector_CopyConstruct_00bb6180), "lanec_scene", "STL_DwordVector_CopyConstruct", GAME_MEMBER(STL_DwordVector_CopyConstruct)},
    {EXE_ROW(fn::files::STL_MpakFileRange_Destroy_00bb6220), "lanec_scene", "STL_MpakFileRange_Destroy", GAME_REGISTERS(STL_MpakFileRange_Destroy)},
    {s32(game::exe::fn::shared::fn_BB6800), "lanec_scene", "sub_BB6800", enter_BB6800},
};
extern "C" const x32::Fn k3a_00BB6180 = GAME_MEMBER(STL_DwordVector_CopyConstruct); extern "C" void k3_00BB6180(x32::Cpu& c) { k3a_00BB6180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BB6220 = GAME_REGISTERS(STL_MpakFileRange_Destroy); extern "C" void k3_00BB6220(x32::Cpu& c) { k3a_00BB6220(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BB6800 = &::game::xscenebb6180::enter_BB6800; extern "C" void k3_00BB6800(x32::Cpu& c) { k3a_00BB6800(c); }   // K3 direct target (batch 6: adapter of this module)
