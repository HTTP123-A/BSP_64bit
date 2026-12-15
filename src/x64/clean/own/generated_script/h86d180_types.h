#pragma once
#include "../auto/auto_support.h"

namespace game::h86d180 {
#pragma pack(push, 1)
struct LuaObject { u32 words[5]; };
struct Curve;
struct Renderer;
template <class T> struct List { Ref<T> items; s32 count, capacity; };
struct Point { float x, y; };
struct SprayCurves {
    List<Point> first, second;
    List<float> sixth, third, fourth;
    List<u32> fifth;
};
static_assert(sizeof(SprayCurves) == 0x48);
struct EffectWaterTracer {
    u8 unknown_0[0x20];
    s32 showForward, showBackwards, fitToWater;
    float lifetime;
    u8 unknown_30[0x4];
    u32 divisions;
    float lineDistance;
    s32 lod, lastFullLine;
    float textureRate;
    String textureFile, textureFile2;
    float alphaScale, widthScale, heightScale;
    Ref<Curve> alpha, width, heightX, heightY;
    float fadeIn, startTime, startSpeed, stopTime, stopSpeed, widthWave;
    Ref<Curve> widthSpeed;
    s32 headingLines;
    float headingLength;
    s32 texture, texture2;
    u8 localSpace;
    u8 unknown_A1[0x3];
    s32 surface;
    float widthOffset, widthScaler, boneLength;
    s32 boneCount;
    float length;
    u8 hasSpray;
    u8 unknown_BD[0x3];
    s32 spray;
};
static_assert(sizeof(EffectWaterTracer) == 0xC4);
struct Frame {                                                            // in the order of the exe's stack
    LuaObject now;
    Ref<Curve> curve;
    u32 unused_14;
    float timeScale;
    u32 unused_1C[2];
    float alphaScaler;
    SprayCurves spray;
    LuaObject entry, first, table, key, second, third, widthSpeed;
};
#pragma pack(pop)
}
