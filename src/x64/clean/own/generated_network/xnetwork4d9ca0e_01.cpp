// xnetwork4d9ca0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork4d9ca0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4d9ca0e {
namespace {
// 4DB190
void FrontEnd_TeardownForSession(FrontEnd* self) {
    g_E08874 = 1;
    if (g_E198C4 != 0) {
        exe::Game_EndScene(self, 0);
        exe::Game_TeardownSessionState(self);
    }
    auto* object_6 = g_E198B4.get();
    if (object_6) {
        callVirtual(object_6, 0, {1});
        g_E198B4.address = 0;
    }
    auto* object_7 = g_E198B8.get();
    if (object_7) {
        callVirtual(object_7, 0, {1});
        g_E198B8.address = 0;
    }
    auto* object_8 = g_E198AC.get();
    if (object_8) {
        callVirtual(object_8, 0, {1});
        g_E198AC.address = 0;
    }
    exe::function_4C1710(0);
    exe::function_A4C2C0();
    exe::Game_DrainStateRequests(self);
}

// 4DCA80
void Leaderboard_ProcessReadResults(Leaderboard* self, s32 arg1) {
    exe::STL_LocalisedEntryVector_Resize(self, arg1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// 4FA2F0
bool SessionMessage221_IsType(s32 type) {
    return type == 221;
}

// 4FA300
void SessionMessage221_Write(Session* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->phase248, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->nonce268, 6);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_1C, 32);
}

// 4FA340
void SessionMessage221_Read(Session* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->phase248, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->nonce268, 6);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_1C, 32);
}

// 4FADC0
void Session_SendPlayerUnlockUnit(Session* self, s32 arg1, s32 arg2) {
    const s32 value_18C8 = g_E188A8->field_18C8;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 221);
    sessionMessage.name = value_18C8;
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_Session;
    sessionMessage.direction = arg1;
    auto* object_15 = g_E188A8.get();
    auto* session = &object_15->field_1EF0;
    if (object_15->field_1EF0.role == 2) {
        exe::Session_SendMessageToSecondaryFirstPeer(session, &sessionMessage);
    }
    else {
        exe::Session_ReceivePlayerUnlockUnit(session, &sessionMessage);
    }
    self->field_454 = arg1;
    self->field_458 = arg2;
}

// 521F30
SessionMessage87* SessionMessage87_Construct(SessionMessage87* self) {
    exe::SessionMessage_ConstructBase(self, 87);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage87;
    return self;
}

// 521F60
s32 SessionMessage87_MatchesType(s32 t) {
    if (t != 87 && t != 73 && t != 70) return 0;
    return 1;
}

// 521FC0
void SessionMessage87_Destroy(SessionMessage87* self) {
    self->field_0 = kTable_SessionMessageRoot;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::mission::closeMenus), "auto_network", "FrontEnd_TeardownForSession", GAME_MEMBER(FrontEnd_TeardownForSession)},
    {EXE_ROW(fn::network::Leaderboard_ProcessReadResults), "auto_network", "Leaderboard_ProcessReadResults", GAME_MEMBER(Leaderboard_ProcessReadResults)},
    {EXE_ROW(fn::network::SessionMessage221_IsType), "auto_network", "SessionMessage221_IsType", GAME_STDCALL(SessionMessage221_IsType)},
    {EXE_ROW(fn::network::SessionMessage221_Write), "auto_network", "SessionMessage221_Write", GAME_MEMBER(SessionMessage221_Write)},
    {EXE_ROW(fn::network::SessionMessage221_Read), "auto_network", "SessionMessage221_Read", GAME_MEMBER(SessionMessage221_Read)},
    {EXE_ROW(fn::network::BSP_Session_SendPlayerUnlockUnit), "auto_network", "Session_SendPlayerUnlockUnit", GAME_MEMBER(Session_SendPlayerUnlockUnit)},
    {EXE_ROW(fn::network::BSP_SessionMessage87_Construct), "auto_network", "SessionMessage87_Construct", GAME_MEMBER(SessionMessage87_Construct)},
    {EXE_ROW(fn::network::SessionMessage87_MatchesType), "auto_network", "SessionMessage87_MatchesType", GAME_STDCALL(SessionMessage87_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage87_Destroy), "auto_network", "SessionMessage87_Destroy", GAME_MEMBER(SessionMessage87_Destroy)},
};
extern "C" const x32::Fn k3a_004FADC0 = GAME_MEMBER(Session_SendPlayerUnlockUnit); extern "C" void k3_004FADC0(x32::Cpu& c) { k3a_004FADC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DB190 = GAME_MEMBER(FrontEnd_TeardownForSession); extern "C" void k3_004DB190(x32::Cpu& c) { k3a_004DB190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
