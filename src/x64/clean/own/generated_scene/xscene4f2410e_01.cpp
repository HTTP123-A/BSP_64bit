// xscene4f2410e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene4f2410e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4f2410e {
namespace {
// 4F2410
LandConvoy* LandConvoy_Construct(LandConvoy* self, s32 id) {
    exe::UnitOwnerEntity_Construct(self, id);
    auto* tickRegistration = &self->field_310;
    exe::TickRegistration_Construct(tickRegistration, self, 0);
    exe::TrafficRecord_Construct(&self->field_344);
    self->field_0 = kTable_LandConvoy;
    self->field_10 = kText__0_O;
    self->field_24 = kTable_LandConvoy_;
    self->field_170 = kTable_LandConvoy__;
    self->field_1E4 = kTable_LandConvoy___;
    tickRegistration->field_0 = kText_P_O;
    self->field_398 = 0;
    self->field_39C = 0;
    self->field_3A0 = 0;
    self->field_3C8 = 0;
    self->field_C4 = 26;
    return self;
}

// 4F24D0
TickRegistration* function_4F24D0(LandConvoy* self) {
    if (!self) return nullptr;
    return &self->field_310;
}

// 4F2800
void SceneDatabase_RegisterEntityClasses(s32 extra) {
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_DestroyerGen, 7, kFunction_SceneUnit_CreateDestroyerGen, kFunction_SceneUnit_RegisterStockThunk);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_SubmarineGen, 8, kFunction_SceneUnit_CreateSubmarineGen, kFunction_SceneUnit_RegisterStockThunk);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_MotherShipGen, 9, kFunction_SceneUnit_CreateMotherShipGen, kFunction_SceneMotherShip_RegisterStock);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_AirField, 69, kFunction_SceneUnit_CreateAirField, kFunction_SceneAirField_RegisterStock);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_Shipyard, 70, kFunction_SceneUnit_CreateShipyard, kFunction_SceneShipyard_RegisterStock);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_TBoatGen, 14, kFunction_SceneUnit_CreateTBoatGen, kFunction_SceneUnit_RegisterStockThunk);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_LandingShipGen, 12, kFunction_SceneUnit_CreateLandingShipGen, kFunction_SceneUnit_RegisterStockThunk);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_PlaneSquadronGen, 24, kFunction_SceneUnit_CreatePlaneSquadronGen, kFunction_SceneSquadron_RegisterStock);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_NavPoint, 65, kFunction_NavPoint_CreateNamed, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_MovieCamPos, 66, kFunction_MovieCamPos_CreateNamed, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_MovieCamLookat, 67, kFunction_MovieCamLookat_CreateNamed, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_LandingPoint, 29, kFunction_LandingPoint_CreateFromScene, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_Stationary, 54, kFunction_Stationary_CreateFromScene, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_Wreck, 59, kFunction_Wreck_CreateFromScene, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_Cloud, 61, kFunction_SceneCloud_Instantiate, kFunction_SceneCloud_RegisterClass);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_WaterMine, 52, kFunction_SceneWaterMine_Instantiate, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_Landscape, 68, kFunction_SceneDatabase_CreateLandscape, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_LandConvoy, 26, kFunction_LandConvoy_CreateFromScene, kFunction_LandConvoy_PreloadTypeClasses);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_LandFort, 27, kFunction_SceneUnit_CreateLandFort, kFunction_4E5BA0);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_CommandBuilding, 28, kFunction_SceneUnit_CreateCommandBuilding, kFunction_4E5BA0);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_Path, 71, kFunction_SceneDatabase_CreatePath, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_CameraPath, 74, kFunction_CameraPath_CreateFromScene, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_FreeCamPos, 93, kFunction_FreeCamera_SetMatrixReturnZero, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_SpawnPoint, 77, kFunction_SpawnPoint_CreateFromScene, kFunction_SceneClass_ReadStockLists);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_SimpleEffect, 91, kFunction_Entity5B_CreateFromScene, kFunction_4E5B00);
    exe::SceneClassMap_RegisterClass(g_E18680, extra, kText_PeriodicEffect, 92, kFunction_Entity5C_CreateFromScene, kFunction_4E5B00);
}

