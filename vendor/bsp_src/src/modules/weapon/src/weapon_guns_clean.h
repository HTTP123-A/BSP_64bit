#pragma once
#include "weapon_more5.h"
#include <type_traits>
#include "../../ballistic/src/bal_core.h"
#include "weapon_more5_g.h"
#include "../include/weapon_types.h"

namespace weapon {
using namespace gun_layout;
template <class E>
inline bool clean_gun_any_barrel_ready_within_727d30(E& e, u32 gun, float t);
template <class E> inline u8 clean_gun_can_fire_729a80(E& e, u32 g, u32 chk);
template <class E> inline u8 clean_gun_bot_slot_accepts_729bc0(E& e, u32 g, u32 t);
template <class E>
inline u32 clean_gun_is_operational_729f10(E& e, u32 gun);
template <class R, class E>
inline void clean_compute_aim_t(E& e, u32 unit, u32 dcls, u32 ent, u32 pa, u32 pb, float spd, u32 a5);
template <class E>
inline void clean_gun_compute_aim_72c170(E& e, u32 unit, u32 dcls, u32 ent, u32 pa, u32 pb, float spd, u32 a5);
template <class E> inline u32 clean_gun_platform_mount_frame_72dd20(E& e, u32 g, u32 out);
template <class E>
inline void clean_barrel_recoil_72b2d0(E& e, u32 gun, float dt);
template <class E> inline u32 clean_gun_create_projectile_72bf10(E& e, u32 gun, u32 a1, u32 a2, u32 a3);
template <class E>
inline float clean_gun_torpedo_swim_depth_72c970(E& e, u32 gun);
template <class E>
inline void clean_gun_set_barrel_reload_timer_72cf00(E& e, u32 gun, u32 barrelIndex, float seconds, u32 updateBoth);
template <class E>
inline void clean_gun_set_trigger_held_72d2c0(E& e, u32 gun, u32 held);
template <class E>
inline void clean_gun_rearm_barrel_72d520(E& e, u32 gun, u32 barrel, u32 rnd);
template <class E>
inline void clean_gun_spawn_shot_and_effects_72f830(E& e, u32 gun, u32 a1, u32 pos, u32 a3, u32 flag);
template <class E> inline u32 clean_gun_shot_cmd_read_create_731ae0(E& e, u32 rdr);
template <class E>
inline void clean_apply_angles_859550(E& e, u32 tg);
template <class E>
inline void clean_turning_gun_commit_step_859920(E& e, u32 x);
template <class E> inline void clean_tg_write_snapshot_859b10(E& e, u32 g, u32 rec, u32 cur);
template <class E>
inline u32 clean_turning_platform(E& e, u32 tg);
template <class E>
inline u8 clean_turning_gun_can_fire_85a830(E& e, u32 tg, u32 x);
template <class E>
inline bool clean_turning_gun_can_reach_85a8b0(E& e, u32 tg, float yaw, float pitch);
template <class E>
inline bool clean_turning_gun_set_target_85aba0(E& e, u32 tg, float yaw, float pitch);
template <class E>
inline void clean_gun_apply_damage_if_enabled_728080(E& e, u32 gun, float dmg);
template <class E>
inline void clean_gun_apply_clear_destroyed_7280a0(E& e, u32 gun, u32 obj);
template <class E>
inline void clean_mesh_visibility(E& e, u32 gun, float vis_root, float vis_child);
template <class E>
inline void clean_wreck_vis_7297b0(E& e, u32 gun);
template <class E>
inline void clean_show_mesh_holder_729870(E& e, u32 gun);


template<class E> struct WeaponHost : WeaponViews<E> {
    using WeaponViews<E>::e;
    explicit WeaponHost(E& env) : WeaponViews<E>{env} {}
    inline auto gunIsAaKind(u32 object, std::initializer_list<u32> args) { return call_i(e, X_GUN_IS_AA_KIND, object, args); }
    inline auto gunIsArtilleryKind(u32 object, std::initializer_list<u32> args) { return call_i(e, X_GUN_IS_ARTILLERY_KIND, object, args); }
    inline auto unitHasType(u32 unit, u32 type) { return (call_i(e, vfn(e, unit, 0x5C), unit, {type}) & 0xff) != 0; }
    inline auto botAcceptsTarget(u32 object, std::initializer_list<u32> args) { return call_i(e, vfn(e, object, 0x1C), object, args); }
    inline auto deviceClassResolveActivate(u32 object, u32 edx, std::initializer_list<u32> args) { return call_fc(e, X_DEVICE_CLASS_RESOLVE_ACTIVATE, object, edx, args); }
    inline auto getVelocity(u32 object, std::initializer_list<u32> args) { return call_i(e, vfn(e, object, 0x34), object, args); }
    inline auto createProjectile(u32 object, std::initializer_list<u32> args) { return call_i(e, vfn(e, object, 0x20), object, args); }
    inline auto projBindOwner(u32 object, std::initializer_list<u32> args) { return call_v(e, w5g::G5_PROJ_BIND_OWNER, object, args); }
    inline auto sourceId(u32 object, std::initializer_list<u32> args) { return call_i(e, vfn(e, object, 0), object, args); }
    inline auto setProjectileVectors(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 0x34), object, args); }
    inline auto ptrArrayResize(u32 object, std::initializer_list<u32> args) { return call_v(e, X_PTR_ARRAY_RESIZE, object, args); }
    inline auto landscapeFwdHeight(u32 object, std::initializer_list<u32> args) { return call_f(e, X_LANDSCAPE_FWD_HEIGHT, object, args); }
    inline auto poseAffineInverse(u32 object, std::initializer_list<u32> args) { return call_i(e, X_POSE_AFFINE_INVERSE, object, args); }
    inline auto nodeRefreshWorld(u32 object, std::initializer_list<u32> args) { return call_v(e, X_NODE_REFRESH_WORLD, object, args); }
    inline auto gunSyncAnimClock(u32 object, std::initializer_list<u32> args) { return call_v(e, X_GUN_SYNC_ANIM_CLOCK, object, args); }
    inline auto gunReceivesProjectile(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 0x1E4), object, args); }
    inline auto setProjectileScale(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 0x20), object, args); }
    inline auto ownerRegisterProjectile(u32 object, std::initializer_list<u32> args) { return call_i(e, X_OWNER_REGISTER_PROJECTILE, object, args); }
    inline auto targetEntity(u32 object, std::initializer_list<u32> args) { return call_i(e, vfn(e, object, 0x44), object, args); }
    inline auto entityAsKind08(u32 object, std::initializer_list<u32> args) { return call_i(e, X_ENTITY_AS_KIND08, object, args); }
    inline auto entityAsKind06(u32 object, std::initializer_list<u32> args) { return call_i(e, X_ENTITY_AS_KIND06, object, args); }
    inline auto resolveTarget(u32 object, std::initializer_list<u32> args) { return call_i(e, vfn(e, object, 0x2C), object, args); }
    inline auto unitCastSubmarine(u32 object, std::initializer_list<u32> args) { return call_i(e, X_UNIT_CAST_SUBMARINE, object, args); }
    inline auto subPredictDepth(u32 object, std::initializer_list<u32> args) { return call_f(e, X_SUB_PREDICT_DEPTH, object, args); }
    inline auto modifierProduct(u32 object, std::initializer_list<u32> args) { return call_f(e, X_MODIFIER_PRODUCT, object, args); }
    inline auto crtInvalidParam(u32 object, std::initializer_list<u32> args) { return call_v(e, X_CRT_INVALID_PARAM, object, args); }
    inline auto releaseEffect(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 4), object, args); }
    inline auto particleLockGet(u32 object, std::initializer_list<u32> args) { return call_i(e, X_PARTICLE_LOCK_GET, object, args); }
    inline auto createEffect(u32 object, std::initializer_list<u32> args) { return call_i(e, vfn(e, object, 8), object, args); }
    inline auto vec12At(u32 object, std::initializer_list<u32> args) { return call_i(e, X_VEC12_AT, object, args); }
    inline auto nodePrependChild(u32 object, std::initializer_list<u32> args) { return call_v(e, X_NODE_PREPEND_CHILD, object, args); }
    inline auto observerUnregisterG(u32 object, u32 edx, std::initializer_list<u32> args, int kind) { return call_fc(e, X_OBSERVER_UNREGISTER_G, object, edx, args, kind); }
    inline auto msgBaseConstruct(u32 object, std::initializer_list<u32> args) { return call_v(e, X_MSG_BASE_CONSTRUCT, object, args); }
    inline auto sessionBroadcast(u32 object, std::initializer_list<u32> args) { return call_v(e, X_SESSION_BROADCAST, object, args); }
    inline auto randomUniformF(u32 object, std::initializer_list<u32> args) { return call_f(e, X_RANDOM_UNIFORM_F, object, args); }
    inline auto gunStopFiringFx(u32 object, std::initializer_list<u32> args) { return call_v(e, X_GUN_STOP_FIRING_FX, object, args); }
    inline auto ownerChecksGunClass(u32 object, std::initializer_list<u32> args) { return call_i(e, vfn(e, object, 0x1F4), object, args); }
    inline auto ownerUpdatesGunClass(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 0x1F8), object, args); }
    inline auto randomUniform(u32 object, std::initializer_list<u32> args) { return call_f(e, X_RANDOM_UNIFORM, object, args); }
    inline auto gunSetBarrelReload(u32 object, std::initializer_list<u32> args) { return call_v(e, X_GUN_SET_BARREL_RELOAD, object, args); }
    inline auto pointfxCreateWithParent(u32 object, u32 edx, std::initializer_list<u32> args) { return call_fc(e, X_POINTFX_CREATE_WITH_PARENT, object, edx, args); }
    inline auto refptrAssignG(u32 object, std::initializer_list<u32> args) { return call_v(e, X_REFPTR_ASSIGN_G, object, args); }
    inline auto gunfxSetMix(u32 object, std::initializer_list<u32> args) { return call_v(e, X_GUNFX_SET_MIX, object, args); }
    inline auto pointfxSetRelMatrix(u32 object, std::initializer_list<u32> args) { return call_v(e, X_POINTFX_SET_REL_MATRIX, object, args); }
    inline auto ownerReceivesEffect(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 0x200), object, args); }
    inline auto gunStartLoopedFx(u32 object, std::initializer_list<u32> args) { return call_v(e, X_GUN_START_LOOPED_FX, object, args); }
    inline auto gunStopLoopedFx(u32 object, std::initializer_list<u32> args) { return call_v(e, X_GUN_STOP_LOOPED_FX, object, args); }
    inline auto gameSettings(u32 object, std::initializer_list<u32> args) { return call_i(e, X_GAME_SETTINGS, object, args); }
    inline auto gunclassValueForKind(u32 object, std::initializer_list<u32> args) { return call_f(e, X_GUNCLASS_VALUE_FOR_KIND, object, args); }
    inline auto poseRefreshWorld(u32 object, std::initializer_list<u32> args) { return call_v(e, X_POSE_REFRESH_WORLD, object, args); }
    inline auto pointfxCreateFromM(u32 object, u32 edx, std::initializer_list<u32> args) { return call_fc(e, X_POINTFX_CREATE_FROM_M, object, edx, args); }
    inline auto targetAddShake(u32 object, std::initializer_list<u32> args) { return call_v(e, X_TARGET_ADD_SHAKE, object, args); }
    inline auto getShotDirection(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 0x1E0), object, args); }
    inline auto matrixLookAt(u32 object, u32 edx, std::initializer_list<u32> args, int kind) { return call_fc(e, X_MATRIX_LOOK_AT, object, edx, args, kind); }
    inline auto matrixTranspose(u32 object, std::initializer_list<u32> args) { return call_v(e, X_MATRIX_TRANSPOSE, object, args); }
    inline auto gunCreateProjectile(u32 object, std::initializer_list<u32> args) { return call_v(e, X_GUN_CREATE_PROJECTILE, object, args); }
    inline auto readCommandString(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 0x10), object, args); }
    inline auto operatorNew(u32 object, std::initializer_list<u32> args) { return call_i(e, X_OPERATOR_NEW, object, args); }
    inline auto nativeStringEqCi(u32 object, std::initializer_list<u32> args) { return call_i(e, X_NATIVE_STRING_EQ_CI, object, args); }
    inline auto torpedoShotCmdCtor(u32 object, std::initializer_list<u32> args) { return call_i(e, X_TORPEDO_SHOT_CMD_CTOR, object, args); }
    inline auto readShotCommand(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 4), object, args); }
    inline auto sizedPoolSingleton(u32 object, std::initializer_list<u32> args) { return call_i(e, X_SIZED_POOL_SINGLETON, object, args); }
    inline auto sizedPoolReturn(u32 object, std::initializer_list<u32> args) { return call_v(e, X_SIZED_POOL_RETURN, object, args); }
    inline auto nodeGetLocalMatrix(u32 object, std::initializer_list<u32> args) { return call_i(e, X_NODE_GET_LOCAL_MATRIX, object, args); }
    inline auto setLocalMatrix(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 0x38), object, args); }
    inline auto writeSnapshot(u32 object, std::initializer_list<u32> args) { return call_v(e, vfn(e, object, 0x14), object, args); }
    inline auto gunCanFire(u32 object, std::initializer_list<u32> args) { return call_i(e, X_GUN_CAN_FIRE, object, args); }
    inline auto deviceApplyScaledDamage(u32 object, std::initializer_list<u32> args) { return call_v(e, X_DEVICE_APPLY_SCALED_DAMAGE, object, args); }
    inline auto objectHasType(u32 object, std::initializer_list<u32> args) { return call_i(e, vfn(e, object, 0xC), object, args); }
    inline auto unitSetNodesVisible(u32 object, std::initializer_list<u32> args) { return call_v(e, X_UNIT_SET_NODES_VISIBLE, object, args); }
    inline auto missionCancelDestroy(u32 object, std::initializer_list<u32> args) { return call_v(e, X_MISSION_CANCEL_DESTROY, object, args); }
    inline auto unitRebuildWeaponIndex(u32 object, std::initializer_list<u32> args) { return call_v(e, X_UNIT_REBUILD_WEAPON_INDEX, object, args); }
    inline auto nodeSetVisibility(u32 object, std::initializer_list<u32> args) { return call_v(e, X_NODE_SET_VISIBILITY, object, args); }
    inline auto nodeGetNameHeader(u32 object, std::initializer_list<u32> args) { return call_i(e, X_NODE_GET_NAME_HEADER, object, args); }
    u32 poseMatrix(u32 object) const { return object + 0xCC; }
    u32 sourceIdObject(u32 object) const { return object + 0x170; }
    u32 mountVector(u32 object) const { return object + 0x94; }
    u32 anchorVector(u32 object) const { return object + offsetof(GunClass, anchorVector); }
    u32 shotDirection(u32 object) const { return object + sizeof(V3); }
    u32 shotMatrix(u32 object) const { return object + 2 * sizeof(V3); }
    u32 snapshotData(u32 object) const { return object + offsetof(TurningGun, unk_4BC); }
    u32 observerState(u32 object) const { return object + offsetof(Gun, unk_458); }
    u32 barrelEffectVector(u32 object) const { return object + offsetof(Gun, barrelEffects); }
    u32 mountFrame(u32 object) const { return object + offsetof(Mount, frame); }
    WeaponField<E, u32> parent(u32 object) const { return {e, object + 0x3C}; }
    WeaponField<E, u32> unitSource(u32 object) const { return {e, object + 0x3D0}; }
    WeaponField<E, u32> nodeRoot(u32 object) const { return {e, object + 0x30}; }
    WeaponField<E, u32> modifierState(u32 object) const { return {e, object + 0xE8}; }
    WeaponField<E, u32> lockObject(u32 object) const { return {e, object + 4}; }
    WeaponField<E, u32> lockDepth(u32 object) const { return {e, object + 0x18}; }
    WeaponField<E, u32> effectNode(u32 object) const { return {e, object + 0xC}; }
    WeaponField<E, u32> shotPattern(u32 object) const { return {e, object + 0x10}; }
    WeaponField<E, u32> patternLength(u32 object) const { return {e, object + 8}; }
    WeaponField<E, float> shotParameter(u32 object) const { return {e, object + 4}; }
    WeaponField<E, u16> messageShort(u32 object) const { return {e, object + 0x18}; }
    WeaponField<E, u8> messageFlagA(u32 object) const { return {e, object + 0x1A}; }
    WeaponField<E, u8> messageFlagB(u32 object) const { return {e, object + 0x1C}; }
    WeaponField<E, u8> messageHeld(u32 object) const { return {e, object + 0x20}; }
    WeaponField<E, u32> messageCount(u32 object) const { return {e, object + 4}; }
    WeaponField<E, u32> projectileOwnerId(u32 object) const { return {e, object + 0x58}; }
    WeaponField<E, u32> projectileSide(u32 object) const { return {e, object + 0x54}; }
    struct VectorView { WeaponField<E, float> x, y, z; };
    VectorView vector(u32 a) const { return {{e,a}, {e,a+4}, {e,a+8}}; }
    WeaponArray<E, float> floats(u32 address) const { return {e, address}; }
    WeaponArray<E, u32> words(u32 address) const { return {e, address}; }
    auto enterCriticalSection(u32 a) { return call_v(e, e.r32(IAT_ENTER_CS), 0, {a}); }
    auto leaveCriticalSection(u32 a) { return call_v(e, e.r32(IAT_LEAVE_CS), 0, {a}); }
    auto incrementReference(u32 a) { return call_i(e, e.r32(IAT_INTERLOCKED_INC), 0, {a}); }
    void setAnchor(u32 effect, u32 slot, u32 anchor) { call_v(e, e.r32(slot), effect, {anchor}); }
    u32 anchorSlot(u32 effect) { return e.r32(effect) + 0x2C; }
    u32 destroyedCallback(u32 gun) { return vfn(e, gun, 0x1B4); }
    void clearDestroyed(u32 callback, u32 gun) { call_v(e, callback, gun, {0u}); }
    u32 referenceCount(u32 node) const { return node + 4; }
    u32 playerEntity() const { return e.r32(G_PLAYER_ENTITY); }
    u32 playerUnit() const { return e.r32(G_PLAYER_UNIT); }
    u32 gameAddress() const { return e.r32(G_GAME); }
    u32 modifiersAddress() const { return e.r32(G_MODS); }
    bool modifiersEnabled() const { return e.r8(G_MOD_ON) != 0; }
    u32 unk_F876A4() const { return e.r32(G_F876A4); }
    WeaponField<E,u32> reference(u32 address) const { return {e,address}; }
    void setTriggerMessageTable(u32 message) { e.w32(message, ::game::exe::vtable::TriggerMessage); }
    void setBaseMessageTable(u32 message) { e.w32(message, ::game::exe::vtable::Message); }
    void readTypeString(u32 reader, u32 out) { readCommandString(reader, {0, ::game::exe::var::strings::type, 0, out}); }
    bool isTorpedoCommand(u32 string) { return (nativeStringEqCi(string, {::game::exe::var::text::torpedo}) & 0xff) != 0; }
};

