#include "own/scene/world_state.h"
// xships747ba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships747ba0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships747ba0e {
namespace {
// 747BA0
void function_747BA0() {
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

// 747CC0
void function_747CC0(DynShapeDescVector48* self, Bad_alloc_std* bad_alloc_std) {
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x38E38E3)) exe::function_747890();
    u32 value_4 = self->field_4;
    if (value_4 != 0u) {
        const u32 value = (self->field_C - s32(value_4)) / 72;
        value_4 = value;
    }
    if (value_4 >= addressOf(bad_alloc_std)) return;
    const u32 result = exe::function_7443D0(bad_alloc_std);
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const u32 value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    exe::function_745100(value_42, value_8, result, self, bad_alloc_std, 0);
    const u32 value_43 = self->field_4;
    s32 value2{};
    if (value_43 == 0u) {
        value2 = 0;
    }
    else {
        const s32 value3 = (self->field_8 - s32(value_43)) / 72;
        value2 = value3;
    }
    if (value_43 != 0u) exe::free(value_43);
    self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 72;
    self->field_8 = s32(result) + value2 * 72;
    self->field_4 = result;
}

// 7482B0
// to polish: long
void LandFort_InitSceneAndCreateStaticBody(LandFort* self) {
    DynShapeDescVector48 dynShapeDescVector48{};
    dynShapeDescVector48.landFort_20.address = addressOf(self);
    exe::UnitInstance_InitializeSceneBindings(self);
    auto* child_C0 = self->field_C0.get();
    const s32 value_4 = child_C0->field_4;
    const s32 value = value_4 - 1;
    if (value_4 == 1) {
        auto* scenePropertyBag_8 = child_C0->scenePropertyBag_8.get();
        s32 value_C{};
        if (!exe::ScenePropertyBag_Contains(scenePropertyBag_8, 2, kText_DamageLevel)) {
            value_C = 0;
        }
        else {
            auto* find = exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_DamageLevel);
            value_C = find->field_C;
            if (value_C > 0) callVirtual(self, 28 /* DestroyAndBroadcast */, {1});
        }
        auto* modelGroups_360 = self->modelGroups_360.get();
        if (modelGroups_360) exe::ModelGroups_SelectVisibleGroup(modelGroups_360, value_C);
        auto* child_48 = self->field_48.get();
        while (child_48) {
            if (callVirtual<bool>(child_48, 23, {32})) callVirtual(child_48, 109, {value_C});
            child_48 = child_48->field_44.get();
        }
        s32* p = pointer<s32>(self->table + 296);
        const s32 skill = exe::PropertyBag_GetSkill(self);
        call(u32(*p), self, {skill});
        if (self->field_50 != 0 && g_E188A8->field_1FE4 != 2) {
            auto* allocate2 = as<UnitGunneryAi>(allocate(1368u));
            dynShapeDescVector48.unitGunneryAi_10.address = addressOf(allocate2);
            Object_14* construct{};
            if (!allocate2) {
                construct = nullptr;
            }
            else {
                construct = exe::UnitGunneryAi_Construct(allocate2);
            }
            self->field_6DC.address = addressOf(construct);
            callVirtual(construct, 1, {&self->field_310});
        }
    }
    else if (value == 1) self->field_58 = child_C0->scenePropertyBag_8->field_C4;
    if (::world::stateOf(self->field_30.get()).chainMode != 0) {
        auto* entityPose_3C = self->entityPose_3C.get();
        callVirtual(self->node_4A4.get(), 14 /* SetLocalMatrix */, {&self->field_74});
        if (entityPose_3C) {
            const s32 result = callVirtual<s32>(entityPose_3C->field_3D0.get(), 16);
            exe::Node_SetParent(self->node_4A4, result);
        }
    }
    dynShapeDescVector48.field_4 = 0u;
    dynShapeDescVector48.field_8 = 0;
    dynShapeDescVector48.field_C = 0;
    exe::function_747CC0(&dynShapeDescVector48, 30);
    dynShapeDescVector48.field_28 = 1.0f;
    dynShapeDescVector48.field_2C = 1.0f;
    dynShapeDescVector48.field_30 = 1.0f;
    dynShapeDescVector48.field_34 = 1.0f;
    dynShapeDescVector48.field_58 = 1.0f;
    dynShapeDescVector48.field_48 = 1.0f;
    dynShapeDescVector48.field_38 = 1.0f;
    dynShapeDescVector48.field_54 = 0.0f;
    dynShapeDescVector48.field_50 = 0.0f;
    dynShapeDescVector48.field_4C = 0.0f;
    dynShapeDescVector48.field_44 = 0.0f;
    dynShapeDescVector48.field_40 = 0.0f;
    dynShapeDescVector48.field_3C = 0.0f;
    dynShapeDescVector48.field_64 = 0.0f;
    dynShapeDescVector48.field_60 = 0.0f;
    dynShapeDescVector48.field_5C = 0.0f;
    dynShapeDescVector48.field_70 = 0.0f;
    dynShapeDescVector48.field_6C = 0.0f;
    dynShapeDescVector48.field_68 = 0.0f;
    dynShapeDescVector48.field_7C = 0.0f;
    dynShapeDescVector48.field_78 = 0.0f;
    dynShapeDescVector48.field_74 = 0.0f;
    dynShapeDescVector48.field_84 = 0.0f;
    dynShapeDescVector48.field_88 = 0.0f;
    dynShapeDescVector48.field_9C.address = 0;
    dynShapeDescVector48.field_A0 = 0u;
    dynShapeDescVector48.field_A4 = 0u;
    dynShapeDescVector48.field_24 = 0;
    dynShapeDescVector48.field_80 = 0u;
    dynShapeDescVector48.field_8C = 1e+03f;
    dynShapeDescVector48.field_90 = 1e+03f;
    dynShapeDescVector48.landFort_98.address = 0;
    dynShapeDescVector48.field_94 = 0;
    auto* modelGroups_3602 = self->modelGroups_360.get();
    auto* object = !modelGroups_3602 ? nullptr : modelGroups_3602->field_160.get();
    auto* child_50 = object->field_50.get();
    checked::checkIteratorRange(addressOf(child_50), at<u32>(object, 0x54));
    auto* unitGunneryAi_10 = &object->field_4C;
    dynShapeDescVector48.unitGunneryAi_10.address = addressOf(unitGunneryAi_10);
    dynShapeDescVector48.field_14.address = addressOf(child_50);
    u32 i{};
    Object_19* visualClassField160{};
    for (;;) {
        visualClassField160 = exe::Entity_GetVisualClassField160(self);
        auto* child_54 = visualClassField160->field_54.get();
        checked::checkIteratorRange(at<u32>(visualClassField160, 0x50), addressOf(child_54));
        checked::checkIteratorOwner(addressOf(unitGunneryAi_10), addressOf(advance(visualClassField160, 0x4C)));
        if (dynShapeDescVector48.field_14.get() == child_54) break;
        checked::checkIterator(unitGunneryAi_10 != nullptr);
        checked::checkIterator(dynShapeDescVector48.field_14.address < at<u32>(unitGunneryAi_10, 8));
        const s32 value_0 = dynShapeDescVector48.field_14->field_0;
        dynShapeDescVector48.field_B8 = 4;
        dynShapeDescVector48.field_A8 = 0.0f;
        dynShapeDescVector48.field_AC = 0.0f;
        dynShapeDescVector48.field_B0 = 0;
        dynShapeDescVector48.field_B4 = 0;
        dynShapeDescVector48.field_BC = 0;
        dynShapeDescVector48.field_E0 = 1.0f;
        dynShapeDescVector48.field_D0 = 1.0f;
        dynShapeDescVector48.field_C0 = 1.0f;
        dynShapeDescVector48.field_DC = 0.0f;
        dynShapeDescVector48.field_D8 = 0.0f;
        dynShapeDescVector48.field_D4 = 0.0f;
        dynShapeDescVector48.field_CC = 0.0f;
        dynShapeDescVector48.field_C8 = 0.0f;
        dynShapeDescVector48.field_C4 = 0.0f;
        dynShapeDescVector48.field_EC = 0.0f;
        dynShapeDescVector48.field_E8 = 0.0f;
        dynShapeDescVector48.field_E4 = 0.0f;
        exe::DynShapeDescVector48_PushBack(&dynShapeDescVector48, &dynShapeDescVector48.field_A8);
        const s32 value_8 = dynShapeDescVector48.field_8;
        checked::checkIteratorRange(dynShapeDescVector48.field_4, value_8);
        checked::checkIteratorPoint(&dynShapeDescVector48, u32(value_8) - 72);
        checked::checkIterator(u32(value_8) - 72 < u32(dynShapeDescVector48.field_8));
        dynShapeDescVector48.field_1C = value_8;
        Object_20* object2 = pointer<Object_20>(u32(value_8) - 72);
        object2->field_4 = 1.0f;
        const s32 value_82 = dynShapeDescVector48.field_8;
        checked::checkIteratorRange(dynShapeDescVector48.field_4, value_82);
        checked::checkIteratorPoint(&dynShapeDescVector48, u32(value_82) - 72);
        checked::checkIterator(u32(value_82) - 72 < u32(dynShapeDescVector48.field_8));
        dynShapeDescVector48.field_1C = value_82;
        Object_21* object3 = pointer<Object_21>(u32(value_82) - 72);
        object3->field_14 = value_0 + 12;
        const s32 value_83 = dynShapeDescVector48.field_8;
        checked::checkIteratorRange(dynShapeDescVector48.field_4, value_83);
        checked::checkIteratorPoint(&dynShapeDescVector48, u32(value_83) - 72);
        checked::checkIterator(u32(value_83) - 72 < u32(dynShapeDescVector48.field_8));
        dynShapeDescVector48.field_1C = value_83;
        Object_22* object4 = pointer<Object_22>(u32(value_83) - 72);
        object4->field_8 = 1;
        const s32 value_84 = dynShapeDescVector48.field_8;
        checked::checkIteratorRange(dynShapeDescVector48.field_4, value_84);
        checked::checkIteratorPoint(&dynShapeDescVector48, u32(value_84) - 72);
        checked::checkIterator(u32(value_84) - 72 < u32(dynShapeDescVector48.field_8));
        dynShapeDescVector48.field_1C = value_84;
        Object_23* object5 = pointer<Object_23>(u32(value_84) - 72);
        object5->field_C = 13;
        const s32 value_85 = dynShapeDescVector48.field_8;
        checked::checkIteratorRange(dynShapeDescVector48.field_4, value_85);
        checked::checkIteratorPoint(&dynShapeDescVector48, u32(value_85) - 72);
        checked::checkIterator(u32(value_85) - 72 < u32(dynShapeDescVector48.field_8));
        dynShapeDescVector48.field_1C = value_85;
        const s32 value2 = u32(value_85) - 72;
        const u32 value_A4 = dynShapeDescVector48.field_A4;
        if (dynShapeDescVector48.field_A0 == value_A4) {
            const u32 value3 = value_A4 * 2 + 2;
            dynShapeDescVector48.field_A4 = value3;
            auto* new_ = exe::operator_new(value3 * 4);
            auto* p2 = new_;
            for (i = 0u; i < dynShapeDescVector48.field_A0; ++i) {
                if (p2) p2[i] = dynShapeDescVector48.field_9C.get()[i];
            }
            auto* child_9C = dynShapeDescVector48.field_9C.get();
            if (child_9C) exe::free_BF6989(child_9C);
            dynShapeDescVector48.field_9C.address = addressOf(new_);
        }
        auto* p3 = dynShapeDescVector48.field_9C.get() + s32(dynShapeDescVector48.field_A0);
        if (p3) *p3 = value2;
        ++dynShapeDescVector48.field_A0;
        checked::checkIterator(dynShapeDescVector48.field_14.address < at<u32>(unitGunneryAi_10, 8));
        dynShapeDescVector48.field_14.address = addressOf(advance(dynShapeDescVector48.field_14.get(), 8));
        self = dynShapeDescVector48.landFort_20.get();
        unitGunneryAi_10 = dynShapeDescVector48.unitGunneryAi_10.get();
    }
    if (dynShapeDescVector48.field_A0 == 0u) {
        self->field_754 = 0;
    }
    else {
        Matrix* matrix{};
        if (self->field_C8 == 0) {
            auto* entityPose_3C2 = self->entityPose_3C.get();
            if (entityPose_3C2) exe::EntityPose_RefreshWorld(entityPose_3C2, visualClassField160);
            auto* entityPose_3C3 = self->entityPose_3C.get();
            Matrix* multiply4x4{};
            if (!entityPose_3C3) {
                multiply4x4 = &self->field_74;
            }
            else {
                multiply4x4 = exe::Matrix_Multiply4x4(&self->field_74, &dynShapeDescVector48.field_A8, &entityPose_3C3->world);
            }
            matrix = &self->field_CC;
            exe::Matrix_Copy4x4X87(matrix, multiply4x4);
            self->field_C8 = 1;
            self->field_10C = 0;
        }
        else {
            matrix = &self->field_CC;
        }
        exe::function_C336C0(&dynShapeDescVector48.field_38, matrix);
        dynShapeDescVector48.field_80 |= 1;
        dynShapeDescVector48.landFort_98.address = addressOf(self);
        self->field_754 = exe::Dyn_World_CreateBody(g_E188A8->dyn_18, &dynShapeDescVector48.field_24);
    }
    auto* child_9C2 = dynShapeDescVector48.field_9C.get();
    if (child_9C2) exe::free_BF6989(child_9C2);
    const u32 value_42 = dynShapeDescVector48.field_4;
    if (value_42 != 0u) exe::free(value_42);
}

