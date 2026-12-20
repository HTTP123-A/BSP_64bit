// xoceanbb0c90_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanbb0c90_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xoceanbb0c90 {
namespace {
// BB0C90
void CoastMesh_Destruct(CoastMesh* self) {
    self->field_0 = kTable_CoastMesh;
    const s32 value_44 = self->field_44;
    if (value_44 != 0) exe::free(value_44);
    const s32 value_3C = self->field_3C;
    if (value_3C != 0) exe::free(value_3C);
    self->field_78.destroy();
    self->field_70.destroy();
    self->field_68.destroy();
    auto* child_20 = self->field_20.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_20) {
        if (call<s32>(u32(global_CE2220), 0, {&child_20->field_4}) == 0) callVirtual(child_20, 0);
        self->field_20.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {&child_1C->field_4}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    auto* child_18 = self->field_18.get();
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {&child_18->field_4}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_14 = self->field_14.get();
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {&child_14->field_4}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {&child_10->field_4}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_C = self->field_C.get();
    if (child_C) {
        if (call<s32>(u32(global_CE2220), 0, {&child_C->field_4}) == 0) callVirtual(child_C, 0);
        self->field_C.address = 0;
    }
    exe::WeakOwner_Destroy(self);
}

// BB0E30
CoastMesh* CoastMesh_Construct(CoastMesh* self, Ref<Object_8>* to, Ref<Object_7>* to2, Ref<Object_6>* to3) {
    exe::WeakOwner_Construct(self);
    const s32 global_CE221C = g_CE221C;
    self->field_0 = kTable_CoastMesh;
    auto* to4 = (*to).get();
    self->field_C.address = addressOf(to4);
    if (to4) call(u32(global_CE221C), 0, {&to4->field_4});
    auto* to22 = (*to2).get();
    self->field_10.address = addressOf(to22);
    if (to22) call(u32(global_CE221C), 0, {&to22->field_4});
    auto* to32 = (*to3).get();
    self->field_14.address = addressOf(to32);
    if (to32) call(u32(global_CE221C), 0, {&to32->field_4});
    self->field_18.address = 0;
    self->field_1C.address = 0;
    self->field_20.address = 0;
    self->field_68.length = 0;
    self->field_68.characters.address = 0;
    auto* string = &self->field_70;
    string->length = 0;
    string->characters.address = 0;
    self->field_78.length = 0;
    self->field_78.characters.address = 0;
    auto* child_20 = self->field_20.get();
    if (child_20) {
        letGo(child_20);
        self->field_20.address = 0;
    }
    self->field_20.address = 0;
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        letGo(child_1C);
        self->field_1C.address = 0;
    }
    self->field_1C.address = 0;
    auto* child_18 = self->field_18.get();
    if (child_18) {
        letGo(child_18);
        self->field_18.address = 0;
    }
    self->field_18.address = 0;
    self->field_48 = 5.0f;
    self->field_58 = 8.0f;
    self->field_5C = 8.0f;
    self->field_64 = 0.03f;
    self->field_60 = 1.0f;
    self->field_80 = 0x3f000000;
    self->field_84 = 0x3f000000;
    self->field_88 = 0x3f000000;
    self->field_90 = 0x3f000000;
    self->field_8C = floatBits(0.75f);
    self->field_94 = 0x3f000000;
    self->field_98 = 0x3f000000;
    self->field_44 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_4C = 4;
    self->field_50 = 50;
    self->field_54 = 0;
    self->field_9C = floatBits(0.75f);
    exe::NativeString_Resize(string, 12, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_foamwave_dds), u32(string->length));
    auto* string2 = &self->field_78;
    exe::NativeString_Resize(string2, 13, 0);
    auto* characters2 = string2->characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(kText_foamcoast_dds), u32(string2->length));
    auto* string3 = &self->field_68;
    exe::NativeString_Resize(string3, 10, 0);
    auto* characters3 = string3->characters.get();
    if (characters3) std::memcpy(characters3, pointer<void>(kText_coast1_dat), u32(string3->length));
    self->field_A0 = 0.6f;
    self->field_C0 = 0.6f;
    self->field_C4 = 0.1f;
    self->field_C8 = 0.1f;
    self->field_A4 = 0.0141f;
    self->field_CC = -0.8f;
    self->field_A8 = 132.0f;
    self->field_D0 = 0.2f;
    self->field_AC = 0.01f;
    self->field_B0 = 0.0123f;
    self->field_B8 = 0.01f;
    self->field_D4 = 0.4f;
    self->field_B4 = 113.0f;
    self->field_BC = 0.3f;
    self->field_D8 = 0.0f;
    self->field_120 = 0.0f;
    return self;
}

// BB40C0
bool MpakProvider_RejectProbeDefault(u32) {
    return false;
}

