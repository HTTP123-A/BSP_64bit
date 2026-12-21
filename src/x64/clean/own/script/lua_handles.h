// lua_handles.h - the game's one table of script handles. Scripts hold a unit or an effect as a handle (handle_table.h), never as an address.
// Writes: lua_values.cpp pushValue(void*) = LuaObject_SetLightUserdata and .._AtIndex. Reads: objectAt = LuaObject_ToUserdata and LuaStack_ToUserdata. An object ends in the base
// destructor of all units (Entity_DestructBase) and in that of the effects (PointEffectInstance_Destroy); both call x64_script_object_ended.
// In the judge (tools/faultsim) lua_handles_twin.cpp puts handles into the Lua heap before our run and addresses back behind it.
#pragma once
#include "handle_table.h"
#include "own/shared/place_pool.h"

namespace lua_cpp { struct LuaState; }

namespace script {
using Handles = game::PoolOwner<HandleTable>;
inline std::uint32_t handleOf(const void* object) { return object ? Handles::get().handleOf(object) : 0; }
inline void* objectOf(std::uint32_t handle) { return handle ? Handles::get().find(handle) : nullptr; }       // null: none, or it has ended
// the object of a light userdata on the Lua stack; the data of a full userdata has an address of its own. lua_values.cpp
void* objectAt(lua_cpp::LuaState* L, std::int32_t index);
// for a save: null for an effect
template <class T> T* unitOnly(T* object) { return object && Handles::get().isEffect(object) ? nullptr : object; }
inline void endObject(const void* object) { if (Handles::made()) Handles::get().retire(object); }
}  // namespace script
