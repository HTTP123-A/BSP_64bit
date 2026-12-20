// xscene479f10_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene479f10_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene479f10 {
namespace {
// 479F10
ClassEntity37* function_479F10(VehicleVisualEntity* self, s32 extra, u32 arg1) {
    auto* classEntity37 = as<ClassEntity37>(advance(self, -36));
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free(classEntity37);
    return classEntity37;
}

// 479F20
ClassEntity37* function_479F20(VehicleVisualEntity* self, s32 extra, u32 arg1) {
    auto* classEntity37 = as<ClassEntity37>(advance(self, -16));
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free(classEntity37);
    return classEntity37;
}

// 47E540
Transform* Transform_InitTranslation(Transform* self, Vec3* translation) {
    self->parent = translation->x;
    self->vtable = 1.0f;
    const float y = translation->y;
    self->field_4 = 0.0f;
    self->firstChild = y;
    self->capturedTarget = 0.0f;
    const float z = translation->z;
    self->admittedProfile = 0.0f;
    self->field_38 = z;
    self->field_10 = 0.0f;
    self->field_14 = 1.0f;
    self->field_18 = 0.0f;
    self->field_1C = 0.0f;
    self->field_20 = 0.0f;
    self->field_24 = 0.0f;
    self->field_28 = 1.0f;
    self->field_2C = 0.0f;
    self->nextSibling = 1.0f;
    return self;
}

// 47EAC0
s32 function_47EAC0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 47F180
s32 function_47F180() {
    return 0;
}

// 47F2F0
void function_47F2F0(u32) {

}

// 47F300
s32 function_47F300() {
    return 1;
}

// 47F310
Landscape* function_47F310(Landscape* self) {
    return self;
}

// 47F320
Landscape* function_47F320(Landscape* self) {
    return self;
}

// 47F9C0
Record4C* Record4C_CopyAssign(Record4C* self, Object_8* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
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
    self->field_38 = object->field_38;
    self->field_3C = object->field_3C;
    self->field_40 = object->field_40;
    self->field_44 = object->field_44;
    self->field_48 = object->field_48;
    return self;
}

// 47FC30
// to polish: 11 places without a name
void STL_Pod18Range_Copy(float* to, float* to2, Object_9* object) {
    if (to != to2) {
        auto* object2 = as<Object_10>(advance(object, 20));
        auto* object3 = as<Object_11>(to + 5);
        for (;;) {
            auto* p = to + 6;
            object->field_0 = *to;
            object = advance(object, 24);
            object2 += 6;
            at<float>(object2, -40) = at<float>(object3, -16);
            object3 = advance(object3, 24);
            at<float>(object2, -36) = at<float>(object3, -36);
            at<float>(object2, -32) = at<float>(object3, -32);
            at<float>(object2, -28) = at<float>(object3, -28);
            at<float>(object2, -24) = at<float>(object3, -24);
            if (p == to2) break;
            to = p;
        }
    }
}

// 4803A0
s32 function_4803A0(Object_12* self, s32 arg1) {
    const u32 first = at<u32>(self, 4);
    if (!first || u32(arg1) >= u32(s32(at<u32>(self, 8) - first) / 12)) call(::game::exe::fn::crt::invalidParameter, 0);
    return s32(u32(self->field_4) + u32(arg1) * 12u);
}

// 481D40
Vector3* Vector3_ComponentMax(Vector3* self, Vec3* to, Vec3* to2) {
    const float z = to->z;
    float z2 = to2->z;
    if (z > z2) z2 = z;
    const float y = to->y;
    float y2 = to2->y;
    if (y > y2) y2 = y;
    const float x = to->x;
    const float x2 = to2->x;
    if (!(x > x2)) {
        self->field_0 = x2;
        self->field_4 = y2;
        self->field_8 = z2;
        return self;
    }
    self->field_0 = x;
    self->field_4 = y2;
    self->field_8 = z2;
    return self;
}

// 483950
s32 STL_Record54Range_Copy(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 84;
    const s32 value2 = value * 84 + arg3;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 84) exe::Record54_CopyAssign(i + value3, i);
    return value2;
}

// 4839B0
s32 STL_Record4CRange_Copy(Object_8* object, Object_8* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 76;
    const s32 value2 = value * 76 + arg3;
    const s32 value3 = arg3 - s32(addressOf(object));
    for (; object != object2; ++object) exe::Record4C_CopyAssign(advance(object, value3), object);
    return value2;
}

