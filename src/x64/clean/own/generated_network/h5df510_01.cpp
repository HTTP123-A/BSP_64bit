// by hand: fix_network, 15.12.2026; the judge: weak
#include "h5df510_calls.h"

namespace game::h5df510 {
namespace {
struct OwnedLuaObject : LuaObject {
    OwnedLuaObject() : LuaObject{} {}
    ~OwnedLuaObject() { exe::LuaObject_Destruct(this); }
};

struct NameList : PooledStringList {
    NameList() : PooledStringList{} {
        head.address = addressOf(exe::PooledStringList_AllocateSentinel());
        clear();
    }
    ~NameList() {
        clear();
        exe::free(head);
        head.address = 0;
    }
    void clear() { exe::PooledStringList_ClearStorage(this); }
    void add(const String& name) {
        NameNode* const end = head.get();
        NameNode* const node = exe::NativeRenderResourceAliasNode_AllocateCopy(end, end->previous, &name);
        exe::NativeAliasList_GrowCount(this, 1);
        end->previous.address = addressOf(node);
        node->previous->next.address = addressOf(node);
    }
    void sortAndDropDoubles() {
        exe::STL_List_Sort(this);
        exe::function_5DA670(this);
    }
};

const char* textOf(const String& text) { return text.characters ? text.characters.get() : kEmptyText.get(); }

// the "Type" of the classes with these numbers
void addTypes(NameList& types, const LuaObject& classes, const ClassNumbers& numbers) {
    for (u32 i = 0; numbers.begin && i < u32(numbers.end.get() - numbers.begin.get()); ++i) {
        OwnedLuaObject vehicle, type;
        const LuaObject* const found = exe::LuaObject_GetByIndex(&classes, &vehicle, exe::atoi(textOf(numbers.begin.get()[i])));
        types.add(OwnedString{exe::LuaObject_GetString(exe::LuaObject_GetByName(found, &type, kText_Type))});
    }
}

bool needsContent(const LuaObject& vehicle, const String& type) {
    OwnedLuaObject name;
    OwnedString own;
    const String* const other = exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(&vehicle, &name, kText_Type), &own, kText_0);
    if (other->length != type.length || (type.length != 0 && exe::stricmp(other->characters, type.characters) != 0)) return false;
    OwnedLuaObject minimum;
    return exe::LuaObject_IsString(exe::LuaObject_GetByName(&vehicle, &minimum, kText_UnlockDLCMinimum));
}

// 5DF510
// one bit for each additional content that the vehicles of the multiplayer missions need. choice: 0-3 all modes of play, 4-7 a single one
u64 MultiGameLobby_ReadVehicleClassTypes(s32 choice) {
    OwnedLuaObject classes;
    {
        OwnedLuaObject globals;
        exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&g_E188A8->luaOwner, &globals), &classes, kText_VehicleClass);
    }
    NameList types;
    for (const Mission* mission = g_E198AC->missions->begin.get(); mission != g_E198AC->missions->end.get(); ++mission) {
        if (choice < 0 || choice > 7) {
            types.clear();
            continue;
        }
        for (const MissionSide& side : mission->sides) {
            switch (choice) {
            case 4: addTypes(types, classes, side.modes[0]); break;
            case 5: addTypes(types, classes, side.modes[2]); break;
            case 6: addTypes(types, classes, side.modes[1]); break;
            case 7: addTypes(types, classes, side.modes[3]); break;
            default:
                for (s32 mode = 4; mode < 8; ++mode) addTypes(types, classes, side.modes[mode]);
            }
        }
    }
    types.sortAndDropDoubles();
    NameList contents;
    for (const NameNode* type = types.head->next.get(); type != types.head.get(); type = type->next.get()) {
        OwnedLuaObject key;
        exe::LuaObject_Construct(&key);
        OwnedLuaObject vehicle;
        exe::LuaObject_Construct(&vehicle);
        for (exe::LuaObject_IterateFirst(&classes, &key, &vehicle); !exe::LuaObject_IsUnbound(&key); exe::LuaObject_IterateNext(&classes, &key, &vehicle)) {
            if (!needsContent(vehicle, type->name)) continue;
            OwnedLuaObject minimum;
            contents.add(OwnedString{exe::LuaObject_GetString(exe::LuaObject_GetByName(&vehicle, &minimum, kText_UnlockDLCMinimum))});
        }
    }
    u64 bits = 0;
    contents.sortAndDropDoubles();
    for (const NameNode* content = contents.head->next.get(); content != contents.head.get(); content = content->next.get()) {
        OwnedString number;                                               // "DLC_3" -> "3"
        {
            const OwnedString underscore{"_"};
            exe::NativeString_Substring(&content->name, &number, exe::NativeString_ReverseFindHeader(&content->name, &underscore, 0x7fffffff) + 1, 0x7fffffff);
        }
        bits |= shiftLeft(1, exe::atoi(textOf(number)) - 1);
    }
    return bits;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiGameLobby_ReadVehicleClassTypes), "auto_network", "MultiGameLobby_ReadVehicleClassTypes", GAME_STDCALL(MultiGameLobby_ReadVehicleClassTypes)},
};
const bool installed = install(rows);
}  // namespace
}
