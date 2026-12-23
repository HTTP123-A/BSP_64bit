// xphysicsc34ba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc34ba0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xphysicsc34ba0e {
namespace {
// C35400
// to polish: 8 places without a name
void DYN_ProfileNode_DeleteTree(DYN* self) {
    Object_11* object = pointer<Object_11>(at<s32>(self, 4));
    if (object != advance(object, self->field_8 * 4)) {
        do {
            exe::DYN_ProfileNode_DeleteTree(object->dyn_0);
            object = advance(object, 4);
        } while (addressOf(object) != u32(at<s32>(self, 4) + self->field_8 * 4));
    }
    if (self->field_28 >= 16u) exe::free(self->field_14);
    self->field_28 = 15u;
    self->field_24 = 0;
    part<u8>(self->field_14, 0) = 0;
    Object_11* object2 = pointer<Object_11>(at<s32>(self, 4));
    if (object2) exe::free_BF6989(object2);
    exe::free(self);
}

// C36C30
void DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints(DYN* self, Object_12* object, s32 arg2) {
    const s32 value = arg2 * 52;
    auto* object2 = as<Object_2>(advance(self, value + 4));
    if (at<s32>(self, value + 16) == 0) {
        auto* malloc = exe::malloc(16000);
        auto* object3 = as<Object_13>(&malloc->field_C);
        s32 value2 = 999;
        s32 value3{};
        for (;;) {
            object3->field_0.address = addressOf(&object3->field_4);
            object3 = advance(object3, 16);
            value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
        malloc->field_3E7C = value3;
        const u32 value_8 = object2->field_8;
        object2->field_C.address = addressOf(malloc);
        if (object2->field_4 == value_8) {
            const u32 value4 = value_8 * 2 + 2;
            object2->field_8 = value4;
            auto* new_ = exe::operator_new(value4 * 4);
            auto* p = new_;
            for (u32 i = 0u; i < object2->field_4; ++i) {
                if (p) p[i] = object2->field_0.get()[i];
            }
            auto* child_0 = object2->field_0.get();
            if (child_0) exe::free_BF6989(child_0);
            object2->field_0.address = addressOf(new_);
        }
        auto* p2 = as<Ref<Object_3>>(object2->field_0.get() + s32(object2->field_4));
        if (p2) (*p2).address = addressOf(malloc);
        ++object2->field_4;
    }
    auto* child_C = object2->field_C.get();
    auto* child_C2 = child_C->field_C.get();
    ++object2->field_20.field_10;
    object2->field_C.address = addressOf(child_C2);
    child_C->field_C.address = addressOf(&object2->field_20);
    child_C->field_8.address = object2->field_20.field_8.address;
    object2->field_20.field_8->field_C.address = addressOf(child_C);
    object2->field_20.field_8.address = addressOf(child_C);
    if (!object2->field_C) {
        auto* malloc2 = exe::malloc(16000);
        auto* object4 = as<Object_14>(&malloc2->field_C);
        s32 value5 = 999;
        s32 value6{};
        for (;;) {
            object4->field_0.address = addressOf(&object4->field_4);
            object4 = advance(object4, 16);
            value6 = value5 - 1;
            if (value5 == 1) break;
            value5 = value6;
        }
        malloc2->field_3E7C = value6;
        const u32 value_82 = object2->field_8;
        object2->field_C.address = addressOf(malloc2);
        if (object2->field_4 == value_82) {
            const u32 value7 = value_82 * 2 + 2;
            object2->field_8 = value7;
            auto* new_2 = exe::operator_new(value7 * 4);
            auto* p3 = new_2;
            for (u32 j = 0u; j < object2->field_4; ++j) {
                if (p3) p3[j] = object2->field_0.get()[j];
            }
            auto* child_02 = object2->field_0.get();
            if (child_02) exe::free_BF6989(child_02);
            object2->field_0.address = addressOf(new_2);
        }
        auto* p4 = as<Ref<Object_3>>(object2->field_0.get() + s32(object2->field_4));
        if (p4) (*p4).address = addressOf(malloc2);
        ++object2->field_4;
    }
    auto* child_C3 = object2->field_C.get();
    auto* child_C4 = child_C3->field_C.get();
    ++object2->field_20.field_10;
    object2->field_C.address = addressOf(child_C4);
    child_C3->field_C.address = addressOf(&object2->field_20);
    child_C3->field_8.address = object2->field_20.field_8.address;
    object2->field_20.field_8->field_C.address = addressOf(child_C3);
    object2->field_20.field_8.address = addressOf(child_C3);
    child_C->field_4.address = addressOf(object) | 1;
    child_C3->field_4.address = addressOf(object);
    at<s32>(object, arg2 * 4 + 32) = addressOf(child_C);
    object->items_2C[arg2].address = addressOf(child_C3);
}

// C36E20
// to polish: 5 places without a name
void DYN_SAPBroadPhaseManager2_InsertAxisEndpoints(DYN* self, Object_15* proxy, s32 axis) {
    at<float>(pointer<u8>(at<s32>(proxy, s32(addressOf(self)) * 4 + 32)), 0) = proxy->items_4[s32(addressOf(self))];
    proxy->items_2C[s32(addressOf(self))]->field_0 = at<float>(proxy, s32(addressOf(self)) * 4 + 16);
    Object_16* object = pointer<Object_16>(at<s32>(proxy, s32(addressOf(self)) * 4 + 32));
    auto* child_8 = object->field_8.get();
    Object_16* object2 = pointer<Object_16>(s32(addressOf(self)) * 52 + axis + 20);
    const float x_0 = object->field_0;
    if (child_8 != object2) {
        while (child_8->field_0 > x_0) {
            child_8 = child_8->field_8.get();
            if (child_8 == object2) break;
        }
    }
    auto* child_C = child_8->field_C.get();
    if (object != child_C && child_C->field_8.get() != object) {
        object->field_8->field_C.address = object->field_C.address;
        object->field_C->field_8.address = object->field_8.address;
        object->field_C.address = addressOf(child_C);
        object->field_8.address = child_C->field_8.address;
        child_C->field_8->field_C.address = addressOf(object);
        child_C->field_8.address = addressOf(object);
    }
    auto* child_2C = proxy->items_2C[s32(addressOf(self))].get();
    auto* child_82 = child_2C->field_8.get();
    const float x_02 = child_2C->field_0;
    if (child_82 != object2) {
        while (child_82->field_0 > x_02) {
            child_82 = child_82->field_8.get();
            if (child_82 == object2) break;
        }
    }
    auto* child_C2 = child_82->field_C.get();
    if (child_2C == child_C2 || child_C2->field_8.get() == child_2C) return;
    child_2C->field_8->field_C.address = child_2C->field_C.address;
    child_2C->field_C->field_8.address = child_2C->field_8.address;
    child_2C->field_C.address = addressOf(child_C2);
    child_2C->field_8.address = child_C2->field_8.address;
    child_C2->field_8->field_C.address = addressOf(child_2C);
    child_C2->field_8.address = addressOf(child_2C);
}

// C37290
void DYN_SAPProxy_AppendPair(Object_17* object, s32 arg1) {
    const u32 value_44 = object->field_44;
    if (object->field_40 == value_44) {
        const u32 value = value_44 * 2 + 2;
        object->field_44 = value;
        auto* new_ = exe::operator_new(value * 4);
        auto* p = new_;
        for (u32 i = 0u; i < object->field_40; ++i) {
            if (p) p[i] = object->field_3C.get()[i];
        }
        auto* child_3C = object->field_3C.get();
        if (child_3C) exe::free_BF6989(child_3C);
        object->field_3C.address = addressOf(new_);
    }
    auto* p2 = object->field_3C.get() + s32(object->field_40);
    if (p2) *p2 = arg1;
    ++object->field_40;
}

// C37300
// to polish: 2 places without a name
s32 DYN_SAPProxy_FindPair(Object_18* eaxProxy, Object_19* stackProxy) {
    const s32 value_40 = stackProxy->field_40;
    const s32 value_402 = eaxProxy->field_40;
    if (value_40 >= value_402) {
        if (value_402 > 0) {
            auto* child_3C = eaxProxy->field_3C.get();
            auto* object = child_3C;
            s32 value = 0;
            do {
                Object_21* child_0 = pointer<Object_21>(object->items_0[0]);
                if (child_0->field_0.get() == stackProxy || child_0->field_4.get() == stackProxy) return at<s32>(child_3C, value * 4);
                ++value;
                object = advance(object, 4);
            } while (value < value_402);
        }
    }
    else if (value_40 > 0) {
        auto* child_3C2 = stackProxy->field_3C.get();
        auto* object2 = child_3C2;
        s32 value2 = 0;
        do {
            Object_23* child_02 = pointer<Object_23>(object2->items_0[0]);
            if (child_02->field_0.get() == eaxProxy || child_02->field_4.get() == eaxProxy) return at<s32>(child_3C2, value2 * 4);
            ++value2;
            object2 = advance(object2, 4);
        } while (value2 < value_40);
    }
    return 0;
}

// C375F0
// to be polished: plain form, because: lock
void enter_C375F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp -= 0xCu;
    push(c, ebx);
    push(c, ebp);
    ebp = memory<u32>(game::exe::var::imports::enterCriticalSection);
    push(c, edi);
    esp = esp;
atC37600:
    eax = memory<u32>(esi + 0x354);
    ecx = memory<u32>(esi + 0x350);
    push(c, 0xFFFFFFFFu);
    push(c, 0);
    edx = esp + 0x18;
    push(c, edx);
    push(c, 2);
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x24) = ecx;
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_WaitForMultipleObjects), game::exe::fn::ai::DYN_TaskManager_WorkerLoop_00C375F0 + 0x35);
    if (eax == 0) goto atC37670;
    ebx = esi + 0x18;
    push(c, ebx);
    enter(c, esp, ebp, game::exe::fn::ai::DYN_TaskManager_WorkerLoop_00C375F0 + 0x3F);
    eax = memory<u32>(esi + 0x10);
    ecx = memory<u32>(esi + 0xC);
    edi = memory<u32>(ecx + eax * 4 - 4);
    memory<u32>(esi + 0x10) += 0xFFFFFFFFu;
    push(c, ebx);
    enter(c, esp, memory<u32>(game::exe::var::imports::leaveCriticalSection), game::exe::fn::ai::DYN_TaskManager_WorkerLoop_00C375F0 + 0x54);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ai::DYN_TaskManager_WorkerLoop_00C375F0 + 0x5C);
    ecx = memory<u32>(edi + 4);
    edx = esi + ecx * 4 + 0x30;
    eax |= 0xFFFFFFFFu;
    { const u32 old = u32(_InterlockedExchangeAdd(&memory<WinLong>(edx), WinLong(eax))); eax = old; }
    --eax;
    if (eax != 0) goto atC37600;
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esi + ecx * 4 + 0x1C0);
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::import::kernel32_SetEvent), game::exe::fn::ai::DYN_TaskManager_WorkerLoop_00C375F0 + 0x7E);
    goto atC37600;
