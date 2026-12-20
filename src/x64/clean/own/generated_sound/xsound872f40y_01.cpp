// xsound872f40y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xsound872f40y_calls.h"

namespace game::xsound872f40y {
namespace {
// 872F40
u32 EffectSoundInstance_Update(EffectSoundInstance* self, u32, u32) {
    auto* child_1C = self->field_1C.get();
    const u32 value = child_1C ? -1 : 0;
    if (!(value & 0xE19311u)) return value;
    auto* child_10 = self->field_10.get();
    Vec3 place2{};
    place2.x = child_10->field_5C;
    place2.y = child_10->field_60;
    place2.z = child_10->field_64;
    auto* transform_110 = self->field_10->transform_110.get();
    if (!(transform_110->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_110);
    Vec3 place{};
    place.x = transform_110->field_120;
    place.y = transform_110->field_124;
    place.z = transform_110->field_128;
    const u32 result = callVirtual<u32>(child_1C, 13, {place.x, place.y, place.z, place2.x, place2.y, place2.z});
    return result;
}

// 87BCC0
// to polish: block left with break
void UnitInstance_InitHealthAndParts(UnitTickableEntity* self) {
    exe::UnitOwnerEntity_ActivateAndRegister(self);
    auto* child_354 = self->field_354.get();
    self->field_368 = child_354->field_4C;
    const float x_48 = child_354->field_48;
    self->field_36C = x_48;
    self->field_164 = 1.0f;
    self->field_370 = x_48;
    self->field_378 = 1;
    const s32 value_4 = child_354->field_18.field_4;
    s32 value{};
    if (value_4 == 0) {
        value = 0;
    }
    else {
        const s32 value2 = (child_354->field_20 - value_4) / 48;
        value = value2;
    }
    auto* object = &self->field_344;
    exe::STL_UnitPartPointerVector_Resize(object, value, 0);
    u32 value3 = 0u;
    s32 value4 = 0;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (!child_4 || value3 >= u32(object->field_8 - s32(addressOf(child_4)) >> 2)) break;
        auto* child_3542 = self->field_354.get();
        auto* object2 = &child_3542->field_18;
        checked::checkIndex<48>(object2, value3);
        const s32 value5 = s32(u32(object2->field_4) + value4);
        checked::checkIndex<4>(object, value3);
        *advance(object->field_4, s32(value3 << 2)) = value5;
        ++value3;
        value4 = s32(u32(value4) + 48);
    }
    auto* damageStateInstance = self->damageStateInstance.get();
    s32* child_50{};
    if (!damageStateInstance) {
        child_50 = self->field_354->field_50.get();
        if (!child_50) {
            self->modelInstance_360.address = 0;
            return;
        }
    }
    else {
        bool leave = false;
        do {
            if (callVirtual<s32>(damageStateInstance, 44) != 0) {
                leave = true;
                break;
            }
            damageStateInstance = damageStateInstance->field_3C.get();
        } while (damageStateInstance);
        if (!leave) {
            child_50 = self->field_354->field_50.get();
            if (!child_50) {
                self->modelInstance_360.address = 0;
                return;
            }
        }
        else {
            callVirtual(damageStateInstance, 44);
            child_50 = self->field_354->field_50.get();
            if (!child_50) {
                self->modelInstance_360.address = 0;
                return;
            }
        }
    }
    ModelInstance* construct{};
    do {
        if (!callVirtual<bool>(self, 23 /* IsKindOf */, {27})) {
            auto* allocate2 = as<UnitPartInstance>(allocate(428u));
            if (allocate2) {
                s32* p = pointer<s32>(*child_50 + 8);
                const s32 result = callVirtual<s32>(self, 100 /* ReturnSix */);
                construct = exe::UnitPartInstance_Construct(allocate2, self, call<s32>(u32(*p), child_50, {result, 1.0f}));
                break;
            }
        }
        else {
            auto* allocate3 = as<UnitPartInstance>(allocate(428u));
            if (allocate3) {
                s32* p2 = pointer<s32>(*child_50 + 8);
                const s32 result2 = callVirtual<s32>(self, 100 /* ReturnSix */);
                construct = exe::UnitPartInstance_Construct(allocate3, self, call<s32>(u32(*p2), child_50, {result2, s32(floatBits(0.95f))}));
                break;
            }
        }
        construct = nullptr;
    } while (false);
    s32 value_5C{};
    do {
        self->modelInstance_360.address = addressOf(construct);
        auto* child_C0 = self->field_C0.get();
        if (child_C0 && child_C0->field_4 == 2) {
            auto* scenePropertyBag_8 = child_C0->scenePropertyBag_8.get();
            exe::UnitInstance_SetModelGroupState(self, scenePropertyBag_8->field_58);
            value_5C = scenePropertyBag_8->field_5C;
        }
        else {
            exe::UnitInstance_SetModelGroupState(self, 0);
            auto* child_C02 = self->field_C0.get();
            if (child_C02) {
                auto* scenePropertyBag_82 = child_C02->scenePropertyBag_8.get();
                if (scenePropertyBag_82) {
                    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag_82, kText_Numbering);
                    if (find) {
                        value_5C = find->field_C;
                        break;
                    }
                }
            }
            value_5C = 1;
        }
    } while (false);
    if (self->field_35C != value_5C) {
        self->field_35C = value_5C;
        if (self->modelInstance_360 && (callVirtual<bool>(self, 23 /* IsKindOf */, {6}) || callVirtual<bool>(self, 23 /* IsKindOf */, {27}))) {
            exe::ModelInstance_SetNumbering(self->modelInstance_360, value_5C);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::EffectSoundInstance_Update), "auto_sound", "EffectSoundInstance_Update", GAME_MEMBER(EffectSoundInstance_Update)},
    {EXE_ROW(fn::unitInstance::initHealthAndParts), "auto_sound", "UnitInstance_InitHealthAndParts", GAME_MEMBER(UnitInstance_InitHealthAndParts)},
};
const bool installed = install(rows);
}  // namespace
}
