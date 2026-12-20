// xmenu458050e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu458050e_calls.h"
#include "../auto/plain_support.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu458050e {
namespace {
// 458050
MovieRecord38* MovieRecord38_Assign(MovieRecord38* self, Object_3* object) {
    auto* string = as<String>(advance(object, 4));
    self->field_0 = object->field_0;
    auto* string2 = &self->field_4;
    string2->assign(*string);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    return self;
}

// 458A70
void MovieTrack_Unparent(MovieTrack* self, float x1, float x2) {
    if (!self->parent) return;
    callVirtual(self->entity.get(), 43, {0});
    self->mode = 0;
    Vec3 place{};
    auto* evalPosition = exe::EntityTrack_EvalPosition(self->parent, &place, x2, 1);
    Object_6 local{};
    local.field_C = float(double(evalPosition->x) + self->parentOffset);
    local.field_10 = float(double(evalPosition->y) + self->field_1CC);
    local.field_14 = float(double(evalPosition->z) + self->field_1D0);
    self->field_164 = local.field_C;
    self->field_168 = local.field_10;
    self->field_16C = local.field_14;
    self->start = x2;
    local.field_0 = float(x2 - 0.20000000298023224);
    auto* evalPosition2 = exe::EntityTrack_EvalPosition(self->parent, &place, local.field_0, 1);
    local.field_C = evalPosition2->x;
    local.field_10 = evalPosition2->y;
    local.field_14 = evalPosition2->z;
    local.field_0 = self->field_164;
    local.field_4 = self->field_168;
    local.field_8 = self->field_16C;
    place.x = float(double(local.field_C) - local.field_0);
    place.y = float(double(local.field_10) - local.field_4);
    place.z = float(double(local.field_14) - local.field_8);
    local.field_C = float(place.x * 200.0);
    local.field_10 = float(place.y * 200.0);
    local.field_14 = float(200.0 * place.z);
    const double value_C = local.field_C;
    self->field_174 = float(value_C);
    const double value_10 = local.field_10;
    self->field_178 = float(value_10);
    const double value_14 = local.field_14;
    self->field_17C = float(value_14);
    self->field_188 = float(value_14);
    self->field_180 = float(value_C);
    self->field_184 = float(value_10);
    const double value = double(x1) + x2;
    at<double>(&local, 0) = value;
    const double value2 = float(value);
    exe::EntityTrack_EvalPosition(self, &place, value2, 1);
    self->field_19C = place.x;
    self->field_1A0 = place.y;
    self->field_1A4 = place.z;
    self->end = float(value2);
    auto* evalPosition3 = exe::EntityTrack_EvalPosition(self, &place, float(at<double>(&local, 0) - 0.20000000298023224), 1);
    local.field_C = evalPosition3->x;
    local.field_10 = evalPosition3->y;
    local.field_14 = evalPosition3->z;
    place.x = self->field_19C;
    place.y = self->field_1A0;
    place.z = self->field_1A4;
    local.field_0 = float(double(local.field_C) - place.x);
    local.field_4 = float(double(local.field_10) - place.y);
    local.field_8 = float(double(local.field_14) - place.z);
    local.field_C = float(local.field_0 * 200.0);
    local.field_10 = float(local.field_4 * 200.0);
    local.field_14 = float(200.0 * local.field_8);
    const double value_C2 = local.field_C;
    self->field_1AC = float(value_C2);
    const double value_102 = local.field_10;
    self->field_1B0 = float(value_102);
    const double value_142 = local.field_14;
    self->field_1B4 = float(value_142);
    self->field_1C0 = float(value_142);
    self->field_1B8 = float(value_C2);
    self->field_1BC = float(value_102);
    self->glideDuration = x1;
    self->parentOffset = float(0.0);
    self->field_1CC = float(0.0);
    self->field_1D0 = float(0.0);
    self->mode = 3;
}

// 459EA0
Object_7* function_459EA0(Object_7* object, Object_7* object2, s32 arg3) {
    auto* allocate2 = as<Object_7>(allocate(64u));
    if (allocate2) allocate2->field_0.address = addressOf(object);
    auto* p = &allocate2->field_4;
    if (p) (*p).address = addressOf(object2);
    void* p2 = &allocate2->field_8;
    if (p2) exe::function_457FF0(p2, arg3);
    return allocate2;
}

// 459FE0
Object_8* function_459FE0(Length_error_std* self, Object_8* object, s32 arg2, Object_9* object2, Ref<Object_10>* to) {
    auto* result = exe::function_455680(object2, object2->field_4, to);
    exe::function_4599A0(self, 1);
    object2->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
    checked::checkIterator(arg2 != 0);
    auto* child_4 = object2->field_4.get();
    checked::checkIterator(addressOf(child_4) != at<u32>(u32(arg2), 4));
    object->field_4.address = addressOf(child_4);
    object->field_0 = floatOf(arg2);
    return object;
}

// 45A210
void MovieTrack_InsertActionSorted(MovieTrack* self, Object_10* object) {
    Ref<Object_10> local2{};
    local2.address = addressOf(object);
    auto* child_4 = self->actions.field_4.get();
    auto* length_error_std = &self->actions;
    auto* child_0 = child_4->field_0.get();
    checked::checkIterator(addressOf(length_error_std) == addressOf(&self->actions));
    if (child_0 == child_4) {
        auto* child_02 = length_error_std->field_4->field_0.get();
        auto* result = exe::function_455680(child_02, child_02->field_4, &local2);
        exe::function_4599A0(length_error_std, 1);
        child_02->field_4.address = addressOf(result);
        (*result->field_4.get()).address = addressOf(result);
        return;
    }
    auto* child_42 = length_error_std->field_4.get();
    auto* child_03 = child_42->field_0.get();
    checked::checkIterator(child_03 != child_42);
    auto* child_8 = child_03->field_8.get();
    Object_8 local{};
    local.field_0 = local2->field_4;
    const float x_0 = local.field_0;
    if (!(child_8->field_4 > x_0)) {
        exe::EntityTrack_FindActionBefore(self, &local, x_0);
        const s32 value_0 = bitsOf(local.field_0);
        auto* child_43 = local.field_4.get();
        checked::checkIteratorNode(value_0, local.field_4.address);
        exe::function_459FE0(length_error_std, &local, value_0, child_43->field_0, &local2);
        callVirtual(self, 2);
        return;
    }
    auto* child_04 = length_error_std->field_4->field_0.get();
    auto* result2 = exe::function_455680(child_04, child_04->field_4, &local2);
    exe::function_4599A0(length_error_std, 1);
    child_04->field_4.address = addressOf(result2);
    (*result2->field_4.get()).address = addressOf(result2);
}

// 45A320
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_45A320(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C);
    u32 &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC);
    u32 &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC);
    u32 &wordC0 = memory<u32>(entry - 0xC0), &wordC8 = memory<u32>(entry - 0xC8);
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(arg5, 0));
    wordA8 = ebx;
    wordAC = ebp;
    wordB0 = esi;
    wordB4 = edi;
    eax = (entry - 0xC4);
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    memory<u32>(eax) = x0.u[0];
    { const u32 bits = arg3; x0 = {}; x0.u[0] = bits; }
    wordC8 = ecx;
    ebx = ecx;
    part<float>(wordC8, 0) = float(fpu.pop());
    memory<u32>(eax + 4) = x0.u[0];
    { const u32 bits = arg4; x0 = {}; x0.u[0] = bits; }
    ecx = entry - 0x70;
    memory<u32>(eax + 8) = x0.u[0];
    enter(c, entry - 0xC8, game::exe::fn::other::BSP_ShakeChannel_Construct, game::exe::fn::menu::ShakeList_Add + 0x59);  // ShakeChannel_Construct
    eax = 0;
    wordA0 = eax;
    word9C = eax;
    eax = memory<u32>(ebx + 4);
    esi = memory<u32>(eax);
    edi = ebx;
    ebx = ebx;
