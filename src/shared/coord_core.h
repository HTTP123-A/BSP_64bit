// A4 AI coordinator core (08/12, session L; MOD\migrate\ai\AI_MAP.md section 3). Portable C++17, no pointers into the exe.
// Engage test 0xA2C9F0, attack-order choice 0xA2CBD0, party gate 0x9FFE50. Bit-exact with the exe bytes at PC24:
// harness_coord.py (Unicorn).
#pragma once
#include <stdint.h>

struct CoordEngageIo {        // 0xA2C9F0 (thiscall(group), const float* targetPos, RET 4) -> al
    float lead[3];            // first member unit+FCh (0xA10C20), or the vector at 0xF87574 when the group is empty
    float target[3];          // the argument
    float tune1F0;            // tuning block (0xA371A0)+1F0h: engage radius
    float balance;            // in: what 0xA01230(&mid, side == 0) returns (only used when called)
    int32_t side;             // group+5638h
    uint8_t hasMembers;       // group+5644h != 0
    uint8_t result;           // out
    uint8_t called;           // out: 0xA01230 was called with mid / flag below
    uint8_t pad;
    float mid[3];             // out
    int32_t flag;             // out: side == 0
};
struct CoordAttackIo {        // 0xA2CBD0 (thiscall(group), group* target, float threshold, RET 8)
    float roll, threshold;    // in: 0xBD2F40(1) result (used only when rolled), the argument
    uint8_t hasMembers;       // group+5644h != 0
    uint8_t hasOrder;         // group+564Ch != 0 (old order deleted when replaced)
    uint8_t curKind6;         // order->vtable[8](6)
    uint8_t curSameTarget;    // order+1Ch == target
    uint8_t firstKind6;       // first member unit->vtable[5Ch](6)
    uint8_t engage;           // 0xA2C9F0(target lead pos) result (used only when evaluated)
    uint8_t choice;           // out: 0 keep, 1 CAUTIOUSATTACK (0xA109B0), 2 MOVETOATTACK (0xA10890)
    uint8_t evalEngage;       // out: 0xA2C9F0 was evaluated
    uint8_t rolled;           // out: 0xBD2F40 was called
    uint8_t pad[3];
};

extern "C" {
void coord_engage(CoordEngageIo* io);
void coord_attack(CoordAttackIo* io);
// 0x9FFE50 (thiscall(slot)) -> al. partyFn = 0x4B5510 on the party record (only when flag61C == 0 and flag1FE4 != 0, slot <= 7).
uint8_t coord_party_gate(uint8_t flag61C, uint32_t mode, uint32_t slot, uint32_t flag1FE4, uint8_t partyFn, uint8_t* calledFn);
}
