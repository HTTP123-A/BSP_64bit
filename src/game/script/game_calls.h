// game_calls.h - every function and variable of the game this module uses, by name. The only place with addresses (and the tables *.inc: what we replace).
// When one of them gets its own C++, its line here becomes a plain call and nothing else changes.
#pragma once
#include "game_types.h"

namespace lua_cpp {
// ---- Lua library (5.1; the lua_ functions of its manual)
inline uint32_t word(int32_t value) { return static_cast<uint32_t>(value); }
inline LuaState* luaNewState() { return cdecl_<LuaState*, int(::game::exe::fn::scene::function_A6A260)>(); }
inline void luaClose(LuaState* L) { thiscall<void, int(::game::exe::fn::other::lua_close)>(L); }
inline void luaAtPanic(LuaState* L, uint32_t handler) { fastcall<uint32_t, int(::game::exe::fn::other::fn_A67390)>(L, handler); }
inline void luaCheckStack(LuaState* L, int32_t places) { fastcall<int32_t, int(::game::exe::fn::other::lua_checkstack)>(L, word(places)); }
inline int32_t luaGetTop(LuaState* L) { return thiscall<int32_t, int(::game::exe::fn::other::fn_A673D0)>(L); }
inline void luaSetTop(LuaState* L, int32_t index) { fastcall<void, int(::game::exe::fn::other::fn_A673E0)>(L, word(index)); }
inline void luaPushValue(LuaState* L, int32_t index) { fastcall<void, int(::game::exe::fn::other::fn_A67570)>(L, word(index)); }
inline int32_t luaType(LuaState* L, int32_t index) { return fastcall<int32_t, int(::game::exe::fn::other::fn_A675A0)>(L, word(index)); }
inline double luaToNumber(LuaState* L, int32_t index) { return fastcall<double, int(::game::exe::fn::other::lua_tonumber)>(L, word(index)); }
inline bool luaToBoolean(LuaState* L, int32_t index) { return fastcall<int32_t, int(::game::exe::fn::other::fn_A677E0)>(L, word(index)) != 0; }
inline const char* luaToText(LuaState* L, int32_t index) { return fastcall<const char*, int(::game::exe::fn::other::fn_A67810)>(L, word(index), nullptr); }
inline void luaPushNil(LuaState* L) { thiscall<void, int(::game::exe::fn::other::fn_A679C0)>(L); }
inline void luaPushNumber(LuaState* L, double value) { thiscall<void, int(::game::exe::fn::other::fn_A679D0)>(L, value); }
inline void luaPushText(LuaState* L, const char* text, size_t length) { fastcall<void, int(::game::exe::fn::other::fn_A67A10)>(L, addressOf(text), static_cast<uint32_t>(length)); }
inline void luaPushText(LuaState* L, const char* text) { fastcall<void, int(::game::exe::fn::other::fn_A67A50)>(L, addressOf(text)); }
inline void luaPushFunction(LuaState* L, uint32_t function, int32_t upvalues = 0) { fastcall<void, int(::game::exe::fn::other::fn_A67B20)>(L, function, upvalues); }
inline void luaPushBoolean(LuaState* L, bool value) { fastcall<void, int(::game::exe::fn::other::fn_A67BC0)>(L, static_cast<uint32_t>(value)); }
inline void luaGetTable(LuaState* L, int32_t index) { fastcall<void, int(::game::exe::fn::other::fn_A67C20)>(L, word(index)); }
inline void luaRawGet(LuaState* L, int32_t index) { fastcall<void, 0xA67CA0>(L, word(index)); }
inline void luaCreateTable(LuaState* L, int32_t arraySize, int32_t hashSize) { fastcall<void, int(::game::exe::fn::other::fn_A67D10)>(L, word(arraySize), hashSize); }
inline bool luaGetMetatable(LuaState* L, int32_t index) { return fastcall<int32_t, int(::game::exe::fn::other::fn_A67D50)>(L, word(index)) != 0; }
inline void luaSetTable(LuaState* L, int32_t index) { fastcall<void, int(::game::exe::fn::other::fn_A67E10)>(L, word(index)); }
inline void luaSetField(LuaState* L, int32_t index, const char* name) { fastcall<void, int(::game::exe::fn::other::fn_A67E40)>(L, word(index), name); }
inline void luaRawSet(LuaState* L, int32_t index) { fastcall<void, int(::game::exe::fn::other::lua_rawset)>(L, word(index)); }
inline void luaSetMetatable(LuaState* L, int32_t index) { fastcall<int32_t, int(::game::exe::fn::other::fn_A67F70)>(L, word(index)); }
inline void luaCall(LuaState* L, int32_t arguments, int32_t results) { fastcall<void, int(::game::exe::fn::other::fn_A68090)>(L, word(arguments), results); }
inline void luaProtectedCall(LuaState* L, int32_t arguments, int32_t results) { fastcall<int32_t, int(::game::exe::fn::other::fn_A680E0)>(L, word(arguments), results, 0); }
inline void luaCollect(LuaState* L, int32_t what, int32_t value) { fastcall<int32_t, int(::game::exe::fn::other::lua_gc)>(L, word(what), value); }
inline bool luaNext(LuaState* L, int32_t index) { return fastcall<int32_t, int(::game::exe::fn::other::lua_next)>(L, word(index)) != 0; }
inline void luaNewUserData(LuaState* L, uint32_t size) { fastcall<uint32_t, int(::game::exe::fn::other::fn_A68480)>(L, size); }
inline void luaArgumentError(LuaState* L, int32_t argument, const char* text) { fastcall<int32_t, int(::game::exe::fn::other::fn_A6A290)>(L, word(argument), text); }
inline void luaCheckType(LuaState* L, int32_t argument, int32_t type) { fastcall<void, int(::game::exe::fn::other::fn_A6A450)>(L, word(argument), type); }
inline void luaLoadBuffer(LuaState* L, const void* buffer, uint32_t size, const char* name) { fastcall<int32_t, int(::game::exe::fn::other::fn_A6A160)>(L, addressOf(buffer), size, name); }
inline bool luaLoadText(LuaState* L, const char* text) { return fastcall<int32_t, int(::game::exe::fn::other::fn_A6A190)>(L, addressOf(text)) == 0; }

struct LuaFunctionRow { Ptr32<const char> name; uint32_t function; };         // luaL_Reg, ends with function 0
inline void luaRegister(LuaState* L, const char* library, const LuaFunctionRow* rows) { fastcall<void, int(::game::exe::fn::other::luaLRegister)>(L, addressOf(library), rows); }
inline const LuaFunctionRow* basicFunctions() { return ptr<const LuaFunctionRow>(int(::game::exe::var::rdata::rdata_D57C78)); }
inline const LuaFunctionRow* coroutineFunctions() { return ptr<const LuaFunctionRow>(int(::game::exe::var::rdata::rdata_D57D38)); }
inline const LuaFunctionRow* missionLibraries() { return ptr<const LuaFunctionRow>(int(::game::exe::var::rdata::rdata_D62BB8)); }     // the basic functions first
inline const LuaFunctionRow* menuLibraries() { return ptr<const LuaFunctionRow>(int(::game::exe::var::rdata::rdata_CF8350)); }
// functions of the game handed to Lua
constexpr uint32_t kDoFile = ::game::exe::fn::script::BSP_LuaStateOwner_DoFileCallback, kPairs = ::game::exe::fn::script::luaB_pairs, kPairsStep = ::game::exe::fn::other::fn_A666A0, kIpairs = ::game::exe::fn::script::luaB_ipairs, kIpairsStep = ::game::exe::fn::other::ipairsaux, kNewProxy = ::game::exe::fn::script::luaB_newproxy, kMissionPanic = ::game::exe::fn::render::LuaStateOwner_Panic, kMenuPanic = ::game::exe::fn::script::function_6B8720;

// ---- LuaObject, LuaStateOwner
inline void construct(LuaObject* object) { thiscall<void, int(::game::exe::fn::luaObject::construct)>(object); }
inline void destruct(LuaObject* object) { thiscall<void, int(::game::exe::fn::lua::end)>(object); }
inline LuaObject* copyConstruct(LuaObject* to, const LuaObject* from) { return thiscall<LuaObject*, int(::game::exe::fn::luaObject::copyConstruct)>(to, from); }
inline void assign(LuaObject* to, const LuaObject* from) { thiscall<void, int(::game::exe::fn::mission::valueAssign)>(to, from); }
inline bool isNil(const LuaObject* object) { return thiscall<bool, int(::game::exe::fn::planes::luaIsNil)>(object); }
inline bool isNumber(const LuaObject* object) { return thiscall<bool, int(::game::exe::fn::script::BSP_LuaObject_IsNumber)>(object); }
inline bool isString(const LuaObject* object) { return thiscall<bool, int(::game::exe::fn::script::BSP_LuaObject_IsString)>(object); }
inline bool isInteger(const LuaObject* object) { return thiscall<bool, int(::game::exe::fn::mission::isWhole)>(object); }
inline bool equalsText(const LuaObject* object, const char* text) { return thiscall<bool, int(::game::exe::fn::script::BSP_LuaObject_EqualsCString)>(object, text); }
inline bool toBoolean(const LuaObject* object) { return thiscall<bool, int(::game::exe::fn::mission::yesNo)>(object); }
inline float toFloat(const LuaObject* object) { return thiscall<float, int(::game::exe::fn::scriptArgs::toNumber)>(object); }
inline int32_t toInteger(const LuaObject* object) { return thiscall<int32_t, int(::game::exe::fn::scriptArgs::toInteger)>(object); }
inline const char* toText(const LuaObject* object) { return thiscall<const char*, int(::game::exe::fn::lua::text)>(object); }
inline void* toPointer(const LuaObject* object) { return thiscall<void*, int(::game::exe::fn::mission::asUserdata)>(object); }
inline bool isPointer(const LuaObject* object) { return thiscall<bool, int(::game::exe::fn::render::BSP_LuaObject_IsLightUserdata)>(object); }
inline bool isUnit(const LuaObject* object) { return thiscall<bool, int(::game::exe::fn::script::BSP_LuaValue_IsEntityHandle)>(object); }
inline Unit* toUnit(const LuaObject* object) { return thiscall<Unit*, int(::game::exe::fn::script::BSP_ObjectHandle_FromLuaTable)>(object); }          // nullptr when the unit is gone
inline void* toPointerField(const LuaObject* object) { return thiscall<void*, int(::game::exe::fn::script::BSP_LuaTable_GetPtrField)>(object); }  // field Ptr of a table: a torpedo, a gun
inline Vec3 toVector(const LuaObject* table) { Vec3 out; fastcall<const Vec3*, int(::game::exe::fn::script::BSP_LuaObject_ReadVector3)>(&out, addressOf(table)); return out; }           // {x, y, z}
inline void toDisplayString(const LuaObject* object, NativeString* out) { thiscall<void, int(::game::exe::fn::script::BSP_LuaObject_ToDisplayString_00b69130)>(object, out); }
inline void typeName(NativeString* out, int32_t type) { fastcall<void, int(::game::exe::fn::script::LuaType_ToName)>(out, word(type)); }

inline LuaObject* getByName(const LuaObject* table, LuaObject* out, const char* name) { return thiscall<LuaObject*, int(::game::exe::fn::lua::byName)>(table, out, name); }
inline LuaObject* getByName(const LuaObject* table, LuaObject* out, const NativeString* name) { return thiscall<LuaObject*, int(::game::exe::fn::units::valueAtString)>(table, out, name); }
inline LuaObject* getByIndex(const LuaObject* table, LuaObject* out, int32_t index) { return thiscall<LuaObject*, int(::game::exe::fn::lua::byIndex)>(table, out, index); }
inline void getByPath(const LuaObject* table, LuaObject* out, const char* path, bool* found) { thiscall<void*, int(::game::exe::fn::script::BSP_LuaObject_ResolveDotPath)>(table, out, path, found); }       // "a.b.c"
inline void setNumber(LuaObject* table, const NativeString* name, float value) { thiscall<void, int(::game::exe::fn::mission::setNumberAtName)>(table, name, value); }
inline void setInteger(LuaObject* table, const NativeString* name, int32_t value) { thiscall<void, int(::game::exe::fn::scriptArgs::setField)>(table, name, value); }
inline void setPointer(LuaObject* table, const NativeString* name, const void* value) { thiscall<void, int(::game::exe::fn::mission::setUserdataAtName)>(table, name, value); }
inline void setNewTable(LuaObject* table, const NativeString* name) { thiscall<void, int(::game::exe::fn::mission::setTableAtName)>(table, name); }
inline void setText(LuaObject* table, const char* name, const char* text) { thiscall<void, int(::game::exe::fn::mission::setTextAtName)>(table, name, text); }
inline void setObject(LuaObject* table, int32_t index, const LuaObject* value) { thiscall<void, int(::game::exe::fn::mission::setValueAtIndex)>(table, index, value); }
inline void setVector(LuaObject* table, const Vec3* value) { fastcall<void, int(::game::exe::fn::script::BSP_LuaObject_SetVector3Fields)>(table, addressOf(value)); }
inline void firstEntry(const LuaObject* table, LuaObject* key, LuaObject* value) { thiscall<void, int(::game::exe::fn::mission::firstPair)>(table, key, value); }
inline void nextEntry(const LuaObject* table, LuaObject* key, LuaObject* value) { thiscall<void, int(::game::exe::fn::mission::nextPair)>(table, key, value); }
inline bool isEnd(const LuaObject* table, const LuaObject* key) { return thiscall<bool, int(::game::exe::fn::mission::pairsOver)>(table, key); }

inline void addTracked(LuaStateOwner* owner, int32_t row, LuaObject* object) { stdcall_<void, 0x122F5E7>(owner, row, object); }                  // patch LUASLOT_C
inline void releaseBigList(LuaStateOwner* owner) { thiscall<void, 0x122F4BE>(owner); }                                                          // patch LUASLOT_C
inline void releaseTracked(LuaStateOwner* owner, LuaObject* object, int32_t index, bool pop) { thiscall<void, int(::game::exe::fn::script::BSP_LuaStateOwner_ReleaseTrackedObject)>(owner, object, index, static_cast<int32_t>(pop)); }
inline void borrowState(LuaStateOwner* owner, LuaState* L) { thiscall<void, int(::game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed)>(owner, L); }
inline void closeOwner(LuaStateOwner* owner) { thiscall<void, int(::game::exe::fn::mission::endScripts)>(owner); }
inline LuaObject* getGlobals(LuaStateOwner* owner, LuaObject* out) { return thiscall<LuaObject*, int(::game::exe::fn::lua::globals)>(owner, out); }
inline void runScript(LuaStateOwner* owner, const NativeString* file, uint32_t flags) { thiscall<void, int(::game::exe::fn::models::BSP_LuaStateOwner_LoadAndCallChunk)>(owner, file, flags); }
inline void runScriptAndOverrides(LuaStateOwner* owner, const NativeString* file, uint32_t flags) { thiscall<void, int(::game::exe::fn::mission::runFile)>(owner, file, flags); }
// the call frame: a LuaObject whose entries are the arguments of the function
inline void openCallFrame(LuaStateOwner* owner, LuaObject* frame) { thiscall<void, int(::game::exe::fn::script::BSP_LuaObject_OpenCallFrame)>(owner, frame); }
inline LuaObject* getArgument(const LuaObject* frame, LuaObject* out, int32_t index) { return thiscall<LuaObject*, int(::game::exe::fn::scriptArgs::argument)>(frame, out, index); }
inline int32_t argumentCount(const LuaObject* frame) { return thiscall<int32_t, int(::game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0)>(frame); }
inline int32_t resultCount(const LuaObject* frame) { return thiscall<int32_t, int(::game::exe::fn::script::BSP_LuaObject_ResultCount)>(frame); }
inline void pushResult(const LuaObject* frame, int32_t value) { thiscall<void, int(::game::exe::fn::planes::pushNumber)>(frame, value); }
inline void pushResult(const LuaObject* frame, float value) { thiscall<void, int(::game::exe::fn::script::BSP_LuaObject_PushFloat)>(frame, value); }
inline void pushResult(const LuaObject* frame, bool value) { thiscall<void, int(::game::exe::fn::planes::pushYesNo)>(frame, static_cast<int32_t>(value)); }
inline LuaObject* pushTable(const LuaObject* frame, LuaObject* out) { return thiscall<LuaObject*, int(::game::exe::fn::luaObject::newTable)>(frame, out); }

inline void destroyTables(Vector<LuaObject>* tables) { thiscall<void, int(::game::exe::fn::script::BSP_LuaObjectVector_Tidy)>(tables); }
struct VariablePlace { uint32_t kind, address; };                             // where a class wants a field: what kind of variable, and its address
inline void childByKey(LuaObject* out, const LuaObject* table, int32_t kind, uint32_t key) { fastcall<LuaObject*, int(::game::exe::fn::script::BSP_LuaReader_LookupChild)>(out, addressOf(table), kind, key); }
inline void storeValue(const LuaObject* value, const VariablePlace* to) { fastcall<void, int(::game::exe::fn::script::BSP_LuaReader_StoreValue)>(value, addressOf(to)); }
inline void storeDefault(const VariablePlace* to, const VariablePlace* preset) { thiscall<void, int(::game::exe::fn::script::BSP_LuaReader_StoreDefault)>(to, preset); }
inline void readVehicleClass(RunwayClass* self, const LuaObject* table) { thiscall<void, int(::game::exe::fn::script::BSP_VehicleClass_ReadLuaFields)>(self, table); }      // the base class of all vehicles
inline void* findWidget(const NativeString* path) { return thiscall<void*, int(::game::exe::fn::menu::GuiManager_FindWidgetByDottedPath)>(path); }
constexpr uint32_t kLuaMachineVtable = ::game::exe::var::rdata::luaMachineVtable;
inline void layerScriptPath(NativeString* out, NativeString name) { thiscall<void*, int(::game::exe::fn::script::BSP_GuiScreen_ComposeScriptPath)>(out, name); }
struct FundamentalsScript { uint32_t vtable; Ptr32<const char> code; uint32_t size; };
inline const FundamentalsScript* fundamentalsScript() { return cdecl_<const FundamentalsScript*, int(::game::exe::fn::script::BSP_LuaFundamentals_GetSingleton)>(); }
inline bool isConsoleBuild() { return global<uint8_t>(::game::exe::var::mission::isXboxCompatible) != 0; }
inline const char* regionName() { return global<Ptr32<const char>>(::game::exe::var::data::data_108FF28); }                    // EU, USA, JAP or nullptr

// ---- memory, strings, files
inline void* allocate(uint32_t bytes) { return cdecl_<void*, int(::game::exe::fn::crt::newMemory)>(bytes); }
inline void freeBlock(const void* block) { cdecl_<void, int(::game::exe::fn::ship::deleteSlot)>(block); }
inline void freeArray(const void* block) { cdecl_<void, int(::game::exe::fn::crt::free)>(block); }
inline int32_t atomicDecrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(::game::exe::var::imports::interlockedDecrement), nullptr, value); }
inline void setString(NativeString* string, const char* text) { thiscall<void, int(::game::exe::fn::other::BSP_NativeString_Assign)>(string, text); }
inline bool sameTextNoCase(const char* a, const char* b) { return cdecl_<int32_t, int(::game::exe::fn::other::stricmp)>(a, b) == 0; }
inline void resizeStrings(void* strings, int32_t count) { thiscall<void, int(::game::exe::fn::stringArray::resize)>(strings, count); }
inline void appendScriptOverrides(const NativeString* script, void* list) { thiscall<void, int(::game::exe::fn::script::BSP_VfsManager_AppendLuaScriptOverrides)>(global<Ptr32<void>>(::game::exe::var::mission::fileSystem), script, list); }      // files the mods add to a script
inline void resizeVariants(void* variants, int32_t count) { thiscall<void, int(::game::exe::fn::script::BSP_LuaVariantVector_Resize)>(variants, count); }

