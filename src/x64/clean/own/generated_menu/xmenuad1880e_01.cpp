// xmenuad1880e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuad1880e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuad1880e {
namespace {
// AD1880
void function_AD1880(GuiRecord2C* guiRecord2C, GuiRecord2C* guiRecord2C2, GuiRecord2C* guiRecord2C3) {
    for (; guiRecord2C != guiRecord2C2; guiRecord2C = advance(guiRecord2C, 44)) exe::GuiRecord2C_Assign(guiRecord2C, guiRecord2C3);
}

// AD1A80
void GuiFrameBox_VisitChildPaths(GuiFrameBox* self, String* string) {
    auto* child_4 = self->states.field_4.get();
    auto* states = advance(self, 0xF0);
    checked::checkIteratorRange(addressOf(child_4), at<u32>(states, 8));
    s32 value = 0;
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    String string7{};
    String string8{};
    String string9{};
    String string10{};
    String string11{};
    String string12{};
    for (;;) {
        auto* child_8 = self->states.field_8.get();
        checked::checkIteratorRange(at<u32>(states, 4), addressOf(child_8));
        checked::checkIteratorOwner(addressOf(states), addressOf(states));
        if (child_4 == child_8) {
            exe::GuiWidget_VisitChildPaths(self, string);
            return;
        }
        checked::checkIterator(addressOf(states) != 0);
        checked::checkIterator(addressOf(child_4) < at<u32>(states, 8));
        string4.construct(pointer<char>(game::exe::var::rdata::rdata_CE584C));
        string3.construct(pointer<char>(game::exe::var::rdata::rdata_CE5850));
        string2.construct(pointer<char>(game::exe::var::rdata::rdata_CF00B0));
        string5.construct(pointer<char>(game::exe::var::strings::dot));
        auto* characters = string5.characters.get();
        auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConcatInt(exe::NativeString_Concat(string, &string11, &string5), &string10, value), &string9, &string2), &string8, advance(child_4, 4)), &string7, &string3);
        exe::NativeString_Concat(exe::NativeString_Concat(concat, &string6, exe::LogicalTextureBase_GetNameAddress(child_4->logicalTextureBase_0)), &string12, &string4);
        string6.destroy();
        string7.destroy();
        string8.destroy();
        string9.destroy();
        string10.destroy();
        string11.destroy();
        if (characters) {
            const s32 value2 = string5.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
        string2.destroy();
        string3.destroy();
        string4.destroy();
        string12.destroy();
        checked::checkIterator(addressOf(child_4) < at<u32>(states, 8));
        child_4 = advance(child_4, 44);
        ++value;
    }
}

// AD2110
GuiRecord2C* function_AD2110(Object_7* self, GuiRecord2C* guiRecord2C, u32 arg2, GuiRecord2C* guiRecord2C2) {
    exe::function_AD1F00(guiRecord2C, arg2, guiRecord2C2, self, guiRecord2C2, addressOf(self) & 0xFFFFFF00u);
    return advance(guiRecord2C, s32(arg2) * 44);
}

// AD2150
void function_AD2150(GuiTextureRef* guiTextureRef, GuiTextureRef* guiTextureRef2) {
    for (; guiTextureRef != guiTextureRef2; guiTextureRef += 11) exe::GuiTextureRef_Release(guiTextureRef);
}

