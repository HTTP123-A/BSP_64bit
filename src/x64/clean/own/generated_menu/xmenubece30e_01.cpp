// xmenubece30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenubece30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenubece30e {
namespace {
// BECE30
Win32Platform* Win32Platform_ScalarDelete(Win32Platform* self, u32 arg1) {
    self->field_0 = kTable_Win32Platform;
    call(imported(kImport_SystemParametersInfoA), 0, {17, 1, 0, 0});
    exe::TextQueue_Destroy(&self->field_174);
    exe::WindowPlatformBase_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// BECE90
void Platform_PopTextEvent(Platform* self, u8* value, u8* category) {
    auto* child_4 = self->field_174.field_4.get();
    auto* textQueue = &self->field_174;
    auto* child_0 = child_4->field_0.get();
    *value = child_0->field_8;
    *category = child_0->field_9;
    u32 local[2]{};
    exe::TextQueue_EraseIterator(textQueue, local, textQueue, textQueue->field_4->field_0);
}

// BED370
void TextQueue_Append(TextQueue* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* node = exe::TextQueue_CreateNode(child_4, child_4->field_4, arg1);
    exe::TextQueue_IncreaseCount(self, 1);
    child_4->field_4.address = addressOf(node);
    (*node->field_4.get()).address = addressOf(node);
}

// BEE140
Vector4* Vector4_ScaleByScalarRef(Vector4* self, float* scalar, Object_8* vec) {
    const float scalar2 = *scalar;
    self->field_0 = scalar2 * vec->field_0;
    self->field_4 = vec->field_4 * scalar2;
    self->field_8 = vec->field_8 * scalar2;
    self->field_C = scalar2 * vec->field_C;
    return self;
}

// BEE8E0
Object_10* TextScanner_PeekToken(TextScanner* self) {
    if (self->tokenPeeked != 0) return &self->peekedToken;
    self->peekedIsQuoted = 0;
    self->field_806 = self->field_805;
    self->peekedToken.field_0 = 0;
    exe::TextScanner_PeekByte(self);
    if (self->field_805 != 0) {
        self->tokenPeeked = 1;
        return &self->peekedToken;
    }
    auto* p = &self->field_803;
    auto* p2 = &self->field_802;
    Object_11 local{};
    s32 p3{};
    s32 p4{};
    s32 p5{};
    Object_12* file{};
    for (;;) {
        if (self->field_804 == 0) {
            callVirtual(self->file.get(), 9, {p, 1, &local});
            if (local.field_0 == 0) {
                self->field_805 = 1;
                *p = 0;
            }
            else {
                const s32 p6 = *p;
                self->field_804 = 1;
                if (p6 == 10) ++self->line;
            }
        }
        if (exe::strchr(g_E15334, s8(*p)) != 0) {
            auto* file2 = self->file.get();
            *p2 = *p;
            self->field_804 = 0;
            callVirtual(file2, 9, {p, 1, &local.field_4});
            if (local.field_4 == 0) {
                self->field_805 = 1;
                *p = 0;
            }
            else {
                const s32 p7 = *p;
                self->field_804 = 1;
                if (p7 == 10) ++self->line;
            }
            if (self->field_805 == 0) continue;
        }
        *p2 = *p;
        self->field_804 = 0;
        exe::TextScanner_PeekByte(self);
        if (*p2 != 47) break;
        const s32 p8 = *p;
        if (u8(p8) == 47) {
            while (self->field_805 == 0) {
                p3 = *p;
                if (u8(p3) == 10) break;
                file = self->file.get();
                *p2 = u8(p3);
                self->field_804 = 0;
                callVirtual(file, 9, {p, 1, &local.field_8});
                if (local.field_8 == 0) {
                    self->field_805 = 1;
                    *p = 0;
                }
                else {
                    p4 = *p;
                    self->field_804 = 1;
                    if (p4 == 10) ++self->line;
                }
            }
        }
        else {
            if (u8(p8) != 42) break;
            if (self->field_805 == 0) {
                while (*p2 != 42 || *p != 47) {
                    *p2 = *p;
                    self->field_804 = 0;
                    callVirtual(self->file.get(), 9, {p, 1, &local.field_C});
                    if (local.field_C == 0) {
                        self->field_805 = 1;
                        *p = 0;
                    }
                    else {
                        p5 = *p;
                        self->field_804 = 1;
                        if (p5 == 10) ++self->line;
                    }
                    if (self->field_805 != 0) break;
                }
            }
        }
        *p2 = *p;
        self->field_804 = 0;
        exe::TextScanner_PeekByte(self);
        if (self->field_805 != 0) {
            self->tokenPeeked = 1;
            return &self->peekedToken;
        }
    }
    if (exe::strchr(self->delimiters, s8(*p2)) != 0) {
        exe::function_BFB7B0(&self->peekedToken, p2, 1);
        self->tokenPeeked = 1;
        return &self->peekedToken;
    }
    if (*p2 == 34) {
        self->peekedIsQuoted = 1;
        if (self->field_805 != 0) {
            self->tokenPeeked = 1;
            return &self->peekedToken;
        }
        for (;;) {
            if (exe::TextScanner_PeekByte(self) == 34) {
                exe::TextScanner_AdvanceByte(self);
                self->tokenPeeked = 1;
                return &self->peekedToken;
            }
            exe::function_BFB7B0(&self->peekedToken, p, 1);
            *p2 = *p;
            self->field_804 = 0;
            exe::TextScanner_PeekByte(self);
            if (self->field_805 != 0) {
                self->tokenPeeked = 1;
                return &self->peekedToken;
            }
        }
    }
    exe::function_BFB7B0(&self->peekedToken, p2, 1);
    if (self->field_805 != 0) {
        self->tokenPeeked = 1;
        return &self->peekedToken;
    }
    for (;;) {
        const s32 peekByte = exe::TextScanner_PeekByte(self);
        if (exe::strchr(g_E15334, s8(peekByte)) != 0) {
            self->tokenPeeked = 1;
            return &self->peekedToken;
        }
        const s32 peekByte2 = exe::TextScanner_PeekByte(self);
        if (exe::strchr(self->delimiters, s8(peekByte2)) != 0) {
            self->tokenPeeked = 1;
            return &self->peekedToken;
        }
        exe::function_BFB7B0(&self->peekedToken, p, 1);
        *p2 = *p;
        self->field_804 = 0;
        exe::TextScanner_PeekByte(self);
        if (self->field_805 != 0) {
            self->tokenPeeked = 1;
            return &self->peekedToken;
        }
    }
}

// BEEDB0
void TextScanner_SkipWhitespace(TextScanner* self) {
    auto* p = &self->field_803;
    Object_13 local{};
    while (self->field_805 == 0) {
        if (self->field_804 == 0) {
            callVirtual(self->file.get(), 9, {p, 1, &local});
            if (local.field_0 == 0) {
                self->field_805 = 1;
                *p = 0;
            }
            else {
                const s32 p2 = *p;
                self->field_804 = 1;
                if (p2 == 10) ++self->line;
            }
        }
        if (exe::strchr(g_E15334, s8(*p)) == 0) break;
        if (self->field_804 == 0) {
            callVirtual(self->file.get(), 9, {p, 1, &local.field_4});
            if (local.field_4 == 0) {
                self->field_805 = 1;
                *p = 0;
            }
            else {
                const s32 p3 = *p;
                self->field_804 = 1;
                if (p3 == 10) ++self->line;
            }
        }
        const s32 strchr = exe::strchr(s32(game::exe::var::rdata::rdata_D15F34), s8(*p));
        if (strchr != 0) break;
        self->field_802 = *p;
        self->field_804 = u8(strchr);
        callVirtual(self->file.get(), 9, {p, 1, &local.field_8});
        if (local.field_8 == 0) {
            self->field_805 = 1;
            *p = 0;
        }
        else {
            const s32 p4 = *p;
            self->field_804 = 1;
            if (p4 == 10) ++self->line;
        }
    }
    self->field_806 = self->field_805;
}

// BEF020
// to polish: 4 places without a name
Object_10* TextScanner_ReadString(TextScanner* self, u8* to) {
    exe::TextScanner_PeekToken(self);
    if (self->field_806 == 0) {
        auto* object = &self->peekedToken;
        auto* object2 = advance(object, 1);
        auto* object3 = object;
        Object_10* object4{};
        for (;;) {
            object4 = advance(object3, 1);
            if (object3->field_0 == 0) break;
            object3 = object4;
        }
        const s32 value = u8(s32(std::strlen(as<char>(object))));
        if (object4 != object2 || self->peekedIsQuoted != u8(value)) {
            auto* peekToken = exe::TextScanner_PeekToken(self);
            auto* object5 = advance(peekToken, 1);
            Object_10* object6{};
            for (;;) {
                object6 = advance(peekToken, 1);
                if (peekToken->field_0 == 0) break;
                peekToken = object6;
            }
            if (object6 != object5) {
                exe::TextScanner_PeekToken(self);
                exe::TextScanner_AcceptToken(self);
                *to = 1;
                return object;
            }
        }
    }
    exe::TextScanner_SkipWhitespace(self);
    *to = 0;
    return exe::TextScanner_PeekToken(self);
}

// BF20B0
void ErrorContextList_DestroyForUnwind(ErrorContextList* self) {
    auto* p = &self->field_4;
    exe::NativeStringVector_Resize(p, 0);
    exe::free_BF6989(*p);
}

// CD71F0
s32 GuiTextPool_InitializeGlobal() {
    exe::GuiTextPool_Construct(game::exe::var::menu::textPool);
    return exe::function_BF6FF5(kFunction_GuiTextPool_DestroyGlobal);
}

// CD9410
s32 LocaleNodePool_DestroyAtExit() {
    return exe::LocaleNodePool_Destroy(game::exe::var::data::data_E1768C);
}

// CE0A40
s32 GuiButtonRegistry_DestroyGlobal() {
    return exe::STL_ButtonList_Destroy(game::exe::var::menu::constructButtonValue);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::Win32Platform_ScalarDelete), "auto_menu", "Win32Platform_ScalarDelete", GAME_MEMBER(Win32Platform_ScalarDelete)},
    {EXE_ROW(fn::menu::Platform_PopTextEvent), "auto_menu", "Platform_PopTextEvent", GAME_MEMBER(Platform_PopTextEvent)},
    {EXE_ROW(fn::hud::BSP_TextQueue_Append), "auto_menu", "TextQueue_Append", GAME_MEMBER(TextQueue_Append)},
    {EXE_ROW(fn::menu::Vector4_ScaleByScalarRef), "auto_menu", "Vector4_ScaleByScalarRef", GAME_REGISTERS(Vector4_ScaleByScalarRef)},
    {EXE_ROW(fn::mission::peekWord), "auto_menu", "TextScanner_PeekToken", GAME_MEMBER(TextScanner_PeekToken)},
    {EXE_ROW(fn::hud::BSP_TextScanner_SkipWhitespace), "auto_menu", "TextScanner_SkipWhitespace", GAME_MEMBER(TextScanner_SkipWhitespace)},
    {EXE_ROW(fn::mission::scanText), "auto_menu", "TextScanner_ReadString", GAME_MEMBER(TextScanner_ReadString)},
    {EXE_ROW(fn::menu::ErrorContextList_DestroyForUnwind), "auto_menu", "ErrorContextList_DestroyForUnwind", GAME_MEMBER(ErrorContextList_DestroyForUnwind)},
    {EXE_ROW(fn::menu::GuiTextPool_InitializeGlobal), "auto_menu", "GuiTextPool_InitializeGlobal", GAME_STDCALL(GuiTextPool_InitializeGlobal)},
    {EXE_ROW(fn::menu::LocaleNodePool_DestroyAtExit), "auto_menu", "LocaleNodePool_DestroyAtExit", GAME_STDCALL(LocaleNodePool_DestroyAtExit)},
    {EXE_ROW(fn::guiButtonRegistry::destroyGlobal), "auto_menu", "GuiButtonRegistry_DestroyGlobal", GAME_STDCALL(GuiButtonRegistry_DestroyGlobal)},
};
extern "C" const x32::Fn k3a_00BED370 = GAME_MEMBER(TextQueue_Append); extern "C" void k3_00BED370(x32::Cpu& c) { k3a_00BED370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEE8E0 = GAME_MEMBER(TextScanner_PeekToken); extern "C" void k3_00BEE8E0(x32::Cpu& c) { k3a_00BEE8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEEDB0 = GAME_MEMBER(TextScanner_SkipWhitespace); extern "C" void k3_00BEEDB0(x32::Cpu& c) { k3a_00BEEDB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
