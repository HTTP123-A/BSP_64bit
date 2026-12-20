// xsound5ba4b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound5ba4b0e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound5ba4b0e {
namespace {
// 5BA4B0
Object_1* function_5BA4B0(Object_1* self, Object_1* object) {
    if (self != object) {
        auto* child_4 = object->field_4.get();
        if (child_4) {
            const u32 value = s32(object->field_8.address - addressOf(child_4)) / 12;
            const u32 value2 = value;
            if (value2 != 0u) {
                auto* child_42 = self->field_4.get();
                u32 value3{};
                if (!child_42) {
                    value3 = 0u;
                }
                else {
                    const u32 value4 = s32(self->field_8.address - addressOf(child_42)) / 12;
                    value3 = value4;
                }
                if (value2 <= value3) {
                    exe::function_5B6F00(child_4, object->field_8, child_42);
                    auto* child_43 = object->field_4.get();
                    if (!child_43) {
                        self->field_8.address = addressOf(self->field_4.get() + s32(addressOf(child_43)));
                        return self;
                    }
                    const s32 value5 = s32(object->field_8.address - addressOf(child_43)) / 12;
                    self->field_8.address = addressOf(self->field_4.get() + value5);
                    return self;
                }
                u32 value6{};
                if (!child_42) {
                    value6 = 0u;
                }
                else {
                    const u32 value7 = (self->field_C - s32(addressOf(child_42))) / 12;
                    value6 = value7;
                }
                Object_2* child_44{};
                Object_2* child_45{};
                if (value2 > value6) {
                    if (child_42) exe::free(child_42);
                    if (!exe::function_5B9EB0(self, exe::function_5B5DF0(object))) return self;
                    child_44 = self->field_4.get();
                    child_45 = object->field_4.get();
                }
                else {
                    child_45 = child_4 + s32(exe::function_5B5DF0(self));
                    exe::function_5B7920(child_4, child_45, child_42);
                    child_44 = self->field_8.get();
                }
                self->field_8.address = addressOf(exe::function_5B7DF0(self, child_45, object->field_8, child_44));
                return self;
            }
        }
        exe::function_5B8DD0(self);
    }
    return self;
}

// 5BABB0
// to polish: 9 places without a name, block left with break
VoiceLine* VoiceLine_Construct(VoiceLine* self, Object_1* object, Unit* unit2, Object_5* object2) {
    auto* object3 = &self->speaker;
    self->record = kTable_VoiceLine;
    object3->field_4.address = 0;
    object3->field_8.address = 0;
    object3->field_C = 0;
    exe::function_5BA4B0(object3, object);
    if (unit2 && (unit2 == g_E188D8.get() || !exe::Unit_IsSelectableForCurrentPlayer(unit2, 1))) unit2 = nullptr;
    String string{};
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    s32 value{};
    do {
        self->unit_2C.address = addressOf(unit2);
        string.length = 0;
        string.characters.address = 0;
        if (exe::function_5B5DF0(object) == 0u) {
            value = 0;
        }
        else {
            u32 value2 = 0u;
            s32 value3 = 0;
            value = 0;
            do {
                checked::checkIndex<12>(object, value2);
                Object_7* object4 = pointer<Object_7>(at<s32>(object->field_4, s32(u32(value3) + 4)));
                if (string.length != 0) {
                    string2.length = 0;
                    string2.characters.address = 0;
                    exe::NativeString_Resize(&string2, 1, 1);
                    auto* characters = string2.characters.get();
                    const s32 length2 = string2.length;
                    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_CF100C), u32(length2 + 1));
                    if (length2 != 0) {
                        const s32 length3 = string.length;
                        exe::NativeString_Resize(&string, length3 + length2, 1);
                        std::memcpy(string.characters.get() + length3, characters, u32(length2));
                    }
                    if (characters) {
                        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
                    }
                }
                const s32 value_0 = object4->field_0;
                if (value_0 != 0) {
                    const s32 length4 = string.length;
                    exe::NativeString_Resize(&string, value_0 + length4, 1);
                    std::memcpy(string.characters.get() + length4, pointer<void>(object4->field_4), u32(value_0));
                }
                if (object4->field_8 >= 0) value = 1;
                value3 = s32(u32(value3) + 12);
                ++value2;
            } while (value2 < exe::function_5B5DF0(object));
            if (string.length != 0) {
                exe::VoiceLine_CreateSubtitleWidgets(self, &string);
                break;
            }
        }
        self->field_20 = 0.0f;
        self->field_24 = 0.0f;
        self->field_28 = 0.0f;
        self->field_14 = 0;
    } while (false);
    if (u8(value) == 0) {
        self->field_18 = -1;
    }
    else {
        self->field_1C = 0;
        for (;;) {
            const s32 value_1C = self->field_1C;
            checked::checkIndex<12>(object, value_1C);
            auto* child_43 = object->field_4.get();
            if (at<s32>(pointer<u8>(at<s32>(child_43, s32(u32(value_1C) * 12 + 4))), 8) >= 0) break;
            ++self->field_1C;
        }
        const s32 value_1C2 = self->field_1C;
        checked::checkIndex<12>(object, value_1C2);
        auto* child_44 = object->field_4.get();
        const u32 value4 = u32(value_1C2) * 3;
        const s32 value5 = at<s32>(child_44, value4 * 4 + 4);
        auto* voiceManager_A4 = g_E198C4->voiceManager_A4.get();
        at<s32>(&string2, 8) = at<s32>(child_44, s32(value4 * 4 + 8));
        auto* voiceSlot = as<VoiceSlot>(advance(voiceManager_A4, 8));
        s32 value6 = 0;
        bool leave = false;
        do {
            if (exe::VoiceSlot_PollState(voiceSlot) == 0) {
                leave = true;
                break;
            }
            ++value6;
            voiceSlot = advance(voiceSlot, 24);
        } while (value6 < 1);
        Ref<Object_5> local{};
        do {
            if (!leave) {
                value6 = -1;
                self->field_18 = value6;
                local.address = 0;
                if (!object2) break;
            }
            else {
                self->field_18 = value6;
                local.address = 0;
                if (!object2) break;
            }
            local.address = addressOf(object2);
            hold(object2);
        } while (false);
        exe::VoiceManager_StartClip(g_E198C4->voiceManager_A4, self->field_18, kTable_VoiceLine_, value5, at<s32>(&string2, 8), local);
    }
    auto* characters2 = string.characters.get();
    if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_E1952E);
    exe::function_4254B0(characters2, kText_Message_displayed_s, characters2);
    string.destroy();
    if (object2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&object2->field_4}) == 0) callVirtual(object2, 0);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::fn_5BA4B0), "auto_sound", "function_5BA4B0", GAME_MEMBER(function_5BA4B0)},
    {EXE_ROW(fn::sound::VoiceLine_Construct), "auto_sound", "VoiceLine_Construct", GAME_MEMBER(VoiceLine_Construct)},
};
extern "C" const x32::Fn k3a_005BA4B0 = GAME_MEMBER(function_5BA4B0); extern "C" void k3_005BA4B0(x32::Cpu& c) { k3a_005BA4B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
