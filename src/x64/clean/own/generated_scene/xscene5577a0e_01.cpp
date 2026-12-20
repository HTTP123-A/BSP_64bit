// xscene5577a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene5577a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene5577a0e {
namespace {
// 5577A0
// to polish: 2 places without a name
String* TMPL_StringWordVecPair_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::STL_CheckedWordVector_CopyConstruct(advance(self, 8), advance(string, 8));
    return self;
}

// 557820
Object_2* function_557820(Object_2* self, Object_2* object) {
    const s32 value_4 = object->field_4;
    auto* bad_alloc_std = value_4 != 0 ? pointer<Bad_alloc_std>(object->field_8 - value_4 >> 2) : nullptr;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_490D50();
    const s32 result = exe::function_47ED80(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    const s32 value_8 = object->field_8;
    ::game::checked::checkIteratorRange(at<u32>(object, 4), value_8);
    const s32 value_42 = object->field_4;
    ::game::checked::checkIteratorRange(value_42, at<u32>(object, 8));
    const s32 value_43 = self->field_4;
    const s32 value = value_8 - value_42 >> 2;
    const s32 value2 = value * 4;
    const s32 value3 = value2 + value_43;
    if (value != 0) exe::memmove_s(value_43, value2, value_42, value2);
    self->field_8 = value3;
    return self;
}

// 557CA0
// to polish: block left with break, long
Object_5* function_557CA0(Out_of_range_std* self, Object_5* object, s32 arg2, Object_6* object2) {
    Object_9& local = argumentObject<Object_9>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_25 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_6* child_8{};
    Object_6* child_43{};
    do {
        exe::STL_WordVectorMapIterator_Next(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_25 == 0) {
            if (child_4->field_8->field_25 == 0) {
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
                        if (child_8->field_25 == 0) child_8->field_4.address = addressOf(child_43);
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
                    const s32 value_24 = child_42->field_24;
                    child_42->field_24 = child_4->field_24;
                    child_4->field_24 = u8(value_24);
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
        if (child_8->field_25 == 0) child_8->field_4.address = addressOf(child_43);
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
            Object_6* result{};
            if (child_8->field_25 == 0) {
                result = exe::function_552450(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_25 == 0) {
                child_48->field_8.address = addressOf(exe::function_552430(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_24 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_24 = 1;
        }
        else {
            bool leave = false;
            Object_6* child_02{};
            while (child_8->field_24 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_24 == 0) {
                            child_02->field_24 = 1;
                            child_43->field_24 = 0;
                            exe::function_552930(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_25 != 0) break;
                        if (child_02->field_0->field_24 != 1 || child_02->field_8->field_24 != 1) {
                            if (child_02->field_8->field_24 == 1) {
                                child_02->field_0->field_24 = 1;
                                child_02->field_24 = 0;
                                exe::function_552980(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_24 = child_43->field_24;
                            child_43->field_24 = 1;
                            child_02->field_8->field_24 = 1;
                            exe::function_552930(self, child_43);
                            child_8->field_24 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_24 == 0) {
                            child_02->field_24 = 1;
                            child_43->field_24 = 0;
                            exe::function_552980(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_25 != 0) break;
                        if (child_02->field_8->field_24 != 1 || child_02->field_0->field_24 != 1) {
                            if (child_02->field_0->field_24 == 1) {
                                child_02->field_8->field_24 = 1;
                                child_02->field_24 = 0;
                                exe::function_552930(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_24 = child_43->field_24;
                            child_43->field_24 = 1;
                            child_02->field_0->field_24 = 1;
                            exe::function_552980(self, child_43);
                            child_8->field_24 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_24 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_24 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_24 = 1;
        }
    }
    const s32 value_18 = child_4->field_18;
    if (value_18 != 0) exe::free(value_18);
    child_4->field_18 = 0;
    child_4->field_1C = 0;
    child_4->field_20 = 0;
    child_4->field_C.destroy();
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 557F90
// to polish: block left with break, long
Object_11* function_557F90(Out_of_range_std* self, Object_11* object, s32 arg2, Object_6* object2) {
    Object_12& local = argumentObject<Object_12>(2);
    auto* child_4 = local.field_4.get();
    if (child_4->field_29 != 0) {
        CharacterString characterString{};
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
        Logic_error_std& logic_error_std = logic_error_std_.part;
        exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_6* child_43{};
    Object_6* child_8{};
    do {
        exe::function_552E90(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_29 == 0) {
            if (child_4->field_8->field_29 == 0) {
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
                        if (child_8->field_29 == 0) child_8->field_4.address = addressOf(child_43);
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
                    const s32 value_28 = child_42->field_28;
                    child_42->field_28 = child_4->field_28;
                    child_4->field_28 = u8(value_28);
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
        if (child_8->field_29 == 0) child_8->field_4.address = addressOf(child_43);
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
            Object_6* result{};
            if (child_8->field_29 == 0) {
                result = exe::function_552650(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_29 == 0) {
                child_48->field_8.address = addressOf(exe::function_552630(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_28 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_28 = 1;
        }
        else {
            bool leave = false;
            Object_6* child_02{};
            while (child_8->field_28 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_28 == 0) {
                            child_02->field_28 = 1;
                            child_43->field_28 = 0;
                            exe::function_552BA0(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_29 != 0) break;
                        if (child_02->field_0->field_28 != 1 || child_02->field_8->field_28 != 1) {
                            if (child_02->field_8->field_28 == 1) {
                                child_02->field_0->field_28 = 1;
                                child_02->field_28 = 0;
                                exe::function_552BF0(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_28 = child_43->field_28;
                            child_43->field_28 = 1;
                            child_02->field_8->field_28 = 1;
                            exe::function_552BA0(self, child_43);
                            child_8->field_28 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_28 == 0) {
                            child_02->field_28 = 1;
                            child_43->field_28 = 0;
                            exe::function_552BF0(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_29 != 0) break;
                        if (child_02->field_8->field_28 != 1 || child_02->field_0->field_28 != 1) {
                            if (child_02->field_0->field_28 == 1) {
                                child_02->field_8->field_28 = 1;
                                child_02->field_28 = 0;
                                exe::function_552BA0(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_28 = child_43->field_28;
                            child_43->field_28 = 1;
                            child_02->field_0->field_28 = 1;
                            exe::function_552BF0(self, child_43);
                            child_8->field_28 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_28 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_28 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_28 = 1;
        }
    }
    child_4->field_14 = 0;
    const s32 value_1C = child_4->field_1C;
    if (value_1C != 0) exe::free(value_1C);
    child_4->field_1C = 0;
    child_4->field_20 = 0;
    at<s32>(child_4, 36) = 0;
    child_4->field_C.destroy();
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 5584D0
// to polish: 2 places without a name
String* TMPL_StringPair_CopyConstruct_5584D0(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::function_5578C0(advance(self, 8), advance(string, 8));
    return self;
}

// 558770
// to polish: block left with break, long
Object_13* function_558770(Out_of_range_std* self, Object_13* object, s32 arg2, Object_6* object2) {
    Object_14& local = argumentObject<Object_14>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_25 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_6* child_8{};
    Object_6* child_43{};
    do {
        exe::function_552DB0(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_25 == 0) {
            if (child_4->field_8->field_25 == 0) {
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
                        if (child_8->field_25 == 0) child_8->field_4.address = addressOf(child_43);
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
                    const s32 value_24 = child_42->field_24;
                    child_42->field_24 = child_4->field_24;
                    child_4->field_24 = u8(value_24);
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
        if (child_8->field_25 == 0) child_8->field_4.address = addressOf(child_43);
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
            Object_6* result{};
            if (child_8->field_25 == 0) {
                result = exe::function_5524D0(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_25 == 0) {
                child_48->field_8.address = addressOf(exe::function_5524B0(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_24 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_24 = 1;
        }
        else {
            bool leave = false;
            Object_6* child_02{};
            while (child_8->field_24 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_24 == 0) {
                            child_02->field_24 = 1;
                            child_43->field_24 = 0;
                            exe::function_552A00(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_25 != 0) break;
                        if (child_02->field_0->field_24 != 1 || child_02->field_8->field_24 != 1) {
                            if (child_02->field_8->field_24 == 1) {
                                child_02->field_0->field_24 = 1;
                                child_02->field_24 = 0;
                                exe::function_552A50(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_24 = child_43->field_24;
                            child_43->field_24 = 1;
                            child_02->field_8->field_24 = 1;
                            exe::function_552A00(self, child_43);
                            child_8->field_24 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_24 == 0) {
                            child_02->field_24 = 1;
                            child_43->field_24 = 0;
                            exe::function_552A50(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_25 != 0) break;
                        if (child_02->field_8->field_24 != 1 || child_02->field_0->field_24 != 1) {
                            if (child_02->field_0->field_24 == 1) {
                                child_02->field_8->field_24 = 1;
                                child_02->field_24 = 0;
                                exe::function_552A00(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_24 = child_43->field_24;
                            child_43->field_24 = 1;
                            child_02->field_0->field_24 = 1;
                            exe::function_552A50(self, child_43);
                            child_8->field_24 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_24 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_24 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_24 = 1;
        }
    }
    const s32 value_18 = child_4->field_18;
    if (value_18 != 0) exe::free(value_18);
    child_4->field_18 = 0;
    child_4->field_1C = 0;
    child_4->field_20 = 0;
    child_4->field_C.destroy();
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 558A60
// to polish: block left with break, long
Object_15* function_558A60(Out_of_range_std* self, Object_15* object, s32 arg2, Object_6* object2) {
    Object_16& local = argumentObject<Object_16>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_29 != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_6* child_43{};
    Object_6* child_8{};
    do {
        exe::STL_SensitivityIterator_Next(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_29 == 0) {
            if (child_4->field_8->field_29 == 0) {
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
                        if (child_8->field_29 == 0) child_8->field_4.address = addressOf(child_43);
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
                    const s32 value_28 = child_42->field_28;
                    child_42->field_28 = child_4->field_28;
                    child_4->field_28 = u8(value_28);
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
        if (child_8->field_29 == 0) child_8->field_4.address = addressOf(child_43);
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
            Object_6* result{};
            if (child_8->field_29 == 0) {
                result = exe::function_552530(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_29 == 0) {
                child_48->field_8.address = addressOf(exe::function_552510(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_28 == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_28 = 1;
        }
        else {
            bool leave = false;
            Object_6* child_02{};
            while (child_8->field_28 == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_28 == 0) {
                            child_02->field_28 = 1;
                            child_43->field_28 = 0;
                            exe::function_553E30(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_29 != 0) break;
                        if (child_02->field_0->field_28 != 1 || child_02->field_8->field_28 != 1) {
                            if (child_02->field_8->field_28 == 1) {
                                child_02->field_0->field_28 = 1;
                                child_02->field_28 = 0;
                                exe::function_552170(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_28 = child_43->field_28;
                            child_43->field_28 = 1;
                            child_02->field_8->field_28 = 1;
                            exe::function_553E30(self, child_43);
                            child_8->field_28 = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_28 == 0) {
                            child_02->field_28 = 1;
                            child_43->field_28 = 0;
                            exe::function_552170(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_29 != 0) break;
                        if (child_02->field_8->field_28 != 1 || child_02->field_0->field_28 != 1) {
                            if (child_02->field_0->field_28 == 1) {
                                child_02->field_8->field_28 = 1;
                                child_02->field_28 = 0;
                                exe::function_553E30(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_28 = child_43->field_28;
                            child_43->field_28 = 1;
                            child_02->field_0->field_28 = 1;
                            exe::function_552170(self, child_43);
                            child_8->field_28 = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_28 = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_28 = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_28 = 1;
        }
    }
    const s32 value_1C = child_4->field_1C;
    if (value_1C != 0) exe::free(value_1C);
    child_4->field_1C = 0;
    child_4->field_20 = 0;
    at<s32>(child_4, 36) = 0;
    child_4->field_C.destroy();
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 558F80
// to polish: 4 places without a name
String* TMPL_StringPair_CopyConstruct_558F80(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    at<s32>(self, 8) = at<s32>(string, 8);
    exe::function_557820(advance(self, 12), advance(string, 12));
    return self;
}

// 55AC60
void TMPL_StringVectorRange_DestroyWrap(s32 value, s32 arg1, s32 arg2) {
    exe::STL_StringVectorRange_Destroy(arg1, arg2, value, arg2);
}

// 55AFF0
void TMPL_StringVectorVector_Tidy(Object_17* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        exe::STL_StringVectorRange_Destroy(value_4, self->field_8, self, self);
        exe::free(self->field_4);
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 57C1A0
void LoadingProgress_ReportPhase(LoadingProgress* self, float x1) {
    auto* loadingProgress = g_E194B4.get();
    if (loadingProgress) exe::LoadingProgress_ComputeFraction(loadingProgress, self, x1);
}

// 580530
bool MissionTree_HasUsnDlcMissions(MissionTree* self) {
    ::game::checked::checkIndex<52>(advance(self, 0x14), 4);
    auto* groups2 = self->groups.get();
    const s32 value_4 = groups2->field_F4.field_4;
    auto* object = &groups2->field_F4;
    if (value_4 == 0) return false;
    const s32 value = (object->field_8 - value_4) / 1076;
    return value != 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::TMPL_StringWordVecPair_CopyConstruct), "auto_scene", "TMPL_StringWordVecPair_CopyConstruct", GAME_MEMBER(TMPL_StringWordVecPair_CopyConstruct)},
    {EXE_ROW(fn::scene::fn_557820), "auto_scene", "function_557820", GAME_MEMBER(function_557820)},
    {EXE_ROW(fn::scene::function_557CA0), "auto_scene", "function_557CA0", GAME_MEMBER(function_557CA0)},
    {EXE_ROW(fn::scene::function_557F90), "auto_scene", "function_557F90", GAME_MEMBER(function_557F90)},
    {EXE_ROW(fn::scene::TMPL_StringPair_CopyConstruct_5584D0), "auto_scene", "TMPL_StringPair_CopyConstruct_5584D0", GAME_MEMBER(TMPL_StringPair_CopyConstruct_5584D0)},
    {EXE_ROW(fn::scene::function_558770), "auto_scene", "function_558770", GAME_MEMBER(function_558770)},
    {EXE_ROW(fn::scene::function_558A60), "auto_scene", "function_558A60", GAME_MEMBER(function_558A60)},
    {EXE_ROW(fn::scene::TMPL_StringPair_CopyConstruct_558F80), "auto_scene", "TMPL_StringPair_CopyConstruct_558F80", GAME_MEMBER(TMPL_StringPair_CopyConstruct_558F80)},
    {EXE_ROW(fn::other::TMPL_StringVectorRange_DestroyWrap_0055ac60), "auto_scene", "TMPL_StringVectorRange_DestroyWrap", GAME_MEMBER(TMPL_StringVectorRange_DestroyWrap)},
    {EXE_ROW(fn::scene::TMPL_StringVectorVector_Tidy), "auto_scene", "TMPL_StringVectorVector_Tidy", GAME_MEMBER(TMPL_StringVectorVector_Tidy)},
    {EXE_ROW(fn::other::BSP_LoadingProgress_ReportPhase), "auto_scene", "LoadingProgress_ReportPhase", GAME_MEMBER(LoadingProgress_ReportPhase)},
    {EXE_ROW(fn::scene::MissionTree_HasUsnDlcMissions), "auto_scene", "MissionTree_HasUsnDlcMissions", GAME_MEMBER(MissionTree_HasUsnDlcMissions)},
};
extern "C" const x32::Fn k3a_00557820 = GAME_MEMBER(function_557820); extern "C" void k3_00557820(x32::Cpu& c) { k3a_00557820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055AC60 = GAME_MEMBER(TMPL_StringVectorRange_DestroyWrap); extern "C" void k3_0055AC60(x32::Cpu& c) { k3a_0055AC60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
