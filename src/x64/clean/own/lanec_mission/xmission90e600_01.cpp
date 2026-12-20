// xmission90e600_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission90e600_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission90e600 {
namespace {
// 90E600
void function_90E600(s32 value, Object_1* object) {
    if (object->field_21 == 0) {
        for (;;) {
            exe::function_90E600(value, object->field_8);
            const s32 value_14 = object->field_14;
            auto* child_0 = object->field_0.get();
            if (value_14 != 0) exe::free(value_14);
            object->field_14 = 0;
            object->field_18 = 0;
            object->field_1C = 0;
            exe::free(object);
            if (child_0->field_21 != 0) break;
            object = child_0;
        }
    }
}

// 920F00
// to polish: block left with break
String* LuaTable_FormatSummary(String* string, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(2);
    exe::NativeString_Assign(string, s32(game::exe::var::rdata::rdata_CE4D38));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    exe::LuaObject_Construct(&luaObject.owned);
    exe::LuaObject_IterateFirst(&luaObject2, &luaObject, &luaObject.owned);
    bool leave = false;
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    LuaValue luaValue{};
    LuaValue luaValue2{};
    String* formatSourceText{};
    s32 length2{};
    s32 length3{};
    SizedStoragePool* singleton{};
    char* child_4{};
    s32 length4{};
    s32 value{};
    s32 length5{};
    while (!exe::LuaObject_IsUnbound(&luaObject)) {
        if (luaObject2.owned == 0) {
            leave = true;
            break;
        }
        string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE55BC));
        auto* characters = string2.characters.get();
        auto* concat = exe::NativeString_Concat(exe::LuaValue_FormatSourceText(&luaValue, &luaObject), &string5, &string2);
        const s32 value_0 = concat->field_0;
        if (value_0 != 0) {
            const s32 length6 = string->length;
            exe::NativeString_Resize(string, value_0 + length6, 1);
            std::memcpy(string->characters.get() + length6, pointer<void>(concat->field_4), u32(value_0));
            characters = string2.characters.get();
        }
        string5.destroy();
        as<String>(&luaValue)->destroy();
        if (characters) {
            const s32 value2 = string2.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
        }
        do {
            if (!exe::LuaObject_IsTable(&luaObject.owned)) {
                formatSourceText = exe::LuaValue_FormatSourceText(&luaValue2, &luaObject.owned);
                length3 = formatSourceText->length;
                if (length3 != 0) {
                    length4 = string->length;
                    exe::NativeString_Resize(string, length3 + length4, 1);
                    std::memcpy(string->characters.get() + length4, formatSourceText->characters.get(), u32(length3));
                }
                child_4 = luaValue2.field_4.get();
                if (!child_4) break;
                value = luaValue2.field_0 + 1;
            }
            else {
                string3.length = 0;
                string3.characters.address = 0;
                exe::NativeString_Resize(&string3, 5, 1);
                child_4 = string3.characters.get();
                length2 = string3.length;
                if (child_4) std::memcpy(child_4, pointer<void>(kText_x), u32(length2 + 1));
                if (length2 != 0) {
                    length5 = string->length;
                    exe::NativeString_Resize(string, length5 + length2, 1);
                    std::memcpy(string->characters.get() + length5, child_4, u32(length2));
                }
                if (!child_4) break;
                value = length2 + 1;
            }
            singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, child_4, value, 1);
        } while (false);
        string4.length = 0;
        string4.characters.address = 0;
        exe::NativeString_Resize(&string4, 1, 1);
        auto* characters2 = string4.characters.get();
        const s32 length7 = string4.length;
        if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::rdata::rdata_CE4BFC), u32(length7 + 1));
        if (length7 != 0) {
            const s32 length8 = string->length;
            exe::NativeString_Resize(string, length8 + length7, 1);
            std::memcpy(string->characters.get() + length8, characters2, u32(length7));
        }
        if (characters2) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, length7 + 1, 1);
        }
        exe::LuaObject_IterateNext(&luaObject2, &luaObject, &luaObject.owned);
        --luaObject2.owned;
    }
    if (leave || luaObject2.owned == 0) {
        string4.length = 0;
        string4.characters.address = 0;
        exe::NativeString_Resize(&string4, 3, 1);
        auto* characters3 = string4.characters.get();
        const s32 length9 = string4.length;
        if (characters3) std::memcpy(characters3, pointer<void>(kText_x_), u32(length9 + 1));
        if (length9 != 0) {
            const s32 length10 = string->length;
            exe::NativeString_Resize(string, length10 + length9, 1);
            std::memcpy(string->characters.get() + length10, characters3, u32(length9));
        }
        if (characters3) {
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters3, length9 + 1, 1);
        }
    }
    string4.length = 0;
    string4.characters.address = 0;
    s32 resize = exe::NativeString_Resize(&string4, 1, 1);
    auto* characters4 = string4.characters.get();
    const s32 length11 = string4.length;
    if (characters4) resize = addressOf(std::memcpy(characters4, pointer<void>(game::exe::var::rdata::rdata_CE4CD4), u32(length11 + 1)));
    if (length11 != 0) {
        const s32 length12 = string->length;
        exe::NativeString_Resize(string, length12 + length11, 1);
        resize = addressOf(std::memcpy(string->characters.get() + length12, characters4, u32(length11)));
    }
    if (characters4) {
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
        resize = exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters4, length11 + 1, 1);
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject.owned, resize)));
    return string;
}

