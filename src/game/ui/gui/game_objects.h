// game_objects.h - the big objects of the game as menus and HUD see them: what stands in the world, the Game object, the sets of screens.
// Names marked (guess) come from use only.
#pragma once
#include "gui_types.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer

namespace gui {

struct Matrix4 { float m[16]; };
struct Unit;

// what every object placed in the world has
struct Entity {
    uint32_t vtable;                     // +0
    uint8_t unknown004[0x38];
    Ptr32<Entity> parent;                // +3C: the pose is relative to it
    uint8_t unknown040[0x4];
    Ptr32<Entity> nextSibling;           // +44
    Ptr32<Entity> firstChild;            // +48
    uint8_t unknown04C[0x8];
    int32_t side;                        // +54: 0, 1 or 2 = neutral
    uint8_t unknown058[0x4];
    uint8_t exists;                      // +5C: these four are always tested together (isActive)
    uint8_t gone;                        // +5D
    uint8_t isRemoved;                   // +5E
    uint8_t unknown05F[0x1];
    uint8_t gone60;                      // +60
    uint8_t isInMovie;                   // +61
    uint8_t mustNotMove;                 // +62: (guess: the DontMove action)
    uint8_t unknown063[0x1];
    float fieldOfView;                   // +64: degrees, 0 = none set (guess: the FOV action)
    uint8_t isHidden;                    // +68: (guess: the HideEntity action)
    uint8_t unknown069[0xB];
    Matrix4 localPose;                   // +74
    uint8_t unknown0B4[0x14];
    uint8_t poseIsFresh;                 // +C8: the world matrix is up to date
    uint8_t unknown0C9[0x3];
    float worldAxes[12];                 // +CC: the first three rows of the world matrix
    Vec3 worldPosition;                  // +FC: its fourth row
    float worldLast;                     // +108
    uint8_t flag10C;                     // +10C: cleared when the world matrix is made anew
    uint8_t unknown10D[0x3];
    Matrix4& world() { return *reinterpret_cast<Matrix4*>(worldAxes); }
};
static_assert(offsetof(Entity, parent) == 0x3C && offsetof(Entity, nextSibling) == 0x44 && offsetof(Entity, firstChild) == 0x48);
static_assert(offsetof(Entity, side) == 0x54 && offsetof(Entity, exists) == 0x5C && offsetof(Entity, gone) == 0x5D);
static_assert(offsetof(Entity, isRemoved) == 0x5E && offsetof(Entity, gone60) == 0x60 && offsetof(Entity, isInMovie) == 0x61);
static_assert(offsetof(Entity, mustNotMove) == 0x62 && offsetof(Entity, fieldOfView) == 0x64 && offsetof(Entity, isHidden) == 0x68);
static_assert(offsetof(Entity, localPose) == 0x74 && offsetof(Entity, poseIsFresh) == 0xC8 && offsetof(Entity, worldAxes) == 0xCC);
static_assert(offsetof(Entity, worldPosition) == 0xFC && offsetof(Entity, worldLast) == 0x108 && offsetof(Entity, flag10C) == 0x10C);
static_assert(sizeof(Entity) == 0x110);
inline bool isKind(const void* entity, int32_t kind) { return vcall<bool, 0x5C>(entity, kind); }
inline bool isActive(const Entity* e) { return e->exists != 0 && e->gone == 0 && e->gone60 == 0 && e->isRemoved == 0; }
inline void refreshWorldPose(const Entity* entity) {
    if (entity->poseIsFresh == 0) game::entityPoseRefreshWorld(entity);
}
inline const Vec3& worldPosition(const Entity* entity) {
    refreshWorldPose(entity);
    return entity->worldPosition;
}
// numbers the game's classes answer to; names from use
enum Kind : int32_t {
    kKind4 = 4, kVehicle = 5, kShip = 6, kDestroyer = 7, kSubmarine = 8, kKind9 = 9, kPlane = 0xF, kTorpedoBomber = 0x17, kSquadron = 0x18, kAirfieldGroup = 0x1A, kFormation = 0x1B,
    kLandFort = 0x1C, kGun = 0x20, kOtherVehicle = 0x35, kAirfield = 0x45, kKind46 = 0x46
};

struct VehicleClass {
    uint32_t vtable;                     // +0
    uint8_t unknown004[0x50];
    Ptr32<char> name;                    // +54
    uint8_t unknown058[0x18];
    int32_t id;                          // +70
    uint8_t unknown074[0x34];
    float width;                         // +A8: (guess)
    uint8_t unknown0AC[0x24];
    uint8_t hasDepthCharges;             // +D0: (guess)
    uint8_t unknown0D1[0x3];
    uint32_t picture;                    // +D4
    uint8_t unknown0D8[0x6C];
    uint8_t isOhka;                      // +144: (guess)
    uint8_t unknown145[0x6C3];
    uint8_t flag808;                     // +808
    uint8_t flag809;                     // +809
    uint8_t unknown80A[0xE];
    uint8_t flag818;                     // +818
    uint8_t unknown819[0x1];
    uint8_t flag81A;                     // +81A
    uint8_t unknown81B[0x11];
    uint8_t flag82C;                     // +82C
};
static_assert(offsetof(VehicleClass, name) == 0x54 && offsetof(VehicleClass, id) == 0x70 && offsetof(VehicleClass, width) == 0xA8);
static_assert(offsetof(VehicleClass, hasDepthCharges) == 0xD0 && offsetof(VehicleClass, picture) == 0xD4 && offsetof(VehicleClass, isOhka) == 0x144);
static_assert(offsetof(VehicleClass, flag808) == 0x808 && offsetof(VehicleClass, flag809) == 0x809 && offsetof(VehicleClass, flag818) == 0x818);
static_assert(offsetof(VehicleClass, flag81A) == 0x81A && offsetof(VehicleClass, flag82C) == 0x82C);
inline bool isClassKind(const VehicleClass* vehicleClass, int32_t kind) { return vcall<bool, 0x18>(vehicleClass, kind); }

// std::list: a ring of nodes through a head
template <class T> struct ListNode {
    Ptr32<ListNode> next, prev;
    T value;
};
template <class T> struct List {
    uint32_t proxy;
    Ptr32<ListNode<T>> head;
    uint32_t size;
};
template <class T> struct ListIterator {
    Ptr32<List<T>> list;
    Ptr32<ListNode<T>> node;
};
struct UnitGroup {
    uint8_t unknown000[0x4F8];
    int32_t memberCount;
};
static_assert(offsetof(UnitGroup, memberCount) == 0x4F8);
struct UnitActivity {                // what a unit is doing; names guessed
    uint8_t unknown00[0x58];
    Ptr32<Ptr32<void>> entries;      // +58
    int32_t entryCount;              // +5C
};
static_assert(offsetof(UnitActivity, entries) == 0x58 && offsetof(UnitActivity, entryCount) == 0x5C);
struct UnitRecon {                   // what one side knows of a unit
    uint8_t unknown00[4];
    int32_t level;
    int32_t forcedLevel;
    uint8_t unknown0C[4];
    uint8_t levelForced;             // +10
    uint8_t unknown11[0x23];
};
static_assert(sizeof(UnitRecon) == 0x34);
struct StockRow { uint32_t unknown00; Ptr32<VehicleClass> vehicleClass; uint32_t count; uint8_t unknown0C[0x14]; };   // what a site has of one class
static_assert(sizeof(StockRow) == 0x20);
using StockVector = Vector<StockRow>;
using UnitVector = Vector<Ptr32<Unit>>;

// units, sites and guns; a field behind +370 exists only for the kind named
struct Unit : Entity {
    uint8_t unknown110[0x60];
    uint32_t classObject;                // +170: an object of its own; its first virtual function gives the number of the class
    uint16_t id;                         // +174
    uint8_t unknown176[0x12];
    int32_t ownerSlot;                   // +188: player slot that may control the unit, 9 = everybody
    uint8_t unknown18C[0x20];
    int32_t helmSlot;                    // +1AC: 8 = nobody
    uint8_t unknown1B0[0x4];
    int32_t partySlot;                   // +1B4: 8 = nobody
    uint8_t unknown1B8[0x30];
    UnitRecon recon[3];                  // +1E8: by side
    uint8_t movedGroup[4];               // +284: the unit group lives in units::RoleState::group: groupOf()
    uint8_t unknown288[0x4];
    uint8_t unknown28C[0x68];            // +28C: the spawn request lives in units::RoleState
    uint8_t movedVisibility[4];          // +2F4: 0 = hidden, 1 = seen: lives in units::RoleState::visibility
    uint8_t unknown2F8[0x50];
    Ptr32<void> squadronOrders;          // +348
    uint8_t unknown34C[0x20];
    float fullHealth;                    // +36C: what the damage under way is divided by (not proven)
    float health;                        // +370
    uint8_t unknown374[0x5];
    uint8_t flag379;                     // +379: squadron: closes the rows of the unit list by itself
    uint8_t unknown37A[0x1A];
    UnitVector members;                  // +394: kind 1Ah, made of several units
    uint8_t unknown3A4[0x28];
    int32_t planeCount;                  // +3CC: squadron
    Ptr32<Unit> planes[5];               // +3D0: squadron: [0] = the leader, the member that stands for it
    uint8_t unknown3E4[0xB4];
    float shellSpeed;                    // +498: gun: passed to the intercept solution
    float rangeSquared;                  // +49C: gun
    uint8_t unknown4A0[0x98];
    Ptr32<VehicleClass> vehicleClass;    // +538
    uint8_t unknown53C[0x18C];
    uint8_t integratedControls;          // +6C8: ship steered from the integrated controls
    uint8_t unknown6C9[0x6F];
    Ptr32<void> shipOrders;              // +738
    uint8_t unknown73C[0xC];
    uint8_t flag748;                     // +748
    uint8_t unknown749[0x27];
    StockVector stock;                   // +770: site
    uint8_t unknown780[0x44];
    int32_t markerRange;                 // +7C4: its marker shows when the controlled unit is nearer; capture points: their radius
    uint8_t unknown7C8[0x1B8];
    float rudderOrder;                   // +980
    float throttleOrder;                 // +984
    uint8_t unknown988[0x4C];
    Ptr32<Unit> squadron;                // +9D4: of a plane
    uint8_t unknown9D8[0xD];
    uint8_t engineDamaged;               // +9E5
    uint8_t unknown9E6[0x3A];
    uint8_t damageControl[0x24];         // +A20
    int32_t damageControlOrder;          // +A44: 3 and 4 weigh the two kinds of damage differently
    uint8_t unknownA48[0x1DC];
    uint8_t hasMachineGun;               // +C24: plane (not proven)
    uint8_t unknownC25[0x2F];
    uint32_t equipment;                  // +C54: plane
    uint8_t unknownC58[0x19C];
    Ptr32<UnitActivity> activity;        // +DF4
    uint8_t unknownDF8[0x219];
    uint8_t inShallowWater;              // +1011
    uint8_t unknown1012[0x11E];
    int32_t value1130;                   // +1130: not 0: the player does not take the helm
    uint8_t unknown1134[0x9C];
    uint32_t carrierOffers;              // +11D0: kind 9
    uint8_t unknown11D4[0x58];
    int32_t depthOrder;                  // +122C: submarine, 2 = periscope depth
    uint8_t unknown1230[0x4C];
    float oxygen;                        // +127C: submarine, 0..1
    Unit* leader() const { return planes[0]; }
    Unit* plane(int32_t i) const { return static_cast<uint32_t>(i) <= 4 ? static_cast<Unit*>(planes[i]) : nullptr; }
};
inline UnitGroup* groupOf(const Unit* unit) { return reinterpret_cast<UnitGroup*>(static_cast<uintptr_t>(::units::roleOf(unit).group)); }   // its unit group (formation), 0 = none
static_assert(offsetof(Unit, classObject) == 0x170 && offsetof(Unit, id) == 0x174 && offsetof(Unit, ownerSlot) == 0x188);
static_assert(offsetof(Unit, helmSlot) == 0x1AC && offsetof(Unit, partySlot) == 0x1B4 && offsetof(Unit, recon) == 0x1E8);
static_assert(offsetof(Unit, movedGroup) == 0x284 && offsetof(Unit, movedVisibility) == 0x2F4);
static_assert(offsetof(Unit, squadronOrders) == 0x348 && offsetof(Unit, fullHealth) == 0x36C && offsetof(Unit, health) == 0x370);
static_assert(offsetof(Unit, flag379) == 0x379 && offsetof(Unit, members) == 0x394 && offsetof(Unit, planeCount) == 0x3CC);
static_assert(offsetof(Unit, planes) == 0x3D0 && offsetof(Unit, shellSpeed) == 0x498 && offsetof(Unit, rangeSquared) == 0x49C);
static_assert(offsetof(Unit, vehicleClass) == 0x538 && offsetof(Unit, integratedControls) == 0x6C8 && offsetof(Unit, shipOrders) == 0x738);
static_assert(offsetof(Unit, flag748) == 0x748 && offsetof(Unit, stock) == 0x770 && offsetof(Unit, markerRange) == 0x7C4);
static_assert(offsetof(Unit, rudderOrder) == 0x980 && offsetof(Unit, throttleOrder) == 0x984 && offsetof(Unit, squadron) == 0x9D4);
static_assert(offsetof(Unit, engineDamaged) == 0x9E5 && offsetof(Unit, damageControl) == 0xA20 && offsetof(Unit, damageControlOrder) == 0xA44);
static_assert(offsetof(Unit, hasMachineGun) == 0xC24 && offsetof(Unit, equipment) == 0xC54 && offsetof(Unit, activity) == 0xDF4);
static_assert(offsetof(Unit, inShallowWater) == 0x1011 && offsetof(Unit, value1130) == 0x1130 && offsetof(Unit, carrierOffers) == 0x11D0);
static_assert(offsetof(Unit, depthOrder) == 0x122C && offsetof(Unit, oxygen) == 0x127C);

struct HangarRow { Ptr32<VehicleClass> vehicleClass; uint32_t count; };
struct Hangar {                      // the planes of an airfield or a carrier
    uint8_t unknown00[0x40];
    List<HangarRow> rows;            // +40
};
struct Airfield { uint8_t unknown000[0x72C]; Hangar hangar; };       // the unit seen as one of its kind
struct Carrier { uint8_t unknown000[0x1188]; Hangar hangar; };
static_assert(offsetof(Hangar, rows) == 0x40 && offsetof(Airfield, hangar) == 0x72C && offsetof(Carrier, hangar) == 0x1188);
inline const Hangar* hangarOf(const Unit* base) {
    return isKind(base, kAirfield) ? &static_cast<const Airfield*>(static_cast<const void*>(base))->hangar : &static_cast<const Carrier*>(static_cast<const void*>(base))->hangar;
}

struct EntityNode {                  // std::list without the way back
    uint32_t unknown00;
    Ptr32<EntityNode> next;
    Ptr32<Unit> unit;
};
struct UnitChain { int32_t count; Ptr32<EntityNode> first; };
// the mission under way: the lists of the world by class
struct World {
    uint8_t unknown000[0x28];
    Ptr32<EntityNode> everything;        // +28
    uint8_t unknown02C[0x2C];
    Ptr32<EntityNode> commandUnits;      // +58
    uint8_t unknown05C[0x110];
    Ptr32<EntityNode> rangeMarkedUnits;  // +16C: capture points: shown on the HUD when near
    uint8_t unknown170[0xF28];
    uint32_t missionId;                  // +1098
};
static_assert(offsetof(World, everything) == 0x28 && offsetof(World, commandUnits) == 0x58 && offsetof(World, rangeMarkedUnits) == 0x16C);
static_assert(offsetof(World, missionId) == 0x1098);
struct Player {
    uint8_t unknown000[0x8];
    uint8_t present;                     // +8
    uint8_t computer;                    // +9: (guess)
    uint8_t leadsForComputer;            // +A: the slot the AI of a side runs on (guess)
    uint8_t unknown00B[0x3];
    uint8_t flag0E;                      // +E
    uint8_t unknown00F[0xA];
    uint8_t flag19;                      // +19
    uint8_t unknown01A[0x1];
    uint8_t flag1B;                      // +1B
    uint8_t unknown01C[0xC];
    int32_t side;                        // +28
};
static_assert(offsetof(Player, present) == 0x8 && offsetof(Player, computer) == 0x9 && offsetof(Player, leadsForComputer) == 0xA);
static_assert(offsetof(Player, flag0E) == 0xE && offsetof(Player, flag19) == 0x19 && offsetof(Player, flag1B) == 0x1B);
static_assert(offsetof(Player, side) == 0x28);
struct CameraNode : SceneNode {
    uint8_t unknown13C[0x88];
    float fieldOfView;               // +1C4
    uint8_t unknown1C8[0xC];
    float nearPlane;                 // +1D4
};
static_assert(offsetof(CameraNode, fieldOfView) == 0x1C4 && offsetof(CameraNode, nearPlane) == 0x1D4);
struct Session {
    uint8_t unknown000[0xF4];
    int32_t role;                        // +F4: 0 = no session, 1 = host (guess)
    uint8_t unknown0F8[0x90];
    Ptr32<void> transport;               // +188
    Ptr32<void> fallbackTransport;       // +18C
};
static_assert(offsetof(Session, role) == 0xF4 && offsetof(Session, transport) == 0x188 && offsetof(Session, fallbackTransport) == 0x18C);
struct Dialogue {                    // the spoken messages
    uint8_t unknown00[0x24];
    uint32_t playing24;
    uint8_t unknown28[8];
    float usualPause;                // +30
    uint32_t playing34;
};
static_assert(offsetof(Dialogue, usualPause) == 0x30 && offsetof(Dialogue, playing34) == 0x34);
struct Profile {
    uint8_t unknown00[0x48];
    uint32_t userLow, userHigh;      // +48: number of the player at Live
};
static_assert(offsetof(Profile, userLow) == 0x48);
struct Storage {                     // where the profiles are kept
    uint32_t vtable, unknown04;
    int32_t result;                  // +8: not 0 = the last job failed (guess)
    uint8_t unknown0C[0x15];
    uint8_t isReady;                 // +21
};
static_assert(offsetof(Storage, isReady) == 0x21);
struct Game {
    uint8_t unknown000[0x3C];
    uint32_t inputConfiguration;         // +3C: first word of an object
    uint8_t unknown040[0x594];
    int32_t state;                       // +5D4
    uint8_t unknown5D8[0x24];
    Ptr32<World> mission;                // +5FC
    uint8_t unknown600[0x14];
    uint32_t gameMode;                   // +614: (guess)
    uint8_t unknown618[0x4];
    uint8_t oneSlotAlways;               // +61C: (guess)
    uint8_t unknown61D[0x2];
    uint8_t hudOff;                      // +61F: not 0: the HUD stands still
    uint8_t hudOff620;                   // +620
    uint8_t unknown621[0x3];
    uint32_t value624;                   // +624
    uint8_t unknown628[0xC];
    uint8_t flag634;                     // +634
    uint8_t unknown635[0x13];
    int32_t siteRevision;                // +648: the support manager refreshes when it changes
    float clock;                         // +64C: time of the menus
    Profile profile;                     // +650
    uint8_t unknown6A0[0x122C];
    Ptr32<Player> players[8];            // +18CC
    int32_t localPlayer;                 // +18EC
    uint8_t unknown18F0[0x84];
    Ptr32<EntityNode> units;             // +1974
    uint8_t unknown1978[0x40];
    UnitChain allUnits;                  // +19B8
    uint8_t unknown19C0[0x4];
    uint8_t flag19C4;                    // +19C4: not 0: the helm is given back
    uint8_t unknown19C5[0x7];
    Ptr32<World> world;                  // +19CC
    uint8_t unknown19D0[0x2C];
    Ptr32<CameraNode> cameraNode;        // +19FC
    uint8_t unknown1A00[0x8];
    Ptr32<void> scriptHost;              // +1A08
    uint32_t lua;                        // +1A0C: first word of the owner of the Lua state
    uint8_t unknown1A10[0x4C4];
    Ptr32<Entity> viewer;                // +1ED4: what the picture is seen from
    uint8_t unknown1ED8[0x18];
    Session session;                     // +1EF0
    uint8_t unknown2080[0x10C];
    uint8_t paused;                      // +218C
    uint8_t unknown218D[0x17];
    uint32_t objectives[8];              // +21A4: object of every slot that keeps the objectives ("SzurkeNyil", Hungarian: grey arrow)
    uint8_t unknown21C4[0x20];
    Ptr32<Dialogue> dialogue;            // +21E4
    Ptr32<void> subtitles;               // +21E8
    float frameTime;                     // +21EC
    float stepTime;                      // +21F0: length of this step of the game
    uint8_t unknown21F4[0xE8];
    uint8_t presenceDirty;               // +22DC
};
static_assert(offsetof(Game, inputConfiguration) == 0x3C && offsetof(Game, state) == 0x5D4 && offsetof(Game, mission) == 0x5FC);
static_assert(offsetof(Game, gameMode) == 0x614 && offsetof(Game, oneSlotAlways) == 0x61C && offsetof(Game, hudOff) == 0x61F);
static_assert(offsetof(Game, hudOff620) == 0x620 && offsetof(Game, value624) == 0x624 && offsetof(Game, flag634) == 0x634);
static_assert(offsetof(Game, siteRevision) == 0x648 && offsetof(Game, clock) == 0x64C && offsetof(Game, profile) == 0x650);
static_assert(offsetof(Game, players) == 0x18CC && offsetof(Game, localPlayer) == 0x18EC && offsetof(Game, units) == 0x1974);
static_assert(offsetof(Game, allUnits) == 0x19B8 && offsetof(Game, flag19C4) == 0x19C4 && offsetof(Game, world) == 0x19CC);
static_assert(offsetof(Game, cameraNode) == 0x19FC && offsetof(Game, scriptHost) == 0x1A08 && offsetof(Game, lua) == 0x1A0C);
static_assert(offsetof(Game, viewer) == 0x1ED4 && offsetof(Game, session) == 0x1EF0 && offsetof(Game, paused) == 0x218C);
static_assert(offsetof(Game, objectives) == 0x21A4 && offsetof(Game, dialogue) == 0x21E4 && offsetof(Game, subtitles) == 0x21E8);
static_assert(offsetof(Game, frameTime) == 0x21EC && offsetof(Game, stepTime) == 0x21F0 && offsetof(Game, presenceDirty) == 0x22DC);
inline Game* theGame() { return global<Ptr32<Game>>(game::kGame); }
inline Unit* controlledUnit() { return global<Ptr32<Unit>>(game::kControlledUnit); }
inline int32_t localSide() { return theGame()->players[theGame()->localPlayer]->side; }
inline Profile* playerProfile() { return &theGame()->profile; }
inline Storage* theStorage() { return global<Ptr32<Storage>>(game::kStorage); }
inline int32_t gameMode() { return game::gameGetEffectiveGameMode<int32_t>(theGame()); }

// ---------------------------------------------------------------- screens
struct Screen {
    uint32_t vtable;
    uint8_t active;                  // open, or asked to open
    uint8_t shown;
    uint8_t unknown06[2];
};
static_assert(sizeof(Screen) == 8);
// the screen of one gun or turret
struct GunnerScreen : Screen {
    uint8_t unknown008[0x18];
    Ptr32<Unit> unit;                    // +20
};
static_assert(offsetof(GunnerScreen, unit) == 0x20);
// the ship's weapon selector
struct WeaponScreen : Screen {
    uint8_t unknown008[0x3C];
    uint32_t weapon;                     // +44
};
static_assert(offsetof(WeaponScreen, weapon) == 0x44);
struct PlaneScreen : Screen {
    uint8_t unknown008[0xB5];
    uint8_t payloadSelected;             // +BD
};
static_assert(offsetof(PlaneScreen, payloadSelected) == 0xBD);
struct SupportTemplates : Screen {
    uint8_t unknown008[0x1D0];
    Ptr32<GuiWidget> unitIcon;           // +1D8
};
static_assert(offsetof(SupportTemplates, unitIcon) == 0x1D8);
// the screen that finds the unit under the pointer
struct UnitPickScreen : Screen {
    uint8_t unknown008[0x14];
    uint32_t candidates;                 // +1C: (guess)
    uint8_t unknown020[0x2C];
    Ptr32<Unit> pickedUnit;              // +4C
};
static_assert(offsetof(UnitPickScreen, candidates) == 0x1C && offsetof(UnitPickScreen, pickedUnit) == 0x4C);
struct HintWindow : Screen {
    uint8_t unknown008[0x74];
    float secondsPerLetter;              // +7C
    float secondsMore;                   // +80
};
static_assert(offsetof(HintWindow, secondsPerLetter) == 0x7C && offsetof(HintWindow, secondsMore) == 0x80);
struct CoveringScreen : Screen {
    uint8_t unknown008[0x68];
    uint8_t coversCounters;              // +70: (guess)
};
static_assert(offsetof(CoveringScreen, coversCounters) == 0x70);
struct ClassScreen : Screen {
    uint8_t isRunning;                   // +8: (guess)
};
static_assert(offsetof(ClassScreen, isRunning) == 0x8);
// the screens of a running mission
struct InGameScreens {
    uint8_t unknown000[4];
    uint32_t request04;                  // +4: the four words say whether another interface is on its way (not proven)
    uint8_t unknown008[0x14];
    uint32_t request1C;                  // +1C
    uint32_t request20;                  // +20
    uint8_t unknown024[0x14];
    uint32_t request38;                  // +38
    uint8_t unknown03C[0x4];
    Ptr32<UnitPickScreen> screen40;      // +40
    uint8_t unknown044[0x4];
    Ptr32<Screen> markers;               // +48
    uint8_t unknown04C[0x4];
    Ptr32<WeaponScreen> weapons;         // +50
    Ptr32<Screen> units;                 // +54
    Ptr32<Screen> map;                   // +58
    uint8_t unknown05C[0x4];
    Ptr32<CoveringScreen> screen60;      // +60
    uint8_t unknown064[0x4];
    Ptr32<ClassScreen> squadron;         // +68
    Ptr32<PlaneScreen> plane;            // +6C
    uint8_t unknown070[0x4];
    Ptr32<GunnerScreen> gunner;          // +74
    Ptr32<ClassScreen> ship;             // +78
    uint8_t unknown07C[0x1C];
    Ptr32<void> cameraSettings;          // +98
    uint8_t unknown09C[0x8];
    Ptr32<HintWindow> hint;              // +A4
    Ptr32<Screen> hintIcons;             // +A8
    uint8_t unknown0AC[0x10];
    Ptr32<SupportTemplates> support;     // +BC
    Ptr32<Screen> managerPanel;          // +C0
    uint8_t unknown0C4[0x4];
    Ptr32<Screen> counters;              // +C8
    Ptr32<UnitPickScreen> unitPick;      // +CC
    uint8_t unknown0D0[0x8];
    Ptr32<Screen> screenD8;              // +D8: shown again when the tactical sheet closes
    uint8_t unknown0DC[0x8];
    Ptr32<Screen> pause;                 // +E4
    uint8_t unknown0E8[0x8];
    Vec3 aimedPoint;                     // +F0: where the middle of the marker screen meets the sea
    uint8_t aimedPointValid;             // +FC
};
static_assert(offsetof(InGameScreens, request1C) == 0x1C && offsetof(InGameScreens, request20) == 0x20 && offsetof(InGameScreens, request38) == 0x38);
static_assert(offsetof(InGameScreens, screen40) == 0x40 && offsetof(InGameScreens, markers) == 0x48 && offsetof(InGameScreens, weapons) == 0x50);
static_assert(offsetof(InGameScreens, units) == 0x54 && offsetof(InGameScreens, map) == 0x58 && offsetof(InGameScreens, screen60) == 0x60);
static_assert(offsetof(InGameScreens, squadron) == 0x68 && offsetof(InGameScreens, plane) == 0x6C && offsetof(InGameScreens, gunner) == 0x74);
static_assert(offsetof(InGameScreens, ship) == 0x78 && offsetof(InGameScreens, cameraSettings) == 0x98 && offsetof(InGameScreens, hint) == 0xA4);
static_assert(offsetof(InGameScreens, hintIcons) == 0xA8 && offsetof(InGameScreens, support) == 0xBC && offsetof(InGameScreens, managerPanel) == 0xC0);
static_assert(offsetof(InGameScreens, counters) == 0xC8 && offsetof(InGameScreens, unitPick) == 0xCC && offsetof(InGameScreens, screenD8) == 0xD8);
static_assert(offsetof(InGameScreens, pause) == 0xE4 && offsetof(InGameScreens, aimedPoint) == 0xF0 && offsetof(InGameScreens, aimedPointValid) == 0xFC);
// the screens in front of a mission
struct FrontEndScreens {
    uint8_t unknown000[0x50];
    Ptr32<void> music;                   // +50: (guess)
    uint8_t unknown054[0x4];
    Ptr32<Screen> mainMenu;              // +58
    Ptr32<Screen> missionTree;           // +5C
    uint8_t unknown060[0x10];
    Ptr32<Screen> library;               // +70
};
static_assert(offsetof(FrontEndScreens, music) == 0x50 && offsetof(FrontEndScreens, mainMenu) == 0x58 && offsetof(FrontEndScreens, missionTree) == 0x5C);
static_assert(offsetof(FrontEndScreens, library) == 0x70);
inline InGameScreens* inGame() { return global<Ptr32<InGameScreens>>(game::kInGameManagers); }
inline FrontEndScreens* frontEnd() { return global<Ptr32<FrontEndScreens>>(game::kFrontEndManagers); }
struct Display {
    uint8_t unknown00[0xD];
    uint8_t wideScreen;
    uint8_t unknown0E[2];
    float aspect;                    // +10
    uint8_t nativeResolution;        // +14 (guess)
    uint8_t unknown15[0x167];
    uint32_t waitingKeys;            // +17C: text input
};
static_assert(offsetof(Display, nativeResolution) == 0x14 && offsetof(Display, waitingKeys) == 0x17C);
inline bool wideScreen() { return global<Ptr32<Display>>(game::kDisplay)->wideScreen != 0; }

}  // namespace gui
