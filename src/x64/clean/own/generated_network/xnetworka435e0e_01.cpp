// xnetworka435e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka435e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka435e0e {
namespace {
// A435E0
void XLiveSystem_OnCountdownExpired(XLiveSystem* self) {
    if (self->field_85 != 0) {
        self->field_85 = 0;
        if (g_E188A8->field_1FE4 != 0 && !callVirtual<bool>(self, 103 /* IsSystemLinkMode */)) {
            auto* onlineStats = g_E188A8.get();
            if (onlineStats->field_1FE4 == 1) {
                exe::XLiveSession_End(&self->field_2098);
            }
            else {
                auto* child_207C = onlineStats->field_207C.get();
                if (child_207C && child_207C->field_9C >= 7) exe::cNetworkClient_EndSession(&child_207C->field_C8);
            }
        }
    }
}

// A43650
OnlineStats* XLiveSystem_ArmCountdown(XLiveSystem* self) {
    if (self->field_85 != 0) callVirtual(self, 22 /* OnCountdownExpired */);
    auto* onlineStats = g_E188A8.get();
    if (onlineStats->field_1FE4 == 0) return onlineStats;
    auto* result = callVirtual<OnlineStats*>(self, 103 /* IsSystemLinkMode */);
    if (u8(addressOf(result)) != 0) return result;
    auto* onlineStats2 = g_E188A8.get();
    OnlineStats* start{};
    if (onlineStats2->field_1FE4 == 1) {
        start = exe::XLiveSession_Start(&self->field_2098);
    }
    else {
        start = exe::cNetworkClient_StartSession(&onlineStats2->field_207C->field_C8);
    }
    self->field_85 = 1;
    self->field_88 = -1.0f;
    return start;
}

// A43AF0
void XLiveSystem_CreateStatsSession(XLiveSystem* self) {
    if (exe::XenonSystemManager_HasSelectedUser(g_F8ABE8) != 0) {
        const s32 value_48 = self->field_48;
        struct { Object_8 part; u8 rest[4]; } local_{};
        Object_8& local = local_.part;
        local.field_8.address = g_E188A8->field_21A0 + 4;
        if (value_48 > 0) {
            local.field_4 = -1;
            auto* object = pointer<Object_9>(game::exe::var::data::data_E19434);
            s32 value = 0;
            s32* child_4{};
            do {
                u32 value2 = 0u;
                for (;;) {
                    child_4 = object->field_4.get();
                    if (!child_4 || value2 >= u32(object->field_8 - s32(addressOf(child_4)) >> 2)) break;
                    if (child_4[s32(value2)] == value_48) local.field_4 = value;
                    ++value2;
                }
                object = advance(object, 16);
                ++value;
            } while (s32(addressOf(object)) < s32(game::exe::var::data::data_E19464));
            if (local.field_4 != -1) {
                const s32 value_1E0 = local.field_8->field_1E0;
                const s32 value3 = ((value_1E0 <= 0) - 1) & value_1E0;
                exe::function_A4D3F2(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 32778, 1);
                u32 local4[15]{};
                exe::XSessionCreate(1798, exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 4, 2, &local.field_14, local4, 0, &local);
                if (local.field_0 != 0) {
                    const s32 activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
                    auto* child_8 = local.field_8.get();
                    s32 local3[4]{};
                    *local3 = activeUserSlot;
                    s32 local2[4]{};
                    *local2 = 1;
                    const s32 value4 = child_8->field_1E8 == 0 ? 1 : 2;
                    exe::XSessionJoinLocal(local.field_0, 1, local3, local2, 0);
                    exe::XSessionStart(local.field_0, 0, 0);
                    exe::ScoreMap_SumCampaignBestScores(g_E188A8->scoreMap_6B4, value_48, &local.field_10, &local.field_C);
                    const s32 value_C = local.field_C;
                    const s32 value_10 = local.field_10;
                    const s32 value_74 = child_8->field_74;
                    const u64 activeXuid = exe::XenonSystemManager_GetActiveXuid(g_F8ABE8);
                    const s32 value_0 = local.field_0;
                    exe::OnlineStats_WriteSessionStats(g_E188A8, value_0, u32(activeXuid), u32(activeXuid >> 32), value_48, -1, 0, value_74, value4, 0, value_10, value_C, value3);
                    exe::XSessionEnd(local.field_0, 0);
                    exe::XSessionDelete(local.field_0, 0);
                }
            }
        }
    }
}

// A43F40
bool function_A43F40(Object_11* self, s32 arg1, s32 arg2) {
    auto* child_0 = self->field_DC.field_4->field_0.get();
    auto* object = &self->field_DC;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return false;
        if (child_0->field_8 == arg1 && child_0->field_C == arg2) return true;
        child_0 = child_0->field_0.get();
    }
}