// 923020
void function_923020(u32) {

}

// 923030
void function_923030(u32) {

}

// 923060
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_923060(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    c.esp = entry + 4; return;
}

// 924690
void EntityAddDecal(AnimEntity* self, s32 entity, s32 a, s32 b, s32 c) {
    if (self->field_168 != 0 && callVirtual<s32>(self, 8) != 0) {
        auto* result = callVirtual<Object_8*>(self, 8);
        exe::DecalList_AddDecal(entity, result->field_160->field_C, b, c, a);
    }
}

// 924D90
void EntityWriteArchive(StationaryProp* self, Object_11* archive) {
    callVirtual(archive, 3, {0, kText_type, 1, self->field_C4});
    if (callVirtual<s32>(self, 4 /* NamePointerOrFallback */) != 0) {
        callVirtual(archive, 3, {0, kText_name, 0, callVirtual<s32>(self, 4 /* NamePointerOrFallback */)});
    }
    callVirtual(archive, 3, {0, kText_race, 1, self->field_58});
    callVirtual(archive, 3, {0, kText_party, 1, self->field_54});
    callVirtual(archive, 3, {0, kText_parentID, 4, self->field_3C});
    callVirtual(archive, 3, {0, kText_localFrame, 7, &self->field_74});
    callVirtual(archive, 1, {0, kText_entity});
    callVirtual(archive, 3, {0, kText_active, 3, self->field_5C});
    if (self->field_5D != 0) callVirtual(archive, 3, {0, kText_deadMeat, 3, 1});
    Object_13 local{};
    local.field_4 = 0.0f;
    const float x_150 = self->field_150;
    local.field_0 = 2;
    TaggedValue taggedValue{};
    taggedValue.tag = 2;
    taggedValue.value = x_150;
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(archive, 3, {0, kText_invincible, taggedValue.tag, taggedValue.value});
    }
    callVirtual(archive, 2);
}

// 926390
void MissionEntity_OnDestroyedHook(AnimEntity* self) {
    if (self->field_5D == 0) {
        self->field_5D = 1;
        self->field_60 = 1;
        exe::ObserverEndpoint_NotifySlot08IfAny(self);
        callVirtual(self, 31 /* OnDestroyedReleaseLinks */);
    }
}

// 9277F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9277F0(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    goto at9277F0;
at923060:
    c.esp = entry + 4; return;
at9277F0:
    goto at923060;
}

// 927800
bool function_927800() {
    return false;
}

