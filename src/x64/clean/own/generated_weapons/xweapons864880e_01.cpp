// xweapons864880e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons864880e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons864880e {
namespace {
// 87C640
DamageableClass* DamageableClass_ConstructBase(DamageableClass* self) {
    self->vptr = kTable_LogicalTextureBase;
    self->refCount = 1;
    self->vptr = kTable_DamageableClass;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->pointsCapacitySign = 0;
    self->pointsBuf = 0;
    self->str38Len = 0;
    self->str3cData = 0;
    self->ref50 = 0;
    self->buf54 = 0;
    self->str5cData = 0;
    self->frameTree = 0;
    self->field_40 = -1;
    self->field_44 = 0;
    self->field_50 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    auto* object = &self->field_60;
    auto* buynode = exe::std_Tree_Buynode();
    object->field_4.address = addressOf(buynode);
    buynode->field_55 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 8F0340
void ReferencePayload_CopyRawStorage(ReferencePayload* self, Object_5* object) {
    auto* child_4 = object->field_4.get();
    const s32 value_0 = object->field_0;
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        exe::free(value_4);
        self->field_4 = 0;
    }
    const s32 duplicate = exe::NativeString_Duplicate(child_4);
    self->field_0 = value_0;
    self->field_4 = duplicate;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::deviceClass::construct), "auto_weapons", "DamageableClass_ConstructBase", GAME_MEMBER(DamageableClass_ConstructBase)},
    {EXE_ROW(fn::weapons::BSP_ReferencePayload_CopyRawStorage), "auto_weapons", "ReferencePayload_CopyRawStorage", GAME_MEMBER(ReferencePayload_CopyRawStorage)},
};
extern "C" const x32::Fn k3a_0087C640 = GAME_MEMBER(DamageableClass_ConstructBase); extern "C" void k3_0087C640(x32::Cpu& c) { k3a_0087C640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F0340 = GAME_MEMBER(ReferencePayload_CopyRawStorage); extern "C" void k3_008F0340(x32::Cpu& c) { k3a_008F0340(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
