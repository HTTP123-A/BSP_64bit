// xnetwork7ef490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork7ef490e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork7ef490e {
namespace {
// 7EF490
SessionMessage* SessionMessage_PLANESQUADRON_CREATE_Construct(SessionMessage* self, s32 arg1, Object_4* object, Object_5* object2, s32 arg4) {
    exe::NetEntityCreateMessage_Construct(self, 187, arg1, object, 1);
    self->vtable = kTable_SessionMessage;
    self->field_110.address = addressOf(exe::VehicleClass_GetRegistryId(object->vehicleClass_35C));
    const s32 value = !object2 ? 0 : object2->field_174;
    self->field_114.field_0 = u16(value);
    self->field_114.field_2 = u8(arg4);
    auto* allocate2 = as<CommandControllerStateMessage>(allocate(64u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        exe::CommandControllerStateMessage_Build(allocate2, callVirtual<s32>(object, 69));
        allocate2->field_0 = kTable_SessionMessage_;
    }
    self->commandControllerStateMessage_118.address = addressOf(allocate2);
    self->field_11C = object->field_350->field_14;
    self->field_120.items_0[0] = object->field_364;
    at<u8>(&self->field_120.field_4, 0) = object->field_369;
    return self;
}

// 7EF590
void SessionMessage_PLANESQUADRON_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_110, 10);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_114.field_0, 12);
    exe::function_7213B0(self->commandControllerStateMessage_118, bitCursor);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_11C, 0, 0, 1e+01f, 16);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_120.items_0[0], 4);
    exe::BitCursor_WriteBoolean(bitCursor, at<u8>(&self->field_120.field_4, 0));
}

// 7EF610
void SessionMessage_PLANESQUADRON_CREATE_Read(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_110, 10);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_114, 12);
    exe::function_7213C0(self->commandControllerStateMessage_118, arg1);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_11C, 0, 0, 1e+01f, 16);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_120, 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_120.field_4);
}

// 7F7450
void function_7F7450(Object_11* self) {
    self->field_14 = 2;
}

// 7F7CF0
void SessionMessageByteVec3Word_WriteBits(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    auto* object = &self->name;
    s32 value = 3;
    for (;;) {
        exe::BitCursor_WriteSignedDwordBits(bitCursor, object->items_0[0], 32);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) {
            exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_24.items_0[0], 32);
            return;
        }
        value = value2;
    }
}

// 7F7D40
void SessionMessageByteVec3Word_ReadBits(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    auto* object = &self->name;
    s32 value = 3;
    for (;;) {
        exe::BitCursor_ReadSignedDword(bitCursor, object, 32);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) {
            exe::BitCursor_ReadSignedDword(bitCursor, &self->field_24, 32);
            return;
        }
        value = value2;
    }
}

// 7F81C0
// to polish: 4 places without a name
void NoseArt_SetSelection(NoseArt* self, Object_2* object) {
    auto* object2 = &self->field_104;
    s32 value = 0;
    for (;;) {
        const s32 value2 = at<s32>(object, value * 4);
        if (at<s32>(object2, -36) != value2) {
            at<s32>(object2, -36) = value2;
            auto* child_0 = object2->field_0.get();
            if (child_0) {
                letGo(child_0);
                object2->field_0.address = 0;
            }
        }
        ++value;
        object2 = advance(object2, 4);
        if (value >= 3) return;
    }
}

// 7F8210
// to polish: 2 places without a name
void Session_ReceiveMessageE3(Session* self) {
    auto* object_16 = g_E188A8.get();
    const s32 value_1FE4 = object_16->field_1FE4;
    if (value_1FE4 == 1) {
        exe::NoseArt_SetSelection(advance(object_16, self->movcamCount284 * 280 + 1864), &self->nonce268);
        exe::function_76A9F0(&g_E188A8->field_1EF0, self, 0);
        return;
    }
    if (value_1FE4 == 2) exe::NoseArt_SetSelection(advance(object_16, self->movcamCount284 * 280 + 1864), &self->nonce268);
}

// 7F8690
void Session_SendMessageE3(Object_17* object) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 227);
    sessionMessage.field_4 = 1;
    sessionMessage.vtable = kTable_SessionMessage__;
    sessionMessage.field_24.items_0[0] = -1;
    sessionMessage.name.items_0[0] = 0;
    sessionMessage.name.field_4 = 0;
    sessionMessage.entries = 0;
    sessionMessage.name.items_0[0] = object->field_0;
    const s32 value_8 = object->field_8;
    sessionMessage.name.field_4 = object->field_4;
    auto* object_16 = g_E188A8.get();
    sessionMessage.entries = value_8;
    const s32 value = part<s32>(object_16->items_748, 4480);
    sessionMessage.field_24.items_0[0] = value;
    if (object_16->field_1FE4 != 1) {
        exe::Session_SendMessageToSecondaryFirstPeer(&object_16->field_1EF0, &sessionMessage);
        return;
    }
    exe::NoseArt_SetSelection(advance(object_16, value * 280 + 1864), &sessionMessage.name);
    exe::function_76A9F0(&g_E188A8->field_1EF0, &sessionMessage, 0);
}

