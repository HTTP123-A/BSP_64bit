// xeffects74d780e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects74d780e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects74d780e {
namespace {
// 74D780
void LiveEffectReferences_Append(LiveEffectReferences* self, Ref<Object_2>* to) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::LiveEffectReferences_Reserve(self, value);
    }
    Ref<Object_2>* p = pointer<Ref<Object_2>>(self->field_0 + self->field_4 * 4);
    if (p) {
        (*p).address = 0;
        auto* to2 = (*to).get();
        if (to2) {
            (*p).address = addressOf(to2);
            hold(to2);
        }
    }
    ++self->field_4;
}

// 74EC50
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_74EC50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word1A0 = memory<u32>(entry - 0x1A0);
    u32 &word1A4 = memory<u32>(entry - 0x1A4), &word1B8 = memory<u32>(entry - 0x1B8), &word1BC = memory<u32>(entry - 0x1BC), &word1C0 = memory<u32>(entry - 0x1C0);
    u32 &word1C4 = memory<u32>(entry - 0x1C4), &word1C8 = memory<u32>(entry - 0x1C8), &word1CC = memory<u32>(entry - 0x1CC), &word1D0 = memory<u32>(entry - 0x1D0);
    u32 &word1D4 = memory<u32>(entry - 0x1D4), &word1D8 = memory<u32>(entry - 0x1D8);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::LeakManager_ResetForWreck;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = memory<u32>(game::exe::var::theGame);
    { const u32 left = memory<u32>(eax + 0x1FE4), right = 2, result = u32(left - right); zero = result == 0; }
    word1C8 = esi;
    esi = ecx;
    if (zero) goto at74ED80;
    x0 = {};
    word1CC = ebp;
    word1D0 = edi;
    edi = 0;
    { const u32 left = memory<u32>(esi + 0x14), right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word1C0 = x0.u[0];
    if (less || zero) goto at74ECCF;
at74EC92:
    fpu.push(1.0);
    part<float>(word1D4, 0) = float(fpu.pop());
    ecx = 1;
    fpu.push(0.0);
    part<float>(word1D8, 0) = float(fpu.pop());
    enter(c, entry - 0x1D8, game::exe::fn::random::between, game::exe::fn::effects::LeakManager_ResetForWreck + 0x5A);  // Random_UniformFloatRange
    part<float>(word1C4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C4, 0));
    ecx = memory<u32>(esi + 0x1C);
    { const double copy = fpu[0]; fpu.push(copy); }
    edi += 1;
    { const u32 left = edi, right = memory<u32>(esi + 0x14), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    fpu[0] = fpu.add(fpu[0], part<float>(word1C0, 0));
    part<float>(word1C0, 0) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + edi * 4 - 4));
    memory<float>(entry + edi * 4 - 0x1C0) = float(fpu.pop());
    if (less) goto at74EC92;
at74ECCF:
    ebp = memory<u32>(esi + 0x14);
    if (s32(ebp) <= 0) goto at74ED18;
    fpu.push(memory<float>(esi + 0x28));
    eax = memory<u32>(esi + 0x18);
    part<float>(word1C4, 0) = float(fpu.pop());
    ecx = entry - 0x1BC;
    fpu.push(memory<float>(esi + 8));
    edx = entry - 0xD4;
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    ecx -= eax;
    fpu.push(part<float>(word1C4, 0));
    edx -= eax;
    fpu[0] = fpu.add(fpu[0], part<float>(word1C0, 0));
    edi = ebp;
at74ECFE:
    fpu.push(memory<float>(ecx + eax));
    eax += 4;
    { const u32 left = edi, right = 1, result = u32(left - right); edi = result; zero = result == 0; }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], memory<float>(eax - 4));
    memory<float>(edx + eax - 4) = float(fpu.pop());
    if (!zero) goto at74ECFE;
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
at74ED18:
    word1D4 = 0x92u;
    ecx = entry - 0x1BC;
    enter(c, entry - 0x1D4, game::exe::fn::message::construct, game::exe::fn::effects::LeakManager_ResetForWreck + 0xD6);  // SessionMessage_ConstructBase
    eax = 0;
    edi = word1D0;
    word1A0 = ebp;
    { const u32 result = u32(ebp); carry = false; zero = result == 0; }
    part<u16>(word1A4, 0) = u16(0);
    word1B8 = 1;
    part<u8>(word1A4, 2) = u8(0);
    word1BC = game::exe::var::rdata::rdata_D00518;
    ebp = word1CC;
    if (carry || zero) goto at74ED64;
    edi = edi;
at74ED50:
    fpu.push(memory<float>(entry + eax * 4 - 0xD4));
    eax += 1;
    memory<float>(entry + eax * 4 - 0x1A0) = float(fpu.pop());
    if (eax < word1A0) goto at74ED50;
at74ED64:
    ecx = memory<u32>(esi + 0x10);
    word1CC = 0;
    word1D0 = 7;
    edx = entry - 0x1BC;
    word1D4 = edx;
    word4 = 0;
    enter(c, entry - 0x1D4, game::exe::fn::message::sendToHost, game::exe::fn::effects::LeakManager_ResetForWreck + 0x130);  // Session_RouteMessage
at74ED80:
    ecx = wordC;
    esi = word1C8;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// 78D6C0
