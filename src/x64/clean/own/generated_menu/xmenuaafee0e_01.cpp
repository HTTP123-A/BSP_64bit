// xmenuaafee0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuaafee0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuaafee0e {
namespace {
// AAFEE0
s32 GuiMovie_SetCompletion(GuiMovie* self, s32 callback) {
    self->field_F8 = callback;
    return callback;
}

// AB00C0
void GuiMovie_ClearSubtitles(GuiMovie* self, s32 extra) {
    auto* subtitleText = self->subtitleText.get();
    self->subtitlesRunning = 0;
    if (subtitleText) exe::GuiText_SetLocalisedCString(subtitleText, extra, s32(game::exe::var::strings::empty), 0);
    auto* guiMovie = advance(self, 268);
    self->subtitleText.address = 0;
    const u32 layoutX = guiMovie->layoutX;
    checked::checkIteratorRange(guiMovie->playerF0, layoutX);
    const u32 playerF0 = guiMovie->playerF0;
    checked::checkIteratorRange(playerF0, guiMovie->layoutX);
    Object_3 local{};
    exe::function_AAF580(guiMovie, &local, guiMovie, playerF0, guiMovie, layoutX);
    auto* guiMovie2 = advance(self, 288);
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        const u32 playerF02 = guiMovie2->playerF0;
        if (playerF02 == 0u) break;
        const u32 value3 = s32(guiMovie2->layoutX - playerF02) / 36;
        if (value >= value3) break;
        checked::checkIndex<36>(guiMovie2, value);
        Ref<Object_5>* p = pointer<Ref<Object_5>>(value2 + s32(guiMovie2->playerF0) + 24);
        auto* p2 = (*p).get();
        if (p2) {
            callVirtual(p2, 1, {1});
            (*p).address = 0;
        }
        ++value;
        value2 += 36;
    }
    const u32 layoutX2 = guiMovie2->layoutX;
    checked::checkIteratorRange(guiMovie2->playerF0, layoutX2);
    const u32 playerF04 = guiMovie2->playerF0;
    checked::checkIteratorRange(playerF04, guiMovie2->layoutX);
    if (playerF04 == layoutX2) return;
    const u32 layoutX3 = guiMovie2->layoutX;
    part<u8>(local.field_0, 0) = 0;
    exe::function_AAE130(layoutX2, layoutX3, playerF04);
    const s32 value4 = s32(layoutX3 - layoutX2) / 36;
    const u32 value5 = s32(playerF04) + value4 * 36;
    exe::STL_inst(value5, guiMovie2->layoutX, guiMovie2, local.field_0);
    guiMovie2->layoutX = value5;
}

// AB0220
void GuiMovie_ResizeSubtitles(GuiMovie* self, u32 arg1, s32 arg2, char* to, u32 arg4, u32 arg5, s32 arg6) {
    String& string = argumentObject<String>(2);
    const u32 playerF0 = self->playerF0;
    u32 value{};
    if (playerF0 == 0u) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->layoutX - playerF0) / 20;
        value = value2;
    }
    if (value >= arg1) {
        if (playerF0 != 0u) {
            const u32 layoutX = self->layoutX;
            const u32 value3 = s32(layoutX - playerF0) / 20;
            if (arg1 < value3) {
                checked::checkIteratorRange(playerF0, layoutX);
                const u32 playerF02 = self->playerF0;
                checked::checkIteratorRange(playerF02, self->layoutX);
                const u32 value4 = playerF02 + arg1 * 20;
                Object_3 local{};
                local.field_4 = playerF02;
                checked::checkIteratorPoint(self, value4);
                exe::function_AAF580(self, &local, self, value4, self, layoutX);
            }
        }
    }
    else {
        s32 value5{};
        if (playerF0 == 0u) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->layoutX - playerF0) / 20;
            value5 = value6;
        }
        const u32 layoutX2 = self->layoutX;
        checked::checkIteratorRange(playerF0, layoutX2);
        exe::function_AAF820(self, self, layoutX2, s32(arg1) - value5, &string);
    }
    string.destroy();
}

// AB0350
void GuiMovie_ResizeExtratitles(GuiMovie* self, u32 arg1, s32 arg2, char* to, u32 arg4, u32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    String& string = argumentObject<String>(2);
    const u32 playerF0 = self->playerF0;
    u32 value{};
    if (playerF0 == 0u) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->layoutX - playerF0) / 36;
        value = value2;
    }
    if (value >= arg1) {
        if (playerF0 != 0u) {
            const u32 layoutX = self->layoutX;
            const u32 value3 = s32(layoutX - playerF0) / 36;
            if (arg1 < value3) {
                checked::checkIteratorRange(playerF0, layoutX);
                const u32 playerF02 = self->playerF0;
                checked::checkIteratorRange(playerF02, self->layoutX);
                const s32 value4 = playerF02 + arg1 * 36;
                Object_6 local{};
                local.field_4 = playerF02;
                checked::checkIteratorPoint(self, value4);
                exe::function_AAF620(self, &local, self, value4, self, layoutX);
            }
        }
    }
    else {
        s32 value5{};
        if (playerF0 == 0u) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->layoutX - playerF0) / 36;
            value5 = value6;
        }
        const u32 layoutX2 = self->layoutX;
        checked::checkIteratorRange(playerF0, layoutX2);
        exe::function_AAFB20(self, self, layoutX2, s32(arg1) - value5, &string);
    }
    string.destroy();
}

