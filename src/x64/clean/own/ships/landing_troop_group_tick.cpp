// by hand: fix_menu, 15.12.2026; the judge: proven
#include "landing_troop_group_tick_calls.h"
#include "own/ships/unit_state.h"

namespace ships { float landingFootHeight(void*, float, float, float); }

namespace game::ships_landing_troop_group_tick {
namespace {
constexpr s32 OnTheShip = 0, Fighting = 5;

Vec3 perspective(const Vec4& v) {
    const float part = 1.0f / v.w;
    return {v.x * part, v.y * part, v.z * part};
}

void setUp(Matrix& pose, const Vec3& up) {
    pose.up.x = up.x;
    pose.up.y = up.y;
    pose.up.z = up.z;
}

float groundAt(const LandingTroopGroup* self, const Vec3& place) {
    auto* landscape = self->landscape.get();
    const float ground = float(double(exe::Landscape_ForwardLocalHeight(landscape, place.x, place.z)) - landscape->heightOffset);
    return self->ship ? ::ships::landingFootHeight(self->ship.get(), place.x, place.z, ground) : ground;
}

// where the soldier is on his way from the ship over the beach
void poseOnPath(const LandingTroopGroup* self, const Member* member, Matrix& pose) {
    exe::CameraPath_SampleWorld(member->path, member->pathTime, &pose.place, &pose.ahead, 1);
    if (self->ship.get() && member->state == OnTheShip) {
        auto* ship = self->ship.get();
        if (!ship->worldIsNew) exe::EntityPose_RefreshWorld(ship);
        Vec3 room{};
        const Vec3& point = *callVirtual<const Vec3*>(self->ship.get(), 147, {&room, 1});
        const Vec4 own{point.x, point.y, point.z, 1.0f};
        Vec4 result{};
        const Vec4& inWorld = *exe::Vector4f_Transform(&own, &result, &ship->world);
        pose.up.y = 1.0f / inWorld.w * inWorld.y;
    }
    else {
        setUp(pose, g_worldUp);
    }
    exe::Matrix_OrthonormalizeFromRowYThenZ(&pose);
    pose.place.y = groundAt(self, pose.place);
}

bool isOnScreen(const LandingTroopGroup* self, const Member* member, const Vec3& place) {
    const Vec4 point{place.x, place.y, place.z, 1.0f};
    Vec4 result{};
    const Vec3 screen = perspective(*exe::Vector4f_Transform(&point, &result, &self->toScreen));
    return exe::SoldierEntity_UpdateClipVisibility(member->soldier, &screen);
}

void placeSoldier(const LandingTroopGroup* self, const Member* member) {
    Matrix pose{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, 1.0f};
    if (member->state == Fighting) pose = member->soldier->local;
    else poseOnPath(self, member, pose);
    if (!isOnScreen(self, member, pose.place)) return;

    pose.place.y = groundAt(self, pose.place);
    if (!member->kind->staysUpright) {
        Vec3 room{};
        setUp(pose, *exe::Landscape_ForwardLocalNormal(self->landscape, &room, pose.place.x, pose.place.z));
        exe::Matrix_OrthonormalizeFromRowYThenZ(&pose);
    }
    member->soldier->local = pose;
    auto* soldier = member->soldier.get();
    soldier->worldIsNew = 0;
    soldier->inverseIsNew = 0;
    for (auto* node = soldier->nodes.get(); node; node = node->next.get()) exe::SceneNode_InvalidateSubtreePose(node);
    callVirtual(member->soldier.get(), 54);
}

// 4A2FC0
void LandingTroopGroup_Tick(LandingTroopGroup* self, float seconds) {
    if (!g_troopsOn) return;
    // memreview: a script can take the craft away (Kill, DeleteScript) while its soldiers run up the beach; only a wreck or a lost base let go of it here
    if (self->ship && !::units::alive(self->ship.get())) self->ship.address = 0;
    const bool isInView = exe::Game_IsAabbInView(g_E188A8, self->box);
    exe::LandingTroop_DisembarkSoldiers(self);
    exe::LandingTroop_SpawnMissingMemberEntities(self);
    exe::LandingTroop_TickFakeEffects(self, seconds);
    exe::LandingTroop_TickMembers(self, seconds);
    bool isEmpty = true;
    for (auto& list : self->lists) {
        for (auto* member = list.end->next.get(); member != list.end.get(); member = member->next.get()) {
            isEmpty = false;
            if (isInView) placeSoldier(self, member);
            else if (member->soldier.get() && member->soldier->isShown) callVirtual(member->soldier.get(), 70 /* hide */);
        }
    }
    if (isEmpty && self->endsWhenEmpty) {
        const auto* link = self->link.get();
        const u32 ship = link->ship ? link->ship : link->ship2;
        exe::LandingTroopManager_RemoveShip(g_E188A8->landingTroops, ship ? ship + 484 : 0, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::LandingTroopGroup_Tick), "ships_landing_troop_group_tick", "LandingTroopGroup_Tick", GAME_MEMBER(LandingTroopGroup_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
