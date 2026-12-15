#pragma once
#include "../auto/auto_support.h"

namespace game::hb529a0 {
#pragma pack(push, 1)
struct OldFilmSettings {
    float rate;
    float dustPauseLow;
    float dustPauseHigh;
    float dustAmount;
    float dustSize;
    float splotchPause;
    float splotchSizeLow;
    float splotchSizeHigh;
    float lineCount;
    float lineWidth;
    float lineDrift;
    float timeLow;
    float timeHigh;
    float speckCount;
    float speckWidth;
    float speckDrift;
    float scratchPauseLow;
    float scratchPauseHigh;
    float scratchAmount;
    float scratchSizeLow;
    float scratchSizeHigh;
    float unknown_54;
    float flicker;
    float shake;
    float shakePauseLow;
    float shakePauseHigh;
};
static_assert(sizeof(OldFilmSettings) == 0x68);
struct Quad {                                                             // one picture on the screen, -1 .. 1
    float left, top, right, bottom;
    float u0, v0, u1, v1;
    u32 colour;
};
static_assert(sizeof(Quad) == 0x24);
struct LineState {
    u8 on;
    u8 shadowed;
    u8 unknown_2[2];
    float time;
    float drift;
};
static_assert(sizeof(LineState) == 0xC);
struct PostEffect {
    u32 table;
    s32 references;
    u8 unknown_8[0x1C];
};
static_assert(sizeof(PostEffect) == 0x24);
template <class T> struct List {
    Ref<T> first;
    u32 count;
    s32 room;
};
struct OldFilm {
    u8 unknown_0[0x8];
    float noiseX;
    float noiseY;
    float brightness;
    float shift;
    u32 dustTexture;
    u32 dustPictures;
    float dustAmount;
    List<Quad> dust;
    Ref<PostEffect> dustEffect;
    u8 dustOn;
    u8 unknown_35[0x3];
    float dustTime;
    u8 unknown_3C[0x4];
    u32 splotchPictures;
    Quad splotch;
    Ref<PostEffect> splotchEffect;
    float splotchTime;
    u32 lineTexture;
    u32 linePictures;
    u32 lineCount;
    List<Quad> lines;
    Ref<PostEffect> lineEffect;
    List<LineState> lineStates;
    u32 scratchTexture;
    u32 scratchPictures;
    float scratchAmount;
    List<Quad> scratches;
    Ref<PostEffect> scratchEffect;
    u8 scratchOn;
    u8 unknown_B5[0x3];
    float scratchTime;
    u8 shakeOn;
    u8 unknown_BD[0x3];
    float shakeTime;
    float nextStep;
    float lastTime;
};
static_assert(sizeof(OldFilm) == 0xCC);
struct Clock {
    u32 unknown_0;
    float now;
};
static_assert(sizeof(Clock) == 0x8);
struct Surface {
    u32 table;
};
static_assert(sizeof(Surface) == 0x4);
#pragma pack(pop)
}
