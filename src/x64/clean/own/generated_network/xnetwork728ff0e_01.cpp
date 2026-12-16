// xnetwork728ff0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork728ff0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork728ff0e {
namespace {
// 728FF0
s32 SessionMessage105_MatchesType(s32 arg1) {
    if (arg1 != 105 && arg1 != 98 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 729020
SessionMessage* function_729020(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage;
    exe::NetEntityCreateMessage_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 729190
s32 SessionMessage_S_T_GUN_FIRE_IsType(s32 arg1) {
    if (arg1 != 176 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 7291C0
void SessionMessage_S_T_GUN_FIRE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction.field_0);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->entries, 0, 1, 0x40490fdb, 10);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x40490fdb, 10);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_28, 5);
    exe::BitCursor_WriteSignedWordBits(bitCursor, self->field_38, 16);
    exe::BitCursor_WriteBoolean(bitCursor, self->position.field_0);
    if (self->position.field_0 != 0) {
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_30, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_34, 0, 1, 0x7f7fffff, 32);
    }
    exe::BitCursor_WriteBoolean(bitCursor, self->field_3A.field_0);
    if (self->field_3A.field_0 != 0) exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(&self->field_3A, 2), 0, 1, 0x7f7fffff, 32);
}

// 7292C0
void SessionMessage_S_T_GUN_FIRE_Read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->entries, 0, 1, 0x40490fdb, 10);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_24, 0, 1, 0x40490fdb, 10);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_28, 5);
    exe::BitCursor_ReadUnsignedWord(bitCursor, &self->field_38, 16);
    auto* object = &self->position;
    exe::BitCursor_ReadBoolean(bitCursor, object);
    if (object->field_0 != 0) {
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_30, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_34, 0, 1, 0x7f7fffff, 32);
    }
    auto* object2 = &self->field_3A;
    exe::BitCursor_ReadBoolean(bitCursor, object2);
    if (object2->field_0 != 0) exe::BitCursor_ReadNumericFloat(bitCursor, advance(&self->field_3A, 2), 0, 1, 0x7f7fffff, 32);
}

// 72A190
// to polish: 2 places without a name
Object_7* SessionMessage_GUN_CREATE_CreateEntity(SessionMessage* self) {
    auto* resolveAndActivate = exe::DeviceClass_ResolveAndActivate(at<u16>(&self->direction, 2), 0);
    auto* result = callVirtual<Object_7*>(resolveAndActivate, 10, {at<u16>(&self->direction, 0)});
    result->field_38C = self->field_111;
    result->field_3B8 = self->field_120;
    return result;
}

// 72A1D0
// to polish: 2 places without a name
SessionMessage* SessionMessage_GUN_CREATE_Construct(SessionMessage* self, s32 arg1, Object_8* object, s32 arg3) {
    exe::NetEntityCreateMessage_Construct(self, 171, arg1, object, 0);
    self->vtable = kTable_SessionMessage;
    self->field_111 = u8(arg3);
    self->field_120 = object->field_3B8;
    auto* object2 = as<Object_3>(self->items_112);
    at<s32>(object2, 0) = 0;
    const s32 value = 0;
    for (s32 i = 0; i < object->field_3AC; ++i) {
        object2->field_0 = at<u16>(object->field_3A8, i * 20 + 4);
        object2 = advance(object2, 2);
    }
    self->field_110 = object->field_3FC;
    const s32 result = callVirtual<s32>(object, 23, {34});
    self->items_112[4] = result;
    if (u8(result) != 0) {
        self->field_118 = object->field_488;
        const float x = std::fmod(self->field_118, 6.2831855f);
        self->field_118 = x;
        if (-3.1415927f >= x) {
            self->field_118 = x + 6.2831855f;
        }
        else if (x > 3.1415927f) self->field_118 = x - 6.2831855f;
        self->field_11C = object->field_48C;
        const float x2 = std::fmod(self->field_11C, 6.2831855f);
        self->field_11C = x2;
        if (-3.1415927f >= x2) {
            self->field_11C = x2 + 6.2831855f;
        }
        else if (x2 > 3.1415927f) self->field_11C = x2 - 6.2831855f;
    }
    return self;
}