// 0x4142E0 retains the dot product in x87 until the final component store.
template<class R, class E>
inline V3 clean_transform_point(E& e, const V3& point, u32 matrix) {
    WeaponHost<E> host{e};
    const auto entries = host.floats(matrix);
    auto component = [&](unsigned column) {
        R sum = R(point.y) * R(entries[4 + column].get());
        sum = sum + R(point.x) * R(entries[0 + column].get());
        sum = sum + R(point.z) * R(entries[8 + column].get());
        return bal::st(sum + R(entries[12 + column].get()));
    };
    return {component(0), component(1), component(2)};
}

// 0x413920 stores only after accumulating all four products.
template<class R>
inline M44 clean_multiply(const M44& left, const M44& right) {
    M44 result;
    for (unsigned row = 0; row < 4; ++row) {
        for (unsigned col = 0; col < 4; ++col) {
            const float* a = &left.m[row * 4];
            R sum = R(a[1]) * R(right.m[col + 4]) + R(a[0]) * R(right.m[col]);
            sum = sum + R(a[2]) * R(right.m[col + 8]);
            result.m[row * 4 + col] = bal::st(sum + R(a[3]) * R(right.m[col + 12]));
        }
    }
    return result;
}
inline M44 clean_mount_product(const M44& left, const M44& right) {
    if (pc_mode() == PC53) return clean_multiply<double>(left, right);
    return clean_multiply<bal::F24>(left, right);
}

