// xcamera_and_input7a6b90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input7a6b90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input7a6b90e {
namespace {
// 7A6B90
void MovCam_SetHandModeDeck(MovCam* self, Object_5* object, s32 arg2) {
    self->field_384 = 2;
    exe::MovCam_SetTarget(self, object);
    self->field_388 = arg2;
    exe::MovCam_EnterMode(self, 0);
}

// 7A6BC0
void MovCam_SetHandModeOverview(MovCam* self, Object_5* object, s32 arg2, float x3, String* string, LuaVariantVector* luaVariantVector) {
    const s32 length2 = string->length;
    if (length2 != 0) {
        auto* string2 = &self->field_49C;
        if (string2 != string) {
            exe::NativeString_Resize(string2, length2, 1);
            if (string->length != 0) std::memcpy(string2->characters.get(), string->characters.get(), u32(string2->length));
        }
        auto* luaVariantVector_4AC = self->luaVariantVector_4AC.get();
        if (luaVariantVector_4AC) {
            exe::LuaVariantVector_Resize(luaVariantVector_4AC, 0);
            exe::free(luaVariantVector_4AC->data);
            exe::free_BF65AC(luaVariantVector_4AC);
            self->luaVariantVector_4AC.address = 0;
        }
        self->luaVariantVector_4AC.address = addressOf(luaVariantVector);
    }
    self->field_384 = 3;
    exe::MovCam_SetTarget(self, object);
    exe::MovCam_EnterMode(self, arg2);
    if (u8(arg2) != 0 || !(x3 > 0.0f)) return;
    u32 local[3]{};
    auto* resolve = exe::CameraRef_Resolve(&self->field_3F0, local, 1);
    Vector3 vector3{};
    vector3.field_0 = resolve->x - self->field_394;
    vector3.field_4 = resolve->y - self->field_398;
    vector3.field_8 = resolve->z - self->field_39C;
    const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
    exe::MovCam_SetLinearSpeedLimit(self->movCam_4D0, lengthFloatThreshold / x3);
}

// 7A6CD0
void MovCam_SetRefPos(MovCam* self, Object_5* object, s32 arg2, s32 arg3, float x4, String* string, LuaVariantVector* luaVariantVector) {
    const s32 length2 = string->length;
    if (length2 != 0) {
        auto* string2 = &self->field_49C;
        if (string2 != string) {
            exe::NativeString_Resize(string2, length2, 1);
            if (string->length != 0) std::memcpy(string2->characters.get(), string->characters.get(), u32(string2->length));
        }
        auto* luaVariantVector_4AC = self->luaVariantVector_4AC.get();
        if (luaVariantVector_4AC) {
            exe::LuaVariantVector_Resize(luaVariantVector_4AC, 0);
            exe::free(luaVariantVector_4AC->data);
            exe::free_BF65AC(luaVariantVector_4AC);
            self->luaVariantVector_4AC.address = 0;
        }
        self->luaVariantVector_4AC.address = addressOf(luaVariantVector);
    }
    self->field_384 = 4;
    exe::MovCam_SetTarget(self, object);
    CameraRef cameraRef{};
    auto* constructPoint = exe::CameraRef_ConstructPoint(&cameraRef, object, arg2);
    auto* cameraRef2 = &self->field_3F0;
    cameraRef2->entity = constructPoint->field_14;
    cameraRef2->offset = constructPoint->field_18;
    cameraRef2->field_1C = constructPoint->field_1C;
    cameraRef2->field_20 = constructPoint->field_20;
    const s32 entity = cameraRef2->entity;
    cameraRef2->field_24 = bitsOf(constructPoint->field_24);
    if (entity != 0) exe::Observer_RegisterPair(entity, cameraRef2);
    exe::CallbackOwner_Destroy(&cameraRef);
    exe::MovCam_EnterMode(self, arg3);
    if (u8(arg3) != 0 || !(x4 > 0.0f)) return;
    u32 local[3]{};
    auto* resolve = exe::CameraRef_Resolve(cameraRef2, local, 1);
    Vector3 vector3{};
    vector3.field_0 = resolve->x - self->field_394;
    vector3.field_4 = resolve->y - self->field_398;
    vector3.field_8 = resolve->z - self->field_39C;
    const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
    exe::MovCam_SetLinearSpeedLimit(self->movCam_4D0, lengthFloatThreshold / x4);
}

// 7A7070
void MovCam_SetRefPosRadius(MovCam* self, Object_5* object, float x2, s32 arg3, float x4, String* string, LuaVariantVector* luaVariantVector) {
    const s32 length2 = string->length;
    if (length2 != 0) {
        auto* string2 = &self->field_49C;
        if (string2 != string) {
            exe::NativeString_Resize(string2, length2, 1);
            if (string->length != 0) std::memcpy(string2->characters.get(), string->characters.get(), u32(string2->length));
        }
        auto* luaVariantVector_4AC = self->luaVariantVector_4AC.get();
        if (luaVariantVector_4AC) {
            exe::LuaVariantVector_Resize(luaVariantVector_4AC, 0);
            exe::free(luaVariantVector_4AC->data);
            exe::free_BF65AC(luaVariantVector_4AC);
            self->luaVariantVector_4AC.address = 0;
        }
        self->luaVariantVector_4AC.address = addressOf(luaVariantVector);
    }
    self->field_384 = 4;
    exe::MovCam_SetTarget(self, object);
    CameraRef cameraRef{};
    auto* constructRadius = exe::CameraRef_ConstructRadius(&cameraRef, object, x2);
    auto* cameraRef2 = &self->field_3F0;
    cameraRef2->entity = constructRadius->field_14;
    cameraRef2->offset = constructRadius->field_18;
    cameraRef2->field_1C = constructRadius->field_1C;
    cameraRef2->field_20 = constructRadius->field_20;
    const s32 entity = cameraRef2->entity;
    cameraRef2->field_24 = bitsOf(constructRadius->field_24);
    if (entity != 0) exe::Observer_RegisterPair(entity, cameraRef2);
    exe::CallbackOwner_Destroy(&cameraRef);
    exe::MovCam_EnterMode(self, arg3);
    if (u8(arg3) != 0 || !(x4 > 0.0f)) return;
    u32 local[3]{};
    auto* resolve = exe::CameraRef_Resolve(cameraRef2, local, 1);
    Vector3 vector3{};
    vector3.field_0 = resolve->x - self->field_394;
    vector3.field_4 = resolve->y - self->field_398;
    vector3.field_8 = resolve->z - self->field_39C;
    const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
    exe::MovCam_SetLinearSpeedLimit(self->movCam_4D0, lengthFloatThreshold / x4);
}

// 7A7200
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_7A7200(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg8 = memory<u32>(entry + 0x20), &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18), &arg5 = memory<u32>(entry + 0x14);
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word20 = ebx;
    word24 = ebp;
    word28 = esi;
    esi = ecx;
    word1C = esi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_MovCam_ClearPathRecords, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x11);  // MovCam_ClearPathRecords
    ecx = arg3;
    ebp = arg2;
    eax = ecx;
    eax -= ebp;
    edx = u32(s32(eax) >> 31);
    eax ^= edx;
    eax -= edx;
    edx = 0;
    eax += 1;
    setLow(edx, (s32(ecx) >= s32(ebp)) ? 1 : 0);
    ebx = 0;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    word18 = eax;
    arg3 = ebx;
    edx = edx + edx - 1;
    arg2 = edx;
    if (less || zero) goto at7A74BE;
    word2C = edi;
    goto at7A7254;
