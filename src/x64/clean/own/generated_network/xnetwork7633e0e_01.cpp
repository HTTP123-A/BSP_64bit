// xnetwork7633e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7633e0e_calls.h"

namespace game::xnetwork7633e0e {
namespace {
// 7633E0
SessionMessage* SessionMessage_AIRBASE_STOCKITEM_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 133;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_;
    return self;
}

// 763440
SessionMessage* SessionMessage_AIRBASE_APPEARREADYPLANE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 134;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage__;
    return self;
}

// 7634A0
SessionMessage* SessionMessage_AIRBASE_SETORDERS_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 136;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_AirOpsBlock;
    return self;
}

// 763500
SessionMessage* SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 135;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage___;
    return self;
}

// 763600
SessionMessage* SessionMessage_BOMBPLATFORM_FIRE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 177;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage____;
    return self;
}

// 763660
SessionMessage* SessionMessage_MULTIBOMBPLATFORM_GENERATE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 179;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->vtable = kText_Jn;
    return self;
}

// 7636C0
SessionMessage* SessionMessage_CATAPULT_FIRE_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 180;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage_____;
    return self;
}

// 763720
SessionMessage63* SessionMessage63_Construct(SessionMessage63* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = kTable_SessionMessage;
    self->field_10 = 63;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->field_14 = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->field_0 = kTable_SessionMessage63;
        return self;
    }
    self->field_14 = 0;
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage63;
    return self;
}

// 763790
void SessionMessage63_Destroy(SessionMessage63* self) {
    self->field_0 = kTable_SessionMessageRoot;
}

// 7637A0
s32 SessionMessage63_MatchesType(SessionMessage63* self, s32 arg1) {
    if (arg1 != 63 && arg1 != self->field_10) return 0;
    return 1;
}

// 7637C0
void SessionMessage63_Write(SessionMessage63* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_18, 4);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    if (self->field_1C != 0) {
        exe::BitCursor_WriteWordBits(bitCursor, self->field_2C, 12);
        return;
    }
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, 0x7f7fffff, 32);
}

// 763870
void SessionMessage63_Read(SessionMessage63* self, s32 arg1) {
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

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_STOCKITEM_Construct_7633E0), "auto_network", "SessionMessage_AIRBASE_STOCKITEM_Construct", GAME_MEMBER(SessionMessage_AIRBASE_STOCKITEM_Construct)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_APPEARREADYPLANE_Construc_763440), "auto_network", "SessionMessage_AIRBASE_APPEARREADYPLANE_Construct", GAME_MEMBER(SessionMessage_AIRBASE_APPEARREADYPLANE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_AIRBASE_SETORDERS_Construct), "auto_network", "SessionMessage_AIRBASE_SETORDERS_Construct", GAME_MEMBER(SessionMessage_AIRBASE_SETORDERS_Construct)},
    {EXE_ROW(fn::network::SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Construc), "auto_network", "SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Construct", GAME_MEMBER(SessionMessage_MOTHERSHIP_ELEVATOR_MOVE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_BOMBPLATFORM_FIRE_Construct), "auto_network", "SessionMessage_BOMBPLATFORM_FIRE_Construct", GAME_MEMBER(SessionMessage_BOMBPLATFORM_FIRE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_MULTIBOMBPLATFORM_GENERATE_Constr), "auto_network", "SessionMessage_MULTIBOMBPLATFORM_GENERATE_Construct", GAME_MEMBER(SessionMessage_MULTIBOMBPLATFORM_GENERATE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_CATAPULT_FIRE_Construct_7636C0), "auto_network", "SessionMessage_CATAPULT_FIRE_Construct", GAME_MEMBER(SessionMessage_CATAPULT_FIRE_Construct)},
    {EXE_ROW(fn::network::SessionMessage63_Construct), "auto_network", "SessionMessage63_Construct", GAME_MEMBER(SessionMessage63_Construct)},
    {EXE_ROW(fn::network::SessionMessage63_Destroy), "auto_network", "SessionMessage63_Destroy", GAME_MEMBER(SessionMessage63_Destroy)},
    {EXE_ROW(fn::network::SessionMessage63_MatchesType), "auto_network", "SessionMessage63_MatchesType", GAME_MEMBER(SessionMessage63_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage63_Write), "auto_network", "SessionMessage63_Write", GAME_MEMBER(SessionMessage63_Write)},
    {EXE_ROW(fn::network::SessionMessage63_Read), "auto_network", "SessionMessage63_Read", GAME_MEMBER(SessionMessage63_Read)},
};
const bool installed = install(rows);
}  // namespace
}
