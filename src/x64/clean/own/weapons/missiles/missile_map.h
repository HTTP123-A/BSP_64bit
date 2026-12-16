// missile_map.h - tactical map and minimap drawing of in-flight Missile shots (MISSILE_GROUPS_5_6.md 8.2.3 / M5 part B).
// Map and minimap unit icons are keyed by Unit* (HudMapScreen::icons and HudMinimapScreen::markers), and a Missile shot is a Rocket
// projectile rather than a Unit. This header holds the coordinate projection, radar clamping, heading rotation, and pooled widget sync
// reading weapons::missile::ShotView from missilesInFlight(). No game headers here so the offline test runs the exact same logic.
#pragma once
#include <cmath>
#include <cstdint>
#include "missile_flight.h"
#include "../../shared/limits.h"

namespace weapons::missile::map {

inline constexpr float kHalfPi = 1.5707964f;
inline constexpr float kMapMissileDepth = -10.0f;           // in front of map background (0) and corner overlays (-2)
inline constexpr float kMinimapMissileDepth = -2.0f;        // same depth band as tracked minimap icons (-1..-4)
inline constexpr float kMinimapScalePixels = 80.0f;         // HudMinimapScreen_Update: 80.0 / radarRadius
inline constexpr float kMinimapScreenWidth = 1024.0f;       // HudMinimapScreen_Update: rx * 0.0009765625 (1 / 1024)
inline constexpr float kMinimapScreenHeight = 768.0f;       // HudMinimapScreen_Update: -rz / 768
inline constexpr float kMinDirectionLenSq = 1e-6f;

struct TacticalMapSpec {
    float worldCentreX = 0.0f, worldCentreZ = 0.0f;         // HudMapScreen +54Ch / +550h
    float worldPerScreenX = 1.0f, worldPerScreenY = 1.0f;   // HudMapScreen +30h / +34h
    float originX = 0.5f, originY = 0.5f;                   // exe mapOriginX / mapOriginY (0xE08890 / 0xE08894)
};
struct TacticalMapPlacement {
    float x = 0.0f, y = 0.0f, z = kMapMissileDepth;
    int32_t icon = -1;
    int32_t side = 0;
};
// World (x east, z north) -> tactical map screen coordinates (matches HudMap_WorldToMapX / HudMap_WorldToMapY)
inline bool projectToTacticalMap(const TacticalMapSpec& spec, const ShotView& shot, TacticalMapPlacement& out) {
    if (shot.icon < 0 || spec.worldPerScreenX == 0.0f || spec.worldPerScreenY == 0.0f) return false;
    out.x = (shot.x - spec.worldCentreX) / spec.worldPerScreenX + spec.originX;
    out.y = (spec.worldCentreZ - shot.z) / spec.worldPerScreenY + spec.originY;
    out.z = kMapMissileDepth;
    out.icon = shot.icon;
    out.side = shot.side;
    return true;
}

struct MinimapSpec {
    float originX = 0.0f, originY = 0.0f, originZ = 0.0f;   // controlled vehicle world position
    float radarRadiusMeters = 1.0f;                         // GlobalConfig +6Ch
    float maxRangeMeters = 1.0f;                            // GlobalConfig +70h
    float cameraRotationRad = 0.0f;                         // -atan2(camera.forward.x, camera.forward.z)
};
struct MinimapPlacement {
    float localX = 0.0f, localY = 0.0f, localZ = kMinimapMissileDepth;
    float rotationRad = 0.0f;
    int32_t side = 0;
    bool clamped = false;
};
// World (x, y, z) + forward (fx, fz) -> minimap local position and arrow angle (matches HudMinimapScreen_Update)
inline bool projectToMinimap(const MinimapSpec& spec, const ShotView& shot, MinimapPlacement& out) {
    if (spec.radarRadiusMeters <= 0.0f || spec.maxRangeMeters <= 0.0f) return false;
    const float dx = shot.x - spec.originX;
    const float dy = shot.y - spec.originY;
    const float dz = shot.z - spec.originZ;
    const float distSq = dx * dx + dy * dy + dz * dz;
    if (distSq > spec.maxRangeMeters * spec.maxRangeMeters) return false;

    float wx = shot.x, wz = shot.z;
    const bool clamped = distSq > spec.radarRadiusMeters * spec.radarRadiusMeters;
    if (clamped) {
        const float dist = std::sqrt(distSq);
        const float ratio = spec.radarRadiusMeters / dist;
        wx = spec.originX + dx * ratio;
        wz = spec.originZ + dz * ratio;
    }

    const float scale = kMinimapScalePixels / spec.radarRadiusMeters;
    float mx = (wx - spec.originX) * scale;
    float mz = (wz - spec.originZ) * scale;
    if (spec.cameraRotationRad != 0.0f) {
        const float c = std::cos(spec.cameraRotationRad);
        const float s = std::sin(spec.cameraRotationRad);
        const float rx = mz * s + mx * c;
        const float rz = mz * c - mx * s;
        mx = rx;
        mz = rz;
    }

    const float yaw = (shot.fx * shot.fx + shot.fz * shot.fz) > kMinDirectionLenSq ? std::atan2(shot.fx, shot.fz) : 0.0f;
    out.localX = mx / kMinimapScreenWidth;
    out.localY = -mz / kMinimapScreenHeight;
    out.localZ = kMinimapMissileDepth;
    out.rotationRad = kHalfPi - (yaw + spec.cameraRotationRad);
    out.side = shot.side;
    out.clamped = clamped;
    return true;
}

// Pooled cloned GuiWidget handles owned by one screen's page/layer; reset automatically when a new mission builds a new screen/page.
struct WidgetPool {
    uint32_t ownerScreen = 0;
    uint32_t ownerContainer = 0;
    int allocated = 0;
    uint32_t widgets[game::limits::kMissilesInFlight] = {};

