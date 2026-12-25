// xeffects74d780e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects74d780e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects74d780e {
namespace {
// 74D780
void LiveEffectReferences_Append(LiveEffectReferences* self, Ref<Object_2>* to) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::LiveEffectReferences_Reserve(self, value);
    }
    Ref<Object_2>* p = pointer<Ref<Object_2>>(self->field_0 + self->field_4 * 4);
    if (p) {
        (*p).address = 0;
        auto* to2 = (*to).get();
        if (to2) {
            (*p).address = addressOf(to2);
            hold(to2);
        }
    }
    ++self->field_4;
}

// 78D6C0
bool function_78D6C0(GameWorld* self, float x1, float x2, float x3, float x4, float x5, float x6, Vec3* to) {
    u32 local[3]{};
    if (x2 > exe::GameWorld_SampleWaterHeight(self, x1, x2)) {
        if (!(x5 > exe::GameWorld_SampleWaterHeight(self, x4, x5))) {
            auto* bisectWaterCrossing = exe::GameWorld_BisectWaterCrossing(self, local, x1, x2, x3, x4, x5, x6);
            to->x = bisectWaterCrossing->x;
            to->y = bisectWaterCrossing->y;
            to->z = bisectWaterCrossing->z;
            return true;
        }
    }
    else if (x5 > exe::GameWorld_SampleWaterHeight(self, x4, x5)) {
        auto* bisectWaterCrossing2 = exe::GameWorld_BisectWaterCrossing(self, local, x4, x5, x6, x1, x2, x3);
        to->x = bisectWaterCrossing2->x;
        to->y = bisectWaterCrossing2->y;
        to->z = bisectWaterCrossing2->z;
        return true;
    }
    return false;
}

// 7BC460
// to polish: 2 places without a name
bool Plane_QueryFailureEffectState(Plane* self, String* string, u32, u8* to) {
    auto* characters = string->characters.get();
    if (characters && exe::stricmp(characters, kText_enginefire) == 0) {
        *to = 0;
        return false;
    }
    if (exe::NativeString_EqualsCStringInsensitive(string, kText_powerlost)) {
        *to = at<u8>(&self->fire, 493);
        return true;
    }
    if (!exe::NativeString_EqualsCStringInsensitive(string, kText_spinning)) return false;
    *to = at<u8>(&self->fire, 490);
    return true;
}

// 7BC4E0
// to polish: 4 places without a name
void Plane_BindCrashEffect(Plane* self, Object_14* object) {
    if (at<s32>(&self->fire, 88) == 0 && at<u8>(&self->fire, 92) == 0) {
        if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, object);
        u32 local[3]{};
        const s32 result = callVirtual<s32>(self, 13, {local});
        auto* result2 = exe::Effect_SpawnOrientedPointEffect(self->beforeLateralMotion + 36, &self->axisX.field_30, result);
        at<s32>(&self->fire, 88) = addressOf(result2);
        if (result2) {
            hold(result2);
            at<u8>(&self->fire, 92) = 1;
        }
    }
}

// 7C34B0
PlaneEngineEffectRecord* PlaneEngineEffectRecord_CopyConstruct(PlaneEngineEffectRecord* self, Object_21* object) {
    self->field_0.address = 0;
    auto* child_0 = object->field_0.get();
    if (child_0) {
        self->field_0.address = addressOf(child_0);
        hold(child_0);
    }
    exe::Matrix_Copy4x4X87(&self->field_4, &object->field_4);
    return self;
}

// 7C3510
PlaneEngineEffect* PlaneEngineEffect_Construct(PlaneEngineEffect* self, Object_25* object) {
    self->field_0.address = 0;
    if (object) {
        self->field_0.address = addressOf(object);
        hold(object);
    }
    Object_22 local{};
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
    exe::Matrix_Copy4x4X87(&self->field_4, &local);
    if (object && call<s32>(imported(kImport_InterlockedDecrement), 0, {&object->field_4}) == 0) callVirtual(object, 0);
    return self;
}

// 7C4470
EffectVector* EffectVector_Construct(EffectVector* self) {
    self->field_0 = kTable_EffectVector;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    exe::Vector3_FillOne(&self->field_14);
    exe::Vector3_FillOne(&self->field_20);
    return self;
}

