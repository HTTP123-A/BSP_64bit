// xshared6e3dc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6e3dc0e_calls.h"

namespace game::xshared6e3dc0e {
namespace {
// 6E3DC0
Vec3* Slot_CopyVec3Identity(Vec3* to, Vec3* to2) {
    to->x = to2->x;
    to->y = to2->y;
    to->z = to2->z;
    return to;
}

// 6E5AB0
void MultiRack_FillDisplayRounds(MMultipleBombPlatform* self) {
    if (self->field_5D != 0) return;
    const s32 value_38C = self->field_38C;
    RefCountedPointerArray* refCountedPointerArray = pointer<RefCountedPointerArray>(self->field_3F0->field_538 + 148);
    if (value_38C >= refCountedPointerArray->field_4) exe::RefCountedPointerArray_Resize(refCountedPointerArray, value_38C + 1);
    auto* child_3F4 = self->field_3F4.get();
    struct { Object_3 part; u8 rest[60]; } local_{};
    Object_3& local = local_.part;
    std::memcpy(&local.field_80, pointer<void>(refCountedPointerArray->field_0.get()[value_38C] + 76), 64u);
    const s32 value_188 = child_3F4->field_188;
    local.field_40 = 1.0f;
    local.field_44 = 0.0f;
    local.field_48 = 0.0f;
    local.field_4C = 0.0f;
    local.field_50 = 0.0f;
    local.field_54 = 1.0f;
    local.field_58 = 0.0f;
    local.field_5C = 0.0f;
    local.field_60 = 0.0f;
    local.field_64 = 0.0f;
    local.field_68 = 1.0f;
    local.field_6C = 0.0f;
    local.field_70 = 0.0f;
    local.field_74 = 0.0f;
    local.field_78 = 0.0f;
    local.field_7C = 1.0f;
    if (value_188 > 0) {
        const s32 value = -1068 - s32(addressOf(self));
        auto* object = &self->field_514;
        s32 value2 = 0;
        while (self->field_484 > 0) {
            if (!object->observer_0) {
                const s32 value3 = at<s32>(self->field_3F4, value + s32(addressOf(object)));
                RefCountedPointerArray* refCountedPointerArray2 = pointer<RefCountedPointerArray>(self->field_3F0->field_538 + 148);
                if (value3 >= refCountedPointerArray2->field_4) exe::RefCountedPointerArray_Resize(refCountedPointerArray2, value3 + 1);
                exe::Matrix_Copy4x4X87(&local.field_80, refCountedPointerArray2->field_0.get()[value3] + 76);
                exe::Matrix_Copy4x4X87(&local.field_80, exe::Matrix_Multiply4x4(&local.field_80, &local, &local.field_40));
                auto* result = callVirtual<Observer*>(exe::BulletVisualClass_GetOrCreate(self->field_3F8->bulletVisualClass_34), 2);
                if (result) {
                    object->observer_0.address = addressOf(result);
                    exe::Observer_RegisterPair(result, &self->field_10);
                    result->field_54 = self->field_3F0->field_54;
                    result->field_58 = self->field_3F0->field_58;
                    local.field_0 = 1.0f;
                    local.field_4 = 0.0f;
                    local.field_8 = 0.0f;
                    local.field_C = 0.0f;
                    local.field_10 = 0.0f;
                    local.field_14 = 1.0f;
                    local.field_18 = 0.0f;
                    local.field_1C = 0.0f;
                    local.field_20 = 0.0f;
                    local.field_24 = 0.0f;
                    local.field_28 = 1.0f;
                    local.field_2C = 0.0f;
                    local.field_30 = 0.0f;
                    local.field_34 = 0.0f;
                    local.field_38 = 0.0f;
                    local.field_3C = 1.0f;
                    callVirtual(result, 38, {0, g_E188A8->field_19CC, &local});
                    callVirtual(result, 34, {&local.field_80});
                    callVirtual(result, 43, {self});
                    --self->field_484;
                    ++self->field_67C;
                }
            }
            ++value2;
            object = advance(object, 4);
            if (value2 >= self->field_3F4->field_188) break;
        }
    }
    self->field_680 = 0.5f;
}

// 6E7BC0
Bullet* function_6E7BC0(ProjectileTickableEntity* self, s32 extra, u32 arg1) {
    auto* bullet = as<Bullet>(advance(self, -368));
    exe::Bullet_Destruct(bullet, extra);
    if (arg1 & 1) exe::free(bullet);
    return bullet;
}

// 6E7BD0
Bullet* function_6E7BD0(ProjectileTickableEntity* self, s32 extra, u32 arg1) {
    auto* bullet = as<Bullet>(advance(self, -36));
    exe::Bullet_Destruct(bullet, extra);
    if (arg1 & 1) exe::free(bullet);
    return bullet;
}

// 6E7BE0
Bullet* function_6E7BE0(ProjectileTickableEntity* self, s32 extra, u32 arg1) {
    auto* bullet = as<Bullet>(advance(self, -16));
    exe::Bullet_Destruct(bullet, extra);
    if (arg1 & 1) exe::free(bullet);
    return bullet;
}

// 6E7BF0
Bullet* function_6E7BF0(ProjectileTickableEntity* self, s32 extra, u32 arg1) {
    auto* bullet = as<Bullet>(advance(self, -580));
    exe::Bullet_Destruct(bullet, extra);
    if (arg1 & 1) exe::free(bullet);
    return bullet;
}

// 6E7FD0
void Singleton_E199A8_ResetOnUnwind(Singleton* self) {
    g_E199A8 = 0;
    self->field_0 = kText_A;
}

// 6EA6E0
s32 function_6EA6E0() {
    return kText_MDummyTarget;
}

// 6EA750
s32 function_6EA750() {
    return kText_MParatrooper;
}

// 6EA780
void ParatrooperClass_Destruct(ParatrooperClass* self) {
    self->field_F0.destroy();
    exe::BombClass_DestructBody(self);
}

// 6F26B0
void command_building_capture_message_write(CommandBuilding* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_20, 21);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_1C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 3);
}