// AB0520
// to polish: 18 places without a name, long
void GuiMovie_LoadSubtitles(GuiMovie* self, String* string) {
    exe::GuiMovie_ClearSubtitles(self);
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 4, 1);
    auto* characters = string2.characters.get();
    const s32 length2 = string2.length;
    if (characters) std::memcpy(characters, pointer<void>(kText_mws), u32(length2 + 1));
    struct { Object_8 part; u8 rest[16]; } local_{};
    Object_8& local = local_.part;
    exe::NativeString_Concat(exe::NativeString_Substring(string, &local.field_48, 0, string->length - 4), &local, &string2);
    local.field_48.destroy();
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    const s32 result = callVirtual<s32>(g_109CEEC.get(), 2, {&local});
    self->subtitlesRunning = u8(result);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaStateOwner part; u8 rest[1220]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    char* sizedStoragePool_4{};
    char* sizedStoragePool_42{};
    char* p{};
    if (u8(result) == 0) {
        sizedStoragePool_4 = local.sizedStoragePool_4.get();
        if (!sizedStoragePool_4) return;
        p = pointer<char>(local.field_0 + 1);
        sizedStoragePool_42 = sizedStoragePool_4;
    }
    else {
        const s32 value = g_109CF04->field_D != 0 ? kText_SubtitlesWideScreen_Text : kText_SubtitlesNormal_Text;
        exe::NativeString_Assign(&string2, value);
        self->subtitleText.address = addressOf(exe::GuiWidget_FindChildByName(self->parent, &string2, 1));
        string2.destroy();
        const u32 value_114 = self->field_114;
        auto* guiMovie = advance(self, 268);
        checked::checkIteratorRange(guiMovie->playerF0, value_114);
        const u32 playerF0 = guiMovie->playerF0;
        checked::checkIteratorRange(playerF0, guiMovie->layoutX);
        exe::function_AAF580(guiMovie, &local.field_1C, guiMovie, playerF0, guiMovie, value_114);
        exe::LuaStateOwner_Construct(&luaStateOwner);
        exe::LuaStateOwner_Open(&luaStateOwner, 4);
        exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &local, 0);
        exe::LuaObject_Destruct(&local.field_78, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &local.field_78), &local.field_64, kText_subtitles));
        at<s32>(&string2, 8) = 1;
        exe::LuaObject_GetByIndex(&local.field_64, &luaObject, 1);
        const u32 value2 = (playerF0 & 0xFFFFFF00u) | 0xAu;
        char* isNil = pointer<char>(exe::LuaObject_IsNil(&luaObject));
        u32 value3 = 1u;
        while (u8(addressOf(isNil)) == 0) {
            auto* guiMovie2 = advance(self, 268);
            exe::GuiMovie_ResizeSubtitles(guiMovie2, value3, 0, 0, 0, 0, 0);
            const u32 layoutX = guiMovie2->layoutX;
            checked::checkIteratorRange(guiMovie2->playerF0, layoutX);
            local.field_1C.field_4 = layoutX;
            Object_11* object = pointer<Object_11>(layoutX - 20);
            checked::checkIteratorPoint(guiMovie2, layoutX - 20);
            checked::checkIterator(layoutX - 20 < guiMovie2->layoutX);
            const u32 string3 = exe::LuaObject_GetString(exe::LuaObject_GetByIndex(&luaObject, &local.field_24, 1));
            char* p2{};
            if (string3 == 0u) {
                p2 = nullptr;
            }
            else {
                p2 = pointer<char>(s32(std::strlen(as<char>(pointer<void>(string3)))));
            }
            auto* sizedStoragePool_0 = object->sizedStoragePool_0.get();
            if (p2 != sizedStoragePool_0) {
                if (!p2) {
                    auto* sizedStoragePool_43 = object->sizedStoragePool_4.get();
                    if (sizedStoragePool_43) {
                        auto* p3 = sizedStoragePool_0 + 1;
                        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p3);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool_43, p3, 1);
                    }
                    object->sizedStoragePool_4.address = 0;
                    object->sizedStoragePool_0.address = 0;
                }
                else {
                    auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_0), p2 + 1, 1);
                    auto* sizedStoragePool_02 = object->sizedStoragePool_0.get();
                    auto* sizedStoragePool_44 = object->sizedStoragePool_4.get();
                    if (sizedStoragePool_44) {
                        auto* p4 = sizedStoragePool_02 + 1;
                        auto* singleton3 = exe::SizedStoragePool_GetSingleton(p4);
                        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, sizedStoragePool_44, p4, 1);
                    }
                    object->sizedStoragePool_4.address = addressOf(allocateBlock);
                    object->sizedStoragePool_0.address = addressOf(p2);
                    p2[s32(addressOf(allocateBlock))] = 0;
                    value3 = at<s32>(&string2, 8);
                }
            }
            auto* sizedStoragePool_45 = object->sizedStoragePool_4.get();
            if (sizedStoragePool_45) {
                sizedStoragePool_45 = as<char>(std::memcpy(sizedStoragePool_45, pointer<void>(string3), object->sizedStoragePool_0.address));
            }
            exe::LuaObject_Destruct(&local.field_24, sizedStoragePool_45);
            object->field_8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &local.field_24, 2));
            exe::LuaObject_Destruct(&local.field_24, 0);
            object->field_C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &local.field_24, 3));
            exe::LuaObject_Destruct(&local.field_24, 0);
            const bool booleanOrDefault = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByIndex(&luaObject, &local.field_24, 4), 0);
            object->field_10 = booleanOrDefault;
            exe::LuaObject_Destruct(&local.field_24, booleanOrDefault);
            const bool booleanOrDefault2 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByIndex(&luaObject, &local.field_24, 5), 0);
            object->field_11 = booleanOrDefault2;
            auto* destruct = exe::LuaObject_Destruct(&local.field_24, booleanOrDefault2);
            ++value3;
            at<s32>(&string2, 8) = value3;
            exe::LuaObject_Destruct(&luaObject, destruct);
            exe::LuaObject_GetByIndex(&local.field_64, &luaObject, value3);
            isNil = pointer<char>(exe::LuaObject_IsNil(&luaObject));
        }
        exe::LuaObject_Destruct(&luaObject, isNil);
        exe::LuaObject_Destruct(&local.field_24, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &local.field_24), &local.field_50, kText_extratitles));
        char* isNil2 = pointer<char>(exe::LuaObject_IsNil(&local.field_50));
        if (u8(addressOf(isNil2)) == 0) {
            auto* localPosition = exe::GuiWidget_GetLocalPosition(self);
            auto* size = exe::GuiWidget_GetSize(self);
            const float x = localPosition->field_0 - self->pivot * size->field_0;
            local.field_3C.address = addressOf(size);
            string2.length = bitsOf(x);
            const float x2 = localPosition->field_4 - self->field_1C * size->field_4;
            local.field_38 = x2;
            exe::LuaObject_GetByIndex(&local.field_50, &luaObject, 1);
            const s32 value4 = (value2 & 0xFFFFFF00u) | 0x13u;
            char* isNil3 = pointer<char>(exe::LuaObject_IsNil(&luaObject));
            u32 value5 = 1u;
            while (u8(addressOf(isNil3)) == 0) {
                auto* guiMovie3 = advance(self, 288);
                exe::GuiMovie_ResizeExtratitles(guiMovie3, value5, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                const u32 layoutX2 = guiMovie3->layoutX;
                checked::checkIteratorRange(guiMovie3->playerF0, layoutX2);
                at<s32>(&string2, 12) = layoutX2;
                Object_14* object2 = pointer<Object_14>(layoutX2 - 36);
                checked::checkIteratorPoint(guiMovie3, layoutX2 - 36);
                checked::checkIterator(layoutX2 - 36 < guiMovie3->layoutX);
                object2->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &local.field_8, 1));
                exe::LuaObject_Destruct(&local.field_8, 0);
                object2->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &local.field_8, 2));
                exe::LuaObject_Destruct(&local.field_8, 0);
                u32 string4 = exe::LuaObject_GetString(exe::LuaObject_GetByIndex(&luaObject, &local.field_8, 3));
                at<s32>(&string2, 8) = string4;
                char* p5{};
                if (string4 == 0u) {
                    p5 = nullptr;
                }
                else {
                    p5 = pointer<char>(s32(std::strlen(as<char>(pointer<void>(string4)))));
                }
                auto* sizedStoragePool_03 = object2->sizedStoragePool_0.get();
                if (p5 != sizedStoragePool_03) {
                    if (!p5) {
                        auto* sizedStoragePool_46 = object2->sizedStoragePool_4.get();
                        if (sizedStoragePool_46) {
                            auto* p6 = sizedStoragePool_03 + 1;
                            auto* singleton4 = exe::SizedStoragePool_GetSingleton(p6);
                            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, sizedStoragePool_46, p6, 1);
                        }
                        object2->sizedStoragePool_4.address = 0;
                        object2->sizedStoragePool_0.address = 0;
                    }
                    else {
                        auto* allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_03), p5 + 1, 1);
                        auto* sizedStoragePool_04 = object2->sizedStoragePool_0.get();
                        auto* sizedStoragePool_47 = object2->sizedStoragePool_4.get();
                        if (sizedStoragePool_47) {
                            auto* p7 = sizedStoragePool_04 + 1;
                            auto* singleton5 = exe::SizedStoragePool_GetSingleton(p7);
                            exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, sizedStoragePool_47, p7, 1);
                        }
                        object2->sizedStoragePool_4.address = addressOf(allocateBlock2);
                        object2->sizedStoragePool_0.address = addressOf(p5);
                        p5[s32(addressOf(allocateBlock2))] = 0;
                        string4 = at<s32>(&string2, 8);
                    }
                }
                auto* sizedStoragePool_48 = object2->sizedStoragePool_4.get();
                if (sizedStoragePool_48) {
                    sizedStoragePool_48 = as<char>(std::memcpy(sizedStoragePool_48, pointer<void>(string4), object2->sizedStoragePool_0.address));
                }
                exe::LuaObject_Destruct(&local.field_8, sizedStoragePool_48);
                object2->field_8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &local.field_8, 4));
                exe::LuaObject_Destruct(&local.field_8, 0);
                object2->field_C = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(&luaObject, &local.field_8, 5));
                exe::LuaObject_Destruct(&local.field_8, 0);
                const bool booleanOrDefault3 = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByIndex(&luaObject, &local.field_8, 6), 0);
                object2->field_1C = booleanOrDefault3;
                exe::LuaObject_Destruct(&local.field_8, booleanOrDefault3);
                object2->field_20 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByIndex(&luaObject, &local.field_8, 7), 1.0f);
                exe::LuaObject_Destruct(&local.field_8, 0);
                auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->subtitleText, 0);
                auto* child_3C = local.field_3C.get();
                object2->guiText_18.address = addressOf(cloneSubtree);
                at<float>(&string2, 8) = object2->field_20 * child_3C->field_4;
                const float x3 = at<float>(&string2, 8);
                local.field_40 = x3;
                local.field_44 = x3;
                callVirtual(cloneSubtree, 18 /* SetScale */, {&local.field_40});
                if (object2->field_1C != 0) {
                    const float x_1C = cloneSubtree->field_1C;
                    cloneSubtree->alignment = 0;
                    local.field_1C.field_0 = 0.0f;
                    local.field_1C.field_4 = bitsOf(x_1C);
                    callVirtual(cloneSubtree, 12 /* SetPivot */, {&local.field_1C});
                }
                exe::GuiText_SetLocalisedSource(cloneSubtree, value4, object2, 1);
                callVirtual(cloneSubtree, 13 /* SetVisible */, {0});
                at<float>(&string2, 8) = object2->field_14 * child_3C->field_4 + local.field_38;
                const u32 value6 = at<s32>(&string2, 8);
                at<float>(&string2, 8) = child_3C->field_0 * object2->field_10 + floatOf(string2.length);
                auto* setLocalXYAndBounds = exe::GuiWidget_SetLocalXYAndBounds(cloneSubtree, at<s32>(&string2, 8), value6);
                ++value5;
                exe::LuaObject_Destruct(&luaObject, setLocalXYAndBounds);
                exe::LuaObject_GetByIndex(&local.field_50, &luaObject, value5);
                isNil3 = pointer<char>(exe::LuaObject_IsNil(&luaObject));
            }
            isNil2 = exe::LuaObject_Destruct(&luaObject, isNil3);
        }
        exe::LuaObject_Destruct(&local.field_64, exe::LuaObject_Destruct(&local.field_50, isNil2));
        exe::LuaStateOwner_Close(&luaStateOwner);
        sizedStoragePool_42 = local.sizedStoragePool_4.get();
        self->zero3B8 = 0;
        if (!sizedStoragePool_42) return;
        sizedStoragePool_4 = pointer<char>(local.field_0 + 1);
        p = sizedStoragePool_4;
    }
    auto* singleton6 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
    exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, sizedStoragePool_42, p, 1);
}