// 7C9170
// to polish: 2 places without a name
void PlaneEngineEffectVector_Reserve(PlaneEngineEffectVector* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 68);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 68;
        auto* planeEngineEffectRecord = as<PlaneEngineEffectRecord>(&new_->items_0[value]);
        if (planeEngineEffectRecord) exe::PlaneEngineEffectRecord_CopyConstruct(planeEngineEffectRecord, &self->field_0->items_0[value]);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        Object_40* object = pointer<Object_40>(at<s32>(child_0, j * 68));
        auto* p = as<s32>(child_0 + j);
        if (object) {
            letGo(object);
            *p = 0;
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 7C9290
// to polish: 3 places without a name
void PlaneEngineEffectVector_Resize(PlaneEngineEffectVector* self, s32 arg1) {
    if (arg1 > self->field_8) exe::PlaneEngineEffectVector_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 68;
        s32 value2 = arg1 - value_4;
        for (;;) {
            auto* object = as<Object_41>(&self->field_0->items_0[value]);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 1.0f;
                object->field_8 = 0.0f;
                object->field_C = 0.0f;
                object->field_10 = 0.0f;
                object->field_14 = 0.0f;
                object->field_18 = 1.0f;
                object->field_1C = 0.0f;
                object->field_20 = 0.0f;
                object->field_24 = 0.0f;
                object->field_28 = 0.0f;
                object->field_2C = 1.0f;
                object->field_30 = 0.0f;
                object->field_34 = 0.0f;
                object->field_38 = 0.0f;
                object->field_3C = 0.0f;
                object->field_40 = 1.0f;
            }
            value += 68;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        auto* child_0 = self->field_0.get();
        const s32 value4 = self->field_4 * 17;
        Object_42* object2 = pointer<Object_42>(at<s32>(child_0, value4 * 4));
        auto* p = as<s32>(advance(child_0, value4 * 4));
        if (object2) {
            letGo(object2);
            *p = 0;
        }
    }
    self->field_4 = arg1;
}

// ---- functions whose arguments come in registers
void enter_7BC4E0(Cpu& c) { enterPrivate(c, 0, [&] { return Plane_BindCrashEffect(incoming<Plane*>(c.ecx), incoming<Object_14*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::appendEffect), "auto_effects", "LiveEffectReferences_Append", GAME_MEMBER(LiveEffectReferences_Append)},
    {EXE_ROW(fn::effects::fn_78D6C0), "auto_effects", "function_78D6C0", GAME_MEMBER(function_78D6C0)},
    {EXE_ROW(fn::effects::Plane_QueryFailureEffectState), "auto_effects", "Plane_QueryFailureEffectState", GAME_MEMBER(Plane_QueryFailureEffectState)},
    {s32(game::exe::fn::hit::planeHitsWater), "auto_effects", "Plane_BindCrashEffect", enter_7BC4E0},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffectRecord_CopyConstruct), "auto_effects", "PlaneEngineEffectRecord_CopyConstruct", GAME_MEMBER(PlaneEngineEffectRecord_CopyConstruct)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffect_Construct), "auto_effects", "PlaneEngineEffect_Construct", GAME_MEMBER(PlaneEngineEffect_Construct)},
    {EXE_ROW(fn::other::BSP_EffectVector_Construct_00D05AB8), "auto_effects", "EffectVector_Construct", GAME_MEMBER(EffectVector_Construct)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffectVector_Reserve), "auto_effects", "PlaneEngineEffectVector_Reserve", GAME_MEMBER(PlaneEngineEffectVector_Reserve)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffectVector_Resize), "auto_effects", "PlaneEngineEffectVector_Resize", GAME_MEMBER(PlaneEngineEffectVector_Resize)},
};
extern "C" const x32::Fn k3a_0074D780 = GAME_MEMBER(LiveEffectReferences_Append); extern "C" void k3_0074D780(x32::Cpu& c) { k3a_0074D780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078D6C0 = GAME_MEMBER(function_78D6C0); extern "C" void k3_0078D6C0(x32::Cpu& c) { k3a_0078D6C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C34B0 = GAME_MEMBER(PlaneEngineEffectRecord_CopyConstruct); extern "C" void k3_007C34B0(x32::Cpu& c) { k3a_007C34B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C4470 = GAME_MEMBER(EffectVector_Construct); extern "C" void k3_007C4470(x32::Cpu& c) { k3a_007C4470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C9170 = GAME_MEMBER(PlaneEngineEffectVector_Reserve); extern "C" void k3_007C9170(x32::Cpu& c) { k3a_007C9170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C9290 = GAME_MEMBER(PlaneEngineEffectVector_Resize); extern "C" void k3_007C9290(x32::Cpu& c) { k3a_007C9290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007BC4E0 = &::game::xeffects74d780e::enter_7BC4E0; extern "C" void k3_007BC4E0(x32::Cpu& c) { k3a_007BC4E0(c); }   // K3 direct target (batch 6: adapter of this module)
