// xscenebf3da0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf3da0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebf3da0e {
namespace {
// BF3DA0
void PhysicalPendingQueue_Reserve(PhysicalPendingQueue* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 56);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 56;
        PhysicalReadRequest* physicalReadRequest = pointer<PhysicalReadRequest>(value + new_);
        if (physicalReadRequest) exe::PhysicalReadRequest_CopyConstruct(physicalReadRequest, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::PhysicalReadRequest_DestroyNames(self->field_0 + j * 56);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// BF3ED0
void PhysicalPendingQueue_Resize(PhysicalPendingQueue* self, s32 arg1) {
    if (arg1 > self->field_8) exe::PhysicalPendingQueue_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 56;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_3* object = pointer<Object_3>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_10 = 0;
                object->field_18 = 0;
                object->field_1C = 0;
                object->field_20 = 0;
                object->field_24 = 0;
                object->field_28 = 0;
                object->field_2C = 0;
                object->field_30 = 0;
            }
            value += 56;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        exe::PhysicalReadRequest_DestroyNames(self->field_0 + self->field_4 * 56);
    }
    self->field_4 = arg1;
}

// BF41C0
void PhysicalReadQueue_Append(PhysicalReadQueue* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::PhysicalPendingQueue_Reserve(self, value);
    }
    PhysicalReadRequest* physicalReadRequest = pointer<PhysicalReadRequest>(self->field_0 + self->field_4 * 56);
    if (physicalReadRequest) exe::PhysicalReadRequest_CopyConstruct(physicalReadRequest, arg1);
    ++self->field_4;
}

// BF4240
void PhysicalPendingQueue_Erase(PhysicalPendingQueue* self, s32 i) {
    s32 value = i * 56;
    for (; i < self->field_4 - 1; ++i) {
        PhysicalPendingRecord* physicalPendingRecord = pointer<PhysicalPendingRecord>(self->field_0 + value);
        exe::PhysicalPendingRecord_Assign(physicalPendingRecord, &physicalPendingRecord->field_38);
        value += 56;
    }
    exe::PhysicalReadRequest_DestroyNames(self->field_0 + self->field_4 * 56 - 56);
    --self->field_4;
}

// BF42A0
Object_6* PhysicalStreamPool_GetSingleton() {
    auto* object_6 = g_109DC28.get();
    if (object_6) return object_6;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_109DC28) {
        auto* allocate2 = as<Object_6>(allocate(16u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_4 = 0;
            allocate2->field_8 = 0;
            allocate2->field_C = 0;
            allocate2->field_0 = kTable_PhysicalStreamPool;
        }
        g_109DC28.address = addressOf(allocate2);
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_109DC28);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* object_62 = g_109DC28.get();
    return object_62;
}

