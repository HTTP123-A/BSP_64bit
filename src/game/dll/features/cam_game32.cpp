#include "cam_sites.h"
#include "guns_env.h"
#include "ci_modes.h"
#include "ci_input2.h"
#include "ci_round4_cam.h"
#include "ci_round4_lua.h"
#include "ci_round4_cbs.h"
#include "ci_round4_iset.h"
#include <intrin.h>
#ifdef X64_PORT
#include "own/camera_input/view_bridge.h"
#endif

namespace ultra::camport {
using namespace ci;
#ifdef X64_PORT
// Matrix helpers use the same environment as their caller. Publish each store before a child runs.
struct PoseEnv : EnvBase<PoseEnv> {
    GameEnv game;
    u32 camera;
    camera_input::MoverPose& pose;
    explicit PoseEnv(u32 address) : camera(address), pose(camera_input::mover(x32::gp(address))) {}
    float* field(u32 address) {
        const u32 offset = address - camera;
        using Base = camera_input::MoverShell;
        using Mode = camera_input::ModeShell;
        if (offset == offsetof(Base, shake)) return &pose.shake;
        if (offset == offsetof(Base, maximum)) return &pose.maximum;
        if (offset == offsetof(Base, minimum)) return &pose.minimum;
        const u32 index = offset - offsetof(Base, aim);
        if (index < sizeof(pose.aim) && index % sizeof(float) == 0) return &pose.aim[index / sizeof(float)];
        if (offset == offsetof(Mode, slide)) return &camera_input::mode(x32::gp(camera)).slide;
        if (offset == offsetof(Mode, distance)) return &camera_input::mode(x32::gp(camera)).distance;
        if (offset == offsetof(Mode, offset)) return &camera_input::mode(x32::gp(camera)).offset;
        return nullptr;
    }
    u32 r32(u32 a) { if (auto* word = field(a)) return bf(*word); return game.r32(a); }
    void w32(u32 a, u32 v) {
        if (auto* word = field(a)) *word = fb(v);
        game.w32(a, v);
    }
    u8 r8(u32 a) { return game.r8(a); }
    void w8(u32 a, u8 v) { game.w8(a, v); }
    u32 mark() { return game.mark(); }
    void release(u32 m) { game.release(m); }
    u32 local(u32 n) { return game.local(n); }
    Ret raw(u32 t, u32 self, u32 d, const u32* args, int n, int kind) {
        return game.raw(t, self, d, args, n, kind);
    }
};
#else
struct PoseEnv : GameEnv { explicit PoseEnv(u32) {} };
#endif

volatile CallCounter calls[site_count] = {};
inline void countCall(volatile CallCounter* counter) {
#if defined(_MSC_VER)
    _InterlockedIncrement(counter);
#else
    __atomic_add_fetch(counter, 1, __ATOMIC_SEQ_CST);
#endif
}
// k_lift_entry_cost 12/12 (CHUA THU trong game): 1 = exact LOCK counters (old); camera_input_install.cpp sets 0 unless
// [hook] lift_checks=1 / [camera_input] checks=1. The counters are statistics (COMP camport, call list). guns::PcScope
// stays: guns::pc_mode() is read by the guns_env.h math of these ports.
volatile long cam_checks = 1;

// The port invokes the original child once. Keep its integer result across
// the port's remaining stores, release(), and the thunk epilogue.
struct CallResultEnv : GameEnv {
    u32 last_call = 0;
    u32 call(u32 target, u32 self, std::initializer_list<u32> args = {}) {
        last_call = GameEnv::call(target, self, args);
        return last_call;
    }
    u32 v(u32 self, u32 offset, std::initializer_list<u32> args = {}) {
        return call(slot(self, offset), self, args);
    }
};

#define CAM_ENTRY(id) \
    guns::PcScope scope(guns::pc_bits_now() ? guns::PC53 : guns::PC24); \
    if (cam_checks) countCall(&calls[id]); else calls[id] = calls[id] + 1

static u32 __stdcall hook_004C43C0(u32 a0) {
    CAM_ENTRY(0);
    GameEnv e;
    return WasPressed_4C43C0(e, a0);
}

static u32 __stdcall hook_004C5090(u32 a0) {
    CAM_ENTRY(1);
    GameEnv e;
    return IsHeld_4C5090(e, a0);
}

static u32 __stdcall hook_00535EE0(u32 a0) {
    CAM_ENTRY(2);
    GameEnv e;
    return WasReleased_535EE0(e, a0);
}

static u32 __stdcall hook_004C50D0(u32 a0) {
    CAM_ENTRY(3);
    GameEnv e;
    return DownEdge_4C50D0(e, a0);
}

static u32 __fastcall hook_00534E90(u32 a0, u32, u32 a1) {
    CAM_ENTRY(4);
    GameEnv e;
    return IsReleasedPositive_534E90(e, a0, a1);
}

static u32 __fastcall hook_00A92090(u32 a0, u32) {
    CAM_ENTRY(5);
    GameEnv e;
    return HasDeviceQuery1C_A92090(e, a0);
}

static void __fastcall hook_00A92370(u32 a0, u32) {
    CAM_ENTRY(6);
    GameEnv e;
    PollBindings_A92370(e, a0);
}

static u32 __fastcall hook_00A91A50(u32 a0, u32, u32 a1, u32 a2, u32 a3) {
    CAM_ENTRY(7);
    GameEnv e;
    return Listener_A91A50(e, a0, fb(a1), u8(a2), u8(a3));
}

static void __fastcall hook_00A92C40(u32 a0, u32, u32 a1) {
    CAM_ENTRY(8);
    GameEnv e;
    ManagerUpdate_A92C40(e, a0, fb(a1));
}

static void __fastcall hook_00A92D40(u32 a0, u32, u32 a1, u32 a2, u32 a3) {
    CAM_ENTRY(9);
    GameEnv e;
    ActivateContext_A92D40(e, a0, a1, u8(a2), a3);
}

static void __fastcall hook_00A93020(u32 a0, u32) {
    CAM_ENTRY(10);
    GameEnv e;
    RefreshContexts_A93020(e, a0);
}

static void __fastcall hook_00A933F0(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(11);
    GameEnv e;
    SetContextLevel_A933F0(e, a0, a1, a2);
}

static u32 __fastcall hook_00A90490(u32 a0, u32, u32 a1) {
    CAM_ENTRY(12);
    GameEnv e;
    return ActiveCountReached_A90490(e, a0, a1);
}

static void __fastcall hook_00A918A0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(13);
    GameEnv e;
    UpdateDevices_A918A0(e, a0, fb(a1));
}

static u32 __fastcall hook_004BA6D0(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(14);
    GameEnv e;
    return GetDevice_4BA6D0(e, a0, a1, a2);
}

static u32 __fastcall hook_00A90F90(u32 a0, u32) {
    CAM_ENTRY(15);
    GameEnv e;
    return AnyDeviceHasInput_A90F90(e, a0);
}

static u32 __fastcall hook_00A90180(u32 a0, u32) {
    CAM_ENTRY(16);
    GameEnv e;
    return AnyJoystickButton_A90180(e, a0);
}

static u32 __fastcall hook_00A2C100(u32 a0, u32) {
    CAM_ENTRY(17);
    GameEnv e;
    return IsAltDown_A2C100(e, a0);
}

static u32 __fastcall hook_00604A20(u32 a0, u32) {
    CAM_ENTRY(18);
    GameEnv e;
    return InGameAllowsInput_604A20(e, a0);
}

static u32 __fastcall hook_00A95E70(u32 a0, u32, u32 a1) {
    CAM_ENTRY(19);
    GameEnv e;
    return KeyDown_A95E70(e, a0, a1);
}

static float __fastcall hook_00A95E90(u32 a0, u32, u32 a1) {
    CAM_ENTRY(20);
    GameEnv e;
    return KeyValue_A95E90(e, a0, a1);
}

static u32 __fastcall hook_00A95F10(u32 a0, u32) {
    CAM_ENTRY(21);
    GameEnv e;
    return KeySelect_A95F10(e, a0);
}

static u32 __fastcall hook_00A95F00(u32 a0, u32) {
    CAM_ENTRY(22);
    GameEnv e;
    return KeysActive_A95F00(e, a0);
}

static u32 __fastcall hook_00A9A4A0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(23);
    GameEnv e;
    return KeyboardPoll_A9A4A0(e, a0, fb(a1));
}

static u32 __fastcall hook_00A99F70(u32 a0, u32, u32 a1) {
    CAM_ENTRY(24);
    GameEnv e;
    return MouseDown_A99F70(e, a0, a1);
}

static float __fastcall hook_00A99FE0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(25);
    GameEnv e;
    return MouseValue_A99FE0(e, a0, a1);
}

static u32 __fastcall hook_00A9A7F0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(26);
    GameEnv e;
    return XInputPoll_A9A7F0(e, a0, fb(a1));
}

static u32 __fastcall hook_00A94B50(u32 a0, u32, u32 a1) {
    CAM_ENTRY(27);
    GameEnv e;
    return FindRequest_A94B50(e, a0, a1);
}

static u32 __fastcall hook_00A94D40(u32 a0, u32) {
    CAM_ENTRY(28);
    GameEnv e;
    return FindCurrent_A94D40(e, a0);
}

static void __fastcall hook_00A957D0(u32 a0, u32) {
    CAM_ENTRY(29);
    GameEnv e;
    ValidateHandle_A957D0(e, a0);
}

static void __fastcall hook_00A949A0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(30);
    GameEnv e;
    RefreshChannel_A949A0(e, a0, a1);
}

static void __fastcall hook_00A954C0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(31);
    GameEnv e;
    PumpRequests_A954C0(e, a0, fb(a1));
}

static void __stdcall hook_00A95960(u32 a0) {
    CAM_ENTRY(32);
    GameEnv e;
    PumpCurrent_A95960(e, fb(a0));
}

static void __fastcall hook_00A93FC0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(33);
    GameEnv e;
    FadingUpdate_A93FC0(e, a0, fb(a1));
}

static u32 __fastcall hook_008723D0(u32 a0, u32) {
    CAM_ENTRY(34);
    GameEnv e;
    return FadingExpired_8723D0(e, a0);
}

static void __fastcall hook_00A94510(u32 a0, u32, u32 a1) {
    CAM_ENTRY(35);
    GameEnv e;
    AlternatingUpdate_A94510(e, a0, fb(a1));
}

static void __fastcall hook_00A95780(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(36);
    GameEnv e;
    InsertRequest_A95780(e, a0, a1, a2);
}

static float __stdcall hook_00A91D60(u32 a0, u32 a1) {
    CAM_ENTRY(37);
    return k::AdjustPaired(fb(a0), fb(a1));
}

