// xmenu52e2c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu52e2c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu52e2c0e {
namespace {
// 52E2C0
Object_1* TMPL_IntStringPair_CopyConstruct(Object_1* self, Object_3* object) {
    auto* string = &self->field_4;
    auto* string2 = as<String>(advance(object, 4));
    self->field_0 = object->field_0;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    return self;
}

// 52E340
Object_4* TMPL_IntStringPair_Assign(Object_4* self, Object_1* object) {
    auto* string = &object->field_4;
    auto* string2 = as<String>(advance(self, 4));
    self->field_0 = object->field_0;
    string2->assign(*string);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    return self;
}

// 52E410
// to polish: 15 places without a name
s32* TMPL_IntStringPair_CopyRange(Object_5* object, Object_5* object2, s32* to) {
    if (object != object2) {
        auto* string = as<String>(to + 1);
        auto* string2 = as<String>(advance(object2, 4));
        for (;;) {
            auto* object3 = advance(object2, -36);
            string2 = advance(string2, -36);
            to += -9;
            string = advance(string, -36);
            *to = at<s32>(object2, -36);
            string->assign(*string2);
            at<s32>(string, 8) = at<s32>(string2, 8);
            at<s32>(string, 12) = at<s32>(string2, 12);
            at<s32>(string, 16) = at<s32>(string2, 16);
            at<s32>(string, 20) = at<s32>(string2, 20);
            at<float>(string, 24) = at<float>(string2, 24);
            at<s32>(string, 28) = at<s32>(string2, 28);
            if (object3 == object) break;
            object2 = object3;
        }
    }
    return to;
}

// 52E4B0
// to polish: block left with break
void CreditsScreen_Update(CreditsScreen* self, u32) {
    auto* frontEnd = g_E188A8.get();
    const float x_21EC = frontEnd->field_21EC;
    if (exe::FrontEnd_ActionEdgeOrRepeat(frontEnd, 75)) exe::FrontEndManager_PushInterfaceRequest(g_E198AC, 1, 0);
    do {
        if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 70)) {
            if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 71)) {
                float x{};
                if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 76)) {
                    if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77)) break;
                    x = 0.0f;
                }
                else {
                    x = -0.0f - self->field_3C;
                }
                self->field_20 = x;
            }
            else {
                self->field_20 += 0.1f;
            }
        }
        else {
            self->field_20 -= 0.1f;
        }
    } while (false);
    do {
        const float x_20 = self->field_20;
        float x2{};
        if (x_20 > 1.0f) {
            x2 = 1.0f;
        }
        else {
            if (!(-1.0f > x_20)) break;
            x2 = -1.0f;
        }
        self->field_20 = x2;
    } while (false);
    const float x3 = self->field_3C + self->field_20;
    if (self->field_34 > 0.0f) self->field_34 = -0.0f - self->field_38;
    auto* guiWidget_1C = self->guiWidget_1C.get();
    if (guiWidget_1C) {
        exe::GuiWidget_SetLocalY(guiWidget_1C, self->field_34);
        const float x4 = self->field_34 - x3 * x_21EC;
        self->field_34 = x4;
        if (-self->field_38 > x4) self->field_34 = 0.0f;
    }
}

// 52E5F0
void CreditsWidgetListener_Current04(Object_9* object) {
    if (callVirtual<s32>(object, 23) != 3) {
        callVirtual(object, 23);
        return;
    }
    callVirtual(object, 19, {1.0f});
    auto* child_F0 = object->field_F0.get();
    if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E18E68);
    if (*child_F0 == 163) exe::FrontEndManager_PushInterfaceRequest(g_E198AC, 1, 0);
}

// 52E700
s32 function_52E700(Object_5* object, Object_5* object2, s32* to) {
    exe::TMPL_IntStringPair_CopyRange(object, object2, to);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 36;
    return s32(addressOf(to)) - value * 36;
}

// 52E9C0
void function_52E9C0() {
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

// 52EA30
void function_52EA30(Object_4* object, Object_4* object2, Object_1* object3) {
    for (; object != object2; ++object) exe::TMPL_IntStringPair_Assign(object, object3);
}

// 52EB00
void function_52EB00(Object_4* self, Object_4* object, u32, u32) {
    s32 value = addressOf(advance(self, 8));
    for (; self != object; ++self) {
        as<String>(pointer<void>(value - 4))->destroy();
        value += 36;
    }
}

// 52EDA0
Object_4* function_52EDA0(Object_12* self, Object_4* object, u32 arg2, Object_1* object2) {
    exe::function_52EA60(object, arg2, object2, self, object2, addressOf(self) & 0xFFFFFF00u);
    return object + s32(arg2);
}

// 52F9E0
// to polish: 5 places without a name
void TMPL_IntStringPairVector_InsertN(Object_12* self, u32, Object_4* object, u32 arg3, Object_3* object2) {
    struct { Object_1 part; u8 rest[4]; } local_{};
    Object_1& local = local_.part;
    local.field_28.address = addressOf(self);
    exe::TMPL_IntStringPair_CopyConstruct(&local, object2);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(addressOf(child_4))) / 36;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!child_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 36;
            value3 = value4;
        }
        if (u32(s32(maxItems(36)) - value3) < arg3) exe::function_52E9C0();
        s32 value5{};
        if (!child_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 36;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            const u32 value7 = s32(addressOf(child_8) - addressOf(object)) / 36;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 36;
                Object_4* object3 = pointer<Object_4>(s32(addressOf(child_8)) - value8);
                self->field_8.address = addressOf(exe::function_52F970(self, object3, child_8, child_8));
                exe::function_52ECC0(object, object3, child_8);
                exe::function_52EA30(object, advance(object, value8), &local);
            }
            else {
                const s32 value9 = arg3 * 36;
                exe::function_52F970(self, object, child_8, advance(object, value9));
                auto* child_82 = self->field_8.get();
                const s32 value10 = s32(addressOf(child_82) - addressOf(object)) / 36;
                exe::function_52EDA0(self, child_82, s32(arg3) - value10, &local);
                self->field_8.address = addressOf(advance(self->field_8.get(), value9));
                exe::function_52EA30(object, s32(self->field_8.address) - value9, &local);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(36)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!child_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->field_8.address - addressOf(child_4)) / 36;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_52D270(self) + s32(arg3));
            }
            auto* result = exe::function_52D4A0(bad_alloc_std);
            auto* child_42 = self->field_4.get();
            local.field_24 = 0;
            auto* result2 = exe::function_52EDA0(self, exe::function_52E760(child_42, object, result, self, result, at<s32>(&local, 36)), arg3, &local);
            auto* child_83 = self->field_8.get();
            local.field_24 = 0;
            exe::function_52E760(object, child_83, result2, self, result2, at<s32>(&local, 36));
            auto* child_43 = self->field_4.get();
            s32 value14{};
            if (!child_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->field_8.address - addressOf(child_43)) / 36;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (child_43) {
                exe::function_52EB00(child_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = addressOf(result + s32(addressOf(bad_alloc_std)));
            self->field_8.address = addressOf(result + value16);
            self->field_4.address = addressOf(result);
        }
    }
    local.field_4.destroy();
}

