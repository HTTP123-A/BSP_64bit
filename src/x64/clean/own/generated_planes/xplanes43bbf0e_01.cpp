// xplanes43bbf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes43bbf0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes43bbf0e {
namespace {
// 43BBF0
void NativeString_ResizeAndFill(String* self, s32 arg1, s32 arg2) {
    const s32 length2 = self->length;
    exe::NativeString_Resize(self, arg1, 1);
    const s32 length3 = self->length;
    if (u32(length2) < u32(length3)) std::memset(self->characters.get() + length2, s8(arg2), u32(length3 - length2));
}

// 444D20
// to polish: 118 places without a name
void WeatherConfig_LoadGlobals(WeatherConfig* self) {
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    struct { String part; u8 rest[228]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_Scripts_datatables_Globals_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    struct { LuaObject part; u8 rest[13]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, &luaObject), advance(&string, 196), kText_Globals));
    exe::LuaObject_GetByName(advance(&string, 196), advance(&string, 76), kText_DayTime);
    self->field_4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_StartDayTimeDefault));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_MorningStart));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_MorningEnd));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_EveningStart));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_EveningEnd));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_NightVisibility));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_1C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_FireMaxModifier));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_SmokeMaxModifier));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_FireSmokeModifierDuration));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    self->field_28 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 28), kText_HighNoonMaxVisionRange));
    exe::LuaObject_Destruct(advance(&string, 28), 0);
    exe::LuaObject_GetByName(advance(&string, 196), advance(&string, 8), kText_WeatherReconModifiers);
    exe::LuaObject_Construct(advance(&string, 56));
    exe::LuaObject_Construct(advance(&string, 96));
    exe::LuaObject_IterateFirst(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    while (!exe::LuaObject_IsUnbound(advance(&string, 56))) {
        const s32 string2 = exe::LuaObject_GetString(advance(&string, 56));
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
        auto* characters = string.characters.get();
        const s32 length2 = string.length;
        if (characters) std::memcpy(characters, pointer<void>(string2), u32(length2 + 1));
        auto* orInsert = exe::WeatherFloatMap_LookupOrInsert(&self->field_38, &string);
        *orInsert = exe::LuaObject_GetNumber(advance(&string, 96));
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        exe::LuaObject_IterateNext(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    }
    if (self->field_2C.length != 7) {
        auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 8, 1);
        const s32 length3 = self->field_2C.length;
        auto* characters2 = self->field_2C.characters.get();
        if (characters2) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(length3 + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, sizedStoragePool, 1);
        }
        self->field_2C.characters.address = addressOf(allocateBlock);
        self->field_2C.length = 7;
        allocateBlock[7] = 0;
    }
    auto* characters3 = self->field_2C.characters.get();
    if (characters3) std::memcpy(characters3, pointer<void>(kText_default), u32(self->field_2C.length));
    self->field_34 = 1.0f;
    exe::LuaObject_Destruct(advance(&string, 216), exe::LuaObject_Destruct(advance(&string, 28), exe::LuaObject_GetByName(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 216)), advance(&string, 28), kText_Globals), advance(&string, 136), kText_CameraHimbilimbi)));
    exe::LuaObject_Destruct(advance(&string, 156), exe::LuaObject_Assign(advance(&string, 8), exe::LuaObject_GetByName(advance(&string, 136), advance(&string, 156), kText_Frequencies)));
    auto* byIndex = exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 116), 3);
    auto* byIndex2 = exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 176), 2);
    at<float>(&string, 52) = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 156), 1));
    at<float>(&string, 48) = exe::LuaObject_GetNumber(byIndex2);
    string.length = bitsOf(exe::LuaObject_GetNumber(byIndex));
    self->field_50 = at<float>(&string, 52);
    self->field_54 = at<float>(&string, 48);
    self->field_58 = floatOf(string.length);
    exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Destruct(advance(&string, 176), exe::LuaObject_Destruct(advance(&string, 156), 0)));
    exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Assign(advance(&string, 8), exe::LuaObject_GetByName(advance(&string, 136), advance(&string, 116), kText_BaseAmplitudes)));
    auto* byIndex3 = exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 156), 3);
    auto* byIndex4 = exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 176), 2);
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 8), advance(&string, 116), 1)));
    at<float>(&string, 48) = exe::LuaObject_GetNumber(byIndex4);
    at<float>(&string, 52) = exe::LuaObject_GetNumber(byIndex3);
    self->field_44 = floatOf(string.length);
    self->field_48 = at<float>(&string, 48);
    self->field_4C = at<float>(&string, 52);
    exe::LuaObject_Destruct(advance(&string, 156), exe::LuaObject_Destruct(advance(&string, 176), exe::LuaObject_Destruct(advance(&string, 116), 0)));
    exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Assign(advance(&string, 8), exe::LuaObject_GetByName(advance(&string, 136), advance(&string, 116), kText_ViewModeAmpMultipliers)));
    exe::LuaObject_IterateFirst(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    while (!exe::LuaObject_IsUnbound(advance(&string, 56))) {
        const s32 string3 = exe::LuaObject_GetString(advance(&string, 56));
        string.construct(pointer<char>(string3));
        auto* characters4 = string.characters.get();
        auto* orInsert2 = exe::WeatherFloatMap_LookupOrInsert(&self->field_5C, &string);
        *orInsert2 = exe::LuaObject_GetNumber(advance(&string, 96));
        if (characters4) {
            SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, sizedStoragePool2, 1);
        }
        exe::LuaObject_IterateNext(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    }
    exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Assign(advance(&string, 8), exe::LuaObject_GetByName(advance(&string, 136), advance(&string, 116), kText_WeatherAmpMultipliers)));
    exe::LuaObject_IterateFirst(advance(&string, 8), advance(&string, 56), advance(&string, 96));
    LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 56)));
    while (u8(addressOf(isUnbound)) == 0) {
        const s32 string4 = exe::LuaObject_GetString(advance(&string, 56));
        string.construct(pointer<char>(string4));
        auto* characters5 = string.characters.get();
        auto* orInsert3 = exe::WeatherFloatMap_LookupOrInsert(&self->field_68, &string);
        *orInsert3 = exe::LuaObject_GetNumber(advance(&string, 96));
        if (characters5) {
            SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters5, sizedStoragePool3, 1);
        }
        exe::LuaObject_IterateNext(advance(&string, 8), advance(&string, 56), advance(&string, 96));
        isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 56)));
    }
    self->field_74 = 1.0f;
    self->field_78 = 1.0f;
    while (0.0f > self->field_4) self->field_4 += 24.0f;
    while (self->field_4 > 24.0f) self->field_4 -= 24.0f;
    exe::LuaObject_Destruct(advance(&string, 196), exe::LuaObject_Destruct(advance(&string, 76), exe::LuaObject_Destruct(advance(&string, 8), exe::LuaObject_Destruct(advance(&string, 56), exe::LuaObject_Destruct(advance(&string, 96), exe::LuaObject_Destruct(advance(&string, 136), isUnbound))))));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

