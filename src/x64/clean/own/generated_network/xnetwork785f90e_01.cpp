// xnetwork785f90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork785f90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork785f90e {
namespace {
// 785F90
void GamePeerRows_EnableProbes(GamePeerRows* self) {
    if (self->field_E1 == 0) {
        self->field_E1 = 1;
        auto* object = as<Object_3>(self->items_2C);
        s32 value = 7;
        for (;;) {
            object->field_0 = 1;
            object = advance(object, 28);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
}

// 785FC0
void GamePeerRows_DisableProbes(GamePeerRows* self) {
    if (self->field_E1 != 0) {
        self->field_E1 = 0;
        auto* object = as<Object_3>(self->items_2C);
        s32 value = 7;
        for (;;) {
            object->field_0 = 0;
            object = advance(object, 28);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
}

// 786010
float GamePeerRows_GetRowQuality(GamePeerRows* self, s32 peer) {
    return at<float>(&self->field_C, peer * 28);
}

// 786030
float Session_AveragePeerQuality(Session* self) {
    s32 value{};
    float x{};
    if (self->field_1C == 0) {
        value = 0;
        x = 0.0f;
    }
    else {
        x = self->mute + 0.0f;
        value = 1;
    }
    if (self->field_38 != 0) {
        ++value;
        x = self->field_44 + x;
    }
    if (self->field_54 != 0) {
        ++value;
        x = self->field_60 + x;
    }
    if (self->field_70 != 0) {
        ++value;
        x = self->field_7C + x;
    }
    if (self->field_8C != 0) {
        ++value;
        x = self->field_98 + x;
    }
    if (self->field_A8 != 0) {
        ++value;
        x = self->field_B4 + x;
    }
    if (self->field_C4 != 0) {
        ++value;
        x = self->field_D0 + x;
    }
    if (value <= 0) return 1.0f;
    return x / float(value);
}

// 786150
void GamePeerRow_SendConnTestProbes(GamePeerRow* self, float x1) {
    if (self->field_10 != 0) {
        auto* child_0 = self->field_0.get();
        if (child_0 && child_0->field_D50 != 0) {
            const float x = self->field_4.field_8 * x1;
            const float x2 = self->field_14 + x;
            self->field_14 = x2;
            if (x2 >= 0.09f) {
                SessionMessage sessionMessage{};
                do {
                    self->field_14 -= 0.09f;
                    exe::SessionMessage_ConstructBase(&sessionMessage, 15);
                    sessionMessage.vtable = kTable_SessionMessage15;
                    sessionMessage.field_4 = 1;
                    sessionMessage.name = 75;
                    exe::SessionTransport_SendLocked(g_E188A8->sessionTransport_2078, self->field_0, &sessionMessage);
                } while (self->field_14 >= 0.09f);
            }
            const float x3 = self->field_18 + x;
            self->field_18 = x3;
            if (x3 >= 0.09f) {
                SessionMessage sessionMessage2{};
                do {
                    self->field_18 -= 0.09f;
                    exe::SessionMessage_ConstructBase(&sessionMessage2, 15);
                    sessionMessage2.vtable = kTable_SessionMessage15;
                    sessionMessage2.field_4 = 0;
                    sessionMessage2.name = 140;
                    exe::SessionTransport_SendLocked(g_E188A8->sessionTransport_2078, self->field_0, &sessionMessage2);
                } while (self->field_18 >= 0.09f);
            }
        }
    }
}

// 7862C0
void SmoothedRemainderTriplet_Update(SmoothedRemainderTriplet* self, float first, float second) {
    if (0.0f > first) {
        first = 0.0f;
    }
    else if (first > 1.0f) first = 1.0f;
    if (0.0f > second) {
        second = 0.0f;
    }
    else if (second > 1.0f) second = 1.0f;
    self->field_0 = first;
    self->field_4 = second;
    float x = 1.0f - (second + first);
    if (0.0f > x) x = 0.0f;
    const float x_8 = self->field_8;
    if (!(x >= x_8)) {
        self->field_8 = x_8 * 0.92f + x * 0.08f;
        return;
    }
    self->field_8 = x_8 * 0.96f + x * 0.04f;
}

// 786390
SessionMessage* SessionMessage_CONNSTATE_ConstructFromRows(SessionMessage* self, GamePeerRows* gamePeerRows) {
    exe::SessionMessage_ConstructBase(self, 16);
    self->vtable = kTable_SessionMessage16;
    at<float>(self, 24) = 0.0f;
    self->direction = 0.0f;
    self->field_24 = 0.0f;
    self->field_28 = 0.0f;
    self->field_30 = 0.0f;
    self->field_34 = 0.0f;
    self->field_3C = 0.0f;
    self->field_40 = 0.0f;
    self->field_48 = 0.0f;
    self->field_4C = 0.0f;
    self->field_54 = 0.0f;
    self->field_58 = 0.0f;
    self->field_60 = 0.0f;
    self->field_64 = 0.0f;
    self->field_6C = 0.0f;
    self->field_70 = 0.0f;
    self->entries = 1.0f;
    self->position = 1.0f;
    self->field_38 = 1.0f;
    self->field_44 = 1.0f;
    self->field_50 = 1.0f;
    self->field_5C = 1.0f;
    self->field_68 = 1.0f;
    self->field_74 = 1.0f;
    self->field_4 = 0;
    at<s32>(self, 24) = part<s32>(gamePeerRows->items_0, 4);
    self->direction = floatOf(part<s32>(gamePeerRows->items_0, 8));
    self->entries = gamePeerRows->field_C.field_0;
    self->field_24 = floatOf(at<s32>(&gamePeerRows->field_C, 20));
    self->field_28 = floatOf(at<s32>(&gamePeerRows->field_C, 24));
    self->position = floatOf(at<s32>(&gamePeerRows->field_C.field_1C, 0));
    self->field_30 = floatOf(part<s32>(gamePeerRows->items_2C, 16));
    self->field_34 = floatOf(part<s32>(gamePeerRows->items_2C, 20));
    self->field_38 = floatOf(part<s32>(gamePeerRows->items_2C, 24));
    self->field_3C = gamePeerRows->field_58;
    self->field_40 = gamePeerRows->field_5C;
    self->field_44 = gamePeerRows->field_60;
    self->field_48 = gamePeerRows->field_74;
    self->field_4C = gamePeerRows->field_78;
    self->field_50 = gamePeerRows->field_7C;
    self->field_54 = gamePeerRows->field_90;
    self->field_58 = gamePeerRows->field_94;
    self->field_5C = gamePeerRows->field_98;
    self->field_60 = gamePeerRows->field_AC;
    self->field_64 = gamePeerRows->field_B0;
    auto* p = &gamePeerRows->field_C8;
    self->field_68 = gamePeerRows->field_B4;
    self->field_6C = p->x;
    self->field_70 = p->y;
    self->field_74 = p->z;
    return self;
}

// 7864E0
// to polish: 2 places without a name
void GamePeerRows_AddPeer(GamePeerRows* self, s32 peer) {
    if (peer == 0 || self->field_E0 == 0) return;
    auto* gamePeerRows = self;
    s32 value = -1;
    s32 value2 = 0;
    do {
        const s32 value3 = part<s32>(gamePeerRows->items_0, 0);
        if (value3 == peer) return;
        if (value < 0 && value3 == 0) value = value2;
        ++value2;
        gamePeerRows = advance(gamePeerRows, 28);
    } while (value2 < 8);
    const s32 value4 = value * 7;
    at<s32>(self, value4 * 4) = peer;
    auto* object = as<Object_4>(advance(self, value4 * 4));
    object->field_10 = 0;
    object->field_18 = 0.0f;
    object->field_14 = 0.0f;
    object->field_4 = 0.0f;
    object->field_8 = 0.0f;
    object->field_C = 1.0f;
    const s32 value_E1 = self->field_E1;
    self->field_E4 = 0.0f;
    self->field_E8 = 0.5f;
    if (u8(value_E1) != 0 && (self->field_E0 == 0 || value > 0)) object->field_10 = u8(value_E1);
}

// 7865D0
void GamePeerRow_UpdateQuality(GamePeerRow* self) {
    auto* child_0 = self->field_0.get();
    if (!child_0) return;
    auto* object_10 = g_E188A8.get();
    auto* sessionTransport_2078 = object_10->sessionTransport_2078.get();
    if (!sessionTransport_2078) sessionTransport_2078 = object_10->sessionTransport_207C.get();
    const float result = callVirtualFloat(sessionTransport_2078, 3, {child_0});
    auto* object_102 = g_E188A8.get();
    auto* sessionTransport_20782 = object_102->sessionTransport_2078.get();
    if (!sessionTransport_20782) sessionTransport_20782 = object_102->sessionTransport_207C.get();
    const float interpolateClamped = exe::Math_InterpolateClamped(8.0f, 0, 16.0f, 1.0f, float(callVirtual<s32>(sessionTransport_20782, 4, {self->field_0})));
    exe::SmoothedRemainderTriplet_Update(&self->field_4, exe::Math_InterpolateClamped(s32(floatBits(0.15f)), 0, s32(floatBits(0.6f)), 1.0f, result), interpolateClamped);
}

// 7866B0
// to polish: 11 places without a name
void GamePeerRows_Update(GamePeerRows* self, float x1) {
    if (self->field_E0 != 0) {
        if (!(0.1f > x1)) x1 = 0.1f;
        u32 local[7]{};
        Ref<Object_12>* p{};
        Object_4* object{};
        s32 value{};
        s32 value_1C{};
        Object_12* object3{};
        for (;;) {
            auto* object2 = &self->field_C;
            s32 value2 = 0;
            bool leave = false;
            for (;;) {
                object3 = pointer<Object_12>(at<s32>(object2, -12));
                p = as<Ref<Object_12>>(advance(object2, -12));
                if (object3 && object3->field_D50) {
                    value_1C = object3->field_D50->field_1C;
                    if (value_1C != value2) {
                        value = value_1C * 7;
                        object = as<Object_4>(advance(self, value * 4));
                        if (at<s32>(self, value * 4) != 0) break;
                        std::memcpy(object, p, 28u);
                        (*p).address = 0;
                        object2->field_4 = 0;
                        object2->field_C = 0.0f;
                        object2->field_8 = 0.0f;
                        at<float>(object2, -8) = 0.0f;
                        at<float>(object2, -4) = 0.0f;
                        object2->field_0 = 1.0f;
                    }
                }
                ++value2;
                object2 = advance(object2, 28);
                if (value2 >= 8) {
                    leave = true;
                    break;
                }
            }
            if (leave) break;
            void* p2 = as<void>(advance(self, value_1C * 28));
            std::memcpy(local, p2, 28u);
            void* p3 = as<void>(advance(self, value2 * 28));
            std::memcpy(p2, p3, 28u);
            std::memcpy(p3, local, 28u);
        }
        auto* gamePeerRows = self;
        s32 value3 = 8;
        for (;;) {
            exe::GamePeerRow_SendConnTestProbes(gamePeerRows, x1);
            gamePeerRows = advance(gamePeerRows, 28);
            const s32 value4 = value3 - 1;
            if (value3 == 1) break;
            value3 = value4;
        }
        const float x = self->field_E4 - x1;
        self->field_E4 = x;
        if (0.0f >= x) {
            self->field_E4 = 0.2f;
            auto* gamePeerRow = as<GamePeerRow>(advance(&self->field_C, 16));
            self->field_E8 += 0.2f;
            auto* object4 = pointer<Object_10>(0x7);
            Object_10* object5{};
            for (;;) {
                exe::GamePeerRow_UpdateQuality(gamePeerRow);
                gamePeerRow = advance(gamePeerRow, 28);
                object5 = advance(object4, -1);
                if (object4 == pointer<Object_10>(0x1)) break;
                object4 = object5;
            }
            if (self->field_E8 >= 0.5f) {
                self->field_E8 = 0.0f;
                if (g_E188A8.get() != object5) {
                    SessionMessage sessionMessage{};
                    auto* constructFromRows = exe::SessionMessage_CONNSTATE_ConstructFromRows(&sessionMessage, self);
                    exe::function_76A9F0(&g_E188A8->field_1EF0, constructFromRows, object5);
                }
            }
        }
    }
}

// 7868C0
// to polish: 5 places without a name
void GamePeerRows_Reset(GamePeerRows* self, s32 arg1) {
    self->field_E0 = u8(arg1);
    self->field_E4 = 0.2f;
    self->field_E8 = 0.0f;
    self->field_E1 = 0;
    part<s32>(self->items_0, 0) = 0;
    self->field_C.field_4 = 0;
    self->field_C.field_C = 0.0f;
    self->field_C.field_8 = 0.0f;
    part<float>(self->items_0, 4) = 0.0f;
    part<float>(self->items_0, 8) = 0.0f;
    self->field_C.field_0 = 1.0f;
    at<s32>(&self->field_C, 16) = 0;
    self->items_2C[0] = 0;
    part<float>(self->items_2C, 8) = 0.0f;
    part<float>(self->items_2C, 4) = 0.0f;
    at<float>(&self->field_C, 20) = 0.0f;
    at<float>(&self->field_C, 24) = 0.0f;
    at<float>(&self->field_C.field_1C, 0) = 1.0f;
    part<s32>(self->items_2C, 12) = 0;
    self->items_2C[28] = 0;
    self->field_50 = 0.0f;
    self->field_4C = 0.0f;
    part<float>(self->items_2C, 16) = 0.0f;
    part<float>(self->items_2C, 20) = 0.0f;
    part<float>(self->items_2C, 24) = 1.0f;
    self->field_54 = 0;
    self->field_64 = 0;
    self->field_6C = 0.0f;
    self->field_68 = 0.0f;
    self->field_58 = 0.0f;
    self->field_5C = 0.0f;
    self->field_60 = 1.0f;
    self->field_70 = 0;
    self->field_80 = 0;
    self->field_88 = 0.0f;
    self->field_84 = 0.0f;
    self->field_74 = 0.0f;
    self->field_78 = 0.0f;
    self->field_7C = 1.0f;
    self->field_8C = 0;
    self->field_9C = 0;
    self->field_A4 = 0.0f;
    self->field_A0 = 0.0f;
    self->field_90 = 0.0f;
    self->field_94 = 0.0f;
    self->field_98 = 1.0f;
    self->field_A8 = 0;
    self->field_B8 = 0;
    self->field_C0 = 0.0f;
    self->field_BC = 0.0f;
    self->field_AC = 0.0f;
    self->field_B0 = 0.0f;
    self->field_B4 = 1.0f;
    self->field_C4 = 0;
    self->field_D4 = 0;
    self->field_DC = 0.0f;
    self->field_D8 = 0.0f;
    self->field_C8.x = 0.0f;
    self->field_C8.y = 0.0f;
    self->field_C8.z = 1.0f;
}

// 786A80
// to polish: 5 places without a name
GamePeerRows* GamePeerRows_Construct(GamePeerRows* self) {
    self->field_C.field_C = 0.0f;
    self->field_C.field_8 = 0.0f;
    part<s32>(self->items_0, 0) = 0;
    self->field_C.field_4 = 0;
    part<float>(self->items_0, 4) = 0.0f;
    part<float>(self->items_0, 8) = 0.0f;
    self->field_C.field_0 = 1.0f;
    at<s32>(&self->field_C, 16) = 0;
    self->items_2C[0] = 0;
    part<float>(self->items_2C, 8) = 0.0f;
    part<float>(self->items_2C, 4) = 0.0f;
    at<float>(&self->field_C, 20) = 0.0f;
    at<float>(&self->field_C, 24) = 0.0f;
    at<float>(&self->field_C.field_1C, 0) = 1.0f;
    part<s32>(self->items_2C, 12) = 0;
    self->items_2C[28] = 0;
    self->field_50 = 0.0f;
    self->field_4C = 0.0f;
    part<float>(self->items_2C, 16) = 0.0f;
    part<float>(self->items_2C, 20) = 0.0f;
    part<float>(self->items_2C, 24) = 1.0f;
    self->field_54 = 0;
    self->field_64 = 0;
    self->field_6C = 0.0f;
    self->field_68 = 0.0f;
    self->field_58 = 0.0f;
    self->field_5C = 0.0f;
    self->field_60 = 1.0f;
    self->field_70 = 0;
    self->field_80 = 0;
    self->field_88 = 0.0f;
    self->field_84 = 0.0f;
    self->field_74 = 0.0f;
    self->field_78 = 0.0f;
    self->field_7C = 1.0f;
    self->field_8C = 0;
    self->field_9C = 0;
    self->field_A4 = 0.0f;
    self->field_A0 = 0.0f;
    self->field_90 = 0.0f;
    self->field_94 = 0.0f;
    self->field_98 = 1.0f;
    self->field_A8 = 0;
    self->field_B8 = 0;
    self->field_C0 = 0.0f;
    self->field_BC = 0.0f;
    self->field_AC = 0.0f;
    self->field_B0 = 0.0f;
    self->field_B4 = 1.0f;
    self->field_C4 = 0;
    self->field_D4 = 0;
    self->field_DC = 0.0f;
    self->field_D8 = 0.0f;
    self->field_C8.x = 0.0f;
    self->field_C8.y = 0.0f;
    self->field_C8.z = 1.0f;
    exe::GamePeerRows_Reset(self, 0);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_GamePeerRows_EnableProbes), "auto_network", "GamePeerRows_EnableProbes", GAME_MEMBER(GamePeerRows_EnableProbes)},
    {EXE_ROW(fn::network::BSP_GamePeerRows_DisableProbes), "auto_network", "GamePeerRows_DisableProbes", GAME_MEMBER(GamePeerRows_DisableProbes)},
    {EXE_ROW(fn::network::BSP_GamePeerRows_GetRowQuality), "auto_network", "GamePeerRows_GetRowQuality", GAME_MEMBER(GamePeerRows_GetRowQuality)},
    {EXE_ROW(fn::network::BSP_Session_AveragePeerQuality), "auto_network", "Session_AveragePeerQuality", GAME_MEMBER(Session_AveragePeerQuality)},
    {EXE_ROW(fn::network::BSP_GamePeerRow_SendConnTestProbes), "auto_network", "GamePeerRow_SendConnTestProbes", GAME_MEMBER(GamePeerRow_SendConnTestProbes)},
    {EXE_ROW(fn::other::BSP_SmoothedRemainderTriplet_Update), "auto_network", "SmoothedRemainderTriplet_Update", GAME_MEMBER(SmoothedRemainderTriplet_Update)},
    {EXE_ROW(fn::network::BSP_SessionMessage_CONNSTATE_ConstructFromRows), "auto_network", "SessionMessage_CONNSTATE_ConstructFromRows", GAME_MEMBER(SessionMessage_CONNSTATE_ConstructFromRows)},
    {EXE_ROW(fn::network::BSP_GamePeerRows_AddPeer), "auto_network", "GamePeerRows_AddPeer", GAME_MEMBER(GamePeerRows_AddPeer)},
    {EXE_ROW(fn::network::BSP_GamePeerRow_UpdateQuality), "auto_network", "GamePeerRow_UpdateQuality", GAME_MEMBER(GamePeerRow_UpdateQuality)},
    {EXE_ROW(fn::network::BSP_GamePeerRows_Update), "auto_network", "GamePeerRows_Update", GAME_MEMBER(GamePeerRows_Update)},
    {EXE_ROW(fn::network::BSP_GamePeerRows_Reset_007868C0), "auto_network", "GamePeerRows_Reset", GAME_MEMBER(GamePeerRows_Reset)},
    {EXE_ROW(fn::network::BSP_GamePeerRows_Construct_00786A80), "auto_network", "GamePeerRows_Construct", GAME_MEMBER(GamePeerRows_Construct)},
};
extern "C" const x32::Fn k3a_00785FC0 = GAME_MEMBER(GamePeerRows_DisableProbes); extern "C" void k3_00785FC0(x32::Cpu& c) { k3a_00785FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007864E0 = GAME_MEMBER(GamePeerRows_AddPeer); extern "C" void k3_007864E0(x32::Cpu& c) { k3a_007864E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007866B0 = GAME_MEMBER(GamePeerRows_Update); extern "C" void k3_007866B0(x32::Cpu& c) { k3a_007866B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00786150 = GAME_MEMBER(GamePeerRow_SendConnTestProbes); extern "C" void k3_00786150(x32::Cpu& c) { k3a_00786150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00786390 = GAME_MEMBER(SessionMessage_CONNSTATE_ConstructFromRows); extern "C" void k3_00786390(x32::Cpu& c) { k3a_00786390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007865D0 = GAME_MEMBER(GamePeerRow_UpdateQuality); extern "C" void k3_007865D0(x32::Cpu& c) { k3a_007865D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00786A80 = GAME_MEMBER(GamePeerRows_Construct); extern "C" void k3_00786A80(x32::Cpu& c) { k3a_00786A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00785F90 = GAME_MEMBER(GamePeerRows_EnableProbes); extern "C" void k3_00785F90(x32::Cpu& c) { k3a_00785F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00786010 = GAME_MEMBER(GamePeerRows_GetRowQuality); extern "C" void k3_00786010(x32::Cpu& c) { k3a_00786010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00786030 = GAME_MEMBER(Session_AveragePeerQuality); extern "C" void k3_00786030(x32::Cpu& c) { k3a_00786030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007862C0 = GAME_MEMBER(SmoothedRemainderTriplet_Update); extern "C" void k3_007862C0(x32::Cpu& c) { k3a_007862C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007868C0 = GAME_MEMBER(GamePeerRows_Reset); extern "C" void k3_007868C0(x32::Cpu& c) { k3a_007868C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
