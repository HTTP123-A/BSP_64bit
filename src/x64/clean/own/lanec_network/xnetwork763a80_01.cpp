// xnetwork763a80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork763a80_calls.h"

namespace game::xnetwork763a80 {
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

// 764C20
void STL_UninitFillN8(Object_8* self, s32 i, Object_9* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 764D20
SessionMessage36* SessionMessage88_ScalarDelete(SessionMessage36* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7653F0
// to polish: 4 places without a name
void STL_CopyBackward8(Object_10* object, Object_10* object2, s32 arg3) {
    if (object != object2) {
        Object_11* object3 = pointer<Object_11>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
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

// 766790
// to polish: 2 places without a name
Object_13* function_766790(Object_12* self, Object_13* object, s32 arg2, Object_14* object2, s32 arg4, Object_14* object3) {
    if (object2 != object3) {
        auto* child_8 = self->field_8.get();
        auto* object4 = object2 + (s32(addressOf(child_8) - addressOf(object3)) >> 3);
        Object_15* object5 = pointer<Object_15>(s32(addressOf(object2) - addressOf(object3)));
        for (; object3 != child_8; ++object3) {
            at<s32>(object5, s32(addressOf(object3))) = object3->field_0;
            at<s32>(object5, s32(addressOf(object3)) + 4) = object3->field_4;
        }
        self->field_8.address = addressOf(object4);
    }
    object->field_4.address = addressOf(object2);
    object->field_0 = arg2;
    return object;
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
    {0x763A80, "lanec_network", "SessionMessage64_Read", GAME_MEMBER(SessionMessage64_Read)},
    {0x763B20, "lanec_network", "SessionMessage64_ScalarDelete", GAME_MEMBER(SessionMessage64_ScalarDelete)},
    {0x763BD0, "lanec_network", "SessionMessage_PARATROOPER_LANDINGPOS_Write", GAME_MEMBER(SessionMessage_PARATROOPER_LANDINGPOS_Write)},
    {0x763C30, "lanec_network", "SessionMessage_PARATROOPER_LANDINGPOS_Read", GAME_MEMBER(SessionMessage_PARATROOPER_LANDINGPOS_Read)},
    {0x763C90, "lanec_network", "function_763C90", GAME_MEMBER(function_763C90)},
    {0x763E30, "lanec_network", "SessionMessageRoot_StoreVtable", GAME_MEMBER(SessionMessageRoot_StoreVtable)},
    {0x763EC0, "lanec_network", "function_763EC0", GAME_MEMBER(function_763EC0)},
    {0x7640B0, "lanec_network", "SessionMessage91_ScalarDelete", GAME_MEMBER(SessionMessage91_ScalarDelete)},
    {0x764200, "lanec_network", "SessionMessage94_ScalarDelete", GAME_MEMBER(SessionMessage94_ScalarDelete)},
    {0x7643C0, "lanec_network", "SessionMessage21_ScalarDelete", GAME_MEMBER(SessionMessage21_ScalarDelete)},
    {0x764470, "lanec_network", "SessionMessage22_ScalarDelete", GAME_MEMBER(SessionMessage22_ScalarDelete)},
    {0x764530, "lanec_network", "SessionMessage_HIGHLVLAI_SPAWNBANN_Write", GAME_MEMBER(SessionMessage_HIGHLVLAI_SPAWNBANN_Write)},
    {0x764560, "lanec_network", "SessionMessage_HIGHLVLAI_SPAWNBANN_Read", GAME_MEMBER(SessionMessage_HIGHLVLAI_SPAWNBANN_Read)},
    {0x764590, "lanec_network", "function_764590", GAME_MEMBER(function_764590)},
    {0x764650, "lanec_network", "function_764650", GAME_MEMBER(function_764650)},
    {0x764890, "lanec_network", "SessionMessage36_ScalarDelete", GAME_MEMBER(SessionMessage36_ScalarDelete)},
    {0x764940, "lanec_network", "function_764940", GAME_MEMBER(function_764940)},
    {0x764C20, "lanec_network", "STL_UninitFillN8", GAME_REGISTERS(STL_UninitFillN8)},
    {0x764D20, "lanec_network", "SessionMessage88_ScalarDelete", GAME_MEMBER(SessionMessage88_ScalarDelete)},
    {0x7653F0, "lanec_network", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {0x765680, "lanec_network", "SessionMessage_VOICEOVER_Write", GAME_MEMBER(SessionMessage_VOICEOVER_Write)},
    {0x7656B0, "lanec_network", "SessionMessage_VOICEOVER_Read", GAME_MEMBER(SessionMessage_VOICEOVER_Read)},
    {0x766790, "lanec_network", "function_766790", GAME_MEMBER(function_766790)},
    {0x767450, "lanec_network", "SessionMessage_VOICEDATA_IsType", GAME_STDCALL(SessionMessage_VOICEDATA_IsType)},
    {0x767970, "lanec_network", "function_767970", GAME_MEMBER(function_767970)},
};
const bool installed = install(rows);
}  // namespace
}