// 445940
void WeatherConfig_Destroy(WeatherConfig* self) {
    self->nativeVtable00 = kTable_WeatherConfig;
    auto* child_4 = self->field_68.field_4.get();
    auto* weatherFloatMap = &self->field_68;
    u32 local[2]{};
    exe::STL_StringScalarTree_EraseRange_N1C(weatherFloatMap, local, weatherFloatMap, *child_4, weatherFloatMap, child_4);
    exe::free(weatherFloatMap->field_4);
    weatherFloatMap->field_4.address = 0;
    weatherFloatMap->field_8 = 0;
    auto* child_42 = self->field_5C.field_4.get();
    auto* weatherFloatMap2 = &self->field_5C;
    exe::STL_StringScalarTree_EraseRange_N1C(weatherFloatMap2, local, weatherFloatMap2, *child_42, weatherFloatMap2, child_42);
    exe::free(weatherFloatMap2->field_4);
    weatherFloatMap2->field_4.address = 0;
    weatherFloatMap2->field_8 = 0;
    auto* child_43 = self->field_38.field_4.get();
    auto* weatherFloatMap3 = &self->field_38;
    exe::STL_StringScalarTree_EraseRange_N1C(weatherFloatMap3, local, weatherFloatMap3, *child_43, weatherFloatMap3, child_43);
    exe::free(weatherFloatMap3->field_4);
    weatherFloatMap3->field_4.address = 0;
    weatherFloatMap3->field_8 = 0;
    self->field_2C.destroy();
}