static float __stdcall hook_00438B10(u32 a0, u32 a1) {
    CAM_ENTRY(38);
    return k::WrapSub(fb(a0), fb(a1));
}

static float __stdcall hook_00438AA0(u32 a0, u32 a1) {
    CAM_ENTRY(39);
    return k::WrapAdd(fb(a0), fb(a1));
}

static float __stdcall hook_0078FCF0(u32 a0) {
    CAM_ENTRY(40);
    return k::EaseInOutQuad(fb(a0));
}

static u32 __fastcall hook_00B62D10(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(41);
    GameEnv e;
    return Vec4Transform_B62D10(e, a0, a1, a2);
}

static u32 __fastcall hook_0042C040(u32 a0, u32, u32 a1) {
    CAM_ENTRY(42);
    GameEnv e;
    return MoverGetVelocity_42C040(e, a0, a1);
}

static u32 __fastcall hook_0042DEF0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(43);
    GameEnv e;
    return MoverGetMatrix_42DEF0(e, a0, a1);
}

static u32 __fastcall hook_0042C750(u32 a0, u32, u32 a1, u32 a2, u32 a3, u32 a4) {
    CAM_ENTRY(44);
    GameEnv e;
    return MoverTurnToward_42C750(e, a0, fb(a1), fb(a2), fb(a3), fb(a4));
}

static void __fastcall hook_0078FAF0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(45);
    GameEnv e;
    MovieApproachOffset_78FAF0(e, a0, fb(a1));
}

static u32 __fastcall hook_00AA1FE0(u32 a0, u32) {
    CAM_ENTRY(46);
    GameEnv e;
    return GuiAspectExtent_AA1FE0(e, a0);
}

static u32 __fastcall hook_0043A660(u32 a0, u32 a1, u32 a2, u32 a3) {
    CAM_ENTRY(47);
    GameEnv e;
    return ProjectWorldToScreen_43A660(e, a0, a1, a2, u8(a3));
}

static u32 __fastcall hook_00439F50(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    CAM_ENTRY(48);
    GameEnv e;
    return UnprojectScreenRay_439F50(e, a0, a1, fb(a2), fb(a3), a4);
}

static void __fastcall hook_0042A9C0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(49);
    GameEnv e;
    MoverSetZoomOn_42A9C0(e, a0, u8(a1));
}

static void __fastcall hook_0051E650(u32 a0, u32, u32 a1) {
    CAM_ENTRY(50);
    GameEnv e;
    BinocAddClampedPitch_51E650(e, a0, fb(a1));
}

static void __fastcall hook_0051E6E0(u32 a0, u32) {
    CAM_ENTRY(51);
    GameEnv e;
    BinocApplyFov_51E6E0(e, a0);
}

static void __fastcall hook_0051E7E0(u32 a0, u32) {
    CAM_ENTRY(52);
    GameEnv e;
    BinocUpdateZoom_51E7E0(e, a0);
}

static void __fastcall hook_0051EF00(u32 a0, u32, u32 a1) {
    CAM_ENTRY(53);
    GameEnv e;
    BinocUpdateRaise_51EF00(e, a0, fb(a1));
}

static void __fastcall hook_0051F050(u32 a0, u32 a1, u32 a2, u32 a3) {
    CAM_ENTRY(54);
    GameEnv e;
    BinocTurnMover_51F050(e, a0, a1, fb(a2), fb(a3));
}

static u32 __fastcall hook_0045AF70(u32 a0, u32, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6) {
    CAM_ENTRY(55);
    CallResultEnv e;
    MovieTrackAddShake_45AF70(e, a0, a1, a2, a3, a4, a5, u8(a6));
    return e.last_call;
}

static u32 __fastcall hook_0042DA30(u32 a0, u32, u32 a1) {
    CAM_ENTRY(56);
    GameEnv e;
    return MoverGetCameraNodeWorld_42DA30(e, a0, a1);
}

static u32 __fastcall hook_00435410(u32 a0, u32, u32 a1) {
    CAM_ENTRY(57);
    CallResultEnv e;
    MoverStepBase_435410(e, a0, fb(a1));
    return e.last_call;
}

static u32 __fastcall hook_0078E8E0(u32 a0, u32) {
    CAM_ENTRY(58);
    CallResultEnv e;
    HudMovieCameraStop_78E8E0(e, a0);
    return e.last_call;
}

static u32 __fastcall hook_00A93EA0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(59);
    GameEnv e;
    return DeviceQuery1CFalse_A93EA0(e, a0, a1);
}

static u32 __fastcall hook_0053D2C0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(60);
    GameEnv e;
    FreeCamObserverOnReleased_53D2C0(e, a0, a1);
    return a1;
}

static u32 __fastcall hook_00555800(u32, u32) {
    CAM_ENTRY(61);
    return ControlBindingScreenId_555800();
}

static void __fastcall hook_00B71360(u32 a0, u32) {
    CAM_ENTRY(62);
    GameEnv e;
    CameraExecuteFrameCommand_B71360(e, a0);
}

static u32 __fastcall hook_00B71490(u32 a0, u32, u32 a1) {
    CAM_ENTRY(63);
    CallResultEnv e;
    CameraSetViewMatrix_B71490(e, a0, a1);
    return e.last_call;
}

static u32 __fastcall hook_00B71460(u32 a0, u32, u32 a1) {
    CAM_ENTRY(64);
    CallResultEnv e;
    CameraSetWorldMatrix_B71460(e, a0, a1);
    return e.last_call;
}

static u32 __fastcall hook_00B71400(u32 a0, u32, u32 a1) {
    CAM_ENTRY(65);
    CallResultEnv e;
    CameraSetWorldPosition_B71400(e, a0, a1);
    return e.last_call;
}

static u32 __fastcall hook_00B71530(u32 a0, u32, u32 a1) {
    if (*reinterpret_cast<const u32*>(a0 + 0x2F0) & 4u) {   // frustum is current (nearly always): B651E0 inline, see hook_00419440
        calls[66] = calls[66] + 1;
        const float* s = reinterpret_cast<const float*>(a1);
        const float* pl = reinterpret_cast<const float*>(a0 + 0x2F4);
        const i32 n = *reinterpret_cast<const i32*>(a0 + 0x2F4 + 0x140);
        const float x = s[0], y = s[1], z = s[2], r = s[3], nr = *reinterpret_cast<const float*>(0x00D7A208) - r;
        u32 m = 0;
        for (i32 i = 0; i < n; ++i, pl += 5) {
            const float d = (pl[1] * y + pl[0] * x) + pl[2] * z;
            const float q = d - pl[3];
            if (nr > q) return 0xAAA;   // outside
            if (q > r) m |= 1u << ((2 * i) & 31);
        }
        return m;
    }
    CAM_ENTRY(66);
    GameEnv e;
    return CameraClassifySphere_B71530(e, a0, a1);
}

static u32 __fastcall hook_00B71590(u32 a0, u32, u32 a1) {
    CAM_ENTRY(67);
    GameEnv e;
    return CameraClassifyAabb_B71590(e, a0, a1);
}

static void __fastcall hook_004D6410(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(68);
    GameEnv e;
    GameInputSetLevelSet_4D6410(e, a0, a1, a2);
}

static u32 __stdcall hook_0067C970() {
    CAM_ENTRY(69);
    CallResultEnv e;
    GameRebindPrimaryInput_67C970(e);
    return e.last_call;
}

static u32 __fastcall hook_00470470(u32 a0, u32) {
    CAM_ENTRY(70);
    GameEnv e;
    HitRecordReset_470470(e, a0);
    return a0;
}

static u32 __fastcall hook_0042EF90(u32 a0, u32, u32 a1) {
    CAM_ENTRY(71);
    GameEnv e;
    return MoverClipToWorld_42EF90(e, a0, a1);
}

static void __fastcall hook_0042F0C0(u32 a0, u32) {
    CAM_ENTRY(72);
    GameEnv e;
    MoverKeepAboveWater_42F0C0(e, a0);
}

static void __fastcall hook_004329D0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(73);
    PoseEnv e(a0);
    MoverApplyShake_4329D0(e, a0, fb(a1));
}

static void __fastcall hook_00A97390(u32, u32) {
    CAM_ENTRY(74);
    BackendPreTickNoOp_A97390();
}

static u32 __fastcall hook_00A96360(u32, u32) {
    CAM_ENTRY(75);
    return KeyboardDeviceName_A96360();
}

static u32 __fastcall hook_00A90EC0(u32, u32) {
    CAM_ENTRY(76);
    return BackendDefaultSlot08False_A90EC0();
}

static u32 __fastcall hook_00A934B0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(77);
    CallResultEnv e;
    BindingVectorSwapRemove_A934B0(e, a0, a1);
    return e.last_call;
}

static void __fastcall hook_00A91E80(u32 a0, u32) {
    CAM_ENTRY(78);
    GameEnv e;
    RebindDeviceReferences_A91E80(e, a0);
}

static u32 __fastcall hook_00A98780(u32 a0, u32, u32 a1) {
    CAM_ENTRY(79);
    GameEnv e;
    return JoystickBindingDown_A98780(e, a0, a1);
}

void SetMouseStateFilter(void (*filter)(u8* state)) { mouseStateFilter = filter; }

static u32 __fastcall hook_00A9A180(u32 a0, u32, u32 a1) {
    CAM_ENTRY(80);
    GameEnv e;
    return MousePoll_A9A180(e, a0, fb(a1));
}

static void __fastcall hook_00A93440(u32 a0, u32, u32 a1) {
    CAM_ENTRY(81);
    GameEnv e;
    BindingVectorAppendCopy_A93440(e, a0, a1);
}

static u32 __fastcall hook_00A92E70(u32 a0, u32, u32 a1) {
    CAM_ENTRY(82);
    GameEnv e;
    return ContextWordsAssign_A92E70(e, a0, a1);
}

static void __fastcall hook_00A90EE0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(83);
    GameEnv e;
    BackendRemoveActiveDevice_A90EE0(e, a0, a1);
}

static u32 __fastcall hook_0045BE40(u32 a0, u32) {
    CAM_ENTRY(84);
    CallResultEnv e;
    MovieTrackDestroy_45BE40(e, a0);
    return e.last_call;
}

static void __fastcall hook_0042F800(u32 a0, u32, u32 a1) {
    CAM_ENTRY(85);
    PoseEnv e(a0);
    PlaneChaseUpdateOffsets_42F800(e, a0, fb(a1));
}

static u32 __fastcall hook_00430020(u32 a0, u32, u32 a1) {
    CAM_ENTRY(86);
    CallResultEnv e;
    TorpedoCamStep_430020(e, a0, fb(a1));
    return e.last_call;
}

static void __fastcall hook_00432ED0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(87);
    GameEnv e;
    CaptainCamUpdate_432ED0(e, a0, fb(a1));
}

