// by hand: fix_menu, 15.12.2026; the judge: weak
#include "hb529a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb529a0 {
namespace {
u32 whole(double x) { return u32(int64_t(x)); }
double between(float low, float high) { return exe::Random_UniformFloatRange(low, high); }

template <class T> void append(List<T>& list, const T& item) {
    if (list.count == u32(list.room)) {
        const s32 room = list.room * 2 > 1 ? list.room * 2 : 1;
        if constexpr (sizeof(T) == sizeof(Quad)) exe::TextureVector24_Reserve(&list, room);
        else exe::TextureVector12_Reserve(&list, room);
    }
    if (list.first.address) list.first.get()[list.count] = item;
    ++list.count;
}

void release(Ref<PostEffect>& effect) {
    if (!effect.get()) return;
    letGo(effect.get());
    effect.address = 0;
}

PostEffect* makeEffect(u32 vertices) {
    auto* effect = as<PostEffect>(allocate(sizeof(PostEffect)));
    if (!effect) return nullptr;
    String shader{};
    exe::NativeString_Assign(&shader, kText_oldfilm_dust_mshd);
    effect = exe::PostEffect24h_Construct(effect, &shader, vertices, 0);
    shader.destroy();
    return effect;
}
// the same, but the name is made here and not by the string class
PostEffect* makeEffect2(u32 vertices) {
    auto* effect = as<PostEffect>(allocate(sizeof(PostEffect)));
    if (!effect) return nullptr;
    String shader{};
    shader.construct(pointer<char>(kText_oldfilm_dust_mshd));
    effect = exe::PostEffect24h_Construct(effect, &shader, vertices, 0);
    shader.destroy();
    return effect;
}
void setTexture(const Ref<PostEffect>& effect, u32 texture) { exe::Material_SetTextureSlot(exe::PostEffect_GetMaterial(effect), 0, texture); }

// one of the pictures that lie side by side in the texture
void choosePicture(Quad& quad, u32 picture, u32 pictures) {
    const float number = float(double(picture)), count = float(double(pictures));
    quad.u0 = number / count;
    quad.v0 = 0.0f;
    quad.u1 = float(number + 1.0) / count;
    quad.v1 = 1.0f;
}
// the same for lines; the first picture is another thing, and the edge is left out
void chooseLinePicture(OldFilm* self, Quad& quad) {
    const u32 pictures = self->linePictures;
    const float number = float(double(exe::RandomThreads_NextU32() % (pictures - 1) + 1));
    quad.u0 = float((number - 0.25) / double(pictures));
    quad.u1 = float((number + 0.75) / double(self->linePictures));
}

constexpr Quad nothing{-2.0f, -2.0f, -2.0f, -2.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0};

// the size of a pixel block on the screen
struct Scale {
    float width, height;
    float top;
};

// new settings need new buffers
void rebuild(OldFilm* self, const OldFilmSettings* settings, u32 lines, u32 specks) {
    const float dust = settings->dustAmount;
    if (self->dustAmount != dust) {
        self->dustAmount = dust;
        release(self->dustEffect);
        if (self->dustAmount > 0.0f) {
            self->dustEffect.address = addressOf(makeEffect(whole(self->dustAmount * 100.0) * 2));
            setTexture(self->dustEffect, self->dustTexture);
        }
        self->nextStep = 0.0f;
    }
    if (self->lineCount != lines + specks) {
        self->lineCount = lines + specks;
        release(self->lineEffect);
        if (self->lineCount != 0) {
            self->lines.count = 0;
            self->lineStates.count = 0;
            for (u32 i = 0; i < self->lineCount; ++i) {
                append(self->lines, Quad{});
                LineState state{};
                state.on = exe::RandomThreads_NextU32() & 1;
                append(self->lineStates, state);
            }
            for (s32 i = 0; i < s32(lines); ++i) append(self->lines, Quad{});          // behind them a second picture of every line
            self->lineEffect.address = addressOf(makeEffect2(self->lines.count * 2));
            setTexture(self->lineEffect, self->lineTexture);
        }
        self->nextStep = 0.0f;
    }
    const float scratches = settings->scratchAmount;
    if (self->scratchAmount != scratches) {
        self->scratchAmount = scratches;
        release(self->scratchEffect);
        if (self->scratchAmount > 0.0f) {
            self->scratchEffect.address = addressOf(makeEffect2(whole(self->scratchAmount * 10.0) * 2));
            setTexture(self->scratchEffect, self->scratchTexture);
        }
        self->nextStep = 0.0f;
    }
}

void countDown(OldFilm* self, float passed) {
    self->dustTime -= passed;
    self->splotchTime -= passed;
    for (u32 i = 0; i < self->lineCount; ++i) self->lineStates.first.get()[i].time -= passed;
    self->scratchTime -= passed;
    self->shakeTime -= passed;
}

void stepDust(OldFilm* self, const OldFilmSettings* settings, bool strong, const Scale& scale) {
    if (0.0f >= self->dustTime) {
        self->dustOn = self->dustOn == 0;
        const float pause = self->dustOn ? settings->dustPauseHigh : settings->dustPauseLow;
        self->dustTime = float(between(0.5f, 1.5f) * pause);
    }
    float part = self->dustOn ? float(between(0.7f, 1.3f)) : float(between(0.2f, 0.3f));
    if (!strong) part = float(part * double(0.2f));
    part = float(between(0.2f, 1.0f) * part);
    self->dust.count = 0;
    const float width = settings->dustSize * scale.width, height = settings->dustSize * scale.height;
    const u32 all = exe::PostEffect_GetCount(self->dustEffect) >> 1;
    const u32 shown = whole(double(s32(all)) * part);
    if (shown > 0) {
        const float left = float(-1.0 - width), top = float(height + 1.0);
        for (u32 i = 0; i < shown; ++i) {
            const float x = float(between(left, 1.0f));
            const float y = float(between(-1.0f, top));
            const u32 picture = exe::RandomThreads_NextU32() % self->dustPictures;
            Quad quad{};
            quad.left = x;
            quad.top = y;
            quad.right = float(between(0.3f, 1.7f) * width + x);
            quad.bottom = float(double(y) - between(0.3f, 1.7f) * height);
            choosePicture(quad, picture, self->dustPictures);
            quad.colour = exe::RandomThreads_NextU32() & 1 ? 0x70FFFFFF : 0xA0000000;
            append(self->dust, quad);
        }
    }
    for (u32 i = shown; i < all; ++i) append(self->dust, nothing);
}

void stepSplotch(OldFilm* self, const OldFilmSettings* settings, const Scale& scale) {
    if (!(settings->splotchPause > 0.0f && 0.0f >= self->splotchTime)) {
        self->splotch.colour = 0;
        return;
    }
    self->splotchTime = float(between(0.3f, 1.7f) * settings->splotchPause);
    const float size = float(between(settings->splotchSizeLow, settings->splotchSizeHigh));
    const float width = float(between(0.5f, 1.5f) * size * scale.width);
    const float height = float(between(0.5f, 1.5f) * size * scale.height);
    const float left = float(between(float(-1.0 - width), 1.0f));
    const float top = float(between(float(double(scale.top) - 1.0), float(1.0 - scale.top + height)));
    const u32 pictures = self->splotchPictures;
    const u32 picture = exe::RandomThreads_NextU32() % pictures;
    self->splotch.left = left;
    self->splotch.top = top;
    self->splotch.right = float(double(left) + width);
    self->splotch.bottom = float(double(top) - height);
    choosePicture(self->splotch, picture, pictures);
    self->splotch.colour = 0xFF000000;
}

void showLine(Quad& quad, LineState& state, const OldFilmSettings* settings, bool speck, bool strong, const Scale& scale) {
    const float size = speck ? settings->speckWidth : settings->lineWidth;
    const float width = float(between(0.7f, 1.3f) * scale.width * size);
    const float left = float(between(float(-1.0 - width), 1.0f));
    quad.left = left;
    quad.top = 1.0f;
    quad.right = float(double(left) + width);
    quad.bottom = -1.0f;
    float drift{};
    if (speck) {
        const float part = float(between(0.1f, 0.3f));
        quad.v0 = float(between(0.0f, float(1.0 - part)));
        quad.v1 = float(double(quad.v0) + part);
        quad.colour = (exe::RandomThreads_NextU32() % (strong ? 9 : 7) + 1) << 24 | 0xFFFFFF;
        drift = settings->speckDrift;
    }
    else {
        quad.v0 = 0.0f;
        quad.v1 = 1.0f;
        if (exe::RandomThreads_NextU32() & 3) {
            state.shadowed = (exe::RandomThreads_NextU32() & 3) == 0;
            quad.colour = state.shadowed ? 0x4000FF40 : 0xFF000000;
        }
        else {
            quad.colour = ((exe::RandomThreads_NextU32() & 0x3F) + 0x40) << 24 | 0xFFFFFF;
        }
        drift = settings->lineDrift;
    }
    state.drift = float(between(-1.0f, 1.0f) * drift);
}

void stepLines(OldFilm* self, const OldFilmSettings* settings, bool strong, s32 lines, s32 specks, float step, const Scale& scale) {
    for (u32 i = 0; i < self->lineCount; ++i) {
        Quad& quad = self->lines.first.get()[i];
        LineState& state = self->lineStates.first.get()[i];
        const bool speck = s32(i) < specks;
        if (0.0f >= state.time) {
            state.shadowed = 0;
            state.on = state.on == 0;
            if (!strong && state.on && exe::RandomThreads_NextU32() % 3 != 0) state.on = 0;
            if (state.on) showLine(quad, state, settings, speck, strong, scale);
            else quad = nothing;
            state.time = float(between(settings->timeLow, settings->timeHigh));
        }
        if (state.on) {                                                    // it trembles
            const float angle = float(between(10.0f, 20.0f) * state.time);
            const float wave = float(std::sin(double(angle)));
            const float moved = float((wave + 1.0) * (double(state.drift) * step));
            quad.left = float(double(quad.left) + moved);
            quad.right = float(double(quad.right) + moved);
            chooseLinePicture(self, quad);
        }
    }
    for (s32 i = 0; i < lines; ++i) {
        const u32 from = self->lineCount - lines + i;
        Quad* quads = self->lines.first.get();
        Quad& quad = quads[self->lineCount + i];
        if (self->lineStates.first.get()[from].shadowed == 0) {
            quad = nothing;
            continue;
        }
        quad = quads[from];
        const float half = float((double(quad.right) - quad.left) * 0.5);
        quad.left = float(double(quad.left) - half);
        quad.right = float(double(quad.right) - half);
        chooseLinePicture(self, quad);
        quad.colour = 0xFF000000;
    }
}

void stepScratches(OldFilm* self, const OldFilmSettings* settings, const Scale& scale) {
    if (0.0f >= self->scratchTime) {
        self->scratchOn = self->scratchOn == 0;
        const float pause = self->scratchOn ? settings->scratchPauseHigh : settings->scratchPauseLow;
        self->scratchTime = float(between(0.5f, 1.5f) * pause);
    }
    if (!self->scratchOn) return;
    self->scratches.count = 0;
    const u32 all = exe::PostEffect_GetCount(self->scratchEffect) >> 1;
    u32 shown = whole(between(0.2f, 1.0f) * s32(all));
    if (shown == 0) shown = 1;
    const double highest = 1.0 - scale.top;
    const float lowest = float(double(scale.top) - 1.0);
    for (u32 i = 0; i < shown; ++i) {
        const float size = float(between(settings->scratchSizeLow, settings->scratchSizeHigh));
        const float width = float(between(0.8f, 1.2f) * size * scale.width);
        const float height = float(between(0.8f, 1.2f) * size * scale.height);
        Quad quad{};
        quad.left = float(between(float(-1.0 - width), 1.0f));
        quad.top = float(between(lowest, float(height + highest)));
        const u32 pictures = self->scratchPictures;
        const u32 picture = exe::RandomThreads_NextU32() % pictures;
        quad.right = float(double(quad.left) + width);
        quad.bottom = float(double(quad.top) - height);
        choosePicture(quad, picture, pictures);
        const u32 colour = exe::RandomThreads_NextU32() & 3 ? 0 : 0x473E1A;
        quad.colour = (exe::RandomThreads_NextU32() % 0x60 + 0x50) << 24 | colour;
        append(self->scratches, quad);
    }
    for (u32 i = shown; i < all; ++i) append(self->scratches, nothing);
}

void stepShake(OldFilm* self, const OldFilmSettings* settings, bool strong, const Scale& scale) {
    self->noiseX = float(between(0.0f, 1.0f));
    self->noiseY = float(between(0.0f, 1.0f));
    const float flicker = strong ? 1.0f : 0.2f;
    self->brightness = float(between(float(1.0 - double(settings->flicker) * flicker), 1.0f));
    self->shift = 0.0f;
    if (!strong || !(settings->shake > 0.0f)) return;
    if (0.0f >= self->shakeTime) {
        self->shakeOn = self->shakeOn == 0;
        const float pause = self->shakeOn ? settings->shakePauseHigh : settings->shakePauseLow;
        self->shakeTime = float(between(0.5f, 1.5f) * pause);
    }
    if (self->shakeOn) self->shift = float(between(-0.5f, 0.5f) * settings->shake * scale.height);
}

void draw(const Ref<PostEffect>& effect, const Quad* quads, u32 target) {
    exe::PostEffectGeometry_PopulateCurrentStream(effect, quads);
    exe::PostEffect_SetFrameTarget(effect, target);
    exe::PostEffect_SubmitCurrentEntry(effect);
}

// B529A0
void PostEffectState_RenderOldFilm(OldFilm* self, u32 target, const OldFilmSettings* settings, bool strong, float height, float part) {
    auto* surface = exe::FrameTargets_GetColorSurface(target, 0);
    Scale scale{};
    scale.height = float(2.0 / height);
    const double rows = callVirtual<u32>(surface, 8);
    const double columns = callVirtual<u32>(surface, 7);
    const double width = rows / columns;
    scale.width = float(width + width);
    scale.top = float(0.5 - (0.5 - part) / height);

    const s32 lines = s32(whole(settings->lineCount * 10.0)), specks = s32(whole(settings->speckCount * 1000.0));
    rebuild(self, settings, lines, specks);

    const float now = g_1090AB0->now;
    const float passed = self->lastTime > 0.0f ? float(double(now) - self->lastTime) : 0.0f;
    self->lastTime = now;
    countDown(self, passed);
    self->nextStep -= passed;
    if (!(0.0f < self->nextStep)) {                                        // the pictures change so many times a second
        const float step = 1.0f / settings->rate;
        self->nextStep += step;
        if (!(0.0f < self->nextStep)) self->nextStep = 0.0f;
        if (self->dustEffect.get()) stepDust(self, settings, strong, scale);
        stepSplotch(self, settings, scale);
        if (self->lineCount != 0) stepLines(self, settings, strong, lines, specks, step, scale);
        if (strong && self->scratchEffect.get()) stepScratches(self, settings, scale);
        stepShake(self, settings, strong, scale);
    }

    if (self->dustEffect.get()) draw(self->dustEffect, self->dust.first.get(), target);
    if (self->splotch.colour != 0) draw(self->splotchEffect, &self->splotch, target);
    if (self->lineEffect.get()) draw(self->lineEffect, self->lines.first.get(), target);
    if (strong && self->scratchEffect.get() && self->scratchOn) draw(self->scratchEffect, self->scratches.first.get(), target);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::oldFilm), "auto_effects", "PostEffectState_RenderOldFilm", GAME_MEMBER(PostEffectState_RenderOldFilm)},
};
extern "C" const x32::Fn k3a_00B529A0 = GAME_MEMBER(PostEffectState_RenderOldFilm); extern "C" void k3_00B529A0(x32::Cpu& c) { k3a_00B529A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