// 4F3EF0
void Geometry_BarycentricCoordinates2D(Geometry* self, float* to, float x1, float x2, float x3, float x4, float x5, float x6, float x7, float x8, float* to2) {
    const float x = x3 - x1;
    const float x9 = x4 - x2;
    const float x10 = x6 - x2;
    const float x11 = x5 - x1;
    const float x12 = x7 - x1;
    const float x13 = x8 - x2;
    const float x14 = x10 * x9 + x11 * x;
    const float x15 = x10 * x10 + x11 * x11;
    const float x16 = x * x + x9 * x9;
    const float x17 = x9 * x13 + x * x12;
    const float x18 = x11 * x12 + x10 * x13;
    const float x19 = x15 * x16 - x14 * x14;
    *to = (x15 * x17 - x18 * x14) / x19;
    const float x20 = (x16 * x18 - x14 * x17) / x19;
    *to2 = x20;
    self->field_0 = 1.0f - *to - x20;
}

// 4F4C60
float Geometry_NormalizedSignedAngle2D(float x1, float x2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Geometry& geometry2 = argumentObject<Geometry>(3);
    Geometry geometry{};
    geometry.field_0 = geometry2.field_0 - x1;
    geometry.field_4 = geometry2.field_4 - x2;
    exe::Geometry_NormalizeVector2DWithCutoff(&geometry);
    geometry2.field_0 = geometry2.field_8 - x1;
    geometry2.field_4 = geometry2.field_C - x2;
    exe::Geometry_NormalizeVector2DWithCutoff(&geometry2);
    return exe::Geometry_AsinClamped(geometry2.field_4 * geometry.field_0 - geometry.field_4 * geometry2.field_0);
}

// 4F5500
// to polish: 18 places without a name
bool PolygonPartition_CanExtendPrevious(PolygonPartition* self) {
    const s32 value_40 = self->field_40;
    ::game::checked::checkIndex<4>(&self->field_C, value_40);
    const s32 value = *advance(self->field_C.field_4.get(), s32(u32(value_40) * 4u));
    auto* child_8 = self->field_8.get();
    ::game::checked::checkIndexShift<3>(child_8, value);
    auto* child_4 = child_8->field_4.get();
    Object_8 local{};
    local.field_0 = at<float>(child_4, value * 8);
    local.field_4 = at<float>(child_4, value * 8 + 4);
    auto* child_82 = self->field_8.get();
    const s32 value_402 = self->field_40;
    ::game::checked::checkIndexShift<3>(child_82, value_402);
    auto* child_42 = child_82->field_4.get();
    const s32 value2 = at<s32>(child_42, value_402 * 8);
    const s32 value3 = at<s32>(child_42, value_402 * 8 + 4);
    const s32 value_403 = self->field_40;
    ::game::checked::checkIndex<4>(&self->field_1C, value_403);
    const s32 value4 = *advance(self->field_1C.field_4.get(), s32(u32(value_403) * 4u));
    auto* child_83 = self->field_8.get();
    ::game::checked::checkIndexShift<3>(child_83, value4);
    auto* child_43 = child_83->field_4.get();
    const s32 value5 = at<s32>(child_43, value4 * 8 + 4);
    const float normalizedSignedAngle2D = exe::Geometry_NormalizedSignedAngle2D(at<s32>(child_43, value4 * 8), value5, value2, value3, local.field_0, local.field_4);
    if (!(-self->field_64 > normalizedSignedAngle2D)) {
        const s32 value_404 = self->field_40;
        ::game::checked::checkIndex<4>(&self->field_1C, value_404);
        const s32 value6 = *advance(self->field_1C.field_4.get(), s32(u32(value_404) * 4u));
        auto* child_84 = self->field_8.get();
        ::game::checked::checkIndexShift<3>(child_84, value6);
        auto* child_44 = child_84->field_4.get();
        local.field_0 = at<float>(child_44, value6 * 8);
        local.field_4 = at<float>(child_44, value6 * 8 + 4);
        auto* child_85 = self->field_8.get();
        const s32 value_3C = self->field_3C;
        ::game::checked::checkIndexShift<3>(child_85, value_3C);
        auto* child_45 = child_85->field_4.get();
        const s32 value7 = at<s32>(child_45, value_3C * 8);
        const s32 value8 = at<s32>(child_45, value_3C * 8 + 4);
        const s32 value_3C2 = self->field_3C;
        ::game::checked::checkIndex<4>(&self->field_1C, value_3C2);
        const s32 value9 = *advance(self->field_1C.field_4.get(), s32(u32(value_3C2) * 4u));
        auto* child_86 = self->field_8.get();
        ::game::checked::checkIndexShift<3>(child_86, value9);
        auto* child_46 = child_86->field_4.get();
        const s32 value10 = at<s32>(child_46, value9 * 8 + 4);
        const float normalizedSignedAngle2D2 = exe::Geometry_NormalizedSignedAngle2D(at<s32>(child_46, value9 * 8), value10, value7, value8, local.field_0, local.field_4);
        if (!(-self->field_64 > normalizedSignedAngle2D2)) {
            const s32 value_405 = self->field_40;
            ::game::checked::checkIndex<4>(&self->field_1C, value_405);
            auto* child_47 = self->field_1C.field_4.get();
            auto* p = advance(child_47, s32(u32(value_405) * 4u));
            const s32 value_406 = self->field_40;
            ::game::checked::checkIndex<4>(&self->field_1C, value_406);
            auto* p2 = advance(self->field_1C.field_4.get(), s32(u32(value_406) * 4u));
            const s32 value_3C3 = self->field_3C;
            ::game::checked::checkIndex<4>(&self->field_C, value_3C3);
            const s32 value11 = *advance(self->field_C.field_4.get(), s32(u32(value_3C3) * 4u));
            return exe::PolygonPartition_ActiveChainOutsideTriangle(self, value11, *p2, *p, self->field_40, self->field_3C) != 0;
        }
    }
    return false;
}

