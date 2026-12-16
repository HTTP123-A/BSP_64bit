// xnetwork859c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork859c60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork859c60e {
namespace {
// 859C60
bool Unit_IsDamaged(Unit* self) {
    if (!(self->fullHealth > self->health)) return false;
    return true;
}

// 859C80
void SessionMessage_T_GUN_TURN_SYNC_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1D);
    callVirtual(self, 5, {bitCursor});
}

// 859FA0
void SessionMessage_T_GUN_TURN_SYNC_Read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1D);
    callVirtual(self, 6 /* Write */, {arg1});
}

// 8849A0
Object_4* clear_four_dwords(Object_4* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_0 = 0;
    return self;
}

// 8869F0
void variant_set_int(Object_5* self, s32 arg1) {
    exe::variant_clear(self);
    self->field_4 = 0;
    self->field_8 = float(arg1);
}

// 8AFEC0
s32 LuaBinding_ForceMultiScoreSend() {
    String string{};
    string.construct(pointer<char>(kText_luaMW_ForceMultiScoreSend_failed));
    string.destroy();
    if (!(g_F88294 & 1)) {
        global<u32>(game::exe::var::data::data_F88294) |= 1;
        exe::NativeString_Assign(&string, kText_luakod);
        auto* characters = string.characters.get();
        g_F88290 = 0;
        if (characters) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        }
    }
    auto* object_8 = g_E188A8.get();
    if (object_8->field_1FE4 == 1) {
        auto* child_19CC = object_8->field_19CC.get();
        auto* child_49C = child_19CC->field_49C.get();
        s32 value_498 = child_19CC->field_498;
        if (value_498 > 0) {
            for (;;) {
                const s32 value = value_498 - 1;
                child_49C->field_8->field_310 = 1;
                child_49C = child_49C->field_4.get();
                if (value_498 == 1) break;
                value_498 = value;
            }
        }
    }
    return 0;
}

// 8D3E00
void MultiLobbySettings_Destroy(MultiLobbySettings* self) {
    self->field_0 = kTable_MultiLobbyOptionRegistry;
    auto* object = &self->field_10;
    Object_17 local{};
    local.field_4.address = self->field_10.field_4->field_0.address;
    local.field_0.address = addressOf(object);
    Object_18 local2{};
    Object_19 local3{};
    Object_20* child_4{};
    s32 value_10{};
    for (;;) {
        local2.field_C.address = object->field_4.address;
        if (local.field_4.get() == local2.field_C.get()) break;
        auto* child_42 = local.field_4.get();
        auto* child_0 = &child_42->field_10;
        local2.field_4.address = child_42->field_14->field_0.address;
        local2.field_0.address = addressOf(child_0);
        for (;;) {
            child_4 = local.field_4.get();
            local3.field_4.address = child_4->field_14.address;
            if (local2.field_4.get() == local3.field_4.get()) break;
            value_10 = local2.field_4->field_10;
            if (value_10 != 0) {
                exe::free(value_10);
                local2.field_4->field_10 = 0;
            }
            exe::function_5672D0(&local2);
            child_0 = local2.field_0.get();
        }
        exe::function_569B00(&local);
    }
    auto* object2 = &self->field_34;
    local.field_4.address = self->field_34.field_4->field_0.address;
    local.field_0.address = addressOf(object2);
    auto* child_02 = object2;
    s32 value_102{};
    Object_20* child_43{};
    for (;;) {
        local3.field_4.address = object2->field_4.address;
        if (!child_02 || child_02 != object2) child_02 = local.field_0.get();
        if (local.field_4.get() == local3.field_4.get()) break;
        if (!child_02) child_02 = local.field_0.get();
        auto* child_44 = local.field_4.get();
        auto* child_03 = &child_44->field_10;
        local2.field_4.address = child_44->field_14->field_0.address;
        local2.field_0.address = addressOf(child_03);
        for (;;) {
            child_43 = local.field_4.get();
            local2.field_C.address = child_43->field_14.address;
            if (local2.field_4.get() == local2.field_C.get()) break;
            value_102 = local2.field_4->field_10;
            if (value_102 != 0) {
                exe::free(value_102);
                local2.field_4->field_10 = 0;
            }
            exe::function_5672D0(&local2);
            child_03 = local2.field_0.get();
        }
        exe::function_569B00(&local);
        child_02 = local.field_0.get();
    }
    auto* child_45 = object2->field_4.get();
    exe::function_576120(object2, &local3, object2, child_45->field_0, object2, child_45);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    auto* child_46 = self->field_28.field_4.get();
    auto* object3 = &self->field_28;
    exe::function_576740(object3, &local3, object3, *child_46, object3, child_46);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    auto* child_47 = self->field_1C.field_4.get();
    auto* object4 = &self->field_1C;
    exe::function_5761F0(object4, &local3, object4, *child_47, object4, child_47);
    exe::free(object4->field_4);
    object4->field_4.address = 0;
    object4->field_8 = 0;
    auto* child_48 = object->field_4.get();
    exe::function_576120(object, &local3, object, child_48->field_0, object, child_48);
    exe::free(object->field_4);
    auto* object5 = &self->field_4;
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_49 = object5->field_4.get();
    exe::function_5724D0(object5, &local3, object5, *child_49, object5, child_49);
    exe::free(object5->field_4);
    object5->field_4.address = 0;
    object5->field_8 = 0;
    g_F8894C = 0;
    self->field_0 = kText_A;
}

