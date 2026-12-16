// xmenu817380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu817380e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu817380e {
namespace {
// 817380
void Unit_BroadcastControlledPartFlag(Unit* self, s32 arg1) {
    const s32 value = u8(arg1);
    auto* child_FFC = self->field_FFC.get();
    self->field_1008 = u8(value);
    auto* p = child_FFC + self->field_1000;
    for (; child_FFC != p; ++child_FFC) {
        const float x = u8(value) == 0 ? 1.0f : 0.0f;
        exe::EffectGroup_SetScalar(*child_FFC, x);
    }
}

// 846FD0
ShipyardSlot* function_846FD0(Object_3* self, ShipyardSlot* out, s32 index) {
    const s32 value_794 = self->field_794;
    exe::ShipyardSlot_CopyConstruct(out, index * 76 + self->field_794);
    return out;
}

// 851E90
FixedStringBuilder* FixedStringBuilder_Construct(FixedStringBuilder* self, u32 arg1) {
    self->field_0 = kTable_FixedStringBuilder;
    const s32 new_ = exe::operator_new(arg1 + 1);
    self->field_8 = arg1;
    self->field_4 = new_;
    self->field_C.address = 0;
    return self;
}

// 851EC0
void FixedStringBuilder_Destruct(FixedStringBuilder* self) {
    self->field_0 = kTable_FixedStringBuilder;
    exe::free(self->field_4);
}

// 851F20
FixedStringBuilder* function_851F20(FixedStringBuilder* self, u32 arg1) {
    self->field_0 = kTable_FixedStringBuilder;
    exe::free(self->field_4);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 851F50
FixedStringBuilder* FixedStringBuilder_AppendCString(FixedStringBuilder* self, s32 arg1) {
    const s32 value = s32(std::strlen(as<char>(pointer<void>(arg1))));
    auto* child_C = self->field_C.get();
    if (addressOf(child_C + value) <= self->field_8) {
        std::memcpy(child_C + self->field_4, pointer<void>(arg1), u32(value));
        self->field_C.address = addressOf(self->field_C.get() + value);
        self->field_C.get()[self->field_4] = 0;
    }
    return self;
}

// 851FA0
FixedStringBuilder* FixedStringBuilder_AppendInteger(FixedStringBuilder* self, s32 arg1) {
    u32 local[8]{};
    exe::function_BF9010(arg1, local, 10);
    const s32 value = s32(std::strlen(as<char>(local)));
    auto* child_C = self->field_C.get();
    if (addressOf(child_C + value) <= self->field_8) {
        std::memcpy(child_C + self->field_4, local, u32(value));
        self->field_C.address = addressOf(self->field_C.get() + value);
        self->field_C.get()[self->field_4] = 0;
    }
    return self;
}

// 8520D0
s32 text_buffer_append_format(BSP* self, s32 arg1, s32 arg2) {
    u32 local[256]{};
    const s32 result = exe::function_BF7289(local, 1024, arg1, arg2);
    const s32 particles = self->particles;
    if (u32(particles + result) > self->field_8) return particles;
    std::memcpy(self->order.get() + particles, local, u32(result));
    self->particles += result;
    const s32 particles2 = self->particles;
    self->order.get()[particles2] = 0;
    return particles2;
}

// 852140
FixedStringBuilder* FixedStringBuilder_AppendNativeString(FixedStringBuilder* self, Object_7* object) {
    const s32 value_0 = object->field_0;
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_F8756C;
    auto* child_C = self->field_C.get();
    if (addressOf(child_C + value_0) <= self->field_8) {
        std::memcpy(child_C + self->field_4, pointer<void>(value_4), u32(value_0));
        self->field_C.address = addressOf(self->field_C.get() + value_0);
        self->field_C.get()[self->field_4] = 0;
    }
    return self;
}

// 885470
String* variant_to_short_text(Object_8* self, s32 extra, String* string) {
    String string2{};
    string2.length = 0;
    const s32 value_4 = self->field_4;
    if (value_4 == 0) {
        exe::NativeString_ConstructFromFloat(string, self->field_8);
        return string;
    }
    const s32 value = value_4 - 1;
    if (value_4 != 1) {
        if (value == 4) {
            exe::NativeString_Assign(string, kText_Map);
            return string;
        }
        exe::NativeString_Assign(string, s32(game::exe::var::strings::empty));
        return string;
    }
    exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE436C));
    String string3{};
    exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string3, s32(game::exe::var::rdata::rdata_CE436C), extra, self->field_8), string, &string2);
    string3.destroy();
    string2.destroy();
    return string;
}

