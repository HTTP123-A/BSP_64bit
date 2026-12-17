// xscene7ac9d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene7ac9d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7ac9d0e {
namespace {
// 7AC9D0
void* Entity_PathInterfaceForKind(Entity* self) {
    if (!self) return nullptr;
    if (!callVirtual<bool>(self, 23 /* IsKindOf */, {71})) {
        if (callVirtual<bool>(self, 23 /* IsKindOf */, {72})) return &self->field_170;
        if (callVirtual<bool>(self, 23 /* IsKindOf */, {73})) return &self->field_310;
        if (!callVirtual<bool>(self, 23 /* IsKindOf */, {74})) return nullptr;
    }
    return &self->field_1E4;
}

// 7AD330
void PathPoints_AddPointLocal(PathPoints* self, s32 extra, Vec3* to) {
    auto* entityPose_14 = self->entityPose_14.get();
    if (entityPose_14->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(entityPose_14, extra);
        entityPose_14->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_14->field_110, &entityPose_14->world);
    }
    struct { Object_3 part; u8 rest[12]; } local_{};
    Object_3& local = local_.part;
    local.field_1C.field_0 = to->x;
    local.field_20 = to->y;
    local.field_24 = to->z;
    local.field_28 = 1.0f;
    auto* transform = exe::Vector4f_Transform(&local.field_1C, &local.field_2C, &entityPose_14->field_110);
    local.field_C = transform->field_0;
    local.field_10 = transform->field_4;
    local.field_14 = transform->field_8;
    local.field_18 = transform->field_C;
    const float x = 1.0f / local.field_18;
    local.field_0 = local.field_C * x;
    local.field_4 = local.field_10 * x;
    local.field_8 = x * local.field_14;
    callVirtual(self, 2, {&local});
}

// 7AD5C0
void PathReplicator_SendPathSet(NetPath* self, s32 arg1, Vec3* to) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 217);
    sessionMessage.entries = floatOf(arg1);
    sessionMessage.field_24 = to->x;
    sessionMessage.field_28 = to->y;
    const float z = to->z;
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage;
    sessionMessage.position = z;
    exe::Session_RouteMessage(advance(self, -784), &sessionMessage, 0, 0);
}

// 7AD660
void PathReplicator_SendPathAdd(NetPath* self, Vec3* host) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 218);
    sessionMessage.entries = host->x;
    sessionMessage.field_24 = host->y;
    const float z = host->z;
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage_;
    sessionMessage.field_28 = z;
    exe::Session_RouteMessage(advance(self, -784), &sessionMessage, 0, 0);
}

// 7AD700
void PathReplicator_SendPathInsert(NetPath* self, s32 arg1, Vec3* to) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 219);
    sessionMessage.entries = floatOf(arg1);
    sessionMessage.field_24 = to->x;
    sessionMessage.field_28 = to->y;
    const float z = to->z;
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage__;
    sessionMessage.position = z;
    exe::Session_RouteMessage(advance(self, -784), &sessionMessage, 0, 0);
}

// 7AD7A0
void PathReplicator_SendPathDelete(NetPath* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 220);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_SessionMessage___;
    sessionMessage.entries = floatOf(arg1);
    exe::Session_RouteMessage(advance(self, -784), &sessionMessage, 0, 0);
}

// 7AD820
void write_path_set(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 32);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, 0x7f7fffff, 32);
}

// 7AD870
void read_path_set(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 32);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, 0x7f7fffff, 32);
}

// 7AD8C0
void write_path_add(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->entries, 3, 0, 1, 0x7f7fffff, 32);
}

// 7AD900
void read_path_add(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->entries, 3, 0, 1, 0x7f7fffff, 32);
}

// 7AD9E0
void write_path_delete(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 32);
}

// 7ADA10
void read_path_delete(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 32);
}

// ---- functions whose arguments come in registers
void enter_7AD330(Cpu& c) { enterPrivate(c, 1, [&] { return PathPoints_AddPointLocal(incoming<PathPoints*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Vec3*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::entity::pathOf), "auto_scene", "Entity_PathInterfaceForKind", GAME_MEMBER(Entity_PathInterfaceForKind)},
    {s32(game::exe::fn::other::BSP_PathPoints_AddPointLocal), "auto_scene", "PathPoints_AddPointLocal", enter_7AD330},
    {EXE_ROW(fn::scene::PathReplicator_SendPathSet), "auto_scene", "PathReplicator_SendPathSet", GAME_MEMBER(PathReplicator_SendPathSet)},
    {EXE_ROW(fn::scene::PathReplicator_SendPathAdd), "auto_scene", "PathReplicator_SendPathAdd", GAME_MEMBER(PathReplicator_SendPathAdd)},
    {EXE_ROW(fn::scene::PathReplicator_SendPathInsert), "auto_scene", "PathReplicator_SendPathInsert", GAME_MEMBER(PathReplicator_SendPathInsert)},
    {EXE_ROW(fn::scene::PathReplicator_SendPathDelete), "auto_scene", "PathReplicator_SendPathDelete", GAME_MEMBER(PathReplicator_SendPathDelete)},
    {EXE_ROW(fn::scene::write_path_set), "auto_scene", "write_path_set", GAME_MEMBER(write_path_set)},
    {EXE_ROW(fn::scene::read_path_set), "auto_scene", "read_path_set", GAME_MEMBER(read_path_set)},
    {EXE_ROW(fn::scene::write_path_add), "auto_scene", "write_path_add", GAME_MEMBER(write_path_add)},
    {EXE_ROW(fn::scene::read_path_add), "auto_scene", "read_path_add", GAME_MEMBER(read_path_add)},
    {EXE_ROW(fn::scene::write_path_delete), "auto_scene", "write_path_delete", GAME_MEMBER(write_path_delete)},
    {EXE_ROW(fn::scene::read_path_delete), "auto_scene", "read_path_delete", GAME_MEMBER(read_path_delete)},
};
extern "C" const x32::Fn k3a_007AC9D0 = GAME_MEMBER(Entity_PathInterfaceForKind); extern "C" void k3_007AC9D0(x32::Cpu& c) { k3a_007AC9D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007AD330 = &::game::xscene7ac9d0e::enter_7AD330; extern "C" void k3_007AD330(x32::Cpu& c) { k3a_007AD330(c); }   // K3 direct target (batch 6: adapter of this module)
