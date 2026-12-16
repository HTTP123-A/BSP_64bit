// xsounda7a460e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda7a460e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda7a460e {
namespace {
// A7A460
void SoundSystem_SampleFmodMemoryStats(u32) {
    u32 local{};
    u32 local2{};
    exe::function_C2DDEE(&local2, &local);
}

// A7A480
void function_A7A480(SoundManager* self) {
    if (self->field_50 == 0) {
        self->field_50 = 1;
        exe::SoundManager_DirtyClassEntries(self, 65535);
    }
}

// A7A4A0
void function_A7A4A0(SoundManager* self) {
    if (self->field_50 != 0) {
        self->field_50 = 0;
        exe::SoundManager_DirtyClassEntries(self, 65535);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::BSP_SoundSystem_SampleFmodMemoryStats), "auto_sound", "SoundSystem_SampleFmodMemoryStats", GAME_STDCALL(SoundSystem_SampleFmodMemoryStats)},
    {EXE_ROW(fn::sound::fn_A7A480), "auto_sound", "function_A7A480", GAME_MEMBER(function_A7A480)},
    {EXE_ROW(fn::sound::fn_A7A4A0), "auto_sound", "function_A7A4A0", GAME_MEMBER(function_A7A4A0)},
};
extern "C" const x32::Fn k3a_00A7A460 = GAME_STDCALL(SoundSystem_SampleFmodMemoryStats); extern "C" void k3_00A7A460(x32::Cpu& c) { k3a_00A7A460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7A480 = GAME_MEMBER(function_A7A480); extern "C" void k3_00A7A480(x32::Cpu& c) { k3a_00A7A480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7A4A0 = GAME_MEMBER(function_A7A4A0); extern "C" void k3_00A7A4A0(x32::Cpu& c) { k3a_00A7A4A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