// 483DF0
s32 STL_Record54Range_CopyBackward(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 84;
    const s32 value2 = arg3 - value * 84;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 84;
            exe::Record54_CopyAssign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 483E40
s32 STL_Record4CRange_CopyBackward(Object_8* object, Object_8* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 76;
    const s32 value2 = arg3 - value * 76;
    if (object != object2) {
        const s32 value3 = arg3 - s32(addressOf(object2));
        do {
            --object2;
            exe::Record4C_CopyAssign(advance(object2, value3), object2);
        } while (object2 != object);
    }
    return value2;
}

// 4841A0
// to polish: 9 places without a name
Object_14* STL_Pod18Range_UninitializedCopy(float* self, float* last, Object_14* destination, u32, u32, u32) {
    auto* object = as<Object_15>(advance(destination, 20));
    auto* object2 = as<Object_16>(self + 5);
    for (; self != last; self += 6) {
        if (destination) {
            destination->field_0 = *self;
            at<float>(object, -16) = at<float>(object2, -16);
            at<float>(object, -12) = at<float>(object2, -12);
            at<float>(object, -8) = at<float>(object2, -8);
            at<float>(object, -4) = at<float>(object2, -4);
            object->field_0 = object2->field_0;
        }
        destination = advance(destination, 24);
        object = advance(object, 24);
        object2 = advance(object2, 24);
    }
    return destination;
}

// 486500
s32 function_486500(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + arg3;
    if (value > 0) exe::memmove_s(arg3, value2, arg1, value2);
    return value3;
}

// 4867C0
s32 function_4867C0(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + arg3;
    if (value > 0) exe::memmove_s(arg3, value2, arg1, value2);
    return value3;
}

// 486850
s32 STL_TagDispatch(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Pod18Range_Copy(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 24;
    return arg3 + value * 24;
}

// 487450
ClassEntity37* function_487450(ClassEntity37* self, s32 extra, u32 arg1) {
    auto* classEntity37 = advance(self, -36);
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free(classEntity37);
    return classEntity37;
}

// 487460
ClassEntity37* function_487460(ClassEntity37* self, s32 extra, u32 arg1) {
    auto* classEntity37 = advance(self, -16);
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free(classEntity37);
    return classEntity37;
}

// 488430
void thunk_STL_List_Tidy(Object_17* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free_BF65AC(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::free_BF65AC(self->field_4);
    self->field_4.address = 0;
}

// 488520
void ObserverSlot_ReleaseIfSubject(PlaneDebrisSpawner* self, Object_20* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// ---- functions whose arguments come in registers
void enter_479F10(Cpu& c) { enterPrivate(c, 1, [&] { return function_479F10(incoming<VehicleVisualEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_479F20(Cpu& c) { enterPrivate(c, 1, [&] { return function_479F20(incoming<VehicleVisualEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_487450(Cpu& c) { enterPrivate(c, 1, [&] { return function_487450(incoming<ClassEntity37*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_487460(Cpu& c) { enterPrivate(c, 1, [&] { return function_487460(incoming<ClassEntity37*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::scene::fn_479F10), "lanec_scene", "function_479F10", enter_479F10},
    {s32(game::exe::fn::scene::fn_479F20), "lanec_scene", "function_479F20", enter_479F20},
    {EXE_ROW(fn::app::BSP_Transform_InitTranslation_0047e540), "lanec_scene", "Transform_InitTranslation", GAME_REGISTERS(Transform_InitTranslation)},
    {EXE_ROW(fn::ships::fn_47EAC0), "lanec_scene", "function_47EAC0", GAME_MEMBER(function_47EAC0)},
    {EXE_ROW(fn::scene::function_47F180), "lanec_scene", "function_47F180", GAME_STDCALL(function_47F180)},
    {EXE_ROW(fn::scene::function_47F2F0), "lanec_scene", "function_47F2F0", GAME_STDCALL(function_47F2F0)},
    {EXE_ROW(fn::scene::function_47F300), "lanec_scene", "function_47F300", GAME_STDCALL(function_47F300)},
    {EXE_ROW(fn::scene::function_47F310), "lanec_scene", "function_47F310", GAME_MEMBER(function_47F310)},
    {EXE_ROW(fn::scene::function_47F320), "lanec_scene", "function_47F320", GAME_MEMBER(function_47F320)},
    {EXE_ROW(fn::other::BSP_Record4C_CopyAssign_0047F9C0), "lanec_scene", "Record4C_CopyAssign", GAME_MEMBER(Record4C_CopyAssign)},
    {EXE_ROW(fn::other::STL_Pod18Range_Copy_0047fc30), "lanec_scene", "STL_Pod18Range_Copy", GAME_CDECL(STL_Pod18Range_Copy)},
    {EXE_ROW(fn::menu::fn_4803A0), "lanec_scene", "function_4803A0", GAME_MEMBER(function_4803A0)},
    {EXE_ROW(fn::scene::Vector3_ComponentMax), "lanec_scene", "Vector3_ComponentMax", GAME_REGISTERS(Vector3_ComponentMax)},
    {EXE_ROW(fn::other::STL_Record54Range_Copy_00483950), "lanec_scene", "STL_Record54Range_Copy", GAME_CDECL(STL_Record54Range_Copy)},
    {EXE_ROW(fn::other::STL_Record4CRange_Copy_004839B0), "lanec_scene", "STL_Record4CRange_Copy", GAME_CDECL(STL_Record4CRange_Copy)},
    {EXE_ROW(fn::scene::STL_Record54Range_CopyBackward), "lanec_scene", "STL_Record54Range_CopyBackward", GAME_CDECL(STL_Record54Range_CopyBackward)},
    {EXE_ROW(fn::scene::STL_Record4CRange_CopyBackward), "lanec_scene", "STL_Record4CRange_CopyBackward", GAME_CDECL(STL_Record4CRange_CopyBackward)},
    {EXE_ROW(fn::app::STL_Pod18Range_UninitializedCopy_004841a0), "lanec_scene", "STL_Pod18Range_UninitializedCopy", GAME_REGISTERS(STL_Pod18Range_UninitializedCopy)},
    {EXE_ROW(fn::ships::fn_486500), "lanec_scene", "function_486500", GAME_CDECL(function_486500)},
    {EXE_ROW(fn::ships::fn_4867C0), "lanec_scene", "function_4867C0", GAME_CDECL(function_4867C0)},
    {EXE_ROW(fn::other::STL_TagDispatch_00486850), "lanec_scene", "STL_TagDispatch", GAME_CDECL(STL_TagDispatch)},
    {s32(game::exe::fn::scene::fn_487450), "lanec_scene", "function_487450", enter_487450},
    {s32(game::exe::fn::scene::fn_487460), "lanec_scene", "function_487460", enter_487460},
    {EXE_ROW(fn::other::thunk_STL_List_Tidy_00485430), "lanec_scene", "thunk_STL_List_Tidy", GAME_MEMBER(thunk_STL_List_Tidy)},
    {EXE_ROW(fn::scene::ObserverSlot_ReleaseIfSubject), "lanec_scene", "ObserverSlot_ReleaseIfSubject", GAME_MEMBER(ObserverSlot_ReleaseIfSubject)},
};
extern "C" const x32::Fn k3a_0047E540 = GAME_REGISTERS(Transform_InitTranslation); extern "C" void k3_0047E540(x32::Cpu& c) { k3a_0047E540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047EAC0 = GAME_MEMBER(function_47EAC0); extern "C" void k3_0047EAC0(x32::Cpu& c) { k3a_0047EAC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047F9C0 = GAME_MEMBER(Record4C_CopyAssign); extern "C" void k3_0047F9C0(x32::Cpu& c) { k3a_0047F9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0047FC30 = GAME_CDECL(STL_Pod18Range_Copy); extern "C" void k3_0047FC30(x32::Cpu& c) { k3a_0047FC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004803A0 = GAME_MEMBER(function_4803A0); extern "C" void k3_004803A0(x32::Cpu& c) { k3a_004803A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00483950 = GAME_CDECL(STL_Record54Range_Copy); extern "C" void k3_00483950(x32::Cpu& c) { k3a_00483950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004839B0 = GAME_CDECL(STL_Record4CRange_Copy); extern "C" void k3_004839B0(x32::Cpu& c) { k3a_004839B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004841A0 = GAME_REGISTERS(STL_Pod18Range_UninitializedCopy); extern "C" void k3_004841A0(x32::Cpu& c) { k3a_004841A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00486500 = GAME_CDECL(function_486500); extern "C" void k3_00486500(x32::Cpu& c) { k3a_00486500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004867C0 = GAME_CDECL(function_4867C0); extern "C" void k3_004867C0(x32::Cpu& c) { k3a_004867C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00486850 = GAME_CDECL(STL_TagDispatch); extern "C" void k3_00486850(x32::Cpu& c) { k3a_00486850(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