// 0x42B2F0 spills the squared length before comparing it with the qword threshold.
inline float clean_threshold_length(const V3& delta) {
    const float squared = pc_mode() == PC53 ? bal::lensq_st<double>(delta.x, delta.y, delta.z)
                                            : bal::lensq_st<bal::F24>(delta.x, delta.y, delta.z);
    return squared > 1.e-10 ? crt_sqrt(squared) : 0.0f;
}

// 0x00727D30 Gun_AnyBarrelReadyWithin
template <class E>
inline bool clean_gun_any_barrel_ready_within_727d30(E& e, u32 gunAddress, float seconds) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    const i32 barrelCount = (i32)gun.barrelCount;
    const u32 timers = gun.reloadTimers;
    for (i32 i = 0; i < barrelCount; ++i)
        if (seconds >= host.floats(timers)[i]) return true;
    return false;
}

// 0x00729A80 Gun_CanFire
template <class E> inline u8 clean_gun_can_fire_729a80(E& e, u32 g, u32 chk) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(g);
    if (host.bulletRecord(gun.bulletRecord).projectileClass == 0) return 0;
    if (gun.destroyed != 0) return 0;
    if ((i32)gun.unk_358 > 0) return 0;
    const u8 bl = (u8)chk;
    if (bl != 0 && (gun.unk_450 > 0.0f || gun.triggerDelay > 0.0f)) return 0;
    const u32 k = host.gunClass(gun.gunClass).weaponKind;
    if (weapon_kind_is_artillery_6d1e50(k) != 0 && host.unit(gun.owner).unk_6F8 > 0.0f) return 0;
    if (k == weapon_kind::torpedo && host.unit(gun.owner).unk_6FC > 0.0f) return 0;
    pose_refresh(e, g);
    if (1.0f > gun.positionY) {
        if ((host.gunIsAaKind(g, {}) & 0xFF) != 0) return 0;
        if ((host.gunIsArtilleryKind(g, {}) & 0xFF) != 0) return 0;
    }
    const i32 n = (i32)gun.barrelCount;
    for (i32 i = 0; i < n; ++i) {
        if (bl == 0) return 1;
        if (0.0f >= gun.reloadTimers[i]) return 1;
    }
    return 0;
}

// 0x00729BC0 Gun_BotSlotAcceptsTarget
template <class E> inline u8 clean_gun_bot_slot_accepts_729bc0(E& e, u32 g, u32 t) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(g);
    u32 slot = 0;
    if (host.gunClass(gun.gunClass).weaponKind == weapon_kind::lightArtilleryFlak && host.unitHasType(t, 0xFu)) slot = 1;
    if (t == 0) return 0;
    if (host.unitHasType(t, 5u) && host.unit(t).unk_54 == 2) return 0;
    pose_refresh(e, t);
    pose_refresh(e, g);
    const u32 cls = gun.gunClass;
    const float len = clean_threshold_length(V3{gun.positionX - host.unit(t).positionX, gun.positionY - host.unit(t).positionY,
                                               gun.positionZ - host.unit(t).positionZ});
    const u32 rec = host.bulletRecord(host.gunClass(cls).bulletRecords + slot * sizeof(BulletRecord)).projectileClass;
    if (len > host.projectileClass(rec).range) return 0;
    u32 bot;
    const u32 k = host.projectileClass(rec).kind;
    if (k >= ammo_kind::kind4 && k <= ammo_kind::kind7) bot = gun.botSlot4;
    else if (k >= ammo_kind::kind1 && k <= ammo_kind::kind3) bot = gun.botSlot1;
    else if (k == ammo_kind::kind16) bot = gun.botSlot16;
    else if (k == ammo_kind::torpedo) bot = gun.torpedoTarget;
    else if (k == ammo_kind::kind11) bot = host.gunClass(cls).weaponKind == weapon_kind::depthChargeLauncher ? gun.unk_3A4 : gun.unk_3A0;
    else return 0;
    if (bot == 0) return 0;
    return (u8)host.botAcceptsTarget(bot, {t});
}

// 0x00729F10 Gun_IsOperational
template <class E>
inline u32 clean_gun_is_operational_729f10(E& e, u32 gunAddress) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    return (host.unit(gun.owner).unk_720 == 0 && gun.destroyed == 0 && gun.inactive == 0) ? 1u : 0u;
}

