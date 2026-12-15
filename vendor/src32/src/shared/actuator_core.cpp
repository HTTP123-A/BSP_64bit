// copied by L from MOD\migrate\anim (bit-exact harness there); edit there, not here.
// B9 animation/actuator core (08/12, session L, sprint S0). BSP_ActuatorChannel_Step 0x7DE1E0 (thiscall(channel), float dt, RET 4),
// written from the exe disassembly (MOD\migrate\anim\README.md). Channel: +1 target byte (1 = toward 1.0, 0 = toward 0.0),
// +4 position 0..1, +8 moving byte, +0Ch speed (per second), +18h time stamp = the simulation clock [0xF876A4].
// x87 PC24 in the exe: speed*dir*dt is two single-rounded multiplies, then one add -> plain float arithmetic gives the same bits.
#include "actuator_core.h"

void act_channel_step(ActChannelIo* io, float dt) {
    const float pos = io->pos;
    // ucomiss + "test ah,44h; jp": the jp is taken unless pos equals the constant exactly (ordered)
    if ((pos == 1.0f && io->target) || (pos == 0.0f && !io->target)) {
        io->moving = 0;                                  // at the end it is heading to: stop, nothing else written
        return;
    }
    io->moving = 1;
    const float dir = io->target ? 1.0f : -1.0f;
    const float step = io->speed * dir * dt;             // fld speed; fmul dir; fmul dt; fstp float
    float p = step + pos;                                // fld step; fadd pos; fstp [ch+4]
    if (0.0f > p) p = 0.0f;                              // comiss 0, p; jbe (0 <= p or NaN) skips
    else if (p > 1.0f) p = 1.0f;                         // comiss p, 1; jbe skips
    io->pos = p;
    io->stamp = io->clock;                               // [ch+18h] = [0xF876A4]
}

// PC53 (claude2 replace_act_sensor 09/12/2026; proof: MOD\agents\claude2\replace_act_sensor\tools\act_sensor_selftest.cpp runs the
// exe bytes of 0x7DE1E0 at CW 027F). x87 PC53 rounds each result to a 53-bit significand with the extended exponent: all
// values here (float * float * 1, float + float) stay inside the double normal range, so that is exactly a double operation;
// fstp m32 is then one more rounding to float (denormals included), the conversion below.
void act_channel_step_pc53(ActChannelIo* io, float dt) {
    const float pos = io->pos;
    if ((pos == 1.0f && io->target) || (pos == 0.0f && !io->target)) {
        io->moving = 0;
        return;
    }
    io->moving = 1;
    const double dir = io->target ? 1.0 : -1.0;
    const float step = static_cast<float>(static_cast<double>(io->speed) * dir * static_cast<double>(dt));   // fmul ; fmul ; fstp
    float p = static_cast<float>(static_cast<double>(step) + static_cast<double>(pos));                      // fadd ; fstp [ch+4]
    if (0.0f > p) p = 0.0f;
    else if (p > 1.0f) p = 1.0f;
    io->pos = p;
    io->stamp = io->clock;
}