// A43FA0
void XLiveSystem_ClearFriendsList(XLiveSystem* self) {
    auto* child_E0 = self->field_E0.get();
    auto* child_0 = child_E0->field_0.get();
    child_E0->field_0.address = addressOf(child_E0);
    auto* child_E02 = self->field_E0.get();
    child_E02->field_4.address = addressOf(child_E02);
    self->field_E4 = 0;
    if (child_0 != self->field_E0.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_E0.get()) break;
            child_0 = child_02;
        }
    }
    self->field_E8 = 0.0f;
}

// A44100
s32 function_A44100(XLiveSystem* self, void* to, s32 arg1, s32 arg2, u32, u32, s32 arg5) {
    auto* result = callVirtual<Object_15*>(self, 32 /* GetPlayerList */);
    auto* child_4 = result->field_4.get();
    auto* child_42 = (*child_4).get();
    return exe::XLiveVoice_SetTalkerGameMuteFlag(&self->field_1C24, to, arg1, arg2, child_42->field_38, u8(arg5));
}

// A44230
void XLiveSystem_ResetVoice16(XLiveSystem* self, s32 arg1) {
    if (u8(arg1) != 0) {
        if (self->field_1D28 != 0) exe::XLiveVoice_Shutdown(&self->field_1C24);
        auto* object = &self->field_1F40;
        u32 value = 0u;
        Object_17* child_03{};
        do {
            auto* child_0 = object->field_0.get();
            auto* child_02 = child_0->field_0.get();
            child_0->field_0.address = addressOf(child_0);
            auto* child_04 = object->field_0.get();
            child_04->field_4.address = addressOf(child_04);
            object->field_4 = 0;
            if (child_02 != object->field_0.get()) {
                for (;;) {
                    child_03 = child_02->field_0.get();
                    exe::free(child_02);
                    if (child_03 == object->field_0.get()) break;
                    child_02 = child_03;
                }
            }
            self->items_1D4C[s32(value)] = 1;
            ++value;
            object = advance(object, 12);
        } while (value < 16u);
    }
    if (self->field_1D28 == 0) {
        exe::XenonSystemManager_HasSelectedUser(g_F8ABE8);
        exe::XLiveVoice_Initialize(&self->field_1C24);
    }
    if (self->field_1D44 != 0) callVirtual(self, 59 /* RefreshTalkerFlags */, {0});
}

// A443E0
void function_A443E0(Object_18* self, Object_19* xuid) {
    const s32 value_4 = xuid->field_4;
    auto* child_4 = self->field_4.get();
    const s32 value_0 = xuid->field_0;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        if (child_0 == child_4) return;
        if (child_0->field_8 == value_0 && child_0->field_C == value_4) {
            auto* child_02 = child_0->field_0.get();
            if (child_0 != self->field_4.get()) {
                (*child_0->field_4.get()).address = addressOf(child_02);
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free(child_0);
                --self->field_8;
            }
            child_0 = child_02;
        }
        else {
            child_0 = child_0->field_0.get();
        }
    }
}

