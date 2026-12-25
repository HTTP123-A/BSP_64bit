// by hand: fix_menu, 15.12.2026; the judge: proven
#include "plane_unit_instance_destruct_calls.h"
#include "history.h"
#include "own/native64/marshal.h"
#include "airframe.h"
#include "flaps.h"
#include "own/weapons/missiles/missile_look_game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes::arrest_game { void forgetPlane(const void* plane); }   // plane_steps.cpp (arrest.h): fix2010
namespace game::planes_plane_unit_instance_destruct {
namespace {
// this part is not from the game: the exe jumps here to the code of our mod at 1252476
void modForget(const void* unit) {
    if (g_modOn == 0 || g_modUnit != native64::shellAddress(unit)) return;
    exe::Mod_unitGone();
    g_modUnit = 0;
    g_modState = 0;
    g_modFlag = 0;
}

void destroyList(PlaneUnitInstance* self, List& list) {
    if (list.first) {
        exe::STL_DestroyRange(list.first, list.last, &list, self);
        exe::free(list.first);
    }
    list.first = 0;
    list.last = 0;
    list.end = 0;
}

// 7D03A0
void PlaneUnitInstance_Destruct(PlaneUnitInstance* self) {
    modForget(self);
    weapons::missile::look::ended(native64::shellAddress(self));              // a missile that is a plane: its nodes and its fire are never touched again
    planes::flaps::forget(self);                                              // its flap nodes are never touched again
    planes::arrest_game::forgetPlane(self);                                   // fix2010: its wire run ends with it (a new plane here must not inherit it)
    self->table = game::exe::var::rdata::rdata_D05F20;
    self->table_10 = game::exe::var::rdata::rdata_D05F08;
    self->table_24 = game::exe::var::rdata::rdata_D05F00;
    self->table_170 = game::exe::var::rdata::rdata_D05EFC;
    self->table_1E4 = game::exe::var::rdata::rdata_D05EF4;
    self->table_310 = game::exe::var::rdata::rdata_D05EDC;
    self->table_38C = game::exe::var::rdata::rdata_D05ED8;
    self->shotTable = game::exe::var::rdata::rdata_D06130;
    if (self->body) {
        exe::DYN_QueueBodyRelease_Provisional(g_E188A8->physics, self->body);
        self->body = 0;
    }
    if (const u32 slot = self->effectSlot) {
        exe::PlaneEffectSlot_Destruct(slot);
        exe::free(slot);
        self->effectSlot = 0;
    }
    if (auto* part = self->part.get()) {
        letGo(part);
        self->part.address = 0;
    }
    for (s32 kind = 0; kind < 4; ++kind) {
        s32& count = self->blockCounts[kind];
        while (count > 0) {
            --count;
            exe::free(self->blocks[kind][count]);
        }
    }
    exe::PlaneFxComponent_Destruct(&self->effectComponent);
    exe::OwnedPtrHolder_Destruct(&self->ownedHolder);
    exe::destroyArray(self->places, sizeof(self->places[0]), 4, s32(game::exe::fn::other::BSP_RefPtr_Release_007c3680));
    destroyList(self, self->secondList);
    destroyList(self, self->firstList);
    exe::LiveEffectReferences_Resize(&self->effects, 0);
    exe::free2(self->effects);
    exe::ProjectileShot_Destruct(&self->shotTable);
    planes::endAirframe(self);
    planes::endHistory(self);
    exe::UnitGameObject_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlaneUnitInstance_Destruct), "planes_plane_unit_instance_destruct", "PlaneUnitInstance_Destruct", k3a_007D03A0},
};
extern "C" const x32::Fn k3a_007D03A0 = GAME_MEMBER(PlaneUnitInstance_Destruct); extern "C" void k3_007D03A0(x32::Cpu& c) { k3a_007D03A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