// ---- the game
inline Game* game() { return global<Ptr32<Game>>(::game::exe::var::theGame); }
inline Hud* hud() { return global<Ptr32<Hud>>(::game::exe::var::view); }
inline float gameTime() { return global<float>(::game::exe::var::gameTime); }
inline uint32_t controlledObject() { return global<uint32_t>(::game::exe::var::shipUnit::controlledUnit); }    // ? what the local player steers
inline void controlledObjectIsGone() { thiscall<void, int(::game::exe::fn::shipUnit::endControl)>(nullptr); }
inline void sendToTeam(Game* g, int32_t side, const void* message) { thiscall<void, int(::game::exe::fn::network::Session_HostRelayToTeam)>(static_cast<void*>(g->session), side, message, 0); }
inline void sendToPeer(Game* g, uint32_t peer, const void* message) { thiscall<void, int(::game::exe::fn::mission::sendToPeer)>(static_cast<void*>(g->session), peer, message); }
inline void updateWorld(World* world, float seconds) { vcall<void, 0xC>(world, seconds); }
inline void runFixedSteps(Game* g, float seconds) { thiscall<void, int(::game::exe::fn::mission::Game_RunFixedSimulationSteps)>(g, seconds); }
inline void buildPlayerUnitLists(Game* g) { thiscall<void, int(::game::exe::fn::mission::listLocalUnits)>(g); }
inline void updateDynamics(void* dynamics, float seconds) { thiscall<void, int(::game::exe::fn::app::BSP_GameDynamicsList_UpdateFrame)>(dynamics, seconds); }
inline void refreshCamera(Camera* camera) { thiscall<void, int(::game::exe::fn::node::refreshWorld)>(camera); }

