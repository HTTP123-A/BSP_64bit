// xnetwork764490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork764490e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork764490e {
namespace {
// 764490
SessionMessage* SessionMessage_HIGHLVLAI_SPAWNBANN_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 215;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_LuaBinding;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_LuaBinding;
    return self;
}

// 764510
s32 SessionMessage_HIGHLVLAI_SPAWNBANN_IsType(LuaBinding* self, s32 arg1) {
    if (arg1 != 215 && arg1 != self->field_10) return 0;
    return 1;
}

// 7645B0
SessionMessage* SessionMessage_SHIP_ERASEWRECK_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 156;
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
    part<u8>(self->direction, 0) = 0;
    self->field_4 = 1;
    self->vtable = kText_PFv;
    return self;
}

// 764610
s32 SessionMessage_SHIP_ERASEWRECK_IsType(s32 type) {
    if (type != 156 && type != 73 && type != 70) return 0;
    return 1;
}

// 764670
SessionMessage36* SessionMessage36_Construct(SessionMessage36* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->slots = kTable_SessionMessage;
    self->field_10 = 36;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->numeric = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->slots = kTable_SessionMessage36;
        return self;
    }
    self->numeric = 0;
    self->field_4 = 1;
    self->slots = kTable_SessionMessage36;
    return self;
}

// 7646E0
bool SessionMessage36_IsType(s32 arg1) {
    return arg1 == 36;
}

// 7647A0
void SessionMessage36_Write(SessionMessage36* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->maximum00d7a248, 3);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_1C, 2);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20.field_0, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
}

// 764820
void SessionMessage36_Read(SessionMessage36* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->maximum00d7a248, 3);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_1C, 2);
    auto* object = &self->field_20;
    exe::BitCursor_ReadNumericFloat(bitCursor, object, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, advance(object, 4), 0, 1, 0x7f7fffff, 32);
}

// 7648B0
SessionMessage* SessionMessage_WATERMINE_ARM_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 181;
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
    self->vtable = kText_Iv;
    self->field_4 = 1;
    return self;
}

// 764920
s32 SessionMessage_WATERMINE_ARM_IsType(s32 type) {
    if (type != 181 && type != 70) return 0;
    return 1;
}

// 764960
SessionMessage* SessionMessage_CAMERA_Construct(SessionMessage* self, Transform* transform, s32 arg2) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 85;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->vtable = kTable_SessionMessage85;
    self->field_4 = 0;
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    const float x_124 = transform->field_124;
    const float x_128 = transform->field_128;
    at<float>(self, 24) = transform->field_120;
    self->direction = x_124;
    self->entries = x_128;
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    self->field_24 = transform->field_110;
    self->field_28 = transform->field_114;
    self->position = transform->field_118;
    float x_1C4 = transform->field_1C4;
    const float fovAspectProduct = exe::Camera_GetFovAspectProduct(transform);
    if (fovAspectProduct > x_1C4) x_1C4 = fovAspectProduct;
    self->field_34 = u8(arg2);
    self->field_30 = x_1C4;
    return self;
}

// 764C80
SessionMessage88* SessionMessage88_Construct(SessionMessage88* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kText_Mv;
    self->field_2C = g_F87574;
    self->field_30 = g_F87578;
    self->field_34 = g_F8757C;
    self->field_24 = 0;
    self->field_28 = 0;
    part<u8>(self->field_24, 0) = 0;
    self->field_26 = 0;
    self->field_38 = 0.0f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_HIGHLVLAI_SPAWNBANN_Construct), "auto_network", "SessionMessage_HIGHLVLAI_SPAWNBANN_Construct", GAME_MEMBER(SessionMessage_HIGHLVLAI_SPAWNBANN_Construct)},
    {EXE_ROW(fn::network::SessionMessage_HIGHLVLAI_SPAWNBANN_IsType), "auto_network", "SessionMessage_HIGHLVLAI_SPAWNBANN_IsType", GAME_MEMBER(SessionMessage_HIGHLVLAI_SPAWNBANN_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_ERASEWRECK_Construct), "auto_network", "SessionMessage_SHIP_ERASEWRECK_Construct", GAME_MEMBER(SessionMessage_SHIP_ERASEWRECK_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_ERASEWRECK_IsType), "auto_network", "SessionMessage_SHIP_ERASEWRECK_IsType", GAME_STDCALL(SessionMessage_SHIP_ERASEWRECK_IsType)},
    {EXE_ROW(fn::network::SessionMessage36_Construct), "auto_network", "SessionMessage36_Construct", GAME_MEMBER(SessionMessage36_Construct)},
    {EXE_ROW(fn::network::SessionMessage36_IsType), "auto_network", "SessionMessage36_IsType", GAME_STDCALL(SessionMessage36_IsType)},
    {EXE_ROW(fn::network::SessionMessage36_Write), "auto_network", "SessionMessage36_Write", GAME_MEMBER(SessionMessage36_Write)},
    {EXE_ROW(fn::network::SessionMessage36_Read), "auto_network", "SessionMessage36_Read", GAME_MEMBER(SessionMessage36_Read)},
    {EXE_ROW(fn::ocean::BSP_SessionMessage_WATERMINE_ARM_Construct), "auto_network", "SessionMessage_WATERMINE_ARM_Construct", GAME_MEMBER(SessionMessage_WATERMINE_ARM_Construct)},
    {EXE_ROW(fn::network::SessionMessage_WATERMINE_ARM_IsType), "auto_network", "SessionMessage_WATERMINE_ARM_IsType", GAME_STDCALL(SessionMessage_WATERMINE_ARM_IsType)},
    {EXE_ROW(fn::camera::BSP_SessionMessage_CAMERA_Construct), "auto_network", "SessionMessage_CAMERA_Construct", GAME_MEMBER(SessionMessage_CAMERA_Construct)},
    {EXE_ROW(fn::network::SessionMessage88_Construct), "auto_network", "SessionMessage88_Construct", GAME_MEMBER(SessionMessage88_Construct)},
};
extern "C" const x32::Fn k3a_00764960 = GAME_MEMBER(SessionMessage_CAMERA_Construct); extern "C" void k3_00764960(x32::Cpu& c) { k3a_00764960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007648B0 = GAME_MEMBER(SessionMessage_WATERMINE_ARM_Construct); extern "C" void k3_007648B0(x32::Cpu& c) { k3a_007648B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