static void __fastcall hook_00434140(u32 a0, u32, u32 a1) {
    CAM_ENTRY(88);
    GameEnv e;
    SubCamStep_434140(e, a0, fb(a1));
}

static void __fastcall hook_0059AB10(u32 a0, u32, u32 a1) {
    CAM_ENTRY(89);
    GameEnv e;
    MapAnimateZoom_59AB10(e, a0, fb(a1));
}

static float __fastcall hook_0059ABC0(u32 a0, u32) {
    CAM_ENTRY(90);
    GameEnv e;
    return MapZoomScaleForMode_59ABC0(e, a0);
}

static u32 __fastcall hook_0059AD20(u32 a0, u32, u32 a1) {
    CAM_ENTRY(91);
    GameEnv e;
    MapForceCursorPos_59AD20(e, a0, a1);
    return a1;
}

static void __fastcall hook_0059F7C0(u32 a0, u32, u32 a1, u32 a2, u32 a3) {
    CAM_ENTRY(92);
    GameEnv e;
    MapWorldToClampedPoint_59F7C0(e, a0, a1, a2, a3);
}

static u32 __fastcall hook_0078CFF0(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(93);
    CallResultEnv e;
    EnvApplyToCamera_78CFF0(e, a0, a1, fb(a2));
    return e.last_call;
}

static void __fastcall hook_00452BD0(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(94);
    GameEnv e;
    LensFlareUpdate_452BD0(e, a0, fb(a1), fb(a2));
}

static u32 __stdcall hook_00B0EB10(u32 a0, u32 a1) {
    CAM_ENTRY(95);
    GameEnv e;
    CameraFarCornerRays_B0EB10(e, a0, a1);
    return a1;
}

static u32 __fastcall hook_00A98E30(u32 a0, u32, u32 a1) {
    CAM_ENTRY(96);
    GameEnv e;
    return JoystickPoll_A98E30(e, a0, fb(a1));
}

static void __fastcall hook_00A97FA0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(97);
    GameEnv e;
    GuidVectorAppend_A97FA0(e, a0, a1);
}

static u32 __fastcall hook_006A9F70(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(98);
    GameEnv e;
    return InputSettingsIsInAxisPair_6A9F70(e, a0, a1, a2);
}

static void __fastcall hook_0042B260(u32 a0, u32) {
    CAM_ENTRY(99);
    GameEnv e;
    NormalizeWithFloor_42B260(e, a0);
}

static float __fastcall hook_0042B2F0(u32 a0, u32) {
    CAM_ENTRY(100);
    GameEnv e;
    return Length_42B2F0(e, a0);
}

// L 13/12 (CHUA THU): the three busiest helpers of the render thread (6,000-8,000 calls per frame each) without env, PcScope or x87 math.
// Same operation order in single precision = identical to the exe on a PC24 thread; a PC53 worker takes the branch with doubles (gunners, torpedoes and bombs run there;
// entry_weapon_ports32, 14/12). xmm0..4 only, as before.
static __declspec(naked) float __fastcall hook_00419440(u32, u32) {
    __asm {
        inc dword ptr [calls + 404]
        movss xmm0, dword ptr [ecx]
        movss xmm1, dword ptr [ecx + 4]
        movss xmm2, dword ptr [ecx + 8]
        mulss xmm0, xmm0
        mulss xmm1, xmm1
        mulss xmm2, xmm2
        sub esp, 4
        fnstcw word ptr [esp]
        test byte ptr [esp + 1], 2
        jnz wide
        addss xmm0, xmm1
        addss xmm0, xmm2
    root:
        sqrtss xmm0, xmm0
        movss dword ptr [esp], xmm0
        fld dword ptr [esp]
        add esp, 4
        ret
    wide:
        cvtss2sd xmm0, xmm0
        cvtss2sd xmm1, xmm1
        cvtss2sd xmm2, xmm2
        addsd xmm0, xmm1
        addsd xmm0, xmm2
        cvtsd2ss xmm0, xmm0
        jmp root
    }
}
static_assert(101 * sizeof(calls[0]) == 404 && 110 * sizeof(calls[0]) == 440 && 66 * sizeof(calls[0]) == 264);

static float __fastcall hook_00419260(u32 a0, u32) {
    CAM_ENTRY(102);
    GameEnv e;
    return RecipLength2_419260(e, a0);
}

static u32 __fastcall hook_00419510(u32 a0, u32 a1) {
    CAM_ENTRY(103);
    GameEnv e;
    return Normalize_419510(e, a0, a1);
}

static u32 __fastcall hook_004134F0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(104);
    GameEnv e;
    return MatCopy_4134F0(e, a0, a1);
}

static u32 __fastcall hook_00413920(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(105);
    GameEnv e;
    return MatMul_413920(e, a0, a1, a2);
}

static u32 __fastcall hook_00B646E0(u32 a0, u32 a1) {
    CAM_ENTRY(106);
    GameEnv e;
    return MatRotY_B646E0(e, a0, a1);
}

static u32 __fastcall hook_00B64640(u32 a0, u32 a1) {
    CAM_ENTRY(107);
    GameEnv e;
    return MatRotX_B64640(e, a0, a1);
}

static u32 __fastcall hook_0042D5A0(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(108);
    GameEnv e;
    return MatSetForwardUp_42D5A0(e, a0, a1, a2);
}

static u32 __fastcall hook_0042D5E0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(109);
    GameEnv e;
    return MatSetForward_42D5E0(e, a0, a1);
}

// 11/12 CB8_CAM AV at 0x7C11B9: the exe returns out in EAX (mov eax,[esp+10h]) and 0x7C1180 uses it
static __declspec(naked) u32 __fastcall hook_004142E0(u32, u32, u32, u32) {   // ecx = p, [esp+4] = out, [esp+8] = M
    __asm {
        inc dword ptr [calls + 440]
        push eax
        fnstcw word ptr [esp]
        test byte ptr [esp + 1], 2
        pop eax
        jnz wide
        movss xmm0, dword ptr [ecx]
        movss xmm1, dword ptr [ecx + 4]
        movss xmm2, dword ptr [ecx + 8]
        mov eax, dword ptr [esp + 4]
        mov ecx, dword ptr [esp + 8]
        shufps xmm0, xmm0, 0
        shufps xmm1, xmm1, 0
        shufps xmm2, xmm2, 0
        movups xmm3, xmmword ptr [ecx]
        movups xmm4, xmmword ptr [ecx + 10h]
        mulps xmm0, xmm3
        mulps xmm1, xmm4
        movups xmm3, xmmword ptr [ecx + 20h]
        movups xmm4, xmmword ptr [ecx + 30h]
        addps xmm0, xmm1
        mulps xmm2, xmm3
        addps xmm0, xmm2
        addps xmm0, xmm4
        movlps qword ptr [eax], xmm0
        movhlps xmm0, xmm0
        movss dword ptr [eax + 8], xmm0
        ret 8
    wide:
        push edx
        mov edx, dword ptr [esp + 12]
        cvtss2sd xmm0, dword ptr [ecx]
        cvtss2sd xmm1, dword ptr [ecx + 4]
        cvtss2sd xmm2, dword ptr [ecx + 8]
        unpcklpd xmm0, xmm0
        unpcklpd xmm1, xmm1
        unpcklpd xmm2, xmm2
        cvtps2pd xmm3, qword ptr [edx + 10h]
        cvtps2pd xmm4, qword ptr [edx]
        mulpd xmm3, xmm1
        mulpd xmm4, xmm0
        addpd xmm3, xmm4
        cvtps2pd xmm4, qword ptr [edx + 20h]
        mulpd xmm4, xmm2
        addpd xmm3, xmm4
        cvtps2pd xmm4, qword ptr [edx + 30h]
        addpd xmm3, xmm4
        cvtss2sd xmm4, dword ptr [edx + 18h]
        mulsd xmm1, xmm4
        cvtss2sd xmm4, dword ptr [edx + 8]
        mulsd xmm0, xmm4
        addsd xmm0, xmm1
        cvtss2sd xmm4, dword ptr [edx + 28h]
        mulsd xmm2, xmm4
        addsd xmm0, xmm2
        cvtss2sd xmm4, dword ptr [edx + 38h]
        addsd xmm0, xmm4
        cvtpd2ps xmm3, xmm3
        cvtsd2ss xmm0, xmm0
        mov eax, dword ptr [esp + 8]
        movlps qword ptr [eax], xmm3
        movss dword ptr [eax + 8], xmm0
        pop edx
        ret 8
    }
}

static void __fastcall hook_00982540(u32 a0, u32) {
    CAM_ENTRY(111);
    GameEnv e;
    WarningPumpInputChannel_982540(e, a0);
}

static void __fastcall hook_00B0DB00(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(112);
    GameEnv e;
    CameraHistoryUpdate_B0DB00(e, a0, fb(a1), a2);
}

static u32 __fastcall hook_005803E0(u32 a0, u32 a1, u32 a2, u32 a3) {
    CAM_ENTRY(113);
    GameEnv e;
    return LerpRounded_5803E0(e, a0, a1, a2, a3);
}

static u32 __fastcall hook_00B642F0(u32 a0, u32, u32 a1, u32 a2, u32 a3, u32 a4) {
    CAM_ENTRY(114);
    GameEnv e;
    return MatPerspective_B642F0(e, a0, fb(a1), fb(a2), fb(a3), fb(a4));
}

static float __stdcall hook_00412E20(u32 a0) {
    CAM_ENTRY(115);
    return k::TanX87(fb(a0));
}

static u32 __fastcall hook_006AAC50(u32 a0, u32, u32 a1, u32 a2, u32 a3, u32 a4) {
    CAM_ENTRY(116);
    GameEnv e;
    return InputSettingsFindBindingConflict_6AAC50(e, a0, a1, a2, a3, a4);
}

static u32 __fastcall hook_00552250(u32 a0, u32) {
    CAM_ENTRY(117);
    GameEnv e;
    return Vec16Count_552250(e, a0);
}

static u32 __fastcall hook_0048F230(u32 a0, u32) {
    CAM_ENTRY(118);
    GameEnv e;
    return BitRefGet_48F230(e, a0);
}

static u32 __fastcall hook_0048D3B0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(119);
    GameEnv e;
    return BitIterAdvance_48D3B0(e, a0, a1);
}

static u32 __fastcall hook_0055CEC0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(120);
    GameEnv e;
    return CbsScrollToSelection_55CEC0(e, a0, u8(a1));
}

static void __fastcall hook_005539E0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(121);
    GameEnv e;
    CbsOnWidgetReleased_5539E0(e, a0, a1);
}

static u32 __fastcall hook_005F2290(u32 a0, u32) {
    CAM_ENTRY(122);
    GameEnv e;
    return CbsSliderValueFromRow_5F2290(e, a0);
}

