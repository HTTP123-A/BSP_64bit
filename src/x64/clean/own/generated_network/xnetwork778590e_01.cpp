// xnetwork778590e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork778590e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork778590e {
namespace {
// 778590
void GamePeerPairs_Reset(GamePeerPairs* self) {
    s32 value = 0;
    auto* gamePeerPairs = self;
    for (;;) {
        self->items_80[value] = 0;
        gamePeerPairs->field_40 = 0;
        gamePeerPairs->field_44 = 0;
        gamePeerPairs->field_0 = 0;
        gamePeerPairs->field_4 = 0;
        ++value;
        gamePeerPairs = advance(gamePeerPairs, 8);
        if (value >= 8) return;
    }
}

// 778610
GamePeerPairs* GamePeerPairs_Construct(GamePeerPairs* self) {
    exe::GamePeerPairs_Reset(self);
    return self;
}

// 7789D0
float function_7789D0(float x) {
    if (x > 1.0f) return 0.0f;
    if (!(-1.0f > x)) return std::acos(x);
    return 3.1415927f;
}

// 7796F0
SessionMessage* SessionMessage_ROLEOWNER_Construct(SessionMessage* self, u32 arg1, Object_4* object, Object_4* object2, s32 arg4) {
    exe::SessionMessage_ConstructBase(self, 75);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    part<u8>(self->entries.field_0, 0) = 0;
    self->field_24.field_0 = arg1;
    self->field_30 = u8(arg4);
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage75;
    self->field_28.address = addressOf(object);
    self->position.address = addressOf(object2);
    return self;
}

// 779780
SessionMessage* SessionMessage_ConstructEntityRelease(SessionMessage* self, u32 arg1) {
    exe::SessionMessage_ConstructBase(self, 79);
    self->name = 0;
    self->field_1A = 0;
    self->direction = 0;
    self->entries.field_0 = arg1;
    self->field_4 = 1;
    self->vtable = kTable_SessionMessage79;
    return self;
}

// 779850
SessionMessage* SessionMessage_RECONLEVEL_Construct(SessionMessage* self, s32 arg1, u32 arg2) {
    exe::SessionMessage_ConstructBase(self, 97);
    Object_5* object = pointer<Object_5>(s32(arg2 * 52) + arg1 + 488);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage97;
    if (object->field_10 == 0) {
        self->entries.field_0 = object->field_4;
        self->field_24.field_0 = arg2;
        return self;
    }
    self->entries.field_0 = object->field_8;
    self->field_24.field_0 = arg2;
    return self;
}

// 779E20
// to polish: 2 places without a name
void Replication_ResolvePendingCreate(Replication* self) {
    auto* child_C0 = self->field_C0.get();
    const s32 value_20 = child_C0->transform_8->field_20;
    s32 value2{};
    if (u16(value_20) == 0) {
        value2 = 0;
    }
    else {
        const s32 value3 = u16(value_20);
        s32 value{};
        Object_9* object_9{};
        if (value3 >= g_F89A10) {
            value = value3 - g_F89A60;
            object_9 = g_F89AA8.get();
        }
        else {
            value = value3 - g_F89A0C;
            object_9 = g_F89A54.get();
        }
        value2 = at<s32>(object_9, value * 16 + 12);
    }
    s32* p = pointer<s32>(self->table + 152);
    u32 local[16]{};
    const s32 setIdentity = exe::Transform_SetIdentity(child_C0->transform_8, local);
    call(u32(*p), self, {value2, g_E188A8->field_19CC, setIdentity});
    callVirtual(self, 43, {value2});
}

// 779F80
Object_12* NetEntityHolder_StampSyncTick(Object_12* object) {
    object->field_4 = g_F876B0;
    return object;
}

// 779F90
void Session_SendMessageToHost(Session* self, Object_13* object) {
    object->field_18 = self->field_174;
    exe::Session_SendMessageToSecondaryFirstPeer(as<Session>(g_E188A8->items_1EF0), object);
}

// 779FF0
u8 SessionMessage_IsPrivilegedKind(Object_14* object) {
    const s32 value_10 = object->field_10;
    if (u8(value_10) != 130 && u8(value_10) != 129 && u8(value_10) != 167 && u8(value_10) != 168 && u8(value_10) != 169) {
        const s32 result = callVirtual<s32>(object, 3, {74});
        if (u8(result) == 0) return u8(result);
    }
    return 1;
}

// 77A080
// to polish: 7 places without a name
SessionMessage* SessionMessage_FORMATION_SET_Construct(SessionMessage* self, UnitGroup* unitGroup) {
    exe::SessionMessage_ConstructBase(self, 120);
    self->name = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->direction = 0;
    self->vtable = kTable_SessionMessage;
    self->entries.field_0 = unitGroup->field_500;
    const u32 memberCount = unitGroup->memberCount;
    self->field_24.field_0 = memberCount;
    const s32 value = memberCount * 4;
    self->field_28.address = addressOf(exe::operator_new((highProductUnsigned(u32(value), 4u) != 0u ? -1 : 0) | value * 4));
    const s32 value2 = self->field_24.field_0 * 4;
    self->position.address = addressOf(exe::operator_new((highProductUnsigned(u32(value2), 4u) != 0u ? -1 : 0) | value2 * 4));
    u32 value3 = 0u;
    s32 value4 = 0;
    while (value3 < self->field_24.field_0) {
        auto* memberRecordAt = exe::UnitGroup_MemberRecordAt(unitGroup, value3);
        at<float>(self->field_28, value4) = memberRecordAt->field_10;
        ++value3;
        at<float>(self->position, value4) = memberRecordAt->field_20;
        value4 += 16;
        at<float>(self->field_28, value4 + -12) = memberRecordAt->field_14;
        at<float>(self->position, value4 + -12) = memberRecordAt->field_24;
        at<float>(self->field_28, value4 + -8) = memberRecordAt->field_18;
        at<float>(self->position, value4 + -8) = memberRecordAt->field_28;
        at<float>(self->field_28, value4 + -4) = memberRecordAt->field_1C;
        at<float>(self->position, value4 + -4) = memberRecordAt->field_2C;
    }
    return self;
}

// 77A220
void SessionMessage_FORMATION_SET_Read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 3);
    auto* object = &self->field_24;
    exe::BitCursor_ReadUnsignedDword(bitCursor, object, 8);
    const s32 value = object->field_0 * 4;
    self->field_28.address = addressOf(exe::operator_new((highProductUnsigned(u32(value), 4u) != 0u ? -1 : 0) | value * 4));
    const s32 value2 = object->field_0 * 4;
    self->position.address = addressOf(exe::operator_new((highProductUnsigned(u32(value2), 4u) != 0u ? -1 : 0) | value2 * 4));
    exe::BitCursor_ReadNumericFloatArray(bitCursor, self->field_28, object->field_0 * 4, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, self->position, object->field_0 * 4, 0, 1, 0x7f7fffff, 32);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_GamePeerPairs_Reset_00778590), "auto_network", "GamePeerPairs_Reset", GAME_MEMBER(GamePeerPairs_Reset)},
    {EXE_ROW(fn::network::BSP_GamePeerPairs_Construct_00778610), "auto_network", "GamePeerPairs_Construct", GAME_MEMBER(GamePeerPairs_Construct)},
    {EXE_ROW(fn::network::fn_7789D0), "auto_network", "function_7789D0", GAME_STDCALL(function_7789D0)},
    {EXE_ROW(fn::network::BSP_SessionMessage_ROLEOWNER_Construct), "auto_network", "SessionMessage_ROLEOWNER_Construct", GAME_MEMBER(SessionMessage_ROLEOWNER_Construct)},
    {EXE_ROW(fn::network::BSP_SessionMessage_ConstructEntityRelease), "auto_network", "SessionMessage_ConstructEntityRelease", GAME_MEMBER(SessionMessage_ConstructEntityRelease)},
    {EXE_ROW(fn::network::SessionMessage_RECONLEVEL_Construct), "auto_network", "SessionMessage_RECONLEVEL_Construct", GAME_MEMBER(SessionMessage_RECONLEVEL_Construct)},
    {EXE_ROW(fn::network::Replication_ResolvePendingCreate), "auto_network", "Replication_ResolvePendingCreate", GAME_MEMBER(Replication_ResolvePendingCreate)},
    {EXE_ROW(fn::other::BSP_NetEntityHolder_StampSyncTick), "auto_network", "NetEntityHolder_StampSyncTick", GAME_STDCALL(NetEntityHolder_StampSyncTick)},
    {EXE_ROW(fn::network::BSP_Session_SendMessageToHost), "auto_network", "Session_SendMessageToHost", GAME_MEMBER(Session_SendMessageToHost)},
    {EXE_ROW(fn::network::BSP_SessionMessage_IsPrivilegedKind), "auto_network", "SessionMessage_IsPrivilegedKind", GAME_STDCALL(SessionMessage_IsPrivilegedKind)},
    {EXE_ROW(fn::sessionMessage::fORMATIONSETConstruct), "auto_network", "SessionMessage_FORMATION_SET_Construct", GAME_MEMBER(SessionMessage_FORMATION_SET_Construct)},
    {EXE_ROW(fn::network::SessionMessage_FORMATION_SET_Read), "auto_network", "SessionMessage_FORMATION_SET_Read", GAME_MEMBER(SessionMessage_FORMATION_SET_Read)},
};
extern "C" const x32::Fn k3a_00779FF0 = GAME_STDCALL(SessionMessage_IsPrivilegedKind); extern "C" void k3_00779FF0(x32::Cpu& c) { k3a_00779FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00778610 = GAME_MEMBER(GamePeerPairs_Construct); extern "C" void k3_00778610(x32::Cpu& c) { k3a_00778610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007789D0 = GAME_STDCALL(function_7789D0); extern "C" void k3_007789D0(x32::Cpu& c) { k3a_007789D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007796F0 = GAME_MEMBER(SessionMessage_ROLEOWNER_Construct); extern "C" void k3_007796F0(x32::Cpu& c) { k3a_007796F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00779780 = GAME_MEMBER(SessionMessage_ConstructEntityRelease); extern "C" void k3_00779780(x32::Cpu& c) { k3a_00779780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00779F90 = GAME_MEMBER(Session_SendMessageToHost); extern "C" void k3_00779F90(x32::Cpu& c) { k3a_00779F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077A080 = GAME_MEMBER(SessionMessage_FORMATION_SET_Construct); extern "C" void k3_0077A080(x32::Cpu& c) { k3a_0077A080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00778590 = GAME_MEMBER(GamePeerPairs_Reset); extern "C" void k3_00778590(x32::Cpu& c) { k3a_00778590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00779F80 = GAME_STDCALL(NetEntityHolder_StampSyncTick); extern "C" void k3_00779F80(x32::Cpu& c) { k3a_00779F80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
