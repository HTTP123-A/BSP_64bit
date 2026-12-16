// xships953f60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships953f60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships953f60e {
namespace {
// 953F60
// to polish: block left with break
void Unit_AssignRoleOwnerDeviceSet156(Unit* self, Object_2* object) {
    if (object->field_2C == 0) {
        auto* firstChild = self->firstChild.get();
        const bool yes = self->field_1BC == object->field_28;
        s32 value_80{};
        s32 value_802{};
        while (firstChild) {
            do {
                if (callVirtual<bool>(firstChild, 23 /* IsKindOf */, {32})) {
                    value_802 = firstChild->gunClass->field_80;
                    if (value_802 == 1 || value_802 == 5 || value_802 == 6) {
                        if (yes && callVirtual<bool>(firstChild, 23 /* IsKindOf */, {32})) {
                            value_80 = firstChild->gunClass->field_80;
                            if (value_80 == 2 || value_80 == 3 || value_80 == 4 || value_80 == 6) break;
                        }
                        exe::Gun_ReleasePlayerControl(firstChild);
                    }
                }
            } while (false);
            firstChild = firstChild->next.get();
        }
    }
}

// 954170
void Unit_AssignRoleOwnerCollectionB(Unit* self, Object_9* object) {
    Object_10 local{};
    exe::device_list_first(self, game::exe::var::categories::depthCharges, &local);
    auto* child_4 = local.field_4.get();
    while (child_4) {
        if (object->field_2C == 1) {
            auto* object2 = !child_4 ? nullptr : child_4->field_8.get();
            callVirtual(object2, 85, {0, object->field_28});
        }
        else {
            auto* object3 = !child_4 ? nullptr : child_4->field_8.get();
            callVirtual(object3, 85, {0, 8});
            auto* object4 = !child_4 ? nullptr : child_4->field_8.get();
            callVirtual(object4, 122, {0});
        }
        exe::device_list_next(self, game::exe::var::categories::depthCharges, &local);
        child_4 = local.field_4.get();
    }
}

// 95CC90
UnitGameObject* UnitGameObject_Construct(UnitGameObject* self, s32 arg, s32 cls) {
    exe::UnitTickableEntity_Construct(self, arg);
    self->field_38C = kTable_UnitGameObject;
    self->field_390 = 1;
    self->field_0 = kTable_UnitGameObject_;
    self->field_10 = kTable_UnitGameObject__;
    self->field_24 = kTable_UnitGameObject___;
    self->field_170 = kTable_UnitGameObject____;
    self->field_1E4 = kTable_UnitGameObject_____;
    self->field_310 = kTable_UnitGameObject______;
    self->field_38C = kTable_UnitGameObject_______;
    exe::function_BF7CD1(&self->field_394, 12, 12, kFunction_UnitGunneryCategoryHeader_Construct, kFunction_thunk_BSP_GunCategoryList_Clear);
    self->field_424 = 0;
    self->field_428 = 0;
    self->field_42C = 0;
    self->field_538 = cls;
    exe::function_BF7CD1(&self->field_53C, 24, 10, kFunction_ObserverSlot_Construct, kFunction_thunk_BSP_ObserverLink_DestroyBase);
    self->field_664 = 0;
    self->field_668 = 0;
    self->field_66C = 0;
    self->field_670 = 0;
    self->field_6CC = 0;
    self->field_6D0 = 0;
    self->field_714 = 0;
    self->field_718 = 0;
    self->field_63C = 1.0f;
    self->field_6F0 = 6e+01f;
    self->field_528 = -9;
    self->field_324 = 0;
    self->field_6F4 = 0;
    self->field_520 = 0;
    self->field_630 = -1;
    self->field_6B4 = 0;
    self->field_6B8 = -1;
    self->field_530 = -1;
    self->field_534 = -1;
    self->field_6C9 = 0;
    self->field_C4 = 5;
    self->field_634 = 0;
    self->field_6D4 = 0.0f;
    self->field_6D8 = 0.0f;
    self->field_524 = 0.0f;
    self->field_6C8 = 1;
    self->field_704 = -1e+10f;
    self->field_700 = -1e+10f;
    self->field_4D8 = 0;
    self->field_6E8 = 0;
    self->field_4C0 = g_F87574;
    self->field_4C4 = g_F87578;
    self->field_4C8 = g_F8757C;
    self->field_4A8 = self->field_4C0;
    self->field_4AC = self->field_4C4;
    self->field_4B0 = self->field_4C8;
    self->field_4CC = g_F87574;
    self->field_4D0 = g_F87578;
    self->field_4D4 = g_F8757C;
    self->field_4B4 = self->field_4CC;
    self->field_4B8 = self->field_4D0;
    self->field_4BC = self->field_4D4;
    self->field_644 = 0;
    self->field_70C = 0;
    self->field_71C = 0;
    self->field_720 = 0;
    self->field_724 = 0;
    self->field_638 = 0;
    self->field_4DC = 0.0f;
    self->field_6EC = 1;
    self->field_708 = -1.0f;
    self->field_704 = -1.0f;
    self->field_700 = -1.0f;
    self->field_6F8 = 0.0f;
    self->field_6FC = 0.0f;
    self->field_728 = 0.0f;
    self->field_52C = 0.0f;
    return self;
}

// 95FF50
VehicleClass* VehicleClass_ConstructShipyard(VehicleClass* self) {
    exe::VehicleClass_ConstructBase(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    return self;
}

// 95FF90
s32 function_95FF90() {
    return kText_MShipyard;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::Unit_AssignRoleOwnerDeviceSet156), "auto_ships", "Unit_AssignRoleOwnerDeviceSet156", GAME_MEMBER(Unit_AssignRoleOwnerDeviceSet156)},
    {EXE_ROW(fn::ships::Unit_AssignRoleOwnerCollectionB), "auto_ships", "Unit_AssignRoleOwnerCollectionB", GAME_MEMBER(Unit_AssignRoleOwnerCollectionB)},
    {EXE_ROW(fn::unitLife::constructBuilding), "auto_ships", "UnitGameObject_Construct", GAME_MEMBER(UnitGameObject_Construct)},
    {EXE_ROW(fn::ships::BSP_VehicleClass_ConstructShipyard), "auto_ships", "VehicleClass_ConstructShipyard", GAME_MEMBER(VehicleClass_ConstructShipyard)},
    {EXE_ROW(fn::ships::function_95FF90), "auto_ships", "function_95FF90", GAME_STDCALL(function_95FF90)},
};
extern "C" const x32::Fn k3a_0095CC90 = GAME_MEMBER(UnitGameObject_Construct); extern "C" void k3_0095CC90(x32::Cpu& c) { k3a_0095CC90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095FF50 = GAME_MEMBER(VehicleClass_ConstructShipyard); extern "C" void k3_0095FF50(x32::Cpu& c) { k3a_0095FF50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