// 7FBA30
void ByteListRecord_Assign(ByteListRecord* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    self->field_20 = arg1;
    self->field_24 = arg2;
    self->field_28 = arg3;
    auto* child_4 = self->field_14.field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* object = &self->field_14;
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    object->field_8 = 0;
    if (child_0 != object->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == object->field_4.get()) break;
            child_0 = child_02;
        }
    }
    if (arg5 > 0) {
        s32 value = arg5;
        for (;;) {
            auto* child_43 = object->field_4.get();
            auto* result = exe::AllocateNativeFileblockGateNode(child_43, child_43->field_4, arg4);
            exe::STL_list_GrowSizeChecked(object, 1);
            child_43->field_4.address = addressOf(result);
            ++arg4;
            const s32 value2 = value - 1;
            result->field_4->field_0.address = addressOf(result);
            if (value == 1) break;
            value = value2;
        }
    }
    self->field_2C = arg5;
}

// 80E2C0
SessionMessage* SessionMessage_SHIP_CREATE_ConstructForRead(SessionMessage* self) {
    exe::NetEntityCreateMessage_ConstructForRead(self);
    self->vtable = kTable_SessionMessage___;
    auto* allocate2 = as<Object_6>(allocate(80u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kTable_SessionMessage____;
        exe::CommandTargetDescriptor_Init(&allocate2->field_10);
        exe::CommandTargetDescriptor_Init(&allocate2->field_28);
        allocate2->field_0 = kTable_WeaponDirectorStateMessage;
        allocate2->field_47 = 0;
        allocate2->field_48 = 0.0f;
        allocate2->field_4C = 0.0f;
    }
    self->field_110.address = addressOf(allocate2);
    at<s32>(&self->field_114, 0) = kTable_SessionMessage_____;
    self->field_120.items_0[0] = -1;
    self->field_120.field_4 = 0;
    return self;
}

// 80E380
void SessionMessage_SHIP_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage___;
    exe::free(self->field_110);
    at<s32>(&self->field_114, 0) = kTable_SessionMessage_____;
    exe::NetEntityCreateMessage_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_SessionMessage_PLANESQUADRON_CREATE_Construc), "auto_network", "SessionMessage_PLANESQUADRON_CREATE_Construct", GAME_MEMBER(SessionMessage_PLANESQUADRON_CREATE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_PLANESQUADRON_CREATE_Write), "auto_network", "SessionMessage_PLANESQUADRON_CREATE_Write", GAME_MEMBER(SessionMessage_PLANESQUADRON_CREATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_PLANESQUADRON_CREATE_Read), "auto_network", "SessionMessage_PLANESQUADRON_CREATE_Read", GAME_MEMBER(SessionMessage_PLANESQUADRON_CREATE_Read)},
    {EXE_ROW(fn::network::fn_7F7450), "auto_network", "function_7F7450", GAME_MEMBER(function_7F7450)},
    {EXE_ROW(fn::network::SessionMessageByteVec3Word_WriteBits), "auto_network", "SessionMessageByteVec3Word_WriteBits", GAME_MEMBER(SessionMessageByteVec3Word_WriteBits)},
    {EXE_ROW(fn::network::SessionMessageByteVec3Word_ReadBits), "auto_network", "SessionMessageByteVec3Word_ReadBits", GAME_MEMBER(SessionMessageByteVec3Word_ReadBits)},
    {EXE_ROW(fn::other::BSP_NoseArt_SetSelection), "auto_network", "NoseArt_SetSelection", GAME_MEMBER(NoseArt_SetSelection)},
    {EXE_ROW(fn::network::BSP_Session_ReceiveMessageE3), "auto_network", "Session_ReceiveMessageE3", GAME_MEMBER(Session_ReceiveMessageE3)},
    {EXE_ROW(fn::network::BSP_Session_SendMessageE3), "auto_network", "Session_SendMessageE3", GAME_STDCALL(Session_SendMessageE3)},
    {EXE_ROW(fn::other::BSP_ByteListRecord_Assign), "auto_network", "ByteListRecord_Assign", GAME_MEMBER(ByteListRecord_Assign)},
    {EXE_ROW(fn::ships::BSP_SessionMessage_SHIP_CREATE_ConstructForRead), "auto_network", "SessionMessage_SHIP_CREATE_ConstructForRead", GAME_MEMBER(SessionMessage_SHIP_CREATE_ConstructForRead)},
    {EXE_ROW(fn::ships::BSP_SessionMessage_SHIP_CREATE_Destruct), "auto_network", "SessionMessage_SHIP_CREATE_Destruct", GAME_MEMBER(SessionMessage_SHIP_CREATE_Destruct)},
};
extern "C" const x32::Fn k3a_007EF490 = GAME_MEMBER(SessionMessage_PLANESQUADRON_CREATE_Construct); extern "C" void k3_007EF490(x32::Cpu& c) { k3a_007EF490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F81C0 = GAME_MEMBER(NoseArt_SetSelection); extern "C" void k3_007F81C0(x32::Cpu& c) { k3a_007F81C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F8210 = GAME_MEMBER(Session_ReceiveMessageE3); extern "C" void k3_007F8210(x32::Cpu& c) { k3a_007F8210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F8690 = GAME_STDCALL(Session_SendMessageE3); extern "C" void k3_007F8690(x32::Cpu& c) { k3a_007F8690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FBA30 = GAME_MEMBER(ByteListRecord_Assign); extern "C" void k3_007FBA30(x32::Cpu& c) { k3a_007FBA30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080E2C0 = GAME_MEMBER(SessionMessage_SHIP_CREATE_ConstructForRead); extern "C" void k3_0080E2C0(x32::Cpu& c) { k3a_0080E2C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080E380 = GAME_MEMBER(SessionMessage_SHIP_CREATE_Destruct); extern "C" void k3_0080E380(x32::Cpu& c) { k3a_0080E380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7450 = GAME_MEMBER(function_7F7450); extern "C" void k3_007F7450(x32::Cpu& c) { k3a_007F7450(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
