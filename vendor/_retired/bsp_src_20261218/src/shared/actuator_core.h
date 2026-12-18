// B9 actuator channel core (08/12, session L). Portable C++17.
#pragma once
#include <stdint.h>

struct ActChannelIo {
    uint8_t target, moving;   // channel +1, +8
    float pos, speed;         // +4, +0Ch
    float clock, stamp;       // in: the simulation clock [0xF876A4]; out: +18h (written only when it moved)
};

extern "C" void act_channel_step(ActChannelIo* io, float dt);
// x87 PC53 (CW 027F) version (claude2 replace_act_sensor 09/12): speed*dir*dt and step+pos rounded to double first, then to
// float on fstp, as the exe does at PC53. Bit-exact for every input except NaN operands meeting (the hook sends those to the exe).
extern "C" void act_channel_step_pc53(ActChannelIo* io, float dt);
