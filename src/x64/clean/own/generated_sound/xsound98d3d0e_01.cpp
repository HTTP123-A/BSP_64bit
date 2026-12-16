// xsound98d3d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound98d3d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound98d3d0e {
namespace {
// 98D3D0
s32 HardwareInfo_SoundDeviceName() {
    return 0xf8a0e8;
}

// A77700
u8 StreamedDialogLogical_SetByte4E(StreamedDialogLogical* self, s32 value) {
    const s32 value2 = u8(value);
    self->field_4E = u8(value2);
    return u8(value2);
}

x32::Rep rows[] = {
    {0x98D3D0, "auto_sound", "HardwareInfo_SoundDeviceName", GAME_STDCALL(HardwareInfo_SoundDeviceName)},
    {0xA77700, "auto_sound", "StreamedDialogLogical_SetByte4E", GAME_MEMBER(StreamedDialogLogical_SetByte4E)},
};
extern "C" const x32::Fn k3a_0098D3D0 = GAME_STDCALL(HardwareInfo_SoundDeviceName); extern "C" void k3_0098D3D0(x32::Cpu& c) { k3a_0098D3D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
