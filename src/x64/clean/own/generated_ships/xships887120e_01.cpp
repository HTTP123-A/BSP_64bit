// xships887120e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships887120e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships887120e {
namespace {
// 887120
void result_sink_collect(MissionLua* self, s32 arg1, s32 arg2) {
    const s32 top = exe::LuaMachine_GetTop(self->tag);
    if (arg1 < 0) arg1 = top;
    auto* luaVariantVector = &self->numVal;
    Object_3 local{};
    for (s32 i = 1; i <= arg1; ++i) {
        local.field_0 = kTable_MissionLua;
        local.field_4 = -1;
        local.field_8 = 0;
        local.field_C.length = 0;
        local.field_C.characters.address = 0;
        exe::MissionLua_BuildVariantFromStack(self, &local, i, 0, arg2);
        exe::LuaVariantVector_PushBack(luaVariantVector, &local);
        local.field_0 = kTable_MissionLua;
        exe::variant_clear(&local);
        local.field_C.destroy();
    }
}

// 887370
void result_sink_collect_range(MissionLua* self, s32 i, s32 top, s32 arg3) {
    Object_5 local2{};
    local2.field_0 = kTable_MissionLua;
    local2.field_4 = -1;
    local2.field_8 = 0;
    local2.field_C.length = 0;
    local2.field_C.characters.address = 0;
    if (i <= 0) i = 1;
    if (top <= 0) top = exe::LuaMachine_GetTop(self->tag);
    auto* luaVariantVector = &self->numVal;
    Object_3 local{};
    for (; i <= top; ++i) {
        local.field_0 = kTable_MissionLua;
        local.field_4 = -1;
        local.field_8 = 0;
        local.field_C.length = 0;
        local.field_C.characters.address = 0;
        exe::MissionLua_BuildVariantFromStack(self, &local, i, 0, arg3);
        exe::LuaVariantVector_PushBack(luaVariantVector, &local);
        local.field_0 = kTable_MissionLua;
        exe::variant_clear(&local);
        local.field_C.destroy();
    }
    local2.field_0 = kTable_MissionLua;
    exe::variant_clear(&local2);
    local2.field_C.destroy();
}

// 90C870
s32 MissionScoring_GetSlotShipScore(MissionScoring* self, s32 arg1, s32 arg2) {
    auto* object = advance(&self->items_34[0], s32(u32(arg1) * 0x284));
    Object_8 local{};
    exe::function_4C8B80(object, &local, arg2);
    auto* child_4 = object->field_4.get();
    const u32 owner = at<u32>(&local, 0);
    checked::checkIteratorOwner(owner, addressOf(object));
    auto* child_42 = local.field_4.get();
    if (child_42 != child_4) {
        checked::checkIteratorNode(owner, addressOf(child_42));
        return child_42->field_14;
    }
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::result_sink_collect_00887120), "auto_ships", "result_sink_collect", GAME_MEMBER(result_sink_collect)},
    {EXE_ROW(fn::result::sinkCollectRange), "auto_ships", "result_sink_collect_range", GAME_MEMBER(result_sink_collect_range)},
    {EXE_ROW(fn::missionScoring::getSlotShipScore), "auto_ships", "MissionScoring_GetSlotShipScore", GAME_MEMBER(MissionScoring_GetSlotShipScore)},
};
extern "C" const x32::Fn k3a_00887120 = GAME_MEMBER(result_sink_collect); extern "C" void k3_00887120(x32::Cpu& c) { k3a_00887120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00887370 = GAME_MEMBER(result_sink_collect_range); extern "C" void k3_00887370(x32::Cpu& c) { k3a_00887370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
