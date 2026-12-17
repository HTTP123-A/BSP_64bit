// Retired 17/12 (lane E, one-path rule): effect_cpp text of exe 0xB09510 (ParticleSprite_EmitQuad), was in src/game/effects/effect/cpp/emissions.h.
// The row that runs at 0xB09510 is hot_particle emit (src/x64/clean/own/effects/camera_particles.cpp), judged equal; nothing else called this.
// 0 = nothing to see
inline uint32_t __fastcall drawSprite(const EmissionDefinition* self, Edx, Emission* emission, float share, const void* /*unused*/, const ViewAxis* view, float scale) {
    constexpr float kDegree = 3.14159274f / 180.0f, kFaintest = 0.004f, kNotWorthDrawing = 0.007f;
    const EmissionDefinition& kind = *self;
    const Emitter& emitter = *emission->emitter;
    ParticleModel* const model = emitter.model;
    int32_t& left = kind.inFront ? model->frontSpritesLeft : model->spritesLeft;
    Ptr32<SpriteCorner>& corners = kind.inFront ? model->nextFrontSprite : model->nextSprite;
    if (emitter.opacity < kFaintest) return 0;

    const float life = emission->life / 100.0f;
    moveSprite(*emission, kind, view->towardsCamera, share, life);
    if (kind.animated) kTestedAlone ? nextPictureOf(emission) : advancePicture(emission, 0);
    Look look;
    look.size = emission->size * valueAt(kind.size, share);
    const float opacity = emission->opacity * valueAt(kind.opacity, share) * emitter.opacity;
    if (!kind.inFront && nearFade(emission->place, look.size, scale) * opacity < kNotWorthDrawing) return 0;

    const Vec4 colour = {valueAt(kind.red, share), valueAt(kind.green, share), valueAt(kind.blue, share), 1.0f};
    if (emission->light) shineLight(*emission, model, colour, look.size);
    if (left <= 0) return 0;                                                 // the buffer is full
    look.turn = emission->turnShare * areaUntil(kind.turning, share) * kDegree * life + emission->angle;
    look.additive = kind.blend == kAdditive;
    look.colour = packColour(colour, opacity, look.additive);
    writeCorners(corners, *emission, kind, look);
    corners = corners + 4;
    --left;
    return 1;
}