at7A7250:
    ebx = arg3;
at7A7254:
    { const u8 left = part<u8>(arg5, 0), right = 0, result = u8(left - right); zero = result == 0; }
    edi = ebx * 4;
    if (!zero) goto at7A7268;
    ebx += 2;
    edi += 8;
at7A7268:
    ecx = memory<u32>(esi + 0x47C);
    edx = esi + 0x478;
    esi = 0;
    if (ecx != esi) goto at7A727E;
    eax = 0;
    goto at7A7286;
at7A727E:
    eax = memory<u32>(edx + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
at7A7286:
    ecx = ebx + 1;
    if (eax >= ecx) goto at7A7296;
    word30 = esi;
    word34 = ecx;
    ecx = edx;
    enter(c, entry - 0x34, game::exe::fn::other::fn_79EB10, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x96);
at7A7296:
    word30 = 0x4Cu;
    enter(c, entry - 0x30, game::exe::fn::crt::newMemory, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x9D);  // operator_new_00bf681b
    if (eax == esi) goto at7A7304;
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D04678); x1 = {}; x1.u[0] = bits; }
    memory<u32>(eax + 4) = esi;
    memory<u32>(eax + 8) = esi;
    memory<u32>(eax + 0xC) = esi;
    memory<u32>(eax + 0x14) = esi;
    memory<u8>(eax + 0x10) = u8(0);
    memory<u32>(eax) = game::exe::var::rdata::movCamReceivePathPointsVtable;
    memory<u32>(eax + 0x18) = x0.u[0];
    memory<u32>(eax + 0x1C) = x0.u[0];
    memory<u32>(eax + 0x20) = x0.u[0];
    memory<u32>(eax + 0x24) = esi;
    memory<u32>(eax + 0x28) = x0.u[0];
    memory<u32>(eax + 0x2C) = x0.u[0];
    memory<u32>(eax + 0x30) = x0.u[0];
    memory<u32>(eax + 0x34) = x0.u[0];
    memory<u32>(eax + 0x38) = x0.u[0];
    memory<u32>(eax + 0x48) = esi;
    memory<u32>(eax + 0x40) = x1.u[0];
    memory<u32>(eax + 0x3C) = x1.u[0];
    memory<u32>(eax + 0x44) = x0.u[0];
    esi = eax;
at7A7304:
    eax = word1C;
    ecx = memory<u32>(eax + 0x47C);
    eax += 0x478u;
    if (ecx == 0) goto at7A7323;
    eax = memory<u32>(eax + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at7A7328;
at7A7323:
    enter(c, entry - 0x2C, game::exe::fn::crt::invalidParameter, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x128);  // LIBCRT_unmatched_00bf6713
at7A7328:
    eax = word1C;
    eax += 0x478u;
    eax = memory<u32>(eax + 4);
    memory<u32>(edi + eax) = esi;
    edi = arg1;
    ecx = edi;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_PathObject_GetEntity, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x142);  // PathObject_GetEntity
    ecx = memory<u32>(eax + 0x3C);
    word30 = ebp;
    edx = entry - 0xC;
    memory<u32>(esi + 0x14) = ecx;
    word34 = edx;
    ecx = edi;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_ScenePath_PointToWorldCached, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x155);  // ScenePath_PointToWorldCached
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x18) = float(fpu.pop());
    ecx = edi;
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x20) = float(fpu.pop());
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_PathObject_GetEntity, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x16D);  // PathObject_GetEntity
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x5C);
    word30 = 0x4Au;
    enter(c, entry - 0x30, eax, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x178);
    if (u8(eax) == 0) goto at7A7499;
    ecx = edi;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_PathObject_GetEntity, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x187);  // PathObject_GetEntity
    edi = eax + 0x1E4;
    word30 = ebp;
    ecx = edi;
    enter(c, entry - 0x30, game::exe::fn::camera_and_input::fn_7AD070, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x195);
    fpu.push(memory<float>(eax + 0x3C));
    word30 = ebp;
    memory<float>(esi + 0x3C) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x30, game::exe::fn::camera_and_input::fn_7AD070, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x1A3);
    fpu.push(memory<float>(eax + 0x40));
    word30 = ebp;
    memory<float>(esi + 0x40) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x30, game::exe::fn::camera_and_input::fn_7AD070, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x1B1);
    fpu.push(memory<float>(eax + 0x44));
    word30 = ebp;
    memory<float>(esi + 0x44) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0x30, game::exe::fn::camera_and_input::fn_7AD070, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x1BF);
    eax = memory<u32>(eax + 0x20);
    if (eax == 0) goto at7A7499;
    if (eax != 1) goto at7A73E5;
    word30 = ebp;
    ecx = edi;
    memory<u32>(esi + 0x48) = eax;
    enter(c, entry - 0x30, game::exe::fn::camera_and_input::fn_7AD070, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x1DA);
    ecx = memory<u32>(eax + 0x24);
    memory<u32>(esi + 0x24) = ecx;
    goto at7A74A0;
at7A73E5:
    if (eax != 2) goto at7A741B;
    word30 = ebp;
    ecx = edi;
    memory<u32>(esi + 0x48) = eax;
    enter(c, entry - 0x30, game::exe::fn::camera_and_input::fn_7AD070, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x1F5);
    { const u32 bits = memory<u32>(eax + 0x28); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x2C); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x30); x2 = {}; x2.u[0] = bits; }
    eax += 0x28u;
    memory<u32>(esi + 0x28) = x0.u[0];
    memory<u32>(esi + 0x2C) = x1.u[0];
    memory<u32>(esi + 0x30) = x2.u[0];
    goto at7A74A0;
at7A741B:
    if (eax != 3) goto at7A744E;
    word30 = ebp;
    ecx = edi;
    memory<u32>(esi + 0x48) = eax;
    enter(c, entry - 0x30, game::exe::fn::camera_and_input::fn_7AD070, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x22B);
    { const u32 bits = memory<u32>(eax + 0x28); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x2C); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x30); x2 = {}; x2.u[0] = bits; }
    eax += 0x28u;
    memory<u32>(esi + 0x28) = x0.u[0];
    memory<u32>(esi + 0x2C) = x1.u[0];
    memory<u32>(esi + 0x30) = x2.u[0];
    goto at7A74A0;
at7A744E:
    if (eax != 4) goto at7A7477;
    word30 = ebp;
    ecx = edi;
    memory<u32>(esi + 0x48) = eax;
    enter(c, entry - 0x30, game::exe::fn::camera_and_input::fn_7AD070, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x25E);
    { const u32 bits = memory<u32>(eax + 0x34); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(eax + 0x38); x1 = {}; x1.u[0] = bits; }
    eax += 0x34u;
    memory<u32>(esi + 0x34) = x0.u[0];
    memory<u32>(esi + 0x38) = x1.u[0];
    goto at7A74A0;
