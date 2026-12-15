// xshared7aba30_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared7aba30_calls.h"

namespace game::xshared7aba30 {
namespace {
// 7ABA30
BombProjectile* function_7ABA30(MParatrooper* self, u32 arg1) {
    auto* bombProjectile = as<BombProjectile>(advance(self, -784));
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

// 7ABA40
BombProjectile* function_7ABA40(MParatrooper* self, u32 arg1) {
    auto* bombProjectile = as<BombProjectile>(advance(self, -16));
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

// 7AC960
s32 function_7AC960() {
    return 0;
}

// 7AC970
s32 path_source_zero() {
    return 0;
}

// 7AD070
s32 function_7AD070(Object_3* self, u32 index) {
    auto* child_8 = self->field_8.get();
    if (child_8 && index < u32(self->field_C - s32(addressOf(child_8)) >> 2)) return child_8[s32(index)];
    return self->field_8.get()[s32(index)];
}

// 7AD940
void write_path_insert(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 32);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, 0x7f7fffff, 32);
}

// 7AD990
void read_path_insert(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->direction);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 32);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, 0x7f7fffff, 32);
}

// 7B0B00
s32 PathComponent_SavePoints(PathComponent* self, Object_7* archive) {
    callVirtual(archive, 1, {0, kText_pathBaseEntity});
    exe::Point3PtrArray_SaveToArchive(self, archive);
    return callVirtual<s32>(archive, 2);
}

// 7B0B90
void path_entity_noop(u32) {

}

// 7B0C90
u32 read_path_create_points(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        const u32 value_114 = self->field_114;
        if (value_114 == 0u) return value_114;
        const u32 value3 = (self->field_118 - s32(value_114)) / 12;
        const u32 value4 = value3;
        if (value >= value4) return value4;
        const u32 value_1142 = self->field_114;
        exe::BitCursor_ReadNumericFloatArray(arg1 + 4, s32(self->field_114) + value2, 3, 0, 1, 0x7f7fffff, 32);
        ++value;
        value2 += 12;
    }
}

// 7B0D30
s32 PathEntity_SaveEntityAndPoints(PathEntity* self, Object_7* archive) {
    exe::GameEntity_SaveThinkTimingRoles(self, archive);
    callVirtual(archive, 1, {0, kText_pathBaseEntity});
    exe::Point3PtrArray_SaveToArchive(&self->field_1E4, archive);
    return callVirtual<s32>(archive, 2);
}

// 7B0DA0
void function_7B0DA0(u32) {

}

// 7B0DB0
s32 function_7B0DB0(EntityPathSource* self) {
    return self->field_8;
}

// 7B0ED0
EntityPathSource* function_7B0ED0(EntityPathSource* self, u32 arg1) {
    self->field_0 = kTable_OwnedPointsPathSource;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7B1010
s32 path_cursor_index(EntityPathSource* self) {
    return self->field_8;
}

// 7B1050
EntityPathSource* function_7B1050(EntityPathSource* self, u32 arg1) {
    self->field_0 = kTable_OwnedPointsPathSource;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7B1BE0
void PathComponent_Destruct(PathComponent* self) {
    self->vtable00 = kText_x;
    exe::Point3PtrArray_Destruct(self);
}

// 7B2920
Point3PtrArray* function_7B2920(Point3PtrArray* self, u32 arg1) {
    self->field_0 = kText_x;
    exe::Point3PtrArray_Destruct(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7B2B70
s32 function_7B2B70(OwnedPointsPathSource* self) {
    const s32 value_C = self->field_C;
    if (value_C == 0) return value_C;
    const s32 value = (self->field_10 - value_C) / 12;
    return value;
}

// 7B32C0
s32 NetPath_Sub170_Slot0() {
    return 18;
}

// 7B32D0
void NetPath_Slot180_Noop(u32) {

}

// 7B32E0
void NetPath_Slot18C_Noop(u32) {

}

// 7B3350
s32 PathReplicator_EntityNetId(NetPath* self) {
    auto* child_14 = self->field_14.get();
    return (addressOf(child_14) & 0xFFFF0000u) | child_14->field_174;
}

// 7B3DB0
void TRIV_body() {

}

// 7B3DC0
void BotTaskState_Base_Exit() {

}

x32::Rep rows[] = {
    {0x7ABA30, "lanec_shared", "function_7ABA30", GAME_MEMBER(function_7ABA30)},
    {0x7ABA40, "lanec_shared", "function_7ABA40", GAME_MEMBER(function_7ABA40)},
    {0x7AC960, "lanec_shared", "function_7AC960", GAME_STDCALL(function_7AC960)},
    {0x7AC970, "lanec_shared", "path_source_zero", GAME_STDCALL(path_source_zero)},
    {0x7AD070, "lanec_shared", "function_7AD070", GAME_MEMBER(function_7AD070)},
    {0x7AD940, "lanec_shared", "write_path_insert", GAME_MEMBER(write_path_insert)},
    {0x7AD990, "lanec_shared", "read_path_insert", GAME_MEMBER(read_path_insert)},
    {0x7B0B00, "lanec_shared", "PathComponent_SavePoints", GAME_MEMBER(PathComponent_SavePoints)},
    {0x7B0B90, "lanec_shared", "path_entity_noop", GAME_STDCALL(path_entity_noop)},
    {0x7B0C90, "lanec_shared", "read_path_create_points", GAME_MEMBER(read_path_create_points)},
    {0x7B0D30, "lanec_shared", "PathEntity_SaveEntityAndPoints", GAME_MEMBER(PathEntity_SaveEntityAndPoints)},
    {0x7B0DA0, "lanec_shared", "function_7B0DA0", GAME_STDCALL(function_7B0DA0)},
    {0x7B0DB0, "lanec_shared", "function_7B0DB0", GAME_MEMBER(function_7B0DB0)},
    {0x7B0ED0, "lanec_shared", "function_7B0ED0", GAME_MEMBER(function_7B0ED0)},
    {0x7B1010, "lanec_shared", "path_cursor_index", GAME_MEMBER(path_cursor_index)},
    {0x7B1050, "lanec_shared", "function_7B1050", GAME_MEMBER(function_7B1050)},
    {0x7B1BE0, "lanec_shared", "PathComponent_Destruct", GAME_MEMBER(PathComponent_Destruct)},
    {0x7B2920, "lanec_shared", "function_7B2920", GAME_MEMBER(function_7B2920)},
    {0x7B2B70, "lanec_shared", "function_7B2B70", GAME_MEMBER(function_7B2B70)},
    {0x7B32C0, "lanec_shared", "NetPath_Sub170_Slot0", GAME_STDCALL(NetPath_Sub170_Slot0)},
    {0x7B32D0, "lanec_shared", "NetPath_Slot180_Noop", GAME_STDCALL(NetPath_Slot180_Noop)},
    {0x7B32E0, "lanec_shared", "NetPath_Slot18C_Noop", GAME_STDCALL(NetPath_Slot18C_Noop)},
    {0x7B3350, "lanec_shared", "PathReplicator_EntityNetId", GAME_MEMBER(PathReplicator_EntityNetId)},
    {0x7B3DB0, "lanec_shared", "TRIV_body", GAME_STDCALL(TRIV_body)},
    {0x7B3DC0, "lanec_shared", "BotTaskState_Base_Exit", GAME_STDCALL(BotTaskState_Base_Exit)},
};
const bool installed = install(rows);
}  // namespace
}
