// fast_particles.h - particles (smoke, fire, spray, foam): implementation in src\dll\features\particles64.cpp and fast_particles.cpp (those files explain the why and the rules).
#pragma once
extern "C" {
void __cdecl pt_frame(unsigned model, unsigned camera);                  // NativeParticleModel_BuildFrameGeometry (AF63A0)
int __cdecl fp_flag_ok(unsigned stream, unsigned ptr, unsigned bytes);   // flags (70A710 / cave CE1C00): 1 = [ptr, ptr+bytes) lies in the range this stream has locked
}
