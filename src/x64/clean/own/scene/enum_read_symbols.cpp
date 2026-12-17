// by hand: fix_ai, 15.12.2026; the judge: proven
#include "enum_read_symbols_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_enum_read_symbols {
namespace {
// 8F31A0
// the lines "name = number;" of an enum, up to the closing brace
void SceneEnum_ReadSymbols(SceneEnum* self, SceneTokenizer* tokens) {
    while (std::strcmp(exe::SceneTokenizer_PeekToken(tokens), "}") != 0) {
        std::strcpy(g_symbolName, exe::SceneTokenizer_PeekToken(tokens));
        exe::SceneTokenizer_ConsumeToken(tokens);
        bool isRead = exe::SceneTokenizer_ExpectToken(tokens, game::exe::var::rdata::rdata_CE55BC);
        const s32 number = exe::SceneTokenizer_ReadInt(tokens, &isRead);
        if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(tokens), game::exe::var::rdata::rdata_CE5698) == 0) exe::SceneTokenizer_ConsumeToken(tokens);
        exe::SceneEnum_InsertID(self, g_symbolName, number);
    }
    exe::SceneTokenizer_ExpectToken(tokens, game::exe::var::rdata::rdata_CE4CD4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneEnum_ReadSymbols), "scene_enum_read_symbols", "SceneEnum_ReadSymbols", GAME_MEMBER(SceneEnum_ReadSymbols)},
};
extern "C" const x32::Fn k3a_008F31A0 = GAME_MEMBER(SceneEnum_ReadSymbols); extern "C" void k3_008F31A0(x32::Cpu& c) { k3a_008F31A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