// BB4140
s32 STL_MpakFileVector_At(Object_9* self, s32 index) {
    const u32 first = self->field_4;
    if (!first || u32(index) >= u32(s32(at<u32>(self, 8) - first) / 36))
        call(::game::exe::fn::crt::invalidParameter, 0);
    return s32(u32(self->field_4) + u32(index) * 36u);
}

// BB4D60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BB4D60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    eax = arg2;
    ecx = arg1;
    edx = arg3;
    eax -= ecx;
    { const u32 old = u32(s32(eax)); const u32 result = u32(u32(s32(eax) >> 2)); eax = result; zero = result == 0; }
    eax = eax * 4;
    word4 = esi;
    esi = eax + edx;
    if (zero) goto atBB4D8A;
    word8 = eax;
    wordC = ecx;
    word10 = eax;
    word14 = edx;
    enter(c, entry - 0x14, game::exe::fn::other::memmove_s, game::exe::fn::shared::fn_BB4D60 + 0x27);  // _memmove_s
atBB4D8A:
    eax = esi;
    esi = word4;
    c.esp = entry + 0x10; return;
}

// BB5EA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_BB5EA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = arg2;
    if (arg1 == ebp) goto atBB5F35;
    word8 = ebx;
    wordC = esi;
    word10 = edi;
    edi = arg3;
    ebx = edi + 8;
    esi = ebp + 0xC;
    goto atBB5EC4;
atBB5EC0:
    edi = arg3;
atBB5EC4:
    edi -= 0x14u;
    ebp -= 0x14u;
    esi -= 0x14u;
    ebx -= 0x14u;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    arg3 = edi;
    if (zero) goto atBB5EFE;
    eax = memory<u32>(ebp);
    word14 = 1;
    word18 = eax;
    ecx = edi;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_BB5EA0 + 0x45);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto atBB5EFE;
    ecx = memory<u32>(edi);
    edx = memory<u32>(esi - 8);
    eax = memory<u32>(ebx - 4);
    word14 = ecx;
    word18 = edx;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_BB5EA0 + 0x5B);  // _memcpy
atBB5EFE:
    word14 = 0;
    ecx = ebx;
    enter(c, entry - 0x14, game::exe::fn::stringArray::resize, game::exe::fn::shared::fn_BB5EA0 + 0x67);  // NativeStringVector_Resize
    ecx = memory<u32>(esi);
    word14 = ecx;
    ecx = ebx;
    enter(c, entry - 0x14, game::exe::fn::stringArray::reserve, game::exe::fn::shared::fn_BB5EA0 + 0x71);  // NativeStringVector_Reserve
    edi = 0;
    if (s32(memory<u32>(esi)) <= s32(edi)) goto atBB5F2C;
atBB5F17:
    edx = memory<u32>(esi - 4);
    eax = edx + edi * 8;
    word14 = eax;
    ecx = ebx;
    enter(c, entry - 0x14, game::exe::fn::stringArray::append, game::exe::fn::shared::fn_BB5EA0 + 0x85);  // NativeStringVector_Append
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi))) goto atBB5F17;
atBB5F2C:
    if (ebp != arg1) goto atBB5EC0;
    edi = word10;
    esi = wordC;
    ebx = word8;
atBB5F35:
    eax = arg3;
    ebp = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::CoastMesh_Destruct), "lanec_ocean", "CoastMesh_Destruct", GAME_MEMBER(CoastMesh_Destruct)},
    {EXE_ROW(fn::ocean::CoastMesh_Construct), "lanec_ocean", "CoastMesh_Construct", GAME_MEMBER(CoastMesh_Construct)},
    {EXE_ROW(fn::ocean::MpakProvider_RejectProbeDefault), "lanec_ocean", "MpakProvider_RejectProbeDefault", GAME_STDCALL(MpakProvider_RejectProbeDefault)},
    {EXE_ROW(fn::files::STL_MpakFileVector_At_00bb4140), "lanec_ocean", "STL_MpakFileVector_At", GAME_MEMBER(STL_MpakFileVector_At)},
    {s32(game::exe::fn::shared::fn_BB4D60), "lanec_ocean", "sub_BB4D60", enter_BB4D60},
    {s32(game::exe::fn::shared::fn_BB5EA0), "lanec_ocean", "sub_BB5EA0", enter_BB5EA0},
};
extern "C" const x32::Fn k3a_00BB4140 = GAME_MEMBER(STL_MpakFileVector_At); extern "C" void k3_00BB4140(x32::Cpu& c) { k3a_00BB4140(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BB4D60 = &::game::xoceanbb0c90::enter_BB4D60; extern "C" void k3_00BB4D60(x32::Cpu& c) { k3a_00BB4D60(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00BB5EA0 = &::game::xoceanbb0c90::enter_BB5EA0; extern "C" void k3_00BB5EA0(x32::Cpu& c) { k3a_00BB5EA0(c); }   // K3 direct target (batch 6: adapter of this module)