// 0x0072C170 Gun_ComputeAimForTarget
template <class R, class E>
inline void clean_compute_aim_t(E& e, u32 unit, u32 deviceClass, u32 entity, u32 startPoint, u32 endPoint, float launchSpeed, u32 a5) {
    WeaponHost<E> host{e};
    const u32 dc = host.deviceClassResolveActivate(deviceClass, deviceClass & 0xFFFFFF00u, {});
    const u32 bc = host.bulletRecord(host.deviceClass(dc).bulletRecords).projectileClass;
    if (bc == 0) return;
    pose_refresh(e, entity);
    using Arithmetic = std::conditional_t<std::is_same_v<R, double>, double, bal::F24>;
    const V3 p0 = clean_transform_point<Arithmetic>(e, v3_load(e, startPoint), host.poseMatrix(entity));
    pose_refresh(e, entity);
    const V3 p1 = clean_transform_point<Arithmetic>(e, v3_load(e, endPoint), host.poseMatrix(entity));
    const float stepSeconds = (float)((R)1 / ((R)host.projectileClass(bc).unk_5C * (R)30.0));
    const V3 D{p1.x - p0.x, p1.y - p0.y, p1.z - p0.z};
    const float displacement[] = {D.x, D.y, D.z};
    float normalized[3];
    bal::vnorm_419510<Arithmetic>(normalized, displacement);
    const V3 n{normalized[0], normalized[1], normalized[2]};
    const float vx = launchSpeed * n.x, vz = n.z * launchSpeed;
    float vy = n.y * launchSpeed;
    float stepCount = 0.0f;
    float previousY = (float)((R)p0.y + (R)0.009999999776482582);
    float trajectoryX = p0.x, trajectoryY = p0.y, trajectoryZ = p0.z;
    if (p0.y > p1.y) {
        const float sx = vx * stepSeconds, sz = stepSeconds * vz;
        const R gdt = (R)stepSeconds * (R)9.8100004196167;
        const R g2 = (R)stepSeconds * gdt * (R)0.5;
        R y = (R)trajectoryY;
        for (;;) {
            previousY = trajectoryY;
            const float sy = (float)((R)vy * (R)stepSeconds);
            trajectoryX = sx + trajectoryX;
            trajectoryY = (float)(y + (R)sy);
            trajectoryZ = sz + trajectoryZ;
            trajectoryY = (float)((R)trajectoryY - g2);
            vy = (float)((R)vy - gdt);
            stepCount = (float)((R)stepCount + (R)1.0);
            y = (R)trajectoryY;
            if (!(y > (R)p1.y)) break;
        }
    }
    const R num = (R)trajectoryY - (R)p1.y;
    const R den = (R)trajectoryY - (R)previousY;
    const float crossingFraction = (float)(num / den);
    const float csx = vx * stepSeconds, csz = vz * stepSeconds;
    trajectoryX = trajectoryX - csx * crossingFraction;
    trajectoryZ = trajectoryZ - csz * crossingFraction;
    float t = stepCount - crossingFraction;
    t = (float)((R)t * (R)0.03333333507180214);
    const u32 mk = e.local_mark();
    const u32 lc = e.local(16), lp0 = e.local(16), ldir = e.local(16), l48a = e.local(16), ones = e.local(16);
    host.vector(lc).x = csx; host.vector(lc).y = D.y; host.vector(lc).z = csz;
    const u32 u = host.getVelocity(entity, {lc});
    const V3 uv{host.vector(u).x * t, host.vector(u).y * t, t * host.vector(u).z};
    const V3 q0{uv.x + p0.x, uv.y + p0.y, uv.z + p0.z};
    v3_store(e, lp0, q0);
    const V3 c{p1.x - trajectoryX, p1.y - p1.y, p1.z - trajectoryZ};
    host.vector(l48a).x = trajectoryX; host.vector(l48a).y = trajectoryY; host.vector(l48a).z = trajectoryZ;
    const u32 w = host.getVelocity(entity, {l48a});
    const V3 wv{t * host.vector(w).x, host.vector(w).y * t, t * host.vector(w).z};
    const V3 m{wv.x + c.x, wv.y + c.y, wv.z + c.z};
    v3_store(e, l48a, m);
    const V3 tg{m.x + p1.x, m.y + p1.y, m.z + p1.z};
    const V3 d{tg.x - q0.x, tg.y - q0.y, tg.z - q0.z};
    const float yy = d.y * d.y, xx = d.x * d.x, zz = d.z * d.z;
    const float sum = (float)((R)yy + (R)xx + (R)zz);
    const float len = crt_sqrt(sum);
    const float inv = (len > 0.0f) ? (float)((R)1 / (R)len) : 0.0f;
    const V3 dir{d.x * inv, d.y * inv, inv * d.z};
    v3_store(e, ldir, dir);
    const u32 proj = host.createProjectile(bc, {0u, host.unit(unit).unk_54, lp0, ldir, a5, 0u, 0u});
    if (proj != 0) {
        host.projectile(proj).velocityX = dir.x * launchSpeed;
        host.projectile(proj).velocityY = dir.y * launchSpeed;
        host.projectile(proj).velocityZ = launchSpeed * dir.z;
        u32 owner = 0, src = unit;
        if (host.unitHasType(unit, 0xFu)) {
            owner = unit;
            if (host.unit(unit).unk_914 > 0.0f) src = host.unitSource(host.unit(unit).unk_9D4);
        }
        host.projBindOwner(proj, {owner});
        host.projectile(proj).unk_14 = host.sourceId(host.sourceIdObject(src), {});
        host.projectile(proj).unk_18 = host.unit(src).unk_54;
        host.projectile(proj).unk_1C = host.unit(src).unk_180;
        v3_store(e, lc, V3{0.0f, 0.0f, 0.0f});
        v3_store(e, ones, V3{1.0f, 1.0f, 1.0f});
        host.setProjectileVectors(proj, {ones, lc});
    }
    e.local_release(mk);
}
template <class E>
inline void clean_gun_compute_aim_72c170(E& e, u32 unit, u32 deviceClass, u32 entity, u32 startPoint, u32 endPoint, float launchSpeed, u32 a5) {
    if (pc_mode() == PC53) clean_compute_aim_t<double>(e, unit, deviceClass, entity, startPoint, endPoint, launchSpeed, a5);
    else clean_compute_aim_t<float>(e, unit, deviceClass, entity, startPoint, endPoint, launchSpeed, a5);
}

// 0x0072DD20 Gun_PlatformMountFrame
template <class E> inline u32 clean_gun_platform_mount_frame_72dd20(E& e, u32 g, u32 out) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(g);
    const u32 vec = host.mountVector(host.unit(gun.owner).unk_538);
    const u32 idx = gun.mountIndex;
    if (!((i32)idx < (i32)host.pointerVector(vec).count)) host.ptrArrayResize(vec, {idx + 1});
    const u32 plat = host.words(host.pointerVector(vec).data)[idx];
    for (u32 i = 0; i < 16; ++i) host.words(out)[i] = host.words(host.mountFrame(plat))[i];
    const u32 p = gun.unk_3C;
    if (p == 0 || !host.unitHasType(p, 0x46u)) return out;
    const u32 q = host.parent(gun.unk_3C);
    if (q == 0 || !host.unitHasType(q, 0x44u)) return out;
    const u32 s = gun.unk_3C;
    pose_refresh(e, s);
    M44 A, B, T;
    m44_load(e, out, A);
    m44_load(e, host.poseMatrix(s), B);
    T = clean_mount_product(A, B);
    const float h = host.landscapeFwdHeight(host.parent(gun.unk_3C), {bitsf(T.m[12]), bitsf(T.m[14])});
    T.m[13] = 0.0f > h ? 0.0f : h;
    const u32 inv = host.poseAffineInverse(gun.unk_3C, {});
    M44 I;
    m44_load(e, inv, I);
    const M44 R = clean_mount_product(T, I);
    for (int i = 0; i < 16; ++i) host.words(out)[i] = x87_fcopy(bitsf(R.m[i]));
    return out;
}