// ---- units
inline const char* unitName(const Unit* unit) { return vcall<const char*, 0x10>(unit); }
inline uint32_t worldMatrix(const Unit* unit) { return vcall<uint32_t, 0x18>(unit); }                // ? address of the matrix
inline bool isKind(const Unit* unit, int32_t kind) { return vcall<bool, 0x5C>(unit, kind); }
inline void getPosition(const Unit* unit, Vec3* out) { vcall<void, 0xC4>(unit, out); }
inline WeaponDirector* weapons(const Unit* unit) { return vcall<WeaponDirector*, 0x114>(unit); }
inline TargetInfo* targetInfo(const Unit* unit) { return vcall<TargetInfo*, 0x140>(unit); }
inline void setPlaneSpeed(Unit* plane, float speed) { vcall<void, 0x3C>(plane, speed); }
inline void refreshPose(Unit* unit) { thiscall<void, int(::game::exe::fn::entity::refreshWorld)>(unit); }
inline bool leadsSquadron(const Unit* plane) { return thiscall<bool, int(::game::exe::fn::plane::isLeader)>(plane); }
inline bool isDiving(const Submarine* submarine) { return thiscall<bool, int(::game::exe::fn::sceneFile::catapultNeedsSurface)>(submarine); }      // ?
inline void resetTravelSpeed(Unit* squadron) { thiscall<void, int(::game::exe::fn::planes::BSP_PlaneSquadron_ResetTravelSpeed)>(squadron); }
inline void setSideAndNation(Unit* unit, int32_t side, int32_t nation, uint32_t mode) { thiscall<void, int(::game::exe::fn::menu::Entity_SetPartyRace)>(unit, side, nation, mode); }
inline LuaObject* scriptTableOf(const Unit* unit, LuaObject* out) { return thiscall<LuaObject*, int(::game::exe::fn::scriptArgs::thisTableOf)>(unit, out); }
inline void releaseScriptTable(Unit* unit) { thiscall<void, int(::game::exe::fn::script::MissionEntity_OnKilledReleaseLuaSelf)>(unit); }
inline void callScriptFunction(Unit* unit, const NativeString* function, void* arguments, int32_t value1, int32_t value2) { thiscall<void, int(::game::exe::fn::missionEntity::registerLuaScript)>(unit, function, arguments, value1, value2); }
inline void forceRecon(ReconDetection* detection, int32_t level) { thiscall<void, int(::game::exe::fn::other::BSP_ReconDetection_ForceLevel)>(detection, level); }
inline void clearForcedRecon(ReconDetection* detection) { thiscall<void, int(::game::exe::fn::other::BSP_ReconDetection_ClearForcedLevel)>(detection); }
inline void reconChanged(uint32_t side) { thiscall<void, int(::game::exe::fn::other::BSP_Recon_MarkSlotDirty)>(ptr<void>(side)); }
inline void setFormationShape(FormationGroup* group, int32_t shape) { thiscall<void, int(::game::exe::fn::unitGroup::applyFormationShape)>(group, shape); }
struct FormationMessage { uint32_t vtable; uint8_t unknown04[0x24]; Ptr32<void> offsets, members; };       // ? two arrays
inline const void* fillFormationMessage(FormationMessage* message, const FormationGroup* group) { return thiscall<const void*, int(::game::exe::fn::sessionMessage::fORMATIONSETConstruct)>(message, group); }
inline void broadcastFormation(void* leader, const void* message) { thiscall<void, int(::game::exe::fn::unitGroup::broadcastFormation)>(leader, message); }
// where a network message finds a unit by its number: two tables of 16-byte rows
struct HandleRow { uint32_t unknown00[3]; Ptr32<Unit> unit; };
inline Unit* unitByNumber(int32_t number) {
    const bool inFirst = number < global<int32_t>(int(::game::exe::var::data::endOfFirstUnits));
    constexpr uint32_t kNextTable = 0x54, kEntries = 4;                       // both tables are one kind of object; behind its first number the count of its rows
    const int32_t entries = global<int32_t>(int(::game::exe::var::planes::lowNumbers) + kEntries + (inFirst ? 0 : kNextTable));
    const int32_t start = global<int32_t>(inFirst ? ::game::exe::var::planes::lowNumbers : ::game::exe::var::planes::highNumbers);
    if (number < start || number - start >= entries) return nullptr;         // no unit ever had that number (FindEntityByID, SetPartyID)
    return global<Ptr32<const HandleRow>>(inFirst ? ::game::exe::var::data::firstUnitTable : ::game::exe::var::data::secondUnitTable)[number - start].unit;
}

