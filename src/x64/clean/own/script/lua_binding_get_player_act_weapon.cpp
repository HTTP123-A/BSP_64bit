// lua_binding_get_player_act_weapon.cpp - the Lua function that answers the name of the weapon the player has selected.
#include "../shared/owners.h"
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace script_lua_binding_get_player_act_weapon {
namespace {
using namespace ::game;

namespace exe = ::game::exe;
struct Selection { u8 unknown00[0x44]; u32 weaponKind; };
struct SwitchBox { u8 unknown000[0x900]; u32 mode; };
static_assert(offsetof(SwitchBox, mode) == 0x900);
struct View { u8 unknown00[0x50]; Ref<Selection> selection; };
static_assert(offsetof(View, selection) == 0x50 && offsetof(Selection, weaponKind) == 0x44);

constexpr u32 kFrameBytes = 1284;                        // the exe's 3 EH words, 0x4E8 of locals and the four saved registers
constexpr s32 kMessage = -1268;                          // String: the message text built (and given back) on the way
constexpr s32 kCallFrame = -1256;                        // the Lua object that is the call frame
constexpr s32 kStateOwner = -1236;                       // the borrowed Lua state
constexpr u32 kMessageLength = 32;
constexpr u32 kMaxRepeats = 16;
constexpr u8 kNameBuilt = 1;                              // bit 0 of the guard of the function's own static name

// a block of a String is given back to the pool as the game does it: the pool, then the block with its size and 1
void giveBack(u32 block, u32 bytes) {
    const u32 pool = call(exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {block, bytes, 1});
    call(exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {block, bytes, 1});
}

// the name the patched exe asks for: the table of weapon names by kind (the patch at 1251800 may put its own name in)
u32 weaponNameOf(u32 kind) {
    u32 name = x32::m32(exe::var::data::data_E0CFC4 + kind * 4);
    u32& lastKind = global<u32>(exe::var::ultra::ultra_1255200);
    u32& repeats = global<u32>(exe::var::ultra::ultra_1255204);
    const u32 current = global<u32>(exe::var::ultra::ultra_125501C);
    if (current != lastKind) {
        lastKind = current;
        repeats = 0;
    } else if (repeats < kMaxRepeats) {
        ++repeats;
    } else {
        return name;
    }
    if (const SwitchBox* box = x32::gp<SwitchBox>(global<u32>(exe::var::ultra::ultra_1255000))) {
        if (box->mode - 4 <= 3u) name = exe::var::ultra::ultra_1251854;
    }
    return name;
}

// 8BE2F0
// a Lua call answering the selected weapon's name; first a failure message is built and given back, and the function's
// static name is set up once. The answer is the number of results the call frame holds
u32 getPlayerActWeapon(u32 luaState) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    const u32 message = entry + kMessage, callFrame = entry + kCallFrame, stateOwner = entry + kStateOwner;
    String& text = frameWord<String>(entry, kMessage);
    text.length = 0;
    text.characters.address = 0;
    call(exe::fn::other::BSP_NativeString_Resize, message, {kMessageLength, 1});
    if (text.characters) {
        const u32 bytes = static_cast<u32>(text.length) + 1;
        call(exe::fn::other::memcpy, 0, {text.characters.address, exe::var::text::luaMW_GetPlayerActWeapon_failed, bytes});
        giveBack(text.characters.address, bytes);
    }
    u8& guard = global<u8>(exe::var::data::data_F8858C);
    if (!(guard & kNameBuilt)) {
        global<u32>(exe::var::data::data_F8858C) |= kNameBuilt;
        call(exe::fn::other::BSP_NativeString_Assign, message, {exe::var::text::luakod});
        const u32 block = text.characters.address;
        global<u32>(exe::var::data::data_F88588) = 0;
        if (block) giveBack(block, static_cast<u32>(text.length) + 1);
    }
    call(exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, stateOwner, {luaState});
    call(exe::fn::script::BSP_LuaObject_OpenCallFrame, stateOwner, {callFrame});
    const View* view = x32::gp<View>(owners::view<u32>());
    // until a unit is bound to the weapon screen of the HUD there may be no group yet (global/smartweapons.lua asks in every tick): the name of kind 0
    constexpr u32 kKinds = 7;
    const auto* const selection = view ? view->selection.get() : nullptr;
    const u32 kind = selection ? static_cast<u32>(selection->weaponKind) : 0;
    const u32 name = weaponNameOf(kind < kKinds ? kind : 0);
    call(exe::fn::script::BSP_LuaObject_PushCString, callFrame, {name});
    const u32 results = call(exe::fn::script::BSP_LuaObject_ResultCount, callFrame);
    call(exe::fn::lua::end, callFrame);
    call(exe::fn::mission::endScripts, stateOwner);
    return results;
}

x32::Rep rows[] = {
    {0x8BE2F0, "script_lua_binding_get_player_act_weapon", "getPlayerActWeapon", GAME_MEMBER(getPlayerActWeapon)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_008BE2F0 = GAME_MEMBER(getPlayerActWeapon); extern "C" void k3_008BE2F0(x32::Cpu& c) { k3a_008BE2F0(c); }   // K3 direct target
}  // namespace
}  // namespace script_lua_binding_get_player_act_weapon