at45A390:
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = memory<u32>(ebx + 4);
    if (zero) goto at45A39B;
    if (edi == ebx) goto at45A3A0;
at45A39B:
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x80);  // LIBCRT_unmatched_00bf6713
at45A3A0:
    if (esi == ebp) goto at45A52A;
    { const u32 result = u32(edi); zero = result == 0; }
    wordA0 = edi;
    word9C = esi;
    word8C = esi;
    if (!zero) goto at45A3BD;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x9D);  // LIBCRT_unmatched_00bf6713
at45A3BD:
    if (esi != memory<u32>(edi + 4)) goto at45A3C7;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0xA7);  // LIBCRT_unmatched_00bf6713
at45A3C7:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi);
    word8C = ecx;
    if (!zero) goto at45A3D7;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0xB7);  // LIBCRT_unmatched_00bf6713
at45A3D7:
    fpu.push(memory<float>(esi + 8));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(arg1, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word94, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    edx = wordA4;
    edx &= 0x7FFFFFFFu;
    wordA4 = edx;
    fpu.push(part<float>(wordA4, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at45A4C4;
    if (esi != memory<u32>(edi + 4)) goto at45A419;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0xF9);  // LIBCRT_unmatched_00bf6713
at45A419:
    { const u32 left = esi, right = memory<u32>(edi + 4), result = u32(left - right); zero = result == 0; }
    fpu.push(memory<float>(esi + 0x18));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1C));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x20));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg2, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg3, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg4, 0));
    part<float>(word80, 0) = float(fpu.pop());
    if (!zero) goto at45A465;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x145);  // LIBCRT_unmatched_00bf6713
