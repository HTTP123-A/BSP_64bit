// by hand: fix_scene, 15.12.2026; the judge: proven
#include "ship_systems_sink_grid_effects_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_ship_systems_sink_grid_effects {
namespace {
// 933DA0
constexpr double kCell = 15.0;                                             // metres
constexpr u32 kChance = 3000;

const Matrix& freshWorld(Entity* entity) {
    if (entity->worldIsFresh == 0) {
        if (entity->parent) exe::EntityPose_RefreshWorld(entity->parent);
        Matrix product{};
        const Entity* parent = entity->parent.get();
        entity->world = parent ? *exe::Matrix_Multiply4x4(&entity->local, &product, &parent->world) : entity->local;
        entity->worldIsFresh = 1;
        entity->hasInverse = 0;
    }
    return entity->world;
}

void makeEffect(const Vec3& place, const Ref<EffectKind>& kind) {
    const Matrix matrix{{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {place.x, 0.0f, place.z, 1.0f}}};
    const s32 effects = g_E188A8->effects;
    hold(kind.get());                                                     // the callee frees it
    Ref<PointEffect> slot{};
    PointEffect* effect = exe::PointEffect_CreateFromMatrix(&slot, effects, kind, &matrix)->get();
    letGo(slot.get());
    if (effect) effect->field_9 = 1;
}

// bubbles over the deck of a sinking ship: every cell of its area now and then, where the deck is under water
void ShipSystems_SinkGridEffects(ShipSystems* self) {
    const GameSettings* settings = exe::GameSettings_GetSingleton();
    const ShipClass* shipClass = self->ship->shipClass.get();
    const float width = float(shipClass->width * 1.5), length = float(shipClass->length * 1.5);
    const s32 columns = s32(width / kCell + 1.0), rows = s32(length / kCell + 1.0);
    const float columnWidth = float(double(width) / columns), rowLength = float(double(length) / rows);
    const float height = shipClass->deckParts[0].height;
    for (s32 column = 0; column < columns; ++column) {
        const float x = float(double(column) * columnWidth - width * 0.5);
        for (s32 row = 0; row < rows; ++row) {
            if (exe::RandomThreads_NextU32(1) % kChance != 0) continue;
            const float z = float(double(row) * rowLength - length * 0.5);
            Vec3 place{};
            place.x = exe::Random_UniformFloatRange(1, x, float(double(x) + columnWidth));
            place.y = height;
            place.z = exe::Random_UniformFloatRange(1, z, float(double(z) + rowLength));
            Vec3 inWorld{};
            exe::Vector3f_TransformAffinePoint(&place, &inWorld, &freshWorld(self->ship.get()));
            if (0.0f > inWorld.y) makeEffect(inWorld, settings->sinkEffect);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shipSystems::sinkGridEffects), "effects_ship_systems_sink_grid_effects", "ShipSystems_SinkGridEffects", GAME_MEMBER(ShipSystems_SinkGridEffects)},
};
extern "C" const x32::Fn k3a_00933DA0 = GAME_MEMBER(ShipSystems_SinkGridEffects); extern "C" void k3_00933DA0(x32::Cpu& c) { k3a_00933DA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
