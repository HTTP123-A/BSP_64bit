// live.h - the switches that turn the silent / hidden shims into real services. boot\live.ini (in the folder of boot.exe, lines key=number), every one 0 when absent:
//   window=1   the guest's window is really shown, gets the focus and all messages       input=1  keyboard and mouse (needs window=1: only the window in front is heard)
//   pad=1      controllers through the system's XInput                                   sound=1  the 64-bit mixer on the sound card; 2, 3 = the mixer without a sound card (tests)
//   posted=1   with window=0 only (hidden test runs): keys and mouse posted by a test driver to the window guest64_keys (imp_live.cpp)
//   films=1    the films (bink64.dll, films/film_play.h), their sound with sound=1; 2 = without sound         own_folders=1  saves and options in the overlay (user_folders\csidl_5), not in Documents
#pragma once
#include "../runtime/guest.h"
#include <windows.h>
struct ma_engine;
namespace x32 { int live(const char* key, int def); void window_cover(u32 hwnd); int screen_index(); float sound_peak(); ma_engine* sound_engine(); bool sound_record(const char* file); bool sound_stop(u32 ms = 1000); void films_stop(); }   // window_cover: full screen device, window=1 only (imp_user32.cpp); sound_peak: loudest sample mixed so far (tests)
// sound_stop: call once on every way out before the process ends: films, sound thread, mixer and device are closed in order, true = all done within ms. films_stop is part of it
namespace x32::input {
void window(HWND h);                                                    // the guest's main window is shown
void posted(HWND h);                                                    // window=0 posted=1 (hidden tests): keys and mouse posted to the message-only window guest64_keys
void feed(const void* rawinput, bool inFront);                          // one RAWINPUT (listener thread; tests)
bool take(int device, void* out, u32 bytes, bool inFront);              // DirectInput state: device 0 = 256 keys, 1 = DIMOUSESTATE2; movement since the last call
void hold(bool on);                                                     // true: keys, mouse and pads reach nobody in the game (xlive profile screen)
u32 pad_get(u32 i, void* state); u32 pad_set(u32 i, void* vibration); void pad_enable(bool on);
}