// AD2330
// to polish: 7 places without a name
void function_AD2330(Object_7* self, u32, GuiRecord2C* guiRecord2C, u32 arg3, s32 arg4) {
    struct { GuiRecord2C part; u8 rest[4]; } guiRecord2C2_{};
    GuiRecord2C& guiRecord2C2 = guiRecord2C2_.part;
    guiRecord2C2.field_30.address = addressOf(self);
    exe::GuiRecord2C_CopyConstruct(&guiRecord2C2, arg4);
    auto* guiRecord2C_4 = self->guiRecord2C_4.get();
    u32 value{};
    if (!guiRecord2C_4) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(addressOf(guiRecord2C_4))) / 44;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!guiRecord2C_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->guiRecord2C_8.address - addressOf(guiRecord2C_4)) / 44;
            value3 = value4;
        }
        if (u32(s32(maxItems(44)) - value3) < arg3) exe::STL_xlen_throw();
        s32 value5{};
        if (!guiRecord2C_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->guiRecord2C_8.address - addressOf(guiRecord2C_4)) / 44;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* guiRecord2C_8 = self->guiRecord2C_8.get();
            const u32 value7 = s32(addressOf(guiRecord2C_8) - addressOf(guiRecord2C)) / 44;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 44;
                GuiRecord2C* guiRecord2C3 = pointer<GuiRecord2C>(s32(addressOf(guiRecord2C_8)) - value8);
                self->guiRecord2C_8.address = addressOf(exe::function_AD2200(self, guiRecord2C3, guiRecord2C_8, guiRecord2C_8));
                exe::function_AD20B0(guiRecord2C, guiRecord2C3, guiRecord2C_8);
                exe::function_AD1880(guiRecord2C, advance(guiRecord2C, value8), &guiRecord2C2);
            }
            else {
                const s32 value9 = arg3 * 44;
                exe::function_AD2200(self, guiRecord2C, guiRecord2C_8, advance(guiRecord2C, value9));
                auto* guiRecord2C_82 = self->guiRecord2C_8.get();
                const s32 value10 = s32(addressOf(guiRecord2C_82) - addressOf(guiRecord2C)) / 44;
                exe::function_AD2110(self, guiRecord2C_82, s32(arg3) - value10, &guiRecord2C2);
                self->guiRecord2C_8.address = addressOf(advance(self->guiRecord2C_8.get(), value9));
                exe::function_AD1880(guiRecord2C, s32(self->guiRecord2C_8.address) - value9, &guiRecord2C2);
            }
        }
        else {
            const s32 value11 = value >> 1;
            u32 value12 = u32(s32(maxItems(44)) - value11) >= value ? u32(s32(value) + value11) : 0u;
            s32 value13{};
            if (!guiRecord2C_4) {
                value13 = 0;
            }
            else {
                const s32 value14 = s32(self->guiRecord2C_8.address - addressOf(guiRecord2C_4)) / 44;
                value13 = value14;
            }
            if (value12 < u32(value13 + s32(arg3))) value12 = exe::function_ACEBE0(self) + s32(arg3);
            auto* allocate2 = exe::STL_allocator_allocate(value12);
            auto* guiRecord2C_42 = self->guiRecord2C_4.get();
            guiRecord2C2.field_2C = 0;
            auto* result = exe::function_AD2110(self, exe::function_AD19F0(guiRecord2C_42, guiRecord2C, allocate2, self, allocate2, at<s32>(&guiRecord2C2, 44)), arg3, &guiRecord2C2);
            auto* guiRecord2C_83 = self->guiRecord2C_8.get();
            guiRecord2C2.field_2C = 0;
            exe::function_AD19F0(guiRecord2C, guiRecord2C_83, result, self, result, at<s32>(&guiRecord2C2, 44));
            auto* guiRecord2C_43 = self->guiRecord2C_4.get();
            s32 value15{};
            if (!guiRecord2C_43) {
                value15 = 0;
            }
            else {
                const s32 value16 = s32(self->guiRecord2C_8.address - addressOf(guiRecord2C_43)) / 44;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (guiRecord2C_43) {
                exe::function_AD2150(guiRecord2C_43, self->guiRecord2C_8);
                exe::free(self->guiRecord2C_4);
            }
            self->field_C = addressOf(advance(allocate2, s32(value12) * 44));
            self->guiRecord2C_8.address = addressOf(advance(allocate2, value17 * 44));
            self->guiRecord2C_4.address = addressOf(allocate2);
        }
    }
    exe::GuiTextureRef_Release(&guiRecord2C2);
}