atC37670:
    edi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 4; return;
}

// C37690
void DYN_TaskManager_SetWorkerCount(Object_24* object, u32 arg1) {
    if (object->field_4 != 0u) {
        call(imported(kImport_SetEvent), 0, {object->field_354});
        call(imported(kImport_WaitForMultipleObjects), 0, {object->field_4, object->field_0, 1, -1});
        call(imported(kImport_ResetEvent), 0, {object->field_354});
        exe::free_BF6989(object->field_0);
        object->field_0.address = 0;
    }
    object->field_4 = arg1;
    if (arg1 != 0u) {
        object->field_0.address = addressOf(exe::operator_new((highProductUnsigned(arg1, 4u) != 0u ? -1 : 0) | arg1 * 4));
        void* p = &object->field_8;
        u32 value = 0u;
        do {
            const s32 result = exe::function_C03BC4(0, 0, kFunction_DYN_TaskManager_WorkerEntry, object, 0, p);
            object->field_0.get()[s32(value)] = result;
            call(imported(kImport_SetThreadPriority), 0, {object->field_0.get()[s32(value)], 2});
            ++value;
        } while (value < arg1);
    }
}

// C37740
Object_24* DYN_TaskManager_Construct(Object_24* object, u32 arg2) {
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    call(imported(kImport_InitializeCriticalSectionAndSpinCount), 0, {&object->field_18, 10000});
    object->field_350 = call<s32>(imported(kImport_CreateSemaphoreA), 0, {0, 0, 1000, 0});
    object->field_354 = call<s32>(imported(kImport_CreateEventA), 0, {0, 1, 0, 0});
    auto* object2 = &object->field_1C0;
    s32 value = 100;
    for (;;) {
        at<s32>(object2, -400) = 0;
        object2->field_0 = call<s32>(imported(kImport_CreateEventA), 0, {0, 0, 0, 0});
        object2 = advance(object2, 4);
        const s32 value2 = value - 1;
        if (value == 1) {
            object->field_4 = 0u;
            exe::DYN_TaskManager_SetWorkerCount(object, arg2);
            return object;
        }
        value = value2;
    }
}

