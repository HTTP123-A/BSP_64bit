// xshared80fae0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared80fae0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared80fae0e {
namespace {
// 80FAE0
Object_1* construct_unit_record_inner_element(Object_1* self) {
    self->field_4 = 0.0f;
    self->field_8 = 1e+03f;
    self->field_0 = 0.0f;
    self->field_C = 0;
    self->field_18 = 0;
    return self;
}

// 8138A0
// to be polished: plain form, because: argument nobody takes at 8138D2
void enter_8138A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word8 = memory<u32>(entry - 8), &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18);
    u32 &word20 = memory<u32>(entry - 0x20), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    { const u32 bits = memory<u32>(ecx + 0xBCC); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_CE3800); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word30 = ebx;
    word34 = esi;
    ebx = 1;
    word38 = edi;
    part<u8>(word2C, 0) = u8(u8(ebx));
    if (!carry && !zero) goto at8138C5;
    part<u8>(word2C, 0) = u8(0);
at8138C5:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    eax = 6;
    word3C = eax;
    edx = eax - 1;
    word28 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D0946C); x0 = {}; x0.u[0] = bits; }
    esi = eax - 2;
    edi = eax - 3;
    eax = word28;
    word40 = eax;
    word44 = edx;
    word20 = x0.u[0];
    edx = word20;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CED560); x0 = {}; x0.u[0] = bits; }
    word48 = edx;
    word4C = esi;
    word18 = x0.u[0];
    eax = word18;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4BC4); x0 = {}; x0.u[0] = bits; }
    word50 = eax;
    word54 = edi;
    word10 = x0.u[0];
    edx = word10;
    x0 = {};
    word58 = edx;
    edx = word2C;
    word5C = ebx;
    word8 = x0.u[0];
    eax = word8;
    word60 = eax;
    eax = arg1;
    word64 = edx;
    word68 = eax;
    word6C = ecx;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_Replication_BuildSyncDelta, game::exe::fn::shared::fn_8138A0 + 0xA2);  // Replication_BuildSyncDelta
    edi = word38;
    esi = word34;
    ebx = word30;
    c.esp = entry + 8; return;
}

// 814960
s32 LIBINST_find_float_equal(LIBINST* self, float* to) {
    auto* child_0 = self->field_0.get();
    const u32 value = addressOf(advance(child_0, self->field_4 * 4));
    if (addressOf(child_0) < value) {
        const float to2 = *to;
        auto* object = child_0;
        do {
            if (object->field_0 == to2) return s32(addressOf(object) - addressOf(child_0)) >> 2;
            object = advance(object, 4);
        } while (addressOf(object) < value);
    }
    return -1;
}

// 8153E0
// to polish: 3 places without a name
void FloatArray_Reserve(FloatArray* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->sceneReferenceKind >= capacity) return;
    auto* new_ = exe::operator_new(capacity * 4);
    auto* object = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) at<float>(object, i * 4) = at<float>(self->field_0, i * 4);
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->sceneReferenceKind = capacity;
}

// 818030
// to polish: 4 places without a name
void FloatArray_Resize(FloatArray* self, s32 count) {
    if (count > self->sceneReferenceKind) exe::FloatArray_Reserve(self, count);
    s32 i = self->field_4;
    if (count - i >= 4) {
        const s32 value = count - 3;
        do {
            const s32 value2 = i * 4;
            auto* p = as<float>(advance(self->field_0.get(), value2));
            if (p) *p = 0.0f;
            auto* p2 = as<float>(&self->field_0->items_4[value2]);
            if (p2) *p2 = 0.0f;
            const s32 value3 = value2 + 12;
            auto* p3 = as<float>(advance(self->field_0.get(), value3 + -4));
            if (p3) *p3 = 0.0f;
            auto* p4 = as<float>(advance(self->field_0.get(), value3));
            if (p4) *p4 = 0.0f;
            i += 4;
        } while (i < value);
    }
    for (; i < count; ++i) {
        auto* p5 = as<float>(advance(self->field_0.get(), i * 4));
        if (p5) *p5 = 0.0f;
    }
    while (count < self->field_4) --self->field_4;
    self->field_4 = count;
}

