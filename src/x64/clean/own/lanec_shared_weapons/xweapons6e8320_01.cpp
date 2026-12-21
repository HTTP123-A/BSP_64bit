// xweapons6e8320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e8320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout6e8320 {
namespace {
// 6E8320
BulletClass* BulletClass_Construct(BulletClass* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_0 = kTable_BulletClass;
    self->field_4 = 1;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_80 = 0.0f;
    self->field_84 = 0.0f;
    self->field_88 = 1.0f;
    self->field_8C = 1.0f;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_90 = 0.0f;
    self->field_94 = 0.0f;
    self->field_98 = 1.0f;
    self->field_9C = 1.0f;
    self->field_A0 = 0;
    self->field_A4 = 0;
    self->field_A8 = 0;
    self->field_C8 = 0;
    self->field_64 = 0;
    self->field_8 = 1;
    self->field_54 = 3.4028235e+38f;
    self->field_68 = 0.0f;
    self->field_58 = 0.0f;
    self->field_60 = 0.0f;
    self->field_5C = 1.0f;
    self->field_78 = 0;
    self->field_7C = 0;
    return self;
}

// 6E86F0
void BulletClassCache_Resize(BulletClassCache* self, s32 arg1) {
    if (arg1 > self->field_8) exe::PointerVector_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = arg1;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::shotClass::makeBullet), "lanec_shared_weapons", "BulletClass_Construct", GAME_MEMBER(BulletClass_Construct)},
    {EXE_ROW(fn::shotClass::resizeCache), "lanec_shared_weapons", "BulletClassCache_Resize", GAME_MEMBER(BulletClassCache_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
