// xships77e380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the moved words of the role owner layer live in its owner
#include "xships77e380e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships77e380e {
namespace {
// 77E380
void UnitOwnerEntity_Destruct(UnitOwnerEntity* self, s32 extra) {
    ::units::noteNetworkLists(self);                                     // before the lists are cleared
    Object_4 local{};
    local.unitOwnerEntity_4.address = addressOf(self);
    self->table = kTable_UnitOwnerEntity;
    self->field_10 = kTable_UnitOwnerEntity_;
    self->field_24 = kTable_UnitOwnerEntity__;
    self->field_170 = kTable_UnitOwnerEntity___;
    self->field_1E4 = kTable_UnitOwnerEntity____;
    if (g_E0AF20 != 0) {
        auto* object_6 = g_E188A8.get();
        if (object_6 && object_6->field_1FE4 == 1) {
            struct { SessionMessage part; u8 rest[32]; } sessionMessage_{};
            SessionMessage& sessionMessage = sessionMessage_.part;
            exe::Session_RouteMessage(self, exe::SessionMessage_ConstructEntityRelease(&sessionMessage, self->field_70), 4, 0);
        }
    }
    local.unitOwnerEntity_0.address = addressOf(self);
    exe::STL_List_Remove(game::exe::var::data::data_F87194, &local);
    ::units::endAttackerWatch(self);                         // the watcher at +2B0 (6E0860): a host watcher of the registry (DESIGN H1 12 B3)
    auto* list = &self->field_2A4;
    exe::List_Clear(list);
    exe::free(list->end);
    list->end = 0;
    exe::STL_List_Tidy(&self->field_298);
    exe::destroyArray(&self->field_1E8, 52, 3, kFunction_ReconDetectionRecord_Destruct);
    ::units::endRole(self);                                              // the role owner layer ends here: its owner, too
    exe::GameEntity_Destruct(self, extra);
}

// 77F0E0
void UnitOwnerEntity_ActivateAndRegister(s32 value) {
    auto* object_9 = g_F87198.get();
    auto* child_4 = object_9->field_4.get();
    auto* p = &object_9->field_4;
    float local2{};
    local2 = floatOf(value);
    auto* result = exe::function_4C2220(object_9, child_4, &local2);
    exe::NativeUnitRegistry_GrowCount(game::exe::var::data::data_F87194, 1);
    (*p).address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
    exe::Entity_InheritRaceAndActivateThunk(value);
    auto* child_C0 = pointer<UnitOwnerEntity>(value)->field_C0.get();
    ::units::roleOf(u32(value)).activeStep = g_F876B0;
    if (child_C0) {
        const s32 value_4 = child_C0->field_4;
        const s32 value2 = value_4 - 1;
        OnGameStack<Object_7, 20> local_;
        Object_7& local = *local_.get();
        if (value_4 == 1) {
            auto* scenePropertyBag_8 = child_C0->scenePropertyBag_8.get();
            s32 value_C{};
            if (!exe::ScenePropertyBag_Contains(scenePropertyBag_8, p, kText_OwnerPlayer)) {
                value_C = 9;
            }
            else {
                auto* find = exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_OwnerPlayer);
                value_C = find->field_C;
            }
            callVirtual(pointer<void>(value), 81, {value_C});
            auto* find2 = exe::ScenePropertyBag_Find(pointer<UnitOwnerEntity>(value)->field_C0->scenePropertyBag_8, kText_Invincible);
            if (find2) {
                const float x = find2->field_4 != 0 ? floatOf(find2->field_C) : float(find2->field_C);
                local2 = x;
                local.field_10 = bitsOf(local2);
                callVirtual(pointer<void>(value), 61, {local.field_10});
            }
        }
        else {
            const s32 value3 = value2 - 1;
            if (value2 == 1) {
                auto* scenePropertyBag_82 = child_C0->scenePropertyBag_8.get();
                pointer<UnitOwnerEntity>(value)->field_54 = scenePropertyBag_82->field_B0;
                ::units::roleOf(u32(value)).spawnRequest = scenePropertyBag_82->field_40;
                ::units::roleOf(u32(value)).cost = scenePropertyBag_82->field_108;
                callVirtual(pointer<void>(value), 81, {scenePropertyBag_82->field_10C});
                std::memcpy(pointer<void>(value + 392), &scenePropertyBag_82->field_64, 36u);
            }
            else if (value3 == 1) {
                exe::SEntity_GetSavedEntityLuaData(value, &local);
                struct { LuaReader part; u8 rest[16]; } luaReader_{};
                LuaReader& luaReader = luaReader_.part;
                exe::LuaReader_Construct_placed(&luaReader, &local);
                exe::LuaReader_DestroyStackInstance(&luaReader);
            }
        }
    }
}

// 78E830
ShipyardCamera* ShipyardCamera_Construct(ShipyardCamera* self) {
    exe::CameraMover_ConstructBase(self);
    self->field_0 = kTable_ShipyardCamera;
    self->field_10 = kTable_ShipyardCamera_;
    self->field_24 = kTable_ShipyardCamera__;
    self->field_170 = kTable_ShipyardCamera___;
    return self;
}

// ---- functions whose arguments come in registers
void enter_77E380(Cpu& c) { enterPrivate(c, 0, [&] { return UnitOwnerEntity_Destruct(incoming<UnitOwnerEntity*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_UnitOwnerEntity_Destruct), "auto_ships", "UnitOwnerEntity_Destruct", enter_77E380},
    {EXE_ROW(fn::unitOwnerEntity::activateAndRegister), "auto_ships", "UnitOwnerEntity_ActivateAndRegister", GAME_MEMBER(UnitOwnerEntity_ActivateAndRegister)},
    {EXE_ROW(fn::ships::BSP_ShipyardCamera_Construct), "auto_ships", "ShipyardCamera_Construct", GAME_MEMBER(ShipyardCamera_Construct)},
};
extern "C" const x32::Fn k3a_0077F0E0 = GAME_MEMBER(UnitOwnerEntity_ActivateAndRegister); extern "C" void k3_0077F0E0(x32::Cpu& c) { k3a_0077F0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078E830 = GAME_MEMBER(ShipyardCamera_Construct); extern "C" void k3_0078E830(x32::Cpu& c) { k3a_0078E830(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0077E380 = &::game::xships77e380e::enter_77E380; extern "C" void k3_0077E380(x32::Cpu& c) { k3a_0077E380(c); }   // K3 direct target (batch 6: adapter of this module)