bool function_78D6C0(GameWorld* self, float x1, float x2, float x3, float x4, float x5, float x6, Vec3* to) {
    u32 local[3]{};
    if (x2 > exe::GameWorld_SampleWaterHeight(self, x1, x2)) {
        if (!(x5 > exe::GameWorld_SampleWaterHeight(self, x4, x5))) {
            auto* bisectWaterCrossing = exe::GameWorld_BisectWaterCrossing(self, local, x1, x2, x3, x4, x5, x6);
            to->x = bisectWaterCrossing->x;
            to->y = bisectWaterCrossing->y;
            to->z = bisectWaterCrossing->z;
            return true;
        }
    }
    else if (x5 > exe::GameWorld_SampleWaterHeight(self, x4, x5)) {
        auto* bisectWaterCrossing2 = exe::GameWorld_BisectWaterCrossing(self, local, x4, x5, x6, x1, x2, x3);
        to->x = bisectWaterCrossing2->x;
        to->y = bisectWaterCrossing2->y;
        to->z = bisectWaterCrossing2->z;
        return true;
    }
    return false;
}

// 7BBFA0
// to polish: 14 places without a name, block left with break
bool Plane_StartNamedEffect(Plane* self, String* g, LuaObject* rng) {
    s32 value{};
    do {
        auto* characters = g->characters.get();
        if (!characters || exe::stricmp(characters, kText_explosion) != 0) {
            const s32 value_900 = self->field_900;
            if ((value_900 == 7 || value_900 == 6 || value_900 == 4 || value_900 == 5) && (call<bool>(u32(self->wheels->field_38), &self->wheels) || !(0.2777778f > callVirtualFloat(self, 14)))) {
                value = 0;
                break;
            }
        }
        value = 1;
    } while (false);
    auto* characters2 = g->characters.get();
    struct { SessionMessage part; u8 rest[52]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    SessionMessage* construct{};
    if ((characters2 && exe::stricmp(characters2, kText_explosion_delayed) == 0) || u8(value) != 0) {
        auto* characters3 = g->characters.get();
        if (characters3 && exe::stricmp(characters3, kText_explosion_delayed) == 0 && u8(value) == 0 && at<u8>(&self->fire, 944) == u8(value)) {
            at<float>(&self->fire, 452) = exe::Random_UniformFloatRange(0, g_E18710, g_E1870C);
        }
        else {
            at<float>(&self->fire, 452) = -1.0f;
        }
        const float x = at<float>(&self->fire, 452);
        exe::SessionMessage_ConstructBase(&sessionMessage, 99);
        sessionMessage.name = 0;
        sessionMessage.field_1A = 0;
        sessionMessage.field_4 = 1;
        part<u8>(sessionMessage.direction, 0) = 0;
        sessionMessage.vtable = kTable_SessionMessage99;
        sessionMessage.entries = x;
        construct = &sessionMessage;
        exe::Session_RouteMessage(self, construct, 7, 0);
        return true;
    }
    if (exe::NativeString_EqualsCStringInsensitive(g, kText_splash)) {
        construct = exe::SessionMessage100_Construct(&sessionMessage);
        exe::Session_RouteMessage(self, construct, 7, 0);
        return true;
    }
    if (!exe::NativeString_EqualsCStringInsensitive(g, kText_enginefire)) {
        if (!exe::NativeString_EqualsCStringInsensitive(g, kText_powerlost)) {
            if (!exe::NativeString_EqualsCStringInsensitive(g, kText_spinning)) {
                if (!exe::NativeString_EqualsCStringInsensitive(g, kText_leftspinning)) {
                    if (exe::NativeString_EqualsCStringInsensitive(g, kText_rightspinning)) {
                        at<float>(&self->fire, 452) = 1e+03f;
                        if (at<u8>(&self->fire, 490) == 0) {
                            exe::Session_RouteMessage(self, exe::SessionMessage_SPINNINGFAILURE_Construct(&sessionMessage, 1, 1e+03f), 7, 0);
                        }
                        if (g_E188A8->field_1FE4 != 0) {
                            construct = exe::SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane(advance(&sessionMessage, 44), self);
                            exe::Session_RouteMessage(self, construct, 7, 0);
                        }
                    }
                }
                else {
                    at<float>(&self->fire, 452) = 1e+03f;
                    if (at<u8>(&self->fire, 490) == 0) {
                        exe::Session_RouteMessage(self, exe::SessionMessage_SPINNINGFAILURE_Construct(&sessionMessage, 0, 1e+03f), 7, 0);
                    }
                    if (g_E188A8->field_1FE4 != 0) {
                        construct = exe::SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane(&sessionMessage, self);
                        exe::Session_RouteMessage(self, construct, 7, 0);
                    }
                }
            }
            else {
                at<float>(&self->fire, 452) = 1e+03f;
                if (at<u8>(&self->fire, 490) == 0) {
                    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1.0f);
                    u32 value2 = (addressOf(g) & 0xFFFFFF00u) | 1;
                    if (!(0.5f > uniformFloatRange)) value2 &= 0xFFFFFF00u;
                    exe::Session_RouteMessage(self, exe::SessionMessage_SPINNINGFAILURE_Construct(&sessionMessage, value2, at<s32>(&self->fire, 452)), 7, 0);
                }
                if (g_E188A8->field_1FE4 != 0) {
                    construct = exe::SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane(&sessionMessage, self);
                    exe::Session_RouteMessage(self, construct, 7, 0);
                }
            }
        }
        else {
            at<float>(&self->fire, 452) = 1e+03f;
            exe::Session_RouteMessage(self, exe::SessionMessage_ENGINESLOSTFAILURE_Construct(&sessionMessage, 1e+03f), 7, 0);
            if (g_E188A8->field_1FE4 != 0) {
                construct = exe::SessionMessage_PLANE_DEADMEATROT_ConstructFromPlane(&sessionMessage, self);
                exe::Session_RouteMessage(self, construct, 7, 0);
            }
        }
    }
    else {
        auto* child_538 = self->field_538.get();
        if (child_538->field_7C > 0) {
            Object_14* object{};
            u32 value3{};
            if (!rng) {
                value3 = 0u;
                object = pointer<Object_14>(0xFFFFFFFF);
            }
            else {
                child_538 = exe::LuaObject_GetInteger(exe::LuaObject_ArgumentAt(rng, &sessionMessage, 2));
                value3 = 1u;
                object = child_538;
            }
            if (value3 & 1) exe::LuaObject_Destruct(&sessionMessage, child_538);
            if (object == pointer<Object_14>(0xFFFFFFFF)) {
                const u32 nextU32 = exe::RandomThreads_NextU32(as<RandomThreads>(object->items_2));
                object = pointer<Object_14>(nextU32 % u32(self->field_538->field_7C));
            }
            construct = exe::SessionMessage_ENGINEFIREFAILURE_Construct(&sessionMessage, object, 99.0f);
            exe::Session_RouteMessage(self, construct, 7, 0);
        }
    }
    return true;
}