// ---- weapons and orders
inline void holdFire(WeaponDirector* director) { thiscall<void, int(::game::exe::fn::weapons::BSP_WeaponDirector_HoldFire)>(director); }
inline int32_t weaponGroup(NativeString word) { return stdcall_<int32_t, int(::game::exe::fn::weapons::BSP_WeaponDirector_HasFired)>(word); }           // "TORPEDO" ... -> number; the function gives the string back
constexpr uint32_t kMoveCommand = ::game::exe::var::ai::moveOrder;
inline void readCommandTarget(CommandTarget* out, const LuaObject* unitOrPlace) { fastcall<void*, int(::game::exe::fn::ai::BSP_LuaObject_ReadCommandTarget)>(out, addressOf(unitOrPlace)); }
inline Unit* targetUnit(const CommandTarget* target) { return thiscall<Unit*, int(::game::exe::fn::crew::orderedTarget)>(target); }
inline void issueCommand(const Unit* unit, uint32_t command, CommandTarget* target) { thiscall<void, int(::game::exe::fn::unit::orderGiven)>(unit, command, target, 1); }
inline uint32_t chooseAttack(const Unit* squadron, const Unit* enemy, bool mayBomb, bool mayStrafe) { return thiscall<uint32_t, int(::game::exe::fn::planes::chooseAttack)>(squadron, enemy, mayBomb, mayStrafe); }      // ? 0 = none
inline const char* commandName(uint32_t type) { return global<Ptr32<const char>>(::game::exe::var::ai::commandNameValue + 4 * type); }

