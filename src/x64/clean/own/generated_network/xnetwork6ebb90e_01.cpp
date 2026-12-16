// xnetwork6ebb90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork6ebb90e_calls.h"

namespace game::xnetwork6ebb90e {
namespace {
// 6EBB90
SessionMessage* SessionMessage_CATAPULT_FIRE_Construct(SessionMessage* self, Object_3* object, float x2) {
    exe::SessionMessage_ConstructBase(self, 180);
    self->name = 0;
    self->field_1A = 0;
    part<u8>(self->direction.field_0, 0) = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage;
    self->direction.field_8 = bitsOf(x2);
    part<u16>(self->direction.field_4, 0) = object->field_174;
    return self;
}

// 6EBBE0
s32 SessionMessage_CATAPULT_FIRE_IsType(s32 arg1) {
    if (arg1 != 180 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 6F2500
s32 SessionMessage_COMMANDBUILDING_SETOWNER_IsType(s32 arg1) {
    if (arg1 != 211 && arg1 != 70) return 0;
    return 1;
}

// 6F2520
void command_building_set_owner_message_write(CommandBuilding* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_1C.field_0, 6);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_20.field_0, 0));
}

// 6F2550
void command_building_set_owner_message_read(CommandBuilding* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_1C, 6);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
}

// 6F25C0
s32 SessionMessage_COMMANDBUILDING_SETLEVEL_IsType(s32 arg1) {
    if (arg1 != 212 && arg1 != 70) return 0;
    return 1;
}

// 6F25E0
void command_building_set_level_message_write(CommandBuilding* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_1C.field_0, 3);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20.field_0, 4);
}

// 6F2610
void command_building_set_level_message_read(CommandBuilding* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_1C, 3);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 4);
}

// 6F2690
s32 SessionMessage_COMMANDBUILDING_UPDATECAPTURE_IsType(s32 arg1) {
    if (arg1 != 213 && arg1 != 70) return 0;
    return 1;
}

// 6F4110
SessionMessage* SessionMessage_COMMANDBUILDING_INFERIORLIST_Construct(SessionMessage* self, Object_7* object) {
    exe::SessionMessage_ConstructBase(self, 214);
    self->name = 0;
    self->field_4 = 1;
    self->field_1A = 0;
    auto* wordArray = &self->direction;
    self->vtable = kTable_SessionMessage_;
    wordArray->field_0.address = 0;
    wordArray->field_4 = 0;
    wordArray->field_8 = 0;
    const s32 value = 0;
    for (s32 i = 0; i < object->field_4; ++i) {
        auto* child_0 = object->field_0.get();
        auto* p = as<Ref<Object_9>>(advance(child_0, i * 100 + 20));
        const s32 value2 = at<s32>(child_0, i * 100 + 20) == 0 ? 0 : (*p)->field_174;
        const s32 value3 = u16(value2);
        const s32 value_8 = wordArray->field_8;
        if (wordArray->field_4 == value_8) {
            s32 value4 = value_8 * 2;
            if (value4 <= 1) value4 = 1;
            exe::WordArray_Reserve(wordArray, value4);
        }
        auto* p2 = wordArray->field_0.get() + wordArray->field_4;
        if (p2) *p2 = u16(value3);
        ++wordArray->field_4;
    }
    return self;
}

// 6F4200
s32 SessionMessage_COMMANDBUILDING_INFERIORLIST_IsType(s32 arg1) {
    if (arg1 != 214 && arg1 != 70) return 0;
    return 1;
}

// 6F4220
void SessionMessage_COMMANDBUILDING_INFERIORLIST_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteByteBits(bitCursor, part<u8>(self->direction.field_4, 0), 8);
    for (s32 i = 0; i < self->direction.field_4; ++i) exe::BitCursor_WriteWordBits(bitCursor, self->direction.field_0.get()[i], 12);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_CATAPULT_FIRE_Construct), "auto_network", "SessionMessage_CATAPULT_FIRE_Construct", GAME_MEMBER(SessionMessage_CATAPULT_FIRE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_CATAPULT_FIRE_IsType), "auto_network", "SessionMessage_CATAPULT_FIRE_IsType", GAME_STDCALL(SessionMessage_CATAPULT_FIRE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_SETOWNER_IsType), "auto_network", "SessionMessage_COMMANDBUILDING_SETOWNER_IsType", GAME_STDCALL(SessionMessage_COMMANDBUILDING_SETOWNER_IsType)},
    {EXE_ROW(fn::network::command_building_set_owner_message_write), "auto_network", "command_building_set_owner_message_write", GAME_MEMBER(command_building_set_owner_message_write)},
    {EXE_ROW(fn::network::command_building_set_owner_message_read), "auto_network", "command_building_set_owner_message_read", GAME_MEMBER(command_building_set_owner_message_read)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_SETLEVEL_IsType), "auto_network", "SessionMessage_COMMANDBUILDING_SETLEVEL_IsType", GAME_STDCALL(SessionMessage_COMMANDBUILDING_SETLEVEL_IsType)},
    {EXE_ROW(fn::network::command_building_set_level_message_write), "auto_network", "command_building_set_level_message_write", GAME_MEMBER(command_building_set_level_message_write)},
    {EXE_ROW(fn::network::command_building_set_level_message_read), "auto_network", "command_building_set_level_message_read", GAME_MEMBER(command_building_set_level_message_read)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_UPDATECAPTURE_IsT), "auto_network", "SessionMessage_COMMANDBUILDING_UPDATECAPTURE_IsType", GAME_STDCALL(SessionMessage_COMMANDBUILDING_UPDATECAPTURE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_INFERIORLIST_Cons), "auto_network", "SessionMessage_COMMANDBUILDING_INFERIORLIST_Construct", GAME_MEMBER(SessionMessage_COMMANDBUILDING_INFERIORLIST_Construct)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_INFERIORLIST_IsTy), "auto_network", "SessionMessage_COMMANDBUILDING_INFERIORLIST_IsType", GAME_STDCALL(SessionMessage_COMMANDBUILDING_INFERIORLIST_IsType)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_INFERIORLIST_Writ), "auto_network", "SessionMessage_COMMANDBUILDING_INFERIORLIST_Write", GAME_MEMBER(SessionMessage_COMMANDBUILDING_INFERIORLIST_Write)},
};
const bool installed = install(rows);
}  // namespace
}
