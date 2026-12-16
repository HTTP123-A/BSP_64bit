// xsounda8a2e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda8a2e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda8a2e0e {
namespace {
// A8A2E0
SpatialSoundChannel* SpatialSoundChannel_Construct(SpatialSoundChannel* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, float x5, float x6, float x7, float x8, float x9, float x10) {
    self->distanceBand78 = 0.0f;
    self->spatialDirty74 = 0.0f;
    self->position = 0.0f;
    self->speed = 0.0f;
    self->velocity68 = 0.0f;
    self->field_64 = 0.0f;
    self->position = self->speed;
    self->spatialDirty74 = self->velocity68;
    self->distanceBand78 = self->field_64;
    self->dsp80 = 0;
    exe::SoundChannel_Construct(self, arg1, arg2, arg3, arg4);
    self->vtable = kTable_SpatialSoundChannel;
    self->field_7C = 0;
    self->field_80 = 0;
    self->position = x8;
    self->spatialDirty74 = x9;
    self->distanceBand78 = x10;
    self->speed = x5;
    self->velocity68 = x6;
    self->field_64 = x7;
    self->moved = 1;
    return self;
}

// A8A3A0
Vec3* SpatialSoundChannel_GetPosition(SpatialSoundChannel* self, Vec3* to) {
    const float velocity68 = self->velocity68;
    const float x_64 = self->field_64;
    to->x = self->speed;
    to->y = velocity68;
    to->z = x_64;
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SpatialSoundChannel_Construct), "auto_sound", "SpatialSoundChannel_Construct", GAME_MEMBER(SpatialSoundChannel_Construct)},
    {EXE_ROW(fn::sound::SpatialSoundChannel_GetPosition), "auto_sound", "SpatialSoundChannel_GetPosition", GAME_MEMBER(SpatialSoundChannel_GetPosition)},
};
extern "C" const x32::Fn k3a_00A8A2E0 = GAME_MEMBER(SpatialSoundChannel_Construct); extern "C" void k3_00A8A2E0(x32::Cpu& c) { k3a_00A8A2E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