at45A465:
    fpu.push(memory<float>(esi + 0x10));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg5, 0));
    part<float>(wordA4, 0) = float(fpu.pop());
    eax = wordA4;
    eax &= 0x7FFFFFFFu;
    word98 = eax;
    fpu.push(part<float>(word98, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at45A4C2;
    fpu.push(part<float>(word84, 0));
    fpu.push(part<float>(word88, 0));
    fpu.push(part<float>(word80, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at45A590;
    goto at45A4C4;
at45A4C2:
     fpu.drop();
at45A4C4:
    fpu.push(part<float>(arg1, 0));
    fpu.push(part<float>(word94, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at45A4DE;
    esi = word8C;
    goto at45A390;
at45A4DE:
    edx = memory<u32>(esi + 4);
    ecx = entry - 0x70;
    wordB8 = ecx;
    wordBC = edx;
    wordC0 = esi;
    ecx = ebx;
    word8C = esi;
    enter(c, entry - 0xC0, game::exe::fn::menu::fn_457F30, game::exe::fn::menu::ShakeList_Add + 0x1D3);
    wordB8 = 1;
    ecx = ebx;
    ebp = eax;
    enter(c, entry - 0xB8, game::exe::fn::other::fn_459AE0, game::exe::fn::menu::ShakeList_Add + 0x1DE);
    memory<u32>(esi + 4) = ebp;
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax) = ebp;
    eax = memory<u32>(esi + 4);
    if (eax != memory<u32>(edi + 4)) goto at45A513;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x1F3);  // LIBCRT_unmatched_00bf6713
at45A513:
    if (esi != memory<u32>(edi + 4)) goto at45A590;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x1FD);  // LIBCRT_unmatched_00bf6713
    edi = wordB4;
    esi = wordB0;
    ebp = wordAC;
    ebx = wordA8;
    c.esp = entry + 0x18; return;
at45A52A:
    if (memory<u32>(ebx + 8) <= 0) goto at45A569;
    { const u32 left = wordA0, right = 0, result = u32(left - right); zero = result == 0; }
    { const u32 bits = word70; x0 = {}; x0.u[0] = bits; }
    word98 = x0.u[0];
    if (!zero) goto at45A548;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x228);  // LIBCRT_unmatched_00bf6713
at45A548:
    ecx = word9C;
    edx = wordA0;
    if (ecx != memory<u32>(edx + 4)) goto at45A55A;
    enter(c, entry - 0xB4, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::ShakeList_Add + 0x23A);  // LIBCRT_unmatched_00bf6713
at45A55A:
    eax = word9C;
    { const u32 bits = word98; x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0xC) = x0.u[0];
at45A569:
    esi = memory<u32>(ebx + 4);
    edx = memory<u32>(esi + 4);
    ecx = entry - 0x70;
    wordB8 = ecx;
    wordBC = edx;
    wordC0 = esi;
    ecx = ebx;
    enter(c, entry - 0xC0, game::exe::fn::menu::fn_457F30, game::exe::fn::menu::ShakeList_Add + 0x25D);
    wordB8 = 1;
    ecx = ebx;
    edi = eax;
    enter(c, entry - 0xB8, game::exe::fn::other::fn_459AE0, game::exe::fn::menu::ShakeList_Add + 0x268);
    memory<u32>(esi + 4) = edi;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = edi;
at45A590:
    edi = wordB4;
    esi = wordB0;
    ebp = wordAC;
    ebx = wordA8;
    c.esp = entry + 0x18; return;
}


// 45B0A0
Object_17* function_45B0A0(Length_error_std* self, Object_17* object, s32 arg2, Object_7* object2, s32 arg4) {
    auto* result = exe::function_459EA0(object2, object2->field_4, arg4);
    exe::function_459900(self, 1);
    object2->field_4.address = addressOf(result);
    result->field_4->field_0.address = addressOf(result);
    checked::checkIterator(arg2 != 0);
    auto* child_4 = object2->field_4.get();
    checked::checkIterator(addressOf(child_4) != at<u32>(u32(arg2), 4));
    object->field_4.address = addressOf(child_4);
    object->field_0 = arg2;
    return object;
}

// 45B100
// to polish: 2 places without a name
MovieEntityTrack* MovieEntityTrack_Construct(MovieEntityTrack* self) {
    auto* movieNamedList = &self->field_F4;
    self->field_0 = kTable_MovieEntityTrack;
    movieNamedList->head = exe::function_455520();
    movieNamedList->size = 0;
    auto* object = &self->field_108;
    self->field_100 = 0;
    self->field_104 = 0;
    object->field_4.address = addressOf(exe::function_455540());
    object->field_8 = 0;
    self->field_114.address = 0;
    self->field_118.address = 0;
    self->field_120.length = 0;
    self->field_120.characters.address = 0;
    self->field_140.address = 0;
    self->field_144.address = 0;
    exe::MovieTimedFlag_Construct(&self->field_158, 0);
    exe::MovieTimedFlag_Construct(&self->field_190, 0);
    self->field_144.address = object->field_4.address;
    self->field_140.address = addressOf(object);
    self->field_14C = 0;
    self->field_148 = 0.0f;
    auto* object2 = &self->field_C;
    s32 value = 20;
    for (;;) {
        at<float>(object2, -8) = 0.0f;
        at<float>(object2, -4) = 0.0f;
        object2->field_0 = 0.0f;
        object2 = advance(object2, 12);
        const s32 value2 = value - 1;
        if (value == 1) return self;
        value = value2;
    }
}

// 45B210
bool function_45B210() {
    return false;
}

// 45B220
void MovieEntityTrack_Destroy(MovieEntityTrack* self) {
    self->field_0 = kTable_MovieEntityTrack;
    auto* movieNamedList = &self->field_F4;
    exe::MovieNamedList_Clear(movieNamedList);
    auto* child_0 = self->field_108.field_4->field_0.get();
    auto* object = &self->field_108;
    self->field_114.address = addressOf(object);
    for (;;) {
        self->field_118.address = addressOf(child_0);
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(self->field_114.address, addressOf(object));
        if (self->field_118.get() == child_4) break;
        checked::checkIteratorNode(self->field_114.address, self->field_118.address);
        auto* movieAction_8 = self->field_118->movieAction_8.get();
        if (movieAction_8) {
            exe::MovieAction_DestructBase(movieAction_8);
            exe::free(movieAction_8);
        }
        checked::checkIteratorNode(self->field_114.address, self->field_118.address);
        child_0 = self->field_118->field_0.get();
    }
    auto* child_42 = object->field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    object->field_8 = 0;
    if (child_02 != object->field_4.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == object->field_4.get()) break;
            child_02 = child_03;
        }
    }
    self->field_194.destroy();
    self->field_15C.destroy();
    self->field_120.destroy();
    auto* child_44 = object->field_4.get();
    auto* child_04 = child_44->field_0.get();
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = object->field_4.get();
    child_45->field_4.address = addressOf(child_45);
    object->field_8 = 0;
    if (child_04 != object->field_4.get()) {
        for (;;) {
            auto* child_05 = child_04->field_0.get();
            exe::free(child_04);
            if (child_05 == object->field_4.get()) break;
            child_04 = child_05;
        }
    }
    exe::free(object->field_4);
    object->field_4.address = 0;
    exe::MovieNamedList_Clear(movieNamedList);
    exe::free(movieNamedList->head);
    movieNamedList->head = 0;
}