// 7BC460
// to polish: 2 places without a name
bool Plane_QueryFailureEffectState(Plane* self, String* string, u32, u8* to) {
    auto* characters = string->characters.get();
    if (characters && exe::stricmp(characters, kText_enginefire) == 0) {
        *to = 0;
        return false;
    }
    if (exe::NativeString_EqualsCStringInsensitive(string, kText_powerlost)) {
        *to = at<u8>(&self->fire, 493);
        return true;
    }
    if (!exe::NativeString_EqualsCStringInsensitive(string, kText_spinning)) return false;
    *to = at<u8>(&self->fire, 490);
    return true;
}

// 7BC4E0
// to polish: 4 places without a name
void Plane_BindCrashEffect(Plane* self, Object_14* object) {
    if (at<s32>(&self->fire, 88) == 0 && at<u8>(&self->fire, 92) == 0) {
        if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, object);
        u32 local[3]{};
        const s32 result = callVirtual<s32>(self, 13, {local});
        auto* result2 = exe::Effect_SpawnOrientedPointEffect(self->beforeLateralMotion + 36, &self->axisX.field_30, result);
        at<s32>(&self->fire, 88) = addressOf(result2);
        if (result2) {
            hold(result2);
            at<u8>(&self->fire, 92) = 1;
        }
    }
}

// 7C34B0
PlaneEngineEffectRecord* PlaneEngineEffectRecord_CopyConstruct(PlaneEngineEffectRecord* self, Object_21* object) {
    self->field_0.address = 0;
    auto* child_0 = object->field_0.get();
    if (child_0) {
        self->field_0.address = addressOf(child_0);
        hold(child_0);
    }
    exe::Matrix_Copy4x4X87(&self->field_4, &object->field_4);
    return self;
}

// 7C3510
PlaneEngineEffect* PlaneEngineEffect_Construct(PlaneEngineEffect* self, Object_25* object) {
    self->field_0.address = 0;
    if (object) {
        self->field_0.address = addressOf(object);
        hold(object);
    }
    Object_22 local{};
    local.field_0 = 1.0f;
    local.field_4 = 0.0f;
    local.field_8 = 0.0f;
    local.field_C = 0.0f;
    local.field_10 = 0.0f;
    local.field_14 = 1.0f;
    local.field_18 = 0.0f;
    local.field_1C = 0.0f;
    local.field_20 = 0.0f;
    local.field_24 = 0.0f;
    local.field_28 = 1.0f;
    local.field_2C = 0.0f;
    local.field_30 = 0.0f;
    local.field_34 = 0.0f;
    local.field_38 = 0.0f;
    local.field_3C = 1.0f;
    exe::Matrix_Copy4x4X87(&self->field_4, &local);
    if (object && call<s32>(imported(kImport_InterlockedDecrement), 0, {&object->field_4}) == 0) callVirtual(object, 0);
    return self;
}

// 7C4470
EffectVector* EffectVector_Construct(EffectVector* self) {
    self->field_0 = kTable_EffectVector;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    exe::Vector3_FillOne(&self->field_14);
    exe::Vector3_FillOne(&self->field_20);
    return self;
}

