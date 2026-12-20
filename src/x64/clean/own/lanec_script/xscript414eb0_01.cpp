// xscript414eb0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript414eb0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript414eb0 {
namespace {
// 414EB0
float Geometry_HeadingAngle(Geometry* self) {
    const float x = 1.5707964f - float(std::atan2(double(self->field_4), double(self->field_0)));
    if (!(0.0f > x)) return x;
    const float x2 = x + 6.2831855f;
    return x2;
}

// 415620
float Math_ClampFloatByRef(Math* self, float* to, float* to2) {
    const float x_0 = floatOf(self->field_0);
    const float to3 = *to;
    if (to3 > x_0) return to3;
    const float to22 = *to2;
    if (!(x_0 > to22)) return x_0;
    return to22;
}

// 4254B0
s32 function_4254B0(s32 extra) {
    return extra;
}

// 6DEE40
bool GunBot_AngleWithinTolerance(float x1, s32 arg2, float x3) {
    if (!(x3 >= std::fabs(exe::Math_SubtractWrappedAngle(x1, arg2)))) return false;
    return true;
}

// 6DEFF0
// to be polished: plain form, because: x87 f2xm1
void enter_6DEFF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    fpu.push(1.0);
    word10 = esi;
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(0.0);
    esi = ecx;
    ecx = 1;
    part<float>(word18, 0) = float(fpu.pop());
    enter(c, entry - 0x18, game::exe::fn::random::between, game::exe::fn::weapons::BSP_GunBot_RerollAimErrorEnvelope + 0x1E);  // Random_UniformFloatRange
    part<float>(wordC, 0) = float(fpu.pop());
    eax = memory<u32>(esi + 0x34);
    fpu.push(0.0);
    fpu.push(part<float>(wordC, 0));
    edx = memory<u32>(game::exe::var::data::data_E19990);
    ecx = eax * 8;
    ecx -= eax;
    { const u32 bits = memory<u32>(edx + ecx * 4 + 0x10); x0 = {}; x0.u[0] = bits; }
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
     fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); parity = even(result); }
    word4 = x0.u[0];
    if (parity) goto at6DF045;
    x0 = {};
    goto at6DF08B;
at6DF045:
    x1 = {};
    { const u32 bits = wordC; x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at6DF065;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    wordC = x1.u[0];
at6DF065:
    fpu.push(part<float>(word4, 0));
    fpu.push(part<float>(wordC, 0));
    x32::x87_yl2x(&fpu[1], &fpu[0]); fpu.drop();
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::nearbyint(fpu[0]);
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    x32::x87_2xm1(&fpu[0]);
    fpu.push(1.0);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = std::ldexp(fpu[0], int(fpu[1]));
    fpu[1] = fpu[0]; fpu.drop();
    part<float>(word8, 0) = float(fpu.pop());
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
at6DF08B:
    eax = memory<u32>(esi + 0x34);
    edx = memory<u32>(game::exe::var::data::data_E19990);
    ecx = eax * 8;
    ecx -= eax;
    fpu.push(memory<float>(edx + ecx * 4 + 0xC));
    part<float>(word14, 0) = float(fpu.pop());
    ecx = 1;
    fpu.push(0.0);
    wordC = x0.u[0];
    part<float>(word18, 0) = float(fpu.pop());
    enter(c, entry - 0x18, game::exe::fn::random::between, game::exe::fn::weapons::BSP_GunBot_RerollAimErrorEnvelope + 0xCD);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], part<float>(wordC, 0));
    ecx = 1;
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3D9C));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word18, 0) = float(fpu.pop());
    enter(c, entry - 0x18, game::exe::fn::random::between, game::exe::fn::weapons::BSP_GunBot_RerollAimErrorEnvelope + 0xF1);  // Random_UniformFloatRange
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x6C));
    memory<float>(esi + 0x64) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x70));
    memory<float>(esi + 0x68) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x64));
    memory<float>(esi + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x68));
    memory<float>(esi + 0x60) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    memory<float>(esi + 0x6C) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    memory<float>(esi + 0x70) = float(fpu.pop());
    esi = word10;
    c.esp = entry + 4; return;
}

