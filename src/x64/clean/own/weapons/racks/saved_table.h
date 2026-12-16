// saved_table.h - what a saved game says about one thing: a Lua table with a key for each kind of thing it is.
#pragma once
#include "racks_types.h"

namespace weapons::racks {
namespace calls {
constexpr u32 kEndLua = game::exe::fn::lua::end, kSavedData = game::exe::fn::saved::data, kReaderTable = game::exe::vtable::LuaReader, kAppendLua = game::exe::fn::saved::appendLua, kEnterKey = game::exe::fn::saved::enterKey, kReadField = game::exe::fn::saved::readField, kLeaveKey = game::exe::fn::saved::leaveKey, kEndReader = game::exe::fn::saved::endReader;
}
struct LuaValue {
    u32 words[5];
    ~LuaValue() { call(calls::kEndLua, this); }
};
class SavedTable {
public:
    SavedTable(Entity* entity, const char* key) {
        LuaValue saved;                                                   // Lua values know each other by address: never copy one
        call(calls::kSavedData, entity, {&saved});
        reader_[0] = calls::kReaderTable;
        call(calls::kAppendLua, &reader_[1], {&saved});
        call(calls::kEnterKey, reader_, {0, key});
    }
    ~SavedTable() { call(calls::kLeaveKey, reader_); call(calls::kEndReader, reader_); }
    SavedTable(const SavedTable&) = delete;
    void read(const char* key, s32& value) { field(key, 1, &value); }
    void read(const char* key, float& value) { field(key, 2, &value); }
    void read(const char* key, u8& value) { field(key, 3, &value); }
    void readAngle(const char* key, float& value) { field(key, 10, &value); }                                                          // ? another kind of number
private:
    void field(const char* key, u32 type, void* value) { call(calls::kReadField, reader_, {0, key, type, value}); }
    u32 reader_[5] = {};                                                  // table of functions, the keys it has entered
};
inline bool isFromSavedGame(const Entity* e) {
    constexpr s32 kSavedGame = 3;
    const auto* origin = global<Ref<SavedState>>(addressOf(e) + 0xC0).get();
    return origin && origin->kind == kSavedGame;
}
}  // namespace weapons::racks