// 81ACF0
UnitPoseHistoryRing* function_81ACF0(UnitPoseHistoryRing* self, u32 arg1) {
    self->vptr = kTable_UnitPoseHistoryRing;
    exe::CriticalSection_DestroyOwned(&self->criticalSection);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 81B0A0
void PointsArray_Destroy(PointsArray* self) {
    if (self->field_8 < 0) exe::PointsArray_ReserveCapacity(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// 81B1F0
void TMPL_RefPtrArray_Destroy(Object_9* self) {
    if (self->field_0) {
        for (u32 i = 0u; i < self->field_4; ++i) {
            auto* child_0 = self->field_0.get();
            auto* child_02 = child_0[i].get();
            auto* p = as<s32>(child_0 + i);
            if (child_02) {
                letGo(child_02);
                *p = 0;
            }
        }
        exe::free(self->field_0);
    }
}

// 82CAD0
void function_82CAD0(Object_11* self) {
    s32 i = self->field_4;
    if (i != 0) {
        const s32 value_8 = self->field_8;
        for (; i != value_8; i += 16) exe::NativeStringPair_Destruct(i);
        exe::free_BF65AC(self->field_4);
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 82E100
ShipClass* function_82E100(ShipClass* self, u32 arg1) {
    exe::function_82CAD0(&self->maxSpeed);
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 8355F0
s32 director_if_enabled(WeaponDirectorBase* self) {
    if (self->field_23D != 0) return callVirtual<s32>(self, 6 /* DetectedTarget */);
    return 0;
}

// 842A80
s32 function_842A80(Object_14* self) {
    return self->field_7A0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::construct_unit_record_inner_element), "auto_mixed", "construct_unit_record_inner_element", GAME_MEMBER(construct_unit_record_inner_element)},
    {s32(game::exe::fn::shared::fn_8138A0), "auto_mixed", "sub_8138A0", enter_8138A0},
    {EXE_ROW(fn::mixed::LIBINST_find_float_equal), "auto_mixed", "LIBINST_find_float_equal", GAME_MEMBER(LIBINST_find_float_equal)},
    {EXE_ROW(fn::other::BSP_FloatArray_Reserve), "auto_mixed", "FloatArray_Reserve", GAME_MEMBER(FloatArray_Reserve)},
    {EXE_ROW(fn::floatArray::resize), "auto_mixed", "FloatArray_Resize", GAME_MEMBER(FloatArray_Resize)},
    {EXE_ROW(fn::mixed::function_81ACF0), "auto_mixed", "function_81ACF0", GAME_MEMBER(function_81ACF0)},
    {EXE_ROW(fn::mixed::PointsArray_Destroy), "auto_mixed", "PointsArray_Destroy", GAME_MEMBER(PointsArray_Destroy)},
    {EXE_ROW(fn::mixed::TMPL_RefPtrArray_Destroy), "auto_mixed", "TMPL_RefPtrArray_Destroy", GAME_MEMBER(TMPL_RefPtrArray_Destroy)},
    {EXE_ROW(fn::shared::fn_82CAD0), "auto_mixed", "function_82CAD0", GAME_MEMBER(function_82CAD0)},
    {EXE_ROW(fn::mixed::function_82E100), "auto_mixed", "function_82E100", GAME_MEMBER(function_82E100)},
    {EXE_ROW(fn::mixed::director_if_enabled), "auto_mixed", "director_if_enabled", GAME_MEMBER(director_if_enabled)},
    {EXE_ROW(fn::mixed::function_842A80), "auto_mixed", "function_842A80", GAME_MEMBER(function_842A80)},
};
extern "C" const x32::Fn k3a_008153E0 = GAME_MEMBER(FloatArray_Reserve); extern "C" void k3_008153E0(x32::Cpu& c) { k3a_008153E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00818030 = GAME_MEMBER(FloatArray_Resize); extern "C" void k3_00818030(x32::Cpu& c) { k3a_00818030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082CAD0 = GAME_MEMBER(function_82CAD0); extern "C" void k3_0082CAD0(x32::Cpu& c) { k3a_0082CAD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