// 748A40
StationaryProp* StationaryProp_Construct(StationaryProp* self) {
    Object_25 local{};
    local.stationaryProp_4.address = addressOf(self);
    exe::SceneNode_Construct(self);
    self->field_0 = kTable_StationaryProp;
    self->field_10 = kTable_StationaryProp_;
    self->field_24 = kTable_StationaryProp__;
    self->field_184 = 0;
    self->field_C4 = 54;
    exe::SEntity_PushPending(self);
    const s32 global_F87560 = g_F87560;
    const s32 value = global_F87560 != 0 ? g_F87564 - global_F87560 >> 2 : 0;
    self->field_174 = value;
    local.stationaryProp_0.address = addressOf(self);
    exe::function_748990(game::exe::var::data::data_F8755C, &local);
    self->field_1A4 = 0;
    self->field_170 = 0.0f;
    return self;
}

// 748B00
s32 function_748B00(StationaryProp* self) {
    return self->field_19C;
}

// 748B20
StationaryProp* function_748B20(StationaryProp* self, s32 extra, u32 arg1) {
    auto* stationaryProp = advance(self, -36);
    exe::StationaryProp_Destruct(stationaryProp, extra);
    if (arg1 & 1) exe::free_BF6989(stationaryProp);
    return stationaryProp;
}