// 45BD00
MovieCameraTrack* MovieCameraTrack_Construct(MovieCameraTrack* self) {
    exe::MovieEntityTrack_Construct(self);
    auto* object = &self->field_1DC;
    self->field_0 = kTable_MovieCameraTrack;
    object->field_4 = exe::function_4555D0();
    object->field_8 = 0;
    auto* object2 = &self->field_1E8;
    object2->field_4 = exe::function_4555D0();
    object2->field_8 = 0;
    self->field_1D4 = 0;
    return self;
}

// 45BD90
void MovieCameraTrack_Update(MovieCameraTrack* self, s32 track, float time) {
    exe::MovieEntityTrack_Update(self, time);
    exe::CameraTrack_UpdateShakes(self, track);
}

// ---- functions whose arguments come in registers
void enter_45BD90(Cpu& c) { enterPrivate(c, 1, [&] { return MovieCameraTrack_Update(incoming<MovieCameraTrack*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieRecord38_Assign), "auto_menu", "MovieRecord38_Assign", GAME_MEMBER(MovieRecord38_Assign)},
    {EXE_ROW(fn::other::BSP_MovieTrack_Unparent), "auto_menu", "MovieTrack_Unparent", GAME_MEMBER(MovieTrack_Unparent)},
    {EXE_ROW(fn::menu::fn_459EA0), "auto_menu", "function_459EA0", GAME_STDCALL(function_459EA0)},
    {EXE_ROW(fn::menu::fn_459FE0), "auto_menu", "function_459FE0", GAME_MEMBER(function_459FE0)},
    {EXE_ROW(fn::other::BSP_MovieTrack_InsertActionSorted), "auto_menu", "MovieTrack_InsertActionSorted", GAME_MEMBER(MovieTrack_InsertActionSorted)},
    {EXE_ROW(fn::menu::ShakeList_Add), "auto_menu", "ShakeList_Add", enter_45A320},
    {EXE_ROW(fn::menu::function_45B0A0), "auto_menu", "function_45B0A0", GAME_MEMBER(function_45B0A0)},
    {EXE_ROW(fn::other::BSP_MovieEntityTrack_Construct), "auto_menu", "MovieEntityTrack_Construct", GAME_MEMBER(MovieEntityTrack_Construct)},
    {EXE_ROW(fn::menu::function_45B210), "auto_menu", "function_45B210", GAME_STDCALL(function_45B210)},
    {EXE_ROW(fn::other::BSP_MovieEntityTrack_Destroy), "auto_menu", "MovieEntityTrack_Destroy", GAME_MEMBER(MovieEntityTrack_Destroy)},
    {EXE_ROW(fn::camera::BSP_MovieCameraTrack_Construct), "auto_menu", "MovieCameraTrack_Construct", GAME_MEMBER(MovieCameraTrack_Construct)},
    {s32(game::exe::fn::camera::BSP_MovieCameraTrack_Update), "auto_menu", "MovieCameraTrack_Update", enter_45BD90},
};
extern "C" const x32::Fn k3a_00458A70 = GAME_MEMBER(MovieTrack_Unparent); extern "C" void k3_00458A70(x32::Cpu& c) { k3a_00458A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00459EA0 = GAME_STDCALL(function_459EA0); extern "C" void k3_00459EA0(x32::Cpu& c) { k3a_00459EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00459FE0 = GAME_MEMBER(function_459FE0); extern "C" void k3_00459FE0(x32::Cpu& c) { k3a_00459FE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045A210 = GAME_MEMBER(MovieTrack_InsertActionSorted); extern "C" void k3_0045A210(x32::Cpu& c) { k3a_0045A210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045B100 = GAME_MEMBER(MovieEntityTrack_Construct); extern "C" void k3_0045B100(x32::Cpu& c) { k3a_0045B100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045B220 = GAME_MEMBER(MovieEntityTrack_Destroy); extern "C" void k3_0045B220(x32::Cpu& c) { k3a_0045B220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0045BD00 = GAME_MEMBER(MovieCameraTrack_Construct); extern "C" void k3_0045BD00(x32::Cpu& c) { k3a_0045BD00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