// A44540
void XLiveSystem_AddRemoteTalker(XLiveSystem* self, s32 arg1, s32 arg2) {
    if (self->field_1D28 != 0) {
        auto* xLiveVoice = &self->field_1C24;
        exe::XLiveVoice_AddRemoteTalker(xLiveVoice, arg1, arg2);
        s32 value = 2;
        Object_21 local{};
        Object_21 local2{};
        Object_22 local3{};
        Object_22 local4{};
        s32 value_38{};
        for (;;) {
            Object_21* object{};
            if (!callVirtual<bool>(self, 16 /* HasPlayers */)) {
                auto* child_0 = self->field_110->field_0.get();
                local2.field_0.address = addressOf(&self->field_10C);
                local2.field_4.address = addressOf(child_0);
                object = &local2;
            }
            else {
                auto* child_02 = self->field_104->field_0.get();
                local.field_0.address = addressOf(&self->field_100);
                local.field_4.address = addressOf(child_02);
                object = &local;
            }
            void* child_03 = object->field_0.get();
            auto* child_4 = object->field_4.get();
            Object_22* object2{};
            if (!callVirtual<bool>(self, 16 /* HasPlayers */)) {
                auto* child_110 = self->field_110.get();
                local4.field_0.address = addressOf(&self->field_10C);
                local4.field_4.address = addressOf(child_110);
                object2 = &local4;
            }
            else {
                auto* child_104 = self->field_104.get();
                local3.field_0.address = addressOf(&self->field_100);
                local3.field_4.address = addressOf(child_104);
                object2 = &local3;
            }
            auto* child_42 = object2->field_4.get();
            for (; child_4 != child_42; child_4 = child_4->field_0.get()) {
                value_38 = child_4->field_38;
                if (self->items_1D4C[value_38] == 0) {
                    exe::XLiveVoice_SetTalkerGameMuteFlag(xLiveVoice, child_03, arg1, arg2, value_38, 1);
                }
                else {
                    exe::XLiveVoice_SetTalkerPriority(xLiveVoice, child_03, arg1, arg2, value_38, value_38);
                }
            }
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
}

// A446E0
Object_24* function_A446E0(Object_24* self) {
    self->field_4 = exe::function_A43D80();
    self->field_8 = 0;
    return self;
}

// A44800
void XLiveSystem_IgnoreString_Slot98(u32, s32 arg2, u32, u32, u32, u32, u32 arg7, u32, u32, u32, u32, u32, u32, u32, u32, u32) {
    if (arg7 >= 16u) exe::free(arg2);
}

// A44840
// to polish: 6 places without a name
void function_A44840(Object_25* self) {
    const u32 value_18 = self->field_18;
    auto* object = &self->field_4;
    auto* object2 = value_18 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
    const s32 value_14 = self->field_14;
    void* p = as<void>(&object2->items_0[value_14]);
    if (p) auto* object3 = value_18 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
    const u32 value_182 = self->field_18;
    auto* object4 = value_182 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
    if (object4) {
        auto* object5 = value_182 < 16u ? object : pointer<Object_26>(at<s32>(object, 0));
        if (object5 <= object4 && value_182 >= 16u) object = pointer<Object_26>(at<s32>(object, 0));
    }
    u32 local[2]{};
    exe::function_A44700(self, local, self, object4, self, p);
}

// ---- functions whose arguments come in registers
void enter_A44100(Cpu& c) { enterPrivate(c, 5, [&] { return function_A44100(incoming<XLiveSystem*>(c.ecx), incoming<void*>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<u32>(c, 2), incomingArgument<u32>(c, 3), incomingArgument<s32>(c, 4)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::XLiveSystem_OnCountdownExpired), "auto_network", "XLiveSystem_OnCountdownExpired", GAME_MEMBER(XLiveSystem_OnCountdownExpired)},
    {EXE_ROW(fn::network::XLiveSystem_ArmCountdown), "auto_network", "XLiveSystem_ArmCountdown", GAME_MEMBER(XLiveSystem_ArmCountdown)},
    {EXE_ROW(fn::network::XLiveSystem_CreateStatsSession), "auto_network", "XLiveSystem_CreateStatsSession", GAME_MEMBER(XLiveSystem_CreateStatsSession)},
    {EXE_ROW(fn::network::fn_A43F40), "auto_network", "function_A43F40", GAME_MEMBER(function_A43F40)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_ClearFriendsList), "auto_network", "XLiveSystem_ClearFriendsList", GAME_MEMBER(XLiveSystem_ClearFriendsList)},
    {s32(game::exe::fn::network::fn_A44100), "auto_network", "function_A44100", enter_A44100},
    {EXE_ROW(fn::network::XLiveSystem_ResetVoice16), "auto_network", "XLiveSystem_ResetVoice16", GAME_MEMBER(XLiveSystem_ResetVoice16)},
    {EXE_ROW(fn::network::fn_A443E0), "auto_network", "function_A443E0", GAME_MEMBER(function_A443E0)},
    {EXE_ROW(fn::network::XLiveSystem_AddRemoteTalker), "auto_network", "XLiveSystem_AddRemoteTalker", GAME_MEMBER(XLiveSystem_AddRemoteTalker)},
    {EXE_ROW(fn::network::fn_A446E0), "auto_network", "function_A446E0", GAME_MEMBER(function_A446E0)},
    {EXE_ROW(fn::network::XLiveSystem_IgnoreString_Slot98), "auto_network", "XLiveSystem_IgnoreString_Slot98", GAME_STDCALL(XLiveSystem_IgnoreString_Slot98)},
    {EXE_ROW(fn::network::function_A44840), "auto_network", "function_A44840", GAME_MEMBER(function_A44840)},
};
extern "C" const x32::Fn k3a_00A43F40 = GAME_MEMBER(function_A43F40); extern "C" void k3_00A43F40(x32::Cpu& c) { k3a_00A43F40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A43FA0 = GAME_MEMBER(XLiveSystem_ClearFriendsList); extern "C" void k3_00A43FA0(x32::Cpu& c) { k3a_00A43FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A443E0 = GAME_MEMBER(function_A443E0); extern "C" void k3_00A443E0(x32::Cpu& c) { k3a_00A443E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