// AD2900
// to polish: 2 places without a name
Object_9* function_AD2900(Object_7* self, Object_9* object, s32 arg2, GuiRecord2C* guiRecord2C, s32 arg4) {
    auto* guiRecord2C_4 = self->guiRecord2C_4.get();
    GuiRecord2C* guiRecord2C_42{};
    void* p{};
    s32 value = 0;
    if (guiRecord2C_4) {
        auto* guiRecord2C_8 = self->guiRecord2C_8.get();
        const s32 value2 = s32(addressOf(guiRecord2C_8) - addressOf(guiRecord2C_4)) / 44;
        if (value2 != 0) {
            checked::checkIteratorRange(addressOf(guiRecord2C_4), addressOf(guiRecord2C_8));
            checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value3 = s32(addressOf(guiRecord2C) - addressOf(guiRecord2C_4)) / 44;
            value = value3;
        }
    }
    exe::function_AD2330(self, arg2, guiRecord2C, 1, arg4);
    guiRecord2C_42 = self->guiRecord2C_4.get();
    checked::checkIteratorRange(addressOf(guiRecord2C_42), self->guiRecord2C_8.address);
    p = as<void>(advance(guiRecord2C_42, value * 44));
    checked::checkIteratorPoint(self, addressOf(p));
    object->field_0.address = addressOf(self);
    object->field_4.address = addressOf(p);
    return object;
}

// AD2A80
void GuiFrameBox_InsertStateRecord(GuiFrameBox* self, GuiRecord2C* guiRecord2C, s32 arg2) {
    hold(guiRecord2C->field_0.get());
    auto* child_4 = self->states.field_4.get();
    auto* object = &self->states;
    if (child_4) {
        Object_5* object2 = pointer<Object_5>(s32(object->field_8.address - addressOf(child_4)) / 44);
        child_4 = object2;
    }
    Object_5* object3 = pointer<Object_5>(s16(arg2));
    if (object3 == child_4) {
        exe::function_AD29D0(object, guiRecord2C);
    }
    else {
        checked::checkIndex<44>(object, addressOf(object3));
        exe::GuiRecord2C_Assign(advance(object->field_4.get(), s32(addressOf(object3)) * 44), guiRecord2C);
    }
    if (self->stateIndex == u16(arg2)) callVirtual(self, 34 /* RebuildCurrentState */);
}

// AD2B30
s32 GuiFrameBox_AddTextureState(GuiFrameBox* self, String* string, Object_10* object, Object_11* object2) {
    Object_12 local{};
    float x_1C{};
    if (!object) {
        local.field_8 = self->pivot;
        x_1C = self->field_1C;
    }
    else {
        local.field_8 = object->field_0;
        x_1C = object->field_4;
    }
    local.field_C = x_1C;
    float x_24{};
    if (!object2) {
        local.field_0 = self->size;
        x_24 = self->field_24;
    }
    else {
        local.field_0 = object2->field_0;
        x_24 = object2->field_4;
    }
    local.field_4 = x_24;
    GuiRecord2C guiRecord2C{};
    guiRecord2C.field_0.address = 0;
    guiRecord2C.field_4.length = 0;
    guiRecord2C.field_4.characters.address = 0;
    guiRecord2C.field_C = 0.0f;
    guiRecord2C.field_10 = 0.0f;
    guiRecord2C.field_14 = 0.0f;
    guiRecord2C.field_18 = 0.0f;
    guiRecord2C.field_1C = 0.0f;
    guiRecord2C.field_20 = 0.0f;
    guiRecord2C.field_24 = 1.0f;
    guiRecord2C.field_28 = 1.0f;
    Object_13 local2{};
    local2.field_0 = 0.0f;
    local2.field_4 = 0.0f;
    local2.field_8 = 1.0f;
    local2.field_C = 1.0f;
    exe::GuiManager_GetOrCreate(self);
    guiRecord2C.field_0.address = addressOf(exe::GUI_ResolveTextureAndAtlasUV(string, &local2, &local, 1.0f));
    guiRecord2C.field_4.assign(*string);
    float x_0 = local.field_0;
    guiRecord2C.field_24 = local2.field_8;
    guiRecord2C.field_1C = local2.field_0;
    guiRecord2C.field_20 = local2.field_4;
    guiRecord2C.field_28 = local2.field_C;
    GuiFrameBox guiFrameBox{};
    if (x_0 == 0.0f && local.field_4 == 0.0f) {
        auto* textureNativeSize = exe::GuiFrameBox_TextureNativeSize(&guiFrameBox, guiRecord2C.field_0);
        x_0 = textureNativeSize->field_0;
        local.field_0 = x_0;
        local.field_4 = textureNativeSize->field_4;
    }
    guiRecord2C.field_C = local.field_8;
    guiRecord2C.field_14 = x_0;
    auto* object3 = &self->states;
    guiRecord2C.field_10 = local.field_C;
    guiRecord2C.field_18 = local.field_4;
    exe::function_AD29D0(object3, &guiRecord2C);
    auto* child_4 = object3->field_4.get();
    s32 value{};
    if (!child_4) {
        value = 0;
    }
    else {
        const s32 value2 = s32(object3->field_8.address - addressOf(child_4)) / 44;
        value = value2;
    }
    exe::GuiTextureRef_Release(&guiRecord2C);
    return value - 1;
}