// 0x0072B2D0 Gun_UpdateBarrelRecoil
template <class E>
inline void clean_barrel_recoil_72b2d0(E& e, u32 gunAddress, float dt) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    if (gun.meshRoot != 0) {
        const u32 unit = gun.owner;
        bool go = host.unit(unit).unk_5D != 0;
        if (!go) go = host.unitHasType(unit, 8u);
        if (go && host.nodeRoot(gun.meshRoot) != 0) {
            const u32 node = gun.yawNode;
            if ((host.sceneNode(node).unk_5C & 2) == 0) host.nodeRefreshWorld(node, {});
            if (0.0f > host.sceneNode(node).unk_124) clean_wreck_vis_7297b0(e, gunAddress);
            else clean_show_mesh_holder_729870(e, gunAddress);
        }
    }
    host.gunSyncAnimClock(gunAddress, {bitsf(dt)});
    const float kStep = 0.00833333377f;   // 0xCEF0B8 (= qword 0xCFDF80)
    for (u32 i = 0;; ++i) {
        const u32 barrelsBegin = gun.barrelsBegin;
        if (barrelsBegin == 0) break;
        if (i >= (u32)vec_count(barrelsBegin, gun.barrelsEnd, sizeof(Barrel))) break;
        const auto barrel = host.barrel(barrelsBegin + sizeof(Barrel) * i);
        const float initialVelocity = barrel.velocity;
        if (initialVelocity == 0.0f) {          // ucomiss == (khong NaN)
            barrel.moving = 0;
            continue;
        }
        barrel.moving = 1;
        float elapsed = barrel.elapsed + dt;
        barrel.elapsed = elapsed;
        if (!(elapsed >= kStep)) continue;      // fcompi: NaN -> CF -> bo qua
        do {
            elapsed = barrel.elapsed - kStep;
            const float velocity = barrel.velocity;
            barrel.elapsed = elapsed;
            if (0.0f > velocity) {
                const float position = velocity + barrel.position;
                barrel.position = position;
                const u32 gunClass = gun.gunClass;
                barrel.velocity = velocity * host.gunClass(gunClass).recoilMultiplier;
                const u32 updatedClass = gun.gunClass;
                if (host.gunClass(updatedClass).recoilLimit >= barrel.position) barrel.velocity = host.gunClass(updatedClass).returnVelocity;
            } else {
                const float position = velocity + barrel.position;
                barrel.position = position;
                if (position >= 0.0f) {
                    barrel.position = 0.0f;
                    barrel.velocity = 0.0f;
                    barrel.elapsed = 0.0f;
                }
            }
        } while (barrel.elapsed >= kStep);
    }
}

// 0x0072BF10 Gun_CreateProjectile
template <class E> inline u32 clean_gun_create_projectile_72bf10(E& e, u32 gunAddress, u32 a1, u32 a2, u32 a3) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    u32 near_player = 0;
    if (gun.unk_3FC == 0) {
        const u32 p = host.playerEntity();
        if (p != 0 && host.unitHasType(p, 6u)) {
            const u32 pl = host.playerEntity();
            pose_refresh(e, pl);
            const u32 pl2 = host.playerEntity();
            const V3 d{gun.shotX - host.unit(pl).positionX, gun.shotY - host.unit(pl).positionY,
                       gun.shotZ - host.unit(pl).positionZ};
            const float delta[] = {d.x, d.y, d.z};
            const float distanceSquared = pc_mode() == PC53 ? bal::vlensq_4193e0<double>(delta)
                                                          : bal::vlensq_4193e0<bal::F24>(delta);
            if (22500.0f > distanceSquared && gun.owner != pl2) near_player = 1;
        }
    }
    const u32 cls = host.bulletRecord(gun.bulletRecord).projectileClass;
    const u32 owner = gun.owner;
    const ProjectileCreateArgs args{0, host.unit(owner).unk_54, {a1}, {a2}, a3,
                                    near_player, gun.unk_41C};
    const u32 proj = host.createProjectile(cls, {args.unk_00, args.ownerId, args.position.address, args.direction.address,
                             args.unk_10, args.nearPlayer, args.unk_18});
    host.projectileOwnerId(host.projectile(proj).unk_CC) = gun.entityId;
    host.projectileSide(host.projectile(proj).unk_CC) = host.unit(gun.owner).unk_54;
    host.gunReceivesProjectile(gunAddress, {proj});
    gun.unk_474 = host.unk_F876A4();
    const u32 mk = e.local_mark();
    if (host.gunClass(gun.gunClass).inheritVelocity != 0) {
        const u32 o = gun.owner;
        const u32 tmp = e.local(16);
        const u32 v = host.getVelocity(o, {tmp});
        host.projectile(proj).unk_48 = host.vector(v).x;
        host.projectile(proj).unk_4C = host.vector(v).y;
        host.projectile(proj).unk_50 = host.vector(v).z;
        host.projectile(proj).velocityX = host.projectile(proj).unk_48 + host.projectile(proj).velocityX;
        host.projectile(proj).velocityY = host.projectile(proj).unk_4C + host.projectile(proj).velocityY;
        host.projectile(proj).velocityZ = host.projectile(proj).unk_50 + host.projectile(proj).velocityZ;
    }
    const i32 n = (i32)gun.unk_43C;
    if (n != 1) host.setProjectileScale(proj, {bitsf((float)n)});
    const u32 ones = e.local(16), zeros = e.local(16);
    v3_store(e, ones, V3{1.0f, 1.0f, 1.0f});
    v3_store(e, zeros, V3{0.0f, 0.0f, 0.0f});
    host.setProjectileVectors(proj, {ones, zeros});
    e.local_release(mk);
    const u32 side = gun.unk_1AC;
    host.projectile(proj).unk_1C = side;
    if (side == 8 && host.unitHasType(gunAddress, 0x21u)) {
        u32 b = gun.owner;
        if (b != 0 && host.unitHasType(b, 0xFu) && host.unit(b).unk_914 > 0.0f)
            b = host.unitSource(host.unit(b).unk_9D4);
        host.projectile(proj).unk_1C = host.unit(b).unk_1B0;
    }
    return host.ownerRegisterProjectile(gun.owner, {proj});
}

// 0x0072C970 Gun_TorpedoSwimDepth
template <class E>
inline float clean_gun_torpedo_swim_depth_72c970(E& e, u32 gunAddress) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    const float fallbackDepth = -2.5f;
    const u32 owner = gun.owner;
    if (owner == 0) return fallbackDepth;
    if (!host.unitHasType(owner, 8u)) return fallbackDepth;
    if (gun.torpedoTarget == 0) return fallbackDepth;
    if (host.gunClass(gun.gunClass).weaponKind != weapon_kind::torpedo) return fallbackDepth;
    const u32 target = gun.torpedoTarget;
    u32 submarine = host.entityAsKind08(host.targetEntity(target, {}), {});
    if (submarine == 0) {
        const u32 k = host.entityAsKind06(gun.owner, {});
        if (k == 0) return fallbackDepth;
        const u32 q = host.unit(k).unk_738;
        submarine = host.unitCastSubmarine(host.resolveTarget(q, {}), {});
        if (submarine == 0) return fallbackDepth;
    }
    const u32 projectileClass = host.bulletRecord(host.gunClass(gun.gunClass).bulletRecords).projectileClass;
    if (projectileClass == 0 || host.projectileClass(projectileClass).kind != ammo_kind::torpedo) return fallbackDepth;
    pose_refresh(e, gunAddress);
    const V3 gunPosition = v3_load(e, gun.positionX.address);
    pose_refresh(e, submarine);
    const V3 subPosition = v3_load(e, host.unit(submarine).positionX.address);
    const float distance = clean_threshold_length(V3{subPosition.x - gunPosition.x, subPosition.y - gunPosition.y, subPosition.z - gunPosition.z});
    const float travelTime = distance / host.projectileClass(projectileClass).travelSpeed;
    return host.subPredictDepth(submarine, {bitsf(travelTime)});
}

