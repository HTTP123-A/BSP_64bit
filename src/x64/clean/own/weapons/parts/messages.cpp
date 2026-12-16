// messages.cpp - messages of weapons (built, read, carried out) and what weapons write into a saved game.
#include "../racks/saved_table.h"
#include "../../shared/strings.h"

namespace weapons::parts {
using namespace weapons::racks;
using game::u16;
namespace calls {
using namespace weapons::racks::calls;
constexpr u32 kReadHeader = game::exe::fn::message::readHeader, kReadWord = game::exe::fn::reader::word, kReadBombCreate = game::exe::fn::message::readBombCreate, kReadFloat = game::exe::fn::reader::float32, kReadBits = game::exe::fn::reader::bits, kImpactEffect = game::exe::fn::shot::impactEffect, kLaunchBomb = game::exe::fn::bomb::launch;
constexpr u32 kWriteEntity = game::exe::fn::saved::writeEntity, kWriteFlight = game::exe::fn::saved::writeFlight, kWriteBomb = game::exe::fn::saved::writeBomb, kWriteTurningGun = game::exe::fn::saved::writeTurningGun, kEndWatcher = game::exe::fn::director::destructTargetWatcher, kLoadEntities = game::exe::fn::saved::loadEntities, kLoadNumbers = game::exe::fn::saved::loadNumbers;
constexpr u32 kOwnerWatcherTable = game::exe::vtable::OwnerWatcher, kEntityWatcherTable = game::exe::vtable::EntityWatcher, kTargetWatcherTable = game::exe::vtable::EntityWatcherB;
constexpr u32 kFireTable = game::exe::vtable::FireOnceMessage, kPlaneBombTable = game::exe::vtable::PlaneBombMessage, kTorpedoStockTable = game::exe::vtable::TorpedoStockMessage, kKamikazeTable = game::exe::vtable::KamikazeMessage, kTorpedoPermissionTable = game::exe::vtable::DirectorSettingMessage, kTorpedoOrderTable = game::exe::vtable::TorpedoOrder;
constexpr u32 kPropertyOfEntity = game::exe::fn::entity::property, kLuaByText = game::exe::fn::lua::byText, kLuaByString = game::exe::fn::lua::byString, kLuaPush = game::exe::fn::lua::push, kLuaPushNil = game::exe::fn::lua::pushNil;
}  // namespace calls
namespace {
template <class T> T& at(void* object, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset); }
template <class T> const T& at(const void* object, u32 offset) { return *reinterpret_cast<const T*>(static_cast<const u8*>(object) + offset); }

// ---- messages that go through the session. Each has the common head and then its own words
struct Head { u32 table, isReliable, unknown08[2]; u8 kind, unknown11[7]; u16 unknown18; u8 unknown1A, unknown1B; };
static_assert(sizeof(Head) == 0x1C);
template <class M> M* start(M* message, u32 kind, u32 table) {
    call(calls::kBaseMessage, message, {kind});
    Head& head = message->head;
    head.unknown18 = 0;
    head.unknown1A = 0;
    head.isReliable = 1;
    head.table = table;
    return message;
}
struct FireMessage { Head head; u8 barrel, unknown1D[3]; u16 number; };
FireMessage* newFireMessage(FireMessage* message, u32 number) {
    start(message, 0xAD, calls::kFireTable);
    message->barrel = 0;
    message->number = static_cast<u16>(number);
    return message;
}
struct FlagMessage { Head head; u8 flag, unknown1D[3]; s32 value; u8 isOn; };
FlagMessage* newPlaneBombMessage(FlagMessage* message) {
    start(message, 0xC4, calls::kPlaneBombTable)->flag = 0;
    return message;
}
FlagMessage* newTorpedoStockMessage(FlagMessage* message, s32 torpedoes) {
    start(message, 0x96, calls::kTorpedoStockTable)->flag = 0;
    message->value = torpedoes;
    return message;
}
struct KamikazeMessage { Head head; u16 target, unknown1E; Vec3 towards; };
KamikazeMessage* newKamikazeMessage(KamikazeMessage* message, const Entity* target, const Vec3* towards) {
    start(message, 0x70, calls::kKamikazeTable);
    message->target = at<u16>(target, 0x174);
    message->towards = *towards;
    return message;
}
struct Director { u8 unknown00[0x34]; Ref<Entity> unit; };
void orderTorpedoPermission(const Director* director, u32 allowed) {
    constexpr s32 kTorpedoes = 5, kOwnerAndHost = 7;                      // ? receiver
    Message room;
    auto* message = start(reinterpret_cast<FlagMessage*>(&room), 0x5A, calls::kTorpedoPermissionTable);
    message->flag = 0;
    message->value = kTorpedoes;
    message->isOn = static_cast<u8>(allowed);
    route(director->unit.get(), addressOf(message), kOwnerAndHost);
}

// reading them: from a stream of bits
struct BitStream { u32 unknown00; u32 bits; };
void readByteMessage(FireMessage* message, BitStream* stream) {
    call(calls::kReadHeader, message, {stream});
    call(calls::kReadWord, &stream->bits, {&message->barrel, 8});
}
void readTorpedoMessage(void* message, BitStream* stream) {
    call(calls::kReadBombCreate, message, {stream});
    call(calls::kReadFloat, &stream->bits, {&at<float>(message, 0x120), 0, 1, kNever, 32});
    call(calls::kReadFloat, &stream->bits, {&at<float>(message, 0x124), 0, 1, 100.0f, 12});
    call(calls::kReadBits, &stream->bits, {&at<u16>(message, 0x128), 12});
}

// carrying them out
struct ImpactMessage { Head head; s32 material; s32 strength; Vec3 place, direction; };                                              // ? words
bool bombHandles(const Entity* bomb, const ImpactMessage* message) {
    constexpr u8 kImpact = 0xBA;
    if (message->head.kind != kImpact) return false;
    const Vec3 place = message->place, direction = message->direction;
    callRegisters(calls::kImpactEffect, message->material, at<Ref<ShotClass>>(bomb, 0x314), {message->strength, &place, &direction});
    return true;
}
struct BombFallsMessage { Head head; u32 unknown1C; u16 bomb; };
void bombFalls(Gun* rack, const BombFallsMessage* message) {
    callVirtual(rack, 118, {0, 0.0f, 0.0f});
    auto* bomb = callRegisters<Entity*>(calls::kEntityOfHandle, message->bomb, 0);
    if (bomb) call(calls::kLaunchBomb, bomb, {message});
}
struct LaunchMessage { u8 unknown00[0xC]; s32 step; u8 unknown10[0x10]; u16 squadron, unknown22; float yaw; };
FIELD_AT(LaunchMessage, squadron, 0x20);
constexpr u32 kBeginLaunch = game::exe::fn::catapult::beginLaunch;
void catapultLaunches(Gun* catapult, const LaunchMessage* message) {
    watch(&catapultOf(catapult).squadron, callRegisters<Entity*>(calls::kEntityOfHandle, message->squadron, 0));
    catapultOf(catapult).orderedYaw = message->yaw;
    call(kBeginLaunch, catapult, {message->step});
}
u32 catapultHandles(Gun* catapult, const Head* message) {
    constexpr u8 kPlaneStarts = 0xB4;
    if (message->kind != kPlaneStarts) return call(calls::kGunHandlesMessage, catapult, {message});
    callVirtual(catapult, 124, {message});
    return 1;
}

// ---- one thing hears of the end of another
struct WatcherWithTable { u32 table, links[3]; u8 isActive, unknown11[3]; Ref<Entity> target; };
static_assert(sizeof(WatcherWithTable) == 0x18);
WatcherWithTable* newWatcher(WatcherWithTable* watcher, u32 table, Entity* target) {
    watcher->table = table;
    watcher->links[0] = watcher->links[1] = watcher->links[2] = 0;
    watcher->isActive = 1;
    setRef(watcher->target, target);
    if (target) callRegisters(calls::kWatch, target, watcher);
    return watcher;
}
WatcherWithTable* newEntityWatcher(WatcherWithTable* watcher, Entity* target) { return newWatcher(watcher, calls::kEntityWatcherTable, target); }
WatcherWithTable* copyOwnerWatcher(WatcherWithTable* watcher, const WatcherWithTable* from) { return newWatcher(watcher, calls::kOwnerWatcherTable, from->target.get()); }

// ---- the extra data of a shot of a torpedo tube
struct TorpedoOrder { u32 table; float course, depth; WatcherWithTable target; };
TorpedoOrder* newTorpedoOrder(TorpedoOrder* order, float course, float depth, Entity* target) {
    order->table = calls::kTorpedoOrderTable;
    order->course = course;
    order->depth = depth;
    newWatcher(&order->target, calls::kTargetWatcherTable, target);
    return order;
}

// ---- the archive of a saved game: tables with named values
enum ValueType : u32 { kText = 0, kNumber = 1, kReal = 2, kYesNo = 3, kLink = 4 };
class Writer {                                                            // one table; its end closes it
public:
    Writer(void* archive, const char* key) : archive_(archive) { callVirtual(archive_, 1, {kText, key}); }
    ~Writer() { callVirtual(archive_, 2); }
    Writer(const Writer&) = delete;
    void write(const char* key, float value) { callVirtual(archive_, 3, {kText, key, kReal, value}); }
    void write(const char* key, s32 value) { callVirtual(archive_, 3, {kText, key, kNumber, value}); }
    void write(const char* key, u8 value) { callVirtual(archive_, 3, {kText, key, kYesNo, value}); }
private:
    void* archive_;
};
void readReal(void* archive, const char* key, float& value) { callVirtual(archive, 4, {kText, key, kReal, &value}); }

void writeWatched(void* archive, u32 keyType, u32 key, WatcherWithTable& watcher) {                                                  // the watcher came by value
    callVirtual(archive, 3, {keyType, key, kLink, watcher.target});
    call(calls::kEndWatcher, &watcher);
}
void writeDepthCharge(Entity* charge, void* archive) {
    call(calls::kWriteBomb, charge, {archive});
    Writer out(archive, "_depthCharge");
    out.write("dragvert", at<float>(charge, 0x468));
    out.write("dragside", at<float>(charge, 0x46C));
    out.write("divedepth", at<float>(charge, 0x470));
}
void writeTorpedo(Entity* torpedo, void* archive) {
    constexpr std::pair<const char*, u32> kValues[] = {                   // the depth twice, as the game does
        {"heading", 0x46C}, {"swimdepth", 0x47C}, {"accel", 0x470}, {"dragfront", 0x474}, {"dragside", 0x478}, {"swimdepth", 0x47C}, {"depthsmoothrate", 0x480}, {"waverate", 0x484}};
    call(calls::kWriteBomb, torpedo, {archive});
    Writer out(archive, "_torpedo");
    for (const auto& [key, offset] : kValues) out.write(key, at<float>(torpedo, offset));
}
void writeBullet(Entity* bullet, void* archive) {
    call(calls::kWriteEntity, bullet, {archive});
    callVirtual(archive, 3, {kText, "bulletclass", kNumber, at<s32>(at<Ref<ShotClass>>(bullet, 0x174).get(), 0xC)});
    Writer out(archive, "_bullet");
    Writer base(archive, "_bulletBase");
    call(calls::kWriteFlight, &at<Flight>(bullet, 0x170), {archive});
}
void writeTorpedoOrder(const TorpedoOrder* order, void* archive) {
    callVirtual(archive, 3, {kText, "type", kText, "torpedo"});
    callVirtual(archive, 3, {kText, "heading", kReal, order->course});
    callVirtual(archive, 3, {kText, "swimdepth", kReal, order->depth});
}
void readTorpedoOrder(TorpedoOrder* order, void* archive) {
    readReal(archive, "heading", order->course);
    readReal(archive, "swimdepth", order->depth);
}
void readShellOrder(void* order, void* archive) { readReal(archive, "distErr", at<float>(order, 4)); }
void writeSingleTurningGun(Gun* gun, void* archive) {
    call(calls::kWriteTurningGun, gun, {archive});
    Writer out(archive, "_singleTurningGun");
    out.write("lastFiredBarrel", at<s32>(gun, 0x4D0));
    out.write("singleShot", at<u8>(gun, 0x4D4));
}
void loadTurningGun(Gun* gun) {
    constexpr u32 kLoadGun = game::exe::fn::gun::load;
    call(kLoadGun, gun);
    if (!isFromSavedGame(gun)) return;
    SavedTable saved(gun, "_turningGun");
    saved.readAngle("horzAngle", gun->now.yaw);
    saved.readAngle("vertAngle", gun->now.pitch);
    saved.readAngle("tHorzAngle", gun->wanted.yaw);
    saved.readAngle("tVertAngle", gun->wanted.pitch);
    saved.read("horzRotDir", at<s32>(gun, 0x49C));
}
struct AmmoListener { u32 unknown00; game::String callback; u32 entities[4], kinds[4]; };                                            // of the mission script
void loadAmmoListener(AmmoListener* listener, void* archive) {
    callVirtual(archive, 4, {kText, "callback", kText, &listener->callback});
    callRegisters(calls::kLoadEntities, archive, listener->entities, {kText, "entity"});
    callRegisters(calls::kLoadNumbers, archive, listener->kinds, {kText, "ammoType"});
}

// the script asks a shot: who is your owner?
void propertyOf(const Entity* shot, void* lua, const game::String* name) {
    call(calls::kPropertyOfEntity, shot, {lua, name});
    if (!name->characters || !game::sameName(*name, "owner")) return;
    const Entity* owner = at<Ref<Entity>>(shot, 0x3BC).get();
    if (!owner || !owner->isKindOf(1)) return;
    game::OwnedString id;
    id.appendNumber(static_cast<s32>(at<u16>(owner, 0x174)));
    LuaValue table, entry;
    call(calls::kLuaByText, lua, {&table, "thisTable"});
    call(calls::kLuaByString, &table, {&entry, &id});
    call(calls::kLuaPush, &entry);
}

#define ROW(ADDRESS, NAME, F) {ADDRESS, "weapon_messages", NAME, GAME_MEMBER(F)}
x32::Rep rows[] = {
    ROW(0x6E3940, "newFireMessage", newFireMessage), ROW(0x605270, "newPlaneBombMessage", newPlaneBombMessage), ROW(0x80FE10, "newTorpedoStockMessage", newTorpedoStockMessage),
    ROW(0x80FF30, "newKamikazeMessage", newKamikazeMessage), ROW(0x71E0D0, "orderTorpedoPermission", orderTorpedoPermission), ROW(0x6E3BC0, "readByteMessage", readByteMessage),
    ROW(0x768300, "readTorpedoMessage", readTorpedoMessage), ROW(0x6E09F0, "bombHandles", bombHandles), ROW(0x6E4B60, "bombFalls", bombFalls),
    ROW(0x6ECB50, "catapultLaunches", catapultLaunches), ROW(0x6EC0D0, "catapultHandles", catapultHandles),
    ROW(0x523320, "newEntityWatcher", newEntityWatcher), ROW(0x6E6670, "copyOwnerWatcher", copyOwnerWatcher), ROW(0x7311B0, "newTorpedoOrder", newTorpedoOrder),
    ROW(0x6E6810, "writeWatched", writeWatched), ROW(0x6FCC50, "writeDepthCharge", writeDepthCharge), ROW(0x855D30, "writeTorpedo", writeTorpedo), ROW(0x6E71B0, "writeBullet", writeBullet), ROW(0x7312E0, "writeTorpedoOrder", writeTorpedoOrder),
    ROW(0x731270, "readTorpedoOrder", readTorpedoOrder), ROW(0x730F70, "readShellOrder", readShellOrder), ROW(0x84C640, "writeSingleTurningGun", writeSingleTurningGun),
    ROW(0x85BB50, "loadTurningGun", loadTurningGun), ROW(0x972BE0, "loadAmmoListener", loadAmmoListener), ROW(0x6E2AC0, "propertyOf", propertyOf),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::parts