// 80E160
s32 UnitInstance_WeaponDirectorDirect(UnitInstance* self) {
    return self->field_738;
}

// 8252C0
void UnitInstance_UpdateEngineAudio(UnitInstance* self, float x1) {
    const s32 singleton = exe::GameSettings_GetSingleton(self);
    if (self->field_9C4 != 0) {
        Object_20* object{};
        if (!callVirtual<bool>(self, 23 /* IsKindOf */, {14})) {
            const bool result = callVirtual<bool>(self, 23 /* IsKindOf */, {8});
            object = pointer<Object_20>(singleton + 1540);
            if (!result) object = pointer<Object_20>(singleton + 1468);
        }
        else {
            object = pointer<Object_20>(singleton + 1504);
        }
        const float x = object->field_8 * x1;
        auto* math = &self->field_BC4;
        const float x2 = self->field_5D == 0 ? std::fabs(self->field_980) : 0.0f;
        exe::Math_StepTowards(math, x2, x);
        auto* child_BBC = self->field_BBC.get();
        if (child_BBC) callVirtual(child_BBC, 7, {kText_rpm, math->field_0});
        auto* child_BB8 = self->field_BB8.get();
        if (child_BB8) callVirtual(child_BB8, 7, {kText_rpm, math->field_0});
        auto* child_BB4 = self->field_BB4.get();
        if (child_BB4) {
            float x3{};
            if (self->field_5D == 0) {
                const float referenceSpeed = exe::UnitInstance_GetReferenceSpeed(self);
                const float bodyAxisSpeed = exe::UnitController_GetBodyAxisSpeed(self->unitController_1018);
                child_BB4 = self->field_BB4.get();
                x3 = (1.0f - 0.0f) / (referenceSpeed - 0.0f) * (bodyAxisSpeed - 0.0f) + 0.0f;
            }
            else {
                x3 = 0.0f;
            }
            callVirtual(child_BB4, 7, {kText_param00, x3});
        }
        auto* child_BC0 = self->field_BC0.get();
        if (child_BC0 && self->field_5D != 0) callVirtual(child_BC0, 3, {0});
    }
}

// 8762A0
s32 function_8762A0(Object_2* self, s32 arg1) {
    checked::checkIndexShift<4>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 16);
}

// 92BE80
void UnitController_UpdateStub(u32) {

}

// 9D80C0
bool ShipAi_ObstacleNodePointInNearBox(ShipAi* self, Object_31* object) {
    if (self->field_68 == 0) {
        const float x = object->field_4 - self->classReference168;
        const float x2 = object->field_0 - self->value164;
        const float x3 = std::fabs(self->flag3e8 * x2 + self->sectors * x);
        if (self->field_38 >= x3) {
            const float x4 = std::fabs(x2 * self->field_30 + x * self->field_34);
            if (self->field_3C >= x4) return true;
        }
    }
    return false;
}

// A68900
s32 luaE_freethread(s32 value, Object_4* object) {
    exe::luaF_close(object, object->field_20);
    exe::luaM_realloc(value, object->field_30 * 24, 0);
    exe::luaM_realloc(value, object->field_2C * 16, 0);
    return exe::luaM_realloc(value, 120, 0);
}

