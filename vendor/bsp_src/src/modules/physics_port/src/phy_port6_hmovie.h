// phy_port6_hmovie.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
// 460B80 BSP_EngineMovie_Construct: dat truong self, roi (neu vector tinh E18550 rong) dung 32 MovieActionType qua
// 45D480 (thiscall, 8 NativeString + 6 int THEO GIA TRI, ret 58h) -> 460AD0 push_back -> 45CFC0 huy ban tam.
// Bang du lieu sinh TU DONG tu asm5\00460b80_*.asm (tool kiem chat tung lenh, xem notes_port6_hmovie.md).
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {
namespace p6hmovie {

enum : u32 { StrResize = ::game::exe::fn::other::BSP_NativeString_Resize, Memcpy = ::game::exe::fn::other::memcpy, StrFromC = ::game::exe::fn::other::BSP_NativeString_Assign, ActCtor = ::game::exe::fn::other::BSP_MovieActionType_Construct, VecPush = ::game::exe::fn::other::fn_460AD0,
             ActDtor = ::game::exe::fn::other::BSP_SceneRecord_DestroyEightStrings, ActVec = ::game::exe::var::data::data_E18550, kActSz = 0x58 };
enum : u8 { I = 0, R = 1, A = 2 };
// Token theo THU TU PUSH cua exe (token dau = doi so cuoi). I: int v; R: chuoi dung bang Resize(n, 1) + memcpy(p, v,
// size + 1) (exe xoa 0 truoc); A: chuoi dung bang 41E870(v) (= ctor tu C string).
struct Tok { u8 k; u32 v; u32 n; };
static const Tok kActs[32][14] = {
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::Target,7}, {R,::game::exe::var::text::sSetTarget,10}},
    {{I,0x1,0}, {R,::game::exe::var::text::Offset_CE5364,7}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::ConvTime,9}, {I,0x1,0}, {R,::game::exe::var::text::Parent_CE5350,7}, {R,::game::exe::var::text::cSetParent,10}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::Destroy_Blown_Kill,18}, {R,::game::exe::var::text::Type_CE5328,5}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::pEngineFailure,14}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::pForceRelease,13}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::ConvTime,9}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::cUnParent,9}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::PlatfrmID,10}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::sForceDepthCharge,17}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::OpenFire_HoldFire,17}, {R,::game::exe::var::text::On_Off,7}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::pSetGunFire,11}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::Out_In,6}, {R,::game::exe::var::text::In_out,7}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::uTogglePeriscope,16}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::H_angle,8}, {I,0x1,0}, {R,::game::exe::var::text::V_angle,8}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::sForceArtilleryAngle,20}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::Target,7}, {R,::game::exe::var::text::sForceArtilleryTarget,21}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::PlatfrmID,10}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::uForceTorpedo,13}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::All_AA_Flak_Artillery_Torpedo_DC,32}, {R,::game::exe::var::text::Weapon_CE520C,7}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::aSetGunFireEnabled,18}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::All_AA_Flak_Artillery_Torpedo_DC,32}, {R,::game::exe::var::text::Weapon_CE520C,7}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::aSetGunFireDisabled,19}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::TargetOnly_AllEnemy,19}, {R,::game::exe::var::text::On_Off,7}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::aSetGunFireTargetOnly,21}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::V_Angle,7}, {I,0x1,0}, {R,::game::exe::var::text::H_Angle,7}, {I,0x1,0}, {R,::game::exe::var::text::GunID,6}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::aTurnGun,8}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::Surface_Periscope_Underwater_Maxdepth,37}, {R,::game::exe::var::text::Depth_CE5164,6}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::uSetDepth,9}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::PlatfrmID,10}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::sForceAAFlak,12}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::FOV,4}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::cFOV,4}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::Time_CE5130,5}, {I,0x1,0}, {R,::game::exe::var::text::Alpha_CE5128,6}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::cBlackOut,9}},
    {{I,0x1,0}, {R,::game::exe::var::text::Offset_CE5364,7}, {I,0x1,0}, {R,::game::exe::var::text::JetEngineBig_RealGiantSmoke_GiantSmoke,38}, {R,::game::exe::var::text::Name_CE50EC,5}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::StartTime_CE50E0,10}, {I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {R,::game::exe::var::text::aParticleEffect,15}},
    {{I,0x0,0}, {R,::game::exe::var::strings::empty,0}, {I,0x1,0}, {R,::game::exe::var::text::Stay_Move,9}, {A,::game::exe::var::text::Stay_Go,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::aDont_Move,0}},
    {{I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::FOV,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::cFOV_Now,0}},
    {{I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::Auto_Down_Up,0}, {A,::game::exe::var::text::Gear,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::pSetGear,0}},
    {{I,0x1,0}, {A,::game::exe::var::text::Max,0}, {I,0x1,0}, {A,::game::exe::var::text::CameraPos_LookAtPos_CameraAndLookAt,0}, {A,::game::exe::var::text::ShakeIt,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::Frequency,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::cCameraShake,0}},
    {{I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::Binocular_Periscope_OFF,0}, {A,::game::exe::var::text::Action_CE5008,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::cBinocular,0}},
    {{I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::Angle_CE4FF4,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::pTakeOffHack,0}},
    {{I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::On_Off_CE4FDC,0}, {A,::game::exe::var::text::Effect,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::pWingTipEffect,0}},
    {{I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::Enable_Disable,0}, {A,::game::exe::var::text::MoveTP,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::sMoveToPoint,0}},
    {{I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::Enable_Disable,0}, {A,::game::exe::var::text::Bar,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::cWideBlackBars,0}},
    {{I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::Dir,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::sUseCatapult,0}},
    {{I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x1,0}, {A,::game::exe::var::text::Hide_Show,0}, {A,::game::exe::var::text::H_S,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {I,0x0,0}, {A,::game::exe::var::strings::empty,0}, {A,::game::exe::var::text::aHideEntity,0}},
};

}  // namespace p6hmovie

