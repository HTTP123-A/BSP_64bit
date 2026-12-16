// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h6addc0_calls.h"

namespace game::h6addc0 {
namespace {
constexpr u32 kGlobalsOwner = 0x1A0C;        // in the game
constexpr s32 kToTheEnd = 0x7FFFFFFF;

// takes the next part off the path ("|name" or "|#number") and replaces the table by its field
void enterNext(String& path, LuaObject& table) {
    bool isNumber{};
    {
        OwnedString mark;
        const String* first = exe::NativeString_Substring(&path, &mark, 1, 1);
        isNumber = first->characters && exe::stricmp(first->characters, kText_number) == 0;
    }
    const s32 start = isNumber ? 2 : 1;
    s32 end = path.length;
    if (path.characters && path.length != 0) {
        const s32 found = exe::strcspn(path.characters.get() + 1, kText_separator) + 1;
        if (found != -1) end = found;
    }
    OwnedString key;
    exe::NativeString_Substring(&path, &key, start, end - start);
    {
        OwnedString rest;
        path.assign(*exe::NativeString_Substring(&path, &rest, end, kToTheEnd));
    }
    LuaObject field{};
    if (isNumber) {
        const s32 index = s32(exe::atof(key.characters ? Word(key.characters) : Word(kText_empty)));
        exe::LuaObject_Assign(&table, exe::LuaObject_GetByIndex(&table, &field, index));
    }
    else {
        exe::LuaObject_Assign(&table, exe::LuaObject_GetByNativeString(&table, &field, &key));
    }
    exe::LuaObject_Destruct(&field);
}

// 6ADDC0
// the saved field holds "T:" and the path of a table from the globals: puts the table itself in its place. Object and key are given by value.
void MissionLoad_ResolveTableRefByStringKey(s32, s32, s32, s32, s32, s32, char*) {
    LuaObject& owner = argumentObject<LuaObject>(1);
    String& name = argumentObject<String>(6);
    LuaObject saved{};
    exe::LuaObject_GetByNativeString(&owner, &saved, &name);
    {
        OwnedString path;
        {
            OwnedString text;
            exe::NativeString_Substring(exe::NativeString_Assign(&text, exe::LuaObject_GetString(&saved)), &path, 3, kToTheEnd);
        }
        LuaObject table{};
        exe::LuaStateOwner_GetGlobals(g_game + kGlobalsOwner, &table);
        while (path.length != 0) enterNext(path, table);
        exe::LuaObject_SetObject(&owner, &name, &table);
        exe::LuaObject_Destruct(&table);
    }
    exe::LuaObject_Destruct(&saved);
    exe::LuaObject_Destruct(&owner);
    name.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLoad_ResolveTableRefByStringKey), "auto_mission", "MissionLoad_ResolveTableRefByStringKey", GAME_STDCALL(MissionLoad_ResolveTableRefByStringKey)},
};
const bool installed = install(rows);
}  // namespace
}
