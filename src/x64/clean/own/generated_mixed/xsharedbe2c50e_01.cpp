// xsharedbe2c50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbe2c50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsharedbe2c50e {
namespace {
// BE2C50
FrameJobPool* FrameJobPoolBase_ScalarDelete(FrameJobPool* self, u32 arg1) {
    self->table = kTable_FrameJobPool;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BE2DA0
// to polish: 7 places without a name
void FrameJobPool_StopWorkers(FrameJobPool* self) {
    for (s32 i = 0; i < self->field_14; ++i) callVirtual(pointer<void>(at<s32>(self->field_10, i * 4)), 2);
    self->field_1C = 1;
    callVirtual(self, 2, {1});
    call(imported(kImport_WaitForMultipleObjects), 0, {self->field_14, self->field_4, 1, -1});
    for (s32 j = 0; j < self->field_14; ++j) {
        const s32 value = j * 4;
        call(imported(kImport_CloseHandle), 0, {self->field_4->items_0[j]});
        auto* child_C = self->field_C.get();
        Object_6* object = pointer<Object_6>(at<s32>(child_C, value));
        auto* p = as<s32>(&child_C->items_0[value]);
        if (object) {
            callVirtual(object, 0, {1});
            *p = 0;
        }
        auto* child_10 = self->field_10.get();
        Object_6* object2 = pointer<Object_6>(at<s32>(child_10, value));
        auto* p2 = as<s32>(&child_10->items_0[value]);
        if (object2) {
            callVirtual(object2, 0, {1});
            *p2 = 0;
        }
    }
    auto* child_C2 = self->field_C.get();
    if (child_C2) {
        exe::free_BF6989(child_C2);
        self->field_C.address = 0;
    }
    auto* child_102 = self->field_10.get();
    if (child_102) {
        exe::free_BF6989(child_102);
        self->field_10.address = 0;
    }
    auto* child_4 = self->field_4.get();
    if (child_4) {
        exe::free_BF6989(child_4);
        self->field_4.address = 0;
    }
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free_BF6989(value_8);
        self->field_8 = 0;
    }
}

// BE2EA0
// to polish: 6 places without a name, block left with break
void FrameJobPool_WorkerMain(FrameJobOwner* self) {
    s32 global_CE2220{};
    s32 value{};
    do {
        exe::RandomThreads_RegisterCurrent();
        const s32 result = call<s32>(imported(kImport_GetCurrentThreadId), 0);
        if (self->field_14 <= 0) {
            value = -1;
        }
        else {
            value = 0;
            bool leave = false;
            do {
                if (self->field_8.get()[value] == result) {
                    leave = true;
                    break;
                }
                ++value;
            } while (value < self->field_14);
            if (leave) {
                global_CE2220 = g_CE2220;
                break;
            }
            value = -1;
        }
        global_CE2220 = g_CE2220;
    } while (false);
    for (;;) {
        callVirtual(self->field_C.get()[value].get(), 2);
        callVirtual(self->field_C.get()[value].get(), 3);
        if (self->field_1C != 0) {
            callVirtual(self->field_10.get()[value].get(), 1);
            exe::RandomThreads_UnregisterCurrent();
            return;
        }
        void* p = &self->field_20;
        s32 result2 = call<s32>(u32(global_CE2220), 0, {p});
        while (result2 >= 0) {
            callVirtual(pointer<void>(at<s32>(self, result2 * 8 + 36)), 0, {at<s32>(self, result2 * 8 + 40)});
            at<s32>(self, result2 * 8 + 36) = 0;
            at<s32>(self, result2 * 8 + 40) = 0;
            result2 = call<s32>(u32(global_CE2220), 0, {p});
        }
        call(imported(kImport_InterlockedIncrement), 0, {p});
        callVirtual(self->field_10.get()[value].get(), 1);
    }
}

// BE3040
FrameJobPool* FrameJobPool_Construct(FrameJobPool* self, s32 processorEnvironment) {
    self->table = kTable_FrameJobPool_;
    self->field_4.address = 0;
    self->field_8 = 0;
    self->field_10.address = 0;
    auto* object = &self->field_24;
    s32 value = 9999;
    for (;;) {
        object->field_0 = 0;
        object->field_4 = 0;
        object = advance(object, 8);
        const s32 value2 = value - 1;
        if (value - 1 < 0) break;
        value = value2;
    }
    if (processorEnvironment == -1) processorEnvironment = exe::FrameJobPool_ReadProcessorEnvironment();
    exe::FrameJobPool_CreateWorkers(self, processorEnvironment);
    return self;
}

// BE30C0
void FrameJobPool_Destroy(FrameJobPool* self) {
    self->table = kTable_FrameJobPool_;
    exe::FrameJobPool_StopWorkers(self);
    self->table = kTable_FrameJobPool;
}

// BE3110
// to polish: 6 places without a name
void FrameJobPool_WakeWorkers(FrameJobPool* self) {
    for (s32 i = 0; i < self->field_14; ++i) {
        callVirtual(pointer<void>(at<s32>(self->field_10, i * 4)), 3);
        callVirtual(pointer<void>(at<s32>(self->field_C, i * 4)), 1);
    }
}

// BE31E0
FrameJobPool* FrameJobPool_ScalarDelete(FrameJobPool* self, u32 arg1) {
    self->table = kTable_FrameJobPool_;
    exe::FrameJobPool_StopWorkers(self);
    self->table = kTable_FrameJobPool;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BE8210
void DebugFeatureOwner_ResetBase(DebugFeatureOwner* self) {
    g_109DB70 = 0;
    self->field_0 = kText_A;
}

// BE8230
void DebugFeatureLock_ResetBase(DebugFeatureLock* self) {
    g_109DB74 = 0;
    self->field_0 = kText_A;
}

// BE94F0
DebugFeatureOwner* DebugFeatureOwner_ConstructEmpty(DebugFeatureOwner* self) {
    self->field_0 = kTable_DebugFeatureOwner;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    exe::NativeString_Assign(&self->field_10, s32(game::exe::var::strings::empty));
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    return self;
}

// BEA780
void TypeInfo_InitializeRoot(TypeInfo* self) {
    if (g_109DB80 != 0) return;
    g_109DB80 = 1;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(self);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    self->id = value_4;
    self->rootId = kText_cRoot;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::FrameJobPoolBase_ScalarDelete), "auto_mixed", "FrameJobPoolBase_ScalarDelete", GAME_MEMBER(FrameJobPoolBase_ScalarDelete)},
    {EXE_ROW(fn::app::BSP_FrameJobPool_StopWorkers), "auto_mixed", "FrameJobPool_StopWorkers", GAME_MEMBER(FrameJobPool_StopWorkers)},
    {EXE_ROW(fn::mixed::FrameJobPool_WorkerMain), "auto_mixed", "FrameJobPool_WorkerMain", GAME_MEMBER(FrameJobPool_WorkerMain)},
    {EXE_ROW(fn::app::BSP_FrameJobPool_Construct), "auto_mixed", "FrameJobPool_Construct", GAME_MEMBER(FrameJobPool_Construct)},
    {EXE_ROW(fn::app::BSP_FrameJobPool_Destroy), "auto_mixed", "FrameJobPool_Destroy", GAME_MEMBER(FrameJobPool_Destroy)},
    {EXE_ROW(fn::ocean::BSP_FrameJobPool_WakeWorkers), "auto_mixed", "FrameJobPool_WakeWorkers", GAME_MEMBER(FrameJobPool_WakeWorkers)},
    {EXE_ROW(fn::mixed::FrameJobPool_ScalarDelete), "auto_mixed", "FrameJobPool_ScalarDelete", GAME_MEMBER(FrameJobPool_ScalarDelete)},
    {EXE_ROW(fn::mixed::DebugFeatureOwner_ResetBase), "auto_mixed", "DebugFeatureOwner_ResetBase", GAME_MEMBER(DebugFeatureOwner_ResetBase)},
    {EXE_ROW(fn::mixed::DebugFeatureLock_ResetBase), "auto_mixed", "DebugFeatureLock_ResetBase", GAME_MEMBER(DebugFeatureLock_ResetBase)},
    {EXE_ROW(fn::mixed::DebugFeatureOwner_ConstructEmpty), "auto_mixed", "DebugFeatureOwner_ConstructEmpty", GAME_MEMBER(DebugFeatureOwner_ConstructEmpty)},
    {EXE_ROW(fn::scene::rootType), "auto_mixed", "TypeInfo_InitializeRoot", GAME_MEMBER(TypeInfo_InitializeRoot)},
};
extern "C" const x32::Fn k3a_00BE3110 = GAME_MEMBER(FrameJobPool_WakeWorkers); extern "C" void k3_00BE3110(x32::Cpu& c) { k3a_00BE3110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE2DA0 = GAME_MEMBER(FrameJobPool_StopWorkers); extern "C" void k3_00BE2DA0(x32::Cpu& c) { k3a_00BE2DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE3040 = GAME_MEMBER(FrameJobPool_Construct); extern "C" void k3_00BE3040(x32::Cpu& c) { k3a_00BE3040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE30C0 = GAME_MEMBER(FrameJobPool_Destroy); extern "C" void k3_00BE30C0(x32::Cpu& c) { k3a_00BE30C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEA780 = GAME_MEMBER(TypeInfo_InitializeRoot); extern "C" void k3_00BEA780(x32::Cpu& c) { k3a_00BEA780(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
