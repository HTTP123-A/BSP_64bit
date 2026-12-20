// xweapons90c5d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xweapons90c5d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons90c5d0e {
namespace {
// 90C5D0
bool LegacySave_MidwayFolderPreexisted() {
    u32 local[65]{};
    if (call<s32>(imported(kImport_SHGetSpecialFolderPathA), 0, {0, local, 5, 0}) != 0) {
        String string2{};
        exe::NativeString_Assign(&string2, kText_Battlestations_Midway_save);
        String string{};
        String string3{};
        exe::NativeString_Concat(exe::NativeString_Assign(&string3, local), &string, &string2);
        string3.destroy();
        string2.destroy();
        auto* characters = string.characters.get();
        if (!characters) characters = pointer<char>(game::exe::var::data::data_F899A0);
        if (call<s32>(imported(kImport_CreateDirectoryA), 0, {characters, 0}) == 0 && call<s32>(imported(kImport_GetLastError), 0) == 183) {
            string.destroy();
            return true;
        }
        string.destroy();
    }
    return false;
}

// 910500
s32 ScoreTable_RemainingUnitPoints(ScoreTable* self, s32 arg1, s32 arg2) {
    Object_3& local = argumentObject<Object_3>(1);
    auto* result = exe::function_90E740(&self->field_1428, &local);
    local.field_0 = *result;
    local.field_0 = self->field_1464 * local.field_0;
    const s32 singleton = exe::GlobalConfig_GetSingleton(0);
    const s32 value_4 = local.field_4;
    Object_4* object = pointer<Object_4>(u32(singleton) + 44);
    game::checked::checkIndex<4>(object, u32(value_4));
    const s32 levels = object->field_4 ? (at<s32>(object, 8) - at<s32>(object, 4)) >> 2 : 0;
    if (value_4 < 0 || value_4 >= levels) return 0;                       // guard by hand: a score level outside the table counts 0; the exe reports it (above) and reads behind it
    local.field_0 = object->field_4.get()[value_4] * local.field_0;
    local.field_4 = s32(std::rint(local.field_0));
    return local.field_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LegacySave_MidwayFolderPreexisted), "auto_weapons", "LegacySave_MidwayFolderPreexisted", GAME_STDCALL(LegacySave_MidwayFolderPreexisted)},
    {EXE_ROW(fn::weapons::BSP_ScoreTable_RemainingUnitPoints), "auto_weapons", "ScoreTable_RemainingUnitPoints", GAME_MEMBER(ScoreTable_RemainingUnitPoints)},
};
extern "C" const x32::Fn k3a_00910500 = GAME_MEMBER(ScoreTable_RemainingUnitPoints); extern "C" void k3_00910500(x32::Cpu& c) { k3a_00910500(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
