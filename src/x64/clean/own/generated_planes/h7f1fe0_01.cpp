// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h7f1fe0_calls.h"
#include "own/planes/squadron_record.h"

namespace game::h7f1fe0 {
namespace {
// 7F1FE0
void PlaneSquadron_BeginOrderSpeed(PlaneSquadron* self) {
    exe::UnitOwnerEntity_ActivateAndRegister(self);
    self->field_370 = 1;
    const float x_190 = self->field_35C->field_190;
    self->field_388 = 0.5f;
    self->field_3A0 = x_190;
    self->racksAreFull = 1;
    self->field_38F = 0;
    auto* scene = self->scene.get();
    if (!scene || scene->field_4 != 3) {
        auto* block = as<PlaneSquadronCommandBlock>(allocate(556u));
        setRef(self->field_348, block ? exe::PlaneSquadronCommandBlock_Construct(block, self) : nullptr);
    }
    auto* scene2 = self->scene.get();

    struct { CommandControllerStateMessage part; u8 rest[52]; } commandControllerStateMessage_{};
    CommandControllerStateMessage& commandControllerStateMessage = commandControllerStateMessage_.part;
    s32 skill{};
    if (scene2->field_4 == 1) {
        exe::PlaneSquadron_SelectAvoidZoneLayers(self, self->field_35C->field_1EC, 1);
        skill = exe::PropertyBag_GetSkill(self);
        const auto& members = planes::rosterOf(reinterpret_cast<planes::Squadron*>(self));
        for (auto* member : members) {
            auto* plane = reinterpret_cast<Object_8*>(member);
            plane->field_58 = self->id;
            plane->field_54 = self->side;
            std::memcpy(&plane->field_188, &self->field_188, 36u);
        }
        auto* leader = reinterpret_cast<Object_8*>(members.items[0]);
        const s32 result = callVirtual<s32>(self, 4 /* NamePointerOrFallback */);
        exe::Unit_BindLuaClass(self, leader->field_538->field_70, result);
        exe::CommandControllerStateMessage_Build(&commandControllerStateMessage, self->field_348);
        auto* scene3 = self->scene.get();
        commandControllerStateMessage.field_0 = kTable_SessionMessage;
        auto* find = exe::ScenePropertyBag_Find(scene3->scenePropertyBag_8, kText_FireStance);
        if (find) {
            const s32 value3 = at<s32>(find, 12);
            if (value3 >= 0) {
                const bool yes = value3 != 0;
                const s32 result2 = callVirtual<s32>(self->field_348.get(), 9, {yes});
                auto* child_348 = self->field_348.get();
                commandControllerStateMessage.field_4 = u8(result2);
                commandControllerStateMessage.field_5 = u8(callVirtual<s32>(child_348, 10, {yes}));
            }
        }
        auto* find2 = exe::ScenePropertyBag_Find(self->scene->scenePropertyBag_8, kText_ReloadEnabled);
        if (find2 && find2->field_4 == 3) self->field_369 = find2->field_C;
        auto* find3 = exe::ScenePropertyBag_Find(self->scene->scenePropertyBag_8, kText_PlayerCommandsEnabled);
        const bool yes2 = !find3 || find3->field_C != 0;
        auto* child_3482 = self->field_348.get();
        commandControllerStateMessage.field_8 = yes2 ? 511 : 0;
        callVirtual(child_3482, 15, {&commandControllerStateMessage});
    }
    else if (scene2->field_4 == 2) {
        auto* scenePropertyBag_8 = scene2->scenePropertyBag_8.get();
        self->id = scenePropertyBag_8->field_C4;
        EntityHandleTable* child_114 = pointer<EntityHandleTable>(scenePropertyBag_8->field_114);
        if (u16(addressOf(child_114)) != 0) {
            const s32 resolve = exe::EntityHandleTable_Resolve(child_114);
            if (resolve != 0) exe::PlaneSquadron_SetHomeAirBase(self, resolve, scenePropertyBag_8->field_116);
        }
        skill = scenePropertyBag_8->field_B8;
        callVirtual(self->field_348.get(), 15, {scenePropertyBag_8->field_118});
        self->field_369 = scenePropertyBag_8->field_124;
    }
    else {
        skill = 1;
    }
    callVirtual(self, 74, {skill});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneSquadron_BeginOrderSpeed), "auto_planes", "PlaneSquadron_BeginOrderSpeed", GAME_MEMBER(PlaneSquadron_BeginOrderSpeed)},
};
const bool installed = install(rows);
}  // namespace
}