// ---- effects. The two starters take over the reference to the description and give back one to the new effect
inline void findEffect(Ptr32<EffectDescription>* out, const NativeString* name) { fastcall<void*, int(::game::exe::fn::other::BSP_EffectHandle_AcquireByName)>(out, addressOf(name), 1); }
inline Effect* startEffectOnUnit(Ptr32<Effect>* out, uint32_t matrix, EffectDescription* description, const Vec3* place) { return *fastcall<Ptr32<Effect>*, int(::game::exe::fn::planes::effectOnPart)>(out, matrix, description, place, 1, 0, 0); }
inline Effect* startEffectInWorld(Ptr32<Effect>* out, const void* parent, EffectDescription* description, const Vec3* place) { return *fastcall<Ptr32<Effect>*, int(::game::exe::fn::effect::startAtPlace)>(out, addressOf(parent), description, place, 0, 0); }
inline void updateEffect(Effect* effect, float seconds, const Camera* camera) { thiscall<void, int(::game::exe::fn::other::BSP_Effect_UpdateChildren)>(effect, seconds, camera); }
inline void stopEffect(Effect* effect) { thiscall<void, int(::game::exe::fn::pointEffect::stopAllParts)>(effect); }
inline void destroyEffects(const void* effect) { thiscall<void, int(::game::exe::fn::other::BSP_LiveEffectManager_StopMatchingEffects)>(cdecl_<void*, int(::game::exe::fn::effects::allEffects)>(), effect); }              // nullptr = all

