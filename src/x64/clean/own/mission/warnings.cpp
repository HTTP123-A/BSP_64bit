// warnings.cpp - spoken reports: making them, leaving out what was just said, and the sound of an air raid.
#include "../shared/owners.h"
#include "warnings.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "objectives.h"

namespace mission {
namespace {
float now() { return game::global<float>(exe::var::gameTime); }
void watch(UnitWatch& link, Unit* unit) {
    if (link.unit.get() == unit) return;
    if (link.unit) game::callRegisters(exe::fn::entity::watchEnds, link.unit.get(), &link);
    setRef(link.unit, unit);
    if (unit) game::callRegisters(exe::fn::entity::watch, unit, &link);
}
class Lock {                                                              // the sound thread uses the lists, too
public:
    explicit Lock(const Warnings* warnings) : section_(warnings->lock.get()) {
        if (!section_) return;
        call(game::global<u32>(kEnter), 0, {section_});
        ++depth();
    }
    ~Lock() {
        if (!section_) return;
        --depth();
        call(game::global<u32>(kLeave), 0, {section_});
    }
    Lock(const Lock&) = delete;
    Lock& operator=(const Lock&) = delete;
private:
    enum Import : u32 { kEnter = ::game::exe::var::imports::enterCriticalSection, kLeave = ::game::exe::var::imports::leaveCriticalSection };           // places in the import table of the game
    s32& depth() { return *reinterpret_cast<s32*>(section_ + 0x18); }     // behind the CRITICAL_SECTION
    u8* section_;
};
template <class T> T* make() { return static_cast<T*>(game::allocate(sizeof(T))); }
}  // namespace

// ---- one warning
Warning* Warning::construct() {
    table = exe::vtable::Warning;
    type.construct();
    clips.construct();
    for (UnitWatch* link : {&speaker, &place, &reporter}) {
        link->table = exe::vtable::EntityWatcherB;
        for (u32& word : link->unknown04) word = 0;
        link->unknown10 = 1;
        link->unit = {};
    }
    state = 0;
    since = now();
    return this;
}
void Warning::destruct() {
    table = exe::vtable::Warning;
    for (UnitWatch* link : {&reporter, &place, &speaker}) call(exe::fn::mission::endLink, link);
    clips.destroy();
    type.destroy();
}
void Warning::wait() {
    state = kWaits;
    since = now();
}
bool Warning::repeats(const Warning* other) const { return other->kind() == kind() && sameName(other->type, type); }
void Warning::addAnyClip() {
    Warnings* all = owners::missionEvents<Ref<Warnings>>().get();
    const OwnedString name(call<const String*>(exe::fn::mission::pickVariant, all, {call(exe::fn::mission::variantsOf, &all->texts, {&type})})->view());
    call(exe::fn::mission::addClip, this, {&name});
}
// small things that sink are not told one by one: planes, squadrons, landing craft and torpedo boats
bool UnitWarning::repeatsKill(const Warning* other) const {
    if (other->kind() != kOfKill) return false;
    const Unit* unit = reinterpret_cast<const Ref<Unit>*>(other + 1)->get();                                                   // ? a kill keeps the unit where others keep the watch
    if (!unit->isA(kSquadron) && !unit->isA(kKind0F) && !(unit->isA(kShip) && call<bool>(exe::fn::mission::isSmallBoat, unit->unitClass.get()))) return false;
    return repeats(other);
}
bool HitWarning::repeatsHit(const Warning* warning) const {
    constexpr float kNear = 5000;
    if (warning->kind() != kind()) return false;
    if (repeats(warning)) return true;
    const auto* other = static_cast<const HitWarning*>(warning);
    if (!isNearby || !other->isNearby || !about.unit || !other->about.unit) return false;
    for (const UnitWatch* link : {&other->about, &about}) if (!link->unit->isPlaceFresh) call(exe::fn::entity::refreshWorld, link->unit.get());
    const Vec3 &a = other->about.unit->place, &b = about.unit->place;
    const float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return kNear > std::sqrt(x * x + y * y + z * z);
}
UnitWarning* UnitWarning::constructExit(Unit* unit, u32 isInside) {
    call(exe::fn::mission::makeUnitWarning, this, {unit, 0});
    table = exe::vtable::ExitWarning;
    about.table = exe::vtable::ExitLink;
    type.assign(std::string_view(x32::gp<char>(exe::var::text::exitzone), 8));
    const auto append = [this](const char* text) {
        const OwnedString suffix(text);
        type.append(suffix.view());
    };
    if ((isInside & 0xFF) == 0) {
        append(x32::gp<char>(exe::var::text::enter));
        if (unit) {
            const Unit* whole = unit->isA(kKind0F) ? reinterpret_cast<const Ref<Unit>*>(reinterpret_cast<const u8*>(unit) + 0x9D4)->get() : unit;                      // the squadron of a plane
            if (addressOf(whole) == owners::playerObject<u32>()) {
                append(x32::gp<char>(exe::var::text::player));
                if (unit->isA(kShip)) append("ship");
            }
        }
    }
    return this;
}
void HitWarning::start() {
    wait();
    Warnings* all = owners::missionEvents<Ref<Warnings>>().get();
    OwnedString name(call<const String*>(exe::fn::mission::pickVariant, all, {call(exe::fn::mission::variantsOf, &all->texts, {&type})})->view());
    call(exe::fn::mission::nameOfUnitVoice, owners::missionEvents<Ref<Warnings>>().get(), {&name, about.unit.get()});
    const auto isNeutral = [this] { constexpr s32 kNeutral = 2; return game::callRegisters<s32>(exe::fn::side::relation, (*owners::game<Ref<Game>>().get()).players[(*owners::game<Ref<Game>>().get()).localPlayer]->side, about.unit.get()) == kNeutral; };
    if (about.unit && isNeutral()) return;
    call(exe::fn::mission::addClip, this, {&name});
}

// ---- texts of the mission scripts
TextWarning* TextWarning::construct(const Vector<String>* texts, Unit* from, Unit* at) {
    Warning::construct();
    names.construct();
    table = exe::vtable::TextWarning;
    for (const String& name : *texts) names.append(name);
    watch(speaker, from);
    watch(place, at);
    return this;
}
void TextWarning::destruct() {
    names.destroy();
    Warning::destruct();
}
void TextWarning::start() {
    wait();
    for (const String& name : names) clips.append({exe::vtable::Clip, call(exe::fn::mission::findVoice, (*owners::game<Ref<Game>>().get()).voiceNames.get(), {&name, 0}), 3});
}

// ---- all of them
bool Warnings::isOpen() const {
    constexpr float kFirstSeconds = 4;                                    // nothing is said while the mission starts
    return !isOff && (*owners::game<Ref<Game>>().get()).hasLocalPlayer() && now() > kFirstSeconds;
}
bool Warnings::knows(const String* wanted) {
    struct Order {
        bool operator()(const NamedTexts& a, const String& b) const { return game::compareNames(a.type, b) < 0; }
        bool operator()(const String& a, const NamedTexts& b) const { return game::compareNames(a, b.type) < 0; }
    };
    return texts.find(*wanted, Order()) != texts.endNode();
}
void Warnings::withdraw(Warning* warning) {
    const Lock lock(this);
    Ref<Warning> item;
    setRef(item, warning);
    if (warning->state == Warning::kWaits) call(exe::fn::mission::takeFromList, &waiting, {&item});
    else if (warning->state == Warning::kSpeaks) call(exe::fn::mission::takeFromList, &speaking, {&item});
    warning->deleteThis();
}
void Warnings::speak(Warning* warning) {
    void* voices = (*owners::view<Ref<Hud>>().get()).voices.get();
    if (warning->place.unit) {
        const Warning::Clip& clip = warning->clips[0];
        call(exe::fn::mission::playVoiceAt, voices, {exe::vtable::Clip, clip.voice, clip.unknown08, warning->place.unit.address});
    } else call(exe::fn::mission::playVoice, voices, {&warning->clips, warning->speaker.unit.address, warning->reporter.unit.address});
    warning->state = Warning::kSpeaks;
    warning->since = now();
    Ref<Warning> item;
    setRef(item, warning);
    call(exe::fn::mission::takeFromList, &waiting, {&item});
    speaking.append(item);
}
void Warnings::cancelAbout(Unit* unit) {
    constexpr float kQuiet = 2;
    for (auto* node = waiting.head->next.get(); node != waiting.head.get();) {
        auto* warning = static_cast<UnitWarning*>(node->value.get());
        if (warning->kind() != Warning::kOfUnit || warning->about.unit.get() != unit) {
            node = node->next.get();
            continue;
        }
        warning->deleteThis();
        node = waiting.erase(node);
    }
    Ref<Unit> key;
    setRef(key, unit);
    *call<float*>(exe::fn::mission::quietUntil, quietUnits, {&key}) = now() + kQuiet;
}
// units with sirens (a list of places on the model) sound them while a known enemy squadron is near
void Warnings::playRaidSounds() {
    constexpr float kNearSquared = 2000.0f * 2000;
    constexpr float kLasting = 2;
    constexpr s32 kKnownEnemy = 1;
    struct Scene { u8 unknown00[0x64]; Ref<UnitLink> siren; u8 unknown68[0x13C - 0x68]; Ref<UnitLink> squadrons; };
    AT(Scene, squadrons, 0x13C);
    const auto& scene = *reinterpret_cast<const Scene*>((*owners::game<Ref<Game>>().get()).world.get());
    const auto freshen = [](Unit* unit) { if (!unit->isPlaceFresh) call(exe::fn::entity::refreshWorld, unit); };
    for (const UnitLink* link = scene.siren.get(); link; link = link->next.get()) {
        Unit* unit = link->unit.get();
        const auto& places = *reinterpret_cast<const Vector<u32>*>(reinterpret_cast<const u8*>(unit) + 0x344);
        if (!unit->isSeen() || places.size() < 2) continue;
        freshen(unit);
        bool isNear = false;
        for (const UnitLink* enemy = scene.squadrons.get(); enemy && !isNear; enemy = enemy->next.get()) {
            const Unit* squadron = enemy->unit.get();
            if (!squadron->isSeen() || squadron->side == unit->side || game::callRegisters<s32>(exe::fn::side::relation, unit->side, squadron) != kKnownEnemy) continue;
            Unit* leader = reinterpret_cast<const Squadron*>(squadron)->planes[0].get();
            freshen(leader);
            const double x = unit->place.x - leader->place.x, y = unit->place.y - leader->place.y, z = unit->place.z - leader->place.z;
            isNear = kNearSquared > static_cast<float>(x * x + y * y + z * z);
        }
        Ref<Unit> key;
        setRef(key, unit);
        auto* sound = call<RaidSound*>(exe::fn::mission::raidSoundOf, raidSounds, {&key});
        if (isNear) {
            call(exe::fn::mission::startRaidSound, this, {sound, unit});
            sound->until = now() + kLasting;
        } else if (now() > sound->until && sound->effect) {
            game::CountedObject* effect = sound->effect.get();
            call(exe::fn::pointEffect::stopAllParts, effect);
            reinterpret_cast<u8*>(effect)[9] = 1;                         // ? ends when the last sound is over
            if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&effect->users)) == 0) callVirtual(effect, 0);
            sound->effect = {};
        }
    }
}
void Warnings::reportText(const Vector<String>* names) {
    if (!isOpen()) return;
    const Lock lock(this);
    auto* warning = static_cast<Warning*>(game::allocate(sizeof(Warning)));
    call(exe::fn::mission::makeTextWarning, warning, {names->first.address});
    report(warning);
}
void Warnings::reportTexts(const Vector<String>* names, Unit* speaker, Unit* place) {
    if (!isOpen()) return;
    hasScriptText = 1;
    if (!names->isEmpty()) report(make<TextWarning>()->construct(names, speaker, place));
}
void Warnings::reportOrder(Unit* unit, s32 kind) {
    const Lock lock(this);
    Ref<Unit> key;
    setRef(key, unit);
    if (!isOpen() || !unit->isSeen() || *call<const u8*>(exe::fn::role::toBeShown, mutedUnits, {&key})) return;
    if (unit->side != (*owners::game<Ref<Game>>().get()).players[(*owners::game<Ref<Game>>().get()).localPlayer]->side) return;
    auto* warning = make<UnitWarning>();
    call(exe::fn::mission::makeConfirmWarning, warning, {unit, kind});
    report(warning);
}
static Warning* constructPowerup(Warning* warning, const String* name) {
    warning->construct();
    warning->table = exe::vtable::PowerupWarning;
    warning->type.assign("powerup" + std::string(name->view()) + ((*owners::game<Ref<Game>>().get()).sessionMode != kAlone ? "multi" : ""));
    return warning;
}
static Warning* constructNewUnit(Warning* warning) {
    warning->construct();
    warning->table = exe::vtable::NewUnitWarning;
    warning->type.assign("newunit");
    return warning;
}
void Warnings::reportPowerup(s32 player, const String* name) {
    const Lock lock(this);
    if (isOpen() && player == (*owners::game<Ref<Game>>().get()).localPlayer) report(constructPowerup(make<Warning>(), name));
}
// ---- listeners: functions of the mission scripts that wait for an event
void Warnings::removeListener(const String* channel, const String* name) {
    const Lock lock(this);
    auto* listeners = call<Tree<NamedListener>*>(exe::fn::mission::listenersOf, channels, {channel});
    struct Order {
        bool operator()(const NamedListener& a, const String& b) const { return game::compareNames(a.name, b) < 0; }
        bool operator()(const String& a, const NamedListener& b) const { return game::compareNames(a, b.name) < 0; }
    };
    auto* node = listeners->find(*name, Order());
    if (node == listeners->endNode()) return;                             // the game went on with a wild pointer
    if (Listener* listener = node->value.listener.get()) callVirtual(listener, 0, {1});
    node->value.listener = {};
    listeners->erase(node);
}