    void bind(uint32_t screen, uint32_t container) {
        if (ownerScreen != screen || ownerContainer != container) {
            ownerScreen = screen;
            ownerContainer = container;
            allocated = 0;
        }
    }
};

// Tactical map sync: places one cloned map_class_Icon widget per visible in-flight missile and hides any excess pooled widgets.
// Ops: uint32_t cloneWidget(); bool isInside(float x, float y, float z);
//      void place(uint32_t w, const TacticalMapPlacement& p); void hide(uint32_t w);
template <class Ops>
inline int syncTacticalMap(Ops& ops, WidgetPool& pool, uint32_t screen, uint32_t page, const TacticalMapSpec& spec, const ShotView* shots, int count) {
    pool.bind(screen, page);
    int drawn = 0;
    for (int i = 0; i < count && drawn < game::limits::kMissilesInFlight; ++i) {
        TacticalMapPlacement p;
        if (!projectToTacticalMap(spec, shots[i], p)) continue;
        if (!ops.isInside(p.x, p.y, p.z)) continue;
        if (drawn == pool.allocated) {
            const uint32_t w = ops.cloneWidget();
            if (!w) break;
            pool.widgets[pool.allocated++] = w;
        }
        ops.place(pool.widgets[drawn++], p);
    }
    for (int i = drawn; i < pool.allocated; ++i) ops.hide(pool.widgets[i]);
    return drawn;
}

// Minimap sync: places one cloned item_plane_Icon widget per in-range in-flight missile and hides any excess pooled widgets.
// Ops: uint32_t cloneWidget(); void place(uint32_t w, const MinimapPlacement& p); void hide(uint32_t w);
template <class Ops>
inline int syncMinimap(Ops& ops, WidgetPool& pool, uint32_t screen, uint32_t layer, const MinimapSpec& spec, const ShotView* shots, int count) {
    pool.bind(screen, layer);
    int drawn = 0;
    for (int i = 0; i < count && drawn < game::limits::kMissilesInFlight; ++i) {
        MinimapPlacement p;
        if (!projectToMinimap(spec, shots[i], p)) continue;
        if (drawn == pool.allocated) {
            const uint32_t w = ops.cloneWidget();
            if (!w) break;
            pool.widgets[pool.allocated++] = w;
        }
        ops.place(pool.widgets[drawn++], p);
    }
    for (int i = drawn; i < pool.allocated; ++i) ops.hide(pool.widgets[i]);
    return drawn;
}

}  // namespace weapons::missile::map
