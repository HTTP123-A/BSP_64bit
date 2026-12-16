// xmission4b54f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission4b54f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission4b54f0e {
namespace {
// 4B54F0
bool ParticipantSlot_IsOccupiedHuman(ParticipantSlot* self) {
    if (self->field_8 != 0 && self->field_9 == 0) return true;
    return false;
}

// 4B6BC0
bool Game_HasLocalPlayerSlot(Game* self) {
    const s32 localPlayer = self->localPlayer;
    if (localPlayer >= 0 && localPlayer <= 7) return true;
    return false;
}

// 4BB160
// to polish: 32 places without a name, block left with break
void Game_ResetParticipantTable(Game* self) {
    do {
        self->players.field_0.address = addressOf(&self->field_1008);
        at<s32>(&self->players.field_4, 0) = addressOf(advance(&self->field_1015, 267));
        at<s32>(self, 6356) = addressOf(&self->field_1238);
        at<s32>(self, 6360) = addressOf(&self->field_1350);
        at<s32>(self, 6364) = addressOf(&self->field_1468);
        at<s32>(self, 6368) = addressOf(&self->field_1580);
        self->field_18E4.address = addressOf(&self->field_1698);
        self->field_18E8.address = addressOf(&self->field_17B0);
        Object_11* object = pointer<Object_11>(part<s32>(self->items_0, 1532));
        if (!object) {
            s32 value = s32(game::exe::var::strings::empty) - s32(addressOf(self)) - 4192;
            auto* object2 = &self->field_1015;
            s32 value2 = 0;
            s32 value3{};
            s32 value_0{};
            do {
                object2->field_F = value2;
                object2->field_13 = value2;
                object2->field_27 = 0;
                at<u8>(object2, -5) = 1;
                at<u8>(object2, -4) = 1;
                at<u8>(object2, -3) = 1;
                at<u8>(object2, -1) = 0;
                object2->field_0 = 1;
                object2->field_3 = 65533;
                object2->field_B = 0;
                object2->field_E = 0;
                object2->field_1B = 0;
                object2->field_17 = 0;
                auto* object3 = as<Object_6>(object2->items_4B);
                do {
                    value3 = at<u8>(object3, value);
                    object3->items_0[0] = u8(value3);
                    object3 = advance(object3, 1);
                } while (u8(value3) != 0);
                void* p = as<void>(advance(object2, -0xCE39A1));
                auto* object4 = pointer<Object_12>(game::exe::var::strings::empty);
                do {
                    value_0 = object4->items_0[0];
                    at<u8>(object4, s32(addressOf(p))) = u8(value_0);
                    object4 = advance(object4, 1);
                } while (u8(value_0) != 0);
                ++value2;
                value -= 280;
                object2 = advance(object2, 280);
            } while (value2 < 8);
        }
        else {
            s32 value4{};
            if (object->field_988 <= 0) {
                value4 = 0;
            }
            else {
                s32 value5 = s32(game::exe::var::strings::empty) - s32(addressOf(self)) - 4192;
                auto* object5 = &self->field_1015;
                value4 = 0;
                s32 value6 = 0;
                s32 value7{};
                s32 value_02{};
                do {
                    object5->field_F = value4;
                    object5->field_13 = value4;
                    object5->field_27 = 0;
                    at<u8>(object5, -5) = 1;
                    at<u8>(object5, -4) = 1;
                    at<u8>(object5, -3) = 1;
                    at<u8>(object5, -1) = 0;
                    object5->field_0 = 1;
                    object5->field_3 = 65533;
                    object5->field_B = 0;
                    object5->field_E = 0;
                    object5->field_1B = at<s32>(pointer<u8>(part<s32>(self->items_0, 1532)), value6 + 4);
                    object5->field_17 = at<s32>(pointer<u8>(part<s32>(self->items_0, 1532)), value6 + 8);
                    auto* object6 = as<Object_6>(object5->items_4B);
                    do {
                        value7 = at<u8>(object6, value5);
                        object6->items_0[0] = u8(value7);
                        object6 = advance(object6, 1);
                    } while (u8(value7) != 0);
                    void* p2 = as<void>(advance(object5, -0xCE39A1));
                    auto* object7 = pointer<Object_13>(game::exe::var::strings::empty);
                    do {
                        value_02 = object7->items_0[0];
                        at<u8>(object7, s32(addressOf(p2))) = u8(value_02);
                        object7 = advance(object7, 1);
                    } while (u8(value_02) != 0);
                    ++value4;
                    value6 += 288;
                    value5 -= 280;
                    object5 = advance(object5, 280);
                } while (value4 < at<s32>(pointer<u8>(part<s32>(self->items_0, 1532)), 2440));
                if (value4 >= 8) break;
            }
            auto* object8 = as<Object_14>(advance(self, value4 * 280 + 4112));
            s32 value8 = 8 - value4;
            for (;;) {
                object8->field_0 = 0;
                object8 = advance(object8, 280);
                const s32 value9 = value8 - 1;
                if (value8 == 1) break;
                value8 = value9;
            }
        }
    } while (false);
    auto* object9 = as<Object_15>(advance(&self->field_748, 13));
    s32 value10 = 0;
    for (;;) {
        at<u8>(object9, -1) = 0;
        object9->field_0 = 1;
        object9->field_3 = 65533;
        object9->field_B = 0;
        object9->field_F = value10;
        object9->field_E = 0;
        object9->field_13 = -1;
        object9->field_27 = 0;
        at<u8>(object9, -5) = 0;
        at<u8>(object9, -4) = 0;
        at<u8>(object9, -3) = 0;
        object9->field_1F = 3;
        ++value10;
        object9 = advance(object9, 280);
        if (value10 >= 8) {
            self->localSlot = -1;
            self->localPlayer = -1;
            return;
        }
    }
}

// 4BB440
// to polish: 3 places without a name
Object_3* Game_ClaimParticipantRecord(Game* self, s32 arg1, Object_16* object, s32 arg3, Object_17* object2, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    auto* object3 = &self->field_748;
    s32 value = 0;
    while (object3->field_8 != 0) {
        ++value;
        object3 = advance(object3, 280);
        if (value >= 8) return nullptr;
    }
    object3->field_B = u8(arg1);
    auto* object4 = as<Object_4>(object3->items_58);
    object3->field_8 = 1;
    object3->field_19 = 0;
    object3->field_50.address = addressOf(object);
    const s32 value2 = arg3 - s32(addressOf(object4));
    s32 value3{};
    do {
        value3 = at<u8>(object4, value2);
        object4->items_0[0] = u8(value3);
        object4 = advance(object4, 1);
    } while (u8(value3) != 0);
    const s32 value4 = s32(addressOf(&object3->field_78) - addressOf(object2));
    s32 value_0{};
    do {
        value_0 = object2->items_0[0];
        at<u8>(object2, value4) = u8(value_0);
        object2 = advance(object2, 1);
    } while (u8(value_0) != 0);
    object3->field_80 = arg5;
    object3->field_84 = arg6;
    object3->field_89 = u8(arg7);
    object3->field_88 = u8(arg8);
    object3->field_54 = arg9;
    if (object && object->field_8) {
        auto* child_8 = object->field_8.get();
        object3->field_D0 = child_8->field_48;
        object3->field_D4 = child_8->field_4C;
        auto* child_82 = object->field_8.get();
        const s32 value_54 = child_82->field_54;
        object3->field_D8 = child_82->field_50;
        object3->field_DC = value_54;
    }
    else {
        object3->field_D0 = 0;
        object3->field_D4 = 0;
        object3->field_D8 = 0;
        object3->field_DC = 0;
    }
    callVirtual(g_F8A2FC.get(), 10);
    return object3;
}

// 4BB660
// to polish: 4 places without a name
void Game_RestoreMissionParticipantRecord(Game* self, s32 arg1) {
    at<s32>(pointer<u8>(at<s32>(&self->players, arg1 * 4)), 32) = -1;
    at<s32>(&self->players, arg1 * 4) = addressOf(advance(self, arg1 * 280 + 4104));
}

// 4BB690
// to polish: 2 places without a name
Object_19* Game_FindParticipantByName(Game* self, s32 arg1) {
    auto* object = &self->players;
    s32 value = 0;
    for (;;) {
        const s32 value2 = addressOf(advance(object->field_0.get(), 88));
        const s32 strcmp = exe::strcmp(value2, arg1);
        if (strcmp == 0) return pointer<Object_19>(at<s32>(&self->players, value * 4));
        ++value;
        object = advance(object, 4);
        if (value >= 8) return nullptr;
    }
}

// 4BB770
// to polish: 6 places without a name
void Game_CountActiveParticipantsBySide(Game* self, Ref<Object_20>* side0, s32* side1) {
    *side1 = 0;
    (*side0).address = 0;
    auto* object = as<Object_21>(&self->players.field_4);
    s32 value = 2;
    for (;;) {
        Object_22* object2 = pointer<Object_22>(at<s32>(object, -4));
        if (object2->field_8 != 0 && (object2->field_9 == 0 || object2->field_A != 0)) {
            const s32 value_28 = object2->field_28;
            if (value_28 == 0) {
                (*side0).address = addressOf(advance((*side0).get(), 1));
            }
            else if (value_28 == 1) *side1 += value_28;
        }
        auto* child_0 = object->field_0.get();
        if (child_0->field_8 != 0 && (child_0->field_9 == 0 || child_0->field_A != 0)) {
            const s32 value_282 = child_0->field_28;
            if (value_282 == 0) {
                (*side0).address = addressOf(advance((*side0).get(), 1));
            }
            else if (value_282 == 1) *side1 += value_282;
        }
        auto* child_4 = object->field_4.get();
        if (child_4->field_8 != 0 && (child_4->field_9 == 0 || child_4->field_A != 0)) {
            const s32 value_283 = child_4->field_28;
            if (value_283 == 0) {
                (*side0).address = addressOf(advance((*side0).get(), 1));
            }
            else if (value_283 == 1) *side1 += value_283;
        }
        auto* child_8 = object->field_8.get();
        if (child_8->field_8 != 0 && (child_8->field_9 == 0 || child_8->field_A != 0)) {
            const s32 value_284 = child_8->field_28;
            if (value_284 == 0) {
                (*side0).address = addressOf(advance((*side0).get(), 1));
            }
            else if (value_284 == 1) *side1 += value_284;
        }
        object = advance(object, 16);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// 4BB850
bool Game_ParticipantSideHasRoom(Game* self, Object_20* object) {
    Ref<Object_20> local2{};
    local2.address = addressOf(object);
    if (g_E198C4 == 0) return false;
    const s32 value_28 = local2->field_28;
    s32 local{};
    exe::Game_CountActiveParticipantsBySide(self, &local2, &local);
    if (value_28 == 0) {
        if (s32(local2.address) >= 2) return false;
    }
    else if (value_28 != 1 || local >= 2) return false;
    return true;
}

// 4BBC50
Object_24* Game_OnQuitConfirmation(Game* self) {
    auto* object_24 = g_109CF04.get();
    object_24->field_180 = 0;
    if (self == pointer<Game>(0x1)) g_E1AE75 = addressOf(self);
    return object_24;
}

// 4BC4E0
void Game_SetPresenceContext(Game* self) {
    if (exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
        exe::function_A4D3F2(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 32769, 4);
    }
    self->presenceDirty = 1;
}

// 4BC520
void Game_CreateFriendsEnumerator(Game* self) {
    Object_25 local{};
    const s32 result = exe::function_A4D3FE(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 0, 100, &local.field_4, &local);
    if (result == 0 && exe::function_A4D3F8(local.field_0, &self->field_22DE, 19796, &self->field_7034, result) == 0) {
        call(imported(kImport_CloseHandle), 0, {local.field_0});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::ParticipantSlot_IsOccupiedHuman), "auto_mission", "ParticipantSlot_IsOccupiedHuman", GAME_MEMBER(ParticipantSlot_IsOccupiedHuman)},
    {EXE_ROW(fn::other::BSP_Game_HasLocalPlayerSlot), "auto_mission", "Game_HasLocalPlayerSlot", GAME_MEMBER(Game_HasLocalPlayerSlot)},
    {EXE_ROW(fn::other::BSP_Game_ResetParticipantTable), "auto_mission", "Game_ResetParticipantTable", GAME_MEMBER(Game_ResetParticipantTable)},
    {EXE_ROW(fn::other::BSP_Game_ClaimParticipantRecord), "auto_mission", "Game_ClaimParticipantRecord", GAME_MEMBER(Game_ClaimParticipantRecord)},
    {EXE_ROW(fn::script::BSP_Game_RestoreMissionParticipantRecord), "auto_mission", "Game_RestoreMissionParticipantRecord", GAME_MEMBER(Game_RestoreMissionParticipantRecord)},
    {EXE_ROW(fn::other::BSP_Game_FindParticipantByName), "auto_mission", "Game_FindParticipantByName", GAME_MEMBER(Game_FindParticipantByName)},
    {EXE_ROW(fn::other::BSP_Game_CountActiveParticipantsBySide), "auto_mission", "Game_CountActiveParticipantsBySide", GAME_MEMBER(Game_CountActiveParticipantsBySide)},
    {EXE_ROW(fn::other::BSP_Game_ParticipantSideHasRoom), "auto_mission", "Game_ParticipantSideHasRoom", GAME_MEMBER(Game_ParticipantSideHasRoom)},
    {EXE_ROW(fn::mission::Game_OnQuitConfirmation), "auto_mission", "Game_OnQuitConfirmation", GAME_MEMBER(Game_OnQuitConfirmation)},
    {EXE_ROW(fn::mission::Game_SetPresenceContext), "auto_mission", "Game_SetPresenceContext", GAME_MEMBER(Game_SetPresenceContext)},
    {EXE_ROW(fn::other::BSP_Game_CreateFriendsEnumerator), "auto_mission", "Game_CreateFriendsEnumerator", GAME_MEMBER(Game_CreateFriendsEnumerator)},
};
extern "C" const x32::Fn k3a_004BB440 = GAME_MEMBER(Game_ClaimParticipantRecord); extern "C" void k3_004BB440(x32::Cpu& c) { k3a_004BB440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BB850 = GAME_MEMBER(Game_ParticipantSideHasRoom); extern "C" void k3_004BB850(x32::Cpu& c) { k3a_004BB850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BC520 = GAME_MEMBER(Game_CreateFriendsEnumerator); extern "C" void k3_004BC520(x32::Cpu& c) { k3a_004BC520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B6BC0 = GAME_MEMBER(Game_HasLocalPlayerSlot); extern "C" void k3_004B6BC0(x32::Cpu& c) { k3a_004B6BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BB160 = GAME_MEMBER(Game_ResetParticipantTable); extern "C" void k3_004BB160(x32::Cpu& c) { k3a_004BB160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BB660 = GAME_MEMBER(Game_RestoreMissionParticipantRecord); extern "C" void k3_004BB660(x32::Cpu& c) { k3a_004BB660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BB690 = GAME_MEMBER(Game_FindParticipantByName); extern "C" void k3_004BB690(x32::Cpu& c) { k3a_004BB690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BB770 = GAME_MEMBER(Game_CountActiveParticipantsBySide); extern "C" void k3_004BB770(x32::Cpu& c) { k3a_004BB770(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
