// xsounda818d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda818d0e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsounda818d0e {
namespace {
// A818D0
bool SoundSample_HasResourceWord08_Provisional(SoundSample* self) {
    return self->data->field_8 != 0;
}

// A818E0
s32 SoundSample_GetFmodSound(SoundSample* self) {
    return self->data->field_10;
}

// A82720
void SoundResource_LoadEventProject_Provisional(SoundResource* self) {
    Object_4 local{};
    exe::function_C2DDEE(&local.field_4, 0);
    s32 value_18 = self->field_18;
    auto* child_48 = g_F8BBD8->field_48.get();
    if (value_18 == 0) value_18 = game::exe::var::data::data_F8BBEC;
    if (callVirtual<s32>(child_48, 9, {child_48, value_18, 0, &self->field_8}) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    exe::function_C2DDEE(&local, 0);
    s32 value_182 = self->field_18;
    if (value_182 == 0) value_182 = game::exe::var::data::data_F8BBEC;
    exe::function_4254B0(value_182, kText_SOUND_EVENT_s_mem_d, value_182, local.field_0 - local.field_4);
    self->field_28 = local.field_0 - local.field_4;
}

// A82AE0
// to polish: 17 places without a name
SoundSampleDescriptor* SoundSampleDescriptor_Copy(SoundSampleDescriptor* self, Object_9* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    auto* object2 = as<Object_10>(object->items_3C);
    self->field_8 = at<float>(object2, -52);
    self->field_C = at<float>(object2, -48);
    self->field_10 = at<float>(object2, -44);
    self->field_14 = at<u8>(object2, -40);
    self->field_15 = at<u8>(object2, -39);
    self->field_16 = at<u8>(object2, -38);
    self->field_18 = at<float>(object2, -36);
    self->field_1C = at<float>(object2, -32);
    self->field_20 = at<u8>(object2, -28);
    self->field_21 = at<u8>(object2, -27);
    self->field_22 = at<u8>(object2, -26);
    self->field_24 = at<s32>(object2, -24);
    self->field_28 = at<s32>(object2, -20);
    self->field_2C = at<float>(object2, -16);
    self->field_30 = at<float>(object2, -12);
    self->field_34 = at<float>(object2, -8);
    self->field_38 = at<u8>(object2, -4);
    exe::SoundSampleParameters_Assign(&self->field_3C, object2);
    return self;
}

// A82B70
void SoundSampleCache_RemoveByPointer(SoundSampleCache* self, s32 arg1) {
    auto* object = &self->field_4;
    Object_13 local{};
    local.field_4.address = self->field_4.field_4->field_0.address;
    local.field_0.address = addressOf(object);
    auto* child_0 = object;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(addressOf(child_0), addressOf(object));
        if (local.field_4.get() == child_4) return;
        checked::checkIteratorNode(addressOf(child_0), local.field_4.address);
        if (local.field_4->field_14 == arg1) {
            callVirtual(self, 2, {&local});
            return;
        }
        exe::STL_SoundSampleTree_IncrementCheckedIterator(&local);
        child_0 = local.field_0.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundSample_HasResourceWord08_Provisional), "auto_sound", "SoundSample_HasResourceWord08_Provisional", GAME_MEMBER(SoundSample_HasResourceWord08_Provisional)},
    {EXE_ROW(fn::sound::SoundSample_GetFmodSound), "auto_sound", "SoundSample_GetFmodSound", GAME_MEMBER(SoundSample_GetFmodSound)},
    {EXE_ROW(fn::sound::SoundResource_LoadEventProject_Provisional), "auto_sound", "SoundResource_LoadEventProject_Provisional", GAME_MEMBER(SoundResource_LoadEventProject_Provisional)},
    {EXE_ROW(fn::sound::SoundSampleDescriptor_Copy), "auto_sound", "SoundSampleDescriptor_Copy", GAME_MEMBER(SoundSampleDescriptor_Copy)},
    {EXE_ROW(fn::sound::BSP_SoundSampleCache_RemoveByPointer), "auto_sound", "SoundSampleCache_RemoveByPointer", GAME_MEMBER(SoundSampleCache_RemoveByPointer)},
};
extern "C" const x32::Fn k3a_00A82B70 = GAME_MEMBER(SoundSampleCache_RemoveByPointer); extern "C" void k3_00A82B70(x32::Cpu& c) { k3a_00A82B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A818D0 = GAME_MEMBER(SoundSample_HasResourceWord08_Provisional); extern "C" void k3_00A818D0(x32::Cpu& c) { k3a_00A818D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
