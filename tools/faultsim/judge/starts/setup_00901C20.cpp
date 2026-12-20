#include "setup.h"
// crit5_1219: GunBot_InterceptSolution (00901C20, hot row, 3/30 branches made-up): __fastcall(ecx = gun position*, edx = target entity) (speed, own velocity*, out*, out_d*).
// Made-up targets are pool objects whose position / angular velocity words are random bit patterns (NaN, huge), the velocity callee (slot +34) writes nothing and the game timing
// singleton (getSingleton 424C40: +758, +75C) is a made-up object: the quadratic never gets a real discriminant (half of the cases die at 41DDB0 with a null).
// Here: a target at a plain place, refreshed (+C8 set), with a velocity written by slot +34 (slot +5C = the made-up kind test), a small angular velocity now and then,
// a gun position and an own velocity, speeds below and above 2 (the stand-still branch), and a timing object with two small floats.
SETUP(0x00901C20) {
    const u32 p = empty(12), tgt = object(0x1000), ov = empty(12), out = empty(12), outd = empty(4), timing = empty(0x800);
    auto F = [&](float s) { return s * (random(2001) - 1000) / 1000.0f; };
    for (u32 i = 0; i < 3; ++i) { set(p + 4 * i, F(500.0f)); set(ov + 4 * i, random(2) ? 0.0f : F(20.0f)); }
    setByte(tgt + 0xC8, 1); set(tgt + 0xFC, F(2000.0f)); set(tgt + 0x100, F(500.0f)); set(tgt + 0x104, F(2000.0f));
    const bool spin = random(3) == 0; for (u32 i = 0; i < 3; ++i) set(tgt + 0xAF8 + 4 * i, spin ? F(1.0f) : 0.0f);
    const float vmul = random(4) == 0 ? 0.0f : 30.0f; for (u32 i = 0; i < 3; ++i) fill(slot(0x34), 1, 4 * i, fb(F(vmul)));
    set(timing + 0x758, 0.01f * random(100)); set(timing + 0x75C, 0.01f * random(100)); set(0xF8753C, timing);
    c.ecx = p; c.edx = tgt; arg(1) = fb(random(4) == 0 ? 1.5f : 2.0f + random(30000) / 100.0f); arg(2) = ov; arg(3) = out; arg(4) = outd;
}