// 445A30
void WeatherConfig_SetCurrentWeather(WeatherConfig* self, s32 arg1, char* to) {
    String& string = argumentObject<String>(1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    auto* string2 = &self->field_2C;
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), characters, u32(string2->length));
    }
    auto* orInsert = exe::WeatherFloatMap_LookupOrInsert(&self->field_38, &string);
    self->field_34 = *orInsert;
    exe::WeatherConfig_ApplyCameraShake(self, characters, g_E188A8->field_1ED4);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// 9FE0F0
bool Entity_IsPlaneOrSquadron(Entity* self) {
    if (!callVirtual<bool>(self, 23 /* IsKindOf */, {15}) && !callVirtual<bool>(self, 23 /* IsKindOf */, {24})) return false;
    return true;
}

// B23E50
void Renderer_SetClipPlane(Renderer* self, u32 arg1, Object_4* object) {
    u32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    auto* object2 = as<Object_3>(advance(self, s32(arg1) * 16 + 6412));
    object2->field_0 = object->field_0;
    object2->field_4 = object->field_4;
    object2->field_8 = object->field_8;
    object2->field_C = object->field_C;
    callInterface(self->field_1A10.get(), 55, {arg1, object});
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
}

// B25040
void Renderer_AppendClipPlane(Renderer* self, Object_4* object) {
    exe::Renderer_SetClipPlane(self, self->field_19EC, object);
    ++self->field_19EC;
    exe::D3D9Renderer_SetRenderStateCached(self, 152, (1u << s32(self->field_19EC & 0x1Fu)) - 1);
}

// B25080
void Renderer_RestorePendingClipPlanes(Renderer* self) {
    exe::D3D9Renderer_SetRenderStateCached(self, 152, (1u << s32(self->field_19F0 & 0x1Fu)) - 1);
    self->field_19EC = self->field_19F0;
}

