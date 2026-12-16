// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h959940_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h959940 {
namespace {
// 959940
void empty(GunCategoryList& list) {
    while (GunNode* node = list.first.get()) {
        (node->previous ? node->previous->next : list.first) = node->next;
        (node->next ? node->next->previous : list.last) = node->previous;
        --list.count;
        exe::free(node);
    }
}
void drop(Ref<CountedObject>& place) {
    if (!place) return;
    letGo(place.get());
    place.address = 0;
}

void UnitGameObject_Destruct(UnitGameObject* self) {
    self->field_0 = kTable_UnitGameObject;
    self->field_10 = kTable_UnitGameObject_;
    self->field_24 = kTable_UnitGameObject__;
    self->field_170 = kTable_UnitGameObject___;
    self->field_1E4 = kTable_UnitGameObject____;
    self->field_310 = kTable_UnitGameObject_____;
    self->field_38C = kTable_UnitGameObject______;
    drop(self->field_538);
    if (self->field_4A4 && g_E188DC.get() == self->field_4A4.get()) exe::ControlledListener_Publish(0);
    drop(self->field_4A4);
    if (self->field_6F4) {
        callVirtual(self->field_6F4.get(), 1, {1});
        self->field_6F4.address = 0;
    }
    if (self->field_724) {
        callVirtual(self->field_724.get(), 0, {1});
        self->field_724.address = 0;
    }
    empty(self->guns);
    for (GunCategoryList& list : self->gunsOfCategory) empty(list);
    self->field_714.destroy();
    self->field_6CC.destroy();
    drop(self->field_670);
    if (self->field_664 != 0) exe::free(self->field_664);
    self->field_664 = 0;
    self->field_668 = 0;
    self->field_66C = 0;
    exe::function_BF7C6E(self->observers, 24, 10, kFunction_thunk_BSP_ObserverLink_DestroyBase);       // destructor for every element
    exe::GunCategoryList_Clear(&self->guns);
    exe::function_BF7C6E(self->gunsOfCategory, 12, 12, kFunction_thunk_BSP_GunCategoryList_Clear);
    exe::UnitTickableEntity_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unitGameObject::destruct), "auto_ships", "UnitGameObject_Destruct", GAME_MEMBER(UnitGameObject_Destruct)},
};
extern "C" const x32::Fn k3a_00959940 = GAME_MEMBER(UnitGameObject_Destruct); extern "C" void k3_00959940(x32::Cpu& c) { k3a_00959940(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