// 0x0072CF00 Gun_SetBarrelReloadTimer
template <class E>
inline void clean_gun_set_barrel_reload_timer_72cf00(E& e, u32 gunAddress, u32 barrelIndex, float seconds, u32 updateBoth) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    if (3.40282347e+38f > seconds) {
        float reloadModifier = 1.0f;
        const u32 modifiers = host.modifiersAddress();
        if (host.modifiersEnabled() && host.modifierState(modifiers) != 0)
            reloadModifier = host.modifierProduct(modifiers, {8u, gun.owner});
        seconds = seconds / reloadModifier;
    }
    gun.reloadTimers[barrelIndex] = seconds;
    if ((u8)updateBoth != 0) gun.secondaryTimers[barrelIndex] = seconds;
    const u32 effectVector = host.barrelEffectVector(gunAddress);
    const u32 effectsBegin = gun.effectsBegin;
    if (effectsBegin == 0) return;
    if (((i32)(host.effectVector(effectVector).unk_08 - effectsBegin) >> 2) == 0) return;
    if (seconds > 0.0f) {
        if (!(barrelIndex < (u32)((i32)(host.effectVector(effectVector).unk_08 - effectsBegin) >> 2))) host.crtInvalidParam(0, {});
        if (host.words(host.effectVector(effectVector).unk_04)[barrelIndex] == 0) return;
        const u32 p = vec_at_728110(e, effectVector, barrelIndex);
        const u32 o = host.reference(p);
        if (o == 0) return;
        host.releaseEffect(o, {1u});
        host.reference(p) = 0;
        return;
    }
    if (!(barrelIndex < (u32)((i32)(host.effectVector(effectVector).unk_08 - effectsBegin) >> 2))) host.crtInvalidParam(0, {});
    if (host.words(host.effectVector(effectVector).unk_04)[barrelIndex] != 0) return;
    const u32 criticalSection = host.lockObject(host.particleLockGet(0, {}));
    if (criticalSection != 0) {
        host.enterCriticalSection(criticalSection);
        host.lockDepth(criticalSection) = host.lockDepth(criticalSection) + 1;
    }
    const u32 factory = host.gunClass(gun.gunClass).reloadEffectFactory;
    const u32 p = vec_at_728110(e, effectVector, barrelIndex);
    host.reference(p) = host.createEffect(factory, {0u, bitsf(1.0f)});
    const u32 effect = host.effectNode(host.reference(vec_at_728110(e, effectVector, barrelIndex)));
    const u32 slot = host.anchorSlot(effect);
    const u32 anchor = host.vec12At(host.anchorVector(gun.gunClass), {barrelIndex});
    host.setAnchor(effect, slot, anchor);
    host.nodePrependChild(gun.effectParent, {host.effectNode(host.reference(vec_at_728110(e, effectVector, barrelIndex)))});
    host.incrementReference(host.referenceCount(host.effectNode(host.reference(vec_at_728110(e, effectVector, barrelIndex)))));
    if (criticalSection != 0) {
        host.lockDepth(criticalSection) = host.lockDepth(criticalSection) - 1;
        host.leaveCriticalSection(criticalSection);
    }
}

// 0x0072D2C0 Gun_SetTriggerHeld
template <class E>
inline void clean_gun_set_trigger_held_72d2c0(E& e, u32 gunAddress, u32 held) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    const u32 u = gun.owner;
    u8 bl = 0;
    if (u != 0 && host.unit(u).unk_5D == 0 && gun.inactive == 0) bl = (u8)held;
    if (bl == 0 && gun.observer != 0) {
        host.observerUnregisterG(gun.observer, host.observerState(gunAddress), {}, RET_VOID);
        gun.observer = 0;
    }
    if (gun.triggerHeld == bl) return;
    if (host.unitHasType(gunAddress, 0x23u)) {
        const u32 mk = e.local_mark();
        const u32 m = e.local(0x30);
        host.msgBaseConstruct(m, {0xAFu});
        host.messageShort(m) = 0;
        host.messageFlagA(m) = 0;
        host.messageCount(m) = 1;
        host.messageFlagB(m) = 0;
        host.setTriggerMessageTable(m);
        host.messageHeld(m) = bl;
        host.sessionBroadcast(gunAddress, {m, 0u});
        host.setBaseMessageTable(m);
        e.local_release(mk);
    }
    gun.triggerHeld = bl;
    if (bl != 0) gun.triggerDelay = host.randomUniformF(1u, {0u, bitsf(0.119999997f)});
    else host.gunStopFiringFx(gunAddress, {});
}

// 0x0072D520 Gun_RearmBarrel
template <class E>
inline void clean_gun_rearm_barrel_72d520(E& e, u32 gunAddress, u32 barrel, u32 randomizeReload) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    const u32 unit = gun.owner;
    if ((host.ownerChecksGunClass(unit, {gun.gunClass}) & 0xFF) != 0) {
        const u32 u2 = gun.owner;
        host.ownerUpdatesGunClass(u2, {gun.gunClass});
        if ((randomizeReload & 0xFF) == 0) return;
        const u32 bulletRecord = gun.bulletRecord;
        const float reloadSeconds = host.randomUniform(1u, {host.bulletRecord(bulletRecord).reloadMin, host.bulletRecord(bulletRecord).reloadMax});
        host.gunSetBarrelReload(gunAddress, {barrel, bitsf(reloadSeconds), 1u});
        return;
    }
    host.gunSetBarrelReload(gunAddress, {barrel, 0x7F7FFFFFu, 0u});
}

