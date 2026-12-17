#pragma once
#include "../auto/auto_support.h"

namespace game::script_squad_ordnance_trigger_check {
#pragma pack(push, 1)
struct SquadOrdnanceTrigger;
struct PlaneSquadron;

struct SquadOrdnanceTrigger {
    u8 unknown_0[0x30];
    Ref<PlaneSquadron> planeSquadron_30;
};
static_assert(sizeof(SquadOrdnanceTrigger) == 0x34);
struct PlaneSquadron {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSquadron) == 0x4);
#pragma pack(pop)
}