// ---- scores
inline void setMissionScore(Scoring* scoring, int32_t player, const NativeString* name, int32_t score) { thiscall<void, int(::game::exe::fn::script::BSP_MissionScoring_SetSlotMissionScore)>(scoring, player, name, score); }
inline int32_t getMissionScore(Scoring* scoring, int32_t player, const NativeString* name) { return thiscall<int32_t, int(::game::exe::fn::script::BSP_MissionScoring_GetSlotMissionScore)>(scoring, player, name); }
inline void addUnitSeconds(Scoring* scoring, uint32_t player, const Unit* unit, float seconds) { thiscall<void, int(::game::exe::fn::script::BSP_MissionScoring_AddUnitFloat)>(scoring, player, unit, seconds); }
inline int32_t* medalByName(Map* medals, const NativeString* name) { return thiscall<int32_t*, int(::game::exe::fn::awards::counterFor)>(medals, name); }
inline void addUnitTotals(ScoreRecord* record) { thiscall<void, int(::game::exe::fn::script::BSP_MissionScoreRecord_RecomputeCategoryTotals)>(record); }
inline void publishToScript(ScoreRecord* record) { thiscall<void, int(::game::exe::fn::script::MissionScoreRecord_PublishToLua)>(record); }
inline void insertUnit(Map* set, MapInserted* out, const Ptr32<Unit>* unit) { thiscall<void*, 0x63F1E0>(set, out, unit); }

// ---- std::map and std::set: the functions the game's compiler made for each kind
struct MapCalls { uint32_t eraseRange, eraseSubtree, next, eraseOne, newEndNode, endFlag, copy, insert, copyConstruct; };          // endFlag = byte offset in the end node
inline constexpr MapCalls kScalars = {.eraseRange = ::game::exe::fn::script::STL_MissionScalarTree_EraseRange_0058ad40, .eraseSubtree = ::game::exe::fn::script::STL_MissionScalarTree_EraseSubtree_00582c80, .next = ::game::exe::fn::other::fn_57F5F0, .eraseOne = ::game::exe::fn::other::fn_58A3A0, .newEndNode = ::game::exe::fn::other::fn_5827F0, .endFlag = 0x15, .copyConstruct = ::game::exe::fn::other::fn_58D4B0};
inline constexpr MapCalls kDamageCounters = {.eraseSubtree = ::game::exe::fn::script::STL_MissionDamageCounterTree_EraseSubtree, .next = ::game::exe::fn::other::fn_57F350, .eraseOne = 0x592740};
inline constexpr MapCalls kKillCounters = {.eraseSubtree = ::game::exe::fn::script::STL_MissionKillCounterTree_EraseSubtree, .next = ::game::exe::fn::other::fn_57F3C0, .eraseOne = 0x592BC0};
inline constexpr MapCalls kObjectives = {.eraseRange = ::game::exe::fn::script::STL_MissionObjectiveTree_EraseRange, .copy = int(::game::exe::fn::other::fn_58F1D0)};
inline constexpr MapCalls kNestedA = {.eraseRange = int(::game::exe::fn::script::STL_MissionNestedCounterTree_EraseRange_00591a30)}, kNestedB = {.eraseRange = int(::game::exe::fn::script::STL_MissionNestedCounterTree_EraseRange_00591c00)}, kEntityNames = {.eraseRange = int(::game::exe::fn::stl::nativeStringIntTreeEraseRange)}, kFunctionNames = {.eraseRange = int(::game::exe::fn::other::fn_5FEDC0)};
inline constexpr MapCalls kVariants = {.newEndNode = ::game::exe::fn::script::BSP_MissionLuaVariant_AllocateLinkRecord, .endFlag = 0x31};
inline constexpr MapCalls kShortKeyScalars = {.eraseRange = ::game::exe::fn::other::fn_664450, .newEndNode = ::game::exe::fn::other::fn_659DF0, .endFlag = 0x15, .copyConstruct = ::game::exe::fn::other::fn_665340};
inline constexpr MapCalls kMinimapIcons = {.insert = int(::game::exe::fn::menu::function_5C01D0)}, kShortKeyNumbers = {.insert = int(::game::exe::fn::scene::function_6658D0)}, kMapsByNumber = {.insert = 0x62B9A0}, kMapsByShortKey = {.insert = int(::game::exe::fn::scene::function_66D650)};
inline constexpr MapCalls kEntityList = {.eraseRange = ::game::exe::fn::other::fn_971840, .newEndNode = ::game::exe::fn::other::fn_96BA00, .endFlag = 0x0F}, kNumberList = {.eraseRange = ::game::exe::fn::other::fn_971910, .newEndNode = ::game::exe::fn::other::fn_96BA50, .endFlag = 0x11};
inline constexpr MapCalls kTextList = {.eraseRange = ::game::exe::fn::rawStringTree::eraseRange, .newEndNode = ::game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, .endFlag = 0x15}, kWidgetList = {.eraseRange = int(::game::exe::fn::other::fn_9719E0)}, kFlagList = {.newEndNode = ::game::exe::fn::other::fn_96BAA0, .endFlag = 0x0E};