// B26C60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_B26C60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    u32 &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58);
    u32 &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68);
    u32 &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78);
    u32 &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88);
    u32 &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    u32 &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8);
    u32 &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8);
    u32 &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8);
    u32 &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8);
    u32 &wordDC = memory<u32>(entry - 0xDC), &wordE0 = memory<u32>(entry - 0xE0), &wordE4 = memory<u32>(entry - 0xE4), &wordE8 = memory<u32>(entry - 0xE8);
    u32 &wordEC = memory<u32>(entry - 0xEC), &wordF0 = memory<u32>(entry - 0xF0), &wordF4 = memory<u32>(entry - 0xF4), &wordF8 = memory<u32>(entry - 0xF8);
    u32 &wordFC = memory<u32>(entry - 0xFC), &word100 = memory<u32>(entry - 0x100), &word104 = memory<u32>(entry - 0x104), &word108 = memory<u32>(entry - 0x108);
    u32 &word10C = memory<u32>(entry - 0x10C), &word110 = memory<u32>(entry - 0x110), &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118);
    u32 &word11C = memory<u32>(entry - 0x11C), &word120 = memory<u32>(entry - 0x120), &word124 = memory<u32>(entry - 0x124);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::D3D9Renderer_DrawDebugPlaneNormals;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg1;
    fpu.push(memory<float>(eax));
    { const u32 bits = memory<u32>(eax + 0xC); x0 = {}; x0.u[0] = bits; }
    part<float>(wordFC, 0) = float(fpu.pop());
    wordEC = x0.u[0];
    fpu.push(part<float>(wordFC, 0));
    word100 = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    { const u32 bits = memory<u32>(eax + 0x1C); x0 = {}; x0.u[0] = bits; }
    fpu.push(part<float>(wordEC, 0));
    wordEC = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    word104 = ebx;
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    word108 = ebp;
    std::swap(fpu[0], fpu[1]);
    word10C = esi;
    word110 = edi;
    part<float>(wordF8, 0) = float(fpu.pop());
    esi = ecx;
    fpu.push(memory<float>(eax + 4));
    part<float>(wordFC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordFC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordF4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    part<float>(wordFC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordFC, 0));
    wordFC = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordF0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF8, 0));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF4, 0));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF0, 0));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D90));
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    part<float>(wordE8, 0) = float(fpu.pop());
    { const double copy = fpu[3]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordE4, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordE0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE8, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE4, 0));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE0, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(wordEC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordF8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordF4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const u32 bits = memory<u32>(eax + 0x2C); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[0]; fpu.push(copy); }
    wordEC = x0.u[0];
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordF0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF8, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF4, 0));
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF0, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordFC, 0));
    wordFC = x0.u[0];
    fpu[0] = fpu.add(fpu[0], fpu[4]);
    { const u32 bits = memory<u32>(eax + 0x3C); x0 = {}; x0.u[0] = bits; }
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(wordE8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordE4, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordE0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE8, 0));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE4, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE0, 0));
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(wordEC, 0));
    wordEC = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordF8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordF4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordF0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF8, 0));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF4, 0));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF0, 0));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(part<float>(wordFC, 0));
    wordFC = x0.u[0];
    fpu[0] = fpu.add(fpu[0], fpu[4]);
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(wordE8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordE4, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordE0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE8, 0));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE4, 0));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE0, 0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    { const u32 bits = memory<u32>(eax + 0x4C); x0 = {}; x0.u[0] = bits; }
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(wordEC, 0));
    wordEC = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordF8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordF4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordF0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF8, 0));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF4, 0));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF0, 0));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordFC, 0));
    wordFC = x0.u[0];
    fpu[0] = fpu.add(fpu[0], fpu[4]);
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(wordE8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordE4, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordE0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE8, 0));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE4, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE0, 0));
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x40));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(wordEC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordF8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x44));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordF4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x48));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordF0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF8, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF4, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF0, 0));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(wordFC, 0));
    fpu[0] = fpu.add(fpu[0], fpu[4]);
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    { const u32 bits = memory<u32>(eax + 0x5C); x0 = {}; x0.u[0] = bits; }
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    wordEC = x0.u[0];
    std::swap(fpu[0], fpu[3]);
    wordFC = x0.u[0];
    ebx = 0;
    part<float>(wordE8, 0) = float(fpu.pop());
    word114 = ebx;
    word118 = 0x1Cu;
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordE4, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordE0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE8, 0));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE4, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE0, 0));
    part<float>(word28, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x50));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(wordEC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordEC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x54));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], fpu[2]);
    part<float>(wordF8, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x58));
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(wordEC, 0));
    part<float>(word24, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF8, 0));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordFC, 0));
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordF8, 0) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    part<float>(wordFC, 0) = float(fpu.pop());
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word100, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF8, 0));
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(wordFC, 0));
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word100, 0));
    part<float>(word10, 0) = float(fpu.pop());
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x499);  // D3D9Renderer_SetRenderStateCached
    word114 = 3;
    word118 = 8;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x4A4);  // D3D9Renderer_SetRenderStateCached
    word114 = ebx;
    word118 = 0x1Bu;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x4AE);  // D3D9Renderer_SetRenderStateCached
    word114 = 0xFFu << 16;   // red
    word118 = 0x3Cu;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x4BC);  // D3D9Renderer_SetRenderStateCached
    if (memory<u8>(game::exe::var::render::guardFlag) == u8(ebx)) goto atB27133;
    ecx = esi;
    wordF4 = esi;
    enter(c, entry - 0x110, game::exe::fn::renderer::enterOptionalGuard, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x4CF);  // Renderer_EnterOptionalGuard
    part<u8>(wordF8, 0) = u8(u8(eax));
atB27133:
    eax = memory<u32>(esi + 0x1770);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    memory<u32>(esi + 0x1770) = ebx;
    ebp = 1;
    if (zero) goto atB27167;
    eax = memory<u32>(esi + 0x1A10);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x170);
    word114 = ebx;
    word118 = eax;
    enter(c, entry - 0x118, edx, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x501);
    memory<u32>(esi + 0x1BC0) += ebp;
