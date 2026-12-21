// lua_handles_twin.cpp - the twin rows of the Lua heap (native64/marshal.h): heap_exchange.h around each row that reads or writes a light userdata. The game never runs this.
// No case is left out: a start state without a whole Lua state has nothing to exchange, and the row runs on it as it is.
// A call by address runs the exe's own text in the judge (in the game: our row). The exe's text of the four functions takes a handle for an address, so for the time of our run
// the four addresses answer with our rows. A crash at a small address (a handle, or a handle + an offset) is then a reader that goes past the table: a fault of the game, too.
#undef BSP_X86                                                               // the sources of lua_cpp have their own x64 branch
#include "lua_types.h"
#include "heap_exchange.h"
#include "lua_handles.h"
#include "own/native64/marshal.h"
#include "own/shared/k3_direct.h"
#include "own/shared/game.h"
#include "own/shared/owners.h"
#include <optional>
#include <utility>

namespace x32 { bool set_fn(u32 va, Fn f, const char* who); Fn core_fn(u32 va); }

namespace script {
namespace {
namespace native64 = ::game::native64;
using lua_heap::Address;
using lua_heap::Exchange;
constexpr char kNotes[] = "light userdata of the Lua heap: the exe has addresses, we have handles; compared as objects";
std::optional<Exchange> exchange;
Address state;                                                               // the one of this run, 0 = none

// The state is an argument or hangs at one: a lua_State, an object with the state at +4 (LuaStateOwner, LuaStack) or with such an object there (MissionLua), a LuaObject (its owner comes first; also by value),
// or the one of the mission's scripts.
Address findState(const Exchange& heap, std::uint32_t self, lua_heap::Known known) {
    const auto word = [known](Address at) { return at && !(at & 3) && (!known || known(at, 4)) ? *lua_heap::view<Address>(at) : 0; };
    Address given[10] = {self};
    if (const x32::Cpu* const cpu = x32::cur()) {
        given[1] = cpu->edx;
        for (int i = 0; i < 8; ++i) given[2 + i] = word(cpu->esp + 4 + 4 * i);
    }
    for (const Address at : given)
        for (const Address one : {at, word(at + 4), word(word(at) + 4), word(word(at + 4) + 4)})
            if (heap.isState(one)) return one;
    const Address game = word(::owners::gamePlace());
    for (const Address one : {word(game + offsetof(lua_cpp::Game, missionLua) + offsetof(lua_cpp::LuaStateOwner, state)), word(word(game + offsetof(lua_cpp::Game, scriptHost)) + 4)})
        if (heap.isState(one)) return one;
    return 0;
}
void answerTheFour(bool withOurs) {
    namespace fn = ::game::exe::fn;
    for (const auto& [address, ours] : {std::pair{fn::script::BSP_LuaStack_ToUserdata, &::k3a_006B80A0}, {fn::mission::asUserdata, &::k3a_00B662D0},
                                        {fn::mission::setUserdataAtIndex, &::k3a_00B66620}, {fn::mission::setUserdataAtName, &::k3a_00B67530}})
        x32::set_fn(address, withOurs ? *ours : x32::core_fn(address), "lua_handles_twin");
}
int importHeap(std::uint32_t self, lua_heap::Known known, char*, std::uint32_t) {
    Handles::forget();
    exchange.emplace(Handles::get(), known);
    state = findState(*exchange, self, known);
    if (state) exchange->take(state);
    answerTheFour(state != 0);
    return 1;
}
void exportHeap(std::uint32_t) {                                             // also after a run that was ended in the middle
    answerTheFour(false);
    if (exchange && state) exchange->give(state);
    exchange.reset();
    state = 0;
}
int checkHeap(std::uint32_t self, lua_heap::Known known, char* why, std::uint32_t whyBytes) {
    HandleTable table;
    Exchange heap(table, known);
    const Address one = findState(heap, self, known);
    if (!one || heap.roundTrip(one)) return 1;
    if (why && whyBytes) std::snprintf(why, whyBytes, "the Lua heap: give(take(heap)) differs");
    return -1;
}

constexpr struct { std::uint32_t va; const char* name; } kRows[] = {
#include "lua_handles_twin_rows.inc"
};
FsTwinRow rows[std::size(kRows)];
const bool registered = [] {
    for (std::size_t i = 0; i < std::size(kRows); ++i) {
        rows[i] = FsTwinRow{kRows[i].va, native64::kTwinImport | native64::kTwinExport | native64::kTwinShared | native64::kTwinStopped, 0, 0, 0, "LuaHeap", kRows[i].name, kNotes, nullptr, &importHeap, &exportHeap, &checkHeap, nullptr};
        native64::addTwinRow(&rows[i]);
    }
    return true;
}();
}  // namespace
}  // namespace script