// thiscall, khong tham so stack (ret), eax = self.
template <class E>
u32 engine_movie_construct(E& e, u32 s) {
    using namespace p6hmovie;
    e.w32(s + 0x58, 0);
    e.w32(s + 0x5C, 0);
    e.w32(s + 0x68, 0);
    e.w32(s + 0x6C, 0);
    e.w32(s + 0x70, 0);
    e.w32(s + 4, 0);                                   // movss 0.0f
    for (u32 o = 8; o <= 0x54; o += 4) e.w32(s + o, 0);
    e.wf(s, 15.0f);                                    // [CE5380] = 15
    e.w32(s + 0x60, 0);
    const u32 first = e.r32(ActVec + 4);
    if (first != 0) {
        const i32 d = (i32)(e.r32(ActVec + 8) - first);
        if (d / (i32)kActSz != 0) return s;            // imul 2E8BA2E9h / sar 4 = chia nguyen 88 (cat ve 0)
    }
    for (const auto& act : kActs) {
        const u32 mk = e.local_mark();
        u32 args[22];
        int k = 22;                                    // token dau (push dau) = dword cao nhat
        for (const Tok& t : act) {
            if (t.k == I) {
                args[--k] = t.v;
                continue;
            }
            // NativeString theo gia tri: exe dung tai cho tren vung doi so; port dung o Env.local roi chep 2 dword
            // (+0 size, +4 ptr -> heap pool, khong tu tro -> chep bit an toan; 45D480 huy ban sao, port khong huy goc).
            const u32 S = e.local(8);
            if (t.k == R) {
                e.w32(S, 0);
                e.w32(S + 4, 0);
                call_v(e, StrResize, S, {t.n, 1});
                const u32 p = e.r32(S + 4);
                if (p) call_v(e, Memcpy, 0, {p, t.v, e.r32(S) + 1});
            } else {
                call_i(e, StrFromC, S, {t.v});
            }
            k -= 2;
            args[k] = e.r32(S);
            args[k + 1] = e.r32(S + 4);
        }
        const u32 rec = e.local(kActSz);
        const u32 r = e.call(ActCtor, rec, args, 22, RET_EAX).eax;
        call_v(e, VecPush, ActVec, {r});
        call_v(e, ActDtor, rec, {});
        e.local_release(mk);
    }
    return s;
}

template <class E>
int dispatch6_hmovie(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    (void)a; (void)n; (void)st0;
    switch (fn) {
    case ::game::exe::fn::planes::BSP_EngineMovie_Construct: *eax = engine_movie_construct(e, self); return 0;
    default: return 1;
    }
}

}  // namespace phy
