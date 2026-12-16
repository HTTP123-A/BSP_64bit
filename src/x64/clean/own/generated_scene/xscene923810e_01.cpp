// xscene923810e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene923810e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene923810e {
namespace {
// 923810
BSP* EntityAncestor(BSP* self, s32 arg1) {
    auto* bsp_3C = self->bsp_3C.get();
    s32 value = arg1 - 1;
    if (bsp_3C) {
        while (value > 0) {
            bsp_3C = bsp_3C->bsp_3C.get();
            --value;
            if (!bsp_3C) break;
        }
    }
    return bsp_3C;
}

// 923840
void Entity_InheritRaceAndActivate(Entity* self) {
    if (self->id < 0) {
        auto* parent = self->parent.get();
        if (parent) self->id = parent->field_58;
    }
    self->inWorld = 1;
    self->field_BD = 1;
}

// 923AF0
void entity_format_tree(u32 value, s32 extra) {
    if (callVirtual<bool>(pointer<void>(value), 23, {1})) {
        const s32 value_174 = pointer<BSP>(value)->field_174;
        u32 local[256]{};
        exe::Mit_FormatString1024(local, kText_id_d_type_s_childnum_d, value_174, table_E0CD80[pointer<BSP>(value)->field_C4], pointer<BSP>(value)->field_50);
        u32 value_48 = pointer<BSP>(value)->field_48;
        if (value_48 != 0u) {
            while (!callVirtual<bool>(pointer<void>(value_48), 23, {1})) {
                value_48 = pointer<BSP>(value_48)->field_44;
                if (value_48 == 0u) return;
            }
            u32 value_482 = pointer<BSP>(value)->field_48;
            if (value_482 == 0u) return;
            for (;;) {
                exe::entity_format_tree(value_482, extra);
                value_482 = pointer<BSP>(value_482)->field_44;
                if (value_482 == 0u) return;
            }
        }
    }
}

// 923ED0
BSP* ThinkRecordCopyConstruct(BSP* self, Object_5* object) {
    at<s32>(self, 0) = object->field_0;
    self->order = object->field_4;
    self->field_8 = object->field_8;
    self->particles = object->field_C;
    self->capacity = object->field_10;
    self->count = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    const u32 value_40 = object->field_40;
    if (value_40 == 0u) {
        self->bsp_3C.address = 0;
        self->field_44 = 0u;
        self->field_40 = 0u;
    }
    else {
        self->field_44 = value_40;
        self->bsp_3C.address = addressOf(exe::operator_new(value_40 * 16));
        const u32 value_44 = self->field_44;
        self->field_40 = value_44;
        if (value_44 != 0u) {
            s32 value = 0;
            u32 value2 = 0u;
            do {
                auto* object2 = as<Object_2>(advance(self->bsp_3C.get(), value));
                if (object2) {
                    auto* child_3C = object->field_3C.get();
                    auto* object3 = as<Object_7>(advance(child_3C, value));
                    object2->field_0 = at<s32>(child_3C, value);
                    object2->field_4 = object3->field_4;
                    object2->field_8 = object3->field_8;
                    object2->field_C = object3->field_C;
                }
                ++value2;
                value += 16;
            } while (value2 < self->field_40);
        }
    }
    self->field_48 = bitsOf(object->field_48);
    self->field_4C = object->field_4C;
    self->field_50 = object->field_50;
    return self;
}

// 924050
WeakOwnerMutex* WeakOwnerMutex_Construct(WeakOwnerMutex* self) {
    self->lifetime = kTable_WeakOwnerMutex;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 924100
EntityRegistry* EntityRegistry_ConstructPendingInitLock(EntityRegistry* self) {
    self->field_0 = kTable_EntityRegistry;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 924180
PendingEntityLock* PendingEntityLock_Construct(PendingEntityLock* self) {
    self->field_0 = kTable_PendingEntityLock;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 924200
BSP* DeferredEntityEventLockConstruct(BSP* self) {
    at<s32>(self, 0) = kTable_BSP;
    self->order = exe::CriticalSection_Create();
    return self;
}

// 924280
Object_12* SceneProperty_CopyFloat16(SceneProperty* self, Object_12* dst16) {
    auto* child_20 = self->field_20.get();
    dst16->field_0 = child_20->field_0;
    dst16->field_4 = child_20->field_4;
    dst16->field_8 = child_20->field_8;
    dst16->field_C = child_20->field_C;
    dst16->field_10 = child_20->field_10;
    dst16->field_14 = child_20->field_14;
    dst16->field_18 = child_20->field_18;
    dst16->field_1C = child_20->field_1C;
    dst16->field_20 = child_20->field_20;
    dst16->field_24 = child_20->field_24;
    dst16->field_28 = child_20->field_28;
    dst16->field_2C = child_20->field_2C;
    dst16->field_30 = child_20->field_30;
    dst16->field_34 = child_20->field_34;
    dst16->field_38 = child_20->field_38;
    dst16->field_3C = child_20->field_3C;
    return dst16;
}

// 9245A0
void EntityAdjustWorldListCounters(BSP* self, s32 arg1, s32 arg2) {
    s32 value_B8{};
    s32 value{};
    for (;;) {
        value_B8 = self->field_B8;
        auto* bsp_3C = self->bsp_3C.get();
        self->field_B4 += arg2;
        value = value_B8 + arg1;
        self->field_B8 = value;
        if (!bsp_3C) break;
        self = bsp_3C;
    }
    const s32 value_30 = self->field_30;
    if (value_30 != 0) {
        if (value_B8 == 0) {
            if (value != 0) exe::UnitList_PushBack(value_30 + 12, self);
        }
        else if (value == 0) exe::UnitList_Remove(value_30 + 12, self);
    }
}

// 924710
Object_14* Entity_UnlinkFromSiblingChain(Entity* self, Object_14* entity) {
    auto* child_40 = entity->field_40.get();
    if (!child_40 && entity->field_44.get() == child_40 && self->unit > 1) return entity;
    if (!child_40) {
        self->vtable.address = entity->field_44.address;
    }
    else {
        child_40->field_44.address = entity->field_44.address;
    }
    auto* child_44 = entity->field_44.get();
    if (!child_44) {
        self->next.address = entity->field_40.address;
    }
    else {
        child_44->field_40.address = entity->field_40.address;
    }
    entity->field_44.address = 0;
    entity->field_40.address = 0;
    --self->unit;
    return entity;
}

// 925050
HitRecord* HitRecord_Assign(HitRecord* self, Object_17* object) {
    self->unit = object->field_0;
    self->body = object->field_4;
    self->place = object->field_8;
    self->ignoreFalloff = object->field_C;
    self->armourSelector = object->field_10;
    self->field_14 = object->field_14;
    self->materialKind = object->field_18;
    self->partIndex = object->field_1C;
    self->partHits = object->field_20;
    self->partHitCount = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->element = object->field_38;
    if (self->field_40 != 0u) self->field_40 = 0u;
    const u32 value_40 = object->field_40;
    if (self->field_44 < value_40) {
        self->field_44 = value_40;
        auto* new_ = as<Object_18>(exe::operator_new(value_40 * 16));
        auto* object2 = new_;
        const s32 value = 0;
        for (u32 i = 0u; i < self->field_40; ++i) {
            if (object2) {
                auto* child_3C = self->field_3C.get();
                auto* object3 = as<Object_20>(&child_3C->items_0[i]);
                object2->items_0[i].field_0 = child_3C->items_0[i].field_0;
                object2->items_0[i].field_4 = object3->field_4;
                object2->items_0[i].field_8 = object3->field_8;
                object2->items_0[i].field_C = object3->field_C;
            }
        }
        auto* child_3C2 = self->field_3C.get();
        if (child_3C2) exe::free(child_3C2);
        self->field_3C.address = addressOf(new_);
    }
    self->field_40 = object->field_40;
    const s32 value2 = 0;
    for (u32 j = 0u; j < object->field_40; ++j) {
        auto* object4 = &self->field_3C->items_0[j];
        if (object4) {
            auto* child_3C3 = object->field_3C.get();
            object4->field_0 = at<s32>(child_3C3, s32(j) * 16);
            object4->field_4 = at<s32>(child_3C3, s32(j) * 16 + 4);
            object4->field_8 = at<s32>(child_3C3, s32(j) * 16 + 8);
            object4->field_C = at<s32>(child_3C3, s32(j) * 16 + 12);
        }
    }
    self->field_48 = object->field_48;
    self->field_4C = object->field_4C;
    self->field_50 = object->field_50;
    return self;
}

// ---- functions whose arguments come in registers
void enter_923AF0(Cpu& c) { enterPrivate(c, 0, [&] { return entity_format_tree(incoming<u32>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::entity::ancestor), "auto_scene", "EntityAncestor", GAME_MEMBER(EntityAncestor)},
    {EXE_ROW(fn::physics::wakeThing), "auto_scene", "Entity_InheritRaceAndActivate", GAME_MEMBER(Entity_InheritRaceAndActivate)},
    {s32(game::exe::fn::other::BSP_entity_format_tree_00923af0), "auto_scene", "entity_format_tree", enter_923AF0},
    {EXE_ROW(fn::other::BSP_ThinkRecordCopyConstruct), "auto_scene", "ThinkRecordCopyConstruct", GAME_MEMBER(ThinkRecordCopyConstruct)},
    {EXE_ROW(fn::weakOwnerMutex::construct), "auto_scene", "WeakOwnerMutex_Construct", GAME_MEMBER(WeakOwnerMutex_Construct)},
    {EXE_ROW(fn::entityRegistry::constructPendingInitLock), "auto_scene", "EntityRegistry_ConstructPendingInitLock", GAME_MEMBER(EntityRegistry_ConstructPendingInitLock)},
    {EXE_ROW(fn::pendingEntityLock::construct), "auto_scene", "PendingEntityLock_Construct", GAME_MEMBER(PendingEntityLock_Construct)},
    {EXE_ROW(fn::singleton::construct), "auto_scene", "DeferredEntityEventLockConstruct", GAME_MEMBER(DeferredEntityEventLockConstruct)},
    {EXE_ROW(fn::other::BSP_SceneProperty_CopyFloat16), "auto_scene", "SceneProperty_CopyFloat16", GAME_MEMBER(SceneProperty_CopyFloat16)},
    {EXE_ROW(fn::scene::EntityAdjustWorldListCounters), "auto_scene", "EntityAdjustWorldListCounters", GAME_MEMBER(EntityAdjustWorldListCounters)},
    {EXE_ROW(fn::scene::Entity_UnlinkFromSiblingChain), "auto_scene", "Entity_UnlinkFromSiblingChain", GAME_MEMBER(Entity_UnlinkFromSiblingChain)},
    {EXE_ROW(fn::other::BSP_HitRecord_Assign), "auto_scene", "HitRecord_Assign", GAME_MEMBER(HitRecord_Assign)},
};
extern "C" const x32::Fn k3a_00923ED0 = GAME_MEMBER(ThinkRecordCopyConstruct); extern "C" void k3_00923ED0(x32::Cpu& c) { k3a_00923ED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00925050 = GAME_MEMBER(HitRecord_Assign); extern "C" void k3_00925050(x32::Cpu& c) { k3a_00925050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00923810 = GAME_MEMBER(EntityAncestor); extern "C" void k3_00923810(x32::Cpu& c) { k3a_00923810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00923840 = GAME_MEMBER(Entity_InheritRaceAndActivate); extern "C" void k3_00923840(x32::Cpu& c) { k3a_00923840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00924280 = GAME_MEMBER(SceneProperty_CopyFloat16); extern "C" void k3_00924280(x32::Cpu& c) { k3a_00924280(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