at7A7477:
    if (eax != 5) goto at7A74A0;
    word30 = ebp;
    edx = entry - 0x14;
    word34 = edx;
    ecx = edi;
    memory<u32>(esi + 0x48) = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_MovCam_GetPathPointPair, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x28C);  // MovCam_GetPathPointPair
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x38) = float(fpu.pop());
    goto at7A74A0;
at7A7499:
    memory<u32>(esi + 0x48) = 0;
at7A74A0:
    eax = arg3;
    ebp += arg2;
    esi = word1C;
    eax += 1;
    { const u32 left = eax, right = word18, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    arg3 = eax;
    if (less) goto at7A7250;
    edi = word2C;
at7A74BE:
    eax = arg8;
    fpu.push(part<float>(arg6, 0));
    ecx = arg7;
    edx = arg5;
    word2C = eax;
    word30 = ecx;
    word34 = ecx;
    part<float>(word34, 0) = float(fpu.pop());
    word38 = edx;
    fpu.push(part<float>(arg4, 0));
    word3C = ecx;
    ecx = esi;
    part<float>(word3C, 0) = float(fpu.pop());
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_MovCam_BeginPathWalk, game::exe::fn::camera_and_input::MovCam_SetPathWalk + 0x2E4);  // MovCam_BeginPathWalk
    esi = word28;
    ebp = word24;
    ebx = word20;
    c.esp = entry + 0x24; return;
}


constexpr s32 kMostPathPoints = 1000;
// memreview: {[1] = ..., [3] = ...}: the walk goes over every place, so the empty ones are taken out; before the script's points stand `first` places that the walk fills itself. false: no point at all
bool closePathGaps(MovCam* self, u32 first) {
    const u32 begin = addressOf(self->field_478.field_4.get()), end = u32(self->field_478.field_8);
    u32 to = begin + first * 4;
    if (begin == 0 || end <= to) return false;
    for (u32 from = to; from < end; from += 4) if (x32::m32(from) != 0) { x32::m32(to) = x32::m32(from); to += 4; }
    if (to != end) x32::glog("camera: a path with gaps between its points");
    self->field_478.field_8 = to;
    return to != begin + first * 4;
}

// 7A74F0
// to polish: 35 places without a name
void MovCam_SetPathWalkPointProperty(MovCam* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    struct { LuaObject part; u8 rest[84]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    luaObject.accuracy10percentRange.address = addressOf(self);
    exe::MovCam_ClearPathRecords(self);
    exe::LuaObject_Construct(advance(&luaObject, 76));
    exe::LuaObject_Construct(advance(&luaObject, 52));
    exe::LuaObject_IterateFirst(&luaObject2, advance(&luaObject, 76), advance(&luaObject, 52));
    if (!exe::LuaObject_IsUnbound(advance(&luaObject, 76))) {
        bool isUnbound{};
        do {
            s32 value = exe::LuaObject_GetInteger(advance(&luaObject, 76)) - 1;
            if (value < 0 || value >= kMostPathPoints) {
                x32::glog("camera: a path has points 1 to %d, no %d", kMostPathPoints, value + 1);
                exe::LuaObject_IterateNext(&luaObject2, advance(&luaObject, 76), advance(&luaObject, 52));
                isUnbound = exe::LuaObject_IsUnbound(advance(&luaObject, 76));
                self = luaObject.accuracy10percentRange.get();
                continue;
            }
            if (part<u8>(luaObject2.accuracy50percentRange, 0) == 0) value += 2;
            auto* child_4 = self->field_478.field_4.get();
            auto* object = &self->field_478;
            const u32 value2 = child_4 ? u32(object->field_8 - s32(addressOf(child_4)) >> 2) : 0u;
            const u32 value3 = value + 1;
            if (value2 < value3) exe::function_79EB10(object, value3, 0);
            auto* allocate2 = as<CameraRef>(allocate(76u));
            if (!allocate2) {
                allocate2 = nullptr;
            }
            else {
                allocate2->callbacks = 0;
                allocate2->field_8 = 0;
                allocate2->field_C = 0;
                allocate2->entity = 0;
                allocate2->field_10 = 0;
                allocate2->vtable = kTable_MovCam;
                allocate2->offset = 0.0f;
                allocate2->field_1C = 0.0f;
                allocate2->field_20 = 0.0f;
                allocate2->field_24 = 0;
                allocate2->field_28 = 0.0f;
                allocate2->field_2C = 0.0f;
                allocate2->field_30 = 0.0f;
                allocate2->field_34 = 0.0f;
                allocate2->field_38 = 0.0f;
                allocate2->field_48 = 0;
                allocate2->field_40 = 0.33333334f;
                allocate2->field_3C = 0.33333334f;
                allocate2->field_44 = 0.0f;
            }
            checked::checkIndex<4>(object, value);
            at<u32>(object->field_4, s32(u32(value) << 2)) = addressOf(allocate2);
            exe::LuaObject_GetByName(advance(&luaObject, 52), &luaObject, kText_parent);
            if (exe::LuaObject_IsNil(&luaObject) == 0) {
                const s32 fromLuaTable = exe::ObjectHandle_FromLuaTable(&luaObject);
                const s32 entity = allocate2->entity;
                if (entity != 0 && entity != fromLuaTable && entity != allocate2->field_24) exe::Observer_UnregisterPair(entity, allocate2);
                allocate2->entity = fromLuaTable;
                if (fromLuaTable != 0 && fromLuaTable != allocate2->field_24) exe::Observer_RegisterPair(fromLuaTable, allocate2);
            }
            exe::LuaObject_Destruct(advance(&luaObject, 116), exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(advance(&luaObject, 52), advance(&luaObject, 116), kText_pos)));
            auto* byName = exe::LuaObject_GetByName(&luaObject, &luaObject.accuracy60percentRange, s32(game::exe::var::rdata::rdata_CFD718));
            auto* byName2 = exe::LuaObject_GetByName(&luaObject, advance(&luaObject, 96), s32(game::exe::var::rdata::rdata_D045F8));
            luaObject.field_48 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject, advance(&luaObject, 116), s32(game::exe::var::rdata::rdata_CEB488)));
            luaObject.owned = exe::LuaObject_GetNumber(byName2);
            luaObject.accuracy50percentRange = exe::LuaObject_GetNumber(byName);
            allocate2->offset = luaObject.field_48;
            allocate2->field_1C = luaObject.owned;
            allocate2->field_20 = luaObject.accuracy50percentRange;
            exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, exe::LuaObject_Destruct(advance(&luaObject, 96), exe::LuaObject_Destruct(advance(&luaObject, 116), 0)));
            allocate2->field_48 = 0;
            exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(advance(&luaObject, 52), &luaObject.accuracy60percentRange, kText_rotRefEntity)));
            if (exe::LuaObject_IsNil(&luaObject) == 0) {
                const s32 fromLuaTable2 = exe::ObjectHandle_FromLuaTable(&luaObject);
                const s32 value_24 = allocate2->field_24;
                if (value_24 != 0 && value_24 != fromLuaTable2 && value_24 != allocate2->entity) {
                    exe::Observer_UnregisterPair(value_24, allocate2);
                }
                allocate2->field_24 = fromLuaTable2;
                if (fromLuaTable2 != 0 && fromLuaTable2 != allocate2->entity) exe::Observer_RegisterPair(fromLuaTable2, allocate2);
                allocate2->field_48 = 1;
            }
            exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(advance(&luaObject, 52), &luaObject.accuracy60percentRange, kText_rotRefPosW)));
            if (exe::LuaObject_IsNil(&luaObject) == 0) {
                auto* vector3 = exe::LuaObject_ReadVector3(advance(&luaObject, 148), &luaObject);
                allocate2->field_28 = vector3->x;
                allocate2->field_2C = vector3->y;
                allocate2->field_30 = vector3->z;
                allocate2->field_48 = 2;
            }
            exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(advance(&luaObject, 52), &luaObject.accuracy60percentRange, kText_rotRefPosL)));
            if (exe::LuaObject_IsNil(&luaObject) == 0) {
                auto* vector32 = exe::LuaObject_ReadVector3(advance(&luaObject, 136), &luaObject);
                allocate2->field_28 = vector32->x;
                allocate2->field_2C = vector32->y;
                allocate2->field_30 = vector32->z;
                allocate2->field_48 = 3;
            }
            exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(advance(&luaObject, 52), &luaObject.accuracy60percentRange, kText_rotRefRotW)));
            if (exe::LuaObject_IsNil(&luaObject) == 0) {
                auto* byName3 = exe::LuaObject_GetByName(&luaObject, advance(&luaObject, 96), s32(game::exe::var::rdata::rdata_D045F8));
                luaObject.accuracy50percentRange = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject, &luaObject.accuracy60percentRange, s32(game::exe::var::rdata::rdata_CEB488)));
                luaObject.owned = exe::LuaObject_GetNumber(byName3);
                allocate2->field_34 = luaObject.accuracy50percentRange;
                allocate2->field_38 = luaObject.owned;
                exe::LuaObject_Destruct(advance(&luaObject, 96), exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, 0));
                allocate2->field_48 = 4;
            }
            exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(advance(&luaObject, 52), &luaObject.accuracy60percentRange, kText_rotRefRotL)));
            if (exe::LuaObject_IsNil(&luaObject) == 0) {
                auto* byName4 = exe::LuaObject_GetByName(&luaObject, advance(&luaObject, 96), s32(game::exe::var::rdata::rdata_D045F8));
                luaObject.accuracy50percentRange = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject, &luaObject.accuracy60percentRange, s32(game::exe::var::rdata::rdata_CEB488)));
                luaObject.owned = exe::LuaObject_GetNumber(byName4);
                allocate2->field_34 = luaObject.accuracy50percentRange;
                allocate2->field_38 = luaObject.owned;
                exe::LuaObject_Destruct(advance(&luaObject, 96), exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, 0));
                allocate2->field_48 = 5;
            }
            exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(advance(&luaObject, 52), &luaObject.accuracy60percentRange, kText_sustainBefore)));
            if (exe::LuaObject_IsNil(&luaObject) == 0) allocate2->field_3C = exe::LuaObject_GetNumber(&luaObject);
            exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(advance(&luaObject, 52), &luaObject.accuracy60percentRange, kText_sustainAfter)));
            if (exe::LuaObject_IsNil(&luaObject) == 0) allocate2->field_40 = exe::LuaObject_GetNumber(&luaObject);
            exe::LuaObject_Destruct(&luaObject.accuracy60percentRange, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByName(advance(&luaObject, 52), &luaObject.accuracy60percentRange, kText_speed)));
            const bool isNil = exe::LuaObject_IsNil(&luaObject);
            if (!isNil) allocate2->field_44 = exe::LuaObject_GetNumber(&luaObject);
            exe::LuaObject_Destruct(&luaObject, isNil);
            exe::LuaObject_IterateNext(&luaObject2, advance(&luaObject, 76), advance(&luaObject, 52));
            isUnbound = exe::LuaObject_IsUnbound(advance(&luaObject, 76));
            self = luaObject.accuracy10percentRange.get();
        } while (!isUnbound);
    }
    if (!closePathGaps(self, part<u8>(luaObject2.accuracy50percentRange, 0) == 0 ? 2 : 0)) {
        x32::glog("camera: a path without a point, the camera is free");
        self->field_384 = 0;
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(advance(&luaObject, 76), exe::LuaObject_Destruct(advance(&luaObject, 52), 0)));
        return;
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(advance(&luaObject, 76), exe::LuaObject_Destruct(advance(&luaObject, 52), exe::MovCam_BeginPathWalk(self, luaObject2.owned, luaObject2.accuracy50percentRange, luaObject2.accuracy60percentRange, luaObject2.accuracy70percentRange, luaObject2.accuracy80percentRange))));
}