// 733620
s32 SessionMessage53_IsType(SessionMessage53* self, s32 arg1) {
    if (arg1 != 53 && arg1 != self->field_10) return 0;
    return 1;
}

// 733640
void SessionMessage53_Write(SessionMessage53* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->fallback00e17669);
}

// 733670
void SessionMessage53_Read(SessionMessage53* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->fallback00e17669);
}

// 7336A0
void SessionMessage53_Destroy(SessionMessage53* self) {
    self->slots = kTable_SessionMessage53;
    self->fallback00e17669.destroy();
    self->slots = kTable_SessionMessageRoot;
}

// 733720
SessionMessage* SessionMessage53_Create() {
    auto* allocate2 = as<SessionMessage>(allocate(32u));
    if (!allocate2) return nullptr;
    exe::SessionMessage_ConstructBase(allocate2, 53);
    allocate2->field_4 = 1;
    allocate2->vtable = kTable_SessionMessage53;
    allocate2->name = 0;
    at<s32>(&allocate2->direction, 0) = 0;
    return allocate2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage105_MatchesType), "auto_network", "SessionMessage105_MatchesType", GAME_STDCALL(SessionMessage105_MatchesType)},
    {EXE_ROW(fn::network::function_729020), "auto_network", "function_729020", GAME_MEMBER(function_729020)},
    {EXE_ROW(fn::network::SessionMessage_S_T_GUN_FIRE_IsType), "auto_network", "SessionMessage_S_T_GUN_FIRE_IsType", GAME_STDCALL(SessionMessage_S_T_GUN_FIRE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_S_T_GUN_FIRE_Write), "auto_network", "SessionMessage_S_T_GUN_FIRE_Write", GAME_MEMBER(SessionMessage_S_T_GUN_FIRE_Write)},
    {EXE_ROW(fn::network::SessionMessage_S_T_GUN_FIRE_Read), "auto_network", "SessionMessage_S_T_GUN_FIRE_Read", GAME_MEMBER(SessionMessage_S_T_GUN_FIRE_Read)},
    {EXE_ROW(fn::network::SessionMessage_GUN_CREATE_CreateEntity), "auto_network", "SessionMessage_GUN_CREATE_CreateEntity", GAME_MEMBER(SessionMessage_GUN_CREATE_CreateEntity)},
    {EXE_ROW(fn::weapons::BSP_SessionMessage_GUN_CREATE_Construct), "auto_network", "SessionMessage_GUN_CREATE_Construct", GAME_MEMBER(SessionMessage_GUN_CREATE_Construct)},
    {EXE_ROW(fn::network::SessionMessage53_IsType), "auto_network", "SessionMessage53_IsType", GAME_MEMBER(SessionMessage53_IsType)},
    {EXE_ROW(fn::network::SessionMessage53_Write), "auto_network", "SessionMessage53_Write", GAME_MEMBER(SessionMessage53_Write)},
    {EXE_ROW(fn::network::SessionMessage53_Read), "auto_network", "SessionMessage53_Read", GAME_MEMBER(SessionMessage53_Read)},
    {EXE_ROW(fn::network::BSP_SessionMessage53_Destroy), "auto_network", "SessionMessage53_Destroy", GAME_MEMBER(SessionMessage53_Destroy)},
    {EXE_ROW(fn::network::SessionMessage53_Create), "auto_network", "SessionMessage53_Create", GAME_STDCALL(SessionMessage53_Create)},
};
extern "C" const x32::Fn k3a_0072A1D0 = GAME_MEMBER(SessionMessage_GUN_CREATE_Construct); extern "C" void k3_0072A1D0(x32::Cpu& c) { k3a_0072A1D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007336A0 = GAME_MEMBER(SessionMessage53_Destroy); extern "C" void k3_007336A0(x32::Cpu& c) { k3a_007336A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