// C37860
void DynMath_Barycentric(DynMath* self, float* vOut, float* wOut, float x0, float y0, float x1, float y1, float x2, float y2, float px, float py) {
    const float x = x1 - x0;
    const float x3 = y1 - y0;
    const float x4 = y2 - y0;
    const float x5 = x2 - x0;
    const float x6 = px - x0;
    const float x7 = py - y0;
    const float x8 = x4 * x3 + x5 * x;
    const float x9 = x4 * x4 + x5 * x5;
    const float x10 = x * x + x3 * x3;
    const float x11 = x3 * x7 + x * x6;
    const float x12 = x5 * x6 + x4 * x7;
    const float x13 = x9 * x10 - x8 * x8;
    const float x14 = (x9 * x11 - x12 * x8) / x13;
    *wOut = x14;
    const float x15 = (x10 * x12 - x8 * x11) / x13;
    self->field_0 = x15;
    *vOut = 1.0f - x14 - x15;
}

// ---- functions whose arguments come in registers
void enter_C36E20(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_SAPBroadPhaseManager2_InsertAxisEndpoints(incoming<DYN*>(c.ecx), incoming<Object_15*>(c.eax), incomingArgument<s32>(c, 0)); }); }
void enter_C37290(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_SAPProxy_AppendPair(incoming<Object_17*>(c.esi), incomingArgument<s32>(c, 0)); }); }
void enter_C37300(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_SAPProxy_FindPair(incoming<Object_18*>(c.eax), incomingArgument<Object_19*>(c, 0)); }); }
void enter_C37690(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_TaskManager_SetWorkerCount(incoming<Object_24*>(c.esi), incomingArgument<u32>(c, 0)); }); }
void enter_C37860(Cpu& c) { enterPrivate(c, 8, [&] { return DynMath_Barycentric(incoming<DynMath*>(c.ecx), incoming<float*>(c.edx), incoming<float*>(c.eax), incomingArgument<float>(c, 0), incomingArgument<float>(c, 1), incomingArgument<float>(c, 2), incomingArgument<float>(c, 3), incomingArgument<float>(c, 4), incomingArgument<float>(c, 5), incomingArgument<float>(c, 6), incomingArgument<float>(c, 7)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::DYN_ProfileNode_DeleteTree_00C35400), "auto_physics", "DYN_ProfileNode_DeleteTree", GAME_MEMBER(DYN_ProfileNode_DeleteTree)},
    {EXE_ROW(fn::other::DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints), "auto_physics", "DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints", GAME_MEMBER(DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints)},
    {s32(game::exe::fn::other::DYN_SAPBroadPhaseManager2_InsertAxisEndpoints_00), "auto_physics", "DYN_SAPBroadPhaseManager2_InsertAxisEndpoints", enter_C36E20},
    {s32(game::exe::fn::other::DYN_SAPProxy_AppendPair_00C37290), "auto_physics", "DYN_SAPProxy_AppendPair", enter_C37290},
    {s32(game::exe::fn::other::DYN_SAPProxy_FindPair_00C37300), "auto_physics", "DYN_SAPProxy_FindPair", enter_C37300},
    {s32(game::exe::fn::ai::DYN_TaskManager_WorkerLoop_00C375F0), "auto_physics", "DYN_TaskManager_WorkerLoop", enter_C375F0},
    {s32(game::exe::fn::ai::DYN_TaskManager_SetWorkerCount_00C37690), "auto_physics", "DYN_TaskManager_SetWorkerCount", enter_C37690},
    {EXE_ROW(fn::physics::DYN_TaskManager_Construct), "auto_physics", "DYN_TaskManager_Construct", GAME_STDCALL(DYN_TaskManager_Construct)},
    {s32(game::exe::fn::other::BSP_DynMath_Barycentric_00C37860), "auto_physics", "DynMath_Barycentric", enter_C37860},
};
extern "C" const x32::Fn k3a_00C35400 = GAME_MEMBER(DYN_ProfileNode_DeleteTree); extern "C" void k3_00C35400(x32::Cpu& c) { k3a_00C35400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00C36C30 = GAME_MEMBER(DYN_SAPBroadPhaseManager2_AllocateAxisEndpoints); extern "C" void k3_00C36C30(x32::Cpu& c) { k3a_00C36C30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00C375F0 = &::game::xphysicsc34ba0e::enter_C375F0; extern "C" void k3_00C375F0(x32::Cpu& c) { k3a_00C375F0(c); }   // K3 direct target (batch 6: adapter of this module)
