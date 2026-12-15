// fx_table.h - bang ham port: so hieu fn (harness / bit ini), dia chi exe, ham C++, quy uoc, so doi so, kieu tra.
// X(fn, va, func, name, conv, nargs, ret)   conv: T thiscall, S stdcall, C cdecl, F fastcall; ret: V void, A eax, F st0
#pragma once
#define FX_TABLE(X) \
    X(1, 0x867EE0, f_867ee0, EffectManager_Update, T, 2, V) \
    X(2, 0x866C60, f_866c60, EffectManager_DispatchEntries, T, 2, V) \
    X(3, 0x867790, f_867790, Effect_UpdateChildren, T, 2, V) \
    X(4, 0x867D00, f_867d00, Effect_AdvanceTransform, T, 2, V) \
    X(5, 0x8585D0, f_8585d0, TraceLineEffectInstance_Update, T, 2, V) \
    X(6, 0x4842C0, f_4842c0, PointEffect_SetWorldPoint, T, 1, V) \
    X(7, 0xAF0520, f_af0520, FoliageGroupManager_RebuildParticleFrame, S, 1, V) \
    X(8, 0x815370, f_815370, EffectGroup_SetScalar, T, 1, V) \
    X(9, 0x8726C0, f_8726c0, EffectSoundInstance_SetParameterFraction, T, 2, V) \
    X(10, 0x872F40, f_872f40, EffectSoundInstance_Update, T, 2, V) \
    X(11, 0x872770, f_872770, RegisteredModelEffect_SetValue1DC, T, 1, V) \
    X(12, 0x872740, f_872740, RegisteredModelEffect_Update, T, 2, V) \
    X(13, 0x53D9C0, f_53d9c0, PointEffect_SetWorldMatrix, T, 1, V) \
    X(14, 0x866B70, f_866b70, EffectHandle_RequestStop, T, 0, V) \
    X(15, 0x822770, f_822770, UnitDamageSmoke_GrowSlots, T, 1, V) \
    X(16, 0xAF73A0, f_af73a0, NativeParticleModel_SubmitRender, T, 4, V) \
    X(18, 0xAF6BE0, f_af6be0, ParticleModel_Complete, T, 0, A)
