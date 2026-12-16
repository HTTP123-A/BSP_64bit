// xnetwork4b5ca0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork4b5ca0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork4b5ca0e {
namespace {
// 4B5CA0
void SessionMessage83_Read(SessionMessage83* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 5);
}

// 4B5FB0
SessionMessage12* SessionMessage12_Construct(SessionMessage12* self) {
    exe::SessionMessage_ConstructBase(self, 12);
    self->field_4 = 1;
    self->field_0 = kText__0_K;
    return self;
}

// 4B5FE0
bool SessionMessage12_IsType(s32 arg1) {
    return arg1 == 12;
}

// 4B6050
SessionMessage19* SessionMessage19_Construct(SessionMessage19* self) {
    exe::SessionMessage_ConstructBase(self, 19);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage19;
    self->field_18 = 0;
    return self;
}

// 4B6080
bool SessionMessage19_IsType(s32 arg1) {
    return arg1 == 19;
}

// 4B6090
void SessionMessage19_Write(SessionMessage19* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_18);
}

// 4B60C0
void SessionMessage19_Read(SessionMessage19* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_18);
}

// 4B61C0
bool Session_IsClientStage3Or4(Session* self) {
    const s32 value_9C = self->fallbackTransport->field_9C;
    if (value_9C != 3 && value_9C != 4) return false;
    return true;
}

// 4B6210
void Session_ClearFlag27DAndSetLocalMode(Session* self) {
    if (self->field_27D != 0) exe::Session_SetMode(self, 0);
    self->field_27D = 0;
}

// 4B6260
bool NetworkSession_CountsMissionStart(NetworkSession* self) {
    if (self->field_F4 != 0 && self->field_29C == 0) return true;
    return false;
}

// 4B8B00
s32 function_4B8B00(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 96u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 96)));
}

// 4BB3E0
// to polish: block left with break
void Game_ResetLobbySlotsForMode(Game* self) {
    const s32 gameMode = self->gameMode;
    const bool yes = gameMode == 0 || gameMode == 1 || gameMode == 2 || gameMode == 3;
    auto* object = &self->field_1034;
    s32 value = 8;
    s32 value_0{};
    for (;;) {
        do {
            value_0 = object->field_0;
            if (value_0 == 3 && yes) {
                object->field_0 = 1;
            }
            else if (value_0 != 1) break;
            if (!yes) object->field_0 = 3;
        } while (false);
        object = advance(object, 280);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage83_Read), "auto_network", "SessionMessage83_Read", GAME_MEMBER(SessionMessage83_Read)},
    {EXE_ROW(fn::network::SessionMessage12_Construct), "auto_network", "SessionMessage12_Construct", GAME_MEMBER(SessionMessage12_Construct)},
    {EXE_ROW(fn::network::SessionMessage12_IsType), "auto_network", "SessionMessage12_IsType", GAME_STDCALL(SessionMessage12_IsType)},
    {EXE_ROW(fn::network::BSP_SessionMessage19_Construct), "auto_network", "SessionMessage19_Construct", GAME_MEMBER(SessionMessage19_Construct)},
    {EXE_ROW(fn::network::SessionMessage19_IsType), "auto_network", "SessionMessage19_IsType", GAME_STDCALL(SessionMessage19_IsType)},
    {EXE_ROW(fn::network::SessionMessage19_Write), "auto_network", "SessionMessage19_Write", GAME_MEMBER(SessionMessage19_Write)},
    {EXE_ROW(fn::network::SessionMessage19_Read), "auto_network", "SessionMessage19_Read", GAME_MEMBER(SessionMessage19_Read)},
    {EXE_ROW(fn::network::BSP_Session_IsClientStage3Or4), "auto_network", "Session_IsClientStage3Or4", GAME_MEMBER(Session_IsClientStage3Or4)},
    {EXE_ROW(fn::network::Session_ClearFlag27DAndSetLocalMode), "auto_network", "Session_ClearFlag27DAndSetLocalMode", GAME_MEMBER(Session_ClearFlag27DAndSetLocalMode)},
    {EXE_ROW(fn::script::BSP_NetworkSession_CountsMissionStart), "auto_network", "NetworkSession_CountsMissionStart", GAME_MEMBER(NetworkSession_CountsMissionStart)},
    {EXE_ROW(fn::network::fn_4B8B00), "auto_network", "function_4B8B00", GAME_MEMBER(function_4B8B00)},
    {EXE_ROW(fn::network::BSP_Game_ResetLobbySlotsForMode), "auto_network", "Game_ResetLobbySlotsForMode", GAME_MEMBER(Game_ResetLobbySlotsForMode)},
};
extern "C" const x32::Fn k3a_004B6050 = GAME_MEMBER(SessionMessage19_Construct); extern "C" void k3_004B6050(x32::Cpu& c) { k3a_004B6050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B8B00 = GAME_MEMBER(function_4B8B00); extern "C" void k3_004B8B00(x32::Cpu& c) { k3a_004B8B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B61C0 = GAME_MEMBER(Session_IsClientStage3Or4); extern "C" void k3_004B61C0(x32::Cpu& c) { k3a_004B61C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B6260 = GAME_MEMBER(NetworkSession_CountsMissionStart); extern "C" void k3_004B6260(x32::Cpu& c) { k3a_004B6260(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
