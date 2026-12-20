// xships6acb40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships6acb40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships6acb40e {
namespace {
// 6ACB40
void LandingPoint_Destruct(LandingPoint* self, s32 extra) {
    self->field_0 = kTable_LandingPoint;
    self->field_10 = kTable_LandingPoint_;
    self->field_24 = kTable_LandingPoint__;
    self->field_170 = kTable_LandingPoint___;
    auto* child_0 = self->field_1FC.field_4->field_0.get();
    auto* object = &self->field_1FC;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) break;
        checked::checkIterator(child_0 != object->field_4.get());
        const s32 value_8 = child_0->field_8;
        if (value_8 != 0) {
            exe::free(value_8);
            child_0->field_8 = 0;
        }
        checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
    }
    auto* child_42 = object->field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    object->field_8 = 0;
    if (child_02 != object->field_4.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == object->field_4.get()) break;
            child_02 = child_03;
        }
    }
    auto* child_44 = object->field_4.get();
    auto* child_04 = child_44->field_0.get();
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_4.address = addressOf(child_45);
    object->field_8 = 0;
    if (child_04 != object->field_4.get()) {
        for (;;) {
            auto* child_05 = child_04->field_0.get();
            exe::free(child_04);
            if (child_05 == object->field_4.get()) break;
            child_04 = child_05;
        }
    }
    exe::free(object->field_4);
    object->field_4.address = 0;
    auto* callbackOwner = &self->field_1E4;
    callbackOwner->field_0 = kTable_ObserverHandle;
    auto* observer_14 = callbackOwner->observer_14.get();
    if (observer_14) exe::Observer_UnregisterPair(observer_14, callbackOwner);
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::GameEntity_Destruct(self, extra);
}

// 6ACDC0
s32 LandingPoint_ReadPaths(LandingPoint* self) {
    exe::SEntity_DefaultInitSlotA4(self);
    s32 value = 1;
    Ref<Object_7> local{};
    String string{};
    String string2{};
    String string3{};
    for (;;) {
        const s32 fromInt = exe::NativeString_FromInt(&string3, value);
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, 5, 1);
        auto* characters = string.characters.get();
        const s32 length2 = string.length;
        if (characters) std::memcpy(characters, pointer<void>(kText_Paths), u32(length2 + 1));
        exe::NativeString_Concat(&string, &string2, fromInt);
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        string3.destroy();
        auto* characters2 = string2.characters.get();
        if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_E198ED);
        auto* find = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, characters2);
        if (find && find->type == 6) {
            auto* scenePropertyBag_C = find->scenePropertyBag_C.get();
            auto* find2 = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Path);
            if (find2) {
                auto* find3 = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_PathEndZ);
                auto* find4 = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_PathEnemy);
                auto* find5 = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_PathEnemyEndZ);
                const s32 stringValue = exe::SceneProperty_GetStringValue(find2);
                auto* entityByName = exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, stringValue);
                if (entityByName && callVirtual<bool>(entityByName, 23, {71})) {
                    auto* allocate2 = as<Object_7>(allocate(24u));
                    if (!allocate2) {
                        allocate2 = nullptr;
                    }
                    else {
                        allocate2->field_14 = 0;
                        allocate2->field_10 = 0;
                    }
                    local.address = addressOf(allocate2);
                    allocate2->field_0.address = addressOf(callVirtual<bool>(entityByName, 23, {71}) ? entityByName : nullptr);
                    if (find3) {
                        const s32 stringValue2 = exe::SceneProperty_GetStringValue(find3);
                        auto* entityByName2 = exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, stringValue2);
                        if (!entityByName2 || !callVirtual<bool>(entityByName2, 23, {71})) entityByName2 = nullptr;
                        allocate2->field_4.address = addressOf(entityByName2);
                    }
                    if (find4) {
                        const s32 stringValue3 = exe::SceneProperty_GetStringValue(find4);
                        auto* entityByName3 = exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, stringValue3);
                        if (!entityByName3 || !callVirtual<bool>(entityByName3, 23, {71})) entityByName3 = nullptr;
                        allocate2->field_8.address = addressOf(entityByName3);
                    }
                    if (find5) {
                        const s32 stringValue4 = exe::SceneProperty_GetStringValue(find5);
                        auto* entityByName4 = exe::EntityRegistry_FindEntityByName(g_E188A8->entityRegistry_19CC, stringValue4);
                        if (!entityByName4 || !callVirtual<bool>(entityByName4, 23, {71})) entityByName4 = nullptr;
                        allocate2->field_C.address = addressOf(entityByName4);
                    }
                    exe::STL_List_PushBack(&self->field_1FC, &local);
                }
            }
        }
        string2.destroy();
        ++value;
        if (value > 3) return value;
    }
}

// 6BD520
LandingSlotMessage* LandingSlotMessage_Construct(LandingSlotMessage* self, Object_15* block, s32 slot) {
    exe::SessionMessage_ConstructBase(self, 132);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_20 = slot;
    self->field_0 = kTable_LandingSlotMessage;
    Object_16* object = pointer<Object_16>(slot * 88 + block->field_4C);
    self->field_24 = object->field_2C;
    self->field_28 = exe::VehicleClass_GetRegistryId(object->vehicleClass_4);
    self->field_2C = object->field_8;
    self->field_30 = object->field_10;
    auto* child_28 = object->field_28.get();
    if (!child_28) {
        self->field_34 = 0;
        return self;
    }
    self->field_34 = child_28->field_174;
    return self;
}

// ---- functions whose arguments come in registers
void enter_6ACB40(Cpu& c) { enterPrivate(c, 0, [&] { return LandingPoint_Destruct(incoming<LandingPoint*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_LandingPoint_Destruct), "auto_ships", "LandingPoint_Destruct", enter_6ACB40},
    {EXE_ROW(fn::ships::LandingPoint_ReadPaths), "auto_ships", "LandingPoint_ReadPaths", GAME_MEMBER(LandingPoint_ReadPaths)},
    {EXE_ROW(fn::planes::slotMessage), "auto_ships", "LandingSlotMessage_Construct", GAME_MEMBER(LandingSlotMessage_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006ACB40 = &::game::xships6acb40e::enter_6ACB40; extern "C" void k3_006ACB40(x32::Cpu& c) { k3a_006ACB40(c); }   // K3 direct target (batch 6: adapter of this module)