// 0x0072F830 Gun_SpawnShotAndEffects
template <class E>
inline void clean_gun_spawn_shot_and_effects_72f830(E& e, u32 gunAddress, u32 a1, u32 pos, u32 a3, u32 flag) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    const u32 mk = e.local_mark();
    u32 ws = gun.unk_1AC;
    if (ws == 8 && host.unitHasType(gunAddress, 0x21u)) ws = host.unit(gun.owner).unk_1B0;
    const bool own = ws == host.game(host.gameAddress()).unk_18EC;
    const u32 M = e.local(0x40);
    const u32 out = e.local(0x10);
    if (gun.triggerHeld != 0) {
        u32 eff = gun.bulletRecord;
        if (host.bulletRecord(eff).continuousFireEffect != 0) {
            ident_with_pos(e, M, host.vector(pos).x, host.vector(pos).y, host.vector(pos).z);
            const u32 slot = gun.continuousEffect.address;
            if (host.reference(slot) == 0) {
                const u32 parent = gun.effectParent;
                const u32 ref = refptr_copy_arg(e, host.bulletRecord(eff).continuousFireEffect);
                const u32 r = host.pointfxCreateWithParent(out, parent, {ref, M, 1u, 0u, 0u});
                host.refptrAssignG(slot, {r});
                refptr_release_tmp(e, host.reference(out));
                const float mix = host.unit(gun.owner).unk_6B4 != 0 ? 0.0f : 1.0f;
                host.gunfxSetMix(host.reference(slot), {bitsf(mix)});
            } else {
                host.pointfxSetRelMatrix(host.reference(slot), {M});
            }
            const u32 u = gun.owner;
            host.ownerReceivesEffect(u, {gunAddress, 0u});
        }
        eff = gun.bulletRecord;
        if (host.bulletRecord(eff).continuousRumble != 0) {
            if (own) {
                if (gun.loopEffectActive == 0) {
                    host.gunStartLoopedFx(eff, {gunAddress});
                    gun.loopEffectActive = 1;
                }
            } else if (gun.loopEffectActive != 0) {
                host.gunStopLoopedFx(eff, {gunAddress});
                gun.loopEffectActive = 0;
            }
        }
    }
    {
        const u32 eff = gun.bulletRecord;
        if (host.bulletRecord(eff).fireEffect != 0) {
            ident_with_pos(e, M, host.vector(pos).x, host.vector(pos).y, host.vector(pos).z);
            const u32 parent = gun.effectParent;
            const u32 ref = refptr_copy_arg(e, host.bulletRecord(eff).fireEffect);
            const u32 r = host.pointfxCreateWithParent(out, parent, {ref, M, 1u, 0u, 0u});
            const u32 fx = host.reference(r);
            const u32 tmp = host.reference(out);
            if (tmp != 0) {
                refptr_release_tmp(e, tmp);
                host.reference(out) = 0;
            }
            if (fx != 0) {
                host.effect(fx).unk_09 = 1;
                const float mix = host.unit(gun.owner).unk_6B4 != 0 ? 0.0f : 1.0f;
                host.gunfxSetMix(fx, {bitsf(mix)});
            }
            const u32 u = gun.owner;
            host.ownerReceivesEffect(u, {gunAddress, fx});
        }
    }
    const u32 k = host.gunClass(gun.gunClass).weaponKind;
    if (k == weapon_kind::lightArtillery || k == weapon_kind::mediumArtillery || k == weapon_kind::heavyArtillery || k == weapon_kind::lightArtilleryFlak) {
        const float r = host.randomUniform(1u, {bitsf(0.075000003f), bitsf(0.224999994f)});
        host.unit(gun.owner).unk_6F8 = r;
    }
    if (host.gunClass(gun.gunClass).weaponKind == weapon_kind::torpedo) {
        const u32 s = host.gameSettings(0, {});
        const float v = host.gunclassValueForKind(s, {gun.owner});
        host.unit(gun.owner).unk_6FC = v;
    }
    if (own && host.game(host.gameAddress()).camera != 0 && host.bulletRecord(gun.bulletRecord).fireRumble != 0) {
        const u32 cam = host.game(host.gameAddress()).camera;
        if (host.camera(cam).unk_C8 == 0) host.poseRefreshWorld(cam, {});
        const float x = host.camera(cam).unk_FC, y = host.camera(cam).unk_100, z = host.camera(cam).unk_104;
        for (int i = 0; i < 16; ++i) host.floats(M)[i] = (i % 5 == 0) ? 1.0f : 0.0f;
        host.floats(M)[12] = x;
        host.floats(M)[13] = y;
        host.floats(M)[14] = z;
        const u32 mgr = host.game(host.gameAddress()).unk_19EC;
        const u32 ref = refptr_copy_arg(e, host.bulletRecord(gun.bulletRecord).fireRumble);
        const u32 r = host.pointfxCreateFromM(out, mgr, {ref, M, 0u, 0u});
        const u32 fx = host.reference(r);
        refptr_release_tmp(e, host.reference(out));
        host.effect(fx).unk_09 = 1;
    }
    {
        const u32 eff = gun.bulletRecord;
        if (!(host.bulletRecord(eff).cameraShake == 0.0f) && host.game(host.gameAddress()).camera != 0) {
            const u32 pl = host.playerUnit();
            if (pl != 0) {
                u32 a = host.unitHasType(pl, 0x18u) ? host.unit(host.playerUnit()).unk_3D0
                                                                            : host.playerUnit();
                if (gun.owner == a)
                    host.targetAddShake(host.game(host.gameAddress()).camera, {bitsf(host.bulletRecord(gun.bulletRecord).cameraShake)});
            }
        }
    }
    u32 fl = (u8)flag;
    bool fire = true;
    if (gun.unk_440 != 0xFFFFFFFFu) {
        const u32 v = host.words(host.shotPattern(gun.unk_3B4))[gun.unk_444];
        if (v == 0) fire = false;
        else fl = (v >> 1) & 1;
    }
    {
        const i32 n = (i32)(host.patternLength(gun.unk_3B4) * gun.unk_43C);
        const i32 a = (i32)(gun.unk_444 + 1);
        gun.unk_444 = (u32)((n == 0 || (n == -1 && a == (i32)0x80000000)) ? 0 : a % n);   // exe: #DE khi n = 0
    }
    const u32 eff = gun.bulletRecord;
    if (host.bulletRecord(eff).projectileClass == 0 || !fire) { e.local_release(mk); return; }
    if (host.game(host.gameAddress()).unk_1FE4 == 2) {
        const u32 kk = host.projectileClass(host.bulletRecord(eff).projectileClass).kind;
        if ((kk >= ammo_kind::kind8 && kk <= ammo_kind::kind15) || kk == ammo_kind::kind18 || kk == ammo_kind::kind19) { e.local_release(mk); return; }
    }
    // khung: F = [-0ACh] eye/huong moi (12) | S [-0A0h] (huong tu vt[1E0h]) | Mat [-94h] (LookAt, 64 byte)
    const u32 F = e.local(0x60);
    const u32 S = host.shotDirection(F), Mat = host.shotMatrix(F);
    host.getShotDirection(gunAddress, {S, a3});
    const u32 cls = gun.gunClass;
    if ((i32)host.gunClass(cls).shotsPerTrigger > 1) {
        host.vector(F).x = 0.0f;
        host.vector(F).y = 0.0f;
        host.vector(F).z = 0.0f;
        host.matrixLookAt(Mat, F, {S, bitsf(0.0f), bitsf(1.0f), bitsf(0.0f)}, RET_VOID);
        host.matrixTranspose(Mat, {});
        for (i32 i = 0; i < (i32)host.gunClass(gun.gunClass).shotsPerTrigger; ++i) {
            const i32 cnt = (i32)host.gunClass(gun.gunClass).shotsPerTrigger;
            float a;
            if (pc_mode() == PC53) a = (float)(((double)i * 6.2831854820251465) / (double)cnt);
            else a = ((float)i * 6.28318548f) / (float)cnt;
            const float s = x87_sin(a);
            const float u0 = host.floats(Mat)[4] * s, u1 = host.floats(Mat)[5] * s, u2 = host.floats(Mat)[6] * s;
            const float sp = host.gunClass(gun.gunClass).multiBulletConeAngle;
            const float uu0 = u0 * sp, uu1 = u1 * sp, uu2 = u2 * sp;
            const float c = x87_cos(a);
            const float v0 = host.floats(Mat)[0] * c, v1 = host.floats(Mat)[1] * c, v2 = host.floats(Mat)[2] * c;
            const float sp2 = host.gunClass(gun.gunClass).multiBulletConeAngle;
            const float w0 = host.vector(S).x + v0 * sp2, w1 = host.vector(S).y + v1 * sp2, w2 = host.vector(S).z + v2 * sp2;
            host.vector(F).x = w0 + uu0;
            host.vector(F).y = w1 + uu1;
            host.vector(F).z = w2 + uu2;
            host.gunCreateProjectile(gunAddress, {a1, F, fl});
        }
    } else {
        host.gunCreateProjectile(gunAddress, {a1, S, fl});
    }
    if (host.unitHasType(gunAddress, 0x24u)) {
        const u32 kind = host.gunClass(gun.gunClass).weaponKind;
        const u32 x = host.turningGun(gunAddress).unk_4D0;
        u32 b;
        float f;
        if (kind == weapon_kind::flak) {
            f = host.shotParameter(gun.unk_41C);
            b = 1;
        } else if (kind == weapon_kind::lightArtilleryFlak) {
            b = gun.unk_3FC == 1 ? 1u : 0u;
            f = b ? host.shotParameter(gun.unk_41C) : 0.0f;
        } else {
            b = 0;
            f = 0.0f;
        }
        const u32 msg = e.local(0x40);
        const u32 args[7] = {gunAddress, x, 1u, gun.throwA, gun.throwB, b, bitsf(f)};
        const u32 m = st_gun_fire_msg_construct_7290d0(e, msg, args);
        host.sessionBroadcast(gunAddress, {m, 0u});
    }
    e.local_release(mk);
}

// 0x00731AE0 GunShotCommand_ReadAndCreate
template <class E> inline u32 clean_gun_shot_cmd_read_create_731ae0(E& e, u32 rdr) {
    WeaponHost<E> host{e};
    const u32 mk = e.local_mark();
    const u32 str = e.local(8);   // {L14 = do dai, L10 = du lieu}
    host.stringRecord(str).length = 0;
    host.stringRecord(str).data = 0;
    host.readTypeString(rdr, str);
    u32 cmd = 0;
    const u32 p = host.stringRecord(str).data;
    if (p != 0 && stricmp_eq(e, p, "flak")) {
        cmd = host.operatorNew(0, {8u});
        if (cmd != 0) { host.shotCommand(cmd).vtable = X_GUN_SHOT_CMD_FLAK_VT; host.shotCommand(cmd).unk_04 = 0.0f; }
    } else if (host.isTorpedoCommand(str)) {
        cmd = host.operatorNew(0, {0x24u});
        if (cmd != 0) cmd = host.torpedoShotCmdCtor(cmd, {bitsf(0.0f), bitsf(-2.5f), 0u});
    }
    host.readShotCommand(cmd, {rdr});
    const u32 d = host.stringRecord(str).data;
    if (d != 0) {
        const u32 pool = host.sizedPoolSingleton(0, {});
        host.sizedPoolReturn(pool, {d, host.stringRecord(str).length + 1, 1u});
    }
    e.local_release(mk);
    return cmd;
}

