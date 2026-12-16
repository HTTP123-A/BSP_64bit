// xnetwork5294f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5294f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5294f0e {
namespace {
// 5294F0
void SessionMessage35_Write(HudCounters* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->ringFull, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->maxWaitUs.field_0, 4);
    if (self->maxWaitUs.field_0 == 1) exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->launches.field_0, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_1C.field_0, 3);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_24);
    const s32 value_0 = self->maxWaitUs.field_0;
    if (value_0 == 0) {
        if (self->field_24 == 0) {
            exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_40.field_4, 32);
            for (s32 i = 0; i < self->field_40.field_4; ++i) exe::BitCursor_WriteWordBits(bitCursor, self->field_40.field_0.get()[i], 12);
            exe::BitCursor_WriteOwnedString(bitCursor, &self->field_4C);
        }
    }
    else {
        const s32 value = u8(value_0 - 1);
        if (value_0 == 1 && self->field_24 == u8(value)) {
            exe::BitCursor_WriteOwnedString(bitCursor, &self->field_28);
            exe::BitCursor_WriteOwnedString(bitCursor, &self->field_30);
            exe::BitCursor_WriteBoolean(bitCursor, self->field_25);
            if (self->field_25 != 0) {
                exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_38, 3);
                exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_3C, 3);
            }
        }
    }
}

// 529980
void WordArray_Resize(WordArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::WordArray_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* p = self->field_0.get() + i;
        if (p) *p = 0;
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// 52ABE0
void SessionMessage35_Read(HudCounters* self, s32 arg1) {
    Object_2 local2{};
    local2.field_0 = arg1;
    BitCursor* bitCursor = pointer<BitCursor>(local2.field_0 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->ringFull, 8);
    auto* object = &self->maxWaitUs;
    exe::BitCursor_ReadUnsignedDword(bitCursor, object, 4);
    if (object->field_0 == 1) exe::BitCursor_ReadUnsignedDword(bitCursor, &self->launches, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_1C, 3);
    auto* p = &self->field_24;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    const s32 value_0 = object->field_0;
    if (value_0 == 0) {
        if (*p == 0) {
            Object_2 local{};
            exe::BitCursor_ReadUnsignedDword(bitCursor, &local, 32);
            auto* wordArray = &self->field_40;
            exe::WordArray_Resize(wordArray, 0);
            for (u32 i = 0u; i < u32(local.field_0); ++i) {
                exe::BitCursor_ReadWordBits(bitCursor, &local2, 12);
                const s32 value_8 = wordArray->field_8;
                if (wordArray->field_4 == value_8) {
                    s32 value = value_8 * 2;
                    if (value <= 1) value = 1;
                    exe::WordArray_Reserve(wordArray, value);
                }
                auto* p2 = wordArray->field_0.get() + wordArray->field_4;
                if (p2) *p2 = part<u16>(local2.field_0, 0);
                ++wordArray->field_4;
            }
            exe::BitCursor_ReadOwnedString(bitCursor, &self->field_4C);
        }
    }
    else if (value_0 == 1 && *p == 0) {
        exe::BitCursor_ReadOwnedString(bitCursor, &self->field_28);
        exe::BitCursor_ReadOwnedString(bitCursor, &self->field_30);
        auto* p3 = &self->field_25;
        exe::BitCursor_ReadBoolean(bitCursor, p3);
        if (*p3 != 0) {
            exe::BitCursor_ReadUnsignedDword(bitCursor, &local2, 3);
            self->field_38 = local2.field_0;
            exe::BitCursor_ReadUnsignedDword(bitCursor, &local2, 3);
            self->field_3C = local2.field_0;
        }
    }
}

// 52AEF0
SessionMessage35* SessionMessage35_Construct(SessionMessage35* self) {
    exe::SessionMessage_ConstructBase(self, 35);
    self->field_4 = 1;
    self->field_0 = kTable_HudCounters;
    self->field_28.length = 0;
    self->field_28.characters.address = 0;
    self->field_30.length = 0;
    self->field_30.characters.address = 0;
    self->field_40.field_0.address = 0;
    self->field_40.field_4 = 0;
    self->field_40.field_8 = 0;
    self->field_4C.length = 0;
    self->field_4C.characters.address = 0;
    self->field_25 = 0;
    self->field_24 = 0;
    self->field_20 = 3;
    return self;
}

// 52AF40
bool SessionMessage35_IsType(s32 arg1) {
    return arg1 == 35;
}

// 52AF50
void SessionMessage35_Destroy(SessionMessage35* self) {
    self->field_0 = kTable_HudCounters;
    self->field_4C.destroy();
    auto* wordArray = &self->field_40;
    exe::WordArray_Resize(wordArray, 0);
    exe::free(wordArray->field_0);
    self->field_30.destroy();
    self->field_28.destroy();
    self->field_0 = kTable_SessionMessageRoot;
}

// 5347C0
void SessionMessageFormation_Destruct(SessionMessageFormation* self) {
    self->field_0 = kTable_SessionMessage;
    exe::free(self->field_28);
    exe::free(self->field_2C);
    self->field_0 = kTable_SessionMessageRoot;
}

// 5347F0
s32 SessionMessageFormation_MatchesType(s32 type) {
    if (type != 120 && type != 73 && type != 70) return 0;
    return 1;
}

// 560FE0
void LeaderboardsScreen_Exit() {
    exe::Game_CancelLeaderboardRead(g_E188A8);
}

// 561250
s32 function_561250(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 64u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 64)));
}

