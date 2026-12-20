// load_resolve_table_ref_by_string_key.cpp - a saved mission field that refers to a Lua table is turned back into the table.
// The field holds "T:" and the path of the table from the globals, its parts split by "|": "|name" is a field of the table by name,
// "|#3" a field by number. The field is found by a string key (the number-key twin is 6AE400); the table found replaces the text.
#include "../shared/owners.h"
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/exe_frame.h"

namespace game::mission_load_resolve_table_ref_by_string_key {
namespace {
namespace exe = ::game::exe;

// ---- the frame of the exe, by place from the return address. Arguments: the owner (a Lua object of five words) and the key (a
// String), both by value. Locals: exception record 12 bytes and 120 bytes of objects; the loop keeps three registers more.
constexpr u32 kFrameBytes = 132, kLoopRegisterBytes = 12;
constexpr s32 kOwner = 4, kName = 24;                                     // arguments
constexpr s32 kSaved = -72, kTable = -92;                                 // Lua objects: the saved value, the table walked to
constexpr s32 kFieldByNumber = -52, kFieldByName = -32;                   // Lua objects: the field found on one step
constexpr s32 kPath = -132, kKey = -124, kText = -116, kMark = -108, kRest = -100;   // Strings
constexpr s32 kPathStart = 3;                                             // the path is the saved text after its first three letters
constexpr s32 kToTheEnd = 2147483647;
constexpr u32 kGlobalsOwner = 6668;                                       // the Lua state owner in the game object


u32 at(u32 entry, s32 slot) { return entry + static_cast<u32>(slot); }

// a block of a String goes back to the pool as the game does it: the pool, then the block with its size and 1
u32 giveBack(u32 block, u32 bytes) {
    const u32 pool = call(exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {block, bytes, 1});
    return call(exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {block, bytes, 1});
}
void release(const String& text) {
    if (text.characters) giveBack(text.characters.address, static_cast<u32>(text.length) + 1);
}

u32 substring(u32 text, u32 result, s32 first, s32 count) {
    return call(exe::fn::other::BSP_NativeString_Substring, text, {result, first, count});
}

// Lua objects of the game
u32 fieldByName(u32 table, u32 result, u32 key) {
    return call(exe::fn::units::valueAtString, table, {result, key});
}
u32 fieldByNumber(u32 table, u32 result, s32 index) {
    return call(exe::fn::lua::byIndex, table, {result, index});
}
void assignObject(u32 to, u32 from) { call(exe::fn::mission::valueAssign, to, {from}); }
u32 destroyObject(u32 object) { return call(exe::fn::lua::end, object); }

// the number a text starts with, as the C library reads it (the whole double the exe keeps on the FPU)
double numberOf(u32 letters) {
    Cpu& c = cpu();
    call(exe::fn::other::fn_BFA66C, 0, {letters});
    const double result = c.st[c.top & 7];
    c.top = (c.top + 1) & 7;
    return result;
}

// the path loses its first part ("|name" or "|#number"); the table is replaced by that field of it
void enterNextField(u32 entry) {
    String& path = frameWord<String>(entry, kPath);
    String& key = frameWord<String>(entry, kKey);
    const u32 table = at(entry, kTable);

    bool byNumber = false;                                                // the part starts with "|#"; the game's texts "#" and "|"
    const u32 mark = substring(at(entry, kPath), at(entry, kMark), 1, 1);
    const u32 markLetters = x32::m32(mark + offsetof(String, characters));
    if (markLetters != 0) byNumber = call<s32>(exe::fn::other::stricmp, 0, {markLetters, exe::var::rdata::rdata_CF828C}) == 0;
    release(frameWord<String>(entry, kMark));

    const s32 start = byNumber ? 2 : 1;
    s32 end = path.length;                                                // the part ends at the next "|" or at the end
    if (path.characters && path.length != 0) {
        const s32 found = call<s32>(exe::fn::other::strcspn, 0, {path.characters.address + 1, exe::var::rdata::rdata_CF100C}) + 1;
        if (found != path.length && found != -1) end = found;
    }
    substring(at(entry, kPath), at(entry, kKey), start, end - start);

    // the path becomes the rest after the part, copied as the game assigns a String: new length (text kept), then the letters
    const u32 rest = substring(at(entry, kPath), at(entry, kRest), end, kToTheEnd);
    if (rest != at(entry, kPath)) {
        const String& from = *x32::gp<String>(rest);
        call(exe::fn::other::BSP_NativeString_Resize, at(entry, kPath), {from.length, 1});
        if (from.length != 0) call(exe::fn::other::memcpy, 0, {path.characters.address, from.characters.address, path.length});
    }
    release(frameWord<String>(entry, kRest));

    if (byNumber) {
        const u32 letters = key.characters ? key.characters.address : exe::var::data::data_E198FC;   // ""
        const s32 index = static_cast<s32>(x32::cvtt(numberOf(letters)));
        assignObject(table, fieldByNumber(table, at(entry, kFieldByNumber), index));
        destroyObject(at(entry, kFieldByNumber));
    }
    else {
        assignObject(table, fieldByName(table, at(entry, kFieldByName), at(entry, kKey)));
        destroyObject(at(entry, kFieldByName));
    }
    release(key);
}

// 6ADDC0
// the owner's field named by the key holds the path of a table; the field is set to the table itself. Owner and key were passed by
// value: both are destroyed at the end. The answer is the eax the exe has at its end.
u32 resolveTableRefByStringKey(s32, s32, s32, s32, s32, s32 nameLength, u32 nameLetters) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    const u32 owner = at(entry, kOwner), name = at(entry, kName), table = at(entry, kTable);

    fieldByName(owner, at(entry, kSaved), name);
    const u32 saved = call(exe::fn::lua::text, at(entry, kSaved));
    const u32 text = call(exe::fn::other::BSP_NativeString_Assign, at(entry, kText), {saved});
    substring(text, at(entry, kPath), kPathStart, kToTheEnd);
    release(frameWord<String>(entry, kText));

    call(exe::fn::lua::globals, owners::game<u32>() + kGlobalsOwner, {table});
    if (frameWord<String>(entry, kPath).length != 0) {
        ExeFrame loopRegisters(kLoopRegisterBytes);
        do enterNextField(entry);
        while (frameWord<String>(entry, kPath).length != 0);
    }

    call(exe::fn::mission::setValueAtName, owner, {name, table});
    destroyObject(table);
    release(frameWord<String>(entry, kPath));
    destroyObject(at(entry, kSaved));
    u32 answer = destroyObject(owner);
    if (nameLetters != 0) answer = giveBack(nameLetters, static_cast<u32>(nameLength) + 1);
    return answer;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionLoad_ResolveTableRefByStringKey), "mission_load_resolve_table_ref_by_string_key", "MissionLoad_ResolveTableRefByStringKey", GAME_STDCALL(resolveTableRefByStringKey)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::mission_load_resolve_table_ref_by_string_key