// 7A7DE0
void MovCam_SetViktorMode(MovCam* self, Object_5* object, s32 arg2, float x3, float x4, s32 arg5, float x6, String* string, LuaVariantVector* luaVariantVector) {
    const s32 length2 = string->length;
    if (length2 != 0) {
        auto* string2 = &self->field_49C;
        if (string2 != string) {
            exe::NativeString_Resize(string2, length2, 1);
            if (string->length != 0) std::memcpy(string2->characters.get(), string->characters.get(), u32(string2->length));
        }
        auto* luaVariantVector_4AC = self->luaVariantVector_4AC.get();
        if (luaVariantVector_4AC) {
            exe::LuaVariantVector_Resize(luaVariantVector_4AC, 0);
            exe::free(luaVariantVector_4AC->data);
            exe::free_BF65AC(luaVariantVector_4AC);
            self->luaVariantVector_4AC.address = 0;
        }
        self->luaVariantVector_4AC.address = addressOf(luaVariantVector);
    }
    self->field_488 = x3;
    self->field_48C = x4;
    self->field_384 = 0;
    exe::MovCam_SetTarget(self, 0);
    exe::MovCam_SetLookTarget(self, arg2, 0);
    exe::MovCam_SetTarget(self, object);
    self->field_384 = 6;
    exe::MovCam_EnterMode(self, arg5);
    if (u8(arg5) != 0 || !(x6 > 0.0f)) return;
    u32 local[3]{};
    auto* resolve = exe::CameraRef_Resolve(&self->field_3F0, local, 1);
    Vector3 vector3{};
    vector3.field_0 = resolve->x - self->field_394;
    vector3.field_4 = resolve->y - self->field_398;
    vector3.field_8 = resolve->z - self->field_39C;
    const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
    exe::MovCam_SetLinearSpeedLimit(self->movCam_4D0, lengthFloatThreshold / x6);
}

