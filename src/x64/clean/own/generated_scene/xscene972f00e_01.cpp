// xscene972f00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene972f00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene972f00e {
namespace {
// 972F00
void EntityKilledSubscription_Load(EntityKilledSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadEntitySet(archiveReader, &self->entity, 0, kText_entity);
    exe::ArchiveReader_LoadStringSet(archiveReader, &self->killReason, 0, kText_killReason);
}

// 973B60
void EntityWarning_OnObservedReleased(EntityWarning* self, s32 arg1) {
    if (arg1 == self->field_14) exe::WarningManager_Withdraw(g_F8A0C4, advance(self, -108));
}

// 973BA0
EntityWarning* EntityWarning_ConstructBase(EntityWarning* self, Observer* observer, u32) {
    exe::Warning_ConstructBase(self);
    auto* object = as<Object_7>(self->items_6C);
    object->field_0 = kTable_EntityWarning;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    self->field_0 = game::exe::var::rdata::rdata_D1B230;
    object->field_0 = kTable_EntityWarning_;
    self->observer_80.address = addressOf(observer);
    exe::Observer_RegisterPair(observer, object);
    return self;
}

// 974150
EntityWarning* EntityWarning_ConstructWithId(EntityWarning* self, Observer* observer, String* string) {
    exe::EntityWarning_ConstructBase(self, observer, 0);
    auto* string2 = &self->field_4;
    self->field_0 = game::exe::var::rdata::rdata_D1B26C;
    part<s32>(self->items_6C, 0) = kTable_EntityWarning__;
    string2->assign(*string);
    return self;
}

// 9761D0
bool WarningManager_IsEntityReportable(WarningManager* self, Object_11* object) {
    Ref<Object_11> local{};
    local.address = addressOf(object);
    auto* local2 = local.get();
    if (local2->field_5C != 0 && local2->field_5D == 0 && local2->field_60 == 0 && local2->field_5E == 0) {
        auto* subscript = exe::STL_UnsignedByteMap_Subscript(&self->field_D4, &local);
        if (*subscript == 0) return true;
    }
    return false;
}

// 97D210
EntityKilledSubscription* EntityKilledSubscription_Construct(EntityKilledSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_EntityKilledSubscription;
    self->entity = kTable_KillSubscription;
    auto* result = exe::function_96BA00();
    object->field_4.address = addressOf(result);
    result->field_F = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* rawStringTree = &self->field_20;
    self->killReason = kTable_HitSubscription;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    rawStringTree->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_44 = rawStringTree->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = rawStringTree->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = rawStringTree->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    rawStringTree->field_8 = 0;
    return self;
}

// 97D2C0
void EntityKilledSubscription_Destruct(EntityKilledSubscription* self) {
    auto* child_4 = self->field_20.field_4.get();
    auto* rawStringTree = &self->field_20;
    u32 local[2]{};
    exe::RawStringTree_EraseRange(rawStringTree, local, rawStringTree, child_4->field_0, rawStringTree, child_4);
    exe::free(rawStringTree->field_4);
    rawStringTree->field_4.address = 0;
    rawStringTree->field_8 = 0;
    auto* child_42 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    exe::function_971840(object, local, object, child_42->field_0, object, child_42);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->vtable = kTable_KillSubscription_;
    self->values.destroy();
}

// 97F490
void EntityWarning_Activate(EntityWarning* self) {
    self->field_C = 1;
    self->field_10 = g_F876A4;
    auto* warningManager = g_F8A0C4.get();
    auto* pickVariant = exe::WarningMessageTable_PickVariant(warningManager, exe::PowerupRandomNameMap_LookupOrInsert(&warningManager->field_108, &self->field_4));
    String string{};
    string.length = 0;
    string.characters.address = 0;
    string.assign(*pickVariant);
    exe::Warning_AddMessage(self, &string);
    string.destroy();
}

// 98A2C0
void SpatialNode_DetachFromParent(SpatialNode* self, Object_15* object) {
    --self->field_100;
    const s32 value_100 = self->field_100;
    const s32 value_15C = object->field_15C;
    if (value_15C < value_100) {
        auto* child_FC = self->field_FC.get();
        child_FC[value_15C].address = child_FC[value_100].address;
        const s32 value_15C2 = object->field_15C;
        self->field_FC.get()[value_15C2]->field_15C = value_15C2;
    }
    object->field_108 = 0;
}

// 98A310
void SpatialIndex_RegisterNodeCells(SpatialIndex* self, Object_20* actualNode, Object_21* minimumPair, Object_22* maximumPair) {
    s32 value_0 = minimumPair->field_0;
    s32 value{};
    if (value_0 > maximumPair->field_0) {
        value = 0;
    }
    else {
        s32 value2 = value_0 * 150;
        value = 0;
        Object_23* child_0{};
        do {
            s32 i = minimumPair->field_4;
            auto* object2 = as<Object_23>(advance(actualNode, (value * 3 + 3) * 4));
            auto* object = as<Object_19>(advance(self, (value2 + i) * 4 + 132));
            for (; i <= maximumPair->field_4; ++i) {
                object2->field_4.address = object->field_0.address;
                object2->field_0.address = 0;
                child_0 = object->field_0.get();
                if (child_0) child_0->field_0.address = addressOf(object2);
                object->field_0.address = addressOf(object2);
                object2->field_0.address = 0;
                ++value;
                object2 = advance(object2, 12);
                object = advance(object, 4);
            }
            ++value_0;
            value2 += 150;
        } while (value_0 <= maximumPair->field_0);
    }
    actualNode->field_40 = value;
    const s32 value3 = (maximumPair->field_4 * 256 + maximumPair->field_0) * 256 + minimumPair->field_4;
    actualNode->field_3C = value3 * 256 + minimumPair->field_0;
}

// 98A3D0
// to polish: 7 places without a name
void SpatialIndex_UnregisterNodeCells(SpatialIndex* self, Object_24* actualNode) {
    const u32 value_3C = actualNode->field_3C;
    const s32 value = u8(value_3C >> 8);
    const s32 value2 = value_3C >> 24;
    const s32 value3 = u8(value_3C);
    const s32 value4 = u8(value_3C >> 16);
    auto* object = &actualNode->field_C;
    for (s32 i = 0; i < actualNode->field_40; ++i) {
        Object_26* object2 = pointer<Object_26>(at<s32>(object, i * 12));
        if (object2) object2->field_4.address = at<s32>(object, i * 12 + 4);
        Ref<Object_26>* p = pointer<Ref<Object_26>>(at<s32>(object, i * 12 + 4));
        if (p) (*p).address = at<s32>(object, i * 12);
    }
    if (value3 > value4) {
        actualNode->field_40 = 0;
        return;
    }
    auto* object3 = as<Object_19>(advance(self, (value3 * 150 + value) * 4 + 132));
    s32 value5 = value4 - value3 + 1;
    s32 value6 = 0;
    Object_23* child_0{};
    s32 value7{};
    for (;;) {
        if (value <= value2) {
            s32 value8 = value2 - value + 1;
            auto* object5 = as<Object_23>(advance(actualNode, (value6 * 3 + 3) * 4));
            value6 += value8;
            auto* object4 = object3;
            for (;;) {
                child_0 = object4->field_0.get();
                if (child_0 == object5) object4->field_0.address = child_0->field_4.address;
                object5 = advance(object5, 12);
                object4 = advance(object4, 4);
                value7 = value8 - 1;
                if (value8 == 1) break;
                value8 = value7;
            }
        }
        object3 = advance(object3, 600);
        const s32 value9 = value5 - 1;
        if (value5 == 1) {
            actualNode->field_40 = value9;
            return;
        }
        value5 = value9;
    }
}

// 98A4C0
// to polish: 2 places without a name
void SpatialIndex_RemoveLooseNode(SpatialIndex* self, s32 extra) {
    const s32 looseCount = self->looseCount;
    if (looseCount > 0) {
        auto* object = &self->loose;
        s32 value = 0;
        do {
            if (object->field_0 == extra) {
                at<s32>(&self->loose, value * 4) = at<s32>(self, looseCount * 4 + 4);
                --self->looseCount;
                return;
            }
            ++value;
            object = advance(object, 4);
        } while (value < looseCount);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::EntityKilledSubscription_Load), "auto_scene", "EntityKilledSubscription_Load", GAME_MEMBER(EntityKilledSubscription_Load)},
    {EXE_ROW(fn::scene::EntityWarning_OnObservedReleased), "auto_scene", "EntityWarning_OnObservedReleased", GAME_MEMBER(EntityWarning_OnObservedReleased)},
    {EXE_ROW(fn::mission::makeUnitWarning), "auto_scene", "EntityWarning_ConstructBase", GAME_MEMBER(EntityWarning_ConstructBase)},
    {EXE_ROW(fn::other::BSP_EntityWarning_ConstructWithId), "auto_scene", "EntityWarning_ConstructWithId", GAME_MEMBER(EntityWarning_ConstructWithId)},
    {EXE_ROW(fn::scene::WarningManager_IsEntityReportable), "auto_scene", "WarningManager_IsEntityReportable", GAME_MEMBER(WarningManager_IsEntityReportable)},
    {EXE_ROW(fn::scene::EntityKilledSubscription_Construct), "auto_scene", "EntityKilledSubscription_Construct", GAME_MEMBER(EntityKilledSubscription_Construct)},
    {EXE_ROW(fn::scene::EntityKilledSubscription_Destruct), "auto_scene", "EntityKilledSubscription_Destruct", GAME_MEMBER(EntityKilledSubscription_Destruct)},
    {EXE_ROW(fn::scene::EntityWarning_Activate), "auto_scene", "EntityWarning_Activate", GAME_MEMBER(EntityWarning_Activate)},
    {EXE_ROW(fn::other::BSP_SpatialNode_DetachFromParent), "auto_scene", "SpatialNode_DetachFromParent", GAME_MEMBER(SpatialNode_DetachFromParent)},
    {EXE_ROW(fn::other::BSP_SpatialIndex_RegisterNodeCells), "auto_scene", "SpatialIndex_RegisterNodeCells", GAME_REGISTERS(SpatialIndex_RegisterNodeCells)},
    {EXE_ROW(fn::other::BSP_SpatialIndex_UnregisterNodeCells), "auto_scene", "SpatialIndex_UnregisterNodeCells", GAME_REGISTERS(SpatialIndex_UnregisterNodeCells)},
    {EXE_ROW(fn::other::BSP_SpatialIndex_RemoveLooseNode), "auto_scene", "SpatialIndex_RemoveLooseNode", GAME_REGISTERS(SpatialIndex_RemoveLooseNode)},
};
extern "C" const x32::Fn k3a_00973BA0 = GAME_MEMBER(EntityWarning_ConstructBase); extern "C" void k3_00973BA0(x32::Cpu& c) { k3a_00973BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00974150 = GAME_MEMBER(EntityWarning_ConstructWithId); extern "C" void k3_00974150(x32::Cpu& c) { k3a_00974150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098A2C0 = GAME_MEMBER(SpatialNode_DetachFromParent); extern "C" void k3_0098A2C0(x32::Cpu& c) { k3a_0098A2C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098A310 = GAME_REGISTERS(SpatialIndex_RegisterNodeCells); extern "C" void k3_0098A310(x32::Cpu& c) { k3a_0098A310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098A3D0 = GAME_REGISTERS(SpatialIndex_UnregisterNodeCells); extern "C" void k3_0098A3D0(x32::Cpu& c) { k3a_0098A3D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098A4C0 = GAME_REGISTERS(SpatialIndex_RemoveLooseNode); extern "C" void k3_0098A4C0(x32::Cpu& c) { k3a_0098A4C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
