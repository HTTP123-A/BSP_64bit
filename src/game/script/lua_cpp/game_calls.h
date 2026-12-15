// game_calls.h - every function and variable of the game this module uses, by name. The only place with addresses (and the tables *.inc: what we replace).
// When one of them gets its own C++, its line here becomes a plain call and nothing else changes.
#pragma once
#include "game_types.h"

namespace lua_cpp {
// ---- Lua library (5.1; the lua_ functions of its manual)
inline uint32_t word(int32_t value) { return static_cast<uint32_t>(value); }
inline LuaState* luaNewState() { return cdecl_<LuaState*, 0xA6A260>(); }
inline void luaClose(LuaState* L) { thiscall<void, 0xA68A90>(L); }
inline void luaAtPanic(LuaState* L, uint32_t handler) { fastcall<uint32_t, 0xA67390>(L, handler); }
inline void luaCheckStack(LuaState* L, int32_t places) { fastcall<int32_t, 0xA672F0>(L, word(places)); }
inline int32_t luaGetTop(LuaState* L) { return thiscall<int32_t, 0xA673D0>(L); }
inline void luaSetTop(LuaState* L, int32_t index) { fastcall<void, 0xA673E0>(L, word(index)); }
inline void luaPushValue(LuaState* L, int32_t index) { fastcall<void, 0xA67570>(L, word(index)); }
inline int32_t luaType(LuaState* L, int32_t index) { return fastcall<int32_t, 0xA675A0>(L, word(index)); }
inline double luaToNumber(LuaState* L, int32_t index) { return fastcall<double, 0xA67770>(L, word(index)); }
inline bool luaToBoolean(LuaState* L, int32_t index) { return fastcall<int32_t, 0xA677E0>(L, word(index)) != 0; }
inline const char* luaToText(LuaState* L, int32_t index) { return fastcall<const char*, 0xA67810>(L, word(index), nullptr); }
inline void luaPushNil(LuaState* L) { thiscall<void, 0xA679C0>(L); }
inline void luaPushNumber(LuaState* L, double value) { thiscall<void, 0xA679D0>(L, value); }
inline void luaPushText(LuaState* L, const char* text, size_t length) { fastcall<void, 0xA67A10>(L, addressOf(text), static_cast<uint32_t>(length)); }
inline void luaPushText(LuaState* L, const char* text) { fastcall<void, 0xA67A50>(L, addressOf(text)); }
inline void luaPushFunction(LuaState* L, uint32_t function, int32_t upvalues = 0) { fastcall<void, 0xA67B20>(L, function, upvalues); }
inline void luaPushBoolean(LuaState* L, bool value) { fastcall<void, 0xA67BC0>(L, static_cast<uint32_t>(value)); }
inline void luaGetTable(LuaState* L, int32_t index) { fastcall<void, 0xA67C20>(L, word(index)); }
inline void luaRawGet(LuaState* L, int32_t index) { fastcall<void, 0xA67CA0>(L, word(index)); }
inline void luaCreateTable(LuaState* L, int32_t arraySize, int32_t hashSize) { fastcall<void, 0xA67D10>(L, word(arraySize), hashSize); }
inline bool luaGetMetatable(LuaState* L, int32_t index) { return fastcall<int32_t, 0xA67D50>(L, word(index)) != 0; }
inline void luaSetTable(LuaState* L, int32_t index) { fastcall<void, 0xA67E10>(L, word(index)); }
inline void luaSetField(LuaState* L, int32_t index, const char* name) { fastcall<void, 0xA67E40>(L, word(index), name); }
inline void luaRawSet(LuaState* L, int32_t index) { fastcall<void, 0xA67EA0>(L, word(index)); }
inline void luaSetMetatable(LuaState* L, int32_t index) { fastcall<int32_t, 0xA67F70>(L, word(index)); }
inline void luaCall(LuaState* L, int32_t arguments, int32_t results) { fastcall<void, 0xA68090>(L, word(arguments), results); }
inline void luaProtectedCall(LuaState* L, int32_t arguments, int32_t results) { fastcall<int32_t, 0xA680E0>(L, word(arguments), results, 0); }
inline void luaCollect(LuaState* L, int32_t what, int32_t value) { fastcall<int32_t, 0xA68280>(L, word(what), value); }
inline bool luaNext(LuaState* L, int32_t index) { return fastcall<int32_t, 0xA683A0>(L, word(index)) != 0; }
inline void luaNewUserData(LuaState* L, uint32_t size) { fastcall<uint32_t, 0xA68480>(L, size); }
inline void luaArgumentError(LuaState* L, int32_t argument, const char* text) { fastcall<int32_t, 0xA6A290>(L, word(argument), text); }
inline void luaCheckType(LuaState* L, int32_t argument, int32_t type) { fastcall<void, 0xA6A450>(L, word(argument), type); }
inline void luaLoadBuffer(LuaState* L, const void* buffer, uint32_t size, const char* name) { fastcall<int32_t, 0xA6A160>(L, addressOf(buffer), size, name); }
inline bool luaLoadText(LuaState* L, const char* text) { return fastcall<int32_t, 0xA6A190>(L, addressOf(text)) == 0; }

struct LuaFunctionRow { Ptr32<const char> name; uint32_t function; };         // luaL_Reg, ends with function 0
inline void luaRegister(LuaState* L, const char* library, const LuaFunctionRow* rows) { fastcall<void, 0xA6AA00>(L, addressOf(library), rows); }
inline const LuaFunctionRow* basicFunctions() { return ptr<const LuaFunctionRow>(0xD57C78); }
inline const LuaFunctionRow* coroutineFunctions() { return ptr<const LuaFunctionRow>(0xD57D38); }
inline const LuaFunctionRow* missionLibraries() { return ptr<const LuaFunctionRow>(0xD62BB8); }     // the basic functions first
inline const LuaFunctionRow* menuLibraries() { return ptr<const LuaFunctionRow>(0xCF8350); }
// functions of the game handed to Lua
constexpr uint32_t kDoFile = 0xB69E00, kPairs = 0xA666E0, kPairsStep = 0xA666A0, kIpairs = 0xA66770, kIpairsStep = 0xA66720, kNewProxy = 0xA66CB0, kMissionPanic = 0xB669C0, kMenuPanic = 0x6B8720;

// ---- LuaObject, LuaStateOwner
inline void construct(LuaObject* object) { thiscall<void, 0xB65F50>(object); }
inline void destruct(LuaObject* object) { thiscall<void, 0xB67700>(object); }
inline LuaObject* copyConstruct(LuaObject* to, const LuaObject* from) { return thiscall<LuaObject*, 0xB66FA0>(to, from); }
inline void assign(LuaObject* to, const LuaObject* from) { thiscall<void, 0xB67690>(to, from); }
inline bool isNil(const LuaObject* object) { return thiscall<bool, 0xB65FB0>(object); }
inline bool isNumber(const LuaObject* object) { return thiscall<bool, 0xB66050>(object); }
inline bool isString(const LuaObject* object) { return thiscall<bool, 0xB660A0>(object); }
inline bool isInteger(const LuaObject* object) { return thiscall<bool, 0xB66A60>(object); }
inline bool equalsText(const LuaObject* object, const char* text) { return thiscall<bool, 0xB660F0>(object, text); }
inline bool toBoolean(const LuaObject* object) { return thiscall<bool, 0xB66250>(object); }
inline float toFloat(const LuaObject* object) { return thiscall<float, 0xB66270>(object); }
inline int32_t toInteger(const LuaObject* object) { return thiscall<int32_t, 0xB66290>(object); }
inline const char* toText(const LuaObject* object) { return thiscall<const char*, 0xB662B0>(object); }
inline void* toPointer(const LuaObject* object) { return thiscall<void*, 0xB662D0>(object); }
inline bool isUnit(const LuaObject* object) { return thiscall<bool, 0x8889C0>(object); }
inline Unit* toUnit(const LuaObject* object) { return thiscall<Unit*, 0x888AA0>(object); }          // nullptr when the unit is gone
inline void* toPointerField(const LuaObject* object) { return thiscall<void*, 0x888D20>(object); }  // field Ptr of a table: a torpedo, a gun
inline Vec3 toVector(const LuaObject* table) { Vec3 out; fastcall<const Vec3*, 0x888760>(&out, addressOf(table)); return out; }           // {x, y, z}
inline void toDisplayString(const LuaObject* object, NativeString* out) { thiscall<void, 0xB69130>(object, out); }
inline void typeName(NativeString* out, int32_t type) { fastcall<void, 0xB68460>(out, word(type)); }

inline LuaObject* getByName(const LuaObject* table, LuaObject* out, const char* name) { return thiscall<LuaObject*, 0xB67800>(table, out, name); }
inline LuaObject* getByName(const LuaObject* table, LuaObject* out, const NativeString* name) { return thiscall<LuaObject*, 0xB68100>(table, out, name); }
inline LuaObject* getByIndex(const LuaObject* table, LuaObject* out, int32_t index) { return thiscall<LuaObject*, 0xB67720>(table, out, index); }
inline void getByPath(const LuaObject* table, LuaObject* out, const char* path, bool* found) { thiscall<void*, 0xB68D70>(table, out, path, found); }       // "a.b.c"
inline void setNumber(LuaObject* table, const NativeString* name, float value) { thiscall<void, 0xB67400>(table, name, value); }
inline void setInteger(LuaObject* table, const NativeString* name, int32_t value) { thiscall<void, 0xB67460>(table, name, value); }
inline void setPointer(LuaObject* table, const NativeString* name, const void* value) { thiscall<void, 0xB67530>(table, name, value); }
inline void setNewTable(LuaObject* table, const NativeString* name) { thiscall<void, 0xB67580>(table, name); }
inline void setText(LuaObject* table, const char* name, const char* text) { thiscall<void, 0xB66790>(table, name, text); }
inline void setObject(LuaObject* table, int32_t index, const LuaObject* value) { thiscall<void, 0xB666C0>(table, index, value); }
inline void setVector(LuaObject* table, const Vec3* value) { fastcall<void, 0x88BA30>(table, addressOf(value)); }
inline void firstEntry(const LuaObject* table, LuaObject* key, LuaObject* value) { thiscall<void, 0xB67080>(table, key, value); }
inline void nextEntry(const LuaObject* table, LuaObject* key, LuaObject* value) { thiscall<void, 0xB67190>(table, key, value); }
inline bool isEnd(const LuaObject* table, const LuaObject* key) { return thiscall<bool, 0xB66420>(table, key); }

inline void addTracked(LuaStateOwner* owner, int32_t row, LuaObject* object) { stdcall_<void, 0x122F5E7>(owner, row, object); }                  // patch LUASLOT_C
inline void releaseBigList(LuaStateOwner* owner) { thiscall<void, 0x122F4BE>(owner); }                                                          // patch LUASLOT_C
inline void releaseTracked(LuaStateOwner* owner, LuaObject* object, int32_t index, bool pop) { thiscall<void, 0xB66DE0>(owner, object, index, static_cast<int32_t>(pop)); }
inline void borrowState(LuaStateOwner* owner, LuaState* L) { thiscall<void, 0xB66C00>(owner, L); }
inline void closeOwner(LuaStateOwner* owner) { thiscall<void, 0xB669A0>(owner); }
inline LuaObject* getGlobals(LuaStateOwner* owner, LuaObject* out) { return thiscall<LuaObject*, 0xB67980>(owner, out); }
inline void runScript(LuaStateOwner* owner, const NativeString* file, uint32_t flags) { thiscall<void, 0xB66CA0>(owner, file, flags); }
inline void runScriptAndOverrides(LuaStateOwner* owner, const NativeString* file, uint32_t flags) { thiscall<void, 0xB69D40>(owner, file, flags); }
// the call frame: a LuaObject whose entries are the arguments of the function
inline void openCallFrame(LuaStateOwner* owner, LuaObject* frame) { thiscall<void, 0xB679B0>(owner, frame); }
inline LuaObject* getArgument(const LuaObject* frame, LuaObject* out, int32_t index) { return thiscall<LuaObject*, 0xB677E0>(frame, out, index); }
inline int32_t argumentCount(const LuaObject* frame) { return thiscall<int32_t, 0xB663F0>(frame); }
inline int32_t resultCount(const LuaObject* frame) { return thiscall<int32_t, 0xB66400>(frame); }
inline void pushResult(const LuaObject* frame, int32_t value) { thiscall<void, 0xB664B0>(frame, value); }
inline void pushResult(const LuaObject* frame, float value) { thiscall<void, 0xB66480>(frame, value); }
inline void pushResult(const LuaObject* frame, bool value) { thiscall<void, 0xB66450>(frame, static_cast<int32_t>(value)); }
inline LuaObject* pushTable(const LuaObject* frame, LuaObject* out) { return thiscall<LuaObject*, 0xB67930>(frame, out); }

inline void destroyTables(Vector<LuaObject>* tables) { thiscall<void, 0x441210>(tables); }
struct VariablePlace { uint32_t kind, address; };                             // where a class wants a field: what kind of variable, and its address
inline void childByKey(LuaObject* out, const LuaObject* table, int32_t kind, uint32_t key) { fastcall<LuaObject*, 0xBD5790>(out, addressOf(table), kind, key); }
inline void storeValue(const LuaObject* value, const VariablePlace* to) { fastcall<void, 0xBD63B0>(value, addressOf(to)); }
inline void storeDefault(const VariablePlace* to, const VariablePlace* preset) { thiscall<void, 0xBD61C0>(to, preset); }
inline void readVehicleClass(RunwayClass* self, const LuaObject* table) { thiscall<void, 0x960230>(self, table); }      // the base class of all vehicles
inline void* findWidget(const NativeString* path) { return thiscall<void*, 0x8C8C20>(path); }
constexpr uint32_t kLuaMachineVtable = 0xCF8394;
inline void layerScriptPath(NativeString* out, NativeString name) { thiscall<void*, 0xAC5600>(out, name); }
struct FundamentalsScript { uint32_t vtable; Ptr32<const char> code; uint32_t size; };
inline const FundamentalsScript* fundamentalsScript() { return cdecl_<const FundamentalsScript*, 0x884770>(); }
inline bool isConsoleBuild() { return global<uint8_t>(0x108FF20) != 0; }
inline const char* regionName() { return global<Ptr32<const char>>(0x108FF28); }                    // EU, USA, JAP or nullptr

// ---- memory, strings, files
inline void* allocate(uint32_t bytes) { return cdecl_<void*, 0xBF681B>(bytes); }
inline void freeBlock(const void* block) { cdecl_<void, 0xBF65AC>(block); }
inline void freeArray(const void* block) { cdecl_<void, 0xBF6989>(block); }
inline int32_t atomicDecrement(int32_t* value) { return icall<int32_t>(global<uint32_t>(0xCE2220), nullptr, value); }
inline void setString(NativeString* string, const char* text) { thiscall<void, 0x41E870>(string, text); }
inline bool sameTextNoCase(const char* a, const char* b) { return cdecl_<int32_t, 0xBF7FBF>(a, b) == 0; }
inline void resizeStrings(void* strings, int32_t count) { thiscall<void, 0x427110>(strings, count); }
inline void appendScriptOverrides(const NativeString* script, void* list) { thiscall<void, 0xBDEF90>(global<Ptr32<void>>(0x109CEEC), script, list); }      // files the mods add to a script
inline void resizeVariants(void* variants, int32_t count) { thiscall<void, 0x6B88E0>(variants, count); }

// ---- the game
inline Game* game() { return global<Ptr32<Game>>(0xE188A8); }
inline Hud* hud() { return global<Ptr32<Hud>>(0xE198C4); }
inline float gameTime() { return global<float>(0xF876A4); }
inline uint32_t controlledObject() { return global<uint32_t>(0xE188DC); }    // ? what the local player steers
inline void controlledObjectIsGone() { thiscall<void, 0x4BCA80>(nullptr); }
inline void sendToTeam(Game* g, int32_t side, const void* message) { thiscall<void, 0x770BD0>(static_cast<void*>(g->session), side, message, 0); }
inline void sendToPeer(Game* g, uint32_t peer, const void* message) { thiscall<void, 0x770B50>(static_cast<void*>(g->session), peer, message); }
inline void updateWorld(World* world, float seconds) { vcall<void, 0xC>(world, seconds); }
inline void runFixedSteps(Game* g, float seconds) { thiscall<void, 0x875BB0>(g, seconds); }
inline void buildPlayerUnitLists(Game* g) { thiscall<void, 0x4C3CB0>(g); }
inline void updateDynamics(void* dynamics, float seconds) { thiscall<void, 0x447B80>(dynamics, seconds); }
inline void refreshCamera(Camera* camera) { thiscall<void, 0xB6DB70>(camera); }

// ---- units
inline const char* unitName(const Unit* unit) { return vcall<const char*, 0x10>(unit); }
inline uint32_t worldMatrix(const Unit* unit) { return vcall<uint32_t, 0x18>(unit); }                // ? address of the matrix
inline bool isKind(const Unit* unit, int32_t kind) { return vcall<bool, 0x5C>(unit, kind); }
inline void getPosition(const Unit* unit, Vec3* out) { vcall<void, 0xC4>(unit, out); }
inline WeaponDirector* weapons(const Unit* unit) { return vcall<WeaponDirector*, 0x114>(unit); }
inline TargetInfo* targetInfo(const Unit* unit) { return vcall<TargetInfo*, 0x140>(unit); }
inline void setPlaneSpeed(Unit* plane, float speed) { vcall<void, 0x3C>(plane, speed); }
inline void refreshPose(Unit* unit) { thiscall<void, 0x414DB0>(unit); }
inline bool leadsSquadron(const Unit* plane) { return thiscall<bool, 0x7B8AD0>(plane); }
inline bool isDiving(const Submarine* submarine) { return thiscall<bool, 0x8522C0>(submarine); }      // ?
inline void resetTravelSpeed(Unit* squadron) { thiscall<void, 0x7ED590>(squadron); }
inline void setSideAndNation(Unit* unit, int32_t side, int32_t nation, uint32_t mode) { thiscall<void, 0x923B80>(unit, side, nation, mode); }
inline LuaObject* scriptTableOf(const Unit* unit, LuaObject* out) { return thiscall<LuaObject*, 0x927B40>(unit, out); }
inline void releaseScriptTable(Unit* unit) { thiscall<void, 0x928C80>(unit); }
inline void callScriptFunction(Unit* unit, const NativeString* function, void* arguments, int32_t value1, int32_t value2) { thiscall<void, 0x9290A0>(unit, function, arguments, value1, value2); }
inline void forceRecon(ReconDetection* detection, int32_t level) { thiscall<void, 0x805CF0>(detection, level); }
inline void clearForcedRecon(ReconDetection* detection) { thiscall<void, 0x803B50>(detection); }
inline void reconChanged(uint32_t side) { thiscall<void, 0x803BA0>(ptr<void>(side)); }
inline void setFormationShape(FormationGroup* group, int32_t shape) { thiscall<void, 0x70EFD0>(group, shape); }
struct FormationMessage { uint32_t vtable; uint8_t unknown04[0x24]; Ptr32<void> offsets, members; };       // ? two arrays
inline const void* fillFormationMessage(FormationMessage* message, const FormationGroup* group) { return thiscall<const void*, 0x77A080>(message, group); }
inline void broadcastFormation(void* leader, const void* message) { thiscall<void, 0x77C880>(leader, message); }
// where a network message finds a unit by its number: two tables of 16-byte rows
struct HandleRow { uint32_t unknown00[3]; Ptr32<Unit> unit; };
inline Unit* unitByNumber(int32_t number) {
    const bool inFirst = number < global<int32_t>(0xF89A10);
    const int32_t start = global<int32_t>(inFirst ? 0xF89A0C : 0xF89A60);
    return global<Ptr32<const HandleRow>>(inFirst ? 0xF89A54 : 0xF89AA8)[number - start].unit;
}

// ---- weapons and orders
inline void holdFire(WeaponDirector* director) { thiscall<void, 0x71BED0>(director); }
inline int32_t weaponGroup(NativeString word) { return stdcall_<int32_t, 0x6E8250>(word); }           // "TORPEDO" ... -> number; the function gives the string back
constexpr uint32_t kMoveCommand = 0xE08F68;
inline void readCommandTarget(CommandTarget* out, const LuaObject* unitOrPlace) { fastcall<void*, 0x88A810>(out, addressOf(unitOrPlace)); }
inline Unit* targetUnit(const CommandTarget* target) { return thiscall<Unit*, 0x521EA0>(target); }
inline void issueCommand(const Unit* unit, uint32_t command, CommandTarget* target) { thiscall<void, 0x77D600>(unit, command, target, 1); }
inline uint32_t chooseAttack(const Unit* squadron, const Unit* enemy, bool mayBomb, bool mayStrafe) { return thiscall<uint32_t, 0x7EEC50>(squadron, enemy, mayBomb, mayStrafe); }      // ? 0 = none
inline const char* commandName(uint32_t type) { return global<Ptr32<const char>>(0xE0E308 + 4 * type); }

// ---- effects. The two starters take over the reference to the description and give back one to the new effect
inline void findEffect(Ptr32<EffectDescription>* out, const NativeString* name) { fastcall<void*, 0x871BA0>(out, addressOf(name), 1); }
inline Effect* startEffectOnUnit(Ptr32<Effect>* out, uint32_t matrix, EffectDescription* description, const Vec3* place) { return *fastcall<Ptr32<Effect>*, 0x8689C0>(out, matrix, description, place, 1, 0, 0); }
inline Effect* startEffectInWorld(Ptr32<Effect>* out, const void* parent, EffectDescription* description, const Vec3* place) { return *fastcall<Ptr32<Effect>*, 0x8685E0>(out, addressOf(parent), description, place, 0, 0); }
inline void updateEffect(Effect* effect, float seconds, const Camera* camera) { thiscall<void, 0x867790>(effect, seconds, camera); }
inline void stopEffect(Effect* effect) { thiscall<void, 0x867B10>(effect); }
inline void destroyEffects(const void* effect) { thiscall<void, 0x8674C0>(cdecl_<void*, 0x4D1100>(), effect); }              // nullptr = all

// ---- scores
inline void setMissionScore(Scoring* scoring, int32_t player, const NativeString* name, int32_t score) { thiscall<void, 0x9103F0>(scoring, player, name, score); }
inline int32_t getMissionScore(Scoring* scoring, int32_t player, const NativeString* name) { return thiscall<int32_t, 0x90C790>(scoring, player, name); }
inline void addUnitSeconds(Scoring* scoring, uint32_t player, const Unit* unit, float seconds) { thiscall<void, 0x90ED40>(scoring, player, unit, seconds); }
inline int32_t* medalByName(Map* medals, const NativeString* name) { return thiscall<int32_t*, 0x5070C0>(medals, name); }
inline void addUnitTotals(ScoreRecord* record) { thiscall<void, 0x914390>(record); }
inline void publishToScript(ScoreRecord* record) { thiscall<void, 0x90EA00>(record); }
inline void insertUnit(Map* set, MapInserted* out, const Ptr32<Unit>* unit) { thiscall<void*, 0x63F1E0>(set, out, unit); }

// ---- std::map and std::set: the functions the game's compiler made for each kind
struct MapCalls { uint32_t eraseRange, eraseSubtree, next, eraseOne, newEndNode, endFlag, copy, insert; };          // endFlag = byte offset in the end node
inline constexpr MapCalls kScalars = {.eraseRange = 0x58AD40, .eraseSubtree = 0x582C80, .next = 0x57F5F0, .eraseOne = 0x58A3A0, .newEndNode = 0x5827F0, .endFlag = 0x15};
inline constexpr MapCalls kDamageCounters = {.eraseSubtree = 0x592A20, .next = 0x57F350, .eraseOne = 0x592740};
inline constexpr MapCalls kKillCounters = {.eraseSubtree = 0x592EA0, .next = 0x57F3C0, .eraseOne = 0x592BC0};
inline constexpr MapCalls kObjectives = {.eraseRange = 0x58F100, .copy = 0x58F1D0};
inline constexpr MapCalls kNestedA = {.eraseRange = 0x591A30}, kNestedB = {.eraseRange = 0x591C00}, kEntityNames = {.eraseRange = 0x58D860}, kFunctionNames = {.eraseRange = 0x5FEDC0};
inline constexpr MapCalls kVariants = {.newEndNode = 0x6EDEA0, .endFlag = 0x31};
inline constexpr MapCalls kShortKeyScalars = {.eraseRange = 0x664450, .newEndNode = 0x659DF0, .endFlag = 0x15};
inline constexpr MapCalls kMinimapIcons = {.insert = 0x5C01D0}, kShortKeyNumbers = {.insert = 0x6658D0}, kMapsByNumber = {.insert = 0x62B9A0}, kMapsByShortKey = {.insert = 0x66D650};
inline constexpr MapCalls kEntityList = {.eraseRange = 0x971840, .newEndNode = 0x96BA00, .endFlag = 0x0F}, kNumberList = {.eraseRange = 0x971910, .newEndNode = 0x96BA50, .endFlag = 0x11};
inline constexpr MapCalls kTextList = {.eraseRange = 0x4D1A50, .newEndNode = 0x4C26B0, .endFlag = 0x15}, kWidgetList = {.eraseRange = 0x9719E0}, kFlagList = {.newEndNode = 0x96BAA0, .endFlag = 0x0E};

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
inline bool isLess(const LuaVariantPair* a, const LuaVariantPair* b) { return thiscall<bool, 0x884460>(a, b); }
inline void previousVariant(MapPlace* at) { thiscall<void, 0x6EDD80>(at); }
inline MapPlace insertVariantAt(Map* map, bool left, MapNode* parent, const LuaVariantPair* pair) {
    MapPlace place;
    return *thiscall<const MapPlace*, 0x6EE2E0>(map, &place, static_cast<uint32_t>(left), parent, pair);
}
inline Ptr32<void>& functionNamesSingleton() { return global<Ptr32<void>>(0xE198F0); }

// ---- listeners of scripts: the kinds of conditions (virtual functions, list) and of events
struct ConditionKind { uint32_t vtable; const MapCalls& list; };
inline constexpr ConditionKind kEntities = {0xD1B670, kEntityList}, kNumbers = {0xD1B674, kNumberList}, kFlags = {0xD1B678, kFlagList}, kTexts = {0xD1B73C, kTextList};
constexpr uint32_t kSubscriptionVtable = 0xD1AF88, kZoneVtable = 0xD1B760, kChatVtable = 0xD1B7C0, kHpEventVtable = 0xD1B7E0;
inline bool accepts(const void* condition, uint32_t value) { return vcall<bool, 0>(condition, value); }
struct TextKey { uint32_t unknown00; NativeString text; };
inline MapNode* findText(const Map* set, const NativeString* text) {
    MapPlace place;
    return thiscall<const MapPlace*, 0x9790D0>(set, &place, text)->node;
}
struct Archive;
inline void load(Archive* archive, const char* name, NativeString* value) { vcall<void, 0x10>(archive, 0, name, 0, value); }
inline void load(Archive* archive, const char* name, float* value) { vcall<void, 0x10>(archive, 0, name, 2, value); }
inline void loadTexts(Archive* archive, const char* name, void* condition) { fastcall<void, 0x970FF0>(archive, addressOf(condition), 0, name); }
inline void loadEntities(Archive* archive, const char* name, void* condition) { fastcall<void, 0x9721C0>(archive, addressOf(condition), 0, name); }
inline void loadMinMax(Archive* archive, const char* name, void* condition) { fastcall<void, 0x96AAD0>(archive, addressOf(condition), 0, name); }

// ---- objectives, narrative texts, countdown, script host
inline const char* objectiveKindName(int32_t kind) { return global<Ptr32<const char>>(0xE0C948 + 4 * word(kind)); }
constexpr uint32_t kObjectiveVtable = 0xD16038;
inline void* newPointerListEnd() { return cdecl_<void*, 0x8DB4F0>(); }
inline void addObjectiveUnit(void* objectives, const NativeString* name, Unit* unit) { thiscall<void, 0x8DF9B0>(objectives, name, unit); }
struct ObjectivesMessage { uint8_t bytes[0x34]; ~ObjectivesMessage() { thiscall<void, 0x8E1480>(this); } };
inline const void* fillObjectivesMessage(ObjectivesMessage* message, const void* objectives) { return thiscall<const void*, 0x8E1380>(message, objectives); }
struct NarrativeMessage { uint8_t bytes[0x20]; ~NarrativeMessage() { thiscall<void, 0x7336A0>(this); } };
inline const void* fillNarrativeMessage(NarrativeMessage* message, void* entry) { return thiscall<const void*, 0x733B10>(message, entry); }
inline void clearNarrativeList(void* list) { thiscall<void, 0x734CE0>(list); }
inline void appendNarrative(void* narrative, void* entry, const NativeString* speaker) { thiscall<void, 0x734870>(narrative, entry, speaker, 0); }       // ? speaker
inline void hideNarrative(void* screen) { thiscall<void, 0x5B5D40>(screen); }
inline void showCountdown(void* screen, uint32_t text) { thiscall<void, 0x5BCA70>(screen, text); }
inline void callNamed(ScriptHost* host, const NativeString* table, const NativeString* function, const void* arguments, int32_t value1, int32_t value2) { thiscall<void, 0x887E50>(host, table, function, arguments, value1, value2); }
inline void copyDeferredCall(DeferredCall* to, const DeferredCall* from) { thiscall<void, 0x887A10>(to, from); }
inline void destroyDeferredCall(DeferredCall* call) { thiscall<void, 0x8876B0>(call); }
inline void runScriptFile(ScriptHost* host, const char* path) { thiscall<void, 0x885110>(host, path); }

// ---- menus, rain, particles
struct MissionMenu { uint8_t unknown00[0x18]; uint32_t groups; };
struct MainMenu { uint8_t unknown00[0x5C]; Ptr32<MissionMenu> missions; };
inline MainMenu* mainMenu() { return global<Ptr32<MainMenu>>(0xE198AC); }
inline uint32_t selectedGroupNumber() { return global<uint32_t>(0xE194D8); }
inline uint32_t selectedMissionNumber() { return global<uint32_t>(0xE194DC); }
inline void destroyMissions(void* missions) { thiscall<void, 0x5C9370>(missions); }
inline void destroyGroups(void* groups) { thiscall<void, 0x5CA520>(groups); }
inline void copyGroup(void* to, const void* from) { thiscall<void, 0x5C9830>(to, from); }
inline void constructScreen(void* screen) { thiscall<void, 0x4F7180>(screen); }
inline void destructScreen(void* screen) { thiscall<void, 0x4F71A0>(screen); }
constexpr uint32_t kObjectivesScreenVtable = 0xCF2D20, kObjectivesScreenVtable8 = 0xCF2D0C;
struct Rain { uint8_t unknown00[0x38]; Ptr32<void> emitter; };
inline void spawnRain(void* emitter, float seconds, const Vec3* position, const Vec3* direction) { thiscall<void, 0x801400>(emitter, seconds, position, direction); }
inline uint32_t& rainIsMade() { return global<uint32_t>(0xF875FC); }
inline Rain* rainMemory() { return ptr<Rain>(0xF875C0); }
inline void constructRain(Rain* rain) { thiscall<void, 0x865B80>(rain); }
inline void destructRainAtExit() { cdecl_<int32_t, 0xBF6FF5>(0xCDEA50); }
inline void clearCurve(void* curve) { thiscall<void, 0xAFFDF0>(curve); }
inline void returnCurve(void* curve) { thiscall<void, 0xB00090>(curve); }
inline void destroyParticleBase(void* definition) { thiscall<void, 0xAFA100>(definition); }
}  // namespace lua_cpp