// 0x00859550 TurningGun_ApplyAnglesToNodes
template <class E>
inline void clean_apply_angles_859550(E& e, u32 tg) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(tg);
    const auto turning = host.turningGun(tg);
    const u32 yawNode = gun.yawNode;
    if (yawNode == 0) return;
    const u32 pitchNode = gun.pitchNode;
    const u32 m = e.local(64);
    if (pitchNode != 0) {
        const float a = -0.0f - turning.yaw;
        const float s = x87_sin(a), c = x87_cos(a);
        u32 localMatrix = host.nodeGetLocalMatrix(yawNode, {});
        const float t0 = host.matrix(localMatrix).unk_30, t1 = host.matrix(localMatrix).unk_34, t2 = host.matrix(localMatrix).unk_38, t3 = host.matrix(localMatrix).unk_3C;
        M44 M{{c, 0.f, -0.0f - s, 0.f, 0.f, 1.f, 0.f, 0.f, s, 0.f, c, 0.f, t0, t1, t2, t3}};
        m44_store(e, m, M);
        host.setLocalMatrix(yawNode, {m});
        const float b = -0.0f - turning.pitch;
        const float s2 = x87_sin(b), c2 = x87_cos(b);
        localMatrix = host.nodeGetLocalMatrix(pitchNode, {});
        const float u0 = host.matrix(localMatrix).unk_30, u1 = host.matrix(localMatrix).unk_34, u2 = host.matrix(localMatrix).unk_38, u3 = host.matrix(localMatrix).unk_3C;
        M44 P{{1.f, 0.f, 0.f, 0.f, 0.f, c2, s2, 0.f, 0.f, -0.0f - s2, c2, 0.f, u0, u1, u2, u3}};
        m44_store(e, m, P);
        host.setLocalMatrix(pitchNode, {m});
        return;
    }
    const M44 RY = rot_y_b646e0(-0.0f - turning.yaw);
    const M44 RX = rot_x_b64640(-0.0f - turning.pitch);
    M44 M = clean_mount_product(RX, RY);
    const u32 localMatrix = host.nodeGetLocalMatrix(yawNode, {});
    M.m[12] = host.matrix(localMatrix).unk_30;
    M.m[13] = host.matrix(localMatrix).unk_34;
    M.m[14] = host.matrix(localMatrix).unk_38;
    m44_store(e, m, M);
    host.setLocalMatrix(yawNode, {m});
}

// 0x00859920 TurningGun_CommitStepAngles
template <class E>
inline void clean_turning_gun_commit_step_859920(E& e, u32 turningGun) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(turningGun);
    gun.committedYaw = gun.stepYaw;
    gun.committedPitch = gun.stepPitch;
    wrap_angle_605070(e, gun.committedYaw.address);
    wrap_angle_605070(e, gun.committedPitch.address);
}

// 0x00859B10 TurningGun_WriteSnapshotFields
template <class E> inline void clean_tg_write_snapshot_859b10(E& e, u32 g, u32 rec, u32 cur) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(g);
    const auto snapshot = host.snapshot(rec);
    const u32 b = gun.unk_348;
    const bool has = b != 0 && ((i32)(gun.unk_34C - b) >> 2) != 0;
    const u32 l4 = gun.unk_370;
    snapshot.unk_40 = host.snapshotData(g);
    snapshot.targetYaw = host.turningGun(g).targetYaw;
    snapshot.targetPitch = host.turningGun(g).targetPitch;
    snapshot.unk_20 = host.turningGun(g).unk_488;
    snapshot.unk_24 = host.turningGun(g).unk_48C;
    snapshot.unk_30 = host.turningGun(g).unk_49C;
    wrap_angle_605070(e, snapshot.unk_20.address);
    wrap_angle_605070(e, snapshot.unk_24.address);
    wrap_angle_605070(e, snapshot.targetYaw.address);
    wrap_angle_605070(e, snapshot.targetPitch.address);
    if (has) { snapshot.unk_38 = l4; snapshot.unk_3C = 0; }
    else { snapshot.unk_38 = bitsf(-1.0f); snapshot.unk_3C = bitsf(-1.0f); }   // xmm0 = -1 con giu khi ghi [3Ch]
    host.writeSnapshot(rec, {cur});
}

// 0x0085A830 TurningGun_CanFire
template <class E>
inline u32 clean_turning_platform(E& e, u32 tg) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(tg);
    const i32 idx = (i32)gun.mountIndex;
    const u32 vec = host.mountVector(host.unit(gun.owner).unk_538);
    if (!(idx < (i32)host.pointerVector(vec).count)) host.ptrArrayResize(vec, {(u32)(idx + 1)});
    return host.words(host.pointerVector(vec).data)[idx];
}
template <class E>
inline u8 clean_turning_gun_can_fire_85a830(E& e, u32 tg, u32 x) {
    WeaponHost<E> host{e};
    const auto turning = host.turningGun(tg);
    if (turning.unk_490 != 0) return 0;
    const u32 plat = clean_turning_platform(e, tg);
    if (!angles_in_fire_window_7f60a0(e, plat, turning.yaw, turning.pitch)) return 0;
    return (u8)host.gunCanFire(tg, {x});
}

// 0x0085A8B0 TurningGun_CanReachAngles
template <class E>
inline bool clean_turning_gun_can_reach_85a8b0(E& e, u32 tg, float yaw, float pitch) {
    const float wrappedYaw = wrap_value(yaw), wrappedPitch = wrap_value(pitch);
    const u32 mount = clean_turning_platform(e, tg);
    return angles_in_traverse_window_7f5fc0(e, mount, wrappedYaw, wrappedPitch);
}

// 0x0085ABA0 TurningGun_SetTargetAngles
template <class E>
inline bool clean_turning_gun_set_target_85aba0(E& e, u32 tg, float yaw, float pitch) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(tg);
    const auto turning = host.turningGun(tg);
    turning.unk_4A0 = -1.0f;
    const float y = wrap_value(yaw);
    const float p = wrap_value(pitch);
    const u32 vec = host.mountVector(host.unit(gun.owner).unk_538);
    const i32 idx = (i32)gun.mountIndex;
    if (!(idx < (i32)host.pointerVector(vec).count)) host.ptrArrayResize(vec, {(u32)(idx + 1)});
    const u32 plat = host.words(host.pointerVector(vec).data)[idx];
    if (!angles_in_traverse_window_7f5fc0(e, plat, y, p)) return false;
    const u32 cls = gun.gunClass;
    if (host.gunClass(cls).pitchRate == 0.0f) return false;
    if (host.gunClass(cls).yawRate == 0.0f) return false;
    turning.targetYaw = bitsf(y);
    turning.targetPitch = bitsf(p);
    return true;
}

// 0x00728080 gun_apply_damage_if_enabled_00728080
template <class E>
inline void clean_gun_apply_damage_if_enabled_728080(E& e, u32 gunAddress, float dmg) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    if (gun.destroyed == 0) host.deviceApplyScaledDamage(gunAddress, {bitsf(dmg)});
}

// 0x007280A0 Gun_ApplyClearDestroyedFailure
template <class E>
inline void clean_gun_apply_clear_destroyed_7280a0(E& e, u32 gunAddress, u32 obj) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    if ((host.objectHasType(obj, {0x69u}) & 0xFF) != 0) {
        const u32 f = host.destroyedCallback(gunAddress);
        gun.destroyed = 0;
        host.clearDestroyed(f, gunAddress);
        host.unitSetNodesVisible(gunAddress, {1u});
        host.missionCancelDestroy(gunAddress, {});
    }
    host.unitRebuildWeaponIndex(gun.owner, {});
}

// 0x007297B0 Gun_ApplyWreckVisibility
template <class E>
inline void clean_mesh_visibility(E& e, u32 gunAddress, float vis_root, float vis_child) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    const u32 root = gun.meshRoot;
    u32 n = host.sceneNode(root).unk_30;
    host.nodeSetVisibility(root, {bitsf(vis_root), 0u});
    for (n = host.sceneNode(n).unk_34; n != 0; n = host.sceneNode(n).unk_3C) {
        const u32 h = host.nodeGetNameHeader(n, {});
        const u32 name = host.nameHeader(h).unk_04;
        if (name != 0 && name_is_mesh_holder(e, name)) host.nodeSetVisibility(n, {bitsf(vis_child), 0u});
    }
}
template <class E>
inline void clean_wreck_vis_7297b0(E& e, u32 gunAddress) {
    WeaponHost<E> host{e};
    const auto gun = host.gun(gunAddress);
    if (gun.unk_358 != 0) clean_mesh_visibility(e, gunAddress, 0.0f, 1.0f);
    else clean_mesh_visibility(e, gunAddress, 1.0f, 0.0f);
}

// 0x00729870 Gun_ShowOnlyMeshHolder
template <class E>
inline void clean_show_mesh_holder_729870(E& e, u32 gun) { clean_mesh_visibility(e, gun, 0.0f, 1.0f); }
}

