// xnetwork5cb8b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5cb8b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5cb8b0e {
namespace {
// 5CB8B0
bool SessionMessage52_IsType(s32 type) {
    return type == 52;
}

// 5CE750
void function_5CE750(Object_1* self) {
    self->field_8D = 1;
}

// 5CF260
s32 MultiChatScreen_Register(MultiChatScreen* self) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_Chat));
    self->field_3C = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0);
    string.destroy();
    self->field_8C = 0;
    self->field_8D = 0;
    return callVirtual<s32>(self, 5 /* LoadLayout */);
}

// 5CF320
void Session_PostSystemChatLine(Session* self, s32 extra, s32 arg1, s32 arg2) {
    if (g_E188A8->field_1FE4 == 1) {
        String string{};
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        exe::Session_SendChat(&g_E188A8->field_1EF0, &string, self, extra, arg1, arg2, -1, -1);
        string.destroy();
    }
}

// 5CF910
void function_5CF910(Object_4* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::STL_ChatOverlayList_DestroyNodeValue(&child_0->field_8);
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 5CF950
void function_5CF950(Object_5* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::STL_ChatHistoryList_DestroyNodeValue(&child_0->field_8);
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 5CFDA0
MultiChatScreen* MultiChatScreen_Construct(MultiChatScreen* self) {
    exe::FrontEndScreen_Construct(self);
    auto* textListenerBase = &self->part6c;
    exe::TextListenerBase_Construct(textListenerBase);
    textListenerBase->field_0 = kTable_MultiChatScreen;
    auto* object = &self->field_68;
    self->table = kTable_MultiChatScreen_;
    object->field_4.address = addressOf(exe::function_5CEE20());
    object->field_8 = 0;
    auto* object2 = &self->field_74;
    object2->field_4.address = addressOf(exe::function_5CEE40());
    object2->field_8 = 0;
    auto* object3 = &self->field_80;
    object3->field_4.address = addressOf(exe::function_5CEE40());
    object3->field_8 = 0;
    return self;
}

// 5CFE40
s32 MultiChatScreen_GetScreenId() {
    return 21;
}

// 5CFE60
void MultiChatScreen_Destroy(MultiChatScreen* self) {
    auto* textListenerBase = &self->part6c;
    self->table = kTable_MultiChatScreen_;
    textListenerBase->field_0 = kTable_MultiChatScreen;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_3C);
    auto* object = &self->field_80;
    exe::function_5CF950(object);
    exe::free(object->field_4);
    object->field_4.address = 0;
    auto* object2 = &self->field_74;
    exe::function_5CF950(object2);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    auto* object3 = &self->field_68;
    exe::function_5CF910(object3);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    exe::TextListenerBase_Destroy(textListenerBase);
    exe::FrontEndScreen_Destruct(self);
}

// 5CFF40
void MultiChatScreen_Exit(MultiChatScreen* self) {
    exe::MultiChatScreen_ClearLogs(self);
    self->field_8D = 0;
}

// 5D0020
s32 MultiChatScreen_CollectChildren(MultiChatScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_3C);
}

// 5D07E0
void MultiChatScreen_RefreshModeLabel(MultiChatScreen* self) {
    String string2{};
    string2.construct(pointer<char>(kText_x));
    auto* characters = string2.characters.get();
    auto* object_9 = g_E188A8.get();
    auto* string4 = &object_9->field_6A0;
    if (object_9->field_6A0.length == 0) string4 = &object_9->field_68C;
    String string{};
    string.length = 0;
    string.characters.address = 0;
    char* characters2{};
    if (&string == string4) {
        characters2 = nullptr;
    }
    else {
        exe::NativeString_Resize(&string, string4->length, 1);
        characters2 = string.characters.get();
        if (string4->length != 0) std::memcpy(characters2, string4->characters.get(), u32(string.length));
    }
    String string3{};
    exe::NativeString_Concat(&string, &string3, &string2);
    if (characters2) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
    }
    if (characters) {
        const s32 value2 = string2.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
    }
    void* p = &self->field_20;
    exe::GuiText_FitRangeToOneLine(self->guiText_5C, &string3, p, self->field_28);
    const s32 singleton3 = exe::GlobalConfig_GetSingleton(0);
    callVirtual(self->guiText_5C.get(), 20 /* SetColor */, {singleton3 + 536});
    exe::GuiText_SetCursorMode(self->guiText_5C, g_E12F34 == 0);
    exe::GuiText_FitRangeToOneLine(self->guiText_60, &string3, p, self->field_28);
    const s32 singleton4 = exe::GlobalConfig_GetSingleton(0);
    callVirtual(self->guiText_60.get(), 20 /* SetColor */, {(self->field_8C != 0) * 16 + singleton4 + 520});
    exe::GuiText_SetCursorMode(self->guiText_60, g_E12F34 == 0);
    string3.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage52_IsType), "auto_network", "SessionMessage52_IsType", GAME_STDCALL(SessionMessage52_IsType)},
    {EXE_ROW(fn::network::fn_5CE750), "auto_network", "function_5CE750", GAME_MEMBER(function_5CE750)},
    {EXE_ROW(fn::network::MultiChatScreen_Register), "auto_network", "MultiChatScreen_Register", GAME_MEMBER(MultiChatScreen_Register)},
    {EXE_ROW(fn::network::BSP_Session_PostSystemChatLine), "auto_network", "Session_PostSystemChatLine", GAME_REGISTERS(Session_PostSystemChatLine)},
    {EXE_ROW(fn::network::fn_5CF910), "auto_network", "function_5CF910", GAME_MEMBER(function_5CF910)},
    {EXE_ROW(fn::network::fn_5CF950), "auto_network", "function_5CF950", GAME_MEMBER(function_5CF950)},
    {EXE_ROW(fn::other::BSP_MultiChatScreen_Construct), "auto_network", "MultiChatScreen_Construct", GAME_MEMBER(MultiChatScreen_Construct)},
    {EXE_ROW(fn::network::MultiChatScreen_GetScreenId), "auto_network", "MultiChatScreen_GetScreenId", GAME_STDCALL(MultiChatScreen_GetScreenId)},
    {EXE_ROW(fn::network::MultiChatScreen_Destroy), "auto_network", "MultiChatScreen_Destroy", GAME_MEMBER(MultiChatScreen_Destroy)},
    {EXE_ROW(fn::network::MultiChatScreen_Exit), "auto_network", "MultiChatScreen_Exit", GAME_MEMBER(MultiChatScreen_Exit)},
    {EXE_ROW(fn::network::MultiChatScreen_CollectChildren), "auto_network", "MultiChatScreen_CollectChildren", GAME_MEMBER(MultiChatScreen_CollectChildren)},
    {EXE_ROW(fn::models::BSP_MultiChatScreen_RefreshModeLabel), "auto_network", "MultiChatScreen_RefreshModeLabel", GAME_MEMBER(MultiChatScreen_RefreshModeLabel)},
};
extern "C" const x32::Fn k3a_005CF910 = GAME_MEMBER(function_5CF910); extern "C" void k3_005CF910(x32::Cpu& c) { k3a_005CF910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CF950 = GAME_MEMBER(function_5CF950); extern "C" void k3_005CF950(x32::Cpu& c) { k3a_005CF950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CFDA0 = GAME_MEMBER(MultiChatScreen_Construct); extern "C" void k3_005CFDA0(x32::Cpu& c) { k3a_005CFDA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D07E0 = GAME_MEMBER(MultiChatScreen_RefreshModeLabel); extern "C" void k3_005D07E0(x32::Cpu& c) { k3a_005D07E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