// 7C4DD0
// to polish: block left with break, long
void Plane_UpdateEngineEffects(Plane* self, float x1) {
    auto* child_538 = self->field_538.get();
    Object_28 local{};
    PointEffect pointEffect{};
    PointEffect pointEffect2{};
    PointEffect pointEffect3{};
    PointEffect pointEffect4{};
    PointEffect pointEffect5{};
    struct { Object_30 part; u8 rest[60]; } local2_{};
    Object_30& local2 = local2_.part;
    if (child_538->field_5A0 != 0) {
        if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, child_538);
        auto* child_5382 = self->field_538.get();
        if (self->axisX.field_34 > g_E0B044) {
            const s32 value_5A0 = child_5382->field_5A0;
            pointEffect5.field_0 = 0.0f;
            if (value_5A0 > 0) {
                auto* object = as<Object_31>(advance(&self->fire, 16));
                s32 value_5A02{};
                float x{};
                s32 value{};
                float x_4{};
                do {
                    Object_14* object2 = pointer<Object_14>(object->pointEffect_0 ? -1 : 0);
                    if (!(addressOf(object2) & 0xE186ECu)) {
                        const s32 poseIsFresh = self->poseIsFresh;
                        local2.field_18 = 1.0f;
                        local2.field_1C = 0.0f;
                        local2.field_20 = 0.0f;
                        local2.field_24 = 0.0f;
                        local2.field_28 = 0.0f;
                        local2.field_2C = 1.0f;
                        local2.field_30 = 0.0f;
                        local2.field_34 = 0.0f;
                        local2.field_38 = 0.0f;
                        local2.field_3C = 0.0f;
                        local2.field_40 = 1.0f;
                        local2.field_44 = 0.0f;
                        local2.field_48 = 0.0f;
                        local2.field_4C = 0.0f;
                        local2.field_50 = 0.0f;
                        local2.field_54 = 1.0f;
                        if (poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, object2);
                        exe::Vector3f_TransformAffinePoint(&object->field_4, &local2, &self->axisX);
                        local.field_C = 0;
                        local2.field_48 = local2.field_0;
                        local.field_8 = 0;
                        local2.field_4C = local2.field_4;
                        local.field_4.address = addressOf(&local2.field_18);
                        local2.field_50 = local2.field_8;
                        const s32 value_19EC = g_E188A8->field_19EC;
                        auto* child_5383 = self->field_538.get();
                        local.field_0.address = 0;
                        auto* child_5A4 = child_5383->field_5A4.get();
                        if (child_5A4) {
                            local.field_0.address = addressOf(child_5A4);
                            hold(child_5A4);
                        }
                        auto* fromMatrix = exe::PointEffect_CreateFromMatrix(&pointEffect2, value_19EC, local.field_0, local.field_4, local.field_8, local.field_C);
                        auto* fromMatrix2 = (*fromMatrix).get();
                        auto* pointEffect_0 = object->pointEffect_0.get();
                        if (pointEffect_0 != fromMatrix2) {
                            object->pointEffect_0.address = addressOf(fromMatrix2);
                            hold(fromMatrix2);
                            if (pointEffect_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_0->field_4}) == 0) {
                                callVirtual(pointEffect_0, 0);
                            }
                        }
                        const s32 value_0 = bitsOf(pointEffect2.field_0);
                        if (value_0 != 0) {
                            letGo(pointer<void>(value_0));
                            pointEffect2.field_0 = 0.0f;
                        }
                    }
                    if (object->pointEffect_0) {
                        object->pointEffect_0->field_9 = 0;
                        exe::PointEffect_FindChildByType(object->pointEffect_0, &pointEffect, 3);
                        s32 value_02 = bitsOf(pointEffect.field_0);
                        Object_14* object3 = pointer<Object_14>(value_02 != 0 ? -1 : 0);
                        if (addressOf(object3) & 0xE19AB0u) {
                            const s32 poseIsFresh2 = self->poseIsFresh;
                            float global_E0B044 = g_E0B044;
                            pointEffect4.field_0 = g_E0B048 + global_E0B044;
                            if (poseIsFresh2 == 0) {
                                exe::EntityPose_RefreshWorld(self, object3);
                                global_E0B044 = g_E0B044;
                                value_02 = bitsOf(pointEffect.field_0);
                            }
                            do {
                                x = (self->axisX.field_34 - global_E0B044) * (1.0f - 0.0f) / (pointEffect4.field_0 - global_E0B044) + 0.0f;
                                pointEffect4.field_4 = x;
                                if (0.0f > pointEffect4.field_4) {
                                    x_4 = 0.0f;
                                }
                                else {
                                    x_4 = pointEffect4.field_4;
                                    if (x_4 > 1.0f) {
                                        pointEffect3.field_0 = 1.0f;
                                        break;
                                    }
                                }
                                pointEffect3.field_0 = x_4;
                            } while (false);
                            local.field_C = value_02;
                            local.field_C = bitsOf(pointEffect3.field_0);
                            callVirtual(pointer<void>(value_02), 5, {local.field_C});
                            value_02 = bitsOf(pointEffect.field_0);
                        }
                        if (value_02 != 0) {
                            letGo(pointer<void>(value_02));
                            pointEffect.field_0 = 0.0f;
                        }
                    }
                    value = s32(bitsOf(pointEffect5.field_0)) + 1;
                    object = advance(object, 16);
                    value_5A02 = self->field_538->field_5A0;
                    pointEffect5.field_0 = floatOf(value);
                } while (value < value_5A02);
            }
        }
        else if (child_5382->field_5A0 > 0) {
            auto* object4 = as<Object_31>(advance(&self->fire, 16));
            s32 value2 = 0;
            do {
                auto* pointEffect_02 = object4->pointEffect_0.get();
                if (pointEffect_02) {
                    exe::PointEffect_StopChildren(pointEffect_02);
                    pointEffect_02->field_9 = 1;
                    auto* pointEffect_03 = object4->pointEffect_0.get();
                    if (pointEffect_03) {
                        letGo(pointEffect_03);
                        object4->pointEffect_0.address = 0;
                    }
                    object4->pointEffect_0.address = 0;
                }
                ++value2;
                object4 = advance(object4, 16);
            } while (value2 < self->field_538->field_5A0);
        }
    }
    Object_34* object5{};
    bool leave{};
    do {
        leave = false;
        if (self->isInMovie == 0 || self->field_96A == 0) {
            pointEffect4.field_0 = at<float>(&self->fire, 208);
            if (!(55.555557f > pointEffect4.field_0)) {
                const float x_9E8 = self->field_9E8;
                if (x_9E8 > 0.0f) {
                    pointEffect2.field_0 = x_9E8;
                }
                else {
                    pointEffect2.field_0 = -0.0f - x_9E8;
                }
                if (!(0.9f > pointEffect2.field_0) && self->dead == 0) break;
            }
            Object_34* object6 = pointer<Object_34>(part<s32>(self->fire.items_2, 2));
            checked::checkIteratorRange(addressOf(object6), self->fire.field_8.address);
            PointEffect* pointEffect_04{};
            PointEffect* pointEffect_05{};
            float x_0{};
            float x2{};
            s32 value_03{};
            for (;;) {
                auto* child_8 = self->fire.field_8.get();
                checked::checkIteratorRange(at<u32>(&self->fire, 4), addressOf(child_8));
                checked::checkIterator(addressOf(&self->fire) == addressOf(&self->fire));
                if (object6 == child_8) break;
                checked::checkIterator(addressOf(object6) < self->fire.field_8.address);
                if (object6->pointEffect_0) {
                    do {
                        checked::checkIterator(addressOf(object6) < self->fire.field_8.address);
                        exe::PointEffect_FindChildByType(object6->pointEffect_0, &pointEffect2, 3);
                        value_03 = bitsOf(pointEffect2.field_0);
                        if (value_03 != 0) {
                            pointEffect.field_0 = pointer<Object_35>(value_03)->field_1C->field_19C;
                            x_0 = pointEffect.field_0;
                            pointEffect2.field_4 = x_0 - 0.0f;
                            pointEffect2.field_4 = floatOf(bitsOf(pointEffect2.field_4) & 0x7FFFFFFFu);
                            if (x1 > pointEffect2.field_4) {
                                pointEffect.field_0 = 0.0f;
                            }
                            else {
                                x2 = !(0.0f > pointEffect.field_0) ? x_0 - x1 : x_0 + x1;
                                pointEffect.field_0 = x2;
                            }
                            local.field_C = value_03;
                            local.field_C = bitsOf(pointEffect.field_0);
                            callVirtual(pointer<void>(value_03), 5, {local.field_C});
                            if (pointEffect.field_0 != 0.0f) break;
                        }
                        checked::checkIterator(addressOf(object6) < self->fire.field_8.address);
                        pointEffect_04 = object6->pointEffect_0.get();
                        exe::PointEffect_StopChildren(pointEffect_04);
                        pointEffect_04->field_9 = 1;
                        checked::checkIterator(addressOf(object6) < self->fire.field_8.address);
                        pointEffect_05 = object6->pointEffect_0.get();
                        if (pointEffect_05) {
                            letGo(pointEffect_05);
                            object6->pointEffect_0.address = 0;
                        }
                        object6->pointEffect_0.address = 0;
                    } while (false);
                    const s32 value_04 = bitsOf(pointEffect2.field_0);
                    if (value_04 != 0) {
                        letGo(pointer<void>(value_04));
                        pointEffect2.field_0 = 0.0f;
                    }
                }
                checked::checkIterator(addressOf(object6) < self->fire.field_8.address);
                object6 = advance(object6, 16);
            }
            leave = true;
        }
    } while (false);
    if (!leave) {
        Object_34* object7 = pointer<Object_34>(part<s32>(self->fire.items_2, 2));
        checked::checkIteratorRange(addressOf(object7), self->fire.field_8.address);
        pointEffect4.field_4 = 0.0f;
        pointEffect2.field_0 = 0.0f;
        for (;;) {
            auto* child_82 = self->fire.field_8.get();
            checked::checkIteratorRange(at<u32>(&self->fire, 4), addressOf(child_82));
            checked::checkIteratorOwner(addressOf(&self->fire), addressOf(&self->fire));
            if (object7 == child_82) break;
            checked::checkIterator(addressOf(&self->fire) != 0);
            checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
            Object_14* object8 = pointer<Object_14>(object7->pointEffect_0 ? -1 : 0);
            if (!(addressOf(object8) & 0xE186ECu)) {
                const s32 poseIsFresh3 = self->poseIsFresh;
                local2.field_18 = 1.0f;
                local2.field_1C = 0.0f;
                local2.field_20 = 0.0f;
                local2.field_24 = 0.0f;
                local2.field_28 = 0.0f;
                local2.field_2C = 1.0f;
                local2.field_30 = 0.0f;
                local2.field_34 = 0.0f;
                local2.field_38 = 0.0f;
                local2.field_3C = 0.0f;
                local2.field_40 = 1.0f;
                local2.field_44 = 0.0f;
                local2.field_48 = 0.0f;
                local2.field_4C = 0.0f;
                local2.field_50 = 0.0f;
                local2.field_54 = 1.0f;
                if (poseIsFresh3 == 0) exe::EntityPose_RefreshWorld(self, object8);
                auto* object9 = &self->axisX;
                checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
                exe::Vector3f_TransformAffinePoint(&object7->field_4, &local2, object9);
                auto* child_5384 = self->field_538.get();
                local2.field_48 = local2.field_0;
                local2.field_4C = local2.field_4;
                local2.field_50 = local2.field_8;
                auto* child_564 = child_5384->field_564.get();
                const s32 value_19EC2 = g_E188A8->field_19EC;
                local.field_C = 0;
                local.field_8 = 0;
                local.field_4.address = addressOf(&local2.field_18);
                checked::checkIndexShift<4>(advance(child_5384, 0x560), bitsOf(pointEffect4.field_4));
                auto* p = as<Ref<Object_33>>(advance(child_5384->field_564.get(), s32(bitsOf(pointEffect2.field_0))));
                local.field_0.address = addressOf(child_564);
                local.field_0.address = 0;
                auto* p2 = (*p).get();
                if (p2) {
                    local.field_0.address = addressOf(p2);
                    hold(p2);
                }
                auto* fromMatrix3 = exe::PointEffect_CreateFromMatrix(&pointEffect4, value_19EC2, local.field_0, local.field_4, local.field_8, local.field_C);
                checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
                auto* fromMatrix32 = (*fromMatrix3).get();
                auto* pointEffect_06 = object7->pointEffect_0.get();
                if (pointEffect_06 != fromMatrix32) {
                    object7->pointEffect_0.address = addressOf(fromMatrix32);
                    hold(fromMatrix32);
                    if (pointEffect_06 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_06->field_4}) == 0) {
                        callVirtual(pointEffect_06, 0);
                    }
                }
                const s32 value_05 = bitsOf(pointEffect4.field_0);
                if (value_05 != 0) {
                    letGo(pointer<void>(value_05));
                    pointEffect4.field_0 = 0.0f;
                }
                checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
                if (object7->pointEffect_0) {
                    checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
                    object7->pointEffect_0->field_9 = 0;
                    checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
                    exe::PointEffect_FindChildByType(object7->pointEffect_0, &pointEffect3, 3);
                    s32 value_06 = bitsOf(pointEffect3.field_0);
                    if (value_06 != 0) {
                        local.field_C = value_06;
                        local.field_C = bitsOf(0.0f);
                        callVirtual(pointer<void>(value_06), 5, {local.field_C});
                        value_06 = bitsOf(pointEffect3.field_0);
                    }
                    if (value_06 != 0) {
                        letGo(pointer<void>(value_06));
                        pointEffect3.field_0 = 0.0f;
                    }
                }
            }
            else {
                checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
                exe::PointEffect_FindChildByType(object7->pointEffect_0, &pointEffect5, 3);
                const s32 value_07 = bitsOf(pointEffect5.field_0);
                if (value_07 == 0) {
                    checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
                    auto* pointEffect_07 = object7->pointEffect_0.get();
                    exe::PointEffect_StopChildren(pointEffect_07);
                    pointEffect_07->field_9 = 1;
                    checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
                    auto* pointEffect_08 = object7->pointEffect_0.get();
                    if (pointEffect_08) {
                        letGo(pointEffect_08);
                        object7->pointEffect_0.address = 0;
                    }
                    object7->pointEffect_0.address = 0;
                }
                else {
                    pointEffect.field_0 = pointer<Object_35>(value_07)->field_1C->field_19C;
                    const float x_02 = pointEffect.field_0;
                    pointEffect2.field_4 = x_02 - 0.5f;
                    pointEffect2.field_4 = floatOf(bitsOf(pointEffect2.field_4) & 0x7FFFFFFFu);
                    if (x1 > pointEffect2.field_4) {
                        pointEffect.field_0 = 0.5f;
                        local.field_C = value_07;
                        local.field_C = bitsOf(pointEffect.field_0);
                        callVirtual(pointer<void>(value_07), 5, {local.field_C});
                    }
                    else {
                        const float x3 = !(0.5f > pointEffect.field_0) ? x_02 - x1 : x_02 + x1;
                        pointEffect.field_0 = x3;
                        local.field_C = value_07;
                        local.field_C = bitsOf(pointEffect.field_0);
                        callVirtual(pointer<void>(value_07), 5, {local.field_C});
                    }
                }
                const s32 value_08 = bitsOf(pointEffect5.field_0);
                if (value_08 != 0) {
                    letGo(pointer<void>(value_08));
                    pointEffect5.field_0 = 0.0f;
                }
            }
            checked::checkIterator(addressOf(object7) < self->fire.field_8.address);
            pointEffect4.field_4 = floatOf(s32(bitsOf(pointEffect4.field_4)) + 1);
            object7 = advance(object7, 16);
            pointEffect2.field_0 = floatOf(s32(bitsOf(pointEffect2.field_0)) + 16);
        }
    }
    object5 = pointer<Object_34>(part<s32>(self->fire.items_2, 2));
    checked::checkIteratorRange(addressOf(object5), self->fire.field_8.address);
    Object_14* setWorldPoint{};
    for (;;) {
        auto* child_83 = self->fire.field_8.get();
        setWorldPoint = &self->fire;
        checked::checkIteratorRange(at<u32>(&self->fire, 4), addressOf(child_83));
        checked::checkIterator(addressOf(&self->fire) == addressOf(&self->fire));
        if (object5 == child_83) break;
        checked::checkIterator(addressOf(object5) < self->fire.field_8.address);
        if (object5->pointEffect_0) {
            Object_13* object10{};
            if (self->poseIsFresh == 0) {
                auto* parent = self->parent.get();
                if (parent) exe::EntityPose_RefreshWorld(parent, setWorldPoint);
                auto* parent2 = self->parent.get();
                Matrix* multiply4x4{};
                if (!parent2) {
                    multiply4x4 = &self->local;
                }
                else {
                    multiply4x4 = exe::Matrix_Multiply4x4(&self->local, &local2.field_18, &parent2->world);
                }
                object10 = &self->axisX;
                object10->field_0 = multiply4x4->row;
                object10->field_4 = multiply4x4->field_4;
                object10->field_8 = multiply4x4->field_8;
                object10->field_C = multiply4x4->w0;
                object10->field_10 = multiply4x4->up;
                object10->field_14 = multiply4x4->field_14;
                object10->field_18 = multiply4x4->field_18;
                object10->field_1C = multiply4x4->w1;
                object10->field_20 = multiply4x4->forward;
                object10->field_24 = multiply4x4->field_24;
                object10->field_28 = multiply4x4->field_28;
                object10->field_2C = multiply4x4->w2;
                object10->field_30 = multiply4x4->place;
                object10->field_34 = multiply4x4->field_34;
                object10->field_38 = multiply4x4->field_38;
                object10->field_3C = multiply4x4->one;
                self->poseIsFresh = 1;
                self->inverseIsFresh = 0;
            }
            else {
                object10 = &self->axisX;
            }
            checked::checkIterator(addressOf(object5) < self->fire.field_8.address);
            exe::Vector3f_TransformAffinePoint(&object5->field_4, &local2, object10);
            local2.field_C = local2.field_0;
            local2.field_10 = local2.field_4;
            local2.field_14 = local2.field_8;
            checked::checkIterator(addressOf(object5) < self->fire.field_8.address);
            exe::PointEffect_SetWorldPoint(object5->pointEffect_0, &local2.field_C);
        }
        checked::checkIterator(addressOf(object5) < self->fire.field_8.address);
        object5 = advance(object5, 16);
    }
    auto* object11 = as<Object_31>(advance(&self->fire, 16));
    s32 value3 = 4;
    for (;;) {
        if (object11->pointEffect_0) {
            Object_13* object12{};
            if (self->poseIsFresh == 0) {
                auto* parent3 = self->parent.get();
                if (parent3) exe::EntityPose_RefreshWorld(parent3, setWorldPoint);
                auto* parent4 = self->parent.get();
                Matrix* multiply4x42{};
                if (!parent4) {
                    multiply4x42 = &self->local;
                }
                else {
                    multiply4x42 = exe::Matrix_Multiply4x4(&self->local, &local2.field_58, &parent4->world);
                }
                object12 = &self->axisX;
                object12->field_0 = multiply4x42->row;
                object12->field_4 = multiply4x42->field_4;
                object12->field_8 = multiply4x42->field_8;
                object12->field_C = multiply4x42->w0;
                object12->field_10 = multiply4x42->up;
                object12->field_14 = multiply4x42->field_14;
                object12->field_18 = multiply4x42->field_18;
                object12->field_1C = multiply4x42->w1;
                object12->field_20 = multiply4x42->forward;
                object12->field_24 = multiply4x42->field_24;
                object12->field_28 = multiply4x42->field_28;
                object12->field_2C = multiply4x42->w2;
                object12->field_30 = multiply4x42->place;
                object12->field_34 = multiply4x42->field_34;
                object12->field_38 = multiply4x42->field_38;
                object12->field_3C = multiply4x42->one;
                self->poseIsFresh = 1;
                self->inverseIsFresh = 0;
            }
            else {
                object12 = &self->axisX;
            }
            exe::Vector3f_TransformAffinePoint(&object11->field_4, &local2.field_C, object12);
            auto* pointEffect_09 = object11->pointEffect_0.get();
            local2.field_0 = local2.field_C;
            local2.field_4 = local2.field_10;
            local2.field_8 = local2.field_14;
            setWorldPoint = exe::PointEffect_SetWorldPoint(pointEffect_09, &local2);
        }
        object11 = advance(object11, 16);
        const s32 value4 = value3 - 1;
        if (value3 == 1) return;
        value3 = value4;
    }
}

