#pragma once
#include <cstddef>
#include <cstdint>
namespace weapon::gun_layout {
struct GamePtr32 { std::uint32_t address; };
static_assert(sizeof(GamePtr32) == 4);
// Observed prefix of the game record.
struct Gun {
    std::uint8_t unk_00[0x3C];
    std::uint32_t unk_3C;
    std::uint8_t unk_40[0x18];
    std::uint32_t entityId;
    std::uint8_t unk_5C[0x1];
    std::uint8_t inactive;
    std::uint8_t unk_5E[0x9E];
    float positionX;
    float positionY;
    float positionZ;
    std::uint8_t unk_108[0x68];
    float stepYaw;
    float stepPitch;
    float committedYaw;
    float committedPitch;
    std::uint8_t unk_180[0x2C];
    std::uint32_t unk_1AC;
    std::uint8_t unk_1B0[0x198];
    std::uint32_t unk_348;
    std::uint32_t unk_34C;
    std::uint8_t unk_350[0x8];
    std::uint32_t unk_358;
    std::uint8_t unk_35C[0x14];
    std::uint32_t unk_370;
    std::uint8_t unk_374[0x18];
    std::uint32_t mountIndex;
    GamePtr32 botSlot1;
    GamePtr32 botSlot16;
    GamePtr32 botSlot4;
    GamePtr32 torpedoTarget;
    std::uint32_t unk_3A0;
    std::uint32_t unk_3A4;
    std::uint8_t unk_3A8[0xC];
    std::uint32_t unk_3B4;
    std::uint8_t destroyed;
    std::uint8_t unk_3B9[0x3];
    GamePtr32 yawNode;
    GamePtr32 meshRoot;
    std::uint8_t unk_3C4[0x4];
    GamePtr32 pitchNode;
    GamePtr32 effectParent;
    std::uint8_t unk_3D0[0x4];
    GamePtr32 barrelsBegin;
    GamePtr32 barrelsEnd;
    std::uint8_t unk_3DC[0x4];
    std::uint32_t barrelEffects;
    GamePtr32 effectsBegin;
    std::uint8_t unk_3E8[0x8];
    GamePtr32 owner;
    GamePtr32 gunClass;
    GamePtr32 bulletRecord;
    std::uint32_t unk_3FC;
    float throwA;
    float throwB;
    float shotX;
    float shotY;
    float shotZ;
    GamePtr32 reloadTimers;
    GamePtr32 secondaryTimers;
    std::uint32_t unk_41C;
    std::uint8_t unk_420[0x1C];
    std::uint32_t unk_43C;
    std::uint32_t unk_440;
    std::uint32_t unk_444;
    std::uint32_t barrelCount;
    std::uint8_t unk_44C[0x4];
    std::uint32_t unk_450;
    std::uint8_t triggerHeld;
    std::uint8_t unk_455[0x3];
    std::uint32_t unk_458;
    std::uint8_t unk_45C[0x10];
    GamePtr32 observer;
    std::uint8_t loopEffectActive;
    std::uint8_t unk_471[0x3];
    std::uint32_t unk_474;
    float triggerDelay;
    GamePtr32 continuousEffect;
};
struct TurningGun {
    Gun gun;
    float yaw;
    float pitch;
    std::uint32_t unk_488;
    std::uint32_t unk_48C;
    std::uint8_t unk_490;
    std::uint8_t unk_491[0x3];
    float targetYaw;
    float targetPitch;
    std::uint32_t unk_49C;
    std::uint32_t unk_4A0;
    std::uint8_t unk_4A4[0x18];
    std::uint32_t unk_4BC;
    std::uint8_t unk_4C0[0x10];
    std::uint32_t unk_4D0;
};
static_assert(sizeof(Gun) == 0x480);
static_assert(offsetof(TurningGun, gun) == 0);
static_assert(sizeof(TurningGun) == 0x4D4);
static_assert(offsetof(Gun, unk_3C) == 0x3C);
static_assert(offsetof(Gun, entityId) == 0x58);
static_assert(offsetof(Gun, inactive) == 0x5D);
static_assert(offsetof(Gun, positionX) == 0xFC);
static_assert(offsetof(Gun, positionY) == 0x100);
static_assert(offsetof(Gun, positionZ) == 0x104);
static_assert(offsetof(Gun, stepYaw) == 0x170);
static_assert(offsetof(Gun, stepPitch) == 0x174);
static_assert(offsetof(Gun, committedYaw) == 0x178);
static_assert(offsetof(Gun, committedPitch) == 0x17C);
static_assert(offsetof(Gun, unk_1AC) == 0x1AC);
static_assert(offsetof(Gun, unk_348) == 0x348);
static_assert(offsetof(Gun, unk_34C) == 0x34C);
static_assert(offsetof(Gun, unk_358) == 0x358);
static_assert(offsetof(Gun, unk_370) == 0x370);
static_assert(offsetof(Gun, mountIndex) == 0x38C);
static_assert(offsetof(Gun, botSlot1) == 0x390);
static_assert(offsetof(Gun, botSlot16) == 0x394);
static_assert(offsetof(Gun, botSlot4) == 0x398);
static_assert(offsetof(Gun, torpedoTarget) == 0x39C);
static_assert(offsetof(Gun, unk_3A0) == 0x3A0);
static_assert(offsetof(Gun, unk_3A4) == 0x3A4);
static_assert(offsetof(Gun, unk_3B4) == 0x3B4);
static_assert(offsetof(Gun, destroyed) == 0x3B8);
static_assert(offsetof(Gun, yawNode) == 0x3BC);
static_assert(offsetof(Gun, meshRoot) == 0x3C0);
static_assert(offsetof(Gun, pitchNode) == 0x3C8);
static_assert(offsetof(Gun, effectParent) == 0x3CC);
static_assert(offsetof(Gun, barrelsBegin) == 0x3D4);
static_assert(offsetof(Gun, barrelsEnd) == 0x3D8);
static_assert(offsetof(Gun, barrelEffects) == 0x3E0);
static_assert(offsetof(Gun, effectsBegin) == 0x3E4);
static_assert(offsetof(Gun, owner) == 0x3F0);
static_assert(offsetof(Gun, gunClass) == 0x3F4);
static_assert(offsetof(Gun, bulletRecord) == 0x3F8);
static_assert(offsetof(Gun, unk_3FC) == 0x3FC);
static_assert(offsetof(Gun, throwA) == 0x400);
static_assert(offsetof(Gun, throwB) == 0x404);
static_assert(offsetof(Gun, shotX) == 0x408);
static_assert(offsetof(Gun, shotY) == 0x40C);
static_assert(offsetof(Gun, shotZ) == 0x410);
static_assert(offsetof(Gun, reloadTimers) == 0x414);
static_assert(offsetof(Gun, secondaryTimers) == 0x418);
static_assert(offsetof(Gun, unk_41C) == 0x41C);
static_assert(offsetof(Gun, unk_43C) == 0x43C);
static_assert(offsetof(Gun, unk_440) == 0x440);
static_assert(offsetof(Gun, unk_444) == 0x444);
static_assert(offsetof(Gun, barrelCount) == 0x448);
static_assert(offsetof(Gun, unk_450) == 0x450);
static_assert(offsetof(Gun, triggerHeld) == 0x454);
static_assert(offsetof(Gun, unk_458) == 0x458);
static_assert(offsetof(Gun, observer) == 0x46C);
static_assert(offsetof(Gun, loopEffectActive) == 0x470);
static_assert(offsetof(Gun, unk_474) == 0x474);
static_assert(offsetof(Gun, triggerDelay) == 0x478);
static_assert(offsetof(Gun, continuousEffect) == 0x47C);
static_assert(offsetof(TurningGun, yaw) == 0x480);
static_assert(offsetof(TurningGun, pitch) == 0x484);
static_assert(offsetof(TurningGun, unk_488) == 0x488);
static_assert(offsetof(TurningGun, unk_48C) == 0x48C);
static_assert(offsetof(TurningGun, unk_490) == 0x490);
static_assert(offsetof(TurningGun, targetYaw) == 0x494);
static_assert(offsetof(TurningGun, targetPitch) == 0x498);
static_assert(offsetof(TurningGun, unk_49C) == 0x49C);
static_assert(offsetof(TurningGun, unk_4A0) == 0x4A0);
static_assert(offsetof(TurningGun, unk_4BC) == 0x4BC);
static_assert(offsetof(TurningGun, unk_4D0) == 0x4D0);
// Observed prefix of the game record.
struct Barrel {
    std::uint8_t unk_00[0x4];
    float position;
    float velocity;
    float elapsed;
    std::uint8_t moving;
    std::uint8_t unk_11[3];
};
static_assert(sizeof(Barrel) == 0x14);
static_assert(offsetof(Barrel, position) == 0x4);
static_assert(offsetof(Barrel, velocity) == 0x8);
static_assert(offsetof(Barrel, elapsed) == 0xC);
static_assert(offsetof(Barrel, moving) == 0x10);
// Observed prefix of the game record.
struct GunClass {
    std::uint8_t unk_00[0x74];
    GamePtr32 bulletRecords;
    std::uint8_t unk_78[0x8];
    std::uint32_t weaponKind;
    std::uint8_t unk_84[0x4];
    float yawRate;
    float pitchRate;
    std::uint8_t unk_90[0x5];
    std::uint8_t inheritVelocity;
    std::uint8_t unk_96[0x2];
    std::uint32_t anchorVector;
    std::uint8_t unk_9C[0x10];
    float recoilMultiplier;
    float recoilLimit;
    float returnVelocity;
    std::uint8_t unk_B8[0x10];
    GamePtr32 reloadEffectFactory;
    std::int32_t shotsPerTrigger;
    float multiBulletConeAngle;
};
static_assert(offsetof(GunClass, bulletRecords) == 0x74);
static_assert(offsetof(GunClass, weaponKind) == 0x80);
static_assert(offsetof(GunClass, yawRate) == 0x88);
static_assert(offsetof(GunClass, pitchRate) == 0x8C);
static_assert(offsetof(GunClass, inheritVelocity) == 0x95);
static_assert(offsetof(GunClass, anchorVector) == 0x98);
static_assert(offsetof(GunClass, recoilMultiplier) == 0xAC);
static_assert(offsetof(GunClass, recoilLimit) == 0xB0);
static_assert(offsetof(GunClass, returnVelocity) == 0xB4);
static_assert(offsetof(GunClass, reloadEffectFactory) == 0xC8);
static_assert(offsetof(GunClass, shotsPerTrigger) == 0xCC);
static_assert(offsetof(GunClass, multiBulletConeAngle) == 0xD0);
static_assert(sizeof(GunClass) == 0xD4);
struct BulletRecord {
    std::uint8_t unk_00[0x4];
    float spread;
    float wind;
    GamePtr32 fireEffect;
    GamePtr32 continuousFireEffect;
    GamePtr32 fireRumble;
    GamePtr32 continuousRumble;
    float cameraShake;
    std::uint8_t unk_20[0x8];
    float reloadMin;
    float reloadMax;
    float barrelDelay;
    GamePtr32 projectileClass;
    std::uint8_t unk_38[0x10];
};
static_assert(offsetof(BulletRecord, spread) == 0x4);
static_assert(offsetof(BulletRecord, wind) == 0x8);
static_assert(offsetof(BulletRecord, fireEffect) == 0xC);
static_assert(offsetof(BulletRecord, continuousFireEffect) == 0x10);
static_assert(offsetof(BulletRecord, fireRumble) == 0x14);
static_assert(offsetof(BulletRecord, continuousRumble) == 0x18);
static_assert(offsetof(BulletRecord, cameraShake) == 0x1C);
static_assert(offsetof(BulletRecord, reloadMin) == 0x28);
static_assert(offsetof(BulletRecord, reloadMax) == 0x2C);
static_assert(offsetof(BulletRecord, barrelDelay) == 0x30);
static_assert(offsetof(BulletRecord, projectileClass) == 0x34);
static_assert(sizeof(BulletRecord) == 0x48);

// Mount fields read by 0x72DD20 and by the shared traverse/fire window checks.
struct Mount {
    std::uint8_t unk_00[0x3C];
    GamePtr32 windows;
    std::int32_t windowCount;
    std::uint8_t unk_44[8];
    float frame[16];
};
static_assert(offsetof(Mount, windows) == 0x3C);
static_assert(offsetof(Mount, windowCount) == 0x40);
static_assert(offsetof(Mount, frame) == 0x4C);
static_assert(sizeof(Mount) == 0x8C);

// Stack arguments forwarded to the projectile class factory at 0x72BF10.
// The factory's callers pass position and direction buffers in slots 2 and 3.
struct ProjectileCreateArgs {
    std::uint32_t unk_00;
    std::uint32_t ownerId;
    GamePtr32 position;
    GamePtr32 direction;
    std::uint32_t unk_10;
    std::uint32_t nearPlayer;
    std::uint32_t unk_18;
};
static_assert(offsetof(ProjectileCreateArgs, unk_00) == 0);
static_assert(offsetof(ProjectileCreateArgs, ownerId) == 4);
static_assert(offsetof(ProjectileCreateArgs, position) == 8);
static_assert(offsetof(ProjectileCreateArgs, direction) == 12);
static_assert(offsetof(ProjectileCreateArgs, unk_10) == 16);
static_assert(offsetof(ProjectileCreateArgs, nearPlayer) == 20);
static_assert(offsetof(ProjectileCreateArgs, unk_18) == 24);
static_assert(sizeof(ProjectileCreateArgs) == 28);
struct ProjectileClass {
    std::uint8_t unk_00[0x8];
    std::uint32_t kind;
    std::uint8_t unk_0C[0x50];
    float unk_5C;
    float range;
    std::uint8_t unk_64[0x80];
    float travelSpeed;
};
static_assert(offsetof(ProjectileClass, kind) == 0x8);
static_assert(offsetof(ProjectileClass, unk_5C) == 0x5C);
static_assert(offsetof(ProjectileClass, range) == 0x60);
static_assert(offsetof(ProjectileClass, travelSpeed) == 0xE4);
static_assert(sizeof(ProjectileClass) == 0xE8);
}

