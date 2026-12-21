// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h5638f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h5638f0 {
namespace {
// 5638F0
// the order on the stack
struct Frame {
    LuaObject temporary;
    String path;
    LeaderboardRow row;
    LuaObject list;
    LuaObject board;
    LuaObject table;
    LuaObject item;
    LuaObject root;
    VectorPlace place;
    u32 unused;
    LuaObject column;
    LuaObject globals;
    LuaStateOwner lua;
};

void setByName(LuaObject* result, LuaObject* table, u32 name, LuaObject* temporary) {
    exe::LuaObject_Assign(result, exe::LuaObject_GetByName(table, temporary, name));
    exe::LuaObject_Destruct(temporary);
}

void setByIndex(LuaObject* result, LuaObject* table, s32 index, LuaObject* temporary) {
    exe::LuaObject_Assign(result, exe::LuaObject_GetByIndex(table, temporary, index));
    exe::LuaObject_Destruct(temporary);
}

bool hasIndex(LuaObject* table, s32 index, LuaObject* temporary) {
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(table, temporary, index));
    exe::LuaObject_Destruct(temporary);
    return !isNil;
}

void setText(String& text, LuaObject* table, u32 name, LuaObject* temporary) {
    const char* characters = exe::LuaObject_GetString(exe::LuaObject_GetByName(table, temporary, name));
    text.assign(characters ? std::string_view(characters) : std::string_view());
    exe::LuaObject_Destruct(temporary);
}

void append(IntegerVector* vector, Frame& frame, s32 value) {
    if (vector->first && vector->last.get() < vector->end.get()) {
        *vector->last.get() = value;
        vector->last.address += sizeof(s32);
        return;
    }
    exe::function_441F30(vector, &frame.place, vector, vector->last, &value);
}

// The exe checks every vector it empties (first <= last, else _invalid_parameter_noinfo, which stops the game) before it erases the range.
void checkRange(u32 first, u32 last) {
    if (first > last) call(::game::exe::fn::crt::invalidParameter, 0);
}

void openLeaderboards(Frame& frame) {
    exe::LuaStateOwner_Construct(&frame.lua);
    exe::LuaStateOwner_Open(&frame.lua, 4);
    frame.path.construct(pointer<char>(kText_Scripts_datatables_Leaderboards_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&frame.lua, &frame.path, 0);
    frame.path.destroy();
    for (auto& ids : g_E19434) {
        checkRange(ids.first.address, ids.last.address);
        ids.last = ids.first;
    }
    auto* rows = &g_E19464;
    checkRange(rows->first.address, rows->last.address);
    VectorPlace erased{};
    exe::STL_LeaderboardRowVector_EraseRange(rows, &erased, rows, rows->first, rows, rows->last);
    exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&frame.lua, &frame.globals), &frame.root, kText_Leaderboards);
    exe::LuaObject_Destruct(&frame.globals);
}

// three lists of the numbers of boards
void readIds(Frame& frame) {
    auto* temporary = &frame.temporary;
    setByName(&frame.table, &frame.root, kText_LB_UniqueID, temporary);
    for (s32 kind = 0; kind < 3; ++kind) {
        setByIndex(&frame.list, &frame.table, kind + 1, temporary);
        for (s32 i = 1; hasIndex(&frame.list, i, temporary); ++i) {
            setByIndex(&frame.item, &frame.list, i, temporary);
            append(&g_E19434[kind], frame, exe::LuaObject_GetInteger(&frame.item));
        }
    }
}

void readRow(Frame& frame, s32 index) {
    auto* temporary = &frame.temporary;
    auto& row = frame.row;
    setByIndex(&frame.board, &frame.table, index, temporary);
    row.id = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.board, temporary, kText_ID));
    exe::LuaObject_Destruct(temporary);
    setText(row.name, &frame.board, kText_Name, temporary);
    setText(row.columnName, &frame.board, kText_ColumnName, temporary);
    setText(row.description, &frame.board, kText_TableDesc, temporary);
    setByName(&frame.list, &frame.board, kText_Columns, temporary);
    s32 count = 0;
    while (count < 8 && hasIndex(&frame.list, count + 1, temporary)) {
        row.columns[count] = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(&frame.list, &frame.column, count + 1));
        exe::LuaObject_Destruct(&frame.column);
        ++count;
    }
    row.columnCount = count;
}

// 5638F0
void LeaderboardsScreen_ReadTable() {
    Frame frame{};
    openLeaderboards(frame);
    exe::LuaObject_Construct(&frame.table);
    exe::LuaObject_Construct(&frame.list);
    exe::LuaObject_Construct(&frame.item);
    readIds(frame);
    setByName(&frame.table, &frame.root, kText_LBoards, &frame.temporary);
    exe::LuaObject_Construct(&frame.board);
    for (s32 i = 1; i <= 18; ++i) {                                       // a board that is missing in the file gets an empty row
        frame.row = {};
        if (hasIndex(&frame.table, i, &frame.temporary)) readRow(frame, i);
        exe::function_5636D0(&g_E19464, &frame.row);
        exe::LeaderboardRow_Destroy(&frame.row);
    }
    exe::LuaObject_Destruct(&frame.board);
    exe::LuaObject_Destruct(&frame.item);
    exe::LuaObject_Destruct(&frame.list);
    exe::LuaObject_Destruct(&frame.table);
    exe::LuaObject_Destruct(&frame.root);
    exe::LuaStateOwner_Close(&frame.lua);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LeaderboardsScreen_ReadTable), "auto_network", "LeaderboardsScreen_ReadTable", GAME_STDCALL(LeaderboardsScreen_ReadTable)},
};
extern "C" const x32::Fn k3a_005638F0 = GAME_STDCALL(LeaderboardsScreen_ReadTable); extern "C" void k3_005638F0(x32::Cpu& c) { k3a_005638F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