// 52FCE0
CreditsScreen* CreditsScreen_Construct(CreditsScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8 = kTable_BriefingScreen;
    self->field_0 = kTable_CreditsScreen;
    self->field_8 = kTable_CreditsScreen_;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_3C = 0.044444446f;
    self->field_40 = 0.5f;
    self->field_44 = 0.013888889f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::TMPL_IntStringPair_CopyConstruct_0052e2c0), "auto_menu", "TMPL_IntStringPair_CopyConstruct", GAME_MEMBER(TMPL_IntStringPair_CopyConstruct)},
    {EXE_ROW(fn::other::TMPL_IntStringPair_Assign_0052e340), "auto_menu", "TMPL_IntStringPair_Assign", GAME_MEMBER(TMPL_IntStringPair_Assign)},
    {EXE_ROW(fn::other::TMPL_IntStringPair_CopyRange_0052e410), "auto_menu", "TMPL_IntStringPair_CopyRange", GAME_CDECL(TMPL_IntStringPair_CopyRange)},
    {EXE_ROW(fn::menu::CreditsScreen_Update), "auto_menu", "CreditsScreen_Update", GAME_MEMBER(CreditsScreen_Update)},
    {EXE_ROW(fn::menu::CreditsWidgetListener_Current04), "auto_menu", "CreditsWidgetListener_Current04", GAME_STDCALL(CreditsWidgetListener_Current04)},
    {EXE_ROW(fn::menu::function_52E700), "auto_menu", "function_52E700", GAME_CDECL(function_52E700)},
    {EXE_ROW(fn::menu::fn_52E9C0), "auto_menu", "function_52E9C0", GAME_STDCALL(function_52E9C0)},
    {EXE_ROW(fn::menu::fn_52EA30), "auto_menu", "function_52EA30", GAME_CDECL(function_52EA30)},
    {EXE_ROW(fn::menu::fn_52EB00), "auto_menu", "function_52EB00", GAME_REGISTERS(function_52EB00)},
    {EXE_ROW(fn::menu::fn_52EDA0), "auto_menu", "function_52EDA0", GAME_MEMBER(function_52EDA0)},
    {EXE_ROW(fn::menu::TMPL_IntStringPairVector_InsertN), "auto_menu", "TMPL_IntStringPairVector_InsertN", GAME_MEMBER(TMPL_IntStringPairVector_InsertN)},
    {EXE_ROW(fn::other::BSP_CreditsScreen_Construct), "auto_menu", "CreditsScreen_Construct", GAME_MEMBER(CreditsScreen_Construct)},
};
extern "C" const x32::Fn k3a_0052E2C0 = GAME_MEMBER(TMPL_IntStringPair_CopyConstruct); extern "C" void k3_0052E2C0(x32::Cpu& c) { k3a_0052E2C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052E340 = GAME_MEMBER(TMPL_IntStringPair_Assign); extern "C" void k3_0052E340(x32::Cpu& c) { k3a_0052E340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052E410 = GAME_CDECL(TMPL_IntStringPair_CopyRange); extern "C" void k3_0052E410(x32::Cpu& c) { k3a_0052E410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052E9C0 = GAME_STDCALL(function_52E9C0); extern "C" void k3_0052E9C0(x32::Cpu& c) { k3a_0052E9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052EA30 = GAME_CDECL(function_52EA30); extern "C" void k3_0052EA30(x32::Cpu& c) { k3a_0052EA30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052EB00 = GAME_REGISTERS(function_52EB00); extern "C" void k3_0052EB00(x32::Cpu& c) { k3a_0052EB00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052EDA0 = GAME_MEMBER(function_52EDA0); extern "C" void k3_0052EDA0(x32::Cpu& c) { k3a_0052EDA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0052FCE0 = GAME_MEMBER(CreditsScreen_Construct); extern "C" void k3_0052FCE0(x32::Cpu& c) { k3a_0052FCE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
