// native_input.h - keyboard, mouse and controllers of the native Linux player through SDL2 (plan step P2), in the form the game reads them.
// The Windows x64 player (src/x64/imports/imp_live.cpp + imp_input.cpp) hands the exe's DirectInput 8 and XInput 1.3 calls:
//   device 0 (GUID_SysKeyboard): 256 bytes, byte DIK_x = 0x80 while the key is down (DIK = PC scan code set 1, +0x80 for the E0 keys)
//   device 1 (GUID_SysMouse):    DIMOUSESTATE2 = lX, lY, lZ (movement and wheel since the last call, wheel 120 a notch) + 8 button bytes
//   XInputGetState(i):           XINPUT_STATE (16 bytes), ERROR_DEVICE_NOT_CONNECTED (1167) for an empty slot
// Here the same three answers come from SDL2 events instead of Raw Input / XInput, with the same latches (a tap between two polls is not
// lost) and the same rule that keys count only while the window is in front. The SDL events are read from their raw bytes (SDL 2.0.x ABI,
// stable since 2.0.0): big has the SDL2 library but no headers.
// The boot (plan B1) points the guest's DirectInput GetDeviceState / XInputGetState at take() / padGet(); the snapshot frames never poll input.
// NATIVE_INPUT_PLANT=key: a fault put in on purpose (SDL's W gives DIK_Q); input_test must FAIL on it.
#pragma once
#include <cstdint>

namespace native::input {
constexpr uint32_t kNotConnected = 1167;                                   // ERROR_DEVICE_NOT_CONNECTED
uint32_t dikOf(int sdlScancode);                                           // 0 = no DirectInput key
int buttonOf(int sdlMouseButton);                                          // DIMOUSESTATE2 button index, -1 = none
bool feedSdlEvent(const void* event);                                      // one SDL_Event (56 bytes); true = it was input
void focus(bool inFront);                                                  // the window gained / lost the keyboard focus
bool take(int device, void* out, uint32_t bytes);                          // DirectInput GetDeviceState; false = window not in front
uint32_t padGet(uint32_t slot, void* xinputState);                         // XInputGetState
int events();                                                              // input events taken so far
using PadOpen = void* (*)(int deviceIndex);                                // SDL_GameControllerOpen (the platform sets it; null in tests)
void setPadOpen(PadOpen f, int (*instanceOf)(void* controller));
// rumble (L5): XInputSetState(slot, XINPUT_VIBRATION) -> RumbleFn(controller, low motor, high motor) = SDL_GameControllerRumble (the platform sets it; tests set a recorder).
// A window that loses the focus stops the motors (0, 0), as a pad in the background reaches nobody.
using RumbleFn = void (*)(void* controller, uint16_t low, uint16_t high);
void setRumble(RumbleFn f);
uint32_t padSet(uint32_t slot, const void* xinputVibration);              // XInputSetState; 1167 for an empty slot
void padEnable(bool on);
void hold(bool on);                                                        // true: keys, mouse and pads reach nobody (xlive profile screen, as imp_live.cpp hold)
}  // namespace native::input
