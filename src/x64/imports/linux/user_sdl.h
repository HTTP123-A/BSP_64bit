// user_sdl.h - user32 on SDL2 for the native Linux player (plan L5 / M3). The guest's window is an SDL window; the message loop is fed by SDL events.
// Host-neutral on purpose: no Windows header, no guest memory. imports/linux/imp_user32_sdl.inc (the IMP entry points) only converts guest
// words to these calls, so the whole behaviour can be unit tested without the guest runtime (clean/linux/native_player/input_test.cpp).
//   windows    handles are small numbers (0x10000 + 4 n) that the guest keeps as HWND; usr::sdlWindow(h) = the SDL_Window* (the d3d9 facade's swap chain, L4)
//   messages   one queue (the guest's main thread): WM_KEYDOWN/UP/SYSKEY*, WM_CHAR (text input and, from translate(), Enter/Back/Tab/Esc), WM_MOUSEMOVE,
//              buttons, WM_MOUSEWHEEL, WM_ACTIVATE/ACTIVATEAPP/SETFOCUS/KILLFOCUS, WM_SIZE/MOVE, WM_CLOSE, WM_QUIT (postQuit). Same wParam/lParam as Windows.
//   cursor     ShowCursor count; the mouse is grabbed (and relative) while the window is in front, the cursor is hidden and the clip is on
//              (clip = the rule of imports/mouse_clip_core.h: the game hides the cursor -> it must not leave the window). Focus lost: keys up, grab released.
//   keys       GetKeyState bytes, the same DIK/VK numbers as the Windows player; DirectInput itself is native::input (native_input.h)
//   rumble     XInputSetState -> SDL_GameControllerRumble (native::input::setRumble)
// SDL2 is loaded at run time (libSDL2-2.0.so.0, no headers on big), ABI of SDL 2.0.x.
// Plants (env NATIVE_INPUT_PLANT, a fault put in on purpose that input_test must catch): key (native_input.cpp: W gives DIK_Q), text (typed text
// gives no WM_CHAR), grab (focus loss keeps the grab), keyup (focus loss keeps the keys down in GetKeyState), keyname (GetKeyNameText gives SDL names),
// layout (key names of the US layout only), full (the window is only moved and sized), steal (SetFocus takes the front from another program), ime (text input always on), monitor (the window's place without the corner of the chosen monitor),
// pin (the desktop's pointer runs free behind the picture, as in L20.13d: look_watch.py), sizes (screenSizes gives SDL's words),
// keylost (Win went down, its key-up never came: the mouse stays free; look_watch.py --away).
#pragma once
#include <cstdint>
#include <string>