namespace {
// all listeners that the event fits to; their names are the functions that are called
void collect(const Tree<NamedListener>* listeners, const void* event, Vector<String>* functions) {
    constexpr int kFitsSlot = 3;
    for (const NamedListener& item : *listeners) if (callVirtual<bool>(item.listener.get(), kFitsSlot, {event})) functions->append(item.listener->name);
}
EventText* constructEventText(EventText* event, u32 length, u32 characters) {                                                  // a String by value
    String text;
    text.length = length;
    text.characters.address = characters;
    event->table = exe::vtable::EventText;
    event->text.construct(text.view());
    text.destroy();
    return event;
}
void destructEventText(EventText* event) {
    event->text.destroy();
    event->table = exe::vtable::Event;
}
void reportPowerup(Warnings* all, s32 player, u32, const String* name) { all->reportPowerup(player, name); }
void reportText(Warnings* all, const Vector<String>* names, u32, u32) { all->reportText(names); }
void startWarning(Warning* warning) {
    warning->wait();
    warning->addAnyClip();
}

x32::Rep rows[] = {
    {0x973A90, "mission_warnings", "Warning::construct", GAME_METHOD(&Warning::construct)},
    {0x96F170, "mission_warnings", "Warning::destruct", GAME_METHOD(&Warning::destruct)},
    {0x96AA00, "mission_warnings", "Warning::wait", GAME_METHOD(&Warning::wait)},
    {0x96AA40, "mission_warnings", "Warning::repeats", GAME_METHOD(&Warning::repeats)},
    {0x96AC60, "mission_warnings", "UnitWarning::repeatsKill", GAME_METHOD(&UnitWarning::repeatsKill)},
    {0x96ADB0, "mission_warnings", "HitWarning::repeatsHit", GAME_METHOD(&HitWarning::repeatsHit)},
    {0x975340, "mission_warnings", "UnitWarning::constructExit", GAME_METHOD(&UnitWarning::constructExit)},
    {0x9758E0, "mission_warnings", "constructPowerup", GAME_MEMBER(constructPowerup)},
    {0x9756A0, "mission_warnings", "constructNewUnit", GAME_MEMBER(constructNewUnit)},
    {0x97FA90, "mission_warnings", "HitWarning::start", GAME_METHOD(&HitWarning::start)},
    {0x97FCB0, "mission_warnings", "startConfirm", GAME_MEMBER(startWarning)},
    {0x97FD90, "mission_warnings", "startNewUnit", GAME_MEMBER(startWarning)},
    {0x9795B0, "mission_warnings", "TextWarning::construct", GAME_METHOD(&TextWarning::construct)},
    {0x9762A0, "mission_warnings", "TextWarning::destruct", GAME_METHOD(&TextWarning::destruct)},
    {0x976DB0, "mission_warnings", "TextWarning::start", GAME_METHOD(&TextWarning::start)},
    {0x96DBB0, "mission_warnings", "Warnings::knows", GAME_METHOD(&Warnings::knows)},
    {0x96CE70, "mission_warnings", "Warnings::withdraw", GAME_METHOD(&Warnings::withdraw)},
    {0x974070, "mission_warnings", "Warnings::speak", GAME_METHOD(&Warnings::speak)},
    {0x976F10, "mission_warnings", "Warnings::cancelAbout", GAME_METHOD(&Warnings::cancelAbout)},
    {0x977990, "mission_warnings", "Warnings::playRaidSounds", GAME_METHOD(&Warnings::playRaidSounds)},
    {0x979670, "mission_warnings", "Warnings::reportTexts", GAME_METHOD(&Warnings::reportTexts)},
    {0x977BA0, "mission_warnings", "Warnings::reportOrder", GAME_METHOD(&Warnings::reportOrder)},
    {0x9789A0, "mission_warnings", "reportPowerup", GAME_MEMBER(reportPowerup)},
    {0x976CB0, "mission_warnings", "reportText", GAME_MEMBER(reportText)},
    {0x980D30, "mission_warnings", "Warnings::removeListener", GAME_METHOD(&Warnings::removeListener)},
    {0x97B8C0, "mission_warnings", "collect", GAME_STDCALL(collect)},
    {0x96DC00, "mission_warnings", "constructEventText", GAME_MEMBER(constructEventText)},
    {0x96DCB0, "mission_warnings", "destructEventText", GAME_MEMBER(destructEventText)},
};
extern "C" const x32::Fn k3a_0096CE70 = GAME_METHOD(&Warnings::withdraw); extern "C" void k3_0096CE70(x32::Cpu& c) { k3a_0096CE70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096DC00 = GAME_MEMBER(constructEventText); extern "C" void k3_0096DC00(x32::Cpu& c) { k3a_0096DC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096F170 = GAME_METHOD(&Warning::destruct); extern "C" void k3_0096F170(x32::Cpu& c) { k3a_0096F170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00976CB0 = GAME_MEMBER(reportText); extern "C" void k3_00976CB0(x32::Cpu& c) { k3a_00976CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00977BA0 = GAME_METHOD(&Warnings::reportOrder); extern "C" void k3_00977BA0(x32::Cpu& c) { k3a_00977BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009789A0 = GAME_MEMBER(reportPowerup); extern "C" void k3_009789A0(x32::Cpu& c) { k3a_009789A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00973A90 = GAME_METHOD(&Warning::construct); extern "C" void k3_00973A90(x32::Cpu& c) { k3a_00973A90(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace mission