// 8855B0
// to polish: 14 places without a name
void variant_append_text(Object_10* self, String* string) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) {
        exe::NativeString_AppendFloat(string, self->field_8);
        return;
    }
    String string2{};
    if (value_4 == 1) {
        exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE436C));
        Object_11* length2 = pointer<Object_11>(string2.length);
        if (length2) {
            Object_11* length3 = pointer<Object_11>(string->length);
            exe::NativeString_Resize(string, advance(length2, s32(addressOf(length3))), 1);
            std::memcpy(string->characters.get() + s32(addressOf(length3)), string2.characters.get(), addressOf(length2));
        }
        auto* characters = string2.characters.get();
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, as<Object_12>(length2->items_1), 1);
        }
        auto* child_8 = self->field_8.get();
        const s32 value = at<s32>(child_8, 0);
        if (value != 0) {
            Object_11* length4 = pointer<Object_11>(string->length);
            exe::NativeString_Resize(string, advance(length4, value), 1);
            std::memcpy(string->characters.get() + s32(addressOf(length4)), pointer<void>(part<s32>(child_8->items_1, 3)), u32(value));
        }
        exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE436C));
        Object_11* length5 = pointer<Object_11>(string2.length);
        auto* characters2 = string2.characters.get();
        if (length5) {
            Object_11* length6 = pointer<Object_11>(string->length);
            exe::NativeString_Resize(string, advance(length5, s32(addressOf(length6))), 1);
            std::memcpy(string->characters.get() + s32(addressOf(length6)), characters2, addressOf(length5));
        }
        if (characters2) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, as<Object_12>(length5->items_1), 1);
        }
    }
    else {
        String string5{};
        if (value_4 == 5) {
            exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE4D38));
            exe::NativeString_Append(string, &string2);
            string2.destroy();
            auto* child_82 = self->field_8.get();
            char* characters3 = pointer<char>(at<s32>(pointer<u8>(part<s32>(child_82->items_1, 3)), 0));
            string2.characters.address = addressOf(characters3);
            string2.length = addressOf(child_82);
            String string3{};
            String string4{};
            for (;;) {
                auto* child_83 = self->field_8.get();
                char* p = pointer<char>(part<s32>(child_83->items_1, 3));
                if (characters3 == p) break;
                auto* text2 = exe::lua_key_to_text(characters3 + 12, &string3);
                const s32 value2 = at<s32>(text2, 0);
                if (value2 != 0) {
                    Object_11* length7 = pointer<Object_11>(string->length);
                    exe::NativeString_Resize(string, advance(length7, value2), 1);
                    std::memcpy(string->characters.get() + s32(addressOf(length7)), pointer<void>(part<s32>(text2->items_1, 3)), u32(value2));
                }
                string3.destroy();
                exe::NativeString_Assign(&string4, s32(game::exe::var::rdata::rdata_CE55BC));
                Object_11* length8 = pointer<Object_11>(string4.length);
                auto* characters4 = string4.characters.get();
                if (length8) {
                    text2 = pointer<Object_11>(string->length);
                    exe::NativeString_Resize(string, advance(length8, s32(addressOf(text2))), 1);
                    std::memcpy(string->characters.get() + s32(addressOf(text2)), characters4, addressOf(length8));
                }
                if (characters4) {
                    auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, as<Object_12>(length8->items_1), 1);
                }
                auto* characters5 = string2.characters.get();
                exe::variant_append_text(characters5 + 28, text2, string);
                exe::NativeString_Assign(&string5, s32(game::exe::var::rdata::rdata_CE5698));
                Object_11* length9 = pointer<Object_11>(string5.length);
                auto* characters6 = string5.characters.get();
                if (length9) {
                    Object_11* length10 = pointer<Object_11>(string->length);
                    exe::NativeString_Resize(string, advance(length9, s32(addressOf(length10))), 1);
                    std::memcpy(string->characters.get() + s32(addressOf(length10)), characters6, addressOf(length9));
                }
                if (characters6) {
                    auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters6, as<Object_12>(length9->items_1), 1);
                }
                exe::MissionLuaVariant_AdvancePair(&string2);
                child_82 = pointer<Object_11>(string2.length);
                characters3 = string2.characters.get();
            }
            exe::NativeString_Assign(&string5, s32(game::exe::var::rdata::rdata_CE4CD4));
            Object_11* length11 = pointer<Object_11>(string5.length);
            auto* characters7 = string5.characters.get();
            if (length11) {
                Object_11* length12 = pointer<Object_11>(string->length);
                exe::NativeString_Resize(string, advance(length11, s32(addressOf(length12))), 1);
                std::memcpy(string->characters.get() + s32(addressOf(length12)), characters7, addressOf(length11));
            }
            if (characters7) {
                auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters7, as<Object_12>(length11->items_1), 1);
            }
        }
        else if (value_4 == 6) {
            exe::NativeString_Assign(&string2, kText_NIL);
            exe::NativeString_Append(string, &string2);
            string2.destroy();
        }
        else if (value_4 == 4) {
            exe::NativeString_Assign(&string5, kText_C_Ptr);
            exe::NativeString_Append(string, &string5);
            exe::NativeString_DestroyStorage(&string5);
        }
    }
}

