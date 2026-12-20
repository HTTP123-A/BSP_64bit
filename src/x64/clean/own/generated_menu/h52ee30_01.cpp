// by hand: fix_menu, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h52ee30_calls.h"

namespace game::h52ee30 {
namespace {
// 52EE30
// to polish: 135 places without a name, block left with break, long
void CreditsScreen_Enter(CreditsScreen* self, s32 extra) {
    auto* soundStream_54 = g_E198AC->soundStream_54.get();
    struct { String part; u8 rest[116]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 60) = addressOf(self);
    float local{};
    if (!soundStream_54) {
        const s32 allocate2 = addressOf(allocate(84u));
        string2.length = allocate2;
        String string{};
        SoundStream* construct{};
        if (allocate2 == 0) {
            construct = nullptr;
        }
        else {
            at<s32>(&string2, 36) = addressOf(&local);
            at<s32>(&string2, 20) = addressOf(&string);
            exe::NativeString_CopyConstruct(&string, &g_E198AC->field_48);
            construct = exe::SoundStream_Construct(allocate2, string.length, string.characters, 0);
        }
        g_E198AC->soundStream_54.address = addressOf(construct);
    }
    exe::SoundStream_RequestStop(g_E198AC->soundStream_50);
    string2.length = 0;
    string2.characters.address = 0;
    auto* object = pointer<Object_6>(game::exe::var::data::data_E18E64);
    Object_6* object2{};
    for (;;) {
        object2 = advance(object, 1);
        if (object->field_0 == 0) break;
        object = object2;
    }
    exe::NativeString_Resize(&string2, advance(object2, -0xE18E65), 1);
    auto* characters = string2.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::data::data_E18E64), u32(string2.length + 1));
    exe::SoundStream_Start(g_E198AC->soundStream_54, &string2);
    string2.destroy();
    auto* soundStream_542 = g_E198AC->soundStream_54.get();
    exe::SoundStream_RequestFadeIn(soundStream_542);
    exe::function_AA33A0(exe::GuiManager_GetOrCreate(soundStream_542), 1);
    string2.construct(pointer<char>(kText_FE_main_credits));
    exe::FrontEndFrame_SetTitle(&string2, extra);
    string2.destroy();
    advance(&string2, 12)->construct(pointer<char>(kText_globals_back));
    advance(&string2, 28)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string2, 20)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string2, 36)->construct(pointer<char>(game::exe::var::strings::empty));
    string2.construct(pointer<char>(game::exe::var::strings::empty));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, 0, &string2, 1, 0, advance(&string2, 36), 1, 0, advance(&string2, 20), 1, 0, advance(&string2, 28), 1, -93, advance(&string2, 12), 2);
    string2.destroy();
    advance(&string2, 36)->destroy();
    advance(&string2, 20)->destroy();
    advance(&string2, 28)->destroy();
    advance(&string2, 12)->destroy();
    auto* guiWidget_1C = self->guiWidget_1C.get();
    local = float(0.0);
    exe::GuiWidget_SetLocalY(guiWidget_1C, local);
    self->field_34 = float(0.0);
    self->field_48 = float(0.0);
    at<float>(&string2, 28) = self->field_40;
    at<float>(&string2, 36) = float(0.0);
    at<float>(&string2, 44) = float(0.0);
    at<float>(&string2, 48) = float(0.0);
    auto* object3 = &self->field_4C;
    at<s32>(&string2, 8) = 0;
    u32 value = 0u;
    u32 local2[3]{};
    u32 local3[3]{};
    u32 local4[513]{};
    s32 value_4{};
    SizedStoragePool* sizedStoragePool{};
    GuiWidget* guiWidget_18{};
    Object_10* size{};
    s32 value2{};
    Object_11* result{};
    float* resolvedPosition{};
    u32 value3{};
    bool leave{};
    char* characters2{};
    GuiWidget* guiWidget_182{};
    Object_10* size2{};
    SizedStoragePool* sizedStoragePool2{};
    s32 value4{};
    s32 value5{};
    Object_12* object4{};
    double value6{};
    s32 value_8{};
    s32 strstr{};
    s32 concat{};
    double value7{};
    GuiText* cloneSubtree{};
    s32 value8{};
    GuiWidget* guiWidget_1C2{};
    s32 value9{};
    s32 value_42{};
    float* resolvedPosition2{};
    float* resolvedPosition3{};
    s32 value_43{};
    for (;;) {
        const s32 value_44 = object3->field_4;
        if (value_44 == 0) break;
        const u32 value10 = (object3->field_8 - value_44) / 36;
        if (value >= value10) break;
        at<s32>(&string2, 12) = 0;
        value3 &= 0xFFFFFFu;
        string2.length = bitsOf(float(0.0));
        bool leave2 = false;
        checked::checkIndex<36>(object3, value);
        const s32 value_46 = object3->field_4;
        const s32 value11 = at<s32>(pointer<u8>(at<s32>(&string2, 8)), value_46);
        bool leave3 = false;
        switch (value11) {
        case 0: {
            cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_10, self->guiWidget_1C);
            value_43 = object3->field_4;
            exe::GuiText_SetLocalisedSource(cloneSubtree, cloneSubtree, at<s32>(&string2, 8) + object3->field_4 + 4, 1);
            value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
            break;
        }
        case 1: {
            cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_14, self->guiWidget_1C);
            value_42 = object3->field_4;
            leave = false;
            do {
                object4 = pointer<Object_12>(object3->field_4 + at<s32>(&string2, 8));
                value_8 = object4->field_8;
                if (value_8 != 0) {
                    strstr = exe::strstr(value_8, s32(game::exe::var::rdata::rdata_CED1C4));
                    if (strstr != 0 && strstr - object4->field_8 != -1) {
                        result = exe::function_52D290(object3, value);
                        characters2 = result->field_4.characters.get();
                        if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_E18E64);
                        exe::WideString_ConstructFromCString(advance(&string2, 72), characters2);
                        value4 = at<s32>(&string2, 76);
                        value5 = value4 != 0 ? value4 : s32(game::exe::var::data::data_E18E68);
                        exe::CreditsScreen_FormatWide(local4, value5, 8482);
                        exe::GuiText_SubmitUtf16(cloneSubtree, exe::WideString_ConstructFromWide(advance(&string2, 64), local4));
                        value9 = at<s32>(&string2, 68);
                        if (value9 != 0) {
                            sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string2, 64) * 2 + 2);
                            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), value9, sizedStoragePool, 1);
                        }
                        if (value4 == 0) break;
                        sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string2, 72));
                        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool2), value4, s32(addressOf(sizedStoragePool2)) * 2 + 2, 1);
                        self = pointer<CreditsScreen>(at<s32>(&string2, 60));
                        value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
                        leave = true;
                        break;
                    }
                }
                exe::GuiText_SetLocalisedSource(cloneSubtree, cloneSubtree, &exe::function_52D290(object3, value)->field_4, 1);
            } while (false);
            if (leave) break;
            self = pointer<CreditsScreen>(at<s32>(&string2, 60));
            value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
            break;
        }
        case 2: {
            exe::NativeString_Assign(advance(&string2, 52), kText_Icon);
            value_4 = object3->field_4;
            concat = exe::NativeString_Concat(object3->field_4 + at<s32>(&string2, 8) + 4, advance(&string2, 80), advance(&string2, 52));
            guiWidget_1C2 = self->guiWidget_1C.get();
            at<s32>(&string2, 12) = addressOf(exe::GuiWidget_CloneSubtree(exe::GuiWidget_FindChildByName(guiWidget_1C2, concat, 1), guiWidget_1C2));
            advance(&string2, 80)->destroy();
            advance(&string2, 52)->destroy();
            if (at<s32>(&string2, 12) == 0) {
                leave2 = true;
                break;
            }
            cloneSubtree = nullptr;
            leave3 = true;
            break;
        }
        case 3: {
            string2.length = bitsOf(float(0.02777777798473835));
            leave2 = true;
            break;
        }
        case 4: {
            value7 = at<float>(pointer<u8>(at<s32>(&string2, 8)), object3->field_4 + 28) + at<float>(&string2, 28);
            string2.length = bitsOf(float(-0.0 - self->field_44));
            at<float>(&string2, 28) = float(value7);
            leave2 = true;
            break;
        }
        case 5: {
            self->field_48 = at<float>(pointer<u8>(object3->field_4), at<s32>(&string2, 8) + 28);
            leave2 = true;
            break;
        }
        case 6: {
            self->field_48 = at<float>(&string2, 44);
            at<float>(&string2, 28) = at<float>(&string2, 48);
            leave2 = true;
            break;
        }
        default: {
            leave2 = true;
            break;
        }
        }
        if (!leave2 && !leave3 && !cloneSubtree) leave2 = true;
        if (!leave2) {
            at<float>(&string2, 20) = float(0.05000000074505806);
            local = 1e-45f;
            if (value3 >> 24 == 0u) {
                callVirtual(pointer<void>(at<s32>(&string2, 12)), 13, {local});
                const s32 value_47 = object3->field_4;
                call(u32(at<s32>(pointer<u8>(at<s32>(pointer<u8>(at<s32>(&string2, 12)), 0)), 80)), at<s32>(&string2, 12), {object3->field_4 + at<s32>(&string2, 8) + 12});
                auto* size3 = exe::GuiWidget_GetSize(at<s32>(&string2, 12));
                at<float>(&string2, 36) = size3->field_0;
                auto* size4 = exe::GuiWidget_GetSize(at<s32>(&string2, 12));
                string2.length = bitsOf(size4->field_4);
            }
            else {
                callVirtual(cloneSubtree, 13 /* SetVisible */, {local});
                const s32 value_48 = object3->field_4;
                callVirtual(cloneSubtree, 20 /* SetColor */, {at<s32>(&string2, 8) + object3->field_4 + 12});
                at<float>(&string2, 36) = float(cloneSubtree->width / 960.0);
                string2.length = bitsOf(exe::TextContext_GetNormalizedTextHeight(cloneSubtree));
            }
            const s32 value_49 = object3->field_4;
            do {
                value8 = at<s32>(pointer<u8>(object3->field_4), at<s32>(&string2, 8) + 32);
                if (value8 == 0) {
                    resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(self->guiWidget_18, local2);
                    value6 = *resolvedPosition2 + self->field_48;
                }
                else {
                    value2 = value8 - 1;
                    if (value8 == 1) {
                        resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_18, advance(&string2, 112));
                        guiWidget_182 = self->guiWidget_18.get();
                        at<double>(&string2, 20) = *resolvedPosition;
                        size2 = exe::GuiWidget_GetSize(guiWidget_182);
                        value6 = size2->field_0 + at<double>(&string2, 20) - at<float>(&string2, 36) - self->field_48;
                    }
                    else {
                        if (value2 != 1) break;
                        resolvedPosition3 = exe::GuiWidget_GetResolvedPosition(self->guiWidget_18, local3);
                        guiWidget_18 = self->guiWidget_18.get();
                        at<double>(&string2, 20) = *resolvedPosition3;
                        size = exe::GuiWidget_GetSize(guiWidget_18);
                        value6 = size->field_0 * 0.5 + at<double>(&string2, 20) - 0.5 * at<float>(&string2, 36);
                    }
                }
                at<float>(&string2, 20) = float(value6);
            } while (false);
            const s32 value_410 = object3->field_4;
            if (value3 >> 24 == 0u) {
                const double value12 = at<float>(pointer<u8>(at<s32>(&string2, 8)), object3->field_4 + 28) + at<float>(&string2, 20);
                cloneSubtree = pointer<GuiText>(at<s32>(&string2, 12));
                at<float>(&string2, 104) = at<float>(&string2, 28);
                at<float>(&string2, 100) = float(value12);
                at<float>(&string2, 108) = float(-100.0);
                exe::GuiWidget_SetResolvedPosition(cloneSubtree, advance(&string2, 100));
                local = floatOf(addressOf(advance(&string2, 12)));
            }
            else {
                const double value13 = at<float>(pointer<u8>(at<s32>(&string2, 8)), object3->field_4 + 28) + at<float>(&string2, 20);
                at<float>(&string2, 92) = at<float>(&string2, 28);
                at<float>(&string2, 88) = float(value13);
                at<float>(&string2, 96) = float(-100.0);
                exe::GuiWidget_SetResolvedPosition(cloneSubtree, advance(&string2, 88));
                local = floatOf(addressOf(advance(&string2, 12)));
            }
            at<s32>(&string2, 12) = addressOf(cloneSubtree);
            exe::CreditsScreen_PushWidget(advance(self, 36), local);
        }
        const double value14 = at<float>(&string2, 36) + self->field_48;
        ++value;
        at<s32>(&string2, 8) += 36;
        at<float>(&string2, 44) = float(value14);
        at<float>(&string2, 12) = self->field_44;
        const double value15 = at<float>(&string2, 28);
        const double value16 = at<float>(&string2, 12);
        at<float>(&string2, 48) = float(value15 - value16);
        at<float>(&string2, 28) = float(value15 + value16 + floatOf(u32(string2.length)));
    }
    self->field_38 = at<float>(&string2, 28);
    callVirtual(self->guiWidget_18.get(), 28 /* RefreshClip */);
    self->field_20 = float(0.0);
}

// ---- functions whose arguments come in registers
void enter_52EE30(Cpu& c) { enterPrivate(c, 0, [&] { return CreditsScreen_Enter(incoming<CreditsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_CreditsScreen_Enter), "auto_menu", "CreditsScreen_Enter", enter_52EE30},
};
const bool installed = install(rows);
}  // namespace
}