// 7A84D0
// to polish: block left with break, long
void MovCam_CycleTarget(MovCam* self, s32 value) {
    Object_17* object_17{};
    Object_5* child_38C{};
    do {
        child_38C = self->field_38C.get();
        if (!child_38C) {
            do {
                object_17 = g_E188A8.get();
                auto* child_18CC = as<Object_19>(object_17->items_18CC[object_17->field_18EC].get());
                Object_20* child_4{};
                if (child_18CC->field_30->field_DD8.field_0 <= s32(addressOf(child_38C))) {
                    if (child_18CC->field_30->field_DE4.field_0 <= 0) {
                        if (child_18CC->field_30->field_DF0.field_0 <= 0) break;
                        child_4 = child_18CC->field_30->field_DF0.field_4.get();
                    }
                    else {
                        child_4 = child_18CC->field_30->field_DE4.field_4.get();
                    }
                }
                else {
                    child_4 = child_18CC->field_30->field_DD8.field_4.get();
                }
                child_38C = child_4->field_8->field_4.get();
            } while (false);
            if (!child_38C) break;
            if (callVirtual<bool>(child_38C, 23, {5})) {
                exe::MovCam_SetTarget(self, child_38C);
                return;
            }
        }
        object_17 = g_E188A8.get();
    } while (false);
    const s32 value_18EC = object_17->field_18EC;
    auto* child_18CC2 = as<Object_19>(object_17->items_18CC[value_18EC].get());
    auto* p = as<Ref<Object_18>>(advance(object_17, value_18EC * 4 + 6348));
    const s32 value_0 = child_18CC2->field_30->field_DD8.field_0;
    const s32 value2 = child_18CC2->field_30->field_DE4.field_0 + value_0;
    const s32 value3 = child_18CC2->field_30->field_DF0.field_0 + value2;
    if (value3 > 0) {
        s32 ownContactIndexOf = exe::Recon_OwnContactIndexOf((*p)->recon_30, child_38C);
        if (ownContactIndexOf == -1) ownContactIndexOf = exe::Recon_EnemyContactIndexOf((*p)->recon_30, child_38C) + value_0;
        s32 value4{};
        if (ownContactIndexOf == value_0 - 1) {
            ownContactIndexOf = exe::Recon_NeutralContactIndexOf((*p)->recon_30, child_38C) + value2;
            value4 = 0;
        }
        else {
            value4 = 0;
        }
        Object_20* child_42{};
        Object_25* object2{};
        for (;;) {
            const s32 value5 = u8(value) != 0 && self->field_518 != 0 ? -1 : 1;
            ownContactIndexOf += value5;
            if (ownContactIndexOf < value3) {
                if (ownContactIndexOf < 0) ownContactIndexOf = value3 - 1;
            }
            else {
                ownContactIndexOf = 0;
            }
            bool leave = false;
            if (ownContactIndexOf < value_0) {
                auto* object = as<Object_22>(advance(object_17->items_18CC[object_17->field_18EC]->recon_30.get(), 3544));
                if (ownContactIndexOf < 0 || ownContactIndexOf >= object->field_0) {
                    object2 = nullptr;
                    leave = true;
                }
                else {
                    child_42 = object->field_4.get();
                    if (!child_42) {
                        object2 = nullptr;
                        leave = true;
                    }
                    else {
                        s32 value6 = 0;
                        bool leave2 = false;
                        do {
                            if (ownContactIndexOf == value6) {
                                leave2 = true;
                                break;
                            }
                            child_42 = child_42->field_4.get();
                            ++value6;
                        } while (child_42);
                        if (!leave2) {
                            object2 = nullptr;
                            leave = true;
                        }
                    }
                }
            }
            else {
                const s32 value_18EC2 = object_17->field_18EC;
                if (ownContactIndexOf >= value2) {
                    const s32 value7 = ownContactIndexOf - value2;
                    auto* object3 = as<Object_24>(advance(object_17->items_18CC[value_18EC2]->recon_30.get(), 3568));
                    if (value7 < 0 || value7 >= object3->field_0) {
                        object2 = nullptr;
                        leave = true;
                    }
                    else {
                        child_42 = object3->field_4.get();
                        if (!child_42) {
                            object2 = nullptr;
                            leave = true;
                        }
                        else {
                            s32 value8 = 0;
                            bool leave3 = false;
                            do {
                                if (value7 == value8) {
                                    leave3 = true;
                                    break;
                                }
                                child_42 = child_42->field_4.get();
                                ++value8;
                            } while (child_42);
                            if (!leave3) {
                                object2 = nullptr;
                                leave = true;
                            }
                        }
                    }
                }
                else {
                    const s32 value9 = ownContactIndexOf - value_0;
                    auto* object4 = as<Object_23>(advance(object_17->items_18CC[value_18EC2]->recon_30.get(), 3556));
                    if (value9 < 0 || value9 >= object4->field_0) {
                        object2 = nullptr;
                        leave = true;
                    }
                    else {
                        child_42 = object4->field_4.get();
                        if (!child_42) {
                            object2 = nullptr;
                            leave = true;
                        }
                        else {
                            s32 value10 = 0;
                            bool leave4 = false;
                            do {
                                if (value9 == value10) {
                                    leave4 = true;
                                    break;
                                }
                                child_42 = child_42->field_4.get();
                                ++value10;
                            } while (child_42);
                            if (!leave4) {
                                object2 = nullptr;
                                leave = true;
                            }
                        }
                    }
                }
            }
            if (!leave) object2 = !child_42 ? nullptr : child_42->field_8.get();
            child_38C = object2->field_4.get();
            if (callVirtual<bool>(child_38C, 23, {5})) break;
            const s32 value11 = value4 + 1;
            if (value4 >= value3) break;
            object_17 = g_E188A8.get();
            value4 = value11;
        }
    }
    if (child_38C && callVirtual<bool>(child_38C, 23, {5})) {
        exe::MovCam_SetTarget(self, child_38C);
        return;
    }
    exe::MovCam_SetTarget(self, 0);
}

