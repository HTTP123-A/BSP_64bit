// xsounda7e630y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7e630y_calls.h"

namespace game::xsounda7e630y {
namespace {
// A828B0
// to polish: 3 places without a name
void SoundSample_ReadEventParameters(SoundSample* self) {
    auto* child_48 = g_F8BBD8->field_48.get();
    s32 value_64 = self->field_64;
    if (value_64 == 0) value_64 = game::exe::var::data::data_F8BBEC;
    Object_16 local{};
    if (callInterface<s32>(child_48, 18, {value_64, 4, &local.field_4}) == 43) {
        exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    }
    local.field_0 = 0;
    if (exe::function_C2DF7A(local.field_4, &local) == 43) exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
    auto* soundSampleParameters = &self->field_44;
    exe::SoundSampleParameters_Reserve(soundSampleParameters, local.field_0);
    if (local.field_0 > 0) {
        s32 value = 0;
        s32 value2 = 0;
        for (;;) {
            const s32 value3 = value + 1;
            exe::SoundSampleParameters_Resize(soundSampleParameters, value3);
            if (exe::function_C2DF74(local.field_4, value, &local.field_8) == 43) {
                exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
            }
            const s32 value4 = addressOf(advance(soundSampleParameters->field_0.get(), value2));
            if (exe::function_C2DF6E(local.field_8, value4 + 4, value4 + 8) == 43) {
                exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
            }
            if (exe::function_C2DF68(local.field_8, &local.field_C, advance(soundSampleParameters->field_0.get(), value2 + 12)) == 43) {
                exe::SoundSystem_SampleFmodMemoryStats(kText_Out_of_sounjd_memory);
            }
            at<s32>(soundSampleParameters->field_0, value2) = value;
            value2 += 16;
            if (value3 >= local.field_0) break;
            value = value3;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundSample_ReadEventParameters), "auto_sound", "SoundSample_ReadEventParameters", GAME_MEMBER(SoundSample_ReadEventParameters)},
};
const bool installed = install(rows);
}  // namespace
}
