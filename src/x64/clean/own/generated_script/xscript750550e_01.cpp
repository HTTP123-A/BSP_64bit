// xscript750550e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript750550e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript750550e {
namespace {
// 750550
s32 LineOfSightTrigger_Create(LineOfSightTrigger* self, float range) {
    auto* allocate2 = as<LineOfSightTrigger>(allocate(80u));
    if (!allocate2) return 0;
    return exe::LineOfSightTrigger_Construct(allocate2, self, range);
}

// 7505C0
s32 ProximityTrigger_Create(ProximityTrigger* self, float range) {
    auto* allocate2 = as<ProximityTrigger>(allocate(96u));
    if (!allocate2) return 0;
    const s32 rangeSq48 = self->rangeSq48;
    const s32 timer4c = self->timer4c;
    const s32 value_C = self->field_C;
    const s32 value_10 = self->field_10;
    const s32 value_14 = self->field_14;
    return exe::ProximityTrigger_Construct(allocate2, self->kind | self->field_2 * 65536, rangeSq48, timer4c, value_C, value_10, value_14, range);
}

// 750660
Object_3* SquadOrdnanceTrigger_Create() {
    auto* allocate2 = as<Object_3>(allocate(52u));
    if (!allocate2) return nullptr;
    allocate2->field_4 = 0;
    allocate2->field_8 = 0;
    allocate2->field_C = 0;
    allocate2->field_10 = 0;
    allocate2->field_18 = 2;
    allocate2->field_11 = 1;
    allocate2->field_1C = 0;
    allocate2->field_20 = 0;
    allocate2->field_24 = 0;
    allocate2->field_28 = 0;
    allocate2->field_2C = 0;
    allocate2->field_14 = 1;
    allocate2->field_0 = kTable_SquadOrdnanceTrigger;
    allocate2->field_30 = 0;
    return allocate2;
}

// 750790
// to polish: 2 places without a name
void LuaTrigger_SetCallbackName(LuaTrigger* self, String* optionalName, String* callback) {
    auto* string = &self->field_1C;
    string->assign(*optionalName);
    at<u8>(string, 8) = at<u8>(optionalName, 8);
    auto* string2 = &self->field_28;
    string2->assign(*callback);
}

// 759590
s32 MothershipClass_ReadLuaFields(VehicleClass* self, LuaObject* luaObject) {
    exe::ShipClass_ReadLuaFields(self, luaObject);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    self->field_820 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_RunwayWidth));
    exe::LuaObject_Destruct(&luaObject2, 0);
    self->field_824 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_RunwayLength));
    exe::LuaObject_Destruct(&luaObject2, 0);
    const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_CarrierEscort), 0);
    self->field_82C = booleanOrDefault;
    exe::LuaObject_Destruct(&luaObject2, booleanOrDefault);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Construct(&luaObject3);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Assign(&luaObject3, exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MaxLandingPlanesOnBoard)));
    if (!exe::LuaObject_IsNil(&luaObject3)) {
        self->field_828 = exe::LuaObject_GetInteger(&luaObject3);
    }
    else {
        self->field_828 = 4;
    }
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject4, kText_DeckCamera);
    Vec3 place{};
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_GetVector3(exe::LuaObject_GetByName(&luaObject4, &luaObject2, kText_Position), &place));
    float local{};
    local = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject4, &luaObject2, kText_HorzAngle));
    exe::LuaObject_Destruct(&luaObject2, 0);
    float local2{};
    local2 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject4, &luaObject2, kText_VertAngle));
    exe::LuaObject_Destruct(&luaObject2, 0);
    local = -local;
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    struct { Matrix part; u8 rest[60]; } matrix3_{};
    Matrix& matrix3 = matrix3_.part;
    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildRotationY(&matrix3, &local));
    local2 = -local2;
    struct { Matrix part; u8 rest[60]; } matrix2_{};
    Matrix& matrix2 = matrix2_.part;
    struct { Matrix part; u8 rest[60]; } matrix4_{};
    Matrix& matrix4 = matrix4_.part;
    exe::Matrix_Copy4x4X87(&matrix2, exe::Matrix_BuildRotationX(&matrix4, &local2));
    u32 local3[16]{};
    exe::Matrix_Copy4x4X87(&self->field_830, exe::Matrix_Multiply4x4(&matrix2, local3, &matrix));
    self->field_860 = place.x;
    self->field_864 = place.y;
    self->field_868 = place.z;
    auto* singleton = exe::GameSettings_GetSingleton(0);
    auto* shipTuningBlock = exe::GameplaySettings_GetShipTuningBlock(singleton);
    const s32 value_4 = shipTuningBlock->field_4;
    self->field_56C = value_4;
    self->field_568 = value_4;
    self->field_564 = value_4;
    self->field_560 = value_4;
    auto* shipTuningBlock2 = exe::GameplaySettings_GetShipTuningBlock(exe::GameSettings_GetSingleton(singleton));
    const s32 value_0 = shipTuningBlock2->field_0;
    self->field_570 = value_0;
    return exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject4, value_0));
}

// 77CD80
s32 Unit_LuaThisTableEntry(Unit* self, s32 arg1) {
    String string{};
    const s32 fromInt = exe::NativeString_FromInt(&string, self->paletteRetains);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_GetByNativeString(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject2), &luaObject, kText_thisTable), arg1, fromInt)));
    string.destroy();
    return arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LineOfSightTrigger_Create), "auto_script", "LineOfSightTrigger_Create", GAME_MEMBER(LineOfSightTrigger_Create)},
    {EXE_ROW(fn::proximityTrigger::create), "auto_script", "ProximityTrigger_Create", GAME_MEMBER(ProximityTrigger_Create)},
    {EXE_ROW(fn::script::SquadOrdnanceTrigger_Create), "auto_script", "SquadOrdnanceTrigger_Create", GAME_STDCALL(SquadOrdnanceTrigger_Create)},
    {EXE_ROW(fn::luaTrigger::setCallbackName), "auto_script", "LuaTrigger_SetCallbackName", GAME_MEMBER(LuaTrigger_SetCallbackName)},
    {EXE_ROW(fn::script::MothershipClass_ReadLuaFields), "auto_script", "MothershipClass_ReadLuaFields", GAME_MEMBER(MothershipClass_ReadLuaFields)},
    {EXE_ROW(fn::script::BSP_Unit_LuaThisTableEntry), "auto_script", "Unit_LuaThisTableEntry", GAME_MEMBER(Unit_LuaThisTableEntry)},
};
extern "C" const x32::Fn k3a_0077CD80 = GAME_MEMBER(Unit_LuaThisTableEntry); extern "C" void k3_0077CD80(x32::Cpu& c) { k3a_0077CD80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
