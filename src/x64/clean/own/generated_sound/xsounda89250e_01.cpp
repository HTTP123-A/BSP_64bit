// xsounda89250e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda89250e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda89250e {
namespace {
// A89250
float SoundEvent_MaxGroupAudibility(SoundEvent* self, s32 arg1) {
    float local2{};
    local2 = floatOf(arg1);
    const s32 local22 = bitsOf(local2);
    Object_2 local{};
    local.field_4 = 0.0f;
    local.field_0 = 0;
    exe::function_C2DF38(local22, &local);
    s32 value_0 = local.field_0;
    while (value_0 > 0) {
        const s32 value = value_0 - 1;
        local.field_0 = value;
        exe::function_C2DF32(local22, value, &local.field_8);
        local2 = exe::SoundEvent_MaxGroupAudibility(self, local.field_8);
        if (!(local.field_4 > local2)) local.field_4 = local2;
        value_0 = local.field_0;
    }
    local.field_0 = 0;
    exe::function_C2DF2C(local22, &local);
    s32 value_02 = local.field_0;
    while (value_02 > 0) {
        const s32 value2 = value_02 - 1;
        local2 = 0.0f;
        local.field_0 = value2;
        exe::function_C2DF26(local22, value2, &local.field_8);
        exe::function_C2DE1E(local.field_8, &local2);
        if (!(local.field_4 > local2)) local.field_4 = local2;
        value_02 = local.field_0;
    }
    return local.field_4;
}

// A89390
void SoundEventQueryLock_DestructBase(SoundEventQueryLock* self) {
    g_F8BBDC = 0;
    self->nativeVtable00 = kText_A;
}

// A89460
SoundEventQueryLock* SoundEventQueryLock_Construct(SoundEventQueryLock* self) {
    self->nativeVtable00 = kTable_SoundEventQueryLock;
    self->field_4.field_0 = exe::CriticalSection_Create();
    return self;
}

// A89600
void SoundEvent_Update(SoundEvent* self, float x1, u32) {
    if (self->stopped != 0) return;
    exe::SoundInstance_AdvanceFade(self, x1);
    const float holdTime = self->holdTime;
    if (holdTime > 0.0f) {
        const float x = holdTime - x1;
        self->holdTime = x;
        if (0.0f >= x) self->held = 0;
    }
    if (self->handle == 0) exe::SoundEvent_CreateAndStart(self);
    ++self->updates;
    if (self->changed != 0) {
        exe::function_C2DFB6(self->handle, self->pitch - 1.0f, 0);
        const float mixedVolume = exe::SoundInstance_GetMixedVolume(self);
        exe::function_C2DFB0(self->handle, mixedVolume);
        self->changed = 0;
    }
    exe::SoundEvent_UpdateParameters(self);
    const bool yes = self->paused != 0 || self->soundClass->field_C != 0;
    const u32 held = self->held;
    exe::function_C2DF98(self->handle, (held & 0xFFFFFF00u) | (u8(held) | yes));
}

// A899E0
void SoundEventParameters_Resize(SoundEventParameters* self, s32 arg1) {
    if (arg1 > self->field_8) exe::SoundEventParameters_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 12;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_7* object = pointer<Object_7>(self->field_0 + value);
            if (object) {
                object->field_4 = 0;
                object->field_8 = 0;
            }
            value += 12;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// A89B40
SoundEventQueryLock* SoundEventQueryLock_ScalarDeletingDestructor(SoundEventQueryLock* self, u32 arg1) {
    self->nativeVtable00 = kTable_SoundEventQueryLock;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F8BBDC = 0;
    self->nativeVtable00 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundEvent_MaxGroupAudibility), "auto_sound", "SoundEvent_MaxGroupAudibility", GAME_MEMBER(SoundEvent_MaxGroupAudibility)},
    {EXE_ROW(fn::sound::SoundEventQueryLock_DestructBase), "auto_sound", "SoundEventQueryLock_DestructBase", GAME_MEMBER(SoundEventQueryLock_DestructBase)},
    {EXE_ROW(fn::sound::SoundEventQueryLock_Construct), "auto_sound", "SoundEventQueryLock_Construct", GAME_MEMBER(SoundEventQueryLock_Construct)},
    {EXE_ROW(fn::sound::SoundEvent_Update), "auto_sound", "SoundEvent_Update", GAME_MEMBER(SoundEvent_Update)},
    {EXE_ROW(fn::sound::SoundEventParameters_Resize), "auto_sound", "SoundEventParameters_Resize", GAME_MEMBER(SoundEventParameters_Resize)},
    {EXE_ROW(fn::sound::SoundEventQueryLock_ScalarDeletingDestructor), "auto_sound", "SoundEventQueryLock_ScalarDeletingDestructor", GAME_MEMBER(SoundEventQueryLock_ScalarDeletingDestructor)},
};
extern "C" const x32::Fn k3a_00A89250 = GAME_MEMBER(SoundEvent_MaxGroupAudibility); extern "C" void k3_00A89250(x32::Cpu& c) { k3a_00A89250(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