// 7A87B0
// to polish: block left with break, long
void MovCam_UpdateHandMode(MovCam* self) {
    auto* vehicleCameraArray_BC = self->field_38C->field_538->vehicleCameraArray_BC.get();
    if (!vehicleCameraArray_BC || vehicleCameraArray_BC->field_4 < 2) return;
    const float x_504 = self->field_504;
    Object_27 local{};
    local.field_10 = 0;
    local.field_C = 0;
    if (-0.25f > x_504) {
        local.field_10 = -1;
    }
    else if (x_504 > 0.25f) local.field_10 = 1;
    const float x_508 = self->field_508;
    if (-0.25f > x_508) {
        local.field_C = 1;
    }
    else if (x_508 > 0.25f) local.field_C = -1;
    const s32 value_388 = self->field_388;
    if (value_388 >= vehicleCameraArray_BC->field_4) exe::VehicleCameraArray_Resize(vehicleCameraArray_BC, self, value_388 + 1);
    Object_29 local2{};
    float x_18{};
    Object_30* child_538{};
    s32 value_8{};
    do {
        auto* child_0 = vehicleCameraArray_BC->field_0.get();
        const s32 value = value_388 * 92;
        local2.field_8 = at<float>(child_0, value + 56);
        child_538 = self->field_38C->field_538.get();
        const float x = child_538->field_A4 * 0.015625f;
        local2.field_10 = at<float>(child_0, value + 64);
        local.field_18 = x;
        x_18 = local.field_18;
        local.field_14 = -x_18;
        const float x_8 = local2.field_8;
        if (local.field_14 > x_8) {
            local.field_8 = -1;
        }
        else {
            if (!(x_8 > x_18)) {
                value_8 = 0;
                break;
            }
            local.field_8 = 1;
        }
        value_8 = local.field_8;
    } while (false);
    s32 value_82 = value_8 + local.field_10;
    local.field_8 = value_82;
    if ((value_82 >= -1 && value_82 <= 1) || local.field_C != 0) {
        do {
            auto* vehicleCameraArray_BC2 = child_538->vehicleCameraArray_BC.get();
            float x_10 = local2.field_10;
            const s32 value_4 = vehicleCameraArray_BC2->field_4;
            part<s32>(local.items_3, 1) = -1;
            if (value_4 > 0) {
                s32 value2 = 0;
                s32 value3 = 0;
                float x2{};
                Object_32* child_02{};
                s32 value4{};
                float x_14{};
                s32 value_C{};
                float x_1C{};
                VehicleCameraArray* vehicleCameraArray_BC3{};
                s32 value5{};
                do {
                    do {
                        if (value2 != self->field_388) {
                            if (value2 >= vehicleCameraArray_BC2->field_4) {
                                exe::VehicleCameraArray_Resize(vehicleCameraArray_BC2, self, value2 + 1);
                                x_10 = local2.field_10;
                                x_18 = local.field_18;
                                value_82 = local.field_8;
                            }
                            if (vehicleCameraArray_BC2->field_0->items_58[value3] == 0) {
                                vehicleCameraArray_BC3 = self->field_38C->field_538->vehicleCameraArray_BC.get();
                                if (value2 >= vehicleCameraArray_BC3->field_4) {
                                    exe::VehicleCameraArray_Resize(vehicleCameraArray_BC3, self, value2 + 1);
                                    x_10 = local2.field_10;
                                    x_18 = local.field_18;
                                    value_82 = local.field_8;
                                }
                                child_02 = vehicleCameraArray_BC3->field_0.get();
                                local2.field_14 = at<float>(child_02, value3 + 56);
                                x2 = at<float>(child_02, value3 + 64);
                                x_14 = local2.field_14;
                                local2.field_1C = x2;
                                if (value_82 >= 0 || !(local.field_14 > x_14)) {
                                    if (value_82 == 0) {
                                        if (!(x_14 >= local.field_14) || !(x_18 >= x_14)) break;
                                    }
                                    else if (value_82 <= 0 || !(x_14 > x_18)) break;
                                }
                                value_C = local.field_C;
                                x_1C = local2.field_1C;
                                if (value_C != 0) {
                                    if (value_C == -1) {
                                        if (!(x_10 > x_1C)) break;
                                    }
                                    else if (value_C != 1 || !(x_1C > x_10)) break;
                                }
                                do {
                                    value4 = part<s32>(local.items_3, 1);
                                    if (value4 != -1) {
                                        local.field_20 = x_10 - x_1C;
                                        local2.field_0 = floatOf(bitsOf(local.field_20) & 0x7FFFFFFFu);
                                        local.field_20 = x_10 - local.field_1C;
                                        local.field_20 = floatOf(bitsOf(local.field_20) & 0x7FFFFFFFu);
                                        if (local.field_20 > local2.field_0) {
                                            value5 = 1;
                                            break;
                                        }
                                    }
                                    value5 = 0;
                                } while (false);
                                if (value4 == -1 || u8(value5) != 0) {
                                    part<s32>(local.items_3, 1) = value2;
                                    local.field_1C = x2;
                                }
                            }
                        }
                    } while (false);
                    vehicleCameraArray_BC2 = self->field_38C->field_538->vehicleCameraArray_BC.get();
                    ++value2;
                    value3 += 92;
                } while (value2 < vehicleCameraArray_BC2->field_4);
                if (part<s32>(local.items_3, 1) != -1) break;
            }
            if (value_82 == 0 || local.field_10 != 0 || local.field_C == 0) return;
            auto* vehicleCameraArray_BC4 = self->field_38C->field_538->vehicleCameraArray_BC.get();
            const s32 value_42 = vehicleCameraArray_BC4->field_4;
            part<s32>(local.items_3, 1) = -1;
            if (value_42 <= 0) return;
            s32 value6 = 0;
            s32 value7 = 0;
            float x_102{};
            Object_33* at2{};
            float x_1C2{};
            float x_142{};
            s32 value8{};
            float x_40{};
            s32 value_C2{};
            s32 value9{};
            do {
                do {
                    if (value6 != self->field_388) {
                        if (value6 >= vehicleCameraArray_BC4->field_4) exe::VehicleCameraArray_Resize(vehicleCameraArray_BC4, self, value6 + 1);
                        if (vehicleCameraArray_BC4->field_0->items_58[value7] == 0) {
                            at2 = exe::VehicleCameraArray_At(self->field_38C->field_538->vehicleCameraArray_BC, self, value6);
                            x_40 = at2->field_40;
                            local2.field_14 = at2->field_38;
                            x_142 = local2.field_14;
                            local2.field_1C = x_40;
                            if (x_142 >= local.field_14 && local.field_18 >= x_142) {
                                value_C2 = local.field_C;
                                if (value_C2 == -1) {
                                    x_1C2 = local2.field_1C;
                                    x_102 = local2.field_10;
                                    if (!(x_102 > x_1C2)) break;
                                }
                                else {
                                    if (value_C2 != 1) break;
                                    x_102 = local2.field_10;
                                    x_1C2 = local2.field_1C;
                                    if (!(x_1C2 > x_102)) break;
                                }
                                do {
                                    value9 = part<s32>(local.items_3, 1);
                                    if (value9 != -1) {
                                        local2.field_0 = x_102 - x_1C2;
                                        local.field_20 = floatOf(bitsOf(local2.field_0) & 0x7FFFFFFFu);
                                        local2.field_0 = x_102 - local.field_1C;
                                        local2.field_0 = floatOf(bitsOf(local2.field_0) & 0x7FFFFFFFu);
                                        if (local2.field_0 > local.field_20) {
                                            value8 = 1;
                                            break;
                                        }
                                    }
                                    value8 = 0;
                                } while (false);
                                if (value9 == -1 || u8(value8) != 0) {
                                    part<s32>(local.items_3, 1) = value6;
                                    local.field_1C = x_40;
                                }
                            }
                        }
                    }
                } while (false);
                vehicleCameraArray_BC4 = self->field_38C->field_538->vehicleCameraArray_BC.get();
                ++value6;
                value7 += 92;
            } while (value6 < vehicleCameraArray_BC4->field_4);
            if (part<s32>(local.items_3, 1) == -1) return;
        } while (false);
        exe::MovCam_EnterVehicleCamera(self, part<s32>(local.items_3, 1));
        const s32 value_390 = self->field_390;
        if (value_390 != 0) {
            exe::MovCam_GetVehicleCameraPose(self, &local2, value_390, part<s32>(local.items_3, 1), as<Object_28>(local.items_3));
            if (s32(local.items_3[0]) != 0) return;
            exe::MovCam_SetLookTarget(self, 0, 0);
        }
    }
}

