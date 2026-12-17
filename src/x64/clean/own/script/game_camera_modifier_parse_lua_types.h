#pragma once
#include "../auto/auto_support.h"

namespace game::script_game_camera_modifier_parse_lua {
#pragma pack(push, 1)
struct CurvePoint;
struct ModifierCurve;
struct Observer;
struct TargetObserver;
struct TargetList;
struct GameCameraModifier;
struct LuaObject;

struct CurvePoint {
    float time;
    float angle;
};
static_assert(sizeof(CurvePoint) == 0x8);
struct ModifierCurve {
    u8 unknown_0[0x10];
};
static_assert(sizeof(ModifierCurve) == 0x10);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct TargetObserver {
    u32 table;
    u8 unknown_4[0x10];
    Ref<Observer> target;
};
static_assert(sizeof(TargetObserver) == 0x18);
struct TargetList {
    u8 unknown_0[0x10];
};
static_assert(sizeof(TargetList) == 0x10);
struct GameCameraModifier {
    u8 unknown_0[0x10];
    float thetaLinearBlend;
    float rhoLinearBlend;
    ModifierCurve thetaCurve;
    ModifierCurve rhoCurve;
    TargetObserver target;
    s32 thetaTargetCount;
    s32 rhoTargetCount;
    TargetList thetaTargets;
    TargetList rhoTargets;
};
static_assert(sizeof(GameCameraModifier) == 0x78);
struct LuaObject {
    u32 words[5];
};
static_assert(sizeof(LuaObject) == 0x14);
#pragma pack(pop)
}
