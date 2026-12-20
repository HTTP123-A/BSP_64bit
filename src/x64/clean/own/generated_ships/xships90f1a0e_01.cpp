// xships90f1a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships90f1a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships90f1a0e {
namespace {
// 90F1A0
void MissionScoring_AddSlotShipScore(MissionScoring* self, s32 arg1, s32 arg2, s32 arg3) {
    g_E198C4->field_B8->field_14 = 0;
    auto* index = exe::STL_CaseInsensitiveStringIntMap_Index(advance(&self->vtable[arg1], 52), arg2);
    *index += arg3;
}

// 914100
// to polish: block left with break
void MissionScoring_RecordRepairCompleted(MissionScoring* self, UnitInstance* unitInstance) {
    String string{};
    s32 value{};
    u32 value2{};
    u32 value_180{};
    do {
        value_180 = unitInstance->field_180;
        if (value_180 > 7u) {
            value2 = 0u;
        }
        else {
            exe::NativeString_Assign(&string, kText_GA_PL);
            auto* record = exe::AwardTable_FindRecord(g_E19900 + 16, &string);
            checked::checkIndex<4>(advance(record, 0x44), 0);
            auto* child_48 = record->field_48.get();
            const float health = exe::UnitInstance_GetHealth(unitInstance);
            if (float(*child_48) >= health * 1e+02f && unitInstance->field_370 > 0.0f) {
                value2 = 1u;
                value = 1;
                break;
            }
            value2 = 1u;
        }
        value = 0;
    } while (false);
    if (value2 & 1) string.destroy();
    if (u8(value) != 0) {
        const s32 value_174 = unitInstance->field_174;
        auto* object = advance(&self->vtable[0], s32(value_180 * 0x284));
        u32 value3 = 0u;
        for (;;) {
            auto* child_144 = object->field_144.get();
            if (!child_144 || value3 >= u32(object->field_148 - s32(addressOf(child_144)) >> 1)) break;
            checked::checkIndexShift<1>(advance(object, 0x140), value3);
            if (*advance(child_144, s32(value3 << 1)) == value_174) {
                part<u16>(string.length, 0) = u16(value_174);
                string.characters.address = bitsOf(g_F876A4);
                exe::function_90E7C0(&object->field_150, &string);
            }
            ++value3;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::missionScoring::addSlotShipScore), "auto_ships", "MissionScoring_AddSlotShipScore", GAME_MEMBER(MissionScoring_AddSlotShipScore)},
    {EXE_ROW(fn::events::countRepair), "auto_ships", "MissionScoring_RecordRepairCompleted", GAME_MEMBER(MissionScoring_RecordRepairCompleted)},
};
extern "C" const x32::Fn k3a_00914100 = GAME_MEMBER(MissionScoring_RecordRepairCompleted); extern "C" void k3_00914100(x32::Cpu& c) { k3a_00914100(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
