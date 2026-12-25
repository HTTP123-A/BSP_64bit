// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h4aed50_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h4aed50 {
namespace {
// 4AED50
constexpr s32 kMostParts = 99;

template <class T> void pushBack(PointerVector<T>& list, T* value) {
    if (list.begin && list.size() < list.capacity()) {
        list.end->address = addressOf(value);
        list.end.address += 4;
        return;
    }
    checked::checkIteratorRange(list.begin.address, list.end.address);
    Ref<T> item{addressOf(value)};
    u32 place[2]{};
    exe::PointerVector_Insert(list, place, &item);
}

s32 readPartsNumber(LuaObject* table, s32 index) {
    LuaObject list{}, value{};
    const s32 number = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(table, &list, kText_PartsNum), &value, index));
    exe::LuaObject_Destruct(&value);
    exe::LuaObject_Destruct(&list);
    return number;
}

ShipPart* readPart(LuaObject* table) {
    auto* part = as<ShipPart>(allocate(sizeof(ShipPart)));
    if (part) *part = {kTable_ShipExplosion, 0, 0};
    LuaObject value{};
    part->weight = std::max(exe::LuaObject_GetInteger(exe::LuaObject_GetByName(table, &value, kText_Weight)), 0);
    exe::LuaObject_Destruct(&value);
    const s32 text = exe::LuaObject_GetString(exe::LuaObject_GetByName(table, &value, kText_Class));
    {
        OwnedString name;
        name.construct(pointer<char>(text));
        part->partClass = exe::ShipPartClass_LoadFromGlobals(&name);
    }
    exe::LuaObject_Destruct(&value);
    return part;
}

ShipPartsTable* readTable(LuaObject* source, s32 explosion) {
    auto* table = as<ShipPartsTable>(allocate(sizeof(ShipPartsTable)));
    if (table) {
        table->vtable = kTable_PtrVectorOwner00CE6F68;
        table->parts.begin.address = 0;
        table->parts.end.address = 0;
        table->parts.capacityEnd = 0;
        table->weight = 0;
    }
    table->explosion = explosion;
    table->fewestParts = readPartsNumber(source, 1);
    table->mostParts = readPartsNumber(source, 2);
    LuaObject partSource{};
    exe::LuaObject_Construct(&partSource);
    for (s32 i = 0; i < kMostParts; ++i) {
        char name[8]{};
        exe::sprintf(name, kText_Part_d, i);
        LuaObject value{};
        const bool isTable = exe::LuaObject_IsTable(exe::LuaObject_GetByName(source, &value, name));
        exe::LuaObject_Destruct(&value);
        if (!isTable) continue;
        exe::LuaObject_Assign(&partSource, exe::LuaObject_GetByName(source, &value, name));
        exe::LuaObject_Destruct(&value);
        ShipPart* part = readPart(&partSource);
        pushBack(table->parts, part);
        table->weight += part->weight;
    }
    exe::LuaObject_Destruct(&partSource);
    pushBack(g_tables, table);
    return table;
}

// Lua table ShipExplosion[number], read once; null when it is missing and not needed
ShipPartsTable* ShipExplosion_ReadPartsTable(s32 explosion, u8 isNeeded) {
    for (u32 i = 0; i < g_tables.size(); ++i) {
        ShipPartsTable* known = advance(g_tables.begin, s32(i * 4))->get();
        if (known->explosion == explosion) {
            checked::checkIndex<4>(&g_tables, i);
            known = advance(g_tables.begin, s32(i * 4))->get();
            if (known) return known;
            break;
        }
    }
    LuaObject globals{}, all{}, source{};
    exe::LuaStateOwner_GetGlobals(g_E188A8 + 0x1A0C, &globals);
    exe::LuaObject_GetByName(&globals, &all, kText_ShipExplosion);
    char number[12]{};
    exe::sprintf(number, kText_d, explosion);
    exe::LuaObject_GetByName(&all, &source, number);
    ShipPartsTable* table = exe::LuaObject_IsNil(&source) && isNeeded == 0 ? nullptr : readTable(&source, explosion);
    exe::LuaObject_Destruct(&source);
    exe::LuaObject_Destruct(&all);
    exe::LuaObject_Destruct(&globals);
    return table;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipExplosion_ReadPartsTable), "auto_effects", "ShipExplosion_ReadPartsTable", GAME_REGISTERS(ShipExplosion_ReadPartsTable)},
};
extern "C" const x32::Fn k3a_004AED50 = GAME_REGISTERS(ShipExplosion_ReadPartsTable); extern "C" void k3_004AED50(x32::Cpu& c) { k3a_004AED50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
