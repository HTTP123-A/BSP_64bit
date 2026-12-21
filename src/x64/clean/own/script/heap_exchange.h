// heap_exchange.h - the judge's rule for the two representations of an object in the Lua heap (step 2b, Lua handles).
// The exe keeps addresses in light userdata, our rows keep handles. Around our run the judge calls take() (each address becomes the handle of that object) and give()
// (each handle becomes the address of its object again), then compares all bytes with the exe's run. So every word is compared as "which object":
//   - another object, or none, gives another address: a difference;
//   - a word that our run wrote without the table (a bare address) comes back with all bits turned over: a difference, although the address itself would be right.
// The start states of the judge are partly made up: only blocks that `known` confirms are read, and the rest of the heap stays as it is.
#pragma once
#include "heap_scan.h"
#include <algorithm>
#include <unordered_set>

namespace script::lua_heap {
using Known = int (*)(Address address, std::uint32_t bytes);

class Exchange {
public:
    // Handle 1 goes to no object: a place that held `true` and became nil still holds the word 1.
    Exchange(HandleTable& handles, Known known) : handles_(handles), known_(known) {}

    // a lua_State whose parts all lie in known blocks
    bool isState(Address at) const {
        if (!isPlace(at, sizeof(Legacy32_State)) || view<Legacy32_State>(at)->type != kThread) return false;
        const auto* const state = view<Legacy32_State>(at);
        return isPlace(state->global, sizeof(Legacy32_Global)) && state->stack <= state->stackLast && isPlace(state->stack, state->stackLast - state->stack + 1) && isPlace(view<Legacy32_Global>(state->global)->objects, sizeof(Legacy32_Object));
    }
    void take(Address state) {
        taken_.clear();
        visit(state, [this](Address place, Address& word, bool isNil) {
            if (isNil) return;
            const std::uint32_t handle = handles_.handleOf(view<void>(word));
            taken_.push_back({place, word, handle});
            word = handle;
        });
    }
    void give(Address state) const {
        std::unordered_set<Address> done;
        visit(state, [this, &done](Address place, Address& word, bool isNil) {
            done.insert(place);
            if (!isNil || isHandle(word)) word = wordOfExe(word);             // Lua makes a place nil by its type alone: the old word stays in it
        });
        for (const Taken& one : taken_) {                                     // and where no table reaches any more: a block that our run gave back
            if (done.contains(one.place) || !isPlace(one.place, sizeof(Legacy32_Value))) continue;
            auto* const value = reinterpret_cast<Legacy32_Value*>(static_cast<std::uintptr_t>(one.place));
            if ((value->type == kLightUserdata || value->type == kNil) && value->word == one.handle) value->word = one.word;
        }
    }
    // give(take(heap)) == heap, shown on this heap: the judge asks before it runs
    bool roundTrip(Address state) {
        take(state);
        give(state);
        for (const Taken& one : taken_)
            if (*view<Address>(one.place) != one.word) return false;
        return true;
    }
    struct Taken { Address place, word, handle; };
    const std::vector<Taken>& taken() const { return taken_; }

private:
    static constexpr std::uint32_t kBehindLast = 6;                          // places of a stack from stackLast on: Lua keeps five spare ones
    static constexpr std::size_t kMostObjects = 1u << 20;                    // a made-up list may be a ring

    bool isPlace(Address at, std::uint32_t bytes) const { return at && !(at & 3) && (!known_ || known_(at, bytes)); }
    Address wordOfExe(Address word) const {
        if (const void* const object = handles_.find(word)) return static_cast<Address>(reinterpret_cast<std::uintptr_t>(object));
        for (const Taken& one : taken_)                                       // our run ended the object; the exe leaves its address where it is
            if (one.handle == word) return one.word;
        return ~word;
    }
    bool isHandle(Address word) const {
        return (handles_.find(word) || std::any_of(taken_.begin(), taken_.end(), [word](const Taken& one) { return one.handle == word; }));
    }
    template <class Use> void visit(Address state, Use use) const {
        std::size_t count = 0;
        for (Address at = view<Legacy32_Global>(view<Legacy32_State>(state)->global)->objects; at && count < kMostObjects; at = view<Legacy32_Object>(at)->next, ++count) {
            if (!isPlace(at, sizeof(Legacy32_Object))) return;
            switch (view<Legacy32_Object>(at)->type) {
            case kTable: {
                if (!isPlace(at, sizeof(Legacy32_Table))) break;
                const auto* const table = view<Legacy32_Table>(at);
                values(table->array, table->arraySize > 0 ? table->arraySize : 0, sizeof(Legacy32_Value), use);
                if (table->sizePower < 24) values(table->node, 1u << table->sizePower, sizeof(Legacy32_Node), use);      // the values; no table is keyed by an object
                break;
            }
            case kFunction:
                if (isPlace(at, sizeof(Legacy32_Function)) && view<Legacy32_Function>(at)->flags) values(at + 0x18, view<Legacy32_Function>(at)->sizePower, sizeof(Legacy32_Value), use);
                break;
            case kThread:                                                     // the whole stack: what lies above the top is moved there and back as well
                if (isPlace(at, sizeof(Legacy32_State)) && view<Legacy32_State>(at)->stack <= view<Legacy32_State>(at)->stackLast) {
                    const Address first = view<Legacy32_State>(at)->stack, last = view<Legacy32_State>(at)->stackLast;
                    values(first, (last - first) / sizeof(Legacy32_Value), sizeof(Legacy32_Value), use);
                    values(last, kBehindLast, sizeof(Legacy32_Value), use);
                }
                break;
            case kUpValue: {                                                  // an open one points into a stack, which is visited by itself
                const Address own = at + offsetof(Legacy32_UpValue, own);
                if (isPlace(at, sizeof(Legacy32_UpValue)) && view<Legacy32_UpValue>(at)->place == own) values(own, 1, sizeof(Legacy32_Value), use);
                break;
            }
            }
        }
    }
    template <class Use> void values(Address first, std::uint32_t count, std::uint32_t step, Use use) const {
        if (!count || count > 1u << 24 || !isPlace(first, count * step)) return;
        for (std::uint32_t i = 0; i < count; ++i) {
            auto* const value = reinterpret_cast<Legacy32_Value*>(static_cast<std::uintptr_t>(first + i * step));
            if ((value->type == kLightUserdata || value->type == kNil) && value->word && !isRequireMark(value->word)) use(first + i * step, value->word, value->type == kNil);
        }
    }
    HandleTable& handles_;
    const Known known_;
    std::vector<Taken> taken_;
};
}  // namespace script::lua_heap