static u32 __fastcall hook_004F9B30(u32 a0, u32 a1, u32 a2) {
    CAM_ENTRY(123);
    GameEnv e;
    return Cross_4F9B30(e, a0, a1, a2);
}

static float __stdcall hook_0042CF10(u32 a0) {
    CAM_ENTRY(124);
    GameEnv e;
    return AsinClamped_42CF10(e, fb(a0));
}

static void __fastcall hook_0042D2E0(u32 a0, u32 a1, u32 a2, u32 a3) {
    CAM_ENTRY(125);
    GameEnv e;
    ExtractAngles_42D2E0(e, a0, a1, a2, a3);
}

static void __fastcall hook_0085DC80(u32 a0, u32) {
    CAM_ENTRY(126);
    GameEnv e;
    OrthonormalizeBasisRows_85DC80(e, a0);
}

static u32 __fastcall hook_0042DCD0(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(127);
    GameEnv e;
    return MoverUpdateFocus_42DCD0(e, a0, fb(a1), u8(a2));
}

static void __fastcall hook_00796F40(u32 a0, u32, u32 a1) {
    CAM_ENTRY(128);
    GameEnv e;
    CameraPathRecordOnEntityReleased_796F40(e, a0, a1);
}

static u32 __fastcall hook_00555820(u32 a0, u32) {
    CAM_ENTRY(129);
    CallResultEnv e;
    CbsDestruct_555820(e, a0);
    return e.last_call;
}

static void __fastcall hook_00433800(u32 a0, u32, u32 a1) {
    CAM_ENTRY(130);
    PoseEnv e(a0);
    SubCamPlaceSurfaced_433800(e, a0, a1);
}

static void __fastcall hook_00433CB0(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(131);
    PoseEnv e(a0);
    SubCamPlaceSubmerged_433CB0(e, a0, a1, u8(a2));
}

static u32 __stdcall hook_00CC9E30() {
    CAM_ENTRY(132);
    GameEnv e;
    return DeadlineMapStaticInit_CC9E30(e);
}

static u32 __stdcall hook_00CD9EC0() {
    CAM_ENTRY(133);
    GameEnv e;
    DeadlineMapStaticDestroy_CD9EC0(e);
    return 0;
}

static u32 __fastcall hook_00B632D0(u32 a0, u32 a1) {
    CAM_ENTRY(134);
    GameEnv e;
    return MatInvertGeneral_B632D0(e, a0, a1);
}

static void __fastcall hook_007AFE80(u32 a0, u32, u32 a1, u32 a2, u32 a3, u32 a4) {
    CAM_ENTRY(135);
    GameEnv e;
    CameraPathSampleLocalCubic_7AFE80(e, a0, fb(a1), a2, a3, a4);
}

static void __fastcall hook_0079A3B0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(136);
    GameEnv e;
    HudMovieCameraUpdate_79A3B0(e, a0, fb(a1));
}

static u32 __fastcall hook_007A49A0(u32 a0, u32, u32 a1, u32 a2, u32 a3) {
    CAM_ENTRY(137);
    GameEnv e;
    return MovCamPickRandomDeckCamera_7A49A0(e, a0, a1, a2, a3);
}

static void __fastcall hook_007A4EF0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(138);
    GameEnv e;
    MovCamSeedAnglesFromVehicleCamera_7A4EF0(e, a0, a1);
}

static u32 __fastcall hook_008B6ED0(u32 a0, u32) {
    CAM_ENTRY(139);
    Lua4GameEnv e;
    return LuaMovCamResetSpeedLimits_8B6ED0(e, a0);
}

static u32 __fastcall hook_008B2FE0(u32 a0, u32) {
    CAM_ENTRY(140);
    Lua4GameEnv e;
    return LuaMovCamHandModeDeck_8B2FE0(e, a0);
}

static u32 __fastcall hook_008B5DF0(u32 a0, u32) {
    CAM_ENTRY(141);
    Lua4GameEnv e;
    return LuaMovCamTompiMode_8B5DF0(e, a0);
}

static u32 __fastcall hook_008B5870(u32 a0, u32) {
    CAM_ENTRY(142);
    Lua4GameEnv e;
    return LuaMovCamTompiModeWeak_8B5870(e, a0);
}

static u32 __fastcall hook_008B3270(u32 a0, u32) {
    CAM_ENTRY(143);
    Lua4GameEnv e;
    return LuaMovCamHandModeOverview_8B3270(e, a0);
}

static u32 __fastcall hook_008B3740(u32 a0, u32) {
    CAM_ENTRY(144);
    Lua4GameEnv e;
    return LuaMovCamRefPos_8B3740(e, a0);
}

static u32 __fastcall hook_008B3C70(u32 a0, u32) {
    CAM_ENTRY(145);
    Lua4GameEnv e;
    return LuaMovCamRefPosPolar_8B3C70(e, a0);
}

static u32 __fastcall hook_008B52F0(u32 a0, u32) {
    CAM_ENTRY(146);
    Lua4GameEnv e;
    return LuaMovCamViktorMode_8B52F0(e, a0);
}

static u32 __fastcall hook_008B47E0(u32 a0, u32) {
    CAM_ENTRY(147);
    Lua4GameEnv e;
    return LuaMovCamPathWalk_8B47E0(e, a0);
}

static u32 __fastcall hook_008B6740(u32 a0, u32) {
    CAM_ENTRY(148);
    Lua4GameEnv e;
    return LuaMovCamAddInterpolator_8B6740(e, a0);
}

static u32 __fastcall hook_008BFEE0(u32 a0, u32) {
    CAM_ENTRY(149);
    Lua4GameEnv e;
    return LuaGetMapCursorPos_8BFEE0(e, a0);
}

static u32 __fastcall hook_008C0070(u32 a0, u32) {
    CAM_ENTRY(150);
    Lua4GameEnv e;
    return LuaForceMapCursorPos_8C0070(e, a0);
}

static u32 __fastcall hook_0088EDC0(u32 a0, u32) {
    CAM_ENTRY(151);
    Lua4GameEnv e;
    return LuaGetControlFactor_88EDC0(e, a0);
}

static void __fastcall hook_0055FCA0(u32 a0, u32, u32 a1, u32 a2) {
    CAM_ENTRY(152);
    GameEnv e;
    CbsListboxListener04_55FCA0(e, a0, a1, a2);
}

static void __fastcall hook_00560430(u32 a0, u32, u32 a1) {
    CAM_ENTRY(153);
    GameEnv e;
    CbsUpdate_560430(e, a0, a1);
}

static void __fastcall hook_00555DC0(u32 a0, u32) {
    CAM_ENTRY(154);
    GameEnv e;
    CbsBindWidgets_555DC0(e, a0);
}

static u32 __fastcall hook_0055D380(u32 a0, u32) {
    CAM_ENTRY(155);
    CallResultEnv e;
    CbsBuildSettingsList_55D380(e, a0);
    return e.last_call;
}

static void __fastcall hook_0055E3A0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(156);
    GameEnv e;
    CbsRefreshPage_55E3A0(e, a0, a1);
}

static void __fastcall hook_006A51C0(u32 a0, u32, u32 a1) {
    CAM_ENTRY(157);
    GameEnv e;
    InputSettingsWriteKeyboardArchive_6A51C0(e, a0, a1);
}

static u32 __fastcall hook_006A5640(u32 a0, u32, u32 a1) {
    CAM_ENTRY(158);
    CallResultEnv e;
    InputSettingsWriteControlPreset_6A5640(e, a0, a1);
    return e.last_call;
}

static u32 __fastcall hook_006ABA50(u32 a0, u32, u32 a1) {
    CAM_ENTRY(159);
    CallResultEnv e;
    InputSettingsReadKeyboardArchive_6ABA50(e, a0, a1);
    return e.last_call;
}

static void __fastcall hook_006A7BE0(u32 a0, u32) {
    CAM_ENTRY(160);
    Iset4BigEnv e;
    InputSettingsLoadDataTables_6A7BE0(e, a0);
}

static void __fastcall hook_006AB820(u32 a0, u32) {
    CAM_ENTRY(161);
    GameEnv e;
    InputSettingsPreserveDefaultBindings_6AB820(e, a0);
}

static void __fastcall hook_00698730(u32 a0, u32) {
    CAM_ENTRY(162);
    GameEnv e;
    InputConfigurationClear_698730(e, a0);
}

static void __fastcall hook_006A33F0(u32 a0, u32, u32 a1, u32 a2, u32 a3) {
    CAM_ENTRY(163);
    GameEnv e;
    InputSettingsCollectActionBindingTexts_6A33F0(e, a0, a1, a2, a3);
}

static u32 __fastcall hook_00698A10(u32 a0, u32) {
    CAM_ENTRY(164);
    CallResultEnv e;
    InputConfigurationLoad_698A10(e, a0);
    return e.last_call;
}

static u32 __fastcall hook_0055BF00(u32 a0, u32, u32 a1, u32 a2, u32 a3, u32 a4) {
    CAM_ENTRY(165);
    GameEnv e;
    return InputDeviceMapInsertHint_55BF00(e, a0, a1, a2, a3, a4);
}