// A6D040
void luaC_linkupval(Object_4* self, Object_5* object, s32 extra) {
    auto* child_10 = self->field_10.get();
    object->field_0.address = child_10->field_1C.address;
    child_10->field_1C.address = addressOf(object);
    const u32 value_5 = object->field_5;
    if (!(value_5 & 7)) {
        if (child_10->field_15 == 1) {
            auto* child_8 = object->field_8.get();
            const u32 value = u8(value_5) | 4;
            object->field_5 = u8(value);
            if (child_8->field_8 >= 4) {
                auto* child_0 = child_8->field_0.get();
                if (child_0->field_5 & 3 && value & 4) exe::luaC_barrierf(self, object, extra, child_0);
            }
        }
        else {
            object->field_5 = u8((child_10->field_14 & 3) | (value_5 & 0xF8u));
        }
    }
}

// A70040
s32 luaF_freeupval(s32 value, Object_11* object) {
    auto* p = as<Ref<Object_12>>(advance(object, 16));
    if (object->field_8.get() != p) {
        object->field_14->field_10.address = (*p).address;
        (*p)->field_14.address = object->field_14.address;
    }
    return exe::luaM_realloc(value, 32, 0);
}

// A70070
void luaF_close(Object_4* self, u32 extra) {
    auto* child_68 = self->field_68.get();
    auto* child_10 = self->field_10.get();
    if (child_68) {
        while (child_68->field_8.address >= extra) {
            self->field_68.address = child_68->field_0.address;
            const s32 value = u8(~child_10->field_14) & (child_68->field_5 & 3);
            auto* object = &child_68->field_10;
            if (value == 0) {
                child_68->field_10.field_4->field_10.address = object->field_0.address;
                object->field_0->field_14.address = child_68->field_10.field_4.address;
                auto* child_8 = child_68->field_8.get();
                object->field_0.address = child_8->field_0.address;
                object->field_4.address = child_8->field_4.address;
                object->field_8 = child_8->field_8;
                child_68->field_8.address = addressOf(object);
                exe::luaC_linkupval(self, child_68);
            }
            else {
                if (child_68->field_8.get() != object) {
                    child_68->field_10.field_4->field_10.address = object->field_0.address;
                    object->field_0->field_14.address = child_68->field_10.field_4.address;
                }
                exe::luaM_realloc(self, 32, 0);
            }
            child_68 = self->field_68.get();
            if (!child_68) break;
        }
    }
}

// A70170
s32 luaF_freeproto(s32 value, Object_14* object) {
    exe::luaM_realloc(value, object->field_2C * 4, 0);
    exe::luaM_realloc(value, object->field_34 * 4, 0);
    exe::luaM_realloc(value, object->field_28 * 16, 0);
    exe::luaM_realloc(value, object->field_30 * 4, 0);
    exe::luaM_realloc(value, object->field_38 * 12, 0);
    exe::luaM_realloc(value, object->field_24 * 4, 0);
    return exe::luaM_realloc(value, 76, 0);
}

// A70200
s32 luaF_freeclosure(s32 value, Object_15* object) {
    const s32 value_7 = object->field_7;
    if (object->field_6 == 0) return exe::luaM_realloc(value, value_7 * 4 + 20, 0);
    return exe::luaM_realloc(value, value_7 * 16 + 24, 0);
}

// A70230
// to polish: 5 places without a name
s32 luaF_getlocalname(Object_17* self, s32 extra, s32 arg1) {
    const s32 value_38 = self->field_38;
    if (value_38 > 0) {
        auto* child_18 = self->field_18.get();
        auto* object = as<Object_19>(advance(child_18, 8));
        s32 value = 0;
        while (at<s32>(object, -4) <= arg1) {
            if (arg1 < object->field_0) {
                const s32 value2 = extra - 1;
                if (extra == 1) return at<s32>(child_18, value * 12) + 16;
                extra = value2;
            }
            ++value;
            object = advance(object, 12);
            if (value >= value_38) break;
        }
    }
    return 0;
}