inline MapNode* newEndNode(const MapCalls& calls) {
    MapNode* const node = icall<MapNode*>(calls.newEndNode, nullptr);
    field<uint8_t>(node, calls.endFlag) = 1;
    return node;
}
inline void eraseSubtree(const MapCalls& calls, Map* map, MapNode* root) { icall<void>(calls.eraseSubtree, map, root); }
inline void eraseEntries(const MapCalls& calls, Map* map) {                  // all of them; the end node stays
    MapPlace unused;
    icall<void>(calls.eraseRange, map, &unused, map, static_cast<MapNode*>(map->head->left), map, static_cast<MapNode*>(map->head));
}
inline void eraseOne(const MapCalls& calls, Map* map, MapPlace at) {
    MapPlace unused;
    icall<void>(calls.eraseOne, map, &unused, static_cast<Map*>(at.map), static_cast<MapNode*>(at.node));
}
inline void nextPlace(const MapCalls& calls, MapPlace* at) { icall<void>(calls.next, at); }
inline void copyEntries(const MapCalls& calls, Map* to, const Map* from) { icall<void>(calls.copy, to, from); }
inline MapNode* insertBefore(const MapCalls& calls, Map* map, MapNode* hint, const void* entry) {
    MapPlace place;
    return icall<const MapPlace*>(calls.insert, map, &place, map, hint, entry)->node;
}
struct LuaVariantPair { uint32_t key; uint8_t unknown04[0x20]; };            // ? key and value
inline bool isLess(const LuaVariantPair* a, const LuaVariantPair* b) { return thiscall<bool, int(::game::exe::fn::script::lua_key_less_00884460)>(a, b); }
inline void previousVariant(MapPlace* at) { thiscall<void, int(::game::exe::fn::script::BSP_MissionLuaVariant_RetreatPair)>(at); }
inline MapPlace insertVariantAt(Map* map, bool left, MapNode* parent, const LuaVariantPair* pair) {
    MapPlace place;
    return *thiscall<const MapPlace*, 0x6EE2E0>(map, &place, static_cast<uint32_t>(left), parent, pair);
}
inline Ptr32<void>& functionNamesSingleton() { return global<Ptr32<void>>(::game::exe::var::data::data_E198F0); }

// ---- listeners of scripts: the kinds of conditions (virtual functions, list) and of events
struct ConditionKind { uint32_t vtable; const MapCalls& list; };
inline constexpr ConditionKind kEntities = {int(::game::exe::var::rdata::rdata_D1B670), kEntityList}, kNumbers = {int(::game::exe::var::rdata::rdata_D1B674), kNumberList}, kFlags = {int(::game::exe::var::rdata::rdata_D1B678), kFlagList}, kTexts = {int(::game::exe::var::rdata::rdata_D1B73C), kTextList};
constexpr uint32_t kSubscriptionVtable = ::game::exe::var::rdata::subscriptionVtable, kZoneVtable = ::game::exe::var::rdata::rdata_D1B760, kChatVtable = ::game::exe::var::rdata::rdata_D1B7C0, kHpEventVtable = ::game::exe::var::rdata::rdata_D1B7E0;
inline bool accepts(const void* condition, uint32_t value) { return vcall<bool, 0>(condition, value); }
struct TextKey { uint32_t unknown00; NativeString text; };
inline MapNode* findText(const Map* set, const NativeString* text) {
    MapPlace place;
    return thiscall<const MapPlace*, int(::game::exe::fn::script::function_9790D0)>(set, &place, text)->node;
}
struct Archive;
inline void load(Archive* archive, const char* name, NativeString* value) { vcall<void, 0x10>(archive, 0, name, 0, value); }
inline void load(Archive* archive, const char* name, float* value) { vcall<void, 0x10>(archive, 0, name, 2, value); }
inline void loadTexts(Archive* archive, const char* name, void* condition) { fastcall<void, int(::game::exe::fn::files::BSP_ArchiveReader_LoadStringSet)>(archive, addressOf(condition), 0, name); }
inline void loadEntities(Archive* archive, const char* name, void* condition) { fastcall<void, int(::game::exe::fn::saved::loadEntities)>(archive, addressOf(condition), 0, name); }
inline void loadMinMax(Archive* archive, const char* name, void* condition) { fastcall<void, int(::game::exe::fn::script::BSP_Subscription_LoadMinMax)>(archive, addressOf(condition), 0, name); }

