// xscene48ee90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene48ee90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene48ee90e {
namespace {
// 48EE90
// to polish: 3 places without a name
void TrafficPathSet_Destruct(TrafficPathSet* self) {
    self->field_0 = kTable_SoldierType;
    while (self->field_C != 0) {
        const s32 value_C = self->field_C;
        auto* data = self->field_8.data.get();
        Ref<Object_4>* p = pointer<Ref<Object_4>>(at<s32>(data, value_C * 4 + -4));
        auto* p2 = as<s32>(advance(data, value_C * 4 + -4));
        if (p) {
            auto* p3 = (*p).get();
            if (p3) {
                letGo(p3);
                (*p).address = 0;
            }
            exe::free(p);
            *p2 = 0;
        }
        const s32 value_C2 = self->field_C;
        if (value_C2 != 0) self->field_C = value_C2 - 1;
    }
    auto* podPointerArray = &self->field_8;
    exe::PodPointerArray_Resize(podPointerArray, 0);
    exe::free_BF6989(podPointerArray->data);
}

// 48F5D0
float ScenePropertyBag_GetFloatOrDefault(ScenePropertyBag* self, s32 extra, s32 arg1, float x2) {
    if (!exe::ScenePropertyBag_Contains(self, extra, arg1)) return x2;
    auto* find = exe::ScenePropertyBag_Find(self, arg1);
    if (find->field_4 != 1) return float(s32(bitsOf(find->field_C)));
    return find->field_C;
}

// 4902B0
void function_4902B0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 490D50
void function_490D50() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 491070
s32 function_491070(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_Tree_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 491100
void function_491100() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 4913B0
void function_4913B0(s32 arg1, Object_9* object, u32 arg3, u32, Object_9* object2, u32 arg6, u8* to) {
    for (;;) {
        if (object == object2 && arg3 == arg6) return;
        ::game::checked::checkIterator(arg1 != 0);
        if (*to == 0) {
            ::game::checked::checkIterator(arg1 && object);
            const u32 first = at<u32>(u32(arg1), 8);
            ::game::checked::checkIteratorRange(first, at<u32>(u32(arg1), 12));
            ::game::checked::checkIterator((u32(s32(addressOf(object) - first) >> 2) << 5) + arg3 < at<u32>(u32(arg1), 0));
            object->field_0 = object->field_0 & ~s32(1u << s32(arg3 & 0x1Fu));
        }
        else {
            ::game::checked::checkIterator(arg1 && object);
            const u32 first = at<u32>(u32(arg1), 8);
            ::game::checked::checkIteratorRange(first, at<u32>(u32(arg1), 12));
            ::game::checked::checkIterator((u32(s32(addressOf(object) - first) >> 2) << 5) + arg3 < at<u32>(u32(arg1), 0));
            object->field_0 = object->field_0 | (1u << s32(arg3 & 0x1Fu));
        }
        const u32 first = at<u32>(u32(arg1), 8);
        ::game::checked::checkIteratorRange(first, at<u32>(u32(arg1), 12));
        ::game::checked::checkIterator((u32(s32(addressOf(object) - first) >> 2) << 5) + arg3 + 1 <= at<u32>(u32(arg1), 0));
        if (arg3 >= 31u) {
            object = advance(object, 4);
            arg3 = 0u;
        }
        else {
            ++arg3;
        }
    }
}

// 494EF0
void function_494EF0(s32 value, Object_10* object) {
    if (object->field_1D == 0) {
        for (;;) {
            exe::function_494EF0(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::TrafficStringPair_Destroy(&object->field_C);
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

// 495BA0
void function_495BA0(Object_12* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    Object_13& local = argumentObject<Object_13>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 24;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 24;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        ::game::checked::checkIteratorRange(value_4, value_8);
        exe::STL_Vector_InsertN_Pod18(self, self, value_8, s32(arg1) - value3, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        const u32 value5 = (value_82 - value_4) / 24;
        if (arg1 < value5) {
            ::game::checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            ::game::checked::checkIteratorRange(value_42, self->field_8);
            const s32 value6 = s32(u32(value_42) + arg1 * 24);
            local.field_4 = value_42;
            ::game::checked::checkIteratorPoint(self, value6);
            exe::STL_inst(self, &local, self, value6, self, value_82);
        }
    }
}

// 496580
Object_14* function_496580(Object_14* self, Object_15* object) {
    const s32 value_4 = object->field_4;
    auto* bad_alloc_std = value_4 != 0 ? pointer<Bad_alloc_std>(object->field_8 - value_4 >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_491100();
    const s32 result = exe::function_47EC60(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = object->field_8;
    ::game::checked::checkIteratorRange(object->field_4, value_8);
    const s32 value_42 = object->field_4;
    ::game::checked::checkIteratorRange(value_42, object->field_8);
    const s32 value_43 = self->field_4;
    const s32 value = value_8 - value_42 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + value_43;
    if (value != 0) exe::memmove_s(value_43, value2, value_42, value2);
    self->field_8 = value3;
    return self;
}

// 496670
s32 function_496670(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    Object_19 local3{};
    local3.field_0 = 0;
    local3.field_4 = arg9;
    local3.field_8 = arg10;
    ::game::checked::checkIterator(arg8 != 0);
    local3.field_0 = arg8;
    Object_18 local2{};
    local2.field_0 = 0;
    local2.field_4 = arg6;
    local2.field_8 = arg7;
    ::game::checked::checkIterator(arg5 != 0);
    local2.field_0 = arg5;
    Object_17 local{};
    local.field_0 = 0;
    local.field_4 = arg3;
    local.field_8 = arg4;
    ::game::checked::checkIterator(arg2 != 0);
    local.field_0 = arg2;
    const s32 value_0 = local3.field_0;
    const s32 value_4 = local3.field_4;
    const s32 value_8 = local3.field_8;
    exe::function_494770(arg1, local.field_0, local.field_4, local.field_8, local2.field_0, local2.field_4, local2.field_8, value_0, value_4, value_8);
    return arg1;
}

// 496920
ListChildNode* ListChildNode_Construct(ListChildNode* self, ListChildNode* listChildNode) {
    Ref<ListChildNode> local{};
    local.address = addressOf(listChildNode);
    auto* length_error_std = &self->field_C;
    self->field_0 = kTable_ListNode;
    length_error_std->field_4.address = addressOf(exe::STL_TrafficGroupList_AllocateSentinel());
    length_error_std->field_8 = 0;
    auto* local2 = local.get();
    self->listChildNode_8.address = addressOf(local2);
    self->field_4 = 0;
    if (local2) {
        auto* child_4 = local2->field_C.field_4.get();
        auto* child_42 = child_4->field_4.get();
        local.address = addressOf(self);
        auto* result = exe::function_485880(child_4, child_42, &local);
        exe::function_48FD20(&local2->field_C, 1);
        child_4->field_4.address = addressOf(result);
        (*result->field_4.get()).address = addressOf(result);
    }
    self->field_18 = -1e+10f;
    self->field_1C = 1.0f;
    return self;
}

// ---- functions whose arguments come in registers
void enter_48F5D0(Cpu& c) { enterPrivate(c, 2, [&] { return ScenePropertyBag_GetFloatOrDefault(incoming<ScenePropertyBag*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<float>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TrafficPathSet_Destruct), "auto_scene", "TrafficPathSet_Destruct", GAME_MEMBER(TrafficPathSet_Destruct)},
    {s32(game::exe::fn::other::BSP_ScenePropertyBag_GetFloatOrDefault), "auto_scene", "ScenePropertyBag_GetFloatOrDefault", enter_48F5D0},
    {EXE_ROW(fn::scene::fn_4902B0), "auto_scene", "function_4902B0", GAME_STDCALL(function_4902B0)},
    {EXE_ROW(fn::scene::fn_490D50), "auto_scene", "function_490D50", GAME_STDCALL(function_490D50)},
    {EXE_ROW(fn::scene::function_491070), "auto_scene", "function_491070", GAME_STDCALL(function_491070)},
    {EXE_ROW(fn::scene::fn_491100), "auto_scene", "function_491100", GAME_STDCALL(function_491100)},
    {EXE_ROW(fn::scene::fn_4913B0), "auto_scene", "function_4913B0", GAME_CDECL(function_4913B0)},
    {EXE_ROW(fn::scene::fn_494EF0), "auto_scene", "function_494EF0", GAME_MEMBER(function_494EF0)},
    {EXE_ROW(fn::scene::function_495BA0), "auto_scene", "function_495BA0", GAME_MEMBER(function_495BA0)},
    {EXE_ROW(fn::scene::fn_496580), "auto_scene", "function_496580", GAME_MEMBER(function_496580)},
    {EXE_ROW(fn::scene::fn_496670), "auto_scene", "function_496670", GAME_CDECL(function_496670)},
    {EXE_ROW(fn::other::BSP_ListChildNode_Construct), "auto_scene", "ListChildNode_Construct", GAME_MEMBER(ListChildNode_Construct)},
};
extern "C" const x32::Fn k3a_004902B0 = GAME_STDCALL(function_4902B0); extern "C" void k3_004902B0(x32::Cpu& c) { k3a_004902B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00490D50 = GAME_STDCALL(function_490D50); extern "C" void k3_00490D50(x32::Cpu& c) { k3a_00490D50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00491100 = GAME_STDCALL(function_491100); extern "C" void k3_00491100(x32::Cpu& c) { k3a_00491100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004913B0 = GAME_CDECL(function_4913B0); extern "C" void k3_004913B0(x32::Cpu& c) { k3a_004913B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00494EF0 = GAME_MEMBER(function_494EF0); extern "C" void k3_00494EF0(x32::Cpu& c) { k3a_00494EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00496580 = GAME_MEMBER(function_496580); extern "C" void k3_00496580(x32::Cpu& c) { k3a_00496580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00496670 = GAME_CDECL(function_496670); extern "C" void k3_00496670(x32::Cpu& c) { k3a_00496670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00496920 = GAME_MEMBER(ListChildNode_Construct); extern "C" void k3_00496920(x32::Cpu& c) { k3a_00496920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0048F5D0 = &::game::xscene48ee90e::enter_48F5D0; extern "C" void k3_0048F5D0(x32::Cpu& c) { k3a_0048F5D0(c); }   // K3 direct target (batch 6: adapter of this module)
