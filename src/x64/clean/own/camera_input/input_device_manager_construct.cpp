// by hand: fix_scene, 15.12.2026; the judge: proven
#include "input_device_manager_construct_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_input_device_manager_construct {
namespace {
// A982D0
constexpr s32 kGamePads = 4;

InputDeviceManager* InputDeviceManager_Construct(InputDeviceManager* self) {
    exe::NativeInputBackendGroups_Construct(self);
    self->vtable = game::exe::var::rdata::rdata_D5B72C;
    self->directInput.address = 0;
    self->field_E8[0] = self->field_E8[1] = self->field_E8[2] = 0;
    const s32 instance = call<s32>(imported(game::exe::var::import::kernel32_GetModuleHandleA), 0, {0});
    self->field_F4 = 0;
    exe::DirectInput8Create(instance, 0x800, game::exe::var::rdata::rdata_D78D8C, &self->directInput, 0);
    callInterface(self->directInput.get(), 1 /* AddRef */, {});
    callInterface(self->directInput.get(), 4 /* EnumDevices */, {0, game::exe::fn::camera::BSP_InputDeviceManager_EnumDevicesCallbackA, self, 1});
    for (s32 i = 0; i < kGamePads; ++i) {
        auto* room = as<XInputDevice>(allocate(sizeof(XInputDevice)));
        exe::InputDeviceTable_AttachDevice(self, -1, room ? exe::XInputDevice_Construct(room, i) : 0);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_InputDeviceManager_Construct), "camera_input_input_device_manager_construct", "InputDeviceManager_Construct", GAME_MEMBER(InputDeviceManager_Construct)},
};
extern "C" const x32::Fn k3a_00A982D0 = GAME_MEMBER(InputDeviceManager_Construct); extern "C" void k3_00A982D0(x32::Cpu& c) { k3a_00A982D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
