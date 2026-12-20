// xscene4c44d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4c44d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene4c44d0 {
namespace {
// 4C44D0
Object_48* function_4C44D0(Object_47* self, Object_48* object) {
    const s32 value_8 = self->field_8;
    const u32 value_4 = at<u32>(self, 4);
    object->field_0.address = 0;
    if (u32(value_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    object->field_0.address = addressOf(self);
    object->field_4 = value_8;
    return object;
}

// 4CE580
void TMPL_RefPtrRange_Release(Object_49* self, Object_49* object, u32, u32) {
    if (self != object) {
        const s32 global_CE2220 = g_CE2220;
        do {
            auto* child_0 = self->field_0.get();
            if (child_0) {
                if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                self->field_0.address = 0;
            }
            self = advance(self, 4);
        } while (self != object);
    }
}

// 552C50
Object_39* STL_InputDeviceTree_Max(Object_39* self) {
    auto* child_8 = self->field_8.get();
    if (child_8->field_99 != 0) return self;
    for (;;) {
        auto* child_82 = child_8->field_8.get();
        if (child_82->field_99 != 0) return child_8;
        child_8 = child_82;
    }
}

// 6A6900
s32 STL_Tree_MapIndex_StringControllerNames_N24(Object_1* self, s32 arg1) {
    s32 n24 = exe::STL_Tree_Lbound_StrKeyCI_N24(self, arg1);
    u32 local[2]{};
    u32 local2[2]{};
    struct { Object_2 part; u8 rest[16]; } local3_{};
    Object_2& local3 = local3_.part;
    if (self == nullptr) call(::game::exe::fn::crt::invalidParameter, 0);
    if (n24 == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, n24 + 12)) {
        auto* n1C = exe::STL_Tree_AllocateHeadNode_N1C();
        local3.field_4.address = addressOf(n1C);
        n1C->field_19 = 1;
        auto* child_4 = local3.field_4.get();
        child_4->field_4.address = addressOf(child_4);
        auto* child_42 = local3.field_4.get();
        child_42->field_0.address = addressOf(child_42);
        auto* child_43 = local3.field_4.get();
        child_43->field_8.address = addressOf(child_43);
        local3.field_8 = 0;
        auto* n242 = exe::STL_Tree_InsertHint_StringControllerNames_N24(self, local, self, n24, exe::STL_StringControllerNamesPair_Construct(&local3.field_C, arg1, &local3));
        self = n242->field_0.get();
        n24 = n242->field_4;
        exe::STL_ControllerNamePair_Destroy(&local3.field_C);
        auto* child_44 = local3.field_4.get();
        exe::STL_IntStringTree_EraseRange_N1C(&local3, local2, &local3, child_44->field_0, &local3, child_44);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    if (!self) call(::game::exe::fn::crt::invalidParameter, 0);
    if (n24 == self->field_4) call(::game::exe::fn::crt::invalidParameter, 0);
    return n24 + 20;
}

// 6A6C60
s32 STL_inst(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i >> 4) * 16 + arg3;
    const s32 value2 = arg3 - i;
    for (; i != arg2; i += 16) exe::STL_Vector_Assign_StringVector16(i + value2, i);
    return value;
}

// 6A6CA0
void STL_FillObjects(s32 i, s32 arg2, s32 arg3) {
    for (; i != arg2; i += 16) exe::STL_Vector_Assign_StringVector16(i, arg3);
}

// 6A6E20
// to polish: 4 places without a name
void STL_SwapBackward_Vector16(Object_5* object, Object_5* object2, Object_6* object3) {
    if (object != object2) {
        for (;;) {
            const s32 value = at<s32>(object3, -12);
            auto* object4 = advance(object2, -16);
            --object3;
            object3->field_4 = at<s32>(object2, -12);
            object4->field_4 = value;
            const s32 value_8 = object3->field_8;
            object3->field_8 = object4->field_8;
            object4->field_8 = value_8;
            const s32 value_C = object3->field_C;
            object3->field_C = object4->field_C;
            object4->field_C = value_C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 6A7110
void STL_MoveBackward_Vector16(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_SwapBackward_Vector16(arg1, arg2, arg3);
}

// 6A71B0
// to polish: block left with break, long
Object_41* STL_InputDeviceTree_EraseIterator(Out_of_range_std* self, Object_41* object, s32 arg2, Object_42* object2) {
    Object_45& local = argumentObject<Object_45>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_99 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_42* child_8{};
    Object_42* child_43{};
    do {
        exe::STL_InputDeviceIterator_Next(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_99 == 0) {
            if (child_4->field_8->field_99 == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_99 == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_98 = child_42->field_98;
                    child_42->field_98 = child_4->field_98;
                    child_4->field_98 = u8(value_98);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_99 == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_42* min{};
            if (child_8->field_99 == 0) {
                min = exe::STL_InputDeviceTree_Min(child_8);
            }
            else {
                min = child_43;
            }
            child_47->field_0.address = addressOf(min);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_99 == 0) {
                child_48->field_8.address = addressOf(exe::STL_InputDeviceTree_Max(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_98 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_98 = 1;
        }
        else {
            bool leave = false;
            Object_42* child_02{};
            Object_42* child_03{};
            Object_42* child_82{};
            while (child_8->field_98 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_98 == 0) {
                            child_02->field_98 = 1;
                            child_43->field_98 = 0;
                            exe::STL_Tree_Rotate(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_99 != 0) break;
                        child_03 = child_02->field_0.get();
                        if (child_03->field_98 != 1 || child_02->field_8->field_98 != 1) {
                            if (child_02->field_8->field_98 == 1) {
                                child_03->field_98 = 1;
                                child_02->field_98 = 0;
                                exe::STL_Tree_Rotate_552340(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_98 = child_43->field_98;
                            child_43->field_98 = 1;
                            child_02->field_8->field_98 = 1;
                            exe::STL_Tree_Rotate(self, child_43);
                            child_8->field_98 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_98 == 0) {
                            child_02->field_98 = 1;
                            child_43->field_98 = 0;
                            exe::STL_Tree_Rotate_552340(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_99 != 0) break;
                        child_82 = child_02->field_8.get();
                        if (child_82->field_98 != 1 || child_02->field_0->field_98 != 1) {
                            if (child_02->field_0->field_98 == 1) {
                                child_82->field_98 = 1;
                                child_02->field_98 = 0;
                                exe::STL_Tree_Rotate(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_98 = child_43->field_98;
                            child_43->field_98 = 1;
                            child_02->field_0->field_98 = 1;
                            exe::STL_Tree_Rotate_552340(self, child_43);
                            child_8->field_98 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_98 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_98 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_98 = 1;
        }
    }
    exe::STL_InputDevicePair_Destroy(&child_4->field_C);
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 6A7500
s32 STL_TagDispatch(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN_StringVectorVector16(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 6A7630
Object_8* STL_CheckedStringVectorGroups_EraseRange(Object_7* self, Object_8* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (arg3 != arg5) {
        const s32 inst = exe::STL_inst(arg5, self->field_8, arg3);
        exe::STL_StringVectorGroupRange_Destroy(inst, self->field_8, self, object);
        self->field_8 = inst;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 6A78E8
// to be polished: plain form, because: esp from ebp
void enter_6A78E8(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    esi = memory<u32>(ebp - 0x24);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    if (zero) goto at6A7911;
    eax = memory<u32>(ebp + 0x10);
    edx = memory<u32>(ebp - 0x20);
    push(c, eax);
    ecx = ebp - 0x28;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::STL_StringVectorRange_Destroy_0055A3A0, game::exe::fn::other::STL_CheckedStringVectorGroups_InsertCount_Normal + 0x20);  // STL_StringVectorRange_Destroy_0055A3A0
    push(c, esi);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::other::STL_CheckedStringVectorGroups_InsertCount_Normal + 0x26);  // _free
    esp += 4;
at6A7911:
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// 6A79A0
void STL_CheckedStringVectorGroups_Resize(Object_9* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Object_11& local2 = argumentObject<Object_11>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 4) : 0u;
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (arg1 < u32(value_8 - value_4 >> 4)) {
                if (u32(value_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
                const s32 value_42 = self->field_4;
                if (u32(value_42) > u32(self->field_8)) call(::game::exe::fn::crt::invalidParameter, 0);
                const s32 value2 = s32(u32(value_42) + (arg1 << 4));
                if (u32(value2) > u32(self->field_8) || u32(value2) < u32(self->field_4)) call(::game::exe::fn::crt::invalidParameter, 0);
                Object_10 local{};
                local.field_4 = value_42;
                exe::STL_CheckedStringVectorGroups_EraseRange(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        const s32 value_82 = self->field_8;
        if (u32(value_4) > u32(value_82)) call(::game::exe::fn::crt::invalidParameter, 0);
        exe::STL_CheckedStringVectorGroups_InsertCount(self, self, value_82, s32(arg1) - value3, &local2);
    }
    const s32 value_43 = local2.field_4;
    if (value_43 != 0) {
        exe::STL_StringVectorRange_Destroy(value_43, local2.field_8, &local2, arg1);
        exe::free(value_43);
    }
}

// 828F20
bool ShipClass_DeriveTurnFields(ShipClass* self) {
    const float x_4FC = self->field_4FC;
    if (!(0.0f >= x_4FC)) {
        const float x_4F8 = self->field_4F8;
        if (!(0.0f >= x_4F8)) {
            self->turnAngle = x_4F8 / x_4FC * 0.5f;
            self->field_520 = self->topSpeed / x_4F8;
            return exe::VehicleClass_DeriveConstantsDefault();
        }
    }
    return false;
}

// 8E65E0
Object_34* function_8E65E0(Object_33* self, Object_34* object, s32 arg2) {
    const s32 lowerBound = exe::STL_NameVectorMap_LowerBound(self, arg2);
    Object_35 local{};
    local.field_4 = lowerBound;
    if (self == nullptr) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_35 local2{};
    Object_35* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->field_0.address = object2->field_0.address;
    object->field_4 = value_42;
    return object;
}

// A6ACC0
void funcinfo(Object_15* self, Object_16* object) {
    if (self->field_6 != 0) {
        object->field_10 = kText_C;
        object->field_1C = -1;
        object->field_20 = -1;
        object->field_C = game::exe::var::rdata::rdata_D08204;
        exe::luaO_chunkid(&object->field_24, object->field_10, 60);
        return;
    }
    object->field_10 = self->field_10->field_20 + 16;
    object->field_1C = self->field_10->field_3C;
    object->field_20 = self->field_10->field_40;
    const s32 value = object->field_1C == 0 ? kText_main : kText_Lua;
    object->field_C = value;
    exe::luaO_chunkid(&object->field_24, object->field_10, 60);
}

// A6AD70
void collectvalidlines(Object_18* object, Object_19* object2) {
    if (object && object->field_6 == 0) {
        const s32 result = exe::function_A6F380(object2, 0, 0);
        auto* child_10 = object->field_10.get();
        auto* child_14 = child_10->field_14.get();
        if (child_10->field_30 > 0) {
            s32 value = 0;
            do {
                auto* setnum = exe::luaH_setnum(object2, result, child_14[value]);
                setnum->field_0 = 1;
                setnum->field_8 = 1;
                ++value;
            } while (value < object->field_10->field_30);
        }
        auto* child_8 = object2->field_8.get();
        child_8->field_0 = result;
        child_8->field_8 = 5;
    }
    else {
        object2->field_8->field_8 = 0;
    }
    if (object2->field_1C - s32(object2->field_8.address) <= 16) exe::luaD_growstack(object2, 1);
    object2->field_8.address = addressOf(advance(object2->field_8.get(), 16));
}

// A6B4F0
// to polish: 5 places without a name
s32 getfuncname(Object_23* self, Object_24* object, s32* to) {
    auto* child_4 = self->field_4.get();
    if (child_4->field_8 != 6 || child_4->field_0->field_6 != 0 || self->field_14 <= 0) {
        Object_27* object2 = pointer<Object_27>(at<s32>(self, -20));
        if (object2->field_8 == 6 && object2->field_0->field_6 == 0) {
            Object_27* object3 = pointer<Object_27>(at<s32>(self, -20));
            auto* object4 = as<Object_29>(advance(self, -24));
            s32 value{};
            if (object3->field_8 == 6 && object3->field_0->field_6 == 0) {
                if (object4 == object->field_14.get()) object4->field_C = object->field_18;
                value = (object4->field_C - s32(object3->field_0->field_10->field_C.address) >> 2) - 1;
            }
            else {
                value = -1;
            }
            const u32 value2 = u16(object3->field_0->field_10->field_C.get()[value]);
            const s32 value3 = value2 & 0x3Fu;
            if (value3 == 28 || value3 == 29 || value3 == 33) return exe::getobjname(u8(value2 >> 6), object, object4, to);
        }
    }
    return 0;
}

// A6B700
s32 auxgetinfo(Object_23* object, Object_16* object2, Object_24* object3, Object_31* object4, Object_15* object5) {
    if (!object5) {
        object2->field_8 = game::exe::var::strings::empty;
        object2->field_4 = game::exe::var::strings::empty;
        object2->field_C = kText_tail;
        object2->field_14 = -1;
        object2->field_1C = -1;
        object2->field_20 = -1;
        object2->field_10 = kText_tail_call;
        exe::luaO_chunkid(&object2->field_24, kText_tail_call, 60);
        object2->field_18 = 0;
        return 1;
    }
    s32 value = (addressOf(object4) & 0xFFFFFF00u) | object4->field_0;
    if (u8(value) == 0) return 1;
    s32 value2 = 1;
    s32 getfuncname{};
    for (;;) {
        const s32 value3 = s8(value) - 76;
        switch (value3) {
        case 0: case 26:
            break;
        case 7: {
            exe::funcinfo(object5, object2);
            break;
        }
        case 32: {
            if (!object) {
                object2->field_14 = -1;
            }
            else {
                object2->field_14 = exe::currentline(object3, object);
            }
            break;
        }
        case 34: {
            if (!object) {
                getfuncname = 0;
            }
            else {
                getfuncname = exe::getfuncname(object, object3, &object2->field_4);
            }
            object2->field_8 = getfuncname;
            if (getfuncname == 0) {
                object2->field_8 = game::exe::var::strings::empty;
                object2->field_4 = 0;
            }
            break;
        }
        case 41: {
            object2->field_18 = object5->field_7;
            break;
        }
        default: {
            value2 = 0;
            break;
        }
        }
        object4 = advance(object4, 1);
        value = (addressOf(object4) & 0xFFFFFF00u) | object4->field_0;
        if (u8(value) == 0) return value2;
    }
}

// B6C360
// to polish: 3 places without a name
s32 STL_Record12_CopyForward(Object_36* object, Object_36* object2, s32 arg3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 12;
    const s32 value2 = arg3 + value * 12;
    Object_37* object3 = pointer<Object_37>(arg3 - s32(addressOf(object)));
    for (; object != object2; ++object) {
        at<s32>(object3, s32(addressOf(object))) = object->field_0;
        at<s32>(object3, s32(addressOf(object)) + 4) = object->field_4;
        at<s32>(object3, s32(addressOf(object)) + 8) = object->field_8;
    }
    return value2;
}

// B6C600
void function_B6C600(Object_13* self, s32 i, Object_14* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
        }
        self = advance(self, 12);
    }
}

// B6CF90
void LuaGlobalVectors_ClearOwnedPayloads() {
    u32 global_108FF34 = g_108FF34;
    u8 local[8]{};
    if (global_108FF34 != 0u) {
        const u32 global_108FF38 = g_108FF38;
        if (s32(global_108FF38 - global_108FF34) >> 3 != 0) {
            if (global_108FF34 > global_108FF38) {
                call(::game::exe::fn::crt::invalidParameter, 0);
                const u32 last = g_108FF38;
                global_108FF34 = g_108FF34;
                if (global_108FF34 > last) call(::game::exe::fn::crt::invalidParameter, 0);
            }
            exe::STL_CheckedNativeStringVector_EraseRange(game::exe::var::data::data_108FF30, local, game::exe::var::data::data_108FF30, global_108FF34, game::exe::var::data::data_108FF30, global_108FF38);
            u32 value = 0u;
            s32 value2 = 0;
            Object_38* object_38{};
            Object_38* object_382{};
            for (;;) {
                object_382 = g_108FF44.get();
                object_38 = g_108FF48.get();
                if (!object_382) break;
                const u32 value3 = s32(addressOf(object_38) - addressOf(object_382)) / 12;
                if (value >= value3) break;
                exe::free_BF6989(at<s32>(object_382, value2));
                ++value;
                value2 += 12;
            }
            Object_38* object_383 = object_38;
            if (addressOf(object_382) > addressOf(object_38)) {
                call(::game::exe::fn::crt::invalidParameter, 0);
                object_383 = g_108FF48.get();
                object_382 = g_108FF44.get();
                if (addressOf(object_382) > addressOf(object_383)) {
                    call(::game::exe::fn::crt::invalidParameter, 0);
                    object_383 = g_108FF48.get();
                }
            }
            if (object_382 != object_38) {
                *local = 0;
                g_108FF48.address = addressOf(exe::STL_Record12_CopyForward(object_38, object_383, object_382));
            }
        }
    }
}

// BD0590
void STL_xlen_throw() {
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

// BE9620
void* FingerprintPayload_GetData(FingerprintPayload* self) {
    return &self->field_4;
}

// ---- functions whose arguments come in registers
void enter_A6ACC0(Cpu& c) { enterPrivate(c, 0, [&] { return funcinfo(incoming<Object_15*>(c.ecx), incoming<Object_16*>(c.eax)); }); }
void enter_A6AD70(Cpu& c) { enterPrivate(c, 0, [&] { return collectvalidlines(incoming<Object_18*>(c.ebx), incoming<Object_19*>(c.edi)); }); }
void enter_A6B4F0(Cpu& c) { enterPrivate(c, 1, [&] { return getfuncname(incoming<Object_23*>(c.ecx), incoming<Object_24*>(c.edi), incomingArgument<s32*>(c, 0)); }); }
void enter_A6B700(Cpu& c) { enterPrivate(c, 3, [&] { return auxgetinfo(incoming<Object_23*>(c.ebx), incoming<Object_16*>(c.esi), incomingArgument<Object_24*>(c, 0), incomingArgument<Object_31*>(c, 1), incomingArgument<Object_15*>(c, 2)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_4C44D0), "lanec_scene", "function_4C44D0", GAME_MEMBER(function_4C44D0)},
    {EXE_ROW(fn::other::TMPL_RefPtrRange_Release_004ce580), "lanec_scene", "TMPL_RefPtrRange_Release", GAME_REGISTERS(TMPL_RefPtrRange_Release)},
    {EXE_ROW(fn::camera::STL_InputDeviceTree_Max_00552c50), "lanec_scene", "STL_InputDeviceTree_Max", GAME_MEMBER(STL_InputDeviceTree_Max)},
    {EXE_ROW(fn::scene::STL_Tree_MapIndex_StringControllerNames_N24), "lanec_scene", "STL_Tree_MapIndex_StringControllerNames_N24", GAME_MEMBER(STL_Tree_MapIndex_StringControllerNames_N24)},
    {EXE_ROW(fn::other::STL_inst_006a6c60), "lanec_scene", "STL_inst", GAME_CDECL(STL_inst)},
    {EXE_ROW(fn::scene::STL_FillObjects), "lanec_scene", "STL_FillObjects", GAME_CDECL(STL_FillObjects)},
    {EXE_ROW(fn::other::STL_SwapBackward_Vector16_006a6e20), "lanec_scene", "STL_SwapBackward_Vector16", GAME_CDECL(STL_SwapBackward_Vector16)},
    {EXE_ROW(fn::scene::STL_MoveBackward_Vector16), "lanec_scene", "STL_MoveBackward_Vector16", GAME_CDECL(STL_MoveBackward_Vector16)},
    {EXE_ROW(fn::scene::STL_InputDeviceTree_EraseIterator), "lanec_scene", "STL_InputDeviceTree_EraseIterator", GAME_MEMBER(STL_InputDeviceTree_EraseIterator)},
    {EXE_ROW(fn::scene::STL_TagDispatch), "lanec_scene", "STL_TagDispatch", GAME_MEMBER(STL_TagDispatch)},
    {EXE_ROW(fn::other::STL_CheckedStringVectorGroups_EraseRange_006A763), "lanec_scene", "STL_CheckedStringVectorGroups_EraseRange", GAME_MEMBER(STL_CheckedStringVectorGroups_EraseRange)},
    {s32(game::exe::fn::other::STL_CheckedStringVectorGroups_InsertCount_Normal), "lanec_scene", "STL_CheckedStringVectorGroups_InsertCount_NormalCleanup", enter_6A78E8},
    {EXE_ROW(fn::scene::STL_CheckedStringVectorGroups_Resize), "lanec_scene", "STL_CheckedStringVectorGroups_Resize", GAME_MEMBER(STL_CheckedStringVectorGroups_Resize)},
    {EXE_ROW(fn::ships::BSP_ShipClass_DeriveTurnFields), "lanec_scene", "ShipClass_DeriveTurnFields", GAME_MEMBER(ShipClass_DeriveTurnFields)},
    {EXE_ROW(fn::scene::function_8E65E0), "lanec_scene", "function_8E65E0", GAME_MEMBER(function_8E65E0)},
    {s32(game::exe::fn::other::funcinfo), "lanec_scene", "funcinfo", enter_A6ACC0},
    {s32(game::exe::fn::other::collectvalidlines), "lanec_scene", "collectvalidlines", enter_A6AD70},
    {s32(game::exe::fn::other::getfuncname), "lanec_scene", "getfuncname", enter_A6B4F0},
    {s32(game::exe::fn::other::auxgetinfo), "lanec_scene", "auxgetinfo", enter_A6B700},
    {EXE_ROW(fn::other::STL_Record12_CopyForward_00B6C360), "lanec_scene", "STL_Record12_CopyForward", GAME_CDECL(STL_Record12_CopyForward)},
    {EXE_ROW(fn::script::fn_B6C600), "lanec_scene", "function_B6C600", GAME_REGISTERS(function_B6C600)},
    {EXE_ROW(fn::weapons::BSP_LuaGlobalVectors_ClearOwnedPayloads), "lanec_scene", "LuaGlobalVectors_ClearOwnedPayloads", GAME_STDCALL(LuaGlobalVectors_ClearOwnedPayloads)},
    {EXE_ROW(fn::other::STL_xlen_throw_00bd0590), "lanec_scene", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::weapons::BSP_FingerprintPayload_GetData), "lanec_scene", "FingerprintPayload_GetData", GAME_MEMBER(FingerprintPayload_GetData)},
};
extern "C" const x32::Fn k3a_004C44D0 = GAME_MEMBER(function_4C44D0); extern "C" void k3_004C44D0(x32::Cpu& c) { k3a_004C44D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CE580 = GAME_REGISTERS(TMPL_RefPtrRange_Release); extern "C" void k3_004CE580(x32::Cpu& c) { k3a_004CE580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00552C50 = GAME_MEMBER(STL_InputDeviceTree_Max); extern "C" void k3_00552C50(x32::Cpu& c) { k3a_00552C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A6C60 = GAME_CDECL(STL_inst); extern "C" void k3_006A6C60(x32::Cpu& c) { k3a_006A6C60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A6E20 = GAME_CDECL(STL_SwapBackward_Vector16); extern "C" void k3_006A6E20(x32::Cpu& c) { k3a_006A6E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A7630 = GAME_MEMBER(STL_CheckedStringVectorGroups_EraseRange); extern "C" void k3_006A7630(x32::Cpu& c) { k3a_006A7630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6C360 = GAME_CDECL(STL_Record12_CopyForward); extern "C" void k3_00B6C360(x32::Cpu& c) { k3a_00B6C360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6C600 = GAME_REGISTERS(function_B6C600); extern "C" void k3_00B6C600(x32::Cpu& c) { k3a_00B6C600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD0590 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_00BD0590(x32::Cpu& c) { k3a_00BD0590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9620 = GAME_MEMBER(FingerprintPayload_GetData); extern "C" void k3_00BE9620(x32::Cpu& c) { k3a_00BE9620(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