// 7C9170
// to polish: 2 places without a name
void PlaneEngineEffectVector_Reserve(PlaneEngineEffectVector* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 68);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 68;
        auto* planeEngineEffectRecord = as<PlaneEngineEffectRecord>(&new_->items_0[value]);
        if (planeEngineEffectRecord) exe::PlaneEngineEffectRecord_CopyConstruct(planeEngineEffectRecord, &self->field_0->items_0[value]);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        Object_40* object = pointer<Object_40>(at<s32>(child_0, j * 68));
        auto* p = as<s32>(child_0 + j);
        if (object) {
            letGo(object);
            *p = 0;
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 7C9290
// to polish: 3 places without a name
void PlaneEngineEffectVector_Resize(PlaneEngineEffectVector* self, s32 arg1) {
    if (arg1 > self->field_8) exe::PlaneEngineEffectVector_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 68;
        s32 value2 = arg1 - value_4;
        for (;;) {
            auto* object = as<Object_41>(&self->field_0->items_0[value]);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 1.0f;
                object->field_8 = 0.0f;
                object->field_C = 0.0f;
                object->field_10 = 0.0f;
                object->field_14 = 0.0f;
                object->field_18 = 1.0f;
                object->field_1C = 0.0f;
                object->field_20 = 0.0f;
                object->field_24 = 0.0f;
                object->field_28 = 0.0f;
                object->field_2C = 1.0f;
                object->field_30 = 0.0f;
                object->field_34 = 0.0f;
                object->field_38 = 0.0f;
                object->field_3C = 0.0f;
                object->field_40 = 1.0f;
            }
            value += 68;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        auto* child_0 = self->field_0.get();
        const s32 value4 = self->field_4 * 17;
        Object_42* object2 = pointer<Object_42>(at<s32>(child_0, value4 * 4));
        auto* p = as<s32>(advance(child_0, value4 * 4));
        if (object2) {
            letGo(object2);
            *p = 0;
        }
    }
    self->field_4 = arg1;
}