atB27167:
    edi |= 0xFFFFFFFFu;
    { const u8 left = memory<u8>(game::exe::var::render::guardFlag), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB2719E;
    eax = wordF8;
    ecx = wordF4;
    word114 = eax;
    enter(c, entry - 0x114, game::exe::fn::renderer::leaveOptionalGuard, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x527);  // Renderer_LeaveOptionalGuard
    if (memory<u8>(game::exe::var::render::guardFlag) == u8(ebx)) goto atB2719E;
    ecx = esi;
    wordF4 = esi;
    enter(c, entry - 0x110, game::exe::fn::renderer::enterOptionalGuard, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x53A);  // Renderer_EnterOptionalGuard
    part<u8>(wordF8, 0) = u8(u8(eax));
atB2719E:
    eax = memory<u32>(esi + 0x176C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    memory<u32>(esi + 0x176C) = ebx;
    if (zero) goto atB271CD;
    eax = memory<u32>(esi + 0x1A10);
    edx = memory<u32>(eax);
    word114 = ebx;
    word118 = eax;
    eax = memory<u32>(edx + 0x1AC);
    enter(c, entry - 0x118, eax, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x567);
    memory<u32>(esi + 0x1BBC) += ebp;
atB271CD:
    { const u8 left = memory<u8>(game::exe::var::render::guardFlag), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    word4 = edi;
    if (zero) goto atB271EA;
    ecx = wordF8;
    word114 = ecx;
    ecx = wordF4;
    enter(c, entry - 0x114, game::exe::fn::renderer::leaveOptionalGuard, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x58A);  // Renderer_LeaveOptionalGuard
atB271EA:
    eax = memory<u32>(esi + 0x1A10);
    edx = memory<u32>(eax);
    word114 = ebx;
    word118 = eax;
    eax = memory<u32>(edx + 0x15C);
    enter(c, entry - 0x118, eax, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x59C);
    eax = memory<u32>(esi + 0x1A10);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 0x164);
    word114 = 2;
    word118 = eax;
    enter(c, entry - 0x118, edx, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x5AF);
    word114 = 3;
    word118 = 2;
    word11C = ebx;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::other::fn_B24510, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x5BB);  // FUN_00b24510
    word114 = 2;
    word118 = ebp;
    word11C = ebx;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::other::fn_B24510, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x5C6);  // FUN_00b24510
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    eax = memory<u32>(esi + 0x1A10);
    edx = entry - 0xDC;
    word114 = edx;
    wordDC = x1.u[0];
    wordD8 = x0.u[0];
    wordD4 = x0.u[0];
    wordD0 = x0.u[0];
    wordCC = x0.u[0];
    wordC8 = x1.u[0];
    wordC4 = x0.u[0];
    wordC0 = x0.u[0];
    wordBC = x0.u[0];
    wordB8 = x0.u[0];
    wordB4 = x1.u[0];
    wordB0 = x0.u[0];
    wordAC = x0.u[0];
    wordA8 = x0.u[0];
    wordA4 = x0.u[0];
    wordA0 = x1.u[0];
    ecx = memory<u32>(eax);
    word118 = 0x100u;
    word11C = eax;
    eax = memory<u32>(ecx + 0xB0);
    enter(c, entry - 0x11C, eax, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x64C);
    edi = memory<u32>(esi + 0x1A10);
    ebp = arg2;
    ebx = memory<u32>(edi);
    ecx = ebp;
    enter(c, entry - 0x110, game::exe::fn::cameraInput::viewOfCamera, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x662);  // Camera_GetViewMatrix
    ecx = memory<u32>(ebx + 0xB0);
    word114 = eax;
    word118 = 2;
    word11C = edi;
    enter(c, entry - 0x11C, ecx, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x66E);
    edi = memory<u32>(esi + 0x1A10);
    ebx = memory<u32>(edi);
    ecx = ebp;
    enter(c, entry - 0x110, game::exe::fn::render::projection, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x67D);  // Camera_GetProjectionMatrix
    edx = memory<u32>(ebx + 0xB0);
    word114 = eax;
    word118 = 3;
    word11C = edi;
    enter(c, entry - 0x11C, edx, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x689);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x134);
    word114 = 0;
    word118 = 0;
    ecx = esi;
    enter(c, entry - 0x118, edx, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x699);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x138);
    word114 = 0;
    word118 = 0;
    ecx = esi;
    enter(c, entry - 0x118, edx, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x6A9);
    if (memory<u32>(esi + 0x1D90) != 0) goto atB27337;
    if (memory<u8>(esi + 0x1D8A) != 0) goto atB27337;
    eax = memory<u32>(esi + 0x1A10);
    ecx = memory<u32>(eax);
    word114 = 0xCu;
    edx = entry - 0x9C;
    word118 = edx;
    word11C = 6;
    word120 = 2;
    word124 = eax;
    eax = memory<u32>(ecx + 0x14C);
    enter(c, entry - 0x124, eax, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x6D7);
