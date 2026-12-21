// xweapons857c80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons857c80e_calls.h"
#include "own/weapons/director/state/settings.h"
#include "../auto/plain_support.h"

namespace game::xweapons857c80e {
namespace {
// 857C80
Object_4* TorpedoBoat_SEntityInit(TorpedoBoat* self) {
    exe::UnitInstance_SEntityInit(self);
    if (g_E188A8->field_19D0 != 0) {
        auto* weaponDirector_738 = self->weaponDirector_738.get();
        exe::WeaponDirector_SendSubKind2Message(weaponDirector_738, ::weapons::director::settingsOf(weaponDirector_738).orderFlags & 0xFFFFFFFBu);
    }
    auto* child_538 = self->field_538.get();
    const float x_808 = child_538->field_808;
    self->field_118C = 0;
    self->field_1188 = x_808;
    return child_538;
}

// 859950
// to be polished: plain form, because: argument nobody takes at 8599B0
void enter_859950(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word8 = memory<u32>(entry - 8), &word10 = memory<u32>(entry - 0x10), &word18 = memory<u32>(entry - 0x18);
    u32 &word20 = memory<u32>(entry - 0x20), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    word2C = esi;
    esi = ecx;
    if (memory<u32>(esi + 0x3C) == 0) goto at859970;
    ecx = memory<u32>(esi + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    word30 = 6;
    enter(c, entry - 0x30, edx, game::exe::fn::weapons::gun_build_sync_delta_00859950 + 0x18);
    if (u8(eax) != 0) goto at859A19;
at859970:
    word30 = ebx;
    word34 = ebp;
    ebp = arg1;
    eax = memory<u32>(ebp);
    { const u32 result = u32(eax); zero = result == 0; }
    word38 = edi;
    if (!zero) goto at859985;
    eax = 8;
    goto at859988;
at859985:
    eax = memory<u32>(eax + 0x20);
at859988:
    ecx = memory<u32>(esi + 0x3C);
    word3C = eax;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_UnitHasRoleSlotValue, game::exe::fn::weapons::gun_build_sync_delta_00859950 + 0x41);  // UnitHasRoleSlotValue
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    part<u8>(arg1, 0) = u8(u8(eax));
    word28 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFFD60); x0 = {}; x0.u[0] = bits; }
    eax = 0xC8u;
    word3C = eax;
    eax = word28;
    word40 = eax;
    ecx = 0x14u;
    word44 = ecx;
    word20 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3950); x0 = {}; x0.u[0] = bits; }
    edx = ecx - 0xA;
    edi = ecx - 0x11;
    ebx = ecx - 0x13;
    ecx = word20;
    word48 = ecx;
    word4C = edx;
    word18 = x0.u[0];
    edx = word18;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3AE8); x0 = {}; x0.u[0] = bits; }
    word50 = edx;
    edx = arg1;
    word54 = edi;
    word10 = x0.u[0];
    eax = word10;
    x0 = {};
    word58 = eax;
    word5C = ebx;
    word8 = x0.u[0];
    ecx = word8;
    word60 = ecx;
    word64 = edx;
    word68 = ebp;
    word6C = esi;
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_Replication_BuildSyncDelta, game::exe::fn::weapons::gun_build_sync_delta_00859950 + 0xC3);  // Replication_BuildSyncDelta
    edi = word38;
    ebp = word34;
    ebx = word30;
at859A19:
    esi = word2C;
    c.esp = entry + 8; return;
}

// 859A20
void TurningGun_WriteAimSnapshotFields(TurningGunBase* self, Ref<Object_6>* to, s32 arg2) {
    if ((self->field_3C && callVirtual<bool>(self->field_3C.get(), 23, {6})) || arg2 >= 5) return;
    const s32 value_1B0 = self->field_1B0;
    auto* to2 = (*to).get();
    const s32 value = to2 ? to2->field_20 : 8;
    const bool yes = value_1B0 != value;
    const s32 value_488 = self->field_488;
    const s32 value_498 = self->field_498;
    const s32 value_494 = self->field_494;
    struct { SessionMessage part; u8 rest[64]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    const s32 constructFromGun = exe::SessionMessage_T_GUN_TURN_SYNC_ConstructFromGun(&sessionMessage, &self->field_4BC, yes, value_494, value_498, value_488, self->field_48C, self->field_49C);
    exe::Entity_SendMessageToPeer(self, *to, constructFromGun);
    sessionMessage.vtable = kTable_SessionMessageRoot;
    exe::NetEntityHolder_StampSyncTick(to);
}

// 85A130
void TurningGun_DebugDumpFields(TurningGunBase* self, Object_8* object) {
    exe::Gun_DebugDumpFields(self, object);
    callVirtual(object, 1, {0, kText_turningGun});
    callVirtual(object, 3, {0, kText_horzAngle, 10, self->field_480});
    callVirtual(object, 3, {0, kText_vertAngle, 10, self->field_484});
    callVirtual(object, 3, {0, kText_tHorzAngle, 10, self->field_494});
    callVirtual(object, 3, {0, kText_tVertAngle, 10, self->field_498});
    callVirtual(object, 3, {0, kText_horzRotDir, 1, self->field_49C});
    callVirtual(object, 2);
}

// 862630
GunneryTargetRecord* function_862630(GunneryTargetRecord* self, u32 arg1) {
    self->field_0 = kTable_GunneryTargetRecord;
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 862C00
bool TMPL_VectorAt48_IsNonEmpty(Object_10* self) {
    const s32 value_48 = self->field_48;
    if (value_48 != 0) return self->field_4C - value_48 >> 2 != 0;
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::TorpedoBoat_SEntityInit), "auto_weapons", "TorpedoBoat_SEntityInit", GAME_MEMBER(TorpedoBoat_SEntityInit)},
    {s32(game::exe::fn::weapons::gun_build_sync_delta_00859950), "auto_weapons", "gun_build_sync_delta", enter_859950},
    {EXE_ROW(fn::weapons::TurningGun_WriteAimSnapshotFields), "auto_weapons", "TurningGun_WriteAimSnapshotFields", GAME_MEMBER(TurningGun_WriteAimSnapshotFields)},
    {EXE_ROW(fn::saved::writeTurningGun), "auto_weapons", "TurningGun_DebugDumpFields", GAME_MEMBER(TurningGun_DebugDumpFields)},
    {EXE_ROW(fn::weapons::function_862630), "auto_weapons", "function_862630", GAME_MEMBER(function_862630)},
    {EXE_ROW(fn::sight::hasPoints), "auto_weapons", "TMPL_VectorAt48_IsNonEmpty", GAME_MEMBER(TMPL_VectorAt48_IsNonEmpty)},
};
const bool installed = install(rows);
}  // namespace
}
