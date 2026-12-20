// xscene874bc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene874bc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene874bc0e {
namespace {
// 874BC0
PendingRegistry* PendingRegistry_ConstructRaw8(PendingRegistry* self) {
    self->field_0 = kTable_PendingRegistry;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 874C40
FixedStepCallbackRegistry* FixedStepCallbackRegistry_Construct(FixedStepCallbackRegistry* self) {
    self->field_0 = kTable_FixedStepCallbackRegistry;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 874E60
Object_4* TickSubList_UnlinkNode(TickSubList* self, Object_4* object) {
    auto* child_8 = object->field_8.get();
    if (!child_8 && object->field_C.get() == child_8 && self->field_8 > 1) return object;
    if (!child_8) {
        self->field_0.address = object->field_C.address;
    }
    else {
        child_8->field_C.address = object->field_C.address;
    }
    auto* child_C = object->field_C.get();
    if (!child_C) {
        self->field_4.address = object->field_8.address;
    }
    else {
        child_C->field_8.address = object->field_8.address;
    }
    object->field_C.address = 0;
    object->field_8.address = 0;
    --self->field_8;
    return object;
}

// 875180
Object_7* function_875180(StepJobInterpolation* self, u32 arg1) {
    auto* object = as<Object_7>(advance(self, -4));
    auto* p = !object ? nullptr : &object->field_4;
    g_F878D8 = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free(object);
    return object;
}

// 875210
Object_9* function_875210(StepJobWave2* self, u32 arg1) {
    auto* object = as<Object_9>(advance(self, -4));
    auto* p = !object ? nullptr : &object->field_4;
    g_F878DC = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free(object);
    return object;
}

// 875220
s32 damage_singleton_reset(BSP* self) {
    g_F878DC = 0;
    if (!self) {
        g_0 = kText_A;
        return 0;
    }
    self->order = kText_A;
    return 0;
}

// 875A80
void FixedStepCallback_Register(FixedStepCallback* self, s32 arg1) {
    auto* singleton = exe::FixedStepCallbackRegistry_GetSingleton(self);
    auto* child_4 = singleton->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    if (self->field_18 == 0) {
        self->stepSlotTarget.address = g_E0B778.address;
        self->fixedStepCallback_10.address = addressOf(pointer<FixedStepCallback>(game::exe::var::data::data_E0B76C));
        g_E0B778->fixedStepCallback_10.address = addressOf(self);
        g_E0B778.address = addressOf(self);
    }
    self->field_19 = u8(arg1);
    self->field_18 = 1;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 875AE0
void FixedStepCallback_Unregister(FixedStepCallback* self) {
    auto* singleton = exe::FixedStepCallbackRegistry_GetSingleton(self);
    auto* child_4 = singleton->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    self->stepSlotTarget->fixedStepCallback_10.address = self->fixedStepCallback_10.address;
    self->fixedStepCallback_10->stepSlotTarget.address = self->stepSlotTarget.address;
    self->field_18 = 0;
    self->field_19 = 0;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
}

// 8776E0
void UnitTickableEntity_WriteState(UnitTickableEntity* self, Object_16* object) {
    exe::NetEntity_WriteReplicationState(self, object);
    callVirtual(object, 1, {0, kText_fragile});
    const s32 value_358 = self->field_358;
    if (value_358 != 0) {
        TaggedValue taggedValue{};
        taggedValue.value = value_358;
        Object_18 local{};
        local.field_0 = 1;
        taggedValue.tag = 1;
        local.field_4 = 0;
        if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
            callVirtual(object, 3, {0, kText_damagedGFXLevel, taggedValue.tag, taggedValue.value});
        }
    }
    callVirtual(object, 1, {0, kText_damage});
    u32 value = 0u;
    for (;;) {
        auto* child_4 = self->field_344.field_4.get();
        if (!child_4 || value >= u32(s32(self->field_344.field_8.address - addressOf(child_4)) >> 2)) {
            callVirtual(object, 2);
            callVirtual(object, 2);
            return;
        }
        ::game::checked::checkIndex<4>(&self->field_344, value);
        ++value;
    }
}

// 877B00
void UnitTickableEntity_SetDamagedGfxLevel(UnitTickableEntity* self, s32 level) {
    if (self->field_358 != level) {
        exe::UnitInstance_SetModelGroupState(self, level);
        if (g_E188A8->field_1FE4 == 1) {
            SessionMessage sessionMessage{};
            exe::SessionMessage_ConstructBase(&sessionMessage, 86);
            sessionMessage.name = 0;
            sessionMessage.field_1A = 0;
            sessionMessage.field_4 = 1;
            sessionMessage.direction = 0;
            sessionMessage.vtable = kTable_SessionMessage86;
            sessionMessage.entries = level;
            exe::SessionOwner_BroadcastMessage(self, &sessionMessage, 0);
        }
    }
}

// 8782A0
Object_19* UnitTickableEntity_FindDamageSection(UnitTickableEntity* self, s32 arg1, s32 arg2) {
    auto* child_4 = self->field_344.field_4.get();
    auto* object = &self->field_344;
    ::game::checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
    for (;;) {
        auto* child_8 = object->field_8.get();
        ::game::checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
        ::game::checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (child_4 == child_8) return nullptr;
        ::game::checked::checkIterator(addressOf(object) != 0);
        ::game::checked::checkIterator(addressOf(child_4) < object->field_8.address);
        if (child_4->field_0->field_4 == arg1) {
            ::game::checked::checkIterator(addressOf(child_4) < object->field_8.address);
            if (child_4->field_0->field_8 == arg2) {
                ::game::checked::checkIterator(addressOf(child_4) < object->field_8.address);
                return child_4;
            }
        }
        ::game::checked::checkIterator(addressOf(child_4) < object->field_8.address);
        child_4 = advance(child_4, 4);
    }
}

// 878350
bool Entity_HandleMessageFallback(UnitTickableEntity* self, Object_23* message) {
    const s32 value = message->field_10 - 75;
    switch (value) {
    case 0: case 1: {
        return true;
    }
    case 11: {
        callVirtual(self, 109 /* SetDamagedGfxLevel */, {message->field_20});
        return true;
    }
    case 135: {
        exe::UnitInstance_SetHealthFromScale255(self, message->field_1C);
        return true;
    }
    default: {
        return false;
    }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::pendingRegistry::constructRaw8), "auto_scene", "PendingRegistry_ConstructRaw8", GAME_MEMBER(PendingRegistry_ConstructRaw8)},
    {EXE_ROW(fn::fixedStepCallbackRegistry::construct), "auto_scene", "FixedStepCallbackRegistry_Construct", GAME_MEMBER(FixedStepCallbackRegistry_Construct)},
    {EXE_ROW(fn::other::BSP_TickSubList_UnlinkNode), "auto_scene", "TickSubList_UnlinkNode", GAME_MEMBER(TickSubList_UnlinkNode)},
    {EXE_ROW(fn::scene::function_875180), "auto_scene", "function_875180", GAME_MEMBER(function_875180)},
    {EXE_ROW(fn::scene::function_875210), "auto_scene", "function_875210", GAME_MEMBER(function_875210)},
    {EXE_ROW(fn::scene::damage_singleton_reset), "auto_scene", "damage_singleton_reset", GAME_MEMBER(damage_singleton_reset)},
    {EXE_ROW(fn::other::BSP_FixedStepCallback_Register), "auto_scene", "FixedStepCallback_Register", GAME_MEMBER(FixedStepCallback_Register)},
    {EXE_ROW(fn::other::BSP_FixedStepCallback_Unregister), "auto_scene", "FixedStepCallback_Unregister", GAME_MEMBER(FixedStepCallback_Unregister)},
    {EXE_ROW(fn::other::BSP_UnitTickableEntity_WriteState), "auto_scene", "UnitTickableEntity_WriteState", GAME_MEMBER(UnitTickableEntity_WriteState)},
    {EXE_ROW(fn::other::BSP_UnitTickableEntity_SetDamagedGfxLevel), "auto_scene", "UnitTickableEntity_SetDamagedGfxLevel", GAME_MEMBER(UnitTickableEntity_SetDamagedGfxLevel)},
    {EXE_ROW(fn::failure::explosionNode), "auto_scene", "UnitTickableEntity_FindDamageSection", GAME_MEMBER(UnitTickableEntity_FindDamageSection)},
    {EXE_ROW(fn::other::BSP_Entity_HandleMessageFallback), "auto_scene", "Entity_HandleMessageFallback", GAME_MEMBER(Entity_HandleMessageFallback)},
};
extern "C" const x32::Fn k3a_00875A80 = GAME_MEMBER(FixedStepCallback_Register); extern "C" void k3_00875A80(x32::Cpu& c) { k3a_00875A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00875AE0 = GAME_MEMBER(FixedStepCallback_Unregister); extern "C" void k3_00875AE0(x32::Cpu& c) { k3a_00875AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008776E0 = GAME_MEMBER(UnitTickableEntity_WriteState); extern "C" void k3_008776E0(x32::Cpu& c) { k3a_008776E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008782A0 = GAME_MEMBER(UnitTickableEntity_FindDamageSection); extern "C" void k3_008782A0(x32::Cpu& c) { k3a_008782A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00878350 = GAME_MEMBER(Entity_HandleMessageFallback); extern "C" void k3_00878350(x32::Cpu& c) { k3a_00878350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00874E60 = GAME_MEMBER(TickSubList_UnlinkNode); extern "C" void k3_00874E60(x32::Cpu& c) { k3a_00874E60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