// AB0EB0
void GuiMovie_Start(GuiMovie* self) {
    auto* string = &self->button;
    if (self->button.length != 0) {
        if (!self->source) callVirtual(self, 30 /* LoadedHook */);
        exe::GuiMovie_LoadSubtitles(self, string);
        if (!callVirtual<bool>(self->source.get(), 3 /* VtordispThunk */, {string, 1, 0})) {
            const s32 global_CE2348 = g_CE2348;
            bool leave = false;
            do {
                if (call<s32>(u32(global_CE2348), 0, {0, kText_Movie_file_not_found_on_installed_locati, kText_Error, 21}) == 2) {
                    leave = true;
                    break;
                }
            } while (!callVirtual<bool>(self->source.get(), 3 /* VtordispThunk */, {string, 1, 0}));
            if (!leave) {
                exe::MovieDecoder_SetVolumeImmediate(self->source, 1.0f);
                callVirtual(self->source.get(), 10 /* SetLoop */, {self->field_105});
                callVirtual(self->source.get(), 13 /* VtordispThunk */);
                exe::GuiMovie_BindVideoTextures(self);
                callVirtual(self->source.get(), 7 /* SetRunning */, {1});
            }
            else {
                const s32 value_F8 = self->field_F8;
                if (value_F8 != 0) call(u32(value_F8), self);
            }
        }
        else {
            exe::MovieDecoder_SetVolumeImmediate(self->source, 1.0f);
            callVirtual(self->source.get(), 10 /* SetLoop */, {self->field_105});
            callVirtual(self->source.get(), 13 /* VtordispThunk */);
            exe::GuiMovie_BindVideoTextures(self);
            callVirtual(self->source.get(), 7 /* SetRunning */, {1});
        }
    }
}