// 89A390
void Game_PlayNamedMovie(Game* self, s32 goToDebrief) {
    String string{};
    string.construct(pointer<char>(kText_movies));
    auto* characters = string.characters.get();
    String string2{};
    const s32 concat = exe::NativeString_Concat(&string, &string2, self);
    exe::Game_SetEndOfMissionMovie(g_E188A8, concat, goToDebrief);
    string2.destroy();
    if (characters) {
        Object_12* object = pointer<Object_12>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
    }
    if (u8(goToDebrief) != 0) exe::Game_EndScene(g_E188A8, 0);
}

// ---- functions whose arguments come in registers
void enter_885470(Cpu& c) { enterPrivate(c, 1, [&] { return variant_to_short_text(incoming<Object_8*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<String*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::Unit_BroadcastControlledPartFlag), "auto_menu", "Unit_BroadcastControlledPartFlag", GAME_MEMBER(Unit_BroadcastControlledPartFlag)},
    {EXE_ROW(fn::menu::fn_846FD0), "auto_menu", "function_846FD0", GAME_MEMBER(function_846FD0)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_Construct), "auto_menu", "FixedStringBuilder_Construct", GAME_MEMBER(FixedStringBuilder_Construct)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_Destruct), "auto_menu", "FixedStringBuilder_Destruct", GAME_MEMBER(FixedStringBuilder_Destruct)},
    {EXE_ROW(fn::menu::function_851F20), "auto_menu", "function_851F20", GAME_MEMBER(function_851F20)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_AppendCString), "auto_menu", "FixedStringBuilder_AppendCString", GAME_MEMBER(FixedStringBuilder_AppendCString)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_AppendInteger), "auto_menu", "FixedStringBuilder_AppendInteger", GAME_MEMBER(FixedStringBuilder_AppendInteger)},
    {EXE_ROW(fn::menu::text_buffer_append_format), "auto_menu", "text_buffer_append_format", GAME_MEMBER(text_buffer_append_format)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_AppendNativeString), "auto_menu", "FixedStringBuilder_AppendNativeString", GAME_MEMBER(FixedStringBuilder_AppendNativeString)},
    {s32(game::exe::fn::hud::variant_to_short_text_00885470), "auto_menu", "variant_to_short_text", enter_885470},
    {EXE_ROW(fn::hud::variant_append_text_008855b0), "auto_menu", "variant_append_text", GAME_MEMBER(variant_append_text)},
    {EXE_ROW(fn::game::playNamedMovie), "auto_menu", "Game_PlayNamedMovie", GAME_REGISTERS(Game_PlayNamedMovie)},
};
extern "C" const x32::Fn k3a_00846FD0 = GAME_MEMBER(function_846FD0); extern "C" void k3_00846FD0(x32::Cpu& c) { k3a_00846FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851E90 = GAME_MEMBER(FixedStringBuilder_Construct); extern "C" void k3_00851E90(x32::Cpu& c) { k3a_00851E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851EC0 = GAME_MEMBER(FixedStringBuilder_Destruct); extern "C" void k3_00851EC0(x32::Cpu& c) { k3a_00851EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851F50 = GAME_MEMBER(FixedStringBuilder_AppendCString); extern "C" void k3_00851F50(x32::Cpu& c) { k3a_00851F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851FA0 = GAME_MEMBER(FixedStringBuilder_AppendInteger); extern "C" void k3_00851FA0(x32::Cpu& c) { k3a_00851FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00852140 = GAME_MEMBER(FixedStringBuilder_AppendNativeString); extern "C" void k3_00852140(x32::Cpu& c) { k3a_00852140(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
