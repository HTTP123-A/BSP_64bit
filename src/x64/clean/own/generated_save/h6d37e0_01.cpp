// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h6d37e0_calls.h"

namespace game::h6d37e0 {
namespace {
// the slots of the archive and the kinds of its values
constexpr int kOpen = 1, kClose = 2, kWrite = 3;
constexpr s32 kNamed = 0, kNumbered = 1;
constexpr s32 kFloat = 2, kEntity = 4;

void writeEntity(Archive* archive, u32 name, s32 entity) { callVirtual(archive, kWrite, {kNamed, name, kEntity, entity}); }

// 6D37E0
void AirField_Serialize(AirField* self, Archive* archive) {
    exe::VehicleUnit_LoadArchiveCommon(self, archive);
    callVirtual(archive, kOpen, {kNamed, kText_airBase});
    exe::AirOpsBlock_DeclareLuaProperties(&self->airBase, archive);
    callVirtual(archive, kClose);

    callVirtual(archive, kOpen, {kNamed, kText_airField});
    callVirtual(archive, kWrite, {kNamed, kText_runwayWidth, kFloat, self->runway ? self->runway->width : 0.0f});
    callVirtual(archive, kWrite, {kNamed, kText_runwayLength, kFloat, self->runway ? self->runway->length : 0.0f});
    callVirtual(archive, kOpen, {kNamed, kText_hangars});
    for (u32 i = 0; i < self->hangarCount; ++i) {
        const Hangar* hangar = self->hangars.get() + i;
        callVirtual(archive, kOpen, {kNumbered, i});
        writeEntity(archive, kText_entityID, hangar->entity);
        writeEntity(archive, kText_entryPathID, exe::PathObject_GetEntity(hangar->entryPath));
        writeEntity(archive, kText_exitPathID, exe::PathObject_GetEntity(hangar->exitPath));
        callVirtual(archive, kClose);
    }
    callVirtual(archive, kClose);
    WeaponDirector* director = self->weaponDirector.get();
    callVirtual(archive, kOpen, {kNamed, kText_gameUnit});
    exe::WeaponDirector_VisitProperties(director, archive);
    callVirtual(archive, kClose);
    callVirtual(archive, kClose);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::save::AirField_Serialize), "auto_save", "AirField_Serialize", GAME_MEMBER(AirField_Serialize)},
};
const bool installed = install(rows);
}  // namespace
}
