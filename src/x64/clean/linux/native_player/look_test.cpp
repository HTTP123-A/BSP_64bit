// look_test.cpp - a window of imports/linux/user_sdl alone (no game), full screen on its monitor with the mouse taken, as the game holds it in a mission; look_watch.py moves the mouse from outside.
//   look_test SECONDS [monitor]    prints the messages about the front the game would hear, and the mouse motion it gets (sum of |xrel|): the look must go on although the pointer does not move
#include "native_input.h"
#include "user_sdl.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
int main(int c, char** v) {
    usr::Options o; o.vulkan = false; o.pads = false; o.monitor = c > 2 ? std::atoi(v[2]) : 0; std::string why;
    if (!usr::init(o, why)) { std::printf("LOOKTEST FAIL %s\n", why.c_str()); return 2; }
    std::printf("%s\n", usr::monitorText().c_str());
    usr::showCursor(false); usr::clip(true); usr::registerClass("look", 1, 0);
    const uint32_t h = usr::createWindow("look", "Battlestations Pacific", usr::WS_CAPTION_, 0, 0, 0, 1280, 720, 0, 0); usr::setLong(h, -16, 0x80000000u); usr::setPos(h, 0, 0, usr::metric(0), usr::metric(1), true, true); usr::show(h, true);   // the exe's order
    const auto t0 = std::chrono::steady_clock::now(); const auto sec = [&] { return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count(); };
    int front = 0; long long moved = 0; bool last = true;
    while (sec() < std::atof(v[1])) {
        usr::Msg m; while (usr::peek(m, 0, 0, 0, true)) if (m.msg == usr::WM_ACTIVATEAPP_) { ++front; std::printf("%7.3f front %u\n", sec(), m.wp); }
        int32_t di[5] = {}; native::input::take(1, di, 20); moved += std::abs(di[0]) + std::abs(di[1]);
        const auto g = usr::grab(); if (g.applied != last) std::printf("%7.3f grab %d\n", sec(), last = g.applied);
        std::fflush(stdout); std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
    const auto z = usr::screenSizes(); std::printf("sizes: mode %dx%d desk %dx%d draw %dx%d\n", z.modeW, z.modeH, z.deskW, z.deskH, z.drawW, z.drawH);
    if (const char* e = std::getenv("LOOK_SIZES")) { char o[96]; std::snprintf(o, sizeof o, "%dx%d %dx%d %dx%d", z.modeW, z.modeH, z.deskW, z.deskH, z.drawW, z.drawH); std::printf("SIZES %s\n", std::strcmp(o, e) ? "FAIL" : "PASS"); }   // expected: mode desk draw
    std::printf("LOOKTEST end: front messages %d, motion %lld\n", front, moved); usr::shutdown(); return 0;
}
