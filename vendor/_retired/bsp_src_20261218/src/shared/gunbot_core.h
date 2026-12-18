// B8 GunBot core (08/12, session L; decompile repo docs/BOT_FIRE_TARGET.md). Portable C++17, no pointers into the exe.
// Auto target selector candidate score 0x9F5B70, keep-or-switch test 0x9F52F0, bot trigger debounce 0x8FEF40.
// (GunBot_InterceptSolution 0x901C20 / LeadAimTick 0x902920 belong to guns-cpp, MOD\migrate\guns.)
// Bit-exact with the exe bytes at PC24: harness_gunbot.py (Unicorn).
#pragma once
#include <stdint.h>

struct GbScoreIo {            // 0x9F5B70 (thiscall(searchState), entity* cand, RET 4)
    float ownerPos[3];        // [state+14h]+FCh
    float candPos[3];         // cand+FCh
    float range;              // state+10h
    float best;               // in/out: state+1Ch
    int32_t count;            // priority entries (state+4h..+8h, 8 bytes each), <= 32
    uint32_t matchMask;       // bit i: cand->IsKindOf(entry i kind)
    uint8_t kind6;            // cand->IsKindOf(6)
    uint8_t zone, zone2;      // 0x71C4F0(world, &cand+FCh); 0x811F50(cand, 0) (asked only when zone)
    uint8_t dead;             // cand+5Dh
    uint8_t weaponOk;         // 0x9F59F0(state, owner, cand)
    uint8_t attackFlag;       // *0x9F5860(...)
    uint8_t accepted;         // out: state+18h = cand, +1Ch = best, +20h = attackFlag
    uint8_t askedZone2;       // out: 0x811F50 called
    uint8_t askedWeapon;      // out: 0x9F59F0 called
    uint8_t flag;             // out: state+20h when accepted
    uint8_t pad[2];
};
struct GbTriggerIo {          // 0x8FEF40 (thiscall(bot), char want, float dt, RET 8)
    float timer;              // bot+5Ch
    uint8_t req;              // bot+59h
    uint8_t committed;        // bot+58h (pushed to gun->vtable[1E8h])
    uint8_t pad[2];
};

extern "C" {
void gb_score(GbScoreIo* io);
uint8_t gb_better(float score, float retained);      // 0x9F52F0 (stdcall, RET 8) -> eax
void gb_trigger(GbTriggerIo* io, uint8_t want, float dt);
// PC53 variants (claude2 ai_replace 08/12, x87 CW 027F): ST chains in double, float at the asm's dword stores.
// gb_score_pc53: only 0x42B2F0 (y*y + x*x + z*z kept in ST) differs; the score fsubrp and the CRT sqrt are one rounding each.
// gb_better_pc53: r * (double)0.8f is exact in 53 bits. gb_trigger has single float ops only: same bits (alias).
void gb_score_pc53(GbScoreIo* io);
uint8_t gb_better_pc53(float score, float retained);
void gb_trigger_pc53(GbTriggerIo* io, uint8_t want, float dt);
// C1 readers (world_readers 14/12): the score in two halves. gb_dist = the only part that reads positions (0x42B2F0 length + sqrt),
// gb_score_dist = everything else with that distance given; gb_score == gb_score_dist(io, gb_dist(io->ownerPos, io->candPos)).
float gb_dist(const float* ownerPos, const float* candPos, int pc53);
void gb_score_dist(GbScoreIo* io, float dist);               // io->ownerPos / candPos not read; same for PC24 and PC53
}
