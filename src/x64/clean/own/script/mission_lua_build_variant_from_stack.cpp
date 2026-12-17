// by hand: fix_rest, 15.12.2026; the judge: proven
#include "mission_lua_build_variant_from_stack_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::script_mission_lua_build_variant_from_stack {
namespace {
// 886E00
// the value at this place of the Lua stack as a variant, tables with all their fields; below the given depth nothing is read
void MissionLua_BuildVariantFromStack(MissionLua* self, Variant* out, s32 index, s32 depth, s32 maxDepth) {
    if (depth >= maxDepth) return;
    switch (exe::LuaStack_Type(self->stack, index)) {
    case 0: case 7:                                                       // nil, userdata
        exe::variant_clear(out);
        out->type = 6;
        return;
    case 1: exe::variant_set_int(out, exe::LuaStack_ToBoolean(self->stack, index)); return;
    case 2: exe::variant_set_pointer(out, exe::LuaStack_ToUserdata(self->stack, index)); return;
    case 3: exe::variant_set_number(out, exe::LuaStack_ToFloat(self->stack, index)); return;
    case 4: {
        String text{};
        exe::variant_set_string(out, exe::NativeString_Assign(&text, exe::LuaStack_ToString(self->stack, index)));
        exe::NativeString_DestroyStorage(&text);
        return;
    }
    case 5: {
        VariantMap map{};
        LuaVariantPair pair{};
        struct { NetTableKey key; Variant value; VariantMapPlace place; } table{};
        exe::MissionLuaVariant_InitializeHeader(&map);
        exe::LuaMachine_PushNil(self->stack);
        while (exe::LuaStack_Next(self->stack, index) != 0) {             // key at -2, value at -1
            table.key = {};
            if (exe::LuaStack_IsString(self->stack, -2)) exe::NetTableKey_SetString(&table.key, exe::LuaStack_ToString(self->stack, -2));
            else exe::NetTableKey_SetInteger(&table.key, exe::LuaStack_ToIntegerLowWord(self->stack, -2));
            table.value = {s32(game::exe::var::rdata::rdata_D0E6F4), -1};
            exe::MissionLua_BuildVariantFromStack(self, &table.value, exe::LuaMachine_GetTop(self->stack), depth + 1, maxDepth);
            exe::LuaMachine_Pop(self->stack, 1);
            if (table.value.type != -1) {
                exe::LuaVariantMap_InsertUnique(&map, &table.place, exe::LuaVariantPair_Construct(&pair, &table.key, &table.value));
                exe::MissionLuaVariantMap_DestroyNode(&pair);
            }
            exe::variant_destruct(&table.value);
            table.key.text.destroy();
        }
        exe::variant_set_map(out, &map);
        exe::function_6EEAB0(&map);
        return;
    }
    case 6: {
        String text{};
        exe::NativeString_Assign(&text, game::exe::var::text::Function_D0E78C);
        exe::variant_set_string(out, &text);
        exe::NativeString_DestroyStorage(&text);
        return;
    }
    default: {
        u32 info[25]{};
        exe::LuaStack_GetCallerInfo(self->stack, 1, info);
    }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLua_BuildVariantFromStack), "script_mission_lua_build_variant_from_stack", "MissionLua_BuildVariantFromStack", GAME_MEMBER(MissionLua_BuildVariantFromStack)},
};
extern "C" const x32::Fn k3a_00886E00 = GAME_MEMBER(MissionLua_BuildVariantFromStack); extern "C" void k3_00886E00(x32::Cpu& c) { k3a_00886E00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