// ---- functions whose arguments come in registers
void enter_748B20(Cpu& c) { enterPrivate(c, 1, [&] { return function_748B20(incoming<StationaryProp*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_747BA0), "auto_ships", "function_747BA0", GAME_STDCALL(function_747BA0)},
    {EXE_ROW(fn::ships::fn_747CC0), "auto_ships", "function_747CC0", GAME_MEMBER(function_747CC0)},
    {EXE_ROW(fn::app::BSP_LandFort_InitSceneAndCreateStaticBody), "auto_ships", "LandFort_InitSceneAndCreateStaticBody", GAME_MEMBER(LandFort_InitSceneAndCreateStaticBody)},
    {EXE_ROW(fn::stationaryProp::construct), "auto_ships", "StationaryProp_Construct", GAME_MEMBER(StationaryProp_Construct)},
    {EXE_ROW(fn::ships::function_748B00), "auto_ships", "function_748B00", GAME_MEMBER(function_748B00)},
    {s32(game::exe::fn::ships::fn_748B20), "auto_ships", "function_748B20", enter_748B20},
};
extern "C" const x32::Fn k3a_007482B0 = GAME_MEMBER(LandFort_InitSceneAndCreateStaticBody); extern "C" void k3_007482B0(x32::Cpu& c) { k3a_007482B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00747CC0 = GAME_MEMBER(function_747CC0); extern "C" void k3_00747CC0(x32::Cpu& c) { k3a_00747CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00748A40 = GAME_MEMBER(StationaryProp_Construct); extern "C" void k3_00748A40(x32::Cpu& c) { k3a_00748A40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
