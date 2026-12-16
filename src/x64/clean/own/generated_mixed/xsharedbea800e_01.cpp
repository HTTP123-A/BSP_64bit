// xsharedbea800e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbea800e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsharedbea800e {
namespace {
// BEA800
void Platform_RunLoopDispatch() {
    callVirtual(g_109CF04.get(), 9);
}

// BEA970
ApplicationLoop* ApplicationLoop_Construct(ApplicationLoop* self) {
    exe::ApplicationSingleton_Construct(self);
    self->field_0 = kTable_ApplicationLoop;
    self->field_4 = 0;
    return self;
}

// BEA990
void function_BEA990(ApplicationLoop* self) {
    self->field_0 = kTable_ApplicationLoop;
    exe::Platform_DestructBase(self);
}

// BEA9A0
ApplicationLoop* Platform_DeletingDestructorSlot1(ApplicationLoop* self, u32 arg1) {
    self->field_0 = kTable_ApplicationLoop;
    exe::Platform_DestructBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// BEBF70
s32 Win32Platform_DisableFramesAndPostQuit(Win32Platform* self) {
    const s32 value_4C = self->field_4C;
    if (value_4C != -1) exe::function_C2DDD0(value_4C, 0, &self->field_50);
    self->field_42 = 0;
    return call<s32>(imported(kImport_PostQuitMessage), 0, {0});
}

// BEBFA0
s32 Win32Platform_ApplyWindowMode(Win32Platform* self, s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (addressOf(self) & 0xFFFFFF00u) | u8(arg1);
    self->field_24 = arg2;
    self->field_28 = arg3;
    self->loopFinished = u8(value);
    const float x = u8(value) == 0 ? float(arg2) / float(arg3) : self->field_3C;
    self->vtable = x;
    const bool yes = x > 1.3333334f;
    self->field_D = yes;
    const bool yes2 = arg2 == 1280 && arg3 == 720;
    self->field_14 = yes2;
    if (u8(value) == 0) {
        exe::function_CE1840(value, self->field_30);
        call(imported(kImport_ShowWindow), 0, {self->field_30, 5});
        const s32 result = call<s32>(imported(kImport_GetDesktopWindow), 0);
        call(imported(kImport_RedrawWindow), 0, {result, 0, 0, 385});
        call(imported(kImport_SetForegroundWindow), 0, {self->field_30});
        return call<s32>(imported(kImport_SetFocus), 0, {self->field_30});
    }
    const s32 global_CE2328 = g_CE2328;
    call(u32(global_CE2328), 0, {self->field_30, -16, INT32_MIN});
    call(u32(global_CE2328), 0, {self->field_30, -20, 8});
    const s32 global_CE2324 = g_CE2324;
    call(u32(global_CE2324), 0, {self->field_30, -1, 0, 0, self->field_24, self->field_28, 32});
    call(imported(kImport_ShowWindow), 0, {self->field_30, 5});
    call(imported(kImport_SetForegroundWindow), 0, {self->field_30});
    return call<s32>(imported(kImport_SetFocus), 0, {self->field_30});
}

// BECA30
s32 Win32Platform_GetWindowStyle_Provisional() {
    return 0xc40000;
}

// BED3B0
s32 Win32Platform_HandleMessage(Object_3* object, s32 arg2, u32 arg3, s32 arg4, Object_5* object2) {
    Object_6& local = argumentObject<Object_6>(1);
    const s32 value_4 = local.field_4;
    const u32 value_8 = local.field_8;
    Object_7* result{};
    if (value_8 == 1u) {
        result = nullptr;
    }
    else {
        result = call<Object_7*>(imported(kImport_GetWindowLongA), 0, {value_4, 0});
    }
    const s32 value_C = local.field_C;
    if (value_8 > 15u) {
        if (value_8 > 258u) {
            const s32 value = value_8 - 274;
            if (value_8 == 274u) {
                if (value_C != 61760) return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
                return 1;
            }
            const s32 value2 = value - 287;
            if (value == 287) {
                auto* child_10 = local.field_10.get();
                result->field_42 = 0;
                return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, child_10});
            }
            if (value2 != 1) return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
            auto* child_102 = local.field_10.get();
            result->field_42 = 1;
            return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, child_102});
        }
        Object_3* child_0{};
        if (value_8 == 258u) {
            child_0 = local.field_0.get();
            if (child_0->field_170 == 0) return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
            if (value_C == 22) child_0->field_44 = 1;
            part<u8>(local.field_0, 0) = u8(value_C);
            part<u8>(local.field_0, 1) = 0;
        }
        else {
            const s32 value3 = value_8 - 16;
            switch (value3) {
            case 0: {
                local.field_0->field_180 = 1;
                return 0;
            }
            case 10: {
                if (value_C != 32 && value_C != 33) {
                    return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
                }
                auto* child_103 = local.field_10.get();
                local.field_0->field_2C = 1;
                return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, child_103});
            }
            case 20: {
                auto* child_104 = local.field_10.get();
                child_104->field_18 = 100;
                child_104->field_1C = 100;
                return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, child_104});
            }
            case 240: {
                child_0 = local.field_0.get();
                if (child_0->field_170 == 0 || (value_C != 38 && value_C != 40 && value_C != 37 && value_C != 39 && value_C != 36 && value_C != 9 && value_C != 35 && value_C != 46 && value_C != 45 && value_C != 20 && value_C != 33 && value_C != 34)) {
                    return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
                }
                part<u8>(local.field_0, 0) = u8(value_C);
                part<u8>(local.field_0, 1) = 1;
                break;
            }
            default: {
                return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
            }
            }
        }
        exe::TextQueue_Append(&child_0->field_174, &local);
        return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
    }
    if (value_8 == 15u) {
        call(imported(kImport_DefWindowProcA), 0, {value_4, 15, local.field_C, local.field_10});
        return 0;
    }
    const s32 value4 = value_8 - 1;
    switch (value4) {
    case 0: {
        auto* child_02 = local.field_10->field_0.get();
        call(imported(kImport_SetWindowLongA), 0, {value_4, 0, child_02});
        child_02->field_40 = 1;
        return 0;
    }
    case 4: {
        if (value_C == 4 || value_C == 1) {
            if (result->field_C != 0) {
                const s32 global_CE2324 = g_CE2324;
                call(u32(global_CE2324), 0, {result->field_30, -2, 0, 0, result->field_24, result->field_28, 32});
            }
            auto* child_105 = local.field_10.get();
            result->field_40 = 0;
            result->field_41 = 0;
            return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, child_105});
        }
        if (result->field_C != 0) {
            const s32 global_CE23242 = g_CE2324;
            call(u32(global_CE23242), 0, {result->field_30, -1, 0, 0, result->field_24, result->field_28, 32});
        }
        result->field_40 = 1;
        result->field_41 = 1;
        auto* child_03 = local.field_0.get();
        call(imported(kImport_SetFocus), 0, {child_03->field_30});
        call(imported(kImport_SetForegroundWindow), 0, {child_03->field_30});
        return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
    }
    case 5: {
        if (u16(value_C) == 0) {
            exe::function_C2F172(0);
            result->field_41 = u8(value_C);
            if (result->field_C != u8(value_C)) {
                const s32 global_CE23243 = g_CE2324;
                call(u32(global_CE23243), 0, {result->field_30, -2, 0, 0, result->field_24, result->field_28, 32});
            }
            exe::function_A7A480(g_F8BBD8);
            auto* result2 = exe::function_4C1710(0);
            exe::function_A4C2D0(1);
            exe::function_AA33A0(exe::GuiManager_GetOrCreate(result2), 1);
            return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
        }
        exe::function_C2F172(1);
        if (result->field_C != 0) {
            const s32 global_CE23244 = g_CE2324;
            call(u32(global_CE23244), 0, {result->field_30, -1, 0, 0, result->field_24, result->field_28, 32});
        }
        result->field_40 = 1;
        result->field_41 = 1;
        exe::function_AA33A0(exe::GuiManager_GetOrCreate(0), 0);
        exe::function_A7A4A0(g_F8BBD8);
        exe::function_4C1710(0);
        exe::function_A4C2D0(0);
        exe::Renderer_ReloadChangedResources(g_F8D394);
        auto* child_04 = local.field_0.get();
        call(imported(kImport_SetForegroundWindow), 0, {child_04->field_30});
        call(imported(kImport_SetFocus), 0, {child_04->field_30});
        if (child_04->field_C == 0) return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
        const s32 global_F8D39C = g_F8D39C;
        if (global_F8D39C == 0) return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
        exe::function_B0D1E0(global_F8D39C);
        return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
    }
    default: {
        return call<s32>(imported(kImport_DefWindowProcA), 0, {value_4, value_8, value_C, local.field_10});
    }
    }
}

