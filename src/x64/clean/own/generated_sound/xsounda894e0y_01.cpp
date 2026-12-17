// xsounda894e0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda894e0y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda894e0y {
namespace {
// A894E0
void SoundEvent_CreateAndStart(SoundEvent* self) {
    auto* eventGroups = g_F8BBD8->eventGroups.get();
    s32 value_64 = self->sample->field_64;
    if (value_64 == 0) value_64 = game::exe::var::data::data_F8BBEF;
    auto* p = &self->handle;
    if (callVirtual<s32>(eventGroups, 18, {eventGroups, value_64, 2, p}) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    const s32 result = exe::function_C2DFA4(*p);
    auto* soundSystem = g_F8BBD8.get();
    if (result != 43) {
        self->field_68 = soundSystem->field_140;
        return;
    }
    exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    self->field_68 = g_F8BBD8->field_140;
}

// A8A480
// to polish: block left with break
void SpatialSoundChannel_Update(SpatialSoundChannel* self, s32 extra, float x1, Object_6* object) {
    if (self->stopped != 0) return;
    exe::SoundInstance_AdvanceFade(self, x1);
    const float holdTime = self->holdTime;
    if (holdTime > 0.0f) {
        const float x = holdTime - x1;
        self->holdTime = x;
        if (0.0f >= x) self->held = 0;
    }
    auto* soundSystem = g_F8BBD8.get();
    if (self->handle == 0) {
        exe::SoundChannel_CreatePaused(self);
        self->field_7C = soundSystem->field_140;
    }
    ++self->updates;
    Object_7 local{};
    local.field_0 = self->speed;
    local.field_4 = self->velocity68;
    local.field_8 = self->field_64;
    local.field_C.field_0 = object->field_50 - local.field_0;
    local.field_10 = object->field_54 - local.field_4;
    local.field_14 = object->field_58 - local.field_8;
    const float length2 = exe::Vector3f_Length(&local.field_C);
    const s32 selectDistanceBand = exe::SoundSystem_SelectDistanceBand(g_F8BBD8, length2);
    if (selectDistanceBand != self->dsp80) {
        self->dsp80 = selectDistanceBand;
        self->flag50 = exe::SoundSystem_FindDistanceType(g_F8BBD8, self->flag50, selectDistanceBand);
    }
    do {
        const s32 typeListenerGroup = exe::SoundSystem_GetTypeListenerGroup(g_F8BBD8, extra, self->flag50);
        if (typeListenerGroup != self->field_7C) {
            float x2{};
            if (typeListenerGroup == 0) {
                if (0.0f == self->volume24) {
                    self->field_7C = typeListenerGroup;
                    break;
                }
                x2 = 0.0f;
            }
            else {
                exe::function_C2DF4A(self->handle, typeListenerGroup);
                self->field_7C = typeListenerGroup;
                if (1.0f == self->volume24) {
                    self->field_7C = typeListenerGroup;
                    break;
                }
                x2 = 1.0f;
            }
            self->changed = 1;
            self->volume24 = x2;
            self->field_7C = typeListenerGroup;
        }
    } while (false);
    if (self->changed != 0) {
        const float x3 = self->sample->data->field_20 * self->pitch;
        exe::function_C2DE48(self->handle, x3);
        const float mixedVolume = exe::SoundInstance_GetMixedVolume(self);
        exe::function_C2DE42(self->handle, mixedVolume);
        auto* options = exe::SoundSample_GetOptions(self->sample);
        if (*options == 1) {
            exe::function_C2DE3C(self->handle, self->level);
            if (self->level != 1.0f) {
                const float mixedVolume2 = exe::SoundInstance_GetMixedVolume(self);
                const float x4 = mixedVolume2 * g_F8BBD8->field_4;
                exe::function_C2DDF4(self->handle, x4, x4, x4, x4, 0, 0, 0, 0);
            }
        }
        self->changed = 0;
    }
    if (self->moved != 0) {
        const s32 spatialDirty74 = self->spatialDirty74;
        const s32 distanceBand78 = self->distanceBand78;
        local.field_C.field_0 = floatOf(self->position);
        const s32 speed = bitsOf(self->speed);
        local.field_10 = floatOf(spatialDirty74);
        const s32 velocity68 = bitsOf(self->velocity68);
        local.field_14 = floatOf(distanceBand78);
        const s32 value_64 = bitsOf(self->field_64);
        local.field_0 = floatOf(speed);
        local.field_4 = floatOf(velocity68);
        local.field_8 = floatOf(value_64);
        exe::function_C2DF44(self->handle, &local, &local.field_C);
        self->moved = 0;
    }
    const bool yes = self->paused != 0 || self->soundClass->field_C != 0;
    const u32 held = self->held;
    exe::function_C2DE36(self->handle, (held & 0xFFFFFF00u) | (u8(held) | yes));
    self->wasSilent = self->silent;
    self->silent = !callVirtual<bool>(self, 5 /* IsNonvirtual */);
}

// ---- functions whose arguments come in registers
void enter_A8A480(Cpu& c) { enterPrivate(c, 2, [&] { return SpatialSoundChannel_Update(incoming<SpatialSoundChannel*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<float>(c, 0), incomingArgument<Object_6*>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundEvent_CreateAndStart), "auto_sound", "SoundEvent_CreateAndStart", GAME_MEMBER(SoundEvent_CreateAndStart)},
    {s32(game::exe::fn::sound::BSP_SpatialSoundChannel_Update), "auto_sound", "SpatialSoundChannel_Update", enter_A8A480},
};
extern "C" const x32::Fn k3a_00A894E0 = GAME_MEMBER(SoundEvent_CreateAndStart); extern "C" void k3_00A894E0(x32::Cpu& c) { k3a_00A894E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
