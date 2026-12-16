// xshared4bfa40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4bfa40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared4bfa40e {
namespace {
// 4BFA40
FrameJobOwner* FrameJobOwner_Construct(FrameJobOwner* self) {
    self->field_0 = kTable_FrameJobOwner;
    auto* frameJobPool = &self->field_4;
    exe::FrameJobPool_Construct(frameJobPool, -1);
    frameJobPool->field_0 = kTable_FrameJobOwner_;
    self->field_0 = kTable_FrameJobOwner__;
    return self;
}

// 4BFAB0
bool FrameJobPool_IsDispatching(FrameJobOwner* self) {
    return self->field_18 > 0;
}

// 4BFAC0
s32 FrameJobOwner_SecondaryScalarAdjustor(FrameJobOwner* self, s32 arg1) {
    return exe::CG_scalar_deleting_dtor(advance(self, -4), arg1);
}

// 4BFAD0
void FrameJobOwner_Destroy(FrameJobOwner* self) {
    auto* frameJobPool = !self ? nullptr : &self->field_4;
    exe::FrameJobPool_Destroy(frameJobPool);
    g_109CF08 = 0;
    self->field_0 = kText_A;
}

// 4C2D40
ObserverSlot* ObserverSlot_Construct(ObserverSlot* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 1;
    self->vtable = kTable_ObserverHandleDerived;
    return self;
}

// 4C4890
MissionEntityLock* CG_scalar_deleting_dtor(MissionEntityLock* self, u32 arg1) {
    self->field_0 = kTable_MissionEntityLock;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F878FC = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4C5EF0
void ProfilerScope_End(ProfilerScope* self) {
    auto* instance = exe::Profiler_GetInstance(self);
    exe::Profiler_EndCounter(instance, self->field_0);
}

// 4C6260
SessionMessageRoot* function_4C6260(SessionMessageRoot* self, u32 arg1) {
    self->slots = kText_bL;
    if (self->release == 3) exe::function_4C0FD0(&self->field_1C);
    exe::function_4C1F70(&self->field_1C);
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4C6880
s32 function_4C6880(MissionEntityLock* self) {
    auto* get = exe::MissionEntityLock_Get(self);
    return get->field_4;
}

// 4C7F10
Object_11* NativeStringSet_Find(Object_10* self, Object_11* object, s32 arg2) {
    const s32 result = exe::function_4C2140(self, arg2);
    Object_12 local{};
    local.field_4 = result;
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_12 local2{};
    Object_12* object2{};
    if (result != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, result + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->field_0.address = object2->field_0.address;
    object->field_4 = value_42;
    return object;
}

// 4C7F80
Record14* Record14_Clear(Record14* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0.0f;
    self->field_10 = 0.0f;
    return self;
}

// 4C8B30
Object_14* function_4C8B30(Object_14* self) {
    self->field_4 = exe::PooledStringList_AllocateSentinel();
    self->field_8 = 0;
    return self;
}

x32::Rep rows[] = {
    {0x4BFA40, "auto_mixed", "FrameJobOwner_Construct", GAME_MEMBER(FrameJobOwner_Construct)},
    {0x4BFAB0, "auto_mixed", "FrameJobPool_IsDispatching", GAME_MEMBER(FrameJobPool_IsDispatching)},
    {0x4BFAC0, "auto_mixed", "FrameJobOwner_SecondaryScalarAdjustor", GAME_MEMBER(FrameJobOwner_SecondaryScalarAdjustor)},
    {0x4BFAD0, "auto_mixed", "FrameJobOwner_Destroy", GAME_MEMBER(FrameJobOwner_Destroy)},
    {0x4C2D40, "auto_mixed", "ObserverSlot_Construct", GAME_MEMBER(ObserverSlot_Construct)},
    {0x4C4890, "auto_mixed", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {0x4C5EF0, "auto_mixed", "ProfilerScope_End", GAME_MEMBER(ProfilerScope_End)},
    {0x4C6260, "auto_mixed", "function_4C6260", GAME_MEMBER(function_4C6260)},
    {0x4C6880, "auto_mixed", "function_4C6880", GAME_MEMBER(function_4C6880)},
    {0x4C7F10, "auto_mixed", "NativeStringSet_Find", GAME_MEMBER(NativeStringSet_Find)},
    {0x4C7F80, "auto_mixed", "Record14_Clear", GAME_MEMBER(Record14_Clear)},
    {0x4C8B30, "auto_mixed", "function_4C8B30", GAME_MEMBER(function_4C8B30)},
};
extern "C" const x32::Fn k3a_004C7F10 = GAME_MEMBER(NativeStringSet_Find); extern "C" void k3_004C7F10(x32::Cpu& c) { k3a_004C7F10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