// AB1680
void GuiIconState_SetResolvedUV(GuiIconState* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    self->left = floatOf(arg1);
    self->top = floatOf(arg2);
    self->right = floatOf(arg3);
    self->bottom = floatOf(arg4);
    if (self->field_20 == 1.0f && self->field_28 == 0.0f) {
        const float top = self->top;
        self->top = self->bottom;
        self->bottom = top;
    }
    if (self->uv == 1.0f && self->field_24 == 0.0f) {
        const float left = self->left;
        self->left = self->right;
        self->right = left;
    }
}

// AB2B70
void GuiIcon_DescribeProperties(GuiIcon* self, Object_18* object) {
    const s32 firstPair = self->firstPair;
    TaggedValue taggedValue4{};
    taggedValue4.tag = bitsOf(self->size.field_0);
    taggedValue4.value = bitsOf(self->field_24);
    TaggedValue taggedValue7{};
    if (firstPair != 0 && self->field_F8 - firstPair >> 6 == 1 && self->currentState == 0) {
        auto* stateTextureSize = exe::GuiIcon_StateTextureSize(self, &taggedValue7, 0);
        if (self->size.field_0 == stateTextureSize->field_0 && self->field_24 == stateTextureSize->field_4) {
            self->size.field_0 = 0.0f;
            self->field_24 = 0.0f;
        }
    }
    exe::GuiWidget_DescribeProperties(self, object);
    self->size.field_0 = floatOf(taggedValue4.tag);
    taggedValue4.tag = 3u;
    TaggedValue taggedValue{};
    taggedValue.tag = 3u;
    self->field_24 = floatOf(taggedValue4.value);
    const s32 value_10C = self->field_10C;
    part<u8>(taggedValue4.value, 0) = 0;
    part<u8>(taggedValue.value, 0) = u8(value_10C);
    if (!exe::TaggedValue_Equals(&taggedValue, &taggedValue4)) {
        callVirtual(object, 3, {0, kText_DynamicVB, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->filterAllowed;
    taggedValue4.tag = 3u;
    taggedValue.tag = 3u;
    part<u8>(taggedValue4.value, 0) = 1;
    if (!exe::TaggedValue_Equals(&taggedValue, &taggedValue4)) {
        callVirtual(object, 3, {0, kText_HasTexture, taggedValue.tag, taggedValue.value});
    }
    taggedValue.value = self->blendState;
    taggedValue4.tag = 1u;
    taggedValue.tag = 1u;
    taggedValue4.value = 0;
    if (!exe::TaggedValue_Equals(&taggedValue, &taggedValue4)) {
        callVirtual(object, 3, {0, kText_PartialDisplayType, taggedValue.tag, taggedValue.value});
    }
    taggedValue4.tag = 2u;
    taggedValue.tag = 2u;
    taggedValue4.value = bitsOf(1.0f);
    taggedValue.value = bitsOf(self->blendAmount);
    if (!exe::TaggedValue_Equals(&taggedValue, &taggedValue4)) {
        callVirtual(object, 3, {0, kText_PartialDisplayRatio, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->loadsDelayed;
    taggedValue4.tag = 3u;
    taggedValue.tag = 3u;
    part<u8>(taggedValue4.value, 0) = 0;
    if (!exe::TaggedValue_Equals(&taggedValue, &taggedValue4)) {
        callVirtual(object, 3, {0, kText_DelayedTextureLoad, taggedValue.tag, taggedValue.value});
    }
    taggedValue4.tag = 2u;
    taggedValue.tag = 2u;
    taggedValue4.value = bitsOf(0.0f);
    taggedValue.value = bitsOf(self->rotationSpeed);
    if (!exe::TaggedValue_Equals(&taggedValue, &taggedValue4)) {
        callVirtual(object, 3, {0, kText_AutoRotate, taggedValue.tag, taggedValue.value});
    }
    if (self->field_104 != 0) {
        s32 value_108 = self->field_108;
        taggedValue4.tag = 0u;
        taggedValue4.value = kText_GuiDefault_mshd;
        taggedValue.tag = 0u;
        if (value_108 == 0) value_108 = game::exe::var::data::data_F8BDE8;
        taggedValue.value = value_108;
        if (!exe::TaggedValue_Equals(&taggedValue, &taggedValue4)) {
            callVirtual(object, 3, {0, kText_ShaderName, taggedValue.tag, taggedValue.value});
        }
    }
    const s32 firstPair2 = self->firstPair;
    if (firstPair2 != 0 && self->field_F8 - firstPair2 >> 6 != 0) {
        callVirtual(object, 1, {0, kText_States});
        u32 tag = 0u;
        s32 value = 0;
        TaggedValue taggedValue2{};
        TaggedValue taggedValue3{};
        TaggedValue taggedValue5{};
        TaggedValue taggedValue6{};
        for (;;) {
            const s32 firstPair3 = self->firstPair;
            if (firstPair3 == 0 || tag >= u32(self->field_F8 - firstPair3 >> 6)) {
                callVirtual(object, 2);
                return;
            }
            const u32 value2 = tag + 1;
            taggedValue.tag = value2;
            callVirtual(object, 1, {1, value2});
            checked::checkIndexShift<6>(advance(self, 0xF0), tag);
            Object_21* object2 = pointer<Object_21>(self->firstPair + value);
            taggedValue5.tag = 0u;
            s32 value_8 = object2->field_8;
            taggedValue5.value = game::exe::var::strings::empty;
            taggedValue2.tag = 0u;
            if (value_8 == 0) value_8 = game::exe::var::data::data_F8BDE8;
            taggedValue2.value = value_8;
            if (!exe::TaggedValue_Equals(&taggedValue2, &taggedValue5)) {
                callVirtual(object, 3, {0, kText_Texture, taggedValue2.tag, taggedValue2.value});
            }
            taggedValue6.value = addressOf(&self->size);
            taggedValue6.tag = 6u;
            taggedValue3.tag = 6u;
            taggedValue3.value = addressOf(&object2->field_34);
            if (!exe::TaggedValue_Equals(&taggedValue3, &taggedValue6)) {
                callVirtual(object, 3, {0, kText_Size, taggedValue3.tag, taggedValue3.value});
            }
            taggedValue4.value = addressOf(&object2->field_2C);
            taggedValue7.tag = 6u;
            taggedValue4.tag = 6u;
            taggedValue7.value = addressOf(&self->pivot);
            if (!exe::TaggedValue_Equals(&taggedValue4, &taggedValue7)) {
                callVirtual(object, 3, {0, kText_Pivot, taggedValue4.tag, taggedValue4.value});
            }
            if (object2->field_1C != 0.0f || object2->field_20 != 0.0f || object2->field_24 != 1.0f || object2->field_28 != 1.0f) {
                callVirtual(object, 1, {0, kText_UV_LURB});
                callVirtual(object, 3, {1, 1, 2, object2->field_1C});
                callVirtual(object, 3, {1, 2, 2, object2->field_20});
                callVirtual(object, 3, {1, 3, 2, object2->field_24});
                callVirtual(object, 3, {1, 4, 2, object2->field_28});
                callVirtual(object, 2);
            }
            callVirtual(object, 2);
            value += 64;
            tag = taggedValue.tag;
        }
    }
}

// AB3310
// to polish: 2 places without a name
void GuiIcon_ReadProperties(GuiIcon* self, s32 arg1) {
    s32 local3{};
    local3 = arg1;
    const s32 local32 = local3;
    exe::GuiWidget_ReadPropertiesAndChildren(self, local32);
    callVirtual(pointer<void>(local32), 3, {0, kText_DynamicVB, 3, &self->field_10C, 3, 0});
    callVirtual(pointer<void>(local32), 3, {0, kText_HasTexture, 3, &self->filterAllowed, 3, 1});
    callVirtual(pointer<void>(local32), 3, {0, kText_ShaderName, 0, &self->field_104, 0, s32(game::exe::var::strings::empty)});
    callVirtual(pointer<void>(local32), 3, {0, kText_PartialDisplayType, 1, &local3, 1, 0});
    self->blendState = local3;
    callVirtual(pointer<void>(local32), 3, {0, kText_PartialDisplayRatio, 2, &self->blendAmount, 2, 1.0f});
    callVirtual(pointer<void>(local32), 3, {0, kText_DelayedTextureLoad, 3, &self->loadsDelayed, 3, 0});
    callVirtual(pointer<void>(local32), 3, {0, kText_AutoRotate, 2, &self->rotationSpeed, 2, 0});
    if (callVirtual<bool>(pointer<void>(local32), 5, {0, kText_States})) {
        callVirtual(pointer<void>(local32), 1, {0, kText_States});
        s32 value = 1;
        struct { String part; u8 rest[8]; } string_{};
        String& string = string_.part;
        u32 local[2]{};
        Object_22 local2{};
        for (;;) {
            if (!callVirtual<bool>(pointer<void>(local32), 5, {1, value})) {
                callVirtual(pointer<void>(local32), 2);
                return;
            }
            callVirtual(pointer<void>(local32), 1, {1, value});
            string.length = 0;
            string.characters.address = 0;
            callVirtual(pointer<void>(local32), 3, {0, kText_Texture, 0, &string, 0, s32(game::exe::var::strings::empty)});
            callVirtual(pointer<void>(local32), 3, {0, kText_Size, 6, advance(&string, 8), 6, &self->size});
            callVirtual(pointer<void>(local32), 3, {0, kText_Pivot, 6, local, 6, &self->pivot});
            local2.field_0 = 0.0f;
            local2.field_4 = 0.0f;
            local2.field_8 = 1.0f;
            local2.field_C = 1.0f;
            if (callVirtual<bool>(pointer<void>(local32), 5, {0, kText_UV_LURB})) {
                callVirtual(pointer<void>(local32), 1, {0, kText_UV_LURB});
                callVirtual(pointer<void>(local32), 4, {1, 1, 2, &local2});
                callVirtual(pointer<void>(local32), 4, {1, 2, 2, &local2.field_4});
                callVirtual(pointer<void>(local32), 4, {1, 3, 2, &local2.field_8});
                callVirtual(pointer<void>(local32), 4, {1, 4, 2, &local2.field_C});
                callVirtual(pointer<void>(local32), 2);
            }
            callVirtual(self, 41 /* AddState */, {&string, &local2, local, advance(&string, 8)});
            callVirtual(pointer<void>(local32), 2);
            string.destroy();
            ++value;
        }
    }
}

// AB3840
void GuiIcon_ApplyDelayedTexture(GuiIcon* self, s32 arg1, char* to, Object_23* object) {
    s32 value = 0;
    u32 value2 = 0u;
    GuiIcon guiIcon{};
    for (;;) {
        const s32 firstPair = self->firstPair;
        if (firstPair == 0 || value2 >= u32(self->field_F8 - firstPair >> 6)) break;
        checked::checkIndexShift<6>(advance(self, 0xF0), value2);
        Object_24* object2 = pointer<Object_24>(self->firstPair + value + 4);
        const s32 value_0 = object2->field_0;
        if (value_0 == arg1) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = arg1 != 0 ? -1 : 0;
            }
            else if (arg1 == 0) {
                stricmp = arg1 + 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, to);
            }
            if (stricmp == 0) {
                checked::checkIndexShift<6>(advance(self, 0xF0), value2);
                Object_25* object3 = pointer<Object_25>(self->firstPair + value);
                auto* child_0 = object3->field_0.get();
                if (child_0 != object) {
                    object3->field_0.address = addressOf(object);
                    hold(object);
                    if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
                }
                if (object3->field_34 == 0.0f && object3->field_38 == 0.0f) {
                    auto* nativeSizeFromTexture = exe::GuiIcon_NativeSizeFromTexture(&guiIcon, object3->field_0, &object3->field_C);
                    object3->field_34 = nativeSizeFromTexture->field_0;
                    object3->field_38 = nativeSizeFromTexture->field_4;
                }
                object3->field_3C = 0;
                object3->field_3D = 1;
                if (value2 == u32(s16(self->currentState))) callVirtual(self, 32 /* RebuildStateGeometry */, {value2});
            }
        }
        ++value2;
        value += 64;
    }
    if (to) {
        char* p = pointer<char>(arg1 + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, to, p, 1);
    }
}

// AB3A70
GuiRecord* GuiRecord_CopyConstruct(GuiRecord* self, Object_28* object) {
    auto* string = &self->field_4;
    auto* string2 = as<String>(advance(object, 4));
    self->field_0.address = object->field_0.address;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    auto* child_0 = self->field_0.get();
    self->field_3C = object->field_3C;
    self->field_3D = object->field_3D;
    hold(child_0);
    return self;
}

// AB3B30
void GuiIconState_SetDelayedPlaceholder(GuiIconState* self) {
    self->loading = 1;
    self->field_3D = 0;
    String string{};
    string.construct(pointer<char>(kText_interface_textures_common_transparent_tg));
    auto* result = callVirtual<Object_30*>(g_F8D394.get(), 25, {&string, 0});
    auto* texture = self->texture.get();
    if (texture != result) {
        self->texture.address = addressOf(result);
        hold(result);
        if (texture && call<s32>(imported(kImport_InterlockedDecrement), 0, {&texture->field_4}) == 0) callVirtual(texture, 0);
    }
    string.destroy();
}

// ---- functions whose arguments come in registers
void enter_AB00C0(Cpu& c) { enterPrivate(c, 0, [&] { return GuiMovie_ClearSubtitles(incoming<GuiMovie*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiMovie_SetCompletion), "auto_menu", "GuiMovie_SetCompletion", GAME_MEMBER(GuiMovie_SetCompletion)},
    {s32(game::exe::fn::guiMovie::clearSubtitles), "auto_menu", "GuiMovie_ClearSubtitles", enter_AB00C0},
    {EXE_ROW(fn::hud::BSP_GuiMovie_ResizeSubtitles), "auto_menu", "GuiMovie_ResizeSubtitles", GAME_MEMBER(GuiMovie_ResizeSubtitles)},
    {EXE_ROW(fn::hud::BSP_GuiMovie_ResizeExtratitles), "auto_menu", "GuiMovie_ResizeExtratitles", GAME_MEMBER(GuiMovie_ResizeExtratitles)},
    {EXE_ROW(fn::hud::BSP_GuiMovie_LoadSubtitles), "auto_menu", "GuiMovie_LoadSubtitles", GAME_MEMBER(GuiMovie_LoadSubtitles)},
    {EXE_ROW(fn::guiMovie::start), "auto_menu", "GuiMovie_Start", GAME_MEMBER(GuiMovie_Start)},
    {EXE_ROW(fn::menu::GuiIconState_SetResolvedUV), "auto_menu", "GuiIconState_SetResolvedUV", GAME_MEMBER(GuiIconState_SetResolvedUV)},
    {EXE_ROW(fn::menu::writeIcon), "auto_menu", "GuiIcon_DescribeProperties", GAME_MEMBER(GuiIcon_DescribeProperties)},
    {EXE_ROW(fn::menu::readIcon), "auto_menu", "GuiIcon_ReadProperties", GAME_MEMBER(GuiIcon_ReadProperties)},
    {EXE_ROW(fn::render::BSP_GuiIcon_ApplyDelayedTexture), "auto_menu", "GuiIcon_ApplyDelayedTexture", GAME_MEMBER(GuiIcon_ApplyDelayedTexture)},
    {EXE_ROW(fn::hud::BSP_GuiRecord_CopyConstruct_00ab3a70), "auto_menu", "GuiRecord_CopyConstruct", GAME_MEMBER(GuiRecord_CopyConstruct)},
    {EXE_ROW(fn::menu::GuiIconState_SetDelayedPlaceholder), "auto_menu", "GuiIconState_SetDelayedPlaceholder", GAME_MEMBER(GuiIconState_SetDelayedPlaceholder)},
};
extern "C" const x32::Fn k3a_00AB0520 = GAME_MEMBER(GuiMovie_LoadSubtitles); extern "C" void k3_00AB0520(x32::Cpu& c) { k3a_00AB0520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB2B70 = GAME_MEMBER(GuiIcon_DescribeProperties); extern "C" void k3_00AB2B70(x32::Cpu& c) { k3a_00AB2B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB0220 = GAME_MEMBER(GuiMovie_ResizeSubtitles); extern "C" void k3_00AB0220(x32::Cpu& c) { k3a_00AB0220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB0350 = GAME_MEMBER(GuiMovie_ResizeExtratitles); extern "C" void k3_00AB0350(x32::Cpu& c) { k3a_00AB0350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB0EB0 = GAME_MEMBER(GuiMovie_Start); extern "C" void k3_00AB0EB0(x32::Cpu& c) { k3a_00AB0EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB3310 = GAME_MEMBER(GuiIcon_ReadProperties); extern "C" void k3_00AB3310(x32::Cpu& c) { k3a_00AB3310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB3840 = GAME_MEMBER(GuiIcon_ApplyDelayedTexture); extern "C" void k3_00AB3840(x32::Cpu& c) { k3a_00AB3840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AB3A70 = GAME_MEMBER(GuiRecord_CopyConstruct); extern "C" void k3_00AB3A70(x32::Cpu& c) { k3a_00AB3A70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00AB00C0 = &::game::xmenuaafee0e::enter_AB00C0; extern "C" void k3_00AB00C0(x32::Cpu& c) { k3a_00AB00C0(c); }   // K3 direct target (batch 6: adapter of this module)