const Site sites[] = {
    {0, int(::game::exe::fn::input::actionPressed), (void*)hook_004C43C0, "WasPressed"},
    {1, int(::game::exe::fn::camera::BSP_InputManager_IsActionHeld), (void*)hook_004C5090, "IsHeld"},
    {2, int(::game::exe::fn::camera::BSP_InputAction_WasReleasedThisFrame), (void*)hook_00535EE0, "WasReleased"},
    {3, int(::game::exe::fn::camera::BSP_InputManager_WasActionPressed), (void*)hook_004C50D0, "DownEdge"},
    {4, int(::game::exe::fn::camera::BSP_InputAction_IsReleasedPositive), (void*)hook_00534E90, "IsReleasedPositive"},
    {5, int(::game::exe::fn::camera::BSP_InputAction_HasDeviceQuery1C), (void*)hook_00A92090, "HasDeviceQuery1C"},
    {6, int(::game::exe::fn::camera::BSP_InputAction_PollBindings), (void*)hook_00A92370, "PollBindings"},
    {7, int(::game::exe::fn::camera::BSP_InputAction_UpdateListenerState), (void*)hook_00A91A50, "Listener"},
    {8, int(::game::exe::fn::input::update), (void*)hook_00A92C40, "ManagerUpdate"},
    {9, int(::game::exe::fn::camera::BSP_InputAction_ActivateContext), (void*)hook_00A92D40, "ActivateContext"},
    {10, int(::game::exe::fn::mission::refreshInput), (void*)hook_00A93020, "RefreshContexts"},
    {11, int(::game::exe::fn::input::setContext), (void*)hook_00A933F0, "SetContextLevel"},
    {12, int(::game::exe::fn::camera::BSP_InputBackend_AtRequestedActiveCount_Provisio), (void*)hook_00A90490, "ActiveCountReached"},
    {13, int(::game::exe::fn::camera::BSP_InputBackend_UpdateDevices_Provisional), (void*)hook_00A918A0, "UpdateDevices"},
    {14, int(::game::exe::fn::menu::device), (void*)hook_004BA6D0, "GetDevice"},
    {15, int(::game::exe::fn::camera::BSP_InputBackend_AnyDeviceHasInput), (void*)hook_00A90F90, "AnyDeviceHasInput"},
    {16, int(::game::exe::fn::camera::BSP_InputDeviceTable_AnyJoystickButtonDown), (void*)hook_00A90180, "AnyJoystickButton"},
    {17, int(::game::exe::fn::camera::BSP_InputDevice_IsAltDown), (void*)hook_00A2C100, "IsAltDown"},
    {18, int(::game::exe::fn::camera::BSP_InGameInterface_AllowsInput), (void*)hook_00604A20, "InGameAllowsInput"},
    {19, int(::game::exe::fn::camera::BSP_KeyboardDevice_QueryDown), (void*)hook_00A95E70, "KeyDown"},
    {20, int(::game::exe::fn::camera::BSP_KeyboardDevice_QueryValue), (void*)hook_00A95E90, "KeyValue"},
    {21, int(::game::exe::fn::camera::select_native_keyboard_control_00a95f10), (void*)hook_00A95F10, "KeySelect"},
    {22, int(::game::exe::fn::camera::native_keyboard_buttons_active_00a95f00), (void*)hook_00A95F00, "KeysActive"},
    {23, int(::game::exe::fn::camera::BSP_KeyboardDevice_PollState), (void*)hook_00A9A4A0, "KeyboardPoll"},
    {24, int(::game::exe::fn::camera::BSP_MouseDevice_QueryDown), (void*)hook_00A99F70, "MouseDown"},
    {25, int(::game::exe::fn::camera::BSP_MouseDevice_QueryValue), (void*)hook_00A99FE0, "MouseValue"},
    {26, int(::game::exe::fn::camera::BSP_XInputDevice_Poll), (void*)hook_00A9A7F0, "XInputPoll"},
    {27, int(::game::exe::fn::camera::BSP_GamepadForce_FindRequest), (void*)hook_00A94B50, "FindRequest"},
    {28, int(::game::exe::fn::camera::BSP_GamepadForce_FindCurrentRequest), (void*)hook_00A94D40, "FindCurrent"},
    {29, int(::game::exe::fn::camera::BSP_GamepadForce_ValidateHandle), (void*)hook_00A957D0, "ValidateHandle"},
    {30, int(::game::exe::fn::camera::BSP_GamepadForce_RefreshChannel), (void*)hook_00A949A0, "RefreshChannel"},
    {31, int(::game::exe::fn::camera::BSP_GamepadForce_PumpRequests), (void*)hook_00A954C0, "PumpRequests"},
    {32, int(::game::exe::fn::camera::BSP_GamepadForce_PumpCurrentRequests), (void*)hook_00A95960, "PumpCurrent"},
    {33, int(::game::exe::fn::camera::BSP_GamepadForce_FadingRequestUpdate), (void*)hook_00A93FC0, "FadingUpdate"},
    {34, int(::game::exe::fn::camera::BSP_GamepadForce_FadingRequestExpired), (void*)hook_008723D0, "FadingExpired"},
    {35, int(::game::exe::fn::camera::BSP_GamepadForce_AlternatingRequestUpdate), (void*)hook_00A94510, "AlternatingUpdate"},
    {36, int(::game::exe::fn::camera::BSP_GamepadForce_InsertRequest), (void*)hook_00A95780, "InsertRequest"},
    {37, int(::game::exe::fn::camera::BSP_InputBinding_AdjustPairedValue), (void*)hook_00A91D60, "AdjustPaired"},
    {38, int(::game::exe::fn::math::turnBetween), (void*)hook_00438B10, "WrapSub"},
    {39, int(::game::exe::fn::math::addWrappedAngle), (void*)hook_00438AA0, "WrapAdd"},
    {40, int(::game::exe::fn::menu::ease), (void*)hook_0078FCF0, "EaseInOutQuad"},
    {41, int(::game::exe::fn::other::BSP_Vector4f_Transform), (void*)hook_00B62D10, "Vec4Transform"},
    {42, int(::game::exe::fn::camera::BSP_CameraMover_GetVelocity), (void*)hook_0042C040, "MoverGetVelocity"},
    {43, int(::game::exe::fn::camera::BSP_CameraMover_GetMatrix), (void*)hook_0042DEF0, "MoverGetMatrix"},
    {44, int(::game::exe::fn::camera::BSP_CameraMover_TurnTowardAngles), (void*)hook_0042C750, "MoverTurnToward"},
    {45, int(::game::exe::fn::camera::BSP_MovieCamera_ApproachOffset), (void*)hook_0078FAF0, "MovieApproachOffset"},
    {46, int(::game::exe::fn::render::shapeOf), (void*)hook_00AA1FE0, "GuiAspectExtent"},
    {47, int(::game::exe::fn::camera::BSP_Camera_ProjectWorldToScreen), (void*)hook_0043A660, "ProjectWorldToScreen"},
    {48, int(::game::exe::fn::camera::BSP_Camera_UnprojectScreenRay), (void*)hook_00439F50, "UnprojectScreenRay"},
    {49, 0x0042A9C0, (void*)hook_0042A9C0, "MoverSetZoomOn"},
    {50, int(::game::exe::fn::hud::BSP_HudBinoculars_AddClampedPitch), (void*)hook_0051E650, "BinocAddClampedPitch"},
    {51, int(::game::exe::fn::hud::BSP_HudBinoculars_ApplyFov), (void*)hook_0051E6E0, "BinocApplyFov"},
    {52, int(::game::exe::fn::hud::BSP_HudBinoculars_UpdateZoom), (void*)hook_0051E7E0, "BinocUpdateZoom"},
    {53, int(::game::exe::fn::hud::BSP_HudBinoculars_UpdateRaise), (void*)hook_0051EF00, "BinocUpdateRaise"},
    {54, int(::game::exe::fn::hud::BSP_HudBinoculars_TurnMover), (void*)hook_0051F050, "BinocTurnMover"},
    {55, int(::game::exe::fn::camera::BSP_MovieCameraTrack_AddShake), (void*)hook_0045AF70, "MovieTrackAddShake"},
    {56, int(::game::exe::fn::camera::BSP_CameraMover_GetCameraNodeWorldMatrix), (void*)hook_0042DA30, "MoverGetCameraNodeWorld"},
    {57, int(::game::exe::fn::camera::BSP_CameraMover_StepBase), (void*)hook_00435410, "MoverStepBase"},
    {58, int(::game::exe::fn::camera::HudMovieCamera_Stop), (void*)hook_0078E8E0, "HudMovieCameraStop"},
    {59, int(::game::exe::fn::camera::BSP_InputDevice_Query1CFalse), (void*)hook_00A93EA0, "DeviceQuery1CFalse"},
    {60, int(::game::exe::fn::camera::BSP_HudFreeCameraScreenObserver_OnReleased), (void*)hook_0053D2C0, "FreeCamObserverOnReleased"},
    {61, int(::game::exe::fn::camera::BSP_ControlBindingScreen_ScreenId), (void*)hook_00555800, "ControlBindingScreenId"},
    {62, int(::game::exe::fn::camera::executeFrameCommand), (void*)hook_00B71360, "CameraExecuteFrameCommand"},
    {63, int(::game::exe::fn::render::setView), (void*)hook_00B71490, "CameraSetViewMatrix"},
    {64, int(::game::exe::fn::camera::BSP_Camera_SetWorldMatrix), (void*)hook_00B71460, "CameraSetWorldMatrix"},
    {65, int(::game::exe::fn::camera::BSP_Camera_SetWorldPosition), (void*)hook_00B71400, "CameraSetWorldPosition"},
    {66, int(::game::exe::fn::effects::isInView), (void*)hook_00B71530, "CameraClassifySphere"},
    {67, int(::game::exe::fn::camera::BSP_Camera_ClassifyAabb), (void*)hook_00B71590, "CameraClassifyAabb"},
    {68, int(::game::exe::fn::gui::setMenuInput), (void*)hook_004D6410, "GameInputSetLevelSet"},
    {69, int(::game::exe::fn::camera::BSP_Game_RebindPrimaryInput), (void*)hook_0067C970, "GameRebindPrimaryInput"},
    {70, int(::game::exe::fn::hit::reset), (void*)hook_00470470, "HitRecordReset"},
    {71, int(::game::exe::fn::camera::BSP_CameraMover_ClipPositionAgainstWorld_0042EF9), (void*)hook_0042EF90, "MoverClipToWorld"},
    {72, int(::game::exe::fn::camera::BSP_CameraMover_KeepAboveWater), (void*)hook_0042F0C0, "MoverKeepAboveWater"},
    {73, int(::game::exe::fn::camera::BSP_CameraMover_ApplyShakeAndPublishPose), (void*)hook_004329D0, "MoverApplyShake"},
    {74, int(::game::exe::fn::camera::BSP_InputBackend_PreTickNoOp_Provisional), (void*)hook_00A97390, "BackendPreTickNoOp"},
    {75, int(::game::exe::fn::camera::native_keyboard_device_name_00a96360), (void*)hook_00A96360, "KeyboardDeviceName"},
    {76, int(::game::exe::fn::camera::BSP_InputBackendBase_DefaultSlot08False), (void*)hook_00A90EC0, "BackendDefaultSlot08False"},
    {77, int(::game::exe::fn::camera::BSP_InputBindingVector_SwapRemove), (void*)hook_00A934B0, "BindingVectorSwapRemove"},
    {78, int(::game::exe::fn::camera::BSP_InputAction_RebindDeviceReferences), (void*)hook_00A91E80, "RebindDeviceReferences"},
    {79, int(::game::exe::fn::camera::BSP_JoystickInputDevice_BindingDown), (void*)hook_00A98780, "JoystickBindingDown"},
    {80, int(::game::exe::fn::camera::BSP_MouseDevice_PollState), (void*)hook_00A9A180, "MousePoll"},
    {81, int(::game::exe::fn::camera::BSP_NativeInputBindingVector_AppendCopy), (void*)hook_00A93440, "BindingVectorAppendCopy"},
    {82, int(::game::exe::fn::camera::BSP_NativeInputContextWords_Assign), (void*)hook_00A92E70, "ContextWordsAssign"},
    {83, int(::game::exe::fn::camera::BSP_InputBackend_RemoveActiveDevice_Provisional), (void*)hook_00A90EE0, "BackendRemoveActiveDevice"},
    {84, int(::game::exe::fn::camera::BSP_MovieCameraTrack_Destroy), (void*)hook_0045BE40, "MovieTrackDestroy"},
    {85, int(::game::exe::fn::planes::BSP_PlaneChaseCamera_UpdateOffsets), (void*)hook_0042F800, "PlaneChaseUpdateOffsets"},
    {86, int(::game::exe::fn::weapons::BSP_TorpedoViewCamera_Step), (void*)hook_00430020, "TorpedoCamStep"},
    {87, int(::game::exe::fn::ships::BSP_ShipCaptainCamera_Update), (void*)hook_00432ED0, "CaptainCamUpdate"},
    {88, int(::game::exe::fn::ships::BSP_SubmarineCamera_Step), (void*)hook_00434140, "SubCamStep"},
    {89, int(::game::exe::fn::models::BSP_HudMapScreen_AnimateZoom), (void*)hook_0059AB10, "MapAnimateZoom"},
    {90, int(::game::exe::fn::hud::BSP_HudMapScreen_ZoomScaleForMode), (void*)hook_0059ABC0, "MapZoomScaleForMode"},
    {91, int(::game::exe::fn::hud::BSP_HudMapScreen_ForceCursorPos), (void*)hook_0059AD20, "MapForceCursorPos"},
    {92, int(::game::exe::fn::hud::BSP_HudMapScreen_WorldToClampedMapPoint), (void*)hook_0059F7C0, "MapWorldToClampedPoint"},
    {93, int(::game::exe::fn::camera::BSP_Environment_ApplyToCamera), (void*)hook_0078CFF0, "EnvApplyToCamera"},
    {94, int(::game::exe::fn::camera::BSP_LensFlare_UpdateFromCamera), (void*)hook_00452BD0, "LensFlareUpdate"},
    {95, int(::game::exe::fn::render::farCorners), (void*)hook_00B0EB10, "CameraFarCornerRays"},
    {96, int(::game::exe::fn::camera::BSP_JoystickInputDevice_Poll), (void*)hook_00A98E30, "JoystickPoll"},
    {97, int(::game::exe::fn::camera::BSP_InputGuidVector_Append_Provisional), (void*)hook_00A97FA0, "GuidVectorAppend"},
    {98, int(::game::exe::fn::camera::BSP_InputSettings_IsInputInAxisPair), (void*)hook_006A9F70, "InputSettingsIsInAxisPair"},
    {99, int(::game::exe::fn::math::normalize), (void*)hook_0042B260, "NormalizeWithFloor"},
    {100, int(::game::exe::fn::math::length), (void*)hook_0042B2F0, "Length"},
    {101, int(::game::exe::fn::other::BSP_Vector3f_Length), (void*)hook_00419440, "Length"},
    {102, int(::game::exe::fn::other::BSP_Vector2f_ReciprocalLength), (void*)hook_00419260, "RecipLength2"},
    {103, int(::game::exe::fn::other::BSP_Vector3f_Normalize), (void*)hook_00419510, "Normalize"},
    {104, int(::game::exe::fn::other::BSP_Matrix_Copy4x4X87), (void*)hook_004134F0, "MatCopy"},
    {105, int(::game::exe::fn::ship::multiplied), (void*)hook_00413920, "MatMul"},
    {106, int(::game::exe::fn::matrix::buildRotationY), (void*)hook_00B646E0, "MatRotY"},
    {107, int(::game::exe::fn::ship::moveRamps), (void*)hook_00B64640, "MatRotX"},
    {108, int(::game::exe::fn::other::BSP_Matrix_SetForwardUpAndOrthonormalize), (void*)hook_0042D5A0, "MatSetForwardUp"},
    {109, int(::game::exe::fn::other::BSP_Matrix_SetForwardOrthonormalize), (void*)hook_0042D5E0, "MatSetForward"},
    {110, int(::game::exe::fn::ship::showImpact), (void*)hook_004142E0, "TransformAffinePoint"},
    {111, int(::game::exe::fn::camera::BSP_WarningManager_PumpInputChannel), (void*)hook_00982540, "WarningPumpInputChannel"},
    {112, int(::game::exe::fn::render::remember), (void*)hook_00B0DB00, "CameraHistoryUpdate"},
    {113, int(::game::exe::fn::other::BSP_Float3_LerpRounded), (void*)hook_005803E0, "LerpRounded"},
    {114, int(::game::exe::fn::cameraInput::perspective), (void*)hook_00B642F0, "MatPerspective"},
    {115, int(::game::exe::fn::other::BSP_Math_TangentX87Float), (void*)hook_00412E20, "TanX87"},
    {116, int(::game::exe::fn::camera::BSP_InputSettings_FindBindingConflict), (void*)hook_006AAC50, "InputSettingsFindBindingConflict"},
    {117, 0x00552250, (void*)hook_00552250, "Vec16Count"},
    {118, int(::game::exe::fn::other::fn_48F230), (void*)hook_0048F230, "BitRefGet"},
    {119, int(::game::exe::fn::other::STL_BitIterator_Advance_0048D3B0), (void*)hook_0048D3B0, "BitIterAdvance"},
    {120, int(::game::exe::fn::camera::BSP_ControlBindingScreen_ScrollToSelection), (void*)hook_0055CEC0, "CbsScrollToSelection"},
    {121, int(::game::exe::fn::camera::BSP_ControlBindingScreen_OnWidgetReleased), (void*)hook_005539E0, "CbsOnWidgetReleased"},
    {122, int(::game::exe::fn::controlBindingScreen::sliderValueFromRow), (void*)hook_005F2290, "CbsSliderValueFromRow"},
    {123, int(::game::exe::fn::other::BSP_Vector3f_Cross), (void*)hook_004F9B30, "Cross"},
    {124, int(::game::exe::fn::other::BSP_Geometry_AsinClamped), (void*)hook_0042CF10, "AsinClamped"},
    {125, int(::game::exe::fn::matrix::extractNormalizedBasisAngles), (void*)hook_0042D2E0, "ExtractAngles"},
    {126, int(::game::exe::fn::math::makeSquare), (void*)hook_0085DC80, "OrthonormalizeBasisRows"},
    {127, int(::game::exe::fn::camera::BSP_CameraMover_UpdateFocus), (void*)hook_0042DCD0, "MoverUpdateFocus"},
    {128, int(::game::exe::fn::camera::BSP_CameraPathRecord_OnEntityReleased), (void*)hook_00796F40, "CameraPathRecordOnEntityReleased"},
    {129, int(::game::exe::fn::camera::BSP_ControlBindingScreen_Destruct), (void*)hook_00555820, "CbsDestruct"},
    {130, int(::game::exe::fn::render::BSP_SubmarineCamera_PlaceSurfaced), (void*)hook_00433800, "SubCamPlaceSurfaced"},
    {131, int(::game::exe::fn::ships::BSP_SubmarineCamera_PlaceSubmerged), (void*)hook_00433CB0, "SubCamPlaceSubmerged"},
    {132, int(::game::exe::fn::camera::BSP_InputActionDeadlineMap_StaticInitialize), (void*)hook_00CC9E30, "DeadlineMapStaticInit"},
    {133, int(::game::exe::fn::camera::BSP_InputActionDeadlineMap_StaticDestroy), (void*)hook_00CD9EC0, "DeadlineMapStaticDestroy"},
    {134, int(::game::exe::fn::cameraInput::inverse), (void*)hook_00B632D0, "MatInvertGeneral"},
    {135, int(::game::exe::fn::camera::BSP_CameraPath_SampleLocalCubic), (void*)hook_007AFE80, "CameraPathSampleLocalCubic"},
    {136, int(::game::exe::fn::hudMovieCamera::update), (void*)hook_0079A3B0, "HudMovieCameraUpdate"},
    {137, int(::game::exe::fn::camera::BSP_MovCam_PickRandomDeckCamera), (void*)hook_007A49A0, "MovCamPickRandomDeckCamera"},
    {138, int(::game::exe::fn::camera::BSP_MovCam_SeedAnglesFromVehicleCamera), (void*)hook_007A4EF0, "MovCamSeedAnglesFromVehicleCamera"},
    {139, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_ResetSpeedLimits), (void*)hook_008B6ED0, "LuaMovCamResetSpeedLimits"},
    {140, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_HandMode_Deck), (void*)hook_008B2FE0, "LuaMovCamHandModeDeck"},
    {141, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_TompiMode), (void*)hook_008B5DF0, "LuaMovCamTompiMode"},
    {142, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_TompiModeWeak), (void*)hook_008B5870, "LuaMovCamTompiModeWeak"},
    {143, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_HandMode_Overview), (void*)hook_008B3270, "LuaMovCamHandModeOverview"},
    {144, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_RefPos), (void*)hook_008B3740, "LuaMovCamRefPos"},
    {145, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_RefPos_Polar), (void*)hook_008B3C70, "LuaMovCamRefPosPolar"},
    {146, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_ViktorMode), (void*)hook_008B52F0, "LuaMovCamViktorMode"},
    {147, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_PathWalk), (void*)hook_008B47E0, "LuaMovCamPathWalk"},
    {148, int(::game::exe::fn::camera::BSP_LuaBinding_MovCam_AddInterpolator), (void*)hook_008B6740, "LuaMovCamAddInterpolator"},
    {149, int(::game::exe::fn::camera::BSP_LuaBinding_GetMapCursorPos), (void*)hook_008BFEE0, "LuaGetMapCursorPos"},
    {150, int(::game::exe::fn::camera::BSP_LuaBinding_ForceMapCursorPos), (void*)hook_008C0070, "LuaForceMapCursorPos"},
    {151, int(::game::exe::fn::camera::BSP_LuaBinding_GetControlFactor), (void*)hook_0088EDC0, "LuaGetControlFactor"},
    {152, int(::game::exe::fn::camera::BSP_ControlBindingScreen_ListboxListener04), (void*)hook_0055FCA0, "CbsListboxListener04"},
    {153, int(::game::exe::fn::camera::BSP_ControlBindingScreen_Update), (void*)hook_00560430, "CbsUpdate"},
    {154, int(::game::exe::fn::camera::BSP_ControlBindingScreen_BindWidgets), (void*)hook_00555DC0, "CbsBindWidgets"},
    {155, int(::game::exe::fn::camera::BSP_ControlBindingScreen_BuildSettingsList), (void*)hook_0055D380, "CbsBuildSettingsList"},
    {156, int(::game::exe::fn::controlBindingScreen::refreshPage), (void*)hook_0055E3A0, "CbsRefreshPage"},
    {157, int(::game::exe::fn::mission::writeKeyboard), (void*)hook_006A51C0, "InputSettingsWriteKeyboardArchive"},
    {158, int(::game::exe::fn::camera_and_input::InputSettings_WriteControlPreset), (void*)hook_006A5640, "InputSettingsWriteControlPreset"},
    {159, int(::game::exe::fn::mission::readKeyboard), (void*)hook_006ABA50, "InputSettingsReadKeyboardArchive"},
    {160, int(::game::exe::fn::camera::BSP_InputSettings_LoadDataTables), (void*)hook_006A7BE0, "InputSettingsLoadDataTables"},
    {161, int(::game::exe::fn::camera::BSP_InputSettings_PreserveDefaultBindings), (void*)hook_006AB820, "InputSettingsPreserveDefaultBindings"},
    {162, int(::game::exe::fn::camera::BSP_InputConfiguration_Clear), (void*)hook_00698730, "InputConfigurationClear"},
    {163, int(::game::exe::fn::inputSettings::collectActionBindingTexts), (void*)hook_006A33F0, "InputSettingsCollectActionBindingTexts"},
    {164, int(::game::exe::fn::inputConfiguration::load), (void*)hook_00698A10, "InputConfigurationLoad"},
    {165, int(::game::exe::fn::camera::STL_InputDeviceMap_InsertHint_0055BF00), (void*)hook_0055BF00, "InputDeviceMapInsertHint"},
};
static_assert(sizeof(sites) / sizeof(Site) == site_count);
}  // namespace ultra::camport
#if defined(_M_IX86)
// ---- dcall DC_ENTRY rows (claude2 direct_calls_1312, generated by tools/gen_entry_rows.py; CHUA THU) ----
// 166 rows: {exe VA, the HookJmp target (exe-convention C entry), stack dwords, ret N, F_ST0 1 | F_CDECL 16}.
// A row counts only when the VA's E9 really reaches the entry (dcall_build); [direct_calls] default 0 = unused.
#include "../../modules/x32common/include/dcall.h"
#if DCALL_ENABLE   // bsp_ultra only (CMakeLists.txt): module harnesses link without dcall.cpp
static constexpr dcall::EntryRow kcamport_dc_rows[] = {
    {::game::exe::fn::input::actionPressed, (const void*)&ultra::camport::hook_004C43C0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputManager_IsActionHeld, (const void*)&ultra::camport::hook_004C5090, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputAction_WasReleasedThisFrame, (const void*)&ultra::camport::hook_00535EE0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputManager_WasActionPressed, (const void*)&ultra::camport::hook_004C50D0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputAction_IsReleasedPositive, (const void*)&ultra::camport::hook_00534E90, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputAction_HasDeviceQuery1C, (const void*)&ultra::camport::hook_00A92090, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputAction_PollBindings, (const void*)&ultra::camport::hook_00A92370, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputAction_UpdateListenerState, (const void*)&ultra::camport::hook_00A91A50, 3, 12, 0u},
    {::game::exe::fn::input::update, (const void*)&ultra::camport::hook_00A92C40, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputAction_ActivateContext, (const void*)&ultra::camport::hook_00A92D40, 3, 12, 0u},
    {::game::exe::fn::mission::refreshInput, (const void*)&ultra::camport::hook_00A93020, 0, 0, 0u},
    {::game::exe::fn::input::setContext, (const void*)&ultra::camport::hook_00A933F0, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_InputBackend_AtRequestedActiveCount_Provisio, (const void*)&ultra::camport::hook_00A90490, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputBackend_UpdateDevices_Provisional, (const void*)&ultra::camport::hook_00A918A0, 1, 4, 0u},
    {::game::exe::fn::menu::device, (const void*)&ultra::camport::hook_004BA6D0, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_InputBackend_AnyDeviceHasInput, (const void*)&ultra::camport::hook_00A90F90, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputDeviceTable_AnyJoystickButtonDown, (const void*)&ultra::camport::hook_00A90180, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputDevice_IsAltDown, (const void*)&ultra::camport::hook_00A2C100, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InGameInterface_AllowsInput, (const void*)&ultra::camport::hook_00604A20, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_KeyboardDevice_QueryDown, (const void*)&ultra::camport::hook_00A95E70, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_KeyboardDevice_QueryValue, (const void*)&ultra::camport::hook_00A95E90, 1, 4, dcall::F_ST0},
    {::game::exe::fn::camera::select_native_keyboard_control_00a95f10, (const void*)&ultra::camport::hook_00A95F10, 0, 0, 0u},
    {::game::exe::fn::camera::native_keyboard_buttons_active_00a95f00, (const void*)&ultra::camport::hook_00A95F00, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_KeyboardDevice_PollState, (const void*)&ultra::camport::hook_00A9A4A0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_MouseDevice_QueryDown, (const void*)&ultra::camport::hook_00A99F70, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_MouseDevice_QueryValue, (const void*)&ultra::camport::hook_00A99FE0, 1, 4, dcall::F_ST0},
    {::game::exe::fn::camera::BSP_XInputDevice_Poll, (const void*)&ultra::camport::hook_00A9A7F0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_FindRequest, (const void*)&ultra::camport::hook_00A94B50, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_FindCurrentRequest, (const void*)&ultra::camport::hook_00A94D40, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_ValidateHandle, (const void*)&ultra::camport::hook_00A957D0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_RefreshChannel, (const void*)&ultra::camport::hook_00A949A0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_PumpRequests, (const void*)&ultra::camport::hook_00A954C0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_PumpCurrentRequests, (const void*)&ultra::camport::hook_00A95960, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_FadingRequestUpdate, (const void*)&ultra::camport::hook_00A93FC0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_FadingRequestExpired, (const void*)&ultra::camport::hook_008723D0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_AlternatingRequestUpdate, (const void*)&ultra::camport::hook_00A94510, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_GamepadForce_InsertRequest, (const void*)&ultra::camport::hook_00A95780, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_InputBinding_AdjustPairedValue, (const void*)&ultra::camport::hook_00A91D60, 2, 8, dcall::F_ST0},
    {::game::exe::fn::math::turnBetween, (const void*)&ultra::camport::hook_00438B10, 2, 8, dcall::F_ST0},
    {::game::exe::fn::math::addWrappedAngle, (const void*)&ultra::camport::hook_00438AA0, 2, 8, dcall::F_ST0},
    {::game::exe::fn::menu::ease, (const void*)&ultra::camport::hook_0078FCF0, 1, 4, dcall::F_ST0},
    {::game::exe::fn::other::BSP_Vector4f_Transform, (const void*)&ultra::camport::hook_00B62D10, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_CameraMover_GetVelocity, (const void*)&ultra::camport::hook_0042C040, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_CameraMover_GetMatrix, (const void*)&ultra::camport::hook_0042DEF0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_CameraMover_TurnTowardAngles, (const void*)&ultra::camport::hook_0042C750, 4, 16, 0u},
    {::game::exe::fn::camera::BSP_MovieCamera_ApproachOffset, (const void*)&ultra::camport::hook_0078FAF0, 1, 4, 0u},
    {::game::exe::fn::render::shapeOf, (const void*)&ultra::camport::hook_00AA1FE0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_Camera_ProjectWorldToScreen, (const void*)&ultra::camport::hook_0043A660, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_Camera_UnprojectScreenRay, (const void*)&ultra::camport::hook_00439F50, 3, 12, 0u},
    {0x0042A9C0u, (const void*)&ultra::camport::hook_0042A9C0, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_HudBinoculars_AddClampedPitch, (const void*)&ultra::camport::hook_0051E650, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_HudBinoculars_ApplyFov, (const void*)&ultra::camport::hook_0051E6E0, 0, 0, 0u},
    {::game::exe::fn::hud::BSP_HudBinoculars_UpdateZoom, (const void*)&ultra::camport::hook_0051E7E0, 0, 0, 0u},
    {::game::exe::fn::hud::BSP_HudBinoculars_UpdateRaise, (const void*)&ultra::camport::hook_0051EF00, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_HudBinoculars_TurnMover, (const void*)&ultra::camport::hook_0051F050, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_MovieCameraTrack_AddShake, (const void*)&ultra::camport::hook_0045AF70, 6, 24, 0u},
    {::game::exe::fn::camera::BSP_CameraMover_GetCameraNodeWorldMatrix, (const void*)&ultra::camport::hook_0042DA30, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_CameraMover_StepBase, (const void*)&ultra::camport::hook_00435410, 1, 4, 0u},
    {::game::exe::fn::camera::HudMovieCamera_Stop, (const void*)&ultra::camport::hook_0078E8E0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputDevice_Query1CFalse, (const void*)&ultra::camport::hook_00A93EA0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_HudFreeCameraScreenObserver_OnReleased, (const void*)&ultra::camport::hook_0053D2C0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_ControlBindingScreen_ScreenId, (const void*)&ultra::camport::hook_00555800, 0, 0, 0u},
    {::game::exe::fn::camera::executeFrameCommand, (const void*)&ultra::camport::hook_00B71360, 0, 0, 0u},
    {::game::exe::fn::render::setView, (const void*)&ultra::camport::hook_00B71490, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_Camera_SetWorldMatrix, (const void*)&ultra::camport::hook_00B71460, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_Camera_SetWorldPosition, (const void*)&ultra::camport::hook_00B71400, 1, 4, 0u},
    {::game::exe::fn::effects::isInView, (const void*)&ultra::camport::hook_00B71530, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_Camera_ClassifyAabb, (const void*)&ultra::camport::hook_00B71590, 1, 4, 0u},
    {::game::exe::fn::gui::setMenuInput, (const void*)&ultra::camport::hook_004D6410, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_Game_RebindPrimaryInput, (const void*)&ultra::camport::hook_0067C970, 0, 0, 0u},
    {::game::exe::fn::hit::reset, (const void*)&ultra::camport::hook_00470470, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_CameraMover_ClipPositionAgainstWorld_0042EF9, (const void*)&ultra::camport::hook_0042EF90, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_CameraMover_KeepAboveWater, (const void*)&ultra::camport::hook_0042F0C0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_CameraMover_ApplyShakeAndPublishPose, (const void*)&ultra::camport::hook_004329D0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputBackend_PreTickNoOp_Provisional, (const void*)&ultra::camport::hook_00A97390, 0, 0, 0u},
    {::game::exe::fn::camera::native_keyboard_device_name_00a96360, (const void*)&ultra::camport::hook_00A96360, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputBackendBase_DefaultSlot08False, (const void*)&ultra::camport::hook_00A90EC0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputBindingVector_SwapRemove, (const void*)&ultra::camport::hook_00A934B0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputAction_RebindDeviceReferences, (const void*)&ultra::camport::hook_00A91E80, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_JoystickInputDevice_BindingDown, (const void*)&ultra::camport::hook_00A98780, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_MouseDevice_PollState, (const void*)&ultra::camport::hook_00A9A180, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_NativeInputBindingVector_AppendCopy, (const void*)&ultra::camport::hook_00A93440, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_NativeInputContextWords_Assign, (const void*)&ultra::camport::hook_00A92E70, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputBackend_RemoveActiveDevice_Provisional, (const void*)&ultra::camport::hook_00A90EE0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_MovieCameraTrack_Destroy, (const void*)&ultra::camport::hook_0045BE40, 0, 0, 0u},
    {::game::exe::fn::planes::BSP_PlaneChaseCamera_UpdateOffsets, (const void*)&ultra::camport::hook_0042F800, 1, 4, 0u},
    {::game::exe::fn::weapons::BSP_TorpedoViewCamera_Step, (const void*)&ultra::camport::hook_00430020, 1, 4, 0u},
    {::game::exe::fn::ships::BSP_ShipCaptainCamera_Update, (const void*)&ultra::camport::hook_00432ED0, 1, 4, 0u},
    {::game::exe::fn::ships::BSP_SubmarineCamera_Step, (const void*)&ultra::camport::hook_00434140, 1, 4, 0u},
    {::game::exe::fn::models::BSP_HudMapScreen_AnimateZoom, (const void*)&ultra::camport::hook_0059AB10, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_HudMapScreen_ZoomScaleForMode, (const void*)&ultra::camport::hook_0059ABC0, 0, 0, dcall::F_ST0},
    {::game::exe::fn::hud::BSP_HudMapScreen_ForceCursorPos, (const void*)&ultra::camport::hook_0059AD20, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_HudMapScreen_WorldToClampedMapPoint, (const void*)&ultra::camport::hook_0059F7C0, 3, 12, 0u},
    {::game::exe::fn::camera::BSP_Environment_ApplyToCamera, (const void*)&ultra::camport::hook_0078CFF0, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_LensFlare_UpdateFromCamera, (const void*)&ultra::camport::hook_00452BD0, 2, 8, 0u},
    {::game::exe::fn::render::farCorners, (const void*)&ultra::camport::hook_00B0EB10, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_JoystickInputDevice_Poll, (const void*)&ultra::camport::hook_00A98E30, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputGuidVector_Append_Provisional, (const void*)&ultra::camport::hook_00A97FA0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputSettings_IsInputInAxisPair, (const void*)&ultra::camport::hook_006A9F70, 2, 8, 0u},
    {::game::exe::fn::math::normalize, (const void*)&ultra::camport::hook_0042B260, 0, 0, 0u},
    {::game::exe::fn::math::length, (const void*)&ultra::camport::hook_0042B2F0, 0, 0, dcall::F_ST0},
    {::game::exe::fn::other::BSP_Vector3f_Length, (const void*)&ultra::camport::hook_00419440, 0, 0, dcall::F_ST0},
    {::game::exe::fn::other::BSP_Vector2f_ReciprocalLength, (const void*)&ultra::camport::hook_00419260, 0, 0, dcall::F_ST0},
    {::game::exe::fn::other::BSP_Vector3f_Normalize, (const void*)&ultra::camport::hook_00419510, 0, 0, 0u},
    {::game::exe::fn::other::BSP_Matrix_Copy4x4X87, (const void*)&ultra::camport::hook_004134F0, 1, 4, 0u},
    {::game::exe::fn::ship::multiplied, (const void*)&ultra::camport::hook_00413920, 2, 8, 0u},
    {::game::exe::fn::matrix::buildRotationY, (const void*)&ultra::camport::hook_00B646E0, 0, 0, 0u},
    {::game::exe::fn::ship::moveRamps, (const void*)&ultra::camport::hook_00B64640, 0, 0, 0u},
    {::game::exe::fn::other::BSP_Matrix_SetForwardUpAndOrthonormalize, (const void*)&ultra::camport::hook_0042D5A0, 2, 8, 0u},
    {::game::exe::fn::other::BSP_Matrix_SetForwardOrthonormalize, (const void*)&ultra::camport::hook_0042D5E0, 1, 4, 0u},
    {::game::exe::fn::ship::showImpact, (const void*)&ultra::camport::hook_004142E0, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_WarningManager_PumpInputChannel, (const void*)&ultra::camport::hook_00982540, 0, 0, 0u},
    {::game::exe::fn::render::remember, (const void*)&ultra::camport::hook_00B0DB00, 2, 8, 0u},
    {::game::exe::fn::other::BSP_Float3_LerpRounded, (const void*)&ultra::camport::hook_005803E0, 2, 8, 0u},
    {::game::exe::fn::cameraInput::perspective, (const void*)&ultra::camport::hook_00B642F0, 4, 16, 0u},
    {::game::exe::fn::other::BSP_Math_TangentX87Float, (const void*)&ultra::camport::hook_00412E20, 1, 4, dcall::F_ST0},
    {::game::exe::fn::camera::BSP_InputSettings_FindBindingConflict, (const void*)&ultra::camport::hook_006AAC50, 4, 16, 0u},
    {0x00552250u, (const void*)&ultra::camport::hook_00552250, 0, 0, 0u},
    {::game::exe::fn::other::fn_48F230, (const void*)&ultra::camport::hook_0048F230, 0, 0, 0u},
    {::game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, (const void*)&ultra::camport::hook_0048D3B0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_ControlBindingScreen_ScrollToSelection, (const void*)&ultra::camport::hook_0055CEC0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_ControlBindingScreen_OnWidgetReleased, (const void*)&ultra::camport::hook_005539E0, 1, 4, 0u},
    {::game::exe::fn::controlBindingScreen::sliderValueFromRow, (const void*)&ultra::camport::hook_005F2290, 0, 0, 0u},
    {::game::exe::fn::other::BSP_Vector3f_Cross, (const void*)&ultra::camport::hook_004F9B30, 1, 4, 0u},
    {::game::exe::fn::other::BSP_Geometry_AsinClamped, (const void*)&ultra::camport::hook_0042CF10, 1, 4, dcall::F_ST0},
    {::game::exe::fn::matrix::extractNormalizedBasisAngles, (const void*)&ultra::camport::hook_0042D2E0, 2, 8, 0u},
    {::game::exe::fn::math::makeSquare, (const void*)&ultra::camport::hook_0085DC80, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_CameraMover_UpdateFocus, (const void*)&ultra::camport::hook_0042DCD0, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_CameraPathRecord_OnEntityReleased, (const void*)&ultra::camport::hook_00796F40, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_ControlBindingScreen_Destruct, (const void*)&ultra::camport::hook_00555820, 0, 0, 0u},
    {::game::exe::fn::render::BSP_SubmarineCamera_PlaceSurfaced, (const void*)&ultra::camport::hook_00433800, 1, 4, 0u},
    {::game::exe::fn::ships::BSP_SubmarineCamera_PlaceSubmerged, (const void*)&ultra::camport::hook_00433CB0, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_InputActionDeadlineMap_StaticInitialize, (const void*)&ultra::camport::hook_00CC9E30, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputActionDeadlineMap_StaticDestroy, (const void*)&ultra::camport::hook_00CD9EC0, 0, 0, 0u},
    {::game::exe::fn::cameraInput::inverse, (const void*)&ultra::camport::hook_00B632D0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_CameraPath_SampleLocalCubic, (const void*)&ultra::camport::hook_007AFE80, 4, 16, 0u},
    {::game::exe::fn::hudMovieCamera::update, (const void*)&ultra::camport::hook_0079A3B0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_MovCam_PickRandomDeckCamera, (const void*)&ultra::camport::hook_007A49A0, 3, 12, 0u},
    {::game::exe::fn::camera::BSP_MovCam_SeedAnglesFromVehicleCamera, (const void*)&ultra::camport::hook_007A4EF0, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_ResetSpeedLimits, (const void*)&ultra::camport::hook_008B6ED0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_HandMode_Deck, (const void*)&ultra::camport::hook_008B2FE0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_TompiMode, (const void*)&ultra::camport::hook_008B5DF0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_TompiModeWeak, (const void*)&ultra::camport::hook_008B5870, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_HandMode_Overview, (const void*)&ultra::camport::hook_008B3270, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_RefPos, (const void*)&ultra::camport::hook_008B3740, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_RefPos_Polar, (const void*)&ultra::camport::hook_008B3C70, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_ViktorMode, (const void*)&ultra::camport::hook_008B52F0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_PathWalk, (const void*)&ultra::camport::hook_008B47E0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_MovCam_AddInterpolator, (const void*)&ultra::camport::hook_008B6740, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_GetMapCursorPos, (const void*)&ultra::camport::hook_008BFEE0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_ForceMapCursorPos, (const void*)&ultra::camport::hook_008C0070, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_GetControlFactor, (const void*)&ultra::camport::hook_0088EDC0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_ControlBindingScreen_ListboxListener04, (const void*)&ultra::camport::hook_0055FCA0, 2, 8, 0u},
    {::game::exe::fn::camera::BSP_ControlBindingScreen_Update, (const void*)&ultra::camport::hook_00560430, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_ControlBindingScreen_BindWidgets, (const void*)&ultra::camport::hook_00555DC0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_ControlBindingScreen_BuildSettingsList, (const void*)&ultra::camport::hook_0055D380, 0, 0, 0u},
    {::game::exe::fn::controlBindingScreen::refreshPage, (const void*)&ultra::camport::hook_0055E3A0, 1, 4, 0u},
    {::game::exe::fn::mission::writeKeyboard, (const void*)&ultra::camport::hook_006A51C0, 1, 4, 0u},
    {::game::exe::fn::camera_and_input::InputSettings_WriteControlPreset, (const void*)&ultra::camport::hook_006A5640, 1, 4, 0u},
    {::game::exe::fn::mission::readKeyboard, (const void*)&ultra::camport::hook_006ABA50, 1, 4, 0u},
    {::game::exe::fn::camera::BSP_InputSettings_LoadDataTables, (const void*)&ultra::camport::hook_006A7BE0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputSettings_PreserveDefaultBindings, (const void*)&ultra::camport::hook_006AB820, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_InputConfiguration_Clear, (const void*)&ultra::camport::hook_00698730, 0, 0, 0u},
    {::game::exe::fn::inputSettings::collectActionBindingTexts, (const void*)&ultra::camport::hook_006A33F0, 3, 12, 0u},
    {::game::exe::fn::inputConfiguration::load, (const void*)&ultra::camport::hook_00698A10, 0, 0, 0u},
    {::game::exe::fn::camera::STL_InputDeviceMap_InsertHint_0055BF00, (const void*)&ultra::camport::hook_0055BF00, 4, 16, 0u},
};
extern "C" void __cdecl camport_dcall_register() {
    dcall_add_entry(dcall::M_CAMERA_INPUT, kcamport_dc_rows, (int)(sizeof(kcamport_dc_rows) / sizeof(kcamport_dc_rows[0])));
}
#endif  // DCALL_ENABLE
#endif