// ---- objectives, narrative texts, countdown, script host
inline const char* objectiveKindName(int32_t kind) { return global<Ptr32<const char>>(::game::exe::var::data::data_E0C948 + 4 * word(kind)); }
constexpr uint32_t kObjectiveVtable = ::game::exe::var::rdata::objectiveVtable;
inline void* newPointerListEnd() { return cdecl_<void*, int(::game::exe::fn::other::STL_PointerList_AllocateSentinel_008db4f0)>(); }
inline void addObjectiveUnit(void* objectives, const NativeString* name, Unit* unit) { thiscall<void, int(::game::exe::fn::mission::addUnitOrGroup)>(objectives, name, unit); }
struct ObjectivesMessage { uint8_t bytes[0x34]; ~ObjectivesMessage() { thiscall<void, int(::game::exe::fn::network::SessionMessage55_Destroy)>(this); } };
inline const void* fillObjectivesMessage(ObjectivesMessage* message, const void* objectives) { return thiscall<const void*, int(::game::exe::fn::network::SessionMessage55_ConstructObjCreateSnapshot)>(message, objectives); }
struct NarrativeMessage { uint8_t bytes[0x20]; ~NarrativeMessage() { thiscall<void, int(::game::exe::fn::network::BSP_SessionMessage53_Destroy)>(this); } };
inline const void* fillNarrativeMessage(NarrativeMessage* message, void* entry) { return thiscall<const void*, int(::game::exe::fn::script::BSP_SessionMessage_MISSIONINFO_Construct)>(message, entry); }
inline void clearNarrativeList(void* list) { thiscall<void, int(::game::exe::fn::other::BSP_NarrativeList_Clear)>(list); }
inline void appendNarrative(void* narrative, void* entry, const NativeString* speaker) { thiscall<void, int(::game::exe::fn::mission::appendNarrative)>(narrative, entry, speaker, 0); }       // ? speaker
inline void hideNarrative(void* screen) { thiscall<void, int(::game::exe::fn::hud::BSP_HudNarrativeScreen_HideText)>(screen); }
inline void showCountdown(void* screen, uint32_t text) { thiscall<void, int(::game::exe::fn::network::function_5BCA70)>(screen, text); }
inline void callNamed(ScriptHost* host, const NativeString* table, const NativeString* function, const void* arguments, int32_t value1, int32_t value2) { thiscall<void, int(::game::exe::fn::menu::callLua)>(host, table, function, arguments, value1, value2); }
inline void copyDeferredCall(DeferredCall* to, const DeferredCall* from) { thiscall<void, int(::game::exe::fn::script::deferred_call_copy)>(to, from); }
inline void destroyDeferredCall(DeferredCall* call) { thiscall<void, int(::game::exe::fn::script::BSP_MissionLuaDeferredCall_Destruct)>(call); }
inline void runScriptFile(ScriptHost* host, const char* path) { thiscall<void, int(::game::exe::fn::script::BSP_MissionLuaHost_RunScriptFile)>(host, path); }

// ---- menus, rain, particles
struct MissionMenu { uint8_t unknown00[0x18]; uint32_t groups; };
struct MainMenu { uint8_t unknown00[0x5C]; Ptr32<MissionMenu> missions; };
inline MainMenu* mainMenu() { return global<Ptr32<MainMenu>>(::game::exe::var::menus::main); }
inline uint32_t selectedGroupNumber() { return global<uint32_t>(::game::exe::var::data::selectedCampaign); }
inline uint32_t selectedMissionNumber() { return global<uint32_t>(::game::exe::var::data::selectedMission); }
inline void destroyMissions(void* missions) { thiscall<void, int(::game::exe::fn::scene::function_5C9370)>(missions); }
inline void destroyGroups(void* groups) { thiscall<void, int(::game::exe::fn::menu::function_5CA520)>(groups); }
inline void copyGroup(void* to, const void* from) { thiscall<void, int(::game::exe::fn::script::BSP_MissionGroup_CopyConstruct)>(to, from); }
inline void constructScreen(void* screen) { thiscall<void, int(::game::exe::fn::other::BSP_FrontEndScreen_Construct)>(screen); }
inline void destructScreen(void* screen) { thiscall<void, int(::game::exe::fn::weaponGroups::endScreen)>(screen); }
constexpr uint32_t kObjectivesScreenVtable = ::game::exe::var::rdata::objectivesScreenVtable, kObjectivesScreenVtable8 = ::game::exe::var::rdata::rdata_CF2D0C;
struct Rain { uint8_t unknown00[0x38]; Ptr32<void> emitter; };
inline void spawnRain(void* emitter, float seconds, const Vec3* position, const Vec3* direction) { thiscall<void, int(::game::exe::fn::effects::RainEmitter_SpawnStep)>(emitter, seconds, position, direction); }
inline uint32_t& rainIsMade() { return global<uint32_t>(::game::exe::var::data::data_F875FC); }
inline Rain* rainMemory() { return ptr<Rain>(int(::game::exe::var::data::data_F875C0)); }
inline void constructRain(Rain* rain) { thiscall<void, int(::game::exe::fn::effects::RainDescriptor_Construct)>(rain); }
inline void destructRainAtExit() { cdecl_<int32_t, int(::game::exe::fn::scene::atEnd)>(int(::game::exe::fn::mixed::function_CDEA50)); }
inline void clearCurve(void* curve) { thiscall<void, int(::game::exe::fn::weapons::BSP_ParticleParameter_DisposePayload)>(curve); }
inline void returnCurve(void* curve) { thiscall<void, int(::game::exe::fn::effects::BSP_ParticleParameter_ReturnPoolSlot)>(curve); }
inline void destroyParticleBase(void* definition) { thiscall<void, int(::game::exe::fn::effects::BSP_ParticleDefinition_DestroyBase)>(definition); }
}  // namespace lua_cpp
