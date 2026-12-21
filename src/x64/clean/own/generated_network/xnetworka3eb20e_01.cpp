// xnetworka3eb20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3eb20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka3eb20e {
namespace {
// A3ED10
void XLiveSystem_BuildStoragePath(XLiveSystem* self) {
    const s32 value_8C = self->items_8C[36];
    s32 local{};
    local = 512;
    if (self->items_8C[value_8C] == 2 && exe::XStorageBuildServerPath(value_8C, 3, 0, 0, s32(game::exe::var::rdata::rdata_D23F8C), &self->field_154, &local) == 0) {
        self->items_8C[40] = 1;
    }
}

// A3ED60
void XLiveSystem_DownloadStorage(XLiveSystem* self) {
    if (self->items_8C[self->field_3B4] == 2) {
        const s32 value_8C = self->items_8C[40];
        if (value_8C == 1 || value_8C == 9 || value_8C == 4) {
            if (self->field_14C) {
                auto* child_14C = self->field_14C.get();
                if (child_14C) {
                    exe::free(child_14C);
                    self->field_14C.address = 0;
                }
            }
            self->field_150 = 256;
            auto* new_ = exe::operator_new(256);
            self->field_14C.address = addressOf(new_);
            std::memset(new_, 0, u32(self->field_150));
            self->field_130 = 0;
            self->field_134 = 0;
            self->field_138 = 0;
            self->field_13C = 0;
            self->field_140 = 0;
            self->field_370 = 0;
            self->field_374 = 0;
            self->field_378 = 0;
            self->field_37C = 0;
            self->field_380 = 0;
            self->items_8C[40] = 2;
        }
        if (self->items_8C[40] == 2) {
            auto* p = &self->field_370;
            const s32 value_150 = self->field_150;
            void* p2 = &self->field_154;
            const s32 result = exe::XStorageDownloadToMemory(self->items_8C[36], p2, value_150, self->field_14C, 20, p, &self->field_130);
            self->field_354 = result;
            self->items_8C[40] = (result != 997) * 2 + 3;
        }
        if (self->items_8C[40] == 3) {
            auto* p3 = &self->field_130;
            if (self->field_130 == 997) {
                u32 local{};
                exe::XStorageDownloadToMemoryGetProgress(p3, &local, 0, 0);
            }
            else if (exe::function_A4D42E(p3, 0, 1) == 0) {
                self->items_8C[40] = 4;
                if (self->field_370 == 9) {
                    auto* child_14C2 = self->field_14C.get();
                    self->field_358 = child_14C2->field_0;
                    self->field_35C = child_14C2->field_4;
                }
            }
            else {
                self->items_8C[40] = 5;
                const s32 result2 = exe::function_A4D422(p3);
                self->field_354 = result2;
                self->items_8C[40] = (result2 != -0x7FEA3FFC ? -5 : 0) + 10;
            }
        }
    }
}

// A3EF20
void XLiveSystem_UploadStorage(XLiveSystem* self) {
    if (self->items_8C[self->field_3B4] == 2) {
        const s32 value_8C = self->items_8C[40];
        if (value_8C == 1 || value_8C == 9 || value_8C == 4 || value_8C == 10 || value_8C == 5) {
            if (self->field_14C) {
                auto* child_14C = self->field_14C.get();
                if (child_14C) {
                    exe::free(child_14C);
                    self->field_14C.address = 0;
                }
            }
            self->field_150 = 9;
            auto* new_ = exe::operator_new(9);
            self->field_14C.address = addressOf(new_);
            new_->field_0 = self->field_358;
            self->field_14C->field_4 = self->field_35C;
            at<u8>(self->field_14C, self->field_150 + -1) = 0;
            self->field_130 = 0;
            self->field_134 = 0;
            self->field_138 = 0;
            self->field_13C = 0;
            self->field_140 = 0;
            exe::function_4254B0(self->field_150);
            self->items_8C[40] = 6;
        }
        if (self->items_8C[40] == 6) {
            void* p = &self->field_154;
            const s32 result = exe::XStorageUploadFromMemory(self->items_8C[36], p, self->field_150, self->field_14C, &self->field_130);
            self->field_354 = result;
            if (result == 997) {
                self->items_8C[40] = 7;
                exe::function_4254B0_2(result, kText_ONLINE___XStorage_s_File_was_successfull, p);
            }
            else {
                self->items_8C[40] = 8;
                exe::function_4254B0_3(result, kText_ONLINE___XStorage_Error_s_File_was_not_w, p, result);
            }
        }
        if (self->items_8C[40] == 7) {
            auto* p2 = &self->field_130;
            if (self->field_130 == 997) {
                u32 local{};
                exe::XStorageUploadFromMemoryGetProgress(p2, &local, 0, 0);
            }
            else {
                const s32 result2 = exe::function_A4D42E(p2, 0, 1);
                if (result2 == 0) {
                    self->items_8C[40] = 9;
                    exe::function_4254B0_1(result2, kText_ONLINE___XStorage_Write_Succeed);
                }
                else {
                    self->items_8C[40] = 8;
                    const s32 result3 = exe::function_A4D422(p2);
                    self->field_354 = result3;
                    exe::function_4254B0_2(result3, kText_ONLINE___XStorage_Write_Error_Code_d, result3);
                }
            }
        }
    }
}

// A3F4A0
void XLiveSystem_RequestUploadStorage(XLiveSystem* self, s32 arg1, s32 arg2) {
    self->field_358 = arg1 != 0 ? arg1 : 0;
    self->field_35C = arg2 != 0 ? arg2 : 0;
    self->field_354 = s32(0x80070000u | 1627u); // Extended error for an unavailable service.
    self->items_8C[40] = 8;
}

// A3F500
void XLiveSystem_RequestDownloadStorage(XLiveSystem* self) {
    self->field_354 = s32(0x80070000u | 1627u); // Extended error for an unavailable service.
    self->items_8C[40] = 5;
}

// A3FDE0
// to polish: 7 places without a name
void XLiveSystem_GetSystemUpdatePath(String* string) {
    struct { String part; u8 rest[1032]; } string2_{};
    String& string2 = string2_.part;
    if (call<s32>(imported(kImport_RegOpenKeyExA), 0, {-0x7FFFFFFE, kText_SOFTWARE_Eidos_Battlestations_Pacific, 0, 0x20019, advance(&string2, 8)}) == 0) {
        at<s32>(&string2, 12) = 1024;
        if (call<s32>(imported(kImport_RegQueryValueExA), 0, {at<s32>(&string2, 8), kText_ApplicationDir, 0, &string2, advance(&string2, 16), advance(&string2, 12)}) == 0 && string2.length == 1) {
            exe::NativeString_AssignCString(string, advance(&string2, 16));
        }
        call(imported(kImport_RegCloseKey), 0, {at<s32>(&string2, 8)});
    }
    string2.length = 0;
    string2.characters.address = 0;
    exe::NativeString_Resize(&string2, 25, 1);
    auto* characters = string2.characters.get();
    const s32 length2 = string2.length;
    if (characters) std::memcpy(characters, pointer<void>(kText_BattlestationsPacific_exe), u32(length2 + 1));
    if (length2 != 0) {
        const s32 length3 = string->length;
        exe::NativeString_Resize(string, length2 + length3, 1);
        std::memcpy(string->characters.get() + length3, characters, u32(length2));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveSystem_BuildStoragePath), "auto_network", "XLiveSystem_BuildStoragePath", GAME_MEMBER(XLiveSystem_BuildStoragePath)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_DownloadStorage), "auto_network", "XLiveSystem_DownloadStorage", GAME_MEMBER(XLiveSystem_DownloadStorage)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_UploadStorage), "auto_network", "XLiveSystem_UploadStorage", GAME_MEMBER(XLiveSystem_UploadStorage)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_RequestUploadStorage), "auto_network", "XLiveSystem_RequestUploadStorage", GAME_MEMBER(XLiveSystem_RequestUploadStorage)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_RequestDownloadStorage), "auto_network", "XLiveSystem_RequestDownloadStorage", GAME_MEMBER(XLiveSystem_RequestDownloadStorage)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_GetSystemUpdatePath), "auto_network", "XLiveSystem_GetSystemUpdatePath", GAME_STDCALL(XLiveSystem_GetSystemUpdatePath)},
};
extern "C" const x32::Fn k3a_00A3ED60 = GAME_MEMBER(XLiveSystem_DownloadStorage); extern "C" void k3_00A3ED60(x32::Cpu& c) { k3a_00A3ED60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3EF20 = GAME_MEMBER(XLiveSystem_UploadStorage); extern "C" void k3_00A3EF20(x32::Cpu& c) { k3a_00A3EF20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3ED10 = GAME_MEMBER(XLiveSystem_BuildStoragePath); extern "C" void k3_00A3ED10(x32::Cpu& c) { k3a_00A3ED10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3F4A0 = GAME_MEMBER(XLiveSystem_RequestUploadStorage); extern "C" void k3_00A3F4A0(x32::Cpu& c) { k3a_00A3F4A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3F500 = GAME_MEMBER(XLiveSystem_RequestDownloadStorage); extern "C" void k3_00A3F500(x32::Cpu& c) { k3a_00A3F500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3FDE0 = GAME_STDCALL(XLiveSystem_GetSystemUpdatePath); extern "C" void k3_00A3FDE0(x32::Cpu& c) { k3a_00A3FDE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
