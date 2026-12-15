// xnetworka42960e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka42960e {
#pragma pack(push, 1)
struct XLiveVoice;
struct XLiveSession;
struct XLiveSystem;
struct XLiveStatsBlock;
struct VoiceChangeMessage;
struct XLiveTaskStubPair;

struct XLiveVoice {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveVoice) == 0x4);
struct XLiveSession {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveSession) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
    float field_88;
    u8 unknown_8C[0xDC];
    u32 field_168;
    u8 unknown_16C[0x1AA6];
    u8 items_1C12[18];
    XLiveVoice field_1C24;
    u8 unknown_1C28[0x100];
    s32 field_1D28;
    u8 unknown_1D2C[0x36C];
    XLiveSession field_2098;
};
static_assert(sizeof(XLiveSystem) == 0x209C);
struct XLiveStatsBlock {
    u8 unknown_0[0x64];
    u32 field_64;
    u8 unknown_68[0xC];
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(XLiveStatsBlock) == 0x78);
struct VoiceChangeMessage {
    s32 base;
    s32 field_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 unknown_19[0x7];
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(VoiceChangeMessage) == 0x28);
struct XLiveTaskStubPair {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(XLiveTaskStubPair) == 0x8);
#pragma pack(pop)
}