// 8DAE20
bool SessionMessage_ProcessFlagGate() {
    return g_E188A8->field_21A4 != 0;
}

// 8DC100
void SessionMessage55Entry_Destroy(SessionMessage55Entry* self) {
    self->vtable = kTable_SessionMessage55Entry;
    auto* child_0 = self->parts.field_4->field_0.get();
    auto* object = &self->parts;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) break;
        const s32 value_8 = child_0->field_8;
        if (value_8 != 0) {
            exe::free(value_8);
            child_0->field_8 = 0;
        }
        child_0 = child_0->field_0.get();
    }
    auto* child_42 = object->field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    object->field_8 = 0;
    if (child_02 != object->field_4.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == object->field_4.get()) break;
            child_02 = child_03;
        }
    }
    exe::free(object->field_4);
    object->field_4.address = 0;
    self->text.destroy();
    self->name.destroy();
}

// 8DC6A0
SessionMessage56* SessionMessage56_Construct(SessionMessage56* self) {
    exe::SessionMessage_ConstructBase(self, 56);
    self->field_4 = 1;
    self->field_0 = kTable_SessionMessage56;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    return self;
}

// 8DC6D0
s32 SessionMessage56_MatchesType(SessionMessage56* self, s32 arg1) {
    if (arg1 != 56 && arg1 != 54 && arg1 != self->field_10) return 0;
    return 1;
}

// 8DC700
void SessionMessage56_Write(SessionMessage56* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_20);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_28, 2);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_2C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Unit_IsDamaged), "auto_network", "Unit_IsDamaged", GAME_MEMBER(Unit_IsDamaged)},
    {EXE_ROW(fn::network::SessionMessage_T_GUN_TURN_SYNC_Write), "auto_network", "SessionMessage_T_GUN_TURN_SYNC_Write", GAME_MEMBER(SessionMessage_T_GUN_TURN_SYNC_Write)},
    {EXE_ROW(fn::network::SessionMessage_T_GUN_TURN_SYNC_Read), "auto_network", "SessionMessage_T_GUN_TURN_SYNC_Read", GAME_MEMBER(SessionMessage_T_GUN_TURN_SYNC_Read)},
    {EXE_ROW(fn::other::clear_four_dwords_008849a0), "auto_network", "clear_four_dwords", GAME_MEMBER(clear_four_dwords)},
    {EXE_ROW(fn::other::variant_set_int_008869f0), "auto_network", "variant_set_int", GAME_MEMBER(variant_set_int)},
    {EXE_ROW(fn::network::LuaBinding_ForceMultiScoreSend), "auto_network", "LuaBinding_ForceMultiScoreSend", GAME_STDCALL(LuaBinding_ForceMultiScoreSend)},
    {EXE_ROW(fn::network::MultiLobbySettings_Destroy), "auto_network", "MultiLobbySettings_Destroy", GAME_MEMBER(MultiLobbySettings_Destroy)},
    {EXE_ROW(fn::network::SessionMessage_ProcessFlagGate), "auto_network", "SessionMessage_ProcessFlagGate", GAME_STDCALL(SessionMessage_ProcessFlagGate)},
    {EXE_ROW(fn::network::SessionMessage55Entry_Destroy), "auto_network", "SessionMessage55Entry_Destroy", GAME_MEMBER(SessionMessage55Entry_Destroy)},
    {EXE_ROW(fn::network::BSP_SessionMessage56_Construct), "auto_network", "SessionMessage56_Construct", GAME_MEMBER(SessionMessage56_Construct)},
    {EXE_ROW(fn::network::SessionMessage56_MatchesType), "auto_network", "SessionMessage56_MatchesType", GAME_MEMBER(SessionMessage56_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage56_Write), "auto_network", "SessionMessage56_Write", GAME_MEMBER(SessionMessage56_Write)},
};
extern "C" const x32::Fn k3a_008869F0 = GAME_MEMBER(variant_set_int); extern "C" void k3_008869F0(x32::Cpu& c) { k3a_008869F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DC6A0 = GAME_MEMBER(SessionMessage56_Construct); extern "C" void k3_008DC6A0(x32::Cpu& c) { k3a_008DC6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00859C60 = GAME_MEMBER(Unit_IsDamaged); extern "C" void k3_00859C60(x32::Cpu& c) { k3a_00859C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008849A0 = GAME_MEMBER(clear_four_dwords); extern "C" void k3_008849A0(x32::Cpu& c) { k3a_008849A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