// 7A8C60
// to polish: 3 places without a name
s32 MovCam_PickDeckPointScored(MovCam* self, s32 arg1) {
    Object_28 local2{};
    at<s32>(&local2, 0) = arg1;
    auto* vehicleCameraArray_BC = self->field_38C->field_538->vehicleCameraArray_BC.get();
    if (!vehicleCameraArray_BC || vehicleCameraArray_BC->field_4 <= 0) return -1;
    const s32 value = at<s32>(&local2, 0);
    s32 value2 = 0;
    float x = -1e+10f;
    s32 value3 = -1;
    Object_29 local{};
    s32 value_4{};
    do {
        exe::MovCam_GetVehicleCameraPose(self, &local, value, value2, &local2);
        const float x2 = local2.field_0 == 0 ? 0.0f : 42.0f;
        const float x_0 = local.field_0;
        const float x_4 = local.field_4;
        const float x3 = x_0 * x_0 + x_4 * x_4;
        const float x4 = !(x3 > 1e-10) ? 0.0f : std::sqrt(x3);
        const float x5 = exe::Random_UniformFloatRange(0, 0, 1.0f) + x2 - x4;
        if (x5 > x) {
            value3 = value2;
            x = x5;
        }
        ++value2;
        value_4 = self->field_38C->field_538->vehicleCameraArray_BC->field_4;
    } while (value2 < value_4);
    if (value3 != -1) exe::MovCam_EnterVehicleCamera(self, value3);
    return value3;
}

// 7A8DA0
// to be polished: plain form, because: plain form asked for
void enter_7A8DA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MovCam_StepDeckWalk;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word4C = ebx;
    word50 = ebp;
    word54 = esi;
    ebx = 0;
    esi = 0;
    ebp = 0;
    word58 = edi;
    word40 = ecx;
    word24 = esi;
    word20 = ebx;
    word1C = ebp;
    eax = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(eax + 0x18EC);
    edi = memory<u32>(eax + edx * 4 + 0x18CC);
    edi = memory<u32>(edi + 0x28);
    eax = eax + edx * 4 + 0x18CC;
    edx = memory<u32>(ecx + 0x38C);
    { const u32 left = edi, right = memory<u32>(edx + 0x54), result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (!zero) goto at7A8E09;
    eax = memory<u32>(eax);
    eax = memory<u32>(eax + 0x30);
    eax += 0xDE4u;
    goto at7A8E13;
at7A8E09:
    edx = memory<u32>(eax);
    eax = memory<u32>(edx + 0x30);
    eax += 0xDD8u;
at7A8E13:
    edi = memory<u32>(eax + 4);
    if (edi == ebx) goto at7A8E89;
    ebx = ebx;
at7A8E20:
    eax = memory<u32>(edi + 8);
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    word5C = 5;
    enter(c, entry - 0x5C, eax, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0x8F);
    if (u8(eax) == 0) goto at7A8E79;
    ecx = memory<u32>(edi + 8);
    esi = memory<u32>(ecx + 4);
    word5C = 0xCu;
    enter(c, entry - 0x5C, game::exe::fn::crt::newMemory, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0xA0);  // operator_new_00bf681b
    if (eax == ebx) goto at7A8E51;
    memory<u32>(eax) = ebx;
    memory<u32>(eax + 4) = ebx;
    memory<u32>(eax + 8) = ebx;
    goto at7A8E53;
at7A8E51:
    eax = 0;
at7A8E53:
    { const u32 left = word24, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(eax + 8) = esi;
    memory<u32>(eax) = ebp;
    if (zero) goto at7A8E63;
    memory<u32>(ebp + 4) = eax;
    goto at7A8E67;
at7A8E63:
    word20 = eax;
at7A8E67:
    word24 += 1;
    esi = word24;
    ebp = eax;
    word1C = ebp;
    memory<u32>(eax + 4) = ebx;
at7A8E79:
    edi = memory<u32>(edi + 4);
    if (edi != ebx) goto at7A8E20;
    if (s32(esi) >= 1) goto at7A8E95;
    ecx = word40;
at7A8E89:
    word5C = ebx;
    word60 = ebx;
    enter(c, entry - 0x60, game::exe::fn::ai::BSP_MovCam_SetLookTarget, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0xF0);  // MovCam_SetLookTarget
    goto at7A917D;
at7A8E95:
    edi = word40;
    edx = memory<u32>(edi + 0x390);
    if (edx == ebx) goto at7A8EFC;
    if (s32(esi) >= 2) goto at7A8EAF;
    word5C = ebx;
    word60 = ebx;
    goto at7A9122;
at7A8EAF:
    ebp = word20;
    ecx = 0;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    eax = ebp;
    if (zero) goto at7A8ECF;
    goto at7A8EC0;
at7A8EC0:
    if (edx == memory<u32>(eax + 8)) goto at7A8ED2;
    eax = memory<u32>(eax + 4);
    ecx += 1;
    if (eax != ebx) goto at7A8EC0;
at7A8ECF:
    ecx |= 0xFFFFFFFFu;
at7A8ED2:
    esi += 0xFFFFFFFFu;
    if (s32(ecx) < s32(esi)) goto at7A8EE9;
    if (ebp == ebx) goto at7A911E;
    eax = memory<u32>(ebp + 8);
    goto at7A9120;
at7A8EE9:
    ecx += 1;
    word5C = ebx;
    word60 = ecx;
    ecx = entry - 0x24;
    enter(c, entry - 0x60, game::exe::fn::weapons::BSP_ReconList_PayloadAt, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0x157);  // ReconList_PayloadAt
    goto at7A9121;
at7A8EFC:
    if (esi != 1) goto at7A8F15;
    eax = word20;
at7A8F05:
    if (eax == ebx) goto at7A911E;
at7A8F0D:
    eax = memory<u32>(eax + 8);
    goto at7A9120;
at7A8F15:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE4ADC); x0 = {}; x0.u[0] = bits; }
    ebp = 0;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word34 = x0.u[0];
    if (less || zero) goto at7A90F3;
    ecx = ecx;
at7A8F30:
    { const u32 left = memory<u32>(edi + 0x384), right = 2, result = u32(left - right); zero = result == 0; }
    x0 = {};
    word44 = x0.u[0];
    if (!zero) goto at7A8FED;
    edx = memory<u32>(edi + 0x38C);
    eax = memory<u32>(edx + 0x538);
    if (memory<u32>(eax + 0xBC) == ebx) goto at7A8FED;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = word20;
    edx = ebp;
    if (less || zero) goto at7A8F7C;
at7A8F68:
    if (eax == ebx) goto at7A8F85;
    ecx = memory<u32>(eax + 4);
    if (ecx == ebx) goto at7A8F80;
    edx -= 1;
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = ecx;
    if (!less && !zero) goto at7A8F68;
at7A8F7C:
    if (eax == ebx) goto at7A8F85;
at7A8F80:
    eax = memory<u32>(eax + 8);
    goto at7A8F87;
at7A8F85:
    eax = 0;
at7A8F87:
    ecx = memory<u32>(edi + 0x388);
    word5C = ebx;
    word60 = ecx;
    word64 = eax;
    edx = entry - 0x2C;
    word68 = edx;
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::camera::BSP_MovCam_GetVehicleCameraPose, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0x1FC);  // MovCam_GetVehicleCameraPose
    fpu.push(memory<float>(eax + 4));
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word44, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7A8FD0;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    goto at7A8FDB;
at7A8FD0:
    x0 = {};
     fpu.drop();
    word3C = x0.u[0];
