// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9aa410_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9aa410 {
namespace {
// 9AA410
void BotApproachDogfight_Save(BotApproachDogfight* self, ArchiveWriterRef* archive) {
    Object_4 section{};
    exe::ArchiveWriterRef_Open(archive, &section, 0, kText_targetLock);
    exe::BotApproachTargetRef_Save(&self->field_2C, section.field_0, section.field_4, section.field_8);
    callVirtual(archive, 3 /* ForwardSlot0C */, {0, kText_squadName, 4, self->field_CC});
    callVirtual(archive, 3 /* ForwardSlot0C */, {0, kText_inattackrange, 3, self->field_D0});
    callVirtual(archive, 3 /* ForwardSlot0C */, {0, kText_targetfindangle, 2, self->field_DC});
    callVirtual(archive, 3 /* ForwardSlot0C */, {0, kText_targetfindweight, 2, self->field_E0});
    callVirtual(archive, 3 /* ForwardSlot0C */, {0, kText_washittimer, 2, self->field_E8});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachDogfight_Save), "auto_ai", "BotApproachDogfight_Save", GAME_MEMBER(BotApproachDogfight_Save)},
};
extern "C" const x32::Fn k3a_009AA410 = GAME_MEMBER(BotApproachDogfight_Save); extern "C" void k3_009AA410(x32::Cpu& c) { k3a_009AA410(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