atB27337:
    word114 = 2;
    word118 = 8;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x6E2);  // D3D9Renderer_SetRenderStateCached
    word114 = 1;
    word118 = 7;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x6ED);  // D3D9Renderer_SetRenderStateCached
    word114 = 0;
    word118 = 0x1Bu;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x6F8);  // D3D9Renderer_SetRenderStateCached
    word114 = 0;
    word118 = 0x89u;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x706);  // D3D9Renderer_SetRenderStateCached
    word114 = 1;
    word118 = 0x16u;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x711);  // D3D9Renderer_SetRenderStateCached
    word114 = 0;
    word118 = 0x1Bu;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x71C);  // D3D9Renderer_SetRenderStateCached
    word114 = 0;
    word118 = 0xFu;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x727);  // D3D9Renderer_SetRenderStateCached
    word114 = 0;
    word118 = 0x1Cu;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x732);  // D3D9Renderer_SetRenderStateCached
    word114 = 0;
    word118 = 0x1Du;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x73D);  // D3D9Renderer_SetRenderStateCached
    word114 = 0;
    word118 = 0xFu;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x748);  // D3D9Renderer_SetRenderStateCached
    word114 = 0;
    word118 = 0x1Bu;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x753);  // D3D9Renderer_SetRenderStateCached
    word114 = 2;
    word118 = 8;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x75E);  // D3D9Renderer_SetRenderStateCached
    word114 = 3;
    word118 = 2;
    word11C = 0;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::other::fn_B24510, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x76B);  // FUN_00b24510
    word114 = 2;
    word118 = 1;
    word11C = 0;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::other::fn_B24510, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x778);  // FUN_00b24510
    word114 = 3;
    word118 = 5;
    word11C = 0;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::other::fn_B24510, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x785);  // FUN_00b24510
    word114 = 2;
    word118 = 4;
    word11C = 0;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::other::fn_B24510, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x792);  // FUN_00b24510
    word114 = 1;
    word118 = 1;
    word11C = 1;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::other::fn_B24510, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x79F);  // FUN_00b24510
    word114 = 1;
    word118 = 4;
    word11C = 1;
    ecx = esi;
    enter(c, entry - 0x11C, game::exe::fn::other::fn_B24510, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x7AC);  // FUN_00b24510
    word114 = 0xFFFFFFFFu;
    word118 = 0x3Cu;
    ecx = esi;
    enter(c, entry - 0x118, game::exe::fn::d3D9Renderer::setRenderStateCached, game::exe::fn::planes::D3D9Renderer_DrawDebugPlaneNormals + 0x7B7);  // D3D9Renderer_SetRenderStateCached
    ecx = wordC;
    edi = word110;
    esi = word10C;
    ebp = word108;
    ebx = word104;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}


// B65710
// to polish: 8 places without a name
s32 PlaneSet_ClassifyAabb(PlaneSet* self, Object_12* object) {
    const float x_0 = object->field_0;
    const s32 count = self->count;
    const float x_4 = object->field_4;
    const float x_8 = object->field_8;
    const float x = (x_0 + object->field_C) * 0.5f;
    const float x2 = (object->field_10 + x_4) * 0.5f;
    const float x3 = (object->field_14 + x_8) * 0.5f;
    const float x4 = (object->field_C - x_0) * 0.5f;
    const float x5 = (object->field_10 - x_4) * 0.5f;
    const float x6 = 0.5f * (object->field_14 - x_8);
    auto* object2 = &self->field_8;
    auto* object3 = object2;
    for (s32 i = 0; i < count; ++i) {
        float x7 = at<float>(object2, -8);
        if (!(x7 > 0.0f)) x7 = -0.0f - x7;
        float x8 = at<float>(object2, -4);
        if (!(x8 > 0.0f)) x8 = -0.0f - x8;
        float x_02 = object2->field_0;
        if (!(x_02 > 0.0f)) x_02 = -0.0f - x_02;
        const float x9 = at<float>(object3, i * 20 + -4) * x2 + at<float>(object3, i * 20 + -8) * x + at<float>(object3, i * 20) * x3;
        if (-(x8 * x5 + x7 * x4 + x_02 * x6) > x9 - at<float>(object3, i * 20 + 4)) return 2730;
        object2 = advance(object2, 20);
    }
    return 1365;
}

