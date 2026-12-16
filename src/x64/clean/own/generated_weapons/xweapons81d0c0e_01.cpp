// xweapons81d0c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons81d0c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons81d0c0e {
namespace {
// 81D0C0
void function_81D0C0(Object_1* self, Bad_alloc_std* bad_alloc_std) {
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x1FFFFFFF)) exe::function_81CB10();
    const u32 value_4 = self->field_4;
    const u32 value = value_4 != 0u ? u32(self->field_C - s32(value_4) >> 3) : 0u;
    if (value >= addressOf(bad_alloc_std)) return;
    const u32 result = exe::function_80F110(bad_alloc_std);
    const s32 value_8 = self->field_8;
    const u32 value_42 = self->field_4;
    exe::STL_UninitializedCopy8(value_42, value_8, result, self, bad_alloc_std, value_42 & 0xFFFFFF00u);
    const u32 value_43 = self->field_4;
    const s32 value2 = value_43 != 0u ? self->field_8 - s32(value_43) >> 3 : 0;
    if (value_43 != 0u) exe::free(value_43);
    self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 8;
    self->field_8 = s32(result) + value2 * 8;
    self->field_4 = result;
}

// 8362A0
void WeaponDirector_DumpProperties(WeaponDirector* self, Object_4* archive) {
    exe::WeaponDirector_VisitProperties(self, archive);
    callVirtual(archive, 3, {0, kText_torpedoAvoidance, 3, self->field_240});
    callVirtual(archive, 3, {0, kText_shipCollisionAvoidance, 3, self->field_241});
    callVirtual(archive, 3, {0, kText_landCollisionAvoidance, 3, self->field_242});
    callVirtual(archive, 3, {0, kText_cruiseIsHeading, 3, self->field_243});
    callVirtual(archive, 3, {0, kText_cruiseSteerOrHeading, 2, self->field_244});
    callVirtual(archive, 3, {0, kText_cruiseThrust, 2, self->field_248});
}

// 8364D0
ShipWeaponDirector* function_8364D0(WeaponDirectorBase* self, u32 arg1) {
    auto* shipWeaponDirector = as<ShipWeaponDirector>(advance(self, -28));
    exe::ShipWeaponDirector_Destruct(shipWeaponDirector);
    if (arg1 & 1) exe::free(shipWeaponDirector);
    return shipWeaponDirector;
}

// 84C6E0
void RapidTurningGun_ApplyAimAndFireMessage(RapidTurningGun* self, Object_8* object) {
    self->field_4D0 = object->field_28;
    const float x_24 = object->field_24;
    const float x_20 = object->field_20;
    exe::TurningGun_SetAnglesImmediate(self, x_20, x_24, x_20, x_24);
    if (object->field_3A == 0) {
        exe::Gun_SelectFireMode(self, 0, 1);
    }
    else {
        if (self->field_3F4->field_80 == 6) exe::Gun_SelectFireMode(self, 1, 1);
        auto* allocate2 = as<Object_10>(allocate(8u));
        if (allocate2) {
            const float x_3C = object->field_3C;
            allocate2->table = kTable_GunShotCommand;
            allocate2->field_4 = x_3C;
            auto* child_41C = self->field_41C.get();
            if (child_41C) {
                callVirtual(child_41C, 0, {1});
                self->field_41C.address = 0;
            }
            self->field_41C.address = addressOf(allocate2);
        }
    }
    s32 value_30{};
    s32 value{};
    s32 value_34{};
    if (object->field_2C == 0) {
        value = 0;
        value_30 = 0;
        value_34 = 0;
    }
    else {
        value_34 = object->field_34;
        value_30 = object->field_30;
        value = 1;
    }
    callVirtual(self, 118 /* Fire */, {value, value_30, value_34});
    self->field_3B4->field_4 = object->field_38;
}

// 855CC0
TorpedoCreateMessage* TorpedoCreateMessage_Construct(TorpedoCreateMessage* self, s32 arg1, TorpedoProjectile* torpedoProjectile) {
    exe::SessionMessage_BOMB_CREATE_Construct(self, 184, arg1, torpedoProjectile);
    self->heading120 = kTable_SessionMessage;
    self->field_120 = torpedoProjectile->field_46C;
    self->field_124 = torpedoProjectile->field_47C;
    auto* child_4F8 = torpedoProjectile->field_4F8.get();
    if (!child_4F8) {
        self->field_128 = 0;
        return self;
    }
    self->field_128 = child_4F8->field_174;
    return self;
}

// 855F50
void TorpedoProjectile_SendCreateMessage(TorpedoProjectile* self, s32 arg1) {
    TorpedoCreateMessage torpedoCreateMessage{};
    exe::Entity_SendMessageToPeer(self, arg1, exe::TorpedoCreateMessage_Construct(&torpedoCreateMessage, self->field_314->field_C, self));
    torpedoCreateMessage.heading120 = kTable_SessionMessage_;
    exe::NetEntityCreateMessage_Destruct(&torpedoCreateMessage);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::function_81D0C0), "auto_weapons", "function_81D0C0", GAME_MEMBER(function_81D0C0)},
    {EXE_ROW(fn::weapons::BSP_WeaponDirector_DumpProperties), "auto_weapons", "WeaponDirector_DumpProperties", GAME_MEMBER(WeaponDirector_DumpProperties)},
    {EXE_ROW(fn::weapons::function_8364D0), "auto_weapons", "function_8364D0", GAME_MEMBER(function_8364D0)},
    {EXE_ROW(fn::weapons::RapidTurningGun_ApplyAimAndFireMessage), "auto_weapons", "RapidTurningGun_ApplyAimAndFireMessage", GAME_MEMBER(RapidTurningGun_ApplyAimAndFireMessage)},
    {EXE_ROW(fn::weapons::BSP_TorpedoCreateMessage_Construct), "auto_weapons", "TorpedoCreateMessage_Construct", GAME_MEMBER(TorpedoCreateMessage_Construct)},
    {EXE_ROW(fn::weapons::TorpedoProjectile_SendCreateMessage), "auto_weapons", "TorpedoProjectile_SendCreateMessage", GAME_MEMBER(TorpedoProjectile_SendCreateMessage)},
};
extern "C" const x32::Fn k3a_008362A0 = GAME_MEMBER(WeaponDirector_DumpProperties); extern "C" void k3_008362A0(x32::Cpu& c) { k3a_008362A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00855CC0 = GAME_MEMBER(TorpedoCreateMessage_Construct); extern "C" void k3_00855CC0(x32::Cpu& c) { k3a_00855CC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