// 928790
s32 function_928790(GameEntity* self, s32 arg1) {
    return exe::GameEntity_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 9287A0
s32 function_9287A0(GameEntity* self, s32 arg1) {
    return exe::GameEntity_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 929FF0
bool function_929FF0(u32, u32, u32) {
    return false;
}

// 92A220
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_92A220(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_TickableGameEntityDestruct, game::exe::fn::shared::fn_92A220 + 0x8);  // TickableGameEntityDestruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at92A238;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_92A220 + 0x15);  // _free_00bf6989
at92A238:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 92CD70
// to polish: 2 places without a name
void function_92CD70(Object_15* object, Object_15* object2, Object_16* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -20);
            --object3;
            object3->field_0 = at<s32>(object2, -20);
            object3->field_4 = object4->field_4;
            object3->field_8 = object4->field_8;
            object3->field_C = object4->field_C;
            object3->field_10 = object4->field_10;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 92D000
bool GroundRayMarch(BSP* self, Vec3* to, s32 arg2, s32 arg3) {
    Object_18& local = argumentObject<Object_18>(2);
    const s32 value_0 = bitsOf(local.field_0);
    float x = pointer<Vec3>(value_0)->x;
    const s32 value_4 = bitsOf(local.field_4);
    const float x2 = to->x;
    local.field_0 = x;
    float y = pointer<Vec3>(value_0)->y;
    float z = pointer<Vec3>(value_0)->z;
    auto* child_1C = self->field_1C.get();
    const float x3 = to->y + y;
    const float x4 = z + to->z;
    pointer<Vec3>(value_4)->x = x2 + local.field_0;
    pointer<Vec3>(value_4)->y = x3;
    pointer<Vec3>(value_4)->z = x4;
    s32 value{};
    if (exe::World_GroundHeightAt(child_1C->world_30, value_4, &local) == 0) {
        value = 5;
    }
    else {
        bool leave = false;
        float y2{};
        for (;;) {
            y2 = pointer<Vec3>(value_4)->y;
            if (y2 > local.field_0) {
                leave = true;
                break;
            }
            x = pointer<Vec3>(value_4)->x;
            const float x5 = to->x;
            auto* child_1C2 = self->field_1C.get();
            local.field_4 = x;
            z = pointer<Vec3>(value_4)->z;
            pointer<Vec3>(value_4)->x = x5 + local.field_4;
            pointer<Vec3>(value_4)->y = y2 + to->y;
            pointer<Vec3>(value_4)->z = z + to->z;
            if (exe::World_GroundHeightAt(child_1C2->world_30, value_4, &local) == 0) break;
            y = y2;
        }
        if (!leave) {
            y = y2;
            value = 5;
        }
        else {
            value = 5;
        }
    }
    bool groundHeightAt{};
    for (;;) {
        const float x6 = (pointer<Vec3>(value_4)->x + x) * 0.5f;
        const float x7 = (pointer<Vec3>(value_4)->y + y) * 0.5f;
        const float x8 = 0.5f * (pointer<Vec3>(value_4)->z + z);
        groundHeightAt = exe::World_GroundHeightAt(self->field_1C->world_30, value_4, &local);
        if (groundHeightAt && !(x7 > local.field_0)) {
            x = x6;
            y = x7;
            z = x8;
        }
        else {
            pointer<Vec3>(value_4)->x = x6;
            pointer<Vec3>(value_4)->y = x7;
            pointer<Vec3>(value_4)->z = x8;
        }
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    pointer<Vec3>(value_4)->x = x;
    pointer<Vec3>(value_4)->y = y;
    pointer<Vec3>(value_4)->z = z;
    return groundHeightAt;
}

// 92E0B0
s32 function_92E0B0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_92CD30(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

// 92E110
s32 function_92E110(Object_15* object, Object_15* object2, Object_16* object3) {
    exe::function_92CD70(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 20;
    return s32(addressOf(object3)) - value * 20;
}

// 92FD50
void two_vector_element_destroy(Object_20* self) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    const s32 value_4 = self->field_4;
    if (value_4 != 0) exe::free(value_4);
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 92FFC0
void function_92FFC0(Object_21* self) {
    const s32 value_8 = self->field_8;
    if (u32(self->field_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_4 = self->field_4;
    if (u32(value_4) > u32(self->field_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (value_4 != value_8) self->field_8 = exe::function_92F080(value_8, self->field_8, value_4);
}

// 931D90
// to polish: 4 places without a name
void function_931D90(Object_22* object, Object_22* object2, Object_23* object3) {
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

// 93C300
void ShipSystems_PickRandomFailure(ShipSystems* self) {
    auto* singleton = exe::GameSettings_GetSingleton(self);
    auto* child_3E8 = singleton->field_3E8.get();
    s32 value{};
    if (!child_3E8) {
        value = 0;
    }
    else {
        const s32 value2 = s32(u32(singleton->field_3EC) - addressOf(child_3E8)) / 20;
        value = value2;
    }
    const auto checkIndex = [](Object_27* settings, u32 index) {
        const u32 first = settings->field_3E8.address;
        if (!first || index >= u32(s32(u32(settings->field_3EC) - first) / 20))
            call(::game::exe::fn::crt::invalidParameter, 0);
    };
    s32 value3 = exe::RandomThreads_NextU32(1) % u32(value);
    s32 value4{};
    if (value3 <= 0) {
        value4 = 0;
    }
    else {
        value4 = 0;
        for (;;) {
            value4 = (value4 + 1) % value;
            auto* singleton2 = exe::GameSettings_GetSingleton(0);
            checkIndex(singleton2, u32(value4));
            if (at<u8>(singleton2->field_3E8, s32(u32(value4) * 20 + 16)) != 0) {
                const s32 value5 = value3 - 1;
                if (value3 == 1) break;
                value3 = value5;
            }
        }
    }
    auto* singleton3 = exe::GameSettings_GetSingleton(0);
    checkIndex(singleton3, u32(value4));
    auto* object = as<Object_29>(advance(singleton3->field_3E8, s32(u32(value4) * 20)));
    if (object) {
        auto* object2 = as<Object_25>(advance(self, 0x14));
        const s32 value_8 = at<s32>(object2, 8);
        if (u32(at<s32>(object2, 4)) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 value_82 = at<s32>(object2, 8);
        if (u32(at<s32>(object2, 4)) > u32(value_82)) call(::game::exe::fn::crt::invalidParameter, 0);
        const s32 value_4 = at<s32>(object2, 4);
        if (u32(value_4) > u32(at<s32>(object2, 8))) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* string = as<String>(advance(object, 4));
        const s32 find = exe::named_row_find(value_4, value_82, string);
        if (!addressOf(object2)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (find == value_8) {
            Object_26 local{};
            local.field_4.length = 0;
            local.field_4.characters.address = 0;
            const float x_C = object->field_C;
            local.field_0 = -2;
            local.field_C = x_C;
            local.field_4.assign(*string);
            exe::function_93BC30(object2, &local);
            exe::WarningManager_FireFailure(g_F8A0C4, self->field_0, &local.field_4, local.field_C);
            callVirtual(self->field_0.get(), 135, {string, 0});
            local.field_4.destroy();
        }
    }
}

// 93EEE0
float Math_RoundToStep(float value, float step) {
    return step * float(s32(value / step + 0.5f));
}

// 93EFC0
bool Matrix44_NotEqual(Matrix44* self, Object_31* other) {
    if (self->field_0 == other->field_0 && self->field_4 == other->field_4 && self->field_8 == other->field_8 && self->field_C == other->field_C && self->field_10 == other->field_10 && self->field_14 == other->field_14) {
        if (self->field_18 == other->field_18 && self->field_1C == other->field_1C && self->field_20 == other->field_20 && self->field_24 == other->field_24 && self->field_28 == other->field_28 && self->field_2C == other->field_2C) {
            if (self->field_30 == other->field_30 && self->field_34 == other->field_34 && self->field_38 == other->field_38 && self->field_3C == other->field_3C) {
                return false;
            }
        }
    }
    return true;
}

// 93F280
float SoundOverlay_AxisStep(SoundOverlay* self, float x1) {
    if (!(x1 > 0.0f)) x1 = -0.0f - x1;
    float roundToStep{};
    if (1e+02f > x1) {
        const float x = u8(addressOf(self)) == 0 ? -5.0f : 5.0f;
        roundToStep = 5.0f * float(s32((x1 + x) / 5.0f + 0.5f));
    }
    else if (2e+02f > x1) {
        const float x2 = u8(addressOf(self)) == 0 ? -1e+01f : 1e+01f;
        roundToStep = 1e+01f * float(s32((x1 + x2) / 1e+01f + 0.5f));
    }
    else if (5e+02f > x1) {
        const float x3 = u8(addressOf(self)) == 0 ? -5e+01f : 5e+01f;
        roundToStep = 5e+01f * float(s32((x1 + x3) / 5e+01f + 0.5f));
    }
    else {
        float x4{};
        s32 value{};
        if (1e+03f > x1) {
            const float x5 = u8(addressOf(self)) == 0 ? -1e+02f : 1e+02f;
            x4 = x1 + x5;
            value = floatBits(1e+02f);
        }
        else if (4e+03f > x1) {
            const float x6 = u8(addressOf(self)) == 0 ? -2e+02f : 2e+02f;
            x4 = x1 + x6;
            value = floatBits(2e+02f);
        }
        else {
            const float x7 = u8(addressOf(self)) == 0 ? -5e+02f : 5e+02f;
            x4 = x1 + x7;
            value = floatBits(5e+02f);
        }
        roundToStep = exe::Math_RoundToStep(x4, value);
    }
    if (1.0f > roundToStep) return 1.0f;
    if (!(roundToStep > 1e+06f)) return roundToStep;
    return 1e+06f;
}

// ---- functions whose arguments come in registers
void enter_924690(Cpu& c) { enterPrivate(c, 3, [&] { return EntityAddDecal(incoming<AnimEntity*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::fn_90E600), "lanec_mission", "function_90E600", GAME_MEMBER(function_90E600)},
    {EXE_ROW(fn::script::BSP_LuaTable_FormatSummary), "lanec_mission", "LuaTable_FormatSummary", GAME_STDCALL(LuaTable_FormatSummary)},
    {EXE_ROW(fn::mission::function_923020), "lanec_mission", "function_923020", GAME_STDCALL(function_923020)},
    {EXE_ROW(fn::mission::function_923030), "lanec_mission", "function_923030", GAME_STDCALL(function_923030)},
    {s32(game::exe::fn::shared::fn_923060), "lanec_mission", "sub_923060", enter_923060},
    {s32(game::exe::fn::effects::BSP_EntityAddDecal), "lanec_mission", "EntityAddDecal", enter_924690},
    {EXE_ROW(fn::saved::writeEntity), "lanec_mission", "EntityWriteArchive", GAME_MEMBER(EntityWriteArchive)},
    {EXE_ROW(fn::mission::MissionEntity_OnDestroyedHook), "lanec_mission", "MissionEntity_OnDestroyedHook", GAME_MEMBER(MissionEntity_OnDestroyedHook)},
    {s32(game::exe::fn::shared::fn_9277F0), "lanec_mission", "sub_9277F0", enter_9277F0},
    {EXE_ROW(fn::mission::function_927800), "lanec_mission", "function_927800", GAME_STDCALL(function_927800)},
    {EXE_ROW(fn::mission::function_928790), "lanec_mission", "function_928790", GAME_MEMBER(function_928790)},
    {EXE_ROW(fn::mission::function_9287A0), "lanec_mission", "function_9287A0", GAME_MEMBER(function_9287A0)},
    {EXE_ROW(fn::mission::function_929FF0), "lanec_mission", "function_929FF0", GAME_STDCALL(function_929FF0)},
    {s32(game::exe::fn::shared::fn_92A220), "lanec_mission", "sub_92A220", enter_92A220},
    {EXE_ROW(fn::effects::fn_92CD70), "lanec_mission", "function_92CD70", GAME_CDECL(function_92CD70)},
    {EXE_ROW(fn::mission::GroundRayMarch), "lanec_mission", "GroundRayMarch", GAME_MEMBER(GroundRayMarch)},
    {EXE_ROW(fn::mission::function_92E0B0), "lanec_mission", "function_92E0B0", GAME_CDECL(function_92E0B0)},
    {EXE_ROW(fn::mission::function_92E110), "lanec_mission", "function_92E110", GAME_CDECL(function_92E110)},
    {EXE_ROW(fn::other::two_vector_element_destroy_0092fd50), "lanec_mission", "two_vector_element_destroy", GAME_MEMBER(two_vector_element_destroy)},
    {EXE_ROW(fn::effects::fn_92FFC0), "lanec_mission", "function_92FFC0", GAME_MEMBER(function_92FFC0)},
    {EXE_ROW(fn::ships::fn_931D90), "lanec_mission", "function_931D90", GAME_CDECL(function_931D90)},
    {EXE_ROW(fn::mission::ShipSystems_PickRandomFailure), "lanec_mission", "ShipSystems_PickRandomFailure", GAME_MEMBER(ShipSystems_PickRandomFailure)},
    {EXE_ROW(fn::other::BSP_Math_RoundToStep), "lanec_mission", "Math_RoundToStep", GAME_STDCALL(Math_RoundToStep)},
    {EXE_ROW(fn::other::BSP_Matrix44_NotEqual), "lanec_mission", "Matrix44_NotEqual", GAME_MEMBER(Matrix44_NotEqual)},
    {EXE_ROW(fn::sound::BSP_SoundOverlay_AxisStep), "lanec_mission", "SoundOverlay_AxisStep", GAME_MEMBER(SoundOverlay_AxisStep)},
};
extern "C" const x32::Fn k3a_0090E600 = GAME_MEMBER(function_90E600); extern "C" void k3_0090E600(x32::Cpu& c) { k3a_0090E600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00924D90 = GAME_MEMBER(EntityWriteArchive); extern "C" void k3_00924D90(x32::Cpu& c) { k3a_00924D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092CD70 = GAME_CDECL(function_92CD70); extern "C" void k3_0092CD70(x32::Cpu& c) { k3a_0092CD70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092FFC0 = GAME_MEMBER(function_92FFC0); extern "C" void k3_0092FFC0(x32::Cpu& c) { k3a_0092FFC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00931D90 = GAME_CDECL(function_931D90); extern "C" void k3_00931D90(x32::Cpu& c) { k3a_00931D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093EEE0 = GAME_STDCALL(Math_RoundToStep); extern "C" void k3_0093EEE0(x32::Cpu& c) { k3a_0093EEE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093F280 = GAME_MEMBER(SoundOverlay_AxisStep); extern "C" void k3_0093F280(x32::Cpu& c) { k3a_0093F280(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