// B70470
void Camera_ClearExtraClipPlane(Camera* self) {
    exe::PlaneSet_SetCount(&self->planes, 6);
    self->state &= 0xFFFFFFBFu;
}

// BD4FC0
void ObjectHandle_InstallResolvers(ObjectHandle* self, s32 extra, s32 arg1) {
    g_109CED4.address = addressOf(self);
    g_109CED8 = extra;
    g_109CEDC = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::NativeString_ResizeAndFill), "auto_planes", "NativeString_ResizeAndFill", GAME_MEMBER(NativeString_ResizeAndFill)},
    {EXE_ROW(fn::planes::WeatherConfig_LoadGlobals), "auto_planes", "WeatherConfig_LoadGlobals", GAME_MEMBER(WeatherConfig_LoadGlobals)},
    {EXE_ROW(fn::planes::WeatherConfig_Destroy), "auto_planes", "WeatherConfig_Destroy", GAME_MEMBER(WeatherConfig_Destroy)},
    {EXE_ROW(fn::weatherConfig::setCurrentWeather), "auto_planes", "WeatherConfig_SetCurrentWeather", GAME_MEMBER(WeatherConfig_SetCurrentWeather)},
    {EXE_ROW(fn::planes::Entity_IsPlaneOrSquadron), "auto_planes", "Entity_IsPlaneOrSquadron", GAME_MEMBER(Entity_IsPlaneOrSquadron)},
    {EXE_ROW(fn::render::BSP_Renderer_SetClipPlane), "auto_planes", "Renderer_SetClipPlane", GAME_MEMBER(Renderer_SetClipPlane)},
    {EXE_ROW(fn::planes::Renderer_AppendClipPlane), "auto_planes", "Renderer_AppendClipPlane", GAME_MEMBER(Renderer_AppendClipPlane)},
    {EXE_ROW(fn::planes::Renderer_RestorePendingClipPlanes), "auto_planes", "Renderer_RestorePendingClipPlanes", GAME_MEMBER(Renderer_RestorePendingClipPlanes)},
    {EXE_ROW(fn::planes::D3D9Renderer_DrawDebugPlaneNormals), "auto_planes", "D3D9Renderer_DrawDebugPlaneNormals", enter_B26C60},
    {EXE_ROW(fn::scene::boxInPlanes), "auto_planes", "PlaneSet_ClassifyAabb", GAME_MEMBER(PlaneSet_ClassifyAabb)},
    {EXE_ROW(fn::planes::BSP_Camera_ClearExtraClipPlane), "auto_planes", "Camera_ClearExtraClipPlane", GAME_MEMBER(Camera_ClearExtraClipPlane)},
    {EXE_ROW(fn::planes::BSP_ObjectHandle_InstallResolvers), "auto_planes", "ObjectHandle_InstallResolvers", GAME_REGISTERS(ObjectHandle_InstallResolvers)},
};
extern "C" const x32::Fn k3a_00B23E50 = GAME_MEMBER(Renderer_SetClipPlane); extern "C" void k3_00B23E50(x32::Cpu& c) { k3a_00B23E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B70470 = GAME_MEMBER(Camera_ClearExtraClipPlane); extern "C" void k3_00B70470(x32::Cpu& c) { k3a_00B70470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD4FC0 = GAME_REGISTERS(ObjectHandle_InstallResolvers); extern "C" void k3_00BD4FC0(x32::Cpu& c) { k3a_00BD4FC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