// BED910
PhysicalDirectoryFactory* PhysicalDirectoryFactory_DeleteSecondary(PhysicalDirectoryFactory* self, u32 arg1) {
    return exe::PhysicalDirectoryFactory_Delete(advance(self, -4), arg1);
}

// BED950
PhysicalDirectoryFactory* PhysicalDirectoryFactory_Delete(PhysicalDirectoryFactory* self, u32 arg1) {
    auto* p = !self ? nullptr : &self->actualFactoryPublication0109dbe8;
    g_109DBE8 = 0;
    *p = kText_A;
    self->actualManagerPublication01090aa0 = kTable_FileStoreFactory;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BEDAE0
void FrameClock_Pause(FrameClock* self) {
    if (self->paused != 0) return;
    self->paused = 1;
    u32 local[4]{};
    auto* result = callVirtual<Object_12*>(self, 8 /* SampleRawTimestamp */, {local});
    self->pauseSnapshot = result->field_0;
    self->field_54 = result->field_4;
    self->field_58 = result->field_8;
    self->field_5C = result->field_C;
}

// BEDB20
s32 FrameClock_EnableFixedMilliseconds(FrameClock* self, s32 milliseconds) {
    self->fixedCounter = 1;
    call(imported(kImport_QueryPerformanceCounter), 0, {&self->syntheticCounter});
    const u64 value = divide(self->frequency * u64(milliseconds), 1000ull);
    self->increment = value;
    return u32(value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Platform_RunLoopDispatch), "auto_mixed", "Platform_RunLoopDispatch", GAME_STDCALL(Platform_RunLoopDispatch)},
    {EXE_ROW(fn::app::BSP_ApplicationLoop_Construct), "auto_mixed", "ApplicationLoop_Construct", GAME_MEMBER(ApplicationLoop_Construct)},
    {EXE_ROW(fn::shared::fn_BEA990), "auto_mixed", "function_BEA990", GAME_MEMBER(function_BEA990)},
    {EXE_ROW(fn::mixed::Platform_DeletingDestructorSlot1), "auto_mixed", "Platform_DeletingDestructorSlot1", GAME_MEMBER(Platform_DeletingDestructorSlot1)},
    {EXE_ROW(fn::mixed::Win32Platform_DisableFramesAndPostQuit), "auto_mixed", "Win32Platform_DisableFramesAndPostQuit", GAME_MEMBER(Win32Platform_DisableFramesAndPostQuit)},
    {EXE_ROW(fn::mixed::Win32Platform_ApplyWindowMode), "auto_mixed", "Win32Platform_ApplyWindowMode", GAME_MEMBER(Win32Platform_ApplyWindowMode)},
    {EXE_ROW(fn::mixed::Win32Platform_GetWindowStyle_Provisional), "auto_mixed", "Win32Platform_GetWindowStyle_Provisional", GAME_STDCALL(Win32Platform_GetWindowStyle_Provisional)},
    {EXE_ROW(fn::mixed::Win32Platform_HandleMessage), "auto_mixed", "Win32Platform_HandleMessage", GAME_STDCALL(Win32Platform_HandleMessage)},
    {EXE_ROW(fn::mixed::PhysicalDirectoryFactory_DeleteSecondary), "auto_mixed", "PhysicalDirectoryFactory_DeleteSecondary", GAME_MEMBER(PhysicalDirectoryFactory_DeleteSecondary)},
    {EXE_ROW(fn::other::BSP_PhysicalDirectoryFactory_Delete), "auto_mixed", "PhysicalDirectoryFactory_Delete", GAME_MEMBER(PhysicalDirectoryFactory_Delete)},
    {EXE_ROW(fn::mixed::FrameClock_Pause), "auto_mixed", "FrameClock_Pause", GAME_MEMBER(FrameClock_Pause)},
    {EXE_ROW(fn::mixed::FrameClock_EnableFixedMilliseconds), "auto_mixed", "FrameClock_EnableFixedMilliseconds", GAME_MEMBER(FrameClock_EnableFixedMilliseconds)},
};
extern "C" const x32::Fn k3a_00BEA970 = GAME_MEMBER(ApplicationLoop_Construct); extern "C" void k3_00BEA970(x32::Cpu& c) { k3a_00BEA970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEA990 = GAME_MEMBER(function_BEA990); extern "C" void k3_00BEA990(x32::Cpu& c) { k3a_00BEA990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BED950 = GAME_MEMBER(PhysicalDirectoryFactory_Delete); extern "C" void k3_00BED950(x32::Cpu& c) { k3a_00BED950(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
