// xscript851580e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript851580e_calls.h"

namespace game::xscript851580e {
namespace {
// 851580
void StationaryClass_ReadLuaFields(StationaryClass* self, s32 stationaryClass, s32 row) {
    s32 local{};
    local = row;
    OnGameStack<LuaObject, 20> luaObject2_;   // built in the argument slot (exe): the callee destroys it there; B66DE0 finds objects by address, a 5-word copy left this one listed (USN06)
    LuaObject& luaObject2 = *luaObject2_.get();
    exe::LuaObject_CopyConstruct(&luaObject2, local);
    struct { LuaReader part; u8 rest[12]; } luaReader_{};
    LuaReader& luaReader = luaReader_.part;
    exe::LuaReader_Construct_placed(&luaReader, &luaObject2);
    exe::LuaReader_ReadField(&luaReader, 0, kText_Mesh, 0, &self->field_10);
    exe::LuaReader_ReadFieldOrDefault(&luaReader, 0, kText_HPBlack, 2, &self->field_20, 2, 0);
    exe::LuaReader_ReadFieldOrDefault(&luaReader, 0, kText_Armor, 2, &self->field_24, 2, 0);
    exe::LuaReader_ReadFieldOrDefault(&luaReader, 0, kText_Height, 2, &self->field_4, 2, 0);
    String string{};
    string.construct(pointer<char>(kText_ObjectExplosion));
    const s32 idByName = exe::GameplayEffect_FindIdByName(&string, stationaryClass);
    LuaObject luaObject{};
    EffectHandle effectHandle{};
    effectHandle.luaObject_0.address = addressOf(&luaObject);
    exe::LuaReader_ReadFieldOrDefault(&luaReader, 0, kText_ExplosionEfx, 1, &local, 1, idByName);
    string.destroy();
    auto* acquire = exe::EffectHandle_Acquire(&effectHandle, local, 1);
    auto* acquire2 = (*acquire).get();
    auto* child_28 = self->field_28.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_28 != acquire2) {
        self->field_28.address = addressOf(acquire2);
        hold(acquire2);
        if (child_28 && call<s32>(u32(global_CE2220), 0, {&child_28->field_4}) == 0) callVirtual(child_28, 0);
    }
    auto* luaObject_0 = effectHandle.luaObject_0.get();
    if (luaObject_0 && call<s32>(u32(global_CE2220), 0, {&luaObject_0->kind}) == 0) callVirtual(luaObject_0, 0);
    exe::LuaReader_ReadFieldOrDefault(&luaReader, 0, kText_FakeExplosionGroup, 1, &self->field_38, 1, -1);
    luaReader.vtable = kTable_LuaReader;
    exe::LuaObjectVector_Tidy(&luaReader.field_4);
}

// 854230
s32 SubmarineClass_ReadLuaFields(VehicleClass* self, LuaObject* luaObject) {
    EffectHandle effectHandle{};
    effectHandle.luaObject_0.address = addressOf(luaObject);
    auto* luaObject_0 = effectHandle.luaObject_0.get();
    exe::ShipClass_ReadLuaFields(self, luaObject_0);
    LuaObject luaObject2{};
    exe::LuaObject_GetByName(luaObject_0, &luaObject2, kText_PeriscopeWave);
    if (exe::LuaObject_IsInteger(&luaObject2)) {
        auto* acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(&luaObject2), 1);
        auto* acquire2 = (*acquire).get();
        auto* child_80C = self->field_80C.get();
        if (child_80C != acquire2) {
            self->field_80C.address = addressOf(acquire2);
            hold(acquire2);
            if (child_80C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_80C->field_4}) == 0) callVirtual(child_80C, 0);
        }
        auto* luaObject_02 = effectHandle.luaObject_0.get();
        if (luaObject_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&luaObject_02->kind}) == 0) {
            callVirtual(luaObject_02, 0);
        }
    }
    LuaObject luaObject3{};
    self->field_810 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_PeriscopeDepth), -1.0f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    if (0.0f > self->field_810) {
        self->field_810 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_SwimDepth1), -1.0f);
        exe::LuaObject_Destruct(&luaObject3, 0);
    }
    self->field_814 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_SwimDepth2), -1.0f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_818 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_SwimDepth3), -1.0f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_81C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_PeriscopeMoveRange), 1e+01f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_82C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_UpDownStopTime), 5.0f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_830 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_UpSpeed), s32(floatBits(1.2f)));
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_834 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_DownSpeed), s32(floatBits(1.2f)));
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_824 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_UpDownAccel), 0.25f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_828 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_UpDownRotation), 0x3d0efa35);
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_838 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_AirRunOutTime), 1.2e+02f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    self->field_83C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject_0, &luaObject3, kText_AirReloadTime), 5.0f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    auto* shipTuningBlock = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(0));
    auto* gameSettings_60 = shipTuningBlock->gameSettings_60.get();
    self->gameSettings_560.address = addressOf(gameSettings_60);
    auto* singleton = exe::GameSettings_GetSingleton(gameSettings_60);
    auto* shipTuningBlock2 = exe::GameplaySettings_GetShipTuningBlock(singleton);
    self->field_564 = shipTuningBlock2->field_64;
    auto* singleton2 = exe::GameSettings_GetSingleton(singleton);
    auto* shipTuningBlock3 = exe::GameplaySettings_GetShipTuningBlock(singleton2);
    self->field_568 = shipTuningBlock3->field_68;
    auto* shipTuningBlock4 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton2));
    auto* gameSettings_6C = shipTuningBlock4->gameSettings_6C.get();
    self->gameSettings_56C.address = addressOf(gameSettings_6C);
    auto* shipTuningBlock5 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(gameSettings_6C));
    self->field_570 = shipTuningBlock5->field_5C;
    return exe::LuaObject_Destruct(&luaObject2, shipTuningBlock5);
}

// ---- functions whose arguments come in registers
void enter_851580(Cpu& c) { enterPrivate(c, 1, [&] { return StationaryClass_ReadLuaFields(incoming<StationaryClass*>(c.ecx), incoming<s32>(c.edi), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_StationaryClass_ReadLuaFields), "auto_script", "StationaryClass_ReadLuaFields", enter_851580},
    {EXE_ROW(fn::script::SubmarineClass_ReadLuaFields), "auto_script", "SubmarineClass_ReadLuaFields", GAME_MEMBER(SubmarineClass_ReadLuaFields)},
};
const bool installed = install(rows);
}  // namespace
}
