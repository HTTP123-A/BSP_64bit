// xships64d590e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships64d590e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships64d590e {
namespace {
// 64D590
void HudShipScreen45_SetUnit(HudShipScreen45* self, Observer* unit2) {
    if (self->field_170.observer_14.get() != unit2) {
        self->field_188 = 1;
        auto* object = &self->field_E8;
        s32 value = 4;
        for (;;) {
            exe::GuiWidget_DeleteTimedEntry(object->guiWidget_0, self, 2);
            object = advance(object, 4);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
    auto* observer_14 = self->field_170.observer_14.get();
    auto* object2 = &self->field_170;
    if (observer_14 != unit2) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, object2);
        object2->observer_14.address = addressOf(unit2);
        if (unit2) exe::Observer_RegisterPair(unit2, object2);
    }
    if (self->field_5 != 0) exe::HudShipScreen45_ApplyUnit(self);
}

// 64D740
void Unknown_VtCF5E30_Destruct(Unknown* self) {
    self->vtable = kTable_Unknown;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_38);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_3C);
    auto* orCreate3 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate3, self->field_34);
    auto* orCreate4 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate4, self->field_40);
    auto* child_78 = self->field_78.get();
    if (child_78) {
        const s32 value_4 = child_78->field_4;
        if (value_4 != 0) exe::free(value_4);
        child_78->field_4 = 0;
        child_78->field_8 = 0;
        child_78->field_C = 0;
        exe::free(child_78);
        self->field_78.address = 0;
    }
    auto* child_7C = self->field_7C.get();
    if (child_7C) {
        const s32 value_42 = child_7C->field_4;
        if (value_42 != 0) exe::free(value_42);
        child_7C->field_4 = 0;
        child_7C->field_8 = 0;
        child_7C->field_C = 0;
        exe::free(child_7C);
        self->field_7C.address = 0;
    }
    auto* child_80 = self->field_80.get();
    if (child_80) {
        const s32 value_43 = child_80->field_4;
        if (value_43 != 0) exe::free(value_43);
        child_80->field_4 = 0;
        child_80->field_8 = 0;
        child_80->field_C = 0;
        exe::free(child_80);
        self->field_80.address = 0;
    }
    exe::ObservedOwnerBase_Destroy(&self->field_170);
    auto* child_20 = self->field_20.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_20) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_20, 4)}) == 0) callVirtual(child_20, 0);
        self->field_20.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    exe::destroyArray(&self->field_C, 4, 4, kFunction_RefCountedHandle_Release);
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_HudShipScreen45_SetUnit), "auto_ships", "HudShipScreen45_SetUnit", GAME_MEMBER(HudShipScreen45_SetUnit)},
    {EXE_ROW(fn::ships::Unknown_VtCF5E30_Destruct), "auto_ships", "Unknown_VtCF5E30_Destruct", GAME_MEMBER(Unknown_VtCF5E30_Destruct)},
};
extern "C" const x32::Fn k3a_0064D590 = GAME_MEMBER(HudShipScreen45_SetUnit); extern "C" void k3_0064D590(x32::Cpu& c) { k3a_0064D590(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
