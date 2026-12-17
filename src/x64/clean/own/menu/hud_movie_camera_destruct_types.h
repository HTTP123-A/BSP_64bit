#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_movie_camera_destruct {
#pragma pack(push, 1)
struct MovieCameraTrack;
struct HudMovieCamera;
struct Object_3;
struct Object_4;
struct Object_5;

struct MovieCameraTrack {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MovieCameraTrack) == 0x4);
struct HudMovieCamera {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x2A0];
    MovieCameraTrack field_414;
    u8 unknown_418[0x80];
    MovieCameraTrack field_498;
};
static_assert(sizeof(HudMovieCamera) == 0x49C);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<HudMovieCamera> hudMovieCamera_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
#pragma pack(pop)
}
