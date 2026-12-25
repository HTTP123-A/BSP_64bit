// by hand: fix_rest, 15.12.2026; the judge: proven
#include "unit_game_object_destruct_calls.h"
#include "unit_state.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes { void forgetSelectedPlane(const void* unit); }   // planes/plane_step.cpp (memguard 24.12)
namespace game::ships_unit_game_object_destruct {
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
    self->field_0 = game::exe::var::rdata::rdata_D1A698;
    self->field_10 = game::exe::var::rdata::rdata_D1A680;
    self->field_24 = game::exe::var::rdata::rdata_D1A678;
    self->field_170 = game::exe::var::rdata::rdata_D1A674;
    self->field_1E4 = game::exe::var::rdata::rdata_D1A66C;
    self->field_310 = game::exe::var::rdata::rdata_D1A654;
    self->field_38C = game::exe::var::rdata::rdata_D1A650;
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
    exe::function_BF7C6E(self->observers, 24, 10, game::exe::fn::other::thunk_BSP_ObserverLink_DestroyBase_004bd350);       // destructor for every element
    exe::GunCategoryList_Clear(&self->guns);
    exe::function_BF7C6E(self->gunsOfCategory, 12, 12, game::exe::fn::weapons::thunk_BSP_GunCategoryList_Clear);
    exe::UnitTickableEntity_Destruct(self);
    ::units::endState(self);
    ::game::planes::forgetSelectedPlane(self);                             // memguard 24.12: the ultra weapon selection (1255000) forgets a dead plane
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unitGameObject::destruct), "ships_unit_game_object_destruct", "UnitGameObject_Destruct", GAME_MEMBER(UnitGameObject_Destruct)},
};
extern "C" const x32::Fn k3a_00959940 = GAME_MEMBER(UnitGameObject_Destruct); extern "C" void k3_00959940(x32::Cpu& c) { k3a_00959940(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
