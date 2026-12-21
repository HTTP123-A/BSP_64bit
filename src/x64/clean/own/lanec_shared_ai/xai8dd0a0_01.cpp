// xai8dd0a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai8dd0a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout8dd0a0 {
namespace {
// 8FB770
void RobotConfig_ReadParametersBase(u32, u32) {

}

// 8FB780
bool entity_predicate_true() {
    return true;
}

// 8FBFC0
u8 AAFlakBot_AcceptsTarget(GunBot* self, s32 arg1) {
    s32 local3{};
    local3 = arg1;
    const s32 local32 = local3;
    u32 local{};
    u32 local2[3]{};
    if (local32 != 0 && exe::Gun_TargetInFireWindow(self->gun_68, local32, local2, &local, &local3)) {
        return u8(callVirtual<s32>(self->gun_68.get(), 117 /* TargetShotDecisionThunk */, {local32}));
    }
    return 0;
}

// 8FC010
u8 TorpedoBot_AcceptsTarget(GunBot* self, Object_38* lineOfFire) {
    if (lineOfFire && callVirtual<bool>(lineOfFire, 23, {6})) {
        const bool result = exe::VehicleClass_IsTorpedoProofSmallCraft(lineOfFire->vehicleClass_538);
        if (!result && lineOfFire->field_5D == result) return u8(callVirtual<s32>(self->field_58.get(), 117, {lineOfFire}));
    }
    return 0;
}

// 8FD370
s32 read_ArtilleryGunnerBot_parameters(RobotConfig* self, LuaObject* luaObject, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MaxAngleError);
    auto* object = as<Object_40>(self + arg2);
    object->field_C = exe::LuaObject_GetNumber(byName);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Power));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TargetPointRefreshTime));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_SectionTargetChance));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_1C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_EngineRoomWeight));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MagazineWeight));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    object->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_FueltankWeight));
    return exe::LuaObject_Destruct(&luaObject3, 0);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::RobotConfig_ReadParametersBase), "lanec_shared_ai", "RobotConfig_ReadParametersBase", GAME_STDCALL(RobotConfig_ReadParametersBase)},
    {EXE_ROW(fn::network::entity_predicate_true), "lanec_shared_ai", "entity_predicate_true", GAME_STDCALL(entity_predicate_true)},
    {EXE_ROW(fn::network::AAFlakBot_AcceptsTarget), "lanec_shared_ai", "AAFlakBot_AcceptsTarget", GAME_MEMBER(AAFlakBot_AcceptsTarget)},
    {EXE_ROW(fn::network::TorpedoBot_AcceptsTarget), "lanec_shared_ai", "TorpedoBot_AcceptsTarget", GAME_MEMBER(TorpedoBot_AcceptsTarget)},
    {EXE_ROW(fn::network::read_ArtilleryGunnerBot_parameters), "lanec_shared_ai", "read_ArtilleryGunnerBot_parameters", GAME_MEMBER(read_ArtilleryGunnerBot_parameters)},
};
const bool installed = install(rows);
}  // namespace
}
