#pragma once
#include "scene_advance_wrapper.h"
#include <array>
namespace {
using namespace scene_effect;
using EffectMatrix=std::array<float,16>;
struct AdvanceCalls : ChildMemory<GameMemory> {
    Address owner;
    using Unary=void (__thiscall*)(Address);
    bool restartRequested() { return get<Effect>(owner).restart!=0; }
    void restart() { reinterpret_cast<Unary>(0x866f50)(owner); }
    Address attachment() { return slot(owner+0x8c); }
    bool expired(Address obj) { return get<unsigned char>(obj+0x44)!=0; }
    bool fresh(Address obj) { return (get<unsigned char>(obj+0x5c)&2)!=0; }
    void refreshAttachment(Address obj) { reinterpret_cast<Unary>(0xb6db70)(obj); }
    void clearAttachment() {
        using Clear=void (__thiscall*)(Address,Address);
        reinterpret_cast<Clear>(0x42d9a0)(owner+0x8c,0);
    }
    void stop() { reinterpret_cast<Unary>(0x867b10)(owner); }
    void markStopped() { get<Effect>(owner).stopped=1; }
    Address matrixMethod() { return slot(slot(owner+0x110)); } // vtable saved across product
    EffectMatrix product(Address obj) {
        using Multiply=EffectMatrix* (__thiscall*)(Address,EffectMatrix*,Address);
        EffectMatrix result;
        reinterpret_cast<Multiply>(0x413920)(owner+0xd0,&result,obj+0xf0);
        return result;
    }
    void setMatrix(Address table,const EffectMatrix& matrix) {
        using Set=void (__thiscall*)(Address,const EffectMatrix*);
        reinterpret_cast<Set>(slot(table+0x34))(slot(owner+0x110),&matrix);
    }
    AdvanceTarget& target() { return get<AdvanceTarget>(slot(owner+0x110)); }
    void refreshTarget(AdvanceTarget& t) { refreshAttachment(reinterpret_cast<Address>(&t)); }
};
}
extern "C" __declspec(noinline) void __fastcall sceneAdvance(Address owner,Address,float dt,Address) {
    AdvanceCalls calls;
    calls.owner=owner;
    unsigned short cw;
    __asm fnstcw cw
    auto& state=calls.get<AdvanceState>(owner);
    const bool sampled = (cw & 0x300) == 0
        ? advanceEffect<float>(state,dt,calls)
        : advanceEffect<double>(state,dt,calls);
    if (sampled) {
        // 867DDC..867E19: scalar loads clear upper lanes on this path.
        const float y = state.updates > 1 ? dt : state.current.axis[1];
        const float z = state.current.axis[2];
        __asm xorps xmm0,xmm0
        __asm movss xmm1,y
        __asm movss xmm2,z
    }
}