#include "guns_env.h"
#include <type_traits>
namespace weapon::gun_layout {
using guns::u8;
using guns::u16;
using guns::u32;

// Numeric values are preserved where the game data name is unknown.
namespace weapon_kind {
// GunClass_ReadLuaFields, 0x732866 through 0x732955, writes gunClass.weaponKind.
enum : u32 { lightArtillery=2, mediumArtillery=3, heavyArtillery=4, flak=5,
             lightArtilleryFlak=6, torpedo=7, depthChargeLauncher=9 };
}
namespace ammo_kind {
enum : u32 { kind1=1, kind3=3, kind4=4, kind7=7, kind8=8, torpedo=10,
             kind11=11, kind15=15, kind16=16, kind18=18, kind19=19 }; // numbered names unknown
}
// Each member accesses one field on demand. Creating a view never reads guest memory.
template<class E, class T> struct WeaponField {
    E& e; u32 address;
    T get() const {
        if constexpr (std::is_same_v<T, float>) return e.rf(address);
        else if constexpr (sizeof(T) == 2) return e.r16(address);
        else if constexpr (sizeof(T) == 1) return e.r8(address);
        else return e.r32(address);
    }
    void operator=(const WeaponField& other) const { *this = other.get(); }
    operator T() const { return get(); }
    void operator=(T value) const {
        if constexpr (std::is_same_v<T, float>) e.wf(address, value);
        else if constexpr (sizeof(T) == 2) e.w16(address, value);
        else if constexpr (sizeof(T) == 1) e.w8(address, value);
        else e.w32(address, value);
    }
};
template<class E, class T> struct WeaponArray {
    E& e; u32 address;
    WeaponField<E,T> operator[](u32 i) const { return {e,address + sizeof(T)*i}; }
};
template<class E> struct FloatArrayPointer : WeaponField<E, u32> {
    WeaponField<E,float> operator[](u32 index) const {
        return {this->e, this->get() + sizeof(float) * index};
    }
};
struct UnitRecordLayout {
    u8 padding_00[0x54];
    u32 unk_54;
    u8 padding_58[0x5];
    u8 unk_5D;
    u8 padding_5E[0x9E];
    float positionX;
    float positionY;
    float positionZ;
    u8 padding_108[0x78];
    u32 unk_180;
    u8 padding_184[0x2C];
    u32 unk_1B0;
    u8 padding_1B4[0x21C];
    u32 unk_3D0;
    u8 padding_3D4[0x164];
    u32 unk_538;
    u8 padding_53C[0x178];
    u8 unk_6B4;
    u8 padding_6B5[0x43];
    float unk_6F8;
    float unk_6FC;
    u8 padding_700[0x20];
    u8 unk_720;
    u8 padding_721[0x17];
    u32 unk_738;
    u8 padding_73C[0x1D8];
    float unk_914;
    u8 padding_918[0xBC];
    u32 unk_9D4;
};
static_assert(offsetof(UnitRecordLayout, unk_54) == 0x54);
static_assert(offsetof(UnitRecordLayout, unk_5D) == 0x5D);
static_assert(offsetof(UnitRecordLayout, positionX) == 0xFC);
static_assert(offsetof(UnitRecordLayout, positionY) == 0x100);
static_assert(offsetof(UnitRecordLayout, positionZ) == 0x104);
static_assert(offsetof(UnitRecordLayout, unk_180) == 0x180);
static_assert(offsetof(UnitRecordLayout, unk_1B0) == 0x1B0);
static_assert(offsetof(UnitRecordLayout, unk_3D0) == 0x3D0);
static_assert(offsetof(UnitRecordLayout, unk_538) == 0x538);
static_assert(offsetof(UnitRecordLayout, unk_6B4) == 0x6B4);
static_assert(offsetof(UnitRecordLayout, unk_6F8) == 0x6F8);
static_assert(offsetof(UnitRecordLayout, unk_6FC) == 0x6FC);
static_assert(offsetof(UnitRecordLayout, unk_720) == 0x720);
static_assert(offsetof(UnitRecordLayout, unk_738) == 0x738);
static_assert(offsetof(UnitRecordLayout, unk_914) == 0x914);
static_assert(offsetof(UnitRecordLayout, unk_9D4) == 0x9D4);

struct DeviceClassRecordLayout {
    u8 padding_00[0x74];
    u32 bulletRecords;
};
static_assert(offsetof(DeviceClassRecordLayout, bulletRecords) == 0x74);

struct ProjectileRecordLayout {
    u8 padding_00[0x8];
    float velocityX;
    float velocityY;
    float velocityZ;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u8 padding_20[0x28];
    float unk_48;
    float unk_4C;
    float unk_50;
    u8 padding_54[0x78];
    u32 unk_CC;
};
static_assert(offsetof(ProjectileRecordLayout, velocityX) == 0x8);
static_assert(offsetof(ProjectileRecordLayout, velocityY) == 0xC);
static_assert(offsetof(ProjectileRecordLayout, velocityZ) == 0x10);
static_assert(offsetof(ProjectileRecordLayout, unk_14) == 0x14);
static_assert(offsetof(ProjectileRecordLayout, unk_18) == 0x18);
static_assert(offsetof(ProjectileRecordLayout, unk_1C) == 0x1C);
static_assert(offsetof(ProjectileRecordLayout, unk_48) == 0x48);
static_assert(offsetof(ProjectileRecordLayout, unk_4C) == 0x4C);
static_assert(offsetof(ProjectileRecordLayout, unk_50) == 0x50);
static_assert(offsetof(ProjectileRecordLayout, unk_CC) == 0xCC);

struct PointerVectorRecordLayout {
    u32 data;
    u32 count;
};
static_assert(offsetof(PointerVectorRecordLayout, data) == 0x0);
static_assert(offsetof(PointerVectorRecordLayout, count) == 0x4);

struct SceneNodeRecordLayout {
    u8 padding_00[0x30];
    u32 unk_30;
    u32 unk_34;
    u8 padding_38[0x4];
    u32 unk_3C;
    u8 padding_40[0x1C];
    u8 unk_5C;
    u8 padding_5D[0xC7];
    float unk_124;
};
static_assert(offsetof(SceneNodeRecordLayout, unk_30) == 0x30);
static_assert(offsetof(SceneNodeRecordLayout, unk_34) == 0x34);
static_assert(offsetof(SceneNodeRecordLayout, unk_3C) == 0x3C);
static_assert(offsetof(SceneNodeRecordLayout, unk_5C) == 0x5C);
static_assert(offsetof(SceneNodeRecordLayout, unk_124) == 0x124);

struct EffectVectorRecordLayout {
    u8 padding_00[0x4];
    u32 unk_04;
    u32 unk_08;
};
static_assert(offsetof(EffectVectorRecordLayout, unk_04) == 0x4);
static_assert(offsetof(EffectVectorRecordLayout, unk_08) == 0x8);

struct GameRecordLayout {
    u8 padding_00[0x18EC];
    u32 unk_18EC;
    u8 padding_18F0[0xFC];
    u32 unk_19EC;
    u8 padding_19F0[0x4E4];
    u32 camera;
    u8 padding_1ED8[0x10C];
    u32 unk_1FE4;
};
static_assert(offsetof(GameRecordLayout, unk_18EC) == 0x18EC);
static_assert(offsetof(GameRecordLayout, unk_19EC) == 0x19EC);
static_assert(offsetof(GameRecordLayout, camera) == 0x1ED4);
static_assert(offsetof(GameRecordLayout, unk_1FE4) == 0x1FE4);

struct EffectRecordLayout {
    u8 padding_00[0x9];
    u8 unk_09;
};
static_assert(offsetof(EffectRecordLayout, unk_09) == 0x9);

struct CameraRecordLayout {
    u8 padding_00[0xC8];
    u8 unk_C8;
    u8 padding_C9[0x33];
    float unk_FC;
    float unk_100;
    float unk_104;
};
static_assert(offsetof(CameraRecordLayout, unk_C8) == 0xC8);
static_assert(offsetof(CameraRecordLayout, unk_FC) == 0xFC);
static_assert(offsetof(CameraRecordLayout, unk_100) == 0x100);
static_assert(offsetof(CameraRecordLayout, unk_104) == 0x104);

struct StringRecordRecordLayout {
    u32 length;
    u32 data;
};
static_assert(offsetof(StringRecordRecordLayout, length) == 0x0);
static_assert(offsetof(StringRecordRecordLayout, data) == 0x4);

struct ShotCommandRecordLayout {
    u32 vtable;
    float unk_04;
};
static_assert(offsetof(ShotCommandRecordLayout, vtable) == 0x0);
static_assert(offsetof(ShotCommandRecordLayout, unk_04) == 0x4);

struct MatrixRecordLayout {
    u8 padding_00[0x30];
    float unk_30;
    float unk_34;
    float unk_38;
    float unk_3C;
};
static_assert(offsetof(MatrixRecordLayout, unk_30) == 0x30);
static_assert(offsetof(MatrixRecordLayout, unk_34) == 0x34);
static_assert(offsetof(MatrixRecordLayout, unk_38) == 0x38);
static_assert(offsetof(MatrixRecordLayout, unk_3C) == 0x3C);

struct SnapshotRecordLayout {
    u8 padding_00[0x20];
    u32 unk_20;
    u32 unk_24;
    u32 targetYaw;
    u32 targetPitch;
    u32 unk_30;
    u8 padding_34[0x4];
    u32 unk_38;
    u32 unk_3C;
    u32 unk_40;
};
static_assert(offsetof(SnapshotRecordLayout, unk_20) == 0x20);
static_assert(offsetof(SnapshotRecordLayout, unk_24) == 0x24);
static_assert(offsetof(SnapshotRecordLayout, targetYaw) == 0x28);
static_assert(offsetof(SnapshotRecordLayout, targetPitch) == 0x2C);
static_assert(offsetof(SnapshotRecordLayout, unk_30) == 0x30);
static_assert(offsetof(SnapshotRecordLayout, unk_38) == 0x38);
static_assert(offsetof(SnapshotRecordLayout, unk_3C) == 0x3C);
static_assert(offsetof(SnapshotRecordLayout, unk_40) == 0x40);

struct NameHeaderRecordLayout {
    u8 padding_00[0x4];
    u32 unk_04;
};
static_assert(offsetof(NameHeaderRecordLayout, unk_04) == 0x4);

template<class E> struct WeaponViews {
    E& e;
    struct GunView {
        WeaponField<E,u32> continuousEffect;
        WeaponField<E, u32> barrelCount;
        FloatArrayPointer<E> reloadTimers;
        WeaponField<E, u32> bulletRecord;
        WeaponField<E, u8> destroyed;
        WeaponField<E, u32> unk_358;
        WeaponField<E, float> unk_450;
        WeaponField<E, float> triggerDelay;
        WeaponField<E, u32> gunClass;
        WeaponField<E, u32> owner;
        WeaponField<E, float> positionY;
        WeaponField<E, float> positionX;
        WeaponField<E, float> positionZ;
        WeaponField<E, u32> botSlot4;
        WeaponField<E, u32> botSlot1;
        WeaponField<E, u32> botSlot16;
        WeaponField<E, u32> torpedoTarget;
        WeaponField<E, u32> unk_3A4;
        WeaponField<E, u32> unk_3A0;
        WeaponField<E, u8> inactive;
        WeaponField<E, u32> mountIndex;
        WeaponField<E, u32> unk_3C;
        WeaponField<E, u32> meshRoot;
        WeaponField<E, u32> yawNode;
        WeaponField<E, u32> barrelsBegin;
        WeaponField<E, u32> barrelsEnd;
        WeaponField<E, u32> unk_3FC;
        WeaponField<E, float> shotX;
        WeaponField<E, float> shotY;
        WeaponField<E, float> shotZ;
        WeaponField<E, u32> unk_41C;
        WeaponField<E, u32> entityId;
        WeaponField<E, u32> unk_474;
        WeaponField<E, u32> unk_43C;
        WeaponField<E, u32> unk_1AC;
        FloatArrayPointer<E> secondaryTimers;
        WeaponField<E, u32> effectsBegin;
        WeaponField<E, u32> effectParent;
        WeaponField<E, u32> observer;
        WeaponField<E, u8> triggerHeld;
        WeaponField<E, u8> loopEffectActive;
        WeaponField<E, u32> unk_440;
        WeaponField<E, u32> unk_3B4;
        WeaponField<E, u32> unk_444;
        WeaponField<E, u32> throwA;
        WeaponField<E, u32> throwB;
        WeaponField<E, u32> pitchNode;
        WeaponField<E, u32> stepYaw;
        WeaponField<E, u32> committedYaw;
        WeaponField<E, u32> stepPitch;
        WeaponField<E, u32> committedPitch;
        WeaponField<E, u32> unk_348;
        WeaponField<E, u32> unk_34C;
        WeaponField<E, u32> unk_370;
    };
    GunView gun(u32 address) const {
        return {
            {e, address + offsetof(Gun, continuousEffect)},
            {e, address + offsetof(Gun, barrelCount)},
            {e, address + offsetof(Gun, reloadTimers)},
            {e, address + offsetof(Gun, bulletRecord)},
            {e, address + offsetof(Gun, destroyed)},
            {e, address + offsetof(Gun, unk_358)},
            {e, address + offsetof(Gun, unk_450)},
            {e, address + offsetof(Gun, triggerDelay)},
            {e, address + offsetof(Gun, gunClass)},
            {e, address + offsetof(Gun, owner)},
            {e, address + offsetof(Gun, positionY)},
            {e, address + offsetof(Gun, positionX)},
            {e, address + offsetof(Gun, positionZ)},
            {e, address + offsetof(Gun, botSlot4)},
            {e, address + offsetof(Gun, botSlot1)},
            {e, address + offsetof(Gun, botSlot16)},
            {e, address + offsetof(Gun, torpedoTarget)},
            {e, address + offsetof(Gun, unk_3A4)},
            {e, address + offsetof(Gun, unk_3A0)},
            {e, address + offsetof(Gun, inactive)},
            {e, address + offsetof(Gun, mountIndex)},
            {e, address + offsetof(Gun, unk_3C)},
            {e, address + offsetof(Gun, meshRoot)},
            {e, address + offsetof(Gun, yawNode)},
            {e, address + offsetof(Gun, barrelsBegin)},
            {e, address + offsetof(Gun, barrelsEnd)},
            {e, address + offsetof(Gun, unk_3FC)},
            {e, address + offsetof(Gun, shotX)},
            {e, address + offsetof(Gun, shotY)},
            {e, address + offsetof(Gun, shotZ)},
            {e, address + offsetof(Gun, unk_41C)},
            {e, address + offsetof(Gun, entityId)},
            {e, address + offsetof(Gun, unk_474)},
            {e, address + offsetof(Gun, unk_43C)},
            {e, address + offsetof(Gun, unk_1AC)},
            {e, address + offsetof(Gun, secondaryTimers)},
            {e, address + offsetof(Gun, effectsBegin)},
            {e, address + offsetof(Gun, effectParent)},
            {e, address + offsetof(Gun, observer)},
            {e, address + offsetof(Gun, triggerHeld)},
            {e, address + offsetof(Gun, loopEffectActive)},
            {e, address + offsetof(Gun, unk_440)},
            {e, address + offsetof(Gun, unk_3B4)},
            {e, address + offsetof(Gun, unk_444)},
            {e, address + offsetof(Gun, throwA)},
            {e, address + offsetof(Gun, throwB)},
            {e, address + offsetof(Gun, pitchNode)},
            {e, address + offsetof(Gun, stepYaw)},
            {e, address + offsetof(Gun, committedYaw)},
            {e, address + offsetof(Gun, stepPitch)},
            {e, address + offsetof(Gun, committedPitch)},
            {e, address + offsetof(Gun, unk_348)},
            {e, address + offsetof(Gun, unk_34C)},
            {e, address + offsetof(Gun, unk_370)}
        };
    }
    struct BulletRecordView {
        WeaponField<E, u32> projectileClass;
        WeaponField<E, u32> reloadMin;
        WeaponField<E, u32> reloadMax;
        WeaponField<E, u32> continuousFireEffect;
        WeaponField<E, u32> continuousRumble;
        WeaponField<E, u32> fireEffect;
        WeaponField<E, u32> fireRumble;
        WeaponField<E, float> cameraShake;
    };
    BulletRecordView bulletRecord(u32 address) const {
        return {
            {e, address + offsetof(BulletRecord, projectileClass)},
            {e, address + offsetof(BulletRecord, reloadMin)},
            {e, address + offsetof(BulletRecord, reloadMax)},
            {e, address + offsetof(BulletRecord, continuousFireEffect)},
            {e, address + offsetof(BulletRecord, continuousRumble)},
            {e, address + offsetof(BulletRecord, fireEffect)},
            {e, address + 0x14},
            {e, address + 0x1C}
        };
    }
    struct GunClassView {
        WeaponField<E, u32> weaponKind;
        WeaponField<E, u32> bulletRecords;
        WeaponField<E, float> recoilMultiplier;
        WeaponField<E, float> recoilLimit;
        WeaponField<E, float> returnVelocity;
        WeaponField<E, u8> inheritVelocity;
        WeaponField<E, u32> reloadEffectFactory;
        WeaponField<E, u32> shotsPerTrigger;
        WeaponField<E, float> multiBulletConeAngle;
        WeaponField<E, float> pitchRate;
        WeaponField<E, float> yawRate;
    };
    GunClassView gunClass(u32 address) const {
        return {
            {e, address + offsetof(GunClass, weaponKind)},
            {e, address + offsetof(GunClass, bulletRecords)},
            {e, address + offsetof(GunClass, recoilMultiplier)},
            {e, address + offsetof(GunClass, recoilLimit)},
            {e, address + offsetof(GunClass, returnVelocity)},
            {e, address + offsetof(GunClass, inheritVelocity)},
            {e, address + offsetof(GunClass, reloadEffectFactory)},
            {e, address + offsetof(GunClass, shotsPerTrigger)},
            {e, address + offsetof(GunClass, multiBulletConeAngle)},
            {e, address + offsetof(GunClass, pitchRate)},
            {e, address + offsetof(GunClass, yawRate)}
        };
    }
    struct UnitView {
        WeaponField<E, float> unk_6F8;
        WeaponField<E, float> unk_6FC;
        WeaponField<E, u32> unk_54;
        WeaponField<E, float> positionX;
        WeaponField<E, float> positionY;
        WeaponField<E, float> positionZ;
        WeaponField<E, u8> unk_720;
        WeaponField<E, float> unk_914;
        WeaponField<E, u32> unk_9D4;
        WeaponField<E, u32> unk_180;
        WeaponField<E, u32> unk_538;
        WeaponField<E, u8> unk_5D;
        WeaponField<E, u32> unk_1B0;
        WeaponField<E, u32> unk_738;
        WeaponField<E, u8> unk_6B4;
        WeaponField<E, u32> unk_3D0;
    };
    UnitView unit(u32 address) const {
        return {
            {e, address + offsetof(UnitRecordLayout, unk_6F8)},
            {e, address + offsetof(UnitRecordLayout, unk_6FC)},
            {e, address + offsetof(UnitRecordLayout, unk_54)},
            {e, address + offsetof(UnitRecordLayout, positionX)},
            {e, address + offsetof(UnitRecordLayout, positionY)},
            {e, address + offsetof(UnitRecordLayout, positionZ)},
            {e, address + offsetof(UnitRecordLayout, unk_720)},
            {e, address + offsetof(UnitRecordLayout, unk_914)},
            {e, address + offsetof(UnitRecordLayout, unk_9D4)},
            {e, address + offsetof(UnitRecordLayout, unk_180)},
            {e, address + offsetof(UnitRecordLayout, unk_538)},
            {e, address + offsetof(UnitRecordLayout, unk_5D)},
            {e, address + offsetof(UnitRecordLayout, unk_1B0)},
            {e, address + offsetof(UnitRecordLayout, unk_738)},
            {e, address + offsetof(UnitRecordLayout, unk_6B4)},
            {e, address + offsetof(UnitRecordLayout, unk_3D0)}
        };
    }
    struct ProjectileClassView {
        WeaponField<E, float> range;
        WeaponField<E, u32> kind;
        WeaponField<E, float> unk_5C;
        WeaponField<E, float> travelSpeed;
    };
    ProjectileClassView projectileClass(u32 address) const {
        return {
            {e, address + offsetof(ProjectileClass, range)},
            {e, address + 8},
            {e, address + offsetof(ProjectileClass, unk_5C)},
            {e, address + offsetof(ProjectileClass, travelSpeed)}
        };
    }
    struct DeviceClassView {
        WeaponField<E, u32> bulletRecords;
    };
    DeviceClassView deviceClass(u32 address) const {
        return {
            {e, address + offsetof(DeviceClassRecordLayout, bulletRecords)}
        };
    }
    struct ProjectileView {
        WeaponField<E, float> velocityX;
        WeaponField<E, float> velocityY;
        WeaponField<E, float> velocityZ;
        WeaponField<E, u32> unk_14;
        WeaponField<E, u32> unk_18;
        WeaponField<E, u32> unk_1C;
        WeaponField<E, u32> unk_CC;
        WeaponField<E, float> unk_48;
        WeaponField<E, float> unk_4C;
        WeaponField<E, float> unk_50;
    };
    ProjectileView projectile(u32 address) const {
        return {
            {e, address + offsetof(ProjectileRecordLayout, velocityX)},
            {e, address + offsetof(ProjectileRecordLayout, velocityY)},
            {e, address + offsetof(ProjectileRecordLayout, velocityZ)},
            {e, address + offsetof(ProjectileRecordLayout, unk_14)},
            {e, address + offsetof(ProjectileRecordLayout, unk_18)},
            {e, address + offsetof(ProjectileRecordLayout, unk_1C)},
            {e, address + offsetof(ProjectileRecordLayout, unk_CC)},
            {e, address + offsetof(ProjectileRecordLayout, unk_48)},
            {e, address + offsetof(ProjectileRecordLayout, unk_4C)},
            {e, address + offsetof(ProjectileRecordLayout, unk_50)}
        };
    }
    struct PointerVectorView {
        WeaponField<E,u32> data;
        WeaponField<E, u32> count;
    };
    PointerVectorView pointerVector(u32 address) const {
        return {
            {e, address + offsetof(PointerVectorRecordLayout, data)},
            {e, address + offsetof(PointerVectorRecordLayout, count)}
        };
    }
    struct SceneNodeView {
        WeaponField<E, u8> unk_5C;
        WeaponField<E, float> unk_124;
        WeaponField<E, u32> unk_30;
        WeaponField<E, u32> unk_34;
        WeaponField<E, u32> unk_3C;
    };
    SceneNodeView sceneNode(u32 address) const {
        return {
            {e, address + offsetof(SceneNodeRecordLayout, unk_5C)},
            {e, address + offsetof(SceneNodeRecordLayout, unk_124)},
            {e, address + offsetof(SceneNodeRecordLayout, unk_30)},
            {e, address + offsetof(SceneNodeRecordLayout, unk_34)},
            {e, address + offsetof(SceneNodeRecordLayout, unk_3C)}
        };
    }
    struct BarrelView {
        WeaponField<E, float> velocity;
        WeaponField<E, u8> moving;
        WeaponField<E, float> elapsed;
        WeaponField<E, float> position;
    };
    BarrelView barrel(u32 address) const {
        return {
            {e, address + offsetof(Barrel, velocity)},
            {e, address + offsetof(Barrel, moving)},
            {e, address + offsetof(Barrel, elapsed)},
            {e, address + offsetof(Barrel, position)}
        };
    }
    struct EffectVectorView {
        WeaponField<E, u32> unk_08;
        WeaponField<E, u32> unk_04;
    };
    EffectVectorView effectVector(u32 address) const {
        return {
            {e, address + offsetof(EffectVectorRecordLayout, unk_08)},
            {e, address + offsetof(EffectVectorRecordLayout, unk_04)}
        };
    }
    struct GameView {
        WeaponField<E, u32> unk_18EC;
        WeaponField<E, u32> camera;
        WeaponField<E, u32> unk_19EC;
        WeaponField<E, u32> unk_1FE4;
    };
    GameView game(u32 address) const {
        return {
            {e, address + offsetof(GameRecordLayout, unk_18EC)},
            {e, address + offsetof(GameRecordLayout, camera)},
            {e, address + offsetof(GameRecordLayout, unk_19EC)},
            {e, address + offsetof(GameRecordLayout, unk_1FE4)}
        };
    }
    struct EffectView {
        WeaponField<E, u8> unk_09;
    };
    EffectView effect(u32 address) const {
        return {
            {e, address + offsetof(EffectRecordLayout, unk_09)}
        };
    }
    struct CameraView {
        WeaponField<E, u8> unk_C8;
        WeaponField<E, float> unk_FC;
        WeaponField<E, float> unk_100;
        WeaponField<E, float> unk_104;
    };
    CameraView camera(u32 address) const {
        return {
            {e, address + offsetof(CameraRecordLayout, unk_C8)},
            {e, address + offsetof(CameraRecordLayout, unk_FC)},
            {e, address + offsetof(CameraRecordLayout, unk_100)},
            {e, address + offsetof(CameraRecordLayout, unk_104)}
        };
    }
    struct TurningGunView {
        WeaponField<E, u32> unk_4D0;
        WeaponField<E, float> yaw;
        WeaponField<E, float> pitch;
        WeaponField<E, u32> targetYaw;
        WeaponField<E, u32> targetPitch;
        WeaponField<E, u32> unk_488;
        WeaponField<E, u32> unk_48C;
        WeaponField<E, u32> unk_49C;
        WeaponField<E, u8> unk_490;
        WeaponField<E, float> unk_4A0;
    };
    TurningGunView turningGun(u32 address) const {
        return {
            {e, address + offsetof(TurningGun, unk_4D0)},
            {e, address + offsetof(TurningGun, yaw)},
            {e, address + offsetof(TurningGun, pitch)},
            {e, address + offsetof(TurningGun, targetYaw)},
            {e, address + offsetof(TurningGun, targetPitch)},
            {e, address + offsetof(TurningGun, unk_488)},
            {e, address + offsetof(TurningGun, unk_48C)},
            {e, address + offsetof(TurningGun, unk_49C)},
            {e, address + offsetof(TurningGun, unk_490)},
            {e, address + offsetof(TurningGun, unk_4A0)}
        };
    }
    struct StringRecordView {
        WeaponField<E,u32> length;
        WeaponField<E, u32> data;
    };
    StringRecordView stringRecord(u32 address) const {
        return {
            {e, address + offsetof(StringRecordRecordLayout, length)},
            {e, address + offsetof(StringRecordRecordLayout, data)}
        };
    }
    struct ShotCommandView {
        WeaponField<E,u32> vtable;
        WeaponField<E, float> unk_04;
    };
    ShotCommandView shotCommand(u32 address) const {
        return {
            {e, address + offsetof(ShotCommandRecordLayout, vtable)},
            {e, address + offsetof(ShotCommandRecordLayout, unk_04)}
        };
    }
    struct MatrixView {
        WeaponField<E, float> unk_30;
        WeaponField<E, float> unk_34;
        WeaponField<E, float> unk_38;
        WeaponField<E, float> unk_3C;
    };
    MatrixView matrix(u32 address) const {
        return {
            {e, address + offsetof(MatrixRecordLayout, unk_30)},
            {e, address + offsetof(MatrixRecordLayout, unk_34)},
            {e, address + offsetof(MatrixRecordLayout, unk_38)},
            {e, address + offsetof(MatrixRecordLayout, unk_3C)}
        };
    }
    struct SnapshotView {
        WeaponField<E, u32> unk_40;
        WeaponField<E, u32> targetYaw;
        WeaponField<E, u32> targetPitch;
        WeaponField<E, u32> unk_20;
        WeaponField<E, u32> unk_24;
        WeaponField<E, u32> unk_30;
        WeaponField<E, u32> unk_38;
        WeaponField<E, u32> unk_3C;
    };
    SnapshotView snapshot(u32 address) const {
        return {
            {e, address + offsetof(SnapshotRecordLayout, unk_40)},
            {e, address + offsetof(SnapshotRecordLayout, targetYaw)},
            {e, address + offsetof(SnapshotRecordLayout, targetPitch)},
            {e, address + offsetof(SnapshotRecordLayout, unk_20)},
            {e, address + offsetof(SnapshotRecordLayout, unk_24)},
            {e, address + offsetof(SnapshotRecordLayout, unk_30)},
            {e, address + offsetof(SnapshotRecordLayout, unk_38)},
            {e, address + offsetof(SnapshotRecordLayout, unk_3C)}
        };
    }
    struct NameHeaderView {
        WeaponField<E, u32> unk_04;
    };
    NameHeaderView nameHeader(u32 address) const {
        return {
            {e, address + offsetof(NameHeaderRecordLayout, unk_04)}
        };
    }
};
}