// 561300
s32 LeaderboardsScreen_GetSelectedRow(LeaderboardsScreen* self) {
    auto* upperArrows = self->upperArrows.get();
    if (upperArrows->field_85 == 0) return self->field_B8;
    return exe::GuiListbox_GetSelectedIndex(upperArrows);
}

// 561510
s32 function_561510(Object_12* self, s32 arg1) {
    return arg1 * 64 + self->field_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage35_Write), "auto_network", "SessionMessage35_Write", GAME_MEMBER(SessionMessage35_Write)},
    {EXE_ROW(fn::other::BSP_WordArray_Resize), "auto_network", "WordArray_Resize", GAME_MEMBER(WordArray_Resize)},
    {EXE_ROW(fn::network::SessionMessage35_Read), "auto_network", "SessionMessage35_Read", GAME_MEMBER(SessionMessage35_Read)},
    {EXE_ROW(fn::network::SessionMessage35_Construct), "auto_network", "SessionMessage35_Construct", GAME_MEMBER(SessionMessage35_Construct)},
    {EXE_ROW(fn::network::SessionMessage35_IsType), "auto_network", "SessionMessage35_IsType", GAME_STDCALL(SessionMessage35_IsType)},
    {EXE_ROW(fn::network::BSP_SessionMessage35_Destroy), "auto_network", "SessionMessage35_Destroy", GAME_MEMBER(SessionMessage35_Destroy)},
    {EXE_ROW(fn::ai::BSP_SessionMessageFormation_Destruct), "auto_network", "SessionMessageFormation_Destruct", GAME_MEMBER(SessionMessageFormation_Destruct)},
    {EXE_ROW(fn::network::SessionMessageFormation_MatchesType), "auto_network", "SessionMessageFormation_MatchesType", GAME_STDCALL(SessionMessageFormation_MatchesType)},
    {EXE_ROW(fn::network::LeaderboardsScreen_Exit), "auto_network", "LeaderboardsScreen_Exit", GAME_STDCALL(LeaderboardsScreen_Exit)},
    {EXE_ROW(fn::network::fn_561250), "auto_network", "function_561250", GAME_MEMBER(function_561250)},
    {EXE_ROW(fn::other::BSP_LeaderboardsScreen_GetSelectedRow), "auto_network", "LeaderboardsScreen_GetSelectedRow", GAME_MEMBER(LeaderboardsScreen_GetSelectedRow)},
    {EXE_ROW(fn::network::fn_561510), "auto_network", "function_561510", GAME_MEMBER(function_561510)},
};
extern "C" const x32::Fn k3a_00529980 = GAME_MEMBER(WordArray_Resize); extern "C" void k3_00529980(x32::Cpu& c) { k3a_00529980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005347C0 = GAME_MEMBER(SessionMessageFormation_Destruct); extern "C" void k3_005347C0(x32::Cpu& c) { k3a_005347C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00561250 = GAME_MEMBER(function_561250); extern "C" void k3_00561250(x32::Cpu& c) { k3a_00561250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00561300 = GAME_MEMBER(LeaderboardsScreen_GetSelectedRow); extern "C" void k3_00561300(x32::Cpu& c) { k3a_00561300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00561510 = GAME_MEMBER(function_561510); extern "C" void k3_00561510(x32::Cpu& c) { k3a_00561510(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