// BF4370
PhysicalStreamPool* PhysicalStreamPool_DeletingDestructor(PhysicalStreamPool* self, s32 extra, u32 arg1) {
    g_109DC28.address = 0;
    self->physical = kText_A;
    exe::PhysicalStreamPool_DestroySlots(advance(self, 4), extra);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// BF4C70
void PhysicalDirectory_Destroy(PhysicalDirectory* self) {
    self->field_0 = kTable_PhysicalDirectory;
    auto* child_4 = self->field_2C.field_4.get();
    auto* object = &self->field_2C;
    u32 local[2]{};
    exe::NativePhysicalIndex_EraseRange(object, local, object, child_4->field_0, object, child_4);
    exe::free_BF65AC(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->field_20.destroy();
    auto* physicalPendingQueue = &self->field_14;
    exe::PhysicalPendingQueue_Resize(physicalPendingQueue, 0);
    exe::free(physicalPendingQueue->field_0);
    exe::FileProviderBase_Destroy(self);
}

// BF4D30
PhysicalDirectory* NativePhysicalProvider_Construct(PhysicalDirectory* self, Object_14* object, s32 arg2) {
    exe::FileProviderBase_Construct(self, object);
    self->field_0 = kTable_PhysicalDirectory;
    self->field_14.field_0 = 0;
    self->field_14.field_4 = 0;
    self->field_14.field_8 = 0;
    self->field_20.length = 0;
    self->field_20.characters.address = 0;
    self->field_28 = u8(arg2);
    auto* object2 = &self->field_2C;
    auto* allocate20 = exe::RawTreeNode_Allocate20();
    object2->field_4.address = addressOf(allocate20);
    allocate20->field_1D = 1;
    auto* child_4 = object2->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object2->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object2->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object2->field_8 = 0;
    exe::function_4254B0(child_43, kText_cPhysicalDirectoryX86_exit);
    return self;
}

// BF4DD0
PhysicalDirectory* NativePhysicalProvider_DeletingDestroy(PhysicalDirectory* self, u32 arg1) {
    exe::PhysicalDirectory_Destroy(self);
    if (arg1 & 1) exe::PhysicalProviderPool_ReturnSlot(game::exe::var::physicalProviderPool::pool, self);
    return self;
}

// BF4DF0
PhysicalDirectory* PhysicalDirectoryFactory_Create(Object_14* object, String* string) {
    const s32 value_0 = object->field_0;
    if (value_0 != 0 && at<u8>(object->field_4, value_0 + -1) == 92) {
        if (!exe::NativeString_EqualsCStringInsensitive(string, kText_persistent_data)) {
            auto* acquireSlot = exe::PhysicalProviderPool_AcquireSlot(game::exe::var::physicalProviderPool::pool);
            if (acquireSlot) return exe::NativePhysicalProvider_Construct(acquireSlot, object, 0);
        }
        else {
            auto* acquireSlot2 = exe::PhysicalProviderPool_AcquireSlot(game::exe::var::physicalProviderPool::pool);
            if (acquireSlot2) return exe::NativePhysicalProvider_Construct(acquireSlot2, object, 1);
        }
    }
    return nullptr;
}

// BF4F20
s32 PhysicalStream_Seek(PhysicalStream* self, s32 distanceLow, s32 distanceHigh, s32 origin) {
    return call<s32>(imported(kImport_SetFilePointerEx), 0, {self->physical, distanceLow, distanceHigh, &self->adoptedSubstreams, origin});
}

// BF4F40
u64 PhysicalStream_GetPosition(PhysicalStream* self) {
    return self->adoptedSubstreams;
}

// ---- functions whose arguments come in registers
void enter_BF4370(Cpu& c) { enterPrivate(c, 1, [&] { return PhysicalStreamPool_DeletingDestructor(incoming<PhysicalStreamPool*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_PhysicalPendingQueue_Reserve), "auto_scene", "PhysicalPendingQueue_Reserve", GAME_MEMBER(PhysicalPendingQueue_Reserve)},
    {EXE_ROW(fn::physicalPendingQueue::resize), "auto_scene", "PhysicalPendingQueue_Resize", GAME_MEMBER(PhysicalPendingQueue_Resize)},
    {EXE_ROW(fn::scene::PhysicalReadQueue_Append), "auto_scene", "PhysicalReadQueue_Append", GAME_MEMBER(PhysicalReadQueue_Append)},
    {EXE_ROW(fn::scene::PhysicalPendingQueue_Erase), "auto_scene", "PhysicalPendingQueue_Erase", GAME_MEMBER(PhysicalPendingQueue_Erase)},
    {EXE_ROW(fn::scene::PhysicalStreamPool_GetSingleton), "auto_scene", "PhysicalStreamPool_GetSingleton", GAME_STDCALL(PhysicalStreamPool_GetSingleton)},
    {s32(game::exe::fn::files::BSP_PhysicalStreamPool_DeletingDestructor), "auto_scene", "PhysicalStreamPool_DeletingDestructor", enter_BF4370},
    {EXE_ROW(fn::other::BSP_PhysicalDirectory_Destroy), "auto_scene", "PhysicalDirectory_Destroy", GAME_MEMBER(PhysicalDirectory_Destroy)},
    {EXE_ROW(fn::other::BSP_NativePhysicalProvider_Construct), "auto_scene", "NativePhysicalProvider_Construct", GAME_MEMBER(NativePhysicalProvider_Construct)},
    {EXE_ROW(fn::scene::NativePhysicalProvider_DeletingDestroy), "auto_scene", "NativePhysicalProvider_DeletingDestroy", GAME_MEMBER(NativePhysicalProvider_DeletingDestroy)},
    {EXE_ROW(fn::scene::PhysicalDirectoryFactory_Create), "auto_scene", "PhysicalDirectoryFactory_Create", GAME_STDCALL(PhysicalDirectoryFactory_Create)},
    {EXE_ROW(fn::scene::PhysicalStream_Seek), "auto_scene", "PhysicalStream_Seek", GAME_MEMBER(PhysicalStream_Seek)},
    {EXE_ROW(fn::scene::PhysicalStream_GetPosition), "auto_scene", "PhysicalStream_GetPosition", GAME_MEMBER(PhysicalStream_GetPosition)},
};
extern "C" const x32::Fn k3a_00BF3DA0 = GAME_MEMBER(PhysicalPendingQueue_Reserve); extern "C" void k3_00BF3DA0(x32::Cpu& c) { k3a_00BF3DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF3ED0 = GAME_MEMBER(PhysicalPendingQueue_Resize); extern "C" void k3_00BF3ED0(x32::Cpu& c) { k3a_00BF3ED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF4C70 = GAME_MEMBER(PhysicalDirectory_Destroy); extern "C" void k3_00BF4C70(x32::Cpu& c) { k3a_00BF4C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF4D30 = GAME_MEMBER(NativePhysicalProvider_Construct); extern "C" void k3_00BF4D30(x32::Cpu& c) { k3a_00BF4D30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