// A70400
s32 luaZ_openspace(s32 value, Object_10* object, u32 arg1) {
    const u32 value_8 = object->field_8;
    if (arg1 <= value_8) return object->field_0;
    if (arg1 < 32u) arg1 = 32u;
    if (arg1 + 1 > u32(-3)) {
        const s32 toobig = exe::luaM_toobig(value);
        object->field_8 = arg1;
        object->field_0 = toobig;
        return toobig;
    }
    const s32 result = exe::luaM_realloc(value, value_8, arg1);
    object->field_8 = arg1;
    object->field_0 = result;
    return result;
}

// A709F0
s32 luaM_toobig(s32 value) {
    exe::function_A6B6D0(value, kText_memory_allocation_error_block_too_big);
    return 0;
}

// AD3E70
s32 function_AD3E70(Object_25* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(u32(self->field_4) != at<u32>(at<u32>(self, 0), 4));
    return self->field_4 + 12;
}

// AD4370
Object_27* STL_Tree_LboundU16(Object_26* self, Object_27* actualOutput8, u16* actualKey) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 actualKey2 = *actualKey;
        do {
            if (child_42->field_C >= u16(actualKey2)) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_28 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_28 local2{};
    Object_28* object{};
    if (child_4 != child_43 && *actualKey >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    actualOutput8->field_0.address = object->field_0.address;
    actualOutput8->field_4.address = addressOf(child_44);
    return actualOutput8;
}

// B1F6E0
s32 FrameTargets_GetDepthSurface(FrameTargets* self) {
    return self->field_18;
}

// B72B40
s32 MeshObject_GetCount58(MeshObject* self) {
    return self->surfaceCount;
}

// B84C60
void* AmbientLight_GetColor(AmbientLight* self) {
    return &self->field_8;
}

// ---- functions whose arguments come in registers
void enter_4254B0(Cpu& c) { enterPrivate(c, 0, [&] { return function_4254B0(incoming<s32>(c.eax)); }); }
void enter_A6D040(Cpu& c) { enterPrivate(c, 0, [&] { return luaC_linkupval(incoming<Object_4*>(c.ecx), incoming<Object_5*>(c.edx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Geometry_HeadingAngle), "lanec_script", "Geometry_HeadingAngle", GAME_MEMBER(Geometry_HeadingAngle)},
    {EXE_ROW(fn::other::BSP_Math_ClampFloatByRef), "lanec_script", "Math_ClampFloatByRef", GAME_REGISTERS(Math_ClampFloatByRef)},
    {s32(game::exe::fn::planes::complain), "lanec_script", "function_4254B0", enter_4254B0},
    {EXE_ROW(fn::weapons::BSP_GunBot_AngleWithinTolerance), "lanec_script", "GunBot_AngleWithinTolerance", GAME_STDCALL(GunBot_AngleWithinTolerance)},
    {s32(game::exe::fn::weapons::BSP_GunBot_RerollAimErrorEnvelope), "lanec_script", "GunBot_RerollAimErrorEnvelope", enter_6DEFF0},
    {EXE_ROW(fn::unitInstance::weaponDirectorDirect), "lanec_script", "UnitInstance_WeaponDirectorDirect", GAME_MEMBER(UnitInstance_WeaponDirectorDirect)},
    {EXE_ROW(fn::script::UnitInstance_UpdateEngineAudio), "lanec_script", "UnitInstance_UpdateEngineAudio", GAME_MEMBER(UnitInstance_UpdateEngineAudio)},
    {EXE_ROW(fn::script::function_8762A0), "lanec_script", "function_8762A0", GAME_MEMBER(function_8762A0)},
    {EXE_ROW(fn::other::BSP_UnitController_UpdateStub), "lanec_script", "UnitController_UpdateStub", GAME_STDCALL(UnitController_UpdateStub)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleNodePointInNearBox), "lanec_script", "ShipAi_ObstacleNodePointInNearBox", GAME_MEMBER(ShipAi_ObstacleNodePointInNearBox)},
    {EXE_ROW(fn::script::luaE_freethread), "lanec_script", "luaE_freethread", GAME_REGISTERS(luaE_freethread)},
    {s32(game::exe::fn::script::luaC_linkupval), "lanec_script", "luaC_linkupval", enter_A6D040},
    {EXE_ROW(fn::script::luaF_freeupval), "lanec_script", "luaF_freeupval", GAME_REGISTERS(luaF_freeupval)},
    {EXE_ROW(fn::script::luaF_close), "lanec_script", "luaF_close", GAME_REGISTERS(luaF_close)},
    {EXE_ROW(fn::script::luaF_freeproto), "lanec_script", "luaF_freeproto", GAME_REGISTERS(luaF_freeproto)},
    {EXE_ROW(fn::script::luaF_freeclosure), "lanec_script", "luaF_freeclosure", GAME_REGISTERS(luaF_freeclosure)},
    {EXE_ROW(fn::script::luaF_getlocalname), "lanec_script", "luaF_getlocalname", GAME_REGISTERS(luaF_getlocalname)},
    {EXE_ROW(fn::script::luaZ_openspace), "lanec_script", "luaZ_openspace", GAME_REGISTERS(luaZ_openspace)},
    {EXE_ROW(fn::script::luaM_toobig), "lanec_script", "luaM_toobig", GAME_MEMBER(luaM_toobig)},
    {EXE_ROW(fn::script::function_AD3E70), "lanec_script", "function_AD3E70", GAME_MEMBER(function_AD3E70)},
    {EXE_ROW(fn::other::STL_Tree_LboundU16_00ad4370), "lanec_script", "STL_Tree_LboundU16", GAME_MEMBER(STL_Tree_LboundU16)},
    {EXE_ROW(fn::render::depthOf), "lanec_script", "FrameTargets_GetDepthSurface", GAME_MEMBER(FrameTargets_GetDepthSurface)},
    {EXE_ROW(fn::menu::elements), "lanec_script", "MeshObject_GetCount58", GAME_MEMBER(MeshObject_GetCount58)},
    {EXE_ROW(fn::render::BSP_AmbientLight_GetColor), "lanec_script", "AmbientLight_GetColor", GAME_MEMBER(AmbientLight_GetColor)},
};
extern "C" const x32::Fn k3a_00B72B40 = GAME_MEMBER(MeshObject_GetCount58); extern "C" void k3_00B72B40(x32::Cpu& c) { k3a_00B72B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00415620 = GAME_REGISTERS(Math_ClampFloatByRef); extern "C" void k3_00415620(x32::Cpu& c) { k3a_00415620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080E160 = GAME_MEMBER(UnitInstance_WeaponDirectorDirect); extern "C" void k3_0080E160(x32::Cpu& c) { k3a_0080E160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092BE80 = GAME_STDCALL(UnitController_UpdateStub); extern "C" void k3_0092BE80(x32::Cpu& c) { k3a_0092BE80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A70070 = GAME_REGISTERS(luaF_close); extern "C" void k3_00A70070(x32::Cpu& c) { k3a_00A70070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A70230 = GAME_REGISTERS(luaF_getlocalname); extern "C" void k3_00A70230(x32::Cpu& c) { k3a_00A70230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A70400 = GAME_REGISTERS(luaZ_openspace); extern "C" void k3_00A70400(x32::Cpu& c) { k3a_00A70400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A709F0 = GAME_MEMBER(luaM_toobig); extern "C" void k3_00A709F0(x32::Cpu& c) { k3a_00A709F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD4370 = GAME_MEMBER(STL_Tree_LboundU16); extern "C" void k3_00AD4370(x32::Cpu& c) { k3a_00AD4370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84C60 = GAME_MEMBER(AmbientLight_GetColor); extern "C" void k3_00B84C60(x32::Cpu& c) { k3a_00B84C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A6D040 = &::game::xscript414eb0::enter_A6D040; extern "C" void k3_00A6D040(x32::Cpu& c) { k3a_00A6D040(c); }   // K3 direct target (batch 6: adapter of this module)
