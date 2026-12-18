// B9 anim/actuator drive port (08/12/2026, job anim_drive). Portable C++17, x86 (game DLL) and x64 (harness).
// Three exe functions, written from the vanilla disassembly and checked bit for bit in Unicorn (harness_drive.py):
//   BSP_PlaneActuatorBlock_Step          0x7DE3A0  thiscall(block, float dt), RET 4
//   BSP_Plane_DriveActuatorChannels      0x7C6820  thiscall(plane, float dt), RET 4 (WINGSWEEP2 patches 0x7C6ACE)
//   BSP_AnimationChannelGroup_SamplePose 0xB77220  thiscall(group, float* pos, float* rot, float* scale, float t), RET 10h
//     + BSP_AnimTrack_Sample 0xB76CE0 and its helpers 0xB75450/520/580/610/720/820/A20/C10.
// x87: every function has a PC24 (CW 007F, device thread) and a PC53 (CW 027F, worker thread) variant; the *_auto
// exports pick one by fnstcw on x86 (x64 always PC24).
#pragma once
#include <stdint.h>

namespace ad {

// Address space. Game (x86): no regions, an address is the pointer. Harness (x64): host copies of emulator memory.
struct Region {
    uint32_t lo, hi;   // [lo, hi)
    uint8_t* host;
};
struct Mem {
    const Region* r = nullptr;
    int n = 0;
    template <class T> T& at(uint32_t a) const {
        for (int i = 0; i < n; ++i)
            if (a - r[i].lo < r[i].hi - r[i].lo) return *reinterpret_cast<T*>(r[i].host + (a - r[i].lo));
        if (n) return *reinterpret_cast<T*>(trap());               // harness: unmapped -> scratch, never the host
        return *reinterpret_cast<T*>(static_cast<uintptr_t>(a));
    }
    static uint8_t* trap();
};

}  // namespace ad

// Calls DriveActuatorChannels makes. In the game they are bound to the exe functions (thiscall thunks);
// the harness binds them to logging callbacks. ctx is passed back unchanged.
struct AdDriveHooks {
    void* ctx;
    void (*base_update)(void* ctx, uint32_t plane, float dt);            // 0x956600 thiscall(plane, dt)
    void (*e80_update)(void* ctx, uint32_t obj, float dt);               // 0x7E27B0 thiscall([plane+E80h], dt)
    uint8_t (*vcall_72c_38)(void* ctx, uint32_t obj);                    // [[plane+72Ch]+38h](plane+72Ch) -> al
    uint32_t (*get_42e740)(void* ctx);                                   // 0x42E740() -> eax (settings block)
    uint32_t (*get_b70490)(void* ctx, uint32_t obj);                     // 0xB70490 thiscall([[E188A8h]+19FCh])
    uint32_t (*vcall_48)(void* ctx, uint32_t obj);                       // [[esi]+48h](esi), esi = [[[plane+360h]+160h]+0Ch]
    void (*f_7c1180)(void* ctx, uint32_t self, float* out4, uint32_t a); // 0x7C1180 thiscall(self, out, a), RET 8
    void (*act_select_7de9a0)(void* ctx, uint32_t block);                // 0x7DE9A0 thiscall([plane+DECh])
    // 0x7B91C0 thiscall(plane, 2Fh, 0) -> al. *bay_target holds the vanilla bay-door target (bl) and may be changed:
    // WINGSWEEP2 replacement = set *bay_target, return 0 (exactly what the .ultra2 stub at 0x1251940 does).
    uint8_t (*has_2f_7b91c0)(void* ctx, uint32_t plane, uint8_t* bay_target);
    void (*f_7c4dd0)(void* ctx, uint32_t plane, float dt);               // 0x7C4DD0 thiscall(plane, dt)
    void (*f_414db0)(void* ctx, uint32_t plane);                         // 0x414DB0 thiscall(plane)
    void (*f_7c3700)(void* ctx, uint32_t plane);                         // 0x7C3700 thiscall(plane)
};

#define AD_API extern "C"
// regions/nreg: nullptr/0 in the game.
AD_API void ad_block_step(const ad::Region* regions, int nreg, uint32_t block, float dt);
AD_API void ad_block_step_pc53(const ad::Region* regions, int nreg, uint32_t block, float dt);
AD_API void ad_drive(const ad::Region* regions, int nreg, uint32_t plane, float dt, const AdDriveHooks* h);
AD_API void ad_drive_pc53(const ad::Region* regions, int nreg, uint32_t plane, float dt, const AdDriveHooks* h);
AD_API float ad_track_sample(const ad::Region* regions, int nreg, uint32_t track, float t);
AD_API float ad_track_sample_pc53(const ad::Region* regions, int nreg, uint32_t track, float t);
AD_API void ad_sample_pose(const ad::Region* regions, int nreg, uint32_t group, uint32_t pos, uint32_t rot,
                           uint32_t scale, float t);
AD_API void ad_sample_pose_pc53(const ad::Region* regions, int nreg, uint32_t group, uint32_t pos, uint32_t rot,
                                uint32_t scale, float t);
// fnstcw-selected (x86); for the game hooks.
AD_API void ad_block_step_auto(uint32_t block, float dt);
AD_API void ad_drive_auto(uint32_t plane, float dt, const AdDriveHooks* h);
AD_API float ad_track_sample_auto(uint32_t track, float t);
AD_API void ad_sample_pose_auto(uint32_t group, uint32_t pos, uint32_t rot, uint32_t scale, float t);