at7A8FDB:
    fpu.push(part<float>(word3C, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE6840));
    fpu.push(0.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word44, 0) = float(fpu.pop());
at7A8FED:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = word20;
    edx = ebp;
    if (less || zero) goto at7A900B;
at7A8FF7:
    if (eax == ebx) goto at7A9014;
    ecx = memory<u32>(eax + 4);
    if (ecx == ebx) goto at7A900F;
    edx -= 1;
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = ecx;
    if (!less && !zero) goto at7A8FF7;
at7A900B:
    if (eax == ebx) goto at7A9014;
at7A900F:
    edi = memory<u32>(eax + 8);
    goto at7A9016;
at7A9014:
    edi = 0;
at7A9016:
    if (memory<u8>(edi + 0xC8) != u8(ebx)) goto at7A9025;
    ecx = edi;
    enter(c, entry - 0x58, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0x285);  // EntityPose_RefreshWorld
at7A9025:
    eax = word40;
    esi = memory<u32>(eax + 0x38C);
    if (memory<u8>(esi + 0xC8) != u8(ebx)) goto at7A903E;
    ecx = esi;
    enter(c, entry - 0x58, game::exe::fn::entity::refreshWorld, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0x29E);  // EntityPose_RefreshWorld
at7A903E:
    fpu.push(memory<float>(esi + 0xFC));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x100));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x100));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x104));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word30, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7A90B1;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(word30, 0));
    part<float>(word38, 0) = float(fpu.pop());
    goto at7A90BC;
at7A90B1:
    x0 = {};
     fpu.drop();
    word38 = x0.u[0];
at7A90BC:
    fpu.push(part<float>(word44, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word38, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word34, 0));
    fpu.push(part<float>(word44, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7A90E2;
    { const u32 bits = word44; x0 = {}; x0.u[0] = bits; }
    word34 = x0.u[0];
at7A90E2:
    edi = word40;
    ebp += 1;
    if (s32(ebp) < s32(word24)) goto at7A8F30;
at7A90F3:
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = word20;
    edx = ebp;
    if (less || zero) goto at7A8F05;
at7A9101:
    if (eax == ebx) goto at7A911E;
    ecx = memory<u32>(eax + 4);
    if (ecx == ebx) goto at7A8F0D;
    edx -= 1;
    { const u32 left = edx, right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = ecx;
    if (!less && !zero) goto at7A9101;
    goto at7A8F05;
at7A911E:
    eax = 0;
at7A9120:
    word5C = ebx;
at7A9121:
    word60 = eax;
at7A9122:
    ecx = edi;
    enter(c, entry - 0x60, game::exe::fn::ai::BSP_MovCam_SetLookTarget, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0x389);  // MovCam_SetLookTarget
    eax = memory<u32>(edi + 0x390);
    if (eax == ebx) goto at7A917D;
    if (memory<u32>(edi + 0x384) != 2) goto at7A917D;
    edx = memory<u32>(edi + 0x388);
    ecx = entry - 0x45;
    word5C = ecx;
    word60 = edx;
    word64 = eax;
    eax = entry - 0x2C;
    word68 = eax;
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::camera::BSP_MovCam_GetVehicleCameraPose, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0x3B5);  // MovCam_GetVehicleCameraPose
    if (part<u8>(word48, 3) != u8(ebx)) goto at7A917D;
    ecx = memory<u32>(edi + 0x38C);
    edx = memory<u32>(ecx + 0x538);
    if (memory<u32>(edx + 0xBC) == ebx) goto at7A917D;
    eax = memory<u32>(edi + 0x390);
    word5C = eax;
    ecx = edi;
    enter(c, entry - 0x5C, game::exe::fn::other::BSP_MovCam_PickDeckPointScored, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0x3DD);  // MovCam_PickDeckPointScored
at7A917D:
    ecx = entry - 0x24;
    enter(c, entry - 0x58, game::exe::fn::mission::clearUnitLinks, game::exe::fn::other::BSP_MovCam_StepDeckWalk + 0x3E6);  // ParentList_ClearRawHeaderStorage
    ecx = wordC;
    edi = word58;
    esi = word54;
    ebp = word50;
    ebx = word4C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 7AE200
Vector3f* Vector3f_LerpStaged(Vector3f* self, float x1, float x2, float x3, float x4, float x5, float x6, float x7) {
    self->field_0 = x1 + (x4 - x1) * x7;
    self->field_4 = x2 + (x5 - x2) * x7;
    self->field_8 = x3 + x7 * (x6 - x3);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::MovCam_SetHandModeDeck), "auto_camera_and_input", "MovCam_SetHandModeDeck", GAME_MEMBER(MovCam_SetHandModeDeck)},
    {EXE_ROW(fn::camera_and_input::MovCam_SetHandModeOverview), "auto_camera_and_input", "MovCam_SetHandModeOverview", GAME_MEMBER(MovCam_SetHandModeOverview)},
    {EXE_ROW(fn::camera_and_input::MovCam_SetRefPos), "auto_camera_and_input", "MovCam_SetRefPos", GAME_MEMBER(MovCam_SetRefPos)},
    {EXE_ROW(fn::movCam::setRefPosRadius), "auto_camera_and_input", "MovCam_SetRefPosRadius", GAME_MEMBER(MovCam_SetRefPosRadius)},
    {EXE_ROW(fn::camera_and_input::MovCam_SetPathWalk), "auto_camera_and_input", "MovCam_SetPathWalk", enter_7A7200},
    {EXE_ROW(fn::movCam::setPathWalkPointProperty), "auto_camera_and_input", "MovCam_SetPathWalkPointProperty", GAME_MEMBER(MovCam_SetPathWalkPointProperty)},
    {EXE_ROW(fn::camera_and_input::MovCam_SetViktorMode), "auto_camera_and_input", "MovCam_SetViktorMode", GAME_MEMBER(MovCam_SetViktorMode)},
    {EXE_ROW(fn::ai::BSP_MovCam_CycleTarget), "auto_camera_and_input", "MovCam_CycleTarget", GAME_MEMBER(MovCam_CycleTarget)},
    {EXE_ROW(fn::other::BSP_MovCam_UpdateHandMode), "auto_camera_and_input", "MovCam_UpdateHandMode", GAME_MEMBER(MovCam_UpdateHandMode)},
    {EXE_ROW(fn::other::BSP_MovCam_PickDeckPointScored), "auto_camera_and_input", "MovCam_PickDeckPointScored", GAME_MEMBER(MovCam_PickDeckPointScored)},
    {s32(game::exe::fn::other::BSP_MovCam_StepDeckWalk), "auto_camera_and_input", "MovCam_StepDeckWalk", enter_7A8DA0},
    {EXE_ROW(fn::other::BSP_Vector3f_LerpStaged), "auto_camera_and_input", "Vector3f_LerpStaged", GAME_MEMBER(Vector3f_LerpStaged)},
};
extern "C" const x32::Fn k3a_007A7070 = GAME_MEMBER(MovCam_SetRefPosRadius); extern "C" void k3_007A7070(x32::Cpu& c) { k3a_007A7070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007AE200 = GAME_MEMBER(Vector3f_LerpStaged); extern "C" void k3_007AE200(x32::Cpu& c) { k3a_007AE200(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
