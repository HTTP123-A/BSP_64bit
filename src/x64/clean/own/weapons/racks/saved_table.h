// saved_table.h - what a saved game says about one thing: a Lua table with a key for each kind of thing it is.
#pragma once
#include "racks_types.h"

namespace weapons::racks {
namespace calls {
}
struct LuaValue {                                                         // empty (kind 0) until a call of the game fills it: the end of an unfilled one does nothing
    u32 words[5] = {};                                                    // (B20.5: readTorpedoSetting left two unfilled when TorpedoSettings was missing; their end freed garbage)
    ~LuaValue() { call(exe::fn::lua::end, this); }
};
class SavedTable {
public:
    SavedTable(Entity* entity, const char* key) {
        LuaValue saved;                                                   // Lua values know each other by address: never copy one
        call(exe::fn::saved::data, entity, {&saved});
        reader_[0] = exe::vtable::LuaReader;
        call(exe::fn::saved::appendLua, &reader_[1], {&saved});
        call(exe::fn::saved::enterKey, reader_, {0, key});
    }
    ~SavedTable() { call(exe::fn::saved::leaveKey, reader_); call(exe::fn::saved::endReader, reader_); }
    SavedTable(const SavedTable&) = delete;
    void read(const char* key, s32& value) { field(key, 1, &value); }
    void read(const char* key, float& value) { field(key, 2, &value); }
    void read(const char* key, u8& value) { field(key, 3, &value); }
    void readAngle(const char* key, float& value) { field(key, 10, &value); }                                                          // ? another kind of number
private:
    void field(const char* key, u32 type, void* value) { call(exe::fn::saved::readField, reader_, {0, key, type, value}); }
    u32 reader_[5] = {};                                                  // table of functions, the keys it has entered
};
inline bool isFromSavedGame(const Entity* e) {
    constexpr s32 kSavedGame = 3;
    const auto* origin = global<Ref<SavedState>>(addressOf(e) + 0xC0).get();
    return origin && origin->kind == kSavedGame;
}
}  // namespace weapons::racks
