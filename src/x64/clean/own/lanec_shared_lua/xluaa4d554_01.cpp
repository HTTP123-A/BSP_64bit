// xluaa4d554_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xluaa4d554_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayouta4d554 {
namespace {
// A60870
s32 LuaDebug_GetRegistry(s32 value) {
    exe::function_A67570(value, -10000);
    return 1;
}

// A61620
s32 LuaDebug_OpenLibrary(s32 value) {
    exe::function_A6AA00(value, kText_debug, s32(game::exe::var::rdata::rdata_D56F80));
    return 1;
}

// A61C50
s32 luaopen_math(s32 value) {
    exe::function_A6AA00(value, kText_math, s32(game::exe::var::rdata::rdata_D57240));
    exe::function_A679D0(value, lowWord(3.141592653589793), highWord(3.141592653589793));
    exe::function_A67E40(value, -2, kText_pi);
    const double global_E15870 = g_E15870;
    exe::function_A679D0(value, lowWord(global_E15870), highWord(global_E15870));
    exe::function_A67E40(value, -2, kText_huge);
    exe::function_A67C40(value, -1, kText_fmod);
    exe::function_A67E40(value, -2, kText_mod);
    return 1;
}

// A62250
// to polish: 3 places without a name
Object_2* classend(Object_1* object, Object_3* object2) {
    const s32 value = s8(object->field_0);
    auto* object3 = &object->field_1;
    if (value == 37) {
        if (object3->field_0 == 0) exe::function_A698B0(object2->field_8, kText_malformed_pattern_ends_with);
    }
    else {
        if (value != 91) return object3;
        if (object3->field_0 == 94) ++object3;
        do {
            if (object3->field_0 == 0) exe::function_A698B0(object2->field_8, kText_malformed_pattern_missing);
            auto* object4 = advance(object3, 1);
            object3 = object3->field_0 == 37 && object4->field_0 != 0 ? advance(object4, 1) : object4;
        } while (object3->field_0 != 93);
    }
    return advance(object3, 1);
}

// A622C0
s32 match_class(s32 extra, s32 extra2) {
    const s32 value = exe::function_BF9611(extra2) - 97;
    s32 result{};
    switch (value) {
    case 0: {
        result = exe::function_BFD737(extra);
        break;
    }
    case 2: {
        result = exe::function_BFDC05(extra);
        break;
    }
    case 3: {
        result = exe::function_BFD8A1(extra);
        break;
    }
    case 11: {
        result = exe::function_BFD829(extra);
        break;
    }
    case 15: {
        result = exe::function_BFDA10(extra);
        break;
    }
    case 18: {
        result = exe::function_BFD998(extra);
        break;
    }
    case 20: {
        result = exe::function_BFD7B1(extra);
        break;
    }
    case 22: {
        result = exe::function_BFDA8D(extra);
        break;
    }
    case 23: {
        result = exe::function_BFD91E(extra);
        break;
    }
    case 25: {
        result = extra == 0;
        break;
    }
    default: {
        return extra2 == extra;
    }
    }
    if (exe::function_BFD829(extra2) == 0) return result == 0;
    return result;
}

// A623D0
// to polish: 2 places without a name
s32 matchbracketclass(Object_4* object, s32 arg1, u32 arg2) {
    s32 value{};
    if (object->field_1.field_0 == 94) {
        object = advance(object, 1);
        value = 0;
    }
    else {
        value = 1;
    }
    auto* object2 = &object->field_1;
    if (addressOf(object2) >= arg2) return value == 0;
    auto* object3 = advance(object2, 2);
    for (;;) {
        const s32 value_0 = object2->field_0;
        if (u8(value_0) == 37) {
            auto* object4 = as<Object_5>(&object2->field_1);
            object3 = advance(object3, 1);
            if (exe::match_class(arg1, object2->field_1) != 0) break;
            object2 = object4;
        }
        else if (object2->field_1 == 45 && addressOf(object3) < arg2) {
            auto* object5 = advance(object2, 2);
            ++object3;
            if (object2->field_0 <= arg1 && arg1 <= object5->field_0) break;
            object2 = object5;
        }
        else if (u8(value_0) == arg1) break;
        object2 = advance(object2, 1);
        object3 = advance(object3, 1);
        if (addressOf(object2) >= arg2) return value == 0;
    }
    return value;
}

// A624D0
void* matchbalance(Object_6* self, Object_8* object, Object_9* object2) {
    Object_8* result{};
    if (object->field_0 != 0 && object->field_1 != 0) {
        result = object;
    }
    else {
        result = pointer<Object_8>(exe::function_A698B0(object2->field_8, kText_unbalanced_pattern));
    }
    const s32 value = (addressOf(result) & 0xFFFFFF00u) | object->field_0;
    if (self->field_0 == u8(value)) {
        const s32 value2 = s8(object->field_1);
        const s32 value3 = s8(value);
        const u32 value_4 = object2->field_4;
        s32 value4 = 1;
        for (auto* object3 = as<Object_7>(self->items_1); addressOf(object3) < value_4; object3 = advance(object3, 1)) {
            const s32 value5 = s8(object3->field_0);
            if (value5 == value2) {
                const s32 value6 = value4 - 1;
                if (value4 == 1) return &object3->field_1;
                value4 = value6;
            }
            else if (value5 == value3) ++value4;
        }
    }
    return nullptr;
}

// A62540
// to polish: block left with break
s32 max_expand(Object_10* object, Object_11* object2, Object_4* object3, s32 arg4) {
    s32 value{};
    if (addressOf(object2) >= object->field_4) {
        value = 0;
    }
    else {
        auto* object4 = object2;
        value = 0;
        bool leave = false;
        s32 value_0{};
        s32 class_{};
        s32 value_02{};
        bool leave2{};
        do {
            do {
                value_02 = object3->field_0;
                value_0 = object4->items_0[0];
                leave2 = false;
                if (u8(value_02) == 37) {
                    class_ = exe::match_class(value_0, object3->field_1.field_0);
                }
                else {
                    if (u8(value_02) == 46) break;
                    if (u8(value_02) == 91) {
                        class_ = exe::matchbracketclass(object3, value_0, arg4 - 1);
                    }
                    else {
                        class_ = u8(value_02) == value_0;
                    }
                }
                if (class_ == 0) leave2 = true;
            } while (false);
            if (leave2) {
                leave = true;
                break;
            }
            object4 = advance(object4, 1);
            ++value;
        } while (addressOf(object4) < object->field_4);
        if (!leave) {
            if (value < 0) return 0;
        }
        else if (value < 0) return 0;
    }
    const s32 value2 = arg4 + 1;
    for (;;) {
        const s32 match = exe::match(object, advance(object2, value), value2);
        if (match != 0) return match;
        const s32 value3 = value - 1;
        if (value - 1 < 0) return 0;
        value = value3;
    }
}

// A625D0
// to polish: block left with break
s32 min_expand(Object_12* object, Object_4* object2, Object_10* object3, s32 arg2) {
    const s32 match = exe::match(object3, object, arg2 + 1);
    if (match != 0) return match;
    s32 class_{};
    s32 value_0{};
    s32 value_02{};
    for (;;) {
        if (addressOf(object) >= object3->field_4) return 0;
        do {
            value_02 = object2->field_0;
            value_0 = object->field_0;
            if (u8(value_02) == 37) {
                class_ = exe::match_class(value_0, object2->field_1.field_0);
            }
            else {
                if (u8(value_02) == 46) break;
                if (u8(value_02) == 91) {
                    class_ = exe::matchbracketclass(object2, value_0, arg2 - 1);
                }
                else {
                    class_ = u8(value_02) == value_0;
                }
            }
            if (class_ == 0) return 0;
        } while (false);
        object = advance(object, 1);
        const s32 match2 = exe::match(object3, object, arg2 + 1);
        if (match2 != 0) return match2;
    }
}

// A62660
// to polish: 2 places without a name
s32 start_capture(Object_12* object, Object_10* object2, s32 arg1, s32 arg2) {
    const s32 value_C = object2->field_C;
    if (value_C >= 32) exe::function_A698B0(object2->field_8, kText_too_many_captures);
    at<s32>(object2, value_C * 8 + 20) = arg2;
    at<s32>(object2, value_C * 8 + 16) = addressOf(object);
    object2->field_C = value_C + 1;
    const s32 match = exe::match(object2, object, arg1);
    if (match == 0) --object2->field_C;
    return match;
}

void enter_A62250(Cpu& c) { enterPrivate(c, 0, [&] { return classend(incoming<Object_1*>(c.eax), incoming<Object_3*>(c.edi)); }); }
void enter_A622C0(Cpu& c) { enterPrivate(c, 0, [&] { return match_class(incoming<s32>(c.eax), incoming<s32>(c.edi)); }); }
void enter_A623D0(Cpu& c) { enterPrivate(c, 2, [&] { return matchbracketclass(incoming<Object_4*>(c.eax), incomingArgument<s32>(c, 0), incomingArgument<u32>(c, 1)); }); }
void enter_A624D0(Cpu& c) { enterPrivate(c, 0, [&] { return matchbalance(incoming<Object_6*>(c.ecx), incoming<Object_8*>(c.eax), incoming<Object_9*>(c.ebx)); }); }
void enter_A625D0(Cpu& c) { enterPrivate(c, 2, [&] { return min_expand(incoming<Object_12*>(c.eax), incoming<Object_4*>(c.ebx), incomingArgument<Object_10*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_A62660(Cpu& c) { enterPrivate(c, 2, [&] { return start_capture(incoming<Object_12*>(c.ebx), incoming<Object_10*>(c.esi), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::lua::firstLibraryFunction), "lanec_shared_lua", "LuaDebug_GetRegistry", GAME_MEMBER(LuaDebug_GetRegistry)},
    {EXE_ROW(fn::network::function_A61620), "lanec_shared_lua", "LuaDebug_OpenLibrary", GAME_MEMBER(LuaDebug_OpenLibrary)},
    {EXE_ROW(fn::network::luaopen_math), "lanec_shared_lua", "luaopen_math", GAME_MEMBER(luaopen_math)},
    {s32(game::exe::fn::other::classend), "lanec_shared_lua", "classend", enter_A62250},
    {s32(game::exe::fn::other::match_class), "lanec_shared_lua", "match_class", enter_A622C0},
    {s32(game::exe::fn::other::matchbracketclass), "lanec_shared_lua", "matchbracketclass", enter_A623D0},
    {s32(game::exe::fn::other::matchbalance), "lanec_shared_lua", "matchbalance", enter_A624D0},
    {EXE_ROW(fn::other::max_expand), "lanec_shared_lua", "max_expand", GAME_STDCALL(max_expand)},
    {s32(game::exe::fn::other::min_expand), "lanec_shared_lua", "min_expand", enter_A625D0},
    {s32(game::exe::fn::other::start_capture), "lanec_shared_lua", "start_capture", enter_A62660},
};
extern "C" const x32::Fn k3a_00A62540 = GAME_STDCALL(max_expand); extern "C" void k3_00A62540(x32::Cpu& c) { k3a_00A62540(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
