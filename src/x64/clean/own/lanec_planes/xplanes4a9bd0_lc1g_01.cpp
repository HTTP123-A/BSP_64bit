// xplanes4a9bd0_lc1g_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes4a9bd0_lc1g_calls.h"

namespace game::xplanes4a9bd0_lc1g {
namespace {
// 4A9BD0
void PlanePartClasses_LoadGlobals() {
    exe::STL_CheckedClassWordVector_Resize(game::exe::var::data::data_E1875C, 0, 0);
    exe::STL_CheckedFloatVector_Resize(game::exe::var::data::data_E1876C, 0, 0);
    exe::STL_CheckedFloatVector_Resize(game::exe::var::data::data_E1879C, 0, 0);
    exe::STL_CheckedDwordVector_Resize(game::exe::var::data::data_E1878C, 0, 0);
    exe::STL_CheckedDwordVector_Resize(game::exe::var::data::data_E187AC, 0, 0);
    exe::STL_CheckedFloatVector_Resize(game::exe::var::data::data_E1877C, 0, 0);
    struct { Object_1 part; u8 rest[16]; } local_{};
    Object_1& local = local_.part;
    exe::LuaObject_Destruct(&local.field_168, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_168), &local.field_48, kText_PlanePartClassWeights));
    if (!exe::LuaObject_IsNil(&local.field_48)) {
        exe::LuaObject_Construct(&local.field_4);
        exe::LuaObject_Construct(&local.field_2C);
        exe::LuaObject_IterateFirst(&local.field_48, &local.field_4, &local.field_2C);
        s32 isUnbound = exe::LuaObject_IsUnbound(&local.field_4);
        while (u8(isUnbound) == 0) {
            const s32 string = exe::LuaObject_GetString(&local.field_4);
            local.field_40.length = 0;
            local.field_40.characters.address = 0;
            exe::NativeString_Resize(&local.field_40, s32(std::strlen(as<char>(pointer<void>(string)))), 1);
            auto* characters = local.field_40.characters.get();
            const s32 length2 = local.field_40.length;
            if (characters) std::memcpy(characters, pointer<void>(string), u32(length2 + 1));
            const s32 fromGlobals = exe::PlanePartClass_LoadFromGlobals(&local.field_40);
            local.field_0 = floatOf(fromGlobals);
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
            }
            if (fromGlobals != 0) {
                exe::function_4A9340(game::exe::var::data::data_E1875C, &local);
                local.field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&local.field_2C, &local.field_18, 1));
                exe::LuaObject_Destruct(&local.field_18, exe::function_45AFD0(game::exe::var::data::data_E1876C, &local));
                local.field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&local.field_2C, &local.field_18, 2));
                exe::LuaObject_Destruct(&local.field_18, exe::function_45AFD0(game::exe::var::data::data_E1879C, &local));
                local.field_0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&local.field_2C, &local.field_18, 3));
                exe::LuaObject_Destruct(&local.field_18, exe::function_45AFD0(game::exe::var::data::data_E1877C, &local));
            }
            exe::LuaObject_IterateNext(&local.field_48, &local.field_4, &local.field_2C);
            isUnbound = exe::LuaObject_IsUnbound(&local.field_4);
        }
        exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_2C, isUnbound));
    }
    exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, exe::LuaObject_Assign(&local.field_48, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_4), &local.field_18, kText_PlanePartClassMaxNum))));
    if (!exe::LuaObject_IsNil(&local.field_48)) {
        exe::LuaObject_Construct(&local.field_2C);
        exe::LuaObject_Construct(&local.field_4);
        exe::LuaObject_IterateFirst(&local.field_48, &local.field_2C, &local.field_4);
        s32 isUnbound2 = exe::LuaObject_IsUnbound(&local.field_2C);
        while (u8(isUnbound2) == 0) {
            s32 integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(&local.field_4, &local.field_18, 1));
            const s32 global_E18790 = g_E18790;
            auto* object_5 = g_E18794.get();
            local.field_0 = floatOf(integer);
            if (global_E18790 != 0 && u32(s32(addressOf(object_5)) - global_E18790 >> 2) < u32(g_E18798 - global_E18790 >> 2)) {
                object_5->field_0 = integer;
                g_E18794.address = addressOf(&object_5->field_4);
            }
            else {
                checked::checkIteratorRange(global_E18790, addressOf(object_5));
                integer = exe::function_441F30(game::exe::var::data::data_E1878C, &local.field_40, game::exe::var::data::data_E1878C, object_5, &local);
            }
            exe::LuaObject_Destruct(&local.field_18, integer);
            s32 integer2 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(&local.field_4, &local.field_18, 2));
            const s32 global_E187B0 = g_E187B0;
            auto* object_6 = g_E187B4.get();
            local.field_0 = floatOf(integer2);
            if (global_E187B0 != 0 && u32(s32(addressOf(object_6)) - global_E187B0 >> 2) < u32(g_E187B8 - global_E187B0 >> 2)) {
                object_6->field_0 = integer2;
                g_E187B4.address = addressOf(&object_6->field_4);
            }
            else {
                checked::checkIteratorRange(global_E187B0, addressOf(object_6));
                integer2 = exe::function_441F30(game::exe::var::data::data_E187AC, &local.field_160, game::exe::var::data::data_E187AC, object_6, &local);
            }
            exe::LuaObject_Destruct(&local.field_18, integer2);
            exe::LuaObject_IterateNext(&local.field_48, &local.field_2C, &local.field_4);
            isUnbound2 = exe::LuaObject_IsUnbound(&local.field_2C);
        }
        exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, isUnbound2));
    }
    exe::TrafficWeights_Normalize(game::exe::var::data::data_E1876C);
    exe::TrafficWeights_Normalize(game::exe::var::data::data_E1879C);
    exe::TrafficWeights_Normalize(game::exe::var::data::data_E1877C);
    const s32 integer3 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_SmallPlanePartCount), &local.field_18, 1));
    g_E18758 = integer3;
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, integer3)));
    const s32 integer4 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_SmallPlanePartCount), &local.field_18, 2));
    g_E18754 = integer4;
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, integer4)));
    const s32 integer5 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_LargePlanePartCount), &local.field_18, 1));
    g_E18750 = integer5;
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, integer5)));
    const s32 integer6 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_LargePlanePartCount), &local.field_18, 2));
    g_E1874C = integer6;
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, integer6)));
    g_E18748 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_PlanePartBornRange), &local.field_18, 1));
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, 0)));
    g_E18744 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_PlanePartBornRange), &local.field_18, 2));
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, 0)));
    g_E18738 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_ExplosionChance), &local.field_18, 1));
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, 0)));
    g_E18734 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_ExplosionChance), &local.field_18, 2));
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, 0)));
    g_E18730 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_ExplosionChanceDistRange), &local.field_18, 1));
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, 0)));
    g_E1872C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_ExplosionChanceDistRange), &local.field_18, 2));
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, 0)));
    g_E18728 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_ExplosionChanceDistMul), &local.field_18, 1));
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, 0)));
    g_E18724 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_2C), &local.field_4, kText_ExplosionChanceDistMul), &local.field_18, 2));
    exe::LuaObject_Destruct(&local.field_2C, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, 0)));
    g_E1873C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_124), &local.field_4, kText_MaxExplosionNum), &local.field_18, 1));
    exe::LuaObject_Destruct(&local.field_124, exe::LuaObject_Destruct(&local.field_4, exe::LuaObject_Destruct(&local.field_18, 0)));
    g_E18740 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_14C), &local.field_18, kText_MaxExplosionNum), &local.field_124, 2));
    exe::LuaObject_Destruct(&local.field_14C, exe::LuaObject_Destruct(&local.field_18, exe::LuaObject_Destruct(&local.field_124, 0)));
    g_E18720 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_5C), &local.field_14C, kText_SpinVSPowerLostChance));
    exe::LuaObject_Destruct(&local.field_5C, exe::LuaObject_Destruct(&local.field_14C, 0));
    g_E1871C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_AC), &local.field_5C, kText_EngineFireChance));
    exe::LuaObject_Destruct(&local.field_AC, exe::LuaObject_Destruct(&local.field_5C, 0));
    g_E18718 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_FC), &local.field_5C, kText_DeadEngineFireDelay), &local.field_AC, 1));
    exe::LuaObject_Destruct(&local.field_FC, exe::LuaObject_Destruct(&local.field_5C, exe::LuaObject_Destruct(&local.field_AC, 0)));
    g_E18714 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_84), &local.field_AC, kText_DeadEngineFireDelay), &local.field_FC, 2));
    exe::LuaObject_Destruct(&local.field_84, exe::LuaObject_Destruct(&local.field_AC, exe::LuaObject_Destruct(&local.field_FC, 0)));
    g_E186F8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_70), &local.field_FC, kText_SinglePartBornTime), &local.field_84, 1));
    exe::LuaObject_Destruct(&local.field_70, exe::LuaObject_Destruct(&local.field_FC, exe::LuaObject_Destruct(&local.field_84, 0)));
    g_E186F4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_98), &local.field_84, kText_SinglePartBornTime), &local.field_70, 2));
    exe::LuaObject_Destruct(&local.field_98, exe::LuaObject_Destruct(&local.field_84, exe::LuaObject_Destruct(&local.field_70, 0)));
    g_E18710 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_C0), &local.field_70, kText_ExplosionExplosionDelay), &local.field_98, 1));
    exe::LuaObject_Destruct(&local.field_C0, exe::LuaObject_Destruct(&local.field_70, exe::LuaObject_Destruct(&local.field_98, 0)));
    g_E1870C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_E8), &local.field_98, kText_ExplosionExplosionDelay), &local.field_C0, 2));
    exe::LuaObject_Destruct(&local.field_E8, exe::LuaObject_Destruct(&local.field_98, exe::LuaObject_Destruct(&local.field_C0, 0)));
    g_E18708 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_110), &local.field_C0, kText_SpinExplosionDelay), &local.field_E8, 1));
    exe::LuaObject_Destruct(&local.field_110, exe::LuaObject_Destruct(&local.field_C0, exe::LuaObject_Destruct(&local.field_E8, 0)));
    g_E18704 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_D4), &local.field_E8, kText_SpinExplosionDelay), &local.field_110, 2));
    exe::LuaObject_Destruct(&local.field_D4, exe::LuaObject_Destruct(&local.field_E8, exe::LuaObject_Destruct(&local.field_110, 0)));
    g_E18700 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &local.field_138), &local.field_110, kText_PowerLostExplosionDelay), &local.field_D4, 1));
    exe::LuaObject_Destruct(&local.field_138, exe::LuaObject_Destruct(&local.field_110, exe::LuaObject_Destruct(&local.field_D4, 0)));
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    g_E186FC = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject), &local.field_D4, kText_PowerLostExplosionDelay), &local.field_138, 2));
    exe::LuaObject_Destruct(&local.field_48, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&local.field_D4, exe::LuaObject_Destruct(&local.field_138, 0))));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlanePartClasses_LoadGlobals), "lanec_planes", "PlanePartClasses_LoadGlobals", GAME_STDCALL(PlanePartClasses_LoadGlobals)},
};
const bool installed = install(rows);
}  // namespace
}
