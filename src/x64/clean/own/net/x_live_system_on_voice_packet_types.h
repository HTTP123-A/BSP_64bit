#pragma once
#include "../auto/auto_support.h"

namespace game::net_x_live_system_on_voice_packet {
#pragma pack(push, 1)
struct XLiveVoice;
struct XLiveSystem;
struct VoicePacket;
struct Session;
struct MenuManager;

struct XLiveVoice {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XLiveVoice) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0x84];
    u8 field_84;
    u8 unknown_85[0x1B9F];
    XLiveVoice field_1C24;
    u8 unknown_1C28[0x100];
    s32 field_1D28;
    u8 unknown_1D2C[0x208];
    float field_1F34;
    u8 unknown_1F38[0x2D8];
    Ref<Session> field_2210;
};
static_assert(sizeof(XLiveSystem) == 0x2214);
struct Xuid { u32 low, high; };
constexpr s32 VOICE_FRAME = 10;                                           // bytes of one frame of coded voice
struct VoicePacket {
    u32 xuidLow, xuidHigh;                                                // who speaks
    u8 unknown_8[0x4];
    Ref<u8> first, last;                                                  // the coded voice
};
static_assert(sizeof(VoicePacket) == 0x14);
struct Session {
    u8 unknown_0[0x5D4];
    s32 field_5D4;
};
static_assert(sizeof(Session) == 0x5D8);
struct MenuManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuManager) == 0x4);
#pragma pack(pop)
}