// AD2DF0
s32 GuiIcon_CreateGeometryAndResetPosition_Provisional(GuiAnimIcon* self) {
    return exe::GuiIcon_CreateGeometryAndResetPosition_Provisional(self);
}

// AD3040
void GuiAnimIcon_Update(GuiAnimIcon* self, s32 arg1) {
    exe::GuiIcon_Update(self, arg1);
    if (self->field_140 == 0) return;
    const s32 value_4 = self->field_F0.field_4;
    auto* object = &self->field_F0;
    if (value_4 == 0 || object->field_8 - value_4 >> 6 == 0) return;
    auto* result = callVirtual<Object_18*>(g_1090AB0.get(), 5);
    const float x = 1e+03f / self->field_138;
    float x2 = float(self->field_13C);
    if (self->field_13C < 0) x2 += 4.2949673e+09f;
    const float x3 = 1e+03f * float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
    if (!(x3 > x + x2)) return;
    auto* result2 = callVirtual<Object_19*>(g_1090AB0.get(), 5);
    const s32 startsAtFirst = self->startsAtFirst;
    const s32 value = bitsOf(float(double(std::int64_t(result2->field_0)) / double(std::int64_t(result2->field_8))) * 1e+03f);
    s32 local{};
    local = u16(value) | 0xC00u;
    local = s32(s64(floatOf(value)));
    self->field_13C = local;
    u32 value2{};
    if (u8(startsAtFirst) != 0) {
        const s32 value_42 = object->field_4;
        const s32 value3 = value_42 != 0 ? object->field_8 - value_42 >> 6 : 0;
        if (value3 - 1 == s16(self->field_EC)) {
            if (self->field_141 != 0) callVirtual(self, 34 /* SelectState */, {0, 0, 1.0f});
            return;
        }
        if (u8(startsAtFirst) != 0) {
            value2 = (u8(startsAtFirst) != 0) * 2 - 1;
            callVirtual(self, 34 /* SelectState */, {(value2 & 0xFFFF0000u) | u16(u16(value2) + self->field_EC), 0, 1.0f});
            return;
        }
    }
    if (self->field_EC != 0) {
        value2 = (u8(startsAtFirst) != 0) * 2 - 1;
        callVirtual(self, 34 /* SelectState */, {(value2 & 0xFFFF0000u) | u16(u16(value2) + self->field_EC), 0, 1.0f});
        return;
    }
    if (self->field_141 != 0) callVirtual(self, 34 /* SelectState */, {exe::STL_GuiIconStateVector_Size(object) - 1, 0, 1.0f});
}

// AD3430
s32 GuiAnimIcon_ReadProperties(GuiAnimIcon* self, Object_20* object) {
    exe::GuiIcon_ReadProperties(self, object);
    callVirtual(object, 3, {0, kText_FPS, 2, &self->field_138, 2, 3e+01f});
    callVirtual(object, 3, {0, kText_PlaybyDefault, 3, &self->field_140, 3, 1});
    callVirtual(object, 3, {0, kText_Loop, 3, &self->field_141, 3, 1});
    return callVirtual<s32>(object, 3, {0, kText_Forward, 3, &self->startsAtFirst, 3, 1});
}

