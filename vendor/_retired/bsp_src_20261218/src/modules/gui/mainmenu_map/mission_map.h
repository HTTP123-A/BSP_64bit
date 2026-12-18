// mission_map.h - the mission map of the main menu
#pragma once
#include "../gui_common.h"

namespace gui::mainmenu_map {

// ---------------------------------------------------------------- calls typed once
inline void deleteObject(const void* object) { vcall<void, 4>(object, 1); }                             // deleting destructor in the second vtable slot

template <class T> struct Vector {                                       // std::vector of the game's library
    uint32_t proxy;
    Ptr32<T> first, last, capacity;
};

// ---------------------------------------------------------------- the mission map of the main menu

struct MissionGroup {                // 34h bytes: a campaign or list of missions (guess)
    uint8_t unknown00[0x28];
    uint32_t firstMission, lastMission;  // +28: 434h bytes each
    uint8_t unknown30[4];
};
static_assert(sizeof(MissionGroup) == 0x34 && offsetof(MissionGroup, firstMission) == 0x28);
struct MissionTree {
    uint8_t unknown00[0x18];
    Ptr32<MissionGroup> groups;      // +18
};
constexpr uint32_t kMissionBytes = 0x434;

struct MainMenuMap {                 // the part of the main menu screen that moves the map
    uint8_t unknown000[0x11C];
    Vec2 mapSize;                    // +11C
    Vec3 mapPosition;                // +124
    float zoom;                      // +130: 0.5 to 1.5
    Vector<Vec3> points[5];          // +134: places of the missions, one list for each campaign
    Vec3 centre;                     // +184: what the map shows now
    Vec3 centreOffset;               // +190
    float fixedZoomStep;             // +19C: 0 = the step given by the caller counts
    uint8_t unknown1A0[0x188];
    Ptr32<GuiWidget> map;            // +328
    uint32_t unknown32C;
    Ptr32<GuiWidget> mapFrame;       // +330 (guess)
    uint32_t unknown334;
    Ptr32<GuiWidget> mapOverlay;     // +338 (guess)
};
static_assert(offsetof(MainMenuMap, zoom) == 0x130 && offsetof(MainMenuMap, points) == 0x134 && offsetof(MainMenuMap, centre) == 0x184);
static_assert(offsetof(MainMenuMap, fixedZoomStep) == 0x19C && offsetof(MainMenuMap, map) == 0x328 && offsetof(MainMenuMap, mapOverlay) == 0x338);

inline int32_t& selectedMission() { return global<int32_t>(game::kSelectedMission); }

// child "<prefix><number>_Icon"
inline GuiWidget* numberedIcon(const GuiWidget* parent, const char* prefix, int32_t number) {
    const TempString suffix("_Icon"), start(prefix);
    CalledString numbered;
    const void* const front = game::nativeStringConcatInt<const void*>(&start, &numbered, number);
    CalledString name;
    const void* const whole = game::nativeStringConcat<const void*>(front, &name, &suffix);
    return game::guiWidgetFindChildByName(parent, whole, 1);
}

inline uint32_t missionCount() {                                         // of the selected campaign
    const MissionTree* const tree = static_cast<const MissionTree*>(static_cast<void*>(frontEnd()->missionTree));
    const MissionGroup& group = tree->groups[global<int32_t>(game::kSelectedCampaign)];
    return group.firstMission == 0 ? 0 : (group.lastMission - group.firstMission) / kMissionBytes;
}

// moves and zooms the map to the selected mission and puts points and flags on it
inline void __fastcall updateMapPoints(MainMenuMap* self, int /*edx*/, uint32_t /*unused*/, const GuiWidget* icons, float zoomStep, int32_t campaign,
    const Vec3* origin, uint8_t atOnce) {
    float blend = 0.2f;
    const float fixedStep = self->fixedZoomStep;
    if (fixedStep != 0.0f || zoomStep != 0.0f) {
        if (atOnce != 0 || fixedStep != 0.0f) blend = 1.0f;
        const float step = fixedStep != 0.0f ? fixedStep : zoomStep;
        const float zoom = step * 0.1f + self->zoom;
        self->zoom = zoom;
        if (zoom < 0.5f) self->zoom = 0.5f;
        else if (zoom > 1.5f) self->zoom = 1.5f;
    }
    if (self->mapFrame == nullptr) return;

    const Vector<Vec3>& points = self->points[campaign];
    const Vec3& chosen = points.first[selectedMission()];
    const float zoom = self->zoom;
    const float chosenX = chosen.x * zoom, chosenY = chosen.y * zoom;
    const float originX = origin->x + self->centreOffset.x, originY = self->centreOffset.y + origin->y, originZ = self->centreOffset.z + origin->z;
    const Vec3 target = {originX + chosenX, originY + chosenY, originZ + 0.0f};
    Vec3 blended;
    const Vec3 centre = *game::float3LerpRounded(&blended, &self->centre, &target, &blend);
    self->centre = centre;

    for (int32_t k = 0; static_cast<uint32_t>(k) < missionCount(); ++k) {
        const GuiWidget* const point = numberedIcon(icons, "mission_mappoint_", k + 1);
        const GuiWidget* const flag = numberedIcon(icons, "mission_mapflag_", k + 1);
        if (point == nullptr || flag == nullptr) continue;
        const Vec3& place = points.first[k];
        const float scale = self->zoom;
        const float mapX = place.x * scale + self->mapPosition.x, mapY = place.y * scale + self->mapPosition.y;
        const float x = mapX - centre.x, y = mapY - centre.y, z = 5.0f - centre.z;
        const Vec3 lift = {0.0f, 0.0f, k == selectedMission() ? -1.0f : 0.0f};                          // the selected point lies over the others
        const Vec3 pointPosition = {x + lift.x, lift.y + y, lift.z + z};
        setResolvedPosition(point, &pointPosition);
        const Vec3 flagPosition = {x - 0.003125f, y - 0.0069444445f, z + 0.0f};                         // 3 and 5 pixels of 960 x 720
        setResolvedPosition(flag, &flagPosition);
    }
    const Vec3 mapPosition = {self->mapPosition.x - centre.x, self->mapPosition.y - centre.y, self->mapPosition.z - centre.z};
    setResolvedPosition(self->map, &mapPosition);
    const float mapScale = self->zoom;
    const Vec2 mapSize = {self->mapSize.x * mapScale, self->mapSize.y * mapScale};
    vcall<void, 0x58>(self->map, &mapSize);
    Vec3 frame;
    const Vec3* const under = resolvedPosition(self->mapFrame, &frame);
    const Vec3 overlay = {under->x + 0.0f, under->y + 0.0f, under->z - 1.0f};
    setResolvedPosition(self->mapOverlay, &overlay);
}

}  // namespace gui::mainmenu_map