// 4F5D10
void function_4F5D10() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4F5D80
void function_4F5D80() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4F6560
u8 PolygonPartition_StartPiece(PolygonPartition* self) {
    const bool selectAdmissibleSeed = exe::PolygonPartition_SelectAdmissibleSeed(self);
    if (!selectAdmissibleSeed) return selectAdmissibleSeed;
    const s32 value_4 = self->field_4;
    auto* p = &self->field_4;
    ::game::checked::checkIndex<4>(&self->field_1C, value_4);
    const s32 p2 = *p;
    auto* p3 = &self->field_40;
    *p3 = *advance(self->field_1C.field_4.get(), s32(u32(value_4) * 4u));
    auto* p4 = &self->field_3C;
    ::game::checked::checkIndex<4>(&self->field_C, p2);
    *p4 = *advance(self->field_C.field_4.get(), s32(u32(p2) * 4u));
    void* p5 = &self->field_2C;
    exe::function_442190(p5, p3);
    exe::function_442190(p5, p);
    exe::function_442190(p5, p4);
    return 1;
}

// 4F65F0
void PolygonPartition_InitializeLinks(PolygonPartition* self) {
    auto* child_8 = self->field_8.get();
    auto* child_4 = child_8->field_4.get();
    const s32 value = child_4 ? child_8->field_8 - s32(addressOf(child_4)) >> 3 : 0;
    auto* object = &self->field_1C;
    self->field_0 = value;
    exe::STL_CheckedDwordVector_Resize(object, value, 0);
    auto* object2 = &self->field_C;
    exe::STL_CheckedDwordVector_Resize(object2, self->field_0, 0);
    if (self->field_0 > 0) {
        s32 value2 = 0;
        for (;;) {
            const s32 value3 = value2 + 1;
            ::game::checked::checkIndex<4>(object, value2);
            *advance(object->field_4.get(), s32(u32(value2) * 4u)) = value3 - 2;
            ::game::checked::checkIndex<4>(object2, value2);
            *advance(object2->field_4.get(), s32(u32(value2) * 4u)) = value3;
            if (value3 >= self->field_0) break;
            value2 = value3;
        }
    }
    ::game::checked::checkIndex<4>(object, 0);
    *object->field_4.get() = self->field_0 - 1;
    const u32 value4 = self->field_0 - 1;
    ::game::checked::checkIndex<4>(object2, value4);
    *advance(object2->field_4.get(), s32(u32(s32(value4)) * 4u)) = 0;
}