// AD3550
void GuiAnimIcon_DescribeProperties(GuiAnimIcon* self, Object_21* object) {
    exe::GuiIcon_DescribeProperties(self, object);
    Object_23 local{};
    local.field_0 = 2;
    TaggedValue taggedValue{};
    taggedValue.tag = 2;
    at<float>(&local, 4) = 3e+01f;
    taggedValue.value = bitsOf(self->field_138);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) callVirtual(object, 3, {0, kText_FPS, taggedValue.tag, taggedValue.value});
    const s32 value_140 = self->field_140;
    local.field_0 = 3;
    local.field_4 = 1;
    taggedValue.tag = 3;
    part<u8>(taggedValue.value, 0) = u8(value_140);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_PlaybyDefault, taggedValue.tag, taggedValue.value});
    }
    const s32 value_141 = self->field_141;
    local.field_0 = 3;
    local.field_4 = 1;
    taggedValue.tag = 3;
    part<u8>(taggedValue.value, 0) = u8(value_141);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) callVirtual(object, 3, {0, kText_Loop, taggedValue.tag, taggedValue.value});
    const s32 startsAtFirst = self->startsAtFirst;
    local.field_0 = 3;
    local.field_4 = 1;
    taggedValue.tag = 3;
    part<u8>(taggedValue.value, 0) = u8(startsAtFirst);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_Forward, taggedValue.tag, taggedValue.value});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_AD1880), "auto_menu", "function_AD1880", GAME_CDECL(function_AD1880)},
    {EXE_ROW(fn::menu::GuiFrameBox_VisitChildPaths), "auto_menu", "GuiFrameBox_VisitChildPaths", GAME_MEMBER(GuiFrameBox_VisitChildPaths)},
    {EXE_ROW(fn::menu::fn_AD2110), "auto_menu", "function_AD2110", GAME_MEMBER(function_AD2110)},
    {EXE_ROW(fn::menu::fn_AD2150), "auto_menu", "function_AD2150", GAME_STDCALL(function_AD2150)},
    {EXE_ROW(fn::menu::fn_AD2330), "auto_menu", "function_AD2330", GAME_MEMBER(function_AD2330)},
    {EXE_ROW(fn::menu::function_AD2900), "auto_menu", "function_AD2900", GAME_MEMBER(function_AD2900)},
    {EXE_ROW(fn::menu::GuiFrameBox_InsertStateRecord), "auto_menu", "GuiFrameBox_InsertStateRecord", GAME_MEMBER(GuiFrameBox_InsertStateRecord)},
    {EXE_ROW(fn::menu::GuiFrameBox_AddTextureState), "auto_menu", "GuiFrameBox_AddTextureState", GAME_MEMBER(GuiFrameBox_AddTextureState)},
    {EXE_ROW(fn::menu::GuiIcon_CreateGeometryAndResetPosition_Provision), "auto_menu", "GuiIcon_CreateGeometryAndResetPosition_Provisional", GAME_MEMBER(GuiIcon_CreateGeometryAndResetPosition_Provisional)},
    {EXE_ROW(fn::menu::GuiAnimIcon_Update), "auto_menu", "GuiAnimIcon_Update", GAME_MEMBER(GuiAnimIcon_Update)},
    {EXE_ROW(fn::menu::GuiAnimIcon_ReadProperties), "auto_menu", "GuiAnimIcon_ReadProperties", GAME_MEMBER(GuiAnimIcon_ReadProperties)},
    {EXE_ROW(fn::menu::GuiAnimIcon_DescribeProperties), "auto_menu", "GuiAnimIcon_DescribeProperties", GAME_MEMBER(GuiAnimIcon_DescribeProperties)},
};
extern "C" const x32::Fn k3a_00AD1880 = GAME_CDECL(function_AD1880); extern "C" void k3_00AD1880(x32::Cpu& c) { k3a_00AD1880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD2110 = GAME_MEMBER(function_AD2110); extern "C" void k3_00AD2110(x32::Cpu& c) { k3a_00AD2110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD2150 = GAME_STDCALL(function_AD2150); extern "C" void k3_00AD2150(x32::Cpu& c) { k3a_00AD2150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD2330 = GAME_MEMBER(function_AD2330); extern "C" void k3_00AD2330(x32::Cpu& c) { k3a_00AD2330(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
