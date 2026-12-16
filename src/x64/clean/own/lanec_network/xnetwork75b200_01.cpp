// xnetwork75b200_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork75b200_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork75b200 {
namespace {
// 75B200
SessionMessage65* SessionMessage65_ScalarDelete(SessionMessage65* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75B280
LuaBinding* function_75B280(LuaBinding* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75B420
void SessionMessageRoot_StoreVtable(SessionMessageRoot* self) {
    self->slots = kTable_SessionMessageRoot;
}

// 75B830
Object_5* STL_UninitCopy8(Object_4* self, Object_4* object, Object_5* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 75B880
SessionMessage* SessionMessageModeZero_ScalarDelete(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75B900
SessionMessage* function_75B900(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75BD30
SessionMessage* function_75BD30(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75BDE0
SessionMessage78* SessionMessage78_ScalarDelete(SessionMessage78* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75BF60
void SessionMessage80_Write(PlaneSquadron* self, BitCursor* c) {
    exe::BitCursor_WriteByteBits(c, self->field_10, 8);
    exe::BitCursor_WriteWordBits(c, self->field_18, 12);
    exe::BitCursor_WriteBoolean(c, self->field_1A);
    exe::BitCursor_WriteBoolean(c, self->field_1C);
    exe::BitCursor_WriteSignedDwordBits(c, self->field_20, 4);
}

// 75C000
PlaneSquadron* SessionMessage80_ScalarDelete(PlaneSquadron* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75C360
SessionMessage85* SessionMessage85_ScalarDelete(SessionMessage85* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75C430
SessionMessage99* SessionMessage99_ScalarDelete(SessionMessage99* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75C500
SessionMessage100* SessionMessage100_ScalarDelete(SessionMessage100* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75C620
SessionMessage102* SessionMessage102_ScalarDelete(SessionMessage102* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75C860
void SessionMessage_FORMATION_LEAVE_Write(UnitGroup* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_18, 12);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1A);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_20, 12);
}

// 75C8B0
void SessionMessage_FORMATION_LEAVE_Read(UnitGroup* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_18, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1A);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_20, 12);
}

// 75CA00
SessionMessage97* SessionMessage97_ScalarDelete(SessionMessage97* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75CA20
SessionMessage* CG_scalar_deleting_dtor_75CA20(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75CA40
UnitGroup* CG_scalar_deleting_dtor_75CA40(UnitGroup* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75CA60
SessionMessage82* SessionMessage82_ScalarDelete(SessionMessage82* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75CE40
SessionMessage15* SessionMessage15_ScalarDelete(SessionMessage15* self, u32 arg1) {
    self->bytes = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75CE60
SessionMessage16* SessionMessage16_ScalarDelete(SessionMessage16* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75CFF0
SessionMessage03* SessionMessage03_ScalarDelete(SessionMessage03* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75D2C0
SessionMessage05* SessionMessage05_ScalarDelete(SessionMessage05* self, u32 arg1) {
    self->slots = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 75D370
void SessionMessage14_Write(Session* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->phase248, 8);
    exe::BitCursor_WriteBoolean(bitCursor, self->nonce268);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage65_ScalarDelete), "lanec_network", "SessionMessage65_ScalarDelete", GAME_MEMBER(SessionMessage65_ScalarDelete)},
    {EXE_ROW(fn::network::function_75B280), "lanec_network", "function_75B280", GAME_MEMBER(function_75B280)},
    {EXE_ROW(fn::network::BSP_SessionMessageRoot_StoreVtable_0075b420), "lanec_network", "SessionMessageRoot_StoreVtable", GAME_MEMBER(SessionMessageRoot_StoreVtable)},
    {EXE_ROW(fn::network::STL_UninitCopy8), "lanec_network", "STL_UninitCopy8", GAME_REGISTERS(STL_UninitCopy8)},
    {EXE_ROW(fn::network::SessionMessageModeZero_ScalarDelete), "lanec_network", "SessionMessageModeZero_ScalarDelete", GAME_MEMBER(SessionMessageModeZero_ScalarDelete)},
    {EXE_ROW(fn::network::function_75B900), "lanec_network", "function_75B900", GAME_MEMBER(function_75B900)},
    {EXE_ROW(fn::network::function_75BD30), "lanec_network", "function_75BD30", GAME_MEMBER(function_75BD30)},
    {EXE_ROW(fn::network::SessionMessage78_ScalarDelete), "lanec_network", "SessionMessage78_ScalarDelete", GAME_MEMBER(SessionMessage78_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage80_Write), "lanec_network", "SessionMessage80_Write", GAME_MEMBER(SessionMessage80_Write)},
    {EXE_ROW(fn::network::SessionMessage80_ScalarDelete), "lanec_network", "SessionMessage80_ScalarDelete", GAME_MEMBER(SessionMessage80_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage85_ScalarDelete), "lanec_network", "SessionMessage85_ScalarDelete", GAME_MEMBER(SessionMessage85_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage99_ScalarDelete), "lanec_network", "SessionMessage99_ScalarDelete", GAME_MEMBER(SessionMessage99_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage100_ScalarDelete), "lanec_network", "SessionMessage100_ScalarDelete", GAME_MEMBER(SessionMessage100_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage102_ScalarDelete), "lanec_network", "SessionMessage102_ScalarDelete", GAME_MEMBER(SessionMessage102_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_LEAVE_Write), "lanec_network", "SessionMessage_FORMATION_LEAVE_Write", GAME_MEMBER(SessionMessage_FORMATION_LEAVE_Write)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_LEAVE_Read), "lanec_network", "SessionMessage_FORMATION_LEAVE_Read", GAME_MEMBER(SessionMessage_FORMATION_LEAVE_Read)},
    {EXE_ROW(fn::network::SessionMessage97_ScalarDelete), "lanec_network", "SessionMessage97_ScalarDelete", GAME_MEMBER(SessionMessage97_ScalarDelete)},
    {EXE_ROW(fn::network::CG_scalar_deleting_dtor_75CA20), "lanec_network", "CG_scalar_deleting_dtor_75CA20", GAME_MEMBER(CG_scalar_deleting_dtor_75CA20)},
    {EXE_ROW(fn::network::CG_scalar_deleting_dtor_75CA40), "lanec_network", "CG_scalar_deleting_dtor_75CA40", GAME_MEMBER(CG_scalar_deleting_dtor_75CA40)},
    {EXE_ROW(fn::network::SessionMessage82_ScalarDelete), "lanec_network", "SessionMessage82_ScalarDelete", GAME_MEMBER(SessionMessage82_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage15_ScalarDelete), "lanec_network", "SessionMessage15_ScalarDelete", GAME_MEMBER(SessionMessage15_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage16_ScalarDelete), "lanec_network", "SessionMessage16_ScalarDelete", GAME_MEMBER(SessionMessage16_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage03_ScalarDelete), "lanec_network", "SessionMessage03_ScalarDelete", GAME_MEMBER(SessionMessage03_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage05_ScalarDelete), "lanec_network", "SessionMessage05_ScalarDelete", GAME_MEMBER(SessionMessage05_ScalarDelete)},
    {EXE_ROW(fn::network::SessionMessage14_Write), "lanec_network", "SessionMessage14_Write", GAME_MEMBER(SessionMessage14_Write)},
};
extern "C" const x32::Fn k3a_0075B420 = GAME_MEMBER(SessionMessageRoot_StoreVtable); extern "C" void k3_0075B420(x32::Cpu& c) { k3a_0075B420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