// 4F6900
void function_4F6900(s32 i, s32 arg2, s32 arg3) {
    for (; i != arg2; i += 16) exe::function_4F60E0(i, arg3);
}

// 4F6A70
s32 function_4F6A70(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg3 - (arg2 - arg1 >> 4) * 16;
    if (arg1 != arg2) {
        const s32 value2 = arg3 - arg2;
        do {
            arg2 -= 16;
            exe::function_4F60E0(value2 + arg2, arg2);
        } while (arg2 != arg1);
    }
    return value;
}

// ---- functions whose arguments come in registers
void enter_4F2800(Cpu& c) { enterPrivate(c, 0, [&] { return SceneDatabase_RegisterEntityClasses(incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LandConvoy_Construct), "auto_scene", "LandConvoy_Construct", GAME_MEMBER(LandConvoy_Construct)},
    {EXE_ROW(fn::scene::function_4F24D0), "auto_scene", "function_4F24D0", GAME_MEMBER(function_4F24D0)},
    {s32(game::exe::fn::other::BSP_SceneDatabase_RegisterEntityClasses), "auto_scene", "SceneDatabase_RegisterEntityClasses", enter_4F2800},
    {EXE_ROW(fn::scene::Geometry_BarycentricCoordinates2D), "auto_scene", "Geometry_BarycentricCoordinates2D", GAME_REGISTERS(Geometry_BarycentricCoordinates2D)},
    {EXE_ROW(fn::other::BSP_Geometry_NormalizedSignedAngle2D), "auto_scene", "Geometry_NormalizedSignedAngle2D", GAME_STDCALL(Geometry_NormalizedSignedAngle2D)},
    {EXE_ROW(fn::scene::PolygonPartition_CanExtendPrevious), "auto_scene", "PolygonPartition_CanExtendPrevious", GAME_MEMBER(PolygonPartition_CanExtendPrevious)},
    {EXE_ROW(fn::scene::fn_4F5D10), "auto_scene", "function_4F5D10", GAME_STDCALL(function_4F5D10)},
    {EXE_ROW(fn::scene::function_4F5D80), "auto_scene", "function_4F5D80", GAME_STDCALL(function_4F5D80)},
    {EXE_ROW(fn::scene::PolygonPartition_StartPiece), "auto_scene", "PolygonPartition_StartPiece", GAME_MEMBER(PolygonPartition_StartPiece)},
    {EXE_ROW(fn::scene::PolygonPartition_InitializeLinks), "auto_scene", "PolygonPartition_InitializeLinks", GAME_MEMBER(PolygonPartition_InitializeLinks)},
    {EXE_ROW(fn::scene::fn_4F6900), "auto_scene", "function_4F6900", GAME_CDECL(function_4F6900)},
    {EXE_ROW(fn::scene::fn_4F6A70), "auto_scene", "function_4F6A70", GAME_CDECL(function_4F6A70)},
};
extern "C" const x32::Fn k3a_004F2410 = GAME_MEMBER(LandConvoy_Construct); extern "C" void k3_004F2410(x32::Cpu& c) { k3a_004F2410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F4C60 = GAME_STDCALL(Geometry_NormalizedSignedAngle2D); extern "C" void k3_004F4C60(x32::Cpu& c) { k3a_004F4C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F5D10 = GAME_STDCALL(function_4F5D10); extern "C" void k3_004F5D10(x32::Cpu& c) { k3a_004F5D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F6900 = GAME_CDECL(function_4F6900); extern "C" void k3_004F6900(x32::Cpu& c) { k3a_004F6900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F6A70 = GAME_CDECL(function_4F6A70); extern "C" void k3_004F6A70(x32::Cpu& c) { k3a_004F6A70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004F2800 = &::game::xscene4f2410e::enter_4F2800; extern "C" void k3_004F2800(x32::Cpu& c) { k3a_004F2800(c); }   // K3 direct target (batch 6: adapter of this module)
