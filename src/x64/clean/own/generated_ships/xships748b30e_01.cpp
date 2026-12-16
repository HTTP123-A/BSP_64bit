// xships748b30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships748b30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships748b30e {
namespace {
// 748B30
StationaryProp* function_748B30(StationaryProp* self, s32 extra, u32 arg1) {
    auto* stationaryProp = advance(self, -16);
    exe::StationaryProp_Destruct(stationaryProp, extra);
    if (arg1 & 1) exe::free(stationaryProp);
    return stationaryProp;
}

// 748CC0
void LandFort_LoadSavedState(LandFort* self) {
    exe::Unit_ReadCommonLuaProperties(self);
    auto* child_C0 = self->field_C0.get();
    if (child_C0 && child_C0->field_4 == 3) {
        OnGameStack<Object_4, 20> local_;
        Object_4& local = *local_.get();
        exe::SEntity_GetSavedEntityLuaData(self, &local);
        struct { LuaReader part; u8 rest[16]; } luaReader_{};
        LuaReader& luaReader = luaReader_.part;
        exe::LuaReader_Construct_placed(&luaReader, &local);
        exe::LuaReader_EnterKey(&luaReader, 0, kText_landFort);
        if (exe::LuaReader_HasKey(&luaReader, 0, kText_gazdi)) {
            Ref<s32> local2{};
            local2.address = addressOf(&local.field_C);
            exe::LuaReader_EnterKey(&luaReader, 0, kText_gazdi);
            auto* p = &self->field_738;
            exe::SaveReader_ReadObserverRef(&luaReader, 0, kText_ID, p);
            exe::LuaReader_ReadField(&luaReader, 0, kText_section, 1, &local2);
            auto* local22 = local2.get();
            s32 result{};
            if (local22 == pointer<s32>(0xFFFFFFFF)) {
                result = 0;
            }
            else {
                result = exe::function_43F8E0(*p + 836, local22);
            }
            self->field_73C = result;
            exe::LuaReader_LeaveKeyThunk(&luaReader);
        }
        auto* weaponDirector_74C = self->weaponDirector_74C.get();
        callVirtual(&luaReader, 1, {0, kText_gameUnit});
        exe::WeaponDirector_VisitEnables(weaponDirector_74C, &luaReader);
        callVirtual(&luaReader, 2);
        exe::LuaReader_LeaveKeyThunk(&luaReader);
        exe::LuaReader_DestroyStackInstance(&luaReader);
    }
    exe::UnitRepairZoneSlot_Load(&self->field_72C, self, self->field_30, self->field_C0);
}

// 748EC0
void VehicleClassCFF790_Destruct(VehicleClassCFF790* self) {
    self->field_0 = kTable_VehicleClassCFF790;
    self->field_6C = kTable_VehicleClassCFF790_;
    auto* child_160 = self->field_160.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_160) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_160, 4)}) == 0) callVirtual(child_160, 0);
        self->field_160.address = 0;
    }
    auto* referencePointerRange_4 = self->field_150.referencePointerRange_4.get();
    auto* object = &self->field_150;
    if (referencePointerRange_4) {
        exe::ReferencePointerRange_Release(referencePointerRange_4, object->field_8, object, self);
        exe::free_BF65AC(object->referencePointerRange_4);
    }
    object->referencePointerRange_4.address = 0;
    object->field_8 = 0;
    object->field_C = 0;
    auto* referencePointerRange_42 = self->field_140.referencePointerRange_4.get();
    auto* object2 = &self->field_140;
    if (referencePointerRange_42) {
        exe::ReferencePointerRange_Release(referencePointerRange_42, object2->field_8, object2, self);
        exe::free_BF65AC(object2->referencePointerRange_4);
    }
    object2->referencePointerRange_4.address = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    auto* child_13C = self->field_13C.get();
    if (child_13C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_13C, 4)}) == 0) callVirtual(child_13C, 0);
        self->field_13C.address = 0;
    }
    exe::VehicleClass_DestructBase(self);
}

// ---- functions whose arguments come in registers
void enter_748B30(Cpu& c) { enterPrivate(c, 1, [&] { return function_748B30(incoming<StationaryProp*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::fn_748B30), "auto_ships", "function_748B30", enter_748B30},
    {EXE_ROW(fn::other::BSP_LandFort_LoadSavedState), "auto_ships", "LandFort_LoadSavedState", GAME_MEMBER(LandFort_LoadSavedState)},
    {EXE_ROW(fn::ships::VehicleClassCFF790_Destruct), "auto_ships", "VehicleClassCFF790_Destruct", GAME_MEMBER(VehicleClassCFF790_Destruct)},
};
extern "C" const x32::Fn k3a_00748CC0 = GAME_MEMBER(LandFort_LoadSavedState); extern "C" void k3_00748CC0(x32::Cpu& c) { k3a_00748CC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