namespace usr {
// Windows message numbers and style bits used here
enum : uint32_t {
    WM_SIZE_ = 0x05, WM_ACTIVATE_ = 0x06, WM_SETFOCUS_ = 0x07, WM_KILLFOCUS_ = 0x08, WM_CLOSE_ = 0x10, WM_QUIT_ = 0x12, WM_SHOWWINDOW_ = 0x18, WM_ACTIVATEAPP_ = 0x1C,
    WM_MOVE_ = 0x03, WM_KEYDOWN_ = 0x100, WM_KEYUP_ = 0x101, WM_CHAR_ = 0x102, WM_SYSKEYDOWN_ = 0x104, WM_SYSKEYUP_ = 0x105,
    WM_MOUSEMOVE_ = 0x200, WM_LBUTTONDOWN_ = 0x201, WM_LBUTTONUP_ = 0x202, WM_RBUTTONDOWN_ = 0x204, WM_RBUTTONUP_ = 0x205, WM_MBUTTONDOWN_ = 0x207, WM_MBUTTONUP_ = 0x208,
    WM_MOUSEWHEEL_ = 0x20A, WM_XBUTTONDOWN_ = 0x20B, WM_XBUTTONUP_ = 0x20C,
    PM_REMOVE_ = 1, WS_VISIBLE_ = 0x10000000, WS_CAPTION_ = 0x00C00000,
};
struct Msg { uint32_t hwnd, msg, wp, lp, time; int32_t x, y; };   // = G_MSG of imp_user32.cpp (28 bytes, the guest's MSG)
static_assert(sizeof(Msg) == 28);
struct Options { bool vulkan = true, pads = true, hidden = false; int monitor = 0; };   // monitor: live.ini monitor=, SDL's number (0 = the main one); a number that is not there = 0. vulkan: windows get SDL_WINDOW_VULKAN (the swap chain of L4); tests: false. pads, hidden: live.ini pad= and window=0
constexpr uint32_t kDesktop = 0x10;                                // GetDesktopWindow

bool init(const Options& o, std::string& why);                    // SDL_Init(video + game controller); false + why when SDL2 or the display is missing
void shutdown();
std::string monitorText();                                        // "monitor 0 of 2: DP-0 5120x2880 at 2400,643; the others: 1 DP-2 2400x3840 at 0,0" (log)
// The sizes behind the picture. mode = what the monitor is sent (its physical pixels), desk = what the desktop shows there, draw = the window's picture. With GNOME's fractional scaling they
// differ (the owner's: 3840x2160, 5120x2880, 5120x2880: the desktop scales the picture down once more). Turned monitors: width and height as seen. 0 = not known.
struct ScreenSizes { int modeW = 0, modeH = 0, deskW = 0, deskH = 0, drawW = 0, drawH = 0; };
ScreenSizes screenSizes();
const char* lastError();                                          // SDL_GetError() (" (...)"), for a failed window
const char* driver();                                             // "x11", "wayland", ... (log line)

// ---- classes and windows (guest words are passed through untouched: proc = the guest's WNDPROC address)
void registerClass(const std::string& name, uint32_t proc, uint32_t style);
uint32_t createWindow(const std::string& cls, const std::string& title, uint32_t style, uint32_t exStyle, int x, int y, int w, int h, uint32_t parent, uint32_t param);   // 0 = failed
void destroyWindow(uint32_t h);
bool isWindow(uint32_t h);
uint32_t procOf(uint32_t h);
bool show(uint32_t h, bool on);                                   // returns the old state; the guest hears WM_SHOWWINDOW/ACTIVATEAPP/ACTIVATE/SETFOCUS/SIZE/MOVE for a first show
void setPos(uint32_t h, int x, int y, int w, int h2, bool move, bool size);   // a window without a frame that covers the screen gets SDL's full screen state
void cover(uint32_t h);                                           // a full screen device: over the whole screen until the exe gives the window a frame or a windowed place
bool getRect(uint32_t h, int32_t* rect4, bool client);            // left, top, right, bottom; kDesktop = the screen; false = no such window
uint32_t getLong(uint32_t h, int index);                          // GWL_WNDPROC -4, GWL_HINSTANCE -6, GWL_STYLE -16, GWL_EXSTYLE -20, GWLP_USERDATA -21
uint32_t setLong(uint32_t h, int index, uint32_t value);          // returns the old value
void* sdlWindow(uint32_t h);                                      // SDL_Window*, for the swap chain
uint32_t focus();                                                 // GetFocus / GetActiveWindow
uint32_t setFocus(uint32_t h);                                    // returns the old focus
int  metric(int index);                                           // GetSystemMetrics (screen size from SDL, the rest fixed)

// ---- messages
void pump();                                                      // reads every SDL event waiting (also feeds native::input) and queues the messages
bool peek(Msg& out, uint32_t hwnd, uint32_t min, uint32_t max, bool remove);
void post(uint32_t hwnd, uint32_t msg, uint32_t wp, uint32_t lp);
void postQuit(int code);
void translate(const Msg& m);                                     // TranslateMessage: a WM_KEYDOWN of Enter / Back / Tab / Esc queues its WM_CHAR
size_t queued();
void textMode(bool on);                                           // the exe has a text field open. Off: no text input, so an input method (ibus, fcitx: Vietnamese, Chinese) cannot swallow the letters the game is steered with
void textOwn(bool on);                                            // the same for a screen of ours the exe knows nothing of: the name of a profile (imp_xlive.cpp)
bool textActive();

// ---- cursor and mouse
int  showCursor(bool on);                                         // the count, as ShowCursor
void clip(bool on);                                               // the exe or the host's clip rule wants the mouse kept in the window
struct Grab { bool wanted; bool applied; bool relative; bool cursorHidden; bool held = false; };   // held: the desktop's own pointer is kept in the middle of the window (X11: x11_desk.h)
Grab grab();                                                      // wanted = in front && clip && hidden; applied = what SDL was told last
// ---- keys
uint8_t keyState(int vk);                                         // bit 0x80 down, bit 1 toggled (Caps / Num / Scroll)
int32_t keyStateShort(int vk);                                    // GetKeyState: the same as Windows' SHORT: down = below 0 (the exe tests the sign, 0x68C685)
uint32_t vkOf(int sdlScancode);                                   // 0 = none
std::string keyName(uint32_t lparam);                             // GetKeyNameTextA
// ---- pads
uint32_t padSet(uint32_t slot, const void* vibration);            // XInputSetState (native::input::padSet)
// ---- test helpers
bool pushEvent(const void* sdlEvent56);                           // SDL_PushEvent
int  scancodeFromName(const char* name);                          // SDL_GetScancodeFromName
void setKeymap(int (*keyOfScancode)(int));                        // another layout than SDL's (null = SDL_GetKeyFromScancode)
}  // namespace usr