// ---- functions whose arguments come in registers
void enter_7BC4E0(Cpu& c) { enterPrivate(c, 0, [&] { return Plane_BindCrashEffect(incoming<Plane*>(c.ecx), incoming<Object_14*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::appendEffect), "auto_effects", "LiveEffectReferences_Append", GAME_MEMBER(LiveEffectReferences_Append)},
    {EXE_ROW(fn::effects::LeakManager_ResetForWreck), "auto_effects", "LeakManager_ResetForWreck", enter_74EC50},
    {EXE_ROW(fn::effects::fn_78D6C0), "auto_effects", "function_78D6C0", GAME_MEMBER(function_78D6C0)},
    {EXE_ROW(fn::effects::Plane_StartNamedEffect), "auto_effects", "Plane_StartNamedEffect", GAME_MEMBER(Plane_StartNamedEffect)},
    {EXE_ROW(fn::effects::Plane_QueryFailureEffectState), "auto_effects", "Plane_QueryFailureEffectState", GAME_MEMBER(Plane_QueryFailureEffectState)},
    {s32(game::exe::fn::hit::planeHitsWater), "auto_effects", "Plane_BindCrashEffect", enter_7BC4E0},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffectRecord_CopyConstruct), "auto_effects", "PlaneEngineEffectRecord_CopyConstruct", GAME_MEMBER(PlaneEngineEffectRecord_CopyConstruct)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffect_Construct), "auto_effects", "PlaneEngineEffect_Construct", GAME_MEMBER(PlaneEngineEffect_Construct)},
    {EXE_ROW(fn::other::BSP_EffectVector_Construct_00D05AB8), "auto_effects", "EffectVector_Construct", GAME_MEMBER(EffectVector_Construct)},
    {EXE_ROW(fn::planes::stepEngineEffects), "auto_effects", "Plane_UpdateEngineEffects", GAME_MEMBER(Plane_UpdateEngineEffects)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffectVector_Reserve), "auto_effects", "PlaneEngineEffectVector_Reserve", GAME_MEMBER(PlaneEngineEffectVector_Reserve)},
    {EXE_ROW(fn::planes::BSP_PlaneEngineEffectVector_Resize), "auto_effects", "PlaneEngineEffectVector_Resize", GAME_MEMBER(PlaneEngineEffectVector_Resize)},
};
extern "C" const x32::Fn k3a_0074D780 = GAME_MEMBER(LiveEffectReferences_Append); extern "C" void k3_0074D780(x32::Cpu& c) { k3a_0074D780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078D6C0 = GAME_MEMBER(function_78D6C0); extern "C" void k3_0078D6C0(x32::Cpu& c) { k3a_0078D6C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C34B0 = GAME_MEMBER(PlaneEngineEffectRecord_CopyConstruct); extern "C" void k3_007C34B0(x32::Cpu& c) { k3a_007C34B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C4470 = GAME_MEMBER(EffectVector_Construct); extern "C" void k3_007C4470(x32::Cpu& c) { k3a_007C4470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C9170 = GAME_MEMBER(PlaneEngineEffectVector_Reserve); extern "C" void k3_007C9170(x32::Cpu& c) { k3a_007C9170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C9290 = GAME_MEMBER(PlaneEngineEffectVector_Resize); extern "C" void k3_007C9290(x32::Cpu& c) { k3a_007C9290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007BC4E0 = &::game::xeffects74d780e::enter_7BC4E0; extern "C" void k3_007BC4E0(x32::Cpu& c) { k3a_007BC4E0(c); }   // K3 direct target (batch 6: adapter of this module)
