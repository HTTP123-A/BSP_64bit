// xships4e5980e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4e5980e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4e5980e {
namespace {
// 4E5980
NavPoint* NavPoint_Construct(NavPoint* self, s32 argument2) {
    exe::GameEntity_Construct(self, 0, argument2);
    self->field_0 = kTable_NavPoint;
    self->field_10 = kText_fN;
    self->field_24 = kTable_NavPoint_;
    self->field_170 = kTable_NavPoint__;
    self->field_C4 = 65;
    return self;
}

// 4E9520
LandingPoint* LandingPoint_ConstructBody(LandingPoint* self, s32 arg1) {
    exe::GameEntity_Construct(self, 0, arg1);
    self->field_0 = kTable_LandingPoint;
    self->field_10 = kTable_LandingPoint_;
    self->field_24 = kTable_LandingPoint__;
    self->field_170 = kTable_LandingPoint___;
    self->field_1E8 = 0;
    self->field_1EC = 0;
    self->field_1F0 = 0;
    self->field_1F8 = 0;
    self->field_1F4 = 1;
    self->field_1E4 = kTable_ObserverHandleDerived;
    auto* object = &self->field_1FC;
    object->field_4 = exe::function_4E7A10();
    object->field_8 = 0;
    self->field_220 = 0;
    self->field_C4 = 29;
    self->field_208 = -99;
    self->field_218 = 1e+03f;
    return self;
}

// 4E95F0
s32 SceneLandingPoint_GetClassName() {
    return kText_LandingPoint;
}

// 4E9600
LandingPoint* function_4E9600(LandingPoint* self, u32 arg1) {
    auto* landingPoint = advance(self, -16);
    exe::LandingPoint_Destruct(landingPoint);
    if (arg1 & 1) exe::free(landingPoint);
    return landingPoint;
}

// 4E9610
LandingPoint* function_4E9610(LandingPoint* self, u32 arg1) {
    auto* landingPoint = advance(self, -36);
    exe::LandingPoint_Destruct(landingPoint);
    if (arg1 & 1) exe::free(landingPoint);
    return landingPoint;
}

// 4E98F0
void SceneMotherShip_RegisterStock(SceneMotherShip* self, s32 extra) {
    exe::SceneUnit_RegisterLaunchStock(self, extra);
    exe::AirOps_RegisterPartyPlaneStock(self);
}

// ---- functions whose arguments come in registers
void enter_4E98F0(Cpu& c) { enterPrivate(c, 0, [&] { return SceneMotherShip_RegisterStock(incoming<SceneMotherShip*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::navPoint::construct), "auto_ships", "NavPoint_Construct", GAME_MEMBER(NavPoint_Construct)},
    {EXE_ROW(fn::planes::BSP_LandingPoint_ConstructBody), "auto_ships", "LandingPoint_ConstructBody", GAME_MEMBER(LandingPoint_ConstructBody)},
    {EXE_ROW(fn::ships::SceneLandingPoint_GetClassName), "auto_ships", "SceneLandingPoint_GetClassName", GAME_STDCALL(SceneLandingPoint_GetClassName)},
    {EXE_ROW(fn::ships::function_4E9600), "auto_ships", "function_4E9600", GAME_MEMBER(function_4E9600)},
    {EXE_ROW(fn::ships::function_4E9610), "auto_ships", "function_4E9610", GAME_MEMBER(function_4E9610)},
    {s32(game::exe::fn::ships::BSP_SceneMotherShip_RegisterStock), "auto_ships", "SceneMotherShip_RegisterStock", enter_4E98F0},
};
extern "C" const x32::Fn k3a_004E9520 = GAME_MEMBER(LandingPoint_ConstructBody); extern "C" void k3_004E9520(x32::Cpu& c) { k3a_004E9520(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
