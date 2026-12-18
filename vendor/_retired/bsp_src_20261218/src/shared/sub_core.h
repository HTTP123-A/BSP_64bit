// A2 submarine core (08/12, session L; spec MOD\migrate\ai\A2_SUB_SPEC.md). Portable C++17, no pointers into the exe.
#pragma once
#include <stdint.h>

struct SubAirIo {             // 0x855250 (thiscall(unit), float dt, RET 4)
    float band1, hullY, air;  // unit+1204h, unit+100h, unit+127Ch
    float runout, reload;     // class+838h AirRunOutTime, class+83Ch AirReloadTime
    float warn, need, enough; // settings+4B8h (0.35), +4BCh (0.16), +4C0h (0.5)
    uint8_t needAir, unlimited, dead;   // unit+1281h, unit+1280h, unit+5Dh
    uint8_t critical, low, destroy;     // out: 0x9771E0 called, 0x977050 called, vtable[70h](1) called
};
struct SubCrushIo {           // 0x8551C0 (thiscall(unit), float dt, RET 4)
    float acc, hullY;         // unit+1284h, unit+100h
    float depth, dmgPerS;     // settings+4B0h (70), +4ACh (9)
    uint8_t damaged, report;  // out: vtable[1ACh](damage) called, 0x977370 called
    float damage;             // out: the argument passed
};

struct SubDiveIo {            // 0x936DC0 (thiscall(controller), float dt, RET 4) after the hydraulics call 0x9329C0
    float lin[3], ang[3];     // in/out: own body linear / angular velocity (0xC31F40 / 0xC31F20 of [ctrl+2Ch])
    float m[9];               // own body rotation (0xC32000): row0 = m[0..2], row1 = m[3..5], row2 = m[6..8]
    float lin2[3], m2[3];     // body [unit+1018h]+2Ch: linear velocity and rotation row2 (forward speed)
    float speedRef;           // 0x80FC30(unit)
    float bands[4];           // unit+1200h..+120Ch
    float hullY, seabed;      // unit+100h, unit+123Ch
    float cls510, cls514;     // class+510h, +514h (either > 0 keeps the band when air is needed)
    float upSpeed, downSpeed, stopTime, accel;   // class+830h, +834h, +82Ch, +824h
    float plane1240, plane1244;                  // unit+1240h, +1244h
    float sink, sink1274;     // in/out: unit+1270h, +1274h
    float pitch;              // in/out: ctrl+398h
    float ring844, ring848;   // out: unit+844h/+848h at ring slot [unit+97Ch]
    int32_t band;             // unit+1268h, 0..3
    uint8_t needAir, needAirFn, dead, seabedOn;  // unit+1281h, 0x8522C0(unit), unit+5Dh, unit+740h path (0x927F10 or class 8)
    uint8_t flag1278, flag126C;                  // in/out: unit+1278h, +126Ch
    uint8_t pad[2];
};

extern "C" {
void sub_air(SubAirIo* io, float dt);
void sub_crush(SubCrushIo* io, float dt);
void sub_dive(SubDiveIo* io, float dt);
float sub_curve419010(float a, float b, float c, float d, float x);
// PC53 variants (x87 CW 027F, game worker threads): same laws, ST chains in double, float at the asm's dword stores.
// sub_crush has only single float ops between stores, so it is the same at PC24 and PC53 (no _pc53 variant).
void sub_air_pc53(SubAirIo* io, float dt);
void sub_dive_pc53(SubDiveIo* io, float dt);
float sub_curve419010_pc53(float a, float b, float c, float d, float x);
}
