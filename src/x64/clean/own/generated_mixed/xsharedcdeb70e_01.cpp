// xsharedcdeb70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdeb70e_calls.h"

namespace game::xsharedcdeb70e {
namespace {
// CDEB70
s32 function_CDEB70() {
    if (g_F8769C > 0) {
        const s32 global_CE2210 = g_CE2210;
        do {
            --g_F8769C;
            call(u32(global_CE2210), 0, {game::exe::var::data::data_F87684});
        } while (g_F8769C > 0);
    }
    return call<s32>(imported(kImport_DeleteCriticalSection), 0, {game::exe::var::data::data_F87684});
}

// CDEE40
void GameSettings_ShutdownResolutions() {
    if (g_F88964 < 0) exe::IntPairVector_Reserve(game::exe::var::mission::screenSizes, 0);
    s32 global_F88960 = g_F88960;
    while (global_F88960 > 0) --global_F88960;
    g_F88960 = 0;
    exe::free(g_F8895C);
}

// CDEE80
void GameSettings_ShutdownAntialias() {
    exe::NativeDwordVector_Resize(game::exe::var::mission::antialiasList, 0);
    exe::free(g_F88968);
}

// CDEEA0
void LanguageCatalog_Shutdown() {
    exe::LanguageEntryVector_Resize(game::exe::var::mission::languages, 0);
    exe::free(g_F88974);
}

// CDF2C0
s32 function_CDF2C0() {
    auto* global_F89998 = g_F89998.get();
    u32 local[2]{};
    exe::function_901300(game::exe::var::data::data_F89994, local, game::exe::var::data::data_F89994, *global_F89998, game::exe::var::data::data_F89994, global_F89998);
    exe::free_BF65AC(g_F89998);
    g_F89998.address = 0;
    g_F8999C = 0;
    return 0;
}

// CDF4A0
void destroy_native_pending_destroy_owner() {
    exe::STL_PodList_Destruct(game::exe::var::data::data_F899A8);
}

// CDF4B0
void destroy_native_pending_kill_owner() {
    exe::STL_PodList_Destruct(game::exe::var::data::data_F899B4);
}

// CDF4D0
void function_CDF4D0() {
    exe::HitRecordListClear(game::exe::var::data::data_F899C0);
    exe::free_BF65AC(g_F899C4);
    g_F899C4 = 0;
}

// CDF5A0
void function_CDF5A0() {
    exe::EntityList_Clear(game::exe::var::data::data_F89AB0);
}

// CDF5B0
void function_CDF5B0() {
    exe::EntityList_Clear(game::exe::var::data::data_F89ABC);
}

// CDF9F0
s32 function_CDF9F0() {
    return exe::traffic_record_vector_destroy(game::exe::var::data::data_F8A084);
}

// CDFA90
void function_CDFA90() {
    const s32 global_F8A0A0 = g_F8A0A0;
    if (global_F8A0A0 != 0) exe::free_BF65AC(global_F8A0A0);
    g_F8A0A0 = 0;
    g_F8A0A4 = 0;
    g_F8A0A8 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CDEB70), "auto_mixed", "function_CDEB70", GAME_STDCALL(function_CDEB70)},
    {EXE_ROW(fn::app::BSP_GameSettings_ShutdownResolutions), "auto_mixed", "GameSettings_ShutdownResolutions", GAME_STDCALL(GameSettings_ShutdownResolutions)},
    {EXE_ROW(fn::app::BSP_GameSettings_ShutdownAntialias), "auto_mixed", "GameSettings_ShutdownAntialias", GAME_STDCALL(GameSettings_ShutdownAntialias)},
    {EXE_ROW(fn::mixed::LanguageCatalog_Shutdown), "auto_mixed", "LanguageCatalog_Shutdown", GAME_STDCALL(LanguageCatalog_Shutdown)},
    {EXE_ROW(fn::shared::fn_CDF2C0), "auto_mixed", "function_CDF2C0", GAME_STDCALL(function_CDF2C0)},
    {EXE_ROW(fn::other::destroy_native_pending_destroy_owner_00cdf4a0), "auto_mixed", "destroy_native_pending_destroy_owner", GAME_STDCALL(destroy_native_pending_destroy_owner)},
    {EXE_ROW(fn::other::destroy_native_pending_kill_owner_00cdf4b0), "auto_mixed", "destroy_native_pending_kill_owner", GAME_STDCALL(destroy_native_pending_kill_owner)},
    {EXE_ROW(fn::shared::fn_CDF4D0), "auto_mixed", "function_CDF4D0", GAME_STDCALL(function_CDF4D0)},
    {EXE_ROW(fn::shared::fn_CDF5A0), "auto_mixed", "function_CDF5A0", GAME_STDCALL(function_CDF5A0)},
    {EXE_ROW(fn::shared::fn_CDF5B0), "auto_mixed", "function_CDF5B0", GAME_STDCALL(function_CDF5B0)},
    {EXE_ROW(fn::shared::fn_CDF9F0), "auto_mixed", "function_CDF9F0", GAME_STDCALL(function_CDF9F0)},
    {EXE_ROW(fn::shared::fn_CDFA90), "auto_mixed", "function_CDFA90", GAME_STDCALL(function_CDFA90)},
};
const bool installed = install(rows);
}  // namespace
}
