// xeffectsbbdd70_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbbdd70_calls.h"

namespace game::xeffectsbbdd70 {
namespace {
// BBDD70
float Atmosphere_GetWindSpeed(Atmosphere* self) {
    return self->field_38;
}

// BBE2B0
s32 CloudInstance_GetRuntimeTypeToken() {
    return g_1090910;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::Atmosphere_GetWindSpeed), "lanec_effects", "Atmosphere_GetWindSpeed", GAME_MEMBER(Atmosphere_GetWindSpeed)},
    {EXE_ROW(fn::effects::CloudInstance_GetRuntimeTypeToken), "lanec_effects", "CloudInstance_GetRuntimeTypeToken", GAME_STDCALL(CloudInstance_GetRuntimeTypeToken)},
};
const bool installed = install(rows);
}  // namespace
}
