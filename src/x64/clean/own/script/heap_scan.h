// heap_scan.h - looks through every value of a Lua state for the address of a game object (step 2b, Lua handles).
// Scripts may hold handles of the HandleTable only. Two faults: RAW = a word is the address of a live object; UNKNOWN = a light userdata that no table gave out.
// All collectable objects of Lua hang in one list (global state, rootgc): tables, functions, threads, up-values and full userdata are all seen, reachable or not.
// Call it on the thread that runs the scripts, between two steps. The views below are the exe's layout; the test compares them with own/lua64.
#pragma once
#include "handle_table.h"
#include "own/exe/addresses.h"
#include <functional>
#include <string>
#include <vector>

namespace script::lua_heap {
using Address = std::uint32_t;
template <class T> const T* view(Address address) { return reinterpret_cast<const T*>(static_cast<std::uintptr_t>(address)); }

enum Type : std::int32_t { kNil = 0, kLightUserdata = 2, kNumber = 3, kString = 4, kTable = 5, kFunction = 6, kUserdata = 7, kThread = 8, kProto = 9, kUpValue = 10 };
struct Legacy32_Value {
    union { Address word; double number; };
    std::int32_t type, unused;
};
struct Legacy32_Node { Legacy32_Value value, key; };
struct Legacy32_Object { Address next; std::uint8_t type, marked, flags, sizePower; };           // flags, sizePower: of a table; isC, count of a function
struct Legacy32_Table : Legacy32_Object { Address metatable, array, node, lastFree, grayList; std::int32_t arraySize; };
struct Legacy32_Function : Legacy32_Object { Address grayList, environment, code; };              // the up-values of a C function follow at +18h
struct Legacy32_UpValue : Legacy32_Object { Address place; std::int32_t unused; Legacy32_Value own; };
struct Legacy32_Userdata : Legacy32_Object { Address metatable, environment; std::uint32_t bytes; std::uint32_t unused; };
struct Legacy32_Proto : Legacy32_Object { Address constants; Address more[6]; std::int32_t moreSize, constantCount; };
struct Legacy32_State : Legacy32_Object { Address top, base, global, call, savedCode, stackLast, stack; std::uint8_t between[0x58 - 0x24]; Legacy32_Value environment; };
struct Legacy32_Global { Address strings; std::uint32_t stringCount; std::int32_t stringSize; Address allocate, allocateData; std::uint8_t white, phase; std::int32_t sweepString; Address objects; };

// A mark that Lua itself pushes, not an object: package.require's "being loaded" in package.loaded.
inline bool isRequireMark(Address word) { return word == ::game::exe::var::rdata::rdata_D7983C; }

struct Find {
    enum Kind { kRaw, kUnknown } kind;
    Address word;
    std::string place;                                                        // "table <address> (<its name in another table>)[<key>]", "stack 12", ...
};
struct Report {
    std::vector<Find> faults;
    std::size_t objects = 0, values = 0;                                      // what was looked at: 0 proves nothing
    std::size_t handles = 0, stale = 0, zero = 0, fixed = 0;                  // light userdata that are right: of a live object, of one that ended, none, a fixed mark of the exe
};
using IsObject = std::function<bool(const void*)>;                             // a live object of the game at this address

class Scan {
public:
    Scan(const HandleTable& handles, IsObject isObject) : handles_(handles), isObject_(std::move(isObject)) {}

    Report run(Address state) {
        const Address first = view<Legacy32_Global>(view<Legacy32_State>(state)->global)->objects;
        for (Address at = first; at; at = view<Legacy32_Object>(at)->next) {
            ++report_.objects;
            look(at);
        }
        for (Find& fault : report_.faults)
            if (const Address table = tableOf(fault)) fault.place += holderOf(first, table);
        return std::move(report_);
    }

private:

    void look(Address at) {
        switch (view<Legacy32_Object>(at)->type) {
        case kTable: lookTable(at); break;
        case kFunction: {
            const auto* const function = view<Legacy32_Function>(at);
            if (function->flags)                                              // a C function: sizePower = count of its up-values
                for (std::uint32_t i = 0; i < function->sizePower; ++i)
                    value(at + 0x18 + i * sizeof(Legacy32_Value), [&] { return "C function " + hex(at) + " up-value " + std::to_string(i + 1); });
            break;
        }
        case kUserdata: {
            const auto* const block = view<Legacy32_Userdata>(at);
            for (std::uint32_t i = 0; i + 4 <= block->bytes; i += 4) {
                const Address word = *view<Address>(at + sizeof(Legacy32_Userdata) + i);
                if (word && isObject(word)) fault(Find::kRaw, word, "userdata " + hex(at) + " byte " + std::to_string(i));
            }
            break;
        }
        case kThread: {
            const auto* const thread = view<Legacy32_State>(at);
            std::uint32_t i = 0;
            for (Address place = thread->stack; place < thread->top; place += sizeof(Legacy32_Value), ++i)
                value(place, [&] { return "stack " + hex(at) + " place " + std::to_string(i); });
            break;
        }
        case kUpValue: {
            const auto* const upValue = view<Legacy32_UpValue>(at);
            value(upValue->place, [&] { return "up-value " + hex(at); });
            break;
        }
        case kProto: {
            const auto* const proto = view<Legacy32_Proto>(at);
            for (std::int32_t i = 0; i < proto->constantCount; ++i)
                value(proto->constants + i * sizeof(Legacy32_Value), [&] { return "constant of " + hex(at); });
            break;
        }
        }
    }
    void lookTable(Address at) {
        const auto* const table = view<Legacy32_Table>(at);
        for (std::int32_t i = 0; i < table->arraySize; ++i)
            value(table->array + i * sizeof(Legacy32_Value), [&] { return "table " + hex(at) + "[" + std::to_string(i + 1) + "]"; });
        for (std::uint32_t i = 0; i < 1u << table->sizePower; ++i) {
            const Address node = table->node + i * sizeof(Legacy32_Node);
            if (view<Legacy32_Node>(node)->value.type == kNil) continue;         // free: its key may be dead
            value(node + offsetof(Legacy32_Node, value), [&] { return "table " + hex(at) + "[" + text(view<Legacy32_Node>(node)->key) + "]"; });
            value(node + offsetof(Legacy32_Node, key), [&] { return "table " + hex(at) + " key " + text(view<Legacy32_Node>(node)->key); });
        }
    }
    template <class Place> void value(Address at, Place place) {
        const auto* const value = view<Legacy32_Value>(at);
        ++report_.values;
        if (value->type == kNumber) {                                        // an address that went through a number
            const double number = value->number;
            if (number >= 1 && number <= 4294967295.0 && number == static_cast<Address>(number) && isObject(static_cast<Address>(number)))
                fault(Find::kRaw, static_cast<Address>(number), place() + " as a number");
            return;
        }
        if (value->type != kLightUserdata) return;
        const Address word = value->word;
        if (word == 0) ++report_.zero;
        else if (handles_.find(word)) ++report_.handles;
        else if (handles_.wasGiven(word)) ++report_.stale;
        else if (isObject(word)) fault(Find::kRaw, word, place());
        else if (isRequireMark(word)) ++report_.fixed;
        else fault(Find::kUnknown, word, place());
    }
    bool isObject(Address word) const { return isObject_(view<void>(word)); }
    void fault(Find::Kind kind, Address word, std::string place) { report_.faults.push_back({kind, word, std::move(place)}); }

    static std::string hex(Address word) {
        char out[12];
        std::snprintf(out, sizeof out, "%08X", word);
        return out;
    }
    static std::string text(const Legacy32_Value& value) {
        if (value.type == kString) return view<char>(value.word + 16);        // the letters follow the header of 16 bytes
        if (value.type == kNumber) return std::to_string(value.number);
        return "type " + std::to_string(value.type) + " " + hex(value.word);
    }
    static Address tableOf(const Find& fault) {
        return fault.place.rfind("table ", 0) == 0 ? static_cast<Address>(std::strtoul(fault.place.c_str() + 6, nullptr, 16)) : 0;
    }
    // " in <key>": the first entry of another table that holds this one; thisTable["17"] gives the number of the unit
    static std::string holderOf(Address first, Address wanted) {
        for (Address at = first; at; at = view<Legacy32_Object>(at)->next) {
            if (at == wanted || view<Legacy32_Object>(at)->type != kTable) continue;
            const auto* const table = view<Legacy32_Table>(at);
            for (std::uint32_t i = 0; i < 1u << table->sizePower; ++i) {
                const auto* const node = view<Legacy32_Node>(table->node + i * sizeof(Legacy32_Node));
                if (node->value.type == kTable && node->value.word == wanted) return " in " + text(node->key);
            }
        }
        return "";
    }
    const HandleTable& handles_;
    IsObject isObject_;
    Report report_;
};

inline Report scan(Address state, const HandleTable& handles, IsObject isObject) { return Scan(handles, std::move(isObject)).run(state); }
}  // namespace script::lua_heap
