// xnetwork75b220e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75b220e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork75b220e {
namespace {
// 75B220
SessionMessage* SessionMessage_PLAYERSPAWNPOINT_SETACTIVE_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    part<u16>(self->name.movieKeyframe_0, 0) = 0;
    self->field_4 = 1;
    part<u8>(self->name.movieKeyframe_0, 2) = 0;
    self->vtable = kTable_LuaBinding;
    self->entries = 1;
    at<s32>(self, 28) = 0;
    return self;
}

// 75B260
s32 SessionMessage_PLAYERSPAWNPOINT_SETACTIVE_IsType(s32 arg1) {
    if (arg1 != 191 && arg1 != 70) return 0;
    return 1;
}

// 75B2A0
SessionMessage* SessionMessage_MOVCAMNEW_ADDPOSITION_ConstructForRead(SessionMessage* self) {
    self->mode = 0;
    self->source = 0;
    self->sender = 0;
    self->kind = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage;
    self->name.movieKeyframe_0.address = 0;
    at<u8>(self, 28) = 0;
    return self;
}

// 75B2D0
void SessionMessage_MOVCAMNEW_ADDPOSITION_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage;
    if (at<u8>(self, 28) != 0) {
        auto* movieKeyframe_0 = self->name.movieKeyframe_0.get();
        if (movieKeyframe_0) callVirtual(movieKeyframe_0, 0, {1});
    }
    self->vtable = kTable_SessionMessageRoot;
}

// 75B330
s32 SessionMessage_MOVCAMNEW_ADDPOSITION_IsType(SessionMessage* self, s32 arg1) {
    if (arg1 != 51 && arg1 != self->kind) return 0;
    return 1;
}

// 75B350
void SessionMessage_MOVCAMNEW_ADDPOSITION_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::MovieKeyframe_WriteBits(self->name.movieKeyframe_0, bitCursor);
}

// 75B380
void SessionMessage_MOVCAMNEW_ADDPOSITION_Read(SessionMessage* self, s32 arg1) {
    exe::BitCursor_ReadUnsignedByte(arg1 + 4, &self->kind, 8);
    auto* allocate2 = as<MovieCameraKeyframe>(allocate(260u));
    MovieKeyframe* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MovieCameraKeyframe_Construct(allocate2);
    }
    self->name.movieKeyframe_0.address = addressOf(construct);
    exe::MovieKeyframe_ReadBits(construct, arg1);
    at<u8>(self, 28) = 1;
}

// 75B430
SessionMessage* SessionMessage_ConstructBase(SessionMessage* self, s32 arg1) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage_;
    self->kind = u8(arg1);
    auto* object_6 = g_E188A8.get();
    const s32 value_18EC = object_6->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_6, value_18EC * 4 + 6348);
        return self;
    }
    self->sender = 0;
    return self;
}

// 75B480
void SessionMessage_WriteExtendedHeader(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, part<u16>(self->name.movieKeyframe_0, 0), 12);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->name.movieKeyframe_0, 2));
}

// 75B4C0
void SessionMessage_ReadExtendedHeader(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, advance(&self->name, 2));
}

// 75B860
SessionMessage* SessionMessage_ConstructModeZero(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, arg1);
    self->vtable = kTable_SessionMessage__;
    self->field_4 = 0;
    return self;
}

// 75B8A0
SessionMessage* SessionMessage_ConstructModeTwo(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, arg1);
    self->vtable = kTable_SessionMessage___;
    self->field_4 = 2;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_PLAYERSPAWNPOINT_SETACTIVE_Constr), "auto_network", "SessionMessage_PLAYERSPAWNPOINT_SETACTIVE_ConstructForRead", GAME_MEMBER(SessionMessage_PLAYERSPAWNPOINT_SETACTIVE_ConstructForRead)},
    {EXE_ROW(fn::network::SessionMessage_PLAYERSPAWNPOINT_SETACTIVE_IsType), "auto_network", "SessionMessage_PLAYERSPAWNPOINT_SETACTIVE_IsType", GAME_STDCALL(SessionMessage_PLAYERSPAWNPOINT_SETACTIVE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAMNEW_ADDPOSITION_ConstructFo), "auto_network", "SessionMessage_MOVCAMNEW_ADDPOSITION_ConstructForRead", GAME_MEMBER(SessionMessage_MOVCAMNEW_ADDPOSITION_ConstructForRead)},
    {EXE_ROW(fn::network::BSP_SessionMessage_MOVCAMNEW_ADDPOSITION_Destruc), "auto_network", "SessionMessage_MOVCAMNEW_ADDPOSITION_Destruct", GAME_MEMBER(SessionMessage_MOVCAMNEW_ADDPOSITION_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAMNEW_ADDPOSITION_IsType), "auto_network", "SessionMessage_MOVCAMNEW_ADDPOSITION_IsType", GAME_MEMBER(SessionMessage_MOVCAMNEW_ADDPOSITION_IsType)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAMNEW_ADDPOSITION_Write), "auto_network", "SessionMessage_MOVCAMNEW_ADDPOSITION_Write", GAME_MEMBER(SessionMessage_MOVCAMNEW_ADDPOSITION_Write)},
    {EXE_ROW(fn::network::SessionMessage_MOVCAMNEW_ADDPOSITION_Read), "auto_network", "SessionMessage_MOVCAMNEW_ADDPOSITION_Read", GAME_MEMBER(SessionMessage_MOVCAMNEW_ADDPOSITION_Read)},
    {EXE_ROW(fn::message::construct), "auto_network", "SessionMessage_ConstructBase", GAME_MEMBER(SessionMessage_ConstructBase)},
    {EXE_ROW(fn::network::BSP_SessionMessage_WriteExtendedHeader), "auto_network", "SessionMessage_WriteExtendedHeader", GAME_MEMBER(SessionMessage_WriteExtendedHeader)},
    {EXE_ROW(fn::message::readHeader), "auto_network", "SessionMessage_ReadExtendedHeader", GAME_MEMBER(SessionMessage_ReadExtendedHeader)},
    {EXE_ROW(fn::network::SessionMessage_ConstructModeZero), "auto_network", "SessionMessage_ConstructModeZero", GAME_MEMBER(SessionMessage_ConstructModeZero)},
    {EXE_ROW(fn::network::SessionMessage_ConstructModeTwo), "auto_network", "SessionMessage_ConstructModeTwo", GAME_MEMBER(SessionMessage_ConstructModeTwo)},
};
extern "C" const x32::Fn k3a_0075B2D0 = GAME_MEMBER(SessionMessage_MOVCAMNEW_ADDPOSITION_Destruct); extern "C" void k3_0075B2D0(x32::Cpu& c) { k3a_0075B2D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0075B480 = GAME_MEMBER(SessionMessage_WriteExtendedHeader); extern "C" void k3_0075B480(x32::Cpu& c) { k3a_0075B480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0075B4C0 = GAME_MEMBER(SessionMessage_ReadExtendedHeader); extern "C" void k3_0075B4C0(x32::Cpu& c) { k3a_0075B4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0075B430 = GAME_MEMBER(SessionMessage_ConstructBase); extern "C" void k3_0075B430(x32::Cpu& c) { k3a_0075B430(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
