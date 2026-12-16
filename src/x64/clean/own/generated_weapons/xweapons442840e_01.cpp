// xweapons442840e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons442840e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons442840e {
namespace {
// 442840
GunRecord* GunRecord_CopyConstruct(GunRecord* self, Object_2* object) {
    const s32 global_CE221C = g_CE221C;
    self->table = kText_D;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = 0;
    const s32 value_C = object->field_C;
    if (value_C != 0) {
        self->field_C = value_C;
        call(u32(global_CE221C), 0, {value_C + 4});
    }
    self->field_10 = 0;
    const s32 value_10 = object->field_10;
    if (value_10 != 0) {
        self->field_10 = value_10;
        call(u32(global_CE221C), 0, {value_10 + 4});
    }
    self->field_14 = 0;
    const s32 value_14 = object->field_14;
    if (value_14 != 0) {
        self->field_14 = value_14;
        call(u32(global_CE221C), 0, {value_14 + 4});
    }
    self->field_18 = 0;
    const s32 value_18 = object->field_18;
    if (value_18 != 0) {
        self->field_18 = value_18;
        call(u32(global_CE221C), 0, {value_18 + 4});
    }
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = 0;
    const s32 value_34 = object->field_34;
    if (value_34 != 0) {
        self->field_34 = value_34;
        call(u32(global_CE221C), 0, {value_34 + 4});
    }
    self->field_38 = 0;
    const s32 value_38 = object->field_38;
    if (value_38 != 0) {
        self->field_38 = value_38;
        call(u32(global_CE221C), 0, {value_38 + 4});
    }
    exe::function_442310(&self->field_3C, &object->field_3C);
    return self;
}

// 442940
// to polish: 2 places without a name
void GunRecordArray_Reserve(GunRecordArray* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 72);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 72;
        auto* gunRecord = as<GunRecord>(&new_->items_0[value]);
        if (gunRecord) exe::GunRecord_CopyConstruct(gunRecord, &self->field_0->items_0[value]);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        call(u32(at<s32>(pointer<u8>(at<s32>(child_0, j * 72)), 0)), child_0 + j, {0});
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 442A30
void GunRecordArray_Resize(GunRecordArray* self, s32 count) {
    if (count > self->field_8) exe::GunRecordArray_Reserve(self, count);
    for (s32 i = self->field_4; i < count; ++i) {
        auto* gunRecord = as<GunRecord>(self->field_0.get() + i);
        if (gunRecord) exe::GunRecord_Construct(gunRecord);
    }
    while (count < self->field_4) {
        --self->field_4;
        callVirtual(self->field_0.get() + self->field_4, 0, {0});
    }
    self->field_4 = count;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_GunRecord_CopyConstruct), "auto_weapons", "GunRecord_CopyConstruct", GAME_MEMBER(GunRecord_CopyConstruct)},
    {EXE_ROW(fn::weapons::BSP_GunRecordArray_Reserve), "auto_weapons", "GunRecordArray_Reserve", GAME_MEMBER(GunRecordArray_Reserve)},
    {EXE_ROW(fn::weapons::BSP_GunRecordArray_Resize), "auto_weapons", "GunRecordArray_Resize", GAME_MEMBER(GunRecordArray_Resize)},
};
extern "C" const x32::Fn k3a_00442840 = GAME_MEMBER(GunRecord_CopyConstruct); extern "C" void k3_00442840(x32::Cpu& c) { k3a_00442840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00442940 = GAME_MEMBER(GunRecordArray_Reserve); extern "C" void k3_00442940(x32::Cpu& c) { k3a_00442940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00442A30 = GAME_MEMBER(GunRecordArray_Resize); extern "C" void k3_00442A30(x32::Cpu& c) { k3a_00442A30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
