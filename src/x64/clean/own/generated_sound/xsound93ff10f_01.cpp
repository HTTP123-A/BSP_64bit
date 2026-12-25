// xsound93ff10f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/input/device_owner/state.h"
#include "xsound93ff10f_calls.h"

namespace game::xsound93ff10f {
namespace {
// 93FF10
// to polish: 49 places without a name, block left with break, long
void SoundOverlay_Draw(s32 value, s32 arg1) {
    Object_6 local{};
    local.field_8 = floatOf(value);
    exe::array12_resize(value + 4, 0);
    auto* diagnosticSink = g_F8BBD8.get();
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 16) = addressOf(diagnosticSink);
    Object_7 local2{};
    local2.field_0.address = 0;
    local2.field_4 = 0;
    local2.field_8 = 0;
    auto* child_8C = diagnosticSink->field_8C.get();
    auto* object = advance(child_8C, diagnosticSink->field_90 * 4);
    local.field_10.address = addressOf(object);
    s32 value_4{};
    if (child_8C == object) {
        value_4 = 0;
    }
    else {
        value_4 = 0;
        s32 value_8 = 0;
        do {
            at<s32>(&string, 8) = part<s32>(child_8C->items_0, 0);
            if (value_4 == value_8) {
                s32 value2 = value_8 * 2;
                if (value2 <= 1) value2 = 1;
                exe::array4_reserve(&local2, value2);
                value_4 = local2.field_4;
                value_8 = local2.field_8;
            }
            auto* p = as<Ref<SoundOverlay>>(advance(local2.field_0.get(), value_4 * 4));
            if (p) (*p).address = at<s32>(&string, 8);
            ++value_4;
            child_8C = advance(child_8C, 4);
            local2.field_4 = value_4;
        } while (child_8C != local.field_10.get());
    }
    auto* child_0 = local2.field_0.get();
    exe::qsort_s(child_0, value_4, 4, kFunction_SoundOverlay_CompareByVfunc1C, 0);
    exe::StreamedDialogManager_DrawDebug(g_F8BBCC);
    struct { String part; u8 rest[12]; } string2_{};
    String& string2 = string2_.part;
    at<float>(&string2, 8) = diagnosticSink->field_F4;
    at<float>(&string2, 12) = diagnosticSink->field_F8;
    auto* object2 = advance(child_0, value_4 * 4);
    at<float>(&string2, 16) = diagnosticSink->field_FC;
    local.soundOverlay_C.address = 0;
    at<float>(&string, 8) = 0.0f;
    local.field_10.address = addressOf(object2);
    OnGameStack<SoundSampleOptions, 72> soundSampleOptions_;
    SoundSampleOptions& soundSampleOptions = *soundSampleOptions_.get();
    SoundSampleOptions soundSampleOptions2{};
    if (child_0 != object2) {
        do {
            at<float>(&string, 12) = callVirtualFloat(pointer<void>(part<s32>(child_0->items_0, 0)), 7);
            if (at<float>(&string, 12) != 0.0f) {
                auto* options = exe::SoundSample_GetOptions(at<s32>(pointer<u8>(part<s32>(child_0->items_0, 0)), 76));
                if (options->field_0 == 1) {
                    callVirtual(pointer<void>(part<s32>(child_0->items_0, 0)), 14, {&soundSampleOptions2.field_58});
                    if (exe::Camera_ProjectWorldToScreenXY(&soundSampleOptions2.field_58, &local, 2, 1) == 7) {
                        SoundOverlay* soundOverlay = pointer<SoundOverlay>(part<s32>(child_0->items_0, 0));
                        soundSampleOptions.field_3C.field_0 = bitsOf(local.field_0);
                        soundSampleOptions.field_40 = bitsOf(local.field_4);
                        auto* label = exe::sound_overlay_place_label(local.field_8, &soundSampleOptions2.field_4C, soundSampleOptions.field_3C.field_0, soundSampleOptions.field_40, soundOverlay);
                        local.field_0 = label->field_0;
                        local.field_4 = label->field_4;
                        at<float>(&string, 12) = local.field_0 - 512.0f;
                        const float x = local.field_4 - 384.0f;
                        const float x2 = at<float>(&string, 12);
                        const float x3 = std::sqrt(x2 * x2 + x * x);
                        if ((!local.soundOverlay_C || at<float>(&string, 8) > x3) && 2e+02f > x3) {
                            local.soundOverlay_C.address = part<s32>(child_0->items_0, 0);
                            at<float>(&string, 8) = x3;
                        }
                    }
                }
            }
            child_0 = advance(child_0, 4);
        } while (child_0 != local.field_10.get());
    }
    auto* child_02 = local2.field_0.get();
    Camera camera{};
    String string3{};
    u32 local4[2]{};
    u32 local5[129]{};
    if (child_02 != local.field_10.get()) {
        do {
            callVirtual(pointer<void>(part<s32>(child_02->items_0, 0)), 5);
            at<float>(&string, 12) = callVirtualFloat(pointer<void>(part<s32>(child_02->items_0, 0)), 7);
            if (at<float>(&string, 12) != 0.0f && u8(arg1) != 0) {
                String* string4 = pointer<String>(at<s32>(pointer<u8>(part<s32>(child_02->items_0, 0)), 76) + 80);
                string.length = 0;
                string.characters.address = 0;
                string.assign(*string4);
                string2.length = 0;
                string2.characters.address = 0;
                exe::NativeString_Resize(&string2, 1, 1);
                auto* characters = string2.characters.get();
                const s32 length2 = string2.length;
                if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_CE7898), u32(length2 + 1));
                const s32 reverseFindHeader = exe::NativeString_ReverseFindHeader(&string, &string2, 0x7fffffff);
                if (characters) {
                    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
                }
                if (reverseFindHeader != -1) {
                    auto* substring = exe::NativeString_Substring(&string, &soundSampleOptions2.field_78, reverseFindHeader + 1, 0x7fffffff);
                    string.assign(*substring);
                    soundSampleOptions2.field_78.destroy();
                }
                string3.length = 0;
                string3.characters.address = 0;
                exe::NativeString_Resize(&string3, 1, 1);
                auto* characters2 = string3.characters.get();
                const s32 length3 = string3.length;
                if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::strings::dot), u32(length3 + 1));
                const s32 reverseFindHeader2 = exe::NativeString_ReverseFindHeader(&string, &string3, 0x7fffffff);
                if (characters2) {
                    auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length3 + 1, 1);
                }
                if (reverseFindHeader2 != -1) {
                    auto* substring2 = exe::NativeString_Substring(&string, &soundSampleOptions2.field_4C, 0, reverseFindHeader2);
                    string.assign(*substring2);
                    soundSampleOptions2.field_4C.destroy();
                }
                exe::SoundSampleOptions_CopyConstruct(&soundSampleOptions2, exe::SoundSample_GetOptions(at<s32>(pointer<u8>(part<s32>(child_02->items_0, 0)), 76)));
                SoundOverlay* soundOverlay2 = pointer<SoundOverlay>(part<s32>(child_02->items_0, 0));
                camera.vtable = at<float>(&string2, 8);
                camera.references = at<float>(&string2, 12);
                camera.bounds = at<float>(&string2, 16);
                auto* options2 = exe::SoundSample_GetOptions(soundOverlay2->soundSample_4C);
                if (options2->field_0 == 1) {
                    auto* result = callVirtual<Vec3*>(pointer<void>(part<s32>(child_02->items_0, 0)), 14, {&soundSampleOptions2.field_68});
                    camera.vtable = result->x;
                    camera.references = result->y;
                    camera.bounds = result->z;
                }
                const s32 value3 = soundSampleOptions2.field_20 != 0 ? kText_Lin : kText_Log;
                at<float>(&string, 8) = at<float>(&string2, 8) - camera.vtable;
                soundSampleOptions2.field_54 = at<float>(&string2, 12) - camera.references;
                const float x4 = at<float>(&string, 8);
                const float x_54 = soundSampleOptions2.field_54;
                const float x5 = at<float>(&string2, 16) - camera.bounds;
                auto* characters3 = string.characters.get();
                const float x6 = std::sqrt(x_54 * x_54 + x4 * x4 + x5 * x5);
                if (!string.characters) characters3 = pointer<char>(game::exe::var::data::data_F89B30);
                const s32 value4 = s32(soundSampleOptions2.field_C);
                const s32 value5 = s32(1e+02f * soundSampleOptions2.field_4);
                exe::sprintf(local5, kText_s_d_s_d_d_dm_d, characters3, value5, value3, value4, s32(soundSampleOptions2.field_10), s32(x6), s32(at<float>(&string, 12) * 1e+02f));
                SoundSample* soundSample = pointer<SoundSample>(at<s32>(pointer<u8>(part<s32>(child_02->items_0, 0)), 76));
                auto* options3 = exe::SoundSample_GetOptions(soundSample);
                if (options3->field_0 == 1 && exe::Camera_ProjectWorldToScreenXY(&camera, &local, 2, 1) == 7) {
                    auto* pair = exe::array12_find_pair(local.field_8, local4, part<s32>(child_02->items_0, 0));
                    local.field_0 = pair->field_0;
                    local.field_4 = pair->field_4;
                    if (part<s32>(child_02->items_0, 0) == s32(local.soundOverlay_C.address)) {
                        if (!(g_F89B2C & 1)) {
                            global<u32>(game::exe::var::data::data_F89B2C) |= 1;
                            g_F89B2A = 255;
                            g_F89B29 = 0;
                            g_F89B28 = 0;
                            g_F89B2B = 255;
                        }
                        soundSampleOptions.field_44 = addressOf(local5);
                        soundSampleOptions.field_40 = global<s32>(game::exe::var::data::data_F89B28);
                        soundSampleOptions.field_3C.field_0 = bitsOf(local.field_4);
                        soundSampleOptions.field_38 = bitsOf(local.field_0);
                        exe::Diagnostic_FormatLargeBuffer(g_E188A8, soundSampleOptions.field_38, soundSampleOptions.field_3C.field_0, soundSampleOptions.field_40, local5);
                    }
                    else {
                        soundSampleOptions.field_40 = bitsOf(local.field_4);
                        soundSampleOptions.field_3C.field_0 = bitsOf(local.field_0);
                        exe::DiagnosticPrintf(g_E188A8, soundSampleOptions.field_3C.field_0, soundSampleOptions.field_40, local5);
                    }
                }
                else {
                    exe::DiagnosticSink_GetOrCreate(0);
                }
                exe::SoundSampleParameters_Resize(&soundSampleOptions2.field_3C, 0);
                exe::free(soundSampleOptions2.field_3C.field_0);
                string.destroy();
            }
            child_02 = advance(child_02, 4);
        } while (child_02 != local.field_10.get());
        diagnosticSink = pointer<DiagnosticSink>(at<s32>(&string, 16));
        value_4 = local2.field_4;
    }
    soundSampleOptions2.field_48 = 0;
    exe::function_A4C296(diagnosticSink->field_44, &soundSampleOptions2.field_48);
    u32 local3{};
    exe::function_A4C290(diagnosticSink->field_44, &soundSampleOptions2.field_C0, 0, 0, &local3);
    exe::DiagnosticSink_GetOrCreate(0);
    exe::DiagnosticSink_GetOrCreate(0);
    exe::DiagnosticSink_GetOrCreate(0);
    exe::DiagnosticSink_GetOrCreate(0);
    exe::DiagnosticSink_GetOrCreate(0);
    g_F8BBD8->field_160 = 0;
    exe::DiagnosticSink_GetOrCreate(0);
    g_F8BBD8->field_164 = 0;
    exe::DiagnosticSink_GetOrCreate(0);
    auto* diagnosticSink2 = g_F8BBD8.get();
    diagnosticSink2->field_168 = 0;
    exe::DiagnosticSink_GetOrCreate(diagnosticSink2);
    auto* soundOverlay_C = local.soundOverlay_C.get();
    if (soundOverlay_C && u8(arg1) != 0) {
        u32 value6{};
        u32 value7{};
        do {
            exe::SoundSampleOptions_CopyConstruct(&soundSampleOptions2, exe::SoundSample_GetOptions(soundOverlay_C->soundSample_4C));
            value7 = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 32) * 65536;
            value6 = exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 33) * 0x1000000;
            auto* singleton3 = exe::InputManager_GetSingleton(0);
            Object_18* object3 = pointer<Object_18>(singleton3->field_4 + 2496);
            if (object3->field_28 != 0) {
                value7 = (value7 & 0xFFFFFFu) | 0x1000000u;
                if (object3->field_24 > 0.0f) break;
            }
            value7 &= 0xFFFFFFu;
        } while (false);
        auto* singleton4 = exe::InputManager_GetSingleton(0);
        Object_19* object4 = pointer<Object_19>(singleton4->field_4 + 2544);
        s32 value8 = object4->field_28 != 0 && object4->field_24 > 0.0f;
        u32 value9{};
        u32 value10{};
        do {
            const s32 value11 = u8(value7 >> 16);
            value9 = u8(value8) * 0x1000000;
            value10 = (value7 & 0xFF00FFFFu) | ((value6 >> 24) | u8(value11)) * 65536;
            if (u8(value11) != 0) {
                if (value10 >> 24 == 0u) {
                    if (u8(value8) == 0) {
                        soundSampleOptions2.field_4 += 0.05f;
                        break;
                    }
                    soundSampleOptions.field_44 = value11;
                    soundSampleOptions.field_44 = bitsOf(soundSampleOptions2.field_10);
                    soundSampleOptions2.field_10 = exe::SoundOverlay_AxisStep(1, soundSampleOptions.field_44);
                }
                else {
                    if (u8(value8) != 0) break;
                    soundSampleOptions.field_44 = value11;
                    soundSampleOptions.field_44 = bitsOf(soundSampleOptions2.field_C);
                    soundSampleOptions2.field_C = exe::SoundOverlay_AxisStep(1, soundSampleOptions.field_44);
                    const float x_C = soundSampleOptions2.field_C;
                    if (0.0f > x_C) {
                        soundSampleOptions2.field_C = 0.0f;
                    }
                    else if (x_C > soundSampleOptions2.field_10) {
                        soundSampleOptions2.field_C = soundSampleOptions2.field_10;
                    }
                    else {
                        soundSampleOptions2.field_C = soundSampleOptions2.field_C;
                    }
                }
                value8 = value9 >> 24;
            }
        } while (false);
        if (value6 >> 24 != 0u) {
            if (value10 >> 24 == 0u) {
                if (u8(value8) == 0) {
                    soundSampleOptions2.field_4 -= 0.05f;
                }
                else {
                    soundSampleOptions.field_44 = bitsOf(soundSampleOptions2.field_10);
                    soundSampleOptions2.field_10 = exe::SoundOverlay_AxisStep(0, soundSampleOptions.field_44);
                    const float x7 = !(soundSampleOptions2.field_C > soundSampleOptions2.field_10) ? soundSampleOptions2.field_10 : soundSampleOptions2.field_C;
                    soundSampleOptions2.field_10 = x7;
                }
            }
            else if (u8(value8) == 0) {
                soundSampleOptions.field_44 = bitsOf(soundSampleOptions2.field_C);
                soundSampleOptions2.field_C = exe::SoundOverlay_AxisStep(0, soundSampleOptions.field_44);
                const float x_C2 = soundSampleOptions2.field_C;
                if (0.0f > x_C2) {
                    soundSampleOptions2.field_C = 0.0f;
                }
                else if (x_C2 > soundSampleOptions2.field_10) {
                    soundSampleOptions2.field_C = soundSampleOptions2.field_10;
                }
                else {
                    soundSampleOptions2.field_C = soundSampleOptions2.field_C;
                }
            }
        }
        do {
            at<s32>(&string, 16) = s32(soundSampleOptions2.field_4 / 0.05f + 0.5f);
            local.field_8 = float(at<s32>(&string, 16)) * 0.05f;
            float x_8{};
            if (0.05f > local.field_8) {
                x_8 = 0.05f;
            }
            else {
                x_8 = local.field_8;
                if (x_8 > 1.0f) {
                    soundSampleOptions2.field_4 = 1.0f;
                    break;
                }
            }
            soundSampleOptions2.field_4 = x_8;
        } while (false);
        bool leave = false;
        do {
            auto* object_20 = g_F8BBF4.get();
            auto* child_4 = object_20->field_6C.field_4.get();
            auto* object5 = &object_20->field_6C;
            if (child_4 && object5->field_8 - s32(addressOf(child_4)) >> 2 != 0) {
                checked::checkIndex<4>(object5, 0);
                auto* object6 = (*object5->field_4.get()).get();
                if (object6 && input::historyOf(object6).pressed(0x26) && value9 >> 24 != 0u) {
                    soundSampleOptions2.field_20 = soundSampleOptions2.field_20 == 0;
                    break;
                }
            }
            if (u8(value10 >> 16) == 0) {
                leave = true;
                break;
            }
        } while (false);
        if (!leave) {
            exe::SoundSampleOptions_CopyConstruct(&soundSampleOptions, &soundSampleOptions2);
            auto* soundOverlay_C2 = local.soundOverlay_C.get();
            exe::SoundOverlay_ApplySampleSettings_placed(soundOverlay_C2, &soundSampleOptions);
            exe::SoundManager_DirtyClassEntries(g_F8BBD8, 65535);
        }
        exe::SoundSampleParameters_Resize(&soundSampleOptions2.field_3C, 0);
        exe::free(soundSampleOptions2.field_3C.field_0);
    }
    auto* frontEnd = g_E188A8.get();
    struct { Matrix44 part; u8 rest[60]; } matrix44_{};
    Matrix44& matrix44 = matrix44_.part;
    if (frontEnd && frontEnd->transform_19FC) {
        auto* transform_19FC = frontEnd->transform_19FC.get();
        if (!(transform_19FC->flags & 2)) {
            exe::Transform_RefreshWorldMatrix(transform_19FC);
            frontEnd = g_E188A8.get();
        }
        std::memcpy(&matrix44, &transform_19FC->world, 64u);
        std::memcpy(&soundSampleOptions2.field_80, &matrix44, 64u);
        if (frontEnd->field_1ED4) {
            auto* result2 = callVirtual<Object_25*>(frontEnd->field_1ED4.get(), 72, {&soundSampleOptions2});
            soundSampleOptions2.field_80 = result2->field_0;
            soundSampleOptions2.field_84 = result2->field_4;
            soundSampleOptions2.field_88 = result2->field_8;
            soundSampleOptions2.field_8C = result2->field_C;
            soundSampleOptions2.field_90 = result2->field_10;
            soundSampleOptions2.field_94 = result2->field_14;
            soundSampleOptions2.field_98 = result2->field_18;
            soundSampleOptions2.field_9C = result2->field_1C;
            soundSampleOptions2.field_A0 = result2->field_20;
            soundSampleOptions2.field_A4 = result2->field_24;
            soundSampleOptions2.field_A8 = result2->field_28;
            soundSampleOptions2.field_AC = result2->field_2C;
            soundSampleOptions2.field_B0.field_0 = result2->field_30;
            soundSampleOptions2.field_B4 = result2->field_34;
            soundSampleOptions2.field_B8 = result2->field_38;
            soundSampleOptions2.field_BC = result2->field_3C;
        }
        if (exe::Matrix44_NotEqual(&matrix44, &soundSampleOptions2.field_80)) {
            soundSampleOptions.field_3C.field_0 = addressOf(&soundSampleOptions2.field_68);
            soundSampleOptions.field_3C.field_0 = bitsOf(3.0f);
            soundSampleOptions2.field_68 = 1.0f;
            soundSampleOptions2.field_6C = 1.0f;
            soundSampleOptions2.field_70 = 1.0f;
            soundSampleOptions2.field_74 = 1.0f;
            soundSampleOptions2.field_58.vtable = 1.0f;
            soundSampleOptions2.field_58.references = 1.0f;
            soundSampleOptions2.field_58.bounds = 1.0f;
            soundSampleOptions2.field_64 = 1.0f;
            exe::DebugDraw_WireSphereMarker(&soundSampleOptions2.field_B0, &soundSampleOptions2.field_58, soundSampleOptions.field_3C.field_0, &soundSampleOptions2.field_68, 1);
        }
    }
    const s32 value_82 = local2.field_8;
    Object_10* new_{};
    if (value_82 < 0 && value_82 < 1) {
        new_ = exe::operator_new(4);
        if (value_4 > 0) {
            const s32 value12 = s32(local2.field_0.address - addressOf(new_));
            auto* object7 = new_;
            s32 value13 = value_4;
            for (;;) {
                if (object7) part<s32>(object7->items_0, 0) = at<s32>(object7, value12);
                object7 = advance(object7, 4);
                const s32 value14 = value13 - 1;
                if (value13 == 1) break;
                value13 = value14;
            }
        }
        exe::free(local2.field_0);
    }
    else {
        new_ = local2.field_0.get();
    }
    bool yes = value_4 <= 0;
    if (value_4 < 0) {
        auto* object8 = as<Object_11>(advance(new_, value_4 * 4));
        s32 value15 = -value_4;
        for (;;) {
            if (object8) object8->field_0 = 0;
            object8 = advance(object8, 4);
            const s32 value16 = value15 - 1;
            if (value15 == 1) break;
            value15 = value16;
        }
        yes = value_4 <= 0;
    }
    if (!yes) {
        do {
            --value_4;
        } while (value_4 > 0);
    }
    exe::free(new_);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundOverlay_Draw), "auto_sound", "SoundOverlay_Draw", GAME_MEMBER(SoundOverlay_Draw)},
};
const bool installed = install(rows);
}  // namespace
}
