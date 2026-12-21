// xnetwork763a80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork763a80_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout763a80 {
namespace {
// 763A80
void SessionMessage64_Read(SessionMessage63* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_18, 4);
    auto* p = &self->field_1C;
    exe::BitCursor_ReadBoolean(bitCursor, p);
    if (*p != 0) {
        exe::BitCursor_ReadWordBits(bitCursor, &self->field_2C, 12);
        return;
    }
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_20, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_28, 0, 1, 0x7f7fffff, 32);
}

// 763B20
SessionMessage63* SessionMessage64_ScalarDelete(SessionMessage63* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 763BD0
void SessionMessage_PARATROOPER_LANDINGPOS_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->name, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->entries, 3, 0, 1, 0x7f7fffff, 32);
}

// 763C30
void SessionMessage_PARATROOPER_LANDINGPOS_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->name, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->entries, 3, 0, 1, 0x7f7fffff, 32);
}

// 763C90
SessionMessage* function_763C90(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 763E30
void SessionMessageRoot_StoreVtable(SessionMessageRoot* self) {
    self->slots = kTable_SessionMessageRoot;
}

// 763EC0
SessionMessage* function_763EC0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7640B0
LuaBinding* SessionMessage91_ScalarDelete(LuaBinding* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 764200
WeaponDirector* SessionMessage94_ScalarDelete(WeaponDirector* self, u32 arg1) {
    self->table = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7643C0
LuaBinding* SessionMessage21_ScalarDelete(LuaBinding* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 764470
LuaBinding* SessionMessage22_ScalarDelete(LuaBinding* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 764530
void SessionMessage_HIGHLVLAI_SPAWNBANN_Write(LuaBinding* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->maximum00d7a248);
}

// 764560
void SessionMessage_HIGHLVLAI_SPAWNBANN_Read(LuaBinding* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->maximum00d7a248);
}

// 764590
LuaBinding* function_764590(LuaBinding* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 764650
LuaBinding* function_764650(LuaBinding* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 764890
SessionMessage36* SessionMessage36_ScalarDelete(SessionMessage36* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 764940
SessionMessage36* function_764940(SessionMessage36* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 764D20
SessionMessage36* SessionMessage88_ScalarDelete(SessionMessage36* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 765680
void SessionMessage_VOICEOVER_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->name);
}

// 7656B0
void SessionMessage_VOICEOVER_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->name);
}

// 767450
bool SessionMessage_VOICEDATA_IsType(s32 type) {
    return type == 41;
}

// 767970
SessionMessage* function_767970(SessionMessage* self, u32 arg1) {
    const s32 value_C0 = self->field_C0;
    self->vtable = kTable_NetEntityCreateMessage;
    if (value_C0 != 0) exe::free_BF6989(value_C0);
    const s32 value_4C = self->field_4C;
    if (value_4C != 0) exe::free(value_4C);
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage64_Read), "lanec_network", "SessionMessage64_Read", GAME_MEMBER(SessionMessage64_Read)},
    {EXE_ROW(fn::network::SessionMessage64_ScalarDelete), "lanec_network", "SessionMessage64_ScalarDelete", GAME_MEMBER(SessionMessage64_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage_PARATROOPER_LANDINGPOS_Write), "lanec_network", "SessionMessage_PARATROOPER_LANDINGPOS_Write", GAME_MEMBER(SessionMessage_PARATROOPER_LANDINGPOS_Write)},
    {EXE_ROW(fn::network::SessionMessage_PARATROOPER_LANDINGPOS_Read), "lanec_network", "SessionMessage_PARATROOPER_LANDINGPOS_Read", GAME_MEMBER(SessionMessage_PARATROOPER_LANDINGPOS_Read)},
    {EXE_ROW(fn::network::function_763C90), "lanec_network", "function_763C90", GAME_MEMBER(function_763C90)},
    {EXE_ROW(fn::network::SessionMessageRoot_StoreVtable), "lanec_network", "SessionMessageRoot_StoreVtable", GAME_MEMBER(SessionMessageRoot_StoreVtable)},
    {EXE_ROW(fn::network::function_763EC0), "lanec_network", "function_763EC0", GAME_MEMBER(function_763EC0)},
    {EXE_ROW(fn::network::SessionMessage91_ScalarDelete), "lanec_network", "SessionMessage91_ScalarDelete", GAME_MEMBER(SessionMessage91_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage94_ScalarDelete), "lanec_network", "SessionMessage94_ScalarDelete", GAME_MEMBER(SessionMessage94_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage21_ScalarDelete), "lanec_network", "SessionMessage21_ScalarDelete", GAME_MEMBER(SessionMessage21_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage22_ScalarDelete), "lanec_network", "SessionMessage22_ScalarDelete", GAME_MEMBER(SessionMessage22_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage_HIGHLVLAI_SPAWNBANN_Write), "lanec_network", "SessionMessage_HIGHLVLAI_SPAWNBANN_Write", GAME_MEMBER(SessionMessage_HIGHLVLAI_SPAWNBANN_Write)},
    {EXE_ROW(fn::network::SessionMessage_HIGHLVLAI_SPAWNBANN_Read), "lanec_network", "SessionMessage_HIGHLVLAI_SPAWNBANN_Read", GAME_MEMBER(SessionMessage_HIGHLVLAI_SPAWNBANN_Read)},
    {EXE_ROW(fn::network::function_764590), "lanec_network", "function_764590", GAME_MEMBER(function_764590)},
    {EXE_ROW(fn::network::function_764650), "lanec_network", "function_764650", GAME_MEMBER(function_764650)},
    {EXE_ROW(fn::network::SessionMessage36_ScalarDelete), "lanec_network", "SessionMessage36_ScalarDelete", GAME_MEMBER(SessionMessage36_ScalarDelete)},
    {EXE_ROW(fn::network::function_764940), "lanec_network", "function_764940", GAME_MEMBER(function_764940)},
    {EXE_ROW(fn::network::SessionMessage88_ScalarDelete), "lanec_network", "SessionMessage88_ScalarDelete", GAME_MEMBER(SessionMessage88_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage_VOICEOVER_Write), "lanec_network", "SessionMessage_VOICEOVER_Write", GAME_MEMBER(SessionMessage_VOICEOVER_Write)},
    {EXE_ROW(fn::network::SessionMessage_VOICEOVER_Read), "lanec_network", "SessionMessage_VOICEOVER_Read", GAME_MEMBER(SessionMessage_VOICEOVER_Read)},
    {EXE_ROW(fn::network::SessionMessage_VOICEDATA_IsType), "lanec_network", "SessionMessage_VOICEDATA_IsType", GAME_STDCALL(SessionMessage_VOICEDATA_IsType)},
    {EXE_ROW(fn::network::function_767970), "lanec_network", "function_767970", GAME_MEMBER(function_767970)},
};
const bool installed = install(rows);
}  // namespace
}
