// screenshot_key.cpp - the screenshot key (branch shotkey, 23.12). Module "screenshot_key", with [screenshot] on=1 (default 1). Goes round 737A50
// Application_RunFrame (every frame, in menus and in a mission) and, when the input action IC_SCREENSHOT went down in that frame, asks the renderer for a
// picture of the finished frame: ring::screenshot() = one note record, nothing else is done on the game's thread. The renderer (renderer/src/host_dx11,
// namespace shot) copies the frame after the post-process and before any overlay into a staging texture, and a worker thread encodes and writes the PNG
// (Windows: Documents\My Games\BSP\Screenshots, Linux: ~/.local/share/bsp/screenshots; BSP_<date>_<time>.png), then shows "Screenshot saved" over the
// swap chain for two seconds. The same code runs on the Windows host and the Linux player: the action is a row of Inputs.lua (IG_ALWAYS, default Print
// Screen = KC_SYSRQ) and of the Controls menu, rebindable (tools/keys/keys_patch.py ROWS; the number 111 here is the one it gives the row, which
// tools/keys/keys_patch.py check compares). No Lua, no file access and no wait on this thread.
#include "menu.h"
#include "../../../d3d9/ring.h"

namespace x32 { void glog(const char* format, ...); Fn wrap_fn(u32 va, Fn f); }
namespace ultra { int IniInt(const char*, const char*, int); }

namespace menu::screenshot_key {
namespace {
constexpr u32 kAction = 111;                         // keys_patch.py IC_SCREENSHOT (Print Screen)
bool pressed(u32 action) { return (call<u32>(exe::fn::input::actionPressed, 0, {action}) & 0xFF) != 0; }
x32::Fn g_next = nullptr;
void around(x32::Cpu& c) {
    g_next(c);
    const x32::Cpu keep = c;                          // the frame function's registers come back as they were
    static u32 last = ~0u;                            // a second call in one frame does not ask twice
    const u32 frame = x32::ring::frame();
    if (frame != last && pressed(kAction)) {
        last = frame;
        if (x32::ring::screenshot()) x32::glog("screenshot_key: asked the renderer for the frame after %u", frame);
        else { static bool said; if (!said) { said = true; x32::glog("screenshot_key: no renderer in this process, no picture"); } }
    }
    c = keep;
}
}  // namespace
}  // namespace menu::screenshot_key

namespace x32 {
void screenshot_key_install() {
    using namespace menu::screenshot_key;
    if (!ultra::IniInt("screenshot", "on", 1)) { glog("screenshot_key: off ([screenshot] on=0)"); return; }
    using ::game::exe::fn::render::Application_RunFrame;                     // the frame function (exe.tsv)
    const Fn f = wrap_fn(Application_RunFrame, &around);
    if (f && f != &around) { g_next = f; glog("screenshot_key: frame function %08X wrapped (Print Screen = screenshot, Controls row \"Screenshot\")", Application_RunFrame); return; }
    if (f) wrap_fn(Application_RunFrame, f);
    glog("screenshot_key: no frame function at %08X to wrap", Application_RunFrame);
}
}  // namespace x32