// 6F2700
void command_building_capture_message_read(CommandBuilding* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_20, 21);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_1C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 3);
}

// ---- functions whose arguments come in registers
void enter_6E7BC0(Cpu& c) { enterPrivate(c, 1, [&] { return function_6E7BC0(incoming<ProjectileTickableEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_6E7BD0(Cpu& c) { enterPrivate(c, 1, [&] { return function_6E7BD0(incoming<ProjectileTickableEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_6E7BE0(Cpu& c) { enterPrivate(c, 1, [&] { return function_6E7BE0(incoming<ProjectileTickableEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_6E7BF0(Cpu& c) { enterPrivate(c, 1, [&] { return function_6E7BF0(incoming<ProjectileTickableEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::Slot_CopyVec3Identity), "auto_mixed", "Slot_CopyVec3Identity", GAME_STDCALL(Slot_CopyVec3Identity)},
    {EXE_ROW(fn::mixed::MultiRack_FillDisplayRounds), "auto_mixed", "MultiRack_FillDisplayRounds", GAME_MEMBER(MultiRack_FillDisplayRounds)},
    {s32(game::exe::fn::shared::fn_6E7BC0), "auto_mixed", "function_6E7BC0", enter_6E7BC0},
    {s32(game::exe::fn::shared::fn_6E7BD0), "auto_mixed", "function_6E7BD0", enter_6E7BD0},
    {s32(game::exe::fn::shared::fn_6E7BE0), "auto_mixed", "function_6E7BE0", enter_6E7BE0},
    {s32(game::exe::fn::shared::fn_6E7BF0), "auto_mixed", "function_6E7BF0", enter_6E7BF0},
    {EXE_ROW(fn::mixed::Singleton_E199A8_ResetOnUnwind), "auto_mixed", "Singleton_E199A8_ResetOnUnwind", GAME_MEMBER(Singleton_E199A8_ResetOnUnwind)},
    {EXE_ROW(fn::mixed::function_6EA6E0), "auto_mixed", "function_6EA6E0", GAME_STDCALL(function_6EA6E0)},
    {EXE_ROW(fn::mixed::function_6EA750), "auto_mixed", "function_6EA750", GAME_STDCALL(function_6EA750)},
    {EXE_ROW(fn::mixed::ParatrooperClass_Destruct), "auto_mixed", "ParatrooperClass_Destruct", GAME_MEMBER(ParatrooperClass_Destruct)},
    {EXE_ROW(fn::mixed::command_building_capture_message_write), "auto_mixed", "command_building_capture_message_write", GAME_MEMBER(command_building_capture_message_write)},
    {EXE_ROW(fn::mixed::command_building_capture_message_read), "auto_mixed", "command_building_capture_message_read", GAME_MEMBER(command_building_capture_message_read)},
};
const bool installed = install(rows);
}  // namespace
}
