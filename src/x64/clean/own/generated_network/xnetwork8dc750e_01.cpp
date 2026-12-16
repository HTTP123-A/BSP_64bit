// xnetwork8dc750e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8dc750e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork8dc750e {
namespace {
// 8DC750
void SessionMessage56_Read(SessionMessage56* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_20);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_28, 2);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_2C);
}

// 8DC7A0
void SessionMessage56_Destroy(SessionMessage56* self) {
    self->field_0 = kTable_SessionMessage56;
    self->field_20.destroy();
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 8DC840
SessionMessage57* SessionMessage57_Construct(SessionMessage57* self) {
    exe::SessionMessage_ConstructBase(self, 57);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage57;
    self->field_18.length = 0;
    self->field_18.characters.address = 0;
    return self;
}

// 8DC870
s32 SessionMessage57_MatchesType(SessionMessage57* self, s32 arg1) {
    if (arg1 != 57 && arg1 != 54 && arg1 != self->field_10) return 0;
    return 1;
}

// 8DC8A0
void SessionMessage57_Write(SessionMessage57* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_20, 12);
}

// 8DC8E0
void SessionMessage57_Read(SessionMessage57* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_20, 12);
}

// 8DC920
// to polish: 4 places without a name
s32 SessionMessage57_HandleAvailable(SessionMessage57* self) {
    if (g_E188A8->field_21A4 != 0) {
        const s32 value_20 = self->field_20;
        s32 value{};
        if (value_20 >= g_F89A10) {
            value = at<s32>(g_F89AA8, (value_20 - g_F89A60) * 16 + 12);
        }
        else {
            value = at<s32>(g_F89A54, (value_20 - g_F89A0C) * 16 + 12);
        }
        if (value != 0) return 1;
    }
    return 0;
}

// 8DC980
void SessionMessage57_Destroy(SessionMessage57* self) {
    self->field_0 = kTable_SessionMessage57;
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 8DCA00
SessionMessage58* SessionMessage58_Construct(SessionMessage58* self) {
    exe::SessionMessage_ConstructBase(self, 58);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage58;
    self->field_18.length = 0;
    self->field_18.characters.address = 0;
    return self;
}

// 8DCA30
s32 SessionMessage58_MatchesType(SessionMessage58* self, s32 arg1) {
    if (arg1 != 58 && arg1 != 54 && arg1 != self->field_10) return 0;
    return 1;
}

// 8DCB40
void SessionMessage58_Destroy(SessionMessage58* self) {
    self->field_0 = kTable_SessionMessage58;
    self->field_18.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 8DCBC0
SessionMessage59* SessionMessage59_Construct(SessionMessage59* self) {
    exe::SessionMessage_ConstructBase(self, 59);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage59;
    self->field_18 = 0;
    self->field_1C = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage56_Read), "auto_network", "SessionMessage56_Read", GAME_MEMBER(SessionMessage56_Read)},
    {EXE_ROW(fn::mission::messageAddEnd), "auto_network", "SessionMessage56_Destroy", GAME_MEMBER(SessionMessage56_Destroy)},
    {EXE_ROW(fn::network::BSP_SessionMessage57_Construct), "auto_network", "SessionMessage57_Construct", GAME_MEMBER(SessionMessage57_Construct)},
    {EXE_ROW(fn::network::SessionMessage57_MatchesType), "auto_network", "SessionMessage57_MatchesType", GAME_MEMBER(SessionMessage57_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage57_Write), "auto_network", "SessionMessage57_Write", GAME_MEMBER(SessionMessage57_Write)},
    {EXE_ROW(fn::network::SessionMessage57_Read), "auto_network", "SessionMessage57_Read", GAME_MEMBER(SessionMessage57_Read)},
    {EXE_ROW(fn::network::SessionMessage57_HandleAvailable), "auto_network", "SessionMessage57_HandleAvailable", GAME_MEMBER(SessionMessage57_HandleAvailable)},
    {EXE_ROW(fn::network::BSP_SessionMessage57_Destroy), "auto_network", "SessionMessage57_Destroy", GAME_MEMBER(SessionMessage57_Destroy)},
    {EXE_ROW(fn::network::BSP_SessionMessage58_Construct), "auto_network", "SessionMessage58_Construct", GAME_MEMBER(SessionMessage58_Construct)},
    {EXE_ROW(fn::network::SessionMessage58_MatchesType), "auto_network", "SessionMessage58_MatchesType", GAME_MEMBER(SessionMessage58_MatchesType)},
    {EXE_ROW(fn::network::BSP_SessionMessage58_Destroy), "auto_network", "SessionMessage58_Destroy", GAME_MEMBER(SessionMessage58_Destroy)},
    {EXE_ROW(fn::network::BSP_SessionMessage59_Construct), "auto_network", "SessionMessage59_Construct", GAME_MEMBER(SessionMessage59_Construct)},
};
extern "C" const x32::Fn k3a_008DC840 = GAME_MEMBER(SessionMessage57_Construct); extern "C" void k3_008DC840(x32::Cpu& c) { k3a_008DC840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DC980 = GAME_MEMBER(SessionMessage57_Destroy); extern "C" void k3_008DC980(x32::Cpu& c) { k3a_008DC980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DCA00 = GAME_MEMBER(SessionMessage58_Construct); extern "C" void k3_008DCA00(x32::Cpu& c) { k3a_008DCA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DCB40 = GAME_MEMBER(SessionMessage58_Destroy); extern "C" void k3_008DCB40(x32::Cpu& c) { k3a_008DCB40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DCBC0 = GAME_MEMBER(SessionMessage59_Construct); extern "C" void k3_008DCBC0(x32::Cpu& c) { k3a_008DCBC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
